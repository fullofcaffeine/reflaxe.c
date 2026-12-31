package caxecraft.qa;

#if c
import caxecraft.app.CampaignMenu;
import caxecraft.app.CampaignMenu.campaignMenuLayout;
import caxecraft.app.CaxecraftEditorScreen;
import caxecraft.app.EditorLayout.editorBlockStrip;
import caxecraft.app.EditorLayout.editorButtonText;
import caxecraft.app.EditorLayout.editorLayout;
import caxecraft.app.EditorLayout.editorEnvironmentPanel;
import caxecraft.app.EditorLayout.editorEnvironmentRow;
import caxecraft.app.EditorLayout.editorEnvironmentSteps;
import caxecraft.app.EditorWidgets.dialogTextSize;
import caxecraft.editor.EditorEnvironment.firstEnvironmentControl;
import caxecraft.editor.EditorEnvironment.moveEnvironmentControl;
import caxecraft.editor.EditorEnvironment.EditorEnvironmentDirection;
import caxecraft.app.EditorLayout.editorLeaveLayout;
import caxecraft.app.EditorLayout.editorMoreArea;
import caxecraft.app.EditorPlate.editorRuleAddPlaces;
import caxecraft.app.EditorPlate.editorRuleBar;
import caxecraft.app.EditorPlate.editorRuleCardArea;
import caxecraft.app.EditorPlate.editorRuleLineText;
import caxecraft.app.EditorPlate.editorRuleRoom;
import caxecraft.app.EditorPlate.editorRuleRowPlace;
import caxecraft.app.EditorPlate.EditorRuleRow;
import caxecraft.app.EditorWidgets.editorRuleActionText;
import caxecraft.app.EditorWidgets.editorRuleCardLines;
import caxecraft.editor.EditorAssetBrowser.contentLabel;
import caxecraft.editor.EditorFlowAuthoring.EditorFlowCardAddress;
import caxecraft.editor.EditorFlowReferences.EditorFlowReferenceRole;
import caxecraft.editor.EditorRuleCards.EditorRuleCard;
import caxecraft.editor.EditorRuleCards.EditorRuleCardText;
import caxecraft.editor.EditorRuleCards.EditorRulePart;
import caxecraft.editor.EditorRuleCards.EditorRulePicture;
import caxecraft.editor.EditorRuleCards.EditorRuleTarget;
import caxecraft.editor.EditorRuleCards.EditorRuleWord;
import caxecraft.editor.EditorRuleCards.cutRuleName;
import caxecraft.editor.EditorRuleCards.editorRuleNameLengths;
import caxecraft.editor.EditorRuleCards.editorRuleRepeatText;
import caxecraft.localization.EditorRuleMessage;
import caxecraft.qa.RuleCardSamples.sampleRuleActions;
import caxecraft.qa.RuleCardSamples.sampleRuleConditions;
import caxecraft.qa.RuleCardSamples.sampleRuleStarts;
import caxecraft.qa.RuleCardSamples.sampleRuleTexts;
import caxecraft.scenario.CaxeFlow.FlowRepeatPolicy;
import caxecraft.scenario.ContentId;
import caxecraft.app.EditorPlate.EditorCardTab;
import caxecraft.app.EditorPlate.editorCardPlaces;
import caxecraft.app.EditorPlate.editorCardTabs;
import caxecraft.app.EditorPlate.editorListPlaces;
import caxecraft.app.EditorPlate.editorSayPlaces;
import caxecraft.app.EditorPlate.editorBackToRule;
import caxecraft.app.HudLayout.textBox;
import caxecraft.app.CaxecraftFlowDefinitionPanel.flowDefinitionPanelArea;
import caxecraft.app.CaxecraftFlowDefinitionPanel.refusedRuleNameText;
import caxecraft.app.CaxecraftFlowDefinitionPanel.ruleNameHelpText;
import caxecraft.app.CaxecraftFlowDefinitionPanel.ruleNameTitleText;
import caxecraft.content.RuntimeContentPack;
import caxecraft.content.RuntimeContentPack.RuntimeContentRegistry;
import caxecraft.editor.EditorAssetBrowser.EditorAssetCategory;
import caxecraft.editor.EditorAssetBrowser.availableEditorAssets;
import caxecraft.editor.EditorAssetBrowser.editorAssetLabel;
import caxecraft.editor.EditorFlowProjection.EditorFlowUiMessage;
import caxecraft.editor.EditorFocus.EditorFocusTarget;
import caxecraft.editor.EditorFocus.moreFocusOrder;
import caxecraft.editor.EditorWorldViewport.EditorCameraMode;
import caxecraft.app.GameplayMessage;
import caxecraft.app.GameplayMessage.gameplayMessageId;
import caxecraft.app.HudLayout.HudRectangle;
import caxecraft.app.HudLayout.HudTextBox;
import caxecraft.app.HudLayout.hudConversationHelpText;
import caxecraft.app.HudLayout.hudDefeatHelpText;
import caxecraft.app.HudLayout.hudDefeatTitleText;
import caxecraft.app.HudLayout.hudDialogueText;
import caxecraft.app.HudLayout.hudJournalBodyText;
import caxecraft.app.HudLayout.hudJournalTitleText;
import caxecraft.app.HudLayout.hudLayout;
import caxecraft.app.HudLayout.hudLevelTitleText;
import caxecraft.app.HudLayout.hudModalLayout;
import caxecraft.app.HudLayout.hudNoticeText;
import caxecraft.app.HudLayout.hudObjectiveText;
import caxecraft.app.ChoiceButton.CHOICE_BUTTON_TEXT_SIZE;
import caxecraft.app.ChoiceButton.CHOICE_BUTTON_TEXT_WIDTH;
import caxecraft.app.PauseMenu.ClosingLoss;
import caxecraft.app.PauseMenu.PlayQuestion;
import caxecraft.app.PauseMenu.pauseButtonWords;
import caxecraft.app.PauseMenu.questionLayout;
import caxecraft.app.PauseMenu.questionMessage;
import caxecraft.app.HudLayout.hudFlightControlsText;
import caxecraft.app.HudLayout.hudPauseHelpText;
import caxecraft.app.HudLayout.hudSoundText;
import caxecraft.app.HudLayout.hudSpeakerText;
import caxecraft.app.LevelProblem;
import caxecraft.app.LevelProblem.LevelProblemReader;
import caxecraft.app.LevelProblem.levelProblemText;
import caxecraft.app.LevelProblem.stoppedLevelSign;
import caxecraft.app.LevelProblem.stoppedRuleText;
import caxecraft.app.LevelProblem.lostTalkText;
import caxecraft.app.LevelProblem.stillUsedText;
import caxecraft.app.MyWorldsFlow.myWorldsBackText;
import caxecraft.app.MyWorldsFlow.myWorldsHelpText;
import caxecraft.app.MyWorldsFlow.myWorldsLayout;
import caxecraft.app.MyWorldsFlow.myWorldsNameText;
import caxecraft.app.MyWorldsFlow.myWorldsNewWorldText;
import caxecraft.app.MyWorldsFlow.myWorldsNoticeText;
import caxecraft.app.TitleMenu;
import caxecraft.app.UiText;
import caxecraft.content.CampaignManifest.CampaignManifest;
import caxecraft.content.CampaignRuntime.CampaignPackageLoadResult;
import caxecraft.content.CampaignRuntime.loadCampaignManifest;
import caxecraft.content.ContentPackageModel.ContentPackageOpenResult;
import caxecraft.content.ContentPackageModel.ContentPackageReadResult;
import caxecraft.content.ContentPackageStore;
import caxecraft.audio.GameAudio.SoundStatus;
import caxecraft.content.CreatorWorldStore;
import caxecraft.gameplay.Inventory;
import caxecraft.input.ControlPrompts.ControlPromptDevice;
import caxecraft.input.ControlPrompts.capturePromptMessage;
import caxecraft.input.ControlPrompts.controlsMessage;
import caxecraft.input.ControlPrompts.flightControlsMessage;
import caxecraft.input.ControlPrompts.conversationHelpMessage;
import caxecraft.input.ControlPrompts.gamepadInteractionPrompt;
import caxecraft.input.ControlPrompts.menuInstructionsMessage;
import caxecraft.input.ControlPrompts.pauseHelpMessage;
import caxecraft.input.ControlPrompts.returnPromptMessage;
import caxecraft.input.ControlPrompts.soundMessage;
import caxecraft.input.ControlPrompts.waterControlsMessage;
import caxecraft.localization.EditorScreenMessage;
import caxecraft.localization.EditorScreenMessage.EditorHelpDevice;
import caxecraft.localization.EditorScreenMessage.allEditorScreenMessages;
import caxecraft.localization.EditorScreenMessage.editorConfirmKey;
import caxecraft.localization.EditorScreenMessage.editorScreenArgumentCount;
import caxecraft.localization.RuntimeUiCatalog;
import caxecraft.localization.RuntimeUiCatalog.RuntimeUiCatalogResult;
import caxecraft.localization.UiTypes.LocaleCursor;
import caxecraft.localization.UiTypes.UiMessage;
import caxecraft.localization.WorldUiMessage;
import caxecraft.scenario.CaxeFlowRuntime.FlowExecutionLimit;
import caxecraft.scenario.CaxeFlowRuntime.FlowFailure;
import caxecraft.scenario.CaxeFlowRuntime.FlowFailureDisposition;
import caxecraft.scenario.CaxeFlowRuntime.FlowRuntimeDiagnostic;
import caxecraft.scenario.LocaleId;
import caxecraft.scenario.MessageId;
import caxecraft.scenario.Scenario;
import caxecraft.scenario.ScenarioCodecModel.ScenarioReadResult;
import caxecraft.scenario.ScenarioId;
import caxecraft.scenario.ScenarioLexer;
import caxecraft.scenario.ScenarioMessages.resolveScenarioMessage;
import caxecraft.scenario.ScenarioParser;
import caxecraft.scenario.ScenarioText;
import raylib.Color;
import raylib.Raylib;

