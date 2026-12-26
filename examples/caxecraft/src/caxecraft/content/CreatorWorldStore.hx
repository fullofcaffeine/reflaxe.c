package caxecraft.content;

import caxecraft.content.ContentPackageManifest.ContentPackageEntryKind;
import caxecraft.content.ContentPackageManifest.ContentPackageManifestReadResult;
import caxecraft.content.ContentPackageManifest.decodeContentPackageManifest;
import caxecraft.content.ContentPackageManifest.levelPackageManifest;
import caxecraft.content.ContentPackageManifest.writeContentPackageManifest;
import caxecraft.content.ContentPackageModel.ContentPackageError;
import caxecraft.content.ContentPackageModel.ContentPackageOpenResult;
import caxecraft.content.ContentPackageModel.ContentPackageReadResult;
import caxecraft.content.PackageFileReplacement.PackageFileReplaceResult;
import caxecraft.content.PackageFileReplacement.createPackageFile;
import caxecraft.content.PackageFileReplacement.replacePackageFile;
import caxecraft.content.PackageFileReplacement.setPackageFileAside;
import caxecraft.content.RuntimeContentDigest.runtimeSha256Hex;
import caxecraft.scenario.ScenarioCodecModel.ScenarioLexTokenKind;
import caxecraft.scenario.ScenarioCodecModel.ScenarioReadResult;
import caxecraft.scenario.ScenarioLexer;
import haxe.io.Bytes;

/**
 * Keeps the worlds that a player made, apart from the worlds in the game.
 *
 * What: one folder is one ordinary content package. Each world is a numbered
 * CAXEMAP file, and `caxecraft.package.json` lists them with exact receipts.
 *
 * Why: the shipped package is replaced on every update and must stay equal for
 * every player. A child's work needs its own folder that no update touches.
 *
 * How: the world files are the authority. The store finds them by number, so a
 * world keeps its place even when the manifest is damaged; the manifest is
 * derived and written again after each save. Names live only inside a world.
 * Two worlds can therefore have the same name, and an emoji or a very long
 * name can never become a dangerous file name.
 */
/** One row of the player's world list. */
typedef CreatorWorldEntry = {
	/** Stable number from the file name; it tells equal names apart. */
	final number:Int;

	/** Name inside the world, or an empty string when there is no plain name. */
	final title:String;

	/** False when the file cannot be read or does not begin like a world. */
	final readable:Bool;
}

/** The selected folder, or the reason that no folder is available. */
enum CreatorWorldStoreOpenResult {
	CreatorWorldStoreOpened(store:CreatorWorldStore);
	CreatorWorldStoreRejected(error:ContentPackageError);
}

/** What happened to one save request. Every rejection keeps the old files. */
enum CreatorWorldSaveResult {
	/**
	 * The world file is complete under `number`.
	 *
	 * `manifestCurrent` is false when only the derived package list could not be
	 * written. The world is safe, and the next save writes the list again.
	 */
	CreatorWorldSaved(number:Int, manifestCurrent:Bool);

	/** Every allowed number already has a file. */
	CreatorWorldsFull;

	/** The disk or folder refused the new file. */
	CreatorWorldNotWritten(detail:String);

	/**
	 * The editor refused its own draft, because the game could not open it again.
	 *
	 * `CreatorWorldSession` reports this before it calls the store.
	 */
	CreatorWorldUnreadable;
}

/** What one numbered place holds at this moment. */
private enum CreatorWorldPlace {
	PlaceFree;
	PlaceUsed;

	/** The folder itself is gone or was exchanged, so the file is unknown. */
	FolderLost;
}

/**
 * One open creator folder.
 *
 * This is a class because the selected folder is an authority that callers
 * must receive from the application; they cannot name another folder later.
 */
final class CreatorWorldStore {
	/** Bounded search space: numbers have two digits in the player's list. */
	public static inline final MAXIMUM_WORLDS:Int = 99;

	/** Canonical package file beside the numbered world files. */
	public static inline final MANIFEST_NAME:String = "caxecraft.package.json";

	/** Most damaged package files that are kept; more would fill the folder. */
	static inline final MAXIMUM_DAMAGED_MANIFESTS:Int = 99;

	static inline final PACKAGE_ID:String = "player:my-worlds";

	/**
	 * Package whose blocks, items, and characters every player world uses.
	 *
	 * The game does not stage its own package file, so these two facts cannot be
	 * read here. The creator-worlds test compares them with that file.
	 */
	public static inline final BASE_PACKAGE_ID:String = "caxecraft:first-adventure";

	/** Version of `BASE_PACKAGE_ID` that the worlds were made for. */
	public static inline final BASE_PACKAGE_VERSION:Int = 1;

	/** Selected path. Each request opens it again, see `openFolder`. */
	final rootPath:String;

	private function new(rootPath:String)
		this.rootPath = rootPath;

