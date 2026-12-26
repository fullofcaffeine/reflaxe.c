package caxecraft.pilot;

import caxecraft.pilot.PilotCheckpoint.PilotScreenshot;
import caxecraft.domain.Vitals.MAX_HEALTH;
import caxecraft.gameplay.Recovery.BERRY_HEALTH;
import caxecraft.gameplay.Inventory;
import caxecraft.gameplay.InventoryState;
import caxecraft.gameplay.StarterKit.starterStacks;
import caxecraft.pilot.GameInputFrame.GameInputFrames;
import caxecraft.pilot.PilotCheckpoint.PilotCheckpointKind;
import caxecraft.pilot.PilotCatalog.pilotFrameLimit;
import caxecraft.pilot.PilotCatalog.pilotScriptCode;
import caxecraft.pilot.PilotCatalog.pilotStableName;

/** Closed, allocation-free names for deterministic game scripts. */
enum abstract PilotScriptName(Int) to Int {
	var LaunchSmoke = 0;
	var MoveJumpEdit = 1;
	var PauseRecapture = 2;
	var CombatDrop = 3;
	var RecoveryUse = 4;
	var FullInventoryMining = 6;
	var ResizeLayout = 7;
	var AquaticGear = 8;
	var SmoothMotion = 9;
	var EditorShell = 10;
	var CampaignTravel = 11;
	var RuntimeContentJourney = 12;
}

/** One closed semantic action selected for a scripted frame. */
enum abstract PilotAction(Int) to Int {
	var Idle = 0;
	var Quit = 1;
	var Forward = 2;
	var ForwardTurn = 3;
	var ForwardJump = 4;
	var RightLook = 5;
	var Mine = 6;
	var Place = 7;
	var Pause = 8;
	var Capture = 9;
	var SelectNext = 10;
	var Interact = 11;
	var SelectSword = 12;
	var Strike = 13;
	var SelectBerries = 14;
	var EatBerries = 15;
	var ForwardLeft = 16;
	var LookDown = 17;
	var Travel = 18;
	var MenuNext = 19;
	var MenuConfirm = 20;
	var LookLeft = 21;
	var ForwardRise = 22;
	var Rise = 23;
	var Backward = 24;
	var Left = 25;
	var Right = 26;
	var TurnLeft = 27;
	var TurnRight = 28;
	var ForwardDescend = 29;
	var Descend = 30;
	var LookUp = 31;
	var Jump = 32;
	var BackwardJump = 33;
	var LeftJump = 34;
	var RightJump = 35;
	var LeftDescend = 36;
	var RightRise = 37;
	var ToggleCamera = 38;
	var ChangeLanguage = 39;
	var ForwardRun = 40;

	/** Hold the run key alone, as a player does who stands still with Shift held. */
	var Run = 41;

	/** Press the button that starts or ends a flight. */
	var Fly = 42;

	/** Press the letter that asks to close the game. `Quit` never asks. */
	var AskClose = 43;
}

/**
 * Deterministic input scripts with fixed observation points and bounded quit.
 *
 * All operations are static over a small name value. A native pilot therefore
 * adds neither a heap object nor interface dispatch to the game loop.
 */
final class PilotScript {
	public static inline final ABSOLUTE_FRAME_LIMIT:Int = 150;

	/** Stable numeric identity carried by native telemetry without a C string. */
	public static function scriptCode(name:PilotScriptName):Int
		return pilotScriptCode(name);

	/**
	 * Hash every scripted input and initial fixture fact for reproducible reports.
	 *
	 * The value is an identity for test input, not a security digest. Including
	 * the bounded action sequence, viewport requests, health, and complete
	 * inventory means a report cannot silently keep an old identity after one of
	 * those inputs changes.
	 */
	public static function inputHash(name:PilotScriptName):Int {
		var hash = mix(-2128831035, scriptCode(name));
		var frame = 0;
		while (frame < frameLimit(name)) {
			hash = mix(hash, actionCode(actionAt(name, frame)));
			hash = mix(hash, frameDurationMilliseconds(name, frame));
			hash = mix(hash, requestedWindowWidth(name, frame));
			hash = mix(hash, requestedWindowHeight(name, frame));
			frame++;
		}
		hash = mix(hash, initialHealth(name));
		for (stack in starterStacks())
			hash = mix(hash, stack.quantity);
		return mix(hash, fillsBlockStacks(name) ? 1 : 0);
	}

	public static function frameLimit(name:PilotScriptName):Int
		return pilotFrameLimit(name);

	public static function stableName(name:PilotScriptName):String
		return pilotStableName(name);

