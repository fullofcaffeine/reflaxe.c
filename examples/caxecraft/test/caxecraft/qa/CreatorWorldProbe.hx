package caxecraft.qa;

import caxecraft.app.EditorTestPlayRuntime;
import caxecraft.app.EditorTestPlayRuntime.EditorTestPlayStartResult;
import caxecraft.content.ContentGenerationSequence;
import caxecraft.content.ContentPackageManifest.ContentPackageLoadResult;
import caxecraft.content.ContentPackageManifest.decodeContentPackageManifest;
import caxecraft.content.ContentPackageManifest.levelPackageManifest;
import caxecraft.content.ContentPackageManifest.writeContentPackageManifest;
import caxecraft.content.ContentPackageManifest.loadContentPackage;
import caxecraft.content.ContentPackageModel.ContentPackageOpenResult;
import caxecraft.content.ContentPackageModel.ContentPackageReadResult;
import caxecraft.content.ContentPackageStore;
import caxecraft.content.ContentReceipt;
import caxecraft.content.CreatorWorldStore;
import caxecraft.content.RuntimeContentDigest.runtimeSha256Hex;
import caxecraft.content.CreatorWorldStore.CreatorWorldSaveResult;
import caxecraft.content.CreatorWorldStore.CreatorWorldStoreOpenResult;
import caxecraft.content.PackageFileReplacement.PackageFileReplaceResult;
import caxecraft.content.PackageFileReplacement.createPackageFile;
import caxecraft.content.PackageFileReplacement.replacePackageFile;
import caxecraft.content.RuntimeContentPack;
import caxecraft.content.RuntimeContentPack.RuntimeContentPackResult;
import caxecraft.content.RuntimeContentPack.RuntimeContentRegistry;
import caxecraft.domain.EntityId;
import caxecraft.domain.Vitals.MAX_HEALTH;
import caxecraft.editor.CreatorWorldSession;
import caxecraft.editor.CreatorWorldSession.CreatorWorldOpenError;
import caxecraft.editor.CreatorWorldSession.CreatorWorldOpenResult;
import caxecraft.editor.EditorFlowSequenceSignature.EditorFlowParameterEdit;
import caxecraft.editor.EditorTypes.EditorCommand;
import caxecraft.editor.EditorTypes.EditorError;
import caxecraft.editor.EditorTypes.EditorMutationResult;
import caxecraft.editor.EditorTypes.EditorValidationResult;
import caxecraft.scenario.CaxeFlow.FlowValue;
import caxecraft.scenario.ScenarioId;
import caxecraft.scenario.ScenarioText;
import haxe.io.Bytes;
#if (c && caxecraft_posix_hosted)
import caxecraft.content.hosted.PosixPackageApi.setTestFault as setPosixTestFault;
import caxecraft.content.hosted.PosixPackageApi.testLiveDescriptors as posixLiveDescriptors;
import caxecraft.content.hosted.PosixPackageApi.openRoot as openPosixRoot;
import caxecraft.content.hosted.PosixPackageApi.renameSibling as renamePosixSibling;
import caxecraft.content.hosted.PosixPackageStatus;
import caxecraft.content.ContentPackagePath;
#else
import sys.FileSystem;
#end

/**
 * Follows a child's worlds through the real folder, codec, and editor.
 *
 * Eval and generated C run the same story: make a world, save it, find it
 * again, change it, test it, and make a second one. The probe then breaks
 * things on purpose. A full disk, equal or unusual names, damaged files, and
 * another program must never cost the child a world, and no step may change a
 * shipped level. The runner supplies one empty folder and removes it later, so
 * the probe cannot touch a real player's worlds.
 */
/** Number of the first broken promise, or zero, for the native harness. */
var observed:Int = 0;

/** Empty folder prepared by the runner for this one run. */
private inline final USER_FOLDER = "_build/creator-worlds/user";

/** Parent of `USER_FOLDER` and of a second empty folder named `SPARE`. */
private inline final PARENT = "_build/creator-worlds";

