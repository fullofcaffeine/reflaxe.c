package caxecraft.qa;

import caxecraft.app.ConversationFlow.conversationSpeakerLabel;
import caxecraft.app.EditorLayout.EditorLayout;
import caxecraft.app.EditorLayout.EditorOpenPanel;
import caxecraft.app.EditorLayout.EditorPanelFacts;
import caxecraft.app.EditorLayout.EditorWorldCover;
import caxecraft.app.EditorLayout.editorBlockStrip;
import caxecraft.app.EditorLayout.editorLayout;
import caxecraft.app.EditorLayout.editorEnvironmentPanel;
import caxecraft.app.EditorLayout.editorEnvironmentRow;
import caxecraft.app.EditorLayout.editorEnvironmentSteps;
import caxecraft.app.EditorLayout.editorLeaveLayout;
import caxecraft.app.EditorLayout.editorMainArea;
import caxecraft.app.EditorLayout.editorMoreArea;
import caxecraft.app.EditorLayout.editorMorePanel;
import caxecraft.app.EditorLayout.editorOpenPanel;
import caxecraft.app.EditorLayout.editorPictureChanged;
import caxecraft.app.EditorLayout.pointerAfterPictureChange;
import caxecraft.app.EditorPlate.EditorCardTab;
import caxecraft.app.EditorPlate.EditorPlatePage;
import caxecraft.app.EditorPlate.EditorRuleRow;
import caxecraft.app.EditorPlate.editorCardPlaces;
import caxecraft.app.EditorPlate.editorCardTabs;
import caxecraft.app.EditorPlate.editorChangeRows;
import caxecraft.app.EditorPlate.editorListPlaces;
import caxecraft.app.EditorPlate.editorPartOfRow;
import caxecraft.app.EditorPlate.editorPlatePage;
import caxecraft.app.EditorPlate.editorRowParts;
import caxecraft.app.EditorPlate.editorRuleRowHeight;
import caxecraft.app.EditorPlate.editorRuleRoom;
import caxecraft.app.EditorPlate.editorRuleRows;
import caxecraft.app.EditorPlate.editorSayPlaces;
import caxecraft.app.EditorPlate.nextEditorPlateWheel;
import caxecraft.app.EditorPlate.restingEditorPlateWheel;
import caxecraft.app.EditorLayout.EditorPicture;
import caxecraft.app.EditorLayout.EditorShownQuestion;
import caxecraft.app.EditorLayout.worldOwnsPoint;
import caxecraft.app.EditorPalette.editorContrast;
import caxecraft.app.EditorPalette.editorTextPairs;
import caxecraft.app.EditorPointer;
import caxecraft.app.EditorPointer.EditorGesture;
import caxecraft.app.EditorPointer.EditorPointerKind;
import caxecraft.app.EditorPointer.cancelEditorPointer;
import caxecraft.app.EditorPointer.initialEditorPointer;
import caxecraft.app.EditorPointer.nativeWidgetsMayPress;
import caxecraft.app.EditorPointer.nextEditorPointer;
import caxecraft.app.EditorPointer.restEditorPointer;
import caxecraft.app.EditorPointer.tappedIn;
import caxecraft.app.HudLayout.HudRectangle;
import caxecraft.app.HudLayout.hudTextLineLimit;
import caxecraft.localization.EditorScreenMessage;
import caxecraft.localization.EditorScreenMessage.EditorHelpDevice;
import caxecraft.localization.EditorScreenMessage.EditorHelpTopic;
import caxecraft.localization.EditorScreenMessage.editorHelpMessage;
import caxecraft.localization.EditorScreenMessage.editorScreenArgumentCount;
import caxecraft.localization.EditorScreenMessage.nextEditorHelpDevice;
import caxecraft.content.ContentPackageStore;
import caxecraft.qa.EditorAreaRuleChecks.checkAreaRules;
import caxecraft.qa.EditorRuleCardChecks.checkRuleCards;
import caxecraft.qa.KeyDoorProbe.checkKeyDoor;
import caxecraft.qa.LevelProblemProbe.checkStoppedTestPlay;
import caxecraft.gameplay.ItemDefinition;
import caxecraft.editor.EditorActionPalette.availableScenarioActions;
import caxecraft.editor.EditorBuildControls.EditorBuildPrompt;
import caxecraft.editor.EditorBuildControls.EditorBuildPromptInput;
import caxecraft.editor.EditorBuildControls.EditorBuildObjectAction;
import caxecraft.editor.EditorBuildControls.EditorBuildObjectInput;
import caxecraft.editor.EditorBuildControls.EditorBuildObjectGrab;
import caxecraft.editor.EditorBuildControls.EditorBuildTerrainAction;
import caxecraft.editor.EditorBuildControls.EditorBuildHotbarAction;
import caxecraft.editor.EditorBuildControls.EditorObjectShortcutAction;
import caxecraft.editor.EditorBuildControls.buildHotbarAction;
import caxecraft.editor.EditorBuildControls.cycleBuildHotbarTool;
import caxecraft.editor.EditorBuildControls.cycleBuildPaletteCode;
import caxecraft.editor.EditorBuildControls.buildPrompt;
import caxecraft.editor.EditorBuildControls.nextObjectGrab;
import caxecraft.editor.EditorBuildControls.normalizeBuildPaletteCode;
import caxecraft.editor.EditorBuildControls.objectAction;
import caxecraft.editor.EditorBuildControls.objectGrabActive;
import caxecraft.editor.EditorBuildControls.objectGrabCandidate;
import caxecraft.editor.EditorBuildControls.objectPlacementDelta;
import caxecraft.editor.EditorBuildControls.buildToolTarget;
import caxecraft.editor.EditorBuildControls.objectShortcutAction;
import caxecraft.editor.EditorBuildControls.pickBuildPaletteCode;
import caxecraft.editor.EditorBuildControls.terrainAction;
import caxecraft.editor.EditorBuildControls.toolForBuildHotbarSlot;
import caxecraft.editor.EditorBuildControls.usesDirectTerrainControls;
import caxecraft.editor.EditorFocus.EditorFocusMove;
import caxecraft.editor.EditorFocus.EditorFocusTarget;
import caxecraft.editor.EditorFocus.initialFocus;
import caxecraft.editor.EditorFocus.leaveFocusOrder;
import caxecraft.editor.EditorFocus.mainFocusOrder;
import caxecraft.editor.EditorFocus.moreFocusOrder;
import caxecraft.editor.EditorFocus.moveFocus;
import caxecraft.editor.EditorFocus.ringControl;
import caxecraft.editor.EditorFocus.visibleControl;
import caxecraft.editor.EditorFlowProjection.EditorZoneRuleProjection;
import caxecraft.editor.EditorFlowProjection.EditorFlowCard;
import caxecraft.editor.EditorFlowProjection.EditorFlowNestedCard;
import caxecraft.editor.EditorFlowReferences.EditorFlowReferenceRole;
import caxecraft.editor.EditorFlowProjection.EditorFlowTraceRow;
import caxecraft.editor.EditorFlowProjection.flowRuleReferencesObject;
import caxecraft.editor.EditorFlowProjection.flowCardCount;
import caxecraft.editor.EditorRuleCards.editorRuleSentences;
import caxecraft.editor.EditorFlowProjection.projectFlowRules;
import caxecraft.editor.EditorFlowProjection.projectFlowTrace;
import caxecraft.editor.EditorFlowProjection.projectTriggerOverlaps;
import caxecraft.editor.EditorFlowProjection.retainLatestFlowTrace;
import caxecraft.editor.EditorFlowProjection.projectZoneRules;
import caxecraft.editor.EditorFlowAuthoring.EditorFlowAuthoringResult;
import caxecraft.editor.EditorFlowAuthoring.EditorFlowAuthoringError;
import caxecraft.editor.EditorFlowAuthoring.EditorFlowCardAddress;
import caxecraft.editor.EditorFlowAuthoring.EditorFlowCardEdit;
import caxecraft.editor.EditorFlowAuthoring.EditorFlowSequenceAuthoringResult;
import caxecraft.editor.EditorFlowAuthoring.EditorFlowSequenceEdit;
import caxecraft.editor.EditorFlowAuthoring.applyFlowDocumentPick;
import caxecraft.editor.EditorFlowAuthoring.applyFlowWorldPick;
import caxecraft.editor.EditorFlowAuthoring.connectZone;
import caxecraft.editor.EditorFlowAuthoring.editFlowCard;
import caxecraft.editor.EditorFlowAuthoring.editFlowSequence;
import caxecraft.editor.EditorFlowAuthoring.isWorldPickableFlowRole;
import caxecraft.editor.EditorFlowAuthoring.nextZoneConnectionRuleId;
import caxecraft.editor.EditorFlowAuthoring.worldPickFor;
import caxecraft.editor.EditorFlowDefinitions.EditorFlowVariableEdit;
import caxecraft.editor.EditorFlowDefinitions.editFlowVariable;
import caxecraft.editor.EditorFlowDefinitions.nextFlowParameter;
import caxecraft.editor.EditorFlowDefinitions.nextFlowSequence;
import caxecraft.editor.EditorFlowDefinitions.nextFlowVariable;
import caxecraft.editor.EditorFlowSequenceSignature.EditorFlowParameterEdit;
import caxecraft.editor.EditorFlowCardLibrary.EditorFlowActionChoice;
import caxecraft.editor.EditorFlowCardLibrary.EditorFlowContentChoices;
import caxecraft.editor.EditorFlowCardLibrary.EditorFlowEventChoice;
import caxecraft.editor.EditorFlowCardLibrary.EditorFlowPredicateChoice;
import caxecraft.editor.EditorFlowCardLibrary.actionCardChoices;
import caxecraft.editor.EditorFlowCardLibrary.eventCardChoices;
import caxecraft.editor.EditorFlowCardLibrary.predicateCardChoices;
import caxecraft.editor.EditorEnvironment.EditorEnvironmentControl;
import caxecraft.editor.EditorEnvironment.EditorEnvironmentDirection;
import caxecraft.editor.EditorEnvironment.editEnvironment;
import caxecraft.editor.EditorEnvironment.firstEnvironmentControl;
import caxecraft.editor.EditorEnvironment.moveEnvironmentControl;
import caxecraft.editor.EditorPolicy.MAX_HISTORY_ENTRIES;
import caxecraft.editor.EditorPolicy.MAX_TRANSACTION_COMMANDS;
import caxecraft.editor.EditorPolicy.defaults as defaultEditorSettings;
import caxecraft.editor.EditorPlacement.checkpointCommand;
import caxecraft.editor.EditorPlacement.checkpointTemplate;
import caxecraft.editor.EditorObjectDuplicate.duplicateObject;
import caxecraft.editor.EditorCharacterTalk.characterTalk;
import caxecraft.editor.EditorCharacterWords.CharacterWordsEdit;
import caxecraft.editor.EditorCharacterWords.changedSentence;
import caxecraft.editor.EditorCharacterWords.characterWords;
import caxecraft.editor.EditorCharacterWords.editCharacterWords;
import caxecraft.editor.EditorCharacterWords.editWords;
import caxecraft.editor.EditorCharacterWords.onlyWordsDiffer;
import caxecraft.editor.EditorNewRule.EditorNewWordsPlan;
import caxecraft.editor.EditorNewRule.EditorRuleOption;
import caxecraft.editor.EditorNewRule.moreWords;
import caxecraft.editor.EditorNewRule.newRuleStarts;
import caxecraft.editor.EditorNewRule.newRuleWithWords;
import caxecraft.editor.EditorNewRule.newWordsOptions;
import caxecraft.editor.EditorNewRule.talkPlaceOf;
import caxecraft.editor.EditorCharacterWords.wordsAreShared;
import caxecraft.editor.EditorCharacterWords.wordsOf as readWords;
import caxecraft.editor.EditorCharacterWords.writeNewWords;
import caxecraft.editor.EditorObjectDuplicate.duplicateObjectWithConnectedRules;
import caxecraft.editor.EditorObjectDelete.EditorDeletedObjectUse;
import caxecraft.editor.EditorObjectDelete.deleteObjectWithConnectedRules;
import caxecraft.editor.EditorObjectDelete.deletedObjectUse;
import caxecraft.editor.EditorPlacement.EditorObjectTemplateResult;
import caxecraft.editor.EditorPlacement.objectRecipeTemplate;
import caxecraft.editor.EditorPlacement.triggerZoneCommand;
import caxecraft.editor.EditorObservationPlan.changesFor;
import caxecraft.editor.EditorPresentation.EditorPresentationWorld;
import caxecraft.content.EditorObjectCatalog.EditorObjectRecipe;
import caxecraft.content.EditorObjectCatalog.EditorObjectRecipeKind;
import caxecraft.editor.EditorScenarioFactory.create as createEditorScenario;
import caxecraft.editor.EditorRuntimeTerrain.EditorRuntimeTerrainResult;
import caxecraft.editor.EditorRuntimeTerrain.projectRuntimeTerrain;
import caxecraft.editor.EditorRuntimeTerrain.runtimeCodeForPalette;
import caxecraft.editor.EditorTerrainRefresh.EditorTerrainRefreshRequest;
import caxecraft.editor.EditorTerrainRefresh.forBatch as terrainRefreshForBatch;
import caxecraft.editor.EditorTerrainRefresh.forCommand as terrainRefreshForCommand;
import caxecraft.editor.EditorTerrainRefresh.forTerrainChange as terrainRefreshForTerrainChange;
import caxecraft.editor.EditorObjectRename.renamedObject;
import caxecraft.editor.EditorSession;
import caxecraft.editor.EditorTextAuthoring.EditorTextDocument;
import caxecraft.editor.EditorTextAuthoring.EditorTextDocumentOpenResult;
import caxecraft.editor.EditorTextAuthoring.EditorTextEditResult;
import caxecraft.editor.EditorTextAssistance.applyEditorTextCompletion;
import caxecraft.editor.EditorTextAssistance.editorTextCompletions;
import caxecraft.editor.EditorTextAssistance.editorTextWorldReferences;
import caxecraft.editor.EditorTypes.EditorCommand;
import caxecraft.editor.EditorTypes.EditorCommandFamily;
import caxecraft.editor.EditorTypes.EditorChangeId;
import caxecraft.editor.EditorTypes.EditorEditResult;
import caxecraft.editor.EditorTypes.EditorError;
import caxecraft.editor.EditorTypes.EditorHistoryResult;
import caxecraft.editor.EditorTypes.EditorMutationResult;
import caxecraft.editor.EditorTypes.EditorNodeRef;
import caxecraft.editor.EditorTypes.EditorObservation;
import caxecraft.editor.EditorTypes.EditorOpenResult;
import caxecraft.editor.EditorTypes.EditorPreviewResult;
import caxecraft.editor.EditorTypes.EditorSelection;
import caxecraft.editor.EditorTypes.EditorSelectionResult;
import caxecraft.editor.EditorTypes.EditorSettings;
import caxecraft.editor.EditorTypes.EditorTestPlayResult;
import caxecraft.editor.EditorTypes.EditorTerrainChange;
import caxecraft.editor.EditorTypes.EditorValidationObservation;
import caxecraft.editor.EditorTypes.EditorValidationResult;
import caxecraft.editor.EditorViewport.EditorTool;
import caxecraft.editor.EditorViewport.EditorToolCommandResult;
import caxecraft.editor.EditorViewport.commandFor as commandForTool;
import caxecraft.editor.EditorViewport.boundsIntersectLayer;
import caxecraft.editor.EditorViewport.clampLayer;
import caxecraft.editor.EditorViewport.layout as layoutViewport;
import caxecraft.editor.EditorViewport.paletteCodeAt;
import caxecraft.editor.EditorViewport.paletteCodeForBlock;
import caxecraft.editor.EditorViewport.patchProjectedVoxel as patchPlanVoxel;
import caxecraft.editor.EditorViewport.pointAt as viewportPointAt;
import caxecraft.editor.EditorViewport.project as projectViewport;
import caxecraft.editor.EditorViewport.projectFromCells;
import caxecraft.editor.EditorViewport.projectFromWorld;
import caxecraft.editor.EditorViewport.toolFromIndex;
import caxecraft.editor.EditorWorldGrid.EditorWorldResult;
import caxecraft.editor.EditorWorldGrid.isEditable as isWorldGridEditable;
import caxecraft.editor.EditorWorldGrid.paint as paintWorldVoxel;
import caxecraft.editor.EditorWorldGrid.paintMany as paintWorldMany;
import caxecraft.editor.EditorWorldViewport.cameraTarget;
import caxecraft.editor.EditorWorldViewport.cameraMode;
import caxecraft.editor.EditorWorldViewport.cameraPose;
import caxecraft.editor.EditorWorldViewport.cycleCameraMode;
import caxecraft.editor.EditorWorldViewport.EditorCameraMode;
import caxecraft.editor.EditorWorldViewport.EditorObjectFacing;
import caxecraft.editor.EditorWorldViewport.EditorObjectGizmo;
import caxecraft.editor.EditorWorldViewport.EditorObjectGizmoKind;
import caxecraft.editor.EditorWorldViewport.EditorWorldProjection;
import caxecraft.editor.EditorWorldViewport.EditorWorldVector;
import caxecraft.editor.EditorWorldViewport.EditorWorldHit;
import caxecraft.editor.EditorWorldViewport.focusCamera;
import caxecraft.editor.EditorWorldViewport.gizmoIntersectsLayer;
import caxecraft.editor.EditorWorldViewport.paletteCodeAtWorld;
import caxecraft.editor.EditorWorldViewport.patchProjectedVoxel;
import caxecraft.editor.EditorWorldViewport.pickObject;
import caxecraft.editor.EditorWorldViewport.pickWorld;
import caxecraft.editor.EditorWorldViewport.projectObjects;
import caxecraft.editor.EditorWorldViewport.projectSelection;
import caxecraft.editor.EditorWorldViewport.projectWorld;
import caxecraft.editor.EditorWorldViewport.retargetOrbitCamera;
import caxecraft.editor.EditorWorldViewport.surfaceTopAt;
import caxecraft.editor.EditorWorldGrid.paletteCodeAt as worldPaletteCodeAt;
import caxecraft.editor.EditorWorldViewport.stepCamera;
import caxecraft.input.NavigationInput.NavigationCommand;
import caxecraft.input.NavigationInput.NavigationRepeater;
import caxecraft.input.NavigationInput.NavigationSample;
import caxecraft.scenario.CaxeFlow.FlowAction;
import caxecraft.scenario.CaxeFlow.FlowArgument;
import caxecraft.scenario.CaxeFlow.FlowEvent;
import caxecraft.scenario.CaxeFlow.FlowEventContext;
import caxecraft.scenario.CaxeFlow.FlowPredicate;
import caxecraft.scenario.CaxeFlow.FlowRepeatPolicy;
import caxecraft.scenario.CaxeFlow.FlowRule;
import caxecraft.scenario.CaxeFlow.FlowScope;
import caxecraft.scenario.CaxeFlow.FlowValue;
import caxecraft.scenario.CaxeFlowActionRegistry.flowActionArgumentRoles;
import caxecraft.scenario.CaxeFlowActionRegistry.flowActionDescriptor;
import caxecraft.scenario.CaxeFlowEventRegistry.flowEventDescriptor;
import caxecraft.scenario.CaxeFlowEventRegistry.flowEventOccurrence;
import caxecraft.scenario.CaxeFlowPredicateRegistry.allFlowPredicateDescriptors;
import caxecraft.scenario.CaxeFlowPredicateRegistry.validateFlowPredicateDescriptors;
import caxecraft.scenario.CaxeFlowRegistry.caxeFlowRegistry;
import caxecraft.scenario.CaxeFlowRuntime.FlowTraceEntry;
import caxecraft.scenario.CaxeFlowRuntime.FlowTick;
import caxecraft.scenario.CaxeFlowRuntime.FlowPresentationEvent;
import caxecraft.scenario.ContentId;
import caxecraft.scenario.LogicalPath;
import caxecraft.scenario.LocaleId;
import caxecraft.scenario.MessageId;
import caxecraft.scenario.ScenarioStory.ScenarioDialogue;
import caxecraft.scenario.Scenario;
import caxecraft.gameplay.StarterKit.reservePickupSpace;
import caxecraft.scenario.Scenario.ScenarioMode;
import caxecraft.scenario.ScenarioCodecModel.ScenarioReadResult;
import caxecraft.scenario.ScenarioContentRegistry;
import caxecraft.scenario.ScenarioDiagnostic.ScenarioDiagnosticKind;
import caxecraft.scenario.ScenarioDiagnostic.ScenarioExpectedRecord;
import caxecraft.scenario.ScenarioDiagnosticText.scenarioDiagnosticMessage;
import caxecraft.scenario.ScenarioGeometry.VoxelBounds;
import caxecraft.scenario.ScenarioGeometry.VoxelPoint;
import caxecraft.scenario.ScenarioGeometry.VoxelSize;
import caxecraft.scenario.ScenarioId;
import caxecraft.scenario.ScenarioEnvironment.ScenarioHorizonEdge;
import caxecraft.scenario.ScenarioObject;
import caxecraft.scenario.ScenarioWorld;
import caxecraft.scenario.ScenarioLexer;
import caxecraft.scenario.ScenarioMessages;
import caxecraft.scenario.ScenarioMessages.ScenarioLocaleCatalog;
import caxecraft.scenario.ScenarioMessages.ScenarioMessage;
import caxecraft.scenario.ScenarioMessages.resolveScenarioMessage;
import caxecraft.scenario.ScenarioParser;
import caxecraft.scenario.ScenarioStory.ObjectiveState;
import caxecraft.scenario.ScenarioStory.ScenarioSpeakerName;
import caxecraft.scenario.ScenarioLimits;
import caxecraft.scenario.ScenarioTag;
import caxecraft.scenario.ScenarioText;
import caxecraft.scenario.ScenarioValidator;
import caxecraft.scenario.ScenarioWriter;
import caxecraft.scenario.ScenarioWorld.ScenarioFluidPlacement;
import haxe.io.Bytes;
import sys.io.File;

/** Complete public-command acceptance proof for renderer-independent editing. */
final class EditorProbe {
	static final AIR = content("caxecraft:air");
	static final STONE = content("caxecraft:stone");
	static final WATER = content("caxecraft:water");
	static final PREFAB = content("caxecraft:small-house");
	static final NPC = content("caxecraft:ivvy");
	static final PLAYER = id("player.spawn");
	static final CHECKPOINT = id("checkpoint.first");
	static final ZONE = id("zone.finish");
	static final IVVY = id("npc.ivvy");
	static final DIALOGUE = id("dialogue.ivvy");
	static final OBJECTIVE = id("objective.finish");
	static final RULE = id("rule.finish");
	static final WATER_POOL = id("water.pool");
	static final WATER_SOURCE = id("water.source");
	static final EN = new LocaleId("en");
	static final ES_MX = new LocaleId("es-mx");
	static final FR = new LocaleId("fr");
	static final TITLE_MESSAGE = new MessageId("scenario.editor.title");
	static final DIALOGUE_MESSAGE = new MessageId("dialogue.ivvy.hello");
	static final OBJECTIVE_TITLE_MESSAGE = new MessageId("objective.finish.title");
	static final OBJECTIVE_BODY_MESSAGE = new MessageId("objective.finish.body");

	static function main():Void {
		checkActionPalette();
		checkContentDefinedKeyDoor();
		final protocolChecks = checkRevisionedProtocol() + checkTitleProtocol();
		final focusChecks = checkFocusNavigation();
		final navigationChecks = checkNavigationInput();
		final buildControlChecks = checkBuildControls();
		final screenChecks = checkEditorScreen() + checkRuleCards() + checkAreaRules();
		final viewportChecks = checkViewport();
		final worldViewportChecks = checkWorldViewport();
		final runtimeTerrainChecks = checkRuntimeTerrainProjection() + checkTerrainHistoryFootprints();
		checkChunkLocalVoxelEditing();
		checkZoneRuleProjection();
		checkFlowAuthoring();
		checkFlowCardLibrary();
		final choices = new caxecraft.editor.EditorChoiceWindow();
		choices.open(17);
		choices.fit(20, 7);
		require(choices.first <= 17 && choices.first + 7 > 17 && choices.focus == 17, "existing card opened out of view");
		for (_ in 0...12)
			choices.scroll(-1.0);
		require(choices.first == 13 && choices.current == 17, "continued scrolling wrapped or changed the rule");
		choices.scroll(0.3);
		choices.scroll(0.3);
		require(choices.first == 13, "tiny trackpad deltas skipped rows");
		choices.scroll(0.5);
		require(choices.first == 12, "trackpad movement was lost");
		choices.scroll(40.0);
		choices.fit(20, 7);
		require(choices.first == 0 && choices.current == 17 && choices.focus < 7, "the view jumped back to the edited card");
		choices.open(-1);
		choices.fit(20, 7);
		require(choices.current == -1 && choices.first == 0 && choices.focus == 0, "inserting marked a fake current card");
		choices.scroll(-1.0);
		require(choices.first == 1, "first wheel tick did not move the view");
		choices.fit(2, 9);
		require(choices.first == 0 && choices.focus < 2, "a short list scrolled past the last row");
		checkLocalizedScenarioDiagnostics();
		final activeLevelChecks = checkActiveLevelProjection();
		checkEnvironmentTextRoundTrip();
		final textChecks = checkAdvancedTextAuthoring();
		checkObjectMovement();
		checkObjectRotation();
		checkObjectRename();
		checkRenamedChoice();
		checkUnseenSpeakerEditing();
		checkNamedObjectDelete();
		checkCharacterTalk();
		checkCharacterWords();
		checkSharedTalk();
		checkTranslatedTalkCopy();
		checkSpeakerLabels();
		checkOnePlayerStart();
		checkOneCompanion();
		checkTwoCompanions();
		checkTwoPlayerStarts();
		checkTriggerResize();
		checkCheckpointPlacement();
		checkTriggerPlacement();
		checkCatalogObjectPlacement();
		checkObjectDuplication();
		checkEditedRuleKeepsItsPlace();
		final session = open(defaultEditorSettings());
		var commandChecks = 0;
		commandChecks += roundTrip(session, SetTitle(Literal("Ivvy's workshop")), DocumentMetadata);
		commandChecks += roundTrip(session, ResizeWorld({width: 4, height: 2, depth: 4}), WorldShape);
		commandChecks += roundTrip(session, PutFluid({
			id: WATER_SOURCE,
			fluidType: WATER,
			placement: Source({x: 3, y: 1, z: 3})
		}), Fluid);
		commandChecks += roundTrip(session, PutFluid({
			id: WATER_POOL,
			fluidType: WATER,
			placement: InitialVolume({origin: {x: 2, y: 1, z: 2}, size: {width: 2, height: 1, depth: 2}})
		}), Fluid);
		commandChecks += roundTrip(session, SetPaletteEntry(1, STONE), Voxel);
		commandChecks += roundTrip(session, PaintVoxel({x: 1, y: 0, z: 1}, 1), Voxel);
		commandChecks += roundTrip(session, EraseVoxel({x: 1, y: 0, z: 1}), Voxel);
		commandChecks += roundTrip(session, PaintVoxels([{x: 2, y: 0, z: 1}, {x: 2, y: 0, z: 2}], 1), Voxel);
		commandChecks += roundTrip(session, EraseVoxels([{x: 2, y: 0, z: 1}, {x: 2, y: 0, z: 2}]), Voxel);
		final fillBounds:VoxelBounds = {origin: {x: 0, y: 0, z: 0}, size: {width: 2, height: 1, depth: 2}};
		expectSelection(session, VoxelSelection(fillBounds), "select fill bounds");
		commandChecks += roundTrip(session, FillBounds(fillBounds, 1), Voxel);
		expectSelection(session, NoEditorSelection, "clear workspace selection");
		expectSelection(session, VoxelSelection({origin: {x: 0, y: 0, z: 0}, size: {width: 1, height: 1, depth: 1}}), "select one voxel");
		commandChecks += roundTrip(session, StampPrefab(id("prefab.house"), PREFAB, [new ScenarioTag("landmark")], transform(2500, 0, 2500)), Prefab);
		commandChecks += roundTrip(session, SetDefaultLocale(ES_MX), Localization);
		commandChecks += roundTrip(session, PutMessage(EN, message(TITLE_MESSAGE, "Editor QA map, revised")), Localization);
		commandChecks += roundTrip(session,
			PutLocale(locale(FR, "Carte QA de l'editeur", "Bonjour, Haxirio.", "Reach the marker", "Use the checkpoint to finish.")), Localization);
		commandChecks += roundTrip(session, PutDialogue({
			id: DIALOGUE,
			lines: [{speaker: null, text: Message(DIALOGUE_MESSAGE)}]
		}), Dialogue);
		commandChecks += roundTrip(session, PutObject({id: CHECKPOINT, tags: [], placement: Checkpoint(transform(1500, 0, 1500))}), Placement);
		commandChecks += roundTrip(session, MoveObjectBy(CHECKPOINT, {x: 1, y: 0, z: 0}), Placement);
		commandChecks += roundTrip(session, RotateObjectBy(CHECKPOINT, 90), Placement);
		commandChecks += roundTrip(session, PutObject({
			id: ZONE,
			tags: [new ScenarioTag("finish")],
			placement: TriggerZone({origin: {x: 3, y: 0, z: 3}, size: {width: 1, height: 1, depth: 1}})
		}), Placement);
		commandChecks += roundTrip(session, PutObject({id: IVVY, tags: [], placement: Npc(NPC, DIALOGUE, transform(500, 0, 1500))}), Placement);
		commandChecks += roundTrip(session, PutObjective({
			id: OBJECTIVE,
			title: Message(OBJECTIVE_TITLE_MESSAGE),
			body: Message(OBJECTIVE_BODY_MESSAGE),
			initialState: Active
		}), Objective);
		commandChecks += roundTrip(session, PutRule({
			id: RULE,
			priority: 10,
			repeat: Once,
			event: Interact(CHECKPOINT),
			predicate: Always,
			actions: [SetObjective(OBJECTIVE, Complete)]
		}), Rule);

		final canonical = expectValid(session, "complete command-built scenario");
		checkLocalization(session);
		expectCodecRoundTrip(canonical);
		checkTestPlayIsolation(session);
		checkInvalidRecovery(session, canonical);
		checkRemoveCommands(session);
		checkHardBounds();
		checkHistoryStateChanges();
		checkSnapshotFidelity();
		checkPlacementInputIsolation();
		checkRuleInputIsolation();
		checkDeferredPlacementValidation();
		checkTestPlayLocksEditing();
		checkExternalTestPlayAtomicity();
		checkImmediateRejections(session);

		final finalBytes = expectValid(session, "final recovered scenario");
		final trace = hash(finalBytes) ^ (commandChecks * 65537) ^ (protocolChecks * 8191) ^ (focusChecks * 2053) ^ (navigationChecks * 1031) ^ (buildControlChecks * 521) ^ (viewportChecks * 4099) ^ (worldViewportChecks * 257) ^ (runtimeTerrainChecks * 67) ^ (activeLevelChecks * 131) ^ (textChecks * 97) ^ session.historyEntries();
		Sys.println('caxemap-editor: $commandChecks command round trips, $protocolChecks protocol checks, $focusChecks focus checks, $navigationChecks navigation checks, $buildControlChecks Build-control checks, $screenChecks screen checks, $viewportChecks 2D checks, $worldViewportChecks 3D checks, $runtimeTerrainChecks runtime-terrain checks, $activeLevelChecks active-level checks, $textChecks advanced-text checks, ${finalBytes.length} canonical bytes; bounded history/test-play/recovery; trace=$trace');
	}

	/**
		Prove invalid source isolation and one lossless typed text/card round trip.

		The advanced scenario deliberately includes nested predicates, variables,
		sequences, a fixed-tick delay, a signal, and seeded choices. Text Apply must
		preserve all of them through canonical bytes and the visual projection.
	**/
	static function checkAdvancedTextAuthoring():Int {
		final seed = id("text.seed");
		final ready = id("text.ready");
		final sequenceId = id("text.sequence");
		final signal = content("caxecraft:coverage-signal");
		final base = baseScenario();
		final extensionFeature = content("caxecraft:text-extension");
		final optionalFeatures = base.optionalFeatures.copy();
		optionalFeatures.push(extensionFeature);
		final advanced:Scenario = {
			formatVersion: base.formatVersion,
			requiredFeatures: base.requiredFeatures,
			optionalFeatures: optionalFeatures,
			id: base.id,
			assetPack: base.assetPack,
			messages: base.messages,
			title: Literal("Advanced source"),
			mode: base.mode,
			environment: base.environment,
			world: base.world,
			objects: base.objects,
			story: base.story,
			flow: {
				variables: [
					{id: ready, scope: Map, initial: Flag(false)},
					{id: seed, scope: Player, initial: Counter(3)}
				],
				sequences: [
					{
						id: sequenceId,
						parameters: [{id: id("text.enabled"), initial: Flag(true)}],
						actions: [EmitSignal(signal)]
					}
				],
				rules: [
					{
						id: id("text.rule"),
						priority: 7,
						repeat: Cooldown(2),
						event: Interact(PLAYER),
						predicate: All([FlagIs(ready, false), Not(ModeIs(Adventure))]),
						actions: [
							SetFlag(ready, true),
							Schedule(id("text.timer"), 3, sequenceId, [Value(Flag(true))]),
							ChooseSeeded(seed, [
								{
									weight: 1,
									actions: [EmitSignal(signal)]
								},
								{weight: 2, actions: [SetFlag(ready, false)]}
							])
						]
					}
				]
			},
			extensions: [{feature: extensionFeature, id: id("text.extension"), data: "advanced=true"}]
		};
		final expected = ScenarioWriter.write(advanced);
		final assistanceContent:EditorFlowContentChoices = {
			blocks: [STONE],
			items: [content("caxecraft:berry")],
			states: [content("caxecraft:active")],
			effects: [content("caxecraft:spark")],
			signals: [signal]
		};
		final actionSyntax = editorTextCompletions("  do spa", advanced, assistanceContent);
		require(actionSyntax.length == 1 && actionSyntax[0].replacement == "spawn", "advanced completion drifted from the action registry");
		require(applyEditorTextCompletion("  do spa", actionSyntax[0]) == "  do spawn", "advanced completion changed bytes outside the active token");
		final eventSyntax = editorTextCompletions("  when int", advanced, assistanceContent);
		require(eventSyntax.length == 1
			&& eventSyntax[0].replacement == "interact", "advanced completion drifted from the event registry");
		final predicateSyntax = editorTextCompletions("  if cou", advanced, assistanceContent);
		require(predicateSyntax.length == 1
			&& predicateSyntax[0].replacement == "counter", "advanced completion drifted from the predicate registry");
		final objectIdentity = editorTextCompletions("  do spawn pla", advanced, assistanceContent);
		require(objectIdentity.length == 1
			&& objectIdentity[0].replacement == PLAYER.text(), "advanced completion did not use typed scenario identities");
		final references = editorTextWorldReferences('  do spawn ${PLAYER.text()}', advanced);
		require(references.length == 1 && references[0].text() == PLAYER.text(), "advanced world jump did not resolve the typed object identity");
		require(editorTextWorldReferences('title "${PLAYER.text()}" # ${PLAYER.text()}', advanced).length == 0,
			"advanced world jump treated quoted prose or a comment as an object reference");
		require(editorTextCompletions("  do spa # draft note", advanced, assistanceContent).length == 0, "advanced completion rewrote a source comment");
		final sourceDocument = openTextDocument(expected);
		expectTextEdit(sourceDocument.insertLineAfter(0, "# retained until successful Apply"), "insert text comment");
		final destination = open(defaultEditorSettings());
		expectSelection(destination, NodeSelection(ObjectNode(PLAYER)), "select before Text Apply");
		final revision = destination.revision();
		final history = destination.historyEntries();
		switch destination.mutate({baseRevision: revision, mutation: ApplyText(sourceDocument.snapshot())}) {
			case MutationApplied(families, changes, TerrainChanged, nextRevision, undoDepth, redoDepth):
				require(families.length == 1 && families[0] == Text, "Text Apply reported the wrong history family");
				require(changes.length == 1, "Text Apply did not report one whole-document change");
				switch changes[0] {
					case ChangedDocument:
					case _: throw "Text Apply reported a partial semantic change";
				}
				require(nextRevision == revision + 1 && undoDepth == 1 && redoDepth == 0, "Text Apply did not publish exactly one revision and history entry");
			case other:
				throw 'valid advanced Text Apply failed: $other';
		}
		require(destination.canonicalDraft().compare(expected) == 0, "Text Apply retained comments or changed canonical advanced source");
		require(destination.historyEntries() == history + 1, "Text Apply recorded more than one history entry");
		switch destination.query(InspectPresentationDetails) {
			case PresentationDetailsObserved(_, presentation):
				require(presentation.flowRuleCount == 1 && presentation.flowRules.length == 1, "visual cards did not reopen the text-authored rule");
				require(presentation.flowRules[0].nestedCards.length >= 4, "visual cards hid nested text-authored predicates or choices");
			case _:
				throw "Text Apply returned the wrong visual projection";
		}
		expectHistory(destination.undo(), Text, "undo Text Apply");
		require(destination.canonicalDraft().compare(expected) != 0, "Text undo retained the replacement document");
		expectHistory(destination.redo(), Text, "redo Text Apply");
		require(destination.canonicalDraft().compare(expected) == 0, "Text redo did not restore exact canonical source");
		requireTestStarted(destination.enterTestPlay(), "text-authored Test Play");
		require(destination.leaveTestPlay(), "text-authored Test Play did not return to the draft");

		final invalid = openTextDocument(destination.canonicalDraft());
		expectTextEdit(invalid.removeLine(invalid.lineCount() - 1), "remove end-map");
		final beforeRejected = destination.canonicalDraft();
		final beforeRejectedRevision = destination.revision();
		final beforeRejectedHistory = destination.historyEntries();
		final beforeRejectedSelection = selectionKey(destination);
		final beforeRejectedPlayable = destination.lastPlayableSnapshot();
		require(beforeRejectedPlayable != null, "Text rejection fixture lost its playable snapshot");
		final beforeRejectedPlayableBytes = ScenarioWriter.write(beforeRejectedPlayable);
		switch destination.mutate({baseRevision: beforeRejectedRevision, mutation: ApplyText(invalid.snapshot())}) {
			case MutationRejected(SnapshotRejected(diagnostics), actual):
				require(actual == beforeRejectedRevision && diagnostics.length > 0, "invalid Text Apply lost its source diagnostic");
			case other:
				throw 'incomplete Text Apply did not fail closed: $other';
		}
		final afterRejectedPlayable = destination.lastPlayableSnapshot();
		require(afterRejectedPlayable != null
			&& ScenarioWriter.write(afterRejectedPlayable).compare(beforeRejectedPlayableBytes) == 0
			&& destination.canonicalDraft().compare(beforeRejected) == 0
			&& destination.revision() == beforeRejectedRevision
			&& destination.historyEntries() == beforeRejectedHistory
			&& selectionKey(destination) == beforeRejectedSelection,
			"invalid Text Apply changed the typed draft, history, selection, or recovery state");
		require(invalid.isDirty() && invalid.snapshot().compare(beforeRejected) != 0, "invalid source was not retained for repair");

		final malformed = Bytes.alloc(1);
		malformed.set(0, 255);
		switch destination.mutate({baseRevision: destination.revision(), mutation: ApplyText(malformed)}) {
			case MutationRejected(SnapshotRejected(diagnostics), _):
				require(diagnostics.length == 1, "malformed Text Apply returned the wrong diagnostic count");
			case other:
				throw 'malformed Text Apply did not fail closed: $other';
		}

		final staleSource = destination.canonicalDraft();
		final staleRevision = destination.revision();
		expectApplied(destination.apply(SetTitle(Literal("newer visual edit"))), DocumentMetadata, "prepare stale Text Apply");
		switch destination.mutate({baseRevision: staleRevision, mutation: ApplyText(staleSource)}) {
			case MutationRejected(RevisionConflict(expectedRevision, actualRevision), _):
				require(expectedRevision == destination.revision()
					&& actualRevision == staleRevision, "stale Text Apply reported the wrong revisions");
			case other:
				throw 'stale Text Apply was not rejected before parsing: $other';
		}

		final oversized = new StringBuf();
		for (_ in 0...EditorTextDocument.MAX_LINE_BYTES + 1)
			oversized.add("x");
		switch invalid.replaceLine(0, oversized.toString()) {
			case TextEditRejected(LineTooLarge(bytes, maximum)):
				require(bytes == maximum + 1, "oversized text line reported the wrong byte bound");
			case other:
				throw 'oversized text line was accepted: $other';
		}
		return 18;
	}

	/** Open one text draft or fail the focused acceptance probe. */
	static function openTextDocument(source:Bytes):EditorTextDocument {
		return switch EditorTextDocument.open(source) {
			case TextDocumentOpened(document): document;
			case TextDocumentOpenRejected(error): throw 'text document did not open: $error';
		};
	}

	/** Require one source-line mutation without depending on enum equality. */
	static function expectTextEdit(result:EditorTextEditResult, label:String):Void {
		switch result {
			case TextEditApplied:
			case TextEditUnchanged:
				throw '$label changed no source';
			case TextEditRejected(error):
				throw '$label was rejected: $error';
		}
	}

	/** Prove that a valid editor draft becomes the gameplay renderer's fixed layout. */
	static function checkRuntimeTerrainProjection():Int {
		final registry = new Registry();
		final width = 32;
		final height = 16;
		final depth = 32;
		final sourceCells = [for (_ in 0...width * height * depth) 0];
		final authoredStoneIndex = (7 * height + 5) * width + 31;
		sourceCells[authoredStoneIndex] = 1;
		final world:EditorPresentationWorld = {
			size: {width: width, height: height, depth: depth},
			palette: [{code: 0, blockType: AIR}, {code: 1, blockType: STONE}]
		};
		final projection:EditorWorldProjection = {
			width: width,
			height: height,
			depth: depth,
			cells: sourceCells,
			columns: [],
			surfaceTops: [],
			surfacePatches: []
		};
		var checks = 0;
		switch projectRuntimeTerrain(world, projection, registry) {
			case RuntimeTerrainReady(cells):
				require(cells.length == 64 * 16 * 32, "runtime terrain did not fill the fixed gameplay volume");
				checks++;
				final runtimeStoneIndex = 31 + 64 * (5 + 16 * 7);
				require(cells[runtimeStoneIndex] == 3, "runtime terrain changed palette resolution or cell order");
				checks++;
				final paddedIndex = 32 + 64 * (5 + 16 * 7);
				require(cells[paddedIndex] == 0, "compact runtime terrain did not pad the unused half with air");
				checks++;
			case RuntimeTerrainUnavailable:
				throw "an admitted editor world did not project for the gameplay renderer";
		}
		final fullWidthCells = [for (_ in 0...64 * height * depth) 0];
		final fullWidthStoneIndex = 63 + 64 * (15 + height * 31);
		fullWidthCells[fullWidthStoneIndex] = 1;
		final fullWidthWorld:EditorPresentationWorld = {
			size: {width: 64, height: height, depth: depth},
			palette: world.palette
		};
		final fullWidthProjection:EditorWorldProjection = {
			width: 64,
			height: height,
			depth: depth,
			cells: fullWidthCells,
			columns: [],
			surfaceTops: [],
			surfacePatches: []
		};
		switch projectRuntimeTerrain(fullWidthWorld, fullWidthProjection, registry) {
			case RuntimeTerrainReady(cells):
				require(cells[fullWidthStoneIndex] == 3, "full-width runtime terrain lost its far boundary cell");
				checks++;
			case RuntimeTerrainUnavailable:
				throw "the full gameplay world did not project for the ordinary terrain renderer";
		}
		final unsupportedProjection:EditorWorldProjection = {
			width: 12,
			height: 1,
			depth: 12,
			cells: [for (_ in 0...144) 0],
			columns: [],
			surfaceTops: [],
			surfacePatches: []
		};
		final unsupportedWorld:EditorPresentationWorld = {
			size: {width: 12, height: 1, depth: 12},
			palette: [{code: 0, blockType: AIR}]
		};
		require(projectRuntimeTerrain(unsupportedWorld, unsupportedProjection, registry) == RuntimeTerrainUnavailable,
			"a custom-size draft bypassed the editor overview fallback");
		checks++;
		final missingPaletteCells = sourceCells.copy();
		missingPaletteCells[0] = 2;
		final missingPaletteProjection:EditorWorldProjection = {
			width: width,
			height: height,
			depth: depth,
			cells: missingPaletteCells,
			columns: [],
			surfaceTops: [],
			surfacePatches: []
		};
		require(projectRuntimeTerrain(world, missingPaletteProjection, registry) == RuntimeTerrainUnavailable,
			"a cell without a palette mapping became plausible runtime terrain");
		checks++;
		require(runtimeCodeForPalette(world, 0, registry) == 0 && runtimeCodeForPalette(world, 1, registry) == 3,
			"incremental terrain palette resolution disagreed with the complete projection");
		checks++;
		require(runtimeCodeForPalette(world, 2, registry) == -1, "incremental terrain palette resolution admitted a missing code");
		checks++;
		final duplicatePaletteWorld:EditorPresentationWorld = {
			size: world.size,
			palette: [{code: 0, blockType: AIR}, {code: 1, blockType: STONE}, {code: 1, blockType: AIR}]
		};
		require(runtimeCodeForPalette(duplicatePaletteWorld, 1, registry) == -1, "incremental terrain palette resolution admitted a duplicate code");
		checks++;
		switch terrainRefreshForCommand(PaintVoxel({x: 4, y: 5, z: 6}, 1)) {
			case RefreshTerrainVoxel(point, paletteCode):
				require(point.x == 4 && point.y == 5 && point.z == 6 && paletteCode == 1, "paint lost its incremental terrain change");
			case KeepTerrain | RefreshAllTerrain:
				throw "paint requested a broad terrain refresh";
		}
		checks++;
		switch terrainRefreshForCommand(EraseVoxel({x: 7, y: 8, z: 9})) {
			case RefreshTerrainVoxel(point, paletteCode):
				require(point.x == 7 && point.y == 8 && point.z == 9 && paletteCode == 0, "erase lost its incremental terrain change");
			case KeepTerrain | RefreshAllTerrain:
				throw "erase requested a broad terrain refresh";
		}
		checks++;
		for (command in [
			PaintVoxels([{x: 1, y: 0, z: 1}], 1),
			EraseVoxels([{x: 1, y: 0, z: 1}]),
			FillBounds({origin: {x: 0, y: 0, z: 0}, size: {width: 1, height: 1, depth: 1}}, 1),
			ResizeWorld({width: 64, height: 16, depth: 32}),
			SetPaletteEntry(1, STONE),
			RestoreLastPlayable
		]) {
			switch terrainRefreshForCommand(command) {
				case RefreshAllTerrain:
				case KeepTerrain | RefreshTerrainVoxel(_, _):
					throw "a broad terrain change requested a narrow refresh";
			}
			checks++;
		}
		switch terrainRefreshForCommand(SetTitle(Literal("Presentation only"))) {
			case KeepTerrain:
			case RefreshTerrainVoxel(_, _) | RefreshAllTerrain:
				throw "a title edit invalidated terrain";
		}
		checks++;
		switch terrainRefreshForBatch([SetTitle(Literal("Metadata batch"))]) {
			case KeepTerrain:
			case RefreshTerrainVoxel(_, _) | RefreshAllTerrain:
				throw "a metadata-only batch invalidated terrain";
		}
		checks++;
		switch terrainRefreshForBatch([SetTitle(Literal("Mixed batch")), PaintVoxel({x: 1, y: 0, z: 1}, 1)]) {
			case RefreshAllTerrain:
			case KeepTerrain | RefreshTerrainVoxel(_, _):
				throw "a terrain batch requested an incremental refresh";
		}
		checks++;
		return checks;
	}

	/**
	 * Prove that one voxel keeps an exact direction-aware history footprint.
	 *
	 * The screen can apply each footprint to its retained projection. Comparing
	 * that projection with a fresh decode protects both the fast path and the
	 * visible terrain after Apply, Undo, and Redo.
	 */
	static function checkTerrainHistoryFootprints():Int {
		var checks = 0;
		final session = open(defaultEditorSettings());
		expectApplied(session.apply(ResizeWorld({width: 4, height: 2, depth: 3})), WorldShape, "terrain history world size");
		expectApplied(session.apply(SetPaletteEntry(1, STONE)), Voxel, "terrain history palette");
		final point:VoxelPoint = {x: 1, y: 1, z: 1};
		final retained = projectWorld(session.draftSnapshot().world);
		require(retained != null
			&& worldPaletteCodeAt(session.draftSnapshot().world, point) == 0, "compact voxel lookup lost an authored air cell");
		checks++;

		applyTerrainFootprint(retained, session.mutate({
			baseRevision: session.revision(),
			mutation: Apply(PaintVoxel(point, 1))
		}), point, 1, "paint");
		checks++;
		require(worldPaletteCodeAt(session.draftSnapshot().world, point) == 1, "compact voxel lookup lost an authored solid cell");
		checks++;
		requireProjectionMatches(retained, session, "paint");
		checks++;

		applyTerrainFootprint(retained, session.mutate({baseRevision: session.revision(), mutation: Undo}), point, 0, "undo");
		checks++;
		requireProjectionMatches(retained, session, "undo");
		checks++;
		applyTerrainFootprint(retained, session.mutate({baseRevision: session.revision(), mutation: Redo}), point, 1, "redo");
		checks++;
		requireProjectionMatches(retained, session, "redo");
		checks++;

		switch session.mutate({baseRevision: session.revision(), mutation: Apply(SetTitle(Literal("Footprint metadata")))}) {
			case MutationApplied(_, _, TerrainUnchanged, _, _, _):
			case _:
				throw "metadata edit did not retain terrain";
		}
		checks++;
		switch session.mutate({
			baseRevision: session.revision(),
			mutation: ApplyBatch([SetTitle(Literal("Footprint batch")), EraseVoxel(point)])
		}) {
			case MutationApplied(_, _, TerrainChanged, _, _, _):
			case _:
				throw "terrain batch exposed an unsafe narrow footprint";
		}
		checks++;
		require(worldPaletteCodeAt(session.draftSnapshot().world, {x: 4, y: 0, z: 0}) == null, "compact voxel lookup admitted an excluded coordinate");
		checks++;
		return checks;
	}

	/**
	 * Compare the trusted one-chunk edit with the complete editing-grid oracle.
	 *
	 * The fast path must keep untouched chunk owners, canonical bytes, run
	 * merging, and malformed-draft rejection identical to the original path.
	 */
	static function checkChunkLocalVoxelEditing():Void {
		final session = open(defaultEditorSettings());
		expectApplied(session.apply(ResizeWorld({width: 64, height: 1, depth: 1})), WorldShape, "chunk-local world size");
		expectApplied(session.apply(SetPaletteEntry(7, STONE)), Voxel, "chunk-local palette");
		final before = session.draftSnapshot();
		require(before.world.chunks.length == 2 && isWorldGridEditable(before.world), "chunk-local fixture did not create two trusted chunks");
		final point:VoxelPoint = {x: 31, y: 0, z: 0};
		final local = readyWorld(paintWorldVoxel(before.world, point, 7, true), "trusted chunk-local paint");
		final complete = readyWorld(paintWorldMany(before.world, [point], 7), "complete-grid paint oracle");
		require(local.chunks[0] != before.world.chunks[0] && local.chunks[1] == before.world.chunks[1],
			"one-voxel paint replaced an unaffected chunk or retained its changed owner");
		require(ScenarioWriter.write(withWorld(before, local)).compare(ScenarioWriter.write(withWorld(before, complete))) == 0,
			"chunk-local paint disagreed with the complete-grid canonical oracle");
		final erased = readyWorld(paintWorldVoxel(local, point, 0, true), "trusted chunk-local erase");
		require(erased.chunks[0].runs.length == 1 && erased.chunks[0].runs[0].paletteCode == 0 && erased.chunks[0].runs[0].count == 32,
			"chunk-local erase did not merge equal neighboring runs");

		final malformedWorld:ScenarioWorld = {
			size: before.world.size,
			palette: before.world.palette,
			chunks: [before.world.chunks[0]],
			fluids: before.world.fluids
		};
		require(!isWorldGridEditable(malformedWorld), "missing chunk coverage became a trusted editor grid");
		final malformed = withWorld(before, malformedWorld);
		final invalidSession = switch EditorSession.open(malformed, new Registry(), defaultEditorSettings()) {
			case EditorOpened(value): value;
			case EditorOpenRejected(error): throw 'repair-mode editor did not open a representable malformed world: $error';
		};
		switch invalidSession.apply(PaintVoxel({x: 1, y: 0, z: 0}, 7)) {
			case EditRejected(DraftWorldIsNotEditable):
			case _:
				throw "untrusted one-voxel paint bypassed complete malformed-world rejection";
		}
	}

	/** Return one successful internal world edit or fail with its exact label. */
	static function readyWorld(result:EditorWorldResult, label:String):ScenarioWorld {
		return switch result {
			case WorldReady(world): world;
			case WorldRejected(error): throw '$label was rejected: $error';
		};
	}

	/** Apply one expected narrow mutation footprint to a retained projection. */
	static function applyTerrainFootprint(projection:EditorWorldProjection, result:EditorMutationResult, expectedPoint:VoxelPoint, expectedPaletteCode:Int,
			operation:String):Void {
		switch result {
			case MutationApplied(_, _, terrain, _, _, _):
				switch terrainRefreshForTerrainChange(terrain) {
					case RefreshTerrainVoxel(point, paletteCode):
						require(point.x == expectedPoint.x && point.y == expectedPoint.y && point.z == expectedPoint.z && paletteCode == expectedPaletteCode,
							'$operation returned the wrong terrain footprint');
						require(patchProjectedVoxel(projection, point, paletteCode), '$operation footprint did not patch the retained projection');
					case KeepTerrain | RefreshAllTerrain:
						throw '$operation did not return one exact voxel footprint';
				}
			case MutationUnchanged(_, _) | MutationRejected(_, _):
				throw '$operation did not commit';
		}
	}

	/** Compare the mutable fast-path cells and derived surfaces with a full decode. */
	static function requireProjectionMatches(retained:EditorWorldProjection, session:EditorSession, operation:String):Void {
		final fresh = projectWorld(session.draftSnapshot().world);
		require(fresh != null
			&& intArraysEqual(retained.cells, fresh.cells)
			&& intArraysEqual(retained.surfaceTops, fresh.surfaceTops)
			&& projectionColumnsKey(retained) == projectionColumnsKey(fresh)
			&& projectionPatchesKey(retained) == projectionPatchesKey(fresh),
			'$operation retained projection disagreed with a full decode');
	}

	/** Compare two integer arrays without relying on target-specific array identity. */
	static function intArraysEqual(left:Array<Int>, right:Array<Int>):Bool {
		if (left.length != right.length)
			return false;
		for (index in 0...left.length)
			if (left[index] != right[index])
				return false;
		return true;
	}

	/** Serialize the small derived column view for deterministic comparison. */
	static function projectionColumnsKey(projection:EditorWorldProjection):String
		return [for (column in projection.columns) '${column.x}:${column.z}:${column.topY}'].join("|");

	/** Serialize the compact surface patches for deterministic comparison. */
	static function projectionPatchesKey(projection:EditorWorldProjection):String
		return [
			for (patch in projection.surfacePatches)
				'${patch.x}:${patch.z}:${patch.width}:${patch.depth}:${patch.topY}:${patch.paletteCode}'
		].join("|");

	/** Prove that a creator gesture becomes one collision-free reloadable object. */
	static function checkCheckpointPlacement():Void {
		final existing:Array<ScenarioObject> = [
			{id: id("editor.checkpoint.n1"), tags: [], placement: Checkpoint(transform(500, 0, 500))},
			{id: id("editor.checkpoint.n2"), tags: [], placement: Checkpoint(transform(1500, 0, 500))}
		];
		switch checkpointCommand({x: 2, y: 1, z: 3}, existing) {
			case PutObject(object):
				require(object.id.text() == "editor.checkpoint.n3", "checkpoint placement reused an authored object ID");
				switch object.placement {
					case Checkpoint(position):
						require(position.xMilli == 2500 && position.yMilli == 1000 && position.zMilli == 3500 && position.yawDegrees == 0,
							"checkpoint placement changed the independently authored snapped transform");
					case _: throw "checkpoint placement emitted the wrong CAXEMAP role";
				}
			case _:
				throw "checkpoint placement did not use the normal object command";
		}
		final reservedRuleIds = [id("editor.rule.checkpoint.n3")];
		final allocated = checkpointTemplate({x: 2, y: 1, z: 3}, existing, reservedRuleIds);
		require(allocated.objectId.text() == "editor.checkpoint.n4", "checkpoint template reused a suffix reserved by a rule");
		switch allocated.commands {
			case [PutObject(object), PutRule(rule)]:
				require(object.id.text() == allocated.objectId.text() && rule.id.text() == "editor.rule.checkpoint.n4",
					"checkpoint template did not keep deterministic paired identities");
				switch [rule.event, rule.actions] {
					case [Interact(eventId), [SetCheckpoint(actionId)]]:
						require(eventId.text() == allocated.objectId.text() && actionId.text() == allocated.objectId.text(),
							"checkpoint template did not connect interaction to checkpoint state");
					case _: throw "checkpoint template changed its playable CaxeFlow rule";
				}
			case _:
				throw "checkpoint template did not emit object and rule commands";
		}

		final session = open(defaultEditorSettings());
		roundTrip(session, checkpointCommand({x: 0, y: 0, z: 0}, session.draftSnapshot().objects), Placement);

		final draft = session.draftSnapshot();
		final template = checkpointTemplate({x: 0, y: 0, z: 0}, draft.objects, [for (rule in draft.flow.rules) rule.id]);
		require(template.commands.length == 2, "checkpoint template did not keep object and behavior in one batch");
		final beforeBytes = session.canonicalDraft();
		final beforeHistory = session.historyEntries();
		switch session.preview({baseRevision: session.revision(), commands: template.commands}) {
			case PreviewAccepted(families, _, _):
				require(families.length == 2 && families[0] == Placement && families[1] == Rule, "checkpoint template preview changed command ownership");
			case other:
				throw 'checkpoint template preview failed: $other';
		}
		require(session.canonicalDraft().compare(beforeBytes) == 0 && session.historyEntries() == beforeHistory,
			"checkpoint template preview changed the live draft");
		final missingObject = id("editor.missing.checkpoint-template");
		switch session.mutate({baseRevision: session.revision(), mutation: ApplyBatch([template.commands[0], RemoveObject(missingObject)])}) {
			case MutationRejected(MissingObject(id), _):
				require(id.text() == missingObject.text(), "checkpoint template partial failure reported the wrong object");
			case other:
				throw 'checkpoint template partial failure was not atomic: $other';
		}
		require(session.canonicalDraft().compare(beforeBytes) == 0 && session.historyEntries() == beforeHistory,
			"checkpoint template partial failure changed bytes or history");
		switch session.mutate({baseRevision: session.revision(), mutation: ApplyBatch(template.commands)}) {
			case MutationApplied(families, _, _, _, undoDepth, redoDepth):
				require(families.length == 2 && families[0] == Placement && families[1] == Rule && undoDepth == beforeHistory + 1 && redoDepth == 0,
					"checkpoint template did not commit as one reversible transaction");
			case other:
				throw 'checkpoint template commit failed: $other';
		}
		final committed = expectValid(session, "playable checkpoint template");
		requireTestStarted(session.enterTestPlay(), "playable checkpoint template");
		final test = session.testPlay();
		require(test != null, "checkpoint template Test Play did not start");
		test.runTick({events: [flowEventOccurrence(Interact(template.objectId), ActorEventContext(PLAYER))], positions: []});
		final activeCheckpoint = test.checkpoint();
		require(activeCheckpoint != null && activeCheckpoint.text() == template.objectId.text(),
			"checkpoint template interaction did not change Test Play checkpoint state");
		require(session.leaveTestPlay(), "checkpoint template Test Play did not return to editing");
		require(session.canonicalDraft().compare(committed) == 0, "checkpoint template Test Play changed canonical bytes");
		switch session.mutate({baseRevision: session.revision(), mutation: Undo}) {
			case MutationApplied(_, _, _, _, _, _):
			case other:
				throw 'checkpoint template undo failed: $other';
		}
		require(session.canonicalDraft().compare(beforeBytes) == 0, "checkpoint template undo left a partial object or rule");
	}

	/** Prove one visual gesture creates exact one-cell trigger bounds. */
	static function checkTriggerPlacement():Void {
		final existing:Array<ScenarioObject> = [
			{id: id("editor.trigger.n1"), tags: [], placement: TriggerZone({origin: {x: 0, y: 0, z: 0}, size: {width: 1, height: 1, depth: 1}})},
			{id: id("editor.trigger.n3"), tags: [], placement: TriggerZone({origin: {x: 2, y: 0, z: 0}, size: {width: 1, height: 1, depth: 1}})}
		];
		final command = triggerZoneCommand({x: 2, y: 1, z: 3}, existing);
		final triggerId = id("editor.trigger.n2");
		switch command {
			case PutObject(object):
				require(object.id.text() == triggerId.text(), "trigger placement did not fill the first available ID gap");
				require(object.tags.length == 0, "trigger placement invented campaign-specific tags");
				switch object.placement {
					case TriggerZone(bounds):
						require(bounds.origin.x == 2 && bounds.origin.y == 1 && bounds.origin.z == 3, "trigger placement changed the selected voxel");
						require(bounds.size.width == 1 && bounds.size.height == 1 && bounds.size.depth == 1,
							"trigger placement did not create one-cell bounds");
					case _: throw "trigger placement emitted the wrong CAXEMAP role";
				}
			case _:
				throw "trigger placement did not use the normal object command";
		}
		final changes = changesFor(command);
		require(changes.length == 1 && isObjectChange(changes[0], triggerId), "trigger placement lost its changed-object identity");

		final session = open(defaultEditorSettings());
		expectApplied(session.apply(ResizeWorld({width: 4, height: 3, depth: 4})), WorldShape, "prepare trigger placement world");
		roundTrip(session, triggerZoneCommand({x: 2, y: 1, z: 3}, session.draftSnapshot().objects), Placement);
		final canonical = expectValid(session, "placed trigger");
		require(canonical.compare(session.canonicalDraft()) == 0, "trigger placement changed canonical save bytes during validation");
		requireTestStarted(session.enterTestPlay(), "placed trigger Test Play");
		require(session.leaveTestPlay(), "placed trigger Test Play did not return to editing");
		require(session.canonicalDraft().compare(canonical) == 0, "placed trigger Test Play changed the editor draft");
	}

	/** Prove one reloadable recipe crosses the canonical editor history boundary. */
	static function checkCatalogObjectPlacement():Void {
		final recipe = new EditorObjectRecipe("mechanism", "MECHANISM", "MECANISMO",
			EditorStatefulObject(new ContentId("caxecraft:mechanism"), new ContentId("caxecraft:idle")));
		final session = open(defaultEditorSettings());
		expectApplied(session.apply(ResizeWorld({width: 4, height: 3, depth: 4})), WorldShape, "prepare browser placement world");
		final worldSize:VoxelSize = {width: 4, height: 3, depth: 4};
		final command = switch objectRecipeTemplate(recipe, {x: 1, y: 0, z: 2},
			templateContext(session.draftSnapshot().id, worldSize, session.draftSnapshot().objects, [], [])) {
			case ObjectTemplateRejected(error): throw 'catalog placement rejected a stateful recipe: $error';
			case ObjectTemplateReady(value):
				require(value.commands.length == 1, "stateful catalog placement invented extra behavior");
				value.commands[0];
		};
		switch command {
			case PutObject(object):
				require(object.id.text() == "editor.mechanism.n1", "catalog placement chose the wrong independent identity");
				switch object.placement {
					case StatefulObject(objectType, initialState, position):
						require(objectType.text() == "caxecraft:mechanism"
							&& initialState.text() == "caxecraft:idle"
							&& position.xMilli == 1500
							&& position.yMilli == 0
							&& position.zMilli == 2500,
							"catalog placement changed the independently authored payload");
					case _: throw "catalog placement changed the recipe kind";
				}
			case _:
				throw "catalog placement did not use the canonical object command";
		}
		roundTrip(session, command, Placement);

		final point:VoxelPoint = {x: 2, y: 1, z: 3};
		final itemCommand = requiredRecipeCommand(new EditorObjectRecipe("item", "ITEM", "OBJETO", EditorItem(content("caxecraft:item"), 1)), point,
			session.draftSnapshot().objects, []);
		switch itemCommand {
			case PutObject({placement: Item(itemType, 1, position)}):
				require(itemType.text() == "caxecraft:item" && position.xMilli == 2500 && position.yMilli == 1000 && position.zMilli == 3500,
					"item browser recipe changed its content, quantity, or snapped transform");
			case _:
				throw "item browser recipe emitted the wrong placement role";
		}
		roundTrip(session, itemCommand, Placement);

		final npcRecipe = new EditorObjectRecipe("npc", "NPC", "PNJ", EditorNpc(content("caxecraft:ivvy")));
		final occupiedRule = id("editor.rule.npc.n1");
		final readyNpcTemplate = switch objectRecipeTemplate(npcRecipe, point,
			templateContext(session.draftSnapshot().id, worldSize, session.draftSnapshot().objects, [id("editor.dialogue.npc.n2")], [occupiedRule])) {
			case ObjectTemplateRejected(error): throw 'NPC browser rejected a new character: $error';
			case ObjectTemplateReady(value): value;
		};
		switch readyNpcTemplate.commands {
			case [
				PutObject({id: objectId, placement: Npc(npcType, dialogueId, _)}),
				PutDialogue({id: words, lines: [{speaker: speaker, text: Literal(sentence)}]}),
				PutRule(rule)
			]:
				require(readyNpcTemplate.objectId.text() == "editor.npc.n3"
					&& objectId.text() == readyNpcTemplate.objectId.text()
					&& npcType.text() == "caxecraft:ivvy"
					&& dialogueId.text() == "editor.dialogue.npc.n3"
					&& words.text() == dialogueId.text(),
					"NPC dialogue template changed its collision-free object or content references");
				require(speaker != null && speaker.text() == objectId.text() && sentence == "Hello!", "a new character does not say its first sentence");
				require(rule.id.text() == "editor.rule.npc.n3" && rule.repeat == Repeat && rule.priority == 0,
					"NPC dialogue template changed its collision-free rule identity or policy");
				switch rule.event {
					case Interact(interacted): require(interacted.text() == objectId.text(), "NPC dialogue rule targeted the wrong object");
					case _: throw "NPC dialogue template emitted the wrong WHEN card";
				}
				switch rule.predicate {
					case Always:
					case _: throw "NPC dialogue template emitted the wrong IF card";
				}
				switch rule.actions {
					case [ShowDialogue(dialogue)]:
						require(dialogue.text() == words.text(), "NPC dialogue template emitted the wrong DO card");
					case _: throw "NPC dialogue template emitted the wrong DO card count";
				}
			case _:
				throw "NPC browser did not create one atomic placement and dialogue rule";
		}
		final beforeNpcHistory = session.historyEntries();
		switch session.mutate({baseRevision: session.revision(), mutation: ApplyBatch(readyNpcTemplate.commands)}) {
			case MutationApplied(families, _, _, _, undoDepth, redoDepth):
				require(families.length == 3 && families[0] == Placement && families[1] == Dialogue && families[2] == Rule
					&& undoDepth == beforeNpcHistory + 1 && redoDepth == 0,
					"NPC dialogue template did not commit as one reversible transaction");
			case other:
				throw 'NPC dialogue template commit failed: $other';
		}

		final bridgeRecipe = new EditorObjectRecipe("bridge-switch", "BRIDGE + SWITCH", "PUENTE + INTERRUPTOR", EditorLinkedStatefulPair({
			objectType: content("caxecraft:mechanism"),
			initialState: content("caxecraft:idle"),
			activeState: content("caxecraft:active")
		}, {
			objectType: content("caxecraft:mechanism"),
			initialState: content("caxecraft:idle"),
			activeState: content("caxecraft:active")
		}));
		switch objectRecipeTemplate(bridgeRecipe, {x: 0, y: 0, z: 0},
			templateContext(session.draftSnapshot().id, {width: 1, height: 3, depth: 1}, [], [], [])) {
			case ObjectTemplateRejected(EditorTemplateNeedsAdjacentCell):
			case _:
				throw "linked template did not reject a world without a neighboring cell";
		}
		final readyBridgeTemplate = switch objectRecipeTemplate(bridgeRecipe, {x: 0, y: 0, z: 0},
			templateContext(session.draftSnapshot().id, worldSize, session.draftSnapshot().objects, [], [id("editor.rule.bridge-switch.n1")])) {
			case ObjectTemplateRejected(error): throw 'bridge template rejected admitted data: $error';
			case ObjectTemplateReady(value): value;
		};
		switch readyBridgeTemplate.commands {
			case [
				PutObject({id: sourceId, placement: StatefulObject(_, sourceInitial, sourcePosition)}),
				PutObject({id: targetId, placement: StatefulObject(_, targetInitial, targetPosition)}),
				PutRule(rule)
			]:
				require(readyBridgeTemplate.objectId.text() == "editor.bridge-switch.source.n2"
					&& sourceId.text() == readyBridgeTemplate.objectId.text()
					&& targetId.text() == "editor.bridge-switch.target.n2"
					&& sourceInitial.text() == "caxecraft:idle"
					&& targetInitial.text() == "caxecraft:idle"
					&& sourcePosition.zMilli == 500
					&& targetPosition.zMilli == 1500,
					"bridge template changed its collision-free identities, states, or adjacent placement");
				require(rule.id.text() == "editor.rule.bridge-switch.n2" && rule.repeat == Repeat && rule.priority == 0,
					"bridge template changed its rule identity or policy");
				switch rule.event {
					case Interact(id): require(id.text() == sourceId.text(), "bridge template WHEN card targeted the wrong switch");
					case _: throw "bridge template emitted the wrong WHEN card";
				}
				switch rule.predicate {
					case All([
						ObjectStateIs(actualSource, sourceState),
						ObjectStateIs(actualTarget, targetState)
					]):
						require(actualSource.text() == sourceId.text()
							&& actualTarget.text() == targetId.text()
							&& sourceState.text() == "caxecraft:idle"
							&& targetState.text() == "caxecraft:idle",
							"bridge template IF card lost one initial-state guard");
					case _: throw "bridge template emitted the wrong IF card";
				}
				switch rule.actions {
					case [
						SetObjectState(actualSource, sourceState),
						SetObjectState(actualTarget, targetState)
					]:
						require(actualSource.text() == sourceId.text()
							&& actualTarget.text() == targetId.text()
							&& sourceState.text() == "caxecraft:active"
							&& targetState.text() == "caxecraft:active",
							"bridge template DO cards lost their paired active states");
					case _: throw "bridge template emitted the wrong ordered DO cards";
				}
			case _:
				throw "bridge template did not produce two objects and one rule";
		}
		final beforeBridgeHistory = session.historyEntries();
		switch session.mutate({baseRevision: session.revision(), mutation: ApplyBatch(readyBridgeTemplate.commands)}) {
			case MutationApplied(families, _, _, _, undoDepth, redoDepth):
				require(families.length == 3
					&& families[0] == Placement
					&& families[1] == Placement
					&& families[2] == Rule
					&& undoDepth == beforeBridgeHistory + 1
					&& redoDepth == 0,
					"bridge template did not commit as one reversible transaction");
			case other:
				throw 'bridge template commit failed: $other';
		}

		final waveRecipe = new EditorObjectRecipe("enemy-wave-entity", "ENTITY WAVE", "OLEADA DE ENTIDADES", EditorEnemyWave(content("caxecraft:entity")));
		switch objectRecipeTemplate(waveRecipe, {x: 0, y: 0, z: 0}, templateContext(session.draftSnapshot().id, {width: 1, height: 3, depth: 1}, [], [], [])) {
			case ObjectTemplateRejected(EditorEnemyWaveNeedsSpace):
			case _:
				throw "enemy-wave template did not reject a world without three surrounding cells";
		}
		final readyWaveTemplate = switch objectRecipeTemplate(waveRecipe, {x: 2, y: 1, z: 3},
			templateContext(session.draftSnapshot().id, worldSize, session.draftSnapshot().objects, [], [id("editor.rule.enemy-wave-entity.hide.n1")])) {
			case ObjectTemplateRejected(error): throw 'enemy-wave template rejected admitted data: $error';
			case ObjectTemplateReady(value): value;
		};
		switch readyWaveTemplate.commands {
			case [
				PutObject({id: zoneId, placement: TriggerZone(zone)}),
				PutObject({id: enemy1, placement: Entity(type1, position1)}),
				PutObject({id: enemy2, placement: Entity(type2, position2)}),
				PutObject({id: enemy3, placement: Entity(type3, position3)}),
				PutRule(hideRule),
				PutRule(spawnRule)
			]:
				require(readyWaveTemplate.objectId.text() == "editor.enemy-wave-entity.zone.n2"
					&& zoneId.text() == readyWaveTemplate.objectId.text()
					&& zone.origin.x == 2
					&& zone.origin.y == 1
					&& zone.origin.z == 3
					&& enemy1.text() == "editor.enemy-wave-entity.enemy.n2.i1"
					&& enemy2.text() == "editor.enemy-wave-entity.enemy.n2.i2"
					&& enemy3.text() == "editor.enemy-wave-entity.enemy.n2.i3"
					&& type1.text() == "caxecraft:entity"
					&& type2.text() == "caxecraft:entity"
					&& type3.text() == "caxecraft:entity"
					&& position1.xMilli == 1500
					&& position1.zMilli == 2500
					&& position2.xMilli == 2500
					&& position2.zMilli == 2500
					&& position3.xMilli == 3500
					&& position3.zMilli == 2500,
					"enemy-wave template changed its collision-safe identities or nearest-cell layout");
				switch hideRule.event {
					case LevelEntered(level):
						require(level.text() == session.draftSnapshot().id.text()
							&& hideRule.id.text() == "editor.rule.enemy-wave-entity.hide.n2"
							&& hideRule.priority == 0
							&& hideRule.repeat == Once,
							"enemy-wave setup rule changed its level, identity, priority, or policy");
					case _: throw "enemy-wave setup rule emitted the wrong WHEN card";
				}
				switch hideRule.actions {
					case [Despawn(hidden1), Despawn(hidden2), Despawn(hidden3)]:
						require(hidden1.text() == enemy1.text() && hidden2.text() == enemy2.text() && hidden3.text() == enemy3.text(),
							"enemy-wave setup rule did not hide every authored enemy in order");
					case _: throw "enemy-wave setup rule emitted the wrong DO cards";
				}
				switch spawnRule.event {
					case EnterZone(actualZone):
						require(actualZone.text() == zoneId.text()
							&& spawnRule.id.text() == "editor.rule.enemy-wave-entity.spawn.n2"
							&& spawnRule.priority == 0
							&& spawnRule.repeat == Once,
							"enemy-wave trigger rule changed its zone, identity, priority, or policy");
					case _: throw "enemy-wave trigger rule emitted the wrong WHEN card";
				}
				switch spawnRule.actions {
					case [Spawn(spawned1), Spawn(spawned2), Spawn(spawned3)]:
						require(spawned1.text() == enemy1.text() && spawned2.text() == enemy2.text() && spawned3.text() == enemy3.text(),
							"enemy-wave trigger rule did not reveal every authored enemy in order");
					case _: throw "enemy-wave trigger rule emitted the wrong DO cards";
				}
			case _:
				throw "enemy-wave template did not produce one trigger, three enemies, and two rules";
		}
		final beforeWaveHistory = session.historyEntries();
		switch session.mutate({baseRevision: session.revision(), mutation: ApplyBatch(readyWaveTemplate.commands)}) {
			case MutationApplied(families, _, _, _, undoDepth, redoDepth):
				require(families.length == 6 && families[0] == Placement && families[1] == Placement && families[2] == Placement
					&& families[3] == Placement && families[4] == Rule && families[5] == Rule && undoDepth == beforeWaveHistory + 1 && redoDepth == 0,
					"enemy-wave template did not commit as one reversible transaction");
			case other:
				throw 'enemy-wave template commit failed: $other';
		}

		final enemyCommand = requiredRecipeCommand(new EditorObjectRecipe("enemy", "ENEMY", "ENEMIGO", EditorEnemy(content("caxecraft:entity"))), point,
			session.draftSnapshot().objects, []);
		switch enemyCommand {
			case PutObject({placement: Entity(entityType, _)}):
				require(entityType.text() == "caxecraft:entity", "enemy browser recipe changed its entity type");
			case _:
				throw "enemy browser recipe emitted the wrong placement role";
		}
		roundTrip(session, enemyCommand, Placement);
		final canonical = expectValid(session, "browser placement kinds");
		expectCodecRoundTrip(canonical);
		requireTestStarted(session.enterTestPlay(), "browser placement kinds");
		final testPlay = switch session.testPlay() {
			case null: throw "NPC dialogue template Test Play did not start";
			case value: value;
		};
		final waveSetupTick = testPlay.runTick({
			events: [flowEventOccurrence(LevelEntered(session.draftSnapshot().id))],
			positions: []
		});
		switch waveSetupTick.presentation {
			case [ObjectDespawned(enemy1), ObjectDespawned(enemy2), ObjectDespawned(enemy3)]:
				require(enemy1.text() == "editor.enemy-wave-entity.enemy.n2.i1"
					&& enemy2.text() == "editor.enemy-wave-entity.enemy.n2.i2"
					&& enemy3.text() == "editor.enemy-wave-entity.enemy.n2.i3",
					"enemy-wave setup hid the wrong Test Play objects");
			case _:
				throw "enemy-wave setup did not hide its enemies in Test Play";
		}
		require(!testPlay.objectActive(id("editor.enemy-wave-entity.enemy.n2.i1"))
			&& !testPlay.objectActive(id("editor.enemy-wave-entity.enemy.n2.i2"))
			&& !testPlay.objectActive(id("editor.enemy-wave-entity.enemy.n2.i3")),
			"enemy-wave setup left an enemy active before entry");
		final waveSpawnTick = testPlay.runTick({
			events: [
				flowEventOccurrence(EnterZone(readyWaveTemplate.objectId), SpatialEventContext(PLAYER, {
					xMilli: 1500,
					yMilli: 1000,
					zMilli: 3500
				}, {
					xMilli: 2500,
					yMilli: 1000,
					zMilli: 3500
				}, false))
			],
			positions: []
		});
		switch waveSpawnTick.presentation {
			case [ObjectSpawned(enemy1), ObjectSpawned(enemy2), ObjectSpawned(enemy3)]:
				require(enemy1.text() == "editor.enemy-wave-entity.enemy.n2.i1"
					&& enemy2.text() == "editor.enemy-wave-entity.enemy.n2.i2"
					&& enemy3.text() == "editor.enemy-wave-entity.enemy.n2.i3",
					"enemy-wave trigger revealed the wrong Test Play objects");
			case _:
				throw "enemy-wave trigger did not reveal its enemies in Test Play";
		}
		require(testPlay.objectActive(id("editor.enemy-wave-entity.enemy.n2.i1"))
			&& testPlay.objectActive(id("editor.enemy-wave-entity.enemy.n2.i2"))
			&& testPlay.objectActive(id("editor.enemy-wave-entity.enemy.n2.i3")),
			"enemy-wave trigger did not retain all active enemies");
		final npcTick = testPlay.runTick({
			events: [
				flowEventOccurrence(Interact(readyNpcTemplate.objectId), ActorEventContext(PLAYER))
			],
			positions: []
		});
		switch npcTick.presentation {
			case [DialogueRequested(dialogue)]:
				require(dialogue.text() == "editor.dialogue.npc.n3", "NPC interaction requested the wrong dialogue in Test Play");
			case _:
				throw "NPC interaction did not request one dialogue in Test Play";
		}
		final bridgeTick = testPlay.runTick({
			events: [
				flowEventOccurrence(Interact(readyBridgeTemplate.objectId), ActorEventContext(PLAYER))
			],
			positions: []
		});
		switch bridgeTick.presentation {
			case [
				ObjectStateChanged(sourceId, sourceState),
				ObjectStateChanged(targetId, targetState)
			]:
				require(sourceId.text() == readyBridgeTemplate.objectId.text()
					&& sourceState.text() == "caxecraft:active"
					&& targetId.text() == "editor.bridge-switch.target.n2"
					&& targetState.text() == "caxecraft:active",
					"bridge switch Test Play changed the wrong object states");
			case _:
				throw "bridge switch did not publish its paired state changes in Test Play";
		}
		require(testPlay.objectState(readyBridgeTemplate.objectId).text() == "caxecraft:active"
			&& testPlay.objectState(id("editor.bridge-switch.target.n2")).text() == "caxecraft:active",
			"bridge switch Test Play did not retain both active states");
		require(session.leaveTestPlay(), "browser placement Test Play did not return to editing");
		require(session.canonicalDraft().compare(canonical) == 0, "browser placement Test Play changed the editor draft");
	}

	/** Require one browser recipe to produce an ordinary canonical command. */
	static function requiredRecipeCommand(recipe:EditorObjectRecipe, point:VoxelPoint, objects:Array<ScenarioObject>,
			dialogueIds:Array<ScenarioId>):EditorCommand
		return switch objectRecipeTemplate(recipe, point, templateContext(id("editor.qa"), {width: 4, height: 3, depth: 4}, objects, dialogueIds, [])) {
			case ObjectTemplateRejected(error): throw 'browser recipe ${recipe.id} was rejected: $error';
			case ObjectTemplateReady(value):
				if (value.commands.length != 1)
					throw 'browser recipe ${recipe.id} unexpectedly required a command batch';
				value.commands[0];
		};

	/** Build named recipe facts for tests without repeating positional payloads. */
	static function templateContext(scenarioId:ScenarioId, worldSize:VoxelSize, objects:Array<ScenarioObject>, dialogueIds:Array<ScenarioId>,
			ruleIds:Array<ScenarioId>):caxecraft.editor.EditorPlacement.EditorObjectTemplateContext
		return {
			scenarioId: scenarioId,
			worldSize: worldSize,
			objects: objects,
			dialogueIds: dialogueIds,
			ruleIds: ruleIds,
			firstSentence: "Hello!"
		};

	/** Build the viewport's named draft facts with the focused probe palette. */
	static function viewportToolContext(worldSize:VoxelSize, selection:Null<VoxelBounds>, objects:Array<ScenarioObject>, ruleIds:Array<ScenarioId>,
			dialogueIds:Array<ScenarioId>, recipe:Null<EditorObjectRecipe>):caxecraft.editor.EditorViewport.EditorToolContext
		return {
			scenarioId: id("editor.viewport"),
			worldSize: worldSize,
			paletteCode: 1,
			selection: selection,
			objects: objects,
			ruleIds: ruleIds,
			dialogueIds: dialogueIds,
			firstSentence: "Hello!",
			recipe: recipe
		};

	/** Prove one selected object becomes a distinct canonical copy with the same payload. */
	static function checkObjectDuplication():Void {
		final sourceId = id("machine.source");
		final source:ScenarioObject = {
			id: sourceId,
			tags: [new ScenarioTag("puzzle")],
			placement: StatefulObject(content("caxecraft:machine"), content("caxecraft:ready"), transform(1500, 1000, 2500))
		};
		final duplicate = duplicateObject(sourceId, [
			source,
			{
				id: id("machine.source.copy.n1"),
				tags: [],
				placement: Checkpoint(transform(500, 0, 500))
			}
		]);
		require(duplicate != null && duplicate.id.text() == "machine.source.copy.n2", "object duplication reused an authored identity");
		source.tags.push(new ScenarioTag("source-only"));
		switch duplicate.command {
			case PutObject(copy):
				require(copy.id.text() == duplicate.id.text() && copy.tags.length == 1 && copy.tags[0].text() == "puzzle",
					"object duplication lost identity or tags");
				switch copy.placement {
					case StatefulObject(objectType, initialState, position):
						require(objectType.text() == "caxecraft:machine"
							&& initialState.text() == "caxecraft:ready"
							&& position.xMilli == 1500
							&& position.yMilli == 1000
							&& position.zMilli == 2500,
							"object duplication changed the independently authored placement payload");
					case _: throw "object duplication changed the placement role";
				}
			case _:
				throw "object duplication did not use the canonical object command";
		}

		final session = open(defaultEditorSettings());
		final checkpointId = id("duplicate.checkpoint");
		expectApplied(session.apply(PutObject({id: checkpointId, tags: [], placement: Checkpoint(transform(500, 0, 500))})), Placement,
			"prepare duplicate history");
		final checkpointCopy = duplicateObject(checkpointId, session.draftSnapshot().objects);
		require(checkpointCopy != null, "object duplication lost a selected checkpoint");
		roundTrip(session, checkpointCopy.command, Placement);

		final triggerId = id("duplicate.trigger");
		final triggerPlan = duplicateObjectWithConnectedRules(triggerId, withRules(withObjects(baseScenario(), [
			{id: triggerId, tags: [], placement: TriggerZone({origin: {x: 0, y: 0, z: 0}, size: {width: 2, height: 2, depth: 2}})}
		]), [
			{
				id: id("rule.trigger-enter"),
				priority: 1,
				repeat: Once,
				event: EnterZone(triggerId),
				predicate: Always,
				actions: [Spawn(checkpointId)]
			},
			{
				id: id("rule.unrelated"),
				priority: 2,
				repeat: Repeat,
				event: Interact(checkpointId),
				predicate: Always,
				actions: []
			}
		]));
		if (triggerPlan == null)
			throw "normal trigger duplication lost its source";
		require(triggerPlan.commands.length == 2, "normal trigger duplication omitted connected behavior or copied an unrelated rule");
		switch triggerPlan.commands[1] {
			case PutRule(rule):
				switch rule.event {
					case EnterZone(zone):
						require(zone.text() == triggerPlan.id.text() && rule.id.text() == "rule.trigger-enter.copy.n1",
							"trigger behavior copy retained the old source or rule identity");
					case _: throw "trigger behavior copy changed its event kind";
				}
			case _:
				throw "trigger behavior copy did not use the canonical rule command";
		}

		final lifecycle = open(defaultEditorSettings());
		final lifecycleTrigger = id("duplicate.lifecycle-trigger");
		expectApplied(lifecycle.apply(PutObject({
			id: lifecycleTrigger,
			tags: [],
			placement: TriggerZone({origin: {x: 0, y: 0, z: 0}, size: {width: 1, height: 1, depth: 1}})
		})), Placement, "prepare trigger lifecycle");
		expectApplied(lifecycle.apply(PutRule({
			id: id("rule.lifecycle-enter"),
			priority: 1,
			repeat: Once,
			event: EnterZone(lifecycleTrigger),
			predicate: Always,
			actions: []
		})), Rule, "prepare connected trigger behavior");
		final lifecycleCopy = duplicateObjectWithConnectedRules(lifecycleTrigger, lifecycle.draftSnapshot());
		if (lifecycleCopy == null)
			throw "trigger lifecycle copy lost its source";
		switch lifecycle.mutate({baseRevision: lifecycle.revision(), mutation: ApplyBatch(lifecycleCopy.commands)}) {
			case MutationApplied(_, _, _, _, _, _):
			case other:
				throw 'trigger lifecycle copy failed: $other';
		}
		final deletePlan = deleteObjectWithConnectedRules(lifecycleCopy.id, lifecycle.draftSnapshot());
		require(deletePlan.commands.length == 2, "trigger deletion did not include its copied rule");
		switch lifecycle.mutate({baseRevision: lifecycle.revision(), mutation: ApplyBatch(deletePlan.commands)}) {
			case MutationApplied(families, changes, _, _, _, _):
				require(families.length == 2 && families[0] == Rule && families[1] == Placement, "trigger deletion changed command ownership");
				require(changes.length == 2, "trigger deletion lost the copied object or rule identity");
			case other:
				throw 'trigger lifecycle deletion failed: $other';
		}
		switch lifecycle.query(InspectValidation) {
			case ValidationObserved(_, DraftPlayable(_)):
			case ValidationObserved(_, DraftInvalid(diagnostics)):
				throw 'trigger deletion left an invalid draft: ${Std.string(diagnostics[0])}';
			case _:
				throw "trigger deletion returned the wrong validation observation";
		}
	}

	/**
		An edited rule stays at its place among the rule cards of a thing.

		Without this, the next rule comes under the mouse, and a second quick click
		changes the wrong one.
	**/
	static function checkEditedRuleKeepsItsPlace():Void {
		final session = open(defaultEditorSettings());
		expectApplied(session.apply(PutObject({id: CHECKPOINT, tags: [], placement: Checkpoint(transform(500, 0, 500))})), Placement,
			"place a thing for its rules");
		for (name in ["rule.first", "rule.middle", "rule.last"])
			expectApplied(session.apply(PutRule(placeRule(name, 0))), Rule, 'add $name');
		final order = "rule.first rule.middle rule.last";
		require(shownRules(session) == order, "a new rule does not go to the end of the list");
		for (name in ["rule.first", "rule.middle", "rule.last"]) {
			for (priority in [1, 2]) {
				expectApplied(session.apply(PutRule(placeRule(name, priority))), Rule, 'edit $name');
				require(shownRules(session) == order, 'an edit moved $name in the list');
			}
			expectHistory(session.undo(), Rule, 'undo the edit of $name');
			require(shownRules(session) == order, 'Undo moved $name in the list');
			expectHistory(session.redo(), Rule, 'redo the edit of $name');
			require(shownRules(session) == order, 'Redo moved $name in the list');
		}
		for (rule in session.draftSnapshot().flow.rules)
			require(rule.priority == 2, 'the edit of ${rule.id.text()} was lost');
	}

	/** One rule of the thing that several rules name. */
	static function placeRule(name:String, priority:Int):FlowRule
		return {
			id: id(name),
			priority: priority,
			repeat: Repeat,
			event: Interact(CHECKPOINT),
			predicate: Always,
			actions: [SetCheckpoint(CHECKPOINT)]
		};

	/**
		Name the rules in the order of their cards in the editor.

		`draftSnapshot` would not do. It reads the saved bytes, which are sorted by ID.
	**/
	static function shownRules(session:EditorSession):String
		return switch session.query(InspectPresentationDetails) {
			case PresentationDetailsObserved(_, details): [for (rule in details.flowRules) rule.ruleId.text()].join(" ");
			case _: throw "the rule cards returned the wrong observation";
		};

	/** Preserve an optional environment through the editor's text-byte boundary. */
	static function checkEnvironmentTextRoundTrip():Void {
		final source = File.getBytes("test/fixtures/caxemap/environment.caxemap");
		final opened = switch EditorSession.openBytes(source, new Registry(), defaultEditorSettings()) {
			case EditorOpened(value): value;
			case EditorOpenRejected(error): throw 'editor rejected the environment fixture: $error';
		};
		final environment = opened.draftSnapshot().environment;
		require(environment != null && environment.edges.length == 0 && environment.sun == null, "editor text import lost the optional environment choices");
		require(opened.canonicalDraft().compare(source) == 0, "editor text round-trip changed the environment bytes");

		var focus = firstEnvironmentControl();
		for (_ in 0...17)
			focus = moveEnvironmentControl(focus, EditorEnvironmentDirection.Increase);
		require(focus == EditorEnvironmentControl.Done
			&& moveEnvironmentControl(focus, EditorEnvironmentDirection.Increase) == EditorEnvironmentControl.Enabled
			&& moveEnvironmentControl(EditorEnvironmentControl.Enabled, EditorEnvironmentDirection.Decrease) == EditorEnvironmentControl.Done,
			"environment controls did not remain reachable in both directions");

		applyEnvironmentEdit(opened, EditorEnvironmentControl.SkyRed, EditorEnvironmentDirection.Increase);
		applyEnvironmentEdit(opened, EditorEnvironmentControl.SkyGreen, EditorEnvironmentDirection.Decrease);
		applyEnvironmentEdit(opened, EditorEnvironmentControl.SkyBlue, EditorEnvironmentDirection.Increase);
		applyEnvironmentEdit(opened, EditorEnvironmentControl.SunEnabled, EditorEnvironmentDirection.Increase);
		applyEnvironmentEdit(opened, EditorEnvironmentControl.SunX, EditorEnvironmentDirection.Increase);
		applyEnvironmentEdit(opened, EditorEnvironmentControl.SunY, EditorEnvironmentDirection.Increase);
		applyEnvironmentEdit(opened, EditorEnvironmentControl.SunZ, EditorEnvironmentDirection.Decrease);
		applyEnvironmentEdit(opened, EditorEnvironmentControl.SunRadius, EditorEnvironmentDirection.Increase);
		applyEnvironmentEdit(opened, EditorEnvironmentControl.CloudCount, EditorEnvironmentDirection.Increase);
		applyEnvironmentEdit(opened, EditorEnvironmentControl.CloudSpeed, EditorEnvironmentDirection.Decrease);
		applyEnvironmentEdit(opened, EditorEnvironmentControl.CloudSeed, EditorEnvironmentDirection.Increase);
		applyEnvironmentEdit(opened, EditorEnvironmentControl.NorthEdge, EditorEnvironmentDirection.Increase);
		applyEnvironmentEdit(opened, EditorEnvironmentControl.SouthEdge, EditorEnvironmentDirection.Increase);
		applyEnvironmentEdit(opened, EditorEnvironmentControl.EastEdge, EditorEnvironmentDirection.Increase);
		applyEnvironmentEdit(opened, EditorEnvironmentControl.WestEdge, EditorEnvironmentDirection.Increase);
		applyEnvironmentEdit(opened, EditorEnvironmentControl.SouthEdge, EditorEnvironmentDirection.Decrease);
		applyEnvironmentEdit(opened, EditorEnvironmentControl.ContinueWater, EditorEnvironmentDirection.Increase);
		final edited = opened.draftSnapshot().environment;
		if (edited == null)
			throw "environment controls removed the enabled environment";
		require(edited.sky.red == 97
			&& edited.sky.green == 147
			&& edited.sky.blue == 172
			&& edited.sun != null
			&& edited.sun.x == -299
			&& edited.sun.y == 701
			&& edited.sun.z == 249
			&& edited.sun.radiusMilli == 301
			&& edited.clouds.count == 3
			&& edited.clouds.speedMilli == 499
			&& edited.clouds.seed == 74
			&& hasEnvironmentEdge(edited.edges, North)
			&& !hasEnvironmentEdge(edited.edges, South)
			&& hasEnvironmentEdge(edited.edges, East)
			&& hasEnvironmentEdge(edited.edges, West)
			&& edited.continueWater,
			"environment controls changed the wrong field or lost an authored neighbor");
		final editedBytes = opened.canonicalDraft();
		final observedPresentationEnvironment = switch opened.query(InspectPresentation) {
			case PresentationObserved(_, value):
				switch value.environment {
					case null: throw "presentation query lost the edited environment";
					case environment: environment;
				}
			case _: throw "presentation query lost the edited environment";
		};
		observedPresentationEnvironment.edges.resize(0);
		final freshPresentationEnvironment = switch opened.query(InspectPresentation) {
			case PresentationObserved(_, value):
				switch value.environment {
					case null: throw "second presentation query lost the edited environment";
					case environment: environment;
				}
			case _: throw "second presentation query lost the edited environment";
		};
		require(hasEnvironmentEdge(freshPresentationEnvironment.edges, North)
			&& hasEnvironmentEdge(freshPresentationEnvironment.edges, East)
			&& hasEnvironmentEdge(freshPresentationEnvironment.edges, West)
			&& opened.canonicalDraft().compare(editedBytes) == 0,
			"mutating presentation environment edges changed the editor draft or the next view");
		final reopened = switch EditorSession.openBytes(editedBytes, new Registry(), defaultEditorSettings()) {
			case EditorOpened(value): value;
			case EditorOpenRejected(error): throw 'editor rejected its environment save: $error';
		};
		require(reopened.canonicalDraft().compare(editedBytes) == 0, "environment save and reload changed canonical bytes");
		final playable = open(defaultEditorSettings());
		expectApplied(playable.apply(SetEnvironment(edited)), DocumentMetadata, "prepare environment Test Play");
		require(playable.draftDefersParserMetadata(), "environment edit reparsed canonical bytes before validation");
		edited.edges.push(South);
		final isolatedEnvironment = playable.draftSnapshot().environment;
		require(isolatedEnvironment != null
			&& !hasEnvironmentEdge(isolatedEnvironment.edges, South), "environment edit retained the caller-owned edge array");
		final playableBytes = playable.canonicalDraft();
		requireTestStarted(playable.enterTestPlay(), "environment test play");
		require(playable.leaveTestPlay()
			&& playable.canonicalDraft().compare(playableBytes) == 0, "environment Test Play changed the editor draft");

		expectApplied(opened.apply(SetEnvironment(null)), DocumentMetadata, "remove environment");
		require(opened.draftSnapshot().environment == null, "environment None choice did not restore fallback sky");
		switch opened.mutate({baseRevision: opened.revision(), mutation: Undo}) {
			case MutationApplied(_, _, _, _, _, _):
			case other:
				throw 'undo environment removal failed: $other';
		}
		require(opened.canonicalDraft().compare(editedBytes) == 0, "undo did not restore exact environment bytes");
		switch opened.mutate({baseRevision: opened.revision(), mutation: Redo}) {
			case MutationApplied(_, _, _, _, _, _):
			case other:
				throw 'redo environment removal failed: $other';
		}
		require(opened.draftSnapshot().environment == null, "redo did not remove the environment");
	}

	/** Submit one field-preserving environment value through normal history. */
	static function applyEnvironmentEdit(session:EditorSession, control:EditorEnvironmentControl, direction:EditorEnvironmentDirection):Void {
		final environment = editEnvironment(session.draftSnapshot().environment, control, direction);
		expectApplied(session.apply(SetEnvironment(environment)), DocumentMetadata, 'edit environment control $control');
	}

	/** True when one closed horizon edge is present. */
	static function hasEnvironmentEdge(edges:Array<ScenarioHorizonEdge>, expected:ScenarioHorizonEdge):Bool {
		for (edge in edges)
			if (edge == expected)
				return true;
		return false;
	}

	/** Prove every admitted placement role moves through one shared command. */
	static function checkObjectMovement():Void {
		final session = open(defaultEditorSettings());
		expectApplied(session.apply(ResizeWorld({width: 4, height: 3, depth: 4})), WorldShape, "prepare object movement world");
		expectApplied(session.apply(PutDialogue({
			id: DIALOGUE,
			lines: [{speaker: null, text: Message(DIALOGUE_MESSAGE)}]
		})), Dialogue, "prepare moving NPC dialogue");
		final objects:Array<ScenarioObject> = [
			{id: id("move.checkpoint"), tags: [], placement: Checkpoint(transform(500, 500, 500))},
			{id: id("move.item"), tags: [], placement: Item(content("caxecraft:item"), 2, transform(500, 500, 500))},
			{id: id("move.entity"), tags: [], placement: Entity(content("caxecraft:entity"), transform(500, 500, 500))},
			{id: id("move.npc"), tags: [], placement: Npc(NPC, DIALOGUE, transform(500, 500, 500))},
			{id: id("move.prefab"), tags: [], placement: Prefab(PREFAB, transform(500, 500, 500))},
			{id: id("move.trigger"), tags: [], placement: TriggerZone({origin: {x: 0, y: 0, z: 0}, size: {width: 2, height: 2, depth: 2}})},
			{
				id: id("move.stateful"),
				tags: [],
				placement: StatefulObject(content("caxecraft:mechanism"), content("caxecraft:idle"), transform(500, 500, 500))
			}
		];
		for (object in objects)
			expectApplied(session.apply(PutObject(object)), Placement, 'prepare ${object.id.text()}');
		final ids:Array<ScenarioId> = [PLAYER];
		for (object in objects)
			ids.push(object.id);
		for (objectId in ids) {
			roundTrip(session, MoveObjectBy(objectId, {x: 1, y: 0, z: 0}), Placement);
			final moved = projectObjects(session.draftSnapshot().objects);
			var found = false;
			for (gizmo in moved)
				if (gizmo.id.text() == objectId.text()) {
					found = true;
					require(gizmo.x >= 1.0, 'object move did not update ${objectId.text()}');
				}
			require(found, 'object move lost ${objectId.text()}');
		}
		requireMovedObjectPayloads(session.draftSnapshot());

		final beforeRejected = session.canonicalDraft();
		final beforeRevision = session.revision();
		final beforeUndo = session.undoDepth();
		expectRejected(session.apply(MoveObjectBy(PLAYER, {x: -2, y: 0, z: 0})), error -> switch error {
			case ObjectMoveOutsideWorld(id, delta): id.text() == PLAYER.text() && delta.x == -2;
			case _: false;
		}, "out-of-world object move");
		expectRejected(session.apply(MoveObjectBy(id("move.missing"), {x: 1, y: 0, z: 0})), error -> switch error {
			case MissingObject(id): id.text() == "move.missing";
			case _: false;
		}, "missing object move");
		require(session.canonicalDraft().compare(beforeRejected) == 0
			&& session.revision() == beforeRevision
			&& session.undoDepth() == beforeUndo,
			"rejected object movement changed bytes, revision, or history");
	}

	/** Check that movement changed only placement coordinates. */
	static function requireMovedObjectPayloads(scenario:Scenario):Void {
		var payloadChecks = 0;
		for (object in scenario.objects)
			switch object.id.text() {
				case "move.item":
					switch object.placement {
						case Item(itemType, 2, _): require(itemType.text() == "caxecraft:item", "object move changed item type");
						case _: throw "object move changed item placement role or quantity";
					}
					payloadChecks++;
				case "move.npc":
					switch object.placement {
						case Npc(npcType, dialogue, _):
							require(npcType.text() == NPC.text() && dialogue.text() == DIALOGUE.text(), "object move changed NPC links");
						case _: throw "object move changed NPC placement role";
					}
					payloadChecks++;
				case "move.trigger":
					switch object.placement {
						case TriggerZone(bounds): require(bounds.size.width == 2 && bounds.size.height == 2 && bounds.size.depth == 2,
								"object move changed trigger size");
						case _: throw "object move changed trigger placement role";
					}
					payloadChecks++;
				case "move.stateful":
					switch object.placement {
						case StatefulObject(objectType, initialState, _):
							require(objectType.text() == "caxecraft:mechanism" && initialState.text() == "caxecraft:idle",
								"object move changed stateful-object payload");
						case _: throw "object move changed stateful-object placement role";
					}
					payloadChecks++;
				case _:
			}
		require(payloadChecks == 4, "object movement payload proof did not inspect every representative record");
	}

	/** Prove every directional placement rotates while bounds-only volumes fail closed. */
	static function checkObjectRotation():Void {
		final session = open(defaultEditorSettings());
		expectApplied(session.apply(PutDialogue({
			id: DIALOGUE,
			lines: [{speaker: null, text: Message(DIALOGUE_MESSAGE)}]
		})), Dialogue, "prepare rotating NPC dialogue");
		final objects:Array<ScenarioObject> = [
			{id: id("rotate.checkpoint"), tags: [], placement: Checkpoint(transformYaw(500, 500, 500, 350))},
			{id: id("rotate.item"), tags: [], placement: Item(content("caxecraft:item"), 2, transformYaw(500, 500, 500, 350))},
			{id: id("rotate.entity"), tags: [], placement: Entity(content("caxecraft:entity"), transformYaw(500, 500, 500, 350))},
			{id: id("rotate.npc"), tags: [], placement: Npc(NPC, DIALOGUE, transformYaw(500, 500, 500, 350))},
			{id: id("rotate.prefab"), tags: [], placement: Prefab(PREFAB, transformYaw(500, 500, 500, 350))},
			{
				id: id("rotate.stateful"),
				tags: [],
				placement: StatefulObject(content("caxecraft:mechanism"), content("caxecraft:idle"), transformYaw(500, 500, 500, 350))
			}
		];
		for (object in objects)
			expectApplied(session.apply(PutObject(object)), Placement, 'prepare ${object.id.text()}');
		final ids:Array<ScenarioId> = [PLAYER];
		for (object in objects)
			ids.push(object.id);
		for (objectId in ids) {
			roundTrip(session, RotateObjectBy(objectId, 370), Placement);
			expectApplied(session.apply(RotateObjectBy(objectId, -10)), Placement, 'normalize negative yaw for ${objectId.text()}');
		}
		var rotated = 0;
		for (object in session.draftSnapshot().objects)
			for (objectId in ids)
				if (object.id.text() == objectId.text()) {
					switch objectFacing(object) {
						case ObjectYaw(yaw):
							require(yaw == (objectId.text() == PLAYER.text() ? 0 : 350), 'object rotation lost normalized yaw for ${objectId.text()}');
						case NoObjectFacing:
							throw 'object rotation lost facing for ${objectId.text()}';
					}
					rotated++;
				}
		require(rotated == ids.length, "object rotation lost a transform-backed placement");
		requireRotatedObjectPayloads(session.draftSnapshot());

		final triggerId = id("rotate.trigger");
		expectApplied(session.apply(PutObject({
			id: triggerId,
			tags: [new ScenarioTag("volume")],
			placement: TriggerZone({origin: {x: 0, y: 0, z: 0}, size: {width: 2, height: 1, depth: 2}})
		})), Placement, "prepare non-rotatable trigger");
		final beforeRejected = session.canonicalDraft();
		final beforeRevision = session.revision();
		final beforeUndo = session.undoDepth();
		expectRejected(session.apply(RotateObjectBy(triggerId, 90)), error -> switch error {
			case ObjectCannotRotate(id): id.text() == triggerId.text();
			case _: false;
		}, "bounds-only trigger rotation");
		expectRejected(session.apply(RotateObjectBy(id("rotate.missing"), 90)), error -> switch error {
			case MissingObject(id): id.text() == "rotate.missing";
			case _: false;
		}, "missing object rotation");
		require(session.canonicalDraft().compare(beforeRejected) == 0
			&& session.revision() == beforeRevision
			&& session.undoDepth() == beforeUndo,
			"rejected object rotation changed bytes, revision, or history");
	}

	/** Prove trigger resizing preserves identity and rejects every unsafe shape. */
	static function checkTriggerResize():Void {
		final session = open(defaultEditorSettings());
		expectApplied(session.apply(ResizeWorld({width: 4, height: 3, depth: 4})), WorldShape, "prepare trigger resize world");
		final triggerId = id("resize.trigger");
		expectApplied(session.apply(PutObject({
			id: triggerId,
			tags: [new ScenarioTag("volume")],
			placement: TriggerZone({origin: {x: 1, y: 1, z: 1}, size: {width: 1, height: 1, depth: 1}})
		})), Placement, "prepare resizable trigger");
		switch session.select({baseRevision: session.revision(), selection: NodeSelection(ObjectNode(triggerId))}) {
			case SelectionApplied(_, _) | SelectionUnchanged(_, _):
			case other:
				throw 'could not select trigger before resize: $other';
		}

		final beforeResize = session.canonicalDraft();
		final beforeSelection = selectionKey(session);
		switch session.mutate({baseRevision: session.revision(), mutation: Apply(ResizeTriggerTo(triggerId, {width: 2, height: 2, depth: 2}))}) {
			case MutationApplied(families, changes, _, _, _, _):
				require(families.length == 1 && families[0] == Placement, "trigger resize reported the wrong command family");
				require(changes.length == 1 && isObjectChange(changes[0], triggerId), "trigger resize lost its changed-object identity");
			case other:
				throw 'trigger resize did not commit exactly once: $other';
		}
		final afterResize = session.canonicalDraft();
		require(beforeResize.compare(afterResize) != 0, "trigger resize changed no authored bytes");
		switch session.mutate({baseRevision: session.revision(), mutation: Undo}) {
			case MutationApplied(_, changes, _, _, _, _):
				require(changes.length == 1 && isObjectChange(changes[0], triggerId), "trigger resize undo lost its changed-object identity");
			case other:
				throw 'trigger resize undo failed: $other';
		}
		require(session.canonicalDraft().compare(beforeResize) == 0 && selectionKey(session) == beforeSelection,
			"trigger resize undo did not restore the exact prior state");
		switch session.mutate({baseRevision: session.revision(), mutation: Redo}) {
			case MutationApplied(_, changes, _, _, _, _):
				require(changes.length == 1 && isObjectChange(changes[0], triggerId), "trigger resize redo lost its changed-object identity");
			case other:
				throw 'trigger resize redo failed: $other';
		}
		require(session.canonicalDraft().compare(afterResize) == 0 && selectionKey(session) == beforeSelection,
			"trigger resize redo did not restore the exact command state");
		require(expectValid(session, "resized trigger").compare(afterResize) == 0, "trigger resize changed canonical save bytes during validation");
		requireTestStarted(session.enterTestPlay(), "resized trigger Test Play");
		require(session.leaveTestPlay(), "resized trigger Test Play did not return to editing");
		require(session.canonicalDraft().compare(afterResize) == 0, "resized trigger Test Play changed the editor draft");
		var found = false;
		for (object in session.draftSnapshot().objects)
			if (object.id.text() == triggerId.text()) {
				found = true;
				require(object.tags.length == 1 && object.tags[0].text() == "volume", "trigger resize changed tags");
				switch object.placement {
					case TriggerZone(bounds):
						require(bounds.origin.x == 1 && bounds.origin.y == 1 && bounds.origin.z == 1, "trigger resize changed origin");
						require(bounds.size.width == 2 && bounds.size.height == 2 && bounds.size.depth == 2, "trigger resize lost target size");
					case _:
						throw "trigger resize changed placement role";
				}
			}
		require(found, "trigger resize lost stable object identity");

		final beforeRejected = session.canonicalDraft();
		final beforeRevision = session.revision();
		final beforeUndo = session.undoDepth();
		expectRejected(session.apply(ResizeTriggerTo(PLAYER, {width: 1, height: 1, depth: 1})), error -> switch error {
			case ObjectCannotResize(id): id.text() == PLAYER.text();
			case _: false;
		}, "transform-backed trigger resize");
		expectRejected(session.apply(ResizeTriggerTo(id("resize.missing"), {width: 1, height: 1, depth: 1})), error -> switch error {
			case MissingObject(id): id.text() == "resize.missing";
			case _: false;
		}, "missing trigger resize");
		final invalidSize:VoxelSize = {width: 0, height: 1, depth: 1};
		expectRejected(session.apply(ResizeTriggerTo(triggerId, invalidSize)), error -> switch error {
			case InvalidTriggerSize(id, size): id.text() == triggerId.text() && size.width == 0;
			case _: false;
		}, "non-positive trigger resize");
		final outsideSize:VoxelSize = {width: 4, height: 2, depth: 2};
		expectRejected(session.apply(ResizeTriggerTo(triggerId, outsideSize)), error -> switch error {
			case ObjectResizeOutsideWorld(id, size): id.text() == triggerId.text() && size.width == 4;
			case _: false;
		}, "out-of-world trigger resize");
		require(session.canonicalDraft().compare(beforeRejected) == 0
			&& session.revision() == beforeRevision
			&& session.undoDepth() == beforeUndo,
			"rejected trigger resize changed bytes, revision, or history");
		switch session.selectionSnapshot() {
			case NodeSelection(ObjectNode(id)):
				require(id.text() == triggerId.text(), "trigger resize changed shared selection");
			case _:
				throw "trigger resize cleared shared selection";
		}
	}

	/** Return the same closed facing model used by the visible editor marker. */
	static function objectFacing(object:ScenarioObject):EditorObjectFacing {
		return switch object.placement {
			case PlayerSpawn(transform) | Checkpoint(transform) | Item(_, _, transform) | Entity(_, transform) | Npc(_, _, transform) | Prefab(_, transform) |
				StatefulObject(_, _, transform): ObjectYaw(transform.yawDegrees);
			case TriggerZone(_): NoObjectFacing;
		};
	}

	/** Check that rotation changed neither role data nor authored position. */
	static function requireRotatedObjectPayloads(scenario:Scenario):Void {
		var payloadChecks = 0;
		for (object in scenario.objects)
			switch object.id.text() {
				case "rotate.item":
					switch object.placement {
						case Item(itemType, 2, transform):
							require(itemType.text() == "caxecraft:item" && unchangedRotatedPosition(transform), "rotation changed item payload or position");
						case _: throw "rotation changed item role or quantity";
					}
					payloadChecks++;
				case "rotate.npc":
					switch object.placement {
						case Npc(npcType, dialogue, transform):
							require(npcType.text() == NPC.text() && dialogue.text() == DIALOGUE.text() && unchangedRotatedPosition(transform),
								"rotation changed NPC links or position");
						case _: throw "rotation changed NPC role";
					}
					payloadChecks++;
				case "rotate.stateful":
					switch object.placement {
						case StatefulObject(objectType, initialState, transform):
							require(objectType.text() == "caxecraft:mechanism"
								&& initialState.text() == "caxecraft:idle"
								&& unchangedRotatedPosition(transform),
								"rotation changed stateful-object payload or position");
						case _: throw "rotation changed stateful-object role";
					}
					payloadChecks++;
				case _:
			}
		require(payloadChecks == 3, "rotation payload checks did not inspect every linked role");
	}

	/** True when rotation preserved all three authored position coordinates. */
	static inline function unchangedRotatedPosition(transform:caxecraft.scenario.ScenarioGeometry.ScenarioTransform):Bool
		return transform.xMilli == 500 && transform.yMilli == 500 && transform.zMilli == 500;

	/**
	 * Prove that validated map bytes and every CAXEMAP object role remain visible.
	 *
	 * The expected values are authored independently from the projection code.
	 * They protect the generic editor seam without naming a shipped campaign.
	 */
	static function checkActiveLevelProjection():Int {
		final source = ScenarioWriter.write(baseScenario());
		final opened = switch EditorSession.openBytes(source, new Registry(), defaultEditorSettings()) {
			case EditorOpened(value): value;
			case EditorOpenRejected(error): throw 'editor did not open validated CAXEMAP bytes: $error';
		};
		require(opened.draftSnapshot().id.text() == "editor.qa", "byte-open changed the authored map identity");
		source.set(0, 0);
		require(opened.canonicalDraft().get(0) == "C".code, "byte-open retained a mutable caller-owned source alias");

		final objects = projectObjects([
			{id: id("gizmo.spawn"), tags: [], placement: PlayerSpawn(transform(500, 0, 500))},
			{id: id("gizmo.checkpoint"), tags: [], placement: Checkpoint(transform(1500, 0, 500))},
			{id: id("gizmo.item"), tags: [], placement: Item(content("caxecraft:item"), 2, transform(2500, 0, 500))},
			{id: id("gizmo.entity"), tags: [], placement: Entity(content("caxecraft:entity"), transform(3500, 0, 500))},
			{id: id("gizmo.npc"), tags: [], placement: Npc(NPC, DIALOGUE, transform(500, 0, 1500))},
			{id: id("gizmo.prefab"), tags: [], placement: Prefab(PREFAB, transform(1500, 0, 1500))},
			{
				id: id("gizmo.trigger"),
				tags: [],
				placement: TriggerZone({origin: {x: 2, y: 1, z: 1}, size: {width: 3, height: 2, depth: 4}})
			},
			{
				id: id("gizmo.stateful"),
				tags: [],
				placement: StatefulObject(content("caxecraft:door"), content("caxecraft:closed"), transform(5500, 0, 500))
			}
		]);
		final kinds = [
			EditorObjectGizmoKind.PlayerSpawnGizmo,
			EditorObjectGizmoKind.CheckpointGizmo,
			EditorObjectGizmoKind.ItemGizmo,
			EditorObjectGizmoKind.EntityGizmo,
			EditorObjectGizmoKind.NpcGizmo,
			EditorObjectGizmoKind.PrefabGizmo,
			EditorObjectGizmoKind.TriggerZoneGizmo,
			EditorObjectGizmoKind.StatefulObjectGizmo
		];
		require(objects.length == kinds.length, "object projection omitted an admitted placement role");
		for (index in 0...kinds.length) {
			require(objects[index].kind == kinds[index], 'object projection changed role $index');
			require(objects[index].id.text() == [
				"gizmo.spawn",
				"gizmo.checkpoint",
				"gizmo.item",
				"gizmo.entity",
				"gizmo.npc",
				"gizmo.prefab",
				"gizmo.trigger",
				"gizmo.stateful"
			][index], 'object projection changed identity $index');
		}
		require(close(objects[0].x, 0.5) && close(objects[0].y, 0.5) && close(objects[0].z, 0.5) && objects[0].origin.x == 0 && objects[0].origin.y == 0
			&& objects[0].origin.z == 0,
			"point-object projection changed authored thousandth-block coordinates");
		require(close(objects[6].x, 3.5) && close(objects[6].y, 2.0) && close(objects[6].z, 3.0) && close(objects[6].width, 3.0)
			&& close(objects[6].height,
				2.0) && close(objects[6].depth, 4.0) && objects[6].origin.x == 2 && objects[6].origin.y == 1 && objects[6].origin.z == 1,
			"trigger projection changed its exact half-open authored bounds");
		return 13;
	}

	/**
		Play the content-defined key, the door, and full-hotbar gifts through real Test Play.

		This lane runs under Eval only. haxe.c does not yet compile a function that
		returns `Null<Bytes>`, which `KeyDoorProbe` uses while it extends the pack.
	**/
	static function checkContentDefinedKeyDoor():Void {
		final store = switch ContentPackageStore.open(".", "caxecraft-key-door", ContentPackageStore.MAXIMUM_PACKAGE_BYTES) {
			case PackageStoreOpened(value): value;
			case PackageStoreRejected(_): throw "key and door fixture package is unavailable";
		};
		final failure = checkKeyDoor(store);
		if (failure != 0)
			throw "content-defined key and door failed at step " + failure;
		final stoppedFailure = checkStoppedTestPlay(store);
		if (stoppedFailure != 0)
			throw "Test Play with a faulty rule failed at step " + stoppedFailure;
		new GiftOverflowProbe(store).run();
	}

	static function checkActionPalette():Void {
		final descriptors = availableScenarioActions();
		final expected = [
			"dialogue",
			"journal",
			"set-flag",
			"set-counter",
			"add-counter",
			"set-state",
			"give-item",
			"take-item",
			"spawn",
			"despawn",
			"set-object-state",
			"checkpoint",
			"objective",
			"effect",
			"campaign-exit",
			"signal",
			"schedule",
			"call",
			"choose"
		];
		require(descriptors.length == expected.length, "editor action palette lost constructor coverage");
		for (index in 0...expected.length) {
			final descriptor = descriptors[index];
			require(descriptor.id.text() == expected[index], "editor action palette order drifted");
			require(descriptor.editorLabel.text() == 'editor.action.${expected[index]}.label', "editor action label key drifted");
			require(descriptor.editorHelp.text() == 'editor.action.${expected[index]}.help', "editor action help key drifted");
			require(flowActionArgumentRoles(descriptor.schema).length > 0, "editor action lost its typed form fields");
		}
		final predicates = allFlowPredicateDescriptors();
		require(predicates.length == 14
			&& validateFlowPredicateDescriptors(predicates).length == 0, "editor condition palette is incomplete or invalid");
		final registry = caxeFlowRegistry();
		require(registry.events.length == 13 && registry.predicates.length == 14 && registry.actions.length == 19,
			"shared WHEN / IF / DO registry exposed a partial authoring language");
	}

	/**
	 * Prove every editor control is reachable in both semantic directions.
	 *
	 * This test deliberately knows nothing about keyboard keys, controllers, or
	 * screen coordinates. Device adapters may change independently, while this
	 * closed order remains the shared accessibility contract.
	 */
	static function checkFocusNavigation():Int {
		var checks = 1;
		require(initialFocus() == EditorFocusTarget.Back, "editor focus did not start on the visible Worlds action");
		for (order in [mainFocusOrder(), moreFocusOrder(), leaveFocusOrder()]) {
			var focus = order[0];
			for (index in 0...order.length) {
				require(focus == order[index], "forward editor focus skipped a control");
				focus = moveFocus(focus, EditorFocusMove.Forward, true);
				checks++;
			}
			require(focus == order[0], "forward editor focus did not wrap inside its panel");
			for (index in 0...order.length) {
				focus = moveFocus(focus, EditorFocusMove.Backward, true);
				require(focus == order[order.length - 1 - index], "backward editor focus skipped a control");
				checks++;
			}
		}
		require(moveFocus(EditorFocusTarget.More, EditorFocusMove.Forward) == EditorFocusTarget.Back
			&& moveFocus(EditorFocusTarget.Back, EditorFocusMove.Backward) == EditorFocusTarget.More,
			"editor focus reached the hidden row of blocks");
		checks++;
		final leaveOrder = [
			EditorFocusTarget.KeepEditing,
			EditorFocusTarget.SaveAndLeave,
			EditorFocusTarget.LeaveWithoutSaving
		];
		for (index in 0...3) {
			require(moveFocus(leaveOrder[index], EditorFocusMove.Forward) == leaveOrder[(index + 1) % 3], "forward leave-prompt order drifted");
			require(moveFocus(leaveOrder[(index + 1) % 3], EditorFocusMove.Backward) == leaveOrder[index], "backward leave-prompt order drifted");
			checks += 2;
		}
		return checks;
	}

	/**
	 * Prove device-neutral dead-zone, repeat, edge, and disconnect behavior.
	 *
	 * These deterministic snapshots exercise the same `NavigationRepeater`
	 * instance used by the native Raylib editor. Eval owns the interaction rule;
	 * the graphical pilot separately proves that a resulting command reaches the
	 * rendered focus ring and production editor action.
	 */
	static function checkNavigationInput():Int {
		final repeater = new NavigationRepeater();
		var checks = 0;
		require(repeater.advance(navigation(false), 0.0) == NavigationCommand.None, "disconnected navigation produced an action");
		checks++;
		require(repeater.advance(navigation(true, 0.34, -0.34), 0.0) == NavigationCommand.None, "stick noise inside the dead zone moved focus");
		checks++;
		require(repeater.advance(navigation(true, 0.0, 0.8), 0.0) == NavigationCommand.Down, "new analog direction did not move immediately");
		checks++;
		require(repeater.advance(navigation(true, 0.0, 0.8), 0.34) == NavigationCommand.None, "held direction repeated before its initial delay");
		checks++;
		require(repeater.advance(navigation(true, 0.0, 0.8), 0.01) == NavigationCommand.Down, "held direction did not repeat at its initial delay");
		checks++;
		require(repeater.advance(navigation(true, 0.0, 0.8), 0.09) == NavigationCommand.None, "held direction repeated before its steady interval");
		checks++;
		require(repeater.advance(navigation(true, 0.0, 0.8), 0.01) == NavigationCommand.Down, "held direction did not repeat at its steady interval");
		checks++;
		require(repeater.advance(navigation(true), 0.0) == NavigationCommand.None, "released direction produced an action");
		checks++;
		require(repeater.advance(navigation(true, -0.8), 0.0) == NavigationCommand.Left, "new direction after release did not move immediately");
		checks++;
		require(repeater.advance(navigation(true, 0.0, 0.0, true, false, true, false), 0.0) == NavigationCommand.None,
			"opposite vertical directions did not cancel");
		checks++;
		require(repeater.advance(navigation(true, 0.8, 0.8), 0.0) == NavigationCommand.Down, "diagonal input did not use deterministic vertical priority");
		checks++;
		require(repeater.advance(navigation(true, 0.0, 0.8, false, false, false, false, true), 0.0) == NavigationCommand.Confirm,
			"confirm edge did not take priority over held movement");
		checks++;
		require(repeater.advance(navigation(true, 0.0, 0.8, false, false, false, false, false, true), 0.0) == NavigationCommand.Cancel,
			"cancel edge did not take priority over held movement");
		checks++;
		require(repeater.advance(navigation(false), 0.0) == NavigationCommand.None, "disconnect did not suppress input");
		checks++;
		require(repeater.advance(navigation(true, 0.0, 0.8), 0.0) == NavigationCommand.Down, "reconnect inherited stale repeat state");
		checks++;
		require(repeater.advance(navigation(true, 0.0, 0.8), 2.0) == NavigationCommand.Down, "stalled frame lost its bounded repeat");
		checks++;
		require(repeater.advance(navigation(true, 0.0, 0.8), 0.0) == NavigationCommand.None, "stalled frame queued a burst of repeat actions");
		checks++;
		repeater.release();
		require(repeater.advance(navigation(true, 0.0, 0.8), 0.0) == NavigationCommand.Down, "screen release did not clear the repeat clock");
		checks++;
		return checks;
	}

	/**
	 * Prove that no control of the editor screen covers another one or is too small.
	 *
	 * Why: at 800x450 the old top row lay on top of itself, and nothing noticed.
	 * The sizes are the two reference windows and three planned touch screens. A
	 * touch screen names its pixels for each millimetre, and a finger needs nine
	 * millimetres. The same rectangles serve the drawing code and the pointer.
	 */
	static function checkEditorScreen():Int {
		var checks = 0;
		final windows = [
			{width: 800, height: 450, millimetre: 0.0},
			{width: 1280, height: 720, millimetre: 0.0},
			{width: 1040, height: 480, millimetre: 6.7},
			{width: 1560, height: 720, millimetre: 10.0},
			{width: 1400, height: 876, millimetre: 5.3}
		];
		for (window in windows) {
			final place = '${window.width}x${window.height}';
			final screen:HudRectangle = {
				x: 0,
				y: 0,
				width: window.width,
				height: window.height
			};
			final smallest = window.millimetre == 0.0 ? 36 : Math.ceil(window.millimetre * 9);
			final layout = editorLayout(window.width, window.height, window.millimetre);
			// The last field and Done used to fall below the window at 800 by 450.
			final environment = editorEnvironmentPanel(window.width, window.height);
			final rows = [for (index in 0...18) editorEnvironmentRow(environment, index)];
			checks += expectApart([environment], screen, '$place environment panel');
			checks += expectApart(rows, environment, '$place environment rows');
			for (toggle in [true, false]) {
				final steps = editorEnvironmentSteps(rows[0], toggle);
				checks += expectApart([steps.less, steps.more], rows[0], '$place environment buttons');
				require(steps.less.width >= 32 && steps.more.width >= 32, '$place: a step button is too narrow');
			}
			for (row in rows)
				require(row.y >= environment.y + 48 && row.height >= 32, '$place: a field overlaps the title or is too small');
			final main:Array<HudRectangle> = [layout.ivvy];
			for (target in mainFocusOrder()) {
				final control = editorMainArea(layout, target);
				require(control != null
					&& editorMoreArea(target, window.width, window.height) == null, '$place: a control has no place or two places');
				if (control != null) {
					main.push(control);
					require(control.width >= smallest && control.height >= smallest, '$place: control $target is too small');
					require(!worldOwnsPoint(layout, middleX(control), middleY(control), cover(true, false)),
						'$place: a tap on control $target reached the world');
				}
			}
			// Mouse and keys read the same list, so a drawn button outside it would be dead.
			for (button in [
				layout.back,
				layout.save,
				layout.name,
				layout.play,
				layout.undo,
				layout.redo,
				layout.hand,
				layout.blocks,
				layout.dig,
				layout.things,
				layout.more,
				layout.strip
			])
				require(Lambda.exists(main, area -> area.x == button.x && area.y == button.y), '$place: a drawn button has no action');
			final help = caxecraft.app.EditorLayout.editorHelpButton(layout);
			require(!worldOwnsPoint(layout, middleX(help), middleY(help), cover(false, false)), "help clicks reached the world");
			main.push(help);
			checks += expectApart(main, screen, '$place main screen');
			final guide = caxecraft.app.EditorGuide.guidePanel(window.width, window.height);
			final topics = caxecraft.app.EditorGuide.guideSections();
			final buttons = [
				for (index in 0...topics.length)
					caxecraft.app.EditorGuide.guideButton(guide, index)
			];
			for (index in 0...topics.length)
				require(caxecraft.app.EditorGuide.guideIndex(topics[index].heading) == index, "help opened on a different topic");
			checks += expectApart(buttons, guide, '$place help topics');
			// The plate belongs to the Hand, so the row of blocks is never there together with it.
			final withoutStrip = main.filter(area -> area.x != layout.strip.x || area.y != layout.strip.y);
			checks += expectApart(withoutStrip.concat([layout.details]), screen, '$place main screen with the plate');
			if (window.millimetre == 0.0)
				checks += checkPlate(layout, place);
			checks += checkWorldCover(layout, place);
			for (count in [1, 9, 24]) {
				final strip = editorBlockStrip(layout, count, count - 1);
				final squares = strip.slots.copy();
				if (strip.previous != null)
					squares.push(strip.previous);
				if (strip.next != null)
					squares.push(strip.next);
				require(strip.first <= count - 1
					&& strip.first + strip.slots.length == count, '$place: the row of $count blocks hides the chosen block');
				checks += expectApart(squares, layout.strip, '$place row of $count blocks');
				require(strip.label.x + strip.label.width <= squares[0].x
					&& strip.label.width > 0, '$place: the name of the block lies on a block');
			}
			final panel = editorMorePanel(window.width, window.height, window.millimetre);
			final entries:Array<HudRectangle> = [];
			for (target in moreFocusOrder()) {
				final control = editorMoreArea(target, window.width, window.height, window.millimetre);
				require(control != null && editorMainArea(layout, target) == null, '$place: a More control has no place or two places');
				if (control != null) {
					entries.push(control);
					require(control.height >= smallest, '$place: More control $target is too small');
				}
			}
			checks += expectApart(entries, panel, '$place More panel') + expectApart([panel], screen, '$place More panel');
			for (answers in [2, 3]) {
				final leave = editorLeaveLayout(window.width, window.height, answers, window.millimetre);
				final buttons = answers == 3 ? [leave.ivvy, leave.keep, leave.saveAndLeave, leave.leave] : [leave.ivvy, leave.keep, leave.leave];
				checks += expectApart(buttons, leave.panel, '$place question') + expectApart([leave.panel], screen, '$place question');
			}
			final sentence = layout.sentence;
			require(sentence.x > layout.ivvy.x + layout.ivvy.width
				&& sentence.x + sentence.width < layout.details.x
				&& sentence.y > layout.play.y + layout.play.height
				&& sentence.y + sentence.height < layout.strip.y,
				'$place: the sentence of Ivvy lies on a control');
			require(layout.details.y + layout.details.height <= layout.bench.y
				&& layout.details.height >= 150, '$place: the details have no room');
			require(worldOwnsPoint(layout, Std.int(window.width / 2), layout.strip.y + 5, cover(false, false))
				&& !worldOwnsPoint(layout, middleX(layout.details), middleY(layout.details), cover(false, true))
				&& !worldOwnsPoint(layout, 2, layout.bench.y + 2, cover(false, false)),
				'$place: the world and the panels disagree about a tap');
			checks += 3;
		}
		for (pair in editorTextPairs()) {
			final contrast = editorContrast(pair.text, pair.surface);
			require(contrast >= 4.5, 'text ${StringTools.hex(pair.text.rgb(), 6)} on ${StringTools.hex(pair.surface.rgb(), 6)} has contrast $contrast');
			checks++;
		}
		return checks + checkRing() + checkOpenPanel() + checkEditorPointer() + checkSlowPress() + checkPanelRest() + checkMovedButtons() + checkPlatePage()
			+ checkPlateWheel() + checkNativeWidgets() + checkTapLimit() + checkEditorHelp() + checkHelpDevice();
	}

	/** Describe a world without any panel. */
	static function cover(stripShown:Bool, detailsShown:Bool, panel:EditorOpenPanel = EditorOpenPanel.NoPanel, ?bubble:HudRectangle):EditorWorldCover
		return {
			panel: panel,
			stripShown: stripShown,
			detailsShown: detailsShown,
			bubble: bubble
		};

	/** Prove that the list, both sides of a card, and all rules have room on the plate. */
	static function checkPlate(layout:EditorLayout, place:String):Int {
		final card = editorCardPlaces(layout);
		var checks = 0;
		for (speaks in [false, true]) {
			final tabs = editorCardTabs(layout, speaks);
			final used = [card.name, card.close, card.body];
			for (entry in tabs) {
				used.push(entry.place);
				require(entry.place.width >= 36 && entry.place.height >= 36, '$place: a tab of the card is too small');
				require(speaks || entry.tab != SayTab, '$place: a thing that cannot speak has a Say side');
			}
			require(tabs.length == (speaks ? 3 : 2), '$place: the card has the wrong tabs');
			checks += expectApart(used, layout.details, '$place card');
		}
		final shared = editorSayPlaces(layout, true);
		final note = shared.note;
		if (note == null)
			throw '$place: shared words have no note';
		final shorter = shared.preview;
		checks += expectApart([
			shared.field,
			shared.add,
			{
				x: shorter.x,
				y: shorter.y,
				width: shorter.width,
				height: shorter.height
			},
			{
				x: note.x,
				y: note.y,
				width: note.width,
				height: note.height
			}
		], card.body, '$place words with a note');
		require(hudTextLineLimit(shorter) >= 2, '$place: a note leaves no room for the sentence');
		for (field in [card.name, shared.field, layout.name])
			require(field.height >= layout.textSize + 8, '$place: a field has no room for its large letters');
		final say = editorSayPlaces(layout, false);
		final preview = say.preview;
		checks += expectApart([
			say.previous,
			say.next,
			say.field,
			say.add,
			say.remove,
			{
				x: preview.x,
				y: preview.y,
				width: preview.width,
				height: preview.height
			}
		], card.body, '$place sentence of a character');
		require(hudTextLineLimit(preview) >= 3, '$place: the sentence of a character has less than three lines');
		checks += expectApart([card.previous, card.next, card.rows], card.body, '$place parts of the rules');
		for (button in [card.close, say.add, say.remove, say.field])
			require(button.width >= 36 && button.height >= 36, '$place: a button of the card is too small');
		require(card.previous.width >= 36 && card.previous.height >= 32, '$place: the buttons of the parts are too small');
		for (turns in [false, true])
			for (resizes in [false, true]) {
				final rows = editorChangeRows(layout, turns, resizes);
				final used = [rows.place, rows.move];
				if (turns)
					used.push(rows.turn);
				if (resizes)
					used.push(rows.resize);
				used.push(rows.actions);
				used.push(rows.size);
				used.push(rows.after);
				for (index in 1...used.length)
					require(used[index] - used[index - 1] >= 24, '$place: rows of the Change side lie on each other');
				require(rows.after <= card.body.height, '$place: a row leaves the Change side');
			}
		return checks + 9 + checkListParts(layout, place) + checkRuleParts(layout, place);
	}

	/** Prove that every name of the list is in exactly one part, and that the wanted one shows. */
	static function checkListParts(layout:EditorLayout, place:String):Int {
		require(editorListPlaces(layout, 0, -1).names.length == 0
			&& editorListPlaces(layout, 0, -1).count == 1, '$place: an empty list has names');
		final fits = editorListPlaces(layout, 200, 0).names.length;
		require(fits == (layout.compact ? 8 : 14), '$place: the list shows $fits names');
		require(editorListPlaces(layout, fits, fits - 1).next == null, '$place: a list that fits has a button for more');
		for (things in [1, fits, fits + 1, 200]) {
			var seen = 0;
			while (seen < things) {
				final list = editorListPlaces(layout, things, seen);
				require(list.first == seen && list.names.length > 0, '$place: the list of $things loses or repeats the name $seen');
				for (row in 0...list.names.length)
					require(editorListPlaces(layout, things, seen + row).index == list.index, '$place: the name ${seen + row} is not in its part');
				final buttons = [list.close].concat(list.names);
				final previous = list.previous;
				final next = list.next;
				require((previous != null && next != null && list.part != null) == (list.count > 1), '$place: a longer list has no buttons');
				if (previous != null)
					buttons.push(previous);
				if (next != null)
					buttons.push(next);
				expectApart(buttons, layout.details, '$place list of $things');
				require(list.title.x + list.title.width <= (next == null ? list.close.x : next.x)
					&& (previous == null || list.title.x >= previous.x + previous.width),
					'$place: the title of the list lies on a button');
				seen += list.names.length;
			}
			require(seen == things, '$place: the list of $things has $seen names');
		}
		// A deleted last thing leaves the list at its end and does not send it back to the start.
		require(editorListPlaces(layout, fits * 2, fits * 2).names.length == fits, '$place: the list left its end after a delete');
		return 5;
	}

	/** Prove that zones, long rules, and the steps of the last test share the parts without losing a row. */
	static function checkRuleParts(layout:EditorLayout, place:String):Int {
		final zone = id("zone.parts");
		final room = editorRuleRoom(layout);
		final locale = new LocaleId("en");
		function rule(name:String, actions:Int):FlowRule
			return {
				id: id(name),
				priority: 1,
				repeat: Once,
				event: EnterZone(zone),
				predicate: All([Always, AnyOf([Always, Not(Always)])]),
				actions: [
					for (_ in 0...actions)
						ChooseSeeded(id("seed.parts"), [{weight: 1, actions: [SetObjective(OBJECTIVE, Active)]}])
				]
			};
		final overlaps = [{first: zone, second: id("zone.other")}];
		var counted = 0;
		for (actions in [0, 1, 2, 3, 7, 12]) {
			final rules = editorRuleSentences(withRules(baseScenario(), [rule("rule.first", 1), rule("rule.last", 2), rule("rule.middle", actions)]), locale);
			final rows = editorRuleRows(zone, true, rules, overlaps, null);
			// Running the level must never add pages or read-only events to editable rules.
			require(rows.length == 3 + 3 * 6 + actions + 3, '$place: the last run changed the list of rules');
			final parts = editorRowParts(rows, layout);
			var next = 0;
			for (index in 0...parts.length) {
				final part = parts[index];
				require(part.first == next && part.count > 0, '$place: a part of the rules loses or repeats a row');
				var height = 0;
				for (row in part.first...part.first + part.count) {
					height += editorRuleRowHeight(rows[row], layout.compact);
					require(editorPartOfRow(parts, row) == index, '$place: row $row of the rules is in another part');
				}
				require(height <= (parts.length == 1 ? room.all : room.part).height, '$place: a rule card leaves the plate');
				next += part.count;
				if (next < rows.length)
					require(!rows[next - 1].match(RuleHeadRow(_, _)), '$place: the head of a rule stands alone');
			}
			require(next == rows.length
				&& editorPartOfRow(parts, rows.length + 3) == parts.length - 1, '$place: the last rule card has no part');
			// A marked card of text shows what is inside it, and only that card.
			final opened = editorRuleRows(zone, true, rules, overlaps, MarkedCard(id("rule.last"), 2)).length - rows.length;
			require(opened == 3, '$place: a marked card of text shows $opened rows inside');
			counted++;
		}
		// A level with many characters has many speakers to choose from.
		final speakers:Array<EditorRuleRow> = [for (option in 0...41) ChoiceRow(option)];
		final pages = editorRowParts(speakers, layout);
		var offered = 0;
		for (page in pages) {
			require(page.first == offered
				&& page.count > 0
				&& page.count * editorRuleRowHeight(ChoiceRow(0), layout.compact) <= room.part.height,
				'$place: a page of choices loses a choice or leaves the plate');
			offered += page.count;
		}
		require(offered == speakers.length, '$place: the last choice has no page');
		final short = editorRuleRows(zone, true, [], [], null);
		require(short.length == 3
			&& short[0].match(NewRuleRow)
			&& short[2].match(NoRulesRow)
			&& editorRowParts(short, layout).length == 1,
			'$place: a zone without rules does not say so on one part');
		// The last test has its own heading and keeps the truncation notice.
		final log = caxecraft.app.EditorPlate.editorTraceRows(5, true);
		require(log.length == 7 && log[0].match(TraceHeadingRow) && log[5].match(TraceRow(4)) && log[6].match(TraceCutRow),
			'$place: the test log lost an event or its label');
		final free = editorRuleRows(id("thing.free"), false, editorRuleSentences(withRules(baseScenario(), [rule("rule.first", 1)]), locale), overlaps, null);
		require(free.length == 2 && free[0].match(NewRuleRow) && free[1].match(NoRulesRow), '$place: a thing without rules does not say so');
		return counted + 3;
	}

	/** Prove that a notch of a mouse is one step, and that a swipe on a trackpad is only a few. */
	static function checkPlateWheel():Int {
		var wheel = nextEditorPlateWheel(restingEditorPlateWheel(), -1.0, 0.016);
		require(wheel.step == 1, "one notch down does not show the next part");
		wheel = nextEditorPlateWheel(wheel, -1.0, 0.016);
		require(wheel.step == 0, "two quick notches turn two parts");
		wheel = nextEditorPlateWheel(nextEditorPlateWheel(wheel, 0.0, 0.2), 1.0, 0.016);
		require(wheel.step == -1, "a notch up after a moment does not show the part before");
		wheel = restingEditorPlateWheel();
		var steps = 0;
		for (_ in 0...30) {
			wheel = nextEditorPlateWheel(wheel, -0.4, 0.016);
			steps += wheel.step;
		}
		require(steps >= 2 && steps <= 4, 'one swipe turned $steps parts');
		wheel = nextEditorPlateWheel(nextEditorPlateWheel(restingEditorPlateWheel(), -0.9, 0.016), 0.2, 0.016);
		require(wheel.step == 0 && wheel.moved > 0.0, "another direction does not start again");
		return 5;
	}

	/** Prove which page the plate shows. A click in the world keeps the world large. */
	static function checkPlatePage():Int {
		final page = (build:Bool, hand:Bool, thing:Bool, open:Bool, list:Bool, refused:Bool) -> editorPlatePage({
			buildActive: build,
			handActive: hand,
			thingChosen: thing,
			placeChosen: !thing,
			cardOpen: open,
			listOpen: list,
			otherRules: false,
			textRefused: refused
		});
		require(page(true, true, true, false, false, false) == NoPage, "a click in the world opened the card without a wish of the creator");
		require(page(true, true, true, true, false, false) == CardPage, "an open card of a chosen thing does not show");
		require(page(true, true, true, false, true, false) == ListPage && page(true, true, false, true, true, false) == ListPage,
			"the open list does not show");
		require(page(true, true, false, true, false, false) == PlacePage, "chosen blocks have no page");
		require(page(false, true, true, false, false, false) == CardPage, "the plan does not open the card of a chosen thing");
		require(page(true, false, true, true, false, false) == NoPage && page(true, false, true, false, true, false) == NoPage,
			"another tool than the Hand keeps the plate");
		require(page(true, false, true, false, true, true) == CardPage, "a refused name hides its field");
		require(editorPlatePage({
			buildActive: false,
			handActive: true,
			thingChosen: false,
			placeChosen: false,
			cardOpen: true,
			listOpen: false,
			otherRules: false,
			textRefused: true
		}) == NoPage, "an empty card shows");
		final others = (hand:Bool, list:Bool, refused:Bool) -> editorPlatePage({
			buildActive: true,
			handActive: hand,
			thingChosen: true,
			placeChosen: false,
			cardOpen: false,
			listOpen: list,
			otherRules: true,
			textRefused: refused
		});
		require(others(true, true, false) == OtherRulesPage && others(true, true, true) == OtherRulesPage,
			"the other rules do not show, or a refused sentence hides them");
		require(others(false, true, false) == NoPage && others(true, false, false) == NoPage, "the other rules show without their list");
		return 10;
	}

	/** Prove that nothing visible above the world lets a click through to a block. */
	static function checkWorldCover(layout:EditorLayout, place:String):Int {
		final x = middleX(layout.world);
		final y = layout.strip.y - 20;
		require(worldOwnsPoint(layout, x, y, cover(false, false)), '$place: the free world takes no tap');
		for (panel in [
			EditorOpenPanel.LeaveQuestion,
			EditorOpenPanel.TextPanel,
			EditorOpenPanel.AssetPanel,
			EditorOpenPanel.EnvironmentPanel,
			EditorOpenPanel.FlowCardPanel,
			EditorOpenPanel.FlowDocumentPanel,
			EditorOpenPanel.FlowDefinitionPanel,
			EditorOpenPanel.MorePanel
		])
			require(!worldOwnsPoint(layout, x, y, cover(false, false, panel)), '$place: a click went through open panel $panel');
		require(!worldOwnsPoint(layout, middleX(layout.ivvy), middleY(layout.ivvy), cover(false, false)), '$place: a click on Ivvy reached a block');
		final bubble:HudRectangle = {
			x: layout.sentence.x - 10,
			y: layout.sentence.y - 7,
			width: 120,
			height: 40
		};
		final inBubble = bubble.x + 60;
		require(!worldOwnsPoint(layout, inBubble, bubble.y + 20, cover(false, false, EditorOpenPanel.NoPanel, bubble)),
			'$place: a click on the sentence reached a block');
		require(worldOwnsPoint(layout, bubble.x + 125, bubble.y + 20, cover(false, false, EditorOpenPanel.NoPanel, bubble)),
			'$place: the free place beside the sentence takes no tap');
		return 11;
	}

	/** Prove that the ring never marks a control that Enter does not press. */
	static function checkRing():Int {
		final trigger = EditorFocusTarget.TriggerZoneTool;
		require(ringControl(trigger, true, false) == trigger, "the ring left the open More panel");
		require(ringControl(trigger, false, true) == null, "the ring marks More although Enter places a trigger");
		require(visibleControl(trigger, false) == EditorFocusTarget.More, "the next move does not start at More");
		require(ringControl(EditorFocusTarget.Environment, false, false) == EditorFocusTarget.More, "More lost its ring after a choice");
		require(ringControl(EditorFocusTarget.GroundTool, false, true) == EditorFocusTarget.GroundTool, "the chosen tool lost its ring");
		return 5;
	}

	/** Prove that the question always comes to the front, whatever else is open. */
	static function checkOpenPanel():Int {
		for (open in 0...128) {
			final facts = (question:Bool) -> ({
				question: question,
				text: open & 1 != 0,
				assets: open & 2 != 0,
				environment: open & 4 != 0,
				flowCards: open & 8 != 0,
				flowDocuments: open & 16 != 0,
				flowDefinitions: open & 32 != 0,
				more: open & 64 != 0
			} : EditorPanelFacts);
			require(editorOpenPanel(facts(true)) == EditorOpenPanel.LeaveQuestion, 'open panels $open hide the question about unsaved work');
			require((editorOpenPanel(facts(false)) == EditorOpenPanel.NoPanel) == (open == 0), 'open panels $open leave the world free');
		}
		return 256;
	}

	/** Prove that a slow press is a tap wherever a long press has no meaning. */
	static function checkSlowPress():Int {
		final button:HudRectangle = {
			x: 100,
			y: 100,
			width: 50,
			height: 40
		};
		var pointer = pointerAfter(initialEditorPointer(), 110, 110, true, false, 0.01, false, 8, false);
		for (step in 0...20) {
			pointer = pointerAfter(pointer, 110, 110, true, false, 0.1, false, 8, false);
			require(pointer.gesture == EditorGesture.NoGesture, "a slow press on a button became a long press");
		}
		pointer = pointerAfter(pointer, 110, 110, false, false, 0.01, false, 8, false);
		require(pointer.gesture == EditorGesture.Tap && tappedIn(pointer, button), "a slow press on a button did nothing");
		return 2;
	}

	/** Prove that the second half of a double click does nothing after a panel opened or closed. */
	static function checkPanelRest():Int {
		final all:HudRectangle = {
			x: 0,
			y: 0,
			width: 800,
			height: 450
		};
		// The first click ends, a panel changes, and the second click follows at once.
		var pointer = pointerAfter(pointerAfter(initialEditorPointer(), 110, 110, true), 110, 110, false);
		require(pointer.gesture == EditorGesture.Tap, "the first click did nothing");
		pointer = pointerAfter(restEditorPointer(pointer), 110, 110, false, false, 0.1);
		require(nativeWidgetsMayPress(pointer, all), "the rest also stops the letters of a text field");
		pointer = pointerAfter(pointer, 110, 110, true);
		require(!pointer.pressed && !nativeWidgetsMayPress(pointer, all), "the second press of a double click reached the new panel");
		for (step in 0...8) {
			pointer = pointerAfter(pointer, 110, 110, true, false, 0.1);
			require(pointer.gesture == EditorGesture.NoGesture && !nativeWidgetsMayPress(pointer, all), "an ignored press woke up");
		}
		pointer = pointerAfter(pointer, 110, 110, false);
		require(pointer.gesture == EditorGesture.NoGesture && !nativeWidgetsMayPress(pointer, all),
			"the second half of a double click worked in the new panel");
		// The next press comes later and works again.
		pointer = pointerAfter(pointer, 110, 110, false);
		require(nativeWidgetsMayPress(pointer, all), "the panel stayed closed for the mouse");
		pointer = pointerAfter(pointerAfter(pointer, 110, 110, true), 110, 110, false);
		require(pointer.gesture == EditorGesture.Tap && nativeWidgetsMayPress(pointer, all), "a click after the rest was lost");
		// One slow frame while a panel loads must not use up the whole rest.
		pointer = pointerAfter(restEditorPointer(pointer), 110, 110, false, false, 2.0);
		pointer = pointerAfter(pointerAfter(pointer, 110, 110, true), 110, 110, false);
		require(pointer.gesture == EditorGesture.NoGesture, "a slow frame ended the rest");
		// A new screen starts in the same way, also when the button is already down.
		pointer = pointerAfter(restEditorPointer(initialEditorPointer()), 110, 110, true);
		pointer = pointerAfter(pointer, 110, 110, false);
		require(pointer.released && pointer.ignored, "a double click works in the screen that just opened");
		return 9;
	}

	/** Prove that a click never works on a button that came under the pointer during that click. */
	static function checkMovedButtons():Int {
		final details = editorLayout(1280, 720).details;
		final x = details.x + 20;
		final y = details.y + 200;
		final list = picture(NoPanel, ListPage, ChangeTab, -1, -1);
		final chosen = picture(NoPanel, CardPage, RulesTab, 3, 6);
		require(editorPictureChanged(list, chosen), "a choice from the list is not a new picture");
		require(editorPictureChanged(chosen, picture(NoPanel, CardPage, RulesTab, 3, 5)), "a removed card is not a new picture");
		require(editorPictureChanged(picture(NoPanel, CardPage, ChangeTab, 3, -1), picture(NoPanel, CardPage, RulesTab, 3, -1)),
			"the other side of a card is not a new picture");
		require(editorPictureChanged(chosen, {
			panel: NoPanel,
			page: CardPage,
			tab: RulesTab,
			chosen: 3,
			placeChosen: true,
			cards: 6,
			question: NoQuestion
		}), "the rows of a chosen place are not a new picture");
		require(editorPictureChanged(chosen, picture(MorePanel, CardPage, RulesTab, 3, 6))
			&& editorPictureChanged(chosen, picture(NoPanel, NoPage, RulesTab, 3, 6)),
			"a panel or the end of the plate is not a new picture");
		// With one character, an area has two beginnings and two results.
		require(editorPictureChanged(picture(NoPanel, CardPage, RulesTab, 3, 2, BeginningQuestion), picture(NoPanel, CardPage, RulesTab, 3, 2, ResultQuestion)),
			"a double click answers two questions");
		require(!editorPictureChanged(chosen, chosen), "an equal picture stops quick clicks on the same button");
		require(!editorPictureChanged(picture(NoPanel, NoPage, ChangeTab, 3, 6), picture(NoPanel, NoPage, RulesTab, 5, 9)), "a closed plate stops the pointer");
		// The press chooses a name. The next frame shows the buttons of that thing below the mouse.
		var pointer = pointerAfter(initialEditorPointer(), x, y, true);
		require(nativeWidgetsMayPress(pointer, details), "the press on a name was lost");
		require(nativeWidgetsMayPress(pointerAfter(pointer, x, y, false), details), "without a new picture the release belongs to the details");
		if (editorPictureChanged(list, chosen))
			pointer = restEditorPointer(pointer);
		pointer = pointerAfter(pointer, x, y, false);
		require(pointer.released
			&& !nativeWidgetsMayPress(pointer, details), "the release of a click on a name pressed a button of the thing");
		pointer = pointerAfter(pointerAfter(pointer, x, y, true), x, y, false);
		require(!nativeWidgetsMayPress(pointer, details), "a double click on a name pressed a button of the thing");
		final layout = editorLayout(1280, 720);
		final closed = picture(NoPanel, NoPage, ChangeTab, -1, -1);
		for (button in [layout.undo, layout.redo]) {
			final tapX = middleX(button);
			final tapY = middleY(button);
			final ready = pointerAfterPictureChange(initialEditorPointer(), chosen, closed, layout);
			final down = pointerAfter(ready, tapX, tapY, true);
			require(tappedIn(pointerAfter(down, tapX, tapY, false), button), "a change to the side card swallowed a history tap");
			require(!tappedIn(pointerAfter(down, x, y, false), button), "a drag off a history button became a tap");
			final covered = pointerAfterPictureChange(initialEditorPointer(), picture(MorePanel, NoPage, ChangeTab, -1, -1), closed, layout);
			final guarded = pointerAfterPictureChange(covered, closed, chosen, layout);
			require(!tappedIn(pointerAfter(pointerAfter(guarded, tapX, tapY, true), tapX, tapY, false), button), "a panel let a click reach history");
		}
		checkCardCount();
		return 17;
	}

	/** Prove which edits of a rule change the number of cards, also with more cards than fit. */
	static function checkCardCount():Void {
		final zone = id("zone.cards");
		function rule(ruleId:ScenarioId, priority:Int, repeat:FlowRepeatPolicy, actions:Int):FlowRule
			return {
				id: ruleId,
				priority: priority,
				repeat: repeat,
				event: EnterZone(zone),
				predicate: Always,
				actions: [for (_ in 0...actions) SetObjective(OBJECTIVE, Active)]
			};
		final count = (rules:Array<FlowRule>) -> flowCardCount(zone, true, projectFlowRules(rules), []);
		final long = count([rule(id("rule.cards"), 1, Once, 9)]);
		require(count([rule(id("rule.cards"), 2, Repeat, 9)]) == long, "another priority or repeat changes the number of cards");
		require(count([rule(id("rule.cards"), 1, Once, 8)]) == long - 1, "a removed card does not change the number of cards");
		require(count([rule(id("rule.cards"), 1, Once, 9), rule(id("rule.more"), 1, Once, 1)]) > long, "a new rule does not change the number of cards");
		require(flowCardCount(id("zone.other"), true, projectFlowRules([rule(id("rule.cards"), 1, Once, 9)]), []) == 0, "a thing without rules has cards");
		final overlaps = [{first: id("zone.other"), second: zone}];
		require(flowCardCount(zone, true, [], overlaps) == 1 && flowCardCount(zone, false, [], overlaps) == 0,
			"an overlap is not counted for exactly the zones");
	}

	/** Describe one frame for the check of moved buttons. */
	static function picture(panel:EditorOpenPanel, page:EditorPlatePage, tab:EditorCardTab, chosen:Int, cards:Int,
			question:EditorShownQuestion = NoQuestion):EditorPicture
		return {
			panel: panel,
			page: page,
			tab: tab,
			chosen: chosen,
			placeChosen: false,
			cards: cards,
			question: question
		};

	/** Prove that a press that began in the world never works on a button of raygui. */
	static function checkNativeWidgets():Int {
		final details:HudRectangle = {
			x: 500,
			y: 60,
			width: 270,
			height: 200
		};
		var pointer = pointerAfter(initialEditorPointer(), 300, 100, true);
		require(nativeWidgetsMayPress(pointer, details), "a press in the world does not end the typing of a name");
		pointer = pointerAfter(pointer, 520, 100, true);
		require(!nativeWidgetsMayPress(pointer, details), "a look around marks a button of the details");
		pointer = pointerAfter(pointer, 520, 100, false);
		require(!nativeWidgetsMayPress(pointer, details), "a look around pressed a button of the details at its end");
		pointer = pointerAfter(pointer, 520, 100, false);
		require(nativeWidgetsMayPress(pointer, details), "the details stayed closed after a look around");
		// A press in the details may slide there, because their list has a scroll bar.
		pointer = pointerAfter(pointerAfter(pointer, 760, 100, true), 760, 180, true);
		require(nativeWidgetsMayPress(pointer, details) && nativeWidgetsMayPress(pointerAfter(pointer, 760, 180, false), details),
			"the scroll bar of the details lost the mouse");
		// The two frames of a very quick click also count.
		pointer = pointerAfter(pointerAfter(initialEditorPointer(), 300, 100, true), 520, 100, false);
		require(!nativeWidgetsMayPress(pointer, details), "a quick slide pressed a button of the details");
		return 6;
	}

	/** Prove that a tap works at its release and that a slide or a second finger takes it back. */
	static function checkEditorPointer():Int {
		final button:HudRectangle = {
			x: 100,
			y: 100,
			width: 50,
			height: 40
		};
		var pointer = pointerAfter(initialEditorPointer(), 110, 110, true);
		require(pointer.pressed
			&& pointer.gesture == EditorGesture.NoGesture
			&& !tappedIn(pointer, button), "a press already did its work");
		pointer = pointerAfter(pointer, 113, 108, false);
		require(pointer.gesture == EditorGesture.Tap && tappedIn(pointer, button), "a small tremble lost a tap");
		pointer = pointerAfter(pointer, 113, 108, false);
		require(pointer.gesture == EditorGesture.NoGesture, "one tap was reported twice");
		pointer = pointerAfter(pointerAfter(pointer, 110, 110, true), 140, 110, true);
		require(pointer.slid && pointer.moveX == 30, "a slide was not noticed");
		pointer = pointerAfter(pointerAfter(pointer, 110, 110, true), 110, 110, false);
		require(pointer.gesture == EditorGesture.NoGesture, "a slide that came back still did its work");
		pointer = pointerAfter(pointerAfter(pointer, 110, 110, false, true), 110, 110, false);
		require(pointer.gesture == EditorGesture.SecondTap, "the second mouse button was lost");
		pointer = pointerAfter(pointerAfter(pointer, 110, 110, true), 110, 110, true, false, 0.6);
		require(pointer.gesture == EditorGesture.LongPress, "a long press was not reported");
		pointer = pointerAfter(pointerAfter(pointer, 110, 110, true, false, 0.6), 110, 110, false);
		require(pointer.gesture == EditorGesture.NoGesture, "a long press was reported again or also worked as a tap");
		pointer = pointerAfter(pointerAfter(pointer, 110, 110, true), 110, 110, true, false, 0.01, true);
		pointer = pointerAfter(pointer, 110, 110, false);
		require(pointer.gesture == EditorGesture.NoGesture, "a second finger did not take the tap back");
		pointer = pointerAfter(cancelEditorPointer(pointerAfter(pointer, 110, 110, true)), 110, 110, false);
		require(pointer.gesture == EditorGesture.NoGesture, "a press went through a panel that opened");
		return 10;
	}

	/** Prove for each window that a shake up to the limit is a tap and one pixel more is a drag. */
	static function checkTapLimit():Int {
		final windows = [
			{layout: editorLayout(800, 450), limit: 8},
			{layout: editorLayout(1280, 720), limit: 12},
			{layout: editorLayout(1560, 720, 10.0), limit: 15}
		];
		for (window in windows) {
			require(window.layout.slack == window.limit, "the limit between a tap and a drag changed");
			for (vertical in [false, true])
				for (extra in [0, 1]) {
					final shake = window.limit + extra;
					var pointer = pointerAfter(initialEditorPointer(), 300, 200, true, false, 0.01, false, window.layout.slack);
					pointer = pointerAfter(pointer, vertical ? 300 : 300 + shake, vertical ? 200 + shake : 200, true, false, 0.01, false, window.layout.slack);
					pointer = pointerAfter(pointer, 300, 200, false, false, 0.01, false, window.layout.slack);
					require((pointer.gesture == EditorGesture.Tap) == (extra == 0), 'a shake of $shake pixels was read wrongly');
				}
		}
		return windows.length * 4;
	}

	/** Prove that each device gets its own sentence and that keys name their key. */
	static function checkEditorHelp():Int {
		var checks = 0;
		for (topic in [
			EditorHelpTopic.ChooseThing,
			EditorHelpTopic.PutBlock,
			EditorHelpTopic.DigBlock,
			EditorHelpTopic.PutThing,
			EditorHelpTopic.MoveThing
		]) {
			final mouse = editorHelpMessage(topic, EditorHelpDevice.MouseHelp, false);
			final keys = editorHelpMessage(topic, EditorHelpDevice.KeyboardHelp, true);
			require(mouse != keys
				&& editorScreenArgumentCount(keys) == editorScreenArgumentCount(mouse) + 1, "a key sentence does not name its key");
			require(editorHelpMessage(topic, EditorHelpDevice.PadHelp, false) == EditorScreenMessage.SayChooseKey,
				"the sentence hides that the key presses another button");
			checks += 2;
		}
		return checks;
	}

	/** Prove that the sentences follow the last used device, in every direction. */
	static function checkHelpDevice():Int {
		final devices = [
			EditorHelpDevice.MouseHelp,
			EditorHelpDevice.KeyboardHelp,
			EditorHelpDevice.PadHelp
		];
		for (before in devices) {
			require(helpAfter(before, "mouse") == EditorHelpDevice.MouseHelp, "the mouse sentences did not come back");
			require(helpAfter(before, "focus key") == EditorHelpDevice.KeyboardHelp, "the key sentences did not come back");
			require(helpAfter(before, "pad") == EditorHelpDevice.PadHelp, "the gamepad sentences did not come");
			require(helpAfter(before, "nothing") == before, "the sentences changed without any input");
		}
		require(helpAfter(EditorHelpDevice.PadHelp, "walk key") == EditorHelpDevice.KeyboardHelp, "a walk key kept the gamepad sentences");
		require(helpAfter(EditorHelpDevice.MouseHelp, "walk key") == EditorHelpDevice.MouseHelp, "a walk key took the tool away from the mouse");
		return devices.length * 4 + 2;
	}

	/** Use one kind of input for one frame. */
	static function helpAfter(before:EditorHelpDevice, input:String):EditorHelpDevice
		return nextEditorHelpDevice(before, {
			mouse: input == "mouse",
			focusKey: input == "focus key",
			anyKey: input == "focus key" || input == "walk key",
			pad: input == "pad"
		});

	/** Add one frame of made-up mouse input. */
	static function pointerAfter(before:EditorPointer, x:Int, y:Int, down:Bool, second:Bool = false, seconds:Float = 0.01, otherFinger:Bool = false,
			slack:Int = 8, longPressWorks:Bool = true):EditorPointer
		return nextEditorPointer(before, {
			kind: EditorPointerKind.MousePointer,
			x: x,
			y: y,
			down: down,
			secondDown: second,
			otherFinger: otherFinger,
			longPressWorks: longPressWorks,
			seconds: seconds
		}, slack);

	/** Check that all rectangles lie inside one area and that none covers another. */
	static function expectApart(areas:Array<HudRectangle>, outer:HudRectangle, name:String):Int {
		for (index in 0...areas.length) {
			final one = areas[index];
			require(one.width > 0
				&& one.height > 0
				&& one.x >= outer.x
				&& one.y >= outer.y
				&& one.x + one.width <= outer.x + outer.width
				&& one.y + one.height <= outer.y + outer.height,
				'$name: rectangle $index leaves its area');
			for (other in index + 1...areas.length)
				require(one.x + one.width <= areas[other].x
					|| areas[other].x + areas[other].width <= one.x
					|| one.y + one.height <= areas[other].y
					|| areas[other].y + areas[other].height <= one.y,
					'$name: rectangles $index and $other overlap');
		}
		return areas.length;
	}

	static function middleX(area:HudRectangle):Int
		return area.x + Std.int(area.width / 2);

	static function middleY(area:HudRectangle):Int
		return area.y + Std.int(area.height / 2);

	/** Prove that the number keys, taps, and object keys stay finite and explicit. */
	static function checkBuildControls():Int {
		var checks = 0;
		checks += expectBuildPrompt(buildPrompt(buildPromptInput(PaintTool, true, true, true)), TerrainBuildPrompt(true, true),
			"Ground did not advertise direct remove and place actions");
		checks += expectBuildPrompt(buildPrompt(buildPromptInput(PaintTool, true, false, true)), TerrainBuildPrompt(false, true),
			"Ground advertised removal from an empty target");
		checks += expectBuildPrompt(buildPrompt(buildPromptInput(PaintTool, false, false, false)), NoBuildTarget,
			"Ground advertised an action without a target");
		checks += expectBuildPrompt(buildPrompt(buildPromptInput(SelectTool, true, true, false)), SelectBuildPrompt(false),
			"Select did not explain its terrain target");
		checks += expectBuildPrompt(buildPrompt(buildPromptInput(SelectTool, true, true, false, true)), SelectBuildPrompt(true),
			"Select did not explain its object target");
		checks += expectBuildPrompt(buildPrompt(buildPromptInput(CheckpointTool, true, true, false, false, false, false, true)), CreateBuildPrompt(true),
			"creation prompt rejected an accepted typed preview");
		checks += expectBuildPrompt(buildPrompt(buildPromptInput(TriggerZoneTool, true, true, false, false, false, false, false)), CreateBuildPrompt(false),
			"creation prompt advertised a rejected typed preview");
		checks += expectBuildPrompt(buildPrompt(buildPromptInput(SelectTool, true, true, false, true, true, true)), MoveBuildPrompt(true),
			"held object did not replace the Select prompt with placement");
		checks += expectBuildPrompt(buildPrompt(buildPromptInput(SelectTool, true, true, false, true, true, false)), MoveBuildPrompt(false),
			"held object advertised a blocked placement");
		checks += expectObjectShortcut(objectShortcutAction({
			inputAvailable: true,
			buildActive: false,
			selectToolActive: false,
			objectSelected: true,
			objectHeld: false,
			duplicatePressed: true,
			deletePressed: false
		}), DuplicateSelectedObject, "Plan rejected the duplicate shortcut");
		checks += expectObjectShortcut(objectShortcutAction({
			inputAvailable: true,
			buildActive: true,
			selectToolActive: true,
			objectSelected: true,
			objectHeld: false,
			duplicatePressed: false,
			deletePressed: true
		}), DeleteSelectedObject, "the Hand rejected the delete shortcut");
		checks += expectObjectShortcut(objectShortcutAction({
			inputAvailable: true,
			buildActive: true,
			selectToolActive: false,
			objectSelected: true,
			objectHeld: false,
			duplicatePressed: true,
			deletePressed: false
		}), NoObjectShortcut, "Build changed an object without the Hand");
		checks += expectObjectShortcut(objectShortcutAction({
			inputAvailable: true,
			buildActive: true,
			selectToolActive: true,
			objectSelected: true,
			objectHeld: true,
			duplicatePressed: false,
			deletePressed: true
		}), NoObjectShortcut, "Build deleted an object during a hold");
		checks += expectObjectShortcut(objectShortcutAction({
			inputAvailable: false,
			buildActive: false,
			selectToolActive: true,
			objectSelected: true,
			objectHeld: false,
			duplicatePressed: true,
			deletePressed: true
		}), NoObjectShortcut, "a modal leaked an object shortcut");
		checks += expectObjectShortcut(objectShortcutAction({
			inputAvailable: true,
			buildActive: false,
			selectToolActive: true,
			objectSelected: true,
			objectHeld: false,
			duplicatePressed: true,
			deletePressed: true
		}), DuplicateSelectedObject,
			"one key frame produced more than the priority shortcut");
		final grabbedId = id("build.grabbed");
		final hoveredId = id("build.hovered");
		require(objectGrabCandidate(grabbedId, hoveredId, true) == hoveredId, "Grab did not prefer the crosshair object");
		checks++;
		require(objectGrabCandidate(grabbedId, hoveredId, false) == grabbedId, "steady aiming transferred the selected object");
		checks++;
		require(objectGrabCandidate(null, hoveredId, true) == hoveredId, "Grab required a prior selection");
		checks++;
		require(objectGrabCandidate(grabbedId, null, true) == grabbedId, "Grab lost the selected-object fallback");
		checks++;
		var grab = nextObjectGrab(NoObjectGrab, grabbedId, true, false);
		switch grab {
			case HoldingObject(value):
				require(value == grabbedId, "Build grabbed a different stable object");
			case NoObjectGrab:
				require(false, "Build did not grab the selected object");
		}
		checks++;
		grab = nextObjectGrab(grab, grabbedId, false, false);
		require(objectGrabActive(grab), "steady aiming dropped the held object");
		checks++;
		require(!objectGrabActive(nextObjectGrab(grab, grabbedId, true, false)), "a second Grab press did not cancel holding");
		checks++;
		require(!objectGrabActive(nextObjectGrab(grab, id("build.other"), false, false)), "a selection change retained the old held object");
		checks++;
		require(!objectGrabActive(nextObjectGrab(grab, grabbedId, false, true)), "cancel retained the held object");
		checks++;
		final placementDelta = objectPlacementDelta({
			id: grabbedId,
			kind: EditorObjectGizmoKind.TriggerZoneGizmo,
			origin: {x: 2, y: 1, z: 3},
			x: 3.5,
			y: 2.0,
			z: 5.0,
			width: 3.0,
			height: 2.0,
			depth: 4.0,
			facing: NoObjectFacing
		}, {x: 6, y: 0, z: 8});
		require(placementDelta.x == 4 && placementDelta.y == -1 && placementDelta.z == 5,
			"Build placement used a visual center instead of the authored object origin");
		checks++;
		checks += expectObjectNudge(objectAction({
			worldHasKeys: true,
			selectToolActive: true,
			objectSelected: true,
			objectCanTurn: true,
			upPressed: true,
			rightPressed: false,
			downPressed: false,
			leftPressed: false,
			turnPressed: false,
			lookX: 0.1,
			lookZ: -0.9
		}), 0, -1, "Build Up did not move the selected object away from the camera");
		checks += expectObjectNudge(objectAction({
			worldHasKeys: true,
			selectToolActive: true,
			objectSelected: true,
			objectCanTurn: true,
			upPressed: false,
			rightPressed: true,
			downPressed: false,
			leftPressed: false,
			turnPressed: false,
			lookX: 0.1,
			lookZ: -0.9
		}), 1, 0, "Build Right did not move across the camera view");
		checks += expectObjectNudge(objectAction({
			worldHasKeys: true,
			selectToolActive: true,
			objectSelected: true,
			objectCanTurn: true,
			upPressed: false,
			rightPressed: false,
			downPressed: true,
			leftPressed: false,
			turnPressed: false,
			lookX: 0.1,
			lookZ: -0.9
		}), 0, 1, "Build Down did not move the selected object toward the camera");
		checks += expectObjectNudge(objectAction({
			worldHasKeys: true,
			selectToolActive: true,
			objectSelected: true,
			objectCanTurn: true,
			upPressed: false,
			rightPressed: false,
			downPressed: false,
			leftPressed: true,
			turnPressed: false,
			lookX: 0.1,
			lookZ: -0.9
		}), -1, 0, "Build Left did not move across the camera view");
		checks += expectObjectNudge(objectAction({
			worldHasKeys: true,
			selectToolActive: true,
			objectSelected: true,
			objectCanTurn: true,
			upPressed: true,
			rightPressed: true,
			downPressed: false,
			leftPressed: false,
			turnPressed: true,
			lookX: 0.9,
			lookZ: 0.2
		}), 1, 0,
			"Build did not snap movement to the dominant camera axis or keep one-action priority");
		switch objectAction({
			worldHasKeys: true,
			selectToolActive: true,
			objectSelected: true,
			objectCanTurn: true,
			upPressed: false,
			rightPressed: false,
			downPressed: false,
			leftPressed: false,
			turnPressed: true,
			lookX: 0.0,
			lookZ: -1.0
		}) {
			case TurnSelectedObject(90):
			case NoObjectAction | NudgeSelectedObject(_) | TurnSelectedObject(_):
				require(false, "Build R did not request one clockwise quarter turn");
		}
		checks++;
		final inactiveObjectInputs:Array<EditorBuildObjectInput> = [
			{
				worldHasKeys: false,
				selectToolActive: true,
				objectSelected: true,
				objectCanTurn: true,
				upPressed: true,
				rightPressed: false,
				downPressed: false,
				leftPressed: false,
				turnPressed: false,
				lookX: 0.0,
				lookZ: -1.0
			},
			{
				worldHasKeys: true,
				selectToolActive: false,
				objectSelected: true,
				objectCanTurn: true,
				upPressed: true,
				rightPressed: false,
				downPressed: false,
				leftPressed: false,
				turnPressed: false,
				lookX: 0.0,
				lookZ: -1.0
			},
			{
				worldHasKeys: true,
				selectToolActive: true,
				objectSelected: false,
				objectCanTurn: false,
				upPressed: false,
				rightPressed: false,
				downPressed: false,
				leftPressed: false,
				turnPressed: true,
				lookX: 0.0,
				lookZ: -1.0
			},
			{
				worldHasKeys: true,
				selectToolActive: true,
				objectSelected: true,
				objectCanTurn: false,
				upPressed: false,
				rightPressed: false,
				downPressed: false,
				leftPressed: false,
				turnPressed: true,
				lookX: 0.0,
				lookZ: -1.0
			},
			{
				worldHasKeys: true,
				selectToolActive: true,
				objectSelected: true,
				objectCanTurn: true,
				upPressed: true,
				rightPressed: false,
				downPressed: false,
				leftPressed: false,
				turnPressed: false,
				lookX: 0.0,
				lookZ: 0.0
			}
		];
		for (input in inactiveObjectInputs) {
			switch objectAction(input) {
				case NoObjectAction:
				case NudgeSelectedObject(_) | TurnSelectedObject(_):
					require(false, "Build edited an object although the Hand did not own the keys");
			}
			checks++;
		}
		final solidHit:EditorWorldHit = {
			point: {x: 3, y: 2, z: 1},
			placement: {x: 3, y: 3, z: 1},
			distance: 4.0,
			solid: true
		};
		final emptyHit:EditorWorldHit = {
			point: {x: 2, y: 0, z: 2},
			placement: {x: 2, y: 0, z: 2},
			distance: 3.0,
			solid: false
		};
		final blockedHit:EditorWorldHit = {
			point: {x: 0, y: 1, z: 0},
			placement: null,
			distance: 0.0,
			solid: true
		};
		checks += expectTerrain(terrainAction(PaintTool, true, false, solidHit), PlaceTerrain({x: 3, y: 3, z: 1}), "a tap with Blocks did not put a block");
		final feet = buildToolTarget(CatalogObjectTool, solidHit);
		require(feet != null && feet.x == 3 && feet.y == 3 && feet.z == 1, "the new thing would stand inside the ground");
		final floor = buildToolTarget(CatalogObjectTool, emptyHit);
		require(floor != null && floor.y == 0, "an empty floor lifted the new thing an extra cell");
		require(buildToolTarget(CatalogObjectTool, blockedHit) == null, "a blocked face allowed a thing inside a block");
		// A one-cell area ends before its upper face. Feet on the ground
		// can only enter the cell above the block the player is standing on.
		final area = buildToolTarget(TriggerZoneTool, solidHit);
		final emptyArea = buildToolTarget(TriggerZoneTool, emptyHit);
		require(area != null && area.x == 3 && area.y == 3 && area.z == 1, "a one-cell area ended just below the player");
		require(emptyArea != null && emptyArea.y == 0 && buildToolTarget(TriggerZoneTool, blockedHit) == null,
			"a trigger left the work plane or entered a blocked cell");
		final picked = buildToolTarget(SelectTool, solidHit);
		require(picked != null && picked.y == 2, "the Hand selected the empty space above the hit");
		checks += expectTerrain(terrainAction(PaintTool, false, true, solidHit), RemoveTerrain({x: 3, y: 2, z: 1}),
			"the second mouse button did not dig while Blocks was chosen");
		checks += expectTerrain(terrainAction(EraseTool, true, false, solidHit), RemoveTerrain({x: 3, y: 2, z: 1}), "a tap with Dig did not dig");
		checks += expectTerrain(terrainAction(EraseTool, false, true, solidHit), NoTerrainAction, "Dig gave the second mouse button its own work");
		checks += expectTerrain(terrainAction(EraseTool, true, false, emptyHit), NoTerrainAction, "Dig tried to remove an empty cell");
		checks += expectTerrain(terrainAction(PaintTool, true, false, emptyHit), PlaceTerrain({x: 2, y: 0, z: 2}), "Blocks rejected the empty floor");
		checks += expectTerrain(terrainAction(PaintTool, true, false, blockedHit), NoTerrainAction, "Blocks placed outside the finite world");
		checks += expectTerrain(terrainAction(PaintTool, false, false, solidHit), NoTerrainAction, "terrain changed without a finished tap");
		checks += expectTerrain(terrainAction(PaintTool, true, false, null), NoTerrainAction, "terrain changed without a world target");
		checks += expectTerrain(terrainAction(SelectTool, true, true, solidHit), NoTerrainAction, "the Hand changed terrain");
		require(!usesDirectTerrainControls(SelectTool)
			&& usesDirectTerrainControls(PaintTool)
			&& usesDirectTerrainControls(EraseTool)
			&& !usesDirectTerrainControls(FillTool)
			&& !usesDirectTerrainControls(CheckpointTool)
			&& !usesDirectTerrainControls(CatalogObjectTool)
			&& !usesDirectTerrainControls(TriggerZoneTool),
			"Build direct terrain controls leaked into Select, object, or volume placement");
		checks++;
		final terrainPalette = [
			{code: 0, blockType: new ContentId("caxecraft:air")},
			{code: 7, blockType: new ContentId("caxecraft:grass")},
			{code: 2, blockType: new ContentId("caxecraft:stone")}
		];
		require(normalizeBuildPaletteCode(terrainPalette, 2, 7) == 2
			&& normalizeBuildPaletteCode(terrainPalette, 99, 7) == 7
			&& normalizeBuildPaletteCode(terrainPalette, 99, 98) == 7,
			"Build did not repair its terrain brush from the current map palette");
		checks++;
		require(cycleBuildPaletteCode(terrainPalette, 7, 7, 1) == 2
			&& cycleBuildPaletteCode(terrainPalette, 2, 7, 1) == 7
			&& cycleBuildPaletteCode(terrainPalette, 7, 7, -1) == 2
			&& cycleBuildPaletteCode(terrainPalette, 7, 7, 0) == 7,
			"Build terrain material cycling did not wrap through non-air entries");
		checks++;
		require(pickBuildPaletteCode(terrainPalette, 7, 7, true, 2) == 2
			&& pickBuildPaletteCode(terrainPalette, 7, 7, false, 2) == 7
			&& pickBuildPaletteCode(terrainPalette, 7, 7, true, 0) == 7
			&& pickBuildPaletteCode(terrainPalette, 7, 7, true, 99) == 7,
			"Build picked air or a terrain material outside the current map");
		checks++;
		final airOnlyPalette = [{code: 0, blockType: new ContentId("caxecraft:air")}];
		require(normalizeBuildPaletteCode(airOnlyPalette, 7, 7) == -1 && cycleBuildPaletteCode(airOnlyPalette, 7, 7, 1) == -1,
			"Build invented a placeable terrain material for an air-only map");
		checks++;
		require(toolForBuildHotbarSlot(1) == SelectTool
			&& toolForBuildHotbarSlot(2) == PaintTool
			&& toolForBuildHotbarSlot(3) == EraseTool
			&& toolForBuildHotbarSlot(4) == CatalogObjectTool
			&& toolForBuildHotbarSlot(0) == null
			&& toolForBuildHotbarSlot(5) == null,
			"the number keys drifted from the four visible tools");
		checks++;
		switch buildHotbarAction(4) {
			case OpenBuildAssetBrowser:
			case NoBuildHotbarAction | SelectBuildHotbarTool(_):
				require(false, "the direct Things to Add slot did not open asset discovery");
		}
		switch buildHotbarAction(2) {
			case SelectBuildHotbarTool(PaintTool):
			case NoBuildHotbarAction | OpenBuildAssetBrowser | SelectBuildHotbarTool(_):
				require(false, "an ordinary direct Build slot did not select its tool");
		}
		require(buildHotbarAction(0) == NoBuildHotbarAction, "an invisible Build slot accepted direct input");
		checks += 3;
		require(cycleBuildHotbarTool(SelectTool, -1) == CatalogObjectTool
			&& cycleBuildHotbarTool(CatalogObjectTool, 1) == SelectTool
			&& cycleBuildHotbarTool(PaintTool, 1) == EraseTool
			&& cycleBuildHotbarTool(TriggerZoneTool, -1) == EraseTool
			&& cycleBuildHotbarTool(FillTool, 1) == EraseTool
			&& cycleBuildHotbarTool(CheckpointTool, 0) == CheckpointTool,
			"the mouse wheel did not cycle through the visible tools");
		checks++;
		return checks;
	}

	/** Compare one terrain edit with the expected edit, including its cell. */
	static function expectTerrain(actual:EditorBuildTerrainAction, expected:EditorBuildTerrainAction, message:String):Int {
		require(terrainText(actual) == terrainText(expected), message);
		return 1;
	}

	/** Write one terrain edit as text, so that a comparison includes the cell. */
	static function terrainText(action:EditorBuildTerrainAction):String
		return switch action {
			case NoTerrainAction: "none";
			case RemoveTerrain(point): 'dig ${point.x},${point.y},${point.z}';
			case PlaceTerrain(point): 'put ${point.x},${point.y},${point.z}';
		};

	/** Build one complete prompt input while keeping each test case readable. */
	static function buildPromptInput(tool:EditorTool, targetAvailable:Bool, targetSolid:Bool, placementAvailable:Bool, objectTarget:Bool = false,
			objectHeld:Bool = false, heldPlacementAvailable:Bool = false, previewAllowed:Bool = false):EditorBuildPromptInput
		return {
			tool: tool,
			targetAvailable: targetAvailable,
			targetSolid: targetSolid,
			placementAvailable: placementAvailable,
			objectTarget: objectTarget,
			objectHeld: objectHeld,
			heldPlacementAvailable: heldPlacementAvailable,
			previewAllowed: previewAllowed
		};

	/** Require one exact closed prompt without relying on enum equality lowering. */
	static function expectBuildPrompt(actual:EditorBuildPrompt, expected:EditorBuildPrompt, message:String):Int {
		final matches = switch actual {
			case NoBuildTarget:
				switch expected {
					case NoBuildTarget: true;
					case _: false;
				}
			case TerrainBuildPrompt(remove, place):
				switch expected {
					case TerrainBuildPrompt(expectedRemove, expectedPlace): remove == expectedRemove && place == expectedPlace;
					case _: false;
				}
			case SelectBuildPrompt(objectTarget):
				switch expected {
					case SelectBuildPrompt(expectedObjectTarget): objectTarget == expectedObjectTarget;
					case _: false;
				}
			case CreateBuildPrompt(allowed):
				switch expected {
					case CreateBuildPrompt(expectedAllowed): allowed == expectedAllowed;
					case _: false;
				}
			case MoveBuildPrompt(allowed):
				switch expected {
					case MoveBuildPrompt(expectedAllowed): allowed == expectedAllowed;
					case _: false;
				}
		};
		require(matches, message);
		return 1;
	}

	/** Require one horizontal nudge without weakening the exact action shape. */
	static function expectObjectNudge(action:EditorBuildObjectAction, expectedX:Int, expectedZ:Int, message:String):Int {
		switch action {
			case NudgeSelectedObject(delta):
				require(delta.x == expectedX && delta.y == 0 && delta.z == expectedZ, message);
			case NoObjectAction | TurnSelectedObject(_):
				require(false, message);
		}
		return 1;
	}

	/** Require one exact object shortcut action. */
	static function expectObjectShortcut(action:EditorObjectShortcutAction, expected:EditorObjectShortcutAction, message:String):Int {
		require(action == expected, message);
		return 1;
	}

	/** Build one complete normalized input snapshot with concise test defaults. */
	static function navigation(connected:Bool, horizontal:Float = 0.0, vertical:Float = 0.0, up:Bool = false, right:Bool = false, down:Bool = false,
			left:Bool = false, confirmPressed:Bool = false, cancelPressed:Bool = false):NavigationSample
		return {
			connected: connected,
			up: up,
			right: right,
			down: down,
			left: left,
			confirmPressed: confirmPressed,
			cancelPressed: cancelPressed,
			horizontal: horizontal,
			vertical: vertical
		};

	/**
	 * Prove stale-edit rejection, atomic batches, and copy-owned observations.
	 *
	 * This is the transport-independent contract a visual editor, local JSONL
	 * process, or later MCP adapter will share. A batch deliberately stages one
	 * valid edit before a failing edit below; the unchanged live bytes prove
	 * that staging never exposes a partial result.
	 */
	static function checkRevisionedProtocol():Int {
		final session = open(defaultEditorSettings());
		final initialState = switch session.query(InspectState) {
			case StateObserved(value): value;
			case _: throw "state query returned the wrong observation";
		};
		require(initialState.revision == 0 && initialState.editing && initialState.undoDepth == 0 && initialState.redoDepth == 0,
			"new editor protocol state was not revision zero");
		switch session.query(InspectValidation) {
			case ValidationObserved(0, DraftPlayable(bytes)):
				require(bytes.length > 0, "playable validation observation lost its canonical bytes");
			case _:
				throw "initial valid draft did not produce a playable validation observation";
		}

		switch session.mutate({
			baseRevision: initialState.revision,
			mutation: Apply(ResizeWorld({width: 2, height: 1, depth: 2}))
		}) {
			case MutationApplied(families, changes, _, 1, 1, 0):
				require(families.length == 1 && families[0] == WorldShape, "single mutation lost its command family");
				require(changes.length == 1 && isWorldShapeChange(changes[0]), "single mutation lost its changed world identity");
			case _:
				throw "revisioned single mutation did not commit exactly once";
		}
		final afterResize = session.canonicalDraft();
		switch session.mutate({baseRevision: 0, mutation: Apply(SetPaletteEntry(1, STONE))}) {
			case MutationRejected(RevisionConflict(1, 0), 1):
			case _:
				throw "stale editor request did not report required and supplied revisions";
		}
		require(session.canonicalDraft().compare(afterResize) == 0
			&& session.undoDepth() == 1, "stale editor request changed draft or history");

		final selection:VoxelBounds = {origin: {x: 0, y: 0, z: 0}, size: {width: 1, height: 1, depth: 1}};
		final beforeSelectionBytes = session.canonicalDraft();
		final beforeSelectionUndo = session.undoDepth();
		switch session.select({baseRevision: 1, selection: VoxelSelection(selection)}) {
			case SelectionApplied(VoxelSelection(_), 1):
			case _:
				throw "workspace selection did not apply at the observed revision";
		}
		require(session.revision() == 1
			&& session.undoDepth() == beforeSelectionUndo
			&& session.canonicalDraft().compare(beforeSelectionBytes) == 0,
			"workspace selection changed document bytes, revision, or history");

		final batchCommands = [SetPaletteEntry(1, STONE), PaintVoxel({x: 0, y: 0, z: 0}, 1)];
		switch session.preview({baseRevision: 1, commands: batchCommands}) {
			case PreviewAccepted(families, changes, 1):
				require(families.length == 2 && families[0] == Voxel && families[1] == Voxel, "preview lost its ordered command families");
				require(changes.length == 2 && isPaletteChange(changes[0], 1) && isTerrainChange(changes[1]), "preview lost its semantic change identities");
			case _:
				throw "valid editor preview was not accepted";
		}
		require(session.revision() == 1
			&& session.undoDepth() == beforeSelectionUndo
			&& session.canonicalDraft().compare(beforeSelectionBytes) == 0,
			"preview changed live editor state");
		switch session.mutate({
			baseRevision: 1,
			mutation: ApplyBatch(batchCommands)
		}) {
			case MutationApplied(families, changes, _, 2, 2, 0):
				require(families.length == 2 && families[0] == Voxel && families[1] == Voxel, "atomic mutation lost its ordered command families");
				require(changes.length == 2 && isPaletteChange(changes[0], 1) && isTerrainChange(changes[1]),
					"atomic mutation did not deduplicate changed semantic identities in command order");
			case _:
				throw "atomic editor mutation did not commit as one revision";
		}
		final afterBatch = session.canonicalDraft();
		require(session.historyEntries() == 2, "two-command transaction created more than one history entry");
		switch session.select({baseRevision: 2, selection: VoxelSelection(selection)}) {
			case SelectionUnchanged(VoxelSelection(_), 2):
			case _:
				throw "unchanged workspace selection did not preserve the revision";
		}
		final movedSelection:VoxelBounds = {origin: {x: 1, y: 0, z: 1}, size: {width: 1, height: 1, depth: 1}};
		expectSelection(session, VoxelSelection(movedSelection), "move workspace selection after edit");
		final selectionBeforeHistory = selectionKey(session);
		switch session.select({baseRevision: 1, selection: NoEditorSelection}) {
			case SelectionRejected(RevisionConflict(2, 1), 2):
			case _:
				throw "stale workspace selection did not fail closed";
		}
		switch session.preview({baseRevision: 2, commands: [PaintVoxel({x: 99, y: 0, z: 0}, 1)]}) {
			case PreviewRejected(PointOutsideWorld(_), 2):
			case _:
				throw "invalid editor preview returned the wrong rejection";
		}

		final rollbackBytes = session.canonicalDraft();
		final rollbackSelection = selectionKey(session);
		final rollbackUndo = session.undoDepth();
		final rollbackRedo = session.redoDepth();
		switch session.mutate({
			baseRevision: 2,
			mutation: ApplyBatch([PaintVoxel({x: 1, y: 0, z: 0}, 1), PaintVoxel({x: 99, y: 0, z: 0}, 1)])
		}) {
			case MutationRejected(PointOutsideWorld(_), 2):
			case _:
				throw "failing atomic editor mutation returned the wrong rejection";
		}
		require(session.canonicalDraft().compare(rollbackBytes) == 0
			&& selectionKey(session) == rollbackSelection
			&& session.undoDepth() == rollbackUndo
			&& session.redoDepth() == rollbackRedo
			&& session.revision() == 2,
			"failing atomic mutation leaked staged state");

		switch session.mutate({baseRevision: 2, mutation: ApplyBatch([])}) {
			case MutationRejected(EmptyTransaction, 2):
			case _:
				throw "empty editor transaction did not fail closed";
		}
		final oversized:Array<EditorCommand> = [];
		for (_ in 0...defaultEditorSettings().transactionCommands + 1)
			oversized.push(EraseVoxel({x: 0, y: 0, z: 0}));
		switch session.mutate({baseRevision: 2, mutation: ApplyBatch(oversized)}) {
			case MutationRejected(TransactionTooLarge(129, 128), 2):
			case _:
				throw "oversized editor transaction did not report its exact bound";
		}

		switch session.mutate({baseRevision: 2, mutation: Undo}) {
			case MutationApplied(families, changes, _, 3, 1, 1):
				require(families.length == 1 && families[0] == Transaction, "transaction undo lost its history family");
				require(changes.length == 2, "transaction undo lost the stored changed identities");
			case _:
				throw "transaction undo did not advance one revision";
		}
		require(session.canonicalDraft().compare(afterResize) == 0, "transaction undo restored a partial batch");
		require(selectionKey(session) == selectionBeforeHistory, "document undo rewound workspace selection");
		switch session.mutate({baseRevision: 3, mutation: Redo}) {
			case MutationApplied(families, changes, _, 4, 2, 0):
				require(families.length == 1 && families[0] == Transaction, "transaction redo lost its history family");
				require(changes.length == 2, "transaction redo lost the stored changed identities");
			case _:
				throw "transaction redo did not advance one revision";
		}
		require(session.canonicalDraft().compare(afterBatch) == 0, "transaction redo did not restore the complete batch");
		require(selectionKey(session) == selectionBeforeHistory, "document redo rewound workspace selection");

		final observedBytes = switch session.query(InspectCanonicalDraft) {
			case CanonicalDraftObserved(4, value): value;
			case _: throw "canonical query lost its revision";
		};
		final originalByte = observedBytes.get(0);
		observedBytes.set(0, originalByte == 0 ? 1 : 0);
		final freshBytes = switch session.query(InspectCanonicalDraft) {
			case CanonicalDraftObserved(4, value): value;
			case _: throw "second canonical query lost its revision";
		};
		require(freshBytes.compare(afterBatch) == 0, "mutating observed bytes changed the editor draft");

		final observedDraft = switch session.query(InspectDraft) {
			case DraftObserved(4, value): value;
			case _: throw "draft query lost its revision";
		};
		final objectCount = observedDraft.objects.length;
		observedDraft.objects.resize(0);
		final freshDraft = switch session.query(InspectDraft) {
			case DraftObserved(4, value): value;
			case _: throw "second draft query lost its revision";
		};
		require(objectCount > 0 && freshDraft.objects.length == objectCount, "mutating an observed scenario changed the editor draft");

		final observedPresentation = switch session.query(InspectPresentation) {
			case PresentationObserved(4, value): value;
			case _: throw "presentation query lost its revision";
		};
		final presentationObjectCount = observedPresentation.objects.length;
		final presentationPaletteCount = observedPresentation.world.palette.length;
		final presentationRuleCount = observedPresentation.ruleIds.length;
		final observedProjection = switch observedPresentation.projection {
			case null: throw "presentation query lost the finite world";
			case value: value;
		};
		require(observedProjection.cells.length > 0, "presentation query returned an empty finite world");
		final firstCell = observedProjection.cells[0];
		observedProjection.cells[0] = firstCell == 0 ? 1 : 0;
		observedPresentation.world.palette.resize(0);
		observedPresentation.objects[0].tags.push(new ScenarioTag("caller-owned"));
		observedPresentation.objects.resize(0);
		observedPresentation.ruleIds.resize(0);
		final freshPresentation = switch session.query(InspectPresentation) {
			case PresentationObserved(4, value): value;
			case _: throw "second presentation query lost its revision";
		};
		require(freshPresentation.objects.length == presentationObjectCount
			&& freshPresentation.world.palette.length == presentationPaletteCount
			&& freshPresentation.ruleIds.length == presentationRuleCount
			&& freshPresentation.objects[0].tags.length == 0
			&& freshPresentation.projection != null
			&& freshPresentation.projection.cells[0] == firstCell
			&& session.canonicalDraft().compare(afterBatch) == 0,
			"mutating a presentation observation changed the editor draft or the next view");

		final observedDetails = switch session.query(InspectPresentationDetails) {
			case PresentationDetailsObserved(4, value): value;
			case _: throw "presentation-details query lost its revision";
		};
		observedDetails.world.palette.resize(0);
		observedDetails.objects.resize(0);
		observedDetails.ruleIds.resize(0);
		final freshDetails = switch session.query(InspectPresentationDetails) {
			case PresentationDetailsObserved(4, value): value;
			case _: throw "second presentation-details query lost its revision";
		};
		require(freshDetails.world.palette.length == presentationPaletteCount
			&& freshDetails.objects.length == presentationObjectCount
			&& freshDetails.ruleIds.length == presentationRuleCount
			&& session.canonicalDraft().compare(afterBatch) == 0,
			"mutating terrain-independent presentation details changed the editor draft or the next view");

		final tree = switch session.query(InspectTree) {
			case TreeObserved(4, nodes): nodes;
			case _: throw "campaign-tree query lost its revision";
		};
		final currentDraft = session.draftSnapshot();
		require(tree.length == expectedTreeNodes(currentDraft), "campaign-tree projection omitted or duplicated authored records");
		require(hasTreeRoot(tree, currentDraft.id) && hasPaletteNode(tree, 1), "campaign-tree projection lost its root hierarchy or edited palette entry");
		tree.resize(0);
		final freshTree = switch session.query(InspectTree) {
			case TreeObserved(4, nodes): nodes;
			case _: throw "second campaign-tree query lost its revision";
		};
		require(freshTree.length == expectedTreeNodes(currentDraft), "mutating an observed campaign tree changed the editor session");

		final objectId = id("tree.agent-marker");
		switch session.mutate({
			baseRevision: 4,
			mutation: ApplyBatch([
				PutObject({id: objectId, tags: [], placement: Checkpoint(transform(1000, 0, 1000))}),
				PutObject({id: objectId, tags: [new ScenarioTag("updated")], placement: Checkpoint(transform(2000, 0, 1000))})
			])
		}) {
			case MutationApplied(_, changes, _, 5, _, _):
				require(changes.length == 1 && isObjectChange(changes[0], objectId), "replacement batch did not deduplicate its stable object identity");
			case _:
				throw "replacement batch did not commit";
		}
		final addedTree = switch session.query(InspectTree) {
			case TreeObserved(5, nodes): nodes;
			case _: throw "tree after object creation lost its revision";
		};
		require(hasObjectNode(addedTree, objectId), "campaign tree did not expose a newly authored object");
		switch session.query(InspectNode(ObjectNode(objectId))) {
			case NodeObserved(5, node):
				require(node != null && node.childCount == 0, "object property query returned the wrong compact tree row");
			case _:
				throw "object property query lost its revision";
		}
		expectSelection(session, NodeSelection(ObjectNode(objectId)), "select authored object by stable identity");
		switch session.query(InspectNode(ObjectNode(id("missing.tree-object")))) {
			case NodeObserved(5, null):
			case _:
				throw "missing object property query did not return an explicit empty result";
		}
		expectSelectionRejected(session.select({
			baseRevision: session.revision(),
			selection: NodeSelection(ObjectNode(id("missing.tree-object")))
		}), error -> switch error {
			case MissingEditorNode(ObjectNode(_)): true;
			case _: false;
		}, "select missing authored object");
		switch session.mutate({baseRevision: 5, mutation: Apply(RemoveObject(objectId))}) {
			case MutationApplied(_, changes, _, 6, _, _):
				require(changes.length == 1 && isObjectChange(changes[0], objectId), "object deletion lost its stable identity");
			case _:
				throw "object deletion did not commit";
		}
		require(selectionKey(session) == "none", "deleting a selected object left a stale workspace target");
		switch session.mutate({baseRevision: 6, mutation: Undo}) {
			case MutationApplied(_, changes, _, 7, _, _):
				require(changes.length == 1 && isObjectChange(changes[0], objectId), "deletion undo lost its stored object identity");
			case _:
				throw "object deletion undo did not commit";
		}
		require(hasObjectNode(switch session.query(InspectTree) {
			case TreeObserved(7, nodes): nodes;
			case _: throw "tree after deletion undo lost its revision";
		}, objectId), "undo did not restore the authored object to the campaign tree");
		require(selectionKey(session) == "none", "document undo resurrected workspace selection from history");
		final invalid = open(defaultEditorSettings());
		expectApplied(invalid.apply(RemoveMessage(EN, OBJECTIVE_BODY_MESSAGE)), Localization, "prepare invalid validation observation");
		final diagnostics = switch invalid.query(InspectValidation) {
			case ValidationObserved(1, DraftInvalid(values)): values;
			case _:
				throw "invalid draft did not expose validation diagnostics";
		};
		final diagnosticCount = diagnostics.length;
		require(diagnosticCount > 0, "invalid validation observation contained no diagnostics");
		diagnostics.resize(0);
		switch invalid.query(InspectValidation) {
			case ValidationObserved(1, DraftInvalid(values)):
				require(values.length == diagnosticCount, "mutating observed diagnostics changed later validation state");
			case _:
				throw "second invalid validation observation changed shape";
		}
		return 43;
	}

	/**
	 * Prove a visible title edit is canonical, reversible, and revision-safe.
	 *
	 * The native text box owns only temporary bytes. This renderer-free check
	 * exercises the `EditorSession` command it confirms, including the exact
	 * change identity later used by visual and automation clients.
	 */
	static function checkTitleProtocol():Int {
		final session = open(defaultEditorSettings());
		final before = session.canonicalDraft();
		switch session.mutate({baseRevision: 0, mutation: Apply(SetTitle(Literal("Bosque de Ivvy")))}) {
			case MutationApplied(families, changes, _, 1, 1, 0):
				require(families.length == 1 && families[0] == DocumentMetadata, "title mutation lost its document-metadata family");
				require(changes.length == 1 && isTitleChange(changes[0]), "title mutation lost its stable changed-title identity");
			case _:
				throw "title mutation did not commit exactly once";
		}
		final renamed = session.canonicalDraft();
		require(before.compare(renamed) != 0 && hasLiteralTitle(session.draftSnapshot(), "Bosque de Ivvy"),
			"title mutation did not reach canonical CAXEMAP state");
		switch session.mutate({baseRevision: 0, mutation: Apply(SetTitle(Literal("stale")))}) {
			case MutationRejected(RevisionConflict(1, 0), 1):
			case _:
				throw "stale title mutation did not fail before changing the draft";
		}
		switch session.mutate({baseRevision: 1, mutation: Apply(SetTitle(Literal("")))}) {
			case MutationRejected(InvalidTitle, 1):
			case _:
				throw "empty title mutation did not fail closed";
		}
		require(session.canonicalDraft().compare(renamed) == 0
			&& session.undoDepth() == 1, "rejected title input changed canonical state or history");
		switch session.mutate({baseRevision: 1, mutation: Undo}) {
			case MutationApplied(families, changes, _, 2, 0, 1):
				require(families.length == 1 && families[0] == DocumentMetadata && changes.length == 1 && isTitleChange(changes[0]),
					"title undo lost its family or changed identity");
			case _:
				throw "title undo did not restore the original draft";
		}
		require(session.canonicalDraft().compare(before) == 0, "title undo changed unrelated canonical bytes");
		switch session.mutate({baseRevision: 2, mutation: Redo}) {
			case MutationApplied(families, changes, _, 3, 1, 0):
				require(families.length == 1 && families[0] == DocumentMetadata && changes.length == 1 && isTitleChange(changes[0]),
					"title redo lost its family or changed identity");
			case _:
				throw "title redo did not restore the accepted title";
		}
		require(session.canonicalDraft().compare(renamed) == 0, "title redo did not restore exact canonical bytes");
		return 8;
	}

	static function expectedTreeNodes(scenario:Scenario):Int {
		var localeRecords = 0;
		switch scenario.messages {
			case NoMessageCatalog:
			case EmbeddedMessageCatalog(catalog):
				for (locale in catalog.locales)
					localeRecords += 1 + locale.messages.length;
		}
		return 1 + 6 + 3 + scenario.world.palette.length + scenario.world.chunks.length + scenario.world.fluids.length + scenario.objects.length + 4
			+ scenario.story.dialogues.length + scenario.story.journal.length + scenario.story.objectives.length + scenario.story.routes.length + 3
			+ scenario.flow.variables.length + scenario.flow.sequences.length + scenario.flow.rules.length + localeRecords + scenario.extensions.length;
	}

	static function hasTreeRoot(nodes:Array<caxecraft.editor.EditorTypes.EditorTreeNode>, id:ScenarioId):Bool {
		for (node in nodes)
			switch node.ref {
				case ScenarioNode(actual):
					if (actual.text() == id.text() && node.parent == null && node.childCount == 6)
						return true;
				case _:
			}
		return false;
	}

	static function hasPaletteNode(nodes:Array<caxecraft.editor.EditorTypes.EditorTreeNode>, code:Int):Bool {
		for (node in nodes)
			switch node.ref {
				case PaletteNode(actual):
					if (actual == code)
						return switch node.parent {
							case SectionNode(Palette): node.childCount == 0;
							case _: false;
						};
				case _:
			}
		return false;
	}

	static function hasObjectNode(nodes:Array<caxecraft.editor.EditorTypes.EditorTreeNode>, id:ScenarioId):Bool {
		for (node in nodes)
			switch node.ref {
				case ObjectNode(actual):
					if (actual.text() == id.text())
						return switch node.parent {
							case SectionNode(Objects): node.childCount == 0;
							case _: false;
						};
				case _:
			}
		return false;
	}

	static function isWorldShapeChange(value:EditorChangeId):Bool
		return switch value {
			case ChangedWorldShape: true;
			case _: false;
		};

	static function isTitleChange(value:EditorChangeId):Bool
		return switch value {
			case ChangedTitle: true;
			case _: false;
		};

	static function hasLiteralTitle(scenario:Scenario, expected:String):Bool
		return switch scenario.title {
			case Literal(value): value == expected;
			case Message(_): false;
		};

	static function isPaletteChange(value:EditorChangeId, code:Int):Bool
		return switch value {
			case ChangedPalette(actual): actual == code;
			case _: false;
		};

	static function isTerrainChange(value:EditorChangeId):Bool
		return switch value {
			case ChangedTerrain: true;
			case _: false;
		};

	static function isObjectChange(value:EditorChangeId, id:ScenarioId):Bool
		return switch value {
			case ChangedObject(actual): actual.text() == id.text();
			case _: false;
		};

	/**
	 * Prove one cached layer, its pixel mapping, and all four visual tools.
	 *
	 * These checks run without Raylib. The native editor consumes the same
	 * projection and command functions, so a changed grid edge or tool index is
	 * caught before a graphical pilot has to diagnose it from pixels.
	 */
	static function checkViewport():Int {
		final session = open(defaultEditorSettings());
		expectApplied(session.apply(ResizeWorld({width: 4, height: 2, depth: 3})), WorldShape, "viewport world size");
		expectApplied(session.apply(SetPaletteEntry(7, STONE)), Voxel, "viewport palette");
		require(paletteCodeForBlock(session.draftSnapshot().world.palette, STONE) == 7, "viewport brush assumed a global palette code");
		expectApplied(session.apply(PaintVoxel({x: 3, y: 1, z: 2}, 7)), Voxel, "viewport upper-layer paint");
		final upper = projectViewport(session.draftSnapshot().world, 1);
		require(upper != null && upper.width == 4 && upper.depth == 3 && upper.cells.length == 12, "viewport projection lost its exact layer dimensions");
		require(upper.paintedCells.length == 1 && upper.paintedCells[0].x == 3 && upper.paintedCells[0].z == 2 && upper.paintedCells[0].paletteCode == 7,
			"viewport did not cache only its painted cells in canonical display order");
		final volume = projectWorld(session.draftSnapshot().world);
		final reused = volume == null ? null : projectFromWorld(volume, 1);
		require(reused != null
			&& reused.cells.join(",") == upper.cells.join(","), "viewport projection changed when it reused the decoded 3D cells");
		final lower = volume == null ? null : projectFromWorld(volume, 0);
		require(lower != null && lower.layerY == 0 && paletteCodeAt(lower, 3, 2) == 0, "selected-layer projection reused the wrong horizontal cells");
		require(patchPlanVoxel(lower, {x: 0, y: 1, z: 0}, 7) && paletteCodeAt(lower, 0, 0) == 0,
			"another layer invalidated or changed the retained Plan projection");
		require(patchPlanVoxel(lower, {x: 2, y: 0, z: 1}, 7)
			&& paletteCodeAt(lower, 2, 1) == 7
			&& lower.paintedCells.length == 1
			&& lower.paintedCells[0].x == 2
			&& lower.paintedCells[0].z == 1,
			"incremental Plan paint lost its compact ordered row");
		require(patchPlanVoxel(lower, {x: 3, y: 0, z: 0}, 7)
			&& lower.paintedCells.length == 2
			&& lower.paintedCells[0].x == 3
			&& lower.paintedCells[1].x == 2,
			"incremental Plan paint lost row-major order");
		require(patchPlanVoxel(lower, {x: 2, y: 0, z: 1}, 0)
			&& paletteCodeAt(lower, 2, 1) == 0
			&& lower.paintedCells.length == 1
			&& lower.paintedCells[0].x == 3,
			"incremental Plan erase left a stale painted row");
		require(!patchPlanVoxel(lower, {x: 4, y: 0, z: 0}, 7), "incremental Plan patch admitted an excluded coordinate");
		require(volume != null && projectFromWorld(volume, 2) == null, "selected-layer projection admitted a layer outside the cached world");
		require(projectFromCells(session.draftSnapshot().world, [0], 1) == null, "viewport projection admitted a malformed decoded cell array");
		require(clampLayer(-1, 2) == 0
			&& clampLayer(0, 2) == 0
			&& clampLayer(1, 2) == 1
			&& clampLayer(2, 2) == 1
			&& clampLayer(9, 0) == 0,
			"selected-layer bounds did not clamp to the finite world");
		require(boundsIntersectLayer({origin: {x: 0, y: 1, z: 0}, size: {width: 1, height: 2, depth: 1}}, 1)
			&& boundsIntersectLayer({origin: {x: 0, y: 1, z: 0}, size: {width: 1, height: 2, depth: 1}}, 2)
			&& !boundsIntersectLayer({origin: {x: 0, y: 1, z: 0}, size: {width: 1, height: 2, depth: 1}}, 0),
			"selected-layer bounds used column overlap instead of vertical overlap");
		require(paletteCodeAt(upper, 3, 2) == 7 && paletteCodeAt(upper, 0, 0) == 0 && paletteCodeAt(upper, 4, 0) == -1,
			"viewport projection lost painted, air, or out-of-range cell semantics");
		require(projectViewport(session.draftSnapshot().world, 2) == null, "viewport admitted a layer outside the world");

		final grid = layoutViewport(10, 20, 410, 180, upper);
		require(grid != null && grid.left == 95 && grid.top == 20 && grid.width == 240 && grid.height == 180 && grid.cellSize == 60,
			"viewport did not center the largest square-cell grid");
		final first = viewportPointAt(upper, grid, 95, 20);
		final last = viewportPointAt(upper, grid, 334, 199);
		require(first != null && first.x == 0 && first.y == 1 && first.z == 0, "viewport mapped its included top-left pixel incorrectly");
		require(last != null && last.x == 3 && last.y == 1 && last.z == 2, "viewport mapped its included bottom-right pixel incorrectly");
		require(viewportPointAt(upper, grid, 335, 199) == null
			&& viewportPointAt(upper, grid, 94, 20) == null, "viewport admitted an excluded grid edge");

		require(toolFromIndex(0) == SelectTool
			&& toolFromIndex(1) == PaintTool
			&& toolFromIndex(2) == EraseTool
			&& toolFromIndex(3) == FillTool
			&& toolFromIndex(4) == CheckpointTool
			&& toolFromIndex(5) == CatalogObjectTool
			&& toolFromIndex(6) == TriggerZoneTool
			&& toolFromIndex(-1) == null
			&& toolFromIndex(7) == null,
			"raygui tool indices drifted from the closed editor tool type");

		final point:VoxelPoint = {x: 2, y: 1, z: 1};
		final worldSize:VoxelSize = {width: 4, height: 3, depth: 4};
		switch commandForTool(SelectTool, point, viewportToolContext(worldSize, null, [], [], [], null)) {
			case ToolSelectionReady(bounds):
				require(bounds.origin.x == 2 && bounds.origin.y == 1 && bounds.origin.z == 1 && bounds.size.width == 1 && bounds.size.height == 1
					&& bounds.size.depth == 1,
					"select tool did not create one exact voxel selection");
			case _:
				throw "select tool did not produce workspace bounds";
		}
		switch commandForTool(PaintTool, point, viewportToolContext(worldSize, null, [], [], [], null)) {
			case ToolCommandReady(PaintVoxel(actual, 1)):
				require(actual.x == point.x && actual.y == point.y && actual.z == point.z, "paint tool changed the pointed voxel");
			case _:
				throw "paint tool did not produce a PaintVoxel command";
		}
		switch commandForTool(EraseTool, point, viewportToolContext(worldSize, null, [], [], [], null)) {
			case ToolCommandReady(EraseVoxel(actual)):
				require(actual.x == point.x && actual.y == point.y && actual.z == point.z, "erase tool changed the pointed voxel");
			case _:
				throw "erase tool did not produce an EraseVoxel command";
		}
		switch commandForTool(FillTool, point, viewportToolContext(worldSize, null, [], [], [], null)) {
			case ToolCommandRejected(NoSelection):
			case _:
				throw "fill tool did not reject a missing selection exactly";
		}
		final selected:VoxelBounds = {origin: {x: 1, y: 0, z: 1}, size: {width: 2, height: 1, depth: 2}};
		switch commandForTool(FillTool, point, viewportToolContext(worldSize, selected, [], [], [], null)) {
			case ToolCommandReady(FillBounds(bounds, 1)):
				require(bounds.origin.x == 1 && bounds.origin.z == 1 && bounds.size.width == 2 && bounds.size.depth == 2,
					"fill tool changed its explicit workspace bounds");
			case _:
				throw "fill tool did not carry explicit typed bounds";
		}
		switch commandForTool(CheckpointTool, point, viewportToolContext(worldSize, null, [], [], [], null)) {
			case ToolBatchReady(commands, selectedObject):
				require(commands.length == 2 && selectedObject.text() == "editor.checkpoint.n1",
					"checkpoint tool did not produce one selectable atomic template");
			case _:
				throw "checkpoint tool did not produce a canonical command batch";
		}
		final npcRecipe = new EditorObjectRecipe("npc", "NPC", "PNJ", EditorNpc(content("caxecraft:ivvy")));
		switch commandForTool(CatalogObjectTool, point, viewportToolContext(worldSize, null, [], [], [], npcRecipe)) {
			case ToolBatchReady(commands, selectedObject):
				require(commands.length == 3 && selectedObject.text() == "editor.npc.n1", "a level without words refuses a new character");
			case _:
				throw "a level without words refuses a new character";
		}
		switch commandForTool(CatalogObjectTool, point, viewportToolContext(worldSize, null, [], [id("editor.rule.npc.n1")], [DIALOGUE], npcRecipe)) {
			case ToolBatchReady(commands, selectedObject):
				require(commands.length == 3 && selectedObject.text() == "editor.npc.n2",
					"catalog tool did not expose the NPC dialogue template as one selectable batch");
			case _:
				throw "catalog tool did not route NPC placement through its dialogue template";
		}
		final bridgeRecipe = new EditorObjectRecipe("bridge-switch", "BRIDGE + SWITCH", "PUENTE + INTERRUPTOR", EditorLinkedStatefulPair({
			objectType: content("caxecraft:mechanism"),
			initialState: content("caxecraft:idle"),
			activeState: content("caxecraft:active")
		}, {
			objectType: content("caxecraft:mechanism"),
			initialState: content("caxecraft:idle"),
			activeState: content("caxecraft:active")
		}));
		switch commandForTool(CatalogObjectTool, {x: 0, y: 0, z: 0}, viewportToolContext({width: 1, height: 3, depth: 1}, null, [], [], [], bridgeRecipe)) {
			case ToolCommandRejected(EditorTemplateNeedsAdjacentCell):
			case _:
				throw "catalog tool did not explain a linked template that cannot fit";
		}
		switch commandForTool(CatalogObjectTool, point, viewportToolContext(worldSize, null, [], [], [], bridgeRecipe)) {
			case ToolBatchReady(commands, selectedObject):
				require(commands.length == 3 && selectedObject.text() == "editor.bridge-switch.source.n1",
					"catalog tool did not expose the bridge switch as one selectable batch");
			case _:
				throw "catalog tool did not route the linked stateful recipe through its template";
		}
		final waveRecipe = new EditorObjectRecipe("enemy-wave-entity", "ENTITY WAVE", "OLEADA DE ENTIDADES", EditorEnemyWave(content("caxecraft:entity")));
		switch commandForTool(CatalogObjectTool, {x: 0, y: 0, z: 0}, viewportToolContext({width: 1, height: 3, depth: 1}, null, [], [], [], waveRecipe)) {
			case ToolCommandRejected(EditorEnemyWaveNeedsSpace):
			case _:
				throw "catalog tool did not explain an enemy wave that cannot fit";
		}
		switch commandForTool(CatalogObjectTool, point, viewportToolContext(worldSize, null, [], [], [], waveRecipe)) {
			case ToolBatchReady(commands, selectedObject):
				require(commands.length == 6 && selectedObject.text() == "editor.enemy-wave-entity.zone.n1",
					"catalog tool did not expose the enemy wave as one selectable batch");
			case _:
				throw "catalog tool did not route the enemy-wave recipe through its template";
		}
		switch commandForTool(TriggerZoneTool, point, viewportToolContext(worldSize, null, [], [], [], null)) {
			case ToolCommandReady(PutObject(object)):
				require(object.id.text() == "editor.trigger.n1", "trigger tool changed its deterministic object ID");
				switch object.placement {
					case TriggerZone(bounds):
						require(bounds.origin.x == point.x && bounds.origin.y == point.y && bounds.origin.z == point.z,
							"trigger tool changed the selected layer or cell");
					case _: throw "trigger tool changed its placement role";
				}
			case _:
				throw "trigger tool did not produce one canonical object command";
		}
		return 23;
	}

	/**
	 * Prove full-volume projection, fly-camera bounds, and deterministic picking.
	 *
	 * Raylib supplies native screen rays, but it does not decide which authored
	 * cell they mean. These target-neutral checks keep the 3D editor and future
	 * automation on the same finite CAXEMAP coordinates.
	 */
	static function checkWorldViewport():Int {
		final session = open(defaultEditorSettings());
		expectApplied(session.apply(ResizeWorld({width: 4, height: 2, depth: 3})), WorldShape, "3D viewport world size");
		expectApplied(session.apply(SetPaletteEntry(1, STONE)), Voxel, "3D viewport palette");
		expectApplied(session.apply(PaintVoxel({x: 1, y: 0, z: 1}, 1)), Voxel, "3D viewport lower block");
		expectApplied(session.apply(PaintVoxel({x: 1, y: 1, z: 1}, 1)), Voxel, "3D viewport upper block");
		expectApplied(session.apply(PaintVoxel({x: 3, y: 0, z: 2}, 1)), Voxel, "3D viewport distant block");
		final projection = projectWorld(session.draftSnapshot().world);
		require(projection != null && projection.width == 4 && projection.height == 2 && projection.depth == 3 && projection.cells.length == 24,
			"3D viewport projection lost finite volume dimensions");
		require(projection.columns.length == 2 && projection.columns[0].x == 1 && projection.columns[0].z == 1 && projection.columns[0].topY == 1
			&& projection.columns[1].x == 3 && projection.columns[1].z == 2 && projection.columns[1].topY == 0,
			"3D viewport surface overview lost canonical columns or top heights");
		require(projection.surfacePatches.length == 2
			&& projection.surfacePatches[0].x == 1
			&& projection.surfacePatches[0].z == 1
			&& projection.surfacePatches[0].width == 1
			&& projection.surfacePatches[0].depth == 1
			&& surfaceTopAt(projection, 1, 1) == 1
			&& surfaceTopAt(projection, 0, 0) == -1,
			"3D viewport surface patches changed authored height or empty columns");
		require(paletteCodeAtWorld(projection, 1, 0, 1) == 1
			&& paletteCodeAtWorld(projection, 1, 1, 1) == 1
			&& paletteCodeAtWorld(projection, 0, 0, 0) == 0
			&& paletteCodeAtWorld(projection, 4, 0, 0) == -1,
			"3D viewport projection lost solid, air, or excluded coordinates");
		final incrementalProjection = projectWorld(session.draftSnapshot().world);
		require(incrementalProjection != null, "one-voxel projection fixture did not decode");
		require(patchProjectedVoxel(incrementalProjection, {x: 1, y: 1, z: 1}, 0)
			&& paletteCodeAtWorld(incrementalProjection, 1, 1, 1) == 0
			&& surfaceTopAt(incrementalProjection, 1, 1) == 0
			&& incrementalProjection.columns.length == 2
			&& incrementalProjection.columns[0].topY == 0,
			"one-voxel erase did not update the exact cell and derived surface");
		require(patchProjectedVoxel(incrementalProjection, {x: 0, y: 1, z: 0}, 1)
			&& paletteCodeAtWorld(incrementalProjection, 0, 1, 0) == 1
			&& surfaceTopAt(incrementalProjection, 0, 0) == 1
			&& incrementalProjection.columns.length == 3,
			"one-voxel paint did not add its derived surface column");
		final malformedProjection:EditorWorldProjection = {
			width: incrementalProjection.width,
			height: incrementalProjection.height,
			depth: incrementalProjection.depth,
			cells: incrementalProjection.cells.copy(),
			columns: incrementalProjection.columns.copy(),
			surfaceTops: [],
			surfacePatches: incrementalProjection.surfacePatches.copy()
		};
		final cellBeforeRejectedPatch = malformedProjection.cells[0];
		require(!patchProjectedVoxel(malformedProjection, {x: 0, y: 0, z: 0}, 0)
			&& malformedProjection.cells[0] == cellBeforeRejectedPatch,
			"a malformed projection was partially patched");

		final focused = focusCamera(projection);
		final focusedPose = cameraPose(focused);
		require(cameraMode(focused) == EditorCameraMode.FlyCamera
			&& close(focusedPose.x, 2.0)
			&& close(focusedPose.y, 5.6)
			&& close(focusedPose.z, 5.6)
			&& close(focusedPose.lookX, 0.0)
			&& close(focusedPose.lookY, -0.5)
			&& close(focusedPose.lookZ, -0.8660254037844386),
			"3D viewport focus did not frame the finite world deterministically");
		final target = cameraTarget(focused);
		require(close(target.x, focusedPose.x + focusedPose.lookX)
			&& close(target.y, focusedPose.y + focusedPose.lookY)
			&& close(target.z, focusedPose.z + focusedPose.lookZ),
			"3D camera target drifted from its direction snapshot");
		final moved = stepCamera(projection, focused, {
			forward: 1.0,
			right: 0.5,
			vertical: 0.25,
			yaw: 0.10,
			pitch: 0.05,
			wheel: 1.0
		}, 0.05);
		final movedPose = cameraPose(moved);
		require(movedPose.x != focusedPose.x && movedPose.y != focusedPose.y && movedPose.z != focusedPose.z && movedPose.lookX < 0.0
			&& movedPose.lookY > focusedPose.lookY,
			"3D camera step ignored movement or look input");
		final clamped = stepCamera(projection, moved, {
			forward: 10000.0,
			right: -10000.0,
			vertical: -10000.0,
			yaw: 10.0,
			pitch: -10.0,
			wheel: 10000.0
		}, 10.0);
		final clampedPose = cameraPose(clamped);
		require(clampedPose.x >= -128.0
			&& clampedPose.x <= projection.width + 128.0
			&& clampedPose.y >= 0.25
			&& clampedPose.y <= projection.height + 128.0
			&& clampedPose.z >= -128.0
			&& clampedPose.z <= projection.depth + 128.0
			&& close(clampedPose.lookY, -0.90),
			"3D camera failed to clamp frame time, position, yaw, or pitch");

		final walking = focusCamera(projection, EditorCameraMode.WalkCamera);
		final walkingPose = cameraPose(walking);
		require(cameraMode(walking) == EditorCameraMode.WalkCamera
			&& close(walkingPose.x, 2.0)
			&& close(walkingPose.y, 1.62)
			&& close(walkingPose.z, 2.5),
			"Walk did not start inside the draft at player-like eye height");
		final walked = stepCamera(projection, walking, {
			forward: 0.0,
			right: 1.0,
			vertical: 1.0,
			yaw: 0.0,
			pitch: 0.0,
			wheel: 100.0
		}, 0.1);
		final walkedAgain = stepCamera(projection, walked, {
			forward: 0.0,
			right: 1.0,
			vertical: -1.0,
			yaw: 0.0,
			pitch: 0.0,
			wheel: -100.0
		}, 0.1);
		final walkedPose = cameraPose(walkedAgain);
		require(walkedPose.x > walkingPose.x && close(walkedPose.y, 2.62) && close(walkedPose.z, walkingPose.z),
			"Walk did not follow the authored surface or ignored its no-flight contract");

		final orbitTarget:EditorWorldVector = {x: 1.5, y: 1.0, z: 1.5};
		final orbiting = focusCamera(projection, EditorCameraMode.OrbitCamera, orbitTarget, 4.0);
		final orbitingPose = cameraPose(orbiting);
		require(cameraMode(orbiting) == EditorCameraMode.OrbitCamera
			&& close(cameraTarget(orbiting).x, orbitTarget.x)
			&& close(cameraTarget(orbiting).y, orbitTarget.y)
			&& close(cameraTarget(orbiting).z, orbitTarget.z),
			"Orbit did not retain its explicit authored target");
		final orbited = stepCamera(projection, orbiting, {
			forward: 1.0,
			right: 1.0,
			vertical: 1.0,
			yaw: 0.1,
			pitch: 0.05,
			wheel: 1.0
		}, 0.1);
		final orbitedPose = cameraPose(orbited);
		require(orbitedPose.x != orbitingPose.x
			&& orbitedPose.y != orbitingPose.y
			&& orbitedPose.z != orbitingPose.z
			&& close(cameraTarget(orbited).x, orbitTarget.x)
			&& close(cameraTarget(orbited).y, orbitTarget.y)
			&& close(cameraTarget(orbited).z, orbitTarget.z),
			"Orbit did not rotate and zoom around its fixed target");
		final nextOrbitTarget:EditorWorldVector = {x: 3.5, y: 1.0, z: 2.5};
		final retargeted = retargetOrbitCamera(orbited, nextOrbitTarget);
		final retargetedPose = cameraPose(retargeted);
		require(close(cameraTarget(retargeted).x, nextOrbitTarget.x)
			&& close(cameraTarget(retargeted).y, nextOrbitTarget.y)
			&& close(cameraTarget(retargeted).z, nextOrbitTarget.z)
			&& close(retargetedPose.lookX, orbitedPose.lookX)
			&& close(retargetedPose.lookY, orbitedPose.lookY)
			&& close(retargetedPose.lookZ, orbitedPose.lookZ),
			"Orbit changed its viewing angle when selection moved its target");
		require(cycleCameraMode(EditorCameraMode.WalkCamera) == EditorCameraMode.FlyCamera
			&& cycleCameraMode(EditorCameraMode.FlyCamera) == EditorCameraMode.OrbitCamera
			&& cycleCameraMode(EditorCameraMode.OrbitCamera) == EditorCameraMode.WalkCamera,
			"the camera control did not cycle through one closed mode order");

		final stacked = pickWorld(projection, {x: 1.5, y: 4.0, z: 1.5}, {x: 0.0, y: -1.0, z: 0.0}, 0, 16.0);
		require(stacked != null && stacked.solid && stacked.point.x == 1 && stacked.point.y == 1 && stacked.point.z == 1 && stacked.placement == null
			&& close(stacked.distance, 2.0),
			"3D picking did not reject placement outside the world above a solid");
		final side = pickWorld(projection, {x: 0.25, y: 0.5, z: 1.5}, {x: 1.0, y: 0.0, z: 0.0}, 0, 16.0);
		require(side != null && side.solid && side.point.x == 1 && side.point.y == 0 && side.point.z == 1 && side.placement != null
			&& side.placement.x == 0 && side.placement.y == 0 && side.placement.z == 1,
			"3D picking did not retain the adjacent empty cell before a solid");
		final emptyFloor = pickWorld(projection, {x: 0.5, y: 4.0, z: 0.5}, {x: 0.0, y: -1.0, z: 0.0}, 0, 16.0);
		require(emptyFloor != null && !emptyFloor.solid && emptyFloor.point.x == 0 && emptyFloor.point.y == 0 && emptyFloor.point.z == 0
			&& emptyFloor.placement != null && emptyFloor.placement.x == 0 && emptyFloor.placement.y == 0 && emptyFloor.placement.z == 0
			&& close(emptyFloor.distance, 4.0),
			"3D picking did not preserve an editable empty-floor cell");
		final upperEmpty = pickWorld(projection, {x: 0.5, y: 4.0, z: 0.5}, {x: 0.0, y: -1.0, z: 0.0}, 1, 16.0);
		require(upperEmpty != null && !upperEmpty.solid && upperEmpty.point.y == 1 && close(upperEmpty.distance, 3.0),
			"3D picking did not use the selected empty-cell layer");
		require(pickWorld(projection, {x: -1.0, y: 2.0, z: -1.0}, {x: 0.0, y: -1.0, z: 0.0}, 0, 16.0) == null,
			"3D picking admitted a floor point outside the draft");
		require(pickWorld(projection, {x: 0.5, y: 4.0, z: 0.5}, {x: 1.0, y: 0.0, z: 0.0}, 0, 16.0) == null,
			"3D picking invented a floor point for a parallel ray");
		require(pickWorld(projection, {x: 0.5, y: 4.0, z: 0.5}, {x: 0.0, y: -1.0, z: 0.0}, 2, 16.0) == null, "3D picking admitted an unavailable edit layer");

		final objectGizmos:Array<EditorObjectGizmo> = [
			{
				id: id("object.near"),
				kind: EditorObjectGizmoKind.CheckpointGizmo,
				origin: {x: 1, y: 0, z: 1},
				x: 1.5,
				y: 1.0,
				z: 1.5,
				width: 1.0,
				height: 2.0,
				depth: 1.0,
				facing: ObjectYaw(0)
			},
			{
				id: id("object.far"),
				kind: EditorObjectGizmoKind.NpcGizmo,
				origin: {x: 1, y: 0, z: 3},
				x: 1.5,
				y: 1.0,
				z: 3.5,
				width: 1.0,
				height: 2.0,
				depth: 1.0,
				facing: ObjectYaw(90)
			},
			{
				id: id("object.overlap"),
				kind: EditorObjectGizmoKind.ItemGizmo,
				origin: {x: 1, y: 0, z: 1},
				x: 1.5,
				y: 1.0,
				z: 1.5,
				width: 1.0,
				height: 2.0,
				depth: 1.0,
				facing: ObjectYaw(180)
			}
		];
		final objectHit = pickObject(objectGizmos, {x: 1.5, y: 1.0, z: -2.0}, {x: 0.0, y: 0.0, z: 1.0}, 16.0);
		require(objectHit != null && objectHit.id.text() == "object.near" && close(objectHit.distance, 3.0),
			"3D object picking did not choose the nearest authored object with a stable tie");
		require(pickObject(objectGizmos, {x: 5.0, y: 1.0, z: -2.0}, {x: 0.0, y: 0.0, z: 1.0}, 16.0) == null,
			"3D object picking admitted a parallel ray outside every object");
		require(pickObject(objectGizmos, {x: 1.5, y: 1.0, z: -2.0}, {x: 0.0, y: 0.0, z: 1.0}, 2.0) == null,
			"3D object picking ignored the bounded ray distance");
		require(gizmoIntersectsLayer(objectGizmos[0], 0)
			&& gizmoIntersectsLayer(objectGizmos[0], 1)
			&& !gizmoIntersectsLayer(objectGizmos[0], 2),
			"Plan object filtering lost exact vertical overlap");
		final selection = projectSelection({origin: {x: 4, y: 2, z: 8}, size: {width: 64, height: 16, depth: 64}});
		require(close(selection.x, 36.0) && close(selection.y, 10.0) && close(selection.z, 40.0) && close(selection.width, 64.0)
			&& close(selection.height, 16.0) && close(selection.depth, 64.0),
			"large selections did not collapse to one exact world-space volume");
		return 31;
	}

	/** Prove that Plan logic links retain rule order and fail closed. */
	static function checkZoneRuleProjection():Void {
		final zone = id("zone.workshop");
		final missing = id("zone.missing");
		final bounds:VoxelBounds = {origin: {x: 1, y: 0, z: 2}, size: {width: 2, height: 3, depth: 4}};
		final rules = [
			{
				id: id("rule.enter"),
				priority: 0,
				repeat: Once,
				event: EnterZone(zone),
				predicate: All([EventActorIs(PLAYER), EventSweptIs(false)]),
				actions: [Spawn(CHECKPOINT), EmitSignal(content("caxecraft:card-signal"))]
			},
			{
				id: id("rule.interact"),
				priority: 1,
				repeat: Once,
				event: Interact(CHECKPOINT),
				predicate: Always,
				actions: []
			},
			{
				id: id("rule.leave"),
				priority: 2,
				repeat: Repeat,
				event: LeaveZone(missing),
				predicate: Always,
				actions: []
			}
		];
		final links = projectZoneRules(rules, [{id: zone, tags: [], placement: TriggerZone(bounds)}]);
		require(links.length == 2, "zone-rule projection included an unrelated event");
		switch links[0] {
			case ResolvedZoneRule(ruleId, zoneId, projected):
				require(ruleId.text() == "rule.enter" && zoneId.text() == zone.text(), "resolved zone-rule projection lost stable IDs");
				require(projected.origin.x == 1 && projected.origin.z == 2 && projected.size.width == 2 && projected.size.height == 3
					&& projected.size.depth == 4,
					"resolved zone-rule projection changed trigger bounds");
			case _:
				throw "valid zone-rule projection did not resolve";
		}
		switch links[1] {
			case UnresolvedZoneRule(ruleId, zoneId):
				require(ruleId.text() == "rule.leave" && zoneId.text() == missing.text(), "unresolved zone-rule projection lost stable IDs");
			case _:
				throw "missing zone-rule projection invented geometry";
		}
		final overlapZone = id("zone.overlap");
		final touchingZone = id("zone.touching");
		final overlapRules:Array<FlowRule> = [
			{
				id: id("rule.overlap-a"),
				priority: 0,
				repeat: Repeat,
				event: EnterZone(zone),
				predicate: Always,
				actions: []
			},
			{
				id: id("rule.overlap-b"),
				priority: 0,
				repeat: Repeat,
				event: EnterZone(overlapZone),
				predicate: Always,
				actions: []
			},
			{
				id: id("rule.touching"),
				priority: 0,
				repeat: Repeat,
				event: EnterZone(touchingZone),
				predicate: Always,
				actions: []
			}
		];
		final overlaps = projectTriggerOverlaps(overlapRules, [
			{id: zone, tags: [], placement: TriggerZone(bounds)},
			{id: overlapZone, tags: [], placement: TriggerZone({origin: {x: 2, y: 1, z: 3}, size: {width: 2, height: 2, depth: 2}})},
			{id: touchingZone, tags: [], placement: TriggerZone({origin: {x: 3, y: 0, z: 2}, size: {width: 1, height: 1, depth: 1}})}
		]);
		require(overlaps.length == 1 && overlaps[0].first.text() == zone.text() && overlaps[0].second.text() == overlapZone.text(),
			"connected overlap warning missed shared volume or treated a half-open face as overlap");
		final cards = projectFlowRules(rules);
		require(cards.length == 3 && cards[0].cards.length == 4, "rule cards lost WHEN, IF, or ordered DO rows");
		switch cards[0].cards[0] {
			case WhenFlowCard(descriptor, text, references):
				require(descriptor.id.text() == "enter-zone"
					&& text.message.text() == descriptor.editorLabel.text()
					&& text.arguments.length == 1
					&& text.arguments[0] == zone.text()
					&& references.length == 1
					&& references[0].id.text() == zone.text(),
					"WHEN card lost its registry descriptor or world-picker reference");
			case _:
				throw "first rule card was not WHEN";
		}
		switch cards[0].cards[1] {
			case IfFlowCard(descriptor, text, references):
				require(descriptor.id.text() == "all"
					&& text.message.text() == descriptor.editorLabel.text()
					&& text.arguments.length == 1
					&& text.arguments[0] == "2"
					&& references.length == 1,
					"IF card lost nested event context or its actor picker");
			case _:
				throw "second rule card was not IF";
		}
		switch cards[0].cards[2] {
			case DoFlowCard(0, descriptor, text, references):
				require(descriptor.id.text() == "spawn"
					&& text.message.text() == descriptor.editorLabel.text()
					&& text.arguments.length == 1
					&& text.arguments[0] == CHECKPOINT.text()
					&& references.length == 1,
					"DO card lost ordered action metadata or its world picker");
			case _:
				throw "third rule card was not the first DO action";
		}

		final ready:FlowTick = {epoch: 0, offset: 2};
		final trace = projectFlowTrace([
			FlowTraceEntry.EventObserved(flowEventDescriptor(EnterZone(zone)).id, PLAYER),
			FlowTraceEntry.PredicateEvaluated(rules[0].id, flowEventDescriptor(EnterZone(zone)).id, PLAYER, true),
			FlowTraceEntry.ActionExecuted(rules[0].id, flowActionDescriptor(Spawn(CHECKPOINT)).id),
			FlowTraceEntry.FollowUpDeferred(rules[0].id, flowEventDescriptor(SignalReceived(content("caxecraft:card-signal"))).id, ready),
			FlowTraceEntry.SequenceDeferred(rules[0].id, id("timer.card"), id("sequence.card"), ready)
		], 4);
		require(trace.rows.length == 4 && trace.truncated, "event-flow overlay ignored its explicit row bound");
		require(retainLatestFlowTrace(trace, [], 1) == trace, "quiet test-play tick erased the latest meaningful event-flow trace");
		final replacedTrace = retainLatestFlowTrace(trace, [FlowTraceEntry.EventObserved(flowEventDescriptor(LeaveZone(zone)).id, PLAYER)], 1);
		require(replacedTrace.rows.length == 1 && !replacedTrace.truncated, "new event-flow evidence did not replace the older bounded trace");
		switch trace.rows[1] {
			case PredicateTrace(ruleId, event, actor, true):
				require(ruleId.text() == "rule.enter" && event == "enter-zone" && actor != null && actor.text() == PLAYER.text(),
					"event-flow overlay lost predicate pass context");
			case _:
				throw "event-flow overlay lost its predicate row";
		}
	}

	/** Prove visual cards edit canonical typed rules and reject wrong world kinds. */
	static function checkFlowAuthoring():Void {
		final zone = id("zone.authoring");
		final target = id("object.authoring");
		final actor = id("actor.authoring");
		final predicateChildren:Array<FlowPredicate> = [EventActorIs(PLAYER)];
		final sourceActions:Array<FlowAction> = [Spawn(CHECKPOINT)];
		final connected = connectZone({
			ruleId: id("rule.authoring"),
			priority: 7,
			repeat: OncePerActor,
			zone: zone,
			predicate: All(predicateChildren),
			actions: sourceActions
		});
		require(nextZoneConnectionRuleId(zone, [id("editor.rule.zone.authoring.n1"), id("other")]).text() == "editor.rule.zone.authoring.n2",
			"zone connection identity replaced an existing rule or depended on rule order");
		predicateChildren.push(Always);
		sourceActions[0] = Despawn(CHECKPOINT);
		switch [connected.predicate, connected.actions[0]] {
			case [All(children), Spawn(objectId)]:
				require(children.length == 1 && objectId.text() == CHECKPOINT.text(), "zone connection retained caller-owned predicate or action arrays");
			case _:
				throw "zone connection changed its typed cards";
		}

		final triggerPick = worldPickFor({
			id: id("zone.target"),
			tags: [],
			placement: TriggerZone({origin: {x: 0, y: 0, z: 0}, size: {width: 1, height: 1, depth: 1}})
		});
		final actorPick = worldPickFor({id: actor, tags: [], placement: Entity(content("caxecraft:mossling"), transform(0, 0, 0))});
		final objectPick = worldPickFor({id: target, tags: [], placement: Checkpoint(transform(0, 0, 0))});
		require(isWorldPickableFlowRole(triggerPick.roles[0]) && !isWorldPickableFlowRole(LevelFlowReference),
			"world-picker role classification admitted a document-only level or rejected a zone");

		final movedZone = authoredRule(applyFlowWorldPick(connected, WhenCardAddress, 0, triggerPick), "replace WHEN zone");
		switch movedZone.event {
			case EnterZone(id):
				require(id.text() == "zone.target", "WHEN world pick did not replace the zone");
			case _:
				throw "WHEN world pick changed the event constructor";
		}
		switch applyFlowWorldPick(connected, WhenCardAddress, 0, actorPick) {
			case FlowRuleAuthoringRejected(WrongReferenceRole(ZoneFlowReference)):
			case _:
				throw "WHEN world pick accepted an actor as a zone";
		}
		final movedAction = authoredRule(applyFlowWorldPick(connected, DoCardAddress(0), 0, objectPick), "replace DO object");
		switch movedAction.actions[0] {
			case Spawn(id):
				require(id.text() == target.text(), "DO world pick did not replace the object");
			case _:
				throw "DO world pick changed the action constructor";
		}

		final nearRule = authoredRule(editFlowCard(connected, ReplaceIf(NearObject(PLAYER, CHECKPOINT, 2500))), "replace IF card");
		final movedActor = authoredRule(applyFlowWorldPick(nearRule, IfCardAddress, 0, actorPick), "replace IF actor");
		final movedNearObject = authoredRule(applyFlowWorldPick(movedActor, IfCardAddress, 1, triggerPick), "replace IF object");
		switch movedNearObject.predicate {
			case NearObject(actorId, objectId, 2500):
				require(actorId.text() == actor.text() && objectId.text() == "zone.target", "nested IF world picks lost depth-first reference order");
			case _:
				throw "IF world pick changed the predicate constructor";
		}
		switch applyFlowWorldPick(nearRule, IfCardAddress, 0, triggerPick) {
			case FlowRuleAuthoringRejected(WrongReferenceRole(ActorFlowReference)):
			case _:
				throw "IF world pick accepted a trigger as an actor";
		}
		switch applyFlowWorldPick(nearRule, IfCardAddress, 2, actorPick) {
			case FlowRuleAuthoringRejected(InvalidReferenceIndex(2)):
			case _:
				throw "IF world pick admitted a missing reference slot";
		}

		final inserted = authoredRule(editFlowCard(connected, InsertDo(1, Despawn(target))), "insert DO card");
		require(inserted.actions.length == 2, "card insertion lost ordered actions");
		final moved = authoredRule(editFlowCard(inserted, MoveDo(1, 0)), "move DO card");
		switch moved.actions[0] {
			case Despawn(id):
				require(id.text() == target.text(), "card movement changed the moved action");
			case _:
				throw "card movement did not preserve ordered action identity";
		}
		final configured = authoredRule(editFlowCard(authoredRule(editFlowCard(moved, SetPriority(9)), "set card priority"), SetRepeat(Repeat)),
			"set card repeat");
		require(configured.priority == 9 && configured.repeat == Repeat, "card configuration lost priority or per-actor repeat policy");
		final replaced = authoredRule(editFlowCard(configured, ReplaceDo(0, EmitSignal(content("caxecraft:authored")))), "replace DO card");
		final removed = authoredRule(editFlowCard(replaced, RemoveDo(1)), "remove DO card");
		require(removed.actions.length == 1, "card removal did not preserve the remaining action");
		switch editFlowCard(removed, RemoveDo(4)) {
			case FlowRuleAuthoringRejected(InvalidDoIndex(4)):
			case _:
				throw "card edit admitted an out-of-range DO index";
		}
	}

	/** Prove every shared descriptor has one complete or explicitly disabled card. */
	static function checkFlowCardLibrary():Void {
		final supportSession = open(defaultEditorSettings());
		final supportBefore = supportSession.canonicalDraft();
		switch supportSession.mutate({
			baseRevision: supportSession.revision(),
			mutation: ApplyBatch([
				PutFlowVariable({id: id("counter.cards"), scope: Map, initial: Counter(0)}),
				PutFlowSequence({id: id("sequence.cards"), parameters: [], actions: []})
			])
		}) {
			case MutationApplied([Rule, Rule], changes, TerrainUnchanged, 1, 1, 0):
				require(changes.length == 2, "flow-definition transaction lost its variable or sequence observation");
			case _:
				throw "typed flow-definition transaction did not commit atomically";
		}
		final supportAfter = supportSession.canonicalDraft();
		require(supportAfter.compare(supportBefore) != 0, "flow-definition commands did not change canonical bytes");
		expectHistory(supportSession.undo(), Transaction, "undo flow-definition transaction");
		require(supportSession.canonicalDraft().compare(supportBefore) == 0, "flow-definition undo did not restore exact bytes");
		expectHistory(supportSession.redo(), Transaction, "redo flow-definition transaction");
		require(supportSession.canonicalDraft().compare(supportAfter) == 0, "flow-definition redo did not restore exact bytes");

		final supportDraft = switch supportSession.query(InspectDraft) {
			case DraftObserved(_, draft): draft;
			case other: throw 'flow-definition draft query failed: $other';
		};
		final generatedFlag = nextFlowVariable(Flag(false), supportDraft.flow.variables);
		require(generatedFlag.id.text() == "editor.variable.flag.n1" && generatedFlag.scope == Map,
			"visual variable creation did not use a collision-free map-scoped identity");
		final generatedFlagAgain = nextFlowVariable(Flag(false), supportDraft.flow.variables.concat([generatedFlag]));
		require(generatedFlagAgain.id.text() == "editor.variable.flag.n2", "visual variable creation replaced an existing generated identity");
		final generatedSequence = nextFlowSequence(supportDraft.flow.sequences);
		require(generatedSequence.id.text() == "editor.sequence.n1"
			&& generatedSequence.parameters.length == 0
			&& generatedSequence.actions.length == 0,
			"visual sequence creation did not start with one empty canonical declaration");
		final stateChoices = [content("caxecraft:idle"), content("caxecraft:active")];
		final kindCounter = editFlowVariable(generatedFlag, NextVariableKind, supportDraft.flow.sequences, stateChoices);
		switch kindCounter.initial {
			case Counter(0):
			case _:
				throw "visual variable kind did not advance from flag to counter";
		}
		final kindState = editFlowVariable(kindCounter, NextVariableKind, supportDraft.flow.sequences, stateChoices);
		switch kindState.initial {
			case State(value):
				require(value.text() == "caxecraft:idle", "visual state variable did not use the shared registry order");
			case _:
				throw "visual variable kind did not advance from counter to state";
		}
		final nextState = editFlowVariable(kindState, NextVariableValue, supportDraft.flow.sequences, stateChoices);
		switch nextState.initial {
			case State(value):
				require(value.text() == "caxecraft:active", "visual state value did not advance through shared registry IDs");
			case _:
				throw "visual state value changed its kind";
		}
		final localVariable = editFlowVariable(editFlowVariable(editFlowVariable(generatedFlag, NextVariableScope, supportDraft.flow.sequences, stateChoices),
			NextVariableScope, supportDraft.flow.sequences, stateChoices),
			NextVariableScope, supportDraft.flow.sequences, stateChoices);
		switch localVariable.scope {
			case Local(sequence):
				require(sequence.text() == "sequence.cards", "visual local scope did not choose the canonical sequence");
			case _:
				throw "visual variable scope did not reach a local sequence";
		}
		final parameter = nextFlowParameter(generatedSequence, supportDraft.flow.variables);
		require(parameter.id.text() == "editor.parameter.n1", "visual sequence parameter did not use a collision-free identity");
		final sequenceWithParameter = switch editFlowSequence(generatedSequence, InsertSequenceParameter(0, parameter)) {
			case FlowSequenceAuthored(value): value;
			case _: throw "visual sequence did not add a typed parameter";
		};
		final sequenceWithAction = switch editFlowSequence(sequenceWithParameter, InsertSequenceDo(0, SetFlag(parameter.id, true))) {
			case FlowSequenceAuthored(value): value;
			case _: throw "visual sequence did not add an ordered action";
		};
		require(sequenceWithAction.parameters.length == 1
			&& sequenceWithAction.actions.length == 1, "visual sequence authoring lost its parameter or action");
		final selfSafeChoices = actionCardChoices(supportDraft, id("sequence.cards"), {
			blocks: [STONE],
			items: [],
			states: stateChoices,
			effects: [],
			signals: []
		}, false, id("sequence.cards"));
		for (choice in selfSafeChoices)
			switch choice {
				case ReadyActionChoice(descriptor, _) if (descriptor.id.text() == "schedule" || descriptor.id.text() == "call"):
					throw "visual sequence palette admitted an immediate self-reference";
				case _:
			}
		final signatureSequence = id("sequence.cards");
		final signatureBefore = id("parameter.before");
		final signatureAfter = id("parameter.after");
		expectApplied(supportSession.apply(EditFlowSequenceParameter(signatureSequence, InsertFlowParameter(0, {id: signatureBefore, initial: Flag(false)}))),
			Rule, "insert visual sequence parameter");
		expectApplied(supportSession.apply(PutFlowSequence({
			id: signatureSequence,
			parameters: [{id: signatureBefore, initial: Flag(false)}],
			actions: [SetFlag(signatureBefore, true)]
		})), Rule, "reference visual sequence parameter");
		expectApplied(supportSession.apply(PutRule({
			id: id("rule.signature"),
			priority: 0,
			repeat: Once,
			event: StateChanged(id("counter.cards")),
			predicate: Always,
			actions: [CallSequence(signatureSequence, [Value(Flag(false))])]
		})), Rule, "call visual sequence parameter");
		expectApplied(supportSession.apply(EditFlowSequenceParameter(signatureSequence, ReplaceFlowParameter(0, {id: signatureAfter, initial: Flag(true)}))),
			Rule, "rename visual sequence parameter");
		var reboundDraft = switch supportSession.query(InspectDraft) {
			case DraftObserved(_, draft): draft;
			case other: throw 'rebound signature draft query failed: $other';
		};
		switch reboundDraft.flow.sequences[0].actions[0] {
			case SetFlag(parameter, true):
				require(parameter.text() == signatureAfter.text(), "parameter rename left its sequence body stale");
			case _:
				throw "parameter rename changed its sequence action shape";
		}
		switch reboundDraft.flow.rules[0].actions[0] {
			case CallSequence(sequence, [Value(Flag(false))]):
				require(sequence.text() == signatureSequence.text(), "parameter rename changed its caller target");
			case _:
				throw "parameter rename did not preserve a compatible caller argument";
		}
		switch supportSession.apply(EditFlowSequenceParameter(signatureSequence, ReplaceFlowParameter(0, {id: signatureAfter, initial: Counter(2)}))) {
			case EditRejected(FlowParameterInUse(parameter)):
				require(parameter.text() == signatureAfter.text(), "in-use parameter rejection named the wrong input");
			case other:
				throw 'parameter kind change did not protect its sequence body: $other';
		}
		expectApplied(supportSession.apply(PutFlowSequence({
			id: signatureSequence,
			parameters: [{id: signatureAfter, initial: Flag(true)}],
			actions: []
		})), Rule, "clear visual sequence parameter use");
		expectApplied(supportSession.apply(EditFlowSequenceParameter(signatureSequence, ReplaceFlowParameter(0, {id: signatureAfter, initial: Counter(2)}))),
			Rule, "change unreferenced visual parameter kind");
		reboundDraft = switch supportSession.query(InspectDraft) {
			case DraftObserved(_, draft): draft;
			case other: throw 'type-rebound signature draft query failed: $other';
		};
		switch reboundDraft.flow.rules[0].actions[0] {
			case CallSequence(_, [Value(Counter(2))]):
			case _:
				throw "parameter kind change did not install its typed default in the caller";
		}
		expectApplied(supportSession.apply(EditFlowSequenceParameter(signatureSequence, RemoveFlowParameter(0))), Rule,
			"remove unreferenced visual sequence parameter");
		reboundDraft = switch supportSession.query(InspectDraft) {
			case DraftObserved(_, draft): draft;
			case other: throw 'removed signature draft query failed: $other';
		};
		switch reboundDraft.flow.rules[0].actions[0] {
			case CallSequence(_, []):
			case _:
				throw "parameter removal did not remove the matching caller argument";
		}
		expectApplied(supportSession.apply(RemoveRule(id("rule.signature"))), Rule, "remove visual signature caller");

		final renameVariableRule = id("rule.rename.variable");
		expectApplied(supportSession.apply(PutRule({
			id: renameVariableRule,
			priority: 0,
			repeat: Once,
			event: StateChanged(id("counter.cards")),
			predicate: CounterCompare(id("counter.cards"), GreaterOrEqual, 0),
			actions: [
				ChooseSeeded(id("counter.cards"), [
					{
						weight: 1,
						actions: [SetCounter(id("counter.cards"), 4)]
					}
				])
			]
		})), Rule, "add variable-rename references");
		final variableBeforeRenameBytes = supportSession.canonicalDraft();
		expectApplied(supportSession.apply(RenameFlowVariable(id("counter.cards"), id("counter.renamed"))), Rule, "rename visual Flow variable");
		final variableAfterRenameBytes = supportSession.canonicalDraft();
		var renamedVariableRule:Null<FlowRule> = null;
		var renamedVariableDraft = switch supportSession.query(InspectDraft) {
			case DraftObserved(_, draft): draft;
			case other: throw 'renamed variable draft query failed: $other';
		};
		require(renamedVariableDraft.flow.variables[0].id.text() == "counter.renamed", "variable rename left its declaration stale");
		for (rule in renamedVariableDraft.flow.rules)
			if (rule.id.text() == renameVariableRule.text())
				renamedVariableRule = rule;
		if (renamedVariableRule == null)
			throw "variable rename lost its owning rule";
		switch renamedVariableRule.event {
			case StateChanged(variable):
				require(variable.text() == "counter.renamed", "variable rename left its event stale");
			case _:
				throw "variable rename changed its event shape";
		}
		switch renamedVariableRule.predicate {
			case CounterCompare(variable, GreaterOrEqual, 0):
				require(variable.text() == "counter.renamed", "variable rename left its predicate stale");
			case _:
				throw "variable rename changed its predicate shape";
		}
		switch renamedVariableRule.actions[0] {
			case ChooseSeeded(seed, [{weight: 1, actions: [SetCounter(variable, 4)]}]):
				require(seed.text() == "counter.renamed" && variable.text() == "counter.renamed", "variable rename left a nested action reference stale");
			case _:
				throw "variable rename changed its nested action shape";
		}
		expectHistory(supportSession.undo(), Rule, "undo visual Flow variable rename");
		require(supportSession.canonicalDraft().compare(variableBeforeRenameBytes) == 0, "variable rename undo did not restore exact bytes");
		expectHistory(supportSession.redo(), Rule, "redo visual Flow variable rename");
		require(supportSession.canonicalDraft().compare(variableAfterRenameBytes) == 0, "variable rename redo did not restore exact bytes");
		switch supportSession.apply(RenameFlowVariable(id("counter.renamed"), id("Invalid.Name"))) {
			case EditRejected(InvalidFlowDefinitionName(value)):
				require(value.text() == "Invalid.Name", "invalid variable rename reported the wrong identity");
			case other:
				throw 'visual variable rename admitted an invalid identity: $other';
		}
		expectApplied(supportSession.apply(PutFlowVariable({id: id("counter.other"), scope: Map, initial: Counter(0)})), Rule, "add variable rename collision");
		switch supportSession.apply(RenameFlowVariable(id("counter.renamed"), id("counter.other"))) {
			case EditRejected(DuplicateFlowDefinition(value)):
				require(value.text() == "counter.other", "duplicate variable rename reported the wrong identity");
			case other:
				throw 'visual variable rename admitted a duplicate identity: $other';
		}
		expectApplied(supportSession.apply(RemoveFlowVariable(id("counter.other"))), Rule, "remove variable rename collision");
		expectApplied(supportSession.apply(RenameFlowVariable(id("counter.renamed"), id("counter.cards"))), Rule, "restore visual Flow variable ID");
		expectApplied(supportSession.apply(RemoveRule(renameVariableRule)), Rule, "remove variable-rename references");

		expectApplied(supportSession.apply(PutFlowVariable({id: id("counter.cards"), scope: Local(id("sequence.cards")), initial: Counter(0)})), Rule,
			"make flow variable sequence-local");
		expectApplied(supportSession.apply(PutFlowSequence({
			id: id("sequence.caller"),
			parameters: [],
			actions: [Schedule(id("timer.rename"), 2, id("sequence.cards"), [])]
		})), Rule, "add sequence-rename caller");
		expectApplied(supportSession.apply(PutRule({
			id: id("rule.rename.sequence"),
			priority: 0,
			repeat: Once,
			event: StateChanged(id("counter.cards")),
			predicate: Always,
			actions: [CallSequence(id("sequence.cards"), [])]
		})), Rule, "add sequence-rename rule caller");
		expectApplied(supportSession.apply(RenameFlowSequence(id("sequence.cards"), id("sequence.renamed"))), Rule, "rename visual Flow sequence");
		final renamedSequenceDraft = switch supportSession.query(InspectDraft) {
			case DraftObserved(_, draft): draft;
			case other: throw 'renamed sequence draft query failed: $other';
		};
		switch renamedSequenceDraft.flow.variables[0].scope {
			case Local(sequence):
				require(sequence.text() == "sequence.renamed", "sequence rename left a local scope stale");
			case _:
				throw "sequence rename changed its local variable scope";
		}
		var sawRenamedDeclaration = false;
		var sawRenamedSchedule = false;
		for (sequence in renamedSequenceDraft.flow.sequences) {
			if (sequence.id.text() == "sequence.renamed")
				sawRenamedDeclaration = true;
			if (sequence.id.text() == "sequence.caller")
				switch sequence.actions[0] {
					case Schedule(_, 2, target, []):
						sawRenamedSchedule = target.text() == "sequence.renamed";
					case _:
				}
		}
		require(sawRenamedDeclaration && sawRenamedSchedule, "sequence rename left its declaration or schedule stale");
		for (rule in renamedSequenceDraft.flow.rules)
			if (rule.id.text() == "rule.rename.sequence")
				switch rule.actions[0] {
					case CallSequence(target, []):
						require(target.text() == "sequence.renamed", "sequence rename left a rule caller stale");
					case _:
						throw "sequence rename changed its rule caller shape";
				}
		switch supportSession.apply(RenameFlowSequence(id("sequence.renamed"), id("sequence.caller"))) {
			case EditRejected(DuplicateFlowDefinition(value)):
				require(value.text() == "sequence.caller", "duplicate sequence rename reported the wrong identity");
			case other:
				throw 'visual sequence rename admitted a duplicate identity: $other';
		}
		expectApplied(supportSession.apply(RenameFlowSequence(id("sequence.renamed"), id("sequence.cards"))), Rule, "restore visual Flow sequence ID");
		expectApplied(supportSession.apply(RemoveRule(id("rule.rename.sequence"))), Rule, "remove sequence-rename rule caller");
		expectApplied(supportSession.apply(RemoveFlowSequence(id("sequence.caller"))), Rule, "remove sequence-rename caller");
		switch supportSession.apply(RemoveFlowSequence(id("sequence.cards"))) {
			case EditRejected(FlowDefinitionInUse(id)):
				require(id.text() == "sequence.cards", "referenced sequence deletion named the wrong declaration");
			case other:
				throw 'visual sequence deletion did not fail closed while referenced: $other';
		}
		switch supportSession.mutate({
			baseRevision: supportSession.revision(),
			mutation: ApplyBatch([
				RemoveFlowVariable(id("counter.cards")),
				RemoveFlowSequence(id("sequence.cards"))
			])
		}) {
			case MutationApplied([Rule, Rule], changes, TerrainUnchanged, _, _, _):
				require(changes.length == 2, "atomic flow-definition deletion lost one semantic identity");
			case other:
				throw 'unreferenced flow definitions did not delete atomically: $other';
		}

		final scenario = flowCardLibraryScenario();
		final contentChoices:EditorFlowContentChoices = {
			blocks: [STONE],
			items: [content("caxecraft:item")],
			states: [content("caxecraft:idle")],
			effects: [content("caxecraft:spark")],
			signals: []
		};
		final noContent:EditorFlowContentChoices = {
			blocks: [],
			items: [],
			states: [],
			effects: [],
			signals: []
		};
		final beforeBrowsing = supportSession.canonicalDraft();
		final browsedDraft = switch supportSession.query(InspectDraft) {
			case DraftObserved(_, draft): draft;
			case other: throw 'choice preview could not read the draft: $other';
		};
		var missingCheckpoint = false;
		var missingStates = false;
		for (choice in actionCardChoices(browsedDraft, id("rule.library"), noContent))
			switch choice {
				case UnavailableActionChoice(descriptor, MissingCheckpointReference):
					missingCheckpoint = descriptor.id.text() == "checkpoint";
				case UnavailableActionChoice(descriptor, MissingStateContent):
					missingStates = descriptor.id.text() == "set-state";
				case _:
			}
		require(missingCheckpoint && missingStates, "a missing checkpoint or a pack without states suggested an unavailable editor command");
		var noCrossing = false;
		for (choice in predicateCardChoices(browsedDraft, TimerExpired(id("timer.test")), contentChoices))
			switch choice {
				case UnavailablePredicateChoice(_, EventHasNoSweptContext):
					noCrossing = true;
				case _:
			}
		require(noCrossing
			&& beforeBrowsing.compare(supportSession.canonicalDraft()) == 0, "browsing choices changed the draft or lost the crossing reason");
		final events = eventCardChoices(scenario, contentChoices);
		final predicates = predicateCardChoices(scenario, EnterZone(id("zone.library")), contentChoices);
		final actions = actionCardChoices(scenario, id("rule.library"), contentChoices);
		final expectedEvents = [
			"enter-zone",
			"leave-zone",
			"interact",
			"block-changed",
			"use-item",
			"collect-item",
			"entity-defeated",
			"signal",
			"timer",
			"objective-changed",
			"state-changed",
			"level-entered",
			"campaign-exit-requested"
		];
		final expectedPredicates = [
			"always",
			"all",
			"any",
			"not",
			"flag",
			"counter",
			"state",
			"object-state",
			"inventory",
			"objective",
			"near",
			"mode",
			"event-actor",
			"event-swept"
		];
		final expectedActions = [
			"dialogue",
			"journal",
			"set-flag",
			"set-counter",
			"add-counter",
			"set-state",
			"give-item",
			"take-item",
			"spawn",
			"despawn",
			"set-object-state",
			"checkpoint",
			"objective",
			"effect",
			"campaign-exit",
			"signal",
			"schedule",
			"call",
			"choose"
		];
		require(events.length == expectedEvents.length, "event card library lost or duplicated a registry entry");
		for (index in 0...events.length)
			switch events[index] {
				case ReadyEventChoice(descriptor, value):
					require(descriptor.id.text() == expectedEvents[index], "event card order drifted from the shared registry");
					checkPlayableLibraryRule(scenario, value, Always, scenario.flow.rules[0].actions, 'event ${descriptor.id.text()}');
				case UnavailableEventChoice(descriptor, MissingSignalContent):
					require(descriptor.id.text() == "signal" && expectedEvents[index] == "signal",
						"only the pack-reserved signal event should be visibly unavailable");
				case UnavailableEventChoice(descriptor, _):
					throw 'rich event card ${descriptor.id.text()} was unexpectedly unavailable';
			}
		require(predicates.length == expectedPredicates.length, "predicate card library lost or duplicated a registry entry");
		for (index in 0...predicates.length)
			switch predicates[index] {
				case ReadyPredicateChoice(descriptor, value):
					require(descriptor.id.text() == expectedPredicates[index], "predicate card order drifted from the shared registry");
					checkPlayableLibraryRule(scenario, EnterZone(id("zone.library")), value, scenario.flow.rules[0].actions,
						'predicate ${descriptor.id.text()}');
				case UnavailablePredicateChoice(descriptor, _):
					throw 'rich predicate card ${descriptor.id.text()} was unexpectedly unavailable';
			}
		require(actions.length == expectedActions.length, "action card library lost or duplicated a registry entry");
		for (index in 0...actions.length)
			switch actions[index] {
				case ReadyActionChoice(descriptor, value):
					require(descriptor.id.text() == expectedActions[index], "action card order drifted from the shared registry");
					final ordered = scenario.flow.rules[0].actions.copy();
					ordered.push(value);
					checkPlayableLibraryRule(scenario, EnterZone(id("zone.library")), Always, ordered, 'action ${descriptor.id.text()}');
					if (descriptor.id.text() == "choose")
						switch value {
							case ChooseSeeded(_, choices):
								require(choices.length == 1 && choices[0].actions.length == 1,
									"nested choice card flattened or omitted its ordered child action");
							case _:
								throw "choose descriptor did not create a nested typed action";
						}
				case UnavailableActionChoice(descriptor, MissingSignalContent):
					require(descriptor.id.text() == "signal" && expectedActions[index] == "signal",
						"only the pack-reserved signal action should be visibly unavailable");
				case UnavailableActionChoice(descriptor, _):
					throw 'rich action card ${descriptor.id.text()} was unexpectedly unavailable';
			}

		final nestedActions = actionCardChoices(scenario, id("rule.library"), contentChoices, true);
		switch nestedActions[nestedActions.length - 1] {
			case UnavailableActionChoice(descriptor, NestedChoiceNotAllowed):
				require(descriptor.id.text() == "choose", "nested action palette hid or moved the forbidden nested choice");
			case UnavailableActionChoice(_, _):
				throw "the editor did not explain the nested choice restriction";
			case ReadyActionChoice(_, _):
				throw "nested action palette admitted a choice inside a choice";
		}

		final reboundSequence = authoredRule(applyFlowDocumentPick(scenario.flow.rules[0], DoCardAddress(0), 1, id("sequence.alternate"),
			SequenceFlowReference, scenario),
			"replace sequence document reference");
		switch reboundSequence.actions[0] {
			case Schedule(_, _, sequence, [Value(Flag(true)), Value(State(state))]):
				require(sequence.text() == "sequence.alternate" && state.text() == "caxecraft:idle",
					"sequence document pick did not use the selected schema defaults");
			case _:
				throw "sequence document pick retained arguments from the previous schema";
		}

		final nestedRule:FlowRule = {
			id: id("rule.nested-library"),
			priority: 7,
			repeat: Cooldown(4),
			event: EnterZone(id("zone.library")),
			predicate: All([Not(Always)]),
			actions: [
				ChooseSeeded(id("counter.library"), [
					{
						weight: 3,
						actions: [Spawn(PLAYER)]
					}
				])
			]
		};
		final nestedRuleProjection = projectFlowRules([nestedRule])[0];
		require(nestedRuleProjection.priority == 7, "advanced rule row hid canonical priority");
		switch nestedRuleProjection.repeat {
			case Cooldown(4):
			case _:
				throw "advanced rule row hid canonical repeat timing";
		}
		final nestedProjection = nestedRuleProjection.nestedCards;
		require(nestedProjection.length == 3, "compound cards did not expose every nested predicate and weighted action");
		switch nestedProjection[0] {
			case NestedIfFlowCard(path, 1, descriptor, _, _):
				require(path.length == 1 && path[0] == 0 && descriptor.id.text() == "not", "nested predicate row lost its depth-first typed address");
			case _:
				throw "first nested row was not the NOT child";
		}
		switch nestedProjection[2] {
			case NestedDoFlowCard(0, 0, 0, 3, 1, descriptor, _, _):
				require(descriptor.id.text() == "spawn", "weighted branch row lost its action descriptor");
			case _:
				throw "weighted action did not retain its branch and order address";
		}
		final nestedPredicateEdited = authoredRule(editFlowCard(nestedRule, ReplaceNestedIf([0, 0], ModeIs(Creative))), "replace nested IF card");
		switch nestedPredicateEdited.predicate {
			case All([Not(ModeIs(Creative))]):
			case _:
				throw "nested predicate edit flattened its parent cards";
		}
		final nestedActionEdited = authoredRule(editFlowCard(nestedPredicateEdited, ReplaceNestedChoiceDo(0, 0, 0, Despawn(PLAYER))), "replace nested DO card");
		switch nestedActionEdited.actions[0] {
			case ChooseSeeded(_, [{weight: 3, actions: [Despawn(id)]}]):
				require(id.text() == PLAYER.text(), "nested action edit changed its selected object");
			case _:
				throw "nested action edit flattened its weighted branch";
		}
		final objectLinkedProjection = projectFlowRules([nestedRule])[0];
		require(flowRuleReferencesObject(objectLinkedProjection, PLAYER), "selected object could not discover a nested action that references it");
		require(flowRuleReferencesObject(objectLinkedProjection, id("zone.library")), "selected trigger could not discover its source rule");
		require(!flowRuleReferencesObject(objectLinkedProjection, id("checkpoint.library")), "unrelated object discovered another object's Flow cards");
	}

	/** Validate one card candidate through the same gate that opens playable drafts. */
	static function checkPlayableLibraryRule(source:Scenario, event:FlowEvent, predicate:FlowPredicate, actions:Array<FlowAction>, label:String):Void {
		final rule:FlowRule = {
			id: id("rule.library"),
			priority: 0,
			repeat: Once,
			event: event,
			predicate: predicate,
			actions: actions
		};
		final candidate = withFlowRules(source, [rule]);
		switch EditorSession.open(candidate, new Registry(), defaultEditorSettings()) {
			case EditorOpened(_):
			case EditorOpenRejected(error):
				throw '$label card did not form a playable rule: $error';
		}
	}

	/** Build a rich synthetic document without teaching production code its facts. */
	static function flowCardLibraryScenario():Scenario {
		final source = baseScenario();
		return {
			formatVersion: source.formatVersion,
			requiredFeatures: source.requiredFeatures,
			optionalFeatures: source.optionalFeatures,
			id: source.id,
			assetPack: source.assetPack,
			messages: source.messages,
			title: source.title,
			mode: source.mode,
			environment: source.environment,
			world: source.world,
			objects: source.objects.concat([
				{
					id: id("zone.library"),
					tags: [],
					placement: TriggerZone({origin: {x: 0, y: 0, z: 0}, size: {width: 1, height: 1, depth: 1}})
				},
				{id: id("entity.library"), tags: [], placement: Entity(content("caxecraft:entity"), transform(0, 0, 0))},
				{id: id("checkpoint.library"), tags: [], placement: Checkpoint(transform(0, 0, 0))},
				{
					id: id("mechanism.library"),
					tags: [],
					placement: StatefulObject(content("caxecraft:mechanism"), content("caxecraft:idle"), transform(0, 0, 0))
				}
			]),
			story: {
				speakerNames: [],
				dialogues: [{id: id("dialogue.library"), lines: [{speaker: null, text: Literal("Hello")}]}],
				journal: [
					{id: id("journal.library"), title: Literal("Clue"), body: Literal("Look nearby")}
				],
				objectives: [
					{
						id: id("objective.library"),
						title: Literal("Try cards"),
						body: Literal("Open the library"),
						initialState: Active
					}
				],
				routes: []
			},
			flow: {
				variables: [
					{id: id("flag.library"), scope: Map, initial: Flag(false)},
					{id: id("counter.library"), scope: Map, initial: Counter(0)},
					{id: id("state.library"), scope: Map, initial: State(content("caxecraft:idle"))}
				],
				sequences: [
					{
						id: id("sequence.library"),
						parameters: [{id: id("parameter.library"), initial: Counter(0)}],
						actions: []
					},
					{
						id: id("sequence.alternate"),
						parameters: [
							{id: id("parameter.alternate.flag"), initial: Flag(true)},
							{id: id("parameter.alternate.state"), initial: State(content("caxecraft:idle"))}
						],
						actions: []
					}
				],
				rules: [
					{
						id: id("rule.library"),
						priority: 0,
						repeat: Once,
						event: EnterZone(id("zone.library")),
						predicate: Always,
						actions: [
							Schedule(id("timer.library"), 1, id("sequence.library"), [Value(Counter(0))]),
							RequestCampaignExit(id("exit.library"))
						]
					}
				]
			},
			extensions: source.extensions
		};
	}

	/** Replace only the rule array while retaining all rich document references. */
	static function withFlowRules(source:Scenario, rules:Array<FlowRule>):Scenario
		return {
			formatVersion: source.formatVersion,
			requiredFeatures: source.requiredFeatures,
			optionalFeatures: source.optionalFeatures,
			id: source.id,
			assetPack: source.assetPack,
			messages: source.messages,
			title: source.title,
			mode: source.mode,
			environment: source.environment,
			world: source.world,
			objects: source.objects,
			story: source.story,
			flow: {
				variables: source.flow.variables,
				sequences: source.flow.sequences,
				rules: rules
			},
			extensions: source.extensions
		};

	/** Keep scenario failures linked to data-owned messages and exact arguments. */
	static function checkLocalizedScenarioDiagnostics():Void {
		final stale = scenarioDiagnosticMessage({
			coordinate: {line: 21, column: 5, record: 8},
			kind: ScenarioDiagnosticKind.UnresolvedReference(id("object.gone"))
		});
		require(stale.message.text() == "scenario.diagnostic.stale-reference"
			&& stale.arguments.length == 3
			&& stale.arguments[0] == "object.gone"
			&& stale.arguments[1] == "21"
			&& stale.arguments[2] == "5",
			"stale-reference diagnostic lost its key, reference, or coordinate arguments");
		final cycle = scenarioDiagnosticMessage({coordinate: {line: 9, column: 1, record: 3}, kind: ScenarioDiagnosticKind.RuleCycle(id("sequence.loop"))});
		require(cycle.message.text() == "scenario.diagnostic.rule-cycle"
			&& cycle.arguments.length == 3
			&& cycle.arguments[0] == "sequence.loop",
			"sequence-cycle diagnostic lost its stable data-catalog request");
	}

	/** Prove `PutRule` recursively detaches every caller-owned CaxeFlow array. */
	static function checkRuleInputIsolation():Void {
		final session = open(defaultEditorSettings());
		final children:Array<FlowPredicate> = [Always];
		final branchActions:Array<FlowAction> = [Spawn(PLAYER)];
		final choices = [{weight: 1, actions: branchActions}];
		final ruleId = id("rule.input-isolation");
		expectApplied(session.apply(PutRule({
			id: ruleId,
			priority: 0,
			repeat: Repeat,
			event: Interact(PLAYER),
			predicate: All(children),
			actions: [ChooseSeeded(id("seed.input-isolation"), choices)]
		})), Rule, "put nested rule");
		children.push(EventActorIs(PLAYER));
		branchActions.push(Despawn(PLAYER));
		choices.push({weight: 2, actions: [EmitSignal(content("caxecraft:leaked"))]});
		expectApplied(session.apply(SetTitle(Literal("Alias check"))), DocumentMetadata, "edit after caller mutation");
		final draft = session.draftSnapshot();
		var found = false;
		for (rule in draft.flow.rules)
			if (rule.id.text() == ruleId.text()) {
				found = true;
				switch [rule.predicate, rule.actions[0]] {
					case [All(retainedChildren), ChooseSeeded(_, retainedChoices)]:
						require(retainedChildren.length == 1 && retainedChoices.length == 1 && retainedChoices[0].actions.length == 1,
							"accepted rule retained caller-owned predicate, choice, or action arrays");
					case _:
						throw "accepted nested rule changed constructor shape";
				}
			}
		require(found, "nested rule disappeared after the isolation check");
	}

	/** Names of all things in the order of the editor screen, where a new thing is the last one. */
	static function shownNames(session:EditorSession):Array<ScenarioId>
		return switch session.query(InspectPresentation) {
			case PresentationObserved(_, value): [for (object in value.objects) object.id];
			case _: throw "the editor returned another observation";
		};

	/** Names of all things in the order of a saved draft, which sorts them. */
	static function draftNames(session:EditorSession):Array<ScenarioId>
		return switch session.query(InspectDraft) {
			case DraftObserved(_, value): [for (object in value.objects) object.id];
			case _: throw "the editor returned another observation";
		};

	/** Find a thing again after Undo and Redo of its rename: place a trigger, name it, Undo, Redo. */
	static function checkRenamedChoice():Void {
		final session = open(defaultEditorSettings());
		final placed = id("editor.trigger.n1");
		final named = id("zone.mine");
		expectApplied(session.apply(PutObject({
			id: placed,
			tags: [],
			placement: TriggerZone({
				origin: {x: 0, y: 0, z: 0},
				size: {
					width: 1,
					height: 1,
					depth: 1
				}
			})
		})), Placement, "place a trigger");
		expectApplied(session.apply(RenameObject(placed, named)), Placement, "name the trigger");
		var before = shownNames(session);
		expectHistory(session.undo(), Placement, "undo the name");
		var found = renamedObject(named, before, draftNames(session));
		require(found != null && found.text() == placed.text(), "Undo of a name loses the thing");
		before = shownNames(session);
		expectHistory(session.redo(), Placement, "redo the name");
		found = renamedObject(placed, before, draftNames(session));
		require(found != null && found.text() == named.text(), "Redo of a name loses the thing");
		require(renamedObject(PLAYER, before, draftNames(session)) == null, "a thing that kept its name counts as renamed");
		before = shownNames(session);
		expectHistory(session.undo(), Placement, "undo the name again");
		expectHistory(session.undo(), Placement, "undo the trigger");
		require(renamedObject(named, before, draftNames(session)) == null, "a removed thing counts as renamed");
	}

	/** Prove a canonical object name and all object-role links change atomically. */
	static function checkObjectRename():Void {
		final session = open(defaultEditorSettings());
		final renamed = id("player.renamed");
		final ruleId = id("rule.rename");
		expectApplied(session.apply(PutObject({id: CHECKPOINT, tags: [], placement: Checkpoint(transform(1500, 0, 1500))})), Placement,
			"place rename collision object");
		expectApplied(session.apply(PutRule({
			id: ruleId,
			priority: 0,
			repeat: Repeat,
			event: Interact(PLAYER),
			predicate: All([EventActorIs(PLAYER), NearObject(PLAYER, PLAYER, 2000)]),
			actions: [
				GiveItem(PLAYER, content("caxecraft:stone"), 1),
				Spawn(PLAYER),
				PlayEffect(content("caxecraft:rename"), PLAYER),
				ChooseSeeded(id("seed.rename"), [
					{
						weight: 1,
						actions: [Despawn(PLAYER)]
					}
				])
			]
		})), Rule, "place rename reference rule");
		final before = session.canonicalDraft();
		expectApplied(session.apply(RenameObject(PLAYER, renamed)), Placement, "rename object");
		final after = session.canonicalDraft();
		require(after.compare(before) != 0, "object rename did not change canonical bytes");
		final draft = session.draftSnapshot();
		var foundObject = false;
		var foundRule = false;
		for (object in draft.objects)
			if (object.id.text() == renamed.text())
				foundObject = true;
		for (rule in draft.flow.rules)
			if (rule.id.text() == ruleId.text()) {
				foundRule = true;
				switch [
					rule.event,
					rule.predicate,
					rule.actions[0],
					rule.actions[1],
					rule.actions[2],
					rule.actions[3]
				] {
					case [
						Interact(eventObject),
						All([EventActorIs(eventActor), NearObject(nearActor, nearObject, _)]),
						GiveItem(owner, _, _),
						Spawn(spawned),
						PlayEffect(_, effectObject),
						ChooseSeeded(_, [
							{
								actions: [Despawn(hidden)]
							}
						])
					]:
						require(eventObject.text() == renamed.text()
							&& eventActor.text() == renamed.text()
							&& nearActor.text() == renamed.text()
							&& nearObject.text() == renamed.text()
							&& owner.text() == renamed.text()
							&& spawned.text() == renamed.text()
							&& effectObject != null
							&& effectObject.text() == renamed.text()
							&& hidden.text() == renamed.text(),
							"object rename left a stale event, predicate, action, or nested choice reference");
					case _:
						throw "object rename changed the CaxeFlow constructor shape";
				}
			}
		require(foundObject && foundRule, "object rename lost the placement or connected rule");
		final accepted = session.canonicalDraft();
		expectRejected(session.apply(RenameObject(renamed, new ScenarioId("Not Valid"))), error -> switch error {
			case InvalidObjectName(_): true;
			case _: false;
		}, "reject invalid object name");
		expectRejected(session.apply(RenameObject(renamed, CHECKPOINT)), error -> switch error {
			case DuplicateObject(id): id.text() == CHECKPOINT.text();
			case _: false;
		}, "reject duplicate object name");
		require(session.canonicalDraft().compare(accepted) == 0, "rejected object name changed canonical bytes");
		expectHistory(session.undo(), Placement, "undo object rename");
		require(session.canonicalDraft().compare(before) == 0, "object rename undo changed unrelated bytes");
		expectHistory(session.redo(), Placement, "redo object rename");
		require(session.canonicalDraft().compare(after) == 0, "object rename redo did not restore exact bytes");
	}

	/**
		A speaker without an object survives every ordinary edit of its level.

		Its record belongs to the story, so an edit of a placed object must not drop
		it. An object cannot take the ID of such a speaker, because a later rename of
		that object would then rename the speaker as well.
	**/
	static function checkUnseenSpeakerEditing():Void {
		final voice = id("voice.friend");
		final portrait = content("caxecraft:ivvy");
		final session = switch EditorSession.open(withUnseenSpeaker(baseScenario(), voice, portrait), new Registry(), defaultEditorSettings()) {
			case EditorOpened(value): value;
			case EditorOpenRejected(error): throw 'unseen speaker did not open: $error';
		};
		final record = 'speaker voice.friend name literal "Far Friend" portrait caxecraft:ivvy\n';
		expectApplied(session.apply(SetTitle(Literal("Voices"))), DocumentMetadata, "edit beside an unseen speaker");
		expectApplied(session.apply(PutObject({id: CHECKPOINT, tags: [], placement: Checkpoint(transform(500, 0, 500))})), Placement,
			"place an object beside an unseen speaker");
		final duplicate = duplicateObject(CHECKPOINT, session.draftSnapshot().objects);
		require(duplicate != null, "object beside an unseen speaker did not duplicate");
		if (duplicate != null)
			expectApplied(session.apply(duplicate.command), Placement, "duplicate an object beside an unseen speaker");
		expectApplied(session.apply(RenameObject(PLAYER, id("player.renamed"))), Placement, "rename an object beside an unseen speaker");
		final saved = expectValid(session, "level with an unseen speaker");
		require(saved.toString().indexOf(record) >= 0, "an ordinary edit lost the unseen speaker or its portrait");
		expectCodecRoundTrip(saved);
		expectRejected(session.apply(RenameObject(CHECKPOINT, voice)), error -> switch error {
			case DuplicateObject(taken): taken.text() == voice.text();
			case _: false;
		}, "reject the name of an unseen speaker");
		require(session.canonicalDraft().compare(saved) == 0, "rejected speaker name changed canonical bytes");
		checkReplacedSpeaker();
	}

	/**
		A named character can leave its level and return under the same ID.

		Its name record goes with it, and the diagnostic asks for the speaker of the talk
		that is left. The new object must be able to take the old ID.
	**/
	static function checkReplacedSpeaker():Void {
		final session = switch EditorSession.open(withUnseenSpeaker(baseScenario(), IVVY, null), new Registry(), defaultEditorSettings()) {
			case EditorOpened(value): value;
			case EditorOpenRejected(error): throw 'named speaker did not open: $error';
		};
		final dialogue = id("dialogue.unseen");
		final replacement = id("npc.replacement");
		expectApplied(session.apply(PutObject({id: IVVY, tags: [], placement: Npc(NPC, dialogue, transform(500, 0, 500))})), Placement,
			"place a named speaker");
		expectApplied(session.apply(RemoveObject(IVVY)), Placement, "remove a named speaker");
		requireValidationFailure(session, "talk without its character");
		expectApplied(session.apply(PutObject({id: replacement, tags: [], placement: Npc(NPC, dialogue, transform(500, 0, 500))})), Placement,
			"place a replacement speaker");
		expectApplied(session.apply(RenameObject(replacement, IVVY)), Placement, "give the replacement the ID of the removed speaker");
		expectCodecRoundTrip(expectValid(session, "level with a replaced speaker"));
	}

	/**
		A deleted object takes its name record with it, in one step of the history.

		The record of a voice without an object stays. A talk or a rule that still uses
		the deleted object is named at once, so that a creator need not find it at Save.
	**/
	static function checkNamedObjectDelete():Void {
		final sign = id("vault.sign");
		final voice = id("voice.friend");
		final mechanism = StatefulObject(content("caxecraft:mechanism"), content("caxecraft:idle"), transform(0, 0, 0));
		final base = withUnseenSpeaker(baseScenario(), voice, content("caxecraft:ivvy"));
		final session = switch EditorSession.open(withSpeakerNames(base, [
			{speaker: IVVY, name: Literal("Ivvy"), portrait: null},
			{speaker: sign, name: Literal("Flame"), portrait: null},
			base.story.speakerNames[0]
		]), new Registry(), defaultEditorSettings()) {
			case EditorOpened(value): value;
			case EditorOpenRejected(error): throw 'level with named objects did not open: $error';
		};
		expectApplied(session.apply(PutObject({id: IVVY, tags: [], placement: Npc(NPC, id("dialogue.unseen"), transform(500, 0, 500))})), Placement,
			"place a named character");
		expectApplied(session.apply(PutObject({id: sign, tags: [], placement: mechanism})), Placement, "place a named mechanism");
		for (named in [IVVY, sign]) {
			final before = expectValid(session, "level with named objects");
			require(before.toString().indexOf('speaker ${named.text()} ') >= 0, "the named object has no name record");
			require(deleteForUse(session, named).match(DeletedObjectUnused), 'the unused ${named.text()} counts as used');
			final after = expectValid(session, 'level after the delete of ${named.text()}').toString();
			require(after.indexOf(named.text()) < 0, 'the delete left a record of ${named.text()}');
			final other = named.text() == sign.text() ? IVVY : sign;
			require(after.indexOf('speaker ${other.text()} ') >= 0, "the delete took the name of another object");
			require(after.indexOf("speaker voice.friend ") >= 0, "the delete took the name of a voice without an object");
			expectHistory(session.undo(), Transaction, "undo the delete of a named object");
			require(session.canonicalDraft().compare(before) == 0, "one Undo did not bring back the object and its name");
		}
		// A thing can wrongly have the ID of a voice. Its delete repairs the level.
		expectApplied(session.apply(PutObject({id: voice, tags: [], placement: Checkpoint(transform(500, 0, 500))})), Placement,
			"place a thing with the ID of a voice");
		requireValidationFailure(session, "thing with the ID of a voice");
		require(deleteForUse(session, voice).match(DeletedObjectUnused), "a voice without its wrong object counts as deleted");
		require(expectValid(session, "level with only the voice").toString().indexOf("speaker voice.friend ") >= 0,
			"the delete of the wrong object took the voice");
		expectApplied(session.apply(PutRule({
			id: id("rule.sign"),
			priority: 1,
			repeat: Repeat,
			event: LevelEntered(id("level.start")),
			predicate: Always,
			actions: [SetObjectState(sign, content("caxecraft:idle"))]
		})), Rule, "use the mechanism in a rule");
		require(deleteForUse(session, sign).match(DeletedObjectInRule), "the delete hides that a rule still uses the mechanism");
		expectHistory(session.undo(), Transaction, "undo the delete of a used mechanism");
		// A condition can be the only place that names a thing, also deep inside other conditions.
		for (used in [
			{label: "near this thing", predicate: NearObject(PLAYER, sign, 2)},
			{label: "this thing is near", predicate: NearObject(sign, PLAYER, 2)},
			{label: "state of this thing", predicate: ObjectStateIs(sign, content("caxecraft:idle"))},
			{label: "bag of this thing", predicate: InventoryHas(sign, content("caxecraft:lantern"), NotEqual, 0)},
			{label: "nested condition", predicate: All([Always, Not(AnyOf([NearObject(PLAYER, sign, 2)]))])}
		]) {
			expectApplied(session.apply(PutRule({
				id: id("rule.sign"),
				priority: 1,
				repeat: Repeat,
				event: LevelEntered(id("level.start")),
				predicate: used.predicate,
				actions: [SetObjective(OBJECTIVE, Active)]
			})), Rule, 'use the mechanism in a condition: ${used.label}');
			require(deleteForUse(session, sign).match(DeletedObjectInRule), 'the delete hides a condition: ${used.label}');
			expectHistory(session.undo(), Transaction, 'undo the delete of a mechanism in a condition: ${used.label}');
		}
		expectApplied(session.apply(PutDialogue({id: id("dialogue.ivvy"), lines: [{speaker: IVVY, text: Literal("Hello!")}]})), Dialogue,
			"let the character speak");
		require(deleteForUse(session, IVVY).match(DeletedObjectInTalk), "the delete hides that a talk still uses the character");
	}

	/** Open the small translated level that has a player start and no words. */
	static function openTalkLevel():EditorSession
		return switch EditorSession.open(baseScenario(), new Registry(), defaultEditorSettings()) {
			case EditorOpened(value): value;
			case EditorOpenRejected(error): throw 'level for a talk did not open: $error';
		};

	/** Apply several commands as the editor screen does, in one step of the history. */
	static function applyPlan(session:EditorSession, commands:Array<EditorCommand>, label:String):Void
		switch session.mutate({baseRevision: session.revision(), mutation: ApplyBatch(commands)}) {
			case MutationApplied(_, _, _, _, _, _):
			case other:
				throw '$label failed: $other';
		}

	/** Place one character as the Things list does, and return its ID. */
	static function placeCharacter(session:EditorSession, sentence:String):ScenarioId {
		final draft = session.draftSnapshot();
		final recipe = new EditorObjectRecipe("npc-nia", "NIA", "NIA", EditorNpc(NPC));
		return switch objectRecipeTemplate(recipe, {x: 0, y: 0, z: 0}, {
			scenarioId: draft.id,
			worldSize: draft.world.size,
			objects: draft.objects,
			dialogueIds: [for (dialogue in draft.story.dialogues) dialogue.id],
			ruleIds: [for (rule in draft.flow.rules) rule.id],
			firstSentence: sentence
		}) {
			case ObjectTemplateReady(template):
				applyPlan(session, template.commands, "place a character");
				template.objectId;
			case ObjectTemplateRejected(error):
				throw 'a new character was refused: $error';
		};
	}

	/** Copy one thing as the editor screen does, and return the ID of the copy. */
	static function copyThing(session:EditorSession, source:ScenarioId):ScenarioId {
		final plan = duplicateObjectWithConnectedRules(source, session.draftSnapshot());
		if (plan == null)
			throw 'the copy of ${source.text()} has no plan';
		applyPlan(session, plan.commands, 'copy ${source.text()}');
		return plan.id;
	}

	/** Return the words that a character shows when the player talks to it. */
	static function wordsOf(session:EditorSession, character:ScenarioId):ScenarioDialogue {
		final talk = characterTalk(character, session.draftSnapshot());
		if (talk == null || talk.rules.length == 0)
			throw '${character.text()} does not speak';
		return talk.dialogue;
	}

	/** Change the words of a character as the Say page does. */
	static function say(session:EditorSession, character:ScenarioId, locale:LocaleId, edit:CharacterWordsEdit):Void {
		final commands = editCharacterWords(character, locale, edit, session.draftSnapshot());
		if (commands == null || commands.length == 0)
			throw 'no plan for the words of ${character.text()}';
		applyPlan(session, commands, 'words of ${character.text()}');
	}

	/** Compare the sentences of a character in one language. */
	static function requireWords(session:EditorSession, character:ScenarioId, locale:LocaleId, expected:String, claim:String):Void {
		final words = characterWords(character, locale, session.draftSnapshot());
		require(words != null && words.join("|") == expected, '$claim: ${words == null ? "no words" : words.join("|")}');
	}

	/** Prove that each change of a sentence is one step and touches only this character and language. */
	static function checkCharacterWords():Void {
		final session = openTalkLevel();
		final first = placeCharacter(session, "¡Hola!");
		final other = placeCharacter(session, "Hello!");
		final before = expectValid(session, "level before the words change");
		say(session, first, EN, ChangeSentence(0, "¿Dónde está el niño? “Aquí” \\ ñ"));
		say(session, first, EN, AddSentence(0, "Third"));
		say(session, first, EN, AddSentence(0, "Second"));
		requireWords(session, first, EN, "¿Dónde está el niño? “Aquí” \\ ñ|Second|Third", "sentences are not in their order");
		expectCodecRoundTrip(expectValid(session, "level with three sentences"));
		say(session, first, EN, RemoveSentence(1));
		requireWords(session, first, EN, "¿Dónde está el niño? “Aquí” \\ ñ|Third", "the wrong sentence went away");
		requireWords(session, other, EN, "Hello!", "another character changed");
		for (_ in 0...4)
			expectHistory(session.undo(), Transaction, "undo one change of the words");
		require(session.canonicalDraft().compare(before) == 0, "a change of the words is more than one step");
		final draft = session.draftSnapshot();
		require(editCharacterWords(first, EN, RemoveSentence(0), draft) == null, "the last sentence can go");
		require(editCharacterWords(first, EN, ChangeSentence(1, "x"), draft) == null
			&& editCharacterWords(PLAYER, EN, AddSentence(0, "x"), draft) == null,
			"a missing sentence or a thing without words can change");
		final same = editCharacterWords(first, EN, ChangeSentence(0, "¡Hola!"), draft);
		require(same != null && same.length == 0, "the same words are a change");
		checkSharedWords();
		checkTranslatedWords();
		checkRepeatedTexts();
		checkTalkRulesOfCopy();
		checkWordsOfRules();
		checkNewRules();
	}

	/** Apply a plan for new words, and return the rule as the level has it then. */
	static function addWords(session:EditorSession, plan:Null<EditorNewWordsPlan>, label:String):FlowRule {
		if (plan == null)
			throw '$label has no plan';
		applyPlan(session, plan.commands, label);
		for (rule in session.draftSnapshot().flow.rules)
			if (rule.id.text() == plan.rule.text())
				return rule;
		throw '$label made no rule';
	}

	/** Return who says the first sentence of one card. An empty text means nobody. */
	static function speakerOf(session:EditorSession, rule:FlowRule, action:Int):String {
		for (dialogue in session.draftSnapshot().story.dialogues)
			if (rule.actions[action].match(ShowDialogue(_)) && showsWords(rule.actions[action], dialogue.id, 1)) {
				final speaker = dialogue.lines[0].speaker;
				return speaker == null ? "" : speaker.text();
			}
		throw "a card shows no words";
	}

	/**
		Prove that a child makes only rules that work.

		A rule begins with something that the game does for this kind of thing. It is one
		step, it is valid at once, and a new talk belongs to its character.
	**/
	static function checkNewRules():Void {
		final session = openTalkLevel();
		final character = placeCharacter(session, "Hello!");
		final wheel = id("wheel");
		final zone = id("door");
		final thing = function(placement:ObjectPlacement):ScenarioObject return {id: wheel, tags: [], placement: placement};
		final place = transform(500, 0, 500);
		final machine = StatefulObject(content("caxecraft:wheel"), content("caxecraft:waiting"), place);
		require(newRuleStarts(thing(machine), true, false).length == 1 && newRuleStarts(thing(machine), false, false).length == 0,
			"a rule can begin with the use of something that nobody can use");
		final being = Entity(content("caxecraft:ivvy"), place);
		require(newRuleStarts(thing(being), false, true).length == 0 && newRuleStarts(thing(being), false, false).length == 1,
			"a rule can wait for the defeat of the friend");
		require(newRuleStarts(thing(PlayerSpawn(place)), false, false).length == 0, "a rule can begin with the start of the player");
		require(newRuleStarts(thing(Item(content("caxecraft:item"), 1, place)), false, false)[0].match(BeginsWith(ItemCollected(_))),
			"a rule about an item does not wait until I get it");

		// A pickup rule belongs to the item type. All copies show the same
		// saved rule, and deleting the last copy keeps it reachable elsewhere.
		final pickup = content("caxecraft:item");
		final items:Array<ScenarioObject> = [
			thing(Item(pickup, 1, place)),
			{id: id("another"), tags: [], placement: Item(pickup, 2, place)},
			{id: id("unrelated"), tags: [], placement: Item(content("caxecraft:stone"), 1, place)}
		];
		final shared = withRules(baseScenario(), [
			{
				id: id("rule.pickup"),
				priority: 0,
				repeat: Once,
				event: ItemCollected(pickup),
				predicate: Always,
				actions: [SetObjective(OBJECTIVE, Active)]
			}
		]);
		// Leave room for the placed stack, without consuming the ordinary kit.
		final tool:caxecraft.gameplay.ItemDefinition = {
			id: pickup,
			maximumStack: 1,
			use: NoItemUse,
			placedBlock: Air
		};
		final kit = caxecraft.gameplay.Inventory.fromStacks(0, [{item: tool, quantity: 1}]);
		final placed = withObjects(shared, [items[0]]);
		final testKit = reservePickupSpace(kit, placed);
		require(testKit.stacks[0].quantity == 0 && kit.stacks[0].quantity == 1, "the starting tool prevented its own pickup");
		require(reservePickupSpace(kit, withObjects(shared, [])).stacks[0].quantity == 1
			&& reservePickupSpace(kit, withObjects(baseScenario(), [items[0]])).stacks[0].quantity == 1,
			"an unrelated draft lost its starting tool");
		final stack:caxecraft.gameplay.ItemDefinition = {
			id: pickup,
			maximumStack: 8,
			use: NoItemUse,
			placedBlock: Air
		};
		final supplies = caxecraft.gameplay.Inventory.fromStacks(0, [{item: stack, quantity: 7}]);
		require(reservePickupSpace(supplies, placed).stacks[0].quantity == 7
			&& reservePickupSpace(supplies, withObjects(shared, items)).stacks[0].quantity == 6,
			"leave just enough room for one whole pickup");
		final cards = editorRuleSentences(withObjects(shared, items), EN);
		for (index in 0...items.length) {
			final rows = editorRuleRows(items[index].id, false, cards, [], null);
			require(rows[1].match(RuleHeadRow(0, 1)) == (index < 2), "a shared pickup rule vanished from its item or reached an unrelated one");
		}
		require(!cards[0].other
			&& editorRuleSentences(withObjects(shared, []), EN)[0].other, "losing the last pickup made its rule unreachable");

		// A character that already talks keeps its one talk rule.
		final before = session.draftSnapshot();
		final talk = talkPlaceOf(character, before);
		require(talk != null && talk.action == 0, "the talk of a character is not found");
		if (talk == null)
			return;
		expectApplied(session.apply(RemoveRule(talk.rule)), Rule, "take the talk rule away");
		final silent = session.draftSnapshot();
		require(talkPlaceOf(character, silent) == null, "a removed talk is still there");
		final starts = newWordsOptions(Interact(character), silent);
		require(starts.length == 1 && starts[0].match(SpeaksWords(_)), "somebody else can speak first in a talk");
		final again = addWords(session, newRuleWithWords(Interact(character), starts[0], "New", silent), "a new talk");
		require(again.repeat == Repeat
			&& speakerOf(session, again, 0) == character.text(), "a new talk stops after one time, or nobody speaks");
		requireWords(session, character, EN, "Hello!", "a new talk rule lost the words of its character");
		requireRuleWords(session, again.id, 0, "Hello!", "a new talk shows other words than its character has");
		expectValid(session, "level with a new talk rule");
		// A character can lose its words in the Text workspace. A new talk then writes them again.
		final lost = switch again.actions[0] {
			case ShowDialogue(words): words;
			case _: throw "a new talk shows no words";
		};
		applyPlan(session, [RemoveRule(again.id), RemoveDialogue(lost)], "lose the words");
		addWords(session, newRuleWithWords(Interact(character), SpeaksWords(character), "Hello again", session.draftSnapshot()), "a talk without words");
		requireWords(session, character, EN, "Hello again", "a new talk left the words of its character missing");
		expectValid(session, "level with written words");

		applyPlan(session, [
			PutObject({
				id: zone,
				tags: [],
				placement: TriggerZone({
					origin: {x: 0, y: 0, z: 0},
					size: {width: 1, height: 1, depth: 1}
				})
			})
		], "a door");
		final ready = session.canonicalDraft();
		final draft = session.draftSnapshot();
		final speakers = newWordsOptions(EnterZone(zone), draft);
		require(speakers.length >= 2 && speakers[0].match(ReadsWords), "nobody is not the first choice of a rule without a talk");
		for (option in speakers) {
			final rule = addWords(session, newRuleWithWords(EnterZone(zone), option, "Welcome!", session.draftSnapshot()), "a rule about a door");
			final expected = switch option {
				case SpeaksWords(speaker): speaker.text();
				case _: "";
			};
			require(rule.repeat == Once
				&& rule.priority == 0
				&& rule.predicate.match(EventActorIs(_))
				&& speakerOf(session, rule, 0) == expected,
				"a new rule has another speaker or another beginning");
			expectCodecRoundTrip(expectValid(session, "level with a new rule"));
			final more = addWords(session, moreWords(rule, ReadsWords, "And more", session.draftSnapshot()), "more words");
			require(more.actions.length == 2 && speakerOf(session, more, 1) == "", "more words are not the last action");
			requireRuleWords(session, rule.id, 0, "Welcome!", "more words changed the first ones");
			for (_ in 0...2)
				expectHistory(session.undo(), Transaction, "undo new words");
			require(session.canonicalDraft().compare(ready) == 0, "a new rule is more than one step");
		}

		final full = [for (_ in 0...ScenarioLimits.MAX_ACTIONS_PER_RULE) ShowDialogue(id("words"))];
		require(moreWords({
			id: wheel,
			priority: 0,
			repeat: Once,
			event: EnterZone(zone),
			predicate: Always,
			actions: full
		}, ReadsWords, "x", draft) == null, "a full rule takes one more action");
	}

	/** Change the words of one card as the screen does. */
	static function sayInRule(session:EditorSession, rule:ScenarioId, action:Int, locale:LocaleId, edit:CharacterWordsEdit):Void {
		final commands = editWords(RuleWords(rule, action), locale, edit, session.draftSnapshot());
		if (commands == null || commands.length == 0)
			throw 'no plan for the words of ${rule.text()}';
		applyPlan(session, commands, 'words of ${rule.text()}');
	}

	/** Compare the sentences of one card in one language. */
	static function requireRuleWords(session:EditorSession, rule:ScenarioId, action:Int, expected:String, claim:String):Void {
		final words = readWords(RuleWords(rule, action), EN, session.draftSnapshot());
		require(words != null && words.join("|") == expected, '$claim: ${words == null ? "no words" : words.join("|")}');
	}

	/**
		Prove whose words a card changes.

		The rule about a talk changes the own words of its character. Any other card gets its
		own copy when something else shows the same words, also when that is a chance, a
		sequence, or a second action of the same rule. Each change is one step.
	**/
	static function checkWordsOfRules():Void {
		final session = openTalkLevel();
		final first = placeCharacter(session, "Hello!");
		final talk = characterTalk(first, session.draftSnapshot());
		if (talk == null)
			throw "the new character has no talk";
		final words = talk.dialogue.id;
		final talkRule = talk.rules[0].id;
		final entering = id("rule.entering");
		applyPlan(session, [
			PutRule({
				id: entering,
				priority: 2,
				repeat: Repeat,
				event: LevelEntered(id("editor.qa")),
				predicate: Not(Always),
				actions: [ShowDialogue(words), RequestCampaignExit(id("exit.next")), ShowDialogue(words)]
			})
		], "another rule with the words of a character");
		final before = session.canonicalDraft();
		require(wordsAreShared(RuleWords(entering, 0), session.draftSnapshot()), "a card does not say that it shares its words");
		require(!wordsAreShared(RuleWords(talkRule, 0), session.draftSnapshot()), "the talk of a character calls its own words shared");

		sayInRule(session, entering, 0, EN, ChangeSentence(0, "Welcome!"));
		requireRuleWords(session, entering, 0, "Welcome!", "the card did not change");
		requireRuleWords(session, entering, 2, "Hello!", "the second talk of the same rule changed");
		requireWords(session, first, EN, "Hello!", "the character changed with another rule");
		for (rule in session.draftSnapshot().flow.rules)
			if (rule.id.text() == entering.text())
				require(rule.priority == 2
					&& rule.repeat == Repeat
					&& rule.predicate.match(Not(Always))
					&& rule.actions.length == 3
					&& rule.actions[1].match(RequestCampaignExit(_)),
					"new words changed another part of the rule");
		// The speaker of the copy is still the character.
		final copied = [
			for (dialogue in session.draftSnapshot().story.dialogues)
				if (dialogue.lines.length == 1 && Type.enumEq(dialogue.lines[0].text, Literal("Welcome!"))) dialogue.lines[0].speaker
		];
		final speaker = copied.length == 1 ? copied[0] : null;
		require(speaker != null && speaker.text() == first.text(), "the copy has another speaker");
		require(!wordsAreShared(RuleWords(entering, 0), session.draftSnapshot()), "own words count as shared");
		expectCodecRoundTrip(expectValid(session, "level with a copy of the words of one card"));
		expectHistory(session.undo(), Transaction, "undo the words of one card");
		require(session.canonicalDraft().compare(before) == 0, "one Undo did not take back the text, the copy, and the rule together");

		sayInRule(session, talkRule, 0, EN, ChangeSentence(0, "Good day!"));
		requireWords(session, first, EN, "Good day!", "the talk rule did not change the words of its character");
		requireRuleWords(session, entering, 0, "Good day!", "the own words of a character were copied without a need");
		expectHistory(session.undo(), Transaction, "undo the words of a talk rule");

		// Words that only one card shows change in place, also when Add and Remove come first.
		sayInRule(session, entering, 2, EN, AddSentence(0, "More"));
		final count = session.draftSnapshot().story.dialogues.length;
		sayInRule(session, entering, 2, EN, RemoveSentence(0));
		requireRuleWords(session, entering, 2, "More", "the wrong sentence of a card went away");
		require(session.draftSnapshot().story.dialogues.length == count, "own words were copied again");
		for (_ in 0...2)
			expectHistory(session.undo(), Transaction, "undo the sentences of one card");
		checkMovedWords(entering, words);
		checkHiddenUsesOfWords(session, entering, words);
		checkNewWords(session, first, talkRule, words);
		checkTranslatedRuleWords();
	}

	/** Open words stay open after Undo only when they still belong to the same card. */
	static function checkMovedWords(rule:ScenarioId, words:ScenarioId):Void {
		final make = (actions:Array<FlowAction>) -> ({
			id: rule,
			priority: 0,
			repeat: Once,
			event: LevelEntered(id("editor.qa")),
			predicate: Always,
			actions: actions
		} : FlowRule);
		final other = id("dialogue.other");
		final leave = RequestCampaignExit(id("exit.next"));
		final before = make([ShowDialogue(words), ShowDialogue(other), leave]);
		require(onlyWordsDiffer(before, make([ShowDialogue(id("dialogue.copy")), ShowDialogue(other), leave]), 0), "a copy of the words closes them");
		require(!onlyWordsDiffer(before, make([ShowDialogue(other), ShowDialogue(words), leave]), 0), "two changed places look like one card");
		require(!onlyWordsDiffer(before, make([leave, ShowDialogue(other), ShowDialogue(words)]), 0), "words that moved away look open");
		require(!onlyWordsDiffer(before, make([ShowDialogue(words), leave]), 0), "a removed card looks like the same rule");
	}

	/** A chance and a sequence also count as another place, although no card shows their words. */
	static function checkHiddenUsesOfWords(session:EditorSession, rule:ScenarioId, words:ScenarioId):Void {
		final own = id("dialogue.own");
		final only = (actions:Array<FlowAction>) -> PutRule({
			id: rule,
			priority: 0,
			repeat: Once,
			event: LevelEntered(id("editor.qa")),
			predicate: Always,
			actions: actions
		});
		applyPlan(session, [
			PutDialogue({id: own, lines: [{speaker: null, text: Literal("Alone")}]}),
			only([ShowDialogue(own)])
		], "words of one card");
		require(!wordsAreShared(RuleWords(rule, 0), session.draftSnapshot()), "words of one card count as shared");
		applyPlan(session, [
			only([
				ShowDialogue(own),
				ChooseSeeded(id("var.seed"), [{weight: 1, actions: [ShowDialogue(own)]}])
			])
		], "the same words by chance");
		require(wordsAreShared(RuleWords(rule, 0), session.draftSnapshot()), "words inside a chance do not count");
		applyPlan(session, [
			PutFlowSequence({id: id("sequence.talk"), parameters: [], actions: [ShowDialogue(own)]}),
			only([ShowDialogue(own)])
		], "the same words in a sequence");
		require(wordsAreShared(RuleWords(rule, 0), session.draftSnapshot()), "words inside a sequence do not count");
		for (_ in 0...3)
			expectHistory(session.undo(), Transaction, "undo the hidden places of words");
	}

	/** Deleted words are written again with the right speaker. Words that exist are never replaced. */
	static function checkNewWords(session:EditorSession, character:ScenarioId, talkRule:ScenarioId, words:ScenarioId):Void {
		require(writeNewWords(talkRule, 0, "Hi!", session.draftSnapshot()) == null, "words that exist were replaced");
		expectApplied(session.apply(RemoveDialogue(words)), Dialogue, "delete the words of a character");
		require(writeNewWords(talkRule, 1, "Hi!", session.draftSnapshot()) == null, "an action that does not exist got words");
		final commands = writeNewWords(talkRule, 0, "Hi!", session.draftSnapshot());
		if (commands == null)
			throw "a card without its words cannot get new ones";
		applyPlan(session, commands, "write new words");
		requireRuleWords(session, talkRule, 0, "Hi!", "the new words do not show");
		requireRuleWords(session, id("rule.entering"), 2, "Hi!", "another card with the same words is still broken");
		requireWords(session, character, EN, "Hi!", "the character is still silent");
		require(!wordsAreShared(RuleWords(talkRule, 0), session.draftSnapshot()), "the card and its character are two talks now");
		expectCodecRoundTrip(expectValid(session, "level with repaired words"));
		for (dialogue in session.draftSnapshot().story.dialogues)
			if (dialogue.lines.length == 1 && Type.enumEq(dialogue.lines[0].text, Literal("Hi!"))) {
				final speaker = dialogue.lines[0].speaker;
				require(speaker != null && speaker.text() == character.text(), "nobody says the new words of a talk");
			}
		expectHistory(session.undo(), Transaction, "undo the new words");
	}

	/** A change in one language of a copied text reaches neither the other place nor the other language. */
	static function checkTranslatedRuleWords():Void {
		final session = open(defaultEditorSettings());
		final words = id("dialogue.translated");
		final rules = [id("rule.one"), id("rule.two")];
		applyPlan(session, [
			PutDialogue({id: words, lines: [{speaker: null, text: Message(DIALOGUE_MESSAGE)}]})
		].concat([
			for (rule in rules)
				PutRule({
					id: rule,
					priority: 0,
					repeat: Once,
					event: LevelEntered(id("editor.qa")),
					predicate: Always,
					actions: [ShowDialogue(words)]
				})
			]), "two rules with one translated text");
		final spanish = readWords(RuleWords(rules[0], 0), ES_MX, session.draftSnapshot());
		sayInRule(session, rules[0], 0, EN, ChangeSentence(0, "Changed"));
		requireRuleWords(session, rules[0], 0, "Changed", "the translated card did not change");
		requireRuleWords(session, rules[1], 0, "Hello, Haxirio.", "the other card changed too");
		final kept = readWords(RuleWords(rules[0], 0), ES_MX, session.draftSnapshot());
		require(spanish != null && kept != null && kept.join("|") == spanish.join("|"), "a change reached another language");
		expectCodecRoundTrip(expectValid(session, "level with a copied translated text"));
	}

	/** Prove that a change touches one sentence, also when several places show the same translated text. */
	static function checkRepeatedTexts():Void {
		final session = open(defaultEditorSettings());
		final words = id("dialogue.shared");
		final second = id("npc.second");
		expectApplied(session.apply(PutDialogue({
			id: words,
			lines: [
				{speaker: IVVY, text: Message(DIALOGUE_MESSAGE)},
				{speaker: IVVY, text: Message(DIALOGUE_MESSAGE)},
				{speaker: IVVY, text: Message(TITLE_MESSAGE)}
			]
		})), Dialogue, "words with a repeated text");
		for (character in [IVVY, second])
			expectApplied(session.apply(PutObject({id: character, tags: [], placement: Npc(NPC, words, transform(500, 0, 500))})), Placement,
				"speaker of repeated words");
		final before = characterWords(second, ES_MX, session.draftSnapshot());
		if (before == null)
			throw "the second speaker has no words";
		say(session, second, EN, ChangeSentence(0, "Changed"));
		requireWords(session, second, EN, "Changed|Hello, Haxirio.|Editor QA map", "the first change of shared words changed two sentences");
		requireWords(session, second, ES_MX, before.join("|"), "the first change of shared words reached another language");
		requireWords(session, IVVY, EN, "Hello, Haxirio.|Hello, Haxirio.|Editor QA map", "the other speaker changed");
		expectCodecRoundTrip(expectValid(session, "level with one of two equal sentences changed"));
		expectHistory(session.undo(), Transaction, "undo the change of one equal sentence");

		// The first change can also be Remove. The copied text of the removed sentence goes too.
		final texts = countMessages(session);
		say(session, second, EN, RemoveSentence(2));
		requireWords(session, second, EN, "Hello, Haxirio.|Hello, Haxirio.", "the wrong shared sentence went away");
		require(countMessages(session) == texts + 1, "a removed sentence left a text that nothing shows");
		expectHistory(session.undo(), Transaction, "undo the remove of a shared sentence");

		// Without shared words, the title still needs the text of the removed sentence.
		expectApplied(session.apply(RemoveObject(second)), Placement, "take the second speaker away");
		say(session, IVVY, EN, RemoveSentence(2));
		require(resolveScenarioMessage(session.draftSnapshot().messages, EN, TITLE_MESSAGE) == "Editor QA map", "the title went away with a sentence");
		expectValid(session, "level without the sentence of the title");
	}

	/** Count the translated texts of the first language. */
	static function countMessages(session:EditorSession):Int
		return switch session.draftSnapshot().messages {
			case NoMessageCatalog: 0;
			case EmbeddedMessageCatalog(catalog): catalog.locales[0].messages.length;
		};

	/**
		Prove that the game says the new words after the first change of shared words.

		The game shows the words that a rule names. A rule can also give something or
		choose by chance, and it must name the new copy then. Rules of others stay.
	**/
	static function checkTalkRulesOfCopy():Void {
		final session = openTalkLevel();
		final first = placeCharacter(session, "Hello!");
		final second = id("npc.second");
		final old = wordsOf(session, first).id;
		final talk = id("rule.talk-and-more");
		final outside = id("rule.outside");
		final actions = [
			GiveItem(PLAYER, content("caxecraft:stone"), 1),
			ShowDialogue(old),
			ChooseSeeded(id("var.seed"), [
				{weight: 1, actions: [ShowDialogue(old)]},
				{weight: 2, actions: [GiveItem(PLAYER, content("caxecraft:stone"), 2)]}
			])
		];
		applyPlan(session, [
			PutObject({id: second, tags: [], placement: Npc(NPC, old, transform(500, 0, 500))}),
			PutRule({
				id: talk,
				priority: 3,
				repeat: Once,
				event: Interact(second),
				predicate: Not(Always),
				actions: actions
			}),
			PutRule({
				id: outside,
				priority: 0,
				repeat: Repeat,
				event: LevelEntered(id("editor.qa")),
				predicate: Always,
				actions: [ShowDialogue(old)]
			})
		], "a talk that does more than show words");
		final before = session.canonicalDraft();
		say(session, second, EN, ChangeSentence(0, "Take this!"));
		final own = id(dialogueOf(session, second));
		require(own.text() != old.text(), "the second character has no copy");
		for (rule in session.draftSnapshot().flow.rules)
			if (rule.id.text() == talk.text())
				require(rule.priority == 3 && rule.repeat == Once && rule.predicate.match(Not(Always)) && rule.actions.length == 3
					&& showsWords(rule.actions[0], old, 0) && showsWords(rule.actions[1], own, 1) && showsWords(rule.actions[2], own, 1)
					&& showsWords(rule.actions[2], old, 0),
					"the talk still shows the old words, or lost another part");
			else
				require(showsWords(rule.actions[0], old, 1), "a rule of something else changed its words");
		expectHistory(session.undo(), Transaction, "undo the change of a longer talk");
		require(session.canonicalDraft().compare(before) == 0, "one Undo did not take the words and the rule together");
	}

	/** Count how often one action shows these words, also inside a weighted choice. */
	static function showsWords(action:FlowAction, words:ScenarioId, expected:Int):Bool {
		var count = 0;
		switch action {
			case ShowDialogue(dialogue) if (dialogue.text() == words.text()):
				count++;
			case ChooseSeeded(_, choices):
				for (choice in choices)
					for (inner in choice.actions)
						if (showsWords(inner, words, 1))
							count++;
			case _:
		}
		return count == expected;
	}

	/**
		Prove what a change does to words that two characters share.

		The changed character gets its own copy in the same step. It keeps this copy, also
		when it says the same as the other one again.
	**/
	static function checkSharedWords():Void {
		final session = openTalkLevel();
		final first = placeCharacter(session, "Hello!");
		final second = id("npc.second");
		final words = wordsOf(session, first).id;
		expectApplied(session.apply(PutObject({id: second, tags: [], placement: Npc(NPC, words, transform(500, 0, 500))})), Placement, "second speaker");
		requireOwnCopy(session, first, second, EN, "Hello!", "");
		// Undo and Redo show the sentence that they changed.
		require(changedSentence(["a", "b"], ["a", "b"]) == -1, "equal talks count as changed");
		require(changedSentence(["a", "b"], ["a", "c"]) == 1, "the changed sentence is not found");
		require(changedSentence(["a"], ["a", "b"]) == 1, "the new sentence is not found");
		require(changedSentence(["a", "b", "c"], ["a", "b"]) == 1, "the sentence before a removed last one is not found");
	}

	/** Return the ID of the words of a character. In older levels, it needs no rule of its own. */
	static function dialogueOf(session:EditorSession, character:ScenarioId):String {
		final talk = characterTalk(character, session.draftSnapshot());
		return talk == null ? "" : talk.dialogue.id.text();
	}

	/** Change the first shared sentence, change it back, and undo each step. `rest` holds the other sentences. */
	static function requireOwnCopy(session:EditorSession, first:ScenarioId, second:ScenarioId, locale:LocaleId, said:String, rest:String):Void {
		final shared = dialogueOf(session, first);
		require(dialogueOf(session, second) == shared, "the two characters do not share their words");
		final before = expectValid(session, "level with shared words");
		say(session, second, locale, ChangeSentence(0, "Now I say this"));
		final changed = expectValid(session, "level with an own copy");
		final own = dialogueOf(session, second);
		require(own != shared && dialogueOf(session, first) == shared, "the changed character has no own copy");
		requireWords(session, first, locale, said + rest, "the other character lost its words");
		expectHistory(session.undo(), Transaction, "undo the first change of shared words");
		require(session.canonicalDraft().compare(before) == 0, "one Undo did not take the text and the copy together");
		expectHistory(session.redo(), Transaction, "redo the first change of shared words");
		require(session.canonicalDraft().compare(changed) == 0, "one Redo did not bring the text and the copy together");

		say(session, second, locale, ChangeSentence(0, said));
		requireWords(session, second, locale, said + rest, "the words did not go back");
		require(dialogueOf(session, second) == own && dialogueOf(session, first) == shared, "equal words were merged again");
		say(session, first, locale, ChangeSentence(0, "Only me"));
		requireWords(session, second, locale, said + rest, "words that were equal again are shared");
		expectCodecRoundTrip(expectValid(session, "level with words that were equal again"));
		for (_ in 0...3)
			expectHistory(session.undo(), Transaction, "undo the changes of shared words");
		require(session.canonicalDraft().compare(before) == 0, "the undone changes left a copy behind");
	}

	/** Prove the same for translated words, and for words that something else also uses. */
	static function checkTranslatedWords():Void {
		final session = open(defaultEditorSettings());
		final words = id("dialogue.shared");
		expectApplied(session.apply(PutDialogue({id: words, lines: [{speaker: IVVY, text: Message(DIALOGUE_MESSAGE)}]})), Dialogue, "translated words");
		expectApplied(session.apply(PutObject({id: IVVY, tags: [], placement: Npc(NPC, words, transform(500, 0, 500))})), Placement, "first speaker");
		say(session, IVVY, ES_MX, ChangeSentence(0, "¡Buenos días!"));
		requireWords(session, IVVY, ES_MX, "¡Buenos días!", "the language in use did not change");
		requireWords(session, IVVY, EN, "Hello, Haxirio.", "another language changed");
		say(session, IVVY, ES_MX, AddSentence(0, "Adiós"));
		requireWords(session, IVVY, EN, "Hello, Haxirio.|Adiós", "a new sentence is missing in another language");
		expectCodecRoundTrip(expectValid(session, "level with a translated sentence more"));

		// Levels from before can have two characters with the same words.
		final second = id("npc.second");
		expectApplied(session.apply(PutObject({id: second, tags: [], placement: Npc(NPC, words, transform(500, 0, 500))})), Placement, "second speaker");
		requireOwnCopy(session, IVVY, second, ES_MX, "¡Buenos días!", "|Adiós");
		say(session, second, ES_MX, ChangeSentence(0, "Yo soy otra"));
		requireWords(session, second, ES_MX, "Yo soy otra|Adiós", "the second character did not change");
		requireWords(session, IVVY, ES_MX, "¡Buenos días!|Adiós", "the first character changed too");
		say(session, second, ES_MX, RemoveSentence(1));
		requireWords(session, IVVY, EN, "Hello, Haxirio.|Adiós", "a removed sentence also went away elsewhere");

		// The title and a sentence can share one text.
		expectApplied(session.apply(PutDialogue({id: words, lines: [{speaker: IVVY, text: Message(TITLE_MESSAGE)}]})), Dialogue, "words with the title text");
		say(session, IVVY, EN, ChangeSentence(0, "Welcome"));
		requireWords(session, IVVY, EN, "Welcome", "the sentence did not change");
		requireWords(session, IVVY, ES_MX, "Mapa QA del editor", "the other language lost its words");
		require(resolveScenarioMessage(session.draftSnapshot().messages, EN, TITLE_MESSAGE) == "Editor QA map", "the title changed together with a sentence");
		expectCodecRoundTrip(expectValid(session, "level with an own sentence"));
	}

	/**
		A new character brings its own words, also into a level without any words.

		A child sees one thing. So one Undo takes the character, its words, and its rule,
		and one Redo brings the same ones back.
	**/
	static function checkCharacterTalk():Void {
		final session = openTalkLevel();
		require(session.draftSnapshot().story.dialogues.length == 0, "the level already has words");
		final empty = expectValid(session, "level without words");
		final first = placeCharacter(session, "¡Hola!");
		final placed = expectValid(session, "level with a new character");
		expectCodecRoundTrip(placed);
		final words = wordsOf(session, first);
		require(words.lines.length == 1
			&& words.lines[0].text.match(Literal("¡Hola!")), "a new character does not say its first sentence");
		expectHistory(session.undo(), Transaction, "undo a new character");
		require(session.canonicalDraft().compare(empty) == 0, "one Undo did not take the character, its words, and its rule");
		expectHistory(session.redo(), Transaction, "redo a new character");
		require(session.canonicalDraft().compare(placed) == 0, "one Redo did not bring the same character back");

		final second = placeCharacter(session, "Hello!");
		require(wordsOf(session, second).id.text() != words.id.text(), "two new characters share their words");
		final copy = copyThing(session, first);
		final beforeEdit = expectValid(session, "level with a copied character");
		expectCodecRoundTrip(beforeEdit);
		final copied = wordsOf(session, copy);
		final speaker = copied.lines[0].speaker;
		require(copied.id.text() != words.id.text()
			&& speaker != null
			&& speaker.text() == copy.text()
			&& copied.lines[0].text.match(Literal("¡Hola!")),
			"a copy does not say the same words itself");
		expectApplied(session.apply(PutDialogue({id: copied.id, lines: [{speaker: copy, text: Literal("Bye!")}]})), Dialogue, "give the copy new words");
		require(wordsOf(session, first).lines[0].text.match(Literal("¡Hola!")), "new words for the copy changed the first character");
		expectApplied(session.apply(PutDialogue({id: words.id, lines: [{speaker: first, text: Literal("Look!")}]})), Dialogue,
			"give the first character new words");
		require(wordsOf(session, copy).lines[0].text.match(Literal("Bye!")), "new words for the first character changed the copy");

		final secondCopy = copyThing(session, first);
		final copyOfCopy = copyThing(session, copy);
		final all = expectValid(session, "level with copies of copies");
		require(deleteForUse(session, copy).match(DeletedObjectUnused), "a character with its own words counts as used");
		final left = expectValid(session, "level without the first copy");
		require(countText(left.toString(), copy.text() + " ") == 0, "the delete left a record of the character");
		require(copyThing(session, first).text() == copy.text(), "a copy does not take the free number again");
		expectValid(session, "level with a new copy after a delete");
		expectHistory(session.undo(), Transaction, "undo the new copy");
		expectHistory(session.undo(), Transaction, "undo the delete of the character");
		require(session.canonicalDraft().compare(all) == 0, "one Undo did not bring back the character with its words");
		for (character in [first, second, copy, secondCopy, copyOfCopy]) {
			require(deleteForUse(session, character).match(DeletedObjectUnused), 'the unused ${character.text()} counts as used');
			expectValid(session, 'level after the delete of ${character.text()}');
		}
		require(session.canonicalDraft().compare(empty) == 0, "the deleted characters left words or rules behind");
	}

	/** Words or a rule that something else uses stay, and the editor names the open use. */
	static function checkSharedTalk():Void {
		final session = openTalkLevel();
		final first = placeCharacter(session, "Hello!");
		final words = wordsOf(session, first);
		// Levels from before can let two characters say the same words.
		final other = id("friend.two");
		applyPlan(session, [
			PutObject({id: other, tags: [], placement: Npc(NPC, words.id, transform(500, 0, 500))}),
			PutRule({
				id: id("rule.friend-two"),
				priority: 0,
				repeat: Repeat,
				event: Interact(other),
				predicate: Always,
				actions: [ShowDialogue(words.id)]
			})
		], "let another character share the words");
		expectValid(session, "level with shared words");
		require(deleteForUse(session, other).match(DeletedObjectUnused), "the rule of the second character stayed");
		require(wordsOf(session, first).id.text() == words.id.text(), "the delete took words that another character uses");
		expectValid(session, "level after the delete of the second character");
		expectHistory(session.undo(), Transaction, "undo the delete of the second character");
		require(deleteForUse(session, first).match(DeletedObjectInTalk), "the delete hides that shared words still name the character");
		require(wordsOf(session, other).id.text() == words.id.text(), "the delete took shared words");
		expectHistory(session.undo(), Transaction, "undo the delete of the first character");
		expectHistory(session.undo(), Transaction, "undo the second character");

		// A sequence and a weighted choice are uses too.
		for (use in [
			{
				command: PutFlowSequence({id: id("sequence.words"), parameters: [], actions: [ShowDialogue(words.id)]}),
				label: "a sequence"
			},
			{
				command: PutRule({
					id: id("rule.words"),
					priority: 0,
					repeat: Repeat,
					event: LevelEntered(id("editor.qa")),
					predicate: Always,
					actions: [
						ChooseSeeded(id("var.seed"), [
							{
								weight: 1,
								actions: [ShowDialogue(words.id)]
							}
						])
					]
				}),
				label: "a weighted choice"
			}
		]) {
			expectApplied(session.apply(use.command), Rule, 'use the words in ${use.label}');
			final talk = characterTalk(first, session.draftSnapshot());
			require(talk != null && talk.shared, 'the words count as unused with ${use.label}');
			expectHistory(session.undo(), Rule, 'undo ${use.label}');
		}

		// The rule of the source can wait for a goal. The copy must speak at once, and only once.
		expectApplied(session.apply(PutRule({
			id: session.draftSnapshot().flow.rules[0].id,
			priority: 0,
			repeat: Once,
			event: Interact(first),
			predicate: Not(Always),
			actions: [ShowDialogue(words.id)]
		})), Rule, "let the character wait");
		final speaking = characterTalk(copyThing(session, first), session.draftSnapshot());
		require(speaking != null
			&& speaking.rules.length == 1
			&& speaking.rules[0].predicate.match(Always)
			&& speaking.rules[0].repeat == Repeat,
			"a copy of a waiting character is silent");
		expectHistory(session.undo(), Transaction, "undo the speaking copy");
		expectHistory(session.undo(), Rule, "undo the waiting rule");

		// A rule that does more than speak stays. The creator decides what happens to it.
		expectApplied(session.apply(PutObject({id: CHECKPOINT, tags: [], placement: Checkpoint(transform(500, 0, 500))})), Placement, "place a checkpoint");
		final ruleId = session.draftSnapshot().flow.rules[0].id;
		final longer = PutRule({
			id: ruleId,
			priority: 0,
			repeat: Repeat,
			event: Interact(first),
			predicate: Always,
			actions: [ShowDialogue(words.id), SetCheckpoint(CHECKPOINT)]
		});
		expectApplied(session.apply(longer), Rule, "let the rule do more");
		final copy = copyThing(session, first);
		expectValid(session, "level with a copy of a character whose rule does more");
		final copied = wordsOf(session, copy);
		require(copied.id.text() != words.id.text(), "the copy shares the words of a longer rule");
		require(!deleteForUse(session, first).match(DeletedObjectUnused), "the delete hides a rule that does more");
		require(hasRule(session, ruleId), "the delete took a rule that does more than speak");
	}

	/** True when the rule is still in the level. */
	static function hasRule(session:EditorSession, rule:ScenarioId):Bool {
		for (value in session.draftSnapshot().flow.rules)
			if (value.id.text() == rule.text())
				return true;
		return false;
	}

	/** A copy in a translated level gets its own text in every language. */
	static function checkTranslatedTalkCopy():Void {
		final session = openTalkLevel();
		final first = placeCharacter(session, "Hello!");
		final words = wordsOf(session, first);
		expectApplied(session.apply(PutDialogue({
			id: words.id,
			lines: [
				{speaker: first, text: Message(DIALOGUE_MESSAGE)},
				{speaker: null, text: Literal("...")},
				{speaker: first, text: Message(DIALOGUE_MESSAGE)}
			]
		})), Dialogue, "use a translated text");
		final copy = copyThing(session, first);
		expectCodecRoundTrip(expectValid(session, "translated level with a copied character"));
		final lines = wordsOf(session, copy).lines;
		final copied = switch [lines[0].text, lines[2].text] {
			case [Message(one), Message(two)] if (one.text() == two.text() && one.text() != DIALOGUE_MESSAGE.text()): one;
			case _: throw "a copy does not have its own translated text";
		};
		require(lines[1].speaker == null && lines[1].text.match(Literal("...")), "the copy changed a line of the teller");
		require(translated(session, copied, EN) == "Hello, Haxirio."
			&& translated(session, copied, ES_MX) == "Hola, Haxirio.", "the copy lost a language");
		expectApplied(session.apply(PutMessage(ES_MX, message(copied, "Adiós."))), Localization, "translate the copy again");
		require(translated(session, DIALOGUE_MESSAGE, ES_MX) == "Hola, Haxirio.", "new words for the copy changed the first character");
		expectValid(session, "translated level with other words for the copy");
	}

	/** Read one text of the level in exactly one language. */
	static function translated(session:EditorSession, key:MessageId, locale:LocaleId):String {
		switch session.draftSnapshot().messages {
			case EmbeddedMessageCatalog(catalog):
				for (language in catalog.locales)
					if (language.id.text() == locale.text())
						for (entry in language.messages)
							if (entry.id.text() == key.text())
								return entry.text;
			case NoMessageCatalog:
		}
		return "";
	}

	/** A child never reads the number that the editor adds to an ID. */
	static function checkSpeakerLabels():Void
		for (label in [
			{id: "editor.npc-nia.n1", text: "NIA"},
			{id: "editor.npc-nia.n12.copy.n2.copy.n1", text: "NIA"},
			{id: "ivvy", text: "IVVY"},
			{id: "village.old-baker", text: "OLD BAKER"},
			{id: "village.npc-baker", text: "NPC BAKER"},
			{id: "gate.north", text: "NORTH"},
			{id: "n1", text: "N1"}
		])
			require(conversationSpeakerLabel(id(label.id)) == label.text, 'the speaker ${label.id} has the wrong label');

	/** Count how often one text occurs. */
	static function countText(source:String, part:String):Int
		return source.split(part).length - 1;

	/**
		A level keeps exactly one player start, but the start can move.

		Without a start, or with two, the level is not playable. So the delete of the only
		one, a copy, and the change of another thing into a start are all refused.
	**/
	static function checkOnePlayerStart():Void {
		final session = switch EditorSession.open(baseScenario(), new Registry(), defaultEditorSettings()) {
			case EditorOpened(value): value;
			case EditorOpenRejected(error): throw 'level for the player start did not open: $error';
		};
		expectApplied(session.apply(ResizeWorld({width: 4, height: 2, depth: 4})), WorldShape, "make room to move");
		final before = expectValid(session, "level with one player start");
		final revision = session.revision();
		final plan = deleteObjectWithConnectedRules(PLAYER, session.draftSnapshot());
		require(session.mutate({baseRevision: revision, mutation: ApplyBatch(plan.commands)}).match(MutationRejected(OnlyPlayerStart(_), _)),
			"the only player start was deleted");
		require(session.revision() == revision && expectValid(session, "level after the refused delete").compare(before) == 0,
			"the refused delete changed the level");
		expectApplied(session.apply(MoveObjectBy(PLAYER, {x: 1, y: 0, z: 0})), Placement, "move the player start");
		require(expectValid(session, "level with a moved player start").compare(before) != 0, "the player start did not move");
		// Every caller that makes a new start uses the same command as the copy.
		final draft = session.draftSnapshot();
		final copy = duplicateObjectWithConnectedRules(PLAYER, draft);
		require(copy != null, "the copy of the player start has no plan");
		final moved = session.canonicalDraft();
		require(session.mutate({baseRevision: session.revision(), mutation: ApplyBatch(copy.commands)}).match(MutationRejected(SecondPlayerStart(_), _)),
			"the copy made a second player start");
		expectApplied(session.apply(PutObject({id: IVVY, tags: [], placement: Checkpoint(transform(500, 0, 500))})), Placement, "place another thing");
		final second:ScenarioObject = {id: IVVY, tags: [], placement: PlayerSpawn(transform(500, 0, 500))};
		expectRejected(session.apply(PutObject(second)), error -> error.match(SecondPlayerStart(_)), "another thing became a second player start");
		expectHistory(session.undo(), Placement, "undo the other thing");
		require(session.canonicalDraft().compare(moved) == 0, "a refused second start changed the level");
		final same:ScenarioObject = {id: PLAYER, tags: [], placement: PlayerSpawn(transform(500, 0, 500))};
		expectApplied(session.apply(PutObject(same)), Placement, "put the same player start in another place");
	}

	/** A level that already has two player starts can be repaired: either one can go. */
	static function checkTwoPlayerStarts():Void {
		final base = baseScenario();
		final second = id("player.second");
		for (removed in [PLAYER, second]) {
			final session = switch EditorSession.open(withObjects(base,
				base.objects.concat([{id: second, tags: [], placement: PlayerSpawn(transform(500, 0, 500))}])), new Registry(),
				defaultEditorSettings()) {
				case EditorOpened(value): value;
				case EditorOpenRejected(error): throw 'level with two player starts did not open: $error';
			};
			requireValidationFailure(session, "a level with two player starts is valid");
			final changed:ScenarioObject = {
				id: second,
				tags: [],
				placement: PlayerSpawn({
					xMilli: 500,
					yMilli: 0,
					zMilli: 500,
					yawDegrees: 90
				})
			};
			expectApplied(session.apply(PutObject(changed)), Placement, "change one of two player starts");
			require(deleteForUse(session, removed).match(DeletedObjectUnused), 'the delete of ${removed.text()} failed');
			expectValid(session, "level after the delete of one of two player starts");
		}
	}

	/** Make one friend that travels with the player. */
	static function companionAt(name:String, xMilli:Int):ScenarioObject
		return {id: id(name), tags: [], placement: Entity(content("caxecraft:companion"), transform(xMilli, 0, 500))};

	/** Open the base level with more things in it. */
	static function openWith(more:Array<ScenarioObject>):EditorSession {
		final base = baseScenario();
		return switch EditorSession.open(withObjects(base, base.objects.concat(more)), new Registry(), defaultEditorSettings()) {
			case EditorOpened(value): value;
			case EditorOpenRejected(error): throw 'level with more things did not open: $error';
		};
	}

	/**
		A level has one companion at most, and it can move, go, and come back.

		A level with two cannot be saved. So a copy, a new one from Things, and the change
		of another thing into one are all refused, and nothing in the level changes.
	**/
	static function checkOneCompanion():Void {
		final friend = companionAt("friend", 500);
		final session = openWith([]);
		expectApplied(session.apply(PutObject(friend)), Placement, "place the first companion");
		final before = expectValid(session, "level with one companion");
		final revision = session.revision();
		final copy = duplicateObjectWithConnectedRules(friend.id, session.draftSnapshot());
		require(copy != null, "the copy of the companion has no plan");
		require(session.mutate({baseRevision: revision, mutation: ApplyBatch(copy.commands)}).match(MutationRejected(SecondCompanion(_), _)),
			"the copy made a second companion");
		expectRejected(session.apply(PutObject(companionAt("friend.second", 1500))), error -> error.match(SecondCompanion(_)), "a second companion was placed");
		require(session.revision() == revision && expectValid(session, "level after the refused companions").compare(before) == 0,
			"a refused companion changed the level");
		expectApplied(session.apply(PutObject({id: IVVY, tags: [], placement: Entity(content("caxecraft:entity"), transform(500, 0, 500))})), Placement,
			"an enemy is not a companion");
		expectRejected(session.apply(PutObject(companionAt(IVVY.text(), 500))), error -> error.match(SecondCompanion(_)),
			"another thing became a second companion");
		expectHistory(session.undo(), Placement, "undo the enemy");
		expectApplied(session.apply(PutObject(companionAt("friend", 1500))), Placement, "move the companion");
		require(deleteForUse(session, friend.id).match(DeletedObjectUnused), "the companion could not be removed");
		expectApplied(session.apply(PutObject(friend)), Placement, "place a companion again");
		require(expectValid(session, "level with the companion again").compare(before) == 0, "the companion did not come back");
	}

	/** A level that already has two companions can be repaired: either one can go. */
	static function checkTwoCompanions():Void {
		for (removed in ["friend", "friend.second"]) {
			final session = openWith([companionAt("friend", 500), companionAt("friend.second", 1500)]);
			requireValidationFailure(session, "a level with two companions is valid");
			expectApplied(session.apply(PutObject(companionAt("friend.second", 500))), Placement, "change one of two companions");
			expectRejected(session.apply(PutObject(companionAt("friend.third", 500))), error -> error.match(SecondCompanion(_)),
				"a third companion was placed");
			require(deleteForUse(session, id(removed)).match(DeletedObjectUnused), 'the delete of $removed failed');
			expectValid(session, "level after the delete of one of two companions");
		}
	}

	/** Delete one object as the editor screen does, and return what still uses it. */
	static function deleteForUse(session:EditorSession, object:ScenarioId):EditorDeletedObjectUse {
		final plan = deleteObjectWithConnectedRules(object, session.draftSnapshot());
		switch session.mutate({baseRevision: session.revision(), mutation: ApplyBatch(plan.commands)}) {
			case MutationApplied(_, _, _, _, _, _):
			case other:
				throw 'delete of ${object.text()} failed: $other';
		}
		return switch session.query(InspectValidation) {
			case ValidationObserved(_, validation): deletedObjectUse(object, validation);
			case _: throw "the delete returned the wrong observation";
		};
	}

	/** Copy one document with other speaker names. */
	static function withSpeakerNames(source:Scenario, names:Array<ScenarioSpeakerName>):Scenario
		return {
			formatVersion: source.formatVersion,
			requiredFeatures: source.requiredFeatures,
			optionalFeatures: source.optionalFeatures,
			id: source.id,
			assetPack: source.assetPack,
			messages: source.messages,
			title: source.title,
			mode: source.mode,
			environment: source.environment,
			world: source.world,
			objects: source.objects,
			story: {
				speakerNames: names,
				dialogues: source.story.dialogues,
				journal: source.story.journal,
				objectives: source.story.objectives,
				routes: source.story.routes
			},
			flow: source.flow,
			extensions: source.extensions
		};

	/** Copy one document with other rules. */
	static function withRules(source:Scenario, rules:Array<FlowRule>):Scenario
		return {
			formatVersion: source.formatVersion,
			requiredFeatures: source.requiredFeatures,
			optionalFeatures: source.optionalFeatures,
			id: source.id,
			assetPack: source.assetPack,
			messages: source.messages,
			title: source.title,
			mode: source.mode,
			environment: source.environment,
			world: source.world,
			objects: source.objects,
			story: source.story,
			flow: {
				variables: source.flow.variables,
				sequences: source.flow.sequences,
				rules: rules
			},
			extensions: source.extensions
		};

	/** Copy one document with other objects. */
	static function withObjects(source:Scenario, objects:Array<ScenarioObject>):Scenario
		return {
			formatVersion: source.formatVersion,
			requiredFeatures: source.requiredFeatures,
			optionalFeatures: source.optionalFeatures,
			id: source.id,
			assetPack: source.assetPack,
			messages: source.messages,
			title: source.title,
			mode: source.mode,
			environment: source.environment,
			world: source.world,
			objects: objects,
			story: source.story,
			flow: source.flow,
			extensions: source.extensions
		};

	/** Copy one document and let a named `speaker` say a line; a portrait makes it a voice. */
	static function withUnseenSpeaker(source:Scenario, speaker:ScenarioId, portrait:Null<ContentId>):Scenario
		return {
			formatVersion: source.formatVersion,
			requiredFeatures: source.requiredFeatures,
			optionalFeatures: source.optionalFeatures,
			id: source.id,
			assetPack: source.assetPack,
			messages: source.messages,
			title: source.title,
			mode: source.mode,
			environment: source.environment,
			world: source.world,
			objects: source.objects,
			story: {
				speakerNames: [{speaker: speaker, name: Literal("Far Friend"), portrait: portrait}],
				dialogues: [
					{id: id("dialogue.unseen"), lines: [{speaker: speaker, text: Literal("Can you hear me?")}]}
				],
				journal: source.story.journal,
				objectives: source.story.objectives,
				routes: source.story.routes
			},
			flow: source.flow,
			extensions: source.extensions
		};

	/** Unwrap one expected side-effect-free authoring result for compact checks. */
	static function authoredRule(result:EditorFlowAuthoringResult, label:String):caxecraft.scenario.CaxeFlow.FlowRule
		return switch result {
			case FlowRuleAuthored(rule): rule;
			case FlowRuleUnchanged: throw '$label unexpectedly made no change';
			case FlowRuleAuthoringRejected(error): throw '$label was rejected: $error';
		};

	static inline function close(actual:Float, expected:Float):Bool
		return actual > expected - 0.000001 && actual < expected + 0.000001;

	static function checkTestPlayIsolation(session:EditorSession):Void {
		requireTestStarted(session.enterTestPlay(), "first test play");
		final test = session.testPlay();
		require(test != null, "test play did not publish its disposable simulation");
		require(test.objectiveState(OBJECTIVE) == Active, "test play did not start from authored objective state");
		final result = test.runTick({events: [flowEventOccurrence(Interact(CHECKPOINT), ActorEventContext(PLAYER))], positions: []});
		require(result.diagnostics.length == 0, "test-play rule execution failed");
		require(test.objectiveState(OBJECTIVE) == Complete, "test-play rule did not mutate disposable state");
		require(session.leaveTestPlay(), "leaving active test play failed");
		requireTestStarted(session.enterTestPlay(), "second test play");
		final fresh = session.testPlay();
		require(fresh != null && fresh.objectiveState(OBJECTIVE) == Active, "test-play changes leaked into the editor draft");
		require(session.leaveTestPlay(), "leaving second test play failed");
	}

	static function checkInvalidRecovery(session:EditorSession, lastValid:Bytes):Void {
		// The start cannot be removed, so another kind of thing takes its place.
		expectApplied(session.apply(PutObject({id: PLAYER, tags: [], placement: Checkpoint(transform(500, 0, 500))})), Placement, "replace required spawn");
		final diagnostics = switch session.validate() {
			case ValidationFailed(values): values;
			case _: throw "draft without a player spawn unexpectedly validated";
		};
		require(hasMissingSpawn(diagnostics), "invalid draft lost the exact missing-spawn diagnostic");
		switch session.enterTestPlay() {
			case TestPlayRejected(values):
				require(hasMissingSpawn(values), "test play rejected the wrong invalid-draft reason");
			case _:
				throw "invalid draft entered test play";
		}
		final retained = session.lastPlayableSnapshot();
		require(retained != null
			&& ScenarioWriter.write(retained).compare(lastValid) == 0, "invalid edit replaced the last playable snapshot");

		expectApplied(session.apply(RestoreLastPlayable), Recovery, "restore last playable");
		expectHistory(session.undo(), Recovery, "undo recovery");
		requireValidationFailure(session, "undo recovery should restore the invalid draft");
		expectHistory(session.redo(), Recovery, "redo recovery");
		expectValid(session, "redo recovery");
	}

	static function checkRemoveCommands(session:EditorSession):Void {
		for (entry in [
			{command: RemoveFluid(WATER_SOURCE), family: Fluid, label: "remove fluid source"},
			{command: RemoveRule(RULE), family: Rule, label: "remove rule"},
			{command: RemoveObjective(OBJECTIVE), family: Objective, label: "remove objective"},
			{command: RemoveDialogue(DIALOGUE), family: Dialogue, label: "remove dialogue"},
			{command: RemoveMessage(EN, TITLE_MESSAGE), family: Localization, label: "remove localized message"},
			{command: RemoveLocale(FR), family: Localization, label: "remove locale"}
		]) {
			expectApplied(session.apply(entry.command), entry.family, entry.label);
			expectHistory(session.undo(), entry.family, 'undo ${entry.label}');
			expectHistory(session.redo(), entry.family, 'redo ${entry.label}');
			expectHistory(session.undo(), entry.family, 'restore after ${entry.label}');
		}
	}

	static function checkLocalization(session:EditorSession):Void {
		final messages = session.draftSnapshot().messages;
		require(resolveScenarioMessage(messages, EN, TITLE_MESSAGE) == "Editor QA map, revised", "editor did not retain an updated English message");
		require(resolveScenarioMessage(messages, new LocaleId("de"), TITLE_MESSAGE) == "Mapa QA del editor",
			"an unavailable locale did not fall back to the selected default");

		expectApplied(session.apply(RemoveMessage(EN, OBJECTIVE_BODY_MESSAGE)), Localization, "make one locale incomplete");
		final diagnostics = switch session.validate() {
			case ValidationFailed(values): values;
			case _: throw "an incomplete translation set unexpectedly validated";
		};
		require(hasMissingTranslation(diagnostics, EN, OBJECTIVE_BODY_MESSAGE), "incomplete translation lost its exact locale and message diagnostic");
		expectHistory(session.undo(), Localization, "restore removed translation");
		expectValid(session, "restored translation catalog");
	}

	static function checkHardBounds():Void {
		final settings:EditorSettings = {
			historyEntries: 3,
			historyBytes: 1048576,
			selectionCells: 4,
			transactionCommands: 3
		};
		final session = open(settings);
		expectApplied(session.apply(ResizeWorld({width: 3, height: 1, depth: 3})), WorldShape, "bounded resize");
		for (index in 0...6)
			expectApplied(session.apply(SetTitle(Literal('History $index'))), DocumentMetadata, "bounded document history");
		require(session.historyEntries() == 3 && session.undoDepth() == 3, "history did not evict to its exact entry bound");
		require(session.historyBytes() <= settings.historyBytes, "history exceeded its byte bound");
		require(session.historyImageCacheCount() <= 8, "recent typed history images exceeded their fixed bound");
		require(session.historyByteBufferCount() == 4, "three adjacent history entries did not share their four immutable state buffers");
		expectSelectionRejected(session.select({
			baseRevision: session.revision(),
			selection: VoxelSelection({origin: {x: 0, y: 0, z: 0}, size: {width: 3, height: 1, depth: 2}})
		}), error -> switch error {
			case SelectionTooLarge(6, 4): true;
			case _: false;
		}, "oversized selection");
		expectRejected(session.apply(PaintVoxels([
			{x: 0, y: 0, z: 0},
			{x: 1, y: 0, z: 0},
			{x: 2, y: 0, z: 0},
			{x: 0, y: 0, z: 1},
			{x: 1, y: 0, z: 1}
		], 0)), error -> switch error {
			case VoxelEditTooLarge(5, 4): true;
			case _: false;
		}, "oversized paint gesture");

		final tiny = open({
			historyEntries: 3,
			historyBytes: 1,
			selectionCells: 4,
			transactionCommands: 3
		});
		final before = tiny.canonicalDraft();
		expectRejected(tiny.apply(ResizeWorld({width: 2, height: 1, depth: 1})), error -> switch error {
			case HistoryEntryTooLarge(_, 1): true;
			case _: false;
		}, "history byte budget");
		require(tiny.canonicalDraft().compare(before) == 0, "rejected history entry changed the draft");

		final deepHistory = open({
			historyEntries: 12,
			historyBytes: 1048576,
			selectionCells: 4,
			transactionCommands: 3
		});
		final deepBefore = deepHistory.canonicalDraft();
		for (index in 0...10)
			expectApplied(deepHistory.apply(SetTitle(Literal('Deep history $index'))), DocumentMetadata, "deep cached history");
		require(deepHistory.historyImageCacheCount() == 8, "recent typed history cache did not reach its exact bound");
		require(deepHistory.historyByteBufferCount() == 11, "ten adjacent history entries did not retain exactly eleven immutable state buffers");
		for (_ in 0...10)
			expectHistory(deepHistory.undo(), DocumentMetadata, "deep history undo");
		require(deepHistory.canonicalDraft().compare(deepBefore) == 0, "deep history fallback did not restore initial bytes");
		require(deepHistory.historyImageCacheCount() == 8, "deep history fallback exceeded the typed-image bound");
		for (_ in 0...10)
			expectHistory(deepHistory.redo(), DocumentMetadata, "deep history redo");
		require(deepHistory.historyImageCacheCount() == 8, "deep history redo exceeded the typed-image bound");

		final invalidSettings:EditorSettings = {
			historyEntries: MAX_HISTORY_ENTRIES + 1,
			historyBytes: 1,
			selectionCells: 1,
			transactionCommands: 1
		};
		switch EditorSession.open(baseScenario(), new Registry(), invalidSettings) {
			case EditorOpenRejected(InvalidSetting(HistoryEntries, 1, MAX_HISTORY_ENTRIES)):
			case _:
				throw "editor accepted settings above the hard history-entry bound";
		}

		final invalidTransactionSettings:EditorSettings = {
			historyEntries: 1,
			historyBytes: 1,
			selectionCells: 1,
			transactionCommands: MAX_TRANSACTION_COMMANDS + 1
		};
		switch EditorSession.open(baseScenario(), new Registry(), invalidTransactionSettings) {
			case EditorOpenRejected(InvalidSetting(TransactionCommands, 1, MAX_TRANSACTION_COMMANDS)):
			case _:
				throw "editor accepted settings above the hard transaction-command bound";
		}
	}

	static function checkSnapshotFidelity():Void {
		final unsupported = withFormatVersion(baseScenario(), 2);
		switch EditorSession.open(unsupported, new Registry()) {
			case EditorOpenRejected(UnsupportedFormatVersion(2, ScenarioWriter.FORMAT_VERSION)):
			case _:
				throw "editor silently normalized an unsupported CAXEMAP version";
		}

		final session = open(defaultEditorSettings());
		expectApplied(session.apply(PutObject({id: id("narrator"), tags: [], placement: Checkpoint(transform(0, 0, 0))})), Placement,
			"place narrator-named speaker");
		expectApplied(session.apply(PutDialogue({
			id: id("dialogue.narrator-object"),
			lines: [{speaker: id("narrator"), text: Literal("I am an object, not narration.")}]
		})), Dialogue, "author narrator-named speaker");
		final copy = session.draftSnapshot();
		final speaker = copy.story.dialogues[0].lines[0].speaker;
		require(speaker != null && speaker.text() == "narrator", "editor snapshot changed narrator-named speaker into narration");
	}

	/** Prove a caller-owned mutable placement payload cannot mutate an accepted draft. */
	static function checkPlacementInputIsolation():Void {
		final session = open(defaultEditorSettings());
		final tags = [new ScenarioTag("before")];
		final objectId = id("placement.input-isolation");
		expectApplied(session.apply(PutObject({
			id: objectId,
			tags: tags,
			placement: Checkpoint(transform(1000, 0, 1000))
		})), Placement, "place caller-owned object payload");
		final accepted = session.canonicalDraft();

		tags.push(new ScenarioTag("after"));
		require(session.canonicalDraft().compare(accepted) == 0, "caller mutation changed accepted placement bytes");

		var observed:Null<ScenarioObject> = null;
		for (object in session.draftSnapshot().objects)
			if (object.id.text() == objectId.text())
				observed = object;
		require(observed != null && observed.tags.length == 1, "caller tag mutation entered the accepted placement");
	}

	/** Prove a deferred placement snapshot reconstructs exact diagnostic coordinates. */
	static function checkDeferredPlacementValidation():Void {
		final session = open(defaultEditorSettings());
		expectApplied(session.apply(ResizeWorld({width: 4, height: 1, depth: 1})), WorldShape, "resize deferred-validation world");
		expectApplied(session.apply(SetPaletteEntry(1, STONE)), Voxel, "add deferred-validation palette entry");
		final missing = id("missing.deferred-target");
		expectApplied(session.apply(PutRule({
			id: id("rule.deferred-validation"),
			priority: 1,
			repeat: Once,
			event: Interact(missing),
			predicate: Always,
			actions: [SetCheckpoint(PLAYER)]
		})), Rule, "add deferred-validation diagnostic");
		expectApplied(session.apply(RotateObjectBy(PLAYER, 90)), Placement, "rotate through deferred snapshot path");

		final observed = switch session.query(InspectValidation) {
			case ValidationObserved(_, DraftInvalid(diagnostics)): diagnostics;
			case _: throw "deferred placement snapshot did not retain its semantic diagnostic";
		};
		final expected = validationDiagnostics(session.canonicalDraft());
		require(sameDiagnosticCoordinates(observed, expected),
			'deferred placement validation did not reconstruct canonical source coordinates: observed=${diagnosticCoordinatesText(observed)} expected=${diagnosticCoordinatesText(expected)}');
	}

	/** Compare every semantic diagnostic location from the same canonical bytes. */
	static function sameDiagnosticCoordinates(left:Array<caxecraft.scenario.ScenarioDiagnostic>, right:Array<caxecraft.scenario.ScenarioDiagnostic>):Bool {
		if (left.length == 0 || left.length != right.length)
			return false;
		for (index in 0...left.length) {
			final actual = left[index].coordinate;
			final expected = right[index].coordinate;
			if (actual.line != expected.line || actual.column != expected.column || actual.record != expected.record)
				return false;
		}
		return true;
	}

	/** Format diagnostic coordinates only when the exact comparison fails. */
	static function diagnosticCoordinatesText(values:Array<caxecraft.scenario.ScenarioDiagnostic>):String
		return [
			for (value in values)
				'${value.coordinate.line}:${value.coordinate.column}:${value.coordinate.record}'
		].join(",");

	static function checkHistoryStateChanges():Void {
		final session = open(defaultEditorSettings());
		expectApplied(session.apply(ResizeWorld({width: 2, height: 1, depth: 1})), WorldShape, "history accounting edit");
		final recordedBytes = session.historyBytes();
		require(recordedBytes > 0 && session.historyEntries() == 1, "accepted edit was not counted in history");
		expectHistory(session.undo(), WorldShape, "history accounting undo");
		require(session.historyBytes() == recordedBytes
			&& session.historyEntries() == 1
			&& session.undoDepth() == 0
			&& session.redoDepth() == 1,
			"moving an entry to redo changed shared history accounting");
		expectApplied(session.apply(SetPaletteEntry(1, STONE)), Voxel, "new branch after undo");
		require(session.redoDepth() == 0, "a new edit retained the abandoned redo branch");
		switch session.redo() {
			case HistoryRejected(NothingToRedo):
			case _:
				throw "redo restored an abandoned history branch";
		}
	}

	static function checkTestPlayLocksEditing():Void {
		final session = open(defaultEditorSettings());
		expectApplied(session.apply(ResizeWorld({width: 2, height: 1, depth: 1})), WorldShape, "pre-test-play edit");
		requireTestStarted(session.enterTestPlay(), "editing lock test play");
		expectRejected(session.apply(SetPaletteEntry(1, STONE)), error -> switch error {
			case NotEditing: true;
			case _: false;
		}, "edit during test play");
		for (result in [session.undo(), session.redo()])
			switch result {
				case HistoryRejected(NotEditing):
				case _:
					throw "history changed while test play was active";
			}
		require(session.leaveTestPlay(), "editing lock test play did not close");
	}

	static function checkExternalTestPlayAtomicity():Void {
		final session = open(defaultEditorSettings());
		final lastPlayableBefore = session.lastPlayableSnapshot();
		require(lastPlayableBefore != null, "external Test Play fixture has no recovery snapshot");
		final lastPlayableBytes = ScenarioWriter.write(lastPlayableBefore);
		expectApplied(session.apply(SetTitle(Literal("External runtime candidate"))), DocumentMetadata, "external Test Play draft edit");
		final canonicalBefore = session.canonicalDraft();
		final revisionBefore = session.revision();
		final historyEntriesBefore = session.historyEntries();
		final historyBytesBefore = session.historyBytes();
		final undoBefore = session.undoDepth();
		final redoBefore = session.redoDepth();
		final prepared = switch session.prepareExternalTestPlay() {
			case ValidationPassed(canonical): canonical;
			case ValidationFailed(_) | ValidationBlocked(_): throw "valid external Test Play candidate was rejected";
		};
		require(prepared.compare(canonicalBefore) == 0, "external Test Play preparation changed canonical bytes");
		final lastPlayableAfterPrepare = session.lastPlayableSnapshot();
		require(lastPlayableAfterPrepare != null && ScenarioWriter.write(lastPlayableAfterPrepare).compare(lastPlayableBytes) == 0,
			"side-effect-free external preparation replaced lastPlayable");
		require(session.revision() == revisionBefore
			&& session.historyEntries() == historyEntriesBefore
			&& session.historyBytes() == historyBytesBefore
			&& session.undoDepth() == undoBefore
			&& session.redoDepth() == redoBefore,
			"rejected external runtime start would change editor recovery state");
		require(session.beginExternalTestPlay(), "accepted external runtime could not lock editing");
		expectRejected(session.apply(SetPaletteEntry(1, STONE)), error -> switch error {
			case NotEditing: true;
			case _: false;
		}, "edit during external Test Play");
		require(session.finishExternalTestPlay(), "external Test Play lock did not close");
		require(!session.finishExternalTestPlay(), "external Test Play lock closed twice");
		require(session.canonicalDraft().compare(canonicalBefore) == 0
			&& session.revision() == revisionBefore
			&& session.historyEntries() == historyEntriesBefore
			&& session.historyBytes() == historyBytesBefore
			&& session.undoDepth() == undoBefore
			&& session.redoDepth() == redoBefore,
			"external Test Play changed the editor workspace");
	}

	static function checkImmediateRejections(session:EditorSession):Void {
		expectRejected(session.apply(PaintVoxel({x: 99, y: 0, z: 0}, 1)), error -> switch error {
			case PointOutsideWorld(_): true;
			case _: false;
		}, "outside paint");
		expectRejected(session.apply(PaintVoxel({x: 0, y: 0, z: 0}, 99)), error -> switch error {
			case UnknownPaletteCode(99): true;
			case _: false;
		}, "unknown palette paint");
		expectRejected(session.apply(ResizeWorld({width: 129, height: 1, depth: 1})), error -> switch error {
			case InvalidWorldSize(_): true;
			case _: false;
		}, "oversized world");
		expectRejected(session.apply(SetDefaultLocale(new LocaleId("missing"))), error -> switch error {
			case MissingLocale(_): true;
			case _: false;
		}, "unknown default locale");
		expectRejected(session.apply(PutMessage(new LocaleId("missing"), message(TITLE_MESSAGE, "missing"))), error -> switch error {
			case MissingLocale(_): true;
			case _: false;
		}, "message for unknown locale");
		expectRejected(session.apply(RemoveMessage(EN, new MessageId("missing.message"))), error -> switch error {
			case MissingMessage(_, _): true;
			case _: false;
		}, "remove unknown message");
		expectRejected(session.apply(RemoveLocale(ES_MX)), error -> switch error {
			case CannotRemoveDefaultLocale(_): true;
			case _: false;
		}, "remove current default locale");
		expectRejected(session.apply(RemoveFluid(id("water.missing"))), error -> switch error {
			case MissingFluid(_): true;
			case _: false;
		}, "remove unknown fluid");
		expectSelectionRejected(session.select({
			baseRevision: session.revision(),
			selection: VoxelSelection({
				origin: {x: 1, y: 0, z: 0},
				size: {width: 2147483647, height: 1, depth: 1}
			})
		}), error -> switch error {
			case BoundsOutsideWorld(_): true;
			case _: false;
		}, "overflow-shaped selection");
	}

	static function roundTrip(session:EditorSession, command:EditorCommand, family:EditorCommandFamily):Int {
		final before = session.canonicalDraft();
		final beforeSelection = selectionKey(session);
		expectApplied(session.apply(command), family, "apply command");
		require(session.draftDefersParserMetadata(), 'visual $family command reparsed canonical bytes before validation');
		final after = session.canonicalDraft();
		final afterSelection = selectionKey(session);
		require(before.compare(after) != 0, "accepted content command changed no authored bytes");
		expectHistory(session.undo(), family, "undo command");
		require(session.canonicalDraft().compare(before) == 0
			&& selectionKey(session) == beforeSelection, "undo did not restore exact prior state");
		expectHistory(session.redo(), family, "redo command");
		require(session.canonicalDraft().compare(after) == 0
			&& selectionKey(session) == afterSelection
			&& session.draftDefersParserMetadata(),
			"redo did not restore the deferred exact command state");
		return 1;
	}

	static function expectCodecRoundTrip(bytes:Bytes):Void {
		final records = switch ScenarioLexer.read(bytes) {
			case ReadOk(value): value;
			case ReadError(_): throw "editor bytes did not lex";
		};
		final parsed = switch ScenarioParser.parse(records) {
			case ReadOk(value): value;
			case ReadError(_): throw "editor bytes did not parse";
		};
		final scenario = switch ScenarioValidator.validate(parsed, new Registry()) {
			case ReadOk(value): value;
			case ReadError(_): throw "editor bytes did not validate after reload";
		};
		require(ScenarioWriter.write(scenario).compare(bytes) == 0, "editor save/reload changed canonical bytes");
	}

	/** Read validation diagnostics directly from canonical bytes as an oracle. */
	static function validationDiagnostics(bytes:Bytes):Array<caxecraft.scenario.ScenarioDiagnostic> {
		final records = switch ScenarioLexer.read(bytes) {
			case ReadOk(value): value;
			case ReadError(_): throw "deferred-validation bytes did not lex";
		};
		final parsed = switch ScenarioParser.parse(records) {
			case ReadOk(value): value;
			case ReadError(_): throw "deferred-validation bytes did not parse";
		};
		return switch ScenarioValidator.validate(parsed, new Registry()) {
			case ReadError(diagnostics): diagnostics;
			case ReadOk(_): throw "deferred-validation oracle unexpectedly accepted the invalid rule";
		}
	}

	static function expectValid(session:EditorSession, label:String):Bytes {
		return switch session.validate() {
			case ValidationPassed(bytes): bytes;
			case ValidationFailed(diagnostics): throw '$label failed with ${diagnostics.length} semantic diagnostics: ${[for (d in diagnostics) scenarioDiagnosticMessage(d)]}';
			case ValidationBlocked(_): throw '$label could not be represented';
		}
	}

	static function requireValidationFailure(session:EditorSession, label:String):Void {
		switch session.validate() {
			case ValidationFailed(_):
			case _:
				throw label;
		}
	}

	static function expectApplied(result:EditorEditResult, family:EditorCommandFamily, label:String):Void {
		switch result {
			case EditApplied(actual, _, _, _, _):
				require(actual == family, '$label reported the wrong command family');
			case EditUnchanged(_):
				throw '$label unexpectedly made no change';
			case EditRejected(error):
				throw '$label was rejected: $error';
		}
	}

	static function expectHistory(result:EditorHistoryResult, family:EditorCommandFamily, label:String):Void {
		switch result {
			case HistoryApplied(actual, _, _, _, _):
				require(actual == family, '$label reported the wrong command family');
			case HistoryRejected(error):
				throw '$label was rejected: $error';
		}
	}

	static function expectRejected(result:EditorEditResult, matches:EditorError->Bool, label:String):Void {
		switch result {
			case EditRejected(error):
				require(matches(error), '$label returned the wrong error: $error');
			case _:
				throw '$label unexpectedly changed the draft';
		}
	}

	/** Prove that one workspace target changes no authored document state. */
	static function expectSelection(session:EditorSession, selection:EditorSelection, label:String):Void {
		final beforeBytes = session.canonicalDraft();
		final beforeRevision = session.revision();
		final beforeUndo = session.undoDepth();
		final beforeRedo = session.redoDepth();
		switch session.select({baseRevision: beforeRevision, selection: selection}) {
			case SelectionApplied(_, actualRevision) | SelectionUnchanged(_, actualRevision):
				require(actualRevision == beforeRevision, '$label changed the document revision');
			case SelectionRejected(error, _):
				throw '$label was rejected: $error';
		}
		require(session.canonicalDraft().compare(beforeBytes) == 0
			&& session.revision() == beforeRevision
			&& session.undoDepth() == beforeUndo
			&& session.redoDepth() == beforeRedo,
			'$label changed canonical bytes or history');
	}

	static function expectSelectionRejected(result:EditorSelectionResult, matches:EditorError->Bool, label:String):Void {
		switch result {
			case SelectionRejected(error, _):
				require(matches(error), '$label returned the wrong error: $error');
			case SelectionApplied(_, _) | SelectionUnchanged(_, _):
				throw '$label unexpectedly changed workspace selection';
		}
	}

	static function requireTestStarted(result:EditorTestPlayResult, label:String):Void {
		switch result {
			case TestPlayStarted:
			case TestPlayRejected(values):
				throw '$label failed with ${values.length} diagnostics';
			case TestPlayBlocked(error):
				throw '$label was blocked: $error';
		}
	}

	static function hasMissingSpawn(values:Array<caxecraft.scenario.ScenarioDiagnostic>):Bool {
		for (value in values)
			switch value.kind {
				case MissingRecord(SinglePlayerSpawn):
					return true;
				case _:
			}
		return false;
	}

	static function hasMissingTranslation(values:Array<caxecraft.scenario.ScenarioDiagnostic>, locale:LocaleId, message:MessageId):Bool {
		for (value in values)
			switch value.kind {
				case MissingTranslation(actualLocale, actualMessage):
					if (actualLocale.text() == locale.text() && actualMessage.text() == message.text())
						return true;
				case _:
			}
		return false;
	}

	static function selectionKey(session:EditorSession):String {
		return switch session.selectionSnapshot() {
			case NoEditorSelection: "none";
			case VoxelSelection(value):
				'voxel:${value.origin.x},${value.origin.y},${value.origin.z}:${value.size.width},${value.size.height},${value.size.depth}';
			case NodeSelection(ObjectNode(id)): 'object:${id.text()}';
			case NodeSelection(_): "node";
		};
	}

	static function open(settings:EditorSettings):EditorSession {
		return switch EditorSession.open(baseScenario(), new Registry(), settings) {
			case EditorOpened(session): session;
			case EditorOpenRejected(error): throw 'editor did not open: $error';
		}
	}

	static function baseScenario():Scenario
		return createEditorScenario(id("editor.qa"), new LogicalPath("packs/caxecraft/base"), Message(TITLE_MESSAGE), Creative, AIR, PLAYER,
			EmbeddedMessageCatalog({
				defaultLocale: EN,
				locales: [
					locale(EN, "Editor QA map", "Hello, Haxirio.", "Reach the marker", "Use the checkpoint to finish."),
					locale(ES_MX, "Mapa QA del editor", "Hola, Haxirio.", "Llega al marcador", "Usa el punto de control para terminar.")
				]
			}));

	static function locale(id:LocaleId, title:String, dialogue:String, objectiveTitle:String, objectiveBody:String):ScenarioLocaleCatalog
		return {
			id: id,
			messages: [
				message(TITLE_MESSAGE, title),
				message(DIALOGUE_MESSAGE, dialogue),
				message(OBJECTIVE_TITLE_MESSAGE, objectiveTitle),
				message(OBJECTIVE_BODY_MESSAGE, objectiveBody)
			]
		};

	static inline function message(id:MessageId, text:String):ScenarioMessage
		return {id: id, text: text};

	static function withFormatVersion(source:Scenario, formatVersion:Int):Scenario
		return {
			formatVersion: formatVersion,
			requiredFeatures: source.requiredFeatures,
			optionalFeatures: source.optionalFeatures,
			id: source.id,
			assetPack: source.assetPack,
			messages: source.messages,
			title: source.title,
			mode: source.mode,
			environment: source.environment,
			world: source.world,
			objects: source.objects,
			story: source.story,
			flow: source.flow,
			extensions: source.extensions
		};

	/** Replace only one private scenario's world for focused codec comparisons. */
	static function withWorld(source:Scenario, world:ScenarioWorld):Scenario
		return {
			formatVersion: source.formatVersion,
			requiredFeatures: source.requiredFeatures,
			optionalFeatures: source.optionalFeatures,
			id: source.id,
			assetPack: source.assetPack,
			messages: source.messages,
			title: source.title,
			mode: source.mode,
			environment: source.environment,
			world: world,
			objects: source.objects,
			story: source.story,
			flow: source.flow,
			extensions: source.extensions
		};

	static inline function transform(x:Int, y:Int, z:Int):caxecraft.scenario.ScenarioGeometry.ScenarioTransform
		return transformYaw(x, y, z, 0);

	static inline function transformYaw(x:Int, y:Int, z:Int, yawDegrees:Int):caxecraft.scenario.ScenarioGeometry.ScenarioTransform
		return {
			xMilli: x,
			yMilli: y,
			zMilli: z,
			yawDegrees: yawDegrees
		};

	static function hash(bytes:Bytes):Int {
		var value = 17;
		for (index in 0...bytes.length)
			value = value * 31 + bytes.get(index);
		return value;
	}

	static inline function id(value:String):ScenarioId
		return new ScenarioId(value);

	static inline function content(value:String):ContentId
		return new ContentId(value);

	static function require(condition:Bool, message:String):Void {
		if (!condition)
			throw message;
	}
}

private final class Registry implements ScenarioContentRegistry {
	public function new() {}

	public function supportsFeature(id:ContentId):Bool
		return id.text() == "caxecraft:core";

	public function isAirBlock(id:ContentId):Bool
		return id.text() == "caxecraft:air";

	public function hasBlock(id:ContentId):Bool
		return id.text() == "caxecraft:air" || id.text() == "caxecraft:stone";

	public function blockStorageCode(id:ContentId):Int {
		if (id.text() == "caxecraft:air")
			return 0;
		if (id.text() == "caxecraft:stone")
			return 3;
		return -1;
	}

	public function blockContentIdForStorageCode(code:Int):Null<ContentId>
		return code == 0 ? new ContentId("caxecraft:air") : code == 3 ? new ContentId("caxecraft:stone") : null;

	public function hasFluid(id:ContentId):Bool
		return id.text() == "caxecraft:water";

	public function hasItem(id:ContentId):Bool
		return id.text() == "caxecraft:item";

	public function itemStorageCode(id:ContentId):Int
		return -1;

	public function hasEntity(id:ContentId):Bool
		return id.text() == "caxecraft:entity" || isCompanion(id);

	public function isCompanion(id:ContentId):Bool
		return id.text() == "caxecraft:companion";

	public function hasNpc(id:ContentId):Bool
		return id.text() == "caxecraft:ivvy";

	public function hasPrefab(id:ContentId):Bool
		return id.text() == "caxecraft:small-house";

	public function hasStatefulObject(id:ContentId):Bool
		return id.text() == "caxecraft:mechanism";

	public function hasState(id:ContentId):Bool
		return id.text() == "caxecraft:active" || id.text() == "caxecraft:idle";

	public function statefulObjectHasState(objectType:ContentId, state:ContentId):Bool
		return hasStatefulObject(objectType) && hasState(state);

	public function hasEffect(id:ContentId):Bool
		return id.text() == "caxecraft:spark";

	public function hasSignal(id:ContentId):Bool
		return id.text() == "caxecraft:coverage-signal";

	public function maximumItemQuantity(id:ContentId):Int
		return 64;

	/** Every fixture item is only carried; focused rules read no other use. */
	public function itemDefinition(id:ContentId):Null<ItemDefinition>
		return hasItem(id) ? {
			id: id,
			maximumStack: maximumItemQuantity(id),
			use: NoItemUse,
			placedBlock: Air
		} : null;
}
