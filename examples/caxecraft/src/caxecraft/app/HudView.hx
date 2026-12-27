package caxecraft.app;

import caxecraft.app.PauseMenu.PauseMenuView;
import caxecraft.audio.GameAudio.SoundStatus;
import caxecraft.domain.RaycastHit;
import caxecraft.domain.VitalsState;
import caxecraft.content.RuntimeLevelLoader.RuntimeLevelPresentation;
import caxecraft.gameplay.InventoryFullReason;
import caxecraft.gameplay.InventoryState;
import caxecraft.gameplay.RecoveryDecision;
import caxecraft.localization.UiTypes.LocaleCursor;
import caxecraft.localization.UiTypes.UiMessage;
import caxecraft.input.ControlPrompts.ControlPromptDevice;
import caxecraft.scenario.ScenarioId;
import caxecraft.app.InteractionPrompt.InteractionPrompt;
import caxecraft.app.ConversationFlow.ConversationState;
import caxecraft.app.EnemyRoster.EnemyAlert;

/**
	Read-only facts needed to draw one Caxecraft heads-up display (HUD) frame.

	The outer application creates this value only after the current simulation
	work is committed. The renderer can therefore inspect health, inventory,
	prompts, and short-lived feedback without receiving `GameSession`, a mutable
	storage view, or permission to change gameplay. Raylib textures live in the
	separate `HudResources` presentation value, so this view remains ordinary,
	target-neutral Haxe.

	The nested records group facts by purpose and give every call-site value a
	name. The compiler lowers these immutable records to direct C structs with no
	heap allocation. Dialogue is identified by the stable ID requested by
	CaxeFlow; the active level resolves its words. Actor position, health, and
	controller phase come from the authoritative generic session.
**/
typedef HudView = {
	/** True only after a developer explicitly toggles performance metrics. */
	final debugMetricsVisible:Bool;

	/** Performance and deterministic-clock facts shown by the debug panel. */
	final metrics:HudMetricsView;

	/** Player facts that the HUD may observe but never mutate. */
	final character:HudCharacterView;

	/** Feedback produced by committed interaction and gameplay decisions. */
	final feedback:HudFeedbackView;

	/** True when the current application screen pauses fixed simulation. */
	final paused:Bool;

	/** True when the player found a note. The buttons then stand lower, for drawing and for the mouse. */
	final hasJournal:Bool;

	/** Buttons of Pause and the open question. */
	final pauseMenu:PauseMenuView;

	/** Sound state for the Pause panel. No game rule reads it. */
	final soundStatus:SoundStatus;

	/** True when the current application screen owns relative mouse input. */
	final pointerCaptured:Bool;

	/** Available local device whose localized control hints should be shown. */
	final promptDevice:ControlPromptDevice;

	/** Last committed block-selection result. */
	final hit:RaycastHit;

	/** Selected game mode used by the current progress panel. */
	final mode:GameMode;

	/** Validated locale cursor shared by user-interface and campaign catalogs. */
	final locale:LocaleCursor;

	/** Immutable bounded inventory snapshot. */
	final inventory:InventoryState;

	/** Generic line and reveal cursor for the blocking conversation panel. */
	final conversation:Null<ConversationState>;

	/** Stable reloadable dialogue identity paired with the generic cursor. */
	final activeDialogue:Null<ScenarioId>;

	/** Authored speaker identity for the current line, or null for narration. */
	final conversationSpeaker:Null<ScenarioId>;

	/** Localized authored name, or empty text when an older pack omits one. */
	final conversationSpeakerName:String;

	/** Reloadable atlas selected by the current speaker's NPC profile. */
	final conversationPortraitAsset:String;

	/** Reloadable atlas cell selected by the current speaker's NPC profile. */
	final conversationPortraitCell:Int;

	/** Player-facing meaning of the nearest available authored interaction. */
	final interactionPrompt:InteractionPrompt;

	/** Localized name of the object that the player can use, or empty text when its level gives none. */
	final interactionName:String;

	/** Localized answer, purr, or request text of a companion, or empty text. It comes after every other notice. */
	final companionNotice:String;

	/**
		The warning that the banner announces this frame.

		`EnemyRoster.alertEnemy` takes it from the nearest standing enemy in a
		warning phase; the value is `Calm` when there is none, including in a
		level with no enemies.
	**/
	final enemyAlert:EnemyAlert;

	/** Localized words of that warning, or empty text when the banner shows none. */
	final enemyAlertText:String;

	/** Localized title from the currently published scenario. */
	final levelTitle:String;

	/** Localized initial objective selected from the same published level. */
	final objectiveTitle:String;

	/** Localized title of the latest unlocked journal entry, or empty text. */
	final journalTitle:String;

	/** Localized body of the latest unlocked journal entry, or empty text. */
	final journalBody:String;

	/** Validated message catalog selected with the same published level. */
	final presentation:RuntimeLevelPresentation;
}

/** Small debug-panel snapshot for one rendered frame. */
typedef HudMetricsView = {
	/** Terrain and water blocks admitted by the current visibility pass. */
	final visibleBlocks:Int;

	/** Terrain and water draw calls submitted for the current frame. */
	final drawCalls:Int;

	/** Number of outer display frames completed before this snapshot. */
	final renderedFrames:Int;

	/** Number of deterministic fixed simulation steps already committed. */
	final completedTicks:Int;
}

/** Player-owned values that affect HUD presentation. */
typedef HudCharacterView = {
	/** Committed horizontal world position used for nearby prompts. */
	final x:Float;

	/** Committed depth world position used for nearby prompts. */
	final z:Float;

	/** Health and temporary damage protection. */
	final vitals:VitalsState;

	/** Stable authored item code, or a negative value when no gear is equipped. */
	final aquaticEquipmentCode:Int;

	/** Whether the recent-equipment message is still visible. */
	final aquaticEquipmentVisible:Bool;

	/** Whether the latest tick moved the player at the running speed on dry ground. */
	final running:Bool;

	/** Whether the player flies now. Its mark takes the place of the running mark. */
	final flying:Bool;

	/** Whether the committed eye position is underwater. */
	final headSubmerged:Bool;

	/** Remaining deterministic breath time. */
	final breathTicks:Int;

	/** Profile-defined full breath time. */
	final maximumBreathTicks:Int;
}

/** Short-lived messages and highlights produced by committed gameplay. */
typedef HudFeedbackView = {
	/** Whether the most recent placement attempt was rejected. */
	final placementBlocked:Bool;

	/** Whether that attempt was above the level, so the sign says to build lower. */
	final placementAboveLevel:Bool;

	/** Whether the player's current strike connected. */
	final strikeHit:Bool;

	/** Whether an enemy was defeated during the feedback window. */
	final enemyDefeated:Bool;

	/** Short answer to the sound key, or the sign at an exit in Creative, or null. */
	final answerSign:Null<UiMessage>;

	/** Sign of a reached goal for the upper notice region, or null. */
	final goalSign:Null<UiMessage>;

	/** Whether a pickup message is visible. */
	final pickedUp:Bool;

	/** Quantity shown by the current pickup message. */
	final pickupAmount:Int;

	/** Typed reason the bounded inventory rejected its latest transfer. */
	final inventoryFullReason:InventoryFullReason;

	/** Typed result of the latest recovery-item decision. */
	final recoveryDecision:RecoveryDecision;

	/** Whether the recovery decision should currently be shown. */
	final recoveryVisible:Bool;

	/** Localized message about a problem in this level, or empty text. */
	final levelProblem:String;

	/** Localized small sign while the rules are stopped and no message covers it, or empty text. */
	final stoppedLevelSign:String;
}
