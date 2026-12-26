package caxecraft.qa;

import caxecraft.app.AgentWorldProjection.horizontalDistanceSquaredMilliBlocks;
import caxecraft.qa.AgentTerrainChecks.checkAgentTerrain;
import caxecraft.pilot.GameInputFrame;
import caxecraft.pilot.GameInputFrame.GameInputFrames;
import caxecraft.pilot.GameInputSource;
import caxecraft.pilot.PilotCheckpoint.PilotCheckpointKind;
import caxecraft.pilot.PilotCatalog.PilotExecutionKind;
import caxecraft.pilot.PilotCatalog.allPilotMetadata;
import caxecraft.pilot.PilotCapturePlan.pilotScreenshotAt;
import caxecraft.pilot.PilotCapturePlan.pilotScreenshotIsReview;
import caxecraft.pilot.PilotCheckpoint.PilotScreenshot;
import caxecraft.pilot.PilotScript;
import caxecraft.pilot.PilotScript.PilotScriptName;
import caxecraft.gameplay.Inventory;
import caxecraft.gameplay.StarterKit.starterInventory;
import caxecraft.qa.FocusedContentFixture.FocusedContentRegistry;

/** Focused acceptance proof for the target-neutral game-pilot contract. */
final class PilotProbe {
	static function main():Void {
		var scripts = 0;
		var sampledFrames = 0;
		var checkpoints = 0;

		final seenScripts:Map<Int, Bool> = [];
		for (metadata in allPilotMetadata()) {
			if (metadata.execution != PilotExecutionKind.Compiled || seenScripts.exists(metadata.scriptCode))
				continue;
			seenScripts.set(metadata.scriptCode, true);
			scripts++;
			sampledFrames += checkBounded(metadata.script);
		}
		checkpoints += checkLaunch();
		checkpoints += checkMovement();
		checkpoints += checkPause();
		checkpoints += checkCombat();
		checkpoints += checkRecovery();
		checkpoints += checkFullInventoryMining();
		checkpoints += checkResize();
		checkpoints += checkAquaticGear();
		checkpoints += checkSmoothMotion();
		checkpoints += checkEditorShell();
		checkpoints += checkCampaignTravel();
		checkpoints += checkCapturePlan();
		checkpoints += checkAgentDistance();
		checkpoints += checkAgentTerrain();
		checkSharedInterface();

		Sys.println('caxecraft-pilot: $scripts compiled scripts, $sampledFrames deterministic frames, $checkpoints checkpoints; bounded quit and shared input interface');
	}

	static function checkBounded(name:PilotScriptName):Int {
		final stableName = PilotScript.stableName(name);
		final expectedLimit = PilotScript.frameLimit(name);
		require(PilotScript.frameLimit(name) <= PilotScript.ABSOLUTE_FRAME_LIMIT, '$stableName exceeded the absolute limit');
		var frame = 0;
		while (frame < expectedLimit + 3) {
			final first = PilotScript.sample(name, frame);
			final second = PilotScript.sample(name, frame);
			require(GameInputFrames.same(first, second), '$stableName changed while sampling frame $frame twice');
			if (frame < expectedLimit - 1)
				require(!first.quitPressed && !PilotScript.complete(name, frame), '$stableName quit before its declared limit');
			else
				require(first.quitPressed && PilotScript.complete(name, frame), '$stableName did not remain safely quit');
			frame++;
		}
		return expectedLimit;
	}

	static function checkLaunch():Int {
		final name = PilotScriptName.LaunchSmoke;
		require(PilotScript.stableName(name) == "launch-smoke", "launch script lost its stable name");
		final checkpoint = PilotScript.checkpoint(name, 1);
		require(checkpoint != null && checkpoint.label == "launch.frame-1", "launch screenshot checkpoint changed");
		require(checkpoint != null && checkpoint.kind == CaptureScreenshot, "launch checkpoint stopped requesting a screenshot");
		require(PilotScript.checkpoint(name, 0) == null
			&& PilotScript.checkpoint(name, 2) == null, "launch script added an unexpected checkpoint");
		return 1;
	}