private inline final SPARE = "spare";
private inline final STARTER = "scenarios/starters/meadow.caxemap";
private inline final EVERGROVE = "scenarios/first-playable/map.caxemap";

/** Run the story once and publish one scalar result. */
function main():Void {
	observed = selfCheck();
	#if !c
	Sys.println(observed);
	#end
}

/** True when the map of a new world already names each block that the editor offers. */
function starterNamesEveryBlock(starter:Bytes, registry:RuntimeContentRegistry):Bool {
	final text = starter.toString();
	for (block in registry.editorBlockIds())
		if (text.indexOf(' ${block.text()}\n') < 0)
			return false;
	return true;
}

/** Return zero, or the stable number of the first broken promise. */
function selfCheck():Int {
	final shipped = switch ContentPackageStore.open(".", "shipped", ContentPackageStore.MAXIMUM_PACKAGE_BYTES) {
		case PackageStoreOpened(value): value;
		case PackageStoreRejected(_): return 1;
	};
	final registry = switch RuntimeContentPack.decode(bytesOf(shipped, "packs/caxecraft/base/content.json")) {
		case RuntimeContentPackReady(value): value;
		case RuntimeContentPackRejected(_): return 2;
	};
	final starter = bytesOf(shipped, STARTER);
	final evergrove = bytesOf(shipped, EVERGROVE);
	if (starter.length == 0 || evergrove.length == 0)
		return 3;
	if (!starterNamesEveryBlock(starter, registry))
		return 7; // choosing a block would change a new world and clear its Redo

	switch CreatorWorldStore.open(USER_FOLDER + "/missing") {
		case CreatorWorldStoreRejected(_):
		case CreatorWorldStoreOpened(_):
			return 4; // a missing folder looked usable
	}
	final store = switch CreatorWorldStore.open(USER_FOLDER) {
		case CreatorWorldStoreOpened(value): value;
		case CreatorWorldStoreRejected(_): return 5;
	};
	if (store.list().length != 0 || store.firstFreeNumber() != 1)
		return 6;

	var status = createAndReopen(store, starter, registry);
	if (status == 0)
		status = namesNeverCollide(store, starter, registry);
	if (status == 0)
		status = failedWriteKeepsTheOldFile(store, registry);
	if (status == 0)
		status = copyOfAShippedLevel(store, evergrove, registry);
	if (status == 0)
		status = lostTalkStaysPlayable(store, evergrove, registry);
	if (status == 0)
		status = damageIsContained(store, starter, registry);
	if (status == 0)
		status = unreadableDraftIsRefused(store, starter, registry);
	if (status == 0)
		status = unreadableFileStays(store, registry);
	if (status == 0)
		status = lyingDiskIsNoticed(store, registry);
	if (status == 0)
		status = packageFilesAreKept(store, registry);
	if (status == 0)
		status = movedFolderIsNotFull(store, starter, registry);
	if (status == 0)
		status = fullFolder(store, starter, registry);
	if (status != 0)
		return status;

	// The player's package names the shipped package by copied facts; compare them.
	switch decodeContentPackageManifest(bytesOf(shipped, "caxecraft.package.json")) {
		case ContentPackageManifestReady(manifest):
			if (manifest.id.text() != CreatorWorldStore.BASE_PACKAGE_ID || manifest.version != CreatorWorldStore.BASE_PACKAGE_VERSION)
				return 92;
		case ContentPackageManifestRejected(_):
			return 93;
	}

	// No step above may change a shipped level.
	if (bytesOf(shipped, STARTER).compare(starter) != 0 || bytesOf(shipped, EVERGROVE).compare(evergrove) != 0)
		return 90;
	#if (c && caxecraft_posix_hosted)
	if (posixLiveDescriptors() != 0)
		return 91;
	#end
	return 0;
}

