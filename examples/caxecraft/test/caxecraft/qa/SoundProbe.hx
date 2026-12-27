package caxecraft.qa;

import caxecraft.app.ActivePlayableLevel;
import caxecraft.app.ActivePlayableLevel.PlayableLevelCreationResult;
import caxecraft.app.AvailableInteraction.nearestAvailableInteraction;
import caxecraft.app.AvailableInteraction.promptForAvailableInteraction;
import caxecraft.app.InteractionPrompt.InteractionPrompt;
import caxecraft.app.ShortSigns;
import caxecraft.app.ShortSigns.goalSignMustWait;
import caxecraft.audio.GameAudio;
import caxecraft.audio.SoundCueSheet;
import caxecraft.audio.SoundFile.SOUND_HEADER_BYTES;
import caxecraft.audio.SoundFile.acceptsSoundFile;
import caxecraft.audio.SoundFile.soundFileHeader;
import caxecraft.audio.SoundOutput;
import caxecraft.localization.UiTypes.UiMessage;
import caxecraft.content.ContentPackageModel.ContentPackageOpenResult;
import caxecraft.content.ContentPackageModel.ContentPackageReadResult;
import caxecraft.content.ContentPackageModel.LoadedPackageBytes;
import caxecraft.content.ContentPackageStore;
import caxecraft.content.LoadedContentGeneration.ContentGenerationId;
import caxecraft.content.RuntimeContentPack;
import caxecraft.content.RuntimeContentPack.RuntimeContentPackResult;
import caxecraft.content.RuntimeContentPack.RuntimeContentRegistry;
import caxecraft.content.RuntimeLevelLoader.RuntimeLevelLoadResult;
import caxecraft.content.RuntimeLevelLoader.loadRuntimeLevel;
import caxecraft.domain.Aquatics.input as aquaticInput;
import caxecraft.domain.BlockKind;
import caxecraft.domain.CharacterDamagePolicy;
import caxecraft.domain.EntityId;
import caxecraft.domain.Vitals.MAX_HEALTH;
import caxecraft.domain.World;
import caxecraft.gameplay.Inventory;
import caxecraft.gameplay.MiningOutcome;
import caxecraft.scenario.CaxeFlowRuntime.FlowPresentationEvent;
import caxecraft.scenario.ContentId;
import caxecraft.scenario.ScenarioId;
import haxe.io.Bytes;

/**
	Prove the sound rules without a sound device.

	- The real cue sheet is accepted, and a sheet with one mistake is rejected.
	- A cue does not repeat too fast, two copies of a cue and six sounds together are
	  the limit, sound can be turned off, and a missing device or file is harmless.
	- One short play of a real level gives the same trace with sound, without sound,
	  and on a computer without a device. The world, the hotbar, and the player are
	  the trace; the names that a recording output received are the second oracle.

	Eval and generated C run the same steps and print zero or the number of the first
	broken step.
**/
/** First broken step, or zero. The native harness prints it. */
var observed:Int = 0;

/** Run every step. Eval prints the result here. */
function main():Void {
	observed = selfCheck();
	#if !c
	Sys.println(observed);
	#end
}

private inline final SHEET_PATH = "assets/sounds/cues.json";

private function selfCheck():Int {
	final store = switch ContentPackageStore.open(".", "caxecraft-sound", ContentPackageStore.MAXIMUM_PACKAGE_BYTES) {
		case PackageStoreOpened(value): value;
		case PackageStoreRejected(_): return 1;
	};
	final source = readBytes(store, SHEET_PATH);
	final map = readBytes(store, "test/fixtures/caxemap/runtime-level-problem.caxemap");
	final pack = readBytes(store, "packs/caxecraft/base/content.json");
	if (source == null || map == null || pack == null)
		return 2;
	final sheet = accepted(source.bytes.toString());
	if (sheet == null)
		return 3;
	final sheetFailure = checkSheet(source.bytes.toString(), sheet);
	if (sheetFailure != 0)
		return sheetFailure;
	final playbackFailure = checkPlayback(sheet);
	if (playbackFailure != 0)
		return playbackFailure;
	final good = readBytes(store, "assets/sounds/mine.wav");
	if (good == null)
		return 5;
	final fileFailure = checkSoundFile(good.bytes);
	if (fileFailure != 0)
		return fileFailure;
	final signFailure = checkSigns();
	if (signFailure != 0)
		return signFailure;
	final registry = switch RuntimeContentPack.decode(pack.bytes) {
		case RuntimeContentPackReady(value): value;
		case RuntimeContentPackRejected(_): return 4;
	};
	final personFailure = checkGoalBesidePerson(map.bytes, registry);
	if (personFailure != 0)
		return personFailure;
	return checkSameTrace(sheet, map.bytes, registry);
}