	/** Select one existing folder. The store never creates or guesses a folder. */
	public static function open(rootPath:String):CreatorWorldStoreOpenResult {
		return switch openPath(rootPath) {
			case PackageStoreRejected(error): CreatorWorldStoreRejected(error);
			case PackageStoreOpened(_): CreatorWorldStoreOpened(new CreatorWorldStore(rootPath));
		};
	}

	/**
	 * Open the folder that has the selected path now.
	 *
	 * A person can move, delete, or make the folder again while the game runs. One
	 * long-lived reader would reject every later request then, because it belongs
	 * to the first folder. Null means that no folder is there at the moment.
	 */
	function openFolder():Null<ContentPackageStore> {
		return switch openPath(rootPath) {
			case PackageStoreRejected(_): null;
			case PackageStoreOpened(files): files;
		};
	}

	static inline function openPath(rootPath:String):ContentPackageOpenResult
		return ContentPackageStore.open(rootPath, "creator-worlds", ContentPackageStore.MAXIMUM_PACKAGE_BYTES);

	/** True while the selected folder is there. An empty list is then really empty. */
	public function isAvailable():Bool
		return openFolder() != null;

	/** Return the file name owned by one world number. */
	public static function fileName(number:Int):String
		return "world-" + StringTools.lpad('$number', "0", 3) + ".caxemap";

	/** Name one place for damaged package files; `1` has no number in its name. */
	public static function damagedManifestName(number:Int):String
		return number == 1 ? "caxecraft.package.damaged.json" : 'caxecraft.package.damaged-$number.json';

	/** List every used number in ascending order, including damaged worlds. */
	public function list():Array<CreatorWorldEntry> {
		final result:Array<CreatorWorldEntry> = [];
		final files = openFolder();
		if (files == null)
			return result;
		for (number in 1...MAXIMUM_WORLDS + 1)
			switch files.read(fileName(number)) {
				case PackageBytesRejected(EntryMissing):
				case PackageBytesRejected(_):
					result.push({number: number, title: "", readable: false});
				case PackageBytesRead(content):
					final title = headerTitle(content.bytes);
					result.push({number: number, title: title == null ? "" : title, readable: title != null});
			}
		return result;
	}

	/** Lowest number without any file, or null when the folder is full or gone. */
	public function firstFreeNumber():Null<Int> {
		final files = openFolder();
		if (files == null)
			return null;
		for (number in 1...MAXIMUM_WORLDS + 1)
			if (placeOf(files, number) == PlaceFree)
				return number;
		return null;
	}

	/** Read the exact bytes of one world. */
	public function read(number:Int):ContentPackageReadResult {
		final files = openFolder();
		return files == null ? PackageBytesRejected(RootUnavailable) : files.read(fileName(number));
	}

	/**
	 * Save a world that has no file yet.
	 *
	 * `proposed` is the number that the child already saw in the name. If any
	 * file took it in the meantime, the first free number is used instead.
	 */
	public function saveNew(proposed:Int, next:Bytes):CreatorWorldSaveResult {
		final files = openFolder();
		return files == null ? folderLost() : create(files, proposed, next);
	}

	/**
	 * Save a changed world without replacing bytes that the caller has not seen.
	 *
	 * `previous` holds the bytes from the last open or save. When the file under
	 * `number` holds anything else, another window or program changed it. The
	 * save then uses the first free number, so both versions stay. A file that
	 * has disappeared is written again under its own number.
	 */
	public function save(number:Int, previous:Bytes, next:Bytes):CreatorWorldSaveResult {
		final files = openFolder();
		if (files == null)
			return folderLost();
		final unchanged = switch files.read(fileName(number)) {
			case PackageBytesRead(content): content.bytes.compare(previous) == 0;
			case PackageBytesRejected(_): false;
		};
		if (!unchanged)
			return create(files, number, next);
		return switch replacePackageFile(rootPath, fileName(number), next) {
			case PackageFileReplaced: CreatorWorldSaved(number, writeManifest(files));
			case PackageFileKept(detail): CreatorWorldNotWritten(detail);
			case PackageFileNameTaken: CreatorWorldNotWritten("the file could not be replaced");
		};
	}

	/**
	 * Write a new file under `proposed`, or under the lowest free number.
	 *
	 * Another open game can take a number between the look and the write. The file
	 * system then refuses this file, and the search goes on with the next number.
	 */
	function create(files:ContentPackageStore, proposed:Int, next:Bytes):CreatorWorldSaveResult {
		for (step in 0...MAXIMUM_WORLDS + 1) {
			final number = step == 0 ? proposed : step;
			switch placeOf(files, number) {
				case PlaceUsed:
				case FolderLost:
					return folderLost();
				case PlaceFree:
					switch createPackageFile(rootPath, fileName(number), next) {
						case PackageFileReplaced:
							return CreatorWorldSaved(number, writeManifest(files));
						case PackageFileKept(detail):
							return CreatorWorldNotWritten(detail);
						case PackageFileNameTaken:
					}
			}
		}
		return CreatorWorldsFull;
	}