/** Make, save, find, open, change, test, and save again; then make another. */
private function createAndReopen(store:CreatorWorldStore, starter:Bytes, registry:RuntimeContentRegistry):Int {
	final world = started(store, 1, starter, "My World 1", registry);
	if (world == null || !world.hasUnsavedChanges() || world.savedDraftMatches(registry) || store.list().length != 0)
		return 10; // a new world must be unsaved work, not a surprise file
	if (!playable(world, registry))
		return 11; // the first level cannot be played
	if (!world.hasUnsavedChanges())
		return 12; // Test Play must not pretend that the world was saved
	if (!savedAs(world.save(), 1) || world.hasUnsavedChanges() || !world.savedDraftMatches(registry))
		return 13;
	final first = store.list();
	if (first.length != 1 || first[0].number != 1 || first[0].title != "My World 1" || !first[0].readable)
		return 14;

	// The next lines are the restart: only the folder connects the two sessions.
	final again = opened(store, 1, registry);
	if (again == null || again.hasUnsavedChanges())
		return 15;
	if (again.workspace().canonicalDraft().compare(world.workspace().canonicalDraft()) != 0)
		return 16;
	if (!rename(again, "Berry Hill") || !again.hasUnsavedChanges() || !playable(again, registry))
		return 17;
	if (again.workspace().undoDepth() != 1 || !again.hasUnsavedChanges() || again.savedDraftMatches(registry))
		return 18; // Test Play changed the draft's history
	if (!savedAs(again.save(), 1) || store.list()[0].title != "Berry Hill")
		return 19;
	// The first session still has a clean history, but reopening now gives the second title.
	if (world.hasUnsavedChanges() || world.savedDraftMatches(registry) || !again.savedDraftMatches(registry))
		return 23;

	final second = started(store, 2, starter, "My World 2", registry);
	if (second == null || !savedAs(second.save(), 2))
		return 20;
	final both = store.list();
	if (both.length != 2 || both[0].title != "Berry Hill" || both[1].title != "My World 2")
		return 21;
	return packageIsValid(2) ? 0 : 22;
}

/** Equal, accented, long, quoted, and emoji names stay names, not files. */
private function namesNeverCollide(store:CreatorWorldStore, starter:Bytes, registry:RuntimeContentRegistry):Int {
	var long = "";
	for (_ in 0...300)
		long += "ñ";
	final names = ["Berry Hill", "El jardín de Íñigo", "🌋 ../world-001 \"casa\"", long];
	for (index in 0...names.length) {
		final number = 3 + index;
		final world = started(store, number, starter, "My World", registry);
		if (world == null || !rename(world, names[index]) || !savedAs(world.save(), number))
			return 30 + index;
		final reopened = opened(store, number, registry);
		if (reopened == null || store.list()[number - 1].title != names[index])
			return 34 + index;
	}
	if (store.list()[0].title != "Berry Hill" || store.list()[2].title != "Berry Hill")
		return 38; // equal names must both stay
	final world = opened(store, 3, registry);
	if (world == null || rename(world, "") || world.hasUnsavedChanges())
		return 39; // an empty name must keep the old name
	return 0;
}

/** A disk that stops halfway keeps both the old file and the draft. */
private function failedWriteKeepsTheOldFile(store:CreatorWorldStore, registry:RuntimeContentRegistry):Int {
	final before = worldBytes(store, 2);
	final world = opened(store, 2, registry);
	if (world == null || !rename(world, "Too big for the disk"))
		return 40;
	final draft = world.workspace().canonicalDraft();
	breakNextWrite();
	final rejected = switch world.save() {
		case CreatorWorldNotWritten(_): true;
		case CreatorWorldSaved(_, _) | CreatorWorldsFull | CreatorWorldUnreadable: false;
	};
	repairWrites();
	if (!rejected)
		return 41;
	if (worldBytes(store, 2).compare(before) != 0)
		return 42;
	if (!world.hasUnsavedChanges() || world.workspace().canonicalDraft().compare(draft) != 0)
		return 43;
	if (!savedAs(world.save(), 2) || store.list()[1].title != "Too big for the disk")
		return 44;
	return 0;
}