/** One changed character in the data must never be accepted by accident. */
private function checkSheet(source:String, sheet:SoundCueSheet):Int {
	if (sheet.masterVolumePercent != 50 || sheet.maximumVoices != 6)
		return 10;
	if (sheet.cueForEffect("caxecraft:berry-pickup") != SoundCue.PickUp || sheet.cueForEffect("caxecraft:unknown") != null)
		return 11;
	final mistakes = [
		new SheetMistake("\"id\": \"mine\"", "\"id\": \"main\""),
		new SheetMistake("\"id\": \"mine\"", "\"id\": \"menu\""),
		new SheetMistake("\"file\": \"sounds/mine.wav\"", "\"file\": \"../mine.wav\""),
		new SheetMistake("\"maximumVoices\": 6", "\"maximumVoices\": 7"),
		new SheetMistake("\"maximumVoices\": 1", "\"maximumVoices\": 3"),
		new SheetMistake("\"cue\": \"pick-up\"", "\"cue\": \"pickup\""),
		new SheetMistake("\"visibleSign\": \"The block appears.\"", "\"visibleSign\": \"\""),
		new SheetMistake("\"attackMilliseconds\": 10", "\"attack\": 10")
	];
	for (index in 0...mistakes.length) {
		final broken = replaceOnce(source, mistakes[index].from, mistakes[index].to);
		if (broken == "")
			return 20 + index;
		if (accepted(broken) != null)
			return 30 + index;
	}
	return 0;
}

/** Check each playback rule with an output that only remembers names. */
private function checkPlayback(sheet:SoundCueSheet):Int {
	final output = new RecordingOutput(true, "");
	final audio = GameAudio.open(sheet, output);
	if (audio.status() != SoundOn || output.master != 50 || output.heard != "")
		return 40;
	// Mine repeats after 80 ms and lasts 140 ms, so two copies overlap at most.
	audio.play(SoundCue.Mine);
	audio.play(SoundCue.Mine);
	if (output.heard != "mine ")
		return 41;
	audio.advance(0.1);
	audio.play(SoundCue.Mine);
	if (output.heard != "mine mine ")
		return 42;
	audio.playEffect(new ContentId("caxecraft:berry-pickup"));
	audio.playEffect(new ContentId("caxecraft:copper-strike"));
	if (output.heard != "mine mine pick-up ")
		return 43;
	// Off means that nothing starts and that the present sound is silent.
	audio.toggle();
	audio.advance(1.0);
	audio.play(SoundCue.Place);
	if (audio.status() != SoundOff || output.master != 0 || output.heard != "mine mine pick-up ")
		return 44;
	audio.toggle();
	audio.play(SoundCue.Place);
	if (audio.status() != SoundOn || output.master != 50 || output.heard != "mine mine pick-up place ")
		return 45;
	audio.close();
	audio.close();
	audio.play(SoundCue.Goal);
	if (output.closes != 1 || output.heard != "mine mine pick-up place ")
		return 46;

	final crowdFailure = checkCrowd();
	if (crowdFailure != 0)
		return crowdFailure;

	// One bad file silences only its own cue.
	final damaged = new RecordingOutput(true, "mine");
	final partial = GameAudio.open(sheet, damaged);
	partial.play(SoundCue.Mine);
	partial.play(SoundCue.Place);
	if (partial.status() != SoundOn || damaged.heard != "place " || damaged.problems != 1)
		return 47;

	final absent = new RecordingOutput(false, "");
	final quiet = GameAudio.open(sheet, absent);
	quiet.play(SoundCue.Goal);
	quiet.toggle();
	quiet.play(SoundCue.Goal);
	quiet.close();
	if (quiet.status() != SoundUnavailable
		|| absent.heard != ""
		|| absent.closes != 0
		|| absent.loads != 0
		|| absent.problems != 1)
		return 48;
	final missing = GameAudio.open(null, new RecordingOutput(true, ""));
	missing.play(SoundCue.Goal);
	missing.playEffect(new ContentId("caxecraft:berry-pickup"));
	missing.close();
	return missing.status() == SoundUnavailable ? 0 : 49;
}