/**
 * Measures the shipped texts with the real game font and reports each misfit.
 *
 * The probe loads the same staged files as the game: the font, the menu texts,
 * and every level of the campaign. It compares each text with the box from the
 * drawing code, in both languages and on both reference window sizes. It needs
 * the native font code, so it exists only for C and runs with Raylib's memory
 * renderer, without a window.
 *
 * `test/ui_text_fit.py` stages the files, builds this program, and judges its
 * output. Of the editor, it measures the main screen, the More panel, the
 * messages, the Text workspace lines, the question about unsaved work, and the
 * fixed words of the list and the card. The words on the raygui buttons of the card
 * and the rule panels have no text boxes yet.
 */
final class UiTextFitProbe {
	/** Text owner under test. */
	final ui:UiText;

	/** Number of measured texts, so that an empty run cannot pass. */
	var measured:Int;

	/** Number of texts outside their box. */
	var misfits:Int;

	/** Borrow the open text owner and start both counts. */
	function new(ui:UiText) {
		this.ui = ui;
		measured = 0;
		misfits = 0;
	}

	/** Load the staged content, measure everything, and print one summary. */
	public static function main():Void {
		final store = switch ContentPackageStore.open("content", "ui-text-fit", ContentPackageStore.MAXIMUM_PACKAGE_BYTES) {
			case PackageStoreOpened(value): value;
			case PackageStoreRejected(_):
				Sys.println("ui-text-fit: no staged content");
				return;
		};
		final catalog = switch store.read("locales/ui.json") {
			case PackageBytesRejected(_): null;
			case PackageBytesRead(content):
				switch RuntimeUiCatalog.decode(content.bytes) {
					case RuntimeUiCatalogReady(value): value;
					case RuntimeUiCatalogRejected(_): null;
				}
		};
		final campaign = switch loadCampaignManifest(store, "campaigns/first-adventure/campaign.json") {
			case CampaignPackageReady(value): value;
			case CampaignPackageRejected(_): null;
		};
		final registry = switch store.read("packs/caxecraft/base/content.json") {
			case PackageBytesRejected(_): null;
			case PackageBytesRead(content):
				switch RuntimeContentPack.decode(content.bytes) {
					case RuntimeContentPackReady(value): value;
					case RuntimeContentPackRejected(_): null;
				}
		};
		if (catalog == null || campaign == null || registry == null) {
			Sys.println("ui-text-fit: damaged staged content");
			return;
		}
		final ui = UiText.open("assets/caxecraft-runtime-assets.json");
		Raylib.InitWindow(1280, 720, "ui-text-fit");
		if (!Raylib.IsWindowReady()) {
			Sys.println("ui-text-fit: no render context");
			return;
		}
		// The font is checked now, and no size exists yet. While the file `hold`
		// exists, the test changes the font file; the program must not notice.
		Sys.println("ui-text-fit: font checked");
		while (Raylib.FileExists("hold")) {}
		ui.styleEditorControls();
		// Draw as well as measure: a damaged font must not stop the program here.
		Raylib.BeginDrawing();
		Raylib.ClearBackground(Color.rgba(0, 0, 0));
		ui.draw("¿Niño? ¡Sí!", 20, 20, 24, Color.rgba(255, 255, 255));
		drawSamples(ui);
		Raylib.EndDrawing();
		// Raylib keeps letters back until `EndDrawing`, so take the picture after it.
		Raylib.TakeScreenshot("samples.png");
		final probe = new UiTextFitProbe(ui);
		probe.measureAll(catalog, registry, campaign, store);
		// Raylib measures a letter that is not loaded as "?".
		Sys.println('ui-text-fit: accented=${ui.width("ñ", 24)} replacement=${ui.width("?", 24)}');
		Sys.println('ui-text-fit: measured=${probe.measured} misfits=${probe.misfits}');
		ui.unload();
		// A second call and a late draw must do nothing.
		ui.unload();
		ui.draw("late", 0, 0, 18, Color.rgba(255, 255, 255));
		Raylib.CloseWindow();
	}