/** Editing Evergrove means editing a copy with a plain, editable name. */
private function copyOfAShippedLevel(store:CreatorWorldStore, evergrove:Bytes, registry:RuntimeContentRegistry):Int {
	final world = started(store, 7, evergrove, "My Evergrove", registry);
	if (world == null || !playable(world, registry) || !savedAs(world.save(), 7))
		return 50;
	return store.list()[6].title == "My Evergrove" ? 0 : 51;
}

/**
 * A mistake in a rule must never close a child's world.
 *
 * The new rule talks after the exit, when nobody can read it any more. The editor
 * finds it and can give a hint, but the world still saves, opens, and plays.
 */
private function lostTalkStaysPlayable(store:CreatorWorldStore, evergrove:Bytes, registry:RuntimeContentRegistry):Int {
	final world = opened(store, 7, registry);
	if (world == null)
		return 52;
	final text = world.workspace().canonicalDraft().toString();
	final late = StringTools.replace(text, "rule rule.broken-bridge",
		"rule rule.aaa-late priority 100 repeat\n  when campaign-exit-requested evergrove-west\n  if (always)\n  do dialogue dialogue.nia.again\nend rule\nrule rule.broken-bridge");
	if (late == text)
		return 53;
	switch world.workspace().mutate({baseRevision: world.workspace().revision(), mutation: ApplyText(Bytes.ofString(late))}) {
		case MutationApplied(_, _, _, _, _, _):
		case MutationUnchanged(_, _) | MutationRejected(_, _):
			return 56;
	}
	if (!playable(world, registry) || !savedAs(world.save(), 7))
		return 54;
	final again = opened(store, 7, registry);
	if (firstLostTalkOf(again) != "rule.aaa-late")
		return 57;
	if (again == null || again.workspace().canonicalDraft().toString().indexOf("rule.aaa-late") < 0 || !playable(again, registry))
		return 55;
	return 0;
}

/** Ask as the editor does, and return the rule that its hint names. */
private function firstLostTalkOf(world:Null<CreatorWorldSession>):String {
	if (world == null)
		return "";
	return switch world.workspace().query(InspectPresentationDetails) {
		case PresentationDetailsObserved(_, details):
			final lost = details.lostTalk;
			lost == null ? "" : lost.rule.text();
		case _: "";
	};
}

/** Damaged files stay in place, and other programs cannot lose their version. */
private function damageIsContained(store:CreatorWorldStore, starter:Bytes, registry:RuntimeContentRegistry):Int {
	final noise = Bytes.ofString("not a world");
	if (!wrote("world-008.caxemap", noise) || !wrote(CreatorWorldStore.MANIFEST_NAME, noise))
		return 60;
	final listed = store.list();
	if (listed.length != 8 || listed[7].readable || store.firstFreeNumber() != 9)
		return 61;
	switch CreatorWorldSession.open(store, 8, registry) {
		case CreatorWorldOpenRejected(WorldNeedsRepair(8)):
		case CreatorWorldOpenRejected(_) | CreatorWorldOpened(_):
			return 62;
	}
	// A stale proposal for a used number must not replace the damaged file.
	final next = started(store, 8, starter, "My World 9", registry);
	if (next == null || !savedAs(next.save(), 9) || worldBytes(store, 8).compare(noise) != 0)
		return 63;
	if (!packageIsValid(9))
		return 64; // the damaged package file was not rebuilt
	final aside = folderBytes(CreatorWorldStore.damagedManifestName(1));
	if (aside.compare(noise) != 0)
		return 65;

	// Two open editors on one world: the later save goes to its own number.
	final left = opened(store, 1, registry);
	final right = opened(store, 1, registry);
	if (left == null || right == null || !rename(left, "Left") || !rename(right, "Right"))
		return 66;
	if (!savedAs(left.save(), 1) || !savedAs(right.save(), 10))
		return 67;
	final both = store.list();
	if (both[0].title != "Left" || both[9].title != "Right" || right.worldNumber() != 10)
		return 68;
	return rename(right, "Right again") && savedAs(right.save(), 10) ? 0 : 69;
}

