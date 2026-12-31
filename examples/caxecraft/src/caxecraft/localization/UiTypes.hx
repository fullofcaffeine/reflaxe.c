package caxecraft.localization;

import caxecraft.scenario.LocaleId;

/**
	Closed identities shared by runtime UI data and its typed Haxe consumers.

	Each message value is only a stable lookup key used by a real call site. The
	JSON catalog independently owns membership, canonical order, and translated
	prose, so adding or reordering data never requires a parallel code table. This
	module owns no player-visible text, filesystem path, rendering behavior, or
	package selection.
**/
/** Locale position inside one admitted runtime catalog. */
enum abstract LocaleCursor(Int) {
	var Locale0 = 0;
	var Locale1 = 1;
}

/**
	Return the name of this language in the texts of a level.

	The game shows a level in this language, and the editor changes the words of the
	same one. So both ask here.
**/
function scenarioLocale(locale:LocaleCursor):LocaleId
	return switch locale {
		case Locale0: new LocaleId("en");
		case Locale1: new LocaleId("es-mx");
		case _: new LocaleId("en");
	};

/** Stable catalog key understood by one typed application call site. */
enum abstract UiMessage(String) {
	var AnswerCloseGame = "answer_close_game";
	var AnswerEraseAndStart = "answer_erase_and_start";
	var AnswerGoToMenu = "answer_go_to_menu";
	var AnswerKeepBuilding = "answer_keep_building";
	var AnswerKeepPlaying = "answer_keep_playing";
	var AquaticGearEquipped = "aquatic_gear_equipped";
	var CapturePrompt = "capture_prompt";
	var CapturePromptGamepad = "capture_prompt_gamepad";
	var Controls = "controls";
	var ControlsFlight = "controls_flight";
	var ControlsFlightGamepad = "controls_flight_gamepad";
	var ControlsGamepad = "controls_gamepad";
	var ControlsWater = "controls_water";
	var ControlsWaterGamepad = "controls_water_gamepad";
	var DebugDraws = "debug_draws";
	var DebugFrame = "debug_frame";
	var DebugTick = "debug_tick";
	var DebugVisible = "debug_visible";
	var EditorAdvanced = "editor_advanced";
	var EditorBack = "editor_back";
	var EditorAssetBrowser = "editor_asset_browser";
	var EditorAssetCategoryEnemy = "editor_asset_category_enemy";
	var EditorAssetCategoryItem = "editor_asset_category_item";
	var EditorAssetCategoryMechanism = "editor_asset_category_mechanism";
	var EditorAssetCategoryNpc = "editor_asset_category_npc";
	var EditorAssetCategoryTerrain = "editor_asset_category_terrain";
	var EditorAssetClose = "editor_asset_close";
	var EditorAssetEmpty = "editor_asset_empty";
	var EditorAssetSearch = "editor_asset_search";
	var EditorAssetShortcut = "editor_asset_shortcut";
	var EditorFirstSentence = "editor_first_sentence";
	var EditorInvalid = "editor_invalid";
	var EditorToolNeedsAdjacentCell = "editor_tool_needs_adjacent_cell";
	var EditorToolNeedsAsset = "editor_tool_needs_asset";
	var EditorToolNeedsSelection = "editor_tool_needs_selection";
	var EditorToolNeedsWaveSpace = "editor_tool_needs_wave_space";
	var EditorRedo = "editor_redo";
	var EditorTest = "editor_test";
	var EditorTestStopped = "editor_test_stopped";
	var EditorText = "editor_text";
	var EditorTextAddLine = "editor_text_add_line";
	var EditorTextApply = "editor_text_apply";
	var EditorTextClean = "editor_text_clean";
	var EditorTextClose = "editor_text_close";
	var EditorTextComplete = "editor_text_complete";
	var EditorTextDeleteLine = "editor_text_delete_line";
	var EditorTextDiscard = "editor_text_discard";
	var EditorTextDiscardQuestion = "editor_text_discard_question";
	var EditorTextDirty = "editor_text_dirty";
	var EditorTextHelp = "editor_text_help";
	var EditorTextInvalid = "editor_text_invalid";
	var EditorTextJump = "editor_text_jump";
	var EditorTextReset = "editor_text_reset";
	var EditorTextTitle = "editor_text_title";
	var EditorUndo = "editor_undo";
	var ExitForAdventure = "exit_for_adventure";
	var GoalReached = "goal_reached";
	var EditorBackRules = "editor_back_rules";
	var EditorLastRun = "editor_last_run";
	var EditorPickWhen = "editor_pick_when";
	var EditorPickIf = "editor_pick_if";
	var EditorPickThen = "editor_pick_then";
	var EditorGuideTitle = "editor_guide_title";
	var EditorLayerTip = "editor_layer_tip";
	var GuideBuild = "guide_build";
	var HintBuild = "hint_build";
	var GuideLayers = "guide_layers";
	var HintLayers = "hint_layers";
	var GuideThings = "guide_things";
	var HintThings = "hint_things";
	var GuideChange = "guide_change";
	var HintChange = "hint_change";
	var GuideArea = "guide_area";
	var HintArea = "hint_area";
	var GuideRules = "guide_rules";
	var HintRules = "hint_rules";
	var GuideWhen = "guide_when";
	var HintWhen = "hint_when";
	var GuideThen = "guide_then";
	var HintThen = "hint_then";
	var GuideTarget = "guide_target";
	var HintTarget = "hint_target";
	var GuideSay = "guide_say";
	var HintSay = "hint_say";
	var GuidePlay = "guide_play";
	var HintPlay = "hint_play";
	var GuideSave = "guide_save";
	var HintSave = "hint_save";
	var GuideSky = "guide_sky";
	var HintSky = "hint_sky";
	var GuideAdvanced = "guide_advanced";
	var HintAdvanced = "hint_advanced";
	var EditorWorldLog = "editor_world_log";
	var HealthFull = "health_full";
	var InteractionControlGamepad = "interaction_control_gamepad";
	var ItemTaken = "item_taken";
	var PickupAction = "pickup_action";
	var MenuAdventure = "menu_adventure";
	var MenuCreative = "menu_creative";
	var MenuEditor = "menu_editor";
	var MenuInstructions = "menu_instructions";
	var MenuInstructionsGamepad = "menu_instructions_gamepad";
	var MyWorldsHelp = "my_worlds_help";
	var MyWorldsNoFolder = "my_worlds_no_folder";
	var MyWorldsStartFailed = "my_worlds_start_failed";
	var NeedActor = "need_actor";
	var NeedActorEvent = "need_actor_event";
	var NeedBlock = "need_block";
	var NeedCrossing = "need_crossing";
	var NeedDialogue = "need_dialogue";
	var NeedEffect = "need_effect";
	var NeedEnemy = "need_enemy";
	var NeedExit = "need_exit";
	var NeedItem = "need_item";
	var NeedJournal = "need_journal";
	var NeedNested = "need_nested";
	var NeedObject = "need_object";
	var NeedObjectState = "need_object_state";
	var NeedObjective = "need_objective";
	var NeedSignal = "need_signal";
	var NeedState = "need_state";
	var NeedTimer = "need_timer";
	var PauseHelp = "pause_help";
	var PauseHelpGamepad = "pause_help_gamepad";
	var PauseTitle = "pause_title";
	var QuestionClose = "question_close";
	var QuestionCloseAdventure = "question_close_adventure";
	var QuestionCloseBuilding = "question_close_building";
	var QuestionEraseBuilding = "question_erase_building";
	var QuestionLeaveLevel = "question_leave_level";
	var SoundOff = "sound_off";
	var SoundOn = "sound_on";
	var SoundUnavailable = "sound_unavailable";
	var BuildLower = "build_lower";
	var PlaceBlocked = "place_blocked";
	var TitleFallback = "title_fallback";
	var EditorBuild = "editor_build";
	var EditorCoordinates = "editor_coordinates";
	var EditorErase = "editor_erase";
	var EditorGround = "editor_ground";
	var EditorKeepEditing = "editor_keep_editing";
	var EditorNewWorld = "editor_new_world";
	var EditorLeaveWithoutSaving = "editor_leave_without_saving";
	var EditorMaterial = "editor_material";
	var EditorMoreDetails = "editor_more_details";
	var EditorPlan = "editor_plan";
	var EditorSelect = "editor_select";
	var EditorUnsavedChanges = "editor_unsaved_changes";
	var EditorWorldList = "editor_world_list";
	var EditorCheckpoint = "editor_checkpoint";
	var EditorDelete = "editor_delete";
	var EditorDuplicate = "editor_duplicate";
	var EditorEnvironment = "editor_environment";
	var EditorEnvironmentClouds = "editor_environment_clouds";
	var EditorEnvironmentDone = "editor_environment_done";
	var EditorEnvironmentEast = "editor_environment_east";
	var EditorEnvironmentEnabled = "editor_environment_enabled";
	var EditorEnvironmentNorth = "editor_environment_north";
	var EditorEnvironmentOff = "editor_environment_off";
	var EditorEnvironmentOn = "editor_environment_on";
	var EditorEnvironmentRadius = "editor_environment_radius";
	var EditorEnvironmentSeed = "editor_environment_seed";
	var EditorEnvironmentSky = "editor_environment_sky";
	var EditorEnvironmentSouth = "editor_environment_south";
	var EditorEnvironmentSun = "editor_environment_sun";
	var EditorEnvironmentWater = "editor_environment_water";
	var EditorEnvironmentWest = "editor_environment_west";
	var EditorSave = "editor_save";
	var EditorSaveAndLeave = "editor_save_and_leave";
	var EditorSaveFailed = "editor_save_failed";
	var EditorObjectNameRefused = "editor_object_name_refused";
	var EditorRuleNameRefused = "editor_rule_name_refused";
	var EditorSaveTextWaiting = "editor_save_text_waiting";
	var EditorSaveUnreadable = "editor_save_unreadable";
	var EditorSaved = "editor_saved";
	var EditorLayer = "editor_layer";
	var EditorTrigger = "editor_trigger";
	var ConversationHelp = "conversation_help";
	var ConversationHelpGamepad = "conversation_help_gamepad";
	var ConversationNarrator = "conversation_narrator";
	var ReturnPrompt = "return_prompt";
	var ReturnPromptGamepad = "return_prompt_gamepad";
	var PlayerFallen = "player_fallen";
	var EditorCamera = "editor_camera";
	var EditorCameraWalk = "editor_camera_walk";
	var EditorCameraFly = "editor_camera_fly";
	var EditorCameraOrbit = "editor_camera_orbit";

	/** Expose the stable data key without a cast or parallel ordinal table. */
	public inline function text():String
		return this;
}