	public static function actionAt(name:PilotScriptName, frameNumber:Int):PilotAction {
		if (frameNumber >= frameLimit(name) - 1)
			return Quit;
		if (name == LaunchSmoke)
			return Idle;
		if (name == MoveJumpEdit)
			return moveJumpAction(frameNumber);
		if (name == PauseRecapture)
			return pauseAction(frameNumber);
		if (name == CombatDrop)
			return combatAction(frameNumber);
		if (name == RecoveryUse)
			return recoveryAction(frameNumber);
		if (name == AquaticGear) {
			if (frameNumber < 88)
				return ForwardLeft;
			if (frameNumber < 94)
				return LookLeft;
			if (frameNumber < 130)
				return ForwardRise;
			return frameNumber < 146 ? Rise : Idle;
		}
		if (name == SmoothMotion)
			return frameNumber == 8 ? ForwardJump : Forward;
		// Escape ends the first editor test. The application injects a level fault to
		// end the second one, so both ways back to the draft run in the real game.
		if (name == EditorShell)
			return frameNumber == 3 ? Pause : frameNumber == 2 || frameNumber == 5 ? SelectNext : Idle;
		if (name == CampaignTravel)
			return frameNumber == 0 ? Travel : Idle;
		return fullInventoryMiningAction(frameNumber);
	}

	public static function sample(name:PilotScriptName, frameNumber:Int):GameInputFrame {
		final action = actionAt(name, frameNumber);
		return GameInputFrames.make(moveForward(action), moveRight(action), lookYaw(action), lookPitch(action), jumpPressed(action), primaryPressed(action),
			secondaryPressed(action), interactPressed(action), travelPressed(action), pausePressed(action), capturePressed(action), quitPressed(action),
			hotbarSelection(action), hotbarCycle(action), descendHeld(action), menuNextPressed(action), menuConfirmPressed(action), riseHeld(action),
			runHeld(action), flyPressed(action));
	}

	public static inline function moveForward(action:PilotAction):Float
		return action == Backward
			|| action == BackwardJump ? -1.0 : action == Forward || action == ForwardTurn || action == ForwardJump || action == ForwardLeft
			|| action == ForwardRise || action == ForwardDescend || action == ForwardRun ? 1.0 : 0.0;

	public static inline function moveRight(action:PilotAction):Float
		return action == RightLook
			|| action == Right
			|| action == RightJump
			|| action == RightRise ? 1.0 : action == ForwardLeft || action == Left || action == LeftJump || action == LeftDescend ? -1.0 : 0.0;

	public static inline function lookYaw(action:PilotAction):Float
		return action == LookLeft ? 0.25 : action == TurnLeft ? 0.05 : action == ForwardTurn || action == TurnRight ? -0.05 : 0.0;

	public static inline function lookPitch(action:PilotAction):Float
		return action == LookUp ? 0.25 : action == RightLook ? 0.04 : action == LookDown ? -0.25 : action == LookLeft ? -0.08 : 0.0;

	public static inline function jumpPressed(action:PilotAction):Bool
		return action == ForwardJump || action == BackwardJump || action == LeftJump || action == RightJump || action == Jump;

	/** Hold the same upward-swim intent supplied by interactive Space input. */
	public static inline function riseHeld(action:PilotAction):Bool
		return action == ForwardRise || action == RightRise || action == Rise;

	/** Hold the same downward-swim intent supplied by interactive Shift input. */
	public static inline function descendHeld(action:PilotAction):Bool
		return action == ForwardDescend || action == LeftDescend || action == Descend;

	/** Hold the same run intent that interactive Shift gives on dry ground. */
	public static inline function runHeld(action:PilotAction):Bool
		return action == ForwardRun || action == Run;

	/** Request the same question as the interactive letter Q. */
	public static inline function closeAsked(action:PilotAction):Bool
		return action == AskClose;

	/** Request the same start or end of a flight as the interactive letter F. */
	public static inline function flyPressed(action:PilotAction):Bool
		return action == Fly;

	public static inline function primaryPressed(action:PilotAction):Bool
		return action == Mine || action == Strike;

	public static inline function secondaryPressed(action:PilotAction):Bool
		return action == Place || action == EatBerries;

	public static inline function interactPressed(action:PilotAction):Bool
		return action == Interact;

	/** Request the campaign's sole authored way forward. */
	public static inline function travelPressed(action:PilotAction):Bool
		return action == Travel;

	/** Move to the neighboring game mode on the real title-menu path. */
	public static inline function menuNextPressed(action:PilotAction):Bool
		return action == MenuNext;

	/** Confirm the title menu's currently selected game mode. */
	public static inline function menuConfirmPressed(action:PilotAction):Bool
		return action == MenuConfirm;

	public static inline function pausePressed(action:PilotAction):Bool
		return action == Pause;

	public static inline function capturePressed(action:PilotAction):Bool
		return action == Capture;