/** A draft that could not be opened again never replaces a good file. */
private function unreadableDraftIsRefused(store:CreatorWorldStore, starter:Bytes, registry:RuntimeContentRegistry):Int {
	final good = worldBytes(store, 1);
	final world = opened(store, 1, registry);
	if (world == null)
		return 100;
	final session = world.workspace();
	final sequence = new ScenarioId("open-door");
	final value = new ScenarioId("value");
	if (!applied(world, PutFlowSequence({id: sequence, parameters: [{id: value, initial: Flag(true)}], actions: []})))
		return 101;
	for (name in ["mi valor", "año", ""])
		switch session.mutate({
			baseRevision: session.revision(),
			mutation: Apply(EditFlowSequenceParameter(sequence, ReplaceFlowParameter(0, {id: new ScenarioId(name), initial: Flag(true)})))
		}) {
			case MutationRejected(InvalidFlowDefinitionName(_), _):
			case _:
				return 102; // the editor accepted a name that no level can contain
		}
	switch session.mutate({
		baseRevision: session.revision(),
		mutation: Apply(EditFlowSequenceParameter(sequence, InsertFlowParameter(1, {id: new ScenarioId("mi valor"), initial: Flag(true)})))
	}) {
		case MutationRejected(InvalidFlowDefinitionName(_), _):
		case _:
			return 103;
	}
	// This command has no name check, so only the save itself can notice.
	if (!applied(world, PutFlowSequence({id: new ScenarioId("mi regla"), parameters: [], actions: []})))
		return 104;
	switch world.save() {
		case CreatorWorldUnreadable:
		case CreatorWorldSaved(_, _) | CreatorWorldsFull | CreatorWorldNotWritten(_):
			return 105;
	}
	if (worldBytes(store, 1).compare(good) != 0 || !world.hasUnsavedChanges())
		return 106;
	// The advice on the screen must work: Undo, then Save.
	switch session.undo() {
		case HistoryApplied(_, _, _, _, _):
		case HistoryRejected(_):
			return 107;
	}
	return savedAs(world.save(), 1) && opened(store, 1, registry) != null ? 0 : 108;
}

/** A file that cannot be read is shown, and a save goes to another number. */
private function unreadableFileStays(store:CreatorWorldStore, registry:RuntimeContentRegistry):Int {
	final world = opened(store, 1, registry);
	if (world == null || !rename(world, "Moved away"))
		return 110;
	final before = worldBytes(store, 1);
	blockRead(1);
	final listed = store.list();
	unblockRead(1, before);
	if (listed.length != 10 || listed[0].number != 1 || listed[0].readable)
		return 111;
	blockRead(1);
	final result = world.save();
	unblockRead(1, before);
	if (!savedAs(result, 11) || world.worldNumber() != 11 || worldBytes(store, 1).compare(before) != 0)
		return 112;
	// Two games chose one free name: the later one must not replace the file.
	switch createPackageFile(USER_FOLDER, CreatorWorldStore.fileName(1), Bytes.ofString("late")) {
		case PackageFileNameTaken:
		case PackageFileReplaced | PackageFileKept(_):
			return 113;
	}
	return worldBytes(store, 1).compare(before) == 0 ? 0 : 114;
}

