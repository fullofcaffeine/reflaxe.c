package caxecraft.app;

#if c
#if caxecraft_observe_terrain
import caxecraft.benchmark.IntervalObserver;
import caxecraft.benchmark.TerrainIntervalEvidence.TerrainIntervalPhase;
import caxecraft.benchmark.TerrainIntervalEvidence.writeTerrainIntervalSnapshot;
#end
import caxecraft.audio.SoundCueSheet.SoundCue;
import caxecraft.content.ActiveRuntimeContent;
import caxecraft.app.AvailableInteraction.AvailableInteractionTarget;
import caxecraft.app.AvailableInteraction.nearestAvailableInteraction;
import caxecraft.app.AvailableInteraction.promptForAvailableInteraction;
import caxecraft.app.AvailableInteraction.usableObjectName;
import caxecraft.app.ActivePlayableLevel.PlayableLevelCreationResult;
import caxecraft.app.ActivePlayableLevel.PlayableLevelPublicationResult;
import caxecraft.app.ActivePlayableLevel.PlayableLevelStageResult;
import caxecraft.app.ActivePlayableLevel.PlayableLevelView;
import caxecraft.app.ActivePlayableLevel.StagedPlayableLevel;
import caxecraft.app.CampaignPortal.CampaignPortalPreloadResult;
import caxecraft.app.CampaignPortal.PreparedCampaignPortal;
import caxecraft.app.CampaignPortal.preloadCampaignPortal as preloadPortal;
import caxecraft.content.CampaignManifest.CampaignLevel;
import caxecraft.content.CampaignManifest.CampaignManifest;
import caxecraft.content.CampaignRuntime.CampaignLevelLoadError;
import caxecraft.content.CampaignRuntime.CampaignLevelLoadResult;
import caxecraft.content.CampaignRuntime.CampaignPackageLoadError;
import caxecraft.content.CampaignRuntime.CampaignPackageLoadResult;
import caxecraft.content.CampaignRuntime.loadCampaignLevel;
import caxecraft.content.CampaignRuntime.loadCampaignManifest;
import caxecraft.content.ContentPackageModel.ContentPackageOpenResult;
import caxecraft.content.ContentPackageStore;
import caxecraft.content.ContentGenerationSequence;
import caxecraft.content.ResolvedLevelPlan.LevelPlayerOptions;
import caxecraft.content.RuntimeContentGeneration.RuntimeContentLoadResult;
import caxecraft.content.RuntimeContentGeneration.loadRuntimeContent;
import caxecraft.content.CreatorWorldFolder.openCreatorWorldFolder;
import caxecraft.app.AppScreen;
import caxecraft.app.AppScreen.acceptsCampaignExit;
import caxecraft.app.AppScreen.beginLoading;
import caxecraft.app.AppScreen.capturesPointer as screenCapturesPointer;
import caxecraft.app.AppScreen.closeCampaignSelection;
import caxecraft.app.AppScreen.closeEditor;
import caxecraft.app.AppScreen.beginEditorTestPlay;
import caxecraft.app.AppScreen.finishEditorTestPlay;
import caxecraft.app.AppScreen.levelFaultClosesGame;
import caxecraft.app.AppScreen.initialScreen;
import caxecraft.app.AppScreen.finishLoading;
import caxecraft.app.AppScreen.isPlaying as screenIsPlaying;
import caxecraft.app.AppScreen.closeMyWorlds;
import caxecraft.app.AppScreen.openEditor;
#if caxecraft_pilot_editor_shell
import caxecraft.app.AppScreen.openMyWorlds;
#end
#if !caxecraft_pilot
import caxecraft.app.AppScreen.quitKeyCloses;
#end
import caxecraft.app.AppScreen.showsMyWorlds as screenShowsMyWorlds;
import caxecraft.app.AppScreen.pausesSimulation as screenPausesSimulation;
import caxecraft.app.AppScreen.showsEditor as screenShowsEditor;
import caxecraft.app.AppScreen.showsLoading as screenShowsLoading;
import caxecraft.app.AppScreen.showsCampaignSelection as screenShowsCampaignSelection;
import caxecraft.app.AppScreen.showsTitle as screenShowsTitle;
import caxecraft.app.AppScreen.startSelectedCampaign;
import caxecraft.app.AppScreen.togglesSound;
import caxecraft.app.AppScreen.stopsEditorTestPlay;
import caxecraft.app.AppScreen.AppPointerDirective;
import caxecraft.app.AppScreen.advancePlayScreenFrame;
import caxecraft.app.MyWorldsScreen.MyWorldsAction;
import caxecraft.app.TitleMenuFlow.advanceTitleMenuFrame;
import caxecraft.app.TitleMenuFlow.titleMenuChanged;
import caxecraft.app.AppScreen.leavePausedLevel;
import caxecraft.app.LevelProblem;
import caxecraft.app.LevelProblem.CampaignExitResolution;
import caxecraft.app.LevelProblem.LevelProblemBoard;
import caxecraft.app.LevelProblem.LevelProblemReader;
import caxecraft.app.ChoiceButton.choiceButtonAt;
import caxecraft.app.ChoiceButtons.drawPauseButtons;
import caxecraft.app.ChoiceButtons.drawQuestion;
import caxecraft.app.PauseMenu;
import caxecraft.app.PauseMenu.UnsavedBuilding;
import caxecraft.app.PauseMenu.closingQuestion;
import caxecraft.app.PauseMenu.questionLayout;
import caxecraft.app.PauseMenu.questionName;
import caxecraft.app.LevelProblem.levelProblemIsVisible;
import caxecraft.app.LevelProblem.levelProblemLog;
import caxecraft.app.LevelProblem.levelProblemReader;
import caxecraft.app.LevelProblem.resolveCampaignExit;
import caxecraft.app.LevelProblem.stoppedLevelSign;
import caxecraft.app.LevelProblem.stoppedSignIsVisible;
import caxecraft.app.TitleMenuFlow.allowsCampaignTravel;
import caxecraft.app.TitleMenuFlow.titleMenuState;
import caxecraft.app.CampaignMenu.CampaignMenuHit;
import caxecraft.app.CampaignMenu.campaignMenuLayout;
import caxecraft.app.CampaignMenuFlow.advanceCampaignMenuFrame;
import caxecraft.app.CaxecraftEditorScreen.EditorScreenAction;
import caxecraft.app.EditorTestPlayRuntime.EditorTestPlayStartResult;
import caxecraft.app.CompanionRenderer.companionNotice;
import caxecraft.app.CompanionRenderer.drawCompanion;
import caxecraft.app.MotionInterpolation.advance as advanceMotion;
import caxecraft.app.MotionInterpolation.reset as resetMotion;
import caxecraft.app.MotionInterpolation.sample as sampleMotion;
import caxecraft.app.MotionInterpolation.start as startMotion;
import caxecraft.app.MotionInterpolation.MotionHistory;
import caxecraft.app.GameSound.openGameAudio;
import caxecraft.app.ShortSigns;
import caxecraft.app.ShortSigns.goalSignMustWait;
import caxecraft.app.HudLayout.HudLayout;
import caxecraft.app.HudLayout.HudBreathGlyph;
import caxecraft.app.HudLayout.HudRectangle;
import caxecraft.app.HudLayout.HudReplacementState;
import caxecraft.app.HudLayout.hudLayout;
import caxecraft.app.HudLayout.hudBreathGlyph;
import caxecraft.app.HudLayout.hudModalLayout;
import caxecraft.app.HudLayout.hudReplacementState;
import caxecraft.app.HudLayout.hudLevelTitleText;
import caxecraft.app.HudLayout.hudObjectiveText;
import caxecraft.app.HudLayout.hudNoticeText;
import caxecraft.app.HudLayout.hudJournalTitleText;
import caxecraft.app.HudLayout.hudJournalBodyText;
import caxecraft.app.HudLayout.PAUSE_CONTROLS_HEIGHT;
import caxecraft.app.HudLayout.hudFlightControlsText;
import caxecraft.app.HudLayout.hudPauseHelpText;
import caxecraft.app.HudLayout.hudSoundText;
import caxecraft.app.HudLayout.hudDefeatTitleText;
import caxecraft.app.HudLayout.hudDefeatHelpText;
import caxecraft.app.HudLayout.hudSpeakerText;
import caxecraft.app.HudLayout.hudDialogueText;
import caxecraft.app.HudLayout.hudConversationHelpText;
import caxecraft.app.SpawnCameraHeading.headingForSpawn;
import caxecraft.app.StatefulObjectRenderer.drawStatefulObjects;
import caxecraft.app.VoxelFrameAnimation.VoxelFrameAnimationPlayer;
import caxecraft.app.InteractionPrompt.InteractionPrompt;
import caxecraft.app.ConversationFlow.ConversationAdvance;
import caxecraft.app.ConversationFlow.ConversationState;
import caxecraft.app.ConversationFlow.conversationSpeakerLabel;
import caxecraft.app.ConversationFlow.advanceConversation;
import caxecraft.app.ConversationFlow.beginConversation;
import caxecraft.app.ConversationFlow.queueTalk;
import caxecraft.domain.CameraSight.PLAYER_VIEW_DEGREES;
import caxecraft.domain.CameraSight.cameraSight;
import caxecraft.domain.BlockKind;
import caxecraft.domain.CharacterDamagePolicy;
import caxecraft.domain.Character;
import caxecraft.domain.Character.ranOnDryGround;
import caxecraft.app.EnemyRoster.EnemyObservation;
import caxecraft.app.EnemyRoster.alertEnemy;
import caxecraft.app.EnemyRoster.enemyAlertText;
import caxecraft.app.EnemyRoster.anyEnemyStanding;
import caxecraft.app.EnemyRoster.enemyCharacters;
import caxecraft.app.EnemyRoster.observeEnemies;
import caxecraft.app.FlightControl;
import caxecraft.app.FlightControl.playerMovementPolicy;
import caxecraft.domain.ActorControllerEvent;
import caxecraft.domain.ActorControllerPhase;
import caxecraft.domain.ActorControllerState;
import caxecraft.domain.ActorControllerTick.ActorControllerTickStatus;
import caxecraft.domain.AquaticMedium;
import caxecraft.domain.EntityId;
import caxecraft.domain.GameSession;
import caxecraft.domain.GameSession.CharacterDamageCause;
import caxecraft.domain.GameView;
import caxecraft.domain.PlayerBelongings.LevelStart;
import caxecraft.domain.PlayerBelongings.levelStart;
import caxecraft.domain.PlayerBelongings.menuStart;
import caxecraft.domain.PlayerBelongings.unpackBelongings;
import caxecraft.domain.PlayerCamera.PlayerCameraMode;
import caxecraft.domain.PlayerCamera.advancePlayerLookFrame;
import caxecraft.domain.Aquatics.canMine as playerCanMine;
import caxecraft.domain.CharacterPhysics.canPlaceAt as playerCanPlaceAt;
import caxecraft.domain.CharacterPhysics.body as createPlayer;
import caxecraft.domain.CharacterPhysics.recoverSpawn as recoverPlayerSpawn;
import caxecraft.domain.CharacterBody;
import caxecraft.domain.RaycastHit;
import caxecraft.domain.VoxelRaycast;
import caxecraft.domain.World;
import caxecraft.domain.WorldRead.query as queryWorld;
import caxecraft.domain.WorldView;
import caxecraft.scenario.ScenarioGeometry.ScenarioTransform;
import caxecraft.scenario.ScenarioId;
import caxecraft.scenario.CaxeFlowRuntime.FlowFailure;
import caxecraft.scenario.CaxeFlowRuntime.FlowPresentationEvent;
import caxecraft.gameplay.Inventory;
import caxecraft.gameplay.InventoryFullReason;
import caxecraft.gameplay.InventoryState;
import caxecraft.app.CaxecraftAtlas.HotbarFrame;
import caxecraft.app.CaxecraftAtlas.HudGlyph;
import caxecraft.app.PickupTarget.aimedPickup;
import caxecraft.app.PickupTarget.takePlaced;
import caxecraft.app.PickupTarget.PickupTarget;
import caxecraft.gameplay.ItemDrop.collectAimed;
import caxecraft.gameplay.ItemDrop.collectInRange as collectItemDropsInRange;
import caxecraft.gameplay.ItemDrop.fromDefeatedCharacter as itemDropFromDefeatedCharacter;
import caxecraft.gameplay.ItemDrop.anyInRange as anyItemDropInRange;
import caxecraft.gameplay.ItemDrop.withDrop as withItemDrop;
import caxecraft.gameplay.ItemDropState;
import caxecraft.gameplay.ItemUse;
import caxecraft.gameplay.StarterKit.starterInventory;
import caxecraft.gameplay.MiningOutcome;
import caxecraft.gameplay.SwordCombat.after as afterSwordCombat;
import caxecraft.gameplay.SwordCombat.decideAmong as decideSwordStrike;
import caxecraft.gameplay.SwordCombat.start as startSwordCombat;
import caxecraft.gameplay.SwordCombat.step as stepSwordCombat;
import caxecraft.gameplay.SwordCombat.strikeDecision as swordStrikeDecision;
import caxecraft.domain.VitalsState;
import caxecraft.domain.Vitals.MAX_HEALTH;
import caxecraft.domain.Vitals.isDefeated as characterIsDefeated;
import caxecraft.gameplay.RecoveryDecision;
import caxecraft.gameplay.SwordCombat;
import caxecraft.gameplay.SwordCombatState;
import caxecraft.gameplay.WorldItemPickup.isInRange as authoredItemIsInRange;
import caxecraft.app.GameplayMessage.gameplayMessageId;
import caxecraft.localization.RuntimeUiCatalog;
import caxecraft.localization.UiTypes.LocaleCursor;
import caxecraft.localization.UiTypes.scenarioLocale;
import caxecraft.localization.UiTypes.UiMessage;
import caxecraft.input.ControlPrompts.ControlPromptDevice;
import caxecraft.input.ControlPrompts.capturePromptMessage;
import caxecraft.input.ControlPrompts.conversationHelpMessage;
import caxecraft.input.ControlPrompts.gamepadInteractionPrompt;
import caxecraft.input.ControlPrompts.controlsMessage;
import caxecraft.input.ControlPrompts.flightControlsMessage;
import caxecraft.input.ControlPrompts.waterControlsMessage;
import caxecraft.input.ControlPrompts.pauseHelpMessage;
import caxecraft.input.ControlPrompts.soundMessage;
import caxecraft.input.ControlPrompts.returnPromptMessage;
import caxecraft.input.MoveDirection.worldDirection;
import caxecraft.editor.EditorFocus.EditorFocusTarget;
import caxecraft.editor.EditorFocus.initialFocus;
import caxecraft.editor.EditorFocus.moveFocus;
import caxecraft.input.NavigationInput.NavigationCommand;
import caxecraft.input.NavigationInput.NavigationRepeater;
import caxecraft.input.NavigationInput.NavigationSample;
import caxecraft.app.RaylibGameInput.cameraTogglePressed as cameraToggleFromDevices;
import caxecraft.app.RaylibGameInput.backPressed as backFromDevices;
#if caxecraft_devmode
import caxecraft.app.RaylibGameInput.debugHudTogglePressed;
#end
import caxecraft.app.RaylibGameInput.sampleGameInput;
import caxecraft.app.RaylibNavigationInput.samplePrimaryGamepad;
#if caxecraft_pilot
import caxecraft.app.PilotTelemetry.drawPilotTelemetry;
import caxecraft.pilot.PilotCapturePlan.pilotScreenshotAt;
import caxecraft.pilot.PilotCapturePlan.pilotScreenshotIsReview;
import caxecraft.pilot.PilotCheckpoint.PilotScreenshot;
import raylib.Rlgl;
#end
import caxecraft.pilot.GameInputFrame;
import caxecraft.pilot.PilotScript;
import caxecraft.pilot.PilotScript.PilotAction;
import caxecraft.pilot.PilotScript.PilotScriptName;
#if caxecraft_pilot_runtime
import caxecraft.app.AgentWorldProjection.agentInventory;
import caxecraft.app.AgentWorldProjection.agentNearby;
import caxecraft.app.AgentWorldProjection.agentTarget;
import caxecraft.app.AgentWorldProjection.agentTerrain;
import caxecraft.pilot.AgentWorldObservation.renderAgentWorldObservation;
import caxecraft.pilot.RuntimePilotScript;
import caxecraft.pilot.RuntimePilotScript.RuntimePilotReadResult;
import caxecraft.pilot.RuntimePilotScript.RuntimePilotRunResult;
import haxe.io.Bytes;
#end
import raylib.Camera3D;
import raylib.CameraProjection;
import raylib.Color;
import raylib.ConfigFlags;
import raylib.KeyboardKey;
import raylib.MouseButton;
import raylib.Raylib;
import raylib.Texture2D;
import raylib.Vector3;

/** One read-only controller phase lookup used to validate presentation input. */
private typedef ActorPhaseObservation = {
	final valid:Bool;
	final phase:ActorControllerPhase;
}

/** Exact ordinary application state held aside during one editor Test Play run. */
private typedef EditorTestPlayShellSnapshot = {
	final inventory:InventoryState;
	final conversation:Null<ConversationState>;
	final activeDialogue:Null<ScenarioId>;
	final waitingTalks:Array<ScenarioId>;
	final latestJournalId:Null<ScenarioId>;
	final currentObjectiveId:Null<ScenarioId>;
	final availableInteractionPrompt:InteractionPrompt;
	final enemies:Array<EnemyObservation>;
	final swordCombat:SwordCombatState;
	final itemDrops:Array<ItemDropState>;
	final cameraWaterBlend:Float;
	final cameraMode:PlayerCameraMode;
	final lookX:Float;
	final lookY:Float;
	final lookZ:Float;
	final accumulator:Float;
	final motionHistory:MotionHistory;
	final jumpQueued:Bool;
	final swordQueued:Bool;
	final placementBlockedFrames:Int;
	final placementAboveLevel:Bool;
	final strikeHitFrames:Int;
	final enemyDefeatedFrames:Int;
	final pickupFrames:Int;
	final pickupAmount:Int;
	final inventoryFullFrames:Int;
	final inventoryFullReason:InventoryFullReason;
	final recoveryFeedback:RecoveryDecision;
	final recoveryFeedbackFrames:Int;
	final aquaticEquipmentFrames:Int;
	final campaignLevel:Null<CampaignLevel>;
	final pendingCampaignLevel:Null<CampaignLevel>;
	final pendingCampaignPortal:Null<PreparedCampaignPortal>;
	final pendingCampaignLabel:String;
	final loadingFramePresented:Bool;
	final levelLabel:String;
	final selectedCampaignLevelIndex:Int;
	final preparedPortal:Null<PreparedCampaignPortal>;
}

/** One bound disposable owner and the exact ordinary state it must restore. */
private typedef ActiveEditorTestPlayRun = {
	final runtime:EditorTestPlayRuntime;
	final snapshot:EditorTestPlayShellSnapshot;
	final generationId:Int;
}

#if caxecraft_pilot
/** One editor-pilot frame result applied to the owning application counters. */
private typedef EditorPilotFrameResult = {
	final navigationCommand:NavigationCommand;
	final placedBlockCount:Int;
	final rejectedEditCount:Int;
	final terrainPatchDirtyChunks:Int;
	final terrainPatchFallbackCount:Int;
}
#end

/**
 * Runs Caxecraft's current Raylib application and game loop.
 *
 * One outer loop follows the display: it polls window/input state and presents
 * one frame whenever Raylib is ready. An inner accumulator loop advances
 * gameplay in exact 50 ms steps. Keeping simulation time fixed makes collision,
 * water, combat, saves, Eval comparisons, and native pilots deterministic even
 * when rendering speeds up or stalls. These are two timing layers inside one
 * game loop, not two independent games.
 *
 * `GameSession` owns one fixed update and `AppScreen` owns the valid
 * title/play/pause transitions. This class is the stateful shell around those
 * target-neutral parts: it owns Raylib startup, resource lifetime, input,
 * screen transitions, fixed-step scheduling, drawing, and shutdown.
 *
 * The run method still contains presentation and first-playable migration
 * seams. Those are visible follow-up work, not a reason to leave platform
 * lifetime in the executable entry class or to duplicate this loop.
 */
final class CaxecraftApp {
	static inline final FIXED_SECONDS:Float = 0.05;
	static inline final MAX_FRAME_SECONDS:Float = 0.25;
	static inline final PICK_DISTANCE:Float = 7.0;

	/** Persistent terrain faces rebuilt only after successful world edits. */
	final terrainRenderer:TerrainRenderer = new TerrainRenderer();

	/** Separate cache for the one inactive destination shown through a portal. */
	final portalTerrainRenderer:TerrainRenderer = new TerrainRenderer();

	final distantHorizonRenderer:DistantHorizon.DistantHorizonRenderer = new DistantHorizon.DistantHorizonRenderer();

	/** Persistent transparent-face storage reused by each water frame. */
	final waterRenderer:WaterRenderer = new WaterRenderer();

	/** Parts of upright pictures that the water surface must cover. */
	final underwaterSprites:BillboardBatch = new BillboardBatch();

	/** Separate transparent buffer for the inactive portal destination. */
	final portalWaterRenderer:WaterRenderer = new WaterRenderer();

	/** Held-direction clock shared by real controller input and native pilots. */
	final editorNavigation:NavigationRepeater;

	/**
	 * Create the application shell before selecting one complete content generation.
	 *
	 * Native presentation resources are acquired later by `run`, after package
	 * bytes have produced a complete candidate session.
	 */
	public function new() {
		editorNavigation = new NavigationRepeater();
	}

