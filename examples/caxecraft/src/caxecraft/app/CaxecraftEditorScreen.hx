package caxecraft.app;

#if c
import caxecraft.content.RuntimeContentPack.RuntimeContentRegistry;
import caxecraft.content.EditorObjectCatalog.EditorObjectRecipe;
import caxecraft.editor.EditorBuildControls.EditorBuildObjectAction;
import caxecraft.editor.EditorBuildControls.EditorBuildObjectGrab;
import caxecraft.editor.EditorBuildControls.EditorBuildPrompt;
import caxecraft.editor.EditorBuildControls.EditorBuildTerrainAction;
import caxecraft.editor.EditorBuildControls.EditorBuildHotbarAction;
import caxecraft.editor.EditorBuildControls.EditorObjectShortcutAction;
import caxecraft.editor.EditorBuildControls.buildHotbarAction;
import caxecraft.editor.EditorBuildControls.buildPrompt as buildPromptFor;
import caxecraft.editor.EditorBuildControls.cycleBuildHotbarTool;
import caxecraft.editor.EditorBuildControls.nextObjectGrab;
import caxecraft.editor.EditorBuildControls.normalizeBuildPaletteCode;
import caxecraft.editor.EditorBuildControls.objectAction;
import caxecraft.editor.EditorBuildControls.objectGrabActive;
import caxecraft.editor.EditorBuildControls.objectGrabCandidate;
import caxecraft.editor.EditorBuildControls.objectPlacementDelta;
import caxecraft.editor.EditorBuildControls.buildToolTarget;
import caxecraft.editor.EditorBuildControls.objectShortcutAction;
import caxecraft.editor.EditorBuildControls.terrainAction;
import caxecraft.editor.EditorBuildControls.cycleBuildPaletteCode;
import caxecraft.editor.EditorBuildControls.pickBuildPaletteCode;
import caxecraft.editor.EditorBuildControls.toolForBuildHotbarSlot;
import caxecraft.editor.EditorBuildControls.usesDirectTerrainControls;
import caxecraft.content.CreatorWorldStore;
import caxecraft.content.CreatorWorldStore.CreatorWorldSaveResult;
import caxecraft.editor.CreatorWorldSession;
import caxecraft.editor.EditorCharacterWords.CharacterWordsEdit;
import caxecraft.editor.EditorCharacterWords.changedSentence;
import caxecraft.editor.EditorCharacterWords.characterWords;
import caxecraft.editor.EditorCharacterWords.EditorWordsOwner;
import caxecraft.editor.EditorCharacterWords.editWords;
import caxecraft.editor.EditorCharacterWords.onlyWordsDiffer;
import caxecraft.editor.EditorCharacterWords.sameWordsOwner;
import caxecraft.editor.EditorCharacterWords.wordsAreShared;
import caxecraft.editor.EditorCharacterWords.wordsOf;
import caxecraft.editor.EditorCharacterWords.writeNewWords;
import caxecraft.editor.EditorObjectRename.renamedObject;
import caxecraft.editor.EditorSession;
import caxecraft.editor.EditorTerrainRefresh.EditorTerrainRefreshRequest;
import caxecraft.editor.EditorTerrainRefresh.forBatch as terrainRefreshForBatch;
import caxecraft.editor.EditorTerrainRefresh.forCommand as terrainRefreshForCommand;
import caxecraft.editor.EditorTerrainRefresh.forTerrainChange as terrainRefreshForTerrainChange;
import caxecraft.editor.EditorTextAuthoring.EditorTextDocument;
import caxecraft.editor.EditorTextAuthoring.EditorTextDocumentError;
import caxecraft.editor.EditorTextAuthoring.EditorTextDocumentOpenResult;
import caxecraft.editor.EditorTextAuthoring.EditorTextEditResult;
import caxecraft.editor.EditorTextAssistance.applyEditorTextCompletion;
import caxecraft.editor.EditorTextAssistance.editorTextCompletions;
import caxecraft.editor.EditorTextAssistance.editorTextWorldReferences;
import caxecraft.editor.EditorEnvironment.EditorEnvironmentControl;
import caxecraft.editor.EditorEnvironment.EditorEnvironmentDirection;
import caxecraft.editor.EditorEnvironment.editEnvironment;
import caxecraft.editor.EditorEnvironment.firstEnvironmentControl;
import caxecraft.editor.EditorEnvironment.moveEnvironmentControl;
import caxecraft.editor.EditorAssetBrowser.EditorAssetCategory;
import caxecraft.editor.EditorAssetBrowser.EditorAssetEntry;
import caxecraft.editor.EditorAssetBrowser.EditorAssetThumbnail;
import caxecraft.editor.EditorAssetBrowser.EditorAssetUse;
import caxecraft.editor.EditorAssetBrowser.allEditorAssetCategories;
import caxecraft.editor.EditorAssetBrowser.availableEditorAssets;
import caxecraft.editor.EditorAssetBrowser.editorAssetHelp;
import caxecraft.editor.EditorAssetBrowser.editorAssetLabel;
import caxecraft.editor.EditorAssetBrowser.filterEditorAssets;
import caxecraft.editor.EditorAssetBrowser.moveEditorAssetSelection;
import caxecraft.editor.EditorFocus.EditorFocusTarget;
import caxecraft.editor.EditorFocus.initialFocus;
import caxecraft.editor.EditorFocus.leaveFocusOrder;
import caxecraft.editor.EditorFocus.mainFocusOrder;
import caxecraft.editor.EditorFocus.moreFocusOrder;
import caxecraft.editor.EditorFocus.moveFocus;
import caxecraft.editor.EditorFocus.ringControl;
import caxecraft.editor.EditorFocus.visibleControl;
import caxecraft.editor.EditorFlowProjection.EditorZoneRuleProjection;
import caxecraft.editor.EditorFlowProjection.EditorFlowNestedCard;
import caxecraft.editor.EditorFlowReferences.EditorFlowReferenceRole;
import caxecraft.editor.EditorFlowProjection.EditorFlowRuleProjection;
import caxecraft.editor.EditorFlowProjection.EditorFlowTraceProjection;
import caxecraft.editor.EditorFlowProjection.EditorFlowTraceRow;
import caxecraft.editor.EditorFlowProjection.EditorTriggerOverlap;
import caxecraft.editor.EditorFlowProjection.EditorFlowUiMessage;
import caxecraft.editor.EditorFlowProjection.flowCardCount;
import caxecraft.editor.EditorRuleCards.EditorRuleCard;
import caxecraft.editor.EditorRuleCards.EditorRulePicture;
import caxecraft.editor.EditorRuleCards.EditorRuleSentence;
import caxecraft.editor.EditorRuleCards.cutRuleName;
import caxecraft.editor.EditorRuleCards.editorRuleHasText;
import caxecraft.editor.EditorAreaRule.changeBeginning;
import caxecraft.editor.EditorAreaRule.firstConditionEdit;
import caxecraft.editor.EditorAreaRule.startCondition;
import caxecraft.editor.EditorNewRule.EditorNewWordsPlan;
import caxecraft.editor.EditorNewRule.EditorRuleOption;
import caxecraft.editor.EditorNewRule.moreWords;
import caxecraft.editor.EditorNewRule.newRuleStarts;
import caxecraft.editor.EditorNewRule.newRuleWithWords;
import caxecraft.editor.EditorNewRule.newWordsOptions;
import caxecraft.editor.EditorNewRule.ruleOptionCard;
import caxecraft.editor.EditorNewRule.talkPlaceOf;
import caxecraft.editor.EditorRuleCards.editorRuleNameLengths;
import caxecraft.editor.EditorRuleCards.editorRuleRepeatText;
import caxecraft.editor.EditorRuleCards.editorRuleSentences;
import caxecraft.editor.EditorRuleCards.editorRuleWordText;
import caxecraft.editor.EditorFieldText.editorFieldText;
import caxecraft.editor.EditorFieldText.isFieldUntouched;
import caxecraft.editor.EditorRuleCards.editorThingName;
import caxecraft.editor.EditorThingNames.editorShownName;
import caxecraft.editor.EditorThingNames.editorThingNames;
import caxecraft.editor.EditorThingNames.thingIdOfName;
import caxecraft.editor.EditorRuleCards.nextEditorRuleRepeat;
import caxecraft.editor.EditorRuleCards.withoutRuleCondition;
import caxecraft.app.EditorPlate.EditorRuleAction;
import caxecraft.app.EditorPlate.EditorRuleMark;
import caxecraft.app.EditorPlate.editorRuleAddPlaces;
import caxecraft.app.EditorPlate.editorRuleBar;
import caxecraft.app.EditorPlate.editorRuleMarkShows;
import caxecraft.app.EditorPlate.editorRuleCardArea;
import caxecraft.app.EditorPlate.editorRuleLineText;
import caxecraft.app.EditorPlate.editorRuleRoom;
import caxecraft.app.EditorPlate.editorRuleRowPlace;
import caxecraft.app.EditorPlate.isMarkedCard;
import caxecraft.app.EditorPlate.isMarkedRule;
import caxecraft.app.EditorPlate.ruleOfMark;
import caxecraft.app.EditorWidgets.editorRuleActionText;
import caxecraft.app.EditorWidgets.editorRuleCardLines;
import caxecraft.localization.EditorRuleMessage;
import caxecraft.editor.EditorFlowProjection.flowRuleReferencesObject;
import caxecraft.editor.EditorRuleCards.showsRuleOn;
import caxecraft.editor.EditorFlowProjection.retainLatestFlowTrace;
import caxecraft.editor.EditorFlowAuthoring.EditorFlowAuthoringResult;
import caxecraft.editor.EditorFlowAuthoring.EditorFlowCardAddress;
import caxecraft.editor.EditorFlowAuthoring.EditorFlowCardEdit;
import caxecraft.editor.EditorFlowAuthoring.EditorFlowSequenceAuthoringResult;
import caxecraft.editor.EditorFlowAuthoring.EditorFlowSequenceEdit;
import caxecraft.editor.EditorFlowAuthoring.applyFlowWorldPick;
import caxecraft.editor.EditorFlowAuthoring.applyFlowDocumentPick;
import caxecraft.editor.EditorFlowAuthoring.connectZone;
import caxecraft.editor.EditorFlowAuthoring.editFlowCard;
import caxecraft.editor.EditorFlowAuthoring.editFlowSequence;
import caxecraft.editor.EditorFlowAuthoring.isWorldPickableFlowRole;
import caxecraft.editor.EditorFlowAuthoring.nextZoneConnectionRuleId;
import caxecraft.editor.EditorFlowAuthoring.worldPickFor;
import caxecraft.editor.EditorFlowCardLibrary.EditorFlowActionChoice;
import caxecraft.editor.EditorFlowCardLibrary.EditorFlowContentChoices;
import caxecraft.editor.EditorFlowCardLibrary.EditorFlowEventChoice;
import caxecraft.editor.EditorFlowCardLibrary.EditorFlowPredicateChoice;
import caxecraft.editor.EditorFlowCardLibrary.actionCardChoices;
import caxecraft.editor.EditorFlowCardLibrary.editorFlowContentChoices;
import caxecraft.editor.EditorFlowCardLibrary.eventCardChoices;
import caxecraft.editor.EditorFlowCardLibrary.predicateCardChoices;
import caxecraft.app.CaxecraftFlowCardPanel.CaxecraftFlowCardPanelAction;
import caxecraft.app.CaxecraftFlowCardPanel.CaxecraftFlowCardPanelTarget;
import caxecraft.app.CaxecraftFlowCardPanel.CaxecraftFlowDocumentPanelAction;
import caxecraft.app.CaxecraftFlowCardPanel.CaxecraftFlowDocumentPanelTarget;
import caxecraft.app.CaxecraftFlowCardPanel.drawFlowCardPanel;
import caxecraft.app.CaxecraftFlowCardPanel.openSavedCard;
import caxecraft.app.CaxecraftFlowCardPanel.savedDocumentRow;
import caxecraft.editor.EditorChoiceWindow;
import caxecraft.app.CaxecraftFlowCardPanel.drawFlowDocumentPanel;
import caxecraft.app.CaxecraftFlowCardPanel.flowCardPanelActionAt;
import caxecraft.app.CaxecraftFlowCardPanel.flowCardPanelChoiceCount;
import caxecraft.app.CaxecraftFlowCardPanel.flowCardPanelOpen;
import caxecraft.app.CaxecraftFlowCardPanel.flowDocumentPanelActionAt;
import caxecraft.app.CaxecraftFlowCardPanel.flowDocumentPanelChoiceCount;
import caxecraft.app.CaxecraftFlowCardPanel.flowDocumentPanelOpen;
import caxecraft.app.CaxecraftFlowDefinitionPanel.CaxecraftFlowDefinitionPanelAction;
import caxecraft.app.CaxecraftFlowDefinitionPanel.CaxecraftFlowDefinitionRenameTarget;
import caxecraft.app.CaxecraftFlowDefinitionPanel.CaxecraftFlowDefinitionRow;
import caxecraft.app.CaxecraftFlowDefinitionPanel.drawFlowDefinitionPanel;
#if caxecraft_pilot
import caxecraft.app.CaxecraftFlowDefinitionPanel.finishedNameAction;
import caxecraft.scenario.CaxeFlowEventRegistry.FlowEventId;
import caxecraft.scenario.CaxeFlowEventRegistry.allFlowEventIds;
#end
import caxecraft.app.CaxecraftFlowDefinitionPanel.flowDefinitionActionAt;
import caxecraft.app.CaxecraftFlowDefinitionPanel.flowDefinitionRows;
import caxecraft.editor.EditorObjectDuplicate.duplicateObjectWithConnectedRules;
import caxecraft.editor.EditorObjectDelete.deleteObjectWithConnectedRules;
import caxecraft.editor.EditorObjectDelete.deletedObjectUse;
import caxecraft.editor.EditorObjectPresentation.EditorObjectVisual;
import caxecraft.editor.EditorObjectPresentation.visualFor as objectVisualFor;
import caxecraft.editor.EditorPresentation.EditorPresentationSnapshot;
import caxecraft.editor.EditorPresentation.EditorPresentationDetails;
import caxecraft.editor.EditorTypes.EditorMutationResult;
import caxecraft.editor.EditorTypes.EditorCommand;
import caxecraft.editor.EditorTypes.EditorError;
import caxecraft.editor.EditorTypes.EditorNodeRef;
import caxecraft.editor.EditorTypes.EditorObservation;
import caxecraft.editor.EditorTypes.EditorQuery;
import caxecraft.editor.EditorTypes.EditorSelection;
import caxecraft.editor.EditorTypes.EditorSelectionResult;
import caxecraft.editor.EditorTypes.EditorValidationResult;
import caxecraft.editor.EditorTypes.EditorValidationObservation;
import caxecraft.editor.EditorViewport.EditorViewportLayout;
import caxecraft.editor.EditorViewport.EditorViewportProjection;
import caxecraft.editor.EditorViewport.EditorTool;
import caxecraft.editor.EditorViewport.EditorToolCommandResult;
import caxecraft.editor.EditorViewport.EditorToolContext;
import caxecraft.editor.EditorViewport.boundsIntersectLayer;
import caxecraft.editor.EditorViewport.clampLayer;
import caxecraft.editor.EditorViewport.commandFor as commandForTool;
import caxecraft.editor.EditorViewport.layout as layoutPlan;
import caxecraft.editor.EditorViewport.pointAt as pointAtPlan;
import caxecraft.editor.EditorViewport.paletteCodeForBlock;
import caxecraft.editor.EditorViewport.patchProjectedVoxel as patchPlanVoxel;
import caxecraft.editor.EditorViewport.projectFromWorld;
import caxecraft.editor.EditorWorldViewport.EditorCameraPose;
import caxecraft.editor.EditorWorldViewport.EditorCameraInput;
import caxecraft.editor.EditorWorldViewport.EditorCameraMode;
import caxecraft.editor.EditorWorldViewport.EditorCameraState;
import caxecraft.editor.EditorWorldViewport.EditorObjectFacing;
import caxecraft.editor.EditorWorldViewport.EditorObjectGizmo;
import caxecraft.editor.EditorWorldViewport.EditorObjectGizmoKind;
import caxecraft.editor.EditorWorldViewport.EditorSelectionGizmo;
import caxecraft.editor.EditorWorldViewport.EditorWorldHit;
import caxecraft.editor.EditorWorldViewport.EditorWorldProjection;
import caxecraft.editor.EditorWorldViewport.EditorWorldVector;
import caxecraft.editor.EditorWorldViewport.cameraMode;
import caxecraft.editor.EditorWorldViewport.cameraPose;
import caxecraft.editor.EditorWorldViewport.cameraTarget;
import caxecraft.editor.EditorWorldViewport.cycleCameraMode;
import caxecraft.editor.EditorWorldViewport.focusCamera;
import caxecraft.editor.EditorWorldViewport.gizmoIntersectsLayer;
import caxecraft.editor.EditorWorldViewport.paletteCodeAtWorld;
import caxecraft.editor.EditorWorldViewport.patchProjectedVoxel;
import caxecraft.editor.EditorWorldViewport.pickObject;
import caxecraft.editor.EditorWorldViewport.pickWorld;
import caxecraft.editor.EditorWorldViewport.projectObjects;
import caxecraft.editor.EditorWorldViewport.projectSelection;
import caxecraft.editor.EditorWorldViewport.retargetOrbitCamera;
import caxecraft.editor.EditorWorldViewport.stepCamera;
import caxecraft.editor.EditorWorldViewport.surfaceTopAt;
import caxecraft.input.NavigationInput.NavigationCommand;
import caxecraft.localization.RuntimeUiCatalog;
import caxecraft.localization.UiTypes.LocaleCursor;
import caxecraft.localization.UiTypes.scenarioLocale;
import caxecraft.localization.UiTypes.UiMessage;
import caxecraft.localization.EditorScreenMessage;
import caxecraft.localization.EditorScreenMessage.EditorHelpDevice;
import caxecraft.localization.EditorScreenMessage.EditorHelpTopic;
import caxecraft.localization.EditorScreenMessage.editorConfirmKey;
import caxecraft.localization.EditorScreenMessage.editorHelpMessage;
import caxecraft.localization.EditorScreenMessage.nextEditorHelpDevice;
import caxecraft.localization.EditorScreenMessage.editorScreenArgumentCount;
import caxecraft.localization.WorldUiMessage;
import caxecraft.scenario.ScenarioGeometry.VoxelBounds;
import caxecraft.scenario.ScenarioGeometry.VoxelPoint;
import caxecraft.scenario.ScenarioGeometry.VoxelSize;
import caxecraft.scenario.CaxeFlow.FlowAction;
import caxecraft.scenario.CaxeFlow.FlowEvent;
import caxecraft.scenario.CaxeFlow.FlowPredicate;
import caxecraft.scenario.CaxeFlow.FlowRepeatPolicy;
import caxecraft.scenario.CaxeFlow.FlowRule;
import caxecraft.scenario.CaxeFlow.FlowSequence;
import caxecraft.scenario.CaxeFlow.FlowScope;
import caxecraft.scenario.CaxeFlow.FlowValue;
import caxecraft.scenario.CaxeFlowActionRegistry.flowActionDescriptor;
import caxecraft.scenario.CaxeFlowCopy.copyFlowRule;
import caxecraft.scenario.CaxeFlowCopy.copyFlowSequence;
import caxecraft.app.LevelProblem.lostTalkText;
import caxecraft.app.LevelProblem.stillUsedText;
import caxecraft.app.LevelProblem.stoppedRuleText;
import caxecraft.scenario.CaxeFlowRuntime.FlowFailure;
import caxecraft.scenario.CaxeFlowRuntime.FlowTraceEntry;
import caxecraft.scenario.ScenarioEnvironment;
import caxecraft.scenario.ScenarioEnvironment.ScenarioHorizonEdge;
import caxecraft.scenario.ScenarioId;
import caxecraft.scenario.ScenarioLimits;
import caxecraft.scenario.ScenarioId.isValidScenarioIdText;
import caxecraft.scenario.Scenario;
import caxecraft.gameplay.InventoryState;
import caxecraft.gameplay.StarterKit.reservePickupSpace;
import caxecraft.gameplay.StarterKit.starterInventory;
import caxecraft.scenario.ScenarioDiagnostic;
import caxecraft.scenario.LostTalk;
import caxecraft.scenario.ScenarioDiagnosticText.scenarioDiagnosticMessage;
import caxecraft.scenario.ContentId;
import caxecraft.scenario.ScenarioObject;
import caxecraft.scenario.ScenarioText;
import caxecraft.app.EditorLayout.EditorLayout;
import caxecraft.app.EditorLayout.EditorOpenPanel;
import caxecraft.app.EditorLayout.editorHelpButton;
import caxecraft.app.EditorLayout.editorPickerPanel;
import caxecraft.app.EditorGuide.guideIndex;
import caxecraft.app.EditorGuide.layerHintBox;
import caxecraft.app.EditorGuide.readGuide;
import caxecraft.app.CaxecraftFlowDefinitionPanel.flowDefinitionPanelArea;
import caxecraft.app.EditorLayout.editorBlockStrip;
import caxecraft.app.EditorLayout.editorLayout;
import caxecraft.app.EditorLayout.editorEnvironmentPanel;
import caxecraft.app.EditorLayout.editorEnvironmentRow;
import caxecraft.app.EditorLayout.editorEnvironmentSteps;
import caxecraft.app.EditorWidgets.drawEditorDialog;
import caxecraft.app.EditorLayout.area as editorArea;
import caxecraft.app.EditorWidgets.dialogButton;
import caxecraft.app.EditorWidgets.dialogStep;
import caxecraft.app.EditorWidgets.dialogTextSize;
import caxecraft.app.EditorLayout.editorLeaveLayout;
import caxecraft.app.EditorLayout.editorMainArea;
import caxecraft.app.EditorLayout.editorMoreArea;
import caxecraft.app.EditorLayout.editorMorePanel;
import caxecraft.app.EditorLayout.editorOpenPanel;
import caxecraft.app.EditorLayout.pointerAfterPictureChange;
import caxecraft.app.EditorLayout.EditorPicture;
import caxecraft.app.EditorLayout.EditorShownQuestion;
import caxecraft.app.EditorLayout.worldOwnsPoint;
import caxecraft.app.EditorPalette.EditorColor;
import caxecraft.app.EditorPlate.EditorCardTab;
import caxecraft.app.EditorPlate.EditorPlatePage;
import caxecraft.app.EditorPlate.EditorPlateWheel;
import caxecraft.app.EditorPlate.EditorRuleRow;
import caxecraft.app.EditorPlate.editorCardPlaces;
import caxecraft.app.EditorPlate.editorCardTabs;
import caxecraft.app.EditorPlate.editorChangeRows;
import caxecraft.app.EditorPlate.editorListPlaces;
import caxecraft.app.EditorPlate.editorPartOfRow;
import caxecraft.app.EditorPlate.editorPlatePage;
import caxecraft.app.EditorPlate.editorRowParts;
import caxecraft.app.EditorPlate.editorRuleRowHeight;
import caxecraft.app.EditorPlate.editorRuleRows;
import caxecraft.app.EditorPlate.editorTraceRows;
import caxecraft.app.EditorPlate.editorSayPlaces;
import caxecraft.app.EditorPlate.editorBackToRule;
import caxecraft.app.EditorPlate.editorOtherRuleRows;
import caxecraft.app.EditorPlate.nextEditorPlateWheel;
import caxecraft.app.EditorPlate.restingEditorPlateWheel;
import caxecraft.app.EditorPointer;
import caxecraft.app.EditorPointer.EditorGesture;
import caxecraft.app.EditorPointer.EditorPointerKind;
import caxecraft.app.EditorPointer.cancelEditorPointer;
import caxecraft.app.EditorPointer.initialEditorPointer;
import caxecraft.app.EditorPointer.nativeWidgetsMayPress;
import caxecraft.app.EditorPointer.nextEditorPointer;
import caxecraft.app.EditorPointer.pointsAt;
import caxecraft.app.EditorPointer.restEditorPointer;
import caxecraft.app.EditorPointer.tappedIn;
import caxecraft.app.EditorWidgets.EditorIcon;
import caxecraft.app.EditorWidgets.drawEditorBench;
import caxecraft.app.EditorWidgets.drawEditorButton;
import caxecraft.app.EditorWidgets.drawEditorDarkPlate;
import caxecraft.app.EditorWidgets.drawEditorFocus;
import caxecraft.app.EditorWidgets.drawEditorIcon;
import caxecraft.app.EditorWidgets.drawEditorPanel;
import caxecraft.app.EditorWidgets.drawEditorSentence;
import caxecraft.app.EditorWidgets.drawEditorPlate;
import caxecraft.app.EditorWidgets.drawEditorTextButton;
import caxecraft.app.EditorWidgets.drawEditorTool;
import caxecraft.app.EditorWidgets.drawEditorField;
import caxecraft.app.EditorWidgets.editorColor;
import caxecraft.app.EditorWidgets.shortEditorText;
import caxecraft.app.HudLayout.HudRectangle;
import caxecraft.app.HudLayout.HudTextBox;
import caxecraft.app.HudLayout.hudDialogueText;
import caxecraft.app.HudLayout.hudModalLayout;
import caxecraft.app.HudLayout.hudTextLineLimit;
import caxecraft.app.HudLayout.textBox;
import caxecraft.app.EditorObjectRenderer.drawEditorObject;
import caxecraft.app.EditorObjectRenderer.drawEditorAssetThumbnail;
import caxecraft.app.EditorObjectRenderer.EditorRenderResources;
import haxe.io.Bytes;
import raygui.GuiResult;
import raygui.GuiTextBoxState;
import raygui.Raygui;
import raylib.Camera3D;
import raylib.CameraProjection;
import raylib.Color;
import raylib.KeyboardKey;
import raylib.MouseButton;
import raylib.Raylib;
import raylib.Rlgl;
import raylib.Vector2;
import raylib.Vector3;

/** What the application should do after handling one editor frame. */
enum EditorScreenAction {
	StayInEditor;
	LeaveEditor;
	StartTestPlay(canonical:Bytes, inventory:InventoryState);
}

/** Leave both halves of a switch unmarked when its parent setting is absent. */
private enum EnvironmentReading {
	SwitchValue(enabled:Null<Bool>);
	NumberValue(value:String);
}

private enum EditorNotice {
	Ready;
	Valid;
	Invalid;
	InvalidReason(message:UiMessage);
	Testing;
	RulesStoppedInTest(failure:FlowFailure);
	Saved;

	/** Another window or program had the old number, so both versions exist. */
	SavedAsNumber(number:Int);

	SaveFailed;
	NoRoomToSave;

	/** The delete worked, but a talk or a rule still needs the deleted thing. */
	StillUsed(message:EditorScreenMessage, deleted:ScenarioId);

	/** A world keeps one player start: it cannot go or be copied, but it can move. */
	OneStart;

	/** A second companion was refused. */
	OneCompanion;

	/** The world did not take a typed sentence. It is still in its field. */
	WordsRefused;

	/** What Remove does, or did, with a whole rule. */
	RuleHint(message:EditorScreenMessage);
}

/** The one visible text field that receives the keys, or none. */
private enum EditorOpenField {
	NoOpenField;
	WorldNameField;
	ObjectNameField;
	SentenceField;
	RuleNameField;
	AssetSearchField;
	TextLineField;
}

/** Visible state of the isolated advanced-text draft. */
private enum EditorTextNotice {
	TextClean;
	TextDirty;
	TextInvalid;

	/** The rest of the world is on disk, but this text still has a mistake. */
	TextNotSaved;
}

/** One editable view over the same canonical editor draft. */
private enum abstract EditorWorkspaceView(Int) {
	var BuildView = 0;
	var PlanView = 1;
}

/** One bounded two-step gesture that fills a typed card from the world view. */
private enum EditorFlowWorldPickMode {
	NoFlowWorldPick;
	ConnectZoneWorldPick(zone:ScenarioId, revision:Int);
	ReplaceFlowReferenceWorldPick(zone:Null<ScenarioId>, rule:ScenarioId, card:EditorFlowCardAddress, referenceIndex:Int, revision:Int);
}

/** The words of one place, as they were read last. They are read again after each step. */
private typedef EditorSpeaker = {
	final owner:EditorWordsOwner;
	final locale:LocaleCursor;
	final revision:Int;

	/** One sentence after another, or `null` for a thing that cannot speak. */
	final words:Null<Array<String>>;

	/** True when a change makes a copy, because another place shows the same words. */
	final shared:Bool;
}

/** The sentences of all rules for one state of the level and one language. */
private typedef EditorRuleSentenceCache = {
	final locale:LocaleCursor;
	final revision:Int;
	final sentences:Array<EditorRuleSentence>;
}

/** What the open list of choices asks for. */
private enum EditorRuleQuestion {
	HowBegins;

	/** What a new rule with this beginning does first. */
	WhatHappens(event:FlowEvent);

	/** What an existing rule does in addition. */
	WhatElse(rule:ScenarioId);
}

/**
 * An open list of choices for a new rule or a new action.
 *
 * It belongs to one state of the level. Undo, Redo, and every other change give the level
 * a new revision, and then the list is gone. Nothing of it is in the level before the end.
 */
private typedef EditorRuleChoice = {
	/** The thing whose rules were open, or `null` on the page of the other rules. */
	final thing:Null<ScenarioId>;

	final question:EditorRuleQuestion;
	final revision:Int;
	final locale:LocaleCursor;
	final options:Array<EditorRuleOption>;
	final cards:Array<EditorRuleCard>;

	/** Row that showed before, so that Back returns to it. */
	final rowBefore:Int;
}

/** The card of a rule whose sentences are open. */
private typedef EditorRuleWords = {
	final rule:ScenarioId;

	/** Position of the action that shows them. */
	final action:Int;
}

/** The sentence that the field of the Say side holds. */
private typedef EditorSentenceTarget = {
	final owner:EditorWordsOwner;
	final locale:LocaleCursor;
	final index:Int;

	/** Accepted words, before any typing. */
	final text:String;

	/** False for a sentence that has no room in the field. It only shows. */
	final editable:Bool;
}

/** Bytes for the name of the world or of a thing, and its end mark. */
private inline final NAME_FIELD_BYTES:Int = 64;

/** Bytes for one typed sentence and its end mark. The bubble of the game shows less than this. */
private inline final SENTENCE_BYTES:Int = 1024;

/** One object or world point that Orbit keeps in view. */
private typedef EditorCameraFocus = {
	final target:EditorWorldVector;
	final orbitDistance:Float;
}

/** The exact baseline exists only after the editor opens a valid document. */
/**
 * Native visual editor over the real renderer-independent editor session.
 *
 * This stateful class owns one mutable draft/session and small presentation
 * state. Raygui remains immediate-mode: every frame redraws controls, while
 * `EditorSession` continues to own validation, undo/redo, and the editing
 * lock. The application owns the disposable ordinary-engine runtime. The
 * screen opens a copy of the active level bytes. A cached
 * `EditorWorldProjection` stores exact terrain cells, object gizmos, and the
 * content-logic count. For a playable world shape, Build gives a read-only copy
 * to the ordinary `TerrainRenderer`. Custom-size drafts use a compact overview
 * until they fit a shape that play accepts. Steady frames never serialize the
 * draft or maintain a second editable world.
 *
 * The base-pack IDs and Raylib colors below belong at this Caxecraft
 * composition edge; the reusable editor package knows neither. Build and Plan
 * are two views over one draft, selection, active tool, and history. The first
 * child-facing slice edits terrain and creates checkpoints, pack objects, and
 * one-cell trigger volumes. Creators can move objects by whole cells and rotate
 * transform-backed objects in quarter turns. They can also resize trigger
 * volumes by one cell on each axis. The reducer rejects a size outside the
 * finite world. A selected trigger shows its registry-backed WHEN / IF / DO
 * cards. Their compact controls replace conditions, insert, replace, move, or
 * remove actions, and bind typed world references. These edits write the same
 * typed rules that Advanced mode uses. Native source save and bounded
 * horizontal layer controls are available.
 * Test Play uses a disposable game runtime and keeps the editor workspace.
 */
final class CaxecraftEditorScreen {
	final contentRegistry:RuntimeContentRegistry;
	final uiCatalog:RuntimeUiCatalog;

	/** Borrowed text owner. The application creates it and releases it after the last frame. */
	final ui:UiText;

	final world:CreatorWorldSession;
	final terrainPresentation:EditorTerrainPresentation;
	var session:Null<EditorSession>;
	var notice:EditorNotice;
	var presentationDraft:Null<EditorPresentationSnapshot>;
	var flowAuthoringDraft:Null<Scenario>;
	var flowAuthoringRevision:Int;
	var projection:Null<EditorWorldProjection>;
	var planProjection:Null<EditorViewportProjection>;
	var objectGizmos:Array<EditorObjectGizmo>;

	/** Names of the same things for the card and the list, in the same order. */
	var thingNames:Array<String>;

	var objectVisuals:Array<EditorObjectVisual>;
	var flowRuleCount:Int;
	var flowRules:Array<EditorFlowRuleProjection>;
	var zoneRuleLinks:Array<EditorZoneRuleProjection>;
	var flowOverlaps:Array<EditorTriggerOverlap>;
	var lostTalk:Null<LostTalk>;
	var flowTrace:EditorFlowTraceProjection;
	var flowWorldPickMode:EditorFlowWorldPickMode;
	var flowCardLibraryTarget:CaxecraftFlowCardPanelTarget;
	final flowCardWindow:EditorChoiceWindow;
	var flowDocumentPickMode:CaxecraftFlowDocumentPanelTarget;
	final flowDocumentWindow:EditorChoiceWindow;
	var flowDefinitionsOpen:Bool;
	var flowDefinitionSelection:Int;
	final flowDefinitionName:Null<GuiTextBoxState>;
	var flowDefinitionRenameTarget:CaxecraftFlowDefinitionRenameTarget;
	final flowContentChoices:EditorFlowContentChoices;
	var camera:Null<EditorCameraState>;
	var selection:Null<VoxelBounds>;
	var selectionGizmo:Null<EditorSelectionGizmo>;
	var selectedObjectGizmoIndex:Int;
	var focusedControl:EditorFocusTarget;
	var workspaceView:EditorWorkspaceView;

	/** Mouse input of this frame. A finger can fill the same value later. */
	var pointer:EditorPointer;

	/** Language of the last picture. A new character speaks it. */
	var shownLocale:LocaleCursor;

	/** Device that Ivvy's sentence speaks about: the one that the player used last. */
	var helpDevice:EditorHelpDevice;

	/** Only the guide sees input while a topic is open. */
	var guidePage:Int = -1;

	/** What the next tap in the world would do. The world view renews it in each frame. */
	var worldPrompt:EditorBuildPrompt;

	/** True for one frame when Enter uses the chosen tool in the middle of the view. */
	var useAtCenter:Bool;

	/** True while the panel with the less used controls is open. */
	var morePanelOpen:Bool;

	/** What the frame before showed. A change starts the short rest of the pointer. */
	var lastPicture:EditorPicture;

	/** Place of Ivvy's bubble in the last picture, or `null` before the first one. */
	var sentencePlace:Null<HudRectangle>;

	/** Field that starts typing in the next frame; see `startTypingLater`. */
	var waitingField:EditorOpenField;

	var objectGrab:EditorBuildObjectGrab;
	var editLayerY:Int;
	var activeTool:EditorTool;
	var groundPaletteCode:Int;
	final assetCategories:Array<EditorAssetCategory>;
	final assetEntries:Array<EditorAssetEntry>;

	/** The blocks among all assets, in the order of the row above the workbench. */
	final blockEntries:Array<EditorAssetEntry>;

	final assetSearch:Null<GuiTextBoxState>;
	var assetBrowserOpen:Bool;
	var assetCategory:EditorAssetCategory;
	var assetSelection:Int;
	var assetQuery:String;
	var visibleAssets:Array<EditorAssetEntry>;
	var selectedObjectAsset:Null<EditorAssetEntry>;
	var textWorkspaceOpen:Bool;
	var textDocument:Null<EditorTextDocument>;
	var textBaseRevision:Int;
	var textSelectedLine:Int;
	var textScrollLine:Int;
	var textDiagnostics:Array<ScenarioDiagnostic>;
	var textNotice:EditorTextNotice;
	final textLineEditor:Null<GuiTextBoxState>;

	/** The card of the chosen thing is open. `platePage` tells what really shows. */
	var detailsOpen:Bool;

	/** The list of the world is in front of the card. */
	var worldListOpen:Bool;

	/** The open list shows the rules that no thing shows, instead of the names. */
	var otherRulesOpen:Bool;

	/** Side of the card. It stays while the creator goes from thing to thing. */
	var cardTab:EditorCardTab;

	/** X goes back to the list, because the card was opened there. */
	var cardFromList:Bool;

	/** Position of the thing that the visible part of the list holds. */
	var listShown:Int;

	/** Position of the row that the visible part of the rules holds. */
	var ruleRowShown:Int;

	/** Save the exact card page while reading the last run. Null means normal editing. */
	var rowBeforeLog:Null<Int> = null;

	/** Wheel movement over the plate that is not a whole step yet. */
	var plateWheel:EditorPlateWheel;

	/** New rule that the Rules side shows next. */
	var ruleToShow:Null<ScenarioId>;

	/** The marked card or rule on the Rules side, or `null`. */
	var ruleMark:Null<EditorRuleMark>;

	/** The card whose sentences are open in the place of the rules, or `null`. */
	var ruleWords:Null<EditorRuleWords>;

	/** The open list of choices, or `null`. Ask `openChoice`, because it can be out of date. */
	var ruleChoice:Null<EditorRuleChoice>;

	/** True after a change gave the open words a copy of their own. */
	var wordsCopied:Bool;

	/** Rules of the level as sentences, made again only after a change of the level or the language. */
	var ruleSentences:Null<EditorRuleSentenceCache>;

	var environmentPanelOpen:Bool;
	var environmentControl:EditorEnvironmentControl;
	var environment:Null<ScenarioEnvironment>;
	var leavePromptOpen:Bool;

	/** Control that had the focus before the question opened. */
	var focusBeforeQuestion:EditorFocusTarget;

	/** Number that the last moved save received, or zero; see `movedToNumber`. */
	var movedNumber:Int;

	/** True when the open question came from closing the game window. */
	var leavingClosesGame:Bool;

	/** True while the same question asks about discarding typed text instead of leaving. */
	var discardingText:Bool;

	var previewPoint:Null<VoxelPoint>;
	var previewRevision:Int;
	var previewTool:EditorTool;
	var previewPaletteCode:Int;
	var previewAllowed:Bool;

	#if caxecraft_pilot
	/** Newly dirty terrain chunks from the most recent incremental editor refresh. */
	var pilotTerrainPatchDirtyChunks:Int = 0;

	/** True when the most recent requested voxel patch had to rebuild all terrain. */
	var pilotTerrainPatchFellBack:Bool = false;

	/** Total synchronous time spent refreshing presentation that retained terrain. */
	var pilotKeepTerrainRefreshMicroseconds:Int = 0;

	/** Number of retained-terrain refreshes included in the pilot timing. */
	var pilotKeepTerrainRefreshCount:Int = 0;

	/** Total synchronous time spent refreshing one accepted terrain voxel. */
	var pilotVoxelRefreshMicroseconds:Int = 0;

	/** Number of one-voxel refreshes included in the pilot timing. */
	var pilotVoxelRefreshCount:Int = 0;

	/** Total synchronous time for one object undo and matching redo. */
	var pilotHistoryRoundTripMicroseconds:Int = 0;

	/** Total synchronous time for one terrain undo and matching redo. */
	var pilotTerrainHistoryRoundTripMicroseconds:Int = 0;
	#end

	/**
	 * Owns the temporary native editing bytes for the authored scenario title.
	 *
	 * Raygui edits this buffer during one frame, but `EditorSession` remains the
	 * document owner. Leaving edit mode submits one revision-checked `SetTitle`
	 * command, so validation, canonical CAXEMAP output, undo, and redo all see
	 * the same change. Rejected input is replaced with the accepted draft title.
	 */
	final worldName:Null<GuiTextBoxState>;

	/** Temporary native buffer for the selected object's canonical identity. */
	final objectName:Null<GuiTextBoxState>;

	/** True while the object name field shows a name that the world refused. */
	var objectNameRefused:Bool;

	/** Rule name that the world refused last, or empty text. */
	var refusedRuleName:String;

	/** Stable object whose identity currently appears in `objectName`. */
	var objectNameTarget:Null<ScenarioId>;

	/** Temporary native buffer for one sentence of a character or of a card. */
	final sentence:Null<GuiTextBoxState>;

	/** The sentence in that buffer, or `null` before the first one. */
	var sentenceTarget:Null<EditorSentenceTarget>;

	/** True while the field shows a sentence that the world refused. */
	var sentenceRefused:Bool;

	/** Position of the sentence that the Say side shows. */
	var sentenceShown:Int;

	/** Last answer of `wordsAt`. */
	var speaker:Null<EditorSpeaker>;

	/** Start with one world that the player owns; the shipped levels stay out of reach. */
	public function new(contentRegistry:RuntimeContentRegistry, uiCatalog:RuntimeUiCatalog, ui:UiText, world:CreatorWorldSession) {
		this.ui = ui;
		this.contentRegistry = contentRegistry;
		this.uiCatalog = uiCatalog;
		this.world = world;
		terrainPresentation = new EditorTerrainPresentation();
		session = world.workspace();
		notice = Ready;
		presentationDraft = null;
		flowAuthoringDraft = null;
		flowAuthoringRevision = -1;
		projection = null;
		planProjection = null;
		objectGizmos = [];
		thingNames = [];
		objectVisuals = [];
		flowRuleCount = 0;
		flowRules = [];
		zoneRuleLinks = [];
		flowOverlaps = [];
		lostTalk = null;
		flowTrace = {rows: [], truncated: false};
		flowWorldPickMode = NoFlowWorldPick;
		flowCardLibraryTarget = NoFlowCardPanel;
		flowCardWindow = new EditorChoiceWindow();
		flowDocumentPickMode = NoFlowDocumentPanel;
		flowDocumentWindow = new EditorChoiceWindow();
		flowDefinitionsOpen = false;
		flowDefinitionSelection = 0;
		flowDefinitionName = GuiTextBoxState.create(96);
		flowDefinitionRenameTarget = NoFlowDefinitionRename;
		objectNameRefused = false;
		refusedRuleName = "";
		flowContentChoices = editorFlowContentChoices(contentRegistry);
		camera = null;
		selection = null;
		selectionGizmo = null;
		selectedObjectGizmoIndex = -1;
		focusedControl = initialFocus();
		workspaceView = BuildView;
		// A double click on a world in the list must not work in the new editor.
		pointer = restEditorPointer(initialEditorPointer());
		shownLocale = LocaleCursor.Locale0;
		helpDevice = MouseHelp;
		worldPrompt = NoBuildTarget;
		useAtCenter = false;
		morePanelOpen = false;
		lastPicture = {
			panel: NoPanel,
			page: NoPage,
			tab: ChangeTab,
			chosen: -1,
			placeChosen: false,
			cards: -1,
			question: NoQuestion
		};
		sentencePlace = null;
		waitingField = NoOpenField;
		focusBeforeQuestion = initialFocus();
		objectGrab = NoObjectGrab;
		editLayerY = 0;
		activeTool = SelectTool;
		groundPaletteCode = -1;
		assetCategories = allEditorAssetCategories();
		assetEntries = availableEditorAssets(contentRegistry, uiCatalog);
		blockEntries = [
			for (entry in assetEntries)
				if (entry.category == EditorAssetCategory.TerrainAssets) entry
		];
		assetSearch = GuiTextBoxState.create(64);
		assetBrowserOpen = false;
		assetCategory = EditorAssetCategory.TerrainAssets;
		assetSelection = 0;
		assetQuery = "";
		visibleAssets = filterEditorAssets(assetEntries, assetCategory, assetQuery);
		selectedObjectAsset = firstObjectAsset(assetEntries);
		textWorkspaceOpen = false;
		textDocument = null;
		textBaseRevision = -1;
		textSelectedLine = 0;
		textScrollLine = 0;
		textDiagnostics = [];
		textNotice = TextClean;
		textLineEditor = GuiTextBoxState.create(EditorTextDocument.MAX_LINE_BYTES + 1);
		detailsOpen = false;
		worldListOpen = false;
		otherRulesOpen = false;
		cardTab = ChangeTab;
		cardFromList = false;
		listShown = 0;
		ruleRowShown = 0;
		ruleToShow = null;
		ruleMark = null;
		ruleWords = null;
		ruleChoice = null;
		wordsCopied = false;
		ruleSentences = null;
		plateWheel = restingEditorPlateWheel();
		environmentPanelOpen = false;
		environmentControl = firstEnvironmentControl();
		environment = null;
		leavePromptOpen = false;
		movedNumber = 0;
		leavingClosesGame = false;
		discardingText = false;
		previewPoint = null;
		previewRevision = -1;
		previewTool = SelectTool;
		previewPaletteCode = -1;
		previewAllowed = false;
		worldName = GuiTextBoxState.create(NAME_FIELD_BYTES);
		objectName = GuiTextBoxState.create(NAME_FIELD_BYTES);
		objectNameTarget = null;
		sentence = GuiTextBoxState.create(SENTENCE_BYTES);
		sentenceTarget = null;
		sentenceRefused = false;
		sentenceShown = 0;
		speaker = null;
		refreshProjection(true, RefreshAllTerrain);
	}

	/**
	 * Draw one responsive editor frame and apply device-neutral navigation.
	 *
	 * The application supplies controller or pilot navigation as one semantic
	 * command. This screen reads keyboard input into the same command set, then
	 * routes both sources through `applyNavigation`.
	 */
	public function draw(locale:LocaleCursor, externalNavigation:NavigationCommand, resources:EditorRenderResources):EditorScreenAction {
		shownLocale = locale;
		final before = openPanel();
		final action = drawFrame(locale, externalNavigation, resources);
		if (guidePage < 0 && openPanel() == before && action.match(StayInEditor)) {
			final layout = editorLayout(Raylib.GetScreenWidth(), Raylib.GetScreenHeight());
			final button = guideButtonFor(before, layout);
			if (button != null)
				dialogButton(ui, pointer, button, "?", Sun);
		}
		// The lock belongs to all of raygui, so other screens must not inherit it.
		Raygui.Unlock();
		return action;
	}

	/** Do the work of one frame. Only `draw` calls this, because raygui can stay locked here. */
	function drawFrame(locale:LocaleCursor, externalNavigation:NavigationCommand, resources:EditorRenderResources):EditorScreenAction {
		final width = Raylib.GetScreenWidth();
		final height = Raylib.GetScreenHeight();
		final layout = editorLayout(width, height);
		final mouseUsed = readPointer(layout);
		final button = guideButtonFor(openPanel(), layout);
		final requested = Raylib.IsKeyPressed(KeyboardKey.F1);
		if (guidePage >= 0) {
			guidePage = requested ? -1 : readGuide(ui, resources, uiCatalog, locale, pointer, guidePage, externalNavigation);
			if (guidePage < 0)
				pointer = restEditorPointer(pointer);
			return StayInEditor;
		}
		if (requested || (button != null && tappedIn(pointer, button))) {
			pointer = restEditorPointer(pointer);
			guidePage = readGuide(ui, resources, uiCatalog, locale, pointer, guideIndex(guideTopic()), NavigationCommand.None);
			return StayInEditor;
		}
		finishHiddenText();
		startWaitingField();
		if (letterWorksIn(TextPanel) && Raylib.IsKeyPressed(KeyboardKey.T)) {
			if (textWorkspaceOpen)
				closeTextWorkspace();
			else
				openTextWorkspace();
		}
		if (letterWorksIn(AssetPanel) && Raylib.IsKeyPressed(KeyboardKey.B)) {
			if (assetBrowserOpen)
				closeAssetBrowser();
			else
				openAssetBrowser();
		}
		if (!assetBrowserOpen && !textWorkspaceOpen && !flowCardLibraryOpen() && !flowDocumentPickerOpen() && !flowDefinitionsOpen && saveShortcutPressed())
			requestSave();
		final keyboardNavigation = readKeyboardNavigation();
		final navigation = externalNavigation != NavigationCommand.None ? externalNavigation : keyboardNavigation;
		helpDevice = nextEditorHelpDevice(helpDevice, {
			mouse: mouseUsed,
			focusKey: keyboardNavigation != NavigationCommand.None,
			anyKey: helpDevice == PadHelp && editorKeyDown(),
			pad: externalNavigation != NavigationCommand.None
		});
		if (pointer.pressed || navigation != NavigationCommand.None)
			forgetNews();
		final navigationAction = applyNavigation(navigation);
		switch navigationAction {
			case StayInEditor:
			case LeaveEditor | StartTestPlay(_, _):
				return navigationAction;
		}
		final shortcutInputAvailable = openPanel() == NoPanel && openField() == NoOpenField;
		switch objectShortcutAction({
			inputAvailable: shortcutInputAvailable,
			buildActive: workspaceView == BuildView,
			selectToolActive: activeTool == SelectTool,
			objectSelected: selectedObjectIndex() >= 0,
			objectHeld: objectGrabActive(objectGrab),
			duplicatePressed: duplicateShortcutPressed(),
			deletePressed: Raylib.IsKeyPressed(KeyboardKey.Backspace)
		}) {
			case NoObjectShortcut:
			case DuplicateSelectedObject:
				duplicateSelectedObject();
			case DeleteSelectedObject:
				deleteSelectedObject();
		}
		Raylib.ClearBackground(Color.rgba(12, 28, 36));
		// The window can close while a full-screen panel is open. The question
		// must stay visible then, and the panel keeps its own unfinished input.
		if (leavePromptOpen
			&& (textWorkspaceOpen || assetBrowserOpen || environmentPanelOpen || flowCardLibraryOpen() || flowDocumentPickerOpen() || flowDefinitionsOpen))
			return drawLeavePrompt(locale, width, height, resources);
		guardNativeWidgets({
			x: 0,
			y: 0,
			width: width,
			height: height
		});
		if (textWorkspaceOpen) {
			drawTextWorkspace(locale, width, height, resources);
			return StayInEditor;
		}
		if (assetBrowserOpen) {
			drawAssetBrowser(locale, width, height, resources);
			return StayInEditor;
		}
		if (environmentPanelOpen) {
			drawEnvironmentPanel(locale, width, height, resources);
			return StayInEditor;
		}
		if (flowCardLibraryOpen()) {
			final draft = currentDraftScenario();
			if (draft == null)
				flowCardLibraryTarget = NoFlowCardPanel;
			else {
				applyFlowCardPanelAction(drawFlowCardPanel(ui, pointer, resources, uiCatalog, locale, flowCardLibraryTarget, draft, flowContentChoices,
					flowCardWindow, width, height));
			}
			return StayInEditor;
		}
		if (flowDocumentPickerOpen()) {
			final draft = currentDraftScenario();
			if (draft == null)
				flowDocumentPickMode = NoFlowDocumentPanel;
			else {
				applyFlowDocumentPanelAction(drawFlowDocumentPanel(ui, pointer, resources, uiCatalog, locale, flowDocumentPickMode, draft, flowDocumentWindow,
					width, height));
			}
			return StayInEditor;
		}
		if (flowDefinitionsOpen) {
			final draft = currentDraftScenario();
			if (draft == null)
				flowDefinitionsOpen = false;
			else {
				final wheel = Raylib.GetMouseWheelMove().toFloat();
				if (wheel != 0.0)
					flowDefinitionSelection = movePaletteSelection(flowDefinitionSelection, flowDefinitionRows(draft, flowContentChoices.states).length,
						wheel > 0.0 ? -1 : 1);
				applyFlowDefinitionPanelAction(drawFlowDefinitionPanel(ui, pointer, resources, uiCatalog, locale, draft, flowContentChoices.states,
					flowDefinitionSelection, flowDefinitionRenameTarget, flowDefinitionName, refusedRuleName, width, height));
			}
			return StayInEditor;
		}
		// The question and the More panel cover the controls below them.
		final pressed = leavePromptOpen ? null : pressedControl(layout, width, height);
		if (pressed != null) {
			final action = usePressedControl(pressed);
			switch action {
				case StayInEditor:
				case LeaveEditor | StartTestPlay(_, _):
					return action;
			}
		}
		if (worldHasKeys())
			selectBuildHotbarTool(wheelDirection(layout));
		if (workspaceView == BuildView)
			drawWorldViewport(locale, layout, resources);
		else
			drawPlanViewport(layout);
		useAtCenter = false;
		drawEditorControls(locale, layout, resources);
		return switch openPanel() {
			case LeaveQuestion: drawLeavePrompt(locale, width, height, resources);
			case MorePanel:
				drawMorePanel(locale, width, height, resources);
				StayInEditor;
			case _: StayInEditor;
		};
	}

	/** Put help next to the controls that own input, including over a side card. */
	function guideButtonFor(panel:EditorOpenPanel, layout:EditorLayout):Null<HudRectangle> {
		final width = Raylib.GetScreenWidth();
		final height = Raylib.GetScreenHeight();
		final frame = switch panel {
			case NoPanel: return editorHelpButton(layout);
			case LeaveQuestion: return null;
			case MorePanel:
				final menu = editorMorePanel(width, height);
				return editorArea(menu.x + menu.width - (layout.compact ? 190 : 220), menu.y + 8, 38, 34);
			case TextPanel: return editorArea(width - 196, 29, 38, 32);
			case AssetPanel:
				final w = width - 64 < 880 ? width - 64 : 880;
				final h = height - 64 < 620 ? height - 64 : 620;
				return editorArea(Std.int((width + w) / 2) - 60, Std.int((height - h) / 2) + 5, 38, 32);
			case EnvironmentPanel: editorEnvironmentPanel(width, height);
			case FlowCardPanel: editorPickerPanel(width, height, false);
			case FlowDocumentPanel: editorPickerPanel(width, height, true);
			case FlowDefinitionPanel: flowDefinitionPanelArea(width, height);
		};
		return editorArea(frame.x + frame.width - 162, frame.y + 5, 38, 32);
	}

	/** The frontmost question wins over any tool or card behind it. */
	function guideTopic():UiMessage {
		return switch openPanel() {
			case MorePanel: GuideLayers;
			case EnvironmentPanel: GuideSky;
			case LeaveQuestion: GuideSave;
			case AssetPanel: GuideThings;
			case TextPanel | FlowDefinitionPanel: GuideAdvanced;
			case FlowDocumentPanel: GuideTarget;
			case FlowCardPanel: switch flowCardLibraryTarget {
					case WhenFlowCardPanel(_, _) | IfFlowCardPanel(_, _) | NestedIfFlowCardPanel(_, _, _): GuideWhen;
					case _: GuideThen;
				}
			case NoPanel:
				if (rowBeforeLog != null) GuidePlay; else if (flowWorldPickActive()) GuideTarget; else if (wordsShow()) GuideSay; else if (ruleChoice != null)
					GuideRules; else switch platePage() {
					case OtherRulesPage: GuideRules;
					case CardPage if (shownCardTab() == RulesTab): GuideRules;
					case CardPage if (shownCardTab() == SayTab): GuideSay;
					case CardPage if (selectedObjectIndex() >= 0
						&& objectGizmos[selectedObjectIndex()].kind == TriggerZoneGizmo): GuideArea;
					case CardPage | ListPage: GuideChange;
					case PlacePage | NoPage:
						if (workspaceView != BuildView) GuideLayers; else switch activeTool {
							case TriggerZoneTool: GuideArea;
							case CatalogObjectTool | CheckpointTool: GuideThings;
							case SelectTool: GuideChange;
							case _: GuideBuild;
						}
				}
		}
	}

	/** Name the panel in front. This is the one answer for drawing, clicks, and keys. */
	function openPanel():EditorOpenPanel
		return editorOpenPanel({
			question: leavePromptOpen,
			text: textWorkspaceOpen,
			assets: assetBrowserOpen,
			environment: environmentPanelOpen,
			flowCards: flowCardLibraryOpen(),
			flowDocuments: flowDocumentPickerOpen(),
			flowDefinitions: flowDefinitionsOpen,
			more: morePanelOpen
		});

	/** True when a letter key may open one panel, or close it again. */
	function letterWorksIn(panel:EditorOpenPanel):Bool {
		final shown = openPanel();
		return (shown == NoPanel || shown == panel) && openField() == NoOpenField && !shortcutModifierDown();
	}

	/** Let the raygui widgets inside one area use the mouse only when the press belongs to them. */
	function guardNativeWidgets(area:HudRectangle):Void {
		if (nativeWidgetsMayPress(pointer, area))
			Raygui.Unlock();
		else
			Raygui.Lock();
	}

	/**
	 * Count what moves the buttons on the open side of the rules or of a card: cards or sentences.
	 *
	 * The pointer rests after a change, so a second click on Remove takes nothing more.
	 */
	function cardRowCount(tab:EditorCardTab):Int {
		final words = wordsShow() ? shownWords() : null;
		if (words != null)
			return words.length;
		if (platePage() == OtherRulesPage)
			return shownRuleRows().length;
		final index = selectedObjectIndex();
		if (tab != RulesTab || index < 0)
			return -1;
		final gizmo = objectGizmos[index];
		if (openChoice() != null)
			return shownRuleRows().length;
		// A mark on a card of text adds the rows inside it, which moves the buttons below too.
		return flowCardCount(gizmo.id, gizmo.kind == TriggerZoneGizmo, flowRules, flowOverlaps) + ruleRowsOf(gizmo).length;
	}

	/**
	 * Read the mouse once for this frame.
	 *
	 * Every rule of this screen uses `pointer` and not the device. A press that ends
	 * typing in a field does nothing in the world, because the child only wanted to
	 * leave the field. A window that loses the focus also takes the press back.
	 *
	 * This is also the only place that starts the rest after a change of the picture.
	 * Whatever changed it, the end of the same press and a second click do nothing.
	 *
	 * Returns true when the player used the mouse in this frame.
	 */
	function readPointer(layout:EditorLayout):Bool {
		#if caxecraft_pilot_editor_shell
		// Aim at the middle of the terrain between scripted taps. This keeps
		// the block preview visible and the desktop cursor out of screenshots.
		final mouse = Vector2.fromFloat(Raylib.GetScreenWidth() * 0.5, Raylib.GetScreenHeight() * 0.5);
		final focused = false;
		#else
		final mouse = Raylib.GetMousePosition();
		final focused = Raylib.IsWindowFocused();
		#end
		final chosen = selectedObjectIndex();
		final page = platePage();
		final tab = wordsShow() ? SayTab : shownCardTab();
		final picture:EditorPicture = {
			panel: openPanel(),
			page: page,
			tab: tab,
			chosen: chosen,
			placeChosen: selection != null,
			cards: page == CardPage || page == OtherRulesPage ? cardRowCount(tab) : -1,
			question: shownQuestion()
		};
		pointer = pointerAfterPictureChange(pointer, lastPicture, picture, layout);
		lastPicture = picture;
		pointer = nextEditorPointer(pointer, {
			kind: MousePointer,
			x: Std.int(mouse.x.toFloat()),
			y: Std.int(mouse.y.toFloat()),
			down: focused && Raylib.IsMouseButtonDown(MouseButton.Left),
			secondDown: focused && Raylib.IsMouseButtonDown(MouseButton.Right),
			otherFinger: false,
			longPressWorks: workspaceView == BuildView && activeTool == PaintTool && worldOwns(layout, pointer.pressX, pointer.pressY),
			seconds: Raylib.GetFrameTime().toFloat()
		}, layout.slack);
		final used = pointer.pressed
			|| pointer.moveX != 0
			|| pointer.moveY != 0
			|| (focused && (Raylib.IsMouseButtonDown(MouseButton.Right) || Raylib.GetMouseWheelMove().toFloat() != 0.0));
		final endsTyping = pointer.pressed && openField() != NoOpenField && worldOwns(layout, pointer.x, pointer.y);
		if (!focused || endsTyping)
			pointer = cancelEditorPointer(pointer);
		return used;
	}

	/** True while the player holds a key of this screen that does not move the focus. */
	static function editorKeyDown():Bool
		return Raylib.IsKeyDown(KeyboardKey.One)
			|| Raylib.IsKeyDown(KeyboardKey.Two)
			|| Raylib.IsKeyDown(KeyboardKey.Three)
			|| Raylib.IsKeyDown(KeyboardKey.Four)
			|| Raylib.IsKeyDown(KeyboardKey.W)
			|| Raylib.IsKeyDown(KeyboardKey.A)
			|| Raylib.IsKeyDown(KeyboardKey.S)
			|| Raylib.IsKeyDown(KeyboardKey.D)
			|| Raylib.IsKeyDown(KeyboardKey.Q)
			|| Raylib.IsKeyDown(KeyboardKey.E)
			|| Raylib.IsKeyDown(KeyboardKey.B)
			|| Raylib.IsKeyDown(KeyboardKey.C)
			|| Raylib.IsKeyDown(KeyboardKey.F)
			|| Raylib.IsKeyDown(KeyboardKey.G)
			|| Raylib.IsKeyDown(KeyboardKey.R)
			|| Raylib.IsKeyDown(KeyboardKey.T)
			|| Raylib.IsKeyDown(KeyboardKey.LeftBracket)
			|| Raylib.IsKeyDown(KeyboardKey.RightBracket);

	/** True when no control and no open panel covers one point of the world. */
	function worldOwns(layout:EditorLayout, x:Int, y:Int):Bool
		return worldOwnsPoint(layout, x, y, {
			panel: openPanel(),
			stripShown: stripShown(),
			detailsShown: platePage() != NoPage,
			bubble: sentencePlace
		});

	/** True while keys and the mouse wheel may work in the world. */
	function worldHasKeys():Bool
		return Raylib.IsWindowFocused() && openPanel() == NoPanel && openField() == NoOpenField;

	/** The row of blocks belongs to the Blocks tool. */
	function blocksShown():Bool
		return activeTool == PaintTool;

	/**
	 * The Hand shows two keys at the place of the row of blocks.
	 *
	 * A controller has no such keys. The plate at the right side needs this place for
	 * its own rows.
	 */
	function objectKeysShown():Bool
		return activeTool == SelectTool && selectedObjectIndex() >= 0 && helpDevice != PadHelp && !flowWorldPickActive() && platePage() == NoPage;

	/** True while the row of blocks or the plate with the two keys covers its place. */
	function stripShown():Bool
		return blocksShown() || objectKeysShown();

	/** Read one step of the mouse wheel, but only above the world. */
	function wheelDirection(layout:EditorLayout):Int {
		final wheel = worldOwns(layout, pointer.x, pointer.y) ? Raylib.GetMouseWheelMove().toFloat() : 0.0;
		return wheel > 0.0 ? -1 : wheel < 0.0 ? 1 : 0;
	}

	/** Find the control below a finished tap. An open More panel covers all others. */
	function pressedControl(layout:EditorLayout, width:Int, height:Int):Null<EditorFocusTarget> {
		final targets = morePanelOpen ? moreFocusOrder() : mainFocusOrder();
		for (target in targets) {
			final place = morePanelOpen ? editorMoreArea(target, width, height) : editorMainArea(layout, target);
			if (place != null && (target != BlockStrip || blocksShown()) && tappedIn(pointer, place))
				return target;
		}
		return null;
	}

	/**
	 * Use a tapped control through the same action as the Enter key.
	 *
	 * Only two controls differ. The row of blocks also needs the tapped place. And a
	 * tap on the chosen tool never works in the middle of the world, because a mouse
	 * has its own place there.
	 */
	function usePressedControl(target:EditorFocusTarget):EditorScreenAction {
		focusedControl = target;
		if (target == BlockStrip)
			tapBlock(editorLayout(Raylib.GetScreenWidth(), Raylib.GetScreenHeight()));
		else {
			final action = activateFocusedControl();
			pointer = cancelEditorPointer(pointer);
			return action;
		}
		pointer = cancelEditorPointer(pointer);
		return StayInEditor;
	}

	/** Choose the tapped block, or turn to another page of blocks. */
	function tapBlock(layout:EditorLayout):Void {
		final strip = editorBlockStrip(layout, blockEntries.length, chosenBlock());
		final previous = strip.previous;
		final next = strip.next;
		if (previous != null && tappedIn(pointer, previous))
			chooseBlock(strip.first - 1);
		else if (next != null && tappedIn(pointer, next))
			chooseBlock(strip.first + strip.slots.length);
		else
			for (index in 0...strip.slots.length)
				if (tappedIn(pointer, strip.slots[index]))
					chooseBlock(strip.first + index);
	}

	/** Choose one block of the row. A place before the first or after the last one wraps. */
	function chooseBlock(index:Int):Void {
		final count = blockEntries.length;
		if (count == 0)
			return;
		final entry = blockEntries[index < 0 ? count - 1 : index >= count ? 0 : index];
		switch entry.use {
			case PaintTerrainAsset(blockType):
				selectTerrainAsset(blockType);
			case PlaceObjectAsset(_):
		}
	}

	/** Find the chosen block in the row, or -1 when the map uses an unknown one. */
	function chosenBlock():Int {
		final draft = presentationDraft;
		if (draft == null)
			return -1;
		for (index in 0...blockEntries.length)
			switch blockEntries[index].use {
				case PaintTerrainAsset(blockType):
					if (paletteCodeForBlock(draft.world.palette, blockType) == groundPaletteCode)
						return index;
				case PlaceObjectAsset(_):
			}
		return -1;
	}

	/** Return the visible control that owns the focus. */
	function visibleFocus():EditorFocusTarget
		return visibleControl(focusedControl, morePanelOpen);

	/** True when Enter uses the chosen tool in the middle of the view. */
	function confirmUsesTool():Bool
		return focusedControl == controlOfTool(activeTool) && workspaceView == BuildView && !morePanelOpen;

	/** True when a marked control must show its ring. The mouse needs no ring. */
	function showsFocus(target:EditorFocusTarget):Bool
		return helpDevice != MouseHelp && !leavePromptOpen && ringControl(focusedControl, morePanelOpen, confirmUsesTool()) == target;

	/** Return the control that chooses one tool. */
	static function controlOfTool(tool:EditorTool):EditorFocusTarget
		return switch tool {
			case SelectTool: EditorFocusTarget.SelectTool;
			case PaintTool | FillTool: EditorFocusTarget.GroundTool;
			case EraseTool: EditorFocusTarget.EraseTool;
			case CatalogObjectTool: EditorFocusTarget.CatalogObjectTool;
			case CheckpointTool: EditorFocusTarget.CheckpointTool;
			case TriggerZoneTool: EditorFocusTarget.TriggerZoneTool;
		};

	/** Draw everything that lies above the world: the top row, the workbench, Ivvy, and the details. */
	function drawEditorControls(locale:LocaleCursor, layout:EditorLayout, resources:EditorRenderResources):Void {
		final size = layout.textSize;
		drawEditorButton(ui, resources, layout.back, DoorIcon, uiCatalog.format(locale, EditorScreenMessage.WorldsMessage.messageId(), []), size, Cream,
			showsFocus(Back));
		drawEditorButton(ui, resources, layout.save, SaveIcon, uiCatalog.text(locale, UiMessage.EditorSave), size, Cream, showsFocus(Save));
		drawWorldName(layout, resources);
		drawEditorButton(ui, resources, layout.play, PlayIcon, uiCatalog.text(locale, UiMessage.EditorTest), size + 4, Leaf, showsFocus(Play));
		if (openPanel() == NoPanel) {
			usePlateTap(layout);
			turnPlatePart(layout);
			guardNativeWidgets(layout.details);
			drawPlate(locale, layout, resources);
			Raygui.Unlock();
		}
		drawEditorBench(resources, layout);
		drawEditorButton(ui, resources, layout.undo, UndoIcon, uiCatalog.text(locale, UiMessage.EditorUndo), size, Cream, showsFocus(Undo));
		drawEditorButton(ui, resources, layout.redo, RedoIcon, uiCatalog.text(locale, UiMessage.EditorRedo), size, Cream, showsFocus(Redo));
		drawTools(locale, layout, resources);
		if (blocksShown())
			drawBlockStrip(locale, layout, resources);
		else if (objectKeysShown())
			drawObjectKeys(locale, layout);
		drawIvvyHelp(locale, layout, resources);
	}

	/** Draw the name of the world on a dark plate, or its text field while it changes. */
	function drawWorldName(layout:EditorLayout, resources:EditorRenderResources):Void {
		final name = worldName;
		final place = layout.name;
		if (name != null && name.isEditing() && openPanel() == NoPanel) {
			final result = drawEditorField(ui, name, place, layout.textSize);
			if (result.has(GuiResult.Pressed) && !name.isEditing())
				commitWorldName(name.text());
		} else {
			drawEditorDarkPlate(place, Bark);
			final iconSize = 24;
			drawEditorIcon(resources, PencilIcon, place.x + place.width - iconSize - 10, place.y + Std.int((place.height - iconSize) / 2), iconSize);
			final room = place.width - iconSize - 32;
			final shown = name == null ? "" : shortEditorText(ui, shownWorldName(name.text()), layout.textSize, room);
			ui.drawCentered(shown, place.x + 10 + Std.int(room / 2), place.y + Std.int((place.height - layout.textSize) / 2) - 1, layout.textSize,
				editorColor(Cream));
		}
		if (showsFocus(WorldName))
			drawEditorFocus(place);
	}

	/** Draw the four large tools and the button for everything else. */
	function drawTools(locale:LocaleCursor, layout:EditorLayout, resources:EditorRenderResources):Void {
		// A controller has no number keys, so the numbers would only confuse there.
		final numbers = helpDevice != PadHelp;
		final size = layout.textSize;
		final hand = drawEditorTool(ui, layout.hand, numbers ? "1" : "", uiCatalog.text(locale, UiMessage.EditorSelect), size, activeTool == SelectTool,
			showsFocus(EditorFocusTarget.SelectTool));
		drawEditorIcon(resources, HandIcon, hand.x, hand.y, hand.width);
		final blocks = drawEditorTool(ui, layout.blocks, numbers ? "2" : "", uiCatalog.text(locale, UiMessage.EditorGround), size, activeTool == PaintTool,
			showsFocus(EditorFocusTarget.GroundTool));
		drawEditorAssetThumbnail(AtlasAssetThumbnail("items", 0), blocks.x, blocks.y, blocks.width, resources);
		final dig = drawEditorTool(ui, layout.dig, numbers ? "3" : "", uiCatalog.text(locale, UiMessage.EditorErase), size, activeTool == EraseTool,
			showsFocus(EditorFocusTarget.EraseTool));
		drawEditorAssetThumbnail(AtlasAssetThumbnail("items", 4), dig.x, dig.y, dig.width, resources);
		final things = drawEditorTool(ui, layout.things, numbers ? "4" : "", uiCatalog.text(locale, UiMessage.EditorAssetBrowser), size,
			activeTool == CatalogObjectTool, showsFocus(EditorFocusTarget.CatalogObjectTool));
		if (resources.shared.hudTextureReady)
			CaxecraftTextures.drawAtlasCell(resources.shared.hudTexture, 3, 2, 4, 4, things.x, things.y, things.width, things.height,
				CaxecraftPalette.textureTint());
		final fromMore = activeTool == CheckpointTool || activeTool == TriggerZoneTool;
		final more = drawEditorTool(ui, layout.more, "", uiCatalog.format(locale, EditorScreenMessage.MoreMessage.messageId(), []), size, fromMore,
			showsFocus(More));
		drawEditorIcon(resources, MoreIcon, more.x, more.y, more.width);
	}

	/** Draw the row of blocks with the name of the chosen one. */
	function drawBlockStrip(locale:LocaleCursor, layout:EditorLayout, resources:EditorRenderResources):Void {
		drawEditorDarkPlate(layout.strip, Slate);
		final chosen = chosenBlock();
		final strip = editorBlockStrip(layout, blockEntries.length, chosen);
		if (chosen >= 0)
			ui.drawIn(editorAssetLabel(blockEntries[chosen], locale), strip.label, editorColor(Cream));
		for (index in 0...strip.slots.length) {
			final slot = strip.slots[index];
			final place = strip.first + index;
			Raylib.DrawRectangle(slot.x, slot.y, slot.width, slot.height, editorColor(place == chosen ? Sun : DarkBark));
			final inset = place == chosen ? 4 : 5;
			drawEditorAssetThumbnail(blockEntries[place].thumbnail, slot.x + inset, slot.y + inset, slot.width - inset * 2, resources);
			if (place == chosen) {
				// A small tick, because not every child sees the yellow frame.
				final ink = editorColor(Ink);
				final left = slot.x + slot.width - 17;
				final top = slot.y + slot.height - 15;
				Raylib.DrawRectangle(left - 1, top - 1, 18, 16, editorColor(Sun));
				for (line in 0...3) {
					Raylib.DrawLine(left + 2, top + 5 + line, left + 6, top + 9 + line, ink);
					Raylib.DrawLine(left + 6, top + 9 + line, left + 14, top + 1 + line, ink);
				}
			}
		}
		drawPageButton(strip.previous, "<", layout);
		drawPageButton(strip.next, ">", layout);
		if (showsFocus(BlockStrip))
			drawEditorFocus(layout.strip);
	}

	/** Draw one page button of the row of blocks when the blocks need more than one page. */
	function drawPageButton(place:Null<HudRectangle>, mark:String, layout:EditorLayout):Void {
		if (place != null)
			drawEditorTextButton(ui, place, mark, layout.textSize, false, false);
	}

	/** Name the two keys that copy and remove the chosen thing. */
	function drawObjectKeys(locale:LocaleCursor, layout:EditorLayout):Void {
		final text = '${uiCatalog.text(locale, UiMessage.EditorDuplicate)}: CTRL/CMD+D  •  ${uiCatalog.text(locale, UiMessage.EditorDelete)}: BACKSPACE';
		drawEditorDarkPlate(layout.strip, Slate);
		ui.drawIn(text, objectKeysText(layout), editorColor(Cream));
	}

	/** Place the names of the two object keys. They use the free place of the row of blocks. */
	public static function objectKeysText(layout:EditorLayout):HudTextBox
		return textBox(layout.strip.x + 10, layout.strip.y + Std.int((layout.strip.height - layout.textSize) / 2) - 1, layout.strip.width - 20,
			layout.textSize, layout.textSize, layout.textSize, true);

	/** Draw every control that has no place on the workbench. */
	function drawMorePanel(locale:LocaleCursor, width:Int, height:Int, resources:EditorRenderResources):Void {
		final layout = editorLayout(width, height);
		final panel = editorMorePanel(width, height);
		drawEditorPanel(resources, width, height, panel);
		ui.drawIn(uiCatalog.text(locale, UiMessage.EditorLayerTip), layerHintBox(panel, layout.compact), editorColor(Cream));
		ui.draw(uiCatalog.format(locale, EditorScreenMessage.MoreMessage.messageId(), []), panel.x
			+ 16, panel.y
			+ 12, layout.textSize
			+ 6, editorColor(Cream));
		for (target in moreFocusOrder()) {
			final place = editorMoreArea(target, width, height);
			if (place != null)
				drawEditorTextButton(ui, place, moreControlText(locale, target), layout.textSize, moreControlChosen(target), showsFocus(target));
		}
	}

	/** Name one control of the More panel. */
	function moreControlText(locale:LocaleCursor, target:EditorFocusTarget):String {
		final layer = '${uiCatalog.text(locale, UiMessage.EditorLayer)} ${editLayerY + 1}';
		final current = camera;
		return switch target {
			case PreviousLayer: '$layer  -';
			case NextLayer: '$layer  +';
			case CameraMode if (current != null): cameraControlText(uiCatalog, locale, cameraMode(current));
			case _: uiCatalog.text(locale, moreControlMessage(target));
		};
	}

	/** Return the catalog text of one control of the More panel. */
	public static function moreControlMessage(target:EditorFocusTarget):UiMessage
		return switch target {
			case Environment: UiMessage.EditorEnvironment;
			case Build: UiMessage.EditorBuild;
			case Plan: UiMessage.EditorPlan;
			case WorldList: UiMessage.EditorWorldList;
			case MoreDetails: UiMessage.EditorMoreDetails;
			case CheckpointTool: UiMessage.EditorCheckpoint;
			case TriggerZoneTool: UiMessage.EditorTrigger;
			case Text: UiMessage.EditorText;
			case Advanced: UiMessage.EditorAdvanced;
			case PreviousLayer | NextLayer: UiMessage.EditorLayer;
			case CameraMode: UiMessage.EditorCamera;
			case _: UiMessage.EditorAssetClose;
		};

	/** True when a control of the More panel names something that is on now. */
	function moreControlChosen(target:EditorFocusTarget):Bool
		return switch target {
			case Build: workspaceView == BuildView;
			case Plan: workspaceView == PlanView;
			case WorldList: platePage() == ListPage || platePage() == OtherRulesPage;
			case MoreDetails: platePage() == CardPage || platePage() == PlacePage;
			case CheckpointTool: activeTool == EditorTool.CheckpointTool;
			case TriggerZoneTool: activeTool == EditorTool.TriggerZoneTool;
			case _: false;
		};

	/** Let Ivvy say what happened, or else what the next tap does. */
	function drawIvvyHelp(locale:LocaleCursor, layout:EditorLayout, resources:EditorRenderResources):Void {
		final problem = switch notice {
			case Invalid: uiCatalog.text(locale, UiMessage.EditorInvalid);
			case InvalidReason(message): refusalText(locale, message);
			case RulesStoppedInTest(failure): stoppedRuleText(uiCatalog, locale, failure);
			case SaveFailed: uiCatalog.text(locale, UiMessage.EditorSaveFailed);
			case NoRoomToSave: uiCatalog.format(locale, WorldUiMessage.FullMessage.messageId(), ['${CreatorWorldStore.MAXIMUM_WORLDS}']);
			case StillUsed(message, deleted): stillUsedText(uiCatalog, locale, message, deleted);
			case OneStart: uiCatalog.format(locale, EditorScreenMessage.SayOneStart.messageId(), []);
			case OneCompanion: uiCatalog.format(locale, EditorScreenMessage.SayOneCompanion.messageId(), []);
			case WordsRefused: uiCatalog.format(locale, EditorScreenMessage.SayWordsRefused.messageId(), []);
			case RuleHint(message): uiCatalog.format(locale, message.messageId(), []);
			case Ready | Valid | Testing | Saved | SavedAsNumber(_): "";
		};
		if (problem.length > 0) {
			say(problem, true, layout, resources);
			return;
		}
		final news = switch notice {
			case Saved: uiCatalog.text(locale, UiMessage.EditorSaved);
			case SavedAsNumber(number): uiCatalog.format(locale, WorldUiMessage.SavedAsMessage.messageId(), ['$number']);
			case _: "";
		};
		final lateTalk = lostTalkHint(locale);
		if (news.length > 0)
			say(news, false, layout, resources);
		else if (flowWorldPickActive())
			say(uiCatalog.format(locale, EditorFlowUiMessage.PickObjectMessage.messageId(), []), false, layout, resources);
		else if (lateTalk != null && activeTool == SelectTool)
			say(lateTalk, true, layout, resources);
		else
			say(toolHelp(locale), false, layout, resources);
	}

	/** Draw one sentence and remember its place, because a click on it is not for the world. */
	function say(text:String, alarm:Bool, layout:EditorLayout, resources:EditorRenderResources):Void {
		sentencePlace = drawEditorSentence(ui, resources, layout, text, alarm);
	}

	/** Explain a refusal. A refused name also needs the letters that are allowed. */
	function refusalText(locale:LocaleCursor, message:UiMessage):String {
		final text = uiCatalog.text(locale, message);
		final name = objectName;
		final needsNameHelp = message == UiMessage.EditorObjectNameRefused
			&& name != null
			&& !isValidScenarioIdText(thingIdOfName(name.text()).text());
		return needsNameHelp ? '$text ${uiCatalog.format(locale, EditorScreenMessage.SayThingLetters.messageId(), [])}' : text;
	}

	/** Say what the next tap or key press does with the chosen tool. */
	function toolHelp(locale:LocaleCursor):String {
		final blocked = switch worldPrompt {
			case CreateBuildPrompt(allowed) | MoveBuildPrompt(allowed): !allowed;
			case NoBuildTarget | TerrainBuildPrompt(_, _) | SelectBuildPrompt(_): false;
		};
		if (blocked)
			return uiCatalog.text(locale, UiMessage.PlaceBlocked);
		final topic = objectGrabActive(objectGrab) ? EditorHelpTopic.MoveThing : switch activeTool {
			case SelectTool: EditorHelpTopic.ChooseThing;
			case PaintTool | FillTool: EditorHelpTopic.PutBlock;
			case EraseTool: EditorHelpTopic.DigBlock;
			case CheckpointTool | CatalogObjectTool | TriggerZoneTool: EditorHelpTopic.PutThing;
		};
		final thing = switch activeTool {
			case CheckpointTool: uiCatalog.text(locale, UiMessage.EditorCheckpoint);
			case TriggerZoneTool: uiCatalog.text(locale, UiMessage.EditorTrigger);
			case _: selectedObjectAssetLabel(locale);
		};
		final toolFocused = workspaceView == BuildView && focusedControl == controlOfTool(activeTool);
		final message = editorHelpMessage(topic, helpDevice, toolFocused);
		final key = editorConfirmKey(helpDevice);
		final values = switch message {
			case SayPutMouse: [thing];
			case SayPutKey: [key, thing];
			case _: editorScreenArgumentCount(message) == 0 ? [] : [key];
		};
		return uiCatalog.format(locale, message.messageId(), values);
	}

	/**
	 * Forget a message when the creator goes on.
	 *
	 * News and refusals belong to the last action. A failed save, a full folder, and
	 * a name that is still refused stay, because they need an answer.
	 */
	function forgetNews():Void {
		notice = switch notice {
			case Saved | SavedAsNumber(_) | Testing | Valid | Invalid | StillUsed(_, _) | OneStart | OneCompanion | RuleHint(_): Ready;
			case InvalidReason(_) if (!objectNameRefused): Ready;
			case WordsRefused if (!sentenceRefused): Ready;
			case kept: kept;
		};
	}

	/** Return the current map's compact code for the pack's default brush. */
	function defaultGroundPaletteCode():Int {
		final draft = presentationDraft;
		return draft == null ? -1 : paletteCodeForBlock(draft.world.palette, contentRegistry.defaultEditorBlockId());
	}

	/** Select one admitted Ground material without changing document history. */
	function selectGroundPalette(next:Int):Void {
		if (next < 0 || next == groundPaletteCode)
			return;
		groundPaletteCode = next;
		invalidatePreview();
	}

	/** Place one line of help or status text in the Text workspace, at the height `y`. */
	public static function textWorkspaceLine(screenWidth:Int, y:Int):HudTextBox
		return textBox(44, y, screenWidth - 80, 16, 14, 16, false);

	/**
		Say in one sentence that a talk of this world comes too late to be read.

		This is only a hint. The world still saves, opens, and plays, because a mistake
		must never close a child's world.
	**/
	function lostTalkHint(locale:LocaleCursor):Null<String> {
		final lost = lostTalk;
		return lost == null ? null : lostTalkText(uiCatalog, locale, lost);
	}

	/** Draw one modal list over the editor without creating a second document. */
	function drawAssetBrowser(locale:LocaleCursor, width:Int, height:Int, resources:EditorRenderResources):Void {
		final panelWidth = width - 64 < 880 ? width - 64 : 880;
		final panelHeight = height - 64 < 620 ? height - 64 : 620;
		final left = Std.int((width - panelWidth) / 2);
		final top = Std.int((height - panelHeight) / 2);
		drawEditorDialog(ui, resources, width, height, editorArea(left, top, panelWidth, panelHeight), uiCatalog.text(locale, UiMessage.EditorAssetBrowser));

		final categories = assetCategories;
		final categoryGap = 8;
		final categoryWidth = Std.int((panelWidth - 48 - categoryGap * (categories.length - 1)) / categories.length);
		for (index in 0...categories.length) {
			final category = categories[index];
			final categoryLeft = left + 24 + index * (categoryWidth + categoryGap);
			if (dialogButton(ui, pointer, editorArea(categoryLeft, top + 52, categoryWidth, 36), uiCatalog.text(locale, assetCategoryMessage(category)),
				assetCategory == category ? Sun : Cream))
				setAssetCategory(category);
		}

		ui.draw(uiCatalog.text(locale, UiMessage.EditorAssetSearch), left + 24, top + 104, 18, editorColor(Cream));
		final search = assetSearch;
		if (search != null) {
			drawEditorField(ui, search, editorArea(left + 168, top + 98, panelWidth - 192, 36), 20);
			final nextQuery = search.text();
			if (nextQuery != assetQuery) {
				assetQuery = nextQuery;
				refreshVisibleAssets(true);
			}
		}

		final visible = visibleAssetEntries();
		if (assetSelection >= visible.length)
			assetSelection = visible.length == 0 ? -1 : visible.length - 1;
		if (assetSelection < 0 && visible.length > 0)
			assetSelection = 0;
		final rowHeight = 55;
		final rowGap = 6;
		final listTop = top + 144;
		final availableRows = Std.int((panelHeight - 218) / (rowHeight + rowGap));
		final rowCount = availableRows < 1 ? 1 : availableRows;
		var firstRow = assetSelection < rowCount ? 0 : assetSelection - rowCount + 1;
		if (firstRow + rowCount > visible.length)
			firstRow = visible.length - rowCount < 0 ? 0 : visible.length - rowCount;
		if (visible.length == 0)
			ui.draw(uiCatalog.text(locale, UiMessage.EditorAssetEmpty), left + 28, listTop + 18, 19, CaxecraftPalette.hudText());
		else {
			final lastRow = firstRow + rowCount < visible.length ? firstRow + rowCount : visible.length;
			for (index in firstRow...lastRow) {
				final entry = visible[index];
				final rowTop = listTop + (index - firstRow) * (rowHeight + rowGap);
				final row:HudRectangle = {
					x: left + 24,
					y: rowTop,
					width: panelWidth - 48,
					height: rowHeight
				};
				if (tappedIn(pointer, row)) {
					assetSelection = index;
					chooseAsset(entry);
				}
				drawEditorPlate(row, assetSelection == index ? Sun : pointsAt(pointer, row) ? Light : Cream, Copper);
				if (!drawEditorAssetThumbnail(entry.thumbnail, left + 36, rowTop + 10, 34, resources))
					drawAssetMark(entry.category, left + 36, rowTop + 10, 34);
				ui.draw(shortEditorText(ui, editorAssetLabel(entry, locale), 20, panelWidth - 124), left + 84, rowTop + 6, 20, editorColor(Ink));
				ui.draw(shortEditorText(ui, editorAssetHelp(entry, locale), 16, panelWidth - 124), left + 84, rowTop + 29, 16, editorColor(Ink));
				if (assetSelection == index)
					Raylib.DrawRectangleLines(row.x - 1, row.y - 1, row.width + 2, row.height + 2, CaxecraftPalette.selection());
			}
		}

		final hint = uiCatalog.text(locale, UiMessage.EditorAssetShortcut);
		ui.draw(hint, left + 24, top + panelHeight - 42, dialogTextSize(ui, hint, 16, panelWidth - 170), editorColor(Cream));
		if (dialogButton(ui, pointer, editorArea(left + panelWidth - 132, top + panelHeight - 54, 108, 36), uiCatalog.text(locale, UiMessage.EditorAssetClose)))
			closeAssetBrowser();
	}

	/**
		Draw the complete copied CAXEMAP draft without making it a second model.

		Rows are read-only navigation targets. The selected row uses the same owned
		Raygui UTF-8 buffer as other native fields. Apply is the only operation that
		can cross into `EditorSession`, and it does so through `ApplyText`.
	**/
	function drawTextWorkspace(locale:LocaleCursor, width:Int, height:Int, resources:EditorRenderResources):Void {
		final document = textDocument;
		if (document == null) {
			closeTextWorkspace();
			return;
		}
		final panelLeft = 24;
		final panelTop = 24;
		final panelWidth = width - 48;
		final panelHeight = height - 48;
		drawEditorDialog(ui, resources, width, height, editorArea(panelLeft, panelTop, panelWidth, panelHeight),
			uiCatalog.text(locale, UiMessage.EditorTextTitle));
		if (dialogButton(ui, pointer, editorArea(panelLeft + panelWidth - 126, panelTop + 5, 106, 32), uiCatalog.text(locale, UiMessage.EditorTextClose)))
			closeTextWorkspace();
		ui.drawIn(uiCatalog.text(locale, UiMessage.EditorTextHelp), textWorkspaceLine(width, panelTop + 51), editorColor(Cream));

		final buttonTop = panelTop + 74;
		final unit = Std.int((panelWidth - 64) / 4);
		final extra = 32;
		if (dialogButton(ui, pointer, editorArea(panelLeft + 20, buttonTop, unit + extra, 34), uiCatalog.text(locale, UiMessage.EditorTextApply), Leaf))
			applyTextWorkspace();
		if (dialogButton(ui, pointer, editorArea(panelLeft + 28 + unit + extra, buttonTop, unit + extra, 34),
			uiCatalog.text(locale, UiMessage.EditorTextReset)))
			requestTextReset();
		if (dialogButton(ui, pointer, editorArea(panelLeft + 36 + unit * 2 + extra * 2, buttonTop, unit - extra, 34),
			uiCatalog.text(locale, UiMessage.EditorTextAddLine)))
			insertTextLine();
		if (dialogButton(ui, pointer, editorArea(panelLeft + 44 + unit * 3 + extra, buttonTop, unit - extra, 34),
			uiCatalog.text(locale, UiMessage.EditorTextDeleteLine)))
			removeTextLine();
		if (!textWorkspaceOpen)
			return;

		final sourceTop = panelTop + 120;
		final editorTop = panelTop + panelHeight - 112;
		final sourceBottom = editorTop - 12;
		final rowHeight = 24;
		final visibleRows = Std.int((sourceBottom - sourceTop) / rowHeight);
		ensureTextLineVisible(visibleRows);
		final wheel = Raylib.GetMouseWheelMove().toFloat();
		if (wheel > 0.0)
			textScrollLine -= 3;
		else if (wheel < 0.0)
			textScrollLine += 3;
		clampTextScroll(visibleRows);
		Raylib.DrawRectangle(panelLeft + 16, sourceTop, panelWidth - 32, sourceBottom - sourceTop, editorColor(Ink));
		Raylib.BeginScissorMode(panelLeft + 16, sourceTop, panelWidth - 32, sourceBottom - sourceTop);
		final last = textScrollLine + visibleRows < document.lineCount() ? textScrollLine + visibleRows : document.lineCount();
		for (lineIndex in textScrollLine...last) {
			final rowTop = sourceTop + (lineIndex - textScrollLine) * rowHeight;
			final diagnostic = textLineHasDiagnostic(lineIndex);
			final row:HudRectangle = {
				x: panelLeft + 16,
				y: rowTop,
				width: panelWidth - 32,
				height: rowHeight - 1
			};
			if (tappedIn(pointer, row))
				selectTextLine(lineIndex);
			final selected = lineIndex == textSelectedLine;
			if (selected || diagnostic)
				Raylib.DrawRectangle(row.x, row.y, row.width, row.height, editorColor(diagnostic ? Cream : Sun));
			if (pointsAt(pointer, row) || selected)
				Raylib.DrawRectangle(row.x, row.y, 3, row.height, CaxecraftPalette.selection());
			ui.draw('${lineIndex + 1}', panelLeft + 24, rowTop + 3, 16, editorColor(diagnostic ? Alarm : selected ? Ink : LineNumber));
			final line = document.lineAt(lineIndex);
			final visible = line == null ? "" : visibleTextLine(line);
			ui.draw(visible, panelLeft + 82, rowTop + 3, 16, selected || diagnostic ? editorColor(Ink) : textLineColor(visible));
		}
		Raylib.EndScissorMode();

		final lineEditor = textLineEditor;
		if (lineEditor != null) {
			ui.draw('${textSelectedLine + 1}', panelLeft + 20, editorTop + 9, 16, editorColor(Sun));
			final result = drawEditorField(ui, lineEditor, editorArea(panelLeft + 68, editorTop, panelWidth - 394, 36), 18);
			if (result.has(GuiResult.Pressed) && !lineEditor.isEditing())
				commitTextLine();
			if (dialogButton(ui, pointer, editorArea(panelLeft + panelWidth - 316, editorTop, 126, 36), uiCatalog.text(locale, UiMessage.EditorTextComplete)))
				completeTextLine();
			if (dialogButton(ui, pointer, editorArea(panelLeft + panelWidth - 180, editorTop, 160, 36), uiCatalog.text(locale, UiMessage.EditorTextJump)))
				jumpToTextWorldReference();
		}
		final statusTop = editorTop + 44;
		final statusMessage = switch textNotice {
			case TextClean: UiMessage.EditorTextClean;
			case TextDirty: UiMessage.EditorTextDirty;
			case TextInvalid: UiMessage.EditorTextInvalid;
			case TextNotSaved: UiMessage.EditorSaveTextWaiting;
		};
		final statusColor = textNotice == TextInvalid
			|| textNotice == TextNotSaved ? Color.rgba(255, 154, 112) : CaxecraftPalette.hudText();
		ui.drawIn(uiCatalog.text(locale, statusMessage), textWorkspaceLine(width, statusTop), statusColor);
		if (textDiagnostics.length > 0) {
			final diagnostic = scenarioDiagnosticMessage(textDiagnostics[0]);
			ui.draw(visibleTextLine(uiCatalog.format(locale, diagnostic.message, diagnostic.arguments)), panelLeft + 20, statusTop + 24, 13,
				Color.rgba(255, 190, 132));
		}
	}

	/**
		Open the text of the current draft.

		Names that are still open are applied first. The text therefore holds them,
		and nothing can change the draft while the text is open. That is why typed
		text never belongs to an older draft.
	**/
	function openTextWorkspace():Void {
		final current = session;
		if (current == null || textWorkspaceOpen || !commitOpenNames())
			return;
		if ((textDocument == null || textBaseRevision != current.revision()) && !resetTextWorkspace())
			return;
		textWorkspaceOpen = true;
		assetBrowserOpen = false;
		environmentPanelOpen = false;
		flowCardLibraryTarget = NoFlowCardPanel;
		flowDocumentPickMode = NoFlowDocumentPanel;
		morePanelOpen = false;
		objectGrab = NoObjectGrab;
		focusedControl = EditorFocusTarget.Text;
	}

	/**
		Apply the typed text and close it. False keeps text with a mistake open.

		A later change of the world would make waiting text impossible to apply. So
		the creator decides here: repair the marked line, or use Reset to discard.
		Keeping both would need a merge of the text and the world, which is not
		worth its size while this simple rule loses nothing.
	**/
	function closeTextWorkspace():Bool {
		final document = textDocument;
		final lineEditor = textLineEditor;
		if (lineEditor != null)
			lineEditor.setEditing(false);
		if (document != null && (!commitTextLine() || (document.isDirty() && !applyTextWorkspace())))
			return false;
		textWorkspaceOpen = false;
		focusedControl = EditorFocusTarget.Text;
		return true;
	}

	/** Ask before Reset discards typed text, because Undo cannot bring it back. */
	function requestTextReset():Void {
		final document = textDocument;
		final lineEditor = textLineEditor;
		if (lineEditor != null)
			lineEditor.setEditing(false);
		if (document != null && commitTextLine() && !document.isDirty()) {
			resetTextWorkspace();
			return;
		}
		openLeaveQuestion(true);
	}

	/**
	 * Ask before work can be lost.
	 *
	 * The question closes More, because two open panels would share the same keys. It
	 * remembers the focus, so that "Keep building" goes back to the same place.
	 */
	function openLeaveQuestion(discardsText:Bool):Void {
		if (!leavePromptOpen)
			focusBeforeQuestion = visibleControl(focusedControl, false);
		morePanelOpen = false;
		leavePromptOpen = true;
		discardingText = discardsText;
		focusedControl = EditorFocusTarget.KeepEditing;
	}

	/** Discard source-only edits and copy the current canonical visual draft. */
	function resetTextWorkspace():Bool {
		final current = session;
		if (current == null)
			return false;
		return switch EditorTextDocument.open(current.canonicalDraft()) {
			case TextDocumentOpenRejected(_):
				textNotice = TextInvalid;
				false;
			case TextDocumentOpened(document):
				textDocument = document;
				textBaseRevision = current.revision();
				textDiagnostics = [];
				textNotice = TextClean;
				textSelectedLine = textSelectedLine < document.lineCount() ? textSelectedLine : document.lineCount() - 1;
				if (textSelectedLine < 0)
					textSelectedLine = 0;
				textScrollLine = 0;
				syncTextLineEditor();
				true;
		}
	}

	/** Publish valid source as one canonical whole-document session mutation. */
	function applyTextWorkspace():Bool {
		final current = session;
		final document = textDocument;
		if (current == null || document == null)
			return false;
		commitTextLine();
		return switch current.mutate({baseRevision: textBaseRevision, mutation: ApplyText(document.snapshot())}) {
			case MutationApplied(_, _, _, _, _, _) | MutationUnchanged(_, _):
				notice = Ready;
				refreshProjection(false, RefreshAllTerrain);
				resetTextWorkspace();
			case MutationRejected(SnapshotRejected(diagnostics), _):
				textDiagnostics = diagnostics.copy();
				textNotice = TextInvalid;
				notice = Invalid;
				if (diagnostics.length > 0)
					selectTextLine(diagnostics[0].coordinate.line - 1);
				false;
			case MutationRejected(_, _):
				textDiagnostics = [];
				textNotice = TextInvalid;
				notice = Invalid;
				false;
		}
	}

	/** Commit the selected native edit buffer into the isolated source owner. */
	function commitTextLine():Bool {
		final document = textDocument;
		final lineEditor = textLineEditor;
		if (document == null || lineEditor == null)
			return false;
		return switch document.replaceLine(textSelectedLine, lineEditor.text()) {
			case TextEditApplied:
				textDiagnostics = [];
				textNotice = TextDirty;
				true;
			case TextEditUnchanged:
				true;
			case TextEditRejected(_):
				textNotice = TextInvalid;
				false;
		}
	}

	/** Finish the line that is being typed; false means that it was refused. */
	function commitOpenTextLine():Bool {
		final line = textLineEditor;
		if (!textWorkspaceOpen || line == null)
			return true;
		line.setEditing(false);
		return commitTextLine();
	}

	/** Complete the final source token from the shared registries or typed draft. */
	function completeTextLine():Bool {
		final lineEditor = textLineEditor;
		final draft = currentDraftScenario();
		if (lineEditor == null || draft == null)
			return false;
		final choices = editorTextCompletions(lineEditor.text(), draft, flowContentChoices);
		if (choices.length == 0)
			return false;
		if (!lineEditor.replace(applyEditorTextCompletion(lineEditor.text(), choices[0]))) {
			textNotice = TextInvalid;
			return false;
		}
		lineEditor.setEditing(true);
		return commitTextLine();
	}

	/** Select the first typed world object named on the current source line. */
	function jumpToTextWorldReference():Bool {
		final document = textDocument;
		final draft = currentDraftScenario();
		if (document == null || draft == null || !commitTextLine())
			return false;
		final line = document.lineAt(textSelectedLine);
		if (line == null)
			return false;
		final references = editorTextWorldReferences(line, draft);
		if (references.length == 0 || !closeTextWorkspace())
			return false;
		selectObject(references[0]);
		return selectedObjectIndex() >= 0;
	}

	/** Insert one blank source line and move editing focus to it. */
	function insertTextLine():Void {
		final document = textDocument;
		if (document == null || !commitTextLine())
			return;
		switch document.insertLineAfter(textSelectedLine) {
			case TextEditApplied:
				textSelectedLine++;
				textNotice = TextDirty;
				syncTextLineEditor();
				final editor = textLineEditor;
				if (editor != null)
					editor.setEditing(true);
			case TextEditUnchanged:
			case TextEditRejected(_):
				textNotice = TextInvalid;
		}
	}

	/** Remove one line and keep selection inside the remaining source. */
	function removeTextLine():Void {
		final document = textDocument;
		if (document == null || !commitTextLine())
			return;
		switch document.removeLine(textSelectedLine) {
			case TextEditApplied:
				if (textSelectedLine >= document.lineCount())
					textSelectedLine = document.lineCount() - 1;
				textNotice = TextDirty;
				syncTextLineEditor();
			case TextEditUnchanged:
			case TextEditRejected(_):
				textNotice = TextInvalid;
		}
	}

	/** Select one source row after preserving edits in the old row. */
	function selectTextLine(index:Int):Void {
		final document = textDocument;
		if (document == null || index < 0 || index >= document.lineCount())
			return;
		if (index != textSelectedLine && !commitTextLine())
			return;
		textSelectedLine = index;
		syncTextLineEditor();
	}

	/** Copy the selected line into the fixed native UTF-8 edit buffer. */
	function syncTextLineEditor():Void {
		final document = textDocument;
		final lineEditor = textLineEditor;
		if (document == null || lineEditor == null)
			return;
		final line = document.lineAt(textSelectedLine);
		lineEditor.setEditing(false);
		if (!lineEditor.replace(line == null ? "" : line))
			textNotice = TextInvalid;
	}

	/** Keep the selected line inside one bounded visible source window. */
	function ensureTextLineVisible(visibleRows:Int):Void {
		if (textSelectedLine < textScrollLine)
			textScrollLine = textSelectedLine;
		else if (textSelectedLine >= textScrollLine + visibleRows)
			textScrollLine = textSelectedLine - visibleRows + 1;
		clampTextScroll(visibleRows);
	}

	/** Clamp wheel and selection scrolling to the copied document. */
	function clampTextScroll(visibleRows:Int):Void {
		final document = textDocument;
		if (document == null) {
			textScrollLine = 0;
			return;
		}
		final maximum = document.lineCount() > visibleRows ? document.lineCount() - visibleRows : 0;
		if (textScrollLine < 0)
			textScrollLine = 0;
		else if (textScrollLine > maximum)
			textScrollLine = maximum;
	}

	/** True when any current parser or validator diagnostic points at this row. */
	function textLineHasDiagnostic(index:Int):Bool {
		for (diagnostic in textDiagnostics)
			if (diagnostic.coordinate.line - 1 == index)
				return true;
		return false;
	}

	/** Draw a bounded preview; the full selected line remains in the edit box. */
	static function visibleTextLine(value:String):String
		return value.length <= 150 ? value : value.substring(0, 147) + "...";

	/** Use a small stable syntax palette without maintaining a grammar duplicate. */
	static function textLineColor(value:String):Color {
		var index = 0;
		while (index < value.length && value.charCodeAt(index) == 32)
			index++;
		final token = index < value.length ? value.substring(index) : "";
		if (StringTools.startsWith(token, "#"))
			return editorColor(LineNumber);
		if (StringTools.startsWith(token, "rule ")
			|| StringTools.startsWith(token, "sequence ")
			|| StringTools.startsWith(token, "variable "))
			return editorColor(RuleWord);
		if (StringTools.startsWith(token, "when ") || StringTools.startsWith(token, "if "))
			return editorColor(ConditionWord);
		if (StringTools.startsWith(token, "do ") || StringTools.startsWith(token, "choice "))
			return editorColor(ActionWord);
		return editorColor(Cream);
	}

	/** Give every category a stable shape and color without duplicating asset art. */
	static function drawAssetMark(category:EditorAssetCategory, left:Int, top:Int, size:Int):Void {
		final color = switch category {
			case TerrainAssets: Color.rgba(111, 174, 91);
			case ItemAssets: Color.rgba(226, 151, 72);
			case NpcAssets: Color.rgba(84, 191, 205);
			case EnemyAssets: Color.rgba(218, 103, 78);
			case MechanismAssets: Color.rgba(210, 105, 230);
		};
		Raylib.DrawRectangle(left, top, size, size, color);
		Raylib.DrawRectangleLines(left, top, size, size, CaxecraftPalette.hudText());
		final inset = 5 + categoryIndex(category) * 2;
		Raylib.DrawRectangleLines(left + inset, top + inset, size - inset * 2, size - inset * 2, Color.rgba(10, 24, 30));
	}

	/** Draw the one open page of the plate. `usePlateTap` answers its buttons. */
	function drawPlate(locale:LocaleCursor, layout:EditorLayout, resources:EditorRenderResources):Void {
		final page = platePage();
		if (page == NoPage)
			return;
		drawEditorDarkPlate(layout.details, Slate);
		switch page {
			case ListPage:
				drawWorldList(locale, layout);
			case OtherRulesPage:
				drawOtherRules(locale, layout, resources);
			case CardPage:
				drawThingCard(locale, layout, resources);
			case PlacePage:
				drawPlaceCard(locale, layout);
			case NoPage:
		}
	}

	/** Draw one part of the names of all things. */
	function drawWorldList(locale:LocaleCursor, layout:EditorLayout):Void {
		final list = editorListPlaces(layout, listRowCount(), listShown);
		ui.drawIn(uiCatalog.text(locale, UiMessage.EditorWorldList), list.title, editorColor(Cream));
		final part = list.part;
		if (part != null)
			ui.drawIn('${list.index + 1} / ${list.count}', part, editorColor(Cream));
		drawPageButton(list.previous, "<", layout);
		drawPageButton(list.next, ">", layout);
		drawEditorTextButton(ui, list.close, "X", layout.textSize, false, false);
		final size = layout.compact ? 14 : 16;
		for (row in 0...list.names.length) {
			final place = list.names[row];
			final thing = list.first + row;
			final chosen = thing == selectedObjectIndex();
			Raylib.DrawRectangle(place.x, place.y, place.width, place.height - 2, editorColor(chosen ? Sun : DarkBark));
			final text = thing < objectGizmos.length ? thingNames[thing] : otherRulesText(locale);
			ui.draw(shortEditorText(ui, text, size, place.width - 16), place.x + 8, place.y + Std.int((place.height - 2 - size) / 2) - 1, size,
				editorColor(chosen ? Ink : Cream));
		}
	}

	/** Count the rows of the list: all things, and one row for the other rules when there are some. */
	function listRowCount():Int
		return objectGizmos.length + (otherRuleCount() > 0 ? 1 : 0);

	/** Count the rules that no thing shows. */
	function otherRuleCount():Int {
		var count = 0;
		for (sentence in currentRuleSentences())
			if (sentence.other)
				count++;
		return count;
	}

	/** Name the page of the other rules, with their number. */
	function otherRulesText(locale:LocaleCursor):String
		return uiCatalog.format(locale, EditorRuleMessage.OtherRulesMessage.messageId(), ['${otherRuleCount()}']);

	/** Draw the rules that no thing shows, or the sentences of one of their cards. */
	function drawOtherRules(locale:LocaleCursor, layout:EditorLayout, resources:EditorRenderResources):Void {
		final card = editorCardPlaces(layout);
		final size = layout.compact ? 16 : 20;
		ui.draw(otherRulesText(locale), card.name.x + 4, card.name.y + Std.int((card.name.height - size) / 2), size, editorColor(Cream));
		drawEditorTextButton(ui, card.close, "X", layout.textSize, false, false);
		if (ruleWords != null) {
			drawRuleWords(locale, layout);
			return;
		}
		if (openChoice() != null)
			drawBackToRule(locale, layout);
		else
			ui.drawIn(uiCatalog.format(locale, EditorRuleMessage.OtherRulesHintMessage.messageId(), []), editorRuleLineText(layout, editorBackToRule(layout)),
				editorColor(Cream));
		drawRulesTab(locale, layout, null, resources);
	}

	/** Draw the sentences of one card, and the button that goes back to its rule. */
	function drawRuleWords(locale:LocaleCursor, layout:EditorLayout):Void {
		drawBackToRule(locale, layout);
		drawSayTab(locale, layout);
	}

	/** Draw the button that goes back to the rules, in the place of the tabs. */
	function drawBackToRule(locale:LocaleCursor, layout:EditorLayout):Void
		drawEditorTextButton(ui, editorBackToRule(layout), uiCatalog.format(locale, EditorRuleMessage.BackToRuleMessage.messageId(), []), layout.textSize,
			false, false);

	/** Draw the name of the chosen thing, the two tabs, and the open side. */
	function drawThingCard(locale:LocaleCursor, layout:EditorLayout, resources:EditorRenderResources):Void {
		final index = selectedObjectIndex();
		if (index < 0)
			return;
		final gizmo = objectGizmos[index];
		final card = editorCardPlaces(layout);
		syncObjectName(gizmo.id);
		drawEditorTextButton(ui, card.close, "X", layout.textSize, false, false);
		// The sentences of a card have a way back to the rule in the place of the tabs.
		final tabs = ruleWords == null && openChoice() == null ? editorCardTabs(layout, speakerWords() != null) : [];
		for (entry in tabs) {
			final label = switch entry.tab {
				case ChangeTab: EditorScreenMessage.CardChangeMessage;
				case RulesTab: EditorScreenMessage.CardRulesMessage;
				case SayTab: EditorScreenMessage.CardSayMessage;
			};
			drawEditorTextButton(ui, entry.place, uiCatalog.format(locale, label.messageId(), []), layout.textSize, shownCardTab() == entry.tab, false);
		}
		final name = objectName;
		if (name == null)
			ui.draw(thingNames[index], card.name.x, card.name.y + 8, 16, CaxecraftPalette.selection());
		else {
			final result = drawEditorField(ui, name, card.name, layout.textSize);
			if (result.has(GuiResult.Pressed) && !name.isEditing())
				commitObjectName(name.text());
			// A name without room in its field shows its first letters over the empty field.
			if (!isTyping(name) && name.text().length == 0)
				ui.draw(shortEditorText(ui, thingNames[index], layout.textSize, card.name.width - 16), card.name.x + 8,
					card.name.y + Std.int((card.name.height - layout.textSize) / 2), layout.textSize, editorColor(Ink));
		}
		if (ruleWords != null) {
			drawRuleWords(locale, layout);
			return;
		}
		if (openChoice() != null)
			drawBackToRule(locale, layout);
		// A new name can have changed the chosen thing just now.
		switch shownCardTab() {
			case ChangeTab:
				drawChangeTab(locale, layout, gizmo);
			case RulesTab:
				drawRulesTab(locale, layout, gizmo.id, resources);
			case SayTab:
				drawSayTab(locale, layout);
		}
	}

	/** Draw one sentence of a character or of a card: its field, the whole text, and the buttons. */
	function drawSayTab(locale:LocaleCursor, layout:EditorLayout):Void {
		syncSentence();
		final words = shownWords();
		final target = sentenceTarget;
		final field = sentence;
		if (words == null || target == null || field == null)
			return;
		final places = editorSayPlaces(layout, wordsNeedNote());
		if (words.length > 1) {
			drawEditorTextButton(ui, places.previous, "<", layout.textSize, false, false);
			drawEditorTextButton(ui, places.next, ">", layout.textSize, false, false);
		}
		ui.drawCentered('${sentenceShown + 1} / ${words.length}', places.part.x + Std.int(places.part.width / 2), places.part.y, places.part.size,
			editorColor(Cream));
		if (target.editable) {
			final result = drawEditorField(ui, field, places.field, layout.textSize);
			if (result.has(GuiResult.Pressed) && !field.isEditing())
				commitOpenSentenceText(field.text());
		}
		drawSentencePreview(locale, places.preview, target, field);
		final note = places.note;
		if (note != null)
			ui.drawIn(uiCatalog.format(locale, EditorRuleMessage.OnlyHereMessage.messageId(), []), note, editorColor(Sun));
		if (words.length < ScenarioLimits.MAX_DIALOGUE_LINES)
			drawEditorTextButton(ui, places.add, uiCatalog.format(locale, EditorScreenMessage.WordsAddMessage.messageId(), []), layout.textSize, false, false);
		if (words.length > 1)
			drawEditorTextButton(ui, places.remove, uiCatalog.format(locale, EditorScreenMessage.WordsRemoveMessage.messageId(), []), layout.textSize, false,
				false);
	}

	/**
	 * Show the whole sentence, because the field shows only one line of it.
	 *
	 * A sentence with too many lines for this place shows its end while it is typed, and
	 * else its start with "…". A warning replaces it when the bubble of the game has no
	 * room for it: the small window has the smallest bubble.
	 */
	function drawSentencePreview(locale:LocaleCursor, place:HudTextBox, target:EditorSentenceTarget, field:GuiTextBoxState):Void {
		if (!target.editable) {
			ui.drawIn(uiCatalog.format(locale, EditorScreenMessage.WordsLockedMessage.messageId(), []), place, editorColor(Sun));
			return;
		}
		final typed = field.text();
		final text = StringTools.trim(typed).length == 0 ? target.text : typed;
		if (!ui.fits(text, hudDialogueText(hudModalLayout(800, 450, false), true))) {
			ui.drawIn(uiCatalog.format(locale, EditorScreenMessage.WordsTooLongMessage.messageId(), []), place, editorColor(Sun));
			return;
		}
		final lines = ui.wrap(text, place.size, place.width);
		final limit = hudTextLineLimit(place);
		final cut = lines.length > limit;
		final first = cut && field.isEditing() ? lines.length - limit : 0;
		for (row in 0...(cut ? limit : lines.length)) {
			final last = cut && !field.isEditing() && row == limit - 1;
			ui.draw(last ? shortEditorText(ui, lines[row] + " …", place.size, place.width) : lines[first + row], place.x, place.y + row * place.lineHeight,
				place.size, editorColor(Cream));
		}
	}

	/** Draw the place and size of a thing with the buttons that change them. */
	function drawChangeTab(locale:LocaleCursor, layout:EditorLayout, gizmo:EditorObjectGizmo):Void {
		final body = editorCardPlaces(layout).body;
		final left = body.x;
		final top = body.y;
		final width = body.width;
		final yaw = switch gizmo.facing {
			case ObjectYaw(yawDegrees): yawDegrees;
			case NoObjectFacing: 0;
		};
		final turns = objectCanTurn(selectedObjectIndex());
		final resizes = gizmo.kind == TriggerZoneGizmo;
		final rows = editorChangeRows(layout, turns, resizes);
		final placeWord = uiCatalog.text(locale, UiMessage.EditorCoordinates);
		ui.draw(placeWord, left, top + rows.place + 2, 14, Color.rgba(126, 205, 209));
		ui.draw('${Std.int(gizmo.x)}, ${Std.int(gizmo.y)}, ${Std.int(gizmo.z)}', left + 10 + ui.width(placeWord, 14), top + rows.place, 18,
			CaxecraftPalette.hudText());
		drawObjectMoveControls(left, top + rows.move, width);
		if (turns)
			drawObjectRotationControls(left, top + rows.turn, width, yaw);
		if (resizes)
			drawTriggerResizeControls(left, top + rows.resize, width, {
				width: Std.int(gizmo.width),
				height: Std.int(gizmo.height),
				depth: Std.int(gizmo.depth)
			});
		ui.draw('${gizmo.width} x ${gizmo.height} x ${gizmo.depth}', left, top + rows.size, 15, CaxecraftPalette.hudText());
		final actionWidth = Std.int((width - 4) / 2);
		if (dialogButton(ui, pointer, editorArea(left, top + rows.actions, actionWidth, 30), uiCatalog.text(locale, UiMessage.EditorDuplicate)))
			duplicateSelectedObject();
		else if (dialogButton(ui, pointer, editorArea(left + 4 + actionWidth, top + rows.actions, actionWidth, 30),
			uiCatalog.text(locale, UiMessage.EditorDelete)))
			deleteSelectedObject();
	}

	/** Draw the place and size of chosen blocks. */
	function drawPlaceCard(locale:LocaleCursor, layout:EditorLayout):Void {
		final selected = selection;
		if (selected == null)
			return;
		final card = editorCardPlaces(layout);
		final left = card.name.x + 4;
		final point = selected.origin;
		final current = projection;
		final paletteCode = current == null ? -1 : paletteCodeAtWorld(current, point.x, point.y, point.z);
		drawEditorTextButton(ui, card.close, "X", layout.textSize, false, false);
		var top = card.name.y + 8;
		ui.draw(uiCatalog.text(locale, UiMessage.EditorCoordinates), left, top, 14, Color.rgba(126, 205, 209));
		top += 22;
		ui.draw('${point.x}, ${point.y}, ${point.z}', left, top, 18, CaxecraftPalette.hudText());
		top += 34;
		ui.draw(uiCatalog.text(locale, UiMessage.EditorMaterial), left, top, 14, Color.rgba(126, 205, 209));
		top += 22;
		ui.draw(paletteCode < 0 ? "-" : '$paletteCode', left, top, 18, CaxecraftPalette.hudText());
		top += 34;
		ui.draw('${selected.size.width} x ${selected.size.height} x ${selected.size.depth}', left, top, 15, CaxecraftPalette.hudText());
	}

	/** List the rows on the Rules side of one thing. */
	function ruleRowsOf(gizmo:EditorObjectGizmo):Array<EditorRuleRow>
		return editorRuleRows(gizmo.id, gizmo.kind == TriggerZoneGizmo, currentRuleSentences(), flowOverlaps, ruleMark);

	/** Return the rows of the rules that show now: of the chosen thing, or of the other rules. */
	function shownRuleRows():Array<EditorRuleRow> {
		if (rowBeforeLog != null)
			return editorTraceRows(flowTrace.rows.length, flowTrace.truncated);
		final choice = openChoice();
		if (choice != null)
			return [for (option in 0...choice.options.length) ChoiceRow(option)];
		if (otherRulesShow())
			return editorOtherRuleRows(currentRuleSentences(), ruleMark);
		final index = selectedObjectIndex();
		return index < 0 ? [] : ruleRowsOf(objectGizmos[index]);
	}

	/** True while the list shows the other rules. Without any of them, it shows the names again. */
	function otherRulesShow():Bool
		return worldListOpen && otherRulesOpen && otherRuleCount() > 0;

	/** Return the rules of the level as sentences, in the order in which they run. */
	function currentRuleSentences():Array<EditorRuleSentence> {
		final current = session;
		if (current == null)
			return [];
		final known = ruleSentences;
		if (known != null && known.revision == current.revision() && known.locale == shownLocale)
			return known.sentences;
		final draft = currentDraftScenario();
		if (draft == null)
			return [];
		final sentences = editorRuleSentences(draft, scenarioLocale(shownLocale));
		ruleSentences = {locale: shownLocale, revision: current.revision(), sentences: sentences};
		return sentences;
	}

	/** Find the marked rule, or `null` when the part that shows has no mark. */
	function markedRule(layout:EditorLayout):Null<EditorRuleSentence> {
		final mark = ruleMark;
		final rows = shownRuleRows();
		if (mark == null || rows.length == 0)
			return null;
		final sentences = currentRuleSentences();
		final parts = editorRowParts(rows, layout);
		if (!editorRuleMarkShows(mark, sentences, rows, parts[editorPartOfRow(parts, ruleRowShown)]))
			return null;
		for (sentence in sentences)
			if (sentence.rule.ruleId.text() == ruleOfMark(mark).text())
				return sentence;
		return null;
	}

	/** Draw the visible part of the rules of one thing, or of the other rules without `thing`. */
	function drawRulesTab(locale:LocaleCursor, layout:EditorLayout, thing:Null<ScenarioId>, resources:EditorRenderResources):Void {
		final card = editorCardPlaces(layout);
		final rows = shownRuleRows();
		final sentences = currentRuleSentences();
		final wanted = ruleToShow;
		ruleToShow = null;
		if (wanted != null)
			for (index in 0...rows.length)
				switch rows[index] {
					case RuleHeadRow(rule, _) if (sentences[rule].rule.ruleId.text() == wanted.text()):
						ruleRowShown = index;
					case _:
				}
		final parts = editorRowParts(rows, layout);
		final index = editorPartOfRow(parts, ruleRowShown);
		final places = editorRuleRoom(layout);
		final room = parts.length == 1 ? places.all : places.part;
		if (parts.length > 1) {
			drawPageButton(card.previous, "<", layout);
			drawPageButton(card.next, ">", layout);
			ui.drawCentered('${index + 1} / ${parts.length}', card.part.x + Std.int(card.part.width / 2), card.part.y, card.part.size, editorColor(Cream));
		}
		final part = parts[index];
		var top = room.y;
		for (row in part.first...part.first + part.count) {
			// An edit replaces the rules, so the other rows wait for the next frame.
			if (drawRuleRow(locale, layout, thing, rows[row], room.x, top, room.width, resources))
				return;
			top += editorRuleRowHeight(rows[row], layout.compact);
		}
		drawRuleBar(locale, layout, places.bar);
	}

	/** Place the sentence for a thing that no rule names inside its row. */
	public static function cardNoRulesText(layout:EditorLayout, left:Int, top:Int, width:Int):HudTextBox
		return textBox(left + 4, top + 4, width - 8, (layout.textSize + 4) * 2, layout.textSize, layout.textSize + 4, false);

	/** Draw one row of the rules. Returns true when one of its ready-made buttons changed something. */
	function drawRuleRow(locale:LocaleCursor, layout:EditorLayout, objectId:Null<ScenarioId>, row:EditorRuleRow, left:Int, top:Int, width:Int,
			resources:EditorRenderResources):Bool {
		final sentences = currentRuleSentences();
		final place = editorRuleRowPlace(layout, row, left, top, width);
		switch row {
			case NewRuleRow:
				final size = layout.compact ? 14 : 16;
				final begins = objectId != null && newRuleStartsOf(objectId).length > 0;
				drawEditorPlate(place, begins ? Cream : Stone, Copper);
				ui.drawCentered(uiCatalog.format(locale, EditorRuleMessage.NewRuleMessage.messageId(), []), place.x + Std.int(place.width / 2),
					place.y + Std.int((place.height - size) / 2), size, editorColor(Ink));
			case ChoiceRow(index):
				final choice = openChoice();
				if (choice != null)
					drawRuleCard(locale, layout, choice.cards[index], place, false, resources);
			case ConnectRow:
				drawEditorTextButton(ui, place, uiCatalog.format(locale, EditorFlowUiMessage.ConnectObjectMessage.messageId(), []), layout.compact ? 14 : 16,
					false, false);
			case OverlapRow(index):
				final overlap = flowOverlaps[index];
				Raylib.DrawRectangle(place.x, place.y, place.width, place.height, editorColor(Cream));
				final box = editorRuleLineText(layout, place);
				for (longest in editorRuleNameLengths()) {
					final text = uiCatalog.format(locale, EditorFlowUiMessage.OverlapMessage.messageId(), [
						cutRuleName(editorThingName(overlap.first), longest),
						cutRuleName(editorThingName(overlap.second), longest)
					]);
					if (ui.fits(text, box)) {
						ui.drawIn(text, box, editorColor(Alarm));
						break;
					}
				}
			case NoRulesRow:
				ui.drawIn(uiCatalog.format(locale, EditorScreenMessage.CardNoRulesMessage.messageId(), []), cardNoRulesText(layout, left, top, width),
					editorColor(Cream));
			case RuleHeadRow(index, number):
				final marked = ruleMark;
				final chosen = marked != null && ruleOfMark(marked).text() == sentences[index].rule.ruleId.text();
				if (chosen)
					Raylib.DrawRectangle(place.x, place.y, place.width, place.height, editorColor(Sun));
				final size = layout.compact ? 14 : 18;
				final heading = sentences[index].pickups.length > 0 ? EditorRuleMessage.SharedRuleNumberMessage : EditorRuleMessage.RuleNumberMessage;
				ui.draw(uiCatalog.format(locale, heading.messageId(), ['$number']), left + 8, place.y + Std.int((place.height - size) / 2), size,
					editorColor(chosen ? Ink : Cream));
			case RuleCardRow(ruleIndex, cardIndex):
				final sentence = sentences[ruleIndex];
				drawRuleCard(locale, layout, sentence.cards[cardIndex], place, isMarkedCard(ruleMark, sentence, cardIndex), resources);
			case NestedCardRow(ruleIndex, cardIndex):
				final rule = sentences[ruleIndex].rule;
				return drawNestedFlowCard(locale, objectId, rule.ruleId, rule.nestedCards[cardIndex], left, top, width);
			case RuleAddRow(index):
				final add = editorRuleAddPlaces(left, top, width, layout.compact, sentences[index].always);
				final size = layout.compact ? 14 : 16;
				final condition = add.condition;
				if (condition != null)
					drawEditorTextButton(ui, condition, uiCatalog.format(locale, EditorRuleMessage.AddOnlyIfMessage.messageId(), []), size, false, false);
				drawEditorTextButton(ui, add.action, uiCatalog.format(locale, EditorRuleMessage.AddThenMessage.messageId(), []), size, false, false);
			case RuleRepeatRow(index):
				drawEditorPlate(place, Cream, Copper);
				ui.drawIn(editorRuleRepeatText(sentences[index].rule.repeat, uiCatalog, locale), editorRuleLineText(layout, place), editorColor(Ink));
			case TraceHeadingRow:
				ui.drawCentered(uiCatalog.text(locale, UiMessage.EditorWorldLog), left + Std.int(width / 2), top + 5, layout.compact ? 13 : 16,
					editorColor(Sun));
			case TraceRow(index):
				final size = layout.compact ? 13 : 15;
				final words = flowTraceText(locale, flowTrace.rows[index]);
				ui.draw(shortEditorText(ui, words, size, width - 12), left + 6, top + 3, size, editorColor(Cream));
			case TraceCutRow:
				ui.draw("…", left + 6, top + 2, 14, editorColor(Cream));
		}
		return false;
	}

	/**
	 * Draw one card: its picture, its word on a colored tag, and the rest of the sentence.
	 *
	 * The word always stands there, so the color is never the only sign. A marked card has
	 * a thick edge, and the buttons for it are at the bottom of the plate.
	 */
	function drawRuleCard(locale:LocaleCursor, layout:EditorLayout, card:EditorRuleCard, place:HudRectangle, marked:Bool,
			resources:EditorRenderResources):Void {
		final asText = card.text.match(AsTextCard(_, _));
		if (marked)
			Raylib.DrawRectangle(place.x - 3, place.y - 3, place.width + 6, place.height + 6, editorColor(Sun));
		Raylib.DrawRectangle(place.x, place.y, place.width, place.height, editorColor(asText ? Stone : card.text.match(GoneCard(_)) ? Cream : Light));
		final areas = editorRuleCardArea(layout, place.x, place.y, place.width);
		drawRulePicture(card.picture, areas.picture, resources);
		final tag = switch card.word {
			case WhenWord: {text: Ink, surface: Sun};
			case OnlyIfWord | AndWord: {text: Cream, surface: Slate};
			case ThenWord: {text: Ink, surface: Leaf};
		};
		final word = editorRuleWordText(card.word, uiCatalog, locale);
		final box = areas.text;
		final lines = editorRuleCardLines(ui, uiCatalog, locale, card, box);
		final top = box.y + Std.int((box.height - lines.length * box.lineHeight) / 2);
		final ink = editorColor(card.text.match(GoneCard(_)) ? Alarm : Ink);
		for (index in 0...lines.length) {
			final line = top + index * box.lineHeight;
			if (index == 0) {
				final wide = ui.width(word, box.size);
				Raylib.DrawRectangle(box.x - 3, line - 1, wide + 6, box.size + 3, editorColor(tag.surface));
				ui.draw(word, box.x, line, box.size, editorColor(tag.text));
				ui.draw(lines[0].substr(word.length + 1), box.x + ui.width(word + " ", box.size) + 3, line, box.size, ink);
			} else
				ui.draw(lines[index], box.x, line, box.size, ink);
		}
	}

	/** Draw the thing of a card, or a simple sign for a goal, a journey, and text. */
	function drawRulePicture(picture:EditorRulePicture, place:HudRectangle, resources:EditorRenderResources):Void {
		final side = place.width;
		final ink = editorColor(Ink);
		switch picture {
			case ThingPicture(id):
				for (index in 0...objectGizmos.length)
					if (objectGizmos[index].id.text() == id.text())
						switch objectVisuals[index] {
							case ItemVisual(asset, cell) | ActorVisual(asset, cell, _) | StatefulObjectVisual(asset, cell):
								drawEditorAssetThumbnail(AtlasAssetThumbnail(asset, cell), place.x, place.y, side, resources);
							case TriggerVolumeVisual:
								// A trigger is a box in the world, so its sign is a box too.
								Raylib.DrawRectangle(place.x + 3, place.y + 3, side - 6, side - 6, ink);
								Raylib.DrawRectangle(place.x + 6, place.y + 6, side - 12, side - 12, editorColor(Light));
							// The words name a voice or a marker, so a wrong picture would only confuse.
							case PlayerSpawnVisual | CheckpointVisual | CompanionVisual(_) | FallbackObjectVisual:
						}
			case ItemPicture(type):
				final shown = contentRegistry.itemPresentation(contentRegistry.itemStorageCode(type));
				if (shown != null)
					drawEditorAssetThumbnail(AtlasAssetThumbnail(shown.asset, shown.cellIndex), place.x, place.y, side, resources);
			case GoalPicture:
				Raylib.DrawRectangle(place.x + 5, place.y + 2, 3, side - 4, ink);
				Raylib.DrawRectangle(place.x + 8, place.y + 3, side - 12, Std.int(side / 2) - 2, editorColor(Leaf));
				Raylib.DrawRectangleLines(place.x + 8, place.y + 3, side - 12, Std.int(side / 2) - 2, ink);
			case TravelPicture:
				Raylib.DrawRectangle(place.x + 2, place.y + Std.int(side / 2) - 2, side - 10, 5, ink);
				for (step in 0...8)
					Raylib.DrawRectangle(place.x + side - 2 - step, place.y + Std.int(side / 2) - step, 1, step * 2 + 1, ink);
			case TextPicture:
				for (line in 0...4)
					Raylib.DrawRectangle(place.x + 4, place.y + 5 + line * Std.int(side / 5), side - (line == 3 ? 16 : 8), 3, ink);
		}
	}

	/** Draw the buttons for the marked card, or say how to begin. */
	function drawRuleBar(locale:LocaleCursor, layout:EditorLayout, bar:HudRectangle):Void {
		final sentence = markedRule(layout);
		if (sentence == null) {
			final choice = openChoice();
			if (choice != null) {
				final asked = choice.question.match(HowBegins) ? EditorRuleMessage.HowBeginsMessage : EditorRuleMessage.WhatHappensMessage;
				ui.drawIn(uiCatalog.format(locale, asked.messageId(), []), editorRuleLineText(layout, bar), editorColor(Sun));
			} else if (flowTrace.rows.length > 0) {
				final label = rowBeforeLog == null ? UiMessage.EditorLastRun : UiMessage.EditorBackRules;
				drawEditorTextButton(ui, bar, uiCatalog.text(locale, label), layout.compact ? 14 : 16, false, false);
			} else if (ruleRowsShowCards())
				ui.drawIn(uiCatalog.format(locale, EditorRuleMessage.TapHintMessage.messageId(), []), editorRuleLineText(layout, bar), editorColor(Cream));
			return;
		}
		for (button in editorRuleBar(layout, markedCard(sentence)))
			drawEditorTextButton(ui, button.place, editorRuleActionText(uiCatalog, locale, button.action), layout.compact ? 14 : 16, false, false);
	}

	/** True when a rule names the chosen thing, so there is a card to tap. */
	function ruleRowsShowCards():Bool {
		if (otherRulesShow())
			return true;
		final index = selectedObjectIndex();
		if (index < 0)
			return false;
		for (sentence in currentRuleSentences())
			if (showsRuleOn(sentence, objectGizmos[index].id))
				return true;
		return false;
	}

	/** Return the marked card of a marked rule, or `null` when the whole rule is marked. */
	function markedCard(sentence:EditorRuleSentence):Null<EditorRuleCard> {
		final mark = ruleMark;
		if (mark == null)
			return null;
		return switch mark {
			case MarkedRule(_): null;
			case MarkedCard(_, card): sentence.cards[card];
		};
	}

	/** Answer one tap on the rules. raygui answers only the rows inside a card of text. */
	function useRuleTap(layout:EditorLayout):Bool {
		final rows = shownRuleRows();
		if (rows.length == 0)
			return false;
		final index = selectedObjectIndex();
		final thing = otherRulesShow() || index < 0 ? null : objectGizmos[index].id;
		final places = editorRuleRoom(layout);
		final marked = markedRule(layout);
		if (marked == null && openChoice() == null && flowTrace.rows.length > 0 && tappedIn(pointer, places.bar)) {
			if (rowBeforeLog == null) {
				rowBeforeLog = ruleRowShown;
				ruleRowShown = 0;
				ruleMark = null;
			} else
				leaveTestLog();
			return true;
		}
		if (rowBeforeLog != null)
			return true;
		if (marked != null)
			for (button in editorRuleBar(layout, markedCard(marked)))
				if (tappedIn(pointer, button.place)) {
					useRuleAction(thing, marked, button.action);
					return true;
				}
		final parts = editorRowParts(rows, layout);
		final part = parts[editorPartOfRow(parts, ruleRowShown)];
		final room = parts.length == 1 ? places.all : places.part;
		var top = room.y;
		for (row in part.first...part.first + part.count) {
			if (tappedIn(pointer, editorRuleRowPlace(layout, rows[row], room.x, top, room.width)))
				return useRuleRow(layout, thing, rows[row], room.x, top, room.width);
			top += editorRuleRowHeight(rows[row], layout.compact);
		}
		return false;
	}

	/** Do what a tap on one row means: mark a card, add one, or change how often a rule happens. */
	function useRuleRow(layout:EditorLayout, thing:Null<ScenarioId>, row:EditorRuleRow, left:Int, top:Int, width:Int):Bool {
		final sentences = currentRuleSentences();
		switch row {
			case NewRuleRow:
				if (thing != null)
					beginNewRule(thing);
			case ChoiceRow(index):
				useRuleOption(index);
			case ConnectRow:
				if (thing != null)
					beginZoneConnection(thing);
			case RuleHeadRow(index, _):
				markRule(sentences[index], MarkedRule(sentences[index].rule.ruleId));
			case RuleCardRow(index, card):
				markRule(sentences[index], MarkedCard(sentences[index].rule.ruleId, card));
			case RuleAddRow(index):
				final sentence = sentences[index];
				final add = editorRuleAddPlaces(left, top, width, layout.compact, sentence.always);
				final condition = add.condition;
				if (condition != null && tappedIn(pointer, condition))
					openFlowCardPanel(IfFlowCardPanel(thing, sentence.rule.ruleId), true);
				else if (tappedIn(pointer, add.action))
					askWhatElse(thing, sentence.rule.ruleId);
				else
					return false;
			case RuleRepeatRow(index):
				final rule = sentences[index].rule;
				final next = nextEditorRuleRepeat(rule.repeat);
				if (next == null)
					openTextWorkspace();
				else
					commitFlowEdit(thing, rule.ruleId, SetRepeat(next));
			case OverlapRow(_) | NoRulesRow | NestedCardRow(_, _) | TraceHeadingRow | TraceRow(_) | TraceCutRow:
				return false;
		}
		return true;
	}

	/** Mark a card or a whole rule. A second tap takes the mark away. */
	function markRule(sentence:EditorRuleSentence, mark:EditorRuleMark):Void {
		final again = switch mark {
			case MarkedRule(_): isMarkedRule(ruleMark, sentence);
			case MarkedCard(_, card): isMarkedCard(ruleMark, sentence, card);
		};
		notice = Ready;
		if (again) {
			ruleMark = null;
			return;
		}
		// The rows inside another marked card disappear, so the new mark can move to another part.
		showMark(mark);
		if (isMarkedRule(mark, sentence) && editorRuleHasText(sentence))
			notice = RuleHint(EditorScreenMessage.SayRuleWithText);
	}

	/** Do the work of one button of the bottom line. */
	function useRuleAction(thing:Null<ScenarioId>, sentence:EditorRuleSentence, action:EditorRuleAction):Void {
		final rule = sentence.rule.ruleId;
		final card = markedCard(sentence);
		switch action {
			case OpenRuleText:
				openTextWorkspace();
			case RemoveWholeRule:
				removeRule(thing, rule);
			case ChangeCard:
				if (card != null)
					openFlowCardPanel(switch card.part {
						case EventPart: WhenFlowCardPanel(thing, rule);
						case ConditionPart(child): child == null ? IfFlowCardPanel(thing, rule) : NestedIfFlowCardPanel(thing, rule, [child]);
						case ActionPart(index): DoFlowCardPanel(thing, rule, index);
					});
			case ChooseTarget:
				final target = card == null ? null : card.target;
				if (target != null) {
					if (isWorldPickableFlowRole(target.reference.role))
						beginFlowReferencePick(thing, rule, target.address, target.index);
					else
						beginFlowDocumentPick(thing, rule, target.address, target.index, target.reference.role);
				}
			case ChangeWords | WriteNewWords:
				if (card != null)
					switch card.part {
						case ActionPart(index):
							if (action == ChangeWords || writeWordsAgain(thing, rule, index)) openRuleWords(rule, index);
						case EventPart | ConditionPart(_):
					}
			case MoveCardUp | MoveCardDown:
				if (card != null)
					switch card.part {
						case ActionPart(index):
							final step = action == MoveCardUp ? -1 : 1;
							final last = sentence.rule.cards.length - 3;
							if (index + step >= 0
								&& index + step <= last
								&& commitFlowEdit(thing, rule, MoveDo(index, index + step))) showMarkedCard(rule, cardOfAction(sentence, index + step));
						case EventPart | ConditionPart(_):
					}
			case RemoveCard:
				if (card != null) {
					final removed = switch card.part {
						case EventPart: false;
						case ConditionPart(child): final current = currentFlowRule(rule); final rest = current == null ? null : withoutRuleCondition(current.predicate,
								child); rest != null && commitFlowEdit(thing, rule, ReplaceIf(rest));
						case ActionPart(index): commitFlowEdit(thing, rule, RemoveDo(index));
					};
					if (removed)
						ruleMark = null;
				}
		}
	}

	/** Mark one card and turn to the part that shows it. */
	function showMarkedCard(rule:ScenarioId, card:Int):Void
		showMark(MarkedCard(rule, card));

	/** Mark a card or a whole rule, and turn to the part that shows it. */
	function showMark(mark:EditorRuleMark):Void {
		ruleMark = mark;
		final sentences = currentRuleSentences();
		final rows = shownRuleRows();
		for (row in 0...rows.length)
			switch rows[row] {
				case RuleCardRow(at, card) if (isMarkedCard(mark, sentences[at], card)):
					ruleRowShown = row;
				case RuleHeadRow(at, _) if (isMarkedRule(mark, sentences[at])):
					ruleRowShown = row;
				case _:
			}
	}

	/** Remove one whole rule as one step, also with the parts that are written as text. */
	function removeRule(thing:Null<ScenarioId>, rule:ScenarioId):Void {
		final current = session;
		if (current == null)
			return;
		switch current.mutate({baseRevision: current.revision(), mutation: Apply(RemoveRule(rule))}) {
			case MutationApplied(_, _, _, _, _, _):
				refreshProjection(false, KeepTerrain);
				showRulesOf(thing);
				ruleMark = null;
				notice = RuleHint(EditorScreenMessage.SayRuleRemoved);
			case MutationUnchanged(_, _):
				notice = Ready;
			case MutationRejected(_, _):
				notice = Invalid;
		}
	}

	/** Return the open list of choices while it still belongs to the level and to the open page. */
	function openChoice():Null<EditorRuleChoice> {
		final choice = ruleChoice;
		final current = session;
		if (choice == null || current == null || choice.revision != current.revision() || choice.locale != shownLocale)
			return null;
		final thing = choice.thing;
		if (thing == null)
			return otherRulesShow() ? choice : null;
		final index = selectedObjectIndex();
		return !otherRulesShow() && index >= 0 && objectGizmos[index].id.text() == thing.text() ? choice : null;
	}

	/** Tell the pointer which question shows, so that a double click answers only one. */
	function shownQuestion():EditorShownQuestion {
		final choice = openChoice();
		return choice == null ? NoQuestion : choice.question.match(HowBegins) ? BeginningQuestion : ResultQuestion;
	}

	/** Show a list of choices in the place of the rules. */
	function askRuleQuestion(thing:Null<ScenarioId>, question:EditorRuleQuestion, options:Array<EditorRuleOption>):Void {
		final current = session;
		final draft = currentDraftScenario();
		if (current == null || draft == null)
			return;
		final before = openChoice();
		final language = scenarioLocale(shownLocale);
		ruleChoice = {
			thing: thing,
			question: question,
			revision: current.revision(),
			locale: shownLocale,
			options: options,
			cards: [for (option in options) ruleOptionCard(option, draft, language)],
			rowBefore: before == null ? ruleRowShown : before.rowBefore
		};
		ruleMark = null;
		ruleRowShown = 0;
		notice = Ready;
	}

	/** Leave the list of choices without a change of the level. */
	function dropRuleChoice():Void {
		final choice = ruleChoice;
		ruleChoice = null;
		if (choice != null)
			ruleRowShown = choice.rowBefore;
	}

	/** Return the ways in which a rule can begin with one thing in this game. */
	function newRuleStartsOf(thing:ScenarioId):Array<EditorRuleOption> {
		final object = presentationObject(thing);
		if (object == null)
			return [];
		final usable = switch object.placement {
			case StatefulObject(type, _, _): contentRegistry.statefulObjectInteractionRadiusMilli(type) > 0;
			case _: false;
		};
		final companion = switch object.placement {
			case Entity(type, _): contentRegistry.isCompanion(type);
			case _: false;
		};
		return newRuleStarts(object, usable, companion);
	}

	/**
	 * Start a new rule about one thing.
	 *
	 * A character with a talk rule gets no second one, because the game would then run both.
	 * The screen goes to the first one instead. One single choice needs no question.
	 */
	function beginNewRule(thing:ScenarioId):Void {
		final draft = currentDraftScenario();
		final options = newRuleStartsOf(thing);
		if (draft == null)
			return;
		if (options.length == 0) {
			notice = RuleHint(EditorScreenMessage.SayNoRuleBegins);
			return;
		}
		final object = presentationObject(thing);
		final talk = object != null && object.placement.match(Npc(_, _, _)) ? talkPlaceOf(thing, draft) : null;
		if (talk != null) {
			final action = talk.action;
			for (sentence in currentRuleSentences())
				if (sentence.rule.ruleId.text() == talk.rule.text())
					showMarkedCard(talk.rule, action == null ? 0 : cardOfAction(sentence, action));
			notice = RuleHint(EditorScreenMessage.SayTalkIsHere);
			return;
		}
		if (options.length == 1)
			chooseRuleOption(thing, HowBegins, options[0]);
		else
			askRuleQuestion(thing, HowBegins, options);
	}

	/** Ask what an existing rule does in addition. The older list has the actions without a card here. */
	function askWhatElse(thing:Null<ScenarioId>, rule:ScenarioId):Void {
		final draft = currentDraftScenario();
		final existing = currentFlowRule(rule);
		if (draft != null && existing != null)
			askRuleQuestion(thing, WhatElse(rule), newWordsOptions(existing.event, draft).concat([OtherActions]));
	}

	/** Answer a tap on one entry of the open list. */
	function useRuleOption(index:Int):Void {
		final choice = openChoice();
		if (choice != null)
			chooseRuleOption(choice.thing, choice.question, choice.options[index]);
	}

	/** Go on after one choice: ask the next question, or make the new words and open them. */
	function chooseRuleOption(thing:Null<ScenarioId>, question:EditorRuleQuestion, option:EditorRuleOption):Void {
		final draft = currentDraftScenario();
		if (draft == null)
			return;
		final first = uiCatalog.text(shownLocale, UiMessage.EditorFirstSentence);
		switch question {
			case HowBegins:
				switch option {
					case BeginsWith(event):
						final next = newWordsOptions(event, draft);
						if (next.length == 1) addNewWords(thing,
							newRuleWithWords(event, next[0], first, draft)); else askRuleQuestion(thing, WhatHappens(event), next);
					case ReadsWords | SpeaksWords(_) | OtherActions:
				}
			case WhatHappens(event):
				addNewWords(thing, newRuleWithWords(event, option, first, draft));
			case WhatElse(id):
				final rule = currentFlowRule(id);
				if (rule != null)
					if (option.match(OtherActions)) {
						dropRuleChoice();
						openFlowCardPanel(InsertDoFlowCardPanel(thing, id, rule.actions.length));
					} else
						addNewWords(thing, moreWords(rule, option, first, draft));
		}
	}

	/** Put new words and their rule into the level as one step, and open the sentences. */
	function addNewWords(thing:Null<ScenarioId>, plan:Null<EditorNewWordsPlan>):Void {
		final current = session;
		if (current == null)
			return;
		if (plan == null) {
			notice = RuleHint(EditorScreenMessage.SayNoMoreRoom);
			return;
		}
		switch current.mutate({baseRevision: current.revision(), mutation: ApplyBatch(plan.commands)}) {
			case MutationApplied(_, _, _, _, _, _):
				notice = Ready;
				ruleChoice = null;
				refreshProjection(false, KeepTerrain);
				followRule(thing, plan.rule);
				for (sentence in currentRuleSentences())
					if (sentence.rule.ruleId.text() == plan.rule.text()) {
						showMarkedCard(plan.rule, cardOfAction(sentence, plan.action));
						if (thing != null && sentence.pickups.length > 0)
							notice = RuleHint(EditorScreenMessage.SayRuleForAll);
					}
				openRuleWords(plan.rule, plan.action);
			case MutationUnchanged(_, _) | MutationRejected(_, _):
				notice = Invalid;
		}
	}

	/** Return the position of one action in its sentence. */
	static function cardOfAction(sentence:EditorRuleSentence, action:Int):Int {
		for (card in 0...sentence.cards.length)
			switch sentence.cards[card].part {
				case ActionPart(index) if (index == action):
					return card;
				case _:
			}
		return 0;
	}

	/** Open the sentences of one card in the place of the rules. */
	function openRuleWords(rule:ScenarioId, action:Int):Void {
		if (!commitOpenSentence())
			return;
		ruleChoice = null;
		forgetSentence();
		ruleWords = {rule: rule, action: action};
		wordsCopied = false;
		sentenceShown = 0;
		syncSentence();
	}

	/** Go from the sentences back to the rule, after the typed words became a step. */
	function closeRuleWords():Void {
		if (!commitOpenSentence())
			return;
		forgetSentence();
		ruleWords = null;
		wordsCopied = false;
	}

	/** Give a card a first sentence as one step, because its old words were removed. */
	function writeWordsAgain(thing:Null<ScenarioId>, rule:ScenarioId, action:Int):Bool {
		final current = session;
		final draft = currentDraftScenario();
		final commands = draft == null ? null : writeNewWords(rule, action, uiCatalog.text(shownLocale, UiMessage.EditorFirstSentence), draft);
		if (current == null || commands == null)
			return false;
		return switch current.mutate({baseRevision: current.revision(), mutation: ApplyBatch(commands)}) {
			case MutationApplied(_, _, _, _, _, _):
				notice = Ready;
				refreshProjection(false, KeepTerrain);
				showRulesOf(thing);
				true;
			case MutationUnchanged(_, _): false;
			case MutationRejected(_, _):
				notice = Invalid;
				false;
		};
	}

	/** Draw one editable row for a nested condition or a weighted action. */
	function drawNestedFlowCard(locale:LocaleCursor, zone:Null<ScenarioId>, rule:ScenarioId, card:EditorFlowNestedCard, left:Int, top:Int, width:Int):Bool {
		final visual = nestedFlowCardVisual(locale, card);
		final inset = visual.depth * 12;
		Raylib.DrawRectangle(left + inset, top, width - inset, 26, Color.rgba(11, 25, 31));
		ui.draw("↳", left + inset + 5, top + 5, 13, visual.color);
		ui.draw(shortEditorText(ui, visual.summary, 12, width - inset - 78), left + inset + 24, top + 5, 12, CaxecraftPalette.hudText());
		if (!dialogButton(ui, pointer, editorArea(left + width - 50, top + 2, 47, 22),
			uiCatalog.format(locale, EditorFlowUiMessage.EditMessage.messageId(), [])))
			return false;
		switch card {
			case NestedIfFlowCard(path, _, _, _, _):
				openFlowCardPanel(NestedIfFlowCardPanel(zone, rule, path.copy()));
			case NestedDoFlowCard(parentActionIndex, choiceIndex, actionIndex, _, _, _, _, _):
				openFlowCardPanel(NestedDoFlowCardPanel(zone, rule, parentActionIndex, choiceIndex, actionIndex));
		}
		return true;
	}

	/** Format stable trace IDs with localized card keywords and technical symbols. */
	function flowTraceText(locale:LocaleCursor, row:EditorFlowTraceRow):String
		return switch row {
			case SourceTrace(event, actor):
				uiCatalog.format(locale, EditorFlowUiMessage.WhenMessage.messageId(), [])
				+ "  "
				+ event
				+ (actor == null ? "" : "  " + actor.text());
			case PredicateTrace(rule, event, actor, passed):
				uiCatalog.format(locale, EditorFlowUiMessage.IfMessage.messageId(), [])
				+ "  "
				+ rule.text()
				+ "  "
				+ event
				+ (actor == null ? "" : "  " + actor.text())
				+ (passed ? "  ✓" : "  ×");
			case ActionTrace(owner, action):
				uiCatalog.format(locale, EditorFlowUiMessage.DoMessage.messageId(), [])
				+ "  "
				+ owner.text()
				+ "  "
				+ action;
			case FollowUpTrace(owner, event, readyTick):
				'→  ${owner.text()}  $event  @${readyTick.epoch}:${readyTick.offset}';
			case SequenceTrace(owner, timer, sequence, readyTick):
				'→  ${owner.text()}  ${timer.text()}  ${sequence.text()}  @${readyTick.epoch}:${readyTick.offset}';
		};

	/** Resolve one nested row without losing its typed descriptor or address. */
	function nestedFlowCardVisual(locale:LocaleCursor, card:EditorFlowNestedCard):{final depth:Int; final summary:String; final color:Color;} {
		return switch card {
			case NestedIfFlowCard(_, depth, _, text, _): {
					depth: depth,
					summary: uiCatalog.format(locale, text.message, text.arguments),
					color: Color.rgba(84, 191, 205)
				};
			case NestedDoFlowCard(_, choiceIndex, actionIndex, weight, depth, _, text, _): {
					depth: depth,
					summary: '${choiceIndex + 1} ×$weight · ${actionIndex + 1}  ${uiCatalog.format(locale, text.message, text.arguments)}',
					color: Color.rgba(111, 174, 91)
				};
		};
	}

	/** After a commit the old page number is stale. Find the edited card in the new rule. */
	function revealEditedCard(rule:ScenarioId, address:EditorFlowCardAddress, child:Null<Int> = null):Void {
		ruleToShow = null;
		for (sentence in currentRuleSentences())
			if (sentence.rule.ruleId.text() == rule.text()) {
				for (index in 0...sentence.cards.length) {
					final matches = switch sentence.cards[index].part {
						case EventPart: address.match(WhenCardAddress);
						case ConditionPart(at): address.match(IfCardAddress) && (child == null || at == child);
						case ActionPart(at): switch address {
								case DoCardAddress(expected): at == expected;
								case _: false;
							}
					};
					if (matches) {
						showMarkedCard(rule, index);
						return;
					}
				}
				showMark(MarkedRule(rule));
				return;
			}
	}

	/** Apply one typed palette decision through the canonical rule command. */
	function applyFlowCardPanelAction(action:CaxecraftFlowCardPanelAction):Void {
		switch action {
			case KeepFlowCardPanel:
			case CloseFlowCardPanel:
				flowCardLibraryTarget = NoFlowCardPanel;
			case SelectFlowEvent(zone, rule, value):
				final draft = currentDraftScenario();
				final edited = currentFlowRule(rule);
				if (draft == null || edited == null)
					staleFlowPick();
				else
					switch changeBeginning(edited, value, draft) {
						case FlowRuleAuthored(next):
							if (commitFlowRule(zone, next)) {
								flowCardLibraryTarget = NoFlowCardPanel;
								revealEditedCard(rule, WhenCardAddress);
							}
						case FlowRuleUnchanged | FlowRuleAuthoringRejected(_):
							notice = Invalid;
					}
			case SelectFlowPredicate(zone, rule, path, value):
				final draft = currentDraftScenario();
				final edited = currentFlowRule(rule);
				final edit = path != null ? ReplaceNestedIf(path,
					value) : draft == null || edited == null ? ReplaceIf(value) : firstConditionEdit(edited, value, draft);
				if (commitFlowEdit(zone, rule, edit)) {
					flowCardLibraryTarget = NoFlowCardPanel;
					revealEditedCard(rule, IfCardAddress, path == null || path.length == 0 ? null : path[0]);
				}
			case SelectFlowAction(zone, rule, actionIndex, choiceIndex, nestedActionIndex, insert, value):
				final edit = choiceIndex >= 0 ? ReplaceNestedChoiceDo(actionIndex, choiceIndex, nestedActionIndex,
					value) : insert ? InsertDo(actionIndex, value) : ReplaceDo(actionIndex, value);
				if (commitFlowEdit(zone, rule, edit)) {
					flowCardLibraryTarget = NoFlowCardPanel;
					revealEditedCard(rule, DoCardAddress(actionIndex));
				}
			case SelectFlowSequenceAction(sequenceId, actionIndex, insert, value):
				final sequence = currentFlowSequence(sequenceId);
				if (sequence == null)
					notice = Invalid;
				else {
					final edit = insert ? InsertSequenceDo(actionIndex, value) : ReplaceSequenceDo(actionIndex, value);
					switch editFlowSequence(sequence, edit) {
						case FlowSequenceAuthored(next):
							if (commitFlowDefinition(PutFlowSequence(next))) flowCardLibraryTarget = NoFlowCardPanel;
						case FlowSequenceUnchanged:
							flowCardLibraryTarget = NoFlowCardPanel;
						case FlowSequenceAuthoringRejected:
							notice = Invalid;
					}
				}
		}
	}

	/** Apply one typed decision from the Advanced Flow declaration modal. */
	function applyFlowDefinitionPanelAction(action:CaxecraftFlowDefinitionPanelAction):Void {
		switch action {
			case KeepFlowDefinitionPanel:
			case CloseFlowDefinitionPanel:
				// Done keeps a typed name. Only Cancel and Escape discard it.
				if (!commitOpenRuleName())
					return;
				flowDefinitionsOpen = false;
				focusedControl = EditorFocusTarget.Advanced;
			case ApplyFlowDefinition(command):
				commitFlowDefinition(command);
			case OpenFlowSequenceAction(sequence, actionIndex, insert):
				openFlowCardPanel(insert ? InsertSequenceDoFlowCardPanel(sequence, actionIndex) : SequenceDoFlowCardPanel(sequence, actionIndex));
			case BeginFlowDefinitionRename(target):
				beginFlowDefinitionRename(target);
			case CommitFlowDefinitionRename(target, value):
				commitFlowDefinitionRename(target, value);
			case CancelFlowDefinitionRename:
				cancelFlowDefinitionRename();
		}
	}

	/** Start one temporary identity field from the accepted declaration ID. */
	function beginFlowDefinitionRename(target:CaxecraftFlowDefinitionRenameTarget):Void {
		final name = flowDefinitionName;
		if (name == null)
			return;
		final value = switch target {
			case NoFlowDefinitionRename: return;
			case VariableDefinitionRename(id) | SequenceDefinitionRename(id): id.text();
			case ParameterDefinitionRename(_, _, id): id.text();
		};
		if (!name.replace(value))
			return;
		startTypingLater(RuleNameField);
		refusedRuleName = "";
		flowDefinitionRenameTarget = target;
	}

	/** Commit one stable-ID rename; false keeps the field open for a correction. */
	function commitFlowDefinitionRename(target:CaxecraftFlowDefinitionRenameTarget, value:String):Bool {
		final after = new ScenarioId(value);
		final command:Null<EditorCommand> = switch target {
			case NoFlowDefinitionRename: null;
			case VariableDefinitionRename(before): RenameFlowVariable(before, after);
			case SequenceDefinitionRename(before): RenameFlowSequence(before, after);
			case ParameterDefinitionRename(sequenceId, parameterIndex, before):
				final sequence = currentFlowSequence(sequenceId);
				if (sequence == null
					|| parameterIndex < 0
					|| parameterIndex >= sequence.parameters.length
					|| sequence.parameters[parameterIndex].id.text() != before.text()) null; else EditFlowSequenceParameter(sequenceId,
					ReplaceFlowParameter(parameterIndex, {
						id: after,
						initial: sequence.parameters[parameterIndex].initial
					}));
		};
		if (command == null) {
			notice = Invalid;
			return false;
		}
		if (!commitFlowDefinition(command)) {
			refusedRuleName = value;
			notice = InvalidReason(UiMessage.EditorRuleNameRefused);
			return false;
		}
		cancelFlowDefinitionRename();
		return true;
	}

	/** Discard only temporary text; the canonical Flow document is unchanged. */
	function cancelFlowDefinitionRename():Void {
		final name = flowDefinitionName;
		if (name != null)
			name.setEditing(false);
		flowDefinitionRenameTarget = NoFlowDefinitionRename;
	}

	/** Commit one variable or sequence edit through canonical history. */
	function commitFlowDefinition(command:EditorCommand):Bool {
		final current = session;
		if (current == null)
			return false;
		return switch current.mutate({baseRevision: current.revision(), mutation: Apply(command)}) {
			case MutationApplied(_, _, _, _, _, _):
				notice = Ready;
				refreshProjection(false, KeepTerrain);
				final draft = currentDraftScenario();
				if (draft != null)
					flowDefinitionSelection = movePaletteSelection(flowDefinitionSelection, flowDefinitionRows(draft, flowContentChoices.states).length, 0);
				true;
			case MutationUnchanged(_, _):
				notice = Ready;
				true;
			case MutationRejected(_, _):
				notice = Invalid;
				false;
		};
	}

	/** Open Advanced Flow declarations at the first deterministic row. */
	function openFlowDefinitions():Void {
		if (textWorkspaceOpen && !closeTextWorkspace())
			return;
		flowDefinitionsOpen = true;
		flowDefinitionSelection = 0;
		cancelFlowDefinitionRename();
		assetBrowserOpen = false;
		focusedControl = EditorFocusTarget.Advanced;
	}

	/** Apply one revision-bound document selection through typed reference traversal. */
	function applyFlowDocumentPanelAction(action:CaxecraftFlowDocumentPanelAction):Void {
		switch action {
			case KeepFlowDocumentPanel:
			case CloseFlowDocumentPanel:
				flowDocumentPickMode = NoFlowDocumentPanel;
			case SelectFlowDocumentReference(zone, ruleId, card, referenceIndex, role, revision, value):
				final current = session;
				final rule = current != null && current.revision() == revision ? currentFlowRule(ruleId) : null;
				if (rule == null)
					staleFlowPick();
				else {
					final draft = currentDraftScenario();
					if (draft == null)
						staleFlowPick();
					else
						switch applyFlowDocumentPick(rule, card, referenceIndex, value, role, draft) {
							case FlowRuleAuthored(next):
								if (commitFlowRule(zone, next)) {
									flowDocumentPickMode = NoFlowDocumentPanel;
									revealEditedCard(ruleId, card);
								}
							case FlowRuleUnchanged:
								flowDocumentPickMode = NoFlowDocumentPanel;
							case FlowRuleAuthoringRejected(_): notice = Invalid;
						}
				}
		}
	}

	/** True while the extracted card panel owns input and drawing. */
	function flowCardLibraryOpen():Bool
		return flowCardPanelOpen(flowCardLibraryTarget);

	/** Reveal the existing card exactly once. A new condition has no visible predecessor. */
	function openFlowCardPanel(target:CaxecraftFlowCardPanelTarget, adding:Bool = false):Void {
		flowCardLibraryTarget = target;
		final draft = currentDraftScenario();
		if (draft == null || adding)
			flowCardWindow.open(-1);
		else
			openSavedCard(flowCardWindow, target, draft, uiCatalog, shownLocale);
	}

	/** True while the extracted document panel owns input and drawing. */
	function flowDocumentPickerOpen():Bool
		return flowDocumentPanelOpen(flowDocumentPickMode);

	/** Reveal the referenced document rather than a default identity. */
	function openFlowDocumentPanel(target:CaxecraftFlowDocumentPanelTarget):Void {
		flowDocumentPickMode = target;
		final draft = currentDraftScenario();
		flowDocumentWindow.open(draft == null ? -1 : savedDocumentRow(target, draft));
	}

	/**
	 * Read one isolated Flow-authoring draft at most once per document revision.
	 *
	 * An open card or document picker draws across many frames. The editor session
	 * parses one copy for the first frame after an edit, then this screen reuses
	 * that private read-only copy until the revision changes.
	 */
	function currentDraftScenario():Null<Scenario> {
		final current = session;
		if (current == null)
			return null;
		final cached = flowAuthoringDraft;
		if (cached != null && flowAuthoringRevision == current.revision())
			return cached;
		return switch current.query(InspectDraft) {
			case DraftObserved(revision, draft):
				flowAuthoringDraft = draft;
				flowAuthoringRevision = revision;
				draft;
			case _: null;
		};
	}

	/** Draw the sky preview and both columns on the same surface as the other editor dialogs. */
	function drawEnvironmentPanel(locale:LocaleCursor, width:Int, height:Int, resources:EditorRenderResources):Void {
		final panel = editorEnvironmentPanel(width, height);
		drawEditorDialog(ui, resources, width, height, panel, uiCatalog.text(locale, UiMessage.EditorEnvironment));
		final current = environment;
		if (current != null) {
			final x = panel.x + panel.width - 104;
			Raylib.DrawRectangle(x, panel.y + 8, 84, 26, editorColor(DarkBark));
			Raylib.DrawRectangle(x + 3, panel.y + 11, 78, 20, Color.rgbaClamped(current.sky.red, current.sky.green, current.sky.blue));
		}
		for (index in 0...18) {
			final control = environmentControlAt(index);
			final row = editorEnvironmentRow(panel, index);
			if (control == Done) {
				if (dialogButton(ui, pointer, row, uiCatalog.text(locale, UiMessage.EditorEnvironmentDone), Leaf)) {
					environmentControl = control;
					closeEnvironmentPanel();
				}
			} else
				drawEnvironmentRow(locale, control, row);
			if (environmentControl == control) {
				for (edge in 1...3)
					Raylib.DrawRectangleLines(row.x - edge, row.y - edge, row.width + 2 * edge, row.height + 2 * edge, CaxecraftPalette.selection());
			}
		}
	}

	/**
	 * Keep Off and On in the same order as the keyboard's decrease and increase.
	 * A missing sky has no selected values for its dependent settings.
	 */
	function drawEnvironmentRow(locale:LocaleCursor, control:EditorEnvironmentControl, row:HudRectangle):Void {
		final wide = row.width >= 420;
		final size = wide ? 20 : 16;
		final reading = environmentReading(control);
		final toggle = switch reading {
			case SwitchValue(_): true;
			case NumberValue(_): false;
		};
		final steps = editorEnvironmentSteps(row, toggle);
		final less = steps.less;
		final more = steps.more;
		final label = environmentControlLabel(uiCatalog, locale, control);
		final labelSize = dialogTextSize(ui, label, size, less.x - row.x - 18);
		ui.draw(label, row.x + 8, row.y + Std.int((row.height - labelSize) / 2), labelSize, editorColor(Cream));
		var decrease = false;
		var increase = false;
		switch reading {
			case SwitchValue(enabled):
				decrease = dialogButton(ui, pointer, less, onOff(locale, false), enabled == false ? Sun : Cream);
				increase = dialogButton(ui, pointer, more, onOff(locale, true), enabled == true ? Sun : Cream);
			case NumberValue(value):
				final numberSize = dialogTextSize(ui, value, size, more.x - less.x - less.width - 4);
				ui.drawCentered(value, Std.int((less.x + less.width + more.x) / 2), row.y + Std.int((row.height - numberSize) / 2), numberSize,
					editorColor(Sun));
				decrease = dialogStep(pointer, less, false);
				increase = dialogStep(pointer, more, true);
		}
		if (decrease || increase) {
			environmentControl = control;
			applyEnvironmentControl(control, increase ? EditorEnvironmentDirection.Increase : EditorEnvironmentDirection.Decrease);
		}
	}

	/** Localized label for one closed environment field. */
	public static function environmentControlLabel(uiCatalog:RuntimeUiCatalog, locale:LocaleCursor, control:EditorEnvironmentControl):String {
		final sky = uiCatalog.text(locale, UiMessage.EditorEnvironmentSky);
		final sun = uiCatalog.text(locale, UiMessage.EditorEnvironmentSun);
		final clouds = uiCatalog.text(locale, UiMessage.EditorEnvironmentClouds);
		return switch control {
			case Enabled: uiCatalog.text(locale, UiMessage.EditorEnvironmentEnabled);
			case SkyRed: '$sky R';
			case SkyGreen: '$sky G';
			case SkyBlue: '$sky B';
			case SunEnabled: sun;
			case SunX: '$sun X';
			case SunY: '$sun Y';
			case SunZ: '$sun Z';
			case SunRadius: '$sun ${uiCatalog.text(locale, UiMessage.EditorEnvironmentRadius)}';
			case CloudCount: '$clouds #';
			case CloudSpeed: '$clouds >>';
			case CloudSeed: '$clouds ${uiCatalog.text(locale, UiMessage.EditorEnvironmentSeed)}';
			case NorthEdge: uiCatalog.text(locale, UiMessage.EditorEnvironmentNorth);
			case SouthEdge: uiCatalog.text(locale, UiMessage.EditorEnvironmentSouth);
			case EastEdge: uiCatalog.text(locale, UiMessage.EditorEnvironmentEast);
			case WestEdge: uiCatalog.text(locale, UiMessage.EditorEnvironmentWest);
			case ContinueWater: uiCatalog.text(locale, UiMessage.EditorEnvironmentWater);
			case Done: uiCatalog.text(locale, UiMessage.EditorEnvironmentDone);
		};
	}

	/** Current authored value shown beside one environment field. */
	function environmentReading(control:EditorEnvironmentControl):EnvironmentReading {
		final current = environment;
		return switch control {
			case Enabled: SwitchValue(current != null);
			case SunEnabled: SwitchValue(current == null ? null : current.sun != null);
			case NorthEdge: SwitchValue(current == null ? null : hasEnvironmentEdge(current.edges, North));
			case SouthEdge: SwitchValue(current == null ? null : hasEnvironmentEdge(current.edges, South));
			case EastEdge: SwitchValue(current == null ? null : hasEnvironmentEdge(current.edges, East));
			case WestEdge: SwitchValue(current == null ? null : hasEnvironmentEdge(current.edges, West));
			case ContinueWater: SwitchValue(current == null ? null : current.continueWater);
			case SkyRed: NumberValue(current == null ? "-" : '${current.sky.red}');
			case SkyGreen: NumberValue(current == null ? "-" : '${current.sky.green}');
			case SkyBlue: NumberValue(current == null ? "-" : '${current.sky.blue}');
			case SunX: NumberValue(current == null || current.sun == null ? "-" : '${current.sun.x}');
			case SunY: NumberValue(current == null || current.sun == null ? "-" : '${current.sun.y}');
			case SunZ: NumberValue(current == null || current.sun == null ? "-" : '${current.sun.z}');
			case SunRadius: NumberValue(current == null || current.sun == null ? "-" : '${current.sun.radiusMilli}');
			case CloudCount: NumberValue(current == null ? "-" : '${current.clouds.count}');
			case CloudSpeed: NumberValue(current == null ? "-" : '${current.clouds.speedMilli}');
			case CloudSeed: NumberValue(current == null ? "-" : '${current.clouds.seed}');
			case Done: NumberValue("");
		};
	}

	/** Localized Boolean value shared by environment toggles. */
	function onOff(locale:LocaleCursor, enabled:Bool):String
		return uiCatalog.text(locale, enabled ? UiMessage.EditorEnvironmentOn : UiMessage.EditorEnvironmentOff);

	/** True when the current environment includes one closed finite-world edge. */
	static function hasEnvironmentEdge(edges:Array<ScenarioHorizonEdge>, expected:ScenarioHorizonEdge):Bool {
		for (edge in edges)
			if (edge == expected)
				return true;
		return false;
	}

	/** Map each visible row without converting an unchecked integer to an enum. */
	static function environmentControlAt(index:Int):EditorEnvironmentControl {
		return switch index {
			case 0: Enabled;
			case 1: SkyRed;
			case 2: SkyGreen;
			case 3: SkyBlue;
			case 4: SunEnabled;
			case 5: SunX;
			case 6: SunY;
			case 7: SunZ;
			case 8: SunRadius;
			case 9: CloudCount;
			case 10: CloudSpeed;
			case 11: CloudSeed;
			case 12: NorthEdge;
			case 13: SouthEdge;
			case 14: EastEdge;
			case 15: WestEdge;
			case 16: ContinueWater;
			case _: Done;
		};
	}

	/** Draw six compact axis controls for the selected authored object. */
	function drawObjectMoveControls(left:Int, top:Int, width:Int):Void {
		final gap = 4;
		final buttonWidth = Std.int((width - gap * 5) / 6);
		moveObjectButton("X-", left, top, buttonWidth, {x: -1, y: 0, z: 0});
		moveObjectButton("X+", left + buttonWidth + gap, top, buttonWidth, {x: 1, y: 0, z: 0});
		moveObjectButton("Y-", left + (buttonWidth + gap) * 2, top, buttonWidth, {x: 0, y: -1, z: 0});
		moveObjectButton("Y+", left + (buttonWidth + gap) * 3, top, buttonWidth, {x: 0, y: 1, z: 0});
		moveObjectButton("Z-", left + (buttonWidth + gap) * 4, top, buttonWidth, {x: 0, y: 0, z: -1});
		moveObjectButton("Z+", left + (buttonWidth + gap) * 5, top, buttonWidth, {x: 0, y: 0, z: 1});
	}

	/** Submit one axis button without keeping widget-local movement state. */
	function moveObjectButton(label:String, left:Int, top:Int, width:Int, delta:VoxelPoint):Void {
		if (dialogButton(ui, pointer, editorArea(left, top, width, 26), label))
			moveSelectedObject(delta);
	}

	/** Show the current facing direction between two quarter-turn actions. */
	function drawObjectRotationControls(left:Int, top:Int, width:Int, yawDegrees:Int):Void {
		final gap = 4;
		final valueWidth = 70;
		final buttonWidth = Std.int((width - valueWidth - gap * 2) / 2);
		if (dialogButton(ui, pointer, editorArea(left, top, buttonWidth, 26), "-90"))
			rotateSelectedObject(-90);
		ui.draw('${yawDegrees} deg', left + buttonWidth + gap + 8, top + 6, 14, CaxecraftPalette.selection());
		if (dialogButton(ui, pointer, editorArea(left + buttonWidth + gap * 2 + valueWidth, top, buttonWidth, 26), "+90"))
			rotateSelectedObject(90);
	}

	/** Draw exact width, height, and depth actions only for a trigger volume. */
	function drawTriggerResizeControls(left:Int, top:Int, width:Int, size:VoxelSize):Void {
		final gap = 4;
		final buttonWidth = Std.int((width - gap * 5) / 6);
		resizeTriggerButton("W-", left, top, buttonWidth, {width: size.width - 1, height: size.height, depth: size.depth});
		resizeTriggerButton("W+", left + buttonWidth + gap, top, buttonWidth, {width: size.width + 1, height: size.height, depth: size.depth});
		resizeTriggerButton("H-", left + (buttonWidth + gap) * 2, top, buttonWidth, {width: size.width, height: size.height - 1, depth: size.depth});
		resizeTriggerButton("H+", left + (buttonWidth + gap) * 3, top, buttonWidth, {width: size.width, height: size.height + 1, depth: size.depth});
		resizeTriggerButton("D-", left + (buttonWidth + gap) * 4, top, buttonWidth, {width: size.width, height: size.height, depth: size.depth - 1});
		resizeTriggerButton("D+", left + (buttonWidth + gap) * 5, top, buttonWidth, {width: size.width, height: size.height, depth: size.depth + 1});
	}

	/** Submit one exact trigger size without keeping widget-local object state. */
	function resizeTriggerButton(label:String, left:Int, top:Int, width:Int, target:VoxelSize):Void {
		if (dialogButton(ui, pointer, editorArea(left, top, width, 26), label))
			resizeSelectedTrigger(target);
	}

	/**
	 * Ask before unsaved work can disappear.
	 *
	 * Ivvy asks. The answers have equal size, and the safe one comes first and has the
	 * focus. A failed save returns to the editor with its reason in view.
	 */
	function drawLeavePrompt(locale:LocaleCursor, width:Int, height:Int, resources:EditorRenderResources):EditorScreenAction {
		final layout = editorLeaveLayout(width, height, discardingText ? 2 : 3);
		final answers = discardingText ? [EditorFocusTarget.KeepEditing, EditorFocusTarget.LeaveWithoutSaving] : leaveFocusOrder();
		drawEditorPanel(resources, width, height, layout.panel);
		resources.runtimeTextures.drawCell("ivvy", 0, layout.ivvy.x, layout.ivvy.y, layout.ivvy.width, layout.ivvy.height);
		if (discardingText)
			ui.drawIn(uiCatalog.text(locale, UiMessage.EditorTextDiscardQuestion), layout.explanation, editorColor(Cream));
		else {
			final name = worldName;
			// Half of the two lines stays free for the words around a very long name.
			final shown = name == null ? "" : shortEditorText(ui, shownWorldName(name.text()), layout.explanation.size, layout.explanation.width);
			ui.drawIn(uiCatalog.text(locale, UiMessage.EditorUnsavedChanges), layout.title, editorColor(Cream));
			ui.drawIn(uiCatalog.format(locale, EditorScreenMessage.UnsavedMessage.messageId(), [shown]), layout.explanation, editorColor(Cream));
		}
		final size = editorLayout(width, height).textSize + 2;
		var pressed:Null<EditorFocusTarget> = null;
		for (answer in answers) {
			final place = switch answer {
				case SaveAndLeave: layout.saveAndLeave;
				case LeaveWithoutSaving: layout.leave;
				case _: layout.keep;
			};
			final message = switch answer {
				case SaveAndLeave: UiMessage.EditorSaveAndLeave;
				case LeaveWithoutSaving: discardingText ? UiMessage.EditorTextDiscard : UiMessage.EditorLeaveWithoutSaving;
				case _: UiMessage.EditorKeepEditing;
			};
			final icon = switch answer {
				case SaveAndLeave: SaveIcon;
				case LeaveWithoutSaving: DoorIcon;
				case _: HandIcon;
			};
			// The ring always shows here, because Enter works at once.
			drawEditorButton(ui, resources, place, icon, uiCatalog.text(locale, message), size, answer == SaveAndLeave ? Leaf : Cream,
				focusedControl == answer);
			if (tappedIn(pointer, place))
				pressed = answer;
		}
		if (pressed == null)
			return StayInEditor;
		focusedControl = pressed;
		pointer = cancelEditorPointer(pointer);
		return activateFocusedControl();
	}

	/** Read one device-neutral keyboard command without stealing text-box input. */
	function readKeyboardNavigation():NavigationCommand {
		if (Raylib.IsKeyPressed(KeyboardKey.Tab))
			return navigationForKey(KeyboardKey.Tab);
		if (Raylib.IsKeyPressed(KeyboardKey.Up))
			return navigationForKey(KeyboardKey.Up);
		if (Raylib.IsKeyPressed(KeyboardKey.Down))
			return navigationForKey(KeyboardKey.Down);
		if (Raylib.IsKeyPressed(KeyboardKey.Left))
			return navigationForKey(KeyboardKey.Left);
		if (Raylib.IsKeyPressed(KeyboardKey.Right))
			return navigationForKey(KeyboardKey.Right);
		if (Raylib.IsKeyPressed(KeyboardKey.Escape))
			return navigationForKey(KeyboardKey.Escape);
		if (Raylib.IsKeyPressed(KeyboardKey.Enter))
			return navigationForKey(KeyboardKey.Enter);
		if (Raylib.IsKeyPressed(KeyboardKey.Space))
			return navigationForKey(KeyboardKey.Space);
		return NavigationCommand.None;
	}

	/**
	 * Translate one pressed key for the panel that is open.
	 *
	 * Tab moves forward and Shift-Tab moves backward. Enter or Space activates
	 * the focused control. While a text field is open, every key belongs to that
	 * field and the result is `None`.
	 */
	function navigationForKey(key:KeyboardKey):NavigationCommand {
		final field = openField();
		if (field != NoOpenField) {
			applyFieldKey(field, key);
			return NavigationCommand.None;
		}
		if (assetBrowserOpen && key == KeyboardKey.Tab) {
			final search = assetSearch;
			if (search != null)
				search.setEditing(true);
			return NavigationCommand.None;
		}
		final sideways = assetBrowserOpen || environmentPanelOpen || morePanelOpen || leavePromptOpen;
		return switch key {
			case Tab if (!textWorkspaceOpen):
				final backward = Raylib.IsKeyDown(KeyboardKey.LeftShift) || Raylib.IsKeyDown(KeyboardKey.RightShift);
				backward ? NavigationCommand.Up : NavigationCommand.Down;
			case Up if (textWorkspaceOpen || sideways): NavigationCommand.Up;
			case Down if (textWorkspaceOpen || sideways): NavigationCommand.Down;
			case Left if (sideways): NavigationCommand.Left;
			case Right if (sideways): NavigationCommand.Right;
			case Escape: NavigationCommand.Cancel;
			case Enter | Space: NavigationCommand.Confirm;
			case _: NavigationCommand.None;
		};
	}

	/**
	 * Name the visible text field that is being typed in.
	 *
	 * This is the one answer to "does a key belong to text?". A field behind an
	 * open panel does not count, because the creator cannot see it.
	 */
	function openField():EditorOpenField {
		if (leavePromptOpen)
			return NoOpenField;
		if (textWorkspaceOpen)
			return isTyping(textLineEditor) ? TextLineField : NoOpenField;
		if (assetBrowserOpen)
			return isTyping(assetSearch) ? AssetSearchField : NoOpenField;
		if (flowDefinitionsOpen)
			return isTyping(flowDefinitionName) ? RuleNameField : NoOpenField;
		if (environmentPanelOpen || flowCardLibraryOpen() || flowDocumentPickerOpen())
			return NoOpenField;
		return isTyping(worldName) ? WorldNameField : isTyping(objectName) ? ObjectNameField : isTyping(sentence) ? SentenceField : NoOpenField;
	}

	/**
	 * Open one field in the next frame and not at once.
	 *
	 * raygui reads the keyboard itself. In this frame it would see the same Enter that
	 * opens the field, and close it again. It would also type the Space that opens it.
	 */
	function startTypingLater(field:EditorOpenField):Void {
		waitingField = field;
	}

	/** Open the field that waits, if it is still visible. */
	function startWaitingField():Void {
		final panel = openPanel();
		final field = switch waitingField {
			case WorldNameField if (panel == NoPanel): worldName;
			case SentenceField if (panel == NoPanel && wordsShow()): sentence;
			case TextLineField if (panel == TextPanel): textLineEditor;
			case RuleNameField if (panel == FlowDefinitionPanel):
				switch flowDefinitionRenameTarget {
					case NoFlowDefinitionRename: null;
					case _: flowDefinitionName;
				}
			case _: null;
		};
		waitingField = NoOpenField;
		if (field != null)
			field.setEditing(true);
	}

	static function isTyping(field:Null<GuiTextBoxState>):Bool
		return field != null && field.isEditing();

	/**
	 * Handle the keys that end typing. Raygui itself handles Enter in a name.
	 *
	 * Escape puts the last accepted name back. A text line and the asset search
	 * have no such older value, so Enter, Escape, and Tab all just finish them.
	 */
	function applyFieldKey(field:EditorOpenField, key:KeyboardKey):Void {
		final finishes = key == KeyboardKey.Enter || key == KeyboardKey.Escape || key == KeyboardKey.Tab;
		switch field {
			case TextLineField if (finishes):
				final line = textLineEditor;
				if (line != null)
					line.setEditing(false);
				commitTextLine();
			case AssetSearchField if (finishes):
				final search = assetSearch;
				if (search != null)
					search.setEditing(false);
			case RuleNameField if (key == KeyboardKey.Escape):
				cancelFlowDefinitionRename();
			case ObjectNameField if (key == KeyboardKey.Escape):
				restoreObjectName();
			case SentenceField if (key == KeyboardKey.Escape):
				restoreSentence();
			case WorldNameField if (key == KeyboardKey.Escape):
				final name = worldName;
				final draft = presentationDraft;
				if (name != null)
					name.setEditing(false);
				if (draft != null)
					syncWorldName(draft.title);
			case _:
		}
	}

	/** True for one platform save chord without consuming ordinary text input. */
	function saveShortcutPressed():Bool {
		if (!Raylib.IsKeyPressed(KeyboardKey.S))
			return false;
		return shortcutModifierDown();
	}

	/** True when the platform copy/save modifier is held. */
	function shortcutModifierDown():Bool
		return Raylib.IsKeyDown(KeyboardKey.LeftControl)
			|| Raylib.IsKeyDown(KeyboardKey.RightControl)
			|| Raylib.IsKeyDown(KeyboardKey.LeftSuper)
			|| Raylib.IsKeyDown(KeyboardKey.RightSuper);

	/** True for one duplicate chord without consuming an ordinary D key edge. */
	function duplicateShortcutPressed():Bool
		return shortcutModifierDown() && Raylib.IsKeyPressed(KeyboardKey.D);

	/**
	 * Apply one navigation command to the editor's existing focus and actions.
	 *
	 * Up/left and down/right traverse the same cyclic order used by Tab.
	 * Confirm invokes the focused action, and Cancel returns to the title
	 * through the same typed screen transition as the keyboard Escape key.
	 * Keyboard, controller, and pilot commands all enter this one handler.
	 */
	public function applyNavigation(command:NavigationCommand):EditorScreenAction {
		if (leavePromptOpen) {
			switch command {
				case Up | Left | Right | Down if (discardingText):
					// This question has two answers, so every direction reaches the other one.
					focusedControl = focusedControl == EditorFocusTarget.KeepEditing ? EditorFocusTarget.LeaveWithoutSaving : EditorFocusTarget.KeepEditing;
				case Up | Left:
					focusedControl = moveFocus(focusedControl, Backward);
				case Right | Down:
					focusedControl = moveFocus(focusedControl, Forward);
				case Confirm:
					return activateFocusedControl();
				case Cancel:
					keepEditing();
				case None:
			}
			return StayInEditor;
		}
		if (textWorkspaceOpen) {
			applyTextNavigation(command);
			return StayInEditor;
		}
		if (assetBrowserOpen) {
			applyAssetBrowserNavigation(command);
			return StayInEditor;
		}
		if (flowCardLibraryOpen()) {
			final draft = currentDraftScenario();
			final count = draft == null ? 0 : flowCardPanelChoiceCount(flowCardLibraryTarget, draft, flowContentChoices);
			switch command {
				case Up | Left:
					flowCardWindow.pointTo(movePaletteSelection(flowCardWindow.focus, count, -1));
				case Down | Right:
					flowCardWindow.pointTo(movePaletteSelection(flowCardWindow.focus, count, 1));
				case Confirm:
					if (flowCardWindow.focus == flowCardWindow.current)
						applyFlowCardPanelAction(CloseFlowCardPanel);
					else if (draft != null)
						applyFlowCardPanelAction(flowCardPanelActionAt(flowCardLibraryTarget, draft, flowContentChoices, flowCardWindow.focus));
				case Cancel:
					flowCardLibraryTarget = NoFlowCardPanel;
				case None:
			}
			return StayInEditor;
		}
		if (flowDocumentPickerOpen()) {
			final draft = currentDraftScenario();
			final count = draft == null ? 0 : flowDocumentPanelChoiceCount(flowDocumentPickMode, draft);
			switch command {
				case Up | Left:
					flowDocumentWindow.pointTo(movePaletteSelection(flowDocumentWindow.focus, count, -1));
				case Down | Right:
					flowDocumentWindow.pointTo(movePaletteSelection(flowDocumentWindow.focus, count, 1));
				case Confirm:
					if (flowDocumentWindow.focus == flowDocumentWindow.current)
						applyFlowDocumentPanelAction(CloseFlowDocumentPanel);
					else if (draft != null)
						applyFlowDocumentPanelAction(flowDocumentPanelActionAt(flowDocumentPickMode, draft, flowDocumentWindow.focus));
				case Cancel:
					flowDocumentPickMode = NoFlowDocumentPanel;
				case None:
			}
			return StayInEditor;
		}
		if (flowDefinitionsOpen) {
			final draft = currentDraftScenario();
			final count = draft == null ? 0 : flowDefinitionRows(draft, flowContentChoices.states).length;
			switch flowDefinitionRenameTarget {
				case NoFlowDefinitionRename:
					switch command {
						case Up | Left:
							flowDefinitionSelection = movePaletteSelection(flowDefinitionSelection, count, -1);
						case Down | Right:
							flowDefinitionSelection = movePaletteSelection(flowDefinitionSelection, count, 1);
						case Confirm:
							if (draft != null) applyFlowDefinitionPanelAction(flowDefinitionActionAt(draft, flowContentChoices.states,
								flowDefinitionSelection));
						case Cancel:
							flowDefinitionsOpen = false;
							focusedControl = EditorFocusTarget.Advanced;
						case None:
					}
				case target:
					switch command {
						case Confirm:
							final name = flowDefinitionName;
							if (name != null) commitFlowDefinitionRename(target, name.text());
						case Cancel: cancelFlowDefinitionRename();
						case Up | Down | Left | Right | None:
					}
			}
			return StayInEditor;
		}
		if (command == NavigationCommand.Cancel && objectGrabActive(objectGrab)) {
			objectGrab = NoObjectGrab;
			return StayInEditor;
		}
		if (environmentPanelOpen) {
			switch command {
				case Up:
					environmentControl = moveEnvironmentControl(environmentControl, EditorEnvironmentDirection.Decrease);
				case Down:
					environmentControl = moveEnvironmentControl(environmentControl, EditorEnvironmentDirection.Increase);
				case Left:
					applyEnvironmentControl(environmentControl, EditorEnvironmentDirection.Decrease);
				case Right:
					applyEnvironmentControl(environmentControl, EditorEnvironmentDirection.Increase);
				case Confirm:
					if (environmentControl == EditorEnvironmentControl.Done)
						closeEnvironmentPanel();
					else
						applyEnvironmentControl(environmentControl, EditorEnvironmentDirection.Increase);
				case Cancel:
					closeEnvironmentPanel();
				case None:
			}
			return StayInEditor;
		}
		switch command {
			case Up | Left:
				focusedControl = moveFocus(visibleFocus(), Backward, blocksShown());
			case Right | Down:
				focusedControl = moveFocus(visibleFocus(), Forward, blocksShown());
			case Confirm if (confirmUsesTool()):
				// The tool is already chosen, so the key now uses it in the middle of the view.
				useAtCenter = true;
			case Confirm:
				// Enter does what the ring shows, also when More hides the last choice.
				focusedControl = visibleFocus();
				return activateFocusedControl();
			case Cancel:
				return cancelEditorAction();
			case None:
		}
		return StayInEditor;
	}

	/** Move one modal cursor cyclically without exposing an invalid row. */
	static function movePaletteSelection(current:Int, count:Int, delta:Int):Int {
		if (count <= 0)
			return 0;
		final normalized = current < 0 || current >= count ? 0 : current;
		final moved = (normalized + delta) % count;
		return moved < 0 ? moved + count : moved;
	}

	/** Route keyboard, controller, and pilot movement inside the Text workspace. */
	function applyTextNavigation(command:NavigationCommand):Void {
		final document = textDocument;
		if (document == null)
			return;
		switch command {
			case Up:
				selectTextLine(textSelectedLine > 0 ? textSelectedLine - 1 : document.lineCount() - 1);
			case Down:
				selectTextLine(textSelectedLine + 1 < document.lineCount() ? textSelectedLine + 1 : 0);
			case Right:
				completeTextLine();
			case Left:
				jumpToTextWorldReference();
			case Confirm:
				startTypingLater(TextLineField);
			case Cancel:
				closeTextWorkspace();
			case None:
		}
	}

	/**
	 * Route one semantic activation to the action named by current focus.
	 *
	 * Keyboard, and the deterministic graphical pilot, enter through this one
	 * exhaustive switch. A tap first moves the focus and then also comes here. Adding a focus target therefore cannot
	 * silently leave keyboard activation without an owner.
	 */
	function activateFocusedControl():EditorScreenAction {
		// The layer and the camera often need several presses, so they keep the panel open.
		if (morePanelOpen)
			morePanelOpen = focusedControl == EditorFocusTarget.CameraMode
				|| focusedControl == EditorFocusTarget.PreviousLayer
				|| focusedControl == EditorFocusTarget.NextLayer;
		switch focusedControl {
			case Back:
				return requestLeave();
			case Save:
				requestSave();
			case WorldName:
				startTypingLater(WorldNameField);
			case Undo:
				undo();
			case Redo:
				redo();
			case Build:
				setWorkspaceView(BuildView);
			case Plan:
				setWorkspaceView(PlanView);
			case Text:
				openTextWorkspace();
			case Advanced:
				openFlowDefinitions();
			case CameraMode:
				cycleEditorCamera();
			case PreviousLayer:
				selectEditLayer(editLayerY - 1);
			case NextLayer:
				selectEditLayer(editLayerY + 1);
			case Environment:
				openEnvironmentPanel();
			case Play:
				return requestTestPlay();
			case SelectTool:
				setActiveTool(EditorTool.SelectTool);
			case GroundTool:
				setActiveTool(EditorTool.PaintTool);
			case EraseTool:
				setActiveTool(EditorTool.EraseTool);
			case CheckpointTool:
				setActiveTool(EditorTool.CheckpointTool);
			case CatalogObjectTool:
				openAssetBrowser();
			case TriggerZoneTool:
				setActiveTool(EditorTool.TriggerZoneTool);
			case MoreDetails:
				toggleCard();
			case WorldList:
				toggleWorldList();
			case BlockStrip:
				chooseBlock(chosenBlock() + 1);
			case More:
				objectGrab = NoObjectGrab;
				morePanelOpen = true;
				focusedControl = moreFocusOrder()[0];
			case CloseMore:
				focusedControl = EditorFocusTarget.More;
			case KeepEditing:
				keepEditing();
			case SaveAndLeave:
				return saveAndLeave();
			case LeaveWithoutSaving:
				if (!discardingText)
					return LeaveEditor;
				keepEditing();
				resetTextWorkspace();
		}
		return StayInEditor;
	}

	/**
	 * Save this world in the player's folder.
	 *
	 * A save first takes the changes from an open Text workspace and from name
	 * fields that are still open. Text with a mistake does not stop the save,
	 * because the rest of the world is safe on disk then. The Text workspace says
	 * that this text is not saved, and the result is false. A refused name stops
	 * the save, and the message names the field. Rejection keeps the draft, its
	 * history, and the file from the last good save.
	 */
	function requestSave():Bool {
		// A question has no complete rule to serialize yet. Keep its answers
		// visible and never report that an unfinished choice was saved.
		if (openChoice() != null) {
			notice = RuleHint(EditorScreenMessage.SayFinishRule);
			return false;
		}
		final document = textDocument;
		final lineKept = commitOpenTextLine();
		final textIncluded = document == null || (lineKept && !document.isDirty()) || (applyTextWorkspace() && lineKept);
		if (!commitOpenNames())
			return false;
		final shownNumber = world.worldNumber();
		return switch world.save() {
			case CreatorWorldSaved(number, manifestCurrent):
				if (!manifestCurrent)
					Sys.println("caxecraft: the world is saved, but its package list was not written");
				keepEditing();
				if (number != shownNumber)
					movedNumber = number;
				notice = number == shownNumber ? Saved : SavedAsNumber(number);
				if (!textIncluded)
					textNotice = TextNotSaved;
				textIncluded;
			case CreatorWorldUnreadable:
				Sys.println("caxecraft: world save refused: the draft does not open again");
				notice = InvalidReason(UiMessage.EditorSaveUnreadable);
				false;
			case CreatorWorldsFull:
				notice = NoRoomToSave;
				false;
			case CreatorWorldNotWritten(detail):
				Sys.println('caxecraft: world save failed: $detail');
				notice = SaveFailed;
				false;
		};
	}

	/**
		Finish typing in every open name field, so visible text is never left behind.

		False means that a name was refused. Its text stays in the field, and
		`notice` names that field.
	**/
	function commitOpenNames():Bool {
		final name = worldName;
		if (name != null && name.isEditing()) {
			name.setEditing(false);
			if (!commitWorldName(name.text())) {
				notice = SaveFailed;
				return false;
			}
		}
		return commitPlateText() && commitOpenRuleName();
	}

	/** True while the object field holds text that the world has not accepted. */
	function objectNameIsOpen():Bool
		return isTyping(objectName) || objectNameRefused;

	/** Apply the object name that is being typed; false keeps it in its field. */
	function commitOpenObjectName():Bool {
		final name = objectName;
		if (name == null || !objectNameIsOpen())
			return true;
		name.setEditing(false);
		return commitObjectName(name.text());
	}

	/**
	 * Finish the name and the sentence that are being typed on the card.
	 *
	 * Every way that leaves the card, its thing, or its sentence comes through here first.
	 * False means that one of them was refused. It stays in its field, and the caller stops.
	 */
	function commitPlateText():Bool
		return commitOpenObjectName() && commitOpenSentence();

	/**
	 * Return what the chosen thing says in the language of the screen.
	 *
	 * `null` means that it cannot speak. Then its card has no Say side.
	 */
	function speakerWords():Null<Array<String>> {
		final index = selectedObjectIndex();
		if (index < 0 || objectGizmos[index].kind != NpcGizmo)
			return null;
		final read = wordsAt(CharacterWords(objectGizmos[index].id));
		return read == null ? null : read.words;
	}

	/** Name the place whose sentences are open: a card of a rule, or else the chosen character. */
	function wordsOwner():Null<EditorWordsOwner> {
		final open = ruleWords;
		if (open != null)
			return RuleWords(open.rule, open.action);
		final index = selectedObjectIndex();
		return index < 0 || objectGizmos[index].kind != NpcGizmo ? null : CharacterWords(objectGizmos[index].id);
	}

	/** Return the sentences of `wordsOwner`, or `null` when it has none. */
	function shownWords():Null<Array<String>> {
		final owner = wordsOwner();
		final read = owner == null ? null : wordsAt(owner);
		return read == null ? null : read.words;
	}

	/** True when the open words belong to several places, or did so before the last change. */
	function wordsNeedNote():Bool {
		final owner = wordsOwner();
		final read = owner == null ? null : wordsAt(owner);
		return wordsCopied || (read != null && read.shared);
	}

	/** Read the words of one place once for each state of the level and each language. */
	function wordsAt(owner:EditorWordsOwner):Null<EditorSpeaker> {
		final current = session;
		if (current == null)
			return null;
		final known = speaker;
		if (known != null
			&& known.revision == current.revision()
			&& known.locale == shownLocale
			&& sameWordsOwner(known.owner, owner))
			return known;
		final draft = currentDraftScenario();
		if (draft == null)
			return null;
		final read:EditorSpeaker = {
			owner: owner,
			locale: shownLocale,
			revision: current.revision(),
			words: wordsOf(owner, scenarioLocale(shownLocale), draft),
			shared: wordsAreShared(owner, draft)
		};
		speaker = read;
		return read;
	}

	/** True while the field for a sentence shows, on the Say side or for a card of a rule. */
	function wordsShow():Bool
		return switch platePage() {
			case CardPage: ruleWords != null || shownCardTab() == SayTab;
			case OtherRulesPage: ruleWords != null;
			case NoPage | ListPage | PlacePage: false;
		};

	/** Name the side of the card that shows. A thing that cannot speak shows Change instead of Say. */
	function shownCardTab():EditorCardTab
		return cardTab == SayTab && speakerWords() == null ? ChangeTab : cardTab;

	/** True while the field holds words that the world has not accepted. */
	function sentenceIsOpen():Bool
		return isTyping(sentence) || sentenceRefused;

	/** Fill the field with the shown sentence. Words that are still being typed stay. */
	function syncSentence():Void {
		final field = sentence;
		final words = shownWords();
		final owner = wordsOwner();
		if (field == null || words == null || owner == null || sentenceIsOpen())
			return;
		if (sentenceShown >= words.length)
			sentenceShown = words.length - 1;
		if (sentenceShown < 0)
			sentenceShown = 0;
		final text = words[sentenceShown];
		final known = sentenceTarget;
		if (known != null && sameWordsOwner(known.owner, owner) && known.locale == shownLocale && known.index == sentenceShown && known.text == text)
			return;
		final editable = field.replace(text);
		if (!editable)
			field.clear();
		sentenceTarget = {
			owner: owner,
			locale: shownLocale,
			index: sentenceShown,
			text: text,
			editable: editable
		};
	}

	/** Apply the sentence that is being typed; false keeps it in its field. */
	function commitOpenSentence():Bool {
		final field = sentence;
		return field == null || !sentenceIsOpen() || commitOpenSentenceText(field.text());
	}

	/**
	 * Write one typed sentence into the world as one step.
	 *
	 * An empty field is not a sentence, because a talk always says something. The
	 * old words come back then, and Remove takes a sentence away.
	 */
	function commitOpenSentenceText(typed:String):Bool {
		final field = sentence;
		final target = sentenceTarget;
		if (field != null)
			field.setEditing(false);
		if (target == null || !target.editable || StringTools.trim(typed).length == 0) {
			restoreSentence();
			return true;
		}
		final accepted = applyWords(target.owner, target.locale, ChangeSentence(target.index, typed));
		sentenceRefused = !accepted;
		if (accepted)
			syncSentence();
		else {
			// The place of the field must show.
			showWordsOf(target.owner);
			sentenceShown = target.index;
			objectGrab = NoObjectGrab;
			notice = WordsRefused;
		}
		return accepted;
	}

	/** Open the place that has the field for these words. */
	function showWordsOf(owner:EditorWordsOwner):Void {
		var other = false;
		switch owner {
			case CharacterWords(_):
				ruleWords = null;
				ruleChoice = null;
				cardTab = SayTab;
			case RuleWords(rule, action):
				ruleWords = {rule: rule, action: action};
				cardTab = RulesTab;
				for (sentence in currentRuleSentences())
					if (sentence.other && sentence.rule.ruleId.text() == rule.text())
						other = true;
		}
		detailsOpen = !other;
		worldListOpen = other;
		otherRulesOpen = other;
	}

	/** Change the words of one place in one step. True also when nothing had to change. */
	function applyWords(owner:EditorWordsOwner, locale:LocaleCursor, edit:CharacterWordsEdit):Bool {
		final current = session;
		final draft = currentDraftScenario();
		final commands = draft == null ? null : editWords(owner, scenarioLocale(locale), edit, draft);
		final copies = draft != null && wordsAreShared(owner, draft);
		if (current == null || commands == null)
			return false;
		if (commands.length == 0)
			return true;
		return switch current.mutate({baseRevision: current.revision(), mutation: ApplyBatch(commands)}) {
			case MutationApplied(_, _, _, _, _, _):
				if (!objectNameRefused)
					notice = copies ? RuleHint(EditorScreenMessage.SayWordsCopied) : Ready;
				if (copies)
					wordsCopied = true;
				refreshProjection(false, KeepTerrain);
				true;
			case MutationUnchanged(_, _): true;
			case MutationRejected(_, _): false;
		};
	}

	/** Drop the typed words and show the accepted ones again. */
	function restoreSentence():Void {
		forgetSentence();
		if (!objectNameRefused)
			notice = Ready;
		syncSentence();
	}

	/** Drop the typed words and their refusal. The next drawn sentence fills the field. */
	function forgetSentence():Void {
		final field = sentence;
		if (field != null)
			field.setEditing(false);
		sentenceTarget = null;
		sentenceRefused = false;
	}

	/**
	 * Show the sentence before or after this one. With `around`, the first follows the last.
	 *
	 * Where nothing follows, a turn of the wheel does not end the typing.
	 */
	function turnSentence(step:Int, around:Bool):Void {
		final words = shownWords();
		if (words == null)
			return;
		final next = sentenceShown + step;
		if ((!around && (next < 0 || next >= words.length)) || !commitOpenSentence())
			return;
		sentenceShown = (next + words.length) % words.length;
		syncSentence();
	}

	/** Put one more sentence after the shown one, and let the creator type it at once. */
	function addSentence():Void {
		if (!commitOpenSentence())
			return;
		final owner = wordsOwner();
		final field = sentence;
		if (owner == null || field == null)
			return;
		// A talk always says something, so the new sentence starts with a greeting.
		if (!applyWords(owner, shownLocale, AddSentence(sentenceShown, uiCatalog.text(shownLocale, UiMessage.EditorFirstSentence)))) {
			notice = Invalid;
			return;
		}
		sentenceShown++;
		syncSentence();
		field.clear();
		startTypingLater(SentenceField);
	}

	/** Take the shown sentence away. Typed words become a step first, so Undo can bring them back. */
	function removeSentence():Void {
		if (!commitOpenSentence())
			return;
		final owner = wordsOwner();
		if (owner == null)
			return;
		if (!applyWords(owner, shownLocale, RemoveSentence(sentenceShown)))
			notice = Invalid;
		syncSentence();
	}

	/**
	 * Show the sentence that Undo or Redo changed, so that the change does not stay hidden.
	 *
	 * Another step can move the action of open rule words, or take it away. Then the rule
	 * shows again, so the field can never belong to another card.
	 */
	function showChangedSentence(before:Null<Array<String>>, rule:Null<FlowRule>):Void {
		final now = openWordsRule();
		final open = ruleWords;
		final sameCard = open == null || (rule != null && now != null && onlyWordsDiffer(rule, now, open.action));
		final after = sameCard ? shownWords() : null;
		final changed = before == null || after == null ? -1 : changedSentence(before, after);
		wordsCopied = false;
		if (changed < 0 && ruleWords != null) {
			ruleWords = null;
			ruleChoice = null;
			forgetSentence();
		}
		if (changed >= 0)
			sentenceShown = changed;
		syncSentence();
	}

	/** Return the rule whose sentences are open in the place of the rules. */
	function openWordsRule():Null<FlowRule> {
		final open = ruleWords;
		return open == null ? null : currentFlowRule(open.rule);
	}

	/** Drop the open text and its refusal. The next drawn object fills the field. */
	function forgetObjectName():Void {
		final name = objectName;
		if (name != null)
			name.setEditing(false);
		objectNameTarget = null;
		objectNameRefused = false;
	}

	/** Name the page that the plate at the right side shows now. */
	function platePage():EditorPlatePage
		return editorPlatePage({
			buildActive: workspaceView == BuildView,
			handActive: activeTool == SelectTool,
			thingChosen: selectedObjectIndex() >= 0,
			placeChosen: selection != null,
			cardOpen: detailsOpen,
			listOpen: worldListOpen,
			otherRules: otherRulesShow(),
			textRefused: objectNameRefused || sentenceRefused});

	/** Open the list, or close it again. A refused name keeps its card open. */
	function toggleWorldList():Void {
		if (!commitPlateText())
			return;
		if (platePage() == ListPage || platePage() == OtherRulesPage)
			closePlate();
		else {
			setActiveTool(EditorTool.SelectTool);
			detailsOpen = false;
			cardFromList = false;
			worldListOpen = true;
			otherRulesOpen = false;
			ruleWords = null;
			ruleChoice = null;
			if (selectedObjectIndex() >= 0)
				listShown = selectedObjectIndex();
		}
	}

	/** Open the card of what is chosen, or close it. Without a choice, the list helps to choose. */
	function toggleCard():Void {
		if (!commitPlateText())
			return;
		final page = platePage();
		if (page == CardPage || page == PlacePage)
			closePlatePage();
		else if (selectedObjectIndex() < 0 && selection == null) {
			if (page != ListPage && page != OtherRulesPage)
				toggleWorldList();
		} else
			openCard(false);
	}

	/** Show the card of the chosen thing. `fromList` lets X go back to the list. */
	function openCard(fromList:Bool):Void {
		leaveTestLog();
		setActiveTool(EditorTool.SelectTool);
		detailsOpen = true;
		worldListOpen = false;
		ruleWords = null;
		ruleChoice = null;
		cardFromList = fromList;
	}

	/** Go from the list to the rules that no thing shows. */
	function openOtherRules():Void {
		leaveTestLog();
		detailsOpen = false;
		worldListOpen = true;
		otherRulesOpen = true;
		cardFromList = false;
		ruleWords = null;
		ruleChoice = null;
	}

	/** Show the rules of one thing, or the other rules without a thing, after one of them changed. */
	function showRulesOf(thing:Null<ScenarioId>):Void {
		if (thing == null)
			openOtherRules();
		else {
			selectObject(thing);
			showRules();
		}
	}

	/**
	 * Show a changed rule where it stands now.
	 *
	 * A new choice can take a rule away from the thing or the page that showed it. The
	 * screen then goes with the rule, so that it never disappears under the finger.
	 */
	function followRule(thing:Null<ScenarioId>, rule:ScenarioId):Void {
		for (sentence in currentRuleSentences()) {
			if (sentence.rule.ruleId.text() != rule.text())
				continue;
			if (thing == null ? sentence.other : showsRuleOn(sentence, thing)) {
				showRulesOf(thing);
				return;
			}
			ruleToShow = rule;
			if (sentence.other) {
				openOtherRules();
				return;
			}
			for (gizmo in objectGizmos)
				if (showsRuleOn(sentence, gizmo.id)) {
					selectObject(gizmo.id);
					showRules();
					cardFromList = thing == null || cardFromList;
					return;
				}
		}
		showRulesOf(thing);
	}

	/** Return from the world log to the same rule page without editing it. */
	function leaveTestLog():Void {
		final before = rowBeforeLog;
		if (before != null) {
			ruleRowShown = before;
			rowBeforeLog = null;
		}
	}

	/** Show the rules of the chosen thing after one of them changed. */
	function showRules():Void {
		leaveTestLog();
		detailsOpen = true;
		worldListOpen = false;
		ruleWords = null;
		ruleChoice = null;
		cardTab = RulesTab;
	}

	/** Close the list and the card, and do not go back to either of them. */
	function closePlate():Void {
		leaveTestLog();
		detailsOpen = false;
		worldListOpen = false;
		otherRulesOpen = false;
		ruleWords = null;
		ruleChoice = null;
		cardFromList = false;
	}

	/**
	 * Do what X and Escape do on the open page.
	 *
	 * A card from the list goes back to the list. The plan always shows the card of a
	 * chosen thing, so closing a page there also ends the choice. A name that is still being
	 * typed is applied first, and a refused one keeps its card open.
	 *
	 * While a rule waits for a thing, X and Escape only end this waiting and show the
	 * rules again. From the sentences of a card they go back to its rule, and from the
	 * other rules to the list.
	 */
	function closePlatePage():Void {
		if (rowBeforeLog != null) {
			leaveTestLog();
			return;
		}
		if (!commitPlateText())
			return;
		switch flowWorldPickMode {
			case NoFlowWorldPick:
			case ConnectZoneWorldPick(zone, _) | ReplaceFlowReferenceWorldPick(zone, _, _, _, _):
				flowWorldPickMode = NoFlowWorldPick;
				showRulesOf(zone);
				return;
		}
		if (wordsShow() && ruleWords != null) {
			closeRuleWords();
			return;
		}
		if (openChoice() != null) {
			dropRuleChoice();
			return;
		}
		if (platePage() == OtherRulesPage) {
			otherRulesOpen = false;
			listShown = objectGizmos.length;
			return;
		}
		final page = platePage();
		final goesBack = cardFromList && (page == CardPage || page == PlacePage);
		closePlate();
		if (goesBack)
			worldListOpen = true;
		else if (workspaceView == PlanView)
			changeSelection(NoEditorSelection);
	}

	/**
	 * Answer a finished tap on a button or a name of the plate.
	 *
	 * The tap is used up then, so the ready-made buttons of raygui, which can lie at the
	 * same place of the next page, do not see it.
	 */
	function usePlateTap(layout:EditorLayout):Void {
		if (pointer.gesture != EditorGesture.Tap)
			return;
		final used = switch platePage() {
			case NoPage: false;
			case ListPage: useListTap(layout);
			case CardPage: useCardTap(layout);
			case OtherRulesPage: useOtherRulesTap(layout);
			case PlacePage:
				final closes = tappedIn(pointer, editorCardPlaces(layout).close);
				if (closes)
					closePlatePage();
				closes;
		};
		if (used)
			pointer = cancelEditorPointer(pointer);
	}

	/** Answer one tap on the list. True means that the tap hit something. */
	function useListTap(layout:EditorLayout):Bool {
		final list = editorListPlaces(layout, listRowCount(), listShown);
		final previous = list.previous;
		final next = list.next;
		if (tappedIn(pointer, list.close)) {
			closePlatePage();
			return true;
		}
		if (previous != null && tappedIn(pointer, previous)) {
			turnList(layout, -1, true);
			return true;
		}
		if (next != null && tappedIn(pointer, next)) {
			turnList(layout, 1, true);
			return true;
		}
		for (row in 0...list.names.length)
			if (tappedIn(pointer, list.names[row])) {
				focusedControl = EditorFocusTarget.WorldList;
				if (list.first + row < objectGizmos.length)
					chooseThing(list.first + row);
				else {
					openOtherRules();
					ruleRowShown = 0;
					ruleMark = null;
				}
				return true;
			}
		return false;
	}

	/** Answer one tap on the card, except on the buttons of raygui. */
	function useCardTap(layout:EditorLayout):Bool {
		final card = editorCardPlaces(layout);
		if (tappedIn(pointer, card.close)) {
			closePlatePage();
			return true;
		}
		if (ruleWords != null || openChoice() != null)
			return useRulesTap(layout);
		for (entry in editorCardTabs(layout, speakerWords() != null))
			if (tappedIn(pointer, entry.place)) {
				if (commitOpenSentence()) {
					leaveTestLog();
					cardTab = entry.tab;
				}
				return true;
			}
		if (shownCardTab() == SayTab)
			return useSayTap(layout);
		return cardTab == RulesTab && useRulesTap(layout);
	}

	/** Answer one tap on the page of the other rules. */
	function useOtherRulesTap(layout:EditorLayout):Bool {
		if (tappedIn(pointer, editorCardPlaces(layout).close)) {
			closePlatePage();
			return true;
		}
		return useRulesTap(layout);
	}

	/** Answer one tap on the rules, or on the sentences of one of their cards. */
	function useRulesTap(layout:EditorLayout):Bool {
		if (ruleWords != null) {
			if (!tappedIn(pointer, editorBackToRule(layout)))
				return useSayTap(layout);
			closeRuleWords();
			return true;
		}
		if (openChoice() != null && tappedIn(pointer, editorBackToRule(layout))) {
			dropRuleChoice();
			return true;
		}
		final card = editorCardPlaces(layout);
		for (step in [-1, 1])
			if (tappedIn(pointer, step < 0 ? card.previous : card.next) && turnRules(layout, step, true))
				return true;
		return useRuleTap(layout);
	}

	/** Answer one tap on the buttons of the Say side. raygui reads the field itself. */
	function useSayTap(layout:EditorLayout):Bool {
		final places = editorSayPlaces(layout, wordsNeedNote());
		final words = shownWords();
		if (words == null)
			return false;
		final several = words.length > 1;
		if (several && tappedIn(pointer, places.previous))
			turnSentence(-1, true);
		else if (several && tappedIn(pointer, places.next))
			turnSentence(1, true);
		else if (words.length < ScenarioLimits.MAX_DIALOGUE_LINES && tappedIn(pointer, places.add))
			addSentence();
		else if (several && tappedIn(pointer, places.remove))
			removeSentence();
		else
			return false;
		return true;
	}

	/** Turn the parts of the open page with the mouse wheel, and stop at the first and the last. */
	function turnPlatePart(layout:EditorLayout):Void {
		final over = Raylib.IsWindowFocused() && pointsAt(pointer, layout.details);
		plateWheel = nextEditorPlateWheel(plateWheel, over ? Raylib.GetMouseWheelMove().toFloat() : 0.0, Raylib.GetFrameTime().toFloat());
		if (plateWheel.step == 0)
			return;
		switch platePage() {
			case ListPage:
				turnList(layout, plateWheel.step, false);
			case CardPage | OtherRulesPage if (wordsShow()):
				turnSentence(plateWheel.step, false);
			case OtherRulesPage:
				turnRules(layout, plateWheel.step, false);
			case CardPage if (cardTab == RulesTab):
				turnRules(layout, plateWheel.step, false);
			case _:
		}
	}

	/** Show the part of the list before or after this one. With `around`, the first follows the last. */
	function turnList(layout:EditorLayout, step:Int, around:Bool):Void {
		final rows = listRowCount();
		final list = editorListPlaces(layout, rows, listShown);
		if (!around && (step < 0 ? list.index == 0 : list.index == list.count - 1))
			return;
		listShown = if (step < 0) list.first == 0 ? rows - 1 : list.first - 1; else list.index == list.count - 1 ? 0 : list.first + list.names.length;
	}

	/** Show the next part of the rules. False means that all of them already show. */
	function turnRules(layout:EditorLayout, step:Int, around:Bool):Bool {
		final rows = shownRuleRows();
		if (rows.length == 0)
			return false;
		final parts = editorRowParts(rows, layout);
		if (parts.length < 2)
			return false;
		final next = editorPartOfRow(parts, ruleRowShown) + step;
		// The buttons at the bottom must never work on a card that no longer shows.
		if (around || (next >= 0 && next < parts.length)) {
			ruleMark = null;
			ruleRowShown = parts[(next + parts.length) % parts.length].first;
		}
		return true;
	}

	/**
	 * Apply a typed name or sentence when its field is no longer drawn.
	 *
	 * Another tool or a closed card can hide the field while text is open. A
	 * hidden field must not take the keys. A refused text opens the field again.
	 */
	function finishHiddenText():Void {
		if (platePage() != CardPage && isTyping(objectName))
			commitOpenObjectName();
		if (!wordsShow() && isTyping(sentence))
			commitOpenSentence();
	}

	/** Discard typed text and show the object's accepted name again. */
	function restoreObjectName():Void {
		final id = objectNameTarget;
		forgetObjectName();
		if (id != null)
			syncObjectName(id);
		notice = Ready;
	}

	/** Apply the rule name that is being typed; false keeps its field open. */
	function commitOpenRuleName():Bool {
		final ruleName = flowDefinitionName;
		return switch flowDefinitionRenameTarget {
			case NoFlowDefinitionRename: true;
			case target: ruleName == null || commitFlowDefinitionRename(target, ruleName.text());
		};
	}

	/**
	 * Close the question and stay with the same draft and the same typed text.
	 *
	 * The focus goes back to its old place. Only Worlds does not get it back, because
	 * the next Enter would ask the same question again. The chosen tool gets it then.
	 */
	function keepEditing():Void {
		if (leavePromptOpen)
			focusedControl = focusBeforeQuestion == EditorFocusTarget.Back ? controlOfTool(activeTool) : focusBeforeQuestion;
		discardingText = false;
		leavePromptOpen = false;
		leavingClosesGame = false;
	}

	/** Leave only after everything visible, including open text, was saved. */
	function saveAndLeave():EditorScreenAction {
		final closesGame = leavingClosesGame;
		if (!requestSave()) {
			final reason = notice;
			keepEditing();
			notice = reason;
			showSaveProblem();
			return StayInEditor;
		}
		leavingClosesGame = closesGame;
		return LeaveEditor;
	}

	/** Close panels that hide the reason, but keep one that holds unfinished typing. */
	function showSaveProblem():Void {
		final document = textDocument;
		textWorkspaceOpen = textWorkspaceOpen && document != null && (document.isDirty() || textNotice == TextNotSaved);
		assetBrowserOpen = false;
		environmentPanelOpen = false;
		flowCardLibraryTarget = NoFlowCardPanel;
		flowDocumentPickMode = NoFlowDocumentPanel;
		flowDefinitionsOpen = switch flowDefinitionRenameTarget {
			case NoFlowDefinitionRename: false;
			case _: flowDefinitionsOpen;
		};
	}

	/** Close the nearest presentation layer before offering to leave the draft. */
	function cancelEditorAction():EditorScreenAction {
		if (textWorkspaceOpen) {
			closeTextWorkspace();
			return StayInEditor;
		}
		if (assetBrowserOpen) {
			closeAssetBrowser();
			return StayInEditor;
		}
		if (environmentPanelOpen) {
			closeEnvironmentPanel();
			return StayInEditor;
		}
		if (morePanelOpen) {
			morePanelOpen = false;
			focusedControl = EditorFocusTarget.More;
			return StayInEditor;
		}
		if (activeTool != EditorTool.SelectTool) {
			setActiveTool(EditorTool.SelectTool);
			focusedControl = EditorFocusTarget.SelectTool;
			return StayInEditor;
		}
		if (objectNameIsOpen()) {
			restoreObjectName();
			return StayInEditor;
		}
		if (sentenceIsOpen()) {
			restoreSentence();
			return StayInEditor;
		}
		if (platePage() != NoPage || flowWorldPickActive()) {
			closePlatePage();
			return StayInEditor;
		}
		return requestLeave();
	}

	/** Change views without touching document bytes, history, or selection. */
	function setWorkspaceView(view:EditorWorkspaceView):Void {
		workspaceView = view;
		objectGrab = NoObjectGrab;
		invalidatePreview();
	}

	/** Cycle the visible mode and frame the selected object or complete world. */
	function cycleEditorCamera():Void {
		final world = projection;
		final current = camera;
		if (world == null || current == null)
			return;
		final focus = cameraFocus(world);
		camera = focusCamera(world, cycleCameraMode(cameraMode(current)), focus.target, focus.orbitDistance);
		if (workspaceView != BuildView)
			setWorkspaceView(BuildView);
		invalidatePreview();
	}

	/** Focus the active mode on the selected object or the complete world. */
	function focusActiveCamera(world:EditorWorldProjection, current:EditorCameraState):EditorCameraState {
		final focus = cameraFocus(world);
		return focusCamera(world, cameraMode(current), focus.target, focus.orbitDistance);
	}

	/** Resolve one copy-owned Orbit target without campaign-specific identities. */
	function cameraFocus(world:EditorWorldProjection):EditorCameraFocus {
		final selected = selectedObjectIndex();
		if (selected >= 0) {
			final gizmo = objectGizmos[selected];
			var extent = gizmo.width;
			if (gizmo.height > extent)
				extent = gizmo.height;
			if (gizmo.depth > extent)
				extent = gizmo.depth;
			return {
				target: {x: gizmo.x, y: gizmo.y, z: gizmo.z},
				orbitDistance: extent * 2.5 + 1.0
			};
		}
		return {
			target: {x: world.width * 0.5, y: world.height * 0.5, z: world.depth * 0.5},
			orbitDistance: 0.0
		};
	}

	/** Build one short localized label for the camera selector. */
	public static function cameraControlText(uiCatalog:RuntimeUiCatalog, locale:LocaleCursor, mode:EditorCameraMode):String {
		final value = switch mode {
			case WalkCamera: uiCatalog.text(locale, UiMessage.EditorCameraWalk);
			case FlyCamera: uiCatalog.text(locale, UiMessage.EditorCameraFly);
			case OrbitCamera: uiCatalog.text(locale, UiMessage.EditorCameraOrbit);
		};
		return '${uiCatalog.text(locale, UiMessage.EditorCamera)}: $value';
	}

	/**
	 * Select one finite presentation layer without changing the draft.
	 *
	 * The complete world projection already owns every decoded cell. A layer
	 * change copies only one compact horizontal slice and leaves revision,
	 * history, dirty state, Save, and Test Play untouched.
	 */
	function selectEditLayer(requested:Int):Bool {
		final world = projection;
		if (world == null)
			return false;
		final selected = clampLayer(requested, world.height);
		if (selected == editLayerY)
			return false;
		final plan = projectFromWorld(world, selected);
		if (plan == null)
			return false;
		editLayerY = selected;
		planProjection = plan;
		invalidatePreview();
		return true;
	}

	/** Open asset discovery and release the mouse from direct world control. */
	function openAssetBrowser():Void {
		if (textWorkspaceOpen && !closeTextWorkspace())
			return;
		if (!commitPlateText())
			return;
		closePlate();
		flowWorldPickMode = NoFlowWorldPick;
		objectGrab = NoObjectGrab;
		assetBrowserOpen = true;
		focusedControl = EditorFocusTarget.CatalogObjectTool;
		final search = assetSearch;
		if (search != null)
			search.setEditing(false);
		normalizeAssetSelection();
	}

	/** Close asset discovery while preserving its category and query for return. */
	function closeAssetBrowser():Void {
		assetBrowserOpen = false;
		final search = assetSearch;
		if (search != null)
			search.setEditing(false);
		focusedControl = EditorFocusTarget.CatalogObjectTool;
	}

	/** Route keyboard, controller, and pilot commands through one modal policy. */
	function applyAssetBrowserNavigation(command:NavigationCommand):Void {
		switch command {
			case Up:
				assetSelection = moveEditorAssetSelection(assetSelection, visibleAssetEntries().length, -1);
			case Down:
				assetSelection = moveEditorAssetSelection(assetSelection, visibleAssetEntries().length, 1);
			case Left:
				moveAssetCategory(-1);
			case Right:
				moveAssetCategory(1);
			case Confirm:
				final visible = visibleAssetEntries();
				if (assetSelection >= 0 && assetSelection < visible.length)
					chooseAsset(visible[assetSelection]);
			case Cancel:
				closeAssetBrowser();
			case None:
		}
	}

	/** Change category once, wrapping through the visible deterministic order. */
	function moveAssetCategory(direction:Int):Void {
		final categories = assetCategories;
		if (categories.length == 0)
			return;
		var index = categoryIndex(assetCategory);
		index += direction < 0 ? -1 : 1;
		if (index < 0)
			index = categories.length - 1;
		else if (index >= categories.length)
			index = 0;
		setAssetCategory(categories[index]);
	}

	/** Select one category and place its first filtered row under focus. */
	function setAssetCategory(category:EditorAssetCategory):Void {
		assetCategory = category;
		refreshVisibleAssets(true);
	}

	/** Rebuild the small filtered row cache only after its inputs change. */
	function refreshVisibleAssets(resetSelection:Bool):Void {
		visibleAssets = filterEditorAssets(assetEntries, assetCategory, assetQuery);
		if (resetSelection)
			assetSelection = visibleAssets.length == 0 ? -1 : 0;
		else
			normalizeAssetSelection();
	}

	/** Keep modal selection valid after reopening or changing its query. */
	function normalizeAssetSelection():Void {
		final count = visibleAssetEntries().length;
		if (count == 0)
			assetSelection = -1;
		else if (assetSelection < 0 || assetSelection >= count)
			assetSelection = 0;
	}

	/** Return the cached read-only row list used by this private screen. */
	function visibleAssetEntries():Array<EditorAssetEntry>
		return visibleAssets;

	/** Select one browser row, then return directly to world control in Build. */
	function chooseAsset(entry:EditorAssetEntry):Void {
		switch entry.use {
			case PaintTerrainAsset(blockType):
				if (selectTerrainAsset(blockType)) {
					setActiveTool(EditorTool.PaintTool);
					finishAssetChoice();
				}
			case PlaceObjectAsset(_):
				selectedObjectAsset = entry;
				setActiveTool(EditorTool.CatalogObjectTool);
				finishAssetChoice();
		}
	}

	/** Close the list and mark the tool that uses the choice, so that Enter works at once. */
	function finishAssetChoice():Void {
		closeAssetBrowser();
		focusedControl = controlOfTool(activeTool);
	}

	/**
	 * Select a terrain material, adding one draft-local palette code when needed.
	 *
	 * The new palette row is a normal revision-checked command. Undo, redo,
	 * validation, Save, and reopen therefore observe the same canonical edit as
	 * a manually authored palette change. No global content code is assumed.
	 */
	function selectTerrainAsset(blockType:ContentId):Bool {
		var draft = presentationDraft;
		final current = session;
		if (draft == null || current == null)
			return false;
		var code = paletteCodeForBlock(draft.world.palette, blockType);
		if (code < 0) {
			code = firstFreePaletteCode(draft);
			if (code < 0) {
				notice = Invalid;
				return false;
			}
			switch current.mutate({baseRevision: current.revision(), mutation: Apply(SetPaletteEntry(code, blockType))}) {
				case MutationApplied(_, _, _, _, _, _):
					refreshProjection(false, RefreshAllTerrain);
				case MutationUnchanged(_, _):
				case MutationRejected(_, _):
					notice = Invalid;
					return false;
			}
			draft = presentationDraft;
			if (draft == null)
				return false;
			code = paletteCodeForBlock(draft.world.palette, blockType);
		}
		if (code < 0)
			return false;
		selectGroundPalette(code);
		notice = Ready;
		return true;
	}

	/** Find the smallest unused positive palette code in the CAXEMAP domain. */
	static function firstFreePaletteCode(draft:EditorPresentationSnapshot):Int {
		for (code in 1...256) {
			var used = false;
			for (entry in draft.world.palette)
				if (entry.code == code)
					used = true;
			if (!used)
				return code;
		}
		return -1;
	}

	/** Select the first mechanism recipe, or another placeable row as fallback. */
	static function firstObjectAsset(entries:Array<EditorAssetEntry>):Null<EditorAssetEntry> {
		for (entry in entries)
			if (entry.category == EditorAssetCategory.MechanismAssets)
				switch entry.use {
					case PlaceObjectAsset(_):
						return entry;
					case PaintTerrainAsset(_):
				}
		for (entry in entries)
			switch entry.use {
				case PlaceObjectAsset(_):
					return entry;
				case PaintTerrainAsset(_):
			}
		return null;
	}

	/** Name the selected object recipe while the browser remains closed. */
	function selectedObjectAssetLabel(locale:LocaleCursor):String {
		final selected = selectedObjectAsset;
		return selected == null ? uiCatalog.text(locale, UiMessage.EditorAssetBrowser) : editorAssetLabel(selected, locale);
	}

	/** Map a stable category to its data-owned localized heading. */
	static function assetCategoryMessage(category:EditorAssetCategory):UiMessage
		return switch category {
			case TerrainAssets: UiMessage.EditorAssetCategoryTerrain;
			case ItemAssets: UiMessage.EditorAssetCategoryItem;
			case NpcAssets: UiMessage.EditorAssetCategoryNpc;
			case EnemyAssets: UiMessage.EditorAssetCategoryEnemy;
			case MechanismAssets: UiMessage.EditorAssetCategoryMechanism;
		};

	/** Return the fixed category order as an integer for navigation and marks. */
	static function categoryIndex(category:EditorAssetCategory):Int
		return switch category {
			case TerrainAssets: 0;
			case ItemAssets: 1;
			case NpcAssets: 2;
			case EnemyAssets: 3;
			case MechanismAssets: 4;
		};

	/** Open the environment modal at its explicit enabled control. */
	function openEnvironmentPanel():Void {
		if (textWorkspaceOpen && !closeTextWorkspace())
			return;
		objectGrab = NoObjectGrab;
		environmentPanelOpen = true;
		environmentControl = firstEnvironmentControl();
	}

	/** Close the modal and return semantic focus to its visible toolbar button. */
	function closeEnvironmentPanel():Void {
		environmentPanelOpen = false;
		focusedControl = EditorFocusTarget.Environment;
	}

	/** Submit one field-preserving environment edit through normal history. */
	function applyEnvironmentControl(control:EditorEnvironmentControl, direction:EditorEnvironmentDirection):Void {
		if (control == EditorEnvironmentControl.Done)
			return;
		final current = session;
		if (current == null)
			return;
		final replacement = editEnvironment(environment, control, direction);
		switch current.mutate({baseRevision: current.revision(), mutation: Apply(SetEnvironment(replacement))}) {
			case MutationApplied(_, _, _, _, _, _):
				notice = Ready;
				refreshProjection(false, KeepTerrain);
			case MutationUnchanged(_, _):
				notice = Ready;
			case MutationRejected(_, _):
				notice = Invalid;
		}
	}

	/**
	 * Choose a tool and keep what is selected.
	 *
	 * The plate belongs to the Hand, so every other tool closes it. A name that is being
	 * typed there is applied first, and a refused one keeps the Hand and its card.
	 */
	function setActiveTool(tool:EditorTool):Void {
		if (tool != SelectTool) {
			if (!commitPlateText())
				return;
			closePlate();
			// The next click would add a rule that this tool cannot show.
			flowWorldPickMode = NoFlowWorldPick;
			objectGrab = NoObjectGrab;
		}
		activeTool = tool;
		invalidatePreview();
	}

	/** Apply one device-neutral direct Build hotbar action. */
	function applyBuildHotbarAction(action:EditorBuildHotbarAction):Void {
		switch action {
			case NoBuildHotbarAction:
			case SelectBuildHotbarTool(tool):
				setActiveTool(tool);
				focusedControl = controlOfTool(activeTool);
			case OpenBuildAssetBrowser:
				openAssetBrowser();
		}
	}

	/** Choose a tool by its number key, or cycle the tools by one step of the mouse wheel. */
	function selectBuildHotbarTool(wheelDirection:Int):Void {
		var slot = 0;
		if (Raylib.IsKeyPressed(KeyboardKey.One))
			slot = 1;
		else if (Raylib.IsKeyPressed(KeyboardKey.Two))
			slot = 2;
		else if (Raylib.IsKeyPressed(KeyboardKey.Three))
			slot = 3;
		else if (Raylib.IsKeyPressed(KeyboardKey.Four))
			slot = 4;
		if (slot != 0)
			applyBuildHotbarAction(buildHotbarAction(slot));
		else if (wheelDirection != 0)
			applyBuildHotbarAction(SelectBuildHotbarTool(cycleBuildHotbarTool(activeTool, wheelDirection)));
	}

	/** Leave immediately only when nothing would be lost. */
	function requestLeave():EditorScreenAction {
		objectGrab = NoObjectGrab;
		// A refused name or line is still on the screen, so leaving would lose it silently.
		final lineKept = commitOpenTextLine();
		if (commitOpenNames() && lineKept && !isDirty())
			return LeaveEditor;
		openLeaveQuestion(false);
		return StayInEditor;
	}

	/**
	 * Answer a click on the window's close button.
	 *
	 * True means that the game may close now. False means that this screen asks
	 * first; `closesGameAfterLeaving` then tells what the answer was for.
	 */
	public function mayCloseGame():Bool {
		if (requestLeave() == LeaveEditor)
			return true;
		leavingClosesGame = true;
		return false;
	}

	/** True when the last leave answer must also close the game. */
	public inline function closesGameAfterLeaving():Bool
		return leavingClosesGame;

	/** New number after the world had to move during this visit, or zero. */
	public inline function movedToNumber():Int
		return movedNumber;

	/** True for draft changes and for source text that was not applied yet. */
	function isDirty():Bool {
		final document = textDocument;
		return world.hasUnsavedChanges() || (document != null && document.isDirty());
	}

	/** Give the thing with the tapped name to a waiting rule card, or open its card. */
	function chooseThing(index:Int):Void {
		final id = objectGizmos[index].id;
		if (!flowWorldPickActive()) {
			selectObject(id);
			if (selectedObjectIndex() == index)
				openCard(true);
			return;
		}
		final picked = presentationObject(id);
		if (picked != null)
			applyFlowObjectPick(picked);
	}

	/**
	 * Change what is selected. Every way of selecting must come through here.
	 *
	 * The name field belongs to the selected object, and the next selection fills
	 * it again. So a typed name is applied first. A refused name keeps the old
	 * selection, because the creator could not see or repair the name otherwise.
	 */
	function changeSelection(target:EditorSelection):Bool {
		final current = session;
		if (current == null || !commitPlateText())
			return false;
		return switch current.select({baseRevision: current.revision(), selection: target}) {
			case SelectionApplied(_, _) | SelectionUnchanged(_, _):
				syncSelection(current.selectedBounds());
				notice = Ready;
				true;
			case SelectionRejected(_, _):
				notice = Invalid;
				false;
		};
	}

	/** Select one authored object through the shared semantic workspace target. */
	function selectObject(id:ScenarioId):Void {
		if (objectIndex(id) < 0)
			return;
		objectGrab = NoObjectGrab;
		if (!changeSelection(NodeSelection(ObjectNode(id))))
			return;
		final world = projection;
		final currentCamera = camera;
		if (world != null && currentCamera != null && cameraMode(currentCamera) == EditorCameraMode.OrbitCamera)
			camera = retargetOrbitCamera(currentCamera, cameraFocus(world).target);
	}

	/**
	 * Commit one direct Build object action through the inspector command path.
	 *
	 * The action has no separate drag or preview state. A successful key edge
	 * therefore creates the same single revision and history entry as one exact
	 * inspector button. The return value tells the viewport to read the refreshed
	 * projection and Orbit target before it draws the current frame.
	 */
	function applyBuildObjectAction(action:EditorBuildObjectAction):Bool {
		final current = session;
		if (current == null)
			return false;
		final beforeRevision = current.revision();
		switch action {
			case NoObjectAction:
				return false;
			case NudgeSelectedObject(delta):
				moveSelectedObject(delta);
			case TurnSelectedObject(degrees):
				rotateSelectedObject(degrees);
		}
		return current.revision() == beforeRevision + 1;
	}

	/** Move the shared object target through the same revisioned history path. */
	function moveSelectedObject(delta:VoxelPoint):Void {
		final current = session;
		if (current == null)
			return;
		final selected = current.selectionSnapshot();
		final id = switch selected {
			case NodeSelection(ObjectNode(value)): value;
			case NoEditorSelection | VoxelSelection(_) | NodeSelection(_): return;
		};
		moveObject(id, delta);
	}

	/** Commit one stable object's whole-cell translation through shared history. */
	function moveObject(id:ScenarioId, delta:VoxelPoint):Bool {
		final current = session;
		if (current == null)
			return false;
		return switch current.mutate({baseRevision: current.revision(), mutation: Apply(MoveObjectBy(id, delta))}) {
			case MutationApplied(_, _, _, _, _, _):
				notice = Ready;
				refreshProjection(false, KeepTerrain);
				true;
			case MutationUnchanged(_, _):
				notice = Ready;
				false;
			case MutationRejected(_, _):
				notice = Invalid;
				false;
		};
	}

	/** Rotate the selected transform-backed object through revisioned history. */
	function rotateSelectedObject(degrees:Int):Void {
		final current = session;
		if (current == null)
			return;
		final id = switch current.selectionSnapshot() {
			case NodeSelection(ObjectNode(value)): value;
			case NoEditorSelection | VoxelSelection(_) | NodeSelection(_): return;
		};
		switch current.mutate({baseRevision: current.revision(), mutation: Apply(RotateObjectBy(id, degrees))}) {
			case MutationApplied(_, _, _, _, _, _):
				notice = Ready;
				refreshProjection(false, KeepTerrain);
			case MutationUnchanged(_, _):
				notice = Ready;
			case MutationRejected(_, _):
				notice = Invalid;
		}
	}

	/** Resize the selected trigger through the same revisioned history path. */
	function resizeSelectedTrigger(size:VoxelSize):Void {
		final current = session;
		if (current == null)
			return;
		final id = switch current.selectionSnapshot() {
			case NodeSelection(ObjectNode(value)): value;
			case NoEditorSelection | VoxelSelection(_) | NodeSelection(_): return;
		};
		switch current.mutate({baseRevision: current.revision(), mutation: Apply(ResizeTriggerTo(id, size))}) {
			case MutationApplied(_, _, _, _, _, _):
				notice = Ready;
				refreshProjection(false, KeepTerrain);
			case MutationUnchanged(_, _):
				notice = Ready;
			case MutationRejected(_, _):
				notice = Invalid;
		}
	}

	/** Start a two-step connection: keep the trigger selected, then pick its target. */
	function beginZoneConnection(zone:ScenarioId):Void {
		final current = session;
		if (current == null)
			return;
		flowWorldPickMode = ConnectZoneWorldPick(zone, current.revision());
		setWorkspaceView(BuildView);
		setActiveTool(EditorTool.SelectTool);
		objectGrab = NoObjectGrab;
		showRules();
		notice = Ready;
	}

	/** Start replacing one typed card reference from a visible world object. */
	function beginFlowReferencePick(zone:Null<ScenarioId>, rule:ScenarioId, card:EditorFlowCardAddress, referenceIndex:Int):Void {
		final current = session;
		if (current == null)
			return;
		flowWorldPickMode = ReplaceFlowReferenceWorldPick(zone, rule, card, referenceIndex, current.revision());
		setWorkspaceView(BuildView);
		setActiveTool(EditorTool.SelectTool);
		objectGrab = NoObjectGrab;
		showRulesOf(zone);
		notice = Ready;
	}

	/** Open a revision-bound picker containing only IDs valid for this document role. */
	function beginFlowDocumentPick(zone:Null<ScenarioId>, rule:ScenarioId, card:EditorFlowCardAddress, referenceIndex:Int, role:EditorFlowReferenceRole):Void {
		final current = session;
		if (current == null)
			return;
		openFlowDocumentPanel(FlowDocumentPanel(zone, rule, card, referenceIndex, role, current.revision()));
		flowCardLibraryTarget = NoFlowCardPanel;
		flowWorldPickMode = NoFlowWorldPick;
		notice = Ready;
	}

	/** Apply the pending connection or card-field replacement through `PutRule`. */
	function applyFlowObjectPick(object:ScenarioObject):Bool {
		final current = session;
		if (current == null)
			return false;
		return switch flowWorldPickMode {
			case NoFlowWorldPick:
				false;
			case ConnectZoneWorldPick(zone, revision):
				if (current.revision() != revision) {
					flowWorldPickMode = NoFlowWorldPick;
					notice = Invalid;
					false;
				} else if (zone.text() == object.id.text()) {
					notice = Invalid;
					false;
				} else {
					final draft = presentationDraft;
					if (draft == null) {
						notice = Invalid;
						false;
					} else
						connectZoneWith(zone, nextZoneConnectionRuleId(zone, draft.ruleIds), object.id);
				}
			case ReplaceFlowReferenceWorldPick(zone, ruleId, card, referenceIndex, revision):
				final rule = current.revision() == revision ? currentFlowRule(ruleId) : null;
				if (rule == null) {
					flowWorldPickMode = NoFlowWorldPick;
					notice = Invalid;
					false;
				} else switch applyFlowWorldPick(rule, card, referenceIndex, worldPickFor(object)) {
					case FlowRuleAuthored(next): commitFlowRule(zone, next);
					case FlowRuleUnchanged:
						flowWorldPickMode = NoFlowWorldPick;
						showRulesOf(zone);
						notice = Ready;
						true;
					case FlowRuleAuthoringRejected(_):
						notice = Invalid;
						false;
				}
		};
	}

	/** Add the rule of one new connection and show it, also behind many older rules. */
	function connectZoneWith(zone:ScenarioId, rule:ScenarioId, target:ScenarioId):Bool {
		final draft = currentDraftScenario();
		final added = commitFlowRule(zone, connectZone({
			ruleId: rule,
			priority: 0,
			repeat: Once,
			zone: zone,
			predicate: draft == null ? Always : startCondition(EnterZone(zone), draft),
			actions: [Spawn(target)]
		}));
		if (added)
			ruleToShow = rule;
		return added;
	}

	/** Reject a picker whose target changed while the creator was in the world. */
	function staleFlowPick():Bool {
		flowWorldPickMode = NoFlowWorldPick;
		notice = Invalid;
		return false;
	}

	/** Commit one authored rule, and show it where it stands after the change. */
	function commitFlowRule(zone:Null<ScenarioId>, rule:FlowRule):Bool {
		final current = session;
		if (current == null)
			return false;
		return switch current.mutate({baseRevision: current.revision(), mutation: Apply(PutRule(rule))}) {
			case MutationApplied(_, _, _, _, _, _):
				flowWorldPickMode = NoFlowWorldPick;
				notice = Ready;
				refreshProjection(false, KeepTerrain);
				followRule(zone, rule.id);
				true;
			case MutationUnchanged(_, _):
				flowWorldPickMode = NoFlowWorldPick;
				showRulesOf(zone);
				notice = Ready;
				true;
			case MutationRejected(_, _):
				notice = Invalid;
				false;
		};
	}

	/** Apply one narrow card edit through the canonical whole-rule command. */
	function commitFlowEdit(zone:Null<ScenarioId>, ruleId:ScenarioId, edit:EditorFlowCardEdit):Bool {
		final rule = currentFlowRule(ruleId);
		if (rule == null)
			return staleFlowPick();
		return switch editFlowCard(rule, edit) {
			case FlowRuleAuthored(next): commitFlowRule(zone, next);
			case FlowRuleUnchanged:
				notice = Ready;
				false;
			case FlowRuleAuthoringRejected(_):
				notice = Invalid;
				false;
		};
	}

	/** Copy one cached rule only when a card gesture needs to mutate it. */
	function currentFlowRule(expected:ScenarioId):Null<FlowRule> {
		final draft = currentDraftScenario();
		if (draft == null)
			return null;
		for (rule in draft.flow.rules)
			if (rule.id.text() == expected.text())
				return copyFlowRule(rule);
		return null;
	}

	/** Copy one cached reusable sequence only when a visual gesture mutates it. */
	function currentFlowSequence(expected:ScenarioId):Null<FlowSequence> {
		final draft = currentDraftScenario();
		if (draft == null)
			return null;
		for (sequence in draft.flow.sequences)
			if (sequence.id.text() == expected.text())
				return copyFlowSequence(sequence);
		return null;
	}

	/** True while the next visible object click belongs to a card gesture. */
	function flowWorldPickActive():Bool
		return switch flowWorldPickMode {
			case NoFlowWorldPick: false;
			case ConnectZoneWorldPick(_, _) | ReplaceFlowReferenceWorldPick(_, _, _, _, _): true;
		};

	/** Delete the shared object target through canonical history and clear stale UI state. */
	function deleteSelectedObject():Void {
		final current = session;
		// Backspace next to a refused sentence must not take the sentence away with its character.
		if (current == null || !commitOpenSentence())
			return;
		final id = switch current.selectionSnapshot() {
			case NodeSelection(ObjectNode(value)): value;
			case NoEditorSelection | VoxelSelection(_) | NodeSelection(_): return;
		};
		final draft = currentDraftScenario();
		if (draft == null) {
			notice = Invalid;
			return;
		}
		final plan = deleteObjectWithConnectedRules(id, draft);
		switch current.mutate({baseRevision: current.revision(), mutation: ApplyBatch(plan.commands)}) {
			case MutationApplied(_, _, _, _, _, _):
				flowWorldPickMode = NoFlowWorldPick;
				syncSelection(current.selectedBounds());
				notice = noticeAfterDelete(current, id);
				refreshProjection(false, KeepTerrain);
			case MutationUnchanged(_, _):
				notice = Ready;
			case MutationRejected(OnlyPlayerStart(_), _):
				notice = OneStart;
			case MutationRejected(_, _):
				notice = Invalid;
		}
	}

	/** Tell the creator at once when a talk or a rule still needs the deleted thing. */
	function noticeAfterDelete(current:EditorSession, deleted:ScenarioId):EditorNotice
		return switch current.query(InspectValidation) {
			case ValidationObserved(_, validation):
				switch deletedObjectUse(deleted, validation) {
					case DeletedObjectUnused: Ready;
					case DeletedObjectInTalk: StillUsed(EditorScreenMessage.SayStillInTalk, deleted);
					case DeletedObjectInRule: StillUsed(otherRuleNames(deleted) ? EditorScreenMessage.SayStillInOtherRules : EditorScreenMessage.SayStillInRule,
							deleted);
				}
			case _: Ready;
		};

	/** True when a rule that no thing shows still names this deleted thing. */
	function otherRuleNames(deleted:ScenarioId):Bool {
		for (sentence in currentRuleSentences())
			if (sentence.other && flowRuleReferencesObject(sentence.rule, deleted))
				return true;
		return false;
	}

	/** Copy the shared object target through canonical history, then select the copy. */
	function duplicateSelectedObject():Void {
		final current = session;
		// The copy becomes the chosen thing, so the typed words must be in the world before.
		if (current == null || !commitOpenSentence())
			return;
		final sourceId = switch current.selectionSnapshot() {
			case NodeSelection(ObjectNode(value)): value;
			case NoEditorSelection | VoxelSelection(_) | NodeSelection(_): return;
		};
		final authoringDraft = currentDraftScenario();
		if (authoringDraft == null) {
			notice = Invalid;
			return;
		}
		final duplicate = duplicateObjectWithConnectedRules(sourceId, authoringDraft);
		if (duplicate == null) {
			notice = Invalid;
			return;
		}
		switch current.mutate({baseRevision: current.revision(), mutation: ApplyBatch(duplicate.commands)}) {
			case MutationApplied(_, _, _, _, _, _):
				notice = Ready;
				refreshProjection(false, KeepTerrain);
				selectObject(duplicate.id);
			case MutationUnchanged(_, _):
				notice = Ready;
			case MutationRejected(SecondPlayerStart(_), _):
				notice = OneStart;
			case MutationRejected(SecondCompanion(_), _):
				notice = OneCompanion;
			case MutationRejected(_, _):
				notice = Invalid;
		}
	}

	/** Return the selected object's index cached at the last workspace change. */
	inline function selectedObjectIndex():Int
		return selectedObjectGizmoIndex;

	/** True when the projected object owns a transform-facing quarter turn. */
	function objectCanTurn(index:Int):Bool {
		if (index < 0 || index >= objectGizmos.length)
			return false;
		return switch objectGizmos[index].facing {
			case ObjectYaw(_): true;
			case NoObjectFacing: false;
		};
	}

	/** Resolve one stable object identity without trusting a widget index. */
	function objectIndex(id:ScenarioId):Int {
		final expected = id.text();
		for (index in 0...objectGizmos.length)
			if (objectGizmos[index].id.text() == expected)
				return index;
		return -1;
	}

	/** Resolve a picker target from the copy-owned presentation, never a widget index. */
	function presentationObject(id:ScenarioId):Null<ScenarioObject> {
		final draft = presentationDraft;
		if (draft == null)
			return null;
		for (object in draft.objects)
			if (object.id.text() == id.text())
				return object;
		return null;
	}

	/** Select the crosshair object, then apply the shared presentation-only grab transition. */
	function updateObjectGrab(selected:Null<ScenarioId>, hovered:Null<ScenarioId>, grabPressed:Bool):Void {
		final candidate = objectGrabCandidate(selected, hovered, grabPressed);
		if (grabPressed && hovered != null && (selected == null || selected.text() != hovered.text()))
			selectObject(hovered);
		objectGrab = nextObjectGrab(objectGrab, candidate, grabPressed, false);
	}

	/**
	 * Take back the last step.
	 *
	 * A name that is still being typed becomes a step first, so Redo can bring it back.
	 * A refused name stops here and stays in its field, also when the press on the button
	 * already ended the typing. Undo could take the thing away together with the text.
	 */
	function undo():Void {
		final current = session;
		if (current == null || !commitPlateText())
			return;
		dropRuleChoice();
		final words = shownWords();
		final rule = openWordsRule();
		switch current.mutate({baseRevision: current.revision(), mutation: Undo}) {
			case MutationApplied(_, _, terrain, _, _, _):
				notice = Ready;
				keepChoiceAfterRename(current);
				// The number of the marked card can now belong to another card.
				ruleMark = null;
				refreshProjection(false, terrainRefreshForTerrainChange(terrain));
				showChangedSentence(words, rule);
			case MutationUnchanged(_, _):
				notice = Ready;
			case MutationRejected(NothingToUndo, _):
				// Pressing the button once too often is not a broken world.
				notice = Ready;
			case MutationRejected(_, _):
				notice = Invalid;
		}
	}

	/**
	 * Keep a thing chosen when Undo or Redo only gave it another name.
	 *
	 * The session finds the chosen thing by its name, so it loses the choice, and the
	 * card would close. The projected things are still the ones from before the step here.
	 */
	function keepChoiceAfterRename(current:EditorSession):Void {
		final chosen = selectedObjectIndex();
		final lost = switch current.selectionSnapshot() {
			case NoEditorSelection: chosen >= 0;
			case VoxelSelection(_) | NodeSelection(_): false;
		};
		final draft = lost ? currentDraftScenario() : null;
		if (draft == null)
			return;
		final name = renamedObject(objectGizmos[chosen].id, [for (gizmo in objectGizmos) gizmo.id], [for (object in draft.objects) object.id]);
		if (name != null)
			current.select({baseRevision: current.revision(), selection: NodeSelection(ObjectNode(name))});
	}

	/** Repeat the last step that Undo took back. A name being typed becomes a step first; see `undo`. */
	function redo():Void {
		final current = session;
		if (current == null || !commitPlateText())
			return;
		dropRuleChoice();
		final words = shownWords();
		final rule = openWordsRule();
		switch current.mutate({baseRevision: current.revision(), mutation: Redo}) {
			case MutationApplied(_, _, terrain, _, _, _):
				notice = Ready;
				keepChoiceAfterRename(current);
				// The number of the marked card can now belong to another card.
				ruleMark = null;
				refreshProjection(false, terrainRefreshForTerrainChange(terrain));
				showChangedSentence(words, rule);
			case MutationUnchanged(_, _):
				notice = Ready;
			case MutationRejected(NothingToRedo, _):
				// Pressing the button once too often is not a broken world.
				notice = Ready;
			case MutationRejected(_, _):
				notice = Invalid;
		}
	}

	/**
	 * Give side-effect-free validated draft bytes to the application.
	 *
	 * The editor keeps its session, camera, selection, tools, panels, and history.
	 * The application creates a separate game runtime from the returned bytes and
	 * acquires the editing lock only after that stronger runtime accepts them.
	 */
	function requestTestPlay():EditorScreenAction {
		objectGrab = NoObjectGrab;
		final current = session;
		if (current == null) {
			notice = Invalid;
			return StayInEditor;
		}
		// The test must have the words that the screen shows.
		if (!commitPlateText())
			return StayInEditor;
		dropRuleChoice();
		return switch current.prepareExternalTestPlay() {
			case ValidationPassed(canonical):
				final draft = currentDraftScenario();
				if (draft == null) {
					notice = Invalid;
					return StayInEditor;
				}
				notice = Testing;
				StartTestPlay(canonical, reservePickupSpace(starterInventory(contentRegistry), draft));
			case ValidationFailed(_) | ValidationBlocked(_):
				notice = Invalid;
				StayInEditor;
		};
	}

	/** Lock the workspace after the complete ordinary-engine runtime accepts it. */
	public function beginTestPlay():Bool {
		final current = session;
		if (current == null)
			return false;
		final started = current.beginExternalTestPlay();
		if (started) {
			leaveTestLog();
			flowTrace = {rows: [], truncated: false};
		}
		notice = started ? Testing : Invalid;
		return started;
	}

	/** Retain the latest non-empty bounded trace from ordinary external Test Play. */
	public function observeFlowTrace(trace:Array<FlowTraceEntry>):Void {
		flowTrace = retainLatestFlowTrace(flowTrace, trace, 12);
	}

	/**
		Unlock the same workspace after the disposable game runtime stops.

		`failure` tells that a rule stopped the rules during the test. The status line
		then names that rule, because the creator can repair it here. `stoppedItself`
		tells that the game ended the test because of a fault that has no rule.
	**/
	public function finishTestPlay(started:Bool, failure:Null<FlowFailure> = null, stoppedItself:Bool = false):Void {
		final current = session;
		if (current != null)
			current.finishExternalTestPlay();
		notice = if (!started) Invalid else if (failure != null) RulesStoppedInTest(failure) else if (stoppedItself)
			InvalidReason(UiMessage.EditorTestStopped) else Valid;
	}

	/**
		Commit the temporary text-box value through the shared editor model.

		This is the boundary between presentation state and authored content:
		the screen proposes one literal title, while `EditorSession` decides
		whether it becomes canonical history. Every result resynchronizes the
		text field from the accepted draft so rejected or undone text cannot
		survive as a hidden second document.
	**/
	function commitWorldName(value:String):Bool {
		final current = session;
		if (current == null) {
			notice = Invalid;
			return false;
		}
		// A name that its field cannot show stays, unless a child types a new one.
		final draft = currentDraftScenario();
		if (value.length == 0 && draft != null && worldFieldIsEmptyFor(draft.title)) {
			notice = Ready;
			return true;
		}
		final accepted = switch current.mutate({
			baseRevision: current.revision(),
			mutation: Apply(SetTitle(ScenarioText.Literal(value)))
		}) {
			case MutationApplied(_, _, _, _, _, _) | MutationUnchanged(_, _):
				notice = Ready;
				true;
			case MutationRejected(_, _):
				notice = Invalid;
				false;
		};
		refreshProjection(false, KeepTerrain);
		return accepted;
	}

	/** Commit one selected object name and every typed reference in one history step. */
	function commitObjectName(value:String):Bool {
		final current = session;
		final before = objectNameTarget;
		if (current == null || before == null) {
			notice = Invalid;
			return false;
		}
		// A child who types nothing new changes nothing, also when the name has a number of the list.
		final after = isFieldUntouched(value, shownThingName(before), NAME_FIELD_BYTES) ? before : thingIdOfName(value);
		return switch current.mutate({baseRevision: current.revision(), mutation: Apply(RenameObject(before, after))}) {
			case MutationApplied(_, _, _, _, _, _):
				flowWorldPickMode = NoFlowWorldPick;
				objectNameRefused = false;
				notice = Ready;
				moveSentenceTo(before, after);
				// The old name is gone. Without this choice, its card would close for a moment.
				current.select({baseRevision: current.revision(), selection: NodeSelection(ObjectNode(after))});
				refreshProjection(false, KeepTerrain);
				selectObject(after);
				objectNameTarget = null;
				syncObjectName(after);
				true;
			case MutationUnchanged(_, _):
				objectNameTarget = null;
				syncObjectName(before);
				notice = Ready;
				true;
			case MutationRejected(_, _):
				// The typed name stays in the field, so the creator can repair it.
				objectNameRefused = true;
				// Its field is on the card, so the card must show.
				detailsOpen = true;
				worldListOpen = false;
				objectGrab = NoObjectGrab;
				notice = InvalidReason(UiMessage.EditorObjectNameRefused);
				false;
		};
	}

	/** Give a sentence that is still in its field to the new name of its character. */
	function moveSentenceTo(before:ScenarioId, after:ScenarioId):Void {
		final target = sentenceTarget;
		if (target != null && sameWordsOwner(target.owner, CharacterWords(before)))
			sentenceTarget = {
				owner: CharacterWords(after),
				locale: target.locale,
				index: target.index,
				text: target.text,
				editable: target.editable
			};
	}

	/** Draw and edit the exact selected layer over the same draft used by Build. */
	function drawPlanViewport(layout:EditorLayout):Void {
		worldPrompt = NoBuildTarget;
		final left = 10;
		final top = layout.ivvy.y + layout.ivvy.height + 8;
		final width = (platePage() != NoPage ? layout.details.x : layout.world.width) - 10 - left;
		final height = (blocksShown() ? layout.strip.y : layout.bench.y) - 10 - top;
		var currentPlan = planProjection;
		if (currentPlan == null || width <= 0 || height <= 0)
			return;
		var grid = layoutPlan(left, top, width, height, currentPlan);
		if (grid == null)
			return;

		final reachable = worldOwns(layout, pointer.x, pointer.y);
		var hover = reachable ? pointAtPlan(currentPlan, grid, pointer.x, pointer.y) : null;
		// The second mouse button digs while Blocks is chosen, as in the world view.
		final digs = pointer.gesture == EditorGesture.SecondTap && activeTool == PaintTool;
		if (hover == null)
			invalidatePreview();
		else {
			updatePreview(hover, activeTool);
			if (pointer.gesture == EditorGesture.Tap || digs) {
				final hoverX = hover.x;
				final hoverZ = hover.z;
				final objectIndex = activeTool == SelectTool ? objectIndexAtPlan(hoverX, hoverZ) : -1;
				if (objectIndex >= 0)
					selectObject(objectGizmos[objectIndex].id);
				else
					applyToolAt(digs ? EraseTool : activeTool, hover);
				currentPlan = planProjection;
				if (currentPlan == null)
					return;
				grid = layoutPlan(left, top, width, height, currentPlan);
				if (grid == null)
					return;
				hover = {x: hoverX, y: currentPlan.layerY, z: hoverZ};
				if (hover != null)
					updatePreview(hover, activeTool);
			}
		}

		Raylib.DrawRectangle(left, top, width, height, Color.rgba(18, 34, 42));
		Raylib.DrawRectangle(grid.left, grid.top, grid.width, grid.height, Color.rgba(25, 48, 56));
		final cellInset = grid.cellSize > 2 ? 1 : 0;
		final paintedCellSize = grid.cellSize - cellInset * 2;
		for (cell in currentPlan.paintedCells) {
			final cellLeft = grid.left + cell.x * grid.cellSize + cellInset;
			final cellTop = grid.top + cell.z * grid.cellSize + cellInset;
			Raylib.DrawRectangle(cellLeft, cellTop, paintedCellSize, paintedCellSize, terrainOverviewColor(cell.paletteCode));
		}
		if (grid.cellSize >= 4) {
			final gridColor = Color.rgba(48, 78, 84);
			for (x in 0...currentPlan.width + 1) {
				final lineX = grid.left + x * grid.cellSize;
				Raylib.DrawLine(lineX, grid.top, lineX, grid.top + grid.height, gridColor);
			}
			for (z in 0...currentPlan.depth + 1) {
				final lineY = grid.top + z * grid.cellSize;
				Raylib.DrawLine(grid.left, lineY, grid.left + grid.width, lineY, gridColor);
			}
		}
		final selectedBounds = selection;
		if (selectedBounds != null && boundsIntersectLayer(selectedBounds, editLayerY)) {
			final selectionLeft = grid.left + selectedBounds.origin.x * grid.cellSize;
			final selectionTop = grid.top + selectedBounds.origin.z * grid.cellSize;
			final selectionWidth = selectedBounds.size.width * grid.cellSize;
			final selectionHeight = selectedBounds.size.depth * grid.cellSize;
			Raylib.DrawRectangleLines(selectionLeft, selectionTop, selectionWidth, selectionHeight, CaxecraftPalette.selection());
			if (selectionWidth > 4 && selectionHeight > 4)
				Raylib.DrawRectangleLines(selectionLeft + 2, selectionTop + 2, selectionWidth - 4, selectionHeight - 4, CaxecraftPalette.selection());
		}
		final selectedObject = selectedObjectIndex();
		for (index in 0...objectGizmos.length) {
			final gizmo = objectGizmos[index];
			if (!gizmoIntersectsLayer(gizmo, editLayerY))
				continue;
			final x = Std.int(gizmo.x);
			final z = Std.int(gizmo.z);
			if (x >= 0 && z >= 0 && x < currentPlan.width && z < currentPlan.depth) {
				final markerSize = grid.cellSize > 10 ? 8 : 4;
				final markerLeft = grid.left + x * grid.cellSize + Std.int((grid.cellSize - markerSize) / 2);
				final markerTop = grid.top + z * grid.cellSize + Std.int((grid.cellSize - markerSize) / 2);
				Raylib.DrawRectangle(markerLeft, markerTop, markerSize, markerSize,
					index == selectedObject ? CaxecraftPalette.selection() : gizmoColor(gizmo.kind));
			}
		}
		for (link in zoneRuleLinks)
			switch link {
				case ResolvedZoneRule(ruleId, _, bounds) if (boundsIntersectLayer(bounds, editLayerY)):
					final cellLeft = grid.left + bounds.origin.x * grid.cellSize;
					final cellTop = grid.top + bounds.origin.z * grid.cellSize;
					Raylib.DrawRectangleLines(cellLeft + 2, cellTop + 2, bounds.size.width * grid.cellSize - 4, bounds.size.depth * grid.cellSize - 4,
						Color.rgba(236, 114, 255));
					ui.draw(ruleId.text(), cellLeft + 4, cellTop + 4, 10, Color.rgba(255, 210, 255));
				case ResolvedZoneRule(_, _, _) | UnresolvedZoneRule(_, _):
			}
		if (hover != null) {
			final hoverLeft = grid.left + hover.x * grid.cellSize;
			final hoverTop = grid.top + hover.z * grid.cellSize;
			final color = previewAllowed ? Color.rgba(92, 240, 186) : Color.rgba(255, 104, 82);
			Raylib.DrawRectangleLines(hoverLeft + 1, hoverTop + 1, grid.cellSize - 2, grid.cellSize - 2, color);
			Raylib.DrawRectangleLines(hoverLeft + 2, hoverTop + 2, grid.cellSize - 4, grid.cellSize - 4, color);
			if (!previewAllowed) {
				Raylib.DrawLine(hoverLeft + 3, hoverTop + 3, hoverLeft + grid.cellSize - 3, hoverTop + grid.cellSize - 3, color);
				Raylib.DrawLine(hoverLeft + grid.cellSize - 3, hoverTop + 3, hoverLeft + 3, hoverTop + grid.cellSize - 3, color);
			}
		}
	}

	/** Prefer the first canonical object marker in one Plan cell. */
	function objectIndexAtPlan(x:Int, z:Int):Int {
		for (index in 0...objectGizmos.length) {
			final gizmo = objectGizmos[index];
			if (gizmoIntersectsLayer(gizmo, editLayerY) && Std.int(gizmo.x) == x && Std.int(gizmo.z) == z)
				return index;
		}
		return -1;
	}

	/**
	 * Recompute the placement ghost from the cached presentation draft.
	 *
	 * Pointer movement must stay frame-local. This path translates the selected
	 * tool and shows whether that gesture has the inputs it needs. A click still
	 * enters `EditorSession.mutate`, which performs the complete reducer,
	 * canonical CAXEMAP, revision, and history checks before it changes the draft.
	 * The ghost can therefore look available immediately and still fail closed
	 * if the authoritative commit rejects it.
	 */
	function updatePreview(point:VoxelPoint, tool:EditorTool):Void {
		final current = session;
		final draft = presentationDraft;
		if (current == null || draft == null) {
			invalidatePreview();
			return;
		}
		final paletteCode = tool == PaintTool || tool == FillTool ? groundPaletteCode : 0;
		if (previewPoint != null
			&& previewPoint.x == point.x
			&& previewPoint.y == point.y
			&& previewPoint.z == point.z
			&& previewRevision == current.revision()
			&& previewTool == tool
			&& previewPaletteCode == paletteCode)
			return;
		previewPoint = {x: point.x, y: point.y, z: point.z};
		previewRevision = current.revision();
		previewTool = tool;
		previewPaletteCode = paletteCode;
		if (paletteCode < 0) {
			previewAllowed = false;
			return;
		}
		previewAllowed = switch commandForTool(tool, point, toolContextFor(tool, draft, paletteCode)) {
			case ToolCommandRejected(_): false;
			case ToolSelectionReady(_): true;
			case ToolCommandReady(_) | ToolBatchReady(_, _): true;
		};
	}

	/** Return the browser-selected recipe only for its matching creation tool. */
	function activeRecipeFor(tool:EditorTool):Null<EditorObjectRecipe> {
		if (tool != CatalogObjectTool)
			return null;
		final selected = selectedObjectAsset;
		if (selected == null)
			return null;
		return switch selected.use {
			case PlaceObjectAsset(recipe): recipe;
			case PaintTerrainAsset(_): null;
		};
	}

	/** Gather one named tool snapshot so new templates do not grow positional calls. */
	function toolContextFor(tool:EditorTool, draft:EditorPresentationSnapshot, paletteCode:Int):EditorToolContext {
		final current = session;
		if (current == null)
			throw "editor tool context requested without an active session";
		return {
			scenarioId: draft.id,
			worldSize: draft.world.size,
			paletteCode: paletteCode,
			selection: current.selectedBounds(),
			objects: draft.objects,
			ruleIds: draft.ruleIds,
			dialogueIds: draft.dialogueIds,
			firstSentence: uiCatalog.text(shownLocale, UiMessage.EditorFirstSentence),
			recipe: activeRecipeFor(tool)
		};
	}

	/** Drop the last ghost when a view, tool, or draft transition changes meaning. */
	function invalidatePreview():Void {
		previewPoint = null;
		previewRevision = -1;
		previewAllowed = false;
		previewPaletteCode = -1;
	}

	/**
	 * Draw the world above the workbench, and let the pointer and the keys work in it.
	 *
	 * Raylib supplies a screen ray, clipping, and drawing. Camera movement, volume
	 * lookup, ray picking, and commands stay independent of the renderer.
	 *
	 * The mouse stays free. A tap uses the chosen tool at the pointer. Any drag looks
	 * around and changes nothing. With Blocks, the second button digs, and a long press
	 * or the middle button takes the block below the pointer into the row. Enter or a
	 * controller has no pointer, so it aims at the middle of the view.
	 *
	 * WASD moves the camera, and Fly also uses Q and E. The mouse wheel changes the
	 * tool. The bracket keys change the block. C changes the camera, and F shows the
	 * chosen thing. With the Hand, G holds the chosen thing until the next tap, the
	 * arrow keys move it by one cell, and R turns it. Escape first drops a held thing.
	 */
	function drawWorldViewport(locale:LocaleCursor, layout:EditorLayout, resources:EditorRenderResources):Void {
		worldPrompt = NoBuildTarget;
		final left = layout.world.x;
		final top = layout.world.y;
		final width = layout.world.width;
		final height = layout.world.height;
		var current = projection;
		var currentCamera = camera;
		final draft = presentationDraft;
		if (current == null || currentCamera == null || draft == null || width <= 0 || height <= 0)
			return;
		final cameraInputEnabled = worldHasKeys();
		final byKeys = helpDevice != MouseHelp;
		final reachable = byKeys ? openPanel() == NoPanel : worldOwns(layout, pointer.x, pointer.y);
		// A tap counts only when it also began in the world and not on a control.
		final startedHere = reachable && worldOwns(layout, pointer.pressX, pointer.pressY);
		final tapped = useAtCenter || (startedHere && pointer.gesture == EditorGesture.Tap);
		final secondTapped = startedHere && pointer.gesture == EditorGesture.SecondTap;
		final looks = startedHere && pointer.held && pointer.slid;
		if (cameraInputEnabled && activeTool == PaintTool) {
			final materialDirection = Raylib.IsKeyPressed(KeyboardKey.LeftBracket) ? -1 : Raylib.IsKeyPressed(KeyboardKey.RightBracket) ? 1 : 0;
			if (materialDirection != 0)
				selectGroundPalette(cycleBuildPaletteCode(draft.world.palette, groundPaletteCode, defaultGroundPaletteCode(), materialDirection));
		}
		if (cameraInputEnabled && Raylib.IsKeyPressed(KeyboardKey.C)) {
			cycleEditorCamera();
			final cycled = camera;
			if (cycled != null)
				currentCamera = cycled;
		}
		if (cameraInputEnabled && Raylib.IsKeyPressed(KeyboardKey.F))
			currentCamera = focusActiveCamera(current, currentCamera);
		else if (cameraInputEnabled) {
			final shortcutModified = shortcutModifierDown();
			currentCamera = stepCamera(current, currentCamera, {
				forward: axis(!shortcutModified && Raylib.IsKeyDown(KeyboardKey.W), !shortcutModified && Raylib.IsKeyDown(KeyboardKey.S)),
				right: axis(!shortcutModified && Raylib.IsKeyDown(KeyboardKey.D), !shortcutModified && Raylib.IsKeyDown(KeyboardKey.A)),
				vertical: axis(Raylib.IsKeyDown(KeyboardKey.E), Raylib.IsKeyDown(KeyboardKey.Q)),
				yaw: looks ? -pointer.moveX * 0.004 : 0.0,
				pitch: looks ? -pointer.moveY * 0.004 : 0.0,
				wheel: 0.0
			}, Raylib.GetFrameTime().toFloat());
		}
		camera = currentCamera;
		var currentPose = cameraPose(currentCamera);
		final directObjectIndex = selectedObjectIndex();
		final grabPressed = cameraInputEnabled && Raylib.IsKeyPressed(KeyboardKey.G);
		var holdingObject = objectGrabActive(objectGrab);
		final directObjectEdited = applyBuildObjectAction(objectAction({
			worldHasKeys: cameraInputEnabled,
			selectToolActive: activeTool == SelectTool,
			objectSelected: directObjectIndex >= 0 && !holdingObject && !grabPressed,
			objectCanTurn: objectCanTurn(directObjectIndex),
			upPressed: Raylib.IsKeyPressed(KeyboardKey.Up),
			rightPressed: Raylib.IsKeyPressed(KeyboardKey.Right),
			downPressed: Raylib.IsKeyPressed(KeyboardKey.Down),
			leftPressed: Raylib.IsKeyPressed(KeyboardKey.Left),
			turnPressed: Raylib.IsKeyPressed(KeyboardKey.R),
			lookX: currentPose.lookX,
			lookZ: currentPose.lookZ
		}));
		if (directObjectEdited) {
			final refreshedProjection = projection;
			final refreshedCamera = camera;
			if (refreshedProjection == null || refreshedCamera == null)
				return;
			current = refreshedProjection;
			currentCamera = refreshedCamera;
			currentPose = cameraPose(refreshedCamera);
		}
		final target = cameraTarget(currentCamera);
		final nativeCamera = Camera3D.make(Vector3.fromFloat(currentPose.x, currentPose.y, currentPose.z), Vector3.fromFloat(target.x, target.y, target.z),
			Vector3.fromFloat(0.0, 1.0, 0.0), c.Float32.fromFloat(52.0), CameraProjection.Perspective);
		var hover:Null<EditorWorldHit> = null;
		var hoveredObject = -1;
		if (reachable) {
			final aim = byKeys ? Vector2.fromFloat(left + width * 0.5, top + height * 0.5) : Vector2.fromFloat(pointer.x, pointer.y);
			final ray = Raylib.GetScreenToWorldRay(aim, nativeCamera);
			final origin = ray.position;
			final direction = ray.direction;
			hover = pickWorld(current, {x: origin.x.toFloat(), y: origin.y.toFloat(), z: origin.z.toFloat()}, {
				x: direction.x.toFloat(),
				y: direction.y.toFloat(),
				z: direction.z.toFloat()
			}, editLayerY, 512.0);
			if ((activeTool == SelectTool || flowWorldPickActive()) && !holdingObject) {
				final objectHit = pickObject(objectGizmos, {x: origin.x.toFloat(), y: origin.y.toFloat(), z: origin.z.toFloat()}, {
					x: direction.x.toFloat(),
					y: direction.y.toFloat(),
					z: direction.z.toFloat()
				}, 512.0);
				if (objectHit != null && (hover == null || objectHit.distance <= hover.distance))
					hoveredObject = objectIndex(objectHit.id);
			}
		}
		final takesBlock = Raylib.IsMouseButtonPressed(MouseButton.Middle) || (startedHere && pointer.gesture == EditorGesture.LongPress);
		if (cameraInputEnabled && activeTool == PaintTool && takesBlock && hover != null)
			selectGroundPalette(pickBuildPaletteCode(draft.world.palette, groundPaletteCode, defaultGroundPaletteCode(), hover.solid,
				paletteCodeAtWorld(current, hover.point.x, hover.point.y, hover.point.z)));
		final selectedGrabIndex = selectedObjectIndex();
		final selectedGrabId:Null<ScenarioId> = if (cameraInputEnabled && activeTool == SelectTool && !flowWorldPickActive() && selectedGrabIndex >= 0)
			objectGizmos[selectedGrabIndex].id else null;
		final hoveredGrabId:Null<ScenarioId> = if (!flowWorldPickActive() && hoveredObject >= 0) objectGizmos[hoveredObject].id else null;
		updateObjectGrab(selectedGrabId, hoveredGrabId, grabPressed);
		holdingObject = objectGrabActive(objectGrab);
		final grabbedIndex = switch objectGrab {
			case NoObjectGrab: -1;
			case HoldingObject(id): objectIndex(id);
		};
		if (grabbedIndex < 0 && holdingObject)
			objectGrab = NoObjectGrab;
		final objectTarget:Null<VoxelPoint> = if (grabbedIndex < 0 || hover == null) null else if (hover.placement != null) hover.placement else
			if (!hover.solid) hover.point else null;
		var objectPreview:Null<EditorObjectGizmo> = null;
		if (objectTarget != null) {
			final source = objectGizmos[grabbedIndex];
			final delta = objectPlacementDelta(source, objectTarget);
			objectPreview = {
				id: source.id,
				kind: source.kind,
				origin: objectTarget,
				x: source.x + delta.x,
				y: source.y + delta.y,
				z: source.z + delta.z,
				width: source.width,
				height: source.height,
				depth: source.depth,
				facing: source.facing
			};
		}
		final terrainMode = usesDirectTerrainControls(activeTool);
		final previewTool = activeTool == PaintTool ? PaintTool : (terrainMode ? EraseTool : activeTool);
		final previewPoint = buildToolTarget(activeTool, hover);
		if (holdingObject || previewPoint == null || hoveredObject >= 0)
			invalidatePreview();
		else
			updatePreview(previewPoint, previewTool);
		if (!holdingObject && flowWorldPickActive() && hoveredObject >= 0 && tapped) {
			chooseThing(hoveredObject);
			current = projection;
			if (current == null)
				return;
		} else if (objectPreview != null && tapped) {
			final preview = objectPreview;
			final delta = objectPlacementDelta(objectGizmos[grabbedIndex], preview.origin);
			final id = objectGizmos[grabbedIndex].id;
			if (moveObject(id, delta)) {
				objectGrab = NoObjectGrab;
				current = projection;
				if (current == null)
					return;
			}
		} else if (!holdingObject && hoveredObject >= 0 && tapped) {
			chooseThing(hoveredObject);
		} else if (!holdingObject && hoveredObject < 0 && terrainMode && hover != null && (tapped || secondTapped)) {
			final edited = switch terrainAction(activeTool, tapped, secondTapped, hover) {
				case NoTerrainAction: false;
				case RemoveTerrain(point): applyToolAt(EditorTool.EraseTool, point);
				case PlaceTerrain(point): applyToolAt(EditorTool.PaintTool, point);
			};
			current = projection;
			if (current == null)
				return;
			if (edited)
				invalidatePreview();
		} else if (!holdingObject && previewPoint != null && tapped) {
			final tool = activeTool;
			if (applyToolAt(tool, previewPoint) && (tool == CatalogObjectTool || tool == TriggerZoneTool) && selectedObjectIndex() >= 0) {
				// Put the height controls beside the new thing while it is still selected.
				cardTab = ChangeTab;
				openCard(false);
			}
			current = projection;
			if (current == null)
				return;
			if (activeTool == tool)
				updatePreview(previewPoint, activeTool);
		}

		worldPrompt = buildPromptFor({
			tool: activeTool,
			targetAvailable: hover != null,
			targetSolid: hover != null && hover.solid,
			placementAvailable: hover != null && hover.placement != null,
			objectTarget: hoveredObject >= 0,
			objectHeld: objectGrabActive(objectGrab),
			heldPlacementAvailable: objectPreview != null,
			previewAllowed: previewAllowed
		});
		Raylib.DrawRectangle(left, top, width, height, CaxecraftPalette.sky());
		// The workbench is drawn later and covers all that falls below the world.
		Raylib.BeginMode3D(nativeCamera);
		Raylib.DrawCube(Vector3.fromFloat(current.width * 0.5, -0.04, current.depth * 0.5), c.Float32.fromFloat(current.width), c.Float32.fromFloat(0.08),
			c.Float32.fromFloat(current.depth), Color.rgba(26, 43, 50));
		final layerGridY = editLayerY + 0.002;
		for (x in 0...current.width + 1)
			Raylib.DrawLine3D(Vector3.fromFloat(x, layerGridY, 0.0), Vector3.fromFloat(x, layerGridY, current.depth), Color.rgba(78, 137, 143));
		for (z in 0...current.depth + 1)
			Raylib.DrawLine3D(Vector3.fromFloat(0.0, layerGridY, z), Vector3.fromFloat(current.width, layerGridY, z), Color.rgba(78, 137, 143));
		if (!terrainPresentation.draw(resources.terrainTexture, resources.terrainTextureReady, resources.adventureTerrainTexture,
			resources.adventureTerrainTextureReady, currentPose.x, currentPose.z))
			drawTerrainOverview(current);
		final selected = selectionGizmo;
		if (selected != null)
			Raylib.DrawCubeWires(Vector3.fromFloat(selected.x, selected.y, selected.z), c.Float32.fromFloat(selected.width + 0.06),
				c.Float32.fromFloat(selected.height + 0.06), c.Float32.fromFloat(selected.depth + 0.06), CaxecraftPalette.selection());
		final selectedObject = selectedObjectIndex();
		final sprites = resources.runtimeTextures.sprites;
		sprites.begin(nativeCamera);
		for (index in 0...objectGizmos.length)
			drawEditorObject(sprites, objectVisuals[index], objectGizmos[index], resources);
		sprites.draw(nativeCamera);
		for (index in 0...objectGizmos.length) {
			final gizmo = objectGizmos[index];
			final color = index == selectedObject || index == hoveredObject ? CaxecraftPalette.selection() : gizmoColor(gizmo.kind);
			final triggerAuthoringVisible = gizmo.kind == TriggerZoneGizmo && activeTool == TriggerZoneTool;
			if (triggerAuthoringVisible || index == selectedObject || index == hoveredObject)
				Raylib.DrawCubeWires(Vector3.fromFloat(gizmo.x, gizmo.y, gizmo.z), c.Float32.fromFloat(gizmo.width), c.Float32.fromFloat(gizmo.height),
					c.Float32.fromFloat(gizmo.depth), color);
			if (index == selectedObject || index == hoveredObject)
				Raylib.DrawCubeWires(Vector3.fromFloat(gizmo.x, gizmo.y, gizmo.z), c.Float32.fromFloat(gizmo.width + 0.10),
					c.Float32.fromFloat(gizmo.height + 0.10), c.Float32.fromFloat(gizmo.depth + 0.10), color);
		}
		if (objectPreview != null) {
			final preview = objectPreview;
			Raylib.DrawCubeWires(Vector3.fromFloat(preview.x, preview.y, preview.z), c.Float32.fromFloat(preview.width + 0.12),
				c.Float32.fromFloat(preview.height + 0.12), c.Float32.fromFloat(preview.depth + 0.12), Color.rgba(255, 214, 92));
		}
		if (previewPoint != null && hoveredObject < 0 && !selectedCell(previewPoint.x, previewPoint.y, previewPoint.z)) {
			final previewColor = previewAllowed ? Color.rgba(92, 240, 186) : Color.rgba(255, 104, 82);
			final previewSolid = paletteCodeAtWorld(current, previewPoint.x, previewPoint.y, previewPoint.z) != 0;
			// Blocks shows where the new block goes, and Dig shows the block that it takes.
			if (previewAllowed && (activeTool == PaintTool || (activeTool == EraseTool && previewSolid)))
				drawBlockBox(currentPose, previewPoint, activeTool == EraseTool);
			else
				drawCellOutline(previewPoint.x, previewPoint.y, previewPoint.z, previewSolid, previewColor, 1.08);
			if (!previewAllowed) {
				final markerY = previewSolid ? previewPoint.y + 1.02 : previewPoint.y + 0.08;
				Raylib.DrawLine3D(Vector3.fromFloat(previewPoint.x + 0.1, markerY, previewPoint.z + 0.1),
					Vector3.fromFloat(previewPoint.x + 0.9, markerY, previewPoint.z + 0.9), previewColor);
				Raylib.DrawLine3D(Vector3.fromFloat(previewPoint.x + 0.9, markerY, previewPoint.z + 0.1),
					Vector3.fromFloat(previewPoint.x + 0.1, markerY, previewPoint.z + 0.9), previewColor);
			}
		}
		Raylib.EndMode3D();
		if (reachable && byKeys)
			drawBuildCrosshair(left + Std.int(width / 2), top + Std.int(height / 2));
	}

	/** Mark the middle of the view, where Enter uses the chosen tool. */
	static function drawBuildCrosshair(centerX:Int, centerY:Int):Void {
		final shadow = Color.rgba(8, 20, 24);
		final light = CaxecraftPalette.hudText();
		Raylib.DrawLine(centerX - 8, centerY, centerX + 8, centerY, shadow);
		Raylib.DrawLine(centerX, centerY - 8, centerX, centerY + 8, shadow);
		Raylib.DrawLine(centerX - 6, centerY, centerX + 6, centerY, light);
		Raylib.DrawLine(centerX, centerY - 6, centerX, centerY + 6, light);
	}

	/**
	 * Draw a compact terrain fallback behind the selected edit grid.
	 *
	 * This path keeps incomplete and custom-size drafts editable when the gameplay
	 * renderer cannot represent their shape. It omits hidden caves. The selected
	 * grid and the exact Plan view still show hidden layers.
	 */
	static function drawTerrainOverview(world:EditorWorldProjection):Void {
		Rlgl.BeginSolidQuads();
		Rlgl.TexCoord(0.5, 0.5);
		for (patch in world.surfacePatches) {
			final top = patch.topY + 1.0;
			Rlgl.Color(terrainOverviewColor(patch.paletteCode));
			Rlgl.Normal(0.0, 1.0, 0.0);
			overviewVertex(patch.x, top, patch.z);
			overviewVertex(patch.x, top, patch.z + patch.depth);
			overviewVertex(patch.x + patch.width, top, patch.z + patch.depth);
			overviewVertex(patch.x + patch.width, top, patch.z);
		}
		Rlgl.EndQuads();
	}

	/** Submit one vertex after the current batch has selected its color. */
	static inline function overviewVertex(x:Float, y:Float, z:Float):Void
		Rlgl.Vertex(x, y, z);

	/** Give palette codes stable editor colors without knowing pack-owned IDs. */
	static function terrainOverviewColor(paletteCode:Int):Color {
		final family = paletteCode % 6;
		return switch family {
			case 0: Color.rgba(132, 157, 167);
			case 1: Color.rgba(108, 164, 103);
			case 2: Color.rgba(180, 153, 102);
			case 3: Color.rgba(102, 159, 174);
			case 4: Color.rgba(172, 174, 187);
			case _: Color.rgba(176, 119, 91);
		};
	}

	/** Give each closed object role one stable high-contrast editor color. */
	static function gizmoColor(kind:EditorObjectGizmoKind):Color
		return switch kind {
			case PlayerSpawnGizmo: Color.rgba(79, 224, 235);
			case CheckpointGizmo: Color.rgba(255, 214, 92);
			case ItemGizmo: Color.rgba(255, 244, 178);
			case EntityGizmo: Color.rgba(232, 83, 79);
			case NpcGizmo: Color.rgba(102, 224, 133);
			case PrefabGizmo: Color.rgba(194, 126, 72);
			case TriggerZoneGizmo: Color.rgba(210, 105, 230);
			case StatefulObjectGizmo: Color.rgba(255, 145, 55);
		};

	/**
	 * Draw a clear box round one block: a light line between two dark ones.
	 *
	 * One color alone disappears somewhere: light on sand, dark on dark stone. The
	 * lines are thin bars and not one-pixel lines, and they grow with the distance, so
	 * they keep about the same width on the screen. An existing block has its box
	 * outside. The box of a new block lies inside the empty cell, because the ground
	 * would hide its lower edge.
	 */
	static function drawBlockBox(eye:EditorCameraPose, point:VoxelPoint, outside:Bool):Void {
		final x = point.x + 0.5 - eye.x;
		final y = point.y + 0.5 - eye.y;
		final z = point.z + 0.5 - eye.z;
		final distance = Math.sqrt(x * x + y * y + z * z);
		final bar = distance < 5.0 ? 0.02 : distance * 0.004;
		final step = outside ? bar : -bar;
		drawBoxBars(point, 1.0 + step, bar, editorColor(EditorColor.Ink));
		drawBoxBars(point, 1.0 + step * 3.0, bar, editorColor(EditorColor.Cream));
		drawBoxBars(point, 1.0 + step * 5.0, bar, editorColor(EditorColor.Ink));
	}

	/** Draw the twelve edges of one box round a cell as thin bars. */
	static function drawBoxBars(point:VoxelPoint, size:Float, bar:Float, color:Color):Void {
		final half = size * 0.5;
		final long = c.Float32.fromFloat(size + bar);
		final thin = c.Float32.fromFloat(bar);
		for (corner in 0...4) {
			final a = corner % 2 == 0 ? -half : half;
			final b = corner < 2 ? -half : half;
			final x = point.x + 0.5;
			final y = point.y + 0.5;
			final z = point.z + 0.5;
			Raylib.DrawCube(Vector3.fromFloat(x, y + a, z + b), long, thin, thin, color);
			Raylib.DrawCube(Vector3.fromFloat(x + a, y, z + b), thin, long, thin, color);
			Raylib.DrawCube(Vector3.fromFloat(x + a, y + b, z), thin, thin, long, color);
		}
	}

	/** Draw one visible solid box or a shallow empty-cell cursor. */
	static function drawCellOutline(x:Int, y:Int, z:Int, solid:Bool, color:Color, scale:Float):Void {
		if (solid) {
			Raylib.DrawCubeWires(Vector3.fromFloat(x + 0.5, y + 0.5, z + 0.5), c.Float32.fromFloat(scale), c.Float32.fromFloat(scale),
				c.Float32.fromFloat(scale), color);
		} else {
			Raylib.DrawCubeWires(Vector3.fromFloat(x + 0.5, y + 0.04, z + 0.5), c.Float32.fromFloat(scale), c.Float32.fromFloat(0.08),
				c.Float32.fromFloat(scale), color);
		}
	}

	/** Convert two held keys into one closed negative/zero/positive axis. */
	static inline function axis(positive:Bool, negative:Bool):Float {
		if (positive == negative)
			return 0.0;
		return positive ? 1.0 : -1.0;
	}

	/** True when one displayed cell lies inside the session's current selection. */
	function selectedCell(x:Int, y:Int, z:Int):Bool {
		final current = selection;
		if (current == null)
			return false;
		return x >= current.origin.x
			&& y >= current.origin.y
			&& z >= current.origin.z
			&& x < current.origin.x + current.size.width
			&& y < current.origin.y + current.size.height
			&& z < current.origin.z + current.size.depth;
	}

	/**
	 * Apply one visual tool through the same typed session path used by history.
	 *
	 * The cached view changes only after `EditorSession` accepts the command.
	 * Rejected tools leave both draft and projection untouched and publish a
	 * visible invalid notice.
	 */
	function applyToolAt(tool:EditorTool, point:VoxelPoint):Bool {
		final current = session;
		final draft = presentationDraft;
		if (current == null || draft == null) {
			notice = Invalid;
			return false;
		}
		var paletteCode = 0;
		var needsPalette = false;
		switch tool {
			case PaintTool:
				needsPalette = true;
			case FillTool:
				needsPalette = true;
			case SelectTool:
			case EraseTool:
			case CheckpointTool | CatalogObjectTool | TriggerZoneTool:
		}
		if (needsPalette) {
			paletteCode = groundPaletteCode;
			if (paletteCode < 0) {
				notice = Invalid;
				return false;
			}
		}
		final toolResult = commandForTool(tool, point, toolContextFor(tool, draft, paletteCode));
		return switch toolResult {
			case ToolCommandRejected(error):
				notice = toolErrorNotice(error);
				false;
			case ToolSelectionReady(bounds):
				final selected = changeSelection(VoxelSelection(bounds));
				if (selected) {
					// The list stays, but a card gives its place back to the world.
					detailsOpen = false;
					cardFromList = false;
					invalidatePreview();
				}
				selected;
			case ToolCommandReady(value):
				switch current.mutate({baseRevision: current.revision(), mutation: Apply(value)}) {
					case MutationApplied(_, _, _, _, _, _):
						notice = Ready;
						refreshProjection(false, terrainRefreshForCommand(value));
						switch value {
							case PutObject(object): selectObject(object.id);
							case _:
						}
						true;
					case MutationUnchanged(_, _):
						invalidatePreview();
						notice = Ready;
						true;
					case MutationRejected(SecondCompanion(_), _):
						notice = OneCompanion;
						false;
					case MutationRejected(_, _):
						notice = Invalid;
						false;
				}
			case ToolBatchReady(commands, selectedObject):
				switch current.mutate({baseRevision: current.revision(), mutation: ApplyBatch(commands)}) {
					case MutationApplied(_, _, _, _, _, _):
						notice = Ready;
						refreshProjection(false, terrainRefreshForBatch(commands));
						selectObject(selectedObject);
						true;
					case MutationUnchanged(_, _):
						notice = Ready;
						true;
					case MutationRejected(_, _):
						notice = Invalid;
						false;
				}
		};
	}

	/** Select one localized creator hint while keeping all prose in the UI catalog. */
	function toolErrorNotice(error:EditorError):EditorNotice {
		return switch error {
			case MissingEditorObjectRecipe: InvalidReason(UiMessage.EditorToolNeedsAsset);
			case EditorTemplateNeedsAdjacentCell: InvalidReason(UiMessage.EditorToolNeedsAdjacentCell);
			case EditorEnemyWaveNeedsSpace: InvalidReason(UiMessage.EditorToolNeedsWaveSpace);
			case NoSelection: InvalidReason(UiMessage.EditorToolNeedsSelection);
			case _: Invalid;
		};
	}

	/**
	 * Rebuild presentation state after a session transition.
	 *
	 * The presentation query copies only values that this screen can draw or use
	 * for a command. It does not parse CAXEMAP or expose the session's mutable
	 * draft arrays. This method runs after New World, an accepted edit, undo, or
	 * redo, not from every frame.
	 */
	function refreshProjection(resetCamera:Bool = false, terrainRefresh:EditorTerrainRefreshRequest = RefreshAllTerrain):Void {
		final current = session;
		if (current == null) {
			terrainPresentation.clear();
			flowWorldPickMode = NoFlowWorldPick;
			presentationDraft = null;
			projection = null;
			planProjection = null;
			editLayerY = 0;
			objectGizmos = [];
			thingNames = [];
			objectVisuals = [];
			flowRuleCount = 0;
			flowRules = [];
			zoneRuleLinks = [];
			flowOverlaps = [];
			lostTalk = null;
			environment = null;
			camera = null;
			syncSelection(null);
			invalidatePreview();
			notice = Invalid;
			return;
		}
		#if caxecraft_pilot
		final refreshStarted = switch terrainRefresh {
			case KeepTerrain | RefreshTerrainVoxel(_, _): Raylib.GetTime();
			case RefreshAllTerrain: -1.0;
		};
		#end
		final previous = projection;
		var voxelProjectionPatched = false;
		var retainedPresentation = false;
		final draft:EditorPresentationSnapshot = switch terrainRefresh {
			case KeepTerrain:
				switch current.query(InspectPresentationDetails) {
					case PresentationDetailsObserved(_, value): presentationWithProjection(value, previous);
					case _: throw "editor returned the wrong presentation-details observation";
				}
			case RefreshTerrainVoxel(point, paletteCode):
				final cached = presentationDraft;
				voxelProjectionPatched = cached != null && previous != null && patchProjectedVoxel(previous, point, paletteCode);
				if (voxelProjectionPatched) {
					retainedPresentation = true;
					cached;
				} else switch current.query(InspectPresentation) {
					case PresentationObserved(_, complete): complete;
					case _: throw "editor returned the wrong presentation observation";
				}
			case RefreshAllTerrain:
				switch current.query(InspectPresentation) {
					case PresentationObserved(_, value): value;
					case _: throw "editor returned the wrong presentation observation";
				}
		};
		presentationDraft = draft;
		if (!retainedPresentation) {
			groundPaletteCode = normalizeBuildPaletteCode(draft.world.palette, groundPaletteCode,
				paletteCodeForBlock(draft.world.palette, contentRegistry.defaultEditorBlockId()));
			syncWorldName(draft.title);
			environment = draft.environment;
		}
		projection = draft.projection;
		final runtimeProjection = projection;
		#if caxecraft_pilot
		pilotTerrainPatchDirtyChunks = 0;
		pilotTerrainPatchFellBack = false;
		#end
		if (runtimeProjection == null)
			terrainPresentation.clear();
		else
			switch terrainRefresh {
				case KeepTerrain:
				case RefreshTerrainVoxel(point, _):
					final dirtyChunks = if (voxelProjectionPatched) terrainPresentation.refreshVoxel(draft.world, runtimeProjection, contentRegistry,
						point); else -1;
					if (dirtyChunks < 0) {
						terrainPresentation.refresh(draft.world, runtimeProjection, contentRegistry);
						#if caxecraft_pilot
						pilotTerrainPatchFellBack = true;
						#end
					} else {
						#if caxecraft_pilot
						pilotTerrainPatchDirtyChunks = dirtyChunks;
						#end
					}
				case RefreshAllTerrain:
					terrainPresentation.refresh(draft.world, runtimeProjection, contentRegistry);
			}
		planProjection = switch projection {
			case null:
				editLayerY = 0;
				null;
			case value:
				editLayerY = clampLayer(editLayerY, value.height);
				final retainedPlan = planProjection;
				switch terrainRefresh {
					case RefreshTerrainVoxel(point, paletteCode)
						if (retainedPresentation && retainedPlan != null && patchPlanVoxel(retainedPlan, point, paletteCode)):
						retainedPlan;
					case KeepTerrain | RefreshTerrainVoxel(_, _) | RefreshAllTerrain:
						projectFromWorld(value, editLayerY);
				}
		};
		if (!retainedPresentation) {
			objectGizmos = projectObjects(draft.objects);
			thingNames = editorThingNames([for (gizmo in objectGizmos) gizmo.id]);
			objectVisuals = [for (object in draft.objects) objectVisualFor(contentRegistry, object)];
			flowRuleCount = draft.flowRuleCount;
			flowRules = draft.flowRules;
			zoneRuleLinks = draft.zoneRuleLinks;
			flowOverlaps = draft.flowOverlaps;
			lostTalk = draft.lostTalk;
			syncSelection(current.selectedBounds());
		}
		invalidatePreview();
		final next = projection;
		if (next == null) {
			camera = null;
			notice = Invalid;
		} else if (resetCamera || camera == null || previous == null || previous.width != next.width || previous.height != next.height
			|| previous.depth != next.depth) {
			final previousCamera = camera;
			final mode = previousCamera == null ? EditorCameraMode.WalkCamera : cameraMode(previousCamera);
			final focus = cameraFocus(next);
			camera = focusCamera(next, mode, focus.target, focus.orbitDistance);
		} else if (!retainedPresentation) {
			final currentCamera = camera;
			if (currentCamera != null && cameraMode(currentCamera) == EditorCameraMode.OrbitCamera)
				camera = retargetOrbitCamera(currentCamera, cameraFocus(next).target);
		}
		#if caxecraft_pilot
		if (refreshStarted >= 0.0)
			switch terrainRefresh {
				case KeepTerrain:
					pilotKeepTerrainRefreshMicroseconds += Std.int((Raylib.GetTime() - refreshStarted) * 1000000.0);
					pilotKeepTerrainRefreshCount++;
				case RefreshTerrainVoxel(_, _):
					pilotVoxelRefreshMicroseconds += Std.int((Raylib.GetTime() - refreshStarted) * 1000000.0);
					pilotVoxelRefreshCount++;
				case RefreshAllTerrain:
			}
		#end
	}

	/** Cache one outer selection box so steady frames perform no per-cell work. */
	function syncSelection(value:Null<VoxelBounds>):Void {
		selection = value;
		selectionGizmo = value == null ? null : projectSelection(value);
		final before = selectedObjectGizmoIndex;
		selectedObjectGizmoIndex = if (value != null) -1; else {
			final current = session;
			if (current == null)
				-1;
			else
				switch current.selectionSnapshot() {
					case NodeSelection(ObjectNode(id)): objectIndex(id);
					case NoEditorSelection | VoxelSelection(_) | NodeSelection(_): -1;
				};
		};
		// Delete, Undo, and Redo can take away the object whose name is open.
		final named = objectNameTarget;
		if (named != null && (selectedObjectGizmoIndex < 0 || objectGizmos[selectedObjectGizmoIndex].id.text() != named.text()))
			forgetObjectName();
		// The open words of a card belong to the rules of the thing that was chosen.
		// The Text workspace can take the card away, or give its place another action.
		if (ruleWords != null && (shownWords() == null || (selectedObjectGizmoIndex != before && !otherRulesShow())))
			ruleWords = null;
		if (selectedObjectGizmoIndex != before)
			ruleChoice = null;
		final speaking = sentenceTarget;
		final kept = speaking == null || switch speaking.owner {
			case CharacterWords(character): selectedObjectGizmoIndex >= 0 && objectGizmos[selectedObjectGizmoIndex].id.text() == character.text();
			case RuleWords(_, _): ruleWords != null;
		};
		if (!kept) {
			forgetSentence();
			sentenceShown = 0;
			wordsCopied = false;
		}
		if (selectedObjectGizmoIndex != before) {
			rowBeforeLog = null;
			ruleRowShown = 0;
			ruleMark = null;
			if (selectedObjectGizmoIndex >= 0)
				listShown = selectedObjectGizmoIndex;
		}
		// The thing of an open card can go away. A card from the list goes back to it.
		if (value == null && selectedObjectGizmoIndex < 0 && detailsOpen) {
			detailsOpen = false;
			worldListOpen = cardFromList;
			otherRulesOpen = false;
			cardFromList = false;
		}
	}

	/** Combine copied non-terrain details with the retained world projection. */
	function presentationWithProjection(details:EditorPresentationDetails, retained:Null<EditorWorldProjection>):EditorPresentationSnapshot {
		return {
			id: details.id,
			title: details.title,
			environment: details.environment,
			world: details.world,
			projection: retained,
			objects: details.objects,
			ruleIds: details.ruleIds,
			dialogueIds: details.dialogueIds,
			flowRuleCount: details.flowRuleCount,
			flowRules: details.flowRules,
			zoneRuleLinks: details.zoneRuleLinks,
			flowOverlaps: details.flowOverlaps,
			lostTalk: details.lostTalk
		};
	}

	/**
		Copy an authored literal title into Raygui's temporary editing buffer.

		Message-backed titles keep their localization identity in the document.
		This first text field edits only literal titles; a later localization
		panel can resolve and edit message catalogs without replacing a message
		reference with whichever language happened to be displayed.
	**/
	function syncWorldName(title:ScenarioText):Void {
		final name = worldName;
		if (name == null)
			return;
		switch title {
			case Literal(value):
				name.replace(editorFieldText(value, NAME_FIELD_BYTES));
			case Message(_):
				name.clear();
		}
	}

	/** Return the text of the field, or the name from the level when it has no room there. */
	function shownWorldName(typed:String):String {
		final draft = presentationDraft;
		if (typed.length > 0 || draft == null)
			return typed;
		return switch draft.title {
			case Literal(value): value;
			case Message(_): typed;
		};
	}

	/** True for a name from the text catalog, and for one that has no room in the field. */
	function worldFieldIsEmptyFor(title:ScenarioText):Bool
		return switch title {
			case Literal(value): value.length > 0 && editorFieldText(value, NAME_FIELD_BYTES).length == 0;
			case Message(_): true;
		};

	/** Return the name of one thing as the card and the list show it. */
	function shownThingName(id:ScenarioId):String {
		final index = objectIndex(id);
		return index < 0 ? editorShownName(id) : thingNames[index];
	}

	/**
	 * Show the name of the chosen thing in its field.
	 *
	 * Text that is being typed or was refused stays. Another thing can take the number of
	 * this name away, so the name can change while the same thing is chosen.
	 */
	function syncObjectName(id:ScenarioId):Void {
		final name = objectName;
		if (name == null)
			return;
		final current = objectNameTarget;
		final shown = editorFieldText(shownThingName(id), NAME_FIELD_BYTES);
		if (current != null && current.text() == id.text() && (objectNameIsOpen() || name.text() == shown))
			return;
		objectNameTarget = id;
		objectNameRefused = false;
		name.setEditing(false);
		name.replace(shown);
	}

	#if caxecraft_pilot
	/** True when a fresh Build screen uses the direct surface-following mode. */
	public function pilotUsesWalkCamera():Bool {
		final current = camera;
		return current != null && cameraMode(current) == EditorCameraMode.WalkCamera;
	}

	/** Cycle through the production Camera control until Orbit owns the view. */
	public function applyPilotOrbitCamera():Bool {
		var attempts = 0;
		var current = camera;
		while (attempts < 3 && current != null && cameraMode(current) != EditorCameraMode.OrbitCamera) {
			cycleEditorCamera();
			attempts++;
			current = camera;
		}
		return current != null && cameraMode(current) == EditorCameraMode.OrbitCamera;
	}

	/**
	 * Commit one deterministic title through the production text-field path.
	 *
	 * The graphical pilot bypasses only operating-system keyboard delivery. It
	 * still writes the owned Raygui buffer and submits the same typed session
	 * command that an Enter key or outside click confirms.
	 */
	public function applyPilotWorldName(value:String):Bool {
		final name = worldName;
		if (name == null || !name.replace(value))
			return false;
		name.setEditing(false);
		return commitWorldName(name.text());
	}

	/**
	 * Exercise valid and invalid source through the production Text workspace.
	 *
	 * The pilot bypasses only operating-system key delivery. It selects real
	 * source rows, writes the owned Raygui line buffer, and uses the same Apply
	 * boundary as a creator. The valid title must publish once. The malformed
	 * closing record must then remain visible without changing playable state.
	 */
	public function applyPilotTextAuthoring():Bool {
		final current = session;
		final lineEditor = textLineEditor;
		if (current == null || lineEditor == null)
			return false;
		openTextWorkspace();
		var document = textDocument;
		if (document == null)
			return false;
		final completionLine = pilotTextLineStartingWith(document, "end-map");
		if (completionLine < 0)
			return false;
		selectTextLine(completionLine);
		if (!lineEditor.replace("  do spa"))
			return false;
		lineEditor.setEditing(false);
		applyTextNavigation(NavigationCommand.Right);
		if (document.lineAt(completionLine) != "  do spawn" || !resetTextWorkspace())
			return false;
		document = textDocument;
		if (document == null)
			return false;
		final objectLine = pilotTextLineStartingWith(document, "object ");
		if (objectLine < 0)
			return false;
		selectTextLine(objectLine);
		applyTextNavigation(NavigationCommand.Left);
		if (textWorkspaceOpen || selectedObjectIndex() < 0)
			return false;
		openTextWorkspace();
		document = textDocument;
		if (document == null)
			return false;
		final titleLine = pilotTextLineStartingWith(document, "title ");
		if (titleLine < 0)
			return false;
		selectTextLine(titleLine);
		if (!lineEditor.replace('title literal "Pilot text workspace"'))
			return false;
		lineEditor.setEditing(false);
		if (!commitTextLine() || !applyTextWorkspace())
			return false;
		final accepted = current.canonicalDraft();
		if (accepted.toString().indexOf('title literal "Pilot text workspace"') < 0)
			return false;

		document = textDocument;
		if (document == null)
			return false;
		final endLine = pilotTextLineStartingWith(document, "end-map");
		if (endLine < 0)
			return false;
		final beforeRevision = current.revision();
		final beforeIdentity = current.stateIdentity();
		selectTextLine(endLine);
		if (!lineEditor.replace("end-map broken"))
			return false;
		lineEditor.setEditing(false);
		if (!commitTextLine() || applyTextWorkspace())
			return false;
		return textWorkspaceOpen
			&& document.isDirty()
			&& document.lineAt(endLine) == "end-map broken"
			&& textNotice == TextInvalid
			&& textDiagnostics.length > 0
			&& current.canonicalDraft().compare(accepted) == 0
			&& current.revision() == beforeRevision
			&& current.stateIdentity() == beforeIdentity;
	}

	/** Find one canonical source row without duplicating CAXEMAP grammar rules. */
	static function pilotTextLineStartingWith(document:EditorTextDocument, prefix:String):Int {
		for (index in 0...document.lineCount()) {
			final line = document.lineAt(index);
			if (line != null && StringTools.startsWith(line, prefix))
				return index;
		}
		return -1;
	}

	/**
	 * Save as a child does, with typing that was not confirmed in each kind of field.
	 *
	 * Every part starts from a clean saved world and leaves one. A failed part
	 * prints its name, and the others still run.
	 */
	public function applyPilotSave():Bool {
		// The last picture of this pilot shows the card library, so keep it open.
		final openCards = flowCardLibraryTarget;
		flowCardLibraryTarget = NoFlowCardPanel;
		final selectedIndex = selectedObjectIndex();
		var passed = pilotSavePart("text with a mistake", pilotSavesAroundBrokenText());
		passed = pilotSavePart("text, then a world name", pilotSavesTextAndWorldName()) && passed;
		passed = pilotSavePart("object name", pilotSavesObjectName()) && passed;
		passed = pilotSavePart("rule name", pilotSavesRuleName()) && passed;
		passed = pilotSavePart("another object", pilotKeepsNameOfOtherObject()) && passed;
		passed = pilotSavePart("typed keys", pilotKeepsKeysInFields()) && passed;
		passed = pilotSavePart("hidden names", pilotFreesHiddenNames()) && passed;
		passed = pilotSavePart("long names", pilotKeepsLongNames()) && passed;
		passed = pilotSavePart("window closed over More", pilotAsksOverMore()) && passed;
		passed = pilotSavePart("focus after a question", pilotKeepsFocus()) && passed;
		flowCardLibraryTarget = openCards;
		if (selectedIndex >= 0)
			selectObject(objectGizmos[selectedIndex].id);
		focusedControl = EditorFocusTarget.Save;
		return passed;
	}

	/** Name one failed part, then return to an ordinary screen for the next one. */
	function pilotSavePart(name:String, passed:Bool):Bool {
		if (!passed)
			Sys.println('caxecraft: editor save pilot failed: $name');
		resetTextWorkspace();
		textWorkspaceOpen = false;
		flowDefinitionsOpen = false;
		cancelFlowDefinitionRename();
		keepEditing();
		return passed;
	}

	/** Replace the end of one source line without confirming it, as before a click on Close. */
	function pilotTypeTextLine(prefix:String, removed:Int, suffix:String):Bool {
		openTextWorkspace();
		final document = textDocument;
		final lineEditor = textLineEditor;
		if (!textWorkspaceOpen || document == null || lineEditor == null)
			return false;
		final index = pilotTextLineStartingWith(document, prefix);
		final line = document.lineAt(index);
		if (line == null)
			return false;
		selectTextLine(index);
		if (!lineEditor.replace(line.substr(0, line.length - removed) + suffix))
			return false;
		lineEditor.setEditing(true);
		return true;
	}

	/** Text with a mistake cannot close, and only the rest reaches the disk. */
	function pilotSavesAroundBrokenText():Bool {
		if (!requestSave() || !pilotTypeTextLine("end-map", 0, " broken"))
			return false;
		cancelEditorAction();
		openAssetBrowser();
		final document = textDocument;
		if (!textWorkspaceOpen || assetBrowserOpen || document == null || !document.isDirty() || textNotice != TextInvalid)
			return false;
		final staysOpen = switch saveAndLeave() {
			case StayInEditor: textWorkspaceOpen && document.isDirty();
			case LeaveEditor | StartTestPlay(_, _): false;
		};
		if (!staysOpen || textNotice != TextNotSaved || world.hasUnsavedChanges())
			return false;
		// Reset is the way out that the message names. It asks, and Escape keeps the text.
		requestTextReset();
		applyNavigation(NavigationCommand.Cancel);
		if (leavePromptOpen || !document.isDirty())
			return false;
		requestTextReset();
		if (!leavePromptOpen || !document.isDirty())
			return false;
		applyNavigation(NavigationCommand.Down);
		applyNavigation(NavigationCommand.Confirm);
		return textWorkspaceOpen && !isDirty() && closeTextWorkspace() && !textWorkspaceOpen;
	}

	/** Valid text is applied at Close, so a name typed later cannot replace it. */
	function pilotSavesTextAndWorldName():Bool {
		final current = session;
		final name = worldName;
		if (current == null || name == null || !name.replace("Typed first"))
			return false;
		name.setEditing(true);
		// Opening the text applies the open name, so the text already holds it.
		if (!pilotTypeTextLine("  sun ", 1, "1") || name.isEditing() || current.canonicalDraft().toString().indexOf('"Typed first"') < 0)
			return false;
		final document = textDocument;
		final sun = document == null ? null : document.lineAt(textSelectedLine);
		if (sun == null || !closeTextWorkspace() || !name.replace("Typed at last"))
			return false;
		name.setEditing(true);
		if (!requestSave() || isDirty() || name.text() != "Typed at last")
			return false;
		final saved = current.canonicalDraft().toString();
		return saved.indexOf('title literal "Typed at last"') >= 0 && saved.indexOf(sun.substr(0, sun.length - 1) + "1\n") >= 0;
	}

	/** A refused object name stays visible and stops every Save until it is repaired. */
	function pilotSavesObjectName():Bool {
		final name = objectName;
		if (name == null || !applyPilotSelectFirstObject())
			return false;
		final before = objectGizmos[0].id;
		syncObjectName(before);
		if (!name.replace("wrong name!"))
			return false;
		name.setEditing(true);
		if (requestSave() || requestSave() || name.text() != "wrong name!")
			return false;
		final named = switch notice {
			case InvalidReason(UiMessage.EditorObjectNameRefused): true;
			case _: false;
		};
		if (!named || !name.replace("Mended wheel 2"))
			return false;
		name.setEditing(true);
		// A name with spaces is an ID in the level, and the field still shows the name.
		if (!requestSave() || objectIndex(new ScenarioId("mended-wheel.n2")) < 0 || name.text() != "Mended wheel 2")
			return false;
		if (!name.replace(before.text()))
			return false;
		name.setEditing(true);
		return requestSave() && objectIndex(before) >= 0;
	}

	/** Selecting another object applies a typed name first, and a refused name stops it. */
	function pilotKeepsNameOfOtherObject():Bool {
		final name = objectName;
		if (name == null || objectGizmos.length < 2)
			return false;
		final before = objectGizmos[0].id;
		final other = objectGizmos[1].id;
		selectObject(before);
		syncObjectName(before);
		if (!name.replace("wrong name!"))
			return false;
		name.setEditing(true);
		selectObject(other);
		detailsOpen = false;
		// The next Save shows the field again, although More Details was closed.
		if (selectedObjectIndex() != objectIndex(before) || requestSave() || !detailsOpen || name.text() != "wrong name!")
			return false;
		if (!name.replace("typed.name"))
			return false;
		name.setEditing(true);
		selectObject(other);
		if (objectIndex(new ScenarioId("typed.name")) < 0 || selectedObjectIndex() != objectIndex(other))
			return false;
		selectObject(new ScenarioId("typed.name"));
		syncObjectName(new ScenarioId("typed.name"));
		if (!name.replace(before.text()))
			return false;
		name.setEditing(true);
		return requestSave() && objectIndex(before) >= 0;
	}

	/** A key that means "confirm" elsewhere stays with the text in every field. */
	function pilotKeepsKeysInFields():Bool {
		final draft = currentDraftScenario();
		final current = session;
		final rule = flowDefinitionName;
		if (draft == null || current == null || rule == null || draft.flow.variables.length == 0 || !applyPilotSelectFirstObject())
			return false;
		syncObjectName(objectGizmos[0].id);
		final revision = current.revision();
		var passed = pilotFieldKeepsKeys(worldName, "typed world") && pilotFieldKeepsKeys(objectName, "typed.object");
		openAssetBrowser();
		passed = pilotFieldKeepsKeys(assetSearch, "typed search", false) && passed;
		closeAssetBrowser();
		openTextWorkspace();
		passed = pilotFieldKeepsKeys(textLineEditor, "typed line", false) && passed;
		resetTextWorkspace();
		textWorkspaceOpen = false;
		openFlowDefinitions();
		final target = VariableDefinitionRename(draft.flow.variables[0].id);
		beginFlowDefinitionRename(target);
		passed = pilotFieldKeepsKeys(rule, "typed.rule") && passed;
		// A mouse press outside the field ends typing. Cancel must still discard the name.
		beginFlowDefinitionRename(target);
		if (!rule.replace("typed.rule"))
			return false;
		rule.setEditing(false);
		applyFlowDefinitionPanelAction(finishedNameAction(target, rule.text(), false));
		applyFlowDefinitionPanelAction(CancelFlowDefinitionRename);
		return passed && pilotCoveredFieldsKeepNoKeys() && current.revision() == revision;
	}

	/** A field behind a panel or behind the leave question gets no keys. */
	function pilotCoveredFieldsKeepNoKeys():Bool {
		final world = worldName;
		if (world == null)
			return false;
		flowDefinitionsOpen = false;
		world.setEditing(true);
		environmentPanelOpen = true;
		final panel = navigationForKey(KeyboardKey.Space) == NavigationCommand.Confirm;
		environmentPanelOpen = false;
		leavePromptOpen = true;
		final question = navigationForKey(KeyboardKey.Space) == NavigationCommand.Confirm;
		leavePromptOpen = false;
		world.setEditing(false);
		return panel && question;
	}

	/** Change the saved world a little, so that leaving has something to lose. */
	function pilotUnsavedName():Bool {
		final name = worldName;
		if (name == null || !requestSave() || !name.replace(name.text() == "Typed once" ? "Typed twice" : "Typed once"))
			return false;
		name.setEditing(true);
		return commitOpenNames() && isDirty();
	}

	/** Closing the window while More is open shows the question, and More takes no click through. */
	function pilotAsksOverMore():Bool {
		final layout = editorLayout(Raylib.GetScreenWidth(), Raylib.GetScreenHeight());
		final x = Std.int(layout.world.width / 2);
		final y = layout.strip.y - 20;
		if (!pilotUnsavedName() || !worldOwns(layout, x, y))
			return false;
		focusedControl = EditorFocusTarget.More;
		applyNavigation(NavigationCommand.Confirm);
		if (!morePanelOpen || worldOwns(layout, x, y))
			return false;
		if (mayCloseGame() || morePanelOpen || openPanel() != LeaveQuestion || focusedControl != EditorFocusTarget.KeepEditing)
			return false;
		applyNavigation(NavigationCommand.Cancel);
		return openPanel() == NoPanel && focusedControl == EditorFocusTarget.More && isDirty() && requestSave();
	}

	/** After "Keep building" and after Save, the next Enter does not ask or save again. */
	function pilotKeepsFocus():Bool {
		if (!pilotUnsavedName())
			return false;
		focusedControl = EditorFocusTarget.Back;
		applyNavigation(NavigationCommand.Confirm);
		if (!leavePromptOpen)
			return false;
		applyNavigation(NavigationCommand.Confirm);
		if (leavePromptOpen || focusedControl != controlOfTool(activeTool))
			return false;
		focusedControl = EditorFocusTarget.CatalogObjectTool;
		return requestSave() && focusedControl == EditorFocusTarget.CatalogObjectTool;
	}

	/**
	 * Press Enter on the world name.
	 *
	 * The name must still be closed now, so that raygui never sees the same key. The
	 * next real frame opens it; `applyPilotSeeNameOpen` checks that one frame later.
	 */
	public function applyPilotEnterName():Bool {
		final name = worldName;
		focusedControl = EditorFocusTarget.WorldName;
		applyNavigation(NavigationCommand.Confirm);
		focusedControl = initialFocus();
		return name != null && !name.isEditing();
	}

	/** Prove that the frame after `applyPilotEnterName` opened the name, then close it unchanged. */
	public function applyPilotSeeNameOpen():Bool {
		final name = worldName;
		final opened = name != null && name.isEditing();
		if (name != null)
			name.setEditing(false);
		return opened;
	}

	/**
	 * A name that is too long for its field never becomes the name of another thing.
	 *
	 * Only a level file can hold such names, so the pilot writes them past the fields.
	 */
	function pilotKeepsLongNames():Bool {
		final current = session;
		final thing = objectName;
		final world = worldName;
		final draft = currentDraftScenario();
		if (current == null || thing == null || world == null || draft == null || objectGizmos.length < 2)
			return false;
		final first = objectGizmos[0].id;
		final other = objectGizmos[1].id;
		final long = "castle";
		var text = long;
		while (text.length < NAME_FIELD_BYTES)
			text += "-" + long;
		final longId = new ScenarioId(text);
		final edits = [RenameObject(first, longId), SetTitle(ScenarioText.Literal(text))];
		for (edit in edits)
			switch current.mutate({baseRevision: current.revision(), mutation: Apply(edit)}) {
				case MutationApplied(_, _, _, _, _, _):
				case _:
					return false;
			}
		refreshProjection(false, KeepTerrain);
		syncWorldName(ScenarioText.Literal(text));
		selectObject(other);
		syncObjectName(other);
		selectObject(longId);
		syncObjectName(longId);
		final revision = current.revision();
		thing.setEditing(true);
		world.setEditing(true);
		// Each field is empty and finishing it changes nothing.
		var passed = thing.text() == "" && world.text() == "" && commitOpenNames() && current.revision() == revision;
		passed = objectIndex(longId) >= 0 && objectIndex(other) >= 0 && passed;
		// A new name still replaces the long one.
		passed = thing.replace("Short again") && passed;
		thing.setEditing(true);
		passed = commitOpenNames() && objectIndex(new ScenarioId("short-again")) >= 0 && passed;
		undo();
		undo();
		undo();
		return objectIndex(first) >= 0 && passed;
	}

	/** An object that goes away, or a field that is not drawn, leaves no open name behind. */
	function pilotFreesHiddenNames():Bool {
		final name = objectName;
		if (name == null || objectGizmos.length < 2 || !applyPilotSelectFirstObject())
			return false;
		final before = objectGizmos[0].id;
		final other = objectGizmos[1].id;
		duplicateSelectedObject();
		if (!pilotRefuseSelectedName())
			return false;
		// Undo leaves a refused name in its field. After Escape it removes the copy.
		final copies = objectGizmos.length;
		undo();
		if (objectGizmos.length != copies || !objectNameRefused || name.text() != "wrong name!")
			return false;
		restoreObjectName();
		undo();
		if (objectGizmos.length != copies - 1)
			return false;
		if (!pilotSelectsAndSaves(other))
			return false;
		// Delete does the same.
		selectObject(before);
		duplicateSelectedObject();
		if (!pilotRefuseSelectedName())
			return false;
		deleteSelectedObject();
		if (!pilotSelectsAndSaves(other))
			return false;
		// Redo removes an object that was open again after an Undo.
		selectObject(before);
		duplicateSelectedObject();
		final copy = objectGizmos[selectedObjectIndex()].id;
		deleteSelectedObject();
		undo();
		selectObject(copy);
		if (!pilotRefuseSelectedName())
			return false;
		redo();
		if (!objectNameRefused)
			return false;
		restoreObjectName();
		redo();
		if (objectIndex(copy) >= 0 || !pilotSelectsAndSaves(other))
			return false;
		selectObject(before);
		syncObjectName(before);
		setActiveTool(EditorTool.SelectTool);
		detailsOpen = true;
		if (!name.replace("typed.name"))
			return false;
		name.setEditing(true);
		finishHiddenText();
		if (!name.isEditing())
			return false;
		detailsOpen = false;
		finishHiddenText();
		final applied = objectIndex(new ScenarioId("typed.name"));
		if (name.isEditing() || applied < 0 || selectedObjectIndex() != applied || !name.replace("wrong name!"))
			return false;
		name.setEditing(true);
		finishHiddenText();
		// A refused name brings its field back.
		if (platePage() != CardPage || name.text() != "wrong name!" || !name.replace(before.text()))
			return false;
		return requestSave() && objectIndex(before) >= 0 && !objectNameRefused;
	}

	/** Type a name that cannot be accepted, and try to save it. */
	function pilotRefuseSelectedName():Bool {
		final name = objectName;
		final index = selectedObjectIndex();
		if (name == null || index < 0)
			return false;
		syncObjectName(objectGizmos[index].id);
		if (!name.replace("wrong name!"))
			return false;
		name.setEditing(true);
		return !requestSave() && objectNameRefused;
	}

	/** Select one object while its field is hidden. This must work, and so must Save. */
	function pilotSelectsAndSaves(id:ScenarioId):Bool {
		selectObject(id);
		detailsOpen = false;
		return selectedObjectIndex() == objectIndex(id) && requestSave();
	}

	/** Press the keys that work elsewhere in one field, then leave it with Escape. */
	function pilotFieldKeepsKeys(field:Null<GuiTextBoxState>, value:String, escapeRestores:Bool = true):Bool {
		if (field == null || !field.replace(value))
			return false;
		field.setEditing(true);
		final keeps = navigationForKey(KeyboardKey.Space) == NavigationCommand.None && field.isEditing() && field.text() == value;
		final escapes = navigationForKey(KeyboardKey.Escape) == NavigationCommand.None && !field.isEditing();
		return keeps && escapes && (!escapeRestores || flowDefinitionsOpen || field.text() != value);
	}

	/** A half-typed rule name opens the leave question, and is saved when repaired. */
	function pilotSavesRuleName():Bool {
		final draft = currentDraftScenario();
		final name = flowDefinitionName;
		if (draft == null || name == null || draft.flow.variables.length == 0)
			return false;
		final before = draft.flow.variables[0].id;
		openFlowDefinitions();
		beginFlowDefinitionRename(VariableDefinitionRename(before));
		if (!name.replace("mi regla"))
			return false;
		final asked = switch requestLeave() {
			case StayInEditor: leavePromptOpen;
			case LeaveEditor | StartTestPlay(_, _): false;
		};
		applyFlowDefinitionPanelAction(CloseFlowDefinitionPanel);
		if (!asked || !flowDefinitionsOpen || requestSave() || name.text() != "mi regla")
			return false;
		final named = switch notice {
			case InvalidReason(UiMessage.EditorRuleNameRefused): true;
			case _: false;
		};
		if (!named || !name.replace("repaired.rule") || !requestSave())
			return false;
		final saved = currentDraftScenario();
		if (saved != null)
			for (variable in saved.flow.variables)
				if (variable.id.text() == "repaired.rule")
					return !isDirty();
		return false;
	}

	/**
	 * Select a layer and prove that this presentation action changed no draft state.
	 *
	 * The native pilot uses this narrow seam instead of synthesizing a mouse
	 * click. It still runs the production layer-selection path and checks the
	 * canonical document, revision, undo/redo depth, and dirty state on both sides.
	 */
	public function applyPilotLayer(layerY:Int):Bool {
		final current = session;
		if (current == null)
			return false;
		final beforeRevision = current.revision();
		final beforeIdentity = current.stateIdentity();
		final beforeCanonical = current.canonicalDraft();
		final beforeUndoDepth = current.undoDepth();
		final beforeRedoDepth = current.redoDepth();
		final beforeDirty = isDirty();
		return selectEditLayer(layerY)
			&& editLayerY == layerY
			&& current.revision() == beforeRevision
			&& current.stateIdentity() == beforeIdentity
			&& current.canonicalDraft().compare(beforeCanonical) == 0
			&& current.undoDepth() == beforeUndoDepth
			&& current.redoDepth() == beforeRedoDepth
			&& isDirty() == beforeDirty;
	}

	/**
	 * Submit one deterministic pilot gesture through the production tool path.
	 *
	 * The graphical runner bypasses only operating-system pointer delivery. It
	 * still exercises command translation, revision checking, `EditorSession`
	 * history, cache refresh, and the real renderer. Ordinary builds omit this
	 * method.
	 */
	public function applyPilotTool(tool:EditorTool, point:VoxelPoint):Bool
		return applyToolAt(tool, point);

	/** Return the exact chunk invalidation count from the last pilot voxel edit. */
	public inline function pilotPatchDirtyChunks():Int
		return pilotTerrainPatchDirtyChunks;

	/** True when the last pilot voxel edit could not use the incremental path. */
	public inline function pilotPatchFellBack():Bool
		return pilotTerrainPatchFellBack;

	/** Return total retained-terrain presentation time for this pilot run. */
	public inline function pilotKeepTerrainMicroseconds():Int
		return pilotKeepTerrainRefreshMicroseconds;

	/** Return the number of retained-terrain refreshes measured by this pilot. */
	public inline function pilotKeepTerrainCount():Int
		return pilotKeepTerrainRefreshCount;

	/** Return total one-voxel presentation time for this pilot run. */
	public inline function pilotVoxelMicroseconds():Int
		return pilotVoxelRefreshMicroseconds;

	/** Return the number of one-voxel refreshes measured by this pilot. */
	public inline function pilotVoxelCount():Int
		return pilotVoxelRefreshCount;

	/** Return total object undo and redo time for this pilot run. */
	public inline function pilotHistoryMicroseconds():Int
		return pilotHistoryRoundTripMicroseconds;

	/** Return total one-voxel terrain undo and redo time for this pilot run. */
	public inline function pilotTerrainHistoryMicroseconds():Int
		return pilotTerrainHistoryRoundTripMicroseconds;

	/** Undo and redo the newest voxel edit, then prove its canonical state returned. */
	public function applyPilotTerrainHistoryRoundTrip():Bool {
		final current = session;
		if (current == null || current.undoDepth() <= 0)
			return false;
		final beforeCanonical = current.canonicalDraft();
		final beforeUndoDepth = current.undoDepth();
		final beforeRedoDepth = current.redoDepth();
		final started = Raylib.GetTime();
		undo();
		redo();
		pilotTerrainHistoryRoundTripMicroseconds += Std.int((Raylib.GetTime() - started) * 1000000.0);
		return current.canonicalDraft().compare(beforeCanonical) == 0
			&& current.undoDepth() == beforeUndoDepth
			&& current.redoDepth() == beforeRedoDepth;
	}

	/** Tap both history buttons. Check the intermediate edit too, so two missed taps cannot pass. */
	public function applyPilotHistoryRoundTrip():Bool {
		final current = session;
		if (current == null || current.undoDepth() <= 0)
			return false;
		final beforeCanonical = current.canonicalDraft();
		final beforeUndoDepth = current.undoDepth();
		final beforeRedoDepth = current.redoDepth();
		final started = Raylib.GetTime();
		final layout = editorLayout(Raylib.GetScreenWidth(), Raylib.GetScreenHeight());
		if (!pilotTapHistory(layout, layout.undo, EditorFocusTarget.Undo)
			|| current.undoDepth() != beforeUndoDepth - 1
			|| current.redoDepth() != beforeRedoDepth + 1
			|| current.canonicalDraft().compare(beforeCanonical) == 0)
			return false;
		if (!pilotTapHistory(layout, layout.redo, EditorFocusTarget.Redo))
			return false;
		pilotHistoryRoundTripMicroseconds += Std.int((Raylib.GetTime() - started) * 1000000.0);
		return current.canonicalDraft().compare(beforeCanonical) == 0
			&& current.undoDepth() == beforeUndoDepth
			&& current.redoDepth() == beforeRedoDepth;
	}

	/** Use the same hit test and command dispatch as a mouse release on the workbench. */
	function pilotTapHistory(layout:EditorLayout, button:HudRectangle, expected:EditorFocusTarget):Bool {
		pilotTap(button, layout);
		final target = pressedControl(layout, Raylib.GetScreenWidth(), Raylib.GetScreenHeight());
		if (target == null || target != expected)
			return false;
		usePressedControl(target);
		return true;
	}

	/** Place through the direct secondary action, then select the new terrain. */
	public function applyPilotPaintFirstAir():Bool {
		final current = projection;
		if (current == null)
			return false;
		for (z in 0...current.depth)
			for (x in 0...current.width) {
				final y = surfaceTopAt(current, x, z) + 1;
				if (y >= 0 && y < current.height && paletteCodeAtWorld(current, x, y, z) == 0) {
					final point:VoxelPoint = {x: x, y: y, z: z};
					final hit:EditorWorldHit = {
						point: point,
						placement: point,
						distance: 0.0,
						solid: false
					};
					return switch terrainAction(EditorTool.PaintTool, true, false, hit) {
						case PlaceTerrain(target): applyToolAt(EditorTool.PaintTool, target) && applyToolAt(EditorTool.SelectTool, target);
						case NoTerrainAction | RemoveTerrain(_): false;
					};
				}
			}
		return false;
	}

	/** Open and search the browser while leaving its real modal visible to the pilot. */
	public function applyPilotCatalogSearch():Bool {
		final search = assetSearch;
		// The picture before this step shows text with a mistake, which cannot close.
		if (projection == null || search == null || !resetTextWorkspace())
			return false;
		search.clear();
		assetQuery = "";
		openAssetBrowser();
		setAssetCategory(EditorAssetCategory.TerrainAssets);
		for (_ in 0...4)
			applyNavigation(NavigationCommand.Right);
		if (assetCategory != EditorAssetCategory.MechanismAssets)
			return false;
		final unfiltered = visibleAssetEntries();
		if (unfiltered.length == 0)
			return false;
		final fullLabel = unfiltered[0].labelEn;
		final queryLength = fullLabel.length < 3 ? fullLabel.length : 3;
		if (queryLength == 0 || !search.replace(fullLabel.substr(0, queryLength)))
			return false;
		assetQuery = search.text();
		refreshVisibleAssets(true);
		final visible = visibleAssetEntries();
		if (visible.length == 0)
			return false;
		assetSelection = 0;
		return assetBrowserOpen && search.text().length == queryLength;
	}

	/** Choose the searched pilot row, then place its recipe on authored terrain. */
	public function applyPilotCatalogObject():Bool {
		final current = projection;
		if (current == null || !assetBrowserOpen)
			return false;
		final visible = visibleAssetEntries();
		if (assetSelection < 0 || assetSelection >= visible.length)
			return false;
		chooseAsset(visible[assetSelection]);
		if (assetBrowserOpen
			|| focusedControl != EditorFocusTarget.CatalogObjectTool
			|| activeRecipeFor(EditorTool.CatalogObjectTool) == null)
			return false;
		return pilotPlacesChosenAsset();
	}

	/** Put the chosen catalog thing on the first ground that takes it. */
	function pilotPlacesChosenAsset():Bool
		return pilotPlacesThing(EditorTool.CatalogObjectTool);

	/** Use one tool on the first ground that takes its thing. */
	function pilotPlacesThing(tool:EditorTool):Bool {
		final current = projection;
		if (current == null)
			return false;
		var z = current.depth - 1;
		while (z >= 0) {
			var x = current.width - 1;
			while (x >= 0) {
				final y = surfaceTopAt(current, x, z) + 1;
				if (y >= 0 && y < current.height) {
					// Use the Build ray and tool selection. Supplying the height directly
					// would let a buried area pass even when a real click put it in dirt.
					final hit = pickWorld(current, {x: x + 0.5, y: current.height + 0.5, z: z + 0.5}, {x: 0.0, y: -1.0, z: 0.0}, 0, current.height + 1.0);
					final point = buildToolTarget(tool, hit);
					if (point == null || point.y != y)
						return false;
					if (applyToolAt(tool, point))
						return true;
				}
				x--;
			}
			z--;
		}
		return false;
	}

	/** Select the first authored object so a rendered review can inspect its real controls. */
	public function applyPilotSelectFirstObject():Bool {
		if (objectGizmos.length == 0)
			return false;
		selectObject(objectGizmos[0].id);
		return selectedObjectIndex() == 0;
	}

	/**
	 * Go through the list and the card with real taps on their buttons.
	 *
	 * The pilot moves only the mouse. The places of the buttons, the answers to a tap,
	 * and the page after it are the ones of the ordinary editor. The end of a tap on a
	 * name must not press a button of the card; see `editorPictureChanged`.
	 */
	public function applyPilotWorldListClicks():Bool {
		final last = objectGizmos.length - 1;
		final focused = focusedControl;
		final layout = editorLayout(1280, 720);
		if (last < 1)
			return false;
		for (index in [last, 0]) {
			closePlate();
			toggleWorldList();
			if (platePage() != ListPage || !pilotTapsName(layout, index) || !pilotNameTapRests(layout))
				return false;
			// X goes back to the list, and the list shows the name of this thing.
			pilotTap(editorCardPlaces(layout).close, layout);
			final list = editorListPlaces(layout, listRowCount(), listShown);
			if (platePage() != ListPage || index < list.first || index >= list.first + list.names.length)
				return false;
			pilotTap(list.close, layout);
			if (platePage() != NoPage || selectedObjectIndex() != index)
				return false;
		}
		final rulesPassed = pilotSeesLastRuleRow(layout) && pilotKeepsTypedCardName(layout);
		closePlate();
		cardTab = ChangeTab;
		// Another tool closes the plate.
		selectObject(objectGizmos[0].id);
		toggleCard();
		final opened = platePage() == CardPage;
		setActiveTool(EditorTool.PaintTool);
		final closed = platePage() == NoPage;
		setActiveTool(EditorTool.SelectTool);
		focusedControl = focused;
		pointer = initialEditorPointer();
		return rulesPassed && opened && closed && platePage() == NoPage;
	}

	/**
	 * Write what a character says, as a child does, and take every step back.
	 *
	 * The pilot fills the field itself, because it cannot press keys of the system. The
	 * buttons get real taps. At the end the world is the same as before.
	 */
	public function applyPilotCharacterWords():Bool {
		final current = session;
		if (current == null)
			return false;
		final layout = editorLayout(1280, 720);
		final focused = focusedControl;
		final before = current.canonicalDraft();
		var character:Null<ScenarioId> = null;
		var silent:Null<ScenarioId> = null;
		for (gizmo in objectGizmos)
			if (gizmo.kind == NpcGizmo)
				character = character == null ? gizmo.id : character;
			else
				silent = silent == null ? gizmo.id : silent;
		if (character == null || silent == null)
			return false;
		closePlate();
		cardTab = SayTab;
		selectObject(silent);
		final hidden = shownCardTab() == ChangeTab;
		final failed = !hidden ? "a silent thing" : !pilotOpensWords(character,
			layout) ? "the tab" : !pilotKeepsTypedWords(character,
				layout) ? "typed words" : !pilotAddsSentence(character,
				layout) ? "one more sentence" : !pilotKeepsRefusedWords(character,
				layout) ? "refused words" : !pilotRenamesSpeaker(character,
				layout) ? "a new name" : !pilotUsesOtherRules(character,
				layout) ? "the other rules" : !pilotMakesNewRule(character,
				layout) ? "a new rule" : !pilotSavesObjectRules(layout) ? "saved item or enemy rule" : "";
		if (failed.length > 0)
			Sys.println('caxecraft: the Say pilot failed at $failed');
		closePlate();
		cardTab = ChangeTab;
		focusedControl = focused;
		pointer = initialEditorPointer();
		return failed.length == 0 && current.canonicalDraft().compare(before) == 0 && requestSave();
	}

	/** Open the card of a character with a tap on its Say tab. */
	function pilotOpensWords(character:ScenarioId, layout:EditorLayout):Bool {
		selectObject(character);
		openCard(false);
		for (entry in editorCardTabs(layout, speakerWords() != null))
			if (entry.tab == SayTab)
				pilotTap(entry.place, layout);
		syncSentence();
		return platePage() == CardPage && shownCardTab() == SayTab && sentenceTarget != null;
	}

	/** Put words into the field of the Say side and leave it open. */
	function pilotTypesWords(words:String):Bool {
		final field = sentence;
		syncSentence();
		if (field == null || !field.replace(words))
			return false;
		field.setEditing(true);
		return openField() == SentenceField;
	}

	/** True when a character says exactly this at one position, read from the saved form of the level. */
	function pilotSays(position:Int, expected:String):Bool {
		final words = speakerWords();
		return words != null && position < words.length && words[position] == expected;
	}

	/** X, Undo, another tab, another thing, and Save all keep a half-typed sentence. */
	function pilotKeepsTypedWords(character:ScenarioId, layout:EditorLayout):Bool {
		final typed = "¿Dónde está el niño? “Aquí” \\ ñ";
		final draft = currentDraftScenario();
		final words = speakerWords();
		if (words == null || draft == null)
			return false;
		final old = words[0];
		final other = scenarioLocale(shownLocale == LocaleCursor.Locale0 ? LocaleCursor.Locale1 : LocaleCursor.Locale0);
		final translated = characterWords(character, other, draft);
		if (!pilotTypesWords(typed))
			return false;
		pilotTap(editorCardPlaces(layout).close, layout);
		if (platePage() != NoPage || !pilotSays(0, typed) || !pilotOpensWords(character, layout))
			return false;
		final changed = currentDraftScenario();
		final kept = changed == null ? null : characterWords(character, other, changed);
		if (translated == null || kept == null || kept.join("|") != translated.join("|"))
			return false;
		undo();
		if (!pilotSays(0, old) || !pilotTypesWords(typed))
			return false;
		// Undo first makes the typed words a step and takes back only this step.
		undo();
		if (!pilotSays(0, old))
			return false;
		redo();
		if (!pilotSays(0, typed))
			return false;
		undo();
		if (!pilotTypesWords(typed) || !requestSave() || !pilotSays(0, typed))
			return false;
		undo();
		// Escape drops the typed words. An empty field gives the old ones back.
		if (!pilotTypesWords(typed))
			return false;
		applyFieldKey(SentenceField, KeyboardKey.Escape);
		if (sentenceIsOpen() || !pilotSays(0, old) || !pilotTypesWords("  "))
			return false;
		for (entry in editorCardTabs(layout, true))
			if (entry.tab == ChangeTab)
				pilotTap(entry.place, layout);
		return shownCardTab() == ChangeTab && !sentenceIsOpen() && pilotSays(0, old) && pilotOpensWords(character, layout);
	}

	/** Add a sentence, leave it, take it away again, and undo all of it. */
	function pilotAddsSentence(character:ScenarioId, layout:EditorLayout):Bool {
		final field = sentence;
		final words = speakerWords();
		if (field == null || words == null)
			return false;
		final count = words.length;
		sentenceShown = 0;
		if (!pilotTypesWords("One"))
			return false;
		// No sentence comes before the first one, so a turn of the wheel does not end the typing.
		turnSentence(-1, false);
		if (sentenceShown != 0 || !field.isEditing() || field.text() != "One")
			return false;
		final places = editorSayPlaces(layout, wordsNeedNote());
		pilotTap(places.add, layout);
		startWaitingField();
		// The typed words are one step, and the new sentence waits for its words.
		if (!pilotSays(0, "One") || sentenceShown != 1 || !field.isEditing() || field.text().length != 0)
			return false;
		if (!field.replace("Two"))
			return false;
		pilotTap(places.previous, layout);
		if (sentenceShown != 0 || !pilotSays(1, "Two") || field.text() != "One")
			return false;
		pilotTap(places.next, layout);
		pilotTap(places.remove, layout);
		final fewer = speakerWords();
		if (fewer == null || fewer.length != count)
			return false;
		// Undo shows the sentence that comes back.
		sentenceShown = 0;
		undo();
		if (sentenceShown != 1 || !pilotSays(1, "Two"))
			return false;
		for (_ in 0...3)
			undo();
		final after = speakerWords();
		return after != null && after.join("|") == words.join("|") && pilotOpensWords(character, layout);
	}

	/**
	 * A refused sentence stops X, Undo, Delete, a copy, another tab, and Save. It stays in its field.
	 *
	 * The world takes every sentence that a player can type today. So the pilot points the
	 * field at a sentence that does not exist, and the world must refuse that.
	 */
	function pilotKeepsRefusedWords(character:ScenarioId, layout:EditorLayout):Bool {
		final current = session;
		final target = sentenceTarget;
		final field = sentence;
		if (current == null || target == null || field == null || !pilotTypesWords("Keep me"))
			return false;
		sentenceTarget = {
			owner: target.owner,
			locale: target.locale,
			index: ScenarioLimits.MAX_DIALOGUE_LINES,
			text: target.text,
			editable: true
		};
		final revision = current.revision();
		pilotTap(editorCardPlaces(layout).close, layout);
		var kept = platePage() == CardPage && sentenceRefused && field.text() == "Keep me";
		undo();
		deleteSelectedObject();
		duplicateSelectedObject();
		kept = kept && current.revision() == revision && field.text() == "Keep me";
		for (entry in editorCardTabs(layout, true))
			if (entry.tab == RulesTab)
				pilotTap(entry.place, layout);
		kept = kept && shownCardTab() == SayTab && !requestSave();
		setActiveTool(EditorTool.PaintTool);
		kept = kept && activeTool == EditorTool.SelectTool && field.text() == "Keep me" && notice.match(WordsRefused);
		// Escape goes on with a real sentence, which the pilot has to name again.
		sentenceShown = 0;
		restoreSentence();
		return kept && !sentenceIsOpen() && current.revision() == revision && pilotOpensWords(character, layout);
	}

	/** Leave a typed name and a typed sentence together. Both are kept, one step for each. */
	function pilotRenamesSpeaker(character:ScenarioId, layout:EditorLayout):Bool {
		final named = new ScenarioId("typed.speaker");
		syncObjectName(character);
		if (!pilotTypesCardName(character, named))
			return false;
		final field = sentence;
		if (field == null || !field.replace("My new name"))
			return false;
		field.setEditing(true);
		pilotTap(editorCardPlaces(layout).close, layout);
		if (platePage() != NoPage || selectedObjectIndex() != objectIndex(named) || !pilotSays(0, "My new name"))
			return false;
		undo();
		undo();
		return objectIndex(character) >= 0 && selectedObjectIndex() == objectIndex(character);
	}

	/**
	 * Find a rule whose thing is gone, write words for its card, and give it a new thing.
	 *
	 * The rule shows the same words as the character. The change must stay with the rule.
	 * After the new choice, the screen goes with the rule to its thing. The caller compares
	 * the world with the one before.
	 */
	function pilotUsesOtherRules(character:ScenarioId, layout:EditorLayout):Bool {
		final current = session;
		final object = presentationObject(character);
		final words = object == null ? null : switch object.placement {
			case Npc(_, dialogue, _): dialogue;
			case _: null;
		};
		final said = speakerWords();
		if (current == null || object == null || words == null || said == null)
			return false;
		final count = otherRuleCount();
		final rule = new ScenarioId("pilot.other-rule");
		switch current.mutate({
			baseRevision: current.revision(),
			mutation: Apply(PutRule({
				id: rule,
				priority: 0,
				repeat: Once,
				event: Interact(new ScenarioId("pilot.gone")),
				predicate: Always,
				actions: [ShowDialogue(words)]
			}))
		}) {
			case MutationApplied(_, _, _, _, _, _):
				refreshProjection(false, KeepTerrain);
			case MutationUnchanged(_, _) | MutationRejected(_, _):
				return false;
		}
		closePlate();
		toggleWorldList();
		listShown = objectGizmos.length;
		final list = editorListPlaces(layout, listRowCount(), listShown);
		pilotTap(list.names[list.names.length - 1], layout);
		if (otherRuleCount() != count + 1 || platePage() != OtherRulesPage)
			return false;
		if (!pilotTapsRuleCard(layout, rule, 1) || !pilotTapsRuleButton(layout, ChangeWords) || !wordsShow() || !wordsNeedNote())
			return false;
		if (!pilotTypesWords("Only this rule"))
			return false;
		pilotTap(editorBackToRule(layout), layout);
		final own = wordsAt(RuleWords(rule, 0));
		final ownWords = own == null ? null : own.words;
		if (ruleWords != null || platePage() != OtherRulesPage || ownWords == null || ownWords[0] != "Only this rule")
			return false;
		final kept = wordsAt(CharacterWords(character));
		final keptWords = kept == null ? null : kept.words;
		if (keptWords == null || keptWords.join("|") != said.join("|"))
			return false;
		undo();
		if (!pilotTapsRuleCard(layout, rule, 0) || !pilotTapsRuleButton(layout, ChooseTarget) || !flowWorldPickActive())
			return false;
		// The rule leaves this page, and the card of its new thing opens.
		if (!applyFlowObjectPick(object)
			|| platePage() != CardPage
			|| selectedObjectIndex() != objectIndex(character)
			|| otherRuleCount() != count)
			return false;
		pilotTap(editorCardPlaces(layout).close, layout);
		if (platePage() != ListPage)
			return false;
		undo();
		undo();
		return otherRuleCount() == count && currentFlowRule(rule) == null;
	}

	/**
	 * Make a rule with taps alone, and take it back.
	 *
	 * The character talks already, so its button leads to that rule. A new door has two
	 * beginnings. Save keeps an unfinished choice open. Back cancels it.
	 */
	function pilotMakesNewRule(character:ScenarioId, layout:EditorLayout):Bool {
		final current = session;
		if (current == null)
			return false;
		selectObject(character);
		showRules();
		final before = current.canonicalDraft();
		if (!pilotTapsNewRule(layout) || openChoice() != null || ruleMark == null || current.canonicalDraft().compare(before) != 0)
			return false;
		final door = new ScenarioId("pilot.new-rule-door");
		switch current.mutate({
			baseRevision: current.revision(),
			mutation: Apply(PutObject({
				id: door,
				tags: [],
				placement: TriggerZone({origin: {x: 0, y: 0, z: 0}, size: {width: 1, height: 1, depth: 1}})
			}))
		}) {
			case MutationApplied(_, _, _, _, _, _):
				refreshProjection(false, KeepTerrain);
			case MutationUnchanged(_, _) | MutationRejected(_, _):
				return false;
		}
		selectObject(door);
		showRules();
		final empty = current.canonicalDraft();
		if (!pilotTapsNewRule(layout) || openChoice() == null || !pilotTapsOption(layout, 0))
			return false;
		pilotTap(editorBackToRule(layout), layout);
		if (openChoice() != null || current.canonicalDraft().compare(empty) != 0)
			return false;
		if (!pilotTapsNewRule(layout)
			|| openChoice() == null
			|| requestSave()
			|| openChoice() == null
			|| !notice.match(RuleHint(SayFinishRule))
			|| current.canonicalDraft().compare(empty) != 0)
			return false;
		pilotTap(editorBackToRule(layout), layout);
		for (way in ["Play", "Redo", "Undo"]) {
			if (!pilotTapsNewRule(layout) || openChoice() == null)
				return false;
			final passed = switch way {
				case "Play": requestTestPlay().match(StartTestPlay(_, _));
				case "Redo":
					redo();
					true;
				case _:
					undo();
					true;
			};
			if (!passed || ruleChoice != null) {
				Sys.println('caxecraft: an open question of a new rule stays after $way');
				return false;
			}
		}
		// Undo also took the door away.
		redo();
		selectObject(door);
		showRules();
		if (current.canonicalDraft().compare(empty) != 0)
			return false;
		if (!pilotTapsNewRule(layout) || !pilotTapsOption(layout, 0) || !pilotTapsOption(layout, 0))
			return false;
		final made = openWordsRule();
		if (made == null || !wordsShow() || !pilotTypesWords("Welcome") || !requestSave() || isDirty())
			return false;
		pilotTap(editorBackToRule(layout), layout);
		final own = wordsAt(RuleWords(made.id, 0));
		if (ruleWords != null || own == null || own.words.join("|") != "Welcome")
			return false;
		askWhatElse(door, made.id);
		final choice = openChoice();
		if (choice == null || !pilotTapsOption(layout, choice.options.length - 1) || !flowCardLibraryOpen())
			return false;
		flowCardLibraryTarget = NoFlowCardPanel;
		// One step for the typed words, one for the rule, and one for the door.
		for (_ in 0...3)
			undo();
		return objectIndex(door) < 0 && current.canonicalDraft().compare(before) == 0;
	}

	/**
	 * Save directly from the sentence field for a pickup and an enemy. Read
	 * the actual pilot file again, then return to the original object's card.
	 * Undo both steps so this observation leaves the next test its own draft.
	 */
	function pilotSavesObjectRules(layout:EditorLayout):Bool {
		final current = session;
		final draft = currentDraftScenario();
		if (current == null || draft == null)
			return false;
		final before = current.canonicalDraft();
		var item = false;
		var enemy = false;
		for (object in draft.objects) {
			switch object.placement {
				case Item(_, _, _) if (!item):
					item = true;
				case Entity(type, _) if (!enemy && !contentRegistry.isCompanion(type)):
					enemy = true;
				case _:
					continue;
			}
			selectObject(object.id);
			showRules();
			if (!pilotTapsNewRule(layout) || (openChoice() != null && !pilotTapsOption(layout, 0)))
				return false;
			final made = openWordsRule();
			if (made == null
				|| !wordsShow()
				|| !pilotTypesWords("Saved words")
				|| !requestSave()
				|| isDirty()
				|| !world.savedDraftMatches(contentRegistry))
				return false;
			pilotTap(editorBackToRule(layout), layout);
			closePlate();
			selectObject(object.id);
			showRules();
			final words = wordsAt(RuleWords(made.id, 0));
			if (words == null || words.words.join("|") != "Saved words" || !pilotTapsRuleRow(layout, made.id, true))
				return false;
			undo();
			undo();
			if (current.canonicalDraft().compare(before) != 0)
				return false;
		}
		return item && enemy;
	}

	/** Tap the button for a new rule. */
	function pilotTapsNewRule(layout:EditorLayout):Bool {
		final rows = shownRuleRows();
		for (row in 0...rows.length)
			switch rows[row] {
				case NewRuleRow:
					return pilotTapsRow(layout, row);
				case _:
			}
		return false;
	}

	/** Tap one entry of the open choices. */
	function pilotTapsOption(layout:EditorLayout, option:Int):Bool {
		final rows = shownRuleRows();
		for (row in 0...rows.length)
			switch rows[row] {
				case ChoiceRow(index) if (index == option):
					return pilotTapsRow(layout, row);
				case _:
			}
		return false;
	}

	/** Turn to one row of the rules and tap it. */
	function pilotTapsRow(layout:EditorLayout, row:Int):Bool {
		ruleRowShown = row;
		final place = pilotRuleRowPlace(layout);
		if (place == null)
			return false;
		pilotTap(place, layout);
		return true;
	}

	/** Turn the list to one name and tap it. The card of that thing must open. */
	function pilotTapsName(layout:EditorLayout, index:Int):Bool {
		for (_ in 0...objectGizmos.length) {
			final list = editorListPlaces(layout, listRowCount(), listShown);
			final next = list.next;
			if (index >= list.first && index < list.first + list.names.length) {
				pilotTap(list.names[index - list.first], layout);
				return selectedObjectIndex() == index && platePage() == CardPage;
			}
			if (next == null)
				return false;
			pilotTap(next, layout);
		}
		return false;
	}

	/**
	 * Place a thing, then leave a half-typed name with X and with Undo.
	 *
	 * Both keep the name, and Undo and Redo of a rename keep the card open. The new thing
	 * is the last one in the editor, but a saved draft sorts it to another place.
	 */
	function pilotKeepsTypedCardName(layout:EditorLayout):Bool {
		final name = objectName;
		if (name == null)
			return false;
		final count = objectGizmos.length;
		if (!pilotPlacesThing(EditorTool.TriggerZoneTool) || objectGizmos.length != count + 1)
			return false;
		final before = objectGizmos[count].id;
		final typed = new ScenarioId("typed.card");
		closePlate();
		toggleWorldList();
		if (!pilotTapsName(layout, count) || !pilotTypesCardName(before, typed) || !commitOpenObjectName())
			return false;
		if (platePage() != CardPage || selectedObjectIndex() != objectIndex(typed) || !pilotTypesCardName(typed, before))
			return false;
		pilotTap(editorCardPlaces(layout).close, layout);
		if (platePage() != ListPage || objectIndex(before) < 0)
			return false;
		// Undo first makes the typed name a step and takes back only this step.
		if (!pilotTapsName(layout, objectIndex(before)) || !pilotTypesCardName(before, typed))
			return false;
		undo();
		final undone = objectIndex(before) >= 0 && selectedObjectIndex() == objectIndex(before) && platePage() == CardPage;
		redo();
		final kept = objectIndex(typed) >= 0 && selectedObjectIndex() == objectIndex(typed) && platePage() == CardPage;
		// Take back all three names and the new thing.
		for (_ in 0...4)
			undo();
		return undone && kept && objectGizmos.length == count && objectIndex(before) < 0;
	}

	/** Type a new name on the open card and leave the field open. */
	function pilotTypesCardName(from:ScenarioId, to:ScenarioId):Bool {
		final name = objectName;
		if (name == null)
			return false;
		syncObjectName(from);
		final typed = name.replace(to.text());
		name.setEditing(true);
		return typed;
	}

	/** Open the Rules side of a trigger and turn it until the last row of its rules shows. */
	function pilotSeesLastRuleRow(layout:EditorLayout):Bool {
		for (index in 0...objectGizmos.length)
			if (objectGizmos[index].kind == TriggerZoneGizmo) {
				selectObject(objectGizmos[index].id);
				openCard(false);
				final card = editorCardPlaces(layout);
				for (entry in editorCardTabs(layout, speakerWords() != null))
					if (entry.tab == RulesTab)
						pilotTap(entry.place, layout);
				final rows = ruleRowsOf(objectGizmos[index]);
				final parts = editorRowParts(rows, layout);
				for (_ in 1...parts.length)
					pilotTap(card.next, layout);
				if (cardTab != RulesTab || rows.length == 0 || editorPartOfRow(parts, ruleRowShown) != parts.length - 1)
					return false;
				// The log belongs to the world. It must not extend or edit this zone.
				final savedTrace = flowTrace;
				final beforeLog = ruleRowShown;
				flowTrace = {rows: [SourceTrace("timer", null)], truncated: false};
				if (shownRuleRows().length != rows.length)
					return false;
				pilotTap(editorRuleRoom(layout).bar, layout);
				if (rowBeforeLog == null || !shownRuleRows()[0].match(TraceHeadingRow))
					return false;
				pilotTap(editorRuleRoom(layout).bar, layout);
				flowTrace = savedTrace;
				if (rowBeforeLog != null || ruleRowShown != beforeLog)
					return false;
				// X ends only the waiting for a thing, and another tool ends it too.
				beginZoneConnection(objectGizmos[index].id);
				pilotTap(card.close, layout);
				if (flowWorldPickActive() || platePage() != CardPage)
					return false;
				beginZoneConnection(objectGizmos[index].id);
				setActiveTool(EditorTool.EraseTool);
				final ended = !flowWorldPickActive() && platePage() == NoPage;
				setActiveTool(EditorTool.SelectTool);
				return ended;
			}
		return false;
	}

	/** Press and release the mouse in the middle of one button. */
	function pilotTap(place:HudRectangle, layout:EditorLayout):Void {
		pointer = initialEditorPointer();
		for (down in [true, false])
			pointer = nextEditorPointer(pointer, {
				kind: MousePointer,
				x: place.x + Std.int(place.width / 2),
				y: place.y + Std.int(place.height / 2),
				down: down,
				secondDown: false,
				otherFinger: false,
				longPressWorks: false,
				seconds: 0.016
			}, layout.slack);
		usePlateTap(layout);
	}

	/** Say if a tap that opened a card is used up, and if the next quick press also does nothing. */
	function pilotNameTapRests(layout:EditorLayout):Bool {
		final used = !nativeWidgetsMayPress(pointer, layout.details);
		readPointer(layout);
		return used && pointer.rest > 0.0;
	}

	/**
	 * Place a companion, copy it, and take both steps back.
	 *
	 * A player has one companion, so the copy is refused, Ivvy says why, and the world
	 * stays as it was. A world that already has a companion only gets the copy.
	 */
	public function applyPilotSecondCompanion():Bool {
		final current = session;
		if (current == null)
			return false;
		final before = current.canonicalDraft();
		var companion:Null<ScenarioId> = null;
		for (index in 0...objectGizmos.length)
			switch objectVisuals[index] {
				case CompanionVisual(_):
					companion = objectGizmos[index].id;
				case _:
			}
		final placed = companion == null;
		if (companion == null) {
			final chosen = selectedObjectAsset;
			for (entry in assetEntries)
				switch entry.use {
					case PlaceObjectAsset(recipe):
						switch recipe.kind {
							case EditorEnemy(entityType) if (contentRegistry.isCompanion(entityType)):
								selectedObjectAsset = entry;
							case _:
						}
					case PaintTerrainAsset(_):
				}
			if (pilotPlacesChosenAsset() && selectedObjectIndex() >= 0)
				switch objectVisuals[selectedObjectIndex()] {
					case CompanionVisual(_):
						companion = objectGizmos[selectedObjectIndex()].id;
					case _:
				}
			selectedObjectAsset = chosen;
		}
		final friend = companion;
		if (friend == null)
			return false;
		selectObject(friend);
		final revision = current.revision();
		duplicateSelectedObject();
		final refused = switch notice {
			case OneCompanion: current.revision() == revision;
			case _: false;
		};
		if (placed)
			undo();
		return refused && current.canonicalDraft().compare(before) == 0;
	}

	/** Select the first validated actor visual for the Orbit screenshot. */
	public function applyPilotSelectFirstActor():Bool {
		for (index in 0...objectVisuals.length)
			switch objectVisuals[index] {
				case ActorVisual(_, _, _):
					setActiveTool(SelectTool);
					selectObject(objectGizmos[index].id);
					return selectedObjectIndex() == index;
				case PlayerSpawnVisual | CheckpointVisual | ItemVisual(_, _) | StatefulObjectVisual(_, _) | CompanionVisual(_) | TriggerVolumeVisual |
					FallbackObjectVisual:
			}
		return false;
	}

	/**
	 * Place, turn, copy, and delete the selected actor through Build actions.
	 *
	 * The pilot bypasses only operating-system key delivery. Pointer ownership,
	 * Select mode, camera-relative direction, revisioned commands, projection
	 * refresh, and the Orbit target use the same path as interactive input.
	 */
	public function applyPilotDirectObjectEdits():Bool {
		setActiveTool(SelectTool);
		var currentCamera = camera;
		var selected = selectedObjectIndex();
		if (currentCamera == null || selected < 0)
			return false;
		var aimed = -1;
		for (index in 0...objectGizmos.length)
			if (aimed < 0 && index != selected)
				switch objectVisuals[index] {
					case ActorVisual(_, _, _):
						aimed = index;
					case PlayerSpawnVisual | CheckpointVisual | ItemVisual(_, _) | StatefulObjectVisual(_, _) | CompanionVisual(_) | TriggerVolumeVisual |
						FallbackObjectVisual:
				}
		if (aimed < 0)
			return false;
		updateObjectGrab(objectGizmos[selected].id, objectGizmos[aimed].id, true);
		selected = selectedObjectIndex();
		if (selected != aimed || !objectGrabActive(objectGrab))
			return false;
		final source = objectGizmos[selected];
		final target:VoxelPoint = {x: source.origin.x + 1, y: source.origin.y, z: source.origin.z};
		if (!moveObject(source.id, objectPlacementDelta(source, target)))
			return false;
		objectGrab = NoObjectGrab;
		currentCamera = camera;
		selected = selectedObjectIndex();
		if (currentCamera == null || selected < 0)
			return false;
		final pose = cameraPose(currentCamera);
		if (!applyBuildObjectAction(objectAction({
			worldHasKeys: workspaceView == BuildView,
			selectToolActive: activeTool == SelectTool,
			objectSelected: true,
			objectCanTurn: objectCanTurn(selected),
			upPressed: false,
			rightPressed: false,
			downPressed: false,
			leftPressed: false,
			turnPressed: true,
			lookX: pose.lookX,
			lookZ: pose.lookZ
		})))
			return false;
		final editedId = source.id;
		final beforeDuplicate = objectGizmos.length;
		duplicateSelectedObject();
		final duplicateIndex = selectedObjectIndex();
		if (objectGizmos.length != beforeDuplicate + 1 || duplicateIndex < 0 || objectGizmos[duplicateIndex].id.text() == editedId.text())
			return false;
		deleteSelectedObject();
		if (objectGizmos.length != beforeDuplicate || selectedObjectIndex() >= 0)
			return false;
		selectObject(editedId);
		return selectedObjectIndex() >= 0;
	}

	/**
		Exercise native trigger and WHEN/IF/DO authoring through production commands.

		The pilot selects real projected objects and bypasses only operating-system
		pointer delivery. Resize, connect, typed world pick, card edits, copy cleanup,
		validation, history, canonical save, and Test Play keep their ordinary owners.
	**/
	public function applyPilotFlowAuthoring():Bool {
		var triggerIndex = -1;
		var actorIndex = -1;
		for (index in 0...objectGizmos.length)
			switch objectVisuals[index] {
				case TriggerVolumeVisual if (triggerIndex < 0):
					triggerIndex = index;
				case ActorVisual(_, _, _) if (actorIndex < 0):
					actorIndex = index;
				case _:
			}
		if (triggerIndex < 0 || actorIndex < 0)
			return false;
		final zone = objectGizmos[triggerIndex];
		final actor = objectGizmos[actorIndex];
		final draft = presentationDraft;
		if (draft == null)
			return false;
		var actorObject:Null<ScenarioObject> = null;
		for (object in draft.objects)
			if (object.id.text() == actor.id.text())
				actorObject = object;
		if (actorObject == null)
			return false;
		final connected = nextZoneConnectionRuleId(zone.id, draft.ruleIds);

		selectObject(zone.id);
		resizeSelectedTrigger({
			width: Std.int(zone.width) + 1,
			height: Std.int(zone.height),
			depth: Std.int(zone.depth)
		});
		beginZoneConnection(zone.id);
		if (!applyFlowObjectPick(actorObject))
			return false;
		final current = session;
		if (current == null)
			return false;
		final supportCounter = new ScenarioId('editor.counter.${connected.text()}');
		final supportSequence = new ScenarioId('editor.sequence.${connected.text()}');
		switch current.mutate({
			baseRevision: current.revision(),
			mutation: ApplyBatch([
				PutFlowVariable({id: supportCounter, scope: Map, initial: Counter(0)}),
				PutFlowSequence({id: supportSequence, parameters: [], actions: []}),
				PutFlowSequence({id: new ScenarioId(supportSequence.text() + ".alternate"), parameters: [], actions: []})
			])
		}) {
			case MutationApplied(_, _, _, _, _, _):
				refreshProjection(false, KeepTerrain);
			case MutationUnchanged(_, _) | MutationRejected(_, _):
				return false;
		}
		final authoredDraft = currentDraftScenario();
		if (authoredDraft == null)
			return false;
		final event = pilotEventCard(authoredDraft, "leave-zone");
		final predicate = pilotPredicateCard(authoredDraft, EnterZone(zone.id), "all");
		final contentAction = pilotActionCard(authoredDraft, connected, "give-item", false);
		final delayedAction = pilotActionCard(authoredDraft, connected, "schedule", false);
		final nestedAction = pilotActionCard(authoredDraft, connected, "choose", false);
		if (event == null || predicate == null || contentAction == null || delayedAction == null || nestedAction == null)
			return false;
		if (!commitFlowEdit(zone.id, connected, ReplaceWhen(event))
			|| !commitFlowEdit(zone.id, connected, ReplaceIf(predicate))
			|| !commitFlowEdit(zone.id, connected, ReplaceDo(0, contentAction))
			|| !commitFlowEdit(zone.id, connected, InsertDo(1, delayedAction))
			|| !commitFlowEdit(zone.id, connected, InsertDo(2, nestedAction))
			|| !commitFlowEdit(zone.id, connected, InsertDo(3, Spawn(actor.id)))
			|| !commitFlowEdit(zone.id, connected, MoveDo(3, 0)))
			return false;

		final beforeObjects = objectGizmos.length;
		final beforeRules = flowRuleCount;
		var copiedRuleCount = 0;
		for (rule in flowRules)
			if (flowRuleReferencesObject(rule, zone.id))
				copiedRuleCount++;
		if (copiedRuleCount < 1)
			return false;
		duplicateSelectedObject();
		if (objectGizmos.length != beforeObjects + 1 || flowRuleCount != beforeRules + copiedRuleCount)
			return false;
		if (!pilotCopiedAreaPicker(current))
			return false;
		deleteSelectedObject();
		if (objectGizmos.length != beforeObjects || flowRuleCount != beforeRules)
			return false;
		selectObject(zone.id);
		var authoredNestedCards = -1;
		for (rule in flowRules)
			if (rule.ruleId.text() == connected.text())
				authoredNestedCards = rule.nestedCards.length;
		final navigationDraft = currentDraftScenario();
		if (navigationDraft == null)
			return false;
		final actionChoices = actionCardChoices(navigationDraft, connected, flowContentChoices, false);
		var replacementIndex = -1;
		for (index in 0...actionChoices.length)
			switch actionChoices[index] {
				case ReadyActionChoice(descriptor, _) if (descriptor.id.text() == "despawn"):
					replacementIndex = index;
				case _:
			}
		if (replacementIndex < 0)
			return false;
		final beforeNavigation = current.canonicalDraft();
		openFlowCardPanel(DoFlowCardPanel(zone.id, connected, 3));
		final saved = flowCardWindow.current;
		if (saved < 0 || flowCardWindow.focus != saved || !actionChoices[saved].match(ReadyActionChoice(_, ChooseSeeded(_, _))))
			return false;
		applyNavigation(NavigationCommand.Confirm);
		if (flowCardLibraryOpen() || current.canonicalDraft().compare(beforeNavigation) != 0)
			return false;
		// The same choice is legal on the rule but disabled inside its first branch.
		// Confirm must leave the picker open. Cancel must leave no edit in history.
		final beforeBlockedChoice = current.revision();
		openFlowCardPanel(NestedDoFlowCardPanel(zone.id, connected, 3, 0, 0));
		final child = flowCardWindow.current;
		if (child < 0 || child == saved || flowCardWindow.focus != child || flowCardWindow.caption.length == 0)
			return false;
		flowCardWindow.pointTo(saved);
		applyNavigation(NavigationCommand.Confirm);
		if (!flowCardLibraryOpen() || flowCardWindow.current != child || flowCardWindow.focus != saved)
			return false;
		applyNavigation(NavigationCommand.Cancel);
		if (flowCardLibraryOpen() || current.revision() != beforeBlockedChoice || current.canonicalDraft().compare(beforeNavigation) != 0)
			return false;
		openFlowCardPanel(DoFlowCardPanel(zone.id, connected, 3));
		flowCardWindow.pointTo(replacementIndex);
		applyNavigation(NavigationCommand.Confirm);
		if (flowCardLibraryOpen() || current.canonicalDraft().compare(beforeNavigation) == 0)
			return false;
		undo();
		if (current.canonicalDraft().compare(beforeNavigation) != 0)
			return false;
		final restoredDraft = currentDraftScenario();
		if (restoredDraft == null)
			return false;
		openFlowCardPanel(DoFlowCardPanel(zone.id, connected, 3));
		final cardChoiceCount = flowCardPanelChoiceCount(flowCardLibraryTarget, restoredDraft, flowContentChoices);
		if (flowCardWindow.focus != saved)
			return false;
		flowCardWindow.pointTo(0);
		applyNavigation(NavigationCommand.Up);
		if (cardChoiceCount < 2 || flowCardWindow.focus != cardChoiceCount - 1)
			return false;
		applyNavigation(NavigationCommand.Down);
		if (flowCardWindow.focus != 0)
			return false;
		flowCardLibraryTarget = NoFlowCardPanel;
		// The scheduled action is third after moving Spawn to the front. Its
		// second reference chooses a sequence from the map document.
		beginFlowDocumentPick(zone.id, connected, DoCardAddress(2), 1, SequenceFlowReference);
		final documentChoiceCount = flowDocumentPanelChoiceCount(flowDocumentPickMode, restoredDraft);
		if (flowDocumentWindow.current < 0 || flowDocumentWindow.focus != flowDocumentWindow.current)
			return false;
		flowDocumentWindow.pointTo(0);
		applyNavigation(NavigationCommand.Up);
		if (documentChoiceCount < 2 || flowDocumentWindow.focus != documentChoiceCount - 1)
			return false;
		applyNavigation(NavigationCommand.Down);
		if (flowDocumentWindow.focus != 0)
			return false;
		applyNavigation(NavigationCommand.Up);
		applyNavigation(NavigationCommand.Confirm);
		if (flowDocumentPickerOpen() || current.canonicalDraft().compare(beforeNavigation) == 0)
			return false;
		undo();
		if (current.canonicalDraft().compare(beforeNavigation) != 0)
			return false;
		openFlowDefinitions();
		final beforeDefinition = current.canonicalDraft();
		applyNavigation(NavigationCommand.Confirm);
		if (!flowDefinitionsOpen || current.canonicalDraft().compare(beforeDefinition) == 0)
			return false;
		final definitionDraft = currentDraftScenario();
		if (definitionDraft == null)
			return false;
		final definitionRows = flowDefinitionRows(definitionDraft, flowContentChoices.states);
		var sequenceRow = -1;
		for (index in 0...definitionRows.length)
			switch definitionRows[index] {
				case AddSequenceActionRow(_, sequence) if (sequence.id.text() == supportSequence.text()):
					sequenceRow = index;
				case _:
			}
		if (sequenceRow < 0)
			return false;
		flowDefinitionSelection = sequenceRow;
		applyNavigation(NavigationCommand.Confirm);
		if (!flowCardLibraryOpen())
			return false;
		final sequenceChoices = actionCardChoices(definitionDraft, supportSequence, flowContentChoices, false, supportSequence);
		var sequenceAction = -1;
		for (index in 0...sequenceChoices.length)
			switch sequenceChoices[index] {
				case ReadyActionChoice(descriptor, _) if (descriptor.id.text() == "set-counter"):
					sequenceAction = index;
				case _:
			}
		if (sequenceAction < 0)
			return false;
		flowCardWindow.pointTo(sequenceAction);
		applyNavigation(NavigationCommand.Confirm);
		if (flowCardLibraryOpen() || !flowDefinitionsOpen)
			return false;
		final variableRenameDraft = currentDraftScenario();
		if (variableRenameDraft == null)
			return false;
		final variableRenameRows = flowDefinitionRows(variableRenameDraft, flowContentChoices.states);
		var variableRenameRow = -1;
		for (index in 0...variableRenameRows.length)
			switch variableRenameRows[index] {
				case VariableDefinitionRow(_, variable) if (variable.id.text() == supportCounter.text()):
					variableRenameRow = index;
				case _:
			}
		if (variableRenameRow < 0)
			return false;
		flowDefinitionSelection = variableRenameRow;
		applyNavigation(NavigationCommand.Confirm);
		final definitionName = flowDefinitionName;
		final renamedCounter = new ScenarioId(supportCounter.text() + ".renamed");
		if (definitionName == null || !definitionName.replace(renamedCounter.text()))
			return false;
		applyNavigation(NavigationCommand.Confirm);
		switch flowDefinitionRenameTarget {
			case NoFlowDefinitionRename:
			case _:
				return false;
		}
		final sequenceRenameDraft = currentDraftScenario();
		if (sequenceRenameDraft == null)
			return false;
		var foundRenamedVariable = false;
		for (variable in sequenceRenameDraft.flow.variables)
			if (variable.id.text() == renamedCounter.text())
				foundRenamedVariable = true;
		if (!foundRenamedVariable)
			return false;
		final sequenceRenameRows = flowDefinitionRows(sequenceRenameDraft, flowContentChoices.states);
		var sequenceRenameRow = -1;
		for (index in 0...sequenceRenameRows.length)
			switch sequenceRenameRows[index] {
				case SequenceDefinitionRow(_, sequence) if (sequence.id.text() == supportSequence.text()):
					sequenceRenameRow = index;
				case _:
			}
		if (sequenceRenameRow < 0)
			return false;
		flowDefinitionSelection = sequenceRenameRow;
		applyNavigation(NavigationCommand.Confirm);
		final renamedSequence = new ScenarioId(supportSequence.text() + ".renamed");
		if (definitionName == null || !definitionName.replace(renamedSequence.text()))
			return false;
		applyNavigation(NavigationCommand.Confirm);
		final renamedDefinitionDraft = currentDraftScenario();
		if (renamedDefinitionDraft == null)
			return false;
		var foundRenamedSequence = false;
		for (sequence in renamedDefinitionDraft.flow.sequences)
			if (sequence.id.text() == renamedSequence.text())
				foundRenamedSequence = true;
		if (!foundRenamedSequence)
			return false;
		flowDefinitionsOpen = false;
		if (!pilotUsesRuleCards(zone.id, connected))
			return false;
		openFlowCardPanel(DoFlowCardPanel(zone.id, connected, 3));
		return switch current.query(InspectValidation) {
			case ValidationObserved(_, DraftPlayable(_)): authoredNestedCards >= 2;
			case _:
				false;
		};
	}

	/**
	 * Work on the cards of one rule with real taps, and take every step back.
	 *
	 * The rule has an action with words, and a part that is written as text. A step that
	 * finds no button fails, so nothing is skipped silently. At the end the world is the
	 * same as before.
	 */
	function pilotUsesRuleCards(thing:ScenarioId, rule:ScenarioId):Bool {
		final current = session;
		if (current == null)
			return false;
		final layout = editorLayout(1280, 720);
		final before = current.canonicalDraft();
		final tab = cardTab;
		selectObject(thing);
		openCard(false);
		cardTab = RulesTab;
		final second = pilotRuleAction(rule, 1);
		// The first action has words. It moves down past the others, one step at a time.
		if (second.length == 0
			|| !pilotTapsRuleCard(layout, rule, pilotRuleCardOfAction(rule, 0))
			|| !pilotTapsRuleButton(layout, MoveCardDown)
			|| pilotRuleAction(rule, 0) != second)
			return false;
		// The mark goes with the card, so the same button moves it back.
		if (!pilotTapsRuleButton(layout, MoveCardUp) || current.canonicalDraft().compare(before) != 0)
			return false;
		undo();
		undo();
		// After Undo the number of the mark can belong to another card, so no button may work.
		if (markedRule(layout) != null)
			return false;
		// Choosing another thing takes the mark away for good, so it does not come back later.
		if (!pilotTapsRuleCard(layout, rule, pilotRuleCardOfAction(rule, 0)))
			return false;
		for (gizmo in objectGizmos)
			if (gizmo.id.text() != thing.text()) {
				selectObject(gizmo.id);
				break;
			}
		if (selectedObjectIndex() < 0 || markedRule(layout) != null)
			return false;
		selectObject(thing);
		if (markedRule(layout) != null)
			return false;
		// A card of text opens the text of the world.
		if (!pilotTapsRuleCard(layout, rule, pilotRuleCardOfAction(rule, 2))
			|| !pilotTapsRuleButton(layout, OpenRuleText)
			|| !textWorkspaceOpen)
			return false;
		if (!closeTextWorkspace() || textWorkspaceOpen)
			return false;
		// The last part of the sentence changes how often the rule happens.
		if (!pilotTapsRuleRow(layout, rule, false) || current.canonicalDraft().compare(before) == 0)
			return false;
		undo();
		if (current.canonicalDraft().compare(before) != 0)
			return false;
		final rules = flowRuleCount;
		if (!pilotTapsRuleRow(layout, rule, true) || !pilotTapsRuleButton(layout, RemoveWholeRule) || flowRuleCount != rules - 1)
			return false;
		undo();
		cardTab = tab;
		return flowRuleCount == rules && current.canonicalDraft().compare(before) == 0;
	}

	/** Return the technical name of one action, or an empty text. */
	function pilotRuleAction(rule:ScenarioId, index:Int):String {
		final found = currentFlowRule(rule);
		return found == null || index >= found.actions.length ? "" : flowActionDescriptor(found.actions[index]).id.text();
	}

	/** Return the position of the card that shows one action, or -1. */
	function pilotRuleCardOfAction(rule:ScenarioId, action:Int):Int {
		for (sentence in currentRuleSentences())
			if (sentence.rule.ruleId.text() == rule.text())
				for (card in 0...sentence.cards.length)
					switch sentence.cards[card].part {
						case ActionPart(index) if (index == action):
							return card;
						case _:
					}
		return -1;
	}

	/** Turn to a card and tap it. True when it is marked after the tap. */
	function pilotTapsRuleCard(layout:EditorLayout, rule:ScenarioId, card:Int):Bool {
		if (card < 0)
			return false;
		showMarkedCard(rule, card);
		ruleMark = null;
		final place = pilotRuleRowPlace(layout);
		if (place == null)
			return false;
		pilotTap(place, layout);
		final mark = ruleMark;
		if (mark == null)
			return false;
		return switch mark {
			case MarkedRule(_): false;
			case MarkedCard(_, marked): marked == card;
		};
	}

	/** Tap the head of a rule, or the row that says how often it happens. */
	function pilotTapsRuleRow(layout:EditorLayout, rule:ScenarioId, head:Bool):Bool {
		final index = selectedObjectIndex();
		if (index < 0)
			return false;
		ruleMark = null;
		final sentences = currentRuleSentences();
		final rows = shownRuleRows();
		for (row in 0...rows.length) {
			final wanted = switch rows[row] {
				case RuleHeadRow(at, _): head && sentences[at].rule.ruleId.text() == rule.text();
				case RuleRepeatRow(at): !head && sentences[at].rule.ruleId.text() == rule.text();
				case _: false;
			};
			if (wanted) {
				ruleRowShown = row;
				final place = pilotRuleRowPlace(layout);
				if (place == null)
					return false;
				pilotTap(place, layout);
				return true;
			}
		}
		return false;
	}

	/** Find the place of the row that `ruleRowShown` names, with the same functions as the drawing. */
	function pilotRuleRowPlace(layout:EditorLayout):Null<HudRectangle> {
		final index = selectedObjectIndex();
		if (index < 0)
			return null;
		final rows = shownRuleRows();
		final parts = editorRowParts(rows, layout);
		final part = parts[editorPartOfRow(parts, ruleRowShown)];
		final places = editorRuleRoom(layout);
		final room = parts.length == 1 ? places.all : places.part;
		var top = room.y;
		for (row in part.first...part.first + part.count) {
			if (row == ruleRowShown)
				return editorRuleRowPlace(layout, rows[row], room.x, top, room.width);
			top += editorRuleRowHeight(rows[row], layout.compact);
		}
		return null;
	}

	/** Tap one button of the marked card. False means that this card does not have it. */
	function pilotTapsRuleButton(layout:EditorLayout, action:EditorRuleAction):Bool {
		final sentence = markedRule(layout);
		if (sentence == null)
			return false;
		for (button in editorRuleBar(layout, markedCard(sentence)))
			if (button.action == action) {
				pilotTap(button.place, layout);
				return true;
			}
		return false;
	}

	/** Preview the opposite crossing on the copied area. Cancel must leave the copy and its history untouched. */
	function pilotCopiedAreaPicker(current:EditorSession):Bool {
		final draft = currentDraftScenario();
		final selected = selectedObjectIndex();
		if (draft == null || selected < 0)
			return false;
		final copy = objectGizmos[selected].id;
		for (rule in draft.flow.rules)
			switch rule.event {
				case LeaveZone(area) if (area.text() == copy.text()):
					final before = current.canonicalDraft();
					final revision = current.revision();
					final ids = allFlowEventIds();
					openFlowCardPanel(WhenFlowCardPanel(copy, rule.id));
					final saved = flowCardWindow.current;
					if (saved < 0
						|| saved != ids.indexOf(LeaveZoneEvent)
						|| flowCardWindow.focus != saved
						|| flowCardWindow.caption.length == 0)
						return false;
					flowCardWindow.pointTo(ids.indexOf(EnterZoneEvent));
					final choice = flowCardPanelActionAt(flowCardLibraryTarget, draft, flowContentChoices, flowCardWindow.focus);
					applyNavigation(NavigationCommand.Cancel);
					if (flowCardLibraryOpen() || current.revision() != revision || current.canonicalDraft().compare(before) != 0)
						return false;
					return switch choice {
						case SelectFlowEvent(_, id, EnterZone(target)): id.text() == rule.id.text() && target.text() == copy.text();
						case _: false;
					};
				case _:
			}
		return false;
	}

	/** Find one complete event from the same registry palette drawn for creators. */
	function pilotEventCard(draft:Scenario, expected:String):Null<FlowEvent> {
		for (choice in eventCardChoices(draft, flowContentChoices))
			switch choice {
				case ReadyEventChoice(descriptor, value) if (descriptor.id.text() == expected):
					return value;
				case _:
			}
		return null;
	}

	/** Find one complete predicate from the same registry palette drawn for creators. */
	function pilotPredicateCard(draft:Scenario, event:FlowEvent, expected:String):Null<FlowPredicate> {
		for (choice in predicateCardChoices(draft, event, flowContentChoices))
			switch choice {
				case ReadyPredicateChoice(descriptor, value) if (descriptor.id.text() == expected):
					return value;
				case _:
			}
		return null;
	}

	/** Find one complete action from the same registry palette drawn for creators. */
	function pilotActionCard(draft:Scenario, owner:ScenarioId, expected:String, insideChoice:Bool):Null<FlowAction> {
		for (choice in actionCardChoices(draft, owner, flowContentChoices, insideChoice))
			switch choice {
				case ReadyActionChoice(descriptor, value) if (descriptor.id.text() == expected):
					return value;
				case _:
			}
		return null;
	}

	/**
	 * Move the production camera from deterministic pilot input.
	 *
	 * This bypasses only operating-system device delivery. The same
	 * renderer-neutral camera step is used by interactive keyboard and mouse
	 * input, and ordinary builds omit the method.
	 */
	public function applyPilotCamera(input:EditorCameraInput, frameSeconds:Float):Bool {
		final currentProjection = projection;
		final currentCamera = camera;
		if (currentProjection == null || currentCamera == null)
			return false;
		camera = stepCamera(currentProjection, currentCamera, input, frameSeconds);
		return true;
	}

	/** Choose Blocks for a picture of the row of blocks. */
	public function applyPilotGroundPrompt():Bool {
		setActiveTool(PaintTool);
		return blocksShown() && chosenBlock() >= 0;
	}
	#end
}
#end