/** The old file stays complete until a checked new file takes its name. */
private function lyingDiskIsNoticed(store:CreatorWorldStore, registry:RuntimeContentRegistry):Int {
	final world = opened(store, 2, registry);
	if (world == null || !rename(world, "Written twice"))
		return 120;
	final before = worldBytes(store, 2);
	#if (c && caxecraft_posix_hosted)
	setPosixTestFault(WrongByteOnce);
	switch world.save() {
		case CreatorWorldNotWritten(_):
		case CreatorWorldSaved(_, _) | CreatorWorldsFull | CreatorWorldUnreadable:
			return 121;
	}
	if (worldBytes(store, 2).compare(before) != 0 || !world.hasUnsavedChanges())
		return 122;
	// The world is safe, but its package list is not: the result must say both.
	setPosixTestFault(SecondRename);
	switch world.save() {
		case CreatorWorldSaved(2, false):
		case _:
			return 123;
	}
	return rename(world, "Written well") && savedAs(world.save(), 2) ? 0 : 124;
	#else
	// A second name for the same file shows whether its bytes were changed in place.
	final oldFile = USER_FOLDER + "/old-file";
	if (Sys.command("ln", [USER_FOLDER + "/" + CreatorWorldStore.fileName(2), oldFile]) != 0 || !savedAs(world.save(), 2))
		return 125;
	final kept = sys.io.File.getBytes(oldFile).compare(before) == 0;
	FileSystem.deleteFile(oldFile);
	return kept ? 0 : 126;
	#end
}

/** Package files that we did not write are kept one beside the other. */
private function packageFilesAreKept(store:CreatorWorldStore, registry:RuntimeContentRegistry):Int {
	final world = opened(store, 2, registry);
	if (world == null)
		return 130;
	// An earlier step left one damaged package file under the first name.
	final first = folderBytes(CreatorWorldStore.damagedManifestName(1));
	final note = Bytes.ofString("note");
	final receipt = new ContentReceipt("notes.caxemap", note.length, runtimeSha256Hex(note));
	final foreign = writeContentPackageManifest(levelPackageManifest("player:my-worlds", CreatorWorldStore.BASE_PACKAGE_ID,
		CreatorWorldStore.BASE_PACKAGE_VERSION, [receipt]), []);
	if (!wrote(CreatorWorldStore.MANIFEST_NAME, foreign) || !rename(world, "Second list") || !savedAs(world.save(), 2))
		return 131;
	if (first.length == 0
		|| folderBytes(CreatorWorldStore.damagedManifestName(1)).compare(first) != 0
		|| folderBytes(CreatorWorldStore.damagedManifestName(2)).compare(foreign) != 0)
		return 132;
	return packageIsValid(11) ? 0 : 133;
}

/** A folder that moved away is not "full", and it may come back or be new. */
private function movedFolderIsNotFull(store:CreatorWorldStore, starter:Bytes, registry:RuntimeContentRegistry):Int {
	final world = opened(store, 2, registry);
	final fresh = started(store, 12, starter, "New here", registry);
	if (world == null || fresh == null || !rename(world, "Without a folder"))
		return 140;
	final before = worldBytes(store, 2);
	if (!movedFolder("user", "away"))
		return 141;
	if (store.isAvailable() || store.list().length != 0 || store.firstFreeNumber() != null)
		return 142;
	if (!notWritten(world.save()) || !notWritten(fresh.save()) || !world.hasUnsavedChanges() || !fresh.hasUnsavedChanges())
		return 143;
	// Someone makes the folder again. It has the same path, but it is another one.
	if (!movedFolder(SPARE, "user") || !store.isAvailable())
		return 144;
	// The file is gone, so the open world is written again under its own number.
	if (!savedAs(world.save(), 2) || store.list().length != 1 || store.list()[0].title != "Without a folder")
		return 145;
	if (!movedFolder("user", SPARE) || !movedFolder("away", "user"))
		return 146;
	#if (c && caxecraft_posix_hosted)
	// The folder can also be exchanged while one save is at work.
	setPosixTestFault(RootChangedOnce);
	if (!notWritten(fresh.save()) || !fresh.hasUnsavedChanges())
		return 148;
	#end
	return worldBytes(store, 2).compare(before) == 0 && savedAs(fresh.save(), 12) ? 0 : 147;
}