	/** Keep "no folder" apart from "no room", because a child can repair only one. */
	static function folderLost():CreatorWorldSaveResult
		return CreatorWorldNotWritten("the folder for the player's worlds is not there");

	/** Look at one number without treating a lost folder as a used number. */
	static function placeOf(files:ContentPackageStore, number:Int):CreatorWorldPlace
		return switch files.read(fileName(number)) {
			case PackageBytesRejected(EntryMissing): PlaceFree;
			case PackageBytesRejected(RootUnavailable | RootNotDirectory | RootChanged): FolderLost;
			case PackageBytesRejected(_) | PackageBytesRead(_): PlaceUsed;
		};

	/** Derive the package file again from the world files that can be read. */
	function writeManifest(files:ContentPackageStore):Bool {
		final receipts:Array<ContentReceipt> = [];
		for (number in 1...MAXIMUM_WORLDS + 1)
			switch files.read(fileName(number)) {
				case PackageBytesRead(content):
					receipts.push(new ContentReceipt(fileName(number), content.bytes.length, runtimeSha256Hex(content.bytes)));
				case PackageBytesRejected(_):
			}
		if (!ownsManifest(files) && !setManifestAside(files))
			return false;
		final next = writeContentPackageManifest(levelPackageManifest(PACKAGE_ID, BASE_PACKAGE_ID, BASE_PACKAGE_VERSION, receipts), []);
		return switch replacePackageFile(rootPath, MANIFEST_NAME, next) {
			case PackageFileReplaced: true;
			case PackageFileKept(_) | PackageFileNameTaken: false;
		};
	}

	/** Keep a file that is not ours under the first damaged name without a file. */
	function setManifestAside(files:ContentPackageStore):Bool {
		for (number in 1...MAXIMUM_DAMAGED_MANIFESTS + 1)
			switch files.read(damagedManifestName(number)) {
				case PackageBytesRejected(EntryMissing):
					return setPackageFileAside(rootPath, MANIFEST_NAME, damagedManifestName(number));
				case PackageBytesRejected(_) | PackageBytesRead(_):
			}
		return false;
	}

	/**
	 * True when the current package file is absent or contains only our facts.
	 *
	 * Another tool can add an entry that this store does not know. Such a file is
	 * set aside like a damaged one, because rewriting it would lose that entry.
	 */
	static function ownsManifest(files:ContentPackageStore):Bool {
		return switch files.read(MANIFEST_NAME) {
			case PackageBytesRejected(EntryMissing): true;
			case PackageBytesRejected(_): false;
			case PackageBytesRead(content):
				switch decodeContentPackageManifest(content.bytes) {
					case ContentPackageManifestRejected(_): false;
					case ContentPackageManifestReady(manifest):
						if (manifest.id.text() != PACKAGE_ID)
							return false;
						for (index in 0...manifest.entryCount()) {
							final entry = manifest.entryAt(index);
							if (entry.kind != ContentPackageEntryKind.Level || !isWorldFileName(entry.logicalPath.text()))
								return false;
						}
						true;
				}
		};
	}

	/** Compare against generated names instead of parsing an untrusted number. */
	static function isWorldFileName(name:String):Bool {
		for (number in 1...MAXIMUM_WORLDS + 1)
			if (fileName(number) == name)
				return true;
		return false;
	}

	/**
	 * Read only the name near the top of one world.
	 *
	 * The list must stay quick for a full folder, so it does not parse terrain or
	 * rules. Null means that the bytes do not begin like a world. An empty name
	 * means that the world uses a translated message instead of a plain name.
	 * Opening a world still runs the complete parser.
	 */
	static function headerTitle(bytes:Bytes):Null<String> {
		var start = 0;
		var firstLine = true;
		while (start < bytes.length) {
			var end = start;
			while (end < bytes.length && bytes.get(end) != 10)
				end++;
			if (firstLine && !isWord(bytes, start, end, "CAXEMAP 1"))
				return null;
			firstLine = false;
			if (isWord(bytes, start, start + 5 < end ? start + 5 : end, "title"))
				return switch ScenarioLexer.read(bytes.sub(start, end - start)) {
					case ReadError(_): null;
					case ReadOk(records):
						if (records.length != 1 || records[0].tokens.length != 3) null; else if (records[0].tokens[2].kind == ScenarioLexTokenKind.QuotedText)
							records[0].tokens[2].text; else "";
				};
			start = end + 1;
		}
		return null;
	}

	/** Compare one byte range with short ASCII text without decoding the file. */
	static function isWord(bytes:Bytes, start:Int, end:Int, word:String):Bool {
		if (end - start != word.length)
			return false;
		for (index in 0...word.length)
			if (bytes.get(start + index) != word.charCodeAt(index))
				return false;
		return true;
	}
}