	/** Request the next menu language, like the letter L. */
	public static inline function changeLanguagePressed(action:PilotAction):Bool
		return action == ChangeLanguage;

	/** Request the same first-/third-person camera transition as interactive F5. */
	public static inline function cameraTogglePressed(action:PilotAction):Bool
		return action == ToggleCamera;

	public static inline function quitPressed(action:PilotAction):Bool
		return action == Quit;

	public static inline function hotbarSelection(action:PilotAction):Int {
		if (action == SelectSword)
			return 4;
		return action == SelectBerries ? 5 : -1;
	}

	public static inline function hotbarCycle(action:PilotAction):Int
		return action == SelectNext ? 1 : 0;

	/** Returns at most one evidence request for a completed frame. */
	public static function checkpoint(name:PilotScriptName, frameNumber:Int):Null<PilotCheckpoint> {
		return switch name {
			case LaunchSmoke:
				frameNumber == 1 ? new PilotCheckpoint("launch.frame-1", CaptureScreenshot, PilotScreenshot.Launch) : null;
			case MoveJumpEdit:
				moveJumpCheckpoint(frameNumber);
			case PauseRecapture:
				pauseCheckpoint(frameNumber);
			case CombatDrop:
				frameNumber == 147 ? new PilotCheckpoint("combat-drop.frame", CaptureScreenshot, PilotScreenshot.Combat) : null;
			case RecoveryUse:
				frameNumber == 2 ? new PilotCheckpoint("recovery-use.frame", CaptureScreenshot, PilotScreenshot.Recovery) : null;
			case FullInventoryMining:
				frameNumber == 5 ? new PilotCheckpoint("full-inventory-mining.frame", CaptureScreenshot, PilotScreenshot.FullInventoryMining) : null;
			case ResizeLayout:
				frameNumber == 3 ? new PilotCheckpoint("resize-layout.frame", CaptureScreenshot, PilotScreenshot.Resize) : null;
			case AquaticGear:
				frameNumber == 146 ? new PilotCheckpoint("aquatic-gear.frame", CaptureScreenshot, PilotScreenshot.AquaticGear) : null;
			case SmoothMotion:
				frameNumber == 10 ? new PilotCheckpoint("smooth-motion.frame", CaptureScreenshot, PilotScreenshot.SmoothMotion) : null;
			case EditorShell:
				editorCheckpoint(frameNumber);
			case CampaignTravel:
				frameNumber == 3 ? new PilotCheckpoint("campaign-travel.frame", CaptureScreenshot, PilotScreenshot.CampaignTravel) : null;
			case _: null;
		};
	}

	/**
	 * Deterministic outer-frame duration used only by native pilots.
	 *
	 * Ordinary pilots retain one exact 50 ms simulation step per frame. The
	 * smooth-motion script deliberately alternates common fast and slow display
	 * intervals; their accumulated time crosses fixed-tick boundaries with a
	 * remainder, giving the real renderer a position between committed states.
	 */
	public static function frameDurationMilliseconds(name:PilotScriptName, frameNumber:Int):Int {
		if (name != SmoothMotion)
			return 50;
		return switch frameNumber {
			case 0 | 1 | 3 | 5 | 7 | 9 | 11: 8;
			case 2 | 6 | 10: 17;
			case 4 | 8: 25;
			case _: 8;
		};
	}

	/**
	 * Requests a logical window width for a presentation test.
	 *
	 * Zero means "keep the current size". The application adapter performs the
	 * actual Raylib call, so this target-neutral script never imports a windowing
	 * API and release builds contain no scripted resize channel.
	 */
	public static inline function requestedWindowWidth(name:PilotScriptName, frameNumber:Int):Int
		return name == ResizeLayout && frameNumber == 1 ? 960 : 0;

	/** Logical height paired with `requestedWindowWidth`. */
	public static inline function requestedWindowHeight(name:PilotScriptName, frameNumber:Int):Int
		return name == ResizeLayout && frameNumber == 1 ? 540 : 0;

	/** Initial fixture health; ordinary and release paths begin at full health. */
	public static inline function initialHealth(name:PilotScriptName):Int
		return name == RecoveryUse ? MAX_HEALTH - BERRY_HEALTH : MAX_HEALTH;

	/**
	 * Initial state owned by a deterministic native pilot, never release play.
	 *
	 * The caller supplies the ordinary starter kit, already resolved through its
	 * content pack. Exact full stacks make rejection paths reproducible. The mining
	 * pilot fills every stack that places terrain, because terrain material is a
	 * world fact, not something an input script should duplicate or guess.
	 */
	public static function initialInventory(name:PilotScriptName, starter:InventoryState):InventoryState
		return fillsBlockStacks(name) ? Inventory.fillPlaceable(starter) : starter;