/** A full folder refuses a new world but still saves the old ones. */
private function fullFolder(store:CreatorWorldStore, starter:Bytes, registry:RuntimeContentRegistry):Int {
	final stub = Bytes.ofString("CAXEMAP 1\ntitle literal \"stub\"\n");
	for (number in 13...CreatorWorldStore.MAXIMUM_WORLDS + 1)
		if (!wrote(CreatorWorldStore.fileName(number), stub))
			return 80;
	if (store.firstFreeNumber() != null || store.list().length != CreatorWorldStore.MAXIMUM_WORLDS)
		return 81;
	final extra = started(store, 99, starter, "One too many", registry);
	if (extra == null)
		return 82;
	switch extra.save() {
		case CreatorWorldsFull:
		case CreatorWorldSaved(_, _) | CreatorWorldNotWritten(_) | CreatorWorldUnreadable:
			return 83;
	}
	final old = opened(store, 2, registry);
	return extra.hasUnsavedChanges() && old != null && rename(old, "Still fine") && savedAs(old.save(), 2) ? 0 : 84;
}

/** Start one world, or null when the session rejects it. */
private function started(store:CreatorWorldStore, number:Int, starter:Bytes, title:String, registry:RuntimeContentRegistry):Null<CreatorWorldSession>
	return switch CreatorWorldSession.start(store, number, starter, title, registry) {
		case CreatorWorldOpened(world): world;
		case CreatorWorldOpenRejected(_): null;
	};

/** Open one saved world, or null when the session rejects it. */
private function opened(store:CreatorWorldStore, number:Int, registry:RuntimeContentRegistry):Null<CreatorWorldSession>
	return switch CreatorWorldSession.open(store, number, registry) {
		case CreatorWorldOpened(world): world;
		case CreatorWorldOpenRejected(_): null;
	};

/** Change the world name through the same command as the World Name field. */
private function rename(world:CreatorWorldSession, title:String):Bool
	return switch world.workspace().mutate({baseRevision: world.workspace().revision(), mutation: Apply(SetTitle(ScenarioText.Literal(title)))}) {
		case MutationApplied(_, _, _, _, _, _): true;
		case MutationUnchanged(_, _) | MutationRejected(_, _): false;
	};

/** Apply one editor command, as the panels do. */
private function applied(world:CreatorWorldSession, command:EditorCommand):Bool
	return switch world.workspace().mutate({baseRevision: world.workspace().revision(), mutation: Apply(command)}) {
		case MutationApplied(_, _, _, _, _, _): true;
		case MutationUnchanged(_, _) | MutationRejected(_, _): false;
	};

/** Require the honest answer "not written", never "full". */
private function notWritten(result:CreatorWorldSaveResult):Bool
	return switch result {
		case CreatorWorldNotWritten(_): true;
		case CreatorWorldSaved(_, _) | CreatorWorldsFull | CreatorWorldUnreadable: false;
	};

/** Require one complete save, including the derived package file. */
private function savedAs(result:CreatorWorldSaveResult, expected:Int):Bool
	return switch result {
		case CreatorWorldSaved(number, manifestCurrent): number == expected && manifestCurrent;
		case CreatorWorldsFull | CreatorWorldNotWritten(_) | CreatorWorldUnreadable: false;
	};

/** Enter and leave the ordinary game engine, and require an unchanged draft. */
private function playable(world:CreatorWorldSession, registry:RuntimeContentRegistry):Bool {
	final session = world.workspace();
	final draft = session.canonicalDraft();
	switch session.prepareExternalTestPlay() {
		case ValidationPassed(_):
		case _:
			return false;
	}
	final runtime = new EditorTestPlayRuntime(registry, registry, new ContentGenerationSequence());
	switch runtime.start({
		canonical: draft,
		playerOptions: {
			entityId: EntityId.fromValidatedStorageCode(1),
			initialHealth: MAX_HEALTH,
			aquaticProfile: registry.defaultAquaticProfile()
		}
	}) {
		case EditorTestPlayStarted:
		case EditorTestPlayRejected(_):
			return false;
	}
	final level = runtime.level();
	final valid = level != null && level.session().view().valid;
	return session.beginExternalTestPlay()
		&& valid
		&& runtime.stop()
		&& session.finishExternalTestPlay()
		&& session.canonicalDraft().compare(draft) == 0;
}