	#if caxecraft_pilot
	/**
	 * Drive one deterministic editor-pilot frame through production editor APIs.
	 *
	 * Keeping this input script outside `run` prevents test-only branches from
	 * enlarging the application lifetime graph. The helper returns counter deltas
	 * so the application remains the only owner of telemetry state.
	 */
	function applyEditorPilotFrame(pilotName:PilotScriptName, onEditor:Bool, frameCount:Int,
			openEditorScreen:Null<CaxecraftEditorScreen>):EditorPilotFrameResult {
		final editorScreen = openEditorScreen;
		if (editorScreen == null)
			return {
				navigationCommand: NavigationCommand.None,
				placedBlockCount: 0,
				rejectedEditCount: 0,
				terrainPatchDirtyChunks: 0,
				terrainPatchFallbackCount: 0
			};
		var navigationCommand = NavigationCommand.None;
		var placedBlockCount = 0;
		var rejectedEditCount = 0;
		var terrainPatchDirtyChunks = 0;
		var terrainPatchFallbackCount = 0;
		if (pilotName == PilotScriptName.EditorShell && onEditor && frameCount == 0) {
			if (!editorScreen.applyPilotGroundPrompt())
				rejectedEditCount++;
			if (!editorScreen.applyPilotEnterName())
				rejectedEditCount++;
		}
		if (pilotName == PilotScriptName.EditorShell && onEditor && frameCount == 1) {
			// The frame between these two steps is a real one and opens the name.
			if (!editorScreen.applyPilotSeeNameOpen())
				rejectedEditCount++;
			if (!editorScreen.pilotUsesWalkCamera())
				rejectedEditCount++;
			if (!editorScreen.applyPilotWorldName("Ivvy's Workshop"))
				rejectedEditCount++;
			if (!editorScreen.applyPilotLayer(1))
				rejectedEditCount++;
			if (!editorScreen.applyPilotCamera({
				forward: 0.5,
				right: -0.25,
				vertical: 0.1,
				yaw: 0.08,
				pitch: 0.02,
				wheel: 0.0
			}, 0.05))
				rejectedEditCount++;
			if (editorScreen.applyPilotPaintFirstAir()) {
				placedBlockCount++;
				terrainPatchDirtyChunks = editorScreen.pilotPatchDirtyChunks();
				terrainPatchFallbackCount = editorScreen.pilotPatchFellBack() ? 1 : 0;
				if (!editorScreen.applyPilotTerrainHistoryRoundTrip())
					rejectedEditCount++;
			} else
				rejectedEditCount++;
			final heldDown:NavigationSample = {
				connected: true,
				up: false,
				right: false,
				down: true,
				left: false,
				confirmPressed: false,
				cancelPressed: false,
				horizontal: 0.0,
				vertical: 0.0
			};
			var expectedFocus = initialFocus();
			var step = 0;
			do {
				final elapsed = if (step == 0) 0.0 else if (step == 1) NavigationRepeater.INITIAL_REPEAT_DELAY_SECONDS else
					NavigationRepeater.REPEAT_INTERVAL_SECONDS;
				switch editorScreen.applyNavigation(editorNavigation.advance(heldDown, elapsed)) {
					case StayInEditor:
					case LeaveEditor | StartTestPlay(_, _):
						rejectedEditCount++;
				}
				step++;
				expectedFocus = moveFocus(expectedFocus, Forward);
			} while (expectedFocus != EditorFocusTarget.Play && expectedFocus != initialFocus());
			final confirm:NavigationSample = {
				connected: true,
				up: false,
				right: false,
				down: false,
				left: false,
				confirmPressed: true,
				cancelPressed: false,
				horizontal: 0.0,
				vertical: 0.0
			};
			navigationCommand = editorNavigation.advance(confirm, 0.0);
		}
		if (pilotName == PilotScriptName.EditorShell && onEditor && frameCount == 4) {
			final confirmAgain:NavigationSample = {
				connected: true,
				up: false,
				right: false,
				down: false,
				left: false,
				confirmPressed: true,
				cancelPressed: false,
				horizontal: 0.0,
				vertical: 0.0
			};
			navigationCommand = editorNavigation.advance(confirmAgain, 0.0);
		}
		if (pilotName == PilotScriptName.EditorShell && onEditor && frameCount == 7) {
			if (!editorScreen.applyPilotTextAuthoring())
				rejectedEditCount++;
		}
		if (pilotName == PilotScriptName.EditorShell && onEditor && frameCount == 8) {
			if (!editorScreen.applyPilotCatalogSearch())
				rejectedEditCount++;
		}
		if (pilotName == PilotScriptName.EditorShell && onEditor && frameCount == 9) {
			if (!editorScreen.applyPilotCatalogObject())
				rejectedEditCount++;
			if (!editorScreen.applyPilotWorldListClicks())
				rejectedEditCount++;
			if (!editorScreen.applyPilotCharacterWords())
				rejectedEditCount++;
			if (!editorScreen.applyPilotSecondCompanion())
				rejectedEditCount++;
			if (!editorScreen.applyPilotSelectFirstActor())
				rejectedEditCount++;
			if (!editorScreen.applyPilotOrbitCamera())
				rejectedEditCount++;
			// Choosing the thing marked its tool. More is one step further, and the sky is first there.
			final environmentCommands = [
				NavigationCommand.Down,
				NavigationCommand.Confirm,
				NavigationCommand.Confirm,
				NavigationCommand.Down,
				NavigationCommand.Right
			];
			for (command in environmentCommands)
				switch editorScreen.applyNavigation(command) {
					case StayInEditor:
					case LeaveEditor | StartTestPlay(_, _):
						rejectedEditCount++;
				}
		}
		if (pilotName == PilotScriptName.EditorShell && onEditor && frameCount == 10) {
			switch editorScreen.applyNavigation(NavigationCommand.Cancel) {
				case StayInEditor:
				case LeaveEditor | StartTestPlay(_, _):
					rejectedEditCount++;
			}
			if (!editorScreen.applyPilotDirectObjectEdits())
				rejectedEditCount++;
			else if (!editorScreen.applyPilotFlowAuthoring())
				rejectedEditCount++;
			else if (!editorScreen.applyPilotHistoryRoundTrip())
				rejectedEditCount++;
			if (!editorScreen.applyPilotSave())
				rejectedEditCount++;
			Sys.println('caxecraft: editor retained-terrain refreshes=${editorScreen.pilotKeepTerrainCount()} microseconds=${editorScreen.pilotKeepTerrainMicroseconds()}');
			Sys.println('caxecraft: editor one-voxel refreshes=${editorScreen.pilotVoxelCount()} microseconds=${editorScreen.pilotVoxelMicroseconds()}');
			Sys.println('caxecraft: editor terrain undo-redo microseconds=${editorScreen.pilotTerrainHistoryMicroseconds()}');
			Sys.println('caxecraft: editor object undo-redo microseconds=${editorScreen.pilotHistoryMicroseconds()}');
		}
		return {
			navigationCommand: navigationCommand,
			placedBlockCount: placedBlockCount,
			rejectedEditCount: rejectedEditCount,
			terrainPatchDirtyChunks: terrainPatchDirtyChunks,
			terrainPatchFallbackCount: terrainPatchFallbackCount
		};
	}
	#end

	/**
	 * Run one complete native application lifetime.
	 *
	 * A successful call opens the window, loads presentation resources, services
	 * frames until an exit is requested, releases every valid resource, and then
	 * closes the window. If level validation or window creation fails, it returns
	 * before publishing a partial live application.
	 */
	public function run():Void {
		#if caxecraft_pilot_secondary_locale
		final pilotName:PilotScriptName = PilotScriptName.LaunchSmoke;
		#elseif caxecraft_pilot_launch_smoke
		final pilotName:PilotScriptName = PilotScriptName.LaunchSmoke;
		#elseif caxecraft_pilot_move_jump_edit
		final pilotName:PilotScriptName = PilotScriptName.MoveJumpEdit;
		#elseif caxecraft_pilot_pause_recapture
		final pilotName:PilotScriptName = PilotScriptName.PauseRecapture;
		#elseif caxecraft_pilot_combat_drop
		final pilotName:PilotScriptName = PilotScriptName.CombatDrop;
		#elseif caxecraft_pilot_recovery_use
		final pilotName:PilotScriptName = PilotScriptName.RecoveryUse;
		#elseif caxecraft_pilot_full_inventory_mining
		final pilotName:PilotScriptName = PilotScriptName.FullInventoryMining;
		#elseif caxecraft_pilot_resize_layout
		final pilotName:PilotScriptName = PilotScriptName.ResizeLayout;
		#elseif caxecraft_pilot_aquatic_gear
		final pilotName:PilotScriptName = PilotScriptName.AquaticGear;
		#elseif caxecraft_pilot_smooth_motion
		final pilotName:PilotScriptName = PilotScriptName.SmoothMotion;
		#elseif caxecraft_pilot_editor_shell
		final pilotName:PilotScriptName = PilotScriptName.EditorShell;
		#elseif caxecraft_pilot_campaign_travel
		final pilotName:PilotScriptName = PilotScriptName.CampaignTravel;
		#elseif caxecraft_pilot_runtime
		final pilotName:PilotScriptName = PilotScriptName.RuntimeContentJourney;
		#end
		var initialHealth = MAX_HEALTH;
		#if caxecraft_pilot
		// Only the deterministic provider may select fixture state. The release
		// build contains neither this branch nor a way to alter starting health.
		initialHealth = PilotScript.initialHealth(pilotName);
		#end

		// The executable runs from its distribution directory. `content` is the
		// application-selected capability root staged beside it by play.py.
		final contentStore = switch ContentPackageStore.open("content", "staged-content", ContentPackageStore.MAXIMUM_PACKAGE_BYTES) {
			case PackageStoreOpened(store): store;
			case PackageStoreRejected(_):
				Sys.println("caxecraft: runtime content root rejected");
				return;
		};
		#if caxecraft_pilot_runtime
		// The launcher stages the selected content journey at one generic package
		// path. Haxe owns parsing and semantics; the host never interprets records.
		var runtimePilot = switch contentStore.read("pilots/active.piloscript") {
			case PackageBytesRejected(_):
				Sys.println("caxecraft: runtime Piloscript read failed: pilots/active.piloscript");
				return;
			case PackageBytesRead(content):
				switch RuntimePilotScript.read(content.bytes, content.provenance.logicalPath.text()) {
					case RuntimePilotRejected(diagnostic):
						Sys.println('caxecraft: runtime Piloscript rejected at ${diagnostic.source}:${diagnostic.line}: ${diagnostic.message}');
						return;
					case RuntimePilotReady(script): script;
				}
		};
		var pilotInputHash = runtimePilot.inputHash();
		final agentSession = StringTools.startsWith(runtimePilot.stableName(), "agent-session-");
		var runtimePilotFrame = 0;
		var agentWaiting = false;
		var lastAgentRequestBytesHash = 0;
		var agentObservationSequence = 0;
		#elseif caxecraft_pilot
		final pilotInputHash = PilotScript.inputHash(pilotName);
		#end
		final generationSequence = new ContentGenerationSequence();
		final completeCandidate = switch loadRuntimeContent(contentStore, generationSequence.allocate(), {
			entityId: EntityId.fromValidatedStorageCode(1),
			initialHealth: initialHealth
		}) {
			case RuntimeContentReady(candidate): candidate;
			case RuntimeContentRejected(_):
				Sys.println("caxecraft: runtime content rejected");
				return;
		};
		final activeRuntimeContent = new ActiveRuntimeContent(completeCandidate);
		// Borrow one complete snapshot so the registry, catalog, level, and receipt
		// cannot come from different publications during this application run.
		final runtimeContent = activeRuntimeContent.generation();
		final contentRegistry = runtimeContent.registry();
		final uiCatalog = runtimeContent.catalog();
		final loadedCandidate = runtimeContent.level();
		final ui = UiText.open("assets/caxecraft-runtime-assets.json");
		// The editor changes only worlds in the player's folder. A shipped level can
		// be copied from here, but no save can reach the game's own content.
		final myWorlds = new MyWorldsScreen(openCreatorWorldFolder("."), contentStore, contentRegistry, uiCatalog, ui, loadedCandidate.receipt().logicalPath);
		var editorScreen:Null<CaxecraftEditorScreen> = null;
		final activeLevel = switch ActivePlayableLevel.create(loadedCandidate) {
			case PlayableLevelCreated(value): value;
			case PlayableLevelCreationRejected(_):
				Sys.println("caxecraft: initial level lacks required playable bindings");
				return;
		};
		var activeEditorTestPlay:Null<ActiveEditorTestPlayRun> = null;
		var campaign:Null<CampaignManifest> = null;
		var campaignLevel:Null<CampaignLevel> = null;
		var pendingCampaignLevel:Null<CampaignLevel> = null;
		var pendingCampaignPortal:Null<PreparedCampaignPortal> = null;
		var pendingCampaignLabel = "";
		var loadingFramePresented = false;
		switch loadCampaignManifest(contentStore, "campaigns/first-adventure/campaign.json") {
			case CampaignPackageReady(manifest):
				final entry = manifest.entryLevel();
				if (entry.logicalPath != loadedCandidate.receipt().logicalPath) {
					Sys.println("caxecraft: campaign entry does not match the active map");
					return;
				}
				campaign = manifest;
				campaignLevel = entry;
			case CampaignPackageRejected(CampaignManifestSourceRejected(EntryMissing)):
				// A standalone Creative map needs no campaign wrapper. It keeps the
				// exact same runtime generation and simply has no travel action.
				Sys.println("caxecraft: campaign-source=standalone-map");
			case CampaignPackageRejected(_):
				Sys.println("caxecraft: campaign manifest rejected: campaigns/first-adventure/campaign.json");
				return;
		}
		var levelLabel = campaignLevel == null ? loadedCandidate.receipt().logicalPath : campaignLevel.id.text();
		var selectedCampaignLevelIndex = 0;
		if (campaign != null && campaignLevel != null)
			for (index in 0...campaign.levelCount())
				if (campaign.levelAt(index).id.text() == campaignLevel.id.text())
					selectedCampaignLevelIndex = index;
		final initialLevel = activeLevel.level();
		final initialSession = activeLevel.session();
		final receipt = loadedCandidate.receipt();
		Sys.println("caxecraft: content-source=runtime-package");
		Sys.println("caxecraft: content-path=" + receipt.logicalPath);
		Sys.println("caxecraft: content-input-hash=" + Std.string(receipt.inputHash));
		Sys.println("caxecraft: content-generation=" + Std.string(runtimeContent.generationId().value()));
		// Refuse an unusable level before the window opens. A return then has no
		// texture, font, or window to release.
		var initialActorPhases = initialSession.actorControllerStateSnapshots();
		final initialEnemies = observeEnemies(initialSession, initialLevel, initialActorPhases);
		if (!dialogueActorsAreValid(initialSession, initialLevel, initialActorPhases) || initialEnemies == null) {
			Sys.println("caxecraft: first level rejected: an actor or enemy has no valid state");
			return;
		}
		final initialPresentation = initialSession.view();
		if (!initialPresentation.valid) {
			Sys.println("caxecraft: first level rejected: the player has no valid state");
			return;
		}
		var windowFlags = ConfigFlags.VsyncHint | ConfigFlags.WindowResizable;
		#if !raylib_platform_macos
		windowFlags |= ConfigFlags.WindowHighDpi;
		#else
		// The pinned Raylib 6.0 macOS path applies Retina scaling twice for this
		// terminal-launched window: a 1280x720 request becomes a 5120x2880
		// framebuffer whose useful image occupies one quadrant. Keep the logical
		// pixel size until the dependency can prove a correct high-DPI surface.
		#end
		Raylib.SetConfigFlags(windowFlags);
		Raylib.InitWindow(1280, 720, "Caxecraft — Haxe shaped into careful C");
		// A background agent or remote shell may not own a desktop session. Raylib
		// reports that platform failure through window readiness; stop before any
		// texture or draw call can touch the unavailable graphics context.
		if (!Raylib.IsWindowReady())
			return;
		Raylib.SetWindowMinSize(800, 450);
		Raylib.SetExitKey(KeyboardKey.Null);
		Raylib.SetTargetFPS(120);
		Raylib.EnableCursor();
		ui.styleEditorControls();

		// Texture ownership stays explicit until haxe.c can prove automatic
		// cleanup on every exit. Invalid loads use the code-drawn fallback and
		// are never passed to UnloadTexture.
		final titleTexture:Texture2D = CaxecraftTextures.loadTitlePanorama();
		final titleTextureReady = CaxecraftTextures.isValid(titleTexture);
		final wordmarkTexture:Texture2D = CaxecraftTextures.loadWordmark();
		final wordmarkTextureReady = CaxecraftTextures.isValid(wordmarkTexture);
		final hudTexture:Texture2D = CaxecraftTextures.loadHudAtlas();
		final hudTextureReady = CaxecraftTextures.isValid(hudTexture);
		final itemTexture:Texture2D = CaxecraftTextures.loadItemAtlas();
		final itemTextureReady = CaxecraftTextures.isValid(itemTexture);
		final adventureItemTexture:Texture2D = CaxecraftTextures.loadAdventureItemAtlas();
		final adventureItemTextureReady = CaxecraftTextures.isValid(adventureItemTexture);
		final entityTexture:Texture2D = CaxecraftTextures.loadEntityAtlas();
		final entityTextureReady = CaxecraftTextures.isValid(entityTexture);
		final hudResources:HudResources = {
			hudTexture: hudTexture,
			hudTextureReady: hudTextureReady,
			itemTexture: itemTexture,
			itemTextureReady: itemTextureReady,
			adventureItemTexture: adventureItemTexture,
			adventureItemTextureReady: adventureItemTextureReady,
			entityTexture: entityTexture,
			entityTextureReady: entityTextureReady
		};
		final terrainTexture:Texture2D = CaxecraftTextures.loadTerrainAtlas();
		final terrainTextureReady = CaxecraftTextures.isValid(terrainTexture);
		final adventureTerrainTexture:Texture2D = CaxecraftTextures.loadAdventureTerrainAtlas();
		final adventureTerrainTextureReady = CaxecraftTextures.isValid(adventureTerrainTexture);
		final loadedRuntimeTextures = RuntimeTextureAtlasCatalog.load("assets/caxecraft-runtime-assets.json", entityTexture);
		if (loadedRuntimeTextures == null) {
			if (adventureTerrainTextureReady)
				CaxecraftTextures.unload(adventureTerrainTexture);
			if (terrainTextureReady)
				CaxecraftTextures.unload(terrainTexture);
			if (entityTextureReady)
				CaxecraftTextures.unload(entityTexture);
			if (adventureItemTextureReady)
				CaxecraftTextures.unload(adventureItemTexture);
			if (itemTextureReady)
				CaxecraftTextures.unload(itemTexture);
			if (hudTextureReady)
				CaxecraftTextures.unload(hudTexture);
			if (wordmarkTextureReady)
				CaxecraftTextures.unload(wordmarkTexture);
			if (titleTextureReady)
				CaxecraftTextures.unload(titleTexture);
			ui.unload();
			Raylib.CloseWindow();
			return;
		}
		final runtimeTextures:RuntimeTextureAtlasCatalog = loadedRuntimeTextures;
		final runtimeModels = new RuntimeVoxelModelCatalog();
		final modelAnimations = new VoxelFrameAnimationPlayer();
		var cameraWaterBlend = 0.0;
		var cameraMode = PlayerCameraMode.FirstPerson;
		var debugHudVisible = false;
		var inventory:InventoryState = starterInventory(contentRegistry);
		#if caxecraft_pilot
		// Only the deterministic provider may replace the ordinary starter kit.
		// This keeps test setup out of release gameplay and lets native pilots
		// exercise the same typed inventory transitions as a real player.
		inventory = PilotScript.initialInventory(pilotName, inventory);
		#end
		var conversation:Null<ConversationState> = null;
		var activeDialogue:Null<ScenarioId> = null;
		// Talks of the same tick wait here, so that the player reads each one in turn.
		var waitingTalks:Array<ScenarioId> = [];
		var latestJournalId:Null<ScenarioId> = null;
		var currentObjectiveId = initialLevel.initialObjectiveId();
		var availableInteractionPrompt = promptForAvailableInteraction(nearestAvailableInteraction(initialSession, initialLevel));
		// Every combat enemy of the active level, possibly none. Each observation
		// replaces the whole list, so a saved snapshot can share it safely.
		var enemies:Array<EnemyObservation> = initialEnemies;
		var swordCombat:SwordCombatState = startSwordCombat();
		// Drops from defeated enemies and gifts that did not fit; replaced, never changed in place.
		var itemDrops:Array<ItemDropState> = [];
		// What the player had when the present level began; a restart gives it back.
		var presentStart:LevelStart = levelStart(initialSession.view(), itemDrops, inventory);
		// What a new adventure begins with, also after an earlier one in the same program run.
		final adventureStart = presentStart;
		// Nothing saves a building made during play, so a question comes before it is lost.
		final unsavedBuilding = new UnsavedBuilding();
		final pauseMenu = new PauseMenu();
		final initialHeading = headingForSpawn(initialLevel.spawnTransform());
		var lookX = initialHeading.x;
		var lookY = initialHeading.y;
		var lookZ = initialHeading.z;
		// Real frame time collects here until there is enough for one or more
		// authoritative fixed simulation steps. The remainder selects a visual
		// position between the last two committed bodies; it never changes gameplay.
		var accumulator = 0.0;
		var motionHistory = startMotion(initialPresentation.localPlayer.body);
		var preparedPortal:Null<PreparedCampaignPortal> = null;
		#if caxecraft_pilot
		// What the last played frame showed; the check for a flashing way out compares with it.
		var goalWasShown = false;
		var doorwayWasShown = false;
		#end
		final initialCampaign = campaign;
		final initialCampaignLevel = campaignLevel;
		if (initialCampaign != null && initialCampaignLevel != null) {
			final portalPlayer:LevelPlayerOptions = {
				entityId: initialPresentation.localPlayer.id,
				initialHealth: initialPresentation.localPlayer.vitals.health,
				aquaticProfile: contentRegistry.defaultAquaticProfile()
			};
			switch preloadPortal({
				store: contentStore,
				campaign: initialCampaign,
				sourceLevel: initialCampaignLevel,
				sourceView: initialLevel,
				nextGeneration: generationSequence.allocate(),
				playerOptions: portalPlayer
			}, contentRegistry, contentRegistry) {
				case CampaignPortalNotDeclared:
				case CampaignPortalReady(portal):
					preparedPortal = portal;
					Sys.println("caxecraft: campaign-portal=" + portal.destination().id.text());
				case CampaignPortalPreloadRejected(_):
					Sys.println("caxecraft: campaign portal rejected; ordinary loading remains available");
			}
		}
		var jumpQueued = false;
		var swordQueued = false;
		// True until the next tick after the player mined, placed, or hit something.
		var workQueued = false;
		var selectedMode:GameMode = GameMode.Creative;
		#if (caxecraft_pilot_move_jump_edit
			|| caxecraft_pilot_combat_drop
			|| caxecraft_pilot_recovery_use
			|| caxecraft_pilot_full_inventory_mining
			|| caxecraft_pilot_aquatic_gear
			|| caxecraft_pilot_campaign_travel)
		// A deterministic provider choice, not gameplay branching: this pilot
		// exercises finite Adventure inventory and actor behavior from frame one.
		selectedMode = GameMode.Adventure;
		#end
		var locale:LocaleCursor = uiCatalog.defaultLocale();
		#if caxecraft_pilot_secondary_locale
		// The graphical locale pilot selects the next validated catalog without
		// teaching the application which human language that catalog contains.
		locale = uiCatalog.nextLocale(locale);
		#end
		#if caxecraft_pilot
		final showInitialTitle = pilotName == PilotScriptName.LaunchSmoke
			|| pilotName == PilotScriptName.ResizeLayout
			|| pilotName == PilotScriptName.EditorShell
			|| pilotName == PilotScriptName.RuntimeContentJourney;
		#else
		final showInitialTitle = true;
		#end
		var screen = initialScreen(showInitialTitle);
		#if caxecraft_pilot_editor_shell
		// Start at the same typed screen transition used by the title menu. The
		// pilot bypasses only operating-system pointer input, not editor drawing.
		screen = openMyWorlds(screen);
		myWorlds.enter(locale);
		switch myWorlds.openCopy(locale, activeLevel.level().scenarioTitle(scenarioLocale(locale))) {
			case EditWorld(editor):
				editorScreen = editor;
				screen = openEditor(screen);
			case StayInMyWorlds | LeaveMyWorlds:
				Sys.println("caxecraft: the editor pilot could not open a copied world");
				return;
		}
		#end
		if (screenCapturesPointer(screen))
			Raylib.DisableCursor();
		var quit = false;
		// Set when the level's own facts disagree; one place below decides about it.
		var levelFault = false;
		var myWorldsHighlighted = false;
		var frameCount = 0;
		var placementBlockedFrames = 0;
		var placementAboveLevel = false;
		var strikeHitFrames = 0;
		var enemyDefeatedFrames = 0;
		var pickupFrames = 0;
		var pickupAmount = 0;
		var inventoryFullFrames = 0;
		var inventoryFullReason = InventoryFullReason.None;
		var recoveryFeedback = RecoveryDecision.NotRecoveryItem;
		var recoveryFeedbackFrames = 0;
		var aquaticEquipmentFrames = 0;
		var running = false;
		final flightControl = new FlightControl();
		#if !caxecraft_pilot
		var stickRan = false;
		#end
		final levelProblems = new LevelProblemBoard();
		final shortSigns = new ShortSigns();
		// True while a warning about an enemy uses the upper panel of the goal sign.
		var enemyAlertIsShown = false;
		#if caxecraft_pilot
		var removedBlocks = 0;
		var placedBlocks = 0;
		var rejectedEdits = 0;
		var editorTerrainPatchDirtyChunks = 0;
		var editorTerrainPatchFallbacks = 0;
		var editorTestPlayStarts = 0;
		var editorTestPlayStops = 0;
		var editorTestPlayTicks = 0;
		var firstEditorTestPlayGeneration = 0;
		var lastEditorTestPlayGeneration = 0;
		var renderedEditorTestPlayGeneration = 0;
		var interpolationObserved = false;
		var submersionObserved = false;
		var waterExitObserved = false;
		var sandMinedObserved = false;
		var flowRuleObserved = false;
		var objectiveChangeObserved = false;
		// The review capture happens before the final state frame. Keep Raylib's
		// immediate filesystem observation so final telemetry can attribute a
		// missing image to the native producer instead of leaving the host to guess.
		var reviewScreenshotObserved = false;
		#if caxecraft_render_benchmark
		var measuredTerrainMicroseconds = 0;
		var measuredTerrainFrames = 0;
		var measuredUpdateMicroseconds = 0;
		var measuredPreparationMicroseconds = 0;
		#end
		#end