	/** True for the one pilot that starts with no room for another block. */
	static inline function fillsBlockStacks(name:PilotScriptName):Bool
		return name == FullInventoryMining;

	public static inline function complete(name:PilotScriptName, frameNumber:Int):Bool
		return frameNumber >= frameLimit(name) - 1;

	/** Closed integer spelling used only by the versioned input hash. */
	static function actionCode(action:PilotAction):Int
		return action;

	/** FNV-style 32-bit mix shared by every input field. */
	static inline function mix(hash:Int, value:Int):Int
		return (hash ^ value) * 16777619;

	static function moveJumpAction(frameNumber:Int):PilotAction {
		return switch frameNumber {
			case 0: Forward;
			case 1: ForwardTurn;
			case 2: ForwardJump;
			// Three bounded pitch steps put the ground inside the seven-block
			// interaction ray. The test therefore proves an edit happened instead
			// of merely sending mouse-button input while no block was selected.
			case 3 | 4 | 5: LookDown;
			case 6: Mine;
			case 7: SelectNext;
			case 8: Place;
			case 9: Interact;
			case _: Idle;
		};
	}

	static function pauseAction(frameNumber:Int):PilotAction {
		return switch frameNumber {
			case 1: Pause;
			case 3: Capture;
			case _: Idle;
		};
	}

	/**
	 * Stage one complete fight that a player would recognize.
	 *
	 * The pilot walks to the south meadow and waits there until the Mossling
	 * comes and takes one bite. It then steps back before it strikes. That distance
	 * matters: the game collects a drop within 1.5 blocks at once, before it
	 * can be drawn, and a Mossling must come within 1.4 blocks to bite. The
	 * step back starts a few frames after the bite, because a step taken
	 * during the warning would cancel the bite. The Mossling then rests long
	 * enough for all three strikes. They are five frames apart, one more than
	 * the four-tick sword cooldown. After the third strike the pilot steps
	 * back, turns north, and looks up, so the captured frame shows the berries
	 * on the ground and the sun.
	 */
	static function combatAction(frameNumber:Int):PilotAction {
		if (frameNumber < 56)
			return Backward;
		if (frameNumber < 62)
			return TurnRight;
		if (frameNumber >= 109 && frameNumber < 119)
			return Backward;
		if (frameNumber >= 131 && frameNumber < 140)
			return Backward;
		if (frameNumber >= 140 && frameNumber < 146)
			return TurnLeft;
		return switch frameNumber {
			case 63: SelectSword;
			case 120 | 125 | 130: Strike;
			case 146: LookUp;
			case _: Idle;
		};
	}

	static function recoveryAction(frameNumber:Int):PilotAction {
		return switch frameNumber {
			case 0: SelectBerries;
			case 1: EatBerries;
			case _: Idle;
		};
	}

	static function fullInventoryMiningAction(frameNumber:Int):PilotAction {
		return switch frameNumber {
			case 0: Forward;
			case 1: ForwardTurn;
			case 2: ForwardJump;
			case 3: RightLook;
			case 4: Mine;
			case _: Idle;
		};
	}

	static function moveJumpCheckpoint(frameNumber:Int):Null<PilotCheckpoint> {
		return switch frameNumber {
			case 10: new PilotCheckpoint("move-jump-edit.state", ObserveState);
			case 12: new PilotCheckpoint("move-jump-edit.frame", CaptureScreenshot, PilotScreenshot.Movement);
			case _: null;
		};
	}

	static function pauseCheckpoint(frameNumber:Int):Null<PilotCheckpoint> {
		return switch frameNumber {
			case 2: new PilotCheckpoint("pause-recapture.paused", ObserveState);
			case 4: new PilotCheckpoint("pause-recapture.captured", ObserveState, PilotScreenshot.Pause);
			case _: null;
		};
	}

	/** Keep every editor review image on the same checkpoint timeline as input. */
	static function editorCheckpoint(frameNumber:Int):Null<PilotCheckpoint> {
		return switch frameNumber {
			case 0: new PilotCheckpoint("editor-shell.terrain-prompt", CaptureScreenshot, PilotScreenshot.EditorTerrainPrompt);
			case 5: new PilotCheckpoint("editor-shell.test-play", CaptureScreenshot, PilotScreenshot.EditorTestPlay);
			case 7: new PilotCheckpoint("editor-shell.text", CaptureScreenshot, PilotScreenshot.EditorText);
			case 8: new PilotCheckpoint("editor-shell.assets", CaptureScreenshot, PilotScreenshot.EditorAssets);
			case 9: new PilotCheckpoint("editor-shell.environment", CaptureScreenshot, PilotScreenshot.EditorEnvironment);
			case 10: new PilotCheckpoint("editor-shell.return", CaptureScreenshot, PilotScreenshot.EditorReturn);
			case _: null;
		};
	}
}