	/**
	 * Draw one letter and one box that is too small for its text.
	 *
	 * Widths and line counts cannot show where letters land. The test therefore
	 * reads this picture. The letter is alone in the right half of the window, and
	 * the box is alone in the lower half; the printed line gives their places.
	 */
	static function drawSamples(ui:UiText):Void {
		final white = Color.rgba(255, 255, 255);
		final letterTop = 100;
		ui.draw("H", 900, letterTop, 24, white);
		final area:HudTextBox = {
			x: 20,
			y: 400,
			width: 120,
			height: 60,
			size: 24,
			lineHeight: 30,
			centered: false
		};
		final long = "HHHH HHHH HHHH HHHH";
		ui.drawIn(long, area, white);
		final lines = ui.wrap(long, area.size, area.width).length;
		final fits = ui.fits(long, area) ? 1 : 0;
		Sys.println('ui-text-fit: letter=$letterTop size=${area.size} box=${area.y}+${area.height} lines=$lines fits=$fits');
	}

	/** Measure both languages on both reference sizes. */
	function measureAll(catalog:RuntimeUiCatalog, registry:RuntimeContentRegistry, campaign:CampaignManifest, store:ContentPackageStore):Void {
		final first = catalog.defaultLocale();
		measureMenus(catalog, first, 800, 450);
		measureMenus(catalog, first, 1280, 720);
		final second = catalog.nextLocale(first);
		for (locale in [first, second]) {
			measureEditorScreen(catalog, registry, locale, 800, 450);
			measureEditorScreen(catalog, registry, locale, 1280, 720);
			measureRuleCards(catalog, registry, locale, 800, 450);
			measureRuleCards(catalog, registry, locale, 1280, 720);
		}
		measureMenus(catalog, second, 800, 450);
		measureMenus(catalog, second, 1280, 720);
		// A new world starts from the starter level, and Creative opens the first one.
		final paths = ["scenarios/first-playable/map.caxemap", "scenarios/starters/meadow.caxemap"];
		for (index in 0...campaign.levelCount()) {
			final path = campaign.levelAt(index).logicalPath;
			if (paths.indexOf(path) < 0)
				paths.push(path);
		}
		for (path in paths) {
			final scenario = readScenario(store, path);
			if (scenario == null) {
				Sys.println("ui-text-fit: cannot read " + path);
				misfits++;
			} else {
				measureLevel(scenario, catalog, first, "en", 800, 450);
				measureLevel(scenario, catalog, first, "en", 1280, 720);
				measureLevel(scenario, catalog, second, "es-mx", 800, 450);
				measureLevel(scenario, catalog, second, "es-mx", 1280, 720);
				Sys.println("ui-text-fit: level " + path);
			}
		}
	}