		#if caxecraft_observe_terrain
		IntervalObserver.reset();
		var observedTerrainFrames = 0;
		var observedPortalFrames = 0;
		#end

		// The game announces moments to this owner and never asks it anything back.
		final audio = openGameAudio();
		// Outer frame loop: service the operating system and input devices once,
		// advance as many fixed ticks as elapsed time permits, then draw one frame.
		// Its frequency may follow VSync, window load, or GPU speed without changing
		// the duration of a gameplay tick.
		var closeRequested = false;
		while (!quit) {
			// The window button asks the editor first. Raylib clears its own request
			// each frame, so this flag keeps it until Test Play has stopped.
			if (Raylib.WindowShouldClose())
				closeRequested = true;
			if (closeRequested && screen != AppScreen.EditorTestPlay) {
				final openWorld = editorScreen;
				if (openWorld == null || !screenShowsEditor(screen) || openWorld.mayCloseGame())
					break;
				closeRequested = false;
			}
			final myWorldsAtFrameStart = screenShowsMyWorlds(screen);
			// The screen and disposable owner form one lifecycle. A split must never
			// fall through to the normal level under Test Play controls.
			if (screen == AppScreen.EditorTestPlay) {
				final run = activeEditorTestPlay;
				if (run == null || run.runtime.level() == null) {
					Sys.println("caxecraft: editor Test Play lost its disposable runtime");
					levelFault = true;
				}
			} else if (activeEditorTestPlay != null) {
				// The stop barrier below restores the draft that this run came from.
				Sys.println("caxecraft: editor Test Play runtime escaped its screen");
				screen = AppScreen.EditorTestPlay;
				levelFault = true;
			}
			final loadingAtFrameStart = screenShowsLoading(screen);
			// Work on one immutable view for this frame. Every owned player change
			// below enters through a semantic GameSession operation; presentation
			// never receives the mutable session or its entity store.
			var frameLevelOwner = activeLevel;
			if (screen == AppScreen.EditorTestPlay) {
				final run = activeEditorTestPlay;
				if (run != null) {
					final testLevel = run.runtime.level();
					if (testLevel != null)
						frameLevelOwner = testLevel;
				}
			}
			var levelView = frameLevelOwner.level();
			var session = frameLevelOwner.session();
			var initialView = session.view();
			if (!initialView.valid)
				levelFault = true;
			var character = initialView.localPlayer;
			var recapturedThisFrame = false;
			// Discontinuous application transitions discard old visual motion at the
			// frame's final committed body. This prevents interpolation through walls,
			// across a pause, or from a defeated position back to the authored spawn.
			var resetMotionThisFrame = false;
			#if caxecraft_pilot
			// Pilots own an exact display cadence; interactive builds read the same
			// Raylib frame clock once and share it between UI repeat and simulation.
			#if caxecraft_pilot_runtime
			var frameSeconds = 0.05;
			#else
			var frameSeconds = PilotScript.frameDurationMilliseconds(pilotName, frameCount) / 1000.0;
			#end
			#else
			var frameSeconds = Raylib.GetFrameTime().toFloat();
			#end
			if (frameSeconds > MAX_FRAME_SECONDS)
				frameSeconds = MAX_FRAME_SECONDS;
			audio.advance(frameSeconds);
			#if caxecraft_pilot
			#if caxecraft_pilot_runtime
			if (agentSession && agentWaiting && frameCount % 6 == 0)
				switch contentStore.read("pilots/active.piloscript") {
					case PackageBytesRejected(_):
					case PackageBytesRead(content):
						final requestBytesHash = agentRequestBytesHash(content.bytes);
						if (requestBytesHash != lastAgentRequestBytesHash) {
							lastAgentRequestBytesHash = requestBytesHash;
							switch RuntimePilotScript.read(content.bytes, content.provenance.logicalPath.text()) {
								case RuntimePilotRejected(diagnostic):
									Sys.println('CAXECRAFT_AGENT_ERROR=request rejected at line ${diagnostic.line}: ${diagnostic.message}');
								case RuntimePilotReady(request):
									if (!StringTools.startsWith(request.stableName(),
										"agent-session-")) Sys.println("CAXECRAFT_AGENT_ERROR=request name must start with agent-session-"); else
										if (request.inputHash() != pilotInputHash) {
										runtimePilot = request;
										pilotInputHash = request.inputHash();
										runtimePilotFrame = 0;
										agentWaiting = false;
									}
							}
						}
				};
			final requestedWindowWidth = 0;
			final requestedWindowHeight = 0;
			final activeRuntimePilotFrame = agentSession ? runtimePilotFrame : frameCount;
			final pilotAction = agentWaiting ? PilotAction.Idle : runtimePilot.actionAt(activeRuntimePilotFrame);
			#else
			final requestedWindowWidth = PilotScript.requestedWindowWidth(pilotName, frameCount);
			// Keep both conditional results stable before the native call. haxe_c-af1
			// owns the compiler fix that will make this explicit local unnecessary.
			final requestedWindowHeight = PilotScript.requestedWindowHeight(pilotName, frameCount);
			final pilotAction = PilotScript.actionAt(pilotName, frameCount);
			#end
			if (requestedWindowWidth > 0)
				Raylib.SetWindowSize(requestedWindowWidth, requestedWindowHeight);
			final focused = true;
			final moveForward = PilotScript.moveForward(pilotAction);
			final moveRight = PilotScript.moveRight(pilotAction);
			final lookYaw = PilotScript.lookYaw(pilotAction);
			final lookPitch = PilotScript.lookPitch(pilotAction);
			final jumpPressed = PilotScript.jumpPressed(pilotAction);
			final riseHeld = PilotScript.riseHeld(pilotAction);
			final primaryPressed = PilotScript.primaryPressed(pilotAction);
			final secondaryPressed = PilotScript.secondaryPressed(pilotAction);
			final interactPressed = PilotScript.interactPressed(pilotAction);
			final travelPressed = PilotScript.travelPressed(pilotAction);
			final pausePressed = PilotScript.pausePressed(pilotAction);
			final capturePressed = PilotScript.capturePressed(pilotAction);
			final quitPressed = PilotScript.quitPressed(pilotAction);
			final closeAsked = PilotScript.closeAsked(pilotAction) && quitKeyCloses(screen);
			final hotbarSelection = PilotScript.hotbarSelection(pilotAction);
			final hotbarCycle = PilotScript.hotbarCycle(pilotAction);
			final menuNextPressed = PilotScript.menuNextPressed(pilotAction);
			final menuConfirmPressed = PilotScript.menuConfirmPressed(pilotAction);
			final languagePressed = PilotScript.changeLanguagePressed(pilotAction);
			final descendHeld = PilotScript.descendHeld(pilotAction);
			final runHeld = PilotScript.runHeld(pilotAction);
			final flyPressed = PilotScript.flyPressed(pilotAction);
			#if caxecraft_pilot_runtime
			final inputAllowsFlight = runtimePilot.allowsFlight();
			#else
			final inputAllowsFlight = false;
			#end
			final cameraTogglePressed = PilotScript.cameraTogglePressed(pilotAction);
			final backPressed = false;
			final promptDevice = ControlPromptDevice.KeyboardMouse;
			#else
			final focused = Raylib.IsWindowFocused();
			final realInput = sampleGameInput(screenCapturesPointer(screen), screenPausesSimulation(screen), focused, stickRan, frameSeconds);
			stickRan = realInput.stickRan;
			final frameInput:GameInputFrame = realInput.frame;
			final promptDevice = realInput.promptDevice;
			if (togglesSound(screen, focused, Raylib.IsKeyPressed(KeyboardKey.M))) {
				audio.toggle();
				audio.play(SoundCue.Menu);
				// The Pause panel shows the state itself, and a menu has no place for a sign.
				if (stoppedSignIsVisible(screen, characterIsDefeated(character.vitals), conversation != null))
					shortSigns.soundChanged(audio.status());
			}
			#if caxecraft_devmode
			if (debugHudTogglePressed())
				debugHudVisible = !debugHudVisible;
			#end
			// Project the direct record immediately. Only scalar values stay live
			// through the loop, so generated C retains one obvious input sample.
			final moveForward = frameInput.moveForward;
			final moveRight = frameInput.moveRight;
			final lookYaw = frameInput.lookYaw;
			final lookPitch = frameInput.lookPitch;
			final jumpPressed = frameInput.jumpPressed;
			final riseHeld = frameInput.riseHeld;
			final primaryPressed = frameInput.primaryPressed;
			final secondaryPressed = frameInput.secondaryPressed;
			final interactPressed = frameInput.interactPressed;
			final travelPressed = frameInput.travelPressed;
			final pausePressed = frameInput.pausePressed;
			final capturePressed = frameInput.capturePressed;
			// This is the letter Q. A scripted quit request is explicit and never asks.
			final quitPressed = false;
			final closeAsked = frameInput.quitPressed && quitKeyCloses(screen);
			final hotbarSelection = frameInput.hotbarSelection;
			final hotbarCycle = frameInput.hotbarCycle;
			final menuNextPressed = frameInput.menuNextPressed;
			final menuConfirmPressed = frameInput.menuConfirmPressed;
			final languagePressed = Raylib.IsKeyPressed(KeyboardKey.L);
			final descendHeld = frameInput.descendHeld;
			final runHeld = frameInput.runHeld;
			final flyPressed = frameInput.flyPressed;
			final inputAllowsFlight = true;
			final cameraTogglePressed = cameraToggleFromDevices(screenCapturesPointer(screen));
			final backPressed = focused && backFromDevices();
			#end
			// A live agent that thinks must not miss the message, just as its world waits.
			#if caxecraft_pilot_runtime
			if (!(agentSession && agentWaiting))
			#end
			{
				final defeated = characterIsDefeated(character.vitals);
				levelProblems.advance(frameSeconds, levelProblemIsVisible(screen, defeated, conversation != null));
				shortSigns.advance(frameSeconds, stoppedSignIsVisible(screen, defeated, conversation != null), enemyAlertIsShown);
			}
			// Escape and focus loss are a stop barrier. Dispose the test owner and
			// restore the exact ordinary shell before any campaign, tick, or input
			// effect from this sample can run.
			if (stopsEditorTestPlay(screen, focused, pausePressed || closeRequested || levelFault)) {
				final run = activeEditorTestPlay;
				if (run == null) {
					Sys.println("caxecraft: editor Test Play stop had no active run");
					finishEditorScreenTest(editorScreen, false);
					screen = finishEditorTestPlay(screen);
				} else {
					#if caxecraft_pilot
					final testLevel = run.runtime.level();
					if (testLevel != null)
						editorTestPlayTicks += testLevel.session().view().completedTicks;
					editorTestPlayStops++;
					#end
					final stoppedLevel = run.runtime.level();
					final ruleFailure = stoppedLevel == null ? null : stoppedLevel.session().ruleFailure();
					run.runtime.stop();
					activeEditorTestPlay = null;
					levelProblems.clear();
					shortSigns.clear();
					finishEditorScreenTest(editorScreen, true, ruleFailure, levelFault);
					screen = finishEditorTestPlay(screen);
					final saved = run.snapshot;
					inventory = saved.inventory;
					conversation = saved.conversation;
					activeDialogue = saved.activeDialogue;
					waitingTalks = saved.waitingTalks;
					latestJournalId = saved.latestJournalId;
					currentObjectiveId = saved.currentObjectiveId;
					availableInteractionPrompt = saved.availableInteractionPrompt;
					enemies = saved.enemies;
					swordCombat = saved.swordCombat;
					itemDrops = saved.itemDrops;
					cameraWaterBlend = saved.cameraWaterBlend;
					cameraMode = saved.cameraMode;
					lookX = saved.lookX;
					lookY = saved.lookY;
					lookZ = saved.lookZ;
					accumulator = saved.accumulator;
					motionHistory = saved.motionHistory;
					jumpQueued = saved.jumpQueued;
					swordQueued = saved.swordQueued;
					placementBlockedFrames = saved.placementBlockedFrames;
					placementAboveLevel = saved.placementAboveLevel;
					strikeHitFrames = saved.strikeHitFrames;
					enemyDefeatedFrames = saved.enemyDefeatedFrames;
					pickupFrames = saved.pickupFrames;
					pickupAmount = saved.pickupAmount;
					inventoryFullFrames = saved.inventoryFullFrames;
					inventoryFullReason = saved.inventoryFullReason;
					recoveryFeedback = saved.recoveryFeedback;
					recoveryFeedbackFrames = saved.recoveryFeedbackFrames;
					aquaticEquipmentFrames = saved.aquaticEquipmentFrames;
					campaignLevel = saved.campaignLevel;
					pendingCampaignLevel = saved.pendingCampaignLevel;
					pendingCampaignPortal = saved.pendingCampaignPortal;
					pendingCampaignLabel = saved.pendingCampaignLabel;
					loadingFramePresented = saved.loadingFramePresented;
					levelLabel = saved.levelLabel;
					selectedCampaignLevelIndex = saved.selectedCampaignLevelIndex;
					preparedPortal = saved.preparedPortal;
					terrainRenderer.invalidateAll();
					editorNavigation.release();
					Raylib.EnableCursor();
				}
				levelFault = false;
				// Finish this frame before the editor reads input. Otherwise it would see
				// the same Escape press and leave, although the child only ended the test.
				Raylib.BeginDrawing();
				Raylib.ClearBackground(CaxecraftPalette.sky());
				Raylib.EndDrawing();
				#if caxecraft_pilot_runtime
				// The stop used this scripted frame too, unless its batch must still answer.
				if (agentSession && !agentWaiting && !runtimePilot.complete(runtimePilotFrame + 1))
					runtimePilotFrame++;
				#end
				frameCount++;
				continue;
			}
			var requestedCampaignLevel:Null<CampaignLevel> = null;
			var requestedCampaignPortal:Null<PreparedCampaignPortal> = null;
			if (screen == AppScreen.Playing) {
				requestedCampaignPortal = pendingCampaignPortal;
				pendingCampaignPortal = null;
			}
			if (loadingAtFrameStart && loadingFramePresented)
				requestedCampaignLevel = pendingCampaignLevel;
			var requestedFromCampaignMenu = false;
			final requestedFromAuthoredExit = requestedCampaignLevel != null && loadingAtFrameStart;
			#if (caxecraft_devmode || caxecraft_pilot_campaign_travel)
			if (!levelFault && allowsCampaignTravel(screen, selectedMode) && travelPressed) {
				final selectedCampaign = campaign;
				final sourceLevel = campaignLevel;
				if (selectedCampaign != null && sourceLevel != null) {
					final transition = selectedCampaign.unambiguousTransitionFrom(sourceLevel.id);
					if (transition == null) {
						Sys.println("caxecraft: campaign travel requires exactly one outgoing transition from " + sourceLevel.id.text());
					} else {
						final destination = selectedCampaign.level(transition.destinationLevel);
						if (destination == null)
							Sys.println("caxecraft: campaign destination disappeared after manifest validation");
						else
							requestedCampaignLevel = destination;
					}
				}
			}
			#end

			// Pause and its questions use all menu input of a frame, so that one press never
			// answers here and also starts something on the screen behind.
			final menuUsesInput = screen == AppScreen.Paused || pauseMenu.question() != null;
			var resumeRequested = false;
			var questionOpened = false;
			if (closeAsked && pauseMenu.question() == null) {
				final closing = closingQuestion(screenIsPlaying(screen) || screen == AppScreen.Paused, selectedMode,
					unsavedBuilding.wouldBeLost(session.playerChangedBlocks()));
				if (closing == null)
					quit = true;
				else {
					pauseMenu.ask(closing);
					questionOpened = true;
				}
			} else if (menuUsesInput && focused) {
				#if !caxecraft_pilot
				final pauseMouse = Raylib.GetMousePosition();
				final pauseWidth = Raylib.GetScreenWidth();
				final pauseHeight = Raylib.GetScreenHeight();
				final pauseButtonsTop = pauseMenu.question() != null ? questionLayout(pauseWidth,
					pauseHeight).buttonsTop : hudModalLayout(pauseWidth, pauseHeight, latestJournalId != null).pauseButtonsTop;
				final pauseChoice = choiceButtonAt(pauseWidth, pauseButtonsTop, 2, pauseMouse.x.toFloat(), pauseMouse.y.toFloat());
				final pausePointerPressed = Raylib.IsMouseButtonPressed(MouseButton.Left);
				final pauseMouseMove = Raylib.GetMouseDelta();
				final pausePointerMoved = pauseMouseMove.x.toFloat() != 0.0 || pauseMouseMove.y.toFloat() != 0.0;
				#else
				final pauseChoice = -1;
				final pausePointerPressed = false;
				final pausePointerMoved = false;
				#end
				#if caxecraft_pilot_runtime
				// The time of a live agent that thinks does not count.
				final questionSeconds = agentSession && agentWaiting ? 0.0 : frameSeconds;
				#else
				final questionSeconds = frameSeconds;
				#end
				final questionWasOpen = pauseMenu.question() != null;
				final answer = pauseMenu.advance({
					next: menuNextPressed,
					confirm: menuConfirmPressed,
					cancel: pausePressed || capturePressed || backPressed,
					pointer: pauseChoice,
					pointerMoved: pausePointerMoved,
					pointerPressed: pausePointerPressed,
					mode: selectedMode,
					elapsed: questionSeconds
				});
				if (answer != NoAnswer || menuNextPressed || (!questionWasOpen && pauseMenu.question() != null))
					audio.play(SoundCue.Menu);
				switch answer {
					case NoAnswer:
					case KeepPlaying:
						resumeRequested = true;
					case GoToMenu:
						if (selectedMode == GameMode.Adventure)
							unsavedBuilding.acceptLoss();
						screen = leavePausedLevel(screen);
						levelProblems.clear();
					case CloseTheGame:
						quit = true;
					case KeepBuilding:
						screen = closeCampaignSelection(screen);
						selectedMode = GameMode.Creative;
						myWorldsHighlighted = false;
					case EraseAndStart:
						final chosenCampaign = campaign;
						if (chosenCampaign != null) {
							requestedCampaignLevel = chosenCampaign.levelAt(selectedCampaignLevelIndex);
							requestedFromCampaignMenu = true;
						}
				}
			}

			if (screenShowsCampaignSelection(screen) && focused && !menuUsesInput && !questionOpened) {
				if (languagePressed)
					locale = uiCatalog.nextLocale(locale);
				#if !caxecraft_pilot
				final campaignMouse = Raylib.GetMousePosition();
				final campaignChoice = CampaignMenu.selectionAt(campaignMouse.x.toFloat(), campaignMouse.y.toFloat(), Raylib.GetScreenWidth(),
					Raylib.GetScreenHeight(), campaign == null ? 0 : campaign.levelCount(), selectedCampaignLevelIndex);
				final campaignPointerPressed = Raylib.IsMouseButtonPressed(MouseButton.Left);
				#else
				final campaignChoice = CampaignMenuHit.NoCampaignMenuHit;
				final campaignPointerPressed = false;
				#end
				final campaignFrame = advanceCampaignMenuFrame({
					selectedLevelIndex: selectedCampaignLevelIndex,
					levelCount: campaign == null ? 0 : campaign.levelCount(),
					selectionEnabled: #if caxecraft_devmode true #else false #end,
					cycleSelection: menuNextPressed,
					confirmSelection: menuConfirmPressed,
					cancelSelection: pausePressed,
					pointerHit: campaignChoice,
					pointerPressed: campaignPointerPressed
				});
				if (campaignFrame.selectedLevelIndex != selectedCampaignLevelIndex
					|| campaignFrame.backRequested
					|| campaignFrame.launchRequested)
					audio.play(SoundCue.Menu);
				selectedCampaignLevelIndex = campaignFrame.selectedLevelIndex;
				if (campaignFrame.backRequested) {
					screen = closeCampaignSelection(screen);
					accumulator = 0.0;
					resetMotionThisFrame = true;
				} else if (campaign != null && campaignFrame.launchRequested) {
					if (unsavedBuilding.wouldBeLost(session.playerChangedBlocks()))
						pauseMenu.ask(EraseBuilding);
					else {
						requestedCampaignLevel = campaign.levelAt(selectedCampaignLevelIndex);
						requestedFromCampaignMenu = true;
					}
				}
			}

			if (screenShowsTitle(screen) && focused && !menuUsesInput && !questionOpened) {
				final screenBeforeMenu = screen;
				final modeBeforeMenu = selectedMode;
				if (languagePressed)
					locale = uiCatalog.nextLocale(locale);
				#if !caxecraft_pilot
				final menuMouse = Raylib.GetMousePosition();
				final hovered = TitleMenu.selectionAt(menuMouse.x.toFloat(), menuMouse.y.toFloat(), Raylib.GetScreenWidth(), Raylib.GetScreenHeight());
				final pointerPressed = hovered >= 0 && Raylib.IsMouseButtonPressed(MouseButton.Left);
				#else
				final hovered = -1;
				final pointerPressed = false;
				#end
				final menuState = advanceTitleMenuFrame({
					state: titleMenuState(screen, selectedMode, myWorldsHighlighted),
					campaignAvailable: campaign != null,
					cycleMode: menuNextPressed,
					confirmMode: menuConfirmPressed,
					pointerChoice: hovered,
					pointerPressed: pointerPressed
				});
				if (titleMenuChanged(titleMenuState(screen, selectedMode, myWorldsHighlighted), menuState))
					audio.play(SoundCue.Menu);
				screen = menuState.screen;
				selectedMode = menuState.mode;
				myWorldsHighlighted = menuState.myWorldsHighlighted;
				if (screen != screenBeforeMenu || selectedMode != modeBeforeMenu) {
					accumulator = 0.0;
					resetMotionThisFrame = true;
				}
				if (screenBeforeMenu == AppScreen.Title && screenIsPlaying(screen)) {
					unsavedBuilding.playBegan();
					recapturedThisFrame = true;
					Raylib.DisableCursor();
				} else if (screenShowsMyWorlds(screen)) {
					myWorlds.enter(locale);
					Raylib.EnableCursor();
				}
			}

			// Authored exits and the developer level picker enter through the same
			// checked loader. The new map replaces live state only after its package
			// receipt, schema, content references, and playable bindings all succeed.
			var destination = requestedCampaignLevel;
			if (requestedCampaignPortal != null)
				destination = requestedCampaignPortal.destination();
			if (destination != null) {
				final playerOptions:LevelPlayerOptions = {
					entityId: character.id,
					initialHealth: character.vitals.health,
					aquaticProfile: contentRegistry.defaultAquaticProfile()
				};
				final nextGeneration = generationSequence.allocate();
				var stagedDestination:Null<StagedPlayableLevel> = null;
				var loadProblem = "the prepared level could not replace the active level";
				if (requestedCampaignPortal != null)
					stagedDestination = requestedCampaignPortal.staged();
				if (stagedDestination == null)
					switch loadCampaignLevel(contentStore, destination, nextGeneration, contentRegistry, contentRegistry, playerOptions) {
						case CampaignLevelRejected(error):
							loadProblem = campaignLevelLoadFailure(error);
						case CampaignLevelReady(candidate):
							switch ActivePlayableLevel.stage(candidate) {
								case PlayableLevelStageRejected(_):
									loadProblem = destination.id.text() + " lacks required playable bindings";
								case PlayableLevelStaged(staged):
									stagedDestination = staged;
							}
					};
				final readyDestination = stagedDestination;
				// The menu starts a level again, so it does not keep the result of a broken run.
				final startedFrom = campaignLevel;
				final startedIn = campaign;
				final nextStart = requestedFromCampaignMenu ? menuStart(presentStart,
					adventureStart, startedFrom != null && startedFrom.id.text() == destination.id.text(), startedIn != null
					&& startedIn.entryLevelId().text() == destination.id.text()) : levelStart(initialView, itemDrops, inventory);
				var destinationPublished = false;
				if (readyDestination != null)
					switch activeLevel.publishStaged(readyDestination) {
						case PlayableLevelPublicationRejected(_):
						case PlayableLevelPublished(_, selected):
							destinationPublished = true;
							levelProblems.clear();
							// A goal that opens the next level still shows its sign there.
							if (requestedFromCampaignMenu)
								shortSigns.clear();
							campaignLevel = destination;
							levelLabel = destination.id.text();
							final selectedCampaign = campaign;
							if (selectedCampaign != null)
								for (index in 0...selectedCampaign.levelCount())
									if (selectedCampaign.levelAt(index).id.text() == destination.id.text())
										selectedCampaignLevelIndex = index;
							levelView = activeLevel.level();
							session = activeLevel.session();
							presentStart = nextStart;
							unsavedBuilding.playBegan();
							inventory = nextStart.hotbar;
							final arrival = unpackBelongings(session, nextStart.belongings);
							if (!arrival.resolved)
								quit = true;
							initialView = session.view();
							if (!initialView.valid) {
								quit = true;
							} else {
								character = initialView.localPlayer;
								conversation = null;
								activeDialogue = null;
								waitingTalks = [];
								latestJournalId = null;
								currentObjectiveId = levelView.initialObjectiveId();
								availableInteractionPrompt = promptForAvailableInteraction(nearestAvailableInteraction(session, levelView));
								final phases = session.actorControllerStateSnapshots();
								final publishedEnemies = observeEnemies(session, levelView, phases);
								if (!dialogueActorsAreValid(session, levelView, phases) || publishedEnemies == null)
									quit = true;
								enemies = publishedEnemies == null ? [] : publishedEnemies;
								swordCombat = startSwordCombat();
								itemDrops = arrival.itemDrops;
								cameraWaterBlend = 0.0;
								final publishedHeading = headingForSpawn(levelView.spawnTransform());
								lookX = publishedHeading.x;
								lookY = publishedHeading.y;
								lookZ = publishedHeading.z;
								accumulator = 0.0;
								motionHistory = resetMotion(character.body);
								jumpQueued = false;
								swordQueued = false;
								placementBlockedFrames = 0;
								strikeHitFrames = 0;
								enemyDefeatedFrames = 0;
								pickupFrames = 0;
								inventoryFullFrames = 0;
								inventoryFullReason = InventoryFullReason.None;
								recoveryFeedbackFrames = 0;
								aquaticEquipmentFrames = 0;
								terrainRenderer.invalidateAll();
								preparedPortal = null;
								portalTerrainRenderer.invalidateAll();
								final nextCampaign = campaign;
								final nextCampaignLevel = campaignLevel;
								if (nextCampaign != null && nextCampaignLevel != null) {
									final nextPortalPlayer:LevelPlayerOptions = {
										entityId: character.id,
										initialHealth: character.vitals.health,
										aquaticProfile: contentRegistry.defaultAquaticProfile()
									};
									switch preloadPortal({
										store: contentStore,
										campaign: nextCampaign,
										sourceLevel: nextCampaignLevel,
										sourceView: levelView,
										nextGeneration: generationSequence.allocate(),
										playerOptions: nextPortalPlayer
									}, contentRegistry, contentRegistry) {
										case CampaignPortalNotDeclared:
										case CampaignPortalReady(portal):
											preparedPortal = portal;
											Sys.println("caxecraft: campaign-portal=" + portal.destination().id.text());
										case CampaignPortalPreloadRejected(_):
											Sys.println("caxecraft: campaign portal rejected; ordinary loading remains available");
									}
								}
								resetMotionThisFrame = true;
								if (requestedFromCampaignMenu) {
									screen = startSelectedCampaign(screen);
									recapturedThisFrame = true;
									Raylib.DisableCursor();
								}
								Sys.println("caxecraft: campaign-level=" + levelLabel + " generation=" + Std.string(selected.value()));
							}
					}
				if (requestedCampaignPortal != null && !destinationPublished) {
					preparedPortal = null;
					pendingCampaignLevel = destination;
					pendingCampaignLabel = destination.id.text();
					loadingFramePresented = false;
					screen = beginLoading(screen);
					Raylib.EnableCursor();
				} else if (!destinationPublished) {
					// The present level goes on. An authored exit stays open for another try.
					if (requestedFromAuthoredExit)
						session.keepExitOpen();
					showLevelProblem(levelProblems, requestedFromAuthoredExit ? NextLevelUnavailable(loadProblem) : ChosenLevelUnavailable(loadProblem),
						levelLabel, uiCatalog);
				}
				if (requestedFromAuthoredExit) {
					pendingCampaignLevel = null;
					pendingCampaignLabel = "";
					loadingFramePresented = false;
					screen = finishLoading(screen);
					recapturedThisFrame = true;
					Raylib.DisableCursor();
				}
			}

			final spawnTransform = levelView.spawnTransform();
			if (quitPressed)
				quit = true;
			if (hotbarSelection >= 0)
				inventory = Inventory.select(inventory, hotbarSelection);
			if (hotbarCycle != 0)
				inventory = Inventory.cycle(inventory, hotbarCycle);
			var conversationOwnedInput = false;
			final openConversation = conversation;
			// A defeat covers the talk. The player stands up first, and then nothing of it is lost.
			if (screenIsPlaying(screen) && openConversation != null && activeDialogue != null && !characterIsDefeated(character.vitals)) {
				conversationOwnedInput = true;
				final line = levelView.presentation().dialogueLine(activeDialogue, openConversation.lineIndex, scenarioLocale(locale));
				final lineCount = levelView.presentation().dialogueLineCount(activeDialogue);
				switch advanceConversation(openConversation, line.length, lineCount, Std.int(frameSeconds * 1000.0), interactPressed, riseHeld) {
					case ConversationContinues(next):
						conversation = next;
					case ConversationCloses:
						activeDialogue = waitingTalks.shift();
						conversation = activeDialogue == null ? null : beginConversation();
				}
				accumulator = 0.0;
				jumpQueued = false;
				swordQueued = false;
			} else if (screenIsPlaying(screen) && interactPressed) {
				if (characterIsDefeated(character.vitals)) {
					final revival = session.reviveLocalPlayerAt(spawnPlayer(session.worldView(), spawnTransform));
					character = revival.character;
					if (!revival.resolved)
						levelFault = true;
					else {
						final revivedHeading = headingForSpawn(spawnTransform);
						lookX = revivedHeading.x;
						lookY = revivedHeading.y;
						lookZ = revivedHeading.z;
						cameraWaterBlend = 0.0;
						accumulator = 0.0;
						resetMotionThisFrame = true;
					}
				} else {
					// A deliberate aim takes priority over a nearby talk prompt.
					// Resolve it now so a key press between ticks cannot get lost.
					final view = session.playerCamera(PlayerCameraMode.FirstPerson, character.body, lookX, lookY, lookZ);
					switch aimedPickup(session, levelView, itemDrops, view) {
						case PlacedItem(index):
							switch takePlaced(session, levelView, contentRegistry, inventory, index) {
								case Stored(updated):
									inventory = updated;
									pickupAmount = 0;
									pickupFrames = 90;
									audio.play(SoundCue.PickUp);
								case Equipped(wearer):
									character = wearer;
									aquaticEquipmentFrames = 120;
									audio.play(SoundCue.PickUp);
								case NoRoom:
									inventoryFullReason = InventoryFullReason.GroundItem;
									inventoryFullFrames = 90;
								case EventRejected:
									showLevelProblem(levelProblems, RulesBusy, levelLabel, uiCatalog);
							}
						case LooseItem(index):
							final collection = collectAimed(itemDrops, inventory, index);
							inventory = collection.inventory;
							itemDrops = collection.remaining;
							if (collection.collected > 0) {
								audio.play(SoundCue.PickUp);
								pickupAmount = collection.healingCollected;
								pickupFrames = 90;
							}
							if (collection.refused != InventoryFullReason.None) {
								inventoryFullReason = collection.refused;
								inventoryFullFrames = 90;
							}
						case NoPickup:
							switch nearestAvailableInteraction(session, levelView) {
								case NoAvailableInteraction:
									session.askCompanion(lookX, lookZ);
								case DialogueInteraction(id):
									if (!session.interactWithActor(id)) showLevelProblem(levelProblems, RulesBusy, levelLabel, uiCatalog);
								case StatefulObjectInteraction(id):
									if (!session.interactWithStatefulObject(id)) showLevelProblem(levelProblems, RulesBusy, levelLabel, uiCatalog);
							}
					}
					// Nothing answers after the rules stopped, so say why again.
					final stopped = session.ruleFailure();
					if (stopped != null && availableInteractionPrompt != InteractionPrompt.NoInteractionPrompt)
						levelProblems.report(RulesStopped(stopped));
				}
			}

			final playScreenFrame = advancePlayScreenFrame({
				screen: screen,
				focused: focused,
				playerDefeated: characterIsDefeated(character.vitals),
				pausePressed: pausePressed && !menuUsesInput,
				resumeRequested: resumeRequested,
				questionOpened: questionOpened
			});
			screen = playScreenFrame.screen;
			if (playScreenFrame.clearQueuedJump)
				jumpQueued = false;
			if (playScreenFrame.resetSimulationClock)
				accumulator = 0.0;
			if (playScreenFrame.resetMotion)
				resetMotionThisFrame = true;
			if (playScreenFrame.recapturedThisFrame)
				recapturedThisFrame = true;
			switch playScreenFrame.pointer {
				case PreservePointer:
				case CapturePointer:
					Raylib.DisableCursor();
				case ReleasePointer:
					Raylib.EnableCursor();
			}

			// These are read-only projections of one closed state, not independent
			// flags. A fixed tick can begin a campaign handoff later in this frame;
			// gameplay mutations after that tick therefore re-read the live screen.
			final onTitle = screenShowsTitle(screen);
			final onCampaignSelect = screenShowsCampaignSelection(screen);
			final onLoading = screenShowsLoading(screen);
			final onMyWorlds = screenShowsMyWorlds(screen);
			final onEditor = screenShowsEditor(screen);
			final paused = screenPausesSimulation(screen);
			final captured = screenCapturesPointer(screen);
			#if caxecraft_pilot_runtime
			var runtimePilotFrameAccepted = true;
			var observedLevel = levelLabel;
			if (onCampaignSelect) {
				final selectedCampaign = campaign;
				if (selectedCampaign != null)
					observedLevel = selectedCampaign.levelAt(selectedCampaignLevelIndex).id.text();
			}
			final observedObjective = currentObjectiveId == null ? "none" : currentObjectiveId.text();
			final observedDialogue = activeDialogue == null ? "none" : activeDialogue.text();
			final observedJournal = latestJournalId == null ? "none" : latestJournalId.text();
			final observedScreen = onTitle ? "title" : onCampaignSelect ? "campaign" : onLoading ? "loading" : onMyWorlds ? "my-worlds" : onEditor ? "editor" : paused ? "paused" : "playing";
			final observedMode = selectedMode == GameMode.Creative ? "creative" : "adventure";
			final observedMedium = if (character.aquatic.medium == AquaticMedium.Dry) "dry" else if (character.aquatic.medium == AquaticMedium.Wading)
				"wading" else if (character.aquatic.medium == AquaticMedium.Floating) "floating" else "submerged";
			final observedEquipment = aquaticEquipmentName(initialView);
			final observedStatefulObjectIds:Array<String> = [];
			final observedStatefulObjectStates:Array<String> = [];
			final pilotLevelView = levelView;
			for (index in 0...pilotLevelView.statefulObjectCount()) {
				final authoredId = pilotLevelView.statefulObjectIdAt(index);
				final state = session.statefulObjectState(authoredId);
				observedStatefulObjectIds.push(authoredId.text());
				observedStatefulObjectStates.push(state == null ? "missing" : state.text());
			}
			switch runtimePilot.observe(activeRuntimePilotFrame, {
				screen: observedScreen,
				mode: observedMode,
				level: observedLevel,
				objective: observedObjective,
				dialogue: observedDialogue,
				journal: observedJournal,
				generation: activeLevel.generationId().value(),
				publications: activeLevel.publicationCount(),
				cellX: Std.int(character.body.x),
				cellY: Std.int(character.body.y),
				cellZ: Std.int(character.body.z),
				aquaticMedium: observedMedium,
				aquaticEquipment: observedEquipment,
				lanterns: Inventory.countUse(inventory, ItemUse.LightSource),
				sand: Inventory.countPlacing(inventory, BlockKind.Sand),
				statefulObjectIds: observedStatefulObjectIds,
				statefulObjectStates: observedStatefulObjectStates
			}) {
				case RuntimePilotFrameAccepted:
				case RuntimePilotFrameRejected(diagnostic):
					runtimePilotFrameAccepted = false;
					quit = true;
					Sys.println('caxecraft: runtime Piloscript mismatch at ${diagnostic.source}:${diagnostic.line}: ${diagnostic.message}');
			}
			#end
			var editorNavigationCommand = NavigationCommand.None;
			var editorActionForFrame = EditorScreenAction.StayInEditor;
			var myWorldsActionForFrame = MyWorldsAction.StayInMyWorlds;
			#if !caxecraft_pilot
			if (onEditor || onMyWorlds)
				editorNavigationCommand = editorNavigation.advance(samplePrimaryGamepad(), frameSeconds);
			else
				editorNavigation.release();
			#end
			#if caxecraft_pilot
			// The editor pilot submits a title and voxel gestures through the
			// same screen methods used by native input. It bypasses only the
			// operating system's keyboard and mouse delivery so repeated
			// headless runs remain deterministic. Selecting the newly painted
			// cell also gives the framebuffer oracle a specific 3D outline.
			// One held controller direction moves immediately, repeats after the
			// production delay, then repeats at the production interval. The
			// twelve held moves land on Play before the south face button
			// confirms it through the same device-neutral screen handler.
			final editorPilotFrame = applyEditorPilotFrame(pilotName, onEditor, frameCount, editorScreen);
			if (pilotName == PilotScriptName.EditorShell && onEditor && frameCount == 8)
				// Earlier checkpoints retain the default locale; the final card/save
				// frame proves the same native editor through the next validated locale.
				locale = uiCatalog.nextLocale(locale);
			editorNavigationCommand = editorPilotFrame.navigationCommand;
			#if caxecraft_pilot_runtime
			// Live play uses the same three menu actions on every menu.
			if (onEditor || onMyWorlds)
				editorNavigationCommand = if (pausePressed) NavigationCommand.Cancel else if (menuConfirmPressed) NavigationCommand.Confirm else
					if (menuNextPressed) NavigationCommand.Down else NavigationCommand.None;
			#end
			placedBlocks += editorPilotFrame.placedBlockCount;
			rejectedEdits += editorPilotFrame.rejectedEditCount;
			editorTerrainPatchDirtyChunks += editorPilotFrame.terrainPatchDirtyChunks;
			editorTerrainPatchFallbacks += editorPilotFrame.terrainPatchFallbackCount;
			#end
			final lookFrame = advancePlayerLookFrame({
				mode: cameraMode,
				lookX: lookX,
				lookY: lookY,
				lookZ: lookZ,
				captured: captured,
				blockedByConversation: conversationOwnedInput,
				togglePressed: cameraTogglePressed,
				yawDelta: lookYaw,
				pitchDelta: lookPitch,
				jumpPressed: jumpPressed,
				jumpQueued: jumpQueued
			});
			cameraMode = lookFrame.mode;
			lookX = lookFrame.lookX;
			lookY = lookFrame.lookY;
			lookZ = lookFrame.lookZ;
			jumpQueued = lookFrame.jumpQueued;
			if (captured && !conversationOwnedInput && !recapturedThisFrame)
				flightControl.noteInput(flyPressed, jumpPressed, descendHeld);
			else
				flightControl.forgetInput();
			final movementPolicy = playerMovementPolicy(selectedMode, screen == AppScreen.EditorTestPlay, inputAllowsFlight);

			if (captured
				&& !conversationOwnedInput
				&& !recapturedThisFrame
				&& primaryPressed
				&& selectedMode == GameMode.Adventure
				&& Inventory.selectedUse(inventory) == ItemUse.MeleeSword)
				swordQueued = true;
			if (captured && !conversationOwnedInput && !recapturedThisFrame && (primaryPressed || secondaryPressed))
				workQueued = true;
			// A live agent alternates between a bounded action batch and an
			// observation. Hold the world while it decides what to do next, just as
			// the pause menu holds the world for a human player. Otherwise breath,
			// enemies, and content logic continue while no input can be supplied.
			if (!paused && !conversationOwnedInput #if caxecraft_pilot_runtime && !(agentSession && agentWaiting) #end)
				accumulator += frameSeconds;
			#if caxecraft_render_benchmark
			final updateStarted = Raylib.GetTime();
			#end
			if (screenPausesSimulation(screen) || conversation != null)
				running = false;
			// Inner fixed-step loop: a slow rendered frame may need several gameplay
			// ticks, while a fast frame may need none. Every tick receives the same
			// documented duration, so game rules never depend on frame rate.
			while (!levelFault && !screenPausesSimulation(screen) && conversation == null && accumulator >= FIXED_SECONDS) {
				// Water owns a bounded amount of work per game tick. A large leak
				// therefore continues over later ticks without freezing a frame.
				final direction = worldDirection(moveForward, moveRight, lookX, lookZ);
				final damagePolicy = selectedMode == GameMode.Adventure ? CharacterDamagePolicy.Survival : CharacterDamagePolicy.Invulnerable;
				flightControl.prepareTick(session, movementPolicy);
				final inWater = character.aquatic.medium != AquaticMedium.Dry;
				final intent = flightControl.tickIntent(session.playerIsFlying(), direction.x, direction.z, jumpQueued, inWater, riseHeld, descendHeld,
					runHeld);
				final gameTick = session.tick({
					intent: intent,
					damagePolicy: damagePolicy,
					waterUpdateBudget: 64,
					inventory: inventory
				});
				running = ranOnDryGround(character, intent, gameTick.character);
				character = gameTick.character;
				inventory = gameTick.inventory;
				for (drop in gameTick.itemDrops)
					itemDrops = withItemDrop(itemDrops, drop);
				itemDrops = session.settleGifts(itemDrops);
				session.stepCompanion(lookX, lookZ, workQueued);
				workQueued = false;
				final flow = gameTick.flow;
				if (flow != null) {
					if (screen == AppScreen.EditorTestPlay && editorScreen != null)
						editorScreen.observeFlowTrace(flow.trace);
					final failure = flow.failure;
					if (failure != null)
						showLevelProblem(levelProblems, RulesStopped(failure), screen == AppScreen.EditorTestPlay ? "editor Test Play" : levelLabel, uiCatalog);
					#if caxecraft_pilot
					if (flow.firedRules.length > 0)
						flowRuleObserved = true;
					#end
					if (flow.diagnostics.length == 0) {
						for (event in flow.presentation)
							switch event {
								case FlowPresentationEvent.DialogueRequested(id):
									if (conversation == null) {
										activeDialogue = id;
										conversation = beginConversation();
									} else if (!queueTalk(waitingTalks, id))
										Sys.println('caxecraft: too many talks at once; ${id.text()} is not shown');
								case FlowPresentationEvent.JournalAdded(id):
									latestJournalId = id;
								case FlowPresentationEvent.EffectRequested(effect, _):
									audio.playEffect(effect);
								case FlowPresentationEvent.ObjectiveChanged(_, Complete):
									audio.play(SoundCue.Goal);
									shortSigns.goalReached();
								case _:
							}
						#if caxecraft_pilot
						final beforeObjective = currentObjectiveId;
						final afterObjective = flow.activeObjective;
						if ((beforeObjective == null && afterObjective != null)
							|| (beforeObjective != null && afterObjective == null)
							|| (beforeObjective != null && afterObjective != null && beforeObjective.text() != afterObjective.text()))
							objectiveChangeObserved = true;
						#end
						// On the way out the old goal stays, because the next level brings its own.
						if (gameTick.exitRequest == null && !session.exitWaitsForTalk())
							currentObjectiveId = flow.activeObjective;
					}
				}
				final exit = gameTick.exitRequest;
				if (exit != null) {
					if (screen == AppScreen.EditorTestPlay)
						showLevelProblem(levelProblems, ExitInTestPlay(exit), "editor Test Play", uiCatalog);
					else if (selectedMode != GameMode.Adventure) {
						// Creative keeps its level. The exit asks again when the player comes back.
						session.keepExitOpen();
						shortSigns.exitStaysClosed();
					} else if (!acceptsCampaignExit(screen)) {
						Sys.println("caxecraft: ignored campaign exit outside active Adventure play: " + exit.text());
					} else {
						switch resolveCampaignExit(campaign, campaignLevel, exit) {
							case ExitUnavailable(detail):
								session.keepExitOpen();
								showLevelProblem(levelProblems, NextLevelUnavailable(detail), levelLabel, uiCatalog);
							case ExitLeadsTo(transition, nextLevel):
								final portal = preparedPortal;
								if (portal != null && portal.matches(transition)) {
									// Its picture stays in the doorway until the level itself opens.
									pendingCampaignPortal = portal;
								} else {
									pendingCampaignLevel = nextLevel;
									pendingCampaignLabel = nextLevel.id.text();
									loadingFramePresented = false;
									screen = beginLoading(screen);
									Raylib.EnableCursor();
								}
								accumulator = 0.0;
								jumpQueued = false;
						}
					}
				}
				#if caxecraft_pilot
				if (pilotName == PilotScriptName.AquaticGear) {
					if (character.aquatic.medium == AquaticMedium.Submerged)
						submersionObserved = true;
					if (submersionObserved && character.aquatic.medium == AquaticMedium.Dry)
						waterExitObserved = true;
				}
				#end
				if (gameTick.committed)
					motionHistory = advanceMotion(motionHistory, character.body);
				cameraWaterBlend = gameTick.immersion.cameraBlend;
				if (!gameTick.committed)
					levelFault = true;
				if (!characterIsDefeated(character.vitals)) {
					var pickupIndex = 0;
					while (pickupIndex < levelView.loadedItemCount()) {
						final loadedItem = levelView.loadedItemAt(pickupIndex);
						if (session.authoredItemIsActive(pickupIndex)
							&& authoredItemIsInRange(character.body.x, character.body.y, character.body.z, loadedItem.xMilli, loadedItem.yMilli,
								loadedItem.zMilli)) {
							switch takePlaced(session, levelView, contentRegistry, inventory, pickupIndex) {
								case Stored(updated):
									inventory = updated;
									pickupAmount = 0;
									pickupFrames = 90;
									audio.play(SoundCue.PickUp);
								case Equipped(wearer):
									character = wearer;
									aquaticEquipmentFrames = 120;
									audio.play(SoundCue.PickUp);
								case NoRoom:
									// A held key must not keep a refusal over other prompts.
								case EventRejected:
									showLevelProblem(levelProblems, RulesBusy, levelLabel, uiCatalog);
							}
						}
						pickupIndex++;
					}
				}
				if (selectedMode == GameMode.Adventure) {
					if (!characterIsDefeated(character.vitals)) {
						final actorTick = session.stepAuthoredActorControllers(gameTick.tickIndex, damagePolicy);
						switch actorTick.status {
							case ControllersAdvanced:
								availableInteractionPrompt = InteractionPrompt.NoInteractionPrompt;
								for (event in session.actorControllerEventSnapshots())
									switch event {
										case NoControllerEvent:
										case InteractionAvailable(source):
											if (levelView.hasDialogueActor(source)) availableInteractionPrompt = InteractionPrompt.TalkInteractionPrompt;
										case LocalPlayerAttack(_):
										case DropRequested(source, drop):
											final dropItem = contentRegistry.dropItemById(drop);
											final quantity = contentRegistry.dropQuantityById(drop);
											final defeatedActor = session.readCharacter(source);
											if (dropItem == null || quantity <= 0 || !defeatedActor.id.isValid()) levelFault = true; else {
												itemDrops = withItemDrop(itemDrops, itemDropFromDefeatedCharacter(defeatedActor, dropItem, quantity));
												enemyDefeatedFrames = 120;
											}
									}
							case ControllerModelRejected(_, _) | ControlledCharacterMissing(_) | CharacterCommandRejected(_) | LocalAttackCommandRejected(_):
								levelFault = true;
						}
					}
					final actorPhases = session.actorControllerStateSnapshots();
					final tickEnemies = observeEnemies(session, levelView, actorPhases);
					if (!dialogueActorsAreValid(session, levelView, actorPhases) || tickEnemies == null)
						levelFault = true;
					enemies = tickEnemies == null ? [] : tickEnemies;
					swordCombat = stepSwordCombat(swordCombat);
					// A blocking conversation can begin during this same fixed tick,
					// after a device press already queued a strike. The engine cancels
					// that unsafe overlap; reloadable content still owns when and which
					// dialogue begins.
					if (swordQueued && conversation == null) {
						// The nearest enemy in reach takes the swing, even one that
						// cannot be hurt right now; with no enemy in reach, or none in
						// the level, the swing simply misses.
						final swordStrike = decideSwordStrike(swordCombat, inventory, character.vitals, enemyCharacters(enemies), character.body.x,
							character.body.z, lookX, lookZ);
						switch swordStrike {
							case Struck(targetIndex):
								final struckEnemyId = enemies[targetIndex].entityId;
								if (session.characterAcceptsMeleeDamage(struckEnemyId)) {
									final swordItem = Inventory.selectedItem(inventory);
									final damage = swordItem == null ? null : session.damageCharacter({
										target: struckEnemyId,
										amount: 1,
										cause: CharacterDamageCause.LocalPlayerItem(swordItem.id)
									});
									if (damage == null || !damage.resolved)
										showLevelProblem(levelProblems, RulesBusy, levelLabel, uiCatalog);
									else if (damage.damageApplied > 0)
										strikeHitFrames = 16;
								}
							case NotStruck(_):
						}
						swordCombat = afterSwordCombat(swordStrikeDecision(swordStrike), swordCombat);
						swordQueued = false;
					}
				}
				jumpQueued = false;
				accumulator -= FIXED_SECONDS;
			}
			#if caxecraft_render_benchmark
			if (frameCount >= 2)
				measuredUpdateMicroseconds += Std.int((Raylib.GetTime() - updateStarted) * 1000000.0);
			#end

			// Selection is authoritative gameplay: it originates at the latest committed
			// body, never at the presentation-only camera position below.
			// Gameplay always aims from the committed eye. Behind-player mode moves
			// only the later interpolated render camera, so view preference cannot
			// change mining, placing, talking, or combat reach.
			final interactionView = session.playerCamera(PlayerCameraMode.FirstPerson, character.body, lookX, lookY, lookZ);
			final hit = VoxelRaycast.trace(session.worldView(), interactionView.interactionOriginX, interactionView.interactionOriginY,
				interactionView.interactionOriginZ, interactionView.interactionDirectionX, interactionView.interactionDirectionY,
				interactionView.interactionDirectionZ, PICK_DISTANCE, session.freeSkyHeight(), session.levelWidth());
			if (screenCapturesPointer(screen) && conversation == null && !conversationOwnedInput && !recapturedThisFrame && primaryPressed) {
				if (!characterIsDefeated(character.vitals)) {
					if (selectedMode == GameMode.Adventure) {
						if (Inventory.selectedUse(inventory) != ItemUse.MeleeSword
							&& hit.hit
							&& playerCanMine(character.aquatic, character.aquaticProfile)) {
							final minedCoordinate = World.coord(hit.cellX, hit.cellY, hit.cellZ);
							#if caxecraft_pilot
							final sandBefore = Inventory.countPlacing(inventory, BlockKind.Sand);
							#end
							final minedItem = contentRegistry.itemDroppedByBlock(queryWorld(session.worldView(), minedCoordinate));
							final mining = session.mineTerrain(minedCoordinate, inventory, minedItem);
							inventory = mining.inventory;
							if (mining.outcome == MiningOutcome.Collected) {
								terrainRenderer.invalidate(minedCoordinate);
								audio.play(SoundCue.Mine);
							}
							#if caxecraft_pilot
							if (mining.outcome == MiningOutcome.Collected) {
								removedBlocks++;
								if (Inventory.countPlacing(inventory, BlockKind.Sand) == sandBefore + 1)
									sandMinedObserved = true;
							}
							#end
							if (mining.outcome == MiningOutcome.InventoryFull) {
								#if caxecraft_pilot
								rejectedEdits++;
								#end
								inventoryFullReason = InventoryFullReason.BlockStack;
								inventoryFullFrames = 90;
							}
							if (mining.outcome == MiningOutcome.FlowEventUnavailable)
								showLevelProblem(levelProblems, RulesBusy, levelLabel, uiCatalog);
						}
					} else if (hit.hit) {
						final removedCoordinate = World.coord(hit.cellX, hit.cellY, hit.cellZ);
						final removed = session.removeTerrain(removedCoordinate);
						if (removed) {
							terrainRenderer.invalidate(removedCoordinate);
							audio.play(SoundCue.Mine);
						} else if (!session.rulesHaveRoomForBlockChange(removedCoordinate, BlockKind.Air))
							showLevelProblem(levelProblems, RulesBusy, levelLabel, uiCatalog);
						#if caxecraft_pilot
						if (removed)
							removedBlocks++;
						#end
					}
				}
			}
			if (screenCapturesPointer(screen) && conversation == null && !conversationOwnedInput && secondaryPressed) {
				if (!characterIsDefeated(character.vitals)) {
					final selectedItem = Inventory.selectedItem(inventory);
					final selectedItemType = selectedItem == null ? null : selectedItem.id;
					final recovery = session.useSelectedRecovery(inventory, selectedItemType);
					character = recovery.character;
					if (!recovery.resolved)
						showLevelProblem(levelProblems, RulesBusy, levelLabel, uiCatalog);
					else if (recovery.decision != RecoveryDecision.NotRecoveryItem) {
						recoveryFeedback = recovery.decision;
						recoveryFeedbackFrames = 90;
						inventory = recovery.inventory;
					} else if (hit.hit) {
						final placement = World.coord(hit.previousX, hit.previousY, hit.previousZ);
						final selectedBlock = Inventory.selectedBlock(inventory);
						final hasItem = Inventory.countAt(inventory, inventory.selected) > 0;
						final placementItemType = selectedMode == GameMode.Adventure ? selectedItemType : null;
						if (!hasItem
							|| !World.isPlaceable(selectedBlock)
							|| !playerCanPlaceAt(character.body, placement)
							|| (selectedMode == GameMode.Adventure && placementItemType == null)
							|| !session.placeTerrain(placement, selectedBlock, placementItemType)) {
							if (hasItem && !session.rulesHaveRoomForBlockChange(placement, selectedBlock, placementItemType))
								showLevelProblem(levelProblems, RulesBusy, levelLabel, uiCatalog);
							else {
								placementBlockedFrames = 60;
								placementAboveLevel = placement.y >= World.HEIGHT;
							}
							#if caxecraft_pilot
							rejectedEdits++;
							#end
						} else {
							terrainRenderer.invalidate(placement);
							audio.play(SoundCue.Place);
							#if caxecraft_pilot
							placedBlocks++;
							#end
							if (selectedMode == GameMode.Adventure)
								inventory = Inventory.consumeSelected(inventory);
						}
					}
				}
			}
			if (placementBlockedFrames > 0)
				placementBlockedFrames--;
			if (!screenPausesSimulation(screen)) {
				// Build a new list only on a frame where a drop is in reach.
				if (anyItemDropInRange(itemDrops, character.body.x, character.body.y, character.body.z)) {
					final collection = collectItemDropsInRange(itemDrops, inventory, character.body.x, character.body.y, character.body.z);
					inventory = collection.inventory;
					itemDrops = collection.remaining;
					if (collection.collected > 0) {
						audio.play(SoundCue.PickUp);
						pickupAmount = collection.healingCollected;
						pickupFrames = 90;
					}
					if (collection.refused != InventoryFullReason.None) {
						inventoryFullReason = collection.refused;
						inventoryFullFrames = 90;
					}
				}
			}
			if (strikeHitFrames > 0)
				strikeHitFrames--;
			if (enemyDefeatedFrames > 0)
				enemyDefeatedFrames--;
			if (pickupFrames > 0)
				pickupFrames--;
			if (inventoryFullFrames > 0) {
				inventoryFullFrames--;
				if (inventoryFullFrames == 0)
					inventoryFullReason = InventoryFullReason.None;
			}
			if (recoveryFeedbackFrames > 0)
				recoveryFeedbackFrames--;
			if (aquaticEquipmentFrames > 0)
				aquaticEquipmentFrames--;
			// Presentation samples the session after every semantic command. The app
			// never publishes a whole replacement character, so a later fixed tick
			// cannot overwrite damage, recovery, revival, or equipped capabilities
			// that existed only in a temporary frame variable.
			final committedView = session.view();
			if (!committedView.valid)
				levelFault = true;
			else
				character = committedView.localPlayer;
			final wornEquipment = committedView.aquaticEquipment;
			final aimed = aimedPickup(session, levelView, itemDrops, interactionView);
			availableInteractionPrompt = aimed == NoPickup ? promptForAvailableInteraction(nearestAvailableInteraction(session,
				levelView)) : InteractionPrompt.PickupInteractionPrompt;
			final presentationActorPhases = session.actorControllerStateSnapshots();
			final presentationEnemies = observeEnemies(session, levelView, presentationActorPhases);
			if (!dialogueActorsAreValid(session, levelView, presentationActorPhases) || presentationEnemies == null)
				levelFault = true;
			enemies = presentationEnemies == null ? [] : presentationEnemies;
			final dialogueActors = dialogueActorSnapshots(session, levelView);
			final completedTicks = committedView.completedTicks;
			if (resetMotionThisFrame)
				motionHistory = resetMotion(character.body);

			// Rendering intentionally trails the simulation by at most one fixed tick.
			// That small delay turns 20 Hz committed motion into smooth display-rate
			// camera motion without guessing a future position or changing collision.
			final renderPosition = sampleMotion(motionHistory, accumulator, FIXED_SECONDS);
			#if caxecraft_pilot
			if (pilotName == PilotScriptName.SmoothMotion) {
				final xBetween = motionHistory.previous.x != motionHistory.current.x
					&& renderPosition.x != motionHistory.previous.x
					&& renderPosition.x != motionHistory.current.x;
				final yBetween = motionHistory.previous.y != motionHistory.current.y
					&& renderPosition.y != motionHistory.previous.y
					&& renderPosition.y != motionHistory.current.y;
				final zBetween = motionHistory.previous.z != motionHistory.current.z
					&& renderPosition.z != motionHistory.previous.z
					&& renderPosition.z != motionHistory.current.z;
				if (xBetween || yBetween || zBetween)
					interpolationObserved = true;
			}
			#end
			final presentationBody = createPlayer(renderPosition.x, renderPosition.y, renderPosition.z);
			final cameraView = session.playerCamera(cameraMode, presentationBody, lookX, lookY, lookZ);
			final eyeX = cameraView.positionX;
			final eyeY = cameraView.positionY;
			final eyeZ = cameraView.positionZ;
			final camera = Camera3D.make(Vector3.fromFloat(eyeX, eyeY, eyeZ), Vector3.fromFloat(cameraView.targetX, cameraView.targetY, cameraView.targetZ),
				Vector3.fromFloat(0.0, 1.0, 0.0), c.Float32.fromFloat(PLAYER_VIEW_DEGREES), CameraProjection.Perspective);
			#if caxecraft_pilot
			var visibleBlocks = 0;
			var terrainDrawCalls = 0;
			var visibleTerrainFaces = 0;
			var rebuiltTerrainChunks = 0;
			var totalRebuiltTerrainChunks = 0;
			var terrainCacheValid = true;
			#end
			// Drawing occurs once per outer frame after all available fixed steps. It
			// must observe committed state and must not advance simulation itself.
			Raylib.BeginDrawing();
			if (onTitle) {
				TitleMenu.draw(ui, titleTexture, titleTextureReady, wordmarkTexture, wordmarkTextureReady, selectedMode, myWorldsHighlighted, locale,
					uiCatalog, levelView.adventureTagline(scenarioLocale(locale)), promptDevice);
			} else if (onCampaignSelect) {
				final selectedCampaign = campaign;
				if (selectedCampaign == null)
					screen = closeCampaignSelection(screen);
				else
					CampaignMenu.draw(ui, titleTexture, titleTextureReady, wordmarkTexture, wordmarkTextureReady, selectedCampaign, locale, uiCatalog,
						selectedCampaignLevelIndex, levelView.scenarioTitle(scenarioLocale(locale)), levelView.adventureTagline(scenarioLocale(locale)),
						promptDevice);
				drawLevelProblem(ui,
					campaignMenuLayout(Raylib.GetScreenWidth(), Raylib.GetScreenHeight(), selectedCampaign == null ? 0 : selectedCampaign.levelCount(),
						0).problem,
					18, levelProblems.text(uiCatalog, locale, LevelProblemReader.AdventurePlayer));
			} else if (onLoading) {
				drawCampaignLoading(ui, pendingCampaignLabel, locale, uiCatalog);
			} else if (onMyWorlds) {
				final copiedTitle = levelView.scenarioTitle(scenarioLocale(locale));
				if (languagePressed)
					locale = uiCatalog.nextLocale(locale);
				// The press that opened this list belongs to the title, so the list
				// reads input only from the next frame.
				if (myWorldsAtFrameStart && focused) {
					final rowBefore = myWorlds.selection();
					myWorldsActionForFrame = myWorlds.advance(editorNavigationCommand, locale, copiedTitle);
					if (myWorlds.selection() != rowBefore)
						audio.play(SoundCue.Menu);
				}
				myWorlds.draw(titleTexture, titleTextureReady, locale, copiedTitle);
			} else if (onEditor && editorScreen != null) {
				editorActionForFrame = editorScreen.draw(locale, editorNavigationCommand, {
					shared: hudResources,
					terrainTexture: terrainTexture,
					terrainTextureReady: terrainTextureReady,
					adventureTerrainTexture: adventureTerrainTexture,
					adventureTerrainTextureReady: adventureTerrainTextureReady,
					runtimeTextures: runtimeTextures
				});
			} else {
				#if caxecraft_pilot
				if (screen == AppScreen.EditorTestPlay)
					renderedEditorTestPlayGeneration = frameLevelOwner.generationId().value();
				#end
				final hasEnvironment = levelView.hasAuthoredEnvironment();
				Raylib.ClearBackground(hasEnvironment ? Color.rgbaClamped(levelView.environmentSkyRed(), levelView.environmentSkyGreen(),
					levelView.environmentSkyBlue()) : CaxecraftPalette.sky());
				Raylib.BeginMode3D(camera);
				var portal = preparedPortal;
				if (screen == AppScreen.EditorTestPlay)
					portal = null;
				final portalVisible = portal != null && portal.visibleFrom(renderPosition.x, renderPosition.z);
				if (hasEnvironment) {
					drawWorldSunAndClouds(levelView.environmentHasSun(), levelView.environmentSunX(), levelView.environmentSunY(),
						levelView.environmentSunZ(), levelView.environmentSunRadiusMilli(), levelView.environmentCloudCount(),
						levelView.environmentCloudSpeedMilli(), levelView.environmentCloudSeed(), eyeX, eyeY, eyeZ, completedTicks * FIXED_SECONDS);
					final horizonMask = !portalVisible ? levelView.environmentHorizonMask() : levelView.environmentHorizonMask() & ~portal.sourceHorizonEdgeMask();
					distantHorizonRenderer.configure(levelView.authoredWorldWidth(), horizonMask);
					distantHorizonRenderer.draw(session.worldView(), terrainTexture, terrainTextureReady, adventureTerrainTexture,
						adventureTerrainTextureReady, levelView.waterPresentationCell());
				}
				#if caxecraft_observe_terrain
				// Keep warmup counts visible. The host subtracts this snapshot without
				// resetting sticky protocol errors or moving draw arguments out of the interval.
				if (observedTerrainFrames == 2)
					writeTerrainIntervalSnapshot(Warmup, observedTerrainFrames, observedPortalFrames);
				IntervalObserver.begin();
				#end
				#if caxecraft_render_benchmark
				final terrainStarted = Raylib.GetTime();
				#end
				if (portalVisible) {
					final preview = portal.staged();
					portalTerrainRenderer.drawTranslated(preview.session().worldView(), preview.session().levelWidth(), terrainTexture, terrainTextureReady,
						adventureTerrainTexture, adventureTerrainTextureReady, renderPosition.x, renderPosition.z, portal.offsetX(), portal.offsetY(),
						portal.offsetZ());
				}
				final renderCounters = terrainRenderer.draw(session.worldView(), session.levelWidth(), terrainTexture, terrainTextureReady,
					adventureTerrainTexture, adventureTerrainTextureReady, renderPosition.x, renderPosition.z);
				#if caxecraft_render_benchmark
				if (frameCount >= 2) {
					measuredTerrainMicroseconds += Std.int((Raylib.GetTime() - terrainStarted) * 1000000.0);
					measuredPreparationMicroseconds += renderCounters.preparationMicroseconds;
					measuredTerrainFrames++;
				}
				#end
				#if caxecraft_observe_terrain
				IntervalObserver.end();
				observedTerrainFrames++;
				if (portalVisible)
					observedPortalFrames++;
				#end
				// Draw solid authored props before transparent billboards. A sprite can
				// then be hidden by a wall without its transparent rectangle reserving
				// depth that a later prop needs.
				final sight = cameraSight(cameraView, Raylib.GetScreenWidth(), Raylib.GetScreenHeight());
				drawStatefulObjects(sight, contentRegistry, session, levelView, entityTexture, entityTextureReady, itemTexture, itemTextureReady,
					adventureItemTexture, adventureItemTextureReady, terrainTexture, terrainTextureReady, runtimeTextures, runtimeModels, modelAnimations,
					frameLevelOwner.generationId().value(), completedTicks);
				final sprites = runtimeTextures.sprites;
				sprites.begin(camera);
				if (cameraView.avatarVisible)
					drawPlayerAvatar(runtimeTextures, renderPosition.x, renderPosition.y, renderPosition.z);
				drawActors(runtimeTextures, dialogueActors, levelView, enemies, itemDrops);
				drawCompanion(contentRegistry, runtimeTextures, committedView.companion, lookX, lookZ, accumulator / FIXED_SECONDS);
				AuthoredItemRenderer.drawWorldItems(contentRegistry, sprites, session.authoredItemsView(), levelView, itemTexture, itemTextureReady,
					adventureItemTexture, adventureItemTextureReady, runtimeTextures);
				AuthoredItemRenderer.drawItemDrops(contentRegistry, sprites, itemDrops, itemTexture, itemTextureReady, adventureItemTexture,
					adventureItemTextureReady, runtimeTextures);
				// Opaque objects have written their depth. Blend submerged sprite
				// rows first, water second, and the remaining dry rows last.
				if (terrainTextureReady && levelView.waterPresentationCell() >= 0) {
					underwaterSprites.begin(camera);
					sprites.splitUnderwater(session.worldView(), underwaterSprites);
					underwaterSprites.draw(camera);
				}
				if (portalVisible) {
					final preview = portal.staged();
					portalWaterRenderer.drawTranslated(preview.session().worldView(), terrainTexture, terrainTextureReady,
						preview.level().waterPresentationCell(), eyeX, eyeY, eyeZ, portal.offsetX(), portal.offsetY(), portal.offsetZ());
				}
				final waterCounters = waterRenderer.draw(session.worldView(), terrainTexture, terrainTextureReady, levelView.waterPresentationCell(), eyeX,
					eyeY, eyeZ);
				final totalVisible = renderCounters.visible + waterCounters.visible;
				final totalDrawCalls = renderCounters.drawCalls + waterCounters.drawCalls;
				#if caxecraft_pilot
				visibleBlocks = totalVisible;
				terrainDrawCalls = totalDrawCalls;
				visibleTerrainFaces = renderCounters.faces;
				rebuiltTerrainChunks = renderCounters.rebuiltChunks;
				totalRebuiltTerrainChunks = renderCounters.totalRebuiltChunks;
				terrainCacheValid = renderCounters.cacheValid;
				#end
				sprites.draw(camera);
				if (hit.hit)
					Raylib.DrawCubeWires(Vector3.fromFloat(hit.cellX + 0.5, hit.cellY + 0.5, hit.cellZ + 0.5), c.Float32.fromFloat(1.04),
						c.Float32.fromFloat(1.04), c.Float32.fromFloat(1.04), CaxecraftPalette.selection());
				Raylib.EndMode3D();
				if (cameraWaterBlend > 0.0) {
					final overlayAlpha = Std.int(105.0 * cameraWaterBlend);
					Raylib.DrawRectangle(0, 0, Raylib.GetScreenWidth(), Raylib.GetScreenHeight(), CaxecraftPalette.underwaterOverlay(overlayAlpha));
				}
				final conversationSpeaker = conversation == null
					|| activeDialogue == null ? null : levelView.presentation().dialogueSpeaker(activeDialogue, conversation.lineIndex);
				final problemReader = levelProblemReader(screen, selectedMode);
				final enemyAlert = alertEnemy(enemies, character.body.x, character.body.z);
				final enemyAlertWords = enemyAlertText(levelView.presentation(), enemyAlert, scenarioLocale(locale));
				enemyAlertIsShown = goalSignMustWait(enemyAlertWords, availableInteractionPrompt);
				final hudView:HudView = {
					debugMetricsVisible: debugHudVisible,
					metrics: {
						visibleBlocks: totalVisible,
						drawCalls: totalDrawCalls,
						renderedFrames: frameCount,
						completedTicks: completedTicks
					},
					character: {
						x: character.body.x,
						z: character.body.z,
						vitals: character.vitals,
						aquaticEquipmentCode: wornEquipment == null ? -1 : contentRegistry.itemStorageCode(wornEquipment.item),
						aquaticEquipmentVisible: aquaticEquipmentFrames > 0,
						running: running,
						flying: session.playerIsFlying(),
						headSubmerged: character.aquatic.headSubmerged,
						breathTicks: character.aquatic.breathTicks,
						maximumBreathTicks: character.aquaticProfile.maximumBreathTicks
					},
					feedback: {
						placementBlocked: placementBlockedFrames > 0,
						placementAboveLevel: placementAboveLevel,
						strikeHit: strikeHitFrames > 0,
						enemyDefeated: enemyDefeatedFrames > 0,
						answerSign: shortSigns.answerSign(),
						goalSign: shortSigns.goalSign(enemyAlertIsShown),
						pickedUp: pickupFrames > 0,
						pickupAmount: pickupAmount,
						inventoryFullReason: inventoryFullReason,
						recoveryDecision: recoveryFeedback,
						recoveryVisible: recoveryFeedbackFrames > 0,
						levelProblem: levelProblems.text(uiCatalog, locale, problemReader),
						stoppedLevelSign: session.ruleFailure() != null
						&& levelProblems.current() == null ? stoppedLevelSign(uiCatalog, locale, problemReader) : ""},
					paused: paused,
					pauseMenu: pauseMenu.view(),
					soundStatus: audio.status(),
					pointerCaptured: captured,
					promptDevice: promptDevice,
					hit: hit,
					mode: selectedMode,
					locale: locale,
					inventory: inventory,
					conversation: conversation,
					activeDialogue: activeDialogue,
					conversationSpeaker: conversationSpeaker,
					conversationSpeakerName: levelView.presentation().speakerName(conversationSpeaker, scenarioLocale(locale)),
					conversationPortraitAsset: levelView.dialogueActorPresentationAsset(conversationSpeaker),
					conversationPortraitCell: levelView.dialogueActorPresentationCell(conversationSpeaker),
					interactionPrompt: availableInteractionPrompt,
					interactionName: availableInteractionPrompt == InteractionPrompt.UseInteractionPrompt ? usableObjectName(session, levelView,
						scenarioLocale(locale)) : "",
					companionNotice: companionNotice(session, uiCatalog, locale, promptDevice, lookX, lookZ),
					enemyAlert: enemyAlert,
					enemyAlertText: enemyAlertWords,
					levelTitle: levelView.scenarioTitle(scenarioLocale(locale)),
					objectiveTitle: levelView.objectiveTitle(currentObjectiveId, scenarioLocale(locale)),
					hasJournal: latestJournalId != null,
					journalTitle: latestJournalId == null ? "" : levelView.presentation().journalTitle(latestJournalId, scenarioLocale(locale)),
					journalBody: latestJournalId == null ? "" : levelView.presentation().journalBody(latestJournalId, scenarioLocale(locale)),
					presentation: levelView.presentation()
				};
				drawHud(ui, hudView, hudResources, runtimeTextures, contentRegistry, uiCatalog);
				#if caxecraft_pilot
				// The way out must never flash: a goal and a next level that the last frame
				// showed stay until the switch. A door out of view, or no goal, is no flash.
				if ((goalWasShown && hudView.objectiveTitle.length == 0 && (pendingCampaignPortal != null || session.exitWaitsForTalk()))
					|| (doorwayWasShown && pendingCampaignPortal != null && !portalVisible)) {
					Sys.println("caxecraft: the way out was empty before the next level opened");
					quit = true;
				}
				goalWasShown = hudView.objectiveTitle.length > 0;
				doorwayWasShown = portalVisible;
				#end
			}
			drawQuestion(ui, uiCatalog, locale, pauseMenu.view(), Raylib.GetScreenWidth(), Raylib.GetScreenHeight());
			#if caxecraft_pilot
			#if caxecraft_pilot_runtime
			final pilotComplete = agentSession ? false : runtimePilot.complete(frameCount);
			#else
			final pilotComplete = PilotScript.complete(pilotName, frameCount);
			#end
			#if caxecraft_render_benchmark
			if (pilotComplete)
				drawPilotTelemetry(pilotName, pilotInputHash, frameCount + 1, completedTicks, character.body, session.worldView(), hit, removedBlocks,
					placedBlocks, rejectedEdits, visibleBlocks, terrainDrawCalls, character.vitals.health, inventory.selected, conversation != null,
					anyEnemyStanding(enemies), onTitle, onEditor, paused, captured, wornEquipment != null, interpolationObserved, reviewScreenshotObserved,
					submersionObserved, waterExitObserved, sandMinedObserved, flowRuleObserved, objectiveChangeObserved, visibleTerrainFaces,
					rebuiltTerrainChunks, totalRebuiltTerrainChunks, terrainCacheValid, measuredTerrainMicroseconds, measuredTerrainFrames,
					measuredUpdateMicroseconds, measuredPreparationMicroseconds, activeLevel.generationId().value(), activeLevel.publicationCount(),
					firstEditorTestPlayGeneration, lastEditorTestPlayGeneration, renderedEditorTestPlayGeneration, editorTestPlayStarts, editorTestPlayStops,
					editorTestPlayTicks, editorTerrainPatchDirtyChunks, editorTerrainPatchFallbacks);
			#else
			if (pilotComplete)
				drawPilotTelemetry(pilotName, pilotInputHash, frameCount + 1, completedTicks, character.body, session.worldView(), hit, removedBlocks,
					placedBlocks, rejectedEdits, visibleBlocks, terrainDrawCalls, character.vitals.health, inventory.selected, conversation != null,
					anyEnemyStanding(enemies), onTitle, onEditor, paused, captured, wornEquipment != null, interpolationObserved, reviewScreenshotObserved,
					submersionObserved, waterExitObserved, sandMinedObserved, flowRuleObserved, objectiveChangeObserved, visibleTerrainFaces,
					rebuiltTerrainChunks, totalRebuiltTerrainChunks, terrainCacheValid, 0, 0, 0, 0, activeLevel.generationId().value(),
					activeLevel.publicationCount(), firstEditorTestPlayGeneration, lastEditorTestPlayGeneration, renderedEditorTestPlayGeneration,
					editorTestPlayStarts, editorTestPlayStops, editorTestPlayTicks, editorTerrainPatchDirtyChunks, editorTerrainPatchFallbacks);
			#end
			final compiledPilotScreenshot = pilotScreenshotAt(pilotName, frameCount);
			var capturePilotFrame = pilotComplete || compiledPilotScreenshot != null;
			#if caxecraft_pilot_runtime
			final runtimeCheckpoint = runtimePilot.checkpointAt(activeRuntimePilotFrame);
			final agentResponseReady = agentSession && !agentWaiting && runtimePilot.complete(activeRuntimePilotFrame + 1);
			if (runtimeCheckpoint != null && runtimePilotFrameAccepted)
				capturePilotFrame = true;
			if (agentResponseReady && runtimePilotFrameAccepted)
				capturePilotFrame = true;
			#end
			// Submit this frame before reading it. `EndDrawing()` would otherwise
			// swap the buffers first, causing Raylib's screenshot function to read
			// the previous frame on a double-buffered desktop window.
			if (capturePilotFrame)
				Rlgl.FlushBatch();
			if (compiledPilotScreenshot != null) {
				final observed = captureCompiledPilotScreenshot(compiledPilotScreenshot);
				if (pilotScreenshotIsReview(compiledPilotScreenshot))
					reviewScreenshotObserved = observed;
			}
			#if caxecraft_pilot_runtime
			if ((runtimeCheckpoint != null || agentResponseReady) && runtimePilotFrameAccepted) {
				final observationScreenshot = agentResponseReady ? "caxecraft-agent-session.png" : runtimeCheckpointScreenshot(runtimeCheckpoint.label);
				final observationSequence = agentObservationSequence + 1;
				if (agentResponseReady)
					reviewScreenshotObserved = capturePilotScreenshot("caxecraft-agent-session.png");
				else if (runtimeCheckpoint.label == "title-selection")
					reviewScreenshotObserved = capturePilotScreenshot("caxecraft-pilot-runtime-title-selection.png");
				else if (runtimeCheckpoint.label == "campaign-selection")
					reviewScreenshotObserved = capturePilotScreenshot("caxecraft-pilot-runtime-campaign-selection.png");
				else if (runtimeCheckpoint.label == "level-selection")
					reviewScreenshotObserved = capturePilotScreenshot("caxecraft-pilot-runtime-level-selection.png");
				else
					reviewScreenshotObserved = capturePilotScreenshot("caxecraft-pilot-runtime-final.png");
				final recentEvents:Array<String> = [];
				if (placementBlockedFrames > 0)
					recentEvents.push(placementAboveLevel ? "placement-above-level" : "placement-blocked");
				if (strikeHitFrames > 0)
					recentEvents.push("strike-hit");
				if (enemyDefeatedFrames > 0)
					recentEvents.push("enemy-defeated");
				if (character.vitals.safeTicks > 0)
					recentEvents.push("player-attacked");
				if (pickupFrames > 0)
					recentEvents.push("item-collected");
				if (recoveryFeedbackFrames > 0)
					recentEvents.push("recovery-used");
				final defeated = characterIsDefeated(character.vitals);
				final talking = conversation != null;
				if (levelProblems.current() != null) {
					if (levelProblemIsVisible(screen, defeated, talking))
						recentEvents.push("level-problem");
				} else {
					if (session.ruleFailure() != null && stoppedSignIsVisible(screen, defeated, talking))
						recentEvents.push("level-stopped");
				}
				if ((screen == AppScreen.Playing || screen == AppScreen.Paused)
					&& hudReplacementState(defeated, paused, talking) == DefeatedHud)
					recentEvents.push("defeat-panel");
				if (shortSigns.answerSign() == UiMessage.ExitForAdventure)
					recentEvents.push("exit-for-adventure");
				final openQuestion = pauseMenu.question();
				if (openQuestion != null)
					recentEvents.push("question:" + questionName(openQuestion));
				final interaction = aimed != NoPickup ? "pick-up" : switch nearestAvailableInteraction(session, levelView) {
					case NoAvailableInteraction: session.companionInteractionAvailable(lookX, lookZ) ? "ask-companion" : "none";
					case DialogueInteraction(id): "talk:" + authoredDialogueId(levelView, id);
					case StatefulObjectInteraction(id): "use:" + id.text();
				};
				final playerCellX = Std.int(character.body.x);
				final playerCellY = Std.int(character.body.y);
				final playerCellZ = Std.int(character.body.z);
				Sys.println("CAXECRAFT_AGENT_OBSERVATION=" + renderAgentWorldObservation({
					sequence: observationSequence,
					terminal: agentResponseReady,
					frame: frameCount,
					tick: completedTicks,
					screen: observedScreen,
					mode: observedMode,
					level: observedLevel,
					objective: observedObjective,
					dialogue: observedDialogue,
					journal: observedJournal,
					interaction: interaction,
					aquaticMedium: observedMedium,
					aquaticEquipment: aquaticEquipmentName(committedView),
					position: {
						xMilli: Std.int(character.body.x * 1000.0),
						yMilli: Std.int(character.body.y * 1000.0),
						zMilli: Std.int(character.body.z * 1000.0),
						cellX: playerCellX,
						cellY: playerCellY,
						cellZ: playerCellZ
					},
					heading: {xMilli: Std.int(lookX * 1000.0), yMilli: Std.int(lookY * 1000.0), zMilli: Std.int(lookZ * 1000.0)},
					vitals: {
						health: character.vitals.health,
						safeTicks: character.vitals.safeTicks,
						breathTicks: character.aquatic.breathTicks,
						maximumBreathTicks: character.aquaticProfile.maximumBreathTicks
					},
					inventory: agentInventory(inventory),
					target: agentTarget(hit, session.worldView()),
					nearby: agentNearby(session, levelView, character, lookX, lookZ),
					terrainRadius: runtimePilot.inspectionRadius(),
					terrain: agentTerrain(session.worldView(), session.levelWidth(), playerCellX, playerCellY, playerCellZ, runtimePilot.inspectionRadius()),
					events: recentEvents,
					screenshot: reviewScreenshotObserved ? observationScreenshot : "none"
				}));
				agentObservationSequence = observationSequence;
			}
			if (agentSession && !agentWaiting) {
				if (agentResponseReady) {
					agentWaiting = true;
				}
				runtimePilotFrame++;
			}
			#end
			if (pilotComplete)
				Raylib.TakeScreenshot("caxecraft-pilot-state.png");
			#end
			Raylib.EndDrawing();
			#if caxecraft_pilot
			// The second editor test ends by a fault instead of Escape, so the pilot
			// proves that the draft and the open game survive one.
			if (pilotName == PilotScriptName.EditorShell && screen == AppScreen.EditorTestPlay && editorTestPlayStarts == 2)
				levelFault = true;
			#end
			if (screen != AppScreen.EditorTestPlay) {
				if (levelFault && levelFaultClosesGame(screen))
					quit = true;
				levelFault = false;
			}
			switch myWorldsActionForFrame {
				case StayInMyWorlds:
				case LeaveMyWorlds:
					audio.play(SoundCue.Menu);
					screen = closeMyWorlds(screen);
				case EditWorld(editor):
					audio.play(SoundCue.Menu);
					editorScreen = editor;
					screen = openEditor(screen);
			}
			switch editorActionForFrame {
				case StayInEditor:
				case LeaveEditor:
					if (editorScreen != null && editorScreen.closesGameAfterLeaving())
						quit = true;
					final movedTo = editorScreen == null ? 0 : editorScreen.movedToNumber();
					editorScreen = null;
					screen = closeEditor(screen);
					myWorlds.enter(locale);
					if (movedTo > 0)
						myWorlds.tellNewNumber(locale, movedTo);
				case StartTestPlay(canonical, testKit):
					final ordinaryPlayer = activeLevel.session().view().localPlayer;
					final proposedRuntime = new EditorTestPlayRuntime(contentRegistry, contentRegistry, generationSequence);
					switch proposedRuntime.start({
						canonical: canonical,
						playerOptions: {
							entityId: ordinaryPlayer.id,
							initialHealth: ordinaryPlayer.vitals.health,
							// Test Play starts with the starter kit, so no worn suit either.
							aquaticProfile: contentRegistry.defaultAquaticProfile()
						}
					}) {
						case EditorTestPlayRejected(_):
							proposedRuntime.stop();
							finishEditorScreenTest(editorScreen, false);
						case EditorTestPlayStarted:
							final testOwner = proposedRuntime.level();
							if (testOwner == null) {
								finishEditorScreenTest(editorScreen, false);
							} else {
								final testLevel = testOwner.level();
								final testSession = testOwner.session();
								final testView = testSession.view();
								final testPhases = testSession.actorControllerStateSnapshots();
								final testEnemies = observeEnemies(testSession, testLevel, testPhases);
								if (!testView.valid
									|| testEnemies == null
									|| !dialogueActorsAreValid(testSession, testLevel, testPhases)) {
									proposedRuntime.stop();
									finishEditorScreenTest(editorScreen, false);
								} else if (editorScreen == null || !editorScreen.beginTestPlay()) {
									proposedRuntime.stop();
									finishEditorScreenTest(editorScreen, false);
								} else {
									final snapshot:EditorTestPlayShellSnapshot = {
										inventory: inventory,
										conversation: conversation,
										activeDialogue: activeDialogue,
										waitingTalks: waitingTalks,
										latestJournalId: latestJournalId,
										currentObjectiveId: currentObjectiveId,
										availableInteractionPrompt: availableInteractionPrompt,
										enemies: enemies,
										swordCombat: swordCombat,
										itemDrops: itemDrops,
										cameraWaterBlend: cameraWaterBlend,
										cameraMode: cameraMode,
										lookX: lookX,
										lookY: lookY,
										lookZ: lookZ,
										accumulator: accumulator,
										motionHistory: motionHistory,
										jumpQueued: jumpQueued,
										swordQueued: swordQueued,
										placementBlockedFrames: placementBlockedFrames,
										placementAboveLevel: placementAboveLevel,
										strikeHitFrames: strikeHitFrames,
										enemyDefeatedFrames: enemyDefeatedFrames,
										pickupFrames: pickupFrames,
										pickupAmount: pickupAmount,
										inventoryFullFrames: inventoryFullFrames,
										inventoryFullReason: inventoryFullReason,
										recoveryFeedback: recoveryFeedback,
										recoveryFeedbackFrames: recoveryFeedbackFrames,
										aquaticEquipmentFrames: aquaticEquipmentFrames,
										campaignLevel: campaignLevel,
										pendingCampaignLevel: pendingCampaignLevel,
										pendingCampaignPortal: pendingCampaignPortal,
										pendingCampaignLabel: pendingCampaignLabel,
										loadingFramePresented: loadingFramePresented,
										levelLabel: levelLabel,
										selectedCampaignLevelIndex: selectedCampaignLevelIndex,
										preparedPortal: preparedPortal
									};
									activeEditorTestPlay = {
										runtime: proposedRuntime,
										snapshot: snapshot,
										generationId: testOwner.generationId().value()
									};
									#if caxecraft_pilot
									editorTestPlayStarts++;
									lastEditorTestPlayGeneration = testOwner.generationId().value();
									if (firstEditorTestPlayGeneration == 0)
										firstEditorTestPlayGeneration = lastEditorTestPlayGeneration;
									#end
									inventory = testKit;
									conversation = null;
									activeDialogue = null;
									waitingTalks = [];
									latestJournalId = null;
									currentObjectiveId = testLevel.initialObjectiveId();
									availableInteractionPrompt = promptForAvailableInteraction(nearestAvailableInteraction(testSession, testLevel));
									enemies = testEnemies;
									swordCombat = startSwordCombat();
									itemDrops = [];
									cameraWaterBlend = 0.0;
									cameraMode = PlayerCameraMode.FirstPerson;
									final testHeading = headingForSpawn(testLevel.spawnTransform());
									lookX = testHeading.x;
									lookY = testHeading.y;
									lookZ = testHeading.z;
									accumulator = 0.0;
									motionHistory = resetMotion(testView.localPlayer.body);
									jumpQueued = false;
									swordQueued = false;
									placementBlockedFrames = 0;
									strikeHitFrames = 0;
									enemyDefeatedFrames = 0;
									pickupFrames = 0;
									pickupAmount = 0;
									inventoryFullFrames = 0;
									inventoryFullReason = InventoryFullReason.None;
									recoveryFeedback = RecoveryDecision.NotRecoveryItem;
									recoveryFeedbackFrames = 0;
									aquaticEquipmentFrames = 0;
									terrainRenderer.invalidateAll();
									editorNavigation.release();
									shortSigns.clear();
									screen = beginEditorTestPlay(screen);
									Raylib.DisableCursor();
								}
							}
					}
			}
			if (onLoading)
				loadingFramePresented = true;
			frameCount++;
		}

		#if caxecraft_observe_terrain
		writeTerrainIntervalSnapshot(Complete, observedTerrainFrames, observedPortalFrames);
		#end

		final unfinishedEditorTestPlay = activeEditorTestPlay;
		if (unfinishedEditorTestPlay != null) {
			unfinishedEditorTestPlay.runtime.stop();
			activeEditorTestPlay = null;
			finishEditorScreenTest(editorScreen, false);
		}
		Raylib.EnableCursor();
		audio.close();
		runtimeModels.unload();
		runtimeTextures.unload();
		if (adventureTerrainTextureReady)
			CaxecraftTextures.unload(adventureTerrainTexture);
		if (terrainTextureReady)
			CaxecraftTextures.unload(terrainTexture);
		if (entityTextureReady)
			CaxecraftTextures.unload(entityTexture);
		if (adventureItemTextureReady)
			CaxecraftTextures.unload(adventureItemTexture);
		if (itemTextureReady)
			CaxecraftTextures.unload(itemTexture);
		if (hudTextureReady)
			CaxecraftTextures.unload(hudTexture);
		if (wordmarkTextureReady)
			CaxecraftTextures.unload(wordmarkTexture);
		if (titleTextureReady)
			CaxecraftTextures.unload(titleTexture);
		ui.unload();
		Raylib.CloseWindow();
	}