/**
	Only the exact form of the game's own files may reach the sound library.

	The library trusts the header. A rate of one sample per second makes its buffer
	size wrap around, and then it writes outside of the buffer.
**/
private function checkSoundFile(good:Bytes):Int {
	if (!acceptsSoundFile(good))
		return 70;
	// Each entry changes one number of the header: its place and the wrong value.
	final wrongHeaders = [
		new HeaderMistake(0, 0), // no RIFF mark
		new HeaderMistake(4, 1), // wrong length of the whole file
		new HeaderMistake(16, 18), // another format part
		new HeaderMistake(20, 3), // not whole numbers
		new HeaderMistake(22, 2), // two channels
		new HeaderMistake(22, 0), // no channel
		new HeaderMistake(24, 1), // one sample per second
		new HeaderMistake(24, 0),
		new HeaderMistake(28, 1), // bytes per second do not match
		new HeaderMistake(32, 4), // bytes per sample do not match
		new HeaderMistake(34, 8), // eight bits
		new HeaderMistake(36, 0), // no data mark
		new HeaderMistake(40, 0x7fffff) // more data than the file has
	];
	for (index in 0...wrongHeaders.length) {
		final broken = good.sub(0, good.length);
		broken.set(wrongHeaders[index].place, wrongHeaders[index].value & 255);
		broken.set(wrongHeaders[index].place + 1, (wrongHeaders[index].value >> 8) & 255);
		if (acceptsSoundFile(broken))
			return 71 + index;
	}
	if (acceptsSoundFile(good.sub(0, 30)) || acceptsSoundFile(good.sub(0, good.length - 2)) || acceptsSoundFile(Bytes.ofString("hello")))
		return 90;
	// Half a sample at the end: the header agrees with the length, but the length is odd.
	final oddLength = Bytes.alloc(good.length - 1);
	oddLength.blit(0, good, 0, oddLength.length);
	oddLength.blit(0, soundFileHeader(oddLength.length - SOUND_HEADER_BYTES), 0, SOUND_HEADER_BYTES);
	if (acceptsSoundFile(oddLength))
		return 98;
	return acceptsSoundFile(soundFileHeader(0)) || acceptsSoundFile(Bytes.alloc(0)) ? 91 : 0;
}