	/** Measure the texts that belong to the interface and not to a level. */
	function measureMenus(catalog:RuntimeUiCatalog, locale:LocaleCursor, width:Int, height:Int):Void {
		final hud = hudLayout(width, height, Inventory.SLOT_COUNT);
		final modal = hudModalLayout(width, height, false);
		final journal = hudModalLayout(width, height, true);
		final noticeSize = hud.compact ? 13 : 15;
		final action = hudNoticeText(hud.action, noticeSize);
		final screenWidth = width - TitleMenu.SIDE_MARGIN * 2;
		measured++;
		if (TitleMenu.WORDMARK_TOP + TitleMenu.wordmarkHeight(height) > TitleMenu.taglineTop(height)) {
			misfits++;
			Sys.println('misfit: the logo covers the sentence below it at ${width}x$height');
		}
		for (message in [UiMessage.MenuCreative, UiMessage.MenuAdventure, UiMessage.MenuEditor])
			line("title button", catalog.text(locale, message), CHOICE_BUTTON_TEXT_WIDTH, CHOICE_BUTTON_TEXT_SIZE);
		final question = questionLayout(width, height);
		for (asked in [
			LeaveLevel,
			CloseGame(LosesAdventure),
			CloseGame(LosesBuilding),
			CloseGame(LosesNothing),
			EraseBuilding
		]) {
			box("question", catalog.text(locale, questionMessage(asked)), question.words);
			final words = pauseButtonWords(asked);
			line("answer", catalog.text(locale, words.safe), CHOICE_BUTTON_TEXT_WIDTH, CHOICE_BUTTON_TEXT_SIZE);
			line("answer", catalog.text(locale, words.other), CHOICE_BUTTON_TEXT_WIDTH, CHOICE_BUTTON_TEXT_SIZE);
		}
		for (message in [UiMessage.MenuAdventure, UiMessage.EditorBack])
			line("campaign button", catalog.text(locale, message), CampaignMenu.BUTTON_TEXT_WIDTH, CampaignMenu.BUTTON_TEXT_SIZE);
		line("campaign heading", catalog.text(locale, UiMessage.MenuAdventure), CampaignMenu.CARD_TEXT_WIDTH, CampaignMenu.HEADING_TEXT_SIZE);
		for (device in [ControlPromptDevice.KeyboardMouse, ControlPromptDevice.Gamepad]) {
			line("menu help", catalog.text(locale, menuInstructionsMessage(device)), screenWidth, TitleMenu.HELP_TEXT_SIZE);
			line("flight controls", catalog.text(locale, flightControlsMessage(device)), screenWidth, TitleMenu.TAGLINE_TEXT_SIZE);
			box("controls", catalog.text(locale, controlsMessage(device)), TitleMenu.controlsText(width, height));
			box("flight controls in pause", catalog.text(locale, flightControlsMessage(device)), hudFlightControlsText(width, height));
			box("water controls", catalog.text(locale, waterControlsMessage(device)), TitleMenu.waterControlsText(width, height));
			box("pause help", catalog.text(locale, pauseHelpMessage(device)), hudPauseHelpText(modal.pause));
			box("pause help with note", catalog.text(locale, pauseHelpMessage(device)), hudPauseHelpText(journal.pause));
			box("defeat help", catalog.text(locale, returnPromptMessage(device)), hudDefeatHelpText(modal.defeat));
			box("conversation help", catalog.text(locale, conversationHelpMessage(device)), hudConversationHelpText(modal));
			box("capture notice", catalog.text(locale, capturePromptMessage(device)), action);
		}
		for (status in [SoundStatus.SoundOn, SoundStatus.SoundOff, SoundStatus.SoundUnavailable]) {
			box("sound line", catalog.text(locale, soundMessage(status)), hudSoundText(modal.pause));
			box("sound notice", catalog.text(locale, soundMessage(status)), action);
			box("goal sign", catalog.text(locale, UiMessage.GoalReached), hudNoticeText(hud.alert, noticeSize));
		}
		measureMyWorlds(catalog, locale, width, height);
		measureEditorStatus(catalog, locale, width, height);
		box("defeat title", catalog.text(locale, UiMessage.PlayerFallen), hudDefeatTitleText(modal.defeat));
		box("narrator", catalog.text(locale, UiMessage.ConversationNarrator), hudSpeakerText(modal));
		for (message in [
			UiMessage.ExitForAdventure,
			UiMessage.PlaceBlocked,
			UiMessage.BuildLower,
			UiMessage.HealthFull,
			UiMessage.AquaticGearEquipped
		])
			box("action notice", catalog.text(locale, message), action);
		final gamepadKey = catalog.text(locale, UiMessage.InteractionControlGamepad);
		for (name in ["answer-follow", "answer-stay", "ask-follow", "ask-stay", "purr"]) {
			final text = catalog.format(locale, new MessageId("companion.caxecraft.ivvy." + name), []);
			box("companion notice", text, action);
			if (StringTools.startsWith(name, "ask"))
				box("companion notice", gamepadInteractionPrompt(text, gamepadKey), action);
		}
		final sign = hudNoticeText(hud.stoppedSign, noticeSize);
		final problem = hudNoticeText(hud.problem, hud.compact ? 13 : 18);
		final menuProblem = hudNoticeText(campaignMenuLayout(width, height, 1, 0).problem, 18);
		for (reader in [LevelProblemReader.AdventurePlayer, LevelProblemReader.CreativePlayer]) {
			box("stopped sign", stoppedLevelSign(catalog, locale, reader), sign);
			box("level problem", levelProblemText(catalog, locale, RulesBusy, reader), problem);
			box("level problem", levelProblemText(catalog, locale, NextLevelUnavailable("detail"), reader), problem);
			box("menu problem", levelProblemText(catalog, locale, ChosenLevelUnavailable("detail"), reader), menuProblem);
		}
	}

	/** Measure the list of the player's worlds. Only a name may shrink there, so fixed texts must fit. */
	function measureMyWorlds(catalog:RuntimeUiCatalog, locale:LocaleCursor, width:Int, height:Int):Void {
		final list = myWorldsLayout(width, height, 1, 0);
		// Every number below the limit is as wide as this one, or less.
		final number = '${CreatorWorldStore.MAXIMUM_WORLDS}';
		box("my worlds new", "+ " + catalog.text(locale, UiMessage.EditorNewWorld), myWorldsNewWorldText(list));
		box("my worlds back", catalog.text(locale, UiMessage.EditorBack), myWorldsBackText(list));
		box("my worlds help", catalog.text(locale, UiMessage.MyWorldsHelp), myWorldsHelpText(list));
		for (message in [WorldUiMessage.DefaultNameMessage, WorldUiMessage.NeedsRepairMessage])
			box("my worlds name", catalog.format(locale, message.messageId(), [number]), myWorldsNameText(list, 0));
		for (message in [UiMessage.MyWorldsNoFolder, UiMessage.MyWorldsStartFailed])
			box("my worlds notice", catalog.text(locale, message), myWorldsNoticeText(list));
		for (message in [
			WorldUiMessage.FullMessage,
			WorldUiMessage.NeedsRepairMessage,
			WorldUiMessage.SavedAsMessage
		])
			box("my worlds notice", catalog.format(locale, message.messageId(), [number]), myWorldsNoticeText(list));
	}