	/**
		Draw the daylight source at one fixed world position.

		The old sun used screen coordinates, so mouse look could not move it. This
		world-space sphere now obeys the same camera transform as terrain. Its
		north-east position also matches the brighter terrain faces.
	**/
	static function drawWorldSunAndClouds(hasSun:Bool, sunX:Int, sunY:Int, sunZ:Int, sunRadiusMilli:Int, cloudCount:Int, cloudSpeedMilli:Int, cloudSeed:Int,
			eyeX:Float, eyeY:Float, eyeZ:Float, simulationSeconds:Float):Void {
		// A celestial body has a stable direction, not a nearby map coordinate. It
		// follows player translation but never mouse rotation, so walking across a
		// finite level cannot leave the sun behind or make it stick to the viewport.
		if (hasSun) {
			final center = Vector3.fromFloat(eyeX + sunX, eyeY + sunY, eyeZ + sunZ);
			final radius = sunRadiusMilli / 1000.0;
			Raylib.DrawSphere(center, c.Float32.fromFloat(radius), CaxecraftPalette.sunCore());
			Raylib.DrawSphere(center, c.Float32.fromFloat(radius * 1.4), CaxecraftPalette.sunGlow());
		}
		final cloudSpeed = cloudSpeedMilli / 1000.0;
		var index = 0;
		while (index < cloudCount) {
			final noise = positiveEnvironmentNoise(cloudSeed, index);
			final along = noise % 101 - 50.0;
			final distance = 48.0 + Std.int(noise / 101) % 25;
			final baseX = switch index % 4 {
				case 0 | 2: along;
				case 1: distance;
				case _: -distance;
			};
			final baseZ = switch index % 4 {
				case 0: -distance;
				case 1 | 3: along;
				case _: distance;
			};
			drawCloud(eyeX, eyeY, eyeZ, simulationSeconds, baseX, baseZ, cloudSpeed, noise % 3);
			index++;
		}
	}