	static function checkMovement():Int {
		final name = PilotScriptName.MoveJumpEdit;
		require(PilotScript.sample(name, 0).moveForward == 1.0, "movement script lost forward input");
		require(PilotScript.sample(name, 1).lookYaw == -0.05, "movement script lost look input");
		require(PilotScript.sample(name, 2).jumpPressed, "movement script lost jump input");
		require(PilotScript.sample(name, 3).lookPitch == -0.25
			&& PilotScript.sample(name, 4).lookPitch == -0.25
			&& PilotScript.sample(name, 5).lookPitch == -0.25,
			"movement script lost its bounded ground aim");
		require(PilotScript.sample(name, 6).primaryPressed, "movement script lost its primary world action");
		require(PilotScript.sample(name, 7).hotbarCycle == 1, "movement script lost hotbar input");
		require(PilotScript.sample(name, 8).secondaryPressed, "movement script lost its secondary world action");
		require(PilotScript.sample(name, 9).interactPressed, "movement script lost guide interaction input");
		final state = PilotScript.checkpoint(name, 10);
		final screenshot = PilotScript.checkpoint(name, 12);
		require(state != null && state.kind == ObserveState && state.label == "move-jump-edit.state", "movement state checkpoint changed");
		require(screenshot != null && screenshot.kind == CaptureScreenshot && screenshot.label == "move-jump-edit.frame",
			"movement screenshot checkpoint changed");
		return 2;
	}

	static function checkPause():Int {
		final name = PilotScriptName.PauseRecapture;
		require(PilotScript.sample(name, 1).pausePressed, "pause script lost its pause action");
		require(PilotScript.sample(name, 3).capturePressed
			&& !PilotScript.sample(name, 3).primaryPressed, "recapture became a world action");
		final paused = PilotScript.checkpoint(name, 2);
		final captured = PilotScript.checkpoint(name, 4);
		require(paused != null && paused.kind == ObserveState && paused.label == "pause-recapture.paused", "paused checkpoint changed");
		require(captured != null
			&& captured.kind == ObserveState
			&& captured.label == "pause-recapture.captured", "recaptured checkpoint changed");
		return 2;
	}

	static function checkCombat():Int {
		final name = PilotScriptName.CombatDrop;
		require(PilotScript.sample(name, 63).hotbarSelection == 4, "combat script lost semantic sword selection");
		require(PilotScript.sample(name, 120).primaryPressed
			&& PilotScript.sample(name, 125).primaryPressed
			&& PilotScript.sample(name, 130).primaryPressed,
			"combat script lost its three fixed-step strikes");
		require(!PilotScript.sample(name, 121).primaryPressed, "combat script stopped respecting the sword cooldown");
		require(PilotScript.sample(name, 57).lookYaw < 0.0, "combat script no longer turns to face the Mossling");
		// A drop within 1.5 blocks is collected before it can be drawn.
		require(PilotScript.sample(name, 118).moveForward < 0.0, "combat script no longer steps out of pickup range before it strikes");
		final screenshot = PilotScript.checkpoint(name, 147);
		require(screenshot != null && screenshot.kind == CaptureScreenshot && screenshot.label == "combat-drop.frame",
			"combat drop screenshot checkpoint changed");
		return 1;
	}

	static function checkRecovery():Int {
		final name = PilotScriptName.RecoveryUse;
		require(PilotScript.initialHealth(name) == 4, "recovery fixture no longer starts one heart below full");
		require(PilotScript.sample(name, 0).hotbarSelection == 5, "recovery script lost semantic berry selection");
		require(PilotScript.sample(name, 1).secondaryPressed && !PilotScript.sample(name, 1).primaryPressed,
			"recovery script lost its selected-item use action");
		final screenshot = PilotScript.checkpoint(name, 2);
		require(screenshot != null && screenshot.kind == CaptureScreenshot && screenshot.label == "recovery-use.frame",
			"recovery screenshot checkpoint changed");
		return 1;
	}

	static function checkFullInventoryMining():Int {
		final name = PilotScriptName.FullInventoryMining;
		final inventory = PilotScript.initialInventory(name, starterInventory(new FocusedContentRegistry()));
		require(Inventory.countAt(inventory, 0) == 64
			&& Inventory.countAt(inventory, 1) == 64
			&& Inventory.countAt(inventory, 2) == 64
			&& Inventory.countAt(inventory, 5) == 6,
			"full-mining fixture lost its exact block-stack caps");
		require(PilotScript.sample(name, 0).moveForward == 1.0
			&& PilotScript.sample(name, 2).jumpPressed
			&& PilotScript.sample(name, 4).primaryPressed,
			"full-mining script lost its approach or mining action");
		final screenshot = PilotScript.checkpoint(name, 5);
		require(screenshot != null && screenshot.kind == CaptureScreenshot && screenshot.label == "full-inventory-mining.frame",
			"full-mining screenshot checkpoint changed");
		return 1;
	}