/**
	Each sign stays until the player had time to read it, and praise never comes late.

	Only a talk and a warning about an enemy can hide the goal sign. The next check,
	`checkGoalBesidePerson`, shows that a prompt such as "E TALK" cannot delay it.
**/
private function checkSigns():Int {
	final signs = new ShortSigns();
	if (signs.answerSign() != null || signs.goalSign(false) != null)
		return 92;
	signs.goalReached();
	// A talk covers the sign, so this time does not count.
	signs.advance(60.0, false, false);
	if (signs.goalSign(false) != UiMessage.GoalReached || signs.answerSign() != null)
		return 93;
	// The answer to the sound key has its own place, so both signs show together.
	signs.soundChanged(SoundOff);
	if (signs.answerSign() != UiMessage.SoundOff || signs.goalSign(false) != UiMessage.GoalReached)
		return 94;
	// A warning about an enemy comes first. The sign keeps its time for a short fight.
	if (signs.goalSign(true) != null)
		return 95;
	signs.advance(4.0, true, true);
	if (signs.answerSign() != null || signs.goalSign(false) != UiMessage.GoalReached)
		return 96;
	signs.advance(4.0, true, false);
	if (signs.goalSign(false) != UiMessage.GoalReached)
		return 96;
	signs.advance(1.0, true, false);
	if (signs.goalSign(false) != null)
		return 97;
	// After a long fight the player works on the next goal, so the sign does not come.
	signs.goalReached();
	signs.advance(5.0, true, true);
	if (signs.goalSign(false) != null)
		return 100;
	// The sign at an exit replaces an older answer and stays a little longer.
	signs.soundChanged(SoundOn);
	signs.exitStaysClosed();
	signs.advance(4.0, true, false);
	if (signs.answerSign() != UiMessage.ExitForAdventure)
		return 101;
	signs.advance(1.0, true, false);
	if (signs.answerSign() != null)
		return 102;
	signs.goalReached();
	signs.exitStaysClosed();
	signs.clear();
	return signs.goalSign(false) == null && signs.answerSign() == null ? 0 : 99;
}

/**
	A goal that the player reaches beside a talking person gets its praise at once.

	The player of a real level stands beside Nia for half a minute, so "E TALK" stays on
	the lower panel, and then walks away. The sign must start in the first frame, stay
	for five seconds without a gap, and never come back. Before, it waited for the
	prompt to go and praised the wrong task.
**/
private function checkGoalBesidePerson(map:Bytes, registry:RuntimeContentRegistry):Int {
	// A warning about an enemy delays the sign beside every prompt. A prompt alone never does.
	for (prompt in [
		InteractionPrompt.NoInteractionPrompt,
		InteractionPrompt.TalkInteractionPrompt,
		InteractionPrompt.UseInteractionPrompt
	]) {
		if (!goalSignMustWait("DANGER", prompt))
			return 110;
		if (goalSignMustWait("", prompt))
			return 111;
	}
	final source = replaceOnce(map.toString(), "player-spawn 1500 1000 3500 0", "player-spawn 7500 1000 8500 0");
	final active = source == "" ? null : openLevel(Bytes.ofString(source), registry);
	if (active == null)
		return 103;
	final frameSeconds = 0.05;
	final framesBesidePerson = 600;
	final session = active.session();
	final signs = new ShortSigns();
	var mustWait = false;
	var signFrames = 0;
	var signEnded = false;
	signs.goalReached();
	for (frame in 0...framesBesidePerson + 200) {
		final leaves = frame >= framesBesidePerson && frame < framesBesidePerson + 60;
		final tick = session.tick({
			intent: aquaticInput(leaves ? 1.0 : 0.0, 0.0, false, false),
			damagePolicy: CharacterDamagePolicy.Survival,
			waterUpdateBudget: 16,
			inventory: Inventory.fromStacks(0, [])
		});
		if (!tick.committed)
			return 104;
		final prompt = promptForAvailableInteraction(nearestAvailableInteraction(session, active.level()));
		// The level must really show the prompt, or this check proves nothing.
		if (frame < framesBesidePerson && prompt != InteractionPrompt.TalkInteractionPrompt)
			return 105;
		// The application also counts the time of a frame first and then draws the signs.
		if (frame > 0)
			signs.advance(frameSeconds, true, mustWait);
		mustWait = goalSignMustWait("", prompt);
		if (signs.goalSign(mustWait) == null) {
			if (frame == 0)
				return 106;
			signEnded = true;
		} else if (signEnded)
			return 107;
		else
			signFrames++;
	}
	if (promptForAvailableInteraction(nearestAvailableInteraction(session, active.level())) != InteractionPrompt.NoInteractionPrompt)
		return 108;
	// Five seconds are one hundred frames. Sums of 0.05 can end one frame early or late.
	return signFrames >= 99 && signFrames <= 101 ? 0 : 109;
}