	/** Stable authored cloud variation that never reads the wall clock. */
	static inline function positiveEnvironmentNoise(seed:Int, index:Int):Int
		return (seed * 1103515245 + index * 12345 + 1013904223) & 0x7fffffff;

	/** Draw one deterministic moving cloud from a few soft block volumes. */
	static function drawCloud(eyeX:Float, eyeY:Float, eyeZ:Float, simulationSeconds:Float, baseX:Float, baseZ:Float, speed:Float, variant:Int):Void {
		var relativeX = baseX + simulationSeconds * speed;
		while (relativeX > 72.0)
			relativeX -= 144.0;
		final x = eyeX + relativeX;
		final y = eyeY + 20.0 + variant * 2.2;
		final z = eyeZ + baseZ;
		final bright = Color.rgba(239, 246, 238, 225);
		final shade = Color.rgba(199, 219, 216, 205);
		Raylib.DrawCube(Vector3.fromFloat(x, y, z), c.Float32.fromFloat(12.0), c.Float32.fromFloat(2.2), c.Float32.fromFloat(5.0), bright);
		Raylib.DrawCube(Vector3.fromFloat(x - 4.0, y + 1.3, z), c.Float32.fromFloat(5.0), c.Float32.fromFloat(2.0), c.Float32.fromFloat(4.0), bright);
		Raylib.DrawCube(Vector3.fromFloat(x + 3.5, y + 1.0, z + 0.4), c.Float32.fromFloat(6.0), c.Float32.fromFloat(2.5), c.Float32.fromFloat(4.5), bright);
		Raylib.DrawCube(Vector3.fromFloat(x, y - 1.2, z), c.Float32.fromFloat(10.0), c.Float32.fromFloat(0.7), c.Float32.fromFloat(4.2), shade);
	}