	/**
	 * Measure every word of the editor screen in the room that its control has.
	 *
	 * The screen has two kinds of text: one line on a button, and Ivvy's sentence,
	 * which wraps. Only names that a player wrote may shrink, so all others must fit.
	 */
	function measureEditorScreen(catalog:RuntimeUiCatalog, registry:RuntimeContentRegistry, locale:LocaleCursor, width:Int, height:Int):Void {
		final layout = editorLayout(width, height);
		final size = layout.textSize;
		measureEnvironment(catalog, locale, width, height);
		final guide = caxecraft.app.EditorGuide.guidePanel(width, height);
		final sections = caxecraft.app.EditorGuide.guideSections();
		for (index in 0...sections.length) {
			final target = caxecraft.app.EditorGuide.guideButton(guide, index);
			line("guide topic", catalog.text(locale, sections[index].heading), target.width - 12, 20);
			box("guide text", catalog.text(locale, sections[index].body), caxecraft.app.EditorGuide.guideBody(guide));
		}
		box("layer tip", catalog.text(locale, UiMessage.EditorLayerTip),
			caxecraft.app.EditorGuide.layerHintBox(caxecraft.app.EditorLayout.editorMorePanel(width, height), layout.compact));
		for (label in [UiMessage.EditorPickWhen, UiMessage.EditorPickIf, UiMessage.EditorPickThen])
			line("picker title", catalog.text(locale, label), caxecraft.app.EditorLayout.editorPickerPanel(width, height, false).width - 332, 24);
		final picker = caxecraft.app.EditorLayout.editorPickerPanel(width, height, false);
		final helpWidth = caxecraft.app.EditorLayout.editorChoiceHelpWidth(caxecraft.app.EditorLayout.editorChoiceRowWidth(picker));
		for (reason in caxecraft.qa.EditorChoiceHelpChecks.choiceBlockers())
			line("disabled rule requirement", caxecraft.localization.EditorChoiceHelp.choiceRequirement(catalog, locale, reason), helpWidth, 14);
		for (descriptor in caxecraft.scenario.CaxeFlowEventRegistry.allFlowEventDescriptors())
			line("event description", catalog.format(locale, descriptor.editorHelp, []), helpWidth, 14);
		for (descriptor in caxecraft.scenario.CaxeFlowPredicateRegistry.allFlowPredicateDescriptors())
			line("condition description", catalog.format(locale, descriptor.editorHelp, []), helpWidth, 14);
		for (descriptor in caxecraft.scenario.CaxeFlowActionRegistry.allFlowActionDescriptors())
			line("action description", catalog.format(locale, descriptor.editorHelp, []), helpWidth, 14);
		final worlds = catalog.format(locale, EditorScreenMessage.WorldsMessage.messageId(), []);
		box("editor button", worlds, editorButtonText(layout.back, size, true));
		box("editor button", catalog.text(locale, UiMessage.EditorSave), editorButtonText(layout.save, size, true));
		box("editor button", catalog.text(locale, UiMessage.EditorTest), editorButtonText(layout.play, size + 4, true));
		box("editor button", catalog.text(locale, UiMessage.EditorUndo), editorButtonText(layout.undo, size, true));
		box("editor button", catalog.text(locale, UiMessage.EditorRedo), editorButtonText(layout.redo, size, true));
		// The place of a thing stands on one line behind its word, also with large numbers.
		final wordEnd = layout.details.x + 24 + ui.width(catalog.text(locale, UiMessage.EditorCoordinates), 14);
		box("place in the details", "255, 255, 255",
			textBox(wordEnd, layout.details.y, layout.details.x + layout.details.width - 14 - wordEnd, 22, 18, 22, false));
		tool(catalog.text(locale, UiMessage.EditorSelect), layout.hand, size);
		tool(catalog.text(locale, UiMessage.EditorGround), layout.blocks, size);
		tool(catalog.text(locale, UiMessage.EditorErase), layout.dig, size);
		tool(catalog.text(locale, UiMessage.EditorAssetBrowser), layout.things, size);
		tool(catalog.format(locale, EditorScreenMessage.MoreMessage.messageId(), []), layout.more, size);
		for (target in moreFocusOrder()) {
			final place = editorMoreArea(target, width, height);
			if (place != null) {
				final room = editorButtonText(place, size, false);
				if (target == EditorFocusTarget.CameraMode)
					for (mode in [EditorCameraMode.WalkCamera, EditorCameraMode.FlyCamera, EditorCameraMode.OrbitCamera])
						box("more button", CaxecraftEditorScreen.cameraControlText(catalog, locale, mode), room);
				else {
					final layer = target == EditorFocusTarget.PreviousLayer || target == EditorFocusTarget.NextLayer;
					box("more button", catalog.text(locale, CaxecraftEditorScreen.moreControlMessage(target)) + (layer ? " 999  +" : ""), room);
				}
			}
		}
		final keys = '${catalog.text(locale, UiMessage.EditorDuplicate)}: CTRL/CMD+D  •  ${catalog.text(locale, UiMessage.EditorDelete)}: BACKSPACE';
		box("object keys", keys, CaxecraftEditorScreen.objectKeysText(layout));
		var longest = "";
		for (entry in availableEditorAssets(registry, catalog)) {
			final name = editorAssetLabel(entry, locale);
			if (name.length > longest.length)
				longest = name;
			if (entry.category == EditorAssetCategory.TerrainAssets) {
				box("block name", name, editorBlockStrip(layout, registry.blockCount(), 0).label);
				// A colon belongs to a technical name such as `caxecraft:grass`.
				if (name.indexOf(":") >= 0) {
					misfits++;
					Sys.println('misfit: technical block name $name');
				}
			}
		}
		for (message in allEditorScreenMessages()) {
			final count = editorScreenArgumentCount(message);
			for (device in [EditorHelpDevice.KeyboardHelp, EditorHelpDevice.PadHelp]) {
				final values = count == 0 ? [] : message == EditorScreenMessage.SayPutMouse ? [longest] : count == 1 ? [editorConfirmKey(device)] : [editorConfirmKey(device), longest];
				if (message != EditorScreenMessage.UnsavedMessage)
					box("editor help", catalog.format(locale, message.messageId(), values), layout.sentence);
			}
		}
		// A list with several parts has the least room for its title.
		final list = editorListPlaces(layout, 200, 199);
		box("world list title", catalog.text(locale, UiMessage.EditorWorldList), list.title);
		final part = list.part;
		if (part != null)
			box("world list part", '${list.index + 1} / ${list.count}', part);
		final card = editorCardPlaces(layout);
		// Three tabs have the least room.
		for (entry in editorCardTabs(layout, true)) {
			final label = switch entry.tab {
				case ChangeTab: EditorScreenMessage.CardChangeMessage;
				case RulesTab: EditorScreenMessage.CardRulesMessage;
				case SayTab: EditorScreenMessage.CardSayMessage;
			};
			box("card tab", catalog.format(locale, label.messageId(), []), editorButtonText(entry.place, size, false));
		}
		final say = editorSayPlaces(layout, true);
		final note = say.note;
		if (note == null)
			misfits++;
		else
			box("a change stays here", catalog.format(locale, EditorRuleMessage.OnlyHereMessage.messageId(), []), note);
		final back = editorBackToRule(layout);
		box("back to the rule", catalog.format(locale, EditorRuleMessage.BackToRuleMessage.messageId(), []), editorButtonText(back, size, false));
		box("why other rules", catalog.format(locale, EditorRuleMessage.OtherRulesHintMessage.messageId(), []), editorRuleLineText(layout, back));
		final others = catalog.format(locale, EditorRuleMessage.OtherRulesMessage.messageId(), ["9999"]);
		line("other rules title", others, card.name.width - 4, layout.compact ? 16 : 20);
		line("other rules in the list", others, card.body.width - 16, layout.compact ? 14 : 16);
		box("add a sentence", catalog.format(locale, EditorScreenMessage.WordsAddMessage.messageId(), []), editorButtonText(say.add, size, false));
		box("remove a sentence", catalog.format(locale, EditorScreenMessage.WordsRemoveMessage.messageId(), []), editorButtonText(say.remove, size, false));
		box("sentence number", "128 / 128", say.part);
		for (message in [EditorScreenMessage.WordsTooLongMessage, EditorScreenMessage.WordsLockedMessage])
			box("sentence warning", catalog.format(locale, message.messageId(), []), say.preview);
		box("card without rules", catalog.format(locale, EditorScreenMessage.CardNoRulesMessage.messageId(), []),

			CaxecraftEditorScreen.cardNoRulesText(layout, card.body.x, card.body.y, card.body.width));
		final leave = editorLeaveLayout(width, height, 3);
		final discard = editorLeaveLayout(width, height, 2);
		box("leave title", catalog.text(locale, UiMessage.EditorUnsavedChanges), leave.title);
		final unsaved = catalog.format(locale, EditorScreenMessage.UnsavedMessage.messageId(), ["MMMMMMMMMMMMMMMMMMMM"]);
		box("leave explanation", unsaved, leave.explanation);
		box("discard question", catalog.text(locale, UiMessage.EditorTextDiscardQuestion), discard.explanation);
		box("leave button", catalog.text(locale, UiMessage.EditorKeepEditing), editorButtonText(leave.keep, size + 2, true));
		box("leave button", catalog.text(locale, UiMessage.EditorSaveAndLeave), editorButtonText(leave.saveAndLeave, size + 2, true));
		box("leave button", catalog.text(locale, UiMessage.EditorLeaveWithoutSaving), editorButtonText(leave.leave, size + 2, true));
		box("leave button", catalog.text(locale, UiMessage.EditorTextDiscard), editorButtonText(discard.leave, size + 2, true));
	}

