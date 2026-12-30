package caxecraft.editor;

import caxecraft.content.ContentPackageModel.ContentPackageReadResult;
import caxecraft.content.ContentPackageStore;
import caxecraft.content.CreatorWorldStore;
import caxecraft.content.CreatorWorldStore.CreatorWorldSaveResult;
import caxecraft.editor.EditorScenarioFactory.createFromStarter;
import caxecraft.editor.EditorTypes.EditorOpenResult;
import caxecraft.scenario.Scenario;
import caxecraft.scenario.ScenarioCodecModel.ScenarioReadResult;
import caxecraft.scenario.ScenarioContentRegistry;
import caxecraft.scenario.ScenarioId;
import caxecraft.scenario.ScenarioLexer;
import caxecraft.scenario.ScenarioParser;
import haxe.io.Bytes;

/**
 * Joins one player-owned world to the editor that changes it.
 *
 * What: start a new world from a starter level, open a saved one, tell whether
 * there is unsaved work, and save.
 *
 * Why: `EditorSession` knows drafts and history but no files, and
 * `CreatorWorldStore` knows files but no drafts. This class owns the facts that
 * connect them: the world's number, the bytes last seen on disk, and the
 * history state of the last save. `EditorPackageSession` has the same job for
 * the shipped package; it needs a complete campaign and content pack and can
 * only change levels that are already listed, so it cannot own a new world.
 *
 * How: a new world has no number and counts as unsaved until its first save.
 * A save writes the canonical draft even when Test Play would still reject it,
 * because an unfinished world is also a child's work. It first reads the draft
 * with the parser that opens a world later, so a save can never replace a good
 * file with one that does not open again.
 */
/** Why a world could not become an editor draft. */
enum CreatorWorldOpenError {
	/** The shipped starter level is damaged; no player file is involved. */
	StarterUnreadable;

	/** No number is free for another world. */
	NoRoomForWorld;

	/** The world file cannot be read or parsed. Its bytes stay as they are. */
	WorldNeedsRepair(number:Int);
}

/** One editable world, or the exact reason that none was opened. */
enum CreatorWorldOpenResult {
	CreatorWorldOpened(world:CreatorWorldSession);
	CreatorWorldOpenRejected(error:CreatorWorldOpenError);
}

/**
 * What the creator folder holds for one open world.
 *
 * The bytes and the history state belong together, so one closed value fits
 * better than two fields that could each be empty.
 */
private enum CreatorWorldFile {
	/** The world exists only in the editor. */
	NeverSaved;

	/** `bytes` were last read or written while the draft had `stateIdentity`. */
	SavedAs(bytes:Bytes, stateIdentity:Int);
}

/** One open world with its draft, history, and place in the creator folder. */
final class CreatorWorldSession {
	final store:CreatorWorldStore;
	final session:EditorSession;

	/** Proposed number before the first save, then the number of the real file. */
	var number:Int;

	/** Last known file, compared before a save and for unsaved work. */
	var file:CreatorWorldFile;

	private function new(store:CreatorWorldStore, session:EditorSession, number:Int, file:CreatorWorldFile) {
		this.store = store;
		this.session = session;
		this.number = number;
		this.file = file;
	}

	/**
	 * Start an unsaved world from the exact bytes of one shipped level.
	 *
	 * The starter bytes are only read. `title` arrives in the child's language,
	 * because this module owns no player-visible text.
	 */
	public static function start(store:CreatorWorldStore, number:Int, starter:Bytes, title:String, registry:ScenarioContentRegistry):CreatorWorldOpenResult {
		if (number < 1 || number > CreatorWorldStore.MAXIMUM_WORLDS)
			return CreatorWorldOpenRejected(NoRoomForWorld);
		final level = parse(starter);
		if (level == null)
			return CreatorWorldOpenRejected(StarterUnreadable);
		return switch EditorSession.open(createFromStarter(level, new ScenarioId('world.n$number'), title), registry) {
			case EditorOpenRejected(_): CreatorWorldOpenRejected(StarterUnreadable);
			case EditorOpened(session): CreatorWorldOpened(new CreatorWorldSession(store, session, number, NeverSaved));
		};
	}

	/** Open one saved world without changing its file. */
	public static function open(store:CreatorWorldStore, number:Int, registry:ScenarioContentRegistry):CreatorWorldOpenResult {
		return switch store.read(number) {
			case PackageBytesRejected(_): CreatorWorldOpenRejected(WorldNeedsRepair(number));
			case PackageBytesRead(content):
				switch EditorSession.openBytes(content.bytes, registry) {
					case EditorOpenRejected(_): CreatorWorldOpenRejected(WorldNeedsRepair(number));
					case EditorOpened(session): CreatorWorldOpened(new CreatorWorldSession(store, session, number,
							SavedAs(content.bytes, session.stateIdentity())));
				}
		};
	}

	/** Borrow the one editor session that every visual edit uses. */
	public inline function workspace():EditorSession
		return session;

	/** Number shown beside this world in the player's list. */
	public inline function worldNumber():Int
		return number;

	/** True for a never-saved world and after any change since the last save. */
	public function hasUnsavedChanges():Bool
		return switch file {
			case NeverSaved: true;
			case SavedAs(_, stateIdentity): session.stateIdentity() != stateIdentity;
		};

	/**
	 * Save the current draft and remember its exact bytes.
	 *
	 * A rejection changes neither the draft nor the last-save facts, so the
	 * child can go on and try again.
	 */
	public function save():CreatorWorldSaveResult {
		final canonical = session.canonicalDraft();
		if (canonical.length > ContentPackageStore.MAXIMUM_PACKAGE_BYTES || parse(canonical) == null)
			return CreatorWorldUnreadable;
		final result = switch file {
			case NeverSaved: store.saveNew(number, canonical);
			case SavedAs(previous, _): store.save(number, previous, canonical);
		};
		switch result {
			case CreatorWorldSaved(actual, _):
				number = actual;
				file = SavedAs(canonical, session.stateIdentity());
			case CreatorWorldsFull | CreatorWorldNotWritten(_) | CreatorWorldUnreadable:
		}
		return result;
	}

	/**
	 * Check what a player would reopen without changing this draft or its history.
	 * Another session can write the same file while our undo position stays put.
	 * Read the saved world through the normal loader and compare both complete drafts.
	 * A proposed world number or an unreadable file cannot confirm a save.
	 */
	public function savedDraftMatches(registry:ScenarioContentRegistry):Bool {
		if (file.match(NeverSaved))
			return false;
		return switch open(store, number, registry) {
			case CreatorWorldOpened(reopened): reopened.workspace().canonicalDraft().compare(session.canonicalDraft()) == 0;
			case CreatorWorldOpenRejected(_): false;
		};
	}

	/** Read one complete level; its content rules are checked later. */
	static function parse(source:Bytes):Null<Scenario> {
		return switch ScenarioLexer.read(source) {
			case ReadError(_): null;
			case ReadOk(records):
				switch ScenarioParser.parse(records) {
					case ReadError(_): null;
					case ReadOk(parsed): parsed.candidate;
				}
		};
	}
}