	/** Turn one closed campaign-load failure into a path-and-stage console hint. */
	static function campaignLevelLoadFailure(error:CampaignLevelLoadError):String {
		return switch error {
			case CampaignLevelSourceRejected(path, _): "source read failed for " + path;
			case CampaignLevelLengthMismatch(path, expected, actual):
				"length changed for "
				+ path
				+ " (expected "
				+ Std.string(expected)
				+ ", found "
				+ Std.string(actual)
				+ ")";
			case CampaignLevelHashMismatch(path, _): "SHA-256 receipt changed for " + path;
			case CampaignLevelRuntimeRejected(path, _): "runtime validation failed for " + path;
		};
	}

	#if caxecraft_pilot

	#if caxecraft_pilot_runtime
	/** Fingerprint one request so one malformed file reports only once. */
	static function agentRequestBytesHash(bytes:Bytes):Int {
		var hash = -2128831035;
		for (index in 0...bytes.length)
			hash = (hash ^ bytes.get(index)) * 16777619;
		return hash;
	}

	/** Select the fixed review image that belongs to one admitted checkpoint. */
	static function runtimeCheckpointScreenshot(label:String):String {
		if (label == "title-selection")
			return "caxecraft-pilot-runtime-title-selection.png";
		if (label == "campaign-selection")
			return "caxecraft-pilot-runtime-campaign-selection.png";
		if (label == "level-selection")
			return "caxecraft-pilot-runtime-level-selection.png";
		return "caxecraft-pilot-runtime-final.png";
	}