/** Long sounds show the two limits that the short game sounds rarely reach. */
private function checkCrowd():Int {
	final long = accepted(longSheet());
	if (long == null)
		return 50;
	final output = new RecordingOutput(true, "");
	final audio = GameAudio.open(long, output);
	for (_ in 0...3) {
		for (cue in [SoundCue.Mine, SoundCue.Place, SoundCue.Menu, SoundCue.Goal])
			audio.play(cue);
		audio.advance(0.05);
	}
	// The second round stops at six sounds. The third round starts nothing.
	return output.heard == "mine place menu goal mine place " ? 0 : 51;
}

/** A complete small sheet whose every sound lasts two seconds. */
private function longSheet():String {
	var cues = "";
	for (id in ["goal", "menu", "mine", "pick-up", "place"])
		cues += (cues == "" ? "" : ",")
			+ '{"id":"$id","visibleSign":"test","file":"sounds/$id.wav","volumePercent":100,"repeatMilliseconds":40,'
			+ '"maximumVoices":2,"recipe":{"milliseconds":2000,"startHertz":200,"endHertz":200,"tone":256,"noise":0,"brightness":256,'
			+ '"attackMilliseconds":5,"peak":1000}}';
	return '{"schemaVersion":1,"masterVolumePercent":50,"maximumVoices":6,"cues":[$cues],"effects":[]}';
}

/** Play the same steps three times; only the recorded sounds can differ. */
private function checkSameTrace(sheet:SoundCueSheet, map:Bytes, registry:RuntimeContentRegistry):Int {
	final audible = new RecordingOutput(true, "");
	final withSound = playLevel(GameAudio.open(sheet, audible), map, registry);
	final mutedOutput = new RecordingOutput(true, "");
	final mutedAudio = GameAudio.open(sheet, mutedOutput);
	mutedAudio.toggle();
	final muted = playLevel(mutedAudio, map, registry);
	final absent = new RecordingOutput(false, "");
	final withoutDevice = playLevel(GameAudio.open(sheet, absent), map, registry);
	if (withSound == "")
		return 60;
	if (audible.heard != "mine place pick-up ")
		return 61;
	if (mutedOutput.heard != "" || absent.heard != "")
		return 62;
	if (muted != withSound)
		return 63;
	return withoutDevice == withSound ? 0 : 64;
}

/** Load one level as the application does, or return null when a step rejects it. */
private function openLevel(map:Bytes, registry:RuntimeContentRegistry):Null<ActivePlayableLevel> {
	final candidate = switch loadRuntimeLevel(InMemoryBytes(map, "sound", "test/sound.caxemap"), ContentGenerationId.fromSequence(1), registry, registry, {
		entityId: EntityId.fromValidatedStorageCode(1),
		initialHealth: MAX_HEALTH,
		aquaticProfile: registry.defaultAquaticProfile()
	}) {
		case RuntimeLevelReady(value): value;
		case RuntimeLevelRejected(_): return null;
	};
	return switch ActivePlayableLevel.create(candidate) {
		case PlayableLevelCreated(value): value;
		case PlayableLevelCreationRejected(_): null;
	};
}