	static function checkResize():Int {
		final name = PilotScriptName.ResizeLayout;
		require(PilotScript.stableName(name) == "resize-layout", "resize script lost its stable name");
		require(PilotScript.requestedWindowWidth(name, 0) == 0
			&& PilotScript.requestedWindowHeight(name, 0) == 0, "resize script changed the initial window");
		require(PilotScript.requestedWindowWidth(name, 1) == 960 && PilotScript.requestedWindowHeight(name, 1) == 540,
			"resize script lost its logical viewport request");
		require(PilotScript.requestedWindowWidth(name, 2) == 0 && PilotScript.requestedWindowHeight(name, 2) == 0,
			"resize script repeated its one-shot request");
		final screenshot = PilotScript.checkpoint(name, 3);
		require(screenshot != null && screenshot.kind == CaptureScreenshot && screenshot.label == "resize-layout.frame",
			"resize screenshot checkpoint changed");
		return 1;
	}

	static function checkAquaticGear():Int {
		final name = PilotScriptName.AquaticGear;
		require(PilotScript.stableName(name) == "aquatic-gear", "aquatic gear script lost its stable name");
		require(PilotScript.sample(name, 0).moveForward == 1.0 && PilotScript.sample(name, 0).moveRight == -1.0,
			"aquatic gear script lost its approach to the stream");
		require(PilotScript.sample(name, 88).lookYaw > 0.0
			&& PilotScript.sample(name, 93).lookYaw > 0.0
			&& PilotScript.sample(name, 88).lookPitch < 0.0,
			"aquatic gear script lost its real-camera turn toward the bank");
		require(!PilotScript.sample(name, 94).primaryPressed, "aquatic gear script must swim without mining the bank");
		require(PilotScript.sample(name, 95).riseHeld
			&& PilotScript.sample(name, 95).moveForward == 1.0, "aquatic gear script lost its moving bank exit");
		require(PilotScript.sample(name, 130).riseHeld
			&& PilotScript.sample(name, 130).moveForward == 0.0, "aquatic gear script lost its held-rise finish");
		require(PilotScript.sample(name, 146).moveForward == 0.0 && !PilotScript.sample(name, 146).riseHeld,
			"aquatic gear script did not stop for its evidence frame");
		final screenshot = PilotScript.checkpoint(name, 146);
		require(screenshot != null && screenshot.kind == CaptureScreenshot && screenshot.label == "aquatic-gear.frame",
			"aquatic gear screenshot checkpoint changed");
		return 1;
	}

	static function checkSmoothMotion():Int {
		final name = PilotScriptName.SmoothMotion;
		require(PilotScript.stableName(name) == "smooth-motion", "smooth-motion script lost its stable name");
		require(PilotScript.sample(name, 0).moveForward == 1.0 && PilotScript.sample(name, 10).moveForward == 1.0,
			"smooth-motion script lost ordinary forward input");
		require(PilotScript.sample(name, 8).jumpPressed, "smooth-motion script lost its fixed-boundary jump input");
		require(PilotScript.frameDurationMilliseconds(name, 0) == 8
			&& PilotScript.frameDurationMilliseconds(name, 2) == 17
			&& PilotScript.frameDurationMilliseconds(name, 4) == 25
			&& PilotScript.frameDurationMilliseconds(PilotScriptName.MoveJumpEdit, 0) == 50,
			"smooth-motion cadence or ordinary one-tick cadence changed");
		final screenshot = PilotScript.checkpoint(name, 10);
		require(screenshot != null && screenshot.kind == CaptureScreenshot && screenshot.label == "smooth-motion.frame",
			"smooth-motion screenshot checkpoint changed");
		return 1;
	}