	/** Name the worn suit for a pilot observation, or `none`. */
	static function aquaticEquipmentName(view:GameView):String {
		final equipment = view.aquaticEquipment;
		return equipment == null ? "none" : equipment.item.text();
	}

	/** Recover the authored dialogue ID that matches one validated runtime ID. */
	static function authoredDialogueId(level:PlayableLevelView, entityId:EntityId):String {
		for (index in 0...level.dialogueActorCount())
			if (level.dialogueActorIdAt(index) == entityId)
				return level.dialogueActorAuthoredIdAt(index).text();
		return "missing";
	}
	#end

	/**
	 * Capture one flushed review frame and immediately observe its published file.
	 *
	 * Raylib's screenshot function has no return value. Its `FileExists` query is
	 * therefore the smallest native success observation available without adding
	 * a second filesystem runtime to the game. The runner deletes stale evidence
	 * before launch, so `true` can only describe this bounded process run.
	 */
	static inline function capturePilotScreenshot(fileName:c.CString):Bool {
		Raylib.TakeScreenshot(fileName);
		return Raylib.FileExists(fileName);
	}

	/** Execute one target-neutral compiled-pilot capture at the native edge. */
	static function captureCompiledPilotScreenshot(screenshot:PilotScreenshot):Bool {
		return switch screenshot {
			case Launch:
				#if caxecraft_pilot_secondary_locale
				capturePilotScreenshot("caxecraft-secondary-locale.png");
				#else
				capturePilotScreenshot("caxecraft-smoke.png");
				#end
			case Movement: capturePilotScreenshot("caxecraft-pilot-move.png");
			case Pause: capturePilotScreenshot("caxecraft-pilot-pause.png");
			case Combat: capturePilotScreenshot("caxecraft-pilot-combat.png");
			case Recovery: capturePilotScreenshot("caxecraft-pilot-recovery.png");
			case FullInventoryMining: capturePilotScreenshot("caxecraft-pilot-full-mining.png");
			case Resize: capturePilotScreenshot("caxecraft-pilot-resize.png");
			case AquaticGear: capturePilotScreenshot("caxecraft-pilot-aquatic-gear.png");
			case SmoothMotion: capturePilotScreenshot("caxecraft-pilot-smooth-motion.png");
			case EditorTerrainPrompt: capturePilotScreenshot("caxecraft-pilot-editor-terrain-prompt.png");
			case EditorTestPlay: capturePilotScreenshot("caxecraft-pilot-editor-play.png");
			case EditorText: capturePilotScreenshot("caxecraft-pilot-editor-text.png");
			case EditorAssets: capturePilotScreenshot("caxecraft-pilot-editor-assets.png");
			case EditorEnvironment: capturePilotScreenshot("caxecraft-pilot-editor-environment.png");
			case EditorReturn: capturePilotScreenshot("caxecraft-pilot-editor.png");
			case CampaignTravel: capturePilotScreenshot("caxecraft-pilot-campaign-travel.png");
		};
	}
	#end

	/** Restore the validated authored spawn, then recover if later edits blocked it. */
	static function spawnPlayer(cells:WorldView, transform:ScenarioTransform):CharacterBody {
		final spawnX = transform.xMilli / 1000.0;
		final spawnY = transform.yMilli / 1000.0;
		final spawnZ = transform.zMilli / 1000.0;
		return recoverPlayerSpawn(cells, createPlayer(spawnX, spawnY, spawnZ));
	}

	/**
		Find one controller phase in a copy-owned session observation.

		`valid` stays separate from the fallback phase so a missing actor cannot be
		drawn as a plausible state. The caller treats that mismatch as an ownership
		failure and exits the frame cleanly.
	**/
	static function observeActorPhase(states:Array<ActorControllerState>, id:EntityId, fallback:ActorControllerPhase):ActorPhaseObservation {
		for (state in states)
			if (state.characterId == id)
				return {valid: true, phase: state.phase};
		return {valid: false, phase: fallback};
	}

	/**
		Make sure that each published dialogue actor still has matching session state.

		A level transition replaces the view and session together. This check stops
		presentation if those owners disagree instead of hiding a missing actor.
	**/
	static function dialogueActorsAreValid(session:GameSession, level:PlayableLevelView, states:Array<ActorControllerState>):Bool {
		for (index in 0...level.dialogueActorCount()) {
			final id = level.dialogueActorIdAt(index);
			if (!session.readCharacter(id).id.isValid() || !observeActorPhase(states, id, ActorControllerPhase.Stationary).valid)
				return false;
		}
		return true;
	}

	/** Copy the committed dialogue characters before presentation starts. */
	static function dialogueActorSnapshots(session:GameSession, level:PlayableLevelView):Array<Character> {
		final actors:Array<Character> = [];
		for (index in 0...level.dialogueActorCount())
			actors.push(session.readCharacter(level.dialogueActorIdAt(index)));
		return actors;
	}

	/**
	 * Draw one honest synchronous campaign handoff between two playable maps.
	 *
	 * The campaign level ID comes from the validated reloadable manifest. The card
	 * deliberately has no progress bar because the next frame performs one bounded
	 * checked load rather than an asynchronous operation with measurable progress.
	 */
	static function drawCampaignLoading(ui:UiText, destinationLabel:String, locale:LocaleCursor, catalog:RuntimeUiCatalog):Void {
		final width = Raylib.GetScreenWidth();
		final height = Raylib.GetScreenHeight();
		final panelWidth = 460;
		final panelHeight = 150;
		final panelX = Std.int((width - panelWidth) / 2);
		final panelY = Std.int((height - panelHeight) / 2);
		Raylib.ClearBackground(CaxecraftPalette.sky());
		Raylib.DrawRectangle(panelX, panelY, panelWidth, panelHeight, CaxecraftPalette.hudPanel());
		Raylib.DrawRectangleLines(panelX, panelY, panelWidth, panelHeight, CaxecraftPalette.selection());
		drawUiText(ui, catalog, locale, UiMessage.MenuAdventure, panelX + 28, panelY + 24, 22, CaxecraftPalette.selection());
		ui.draw(destinationLabel, panelX + 28, panelY + 76, 30, CaxecraftPalette.hudText());
	}

	/**
		Draw Haxirio between the player body and a behind-player camera.

		The reviewed back-facing atlas cell is 1.42 metres tall, below the ordinary
		1.52-metre adult dialogue-actor sprite. A compact voxel silhouette remains
		visible if the runtime atlas is unavailable.
	**/
	static function drawPlayerAvatar(runtimeTextures:RuntimeTextureAtlasCatalog, x:Float, y:Float, z:Float):Void {
		if (runtimeTextures.drawActor("adventure-characters", 3, 3, Vector3.fromFloat(x, y, z), 1.42))
			return;
		Raylib.DrawCube(Vector3.fromFloat(x, y + 0.48, z), c.Float32.fromFloat(0.52), c.Float32.fromFloat(0.96), c.Float32.fromFloat(0.34),
			CaxecraftPalette.selection());
		Raylib.DrawCube(Vector3.fromFloat(x, y + 1.16, z), c.Float32.fromFloat(0.38), c.Float32.fromFloat(0.36), c.Float32.fromFloat(0.36),
			CaxecraftPalette.hudText());
	}

	/**
		Draw committed actor observations without advancing or reconstructing them.

		`GameSession` owns all characters and every enemy controller phase. This
		presentation helper reads the published dialogue list, the frame's enemy
		observations (possibly none) and the visible drops; it cannot change
		movement, health, or controller timing.
	**/
	static function drawActors(runtimeTextures:RuntimeTextureAtlasCatalog, dialogueActors:Array<Character>, level:PlayableLevelView,
			enemies:Array<EnemyObservation>, itemDrops:Array<ItemDropState>):Void {
		for (index in 0...level.dialogueActorCount()) {
			final actor = dialogueActors[index];
			final foot = Vector3.fromFloat(actor.body.x, actor.body.y, actor.body.z);
			final cell = level.dialogueActorPresentationCellAt(index);
			if (!runtimeTextures.drawActor(level.dialogueActorPresentationAssetAt(index), cell, cell, foot, caxecraft.app.AtlasLayout.dialogueHeight())) {
				Raylib.DrawCube(Vector3.fromFloat(actor.body.x, actor.body.y + 0.54, actor.body.z), c.Float32.fromFloat(0.50), c.Float32.fromFloat(0.86),
					c.Float32.fromFloat(0.42), CaxecraftPalette.selection());
				Raylib.DrawCube(Vector3.fromFloat(actor.body.x, actor.body.y + 1.18, actor.body.z), c.Float32.fromFloat(0.44), c.Float32.fromFloat(0.44),
					c.Float32.fromFloat(0.44), CaxecraftPalette.hudText());
				Raylib.DrawCube(Vector3.fromFloat(actor.body.x, actor.body.y + 1.41, actor.body.z), c.Float32.fromFloat(0.48), c.Float32.fromFloat(0.16),
					c.Float32.fromFloat(0.48), CaxecraftPalette.hudPanel());
			}
		}
		for (observed in enemies)
			drawEnemy(runtimeTextures, observed);
		// Healing drops keep their two red cubes; other items use their pack icon.
		for (berryDrop in itemDrops)
			if (berryDrop.active && berryDrop.item.use == ItemUse.ConsumeOneHeart) {
				Raylib.DrawCube(Vector3.fromFloat(berryDrop.x - 0.12, berryDrop.y, berryDrop.z), c.Float32.fromFloat(0.18), c.Float32.fromFloat(0.18),
					c.Float32.fromFloat(0.18), CaxecraftPalette.berry());
				Raylib.DrawCube(Vector3.fromFloat(berryDrop.x + 0.12, berryDrop.y, berryDrop.z), c.Float32.fromFloat(0.18), c.Float32.fromFloat(0.18),
					c.Float32.fromFloat(0.18), CaxecraftPalette.berry());
			}
	}

	/** Draw one standing enemy with the pose that matches its controller phase. */
	static function drawEnemy(runtimeTextures:RuntimeTextureAtlasCatalog, observed:EnemyObservation):Void {
		final enemy = observed.character;
		final enemyPhase = observed.phase;
		final enemyAsset = observed.presentationAsset;
		final enemyCell = observed.presentationCellIndex;
		if (!characterIsDefeated(enemy.vitals)) {
			final phaseCell = switch enemyPhase {
				case Roaring: enemyCell + 4;
				case Charging: enemyCell + 5;
				case TailSweep: enemyCell + 6;
				case Stunned: enemyCell + 7;
				case _: enemyCell;
			};
			final foot = Vector3.fromFloat(enemy.body.x, enemy.body.y, enemy.body.z);
			if (!runtimeTextures.drawActor(enemyAsset, enemyCell, phaseCell, foot, observed.standingHeight)) {
				final largeEncounter = observed.standingHeight > caxecraft.app.AtlasLayout.dialogueHeight();
				final fallbackWidth = largeEncounter ? 1.8 : 0.70;
				final fallbackHeight = largeEncounter ? 1.8 : 0.54;
				Raylib.DrawCube(Vector3.fromFloat(enemy.body.x, enemy.body.y + fallbackHeight * 0.5, enemy.body.z), c.Float32.fromFloat(fallbackWidth),
					c.Float32.fromFloat(fallbackHeight), c.Float32.fromFloat(fallbackWidth), CaxecraftPalette.damage());
				Raylib.DrawCube(Vector3.fromFloat(enemy.body.x, enemy.body.y + 0.66, enemy.body.z), c.Float32.fromFloat(0.50), c.Float32.fromFloat(0.34),
					c.Float32.fromFloat(0.50), CaxecraftPalette.selection());
			}
			if (enemyPhase == ActorControllerPhase.Windup
				|| enemyPhase == ActorControllerPhase.Roaring
				|| enemyPhase == ActorControllerPhase.TailSweep)
				Raylib.DrawCube(Vector3.fromFloat(enemy.body.x, enemy.body.y + 1.02, enemy.body.z), c.Float32.fromFloat(0.20), c.Float32.fromFloat(0.20),
					c.Float32.fromFloat(0.20), CaxecraftPalette.damage());
		}
	}

	/** Draw one immutable post-simulation HUD snapshot using borrowed textures. */
	static function drawHud(ui:UiText, view:HudView, resources:HudResources, runtimeTextures:RuntimeTextureAtlasCatalog,
			contentRegistry:caxecraft.content.RuntimeContentPack.RuntimeContentRegistry, uiCatalog:RuntimeUiCatalog):Void {
		final paused = view.paused;
		final mode = view.mode;
		final locale = view.locale;
		final inventory = view.inventory;
		final conversation = view.conversation;
		final vitals = view.character.vitals;
		final hudTexture = resources.hudTexture;
		final hudTextureReady = resources.hudTextureReady;
		final itemTexture = resources.itemTexture;
		final itemTextureReady = resources.itemTextureReady;
		final adventureItemTexture = resources.adventureItemTexture;
		final adventureItemTextureReady = resources.adventureItemTextureReady;
		final aquaticEquipmentCode = view.character.aquaticEquipmentCode;
		final headSubmerged = view.character.headSubmerged;
		final breathTicks = view.character.breathTicks;
		final maximumBreathTicks = view.character.maximumBreathTicks;
		final presentation = view.presentation;
		final width = Raylib.GetScreenWidth();
		final height = Raylib.GetScreenHeight();
		final centerX = Std.int(width / 2);
		final centerY = Std.int(height / 2);
		final layout:HudLayout = hudLayout(width, height, Inventory.SLOT_COUNT);
		final text = CaxecraftPalette.hudText();
		switch hudReplacementState(characterIsDefeated(vitals), paused, conversation != null) {
			case DefeatedHud:
				drawDefeat(ui, view, uiCatalog, width, height, text);
			case PausedHud:
				drawPause(ui, view, uiCatalog, width, height, text);
			case ConversationHud:
				drawConversation(ui, view, resources, runtimeTextures, uiCatalog, locale, width, height, text);
			case NormalHud:
				final targetAvailable = view.hit.hit || view.interactionPrompt != InteractionPrompt.NoInteractionPrompt;
				drawCrosshair(layout, hudTexture, hudTextureReady, centerX, centerY, targetAvailable, text);
				if (mode == GameMode.Adventure && view.objectiveTitle.length > 0)
					drawObjective(ui, layout, view.levelTitle, view.objectiveTitle, hudTexture, hudTextureReady, text);
				drawHotbar(inventory, contentRegistry, hudTexture, hudTextureReady, itemTexture, itemTextureReady, adventureItemTexture,
					adventureItemTextureReady, runtimeTextures, layout);
				// A package without these pictures only loses the mark; the movement does not change.
				if (view.character.flying)
					runtimeTextures.drawCell("flying-wing", 0, layout.movementMark.x, layout.movementMark.y, layout.movementMark.width,
						layout.movementMark.height);
				else if (view.character.running)
					runtimeTextures.drawCell("running-boot", 0, layout.movementMark.x, layout.movementMark.y, layout.movementMark.width,
						layout.movementMark.height);
				drawHealth(vitals, hudTexture, hudTextureReady, layout);
				if (aquaticEquipmentCode >= 0)
					AuthoredItemRenderer.drawItemIcon(contentRegistry, aquaticEquipmentCode, itemTexture, itemTextureReady, adventureItemTexture,
						adventureItemTextureReady, runtimeTextures, layout.equipment.x, layout.equipment.y, layout.equipment.width);
				if (headSubmerged)
					drawBreath(breathTicks, maximumBreathTicks, layout, width);
				drawEnemyAlert(ui, view, layout, uiCatalog, locale, text);
				drawActionNotice(ui, view, layout, uiCatalog, locale, text);
				drawLevelProblem(ui, layout.problem, layout.compact ? 13 : 18, view.feedback.levelProblem);
				if (view.feedback.stoppedLevelSign.length > 0)
					drawNoticePanel(ui, layout.stoppedSign, view.feedback.stoppedLevelSign, layout.compact ? 13 : 15, text, CaxecraftPalette.selection());
				if (view.debugMetricsVisible)
					drawDiagnostics(ui, view, layout, uiCatalog, locale, text);
				if (vitals.safeTicks > 15)
					Raylib.DrawRectangleLines(4, 4, width - 8, height - 8, CaxecraftPalette.damage());
		}
	}