	/**
	 * Measure every card of the Rules side: each beginning, each condition and each action.
	 *
	 * The longest possible name may be cut, but never the words around it. A name of
	 * ordinary length must show as a whole, also in the small window.
	 */
	function measureRuleCards(catalog:RuntimeUiCatalog, registry:RuntimeContentRegistry, locale:LocaleCursor, width:Int, height:Int):Void {
		final layout = editorLayout(width, height);
		final room = editorRuleRoom(layout);
		final area = editorRuleCardArea(layout, room.all.x, room.all.y, room.all.width).text;
		var item = new ContentId("caxecraft:berries");
		var longest = 0;
		for (index in 0...registry.itemCount()) {
			final id = registry.itemIdAt(index);
			if (id == null)
				continue;
			final wide = ui.width(contentLabel(catalog, id, locale), area.size);
			if (wide > longest) {
				longest = wide;
				item = id;
			}
		}
		// One name of many words, one word without any space, and one name as a child writes it.
		final names = [
			"my very old and very long wooden bridge behind the seven snowy mountains of the north",
			"mmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmm",
			"old stone gate 12"
		];
		for (name in names) {
			final whole = name == "old stone gate 12";
			// Every card has a place of its own, so a sentence fits when each of its cards fits.
			// Measuring all combinations would only measure the same cards a thousand times.
			final cards = sampleRuleStarts(name,
				item).concat(sampleRuleConditions(name, item)).concat(sampleRuleActions(name, item)).concat(sampleRuleTexts(name, item));
			for (card in cards) {
				final text = editorRuleCardLines(ui, catalog, locale, card, area).join(" ");
				box("rule card", text, area);
				// A talk has two names. Only its words may be cut, so it is not a part of this rule.
				final talk = card.text.match(SentenceCard(SaysMessage | SaysMoreMessage, _));
				// The words of a grey card need the room, and the text of the level has the whole name.
				final written = card.text.match(AsTextCard(_, _));
				if (whole && !talk && !written && text.indexOf("…") >= 0) {
					misfits++;
					Sys.println('misfit: an ordinary name is cut on a rule card: $text');
				}
			}
		}
		final row = editorRuleRowPlace(layout, RuleRepeatRow(0), room.all.x, 0, room.all.width);
		for (repeat in [Once, Repeat, Cooldown(199995), OncePerActor, CooldownPerActor(199995)])
			box("how often a rule happens", editorRuleRepeatText(repeat, catalog, locale), editorRuleLineText(layout, row));
		box("rule card hint", catalog.format(locale, EditorRuleMessage.TapHintMessage.messageId(), []), editorRuleLineText(layout, room.bar));
		final size = layout.compact ? 14 : 16;
		for (message in [UiMessage.EditorBackRules, UiMessage.EditorLastRun, UiMessage.EditorWorldLog])
			line("test log", catalog.text(locale, message), room.all.width - 16, layout.compact ? 14 : 16);
		line("shared pickup", catalog.format(locale, EditorRuleMessage.SharedRuleNumberMessage.messageId(), ["9999"]), room.all.width - 16, size + 2);
		line("rule number", catalog.format(locale, EditorRuleMessage.RuleNumberMessage.messageId(), ["9999"]), room.all.width - 16, size + 2);
		final add = editorRuleAddPlaces(room.all.x, 0, room.all.width, layout.compact, true);
		box("add an action", catalog.format(locale, EditorRuleMessage.AddThenMessage.messageId(), []), editorButtonText(add.action, size, false));
		final condition = add.condition;
		if (condition != null)
			box("add a condition", catalog.format(locale, EditorRuleMessage.AddOnlyIfMessage.messageId(), []), editorButtonText(condition, size, false));
		final overlap = editorRuleRowPlace(layout, OverlapRow(0), room.all.x, 0, room.all.width);
		final short = editorRuleNameLengths()[editorRuleNameLengths().length - 1];
		box("zones share room",
			catalog.format(locale, EditorFlowUiMessage.OverlapMessage.messageId(), [cutRuleName(names[1], short), cutRuleName(names[1], short)]),
			editorRuleLineText(layout, overlap));
		// An action with a target has the most buttons, and a rule without a card has the widest.
		final target:EditorRuleTarget = {address: DoCardAddress(0), index: 0, reference: {id: new ScenarioId("thing"), role: WorldObjectFlowReference}};
		final spoken:EditorRuleTarget = {address: DoCardAddress(0), index: 0, reference: {id: new ScenarioId("words"), role: DialogueFlowReference}};
		for (example in sampleRuleActions(names[2], item))
			for (target in [target, spoken]) {
				final marked:EditorRuleCard = {
					word: example.word,
					part: example.part,
					text: example.text,
					picture: example.picture,
					target: target
				};
				for (button in editorRuleBar(layout, marked))
					box("rule button", editorRuleActionText(catalog, locale, button.action), editorButtonText(button.place, size, false));
			}
		final written:EditorRuleCard = {
			word: ThenWord,
			part: ActionPart(0),
			text: AsTextCard(EffectMessage, []),
			picture: TextPicture,
			target: null
		};
		for (button in editorRuleBar(layout, written).concat(editorRuleBar(layout, null)))
			box("rule button", editorRuleActionText(catalog, locale, button.action), editorButtonText(button.place, size, false));
	}