	static function checkEditorShell():Int {
		final name = PilotScriptName.EditorShell;
		require(PilotScript.stableName(name) == "editor-shell", "editor-shell script lost its stable name");
		final first = PilotScript.sample(name, 0);
		require(first.moveForward == 0.0 && first.moveRight == 0.0 && !first.primaryPressed && !first.secondaryPressed,
			"editor-shell script must remain idle while the native editor draws");
		require(PilotScript.sample(name, 2).hotbarCycle == 1
			&& PilotScript.sample(name, 3).pausePressed
			&& PilotScript.sample(name, 5).hotbarCycle == 1
			&& !PilotScript.sample(name, 6).pausePressed,
			"editor-shell script must change two test runs and leave the second stop to the injected fault");
		final expectedLabels = [
			"editor-shell.terrain-prompt",
			"editor-shell.test-play",
			"editor-shell.text",
			"editor-shell.assets",
			"editor-shell.environment",
			"editor-shell.return"
		];
		final expectedFrames = [0, 5, 7, 8, 9, 10];
		for (index in 0...expectedFrames.length) {
			final screenshot = PilotScript.checkpoint(name, expectedFrames[index]);
			require(screenshot != null && screenshot.kind == CaptureScreenshot && screenshot.label == expectedLabels[index],
				'editor-shell checkpoint changed at frame ${expectedFrames[index]}');
		}
		return expectedFrames.length;
	}

	/** Prove the app-facing capture plan derives from the canonical checkpoints. */
	static function checkCapturePlan():Int {
		require(pilotScreenshotAt(PilotScriptName.LaunchSmoke, 1) == PilotScreenshot.Launch, "launch checkpoint lost its native capture plan");
		require(pilotScreenshotAt(PilotScriptName.MoveJumpEdit, 10) == null, "state-only movement checkpoint unexpectedly requested a screenshot");
		require(pilotScreenshotAt(PilotScriptName.PauseRecapture, 4) == PilotScreenshot.Pause, "pause checkpoint lost its native capture plan");
		require(pilotScreenshotAt(PilotScriptName.EditorShell, 9) == PilotScreenshot.EditorEnvironment,
			"editor environment checkpoint lost its native capture plan");
		require(pilotScreenshotIsReview(PilotScreenshot.EditorEnvironment)
			&& !pilotScreenshotIsReview(PilotScreenshot.EditorAssets)
			&& !pilotScreenshotIsReview(PilotScreenshot.EditorReturn),
			"editor capture review ownership changed");
		return 5;
	}

	static function checkCampaignTravel():Int {
		final name = PilotScriptName.CampaignTravel;
		require(PilotScript.stableName(name) == "campaign-travel", "campaign travel script lost its stable name");
		require(PilotScript.sample(name, 0).travelPressed && !PilotScript.sample(name, 0).interactPressed,
			"campaign travel stopped being distinct from local interaction");
		require(!PilotScript.sample(name, 1).travelPressed, "campaign travel repeated its one-shot request");
		final screenshot = PilotScript.checkpoint(name, 3);
		require(screenshot != null && screenshot.kind == CaptureScreenshot && screenshot.label == "campaign-travel.frame",
			"campaign travel screenshot checkpoint changed");
		return 1;
	}

	/** Protect distance order across the complete finite world. */
	static function checkAgentDistance():Int {
		final nearby = horizontalDistanceSquaredMilliBlocks(0.0, 0.0, 12.0, 0.0);
		final far = horizontalDistanceSquaredMilliBlocks(0.0, 0.0, 63.0, 0.0);
		final farther = horizontalDistanceSquaredMilliBlocks(0.0, 0.0, 63.0, 31.0);
		require(nearby == 144000000, "agent distance changed at the nearby boundary");
		require(far > nearby && farther > far, "agent distance wrapped or lost world-scale order");
		return 1;
	}

	static function checkSharedInterface():Void {
		final realLike:GameInputSource = new FixedInputSource();
		require(realLike.sample(12).moveRight == -1.0, "real-input-shaped adapter did not satisfy the shared interface");
		require(!PilotScript.sample(PilotScriptName.LaunchSmoke, 0).quitPressed, "pilot did not produce shared input values");
		require(GameInputFrames.make(0.0, 0.0, 0.0, 0.0, false, false, false, false, false, false, false, false, -1, 0, false, false, false, true).riseHeld,
			"shared input cannot represent held swim-rise separately from a one-shot land jump");
	}

	static inline function require(condition:Bool, message:String):Void {
		if (!condition)
			throw message;
	}
}

/** Test double with the same shape a future Raylib input adapter will use. */
private final class FixedInputSource implements GameInputSource {
	public function new() {}

	public function sample(_frameNumber:Int):GameInputFrame {
		return GameInputFrames.move(0.0, -1.0, 0.0, 0.0, false);
	}
}