/** Mine, build, and pick up as the application does. An empty trace means a broken step. */
private function playLevel(audio:GameAudio, map:Bytes, registry:RuntimeContentRegistry):String {
	final active = openLevel(map, registry);
	if (active == null)
		return "";
	final session = active.session();
	final sand = registry.itemDroppedByBlock(Sand);
	final bread = registry.itemDefinitionAt(active.level().loadedItemAt(0).storageCode);
	final block = World.coord(3, 1, 3);
	if (sand == null || bread == null || !session.replaceTerrainDuringLoad(block, Sand))
		return "";
	var hotbar = Inventory.fromStacks(0, []);
	var trace = "";
	for (frame in 0...30) {
		audio.advance(0.05);
		if (frame == 3) {
			final mined = session.mineTerrain(block, hotbar, sand);
			hotbar = mined.inventory;
			if (mined.outcome == MiningOutcome.Collected)
				audio.play(SoundCue.Mine);
		}
		if (frame == 8 && session.placeTerrain(block, Sand, sand.id)) {
			hotbar = Inventory.consumeSelected(hotbar);
			audio.play(SoundCue.Place);
		}
		if (frame == 12) {
			final found = session.collectAuthoredInventoryItem(0, hotbar, bread, 1);
			hotbar = found.inventory;
			if (found.collected > 0)
				audio.play(SoundCue.PickUp);
		}
		if (frame == 2 && !session.interactWithStatefulObject(new ScenarioId("note.door")))
			return "";
		final tick = session.tick({
			intent: aquaticInput(frame < 20 ? 1.0 : 0.0, 0.0, frame == 5, false),
			damagePolicy: CharacterDamagePolicy.Survival,
			waterUpdateBudget: 16,
			inventory: hotbar
		});
		hotbar = tick.inventory;
		final flow = tick.flow;
		if (flow != null)
			for (event in flow.presentation)
				switch event {
					case FlowPresentationEvent.EffectRequested(effect, _):
						audio.playEffect(effect);
					case _:
				}
		final body = tick.character.body;
		final health = tick.character.vitals.health;
		final sandHeld = Inventory.countItem(hotbar, sand.id);
		final breadHeld = Inventory.countItem(hotbar, bread.id);
		trace += Std.string(Std.int(body.x * 1000.0)) + "," + Std.string(Std.int(body.y * 1000.0)) + "," + Std.string(Std.int(body.z * 1000.0)) + ","
			+ Std.string(health) + "," + Std.string(sandHeld) + "," + Std.string(breadHeld) + "," + Std.string(session.view().completedTicks) + ";";
		if (!tick.committed)
			return "";
	}
	audio.close();
	return trace;
}

private function accepted(source:String):Null<SoundCueSheet>
	return switch SoundCueSheet.read(Bytes.ofString(source)) {
		case SoundCueSheetReady(sheet): sheet;
		case SoundCueSheetRejected(_): null;
	};

/** The caller gets the owner of the bytes, so they stay valid while it uses them. */
private function readBytes(store:ContentPackageStore, path:String):Null<LoadedPackageBytes>
	return switch store.read(path) {
		case PackageBytesRead(content): content;
		case PackageBytesRejected(_): null;
	};

/** Change the first match. An empty result means that the real sheet changed its spelling. */
private function replaceOnce(source:String, from:String, to:String):String {
	final at = source.indexOf(from);
	return at < 0 ? "" : source.substring(0, at) + to + source.substring(at + from.length);
}

/** One wrong edit of the real cue sheet. */
private final class SheetMistake {
	public final from:String;
	public final to:String;

	public function new(from:String, to:String) {
		this.from = from;
		this.to = to;
	}
}

/** One wrong number at one place of the file header. */
private final class HeaderMistake {
	public final place:Int;
	public final value:Int;

	public function new(place:Int, value:Int) {
		this.place = place;
		this.value = value;
	}
}

/** A test device that remembers what it was told and can refuse to open or load. */
private final class RecordingOutput implements SoundOutput {
	/** Cue names in start order, each with one space after it. */
	public var heard:String = "";

	public var master:Int = -1;
	public var closes:Int = 0;
	public var loads:Int = 0;
	public var problems:Int = 0;

	final present:Bool;
	final damagedCue:String;
	final names:Array<String> = [];

	public function new(present:Bool, damagedCue:String) {
		this.present = present;
		this.damagedCue = damagedCue;
	}

	public function open():Bool
		return present;

	public function load(cue:String, file:String, volumePercent:Int):Bool {
		loads++;
		if (cue == damagedCue || file.length == 0 || volumePercent <= 0)
			return false;
		names.push(cue);
		return true;
	}

	public function start(voice:Int):Void
		heard += names[voice] + " ";

	public function setMasterVolume(percent:Int):Void
		master = percent;

	public function report(problem:String):Void
		problems++;

	public function close():Void
		closes++;
}