	/** Measure the word below the picture of one large tool. */
	function tool(text:String, area:HudRectangle, size:Int):Void
		line("editor tool", text, area.width - 12, size);

	/** Measure the messages, the name help, and the panels of the editor. */
	function measureEditorStatus(catalog:RuntimeUiCatalog, locale:LocaleCursor, width:Int, height:Int):Void {
		final layout = editorLayout(width, height);
		final sentence = layout.sentence;
		for (message in [
			UiMessage.EditorInvalid,
			UiMessage.EditorSaved,
			UiMessage.EditorSaveFailed,
			UiMessage.EditorRuleNameRefused,
			UiMessage.EditorSaveUnreadable,
			UiMessage.EditorTestStopped,
			UiMessage.EditorToolNeedsAsset,
			UiMessage.EditorToolNeedsAdjacentCell,
			UiMessage.EditorToolNeedsWaveSpace,
			UiMessage.EditorToolNeedsSelection,
			UiMessage.PlaceBlocked
		])
			box("editor message", catalog.text(locale, message), sentence);
		final number = '${CreatorWorldStore.MAXIMUM_WORLDS}';
		for (message in [WorldUiMessage.SavedAsMessage, WorldUiMessage.FullMessage])
			box("editor message", catalog.format(locale, message.messageId(), [number]), sentence);
		final nameHelp = catalog.format(locale, EditorFlowUiMessage.NameHelpMessage.messageId(), []);
		box("object name refused",
			'${catalog.text(locale, UiMessage.EditorObjectNameRefused)} ${catalog.format(locale, EditorScreenMessage.SayThingLetters.messageId(), [])}',
			sentence);
		box("pick object", catalog.format(locale, EditorFlowUiMessage.PickObjectMessage.messageId(), []), sentence);
		final panel = flowDefinitionPanelArea(width, height);
		box("rule name title", catalog.format(locale, EditorFlowUiMessage.RenameMessage.messageId(), []), ruleNameTitleText(panel));
		box("rule name help", nameHelp, ruleNameHelpText(panel));
		box("rule name refused", catalog.text(locale, UiMessage.EditorRuleNameRefused), refusedRuleNameText(panel));
		for (message in [
			UiMessage.EditorTextHelp,
			UiMessage.EditorTextClean,
			UiMessage.EditorTextDirty,
			UiMessage.EditorTextInvalid,
			UiMessage.EditorSaveTextWaiting
		])
			box("text workspace", catalog.text(locale, message), CaxecraftEditorScreen.textWorkspaceLine(width, 0));
		// Longer than the longest name that the game shows, so the worst case is here.
		final name = new ScenarioId("rule.signal-flame-completes-the-tune-with-lantern");
		final question = editorRuleLineText(layout, editorRuleRoom(layout).bar);
		for (message in [EditorRuleMessage.HowBeginsMessage, EditorRuleMessage.WhatHappensMessage])
			box("question about a new rule", catalog.format(locale, message.messageId(), []), question);
		line("new rule", catalog.format(locale, EditorRuleMessage.NewRuleMessage.messageId(), []), editorRuleRoom(layout).part.width - 8,
			layout.compact ? 14 : 16);
		for (message in [
			EditorScreenMessage.SayTalkIsHere,
			EditorScreenMessage.SayNoRuleBegins,
			EditorScreenMessage.SayRuleForAll,
			EditorScreenMessage.SayFinishRule,
			EditorScreenMessage.SayNoMoreRoom
		])
			box("hint about a new rule", catalog.format(locale, message.messageId(), []), sentence);
		for (message in [
			EditorScreenMessage.SayStillInTalk,
			EditorScreenMessage.SayStillInRule,
			EditorScreenMessage.SayStillInOtherRules
		])
			box("still used", stillUsedText(catalog, locale, message, name), sentence);
		box("words are copied", catalog.format(locale, EditorScreenMessage.SayWordsCopied.messageId(), []), sentence);
		box("one start", catalog.format(locale, EditorScreenMessage.SayOneStart.messageId(), []), sentence);
		box("one companion", catalog.format(locale, EditorScreenMessage.SayOneCompanion.messageId(), []), sentence);
		box("late talk", lostTalkText(catalog, locale, {rule: name, dialogue: name}), sentence);
		for (diagnostic in [
			FlowRuntimeDiagnostic.LimitExceeded(FlowExecutionLimit.ScheduledWork, 1, name),
			FlowRuntimeDiagnostic.LimitExceeded(FlowExecutionLimit.FixedTickEpochs, 1, name),
			FlowRuntimeDiagnostic.InvalidRuntimeReference(name),
			FlowRuntimeDiagnostic.InvalidRuntimeAction(name)
		])
			box("stopped rule", stoppedRuleText(catalog, locale, stoppedAt(diagnostic, name)), sentence);
	}

	/** Describe a stopped rule. The message uses only the reason and the name. */
	static function stoppedAt(diagnostic:FlowRuntimeDiagnostic, rule:ScenarioId):FlowFailure
		return {
			diagnostic: diagnostic,
			rule: rule,
			disposition: FlowFailureDisposition.TerminalFaultRetainedPrefix,
			attempted: 0,
			completedRules: 0,
			completedActions: 0,
			presentationEvents: 0,
			traceEntries: 0
		};