	/** Draw the defeat panel as the highest-priority replacement state. */
	static function drawDefeat(ui:UiText, view:HudView, uiCatalog:RuntimeUiCatalog, width:Int, height:Int, color:Color):Void {
		final panel = hudModalLayout(width, height, false).defeat;
		Raylib.DrawRectangle(panel.x, panel.y, panel.width, panel.height, CaxecraftPalette.hudPanel());
		Raylib.DrawRectangleLines(panel.x, panel.y, panel.width, panel.height, CaxecraftPalette.damage());
		ui.drawIn(uiCatalog.text(view.locale, UiMessage.PlayerFallen), hudDefeatTitleText(panel), color);
		ui.drawIn(uiCatalog.text(view.locale, returnPromptMessage(view.promptDevice)), hudDefeatHelpText(panel), CaxecraftPalette.selection());
	}

	/** Draw pause or journal content as one replacement state. */
	static function drawPause(ui:UiText, view:HudView, uiCatalog:RuntimeUiCatalog, width:Int, height:Int, color:Color):Void {
		final hasJournal = view.hasJournal;
		if (view.pauseMenu.question != null)
			return;
		final modal = hudModalLayout(width, height, hasJournal);
		final panel = modal.pause;
		Raylib.DrawRectangle(panel.x, panel.y, panel.width, panel.height, CaxecraftPalette.hudPanel());
		Raylib.DrawRectangleLines(panel.x, panel.y, panel.width, panel.height, CaxecraftPalette.selection());
		drawUiText(ui, uiCatalog, view.locale, UiMessage.PauseTitle, panel.x + 30, panel.y + 18, 24, color);
		// A child who does not hear a sound can see here why the game is quiet.
		ui.drawIn(uiCatalog.text(view.locale, soundMessage(view.soundStatus)), hudSoundText(panel), CaxecraftPalette.selection());
		if (hasJournal) {
			ui.drawIn(view.journalTitle, hudJournalTitleText(panel), CaxecraftPalette.selection());
			ui.drawIn(view.journalBody, hudJournalBodyText(panel), color);
		}
		ui.drawIn(uiCatalog.text(view.locale, pauseHelpMessage(view.promptDevice)), hudPauseHelpText(panel), color);
		drawPauseButtons(ui, uiCatalog, view.locale, view.pauseMenu, width, modal.pauseButtonsTop);
		drawPauseControls(ui, view, uiCatalog, width, height, color);
	}

	/** Show the same control help as the title, so a player who forgot a key finds it in Pause. */
	static function drawPauseControls(ui:UiText, view:HudView, uiCatalog:RuntimeUiCatalog, width:Int, height:Int, color:Color):Void {
		final top = height - PAUSE_CONTROLS_HEIGHT;
		Raylib.DrawRectangle(0, top, width, PAUSE_CONTROLS_HEIGHT, CaxecraftPalette.hudPanel());
		if (view.mode == GameMode.Creative)
			ui.drawIn(uiCatalog.text(view.locale, flightControlsMessage(view.promptDevice)), hudFlightControlsText(width, height),
				CaxecraftPalette.selection());
		ui.drawIn(uiCatalog.text(view.locale, controlsMessage(view.promptDevice)), TitleMenu.controlsText(width, height), color);
		ui.drawIn(uiCatalog.text(view.locale, waterControlsMessage(view.promptDevice)), TitleMenu.waterControlsText(width, height), color);
	}

	/** Draw the reviewed crosshair cell, or a line fallback when the atlas is unavailable. */
	static function drawCrosshair(layout:HudLayout, hudTexture:Texture2D, hudTextureReady:Bool, centerX:Int, centerY:Int, targetAvailable:Bool,
			color:Color):Void {
		final size = layout.crosshairSize;
		if (hudTextureReady)
			CaxecraftAtlas.drawHudGlyph(hudTexture, HudGlyph.Crosshair, centerX - Std.int(size / 2), centerY - Std.int(size / 2), size);
		else {
			final arm = Std.int(size / 2);
			Raylib.DrawLine(centerX - arm, centerY, centerX - 3, centerY, color);
			Raylib.DrawLine(centerX + 3, centerY, centerX + arm, centerY, color);
			Raylib.DrawLine(centerX, centerY - arm, centerX, centerY - 3, color);
			Raylib.DrawLine(centerX, centerY + 3, centerX, centerY + arm, color);
		}
		if (targetAvailable) {
			final ringSize = size + 6;
			Raylib.DrawRectangleLines(centerX - Std.int(ringSize / 2), centerY - Std.int(ringSize / 2), ringSize, ringSize, CaxecraftPalette.selection());
		}
	}

	/** Keep the current authored objective visible without covering the world target. */
	static function drawObjective(ui:UiText, layout:HudLayout, levelLabel:String, objectiveTitle:String, hudTexture:Texture2D, hudTextureReady:Bool,
			color:Color):Void {
		final panel = layout.objective;
		Raylib.DrawRectangle(panel.x, panel.y, panel.width, panel.height, CaxecraftPalette.hudPanel());
		Raylib.DrawRectangleLines(panel.x, panel.y, panel.width, panel.height, CaxecraftPalette.selection());
		if (hudTextureReady)
			CaxecraftAtlas.drawHudGlyph(hudTexture, HudGlyph.QuestMarker, panel.x + 9, panel.y + 9, layout.compact ? 34 : 44);
		ui.drawIn(levelLabel, hudLevelTitleText(layout), CaxecraftPalette.selection());
		ui.drawIn(objectiveTitle, hudObjectiveText(layout), color);
	}

	/** Show one urgent enemy state, or else a reached goal, in the reserved upper notice region. */
	static function drawEnemyAlert(ui:UiText, view:HudView, layout:HudLayout, uiCatalog:RuntimeUiCatalog, locale:LocaleCursor, color:Color):Void {
		final goalSign = view.feedback.goalSign;
		final words = view.enemyAlertText.length > 0 ? view.enemyAlertText : goalSign != null ? uiCatalog.text(locale, goalSign) : "";
		if (words.length == 0)
			return;
		final border = switch view.enemyAlert {
			case WindingUp | Attacking if (view.enemyAlertText.length > 0): CaxecraftPalette.damage();
			case _: CaxecraftPalette.selection();
		};
		drawNoticePanel(ui, layout.alert, words, layout.compact ? 13 : 15, color, border);
	}

	/** Select one short action or result so feedback never stacks over the target. */
	static function drawActionNotice(ui:UiText, view:HudView, layout:HudLayout, uiCatalog:RuntimeUiCatalog, locale:LocaleCursor, color:Color):Void {
		var value = "";
		var noticeColor = color;
		final feedback = view.feedback;
		final answerSign = feedback.answerSign;
		if (!view.pointerCaptured)
			value = uiCatalog.text(locale, capturePromptMessage(view.promptDevice));
		else if (answerSign != null)
			value = uiCatalog.text(locale, answerSign);
		else if (feedback.inventoryFullReason == InventoryFullReason.BerryStack) {
			value = view.presentation.message(gameplayMessageId(GameplayMessage.BerryStackFull), scenarioLocale(locale));
			noticeColor = CaxecraftPalette.inventoryFull();
		} else if (feedback.inventoryFullReason == InventoryFullReason.BlockStack) {
			value = view.presentation.message(gameplayMessageId(GameplayMessage.BlockStackFull), scenarioLocale(locale));
			noticeColor = CaxecraftPalette.inventoryFull();
		} else if (feedback.inventoryFullReason == InventoryFullReason.GroundItem) {
			value = view.presentation.message(gameplayMessageId(GameplayMessage.ItemOnGround), scenarioLocale(locale));
			noticeColor = CaxecraftPalette.inventoryFull();
		} else if (feedback.placementBlocked)
			value = uiCatalog.text(locale, feedback.placementAboveLevel ? UiMessage.BuildLower : UiMessage.PlaceBlocked);
		else if (feedback.enemyDefeated)
			value = view.presentation.message(gameplayMessageId(GameplayMessage.EnemyDroppedItems), scenarioLocale(locale));
		else if (feedback.strikeHit)
			value = view.presentation.message(gameplayMessageId(GameplayMessage.AttackHit), scenarioLocale(locale));
		else if (feedback.pickedUp)
			value = feedback.pickupAmount == 0 ? uiCatalog.text(locale,
				UiMessage.ItemTaken) : view.presentation.message(gameplayMessageId(feedback.pickupAmount == 1 ? GameplayMessage.PickupOne : GameplayMessage.PickupMany),
					scenarioLocale(locale));
		else if (feedback.recoveryVisible) {
			if (feedback.recoveryDecision == RecoveryDecision.UseBerries)
				value = view.presentation.message(gameplayMessageId(GameplayMessage.RecoveryUsed), scenarioLocale(locale));
			else if (feedback.recoveryDecision == RecoveryDecision.HealthAlreadyFull)
				value = uiCatalog.text(locale, UiMessage.HealthFull);
			else if (feedback.recoveryDecision == RecoveryDecision.RecoveryStackEmpty)
				value = view.presentation.message(gameplayMessageId(GameplayMessage.RecoveryEmpty), scenarioLocale(locale));
		} else if (view.character.aquaticEquipmentVisible)
			value = uiCatalog.text(locale, UiMessage.AquaticGearEquipped);
		else if (view.interactionPrompt != InteractionPrompt.NoInteractionPrompt) {
			value = switch view.interactionPrompt {
				case PickupInteractionPrompt: uiCatalog.text(locale, UiMessage.PickupAction);
				case TalkInteractionPrompt: view.presentation.message(gameplayMessageId(GameplayMessage.GuideTalk), scenarioLocale(locale));
				case UseInteractionPrompt: view.presentation.message(gameplayMessageId(GameplayMessage.ObjectUse), scenarioLocale(locale));
				case NoInteractionPrompt: "";
			};
			if (view.interactionName.length > 0)
				value = value + ": " + view.interactionName;
			if (view.promptDevice == ControlPromptDevice.Gamepad)
				value = gamepadInteractionPrompt(value, uiCatalog.text(locale, UiMessage.InteractionControlGamepad));
		} else
			value = view.companionNotice;
		if (value.length > 0)
			drawNoticePanel(ui, layout.action, value, layout.compact ? 13 : 15, noticeColor, CaxecraftPalette.selection());
	}

	/** Draw developer-only counters after the player explicitly presses F3. */
	static function drawDiagnostics(ui:UiText, view:HudView, layout:HudLayout, uiCatalog:RuntimeUiCatalog, locale:LocaleCursor, color:Color):Void {
		final panel = layout.diagnostics;
		final metrics = view.metrics;
		Raylib.DrawRectangle(panel.x, panel.y, panel.width, panel.height, CaxecraftPalette.hudPanel());
		Raylib.DrawRectangleLines(panel.x, panel.y, panel.width, panel.height, CaxecraftPalette.selection());
		drawUiText(ui, uiCatalog, locale, UiMessage.DebugVisible, panel.x + 10, panel.y + 8, 12, color);
		HudDigits.drawNumber(metrics.visibleBlocks, panel.x + 76, panel.y + 7, 5, CaxecraftPalette.selection());
		drawUiText(ui, uiCatalog, locale, UiMessage.DebugDraws, panel.x + 162, panel.y + 8, 12, color);
		HudDigits.drawNumber(metrics.drawCalls, panel.x + 214, panel.y + 7, 5, CaxecraftPalette.selection());
		drawUiText(ui, uiCatalog, locale, UiMessage.DebugFrame, panel.x + 10, panel.y + 32, 12, color);
		HudDigits.drawNumber(metrics.renderedFrames, panel.x + 62, panel.y + 31, 6, color);
		drawUiText(ui, uiCatalog, locale, UiMessage.DebugTick, panel.x + 164, panel.y + 32, 12, color);
		HudDigits.drawNumber(metrics.completedTicks, panel.x + 206, panel.y + 31, 6, color);
	}

	/** Draw one compact notice with bounded wrapping inside its assigned region. */
	static function drawNoticePanel(ui:UiText, panel:HudRectangle, value:String, fontSize:Int, color:Color, border:Color):Void {
		Raylib.DrawRectangle(panel.x, panel.y, panel.width, panel.height, CaxecraftPalette.hudPanel());
		Raylib.DrawRectangleLines(panel.x, panel.y, panel.width, panel.height, border);
		ui.drawIn(value, hudNoticeText(panel, fontSize), color);
	}

	/** Draw the message about a problem in the level, or nothing for empty text. */
	static function drawLevelProblem(ui:UiText, panel:HudRectangle, fontSize:Int, value:String):Void
		if (value.length > 0)
			drawNoticePanel(ui, panel, value, fontSize, CaxecraftPalette.hudText(), CaxecraftPalette.selection());

	/** Put one problem on the screen and write a new one to the log with every detail. */
	static function showLevelProblem(board:LevelProblemBoard, problem:LevelProblem, level:String, catalog:RuntimeUiCatalog):Void
		if (board.report(problem))
			Sys.println(levelProblemLog(catalog, level, problem));

	/** Draw the blocking conversation as a responsive lower-screen panel. */
	static function drawConversation(ui:UiText, view:HudView, resources:HudResources, runtimeTextures:RuntimeTextureAtlasCatalog, uiCatalog:RuntimeUiCatalog,
			locale:LocaleCursor, width:Int, height:Int, color:Color):Void {
		final conversation = view.conversation;
		final activeDialogue = view.activeDialogue;
		if (conversation == null || activeDialogue == null)
			return;
		final layout = hudModalLayout(width, height, false);
		final panel = layout.conversation;
		final portrait = layout.conversationPortrait;
		Raylib.DrawRectangle(panel.x, panel.y, panel.width, panel.height, CaxecraftPalette.hudPanel());
		Raylib.DrawRectangleLines(panel.x, panel.y, panel.width, panel.height, CaxecraftPalette.selection());

		final portraitDrawn = runtimeTextures.drawCell(view.conversationPortraitAsset, view.conversationPortraitCell, portrait.x, portrait.y, portrait.width,
			portrait.height);
		if (!portraitDrawn) {
			Raylib.DrawRectangle(portrait.x, portrait.y, portrait.width, portrait.height, CaxecraftPalette.sky());
			Raylib.DrawRectangleLines(portrait.x, portrait.y, portrait.width, portrait.height, CaxecraftPalette.hudText());
		}

		if (view.conversationSpeaker == null)
			ui.drawIn(uiCatalog.text(locale, UiMessage.ConversationNarrator), hudSpeakerText(layout), CaxecraftPalette.selection());
		else
			ui.drawIn(view.conversationSpeakerName.length == 0 ? conversationSpeakerLabel(view.conversationSpeaker) : view.conversationSpeakerName,
				hudSpeakerText(layout), CaxecraftPalette.selection());
		final source = view.presentation.dialogueLine(activeDialogue, conversation.lineIndex, scenarioLocale(locale));
		final visibleCount = conversation.visibleCharacters < source.length ? conversation.visibleCharacters : source.length;
		final visibleText = source.substring(0, visibleCount);
		// The complete line chooses the size, so letters do not change while the text appears.
		ui.drawIn(visibleText, hudDialogueText(layout, !ui.fits(source, hudDialogueText(layout, false))), color);
		final lineCount = view.presentation.dialogueLineCount(activeDialogue);
		HudDigits.drawNumber(conversation.lineIndex + 1, panel.x + panel.width - 76, panel.y + 17, 1, color);
		ui.draw("/", panel.x + panel.width - 52, panel.y + 18, 14, color);
		HudDigits.drawNumber(lineCount, panel.x + panel.width - 34, panel.y + 17, 1, color);
		ui.drawIn(uiCatalog.text(locale, conversationHelpMessage(view.promptDevice)), hudConversationHelpText(layout), color);
	}

	/** Keep native drawing in the UI layer; the catalog only chooses text. */
	static inline function drawUiText(ui:UiText, catalog:RuntimeUiCatalog, locale:LocaleCursor, message:UiMessage, x:Int, y:Int, fontSize:Int, color:Color):Void
		ui.draw(catalog.text(locale, message), x, y, fontSize, color);

	/** Tell the editor that its Test Play ended; without an editor nothing waits. */
	static function finishEditorScreenTest(editor:Null<CaxecraftEditorScreen>, started:Bool, failure:Null<FlowFailure> = null,
			stoppedItself:Bool = false):Void {
		if (editor != null)
			editor.finishTestPlay(started, failure, stoppedItself);
	}

	/** Draw ten bubbles from deterministic fixed-tick breath, with no text. */
	static function drawBreath(breathTicks:Int, maximumBreathTicks:Int, layout:HudLayout, width:Int):Void {
		final bubbleCount = 10;
		var filled = 0;
		if (maximumBreathTicks > 0)
			filled = Std.int((breathTicks * bubbleCount + maximumBreathTicks - 1) / maximumBreathTicks);
		if (filled < 0)
			filled = 0;
		if (filled > bubbleCount)
			filled = bubbleCount;
		final startX = Std.int((width - (bubbleCount * 18 - 4)) / 2);
		final y = layout.breath.y + 6;
		var bubble = 0;
		while (bubble < bubbleCount) {
			switch hudBreathGlyph(bubble, filled) {
				case FilledBreath:
					Raylib.DrawCircle(startX + bubble * 18, y, c.Float32.fromFloat(6.0), CaxecraftPalette.breathFull());
				case DepletedBreath:
					Raylib.DrawRectangleLines(startX + bubble * 18 - 6, y - 6, 12, 12, CaxecraftPalette.breathEmpty());
			}
			bubble++;
		}
	}

	/** Draw three whole/half/empty hearts from the reviewed HUD atlas. */
	static function drawHealth(vitals:VitalsState, hudTexture:Texture2D, hudTextureReady:Bool, layout:HudLayout):Void {
		var heart = 0;
		while (heart < 3) {
			final x = layout.health.x + heart * (layout.heartSize + layout.heartGap);
			final points = vitals.health - heart * 2;
			if (hudTextureReady) {
				if (points >= 2)
					CaxecraftAtlas.drawHudGlyph(hudTexture, HudGlyph.HealthFull, x, layout.health.y, layout.heartSize);
				else if (points == 1)
					CaxecraftAtlas.drawHudGlyph(hudTexture, HudGlyph.HealthHalf, x, layout.health.y, layout.heartSize);
				else
					CaxecraftAtlas.drawHudGlyph(hudTexture, HudGlyph.HealthEmpty, x, layout.health.y, layout.heartSize);
			} else if (points > 0)
				Raylib.DrawRectangle(x, layout.health.y + 4, layout.heartSize - 8, layout.heartSize - 12, CaxecraftPalette.damage());
			else
				Raylib.DrawRectangleLines(x, layout.health.y + 4, layout.heartSize - 8, layout.heartSize - 12, CaxecraftPalette.hudText());
			heart++;
		}
	}

	/** Draw every hotbar slot; the content pack supplies each item's icon. */
	static function drawHotbar(inventory:InventoryState, contentRegistry:caxecraft.content.RuntimeContentPack.RuntimeContentRegistry, hudTexture:Texture2D,
			hudTextureReady:Bool, itemTexture:Texture2D, itemTextureReady:Bool, adventureItemTexture:Texture2D, adventureItemTextureReady:Bool,
			runtimeTextures:RuntimeTextureAtlasCatalog, layout:HudLayout):Void {
		final slotSize = layout.slotSize;
		final gap = layout.slotGap;
		final startX = layout.hotbar.x;
		final y = layout.hotbar.y;
		var slot = 0;
		while (slot < Inventory.SLOT_COUNT) {
			final x = startX + slot * (slotSize + gap);
			if (hudTextureReady) {
				if (slot == inventory.selected)
					CaxecraftAtlas.drawHotbarFrame(hudTexture, HotbarFrame.Selected, x, y, slotSize);
				else
					CaxecraftAtlas.drawHotbarFrame(hudTexture, HotbarFrame.Normal, x, y, slotSize);
			} else {
				Raylib.DrawRectangle(x, y, slotSize, slotSize, CaxecraftPalette.hudPanel());
				Raylib.DrawRectangleLines(x, y, slotSize, slotSize, slot == inventory.selected ? CaxecraftPalette.selection() : CaxecraftPalette.hudText());
			}
			final item = Inventory.itemAt(inventory, slot);
			if (item != null) {
				AuthoredItemRenderer.drawItemIcon(contentRegistry, contentRegistry.itemStorageCode(item.id), itemTexture, itemTextureReady,
					adventureItemTexture, adventureItemTextureReady, runtimeTextures, x
					+ 6, y
					+ 4, slotSize
					- 12);
				HudDigits.drawNumber(Inventory.countAt(inventory, slot), x + slotSize - 25, y + slotSize - 20, 2, CaxecraftPalette.hudText());
			}
			slot++;
		}
	}
}
#end