/** Load the creator folder through the ordinary verified package reader. */
private function packageIsValid(levels:Int):Bool {
	return switch ContentPackageStore.open(USER_FOLDER, "creator-check", ContentPackageStore.MAXIMUM_PACKAGE_BYTES) {
		case PackageStoreRejected(_): false;
		case PackageStoreOpened(files):
			switch loadContentPackage(files, CreatorWorldStore.MANIFEST_NAME) {
				case ContentPackageReady(value): value.receiptCount() == levels && value.manifest.dependencyCount() == 1;
				case ContentPackageRejected(_): false;
			}
	};
}

/** Place exact bytes as another program would. */
private function wrote(name:String, bytes:Bytes):Bool
	return switch replacePackageFile(USER_FOLDER, name, bytes) {
		case PackageFileReplaced: true;
		case PackageFileKept(_) | PackageFileNameTaken: false;
	};

/** Read one world's exact file bytes, or no bytes after a failure. */
private function worldBytes(store:CreatorWorldStore, number:Int):Bytes
	return folderBytes(CreatorWorldStore.fileName(number));

/** Read one direct child of the user folder, or no bytes after a failure. */
private function folderBytes(name:String):Bytes
	return switch ContentPackageStore.open(USER_FOLDER, "creator-check", ContentPackageStore.MAXIMUM_PACKAGE_BYTES) {
		case PackageStoreOpened(files): bytesOf(files, name);
		case PackageStoreRejected(_): Bytes.alloc(0);
	};

/** Copy one package file, or return no bytes after a failure. */
private function bytesOf(files:ContentPackageStore, path:String):Bytes
	return switch files.read(path) {
		case PackageBytesRead(content): content.bytes.sub(0, content.bytes.length);
		case PackageBytesRejected(_): Bytes.alloc(0);
	};

/** Move one folder below `PARENT`, as a person does in a file manager. */
private function movedFolder(from:String, to:String):Bool {
	#if (c && caxecraft_posix_hosted)
	final root = Bytes.ofString(PARENT + "\x00");
	final inspection = openPosixRoot(root);
	return switch [ContentPackagePath.parse(from), ContentPackagePath.parse(to)] {
		case [PathAccepted(source), PathAccepted(target)]:
			renamePosixSibling(root, inspection.device, inspection.inode, source, target) == PosixOk;
		case _: false;
	};
	#else
	FileSystem.rename(PARENT + "/" + from, PARENT + "/" + to);
	return true;
	#end
}

/** Make the next read of one world fail, although its name is used. */
private function blockRead(number:Int):Void {
	#if (c && caxecraft_posix_hosted)
	setPosixTestFault(ReadOnce);
	#else
	// Eval has no fault seam. A folder with the file's name cannot be read either.
	final path = USER_FOLDER + "/" + CreatorWorldStore.fileName(number);
	FileSystem.deleteFile(path);
	FileSystem.createDirectory(path);
	#end
}

/** Bring the file back on Eval; the native fault clears itself. */
private function unblockRead(number:Int, bytes:Bytes):Void {
	#if !(c && caxecraft_posix_hosted)
	final path = USER_FOLDER + "/" + CreatorWorldStore.fileName(number);
	if (FileSystem.isDirectory(path)) {
		FileSystem.deleteDirectory(path);
		sys.io.File.saveBytes(path, bytes);
	}
	#end
}

/** Make the next write fail like a full disk. */
private function breakNextWrite():Void {
	#if (c && caxecraft_posix_hosted)
	setPosixTestFault(WriteOnce);
	#else
	// Eval has no fault seam. A folder at the stage name also stops the write.
	FileSystem.createDirectory(USER_FOLDER + "/.caxecraft-save.new");
	#end
}

/** Remove the Eval obstacle; the native fault clears itself. */
private function repairWrites():Void {
	#if !(c && caxecraft_posix_hosted)
	FileSystem.deleteDirectory(USER_FOLDER + "/.caxecraft-save.new");
	#end
}