	/** Measure every text that one level can show. */
	function measureLevel(scenario:Scenario, catalog:RuntimeUiCatalog, locale:LocaleCursor, localeName:String, width:Int, height:Int):Void {
		final language = new LocaleId(localeName);
		final hud = hudLayout(width, height, Inventory.SLOT_COUNT);
		final modal = hudModalLayout(width, height, false);
		final pause = hudModalLayout(width, height, true).pause;
		final noticeSize = hud.compact ? 13 : 15;
		final action = hudNoticeText(hud.action, noticeSize);
		final alert = hudNoticeText(hud.alert, noticeSize);
		final title = textOf(scenario, scenario.title, language);
		box("level title", title, hudLevelTitleText(hud));
		box("copied level", catalog.format(locale, WorldUiMessage.CopyMessage.messageId(), [title]), myWorldsNameText(myWorldsLayout(width, height, 1, 0), 0));
		line("campaign level", title, CampaignMenu.CARD_TEXT_WIDTH, CampaignMenu.LEVEL_TEXT_SIZE);
		final tagline = messageOf(scenario, "adventure_tagline", language);
		line("title tagline", tagline, width - TitleMenu.SIDE_MARGIN * 2, TitleMenu.TAGLINE_TEXT_SIZE);
		box("campaign tagline", tagline, CampaignMenu.taglineText(campaignMenuLayout(width, height, 1, 0)));
		for (objective in scenario.story.objectives)
			box("goal", textOf(scenario, objective.title, language), hudObjectiveText(hud));
		for (entry in scenario.story.journal) {
			box("note title", textOf(scenario, entry.title, language), hudJournalTitleText(pause));
			box("note", textOf(scenario, entry.body, language), hudJournalBodyText(pause));
		}
		for (speaker in scenario.story.speakerNames)
			box("speaker", textOf(scenario, speaker.name, language), hudSpeakerText(modal));
		for (dialogue in scenario.story.dialogues)
			for (spoken in dialogue.lines) {
				final text = textOf(scenario, spoken.text, language);
				// The game takes the smaller letters when the normal ones do not fit.
				box("dialogue", text, hudDialogueText(modal, !ui.fits(text, hudDialogueText(modal, false))));
			}
		for (message in [
			GameplayMessage.EnemyAlert,
			GameplayMessage.EnemyWindup,
			GameplayMessage.EnemyHitWarning,
			GameplayMessage.EnemyVulnerable
		])
			box("enemy alert", messageOf(scenario, gameplayMessageId(message).text(), language), alert);
		for (message in [
			GameplayMessage.BerryStackFull,
			GameplayMessage.BlockStackFull,
			GameplayMessage.ItemOnGround,
			GameplayMessage.EnemyDroppedItems,
			GameplayMessage.AttackHit,
			GameplayMessage.PickupOne,
			GameplayMessage.PickupMany,
			GameplayMessage.RecoveryUsed,
			GameplayMessage.RecoveryEmpty,
			GameplayMessage.GuideTalk,
			GameplayMessage.ObjectUse
		])
			box("action notice", messageOf(scenario, gameplayMessageId(message).text(), language), action);
		final gamepadKey = catalog.text(locale, UiMessage.InteractionControlGamepad);
		for (message in [GameplayMessage.GuideTalk, GameplayMessage.ObjectUse]) {
			final text = messageOf(scenario, gameplayMessageId(message).text(), language);
			if (text.length > 0)
				box("action notice", gamepadInteractionPrompt(text, gamepadKey), action);
		}
		// Near an object with a name, the prompt adds the name, as in `drawActionNotice`.
		final use = messageOf(scenario, gameplayMessageId(GameplayMessage.ObjectUse).text(), language);
		for (object in scenario.objects)
			switch object.placement {
				case StatefulObject(_, _, _):
					for (speaker in scenario.story.speakerNames)
						if (speaker.speaker.text() == object.id.text()) {
							final named = use + ": " + textOf(scenario, speaker.name, language);
							box("named prompt", named, action);
							box("named prompt", gamepadInteractionPrompt(named, gamepadKey), action);
						}
				case _:
			}
	}

	/** Compare one text with its box. Empty text needs no room. */
	function box(place:String, text:String, area:HudTextBox):Void {
		if (text.length == 0)
			return;
		measured++;
		if (!ui.fits(text, area)) {
			misfits++;
			Sys.println('misfit: $place size=${area.size} box=${area.width}x${area.height} lines=${ui.wrap(text, area.size, area.width).length} width=${ui.width(text, area.size)} text=$text');
		}
	}

	/** Measure the same captions as the renderer, including the widest signed seed. */
	function measureEnvironment(catalog:RuntimeUiCatalog, locale:LocaleCursor, width:Int, height:Int):Void {
		final panel = editorEnvironmentPanel(width, height);
		final row = editorEnvironmentRow(panel, 0);
		final steps = editorEnvironmentSteps(row, false);
		final words = steps.less.x - row.x - 18;
		final digits = steps.more.x - steps.less.x - steps.less.width - 4;
		final size = row.width >= 420 ? 20 : 16;
		var control = firstEnvironmentControl();
		for (index in 0...17) {
			final label = CaxecraftEditorScreen.environmentControlLabel(catalog, locale, control);
			line("environment label", label, words, dialogTextSize(ui, label, size, words));
			control = moveEnvironmentControl(control, EditorEnvironmentDirection.Increase);
		}
		for (seed in ["-2147483648", "2147483647"])
			line("cloud seed", seed, digits, dialogTextSize(ui, seed, size, digits));
		final toggle = editorEnvironmentSteps(row, true);
		for (message in [UiMessage.EditorEnvironmentOn, UiMessage.EditorEnvironmentOff])
			line("environment switch", catalog.text(locale, message), toggle.less.width - 10, 20);
	}

	/** Compare one single line with a width. */
	function line(place:String, text:String, width:Int, size:Int):Void
		box(place, text, {
			x: 0,
			y: 0,
			width: width,
			height: size,
			size: size,
			lineHeight: size,
			centered: false
		});

	/** Read one level without starting its rules. */
	static function readScenario(store:ContentPackageStore, path:String):Null<Scenario> {
		return switch store.read(path) {
			case PackageBytesRejected(_): null;
			case PackageBytesRead(content):
				switch ScenarioLexer.read(content.bytes) {
					case ReadError(_): null;
					case ReadOk(records):
						switch ScenarioParser.parse(records) {
							case ReadError(_): null;
							case ReadOk(parsed): parsed.candidate;
						}
				}
		};
	}

	/** Resolve one authored text in one language. */
	static function textOf(scenario:Scenario, value:ScenarioText, language:LocaleId):String {
		return switch value {
			case Literal(text): text;
			case Message(id): messageOf(scenario, id.text(), language);
		};
	}

	/** Resolve one message, or empty text when the level does not have it. */
	static function messageOf(scenario:Scenario, id:String, language:LocaleId):String {
		final text = resolveScenarioMessage(scenario.messages, language, new MessageId(id));
		return text == null ? "" : text;
	}
}
#end
