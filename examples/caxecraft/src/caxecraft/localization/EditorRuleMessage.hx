package caxecraft.localization;

import caxecraft.scenario.MessageId;

/**
 * Names the words of the rule cards, which read as one sentence.
 *
 * Why: a child reads WHEN, ONLY IF, and THEN one below another. Each card is therefore a
 * part of a sentence and not a technical label. The labels of `EditorFlowUiMessage` stay
 * for the panels that show every technical detail.
 *
 * How: the texts are templates in `locales/ui.json`. A name that a player wrote stands in
 * quotes, because no language can know its article or gender. The words for the state of a
 * thing come from the name of the state, so a content pack adds a state together with its
 * words; `editorRuleStateMessage` builds that key.
 */
enum abstract EditorRuleMessage(String) {
	var WhenWordMessage = "editor.rule.word.when";
	var OnlyIfWordMessage = "editor.rule.word.only-if";
	var AndWordMessage = "editor.rule.word.and";
	var ThenWordMessage = "editor.rule.word.then";
	var UseMessage = "editor.rule.when.use";
	var TalkMessage = "editor.rule.when.talk";
	var EnterMessage = "editor.rule.when.enter";

	/** The same two events when also a character or an enemy starts the rule. */
	var SomebodyEntersMessage = "editor.rule.when.enter.somebody";

	var SomebodyLeavesMessage = "editor.rule.when.leave.somebody";
	var LeaveMessage = "editor.rule.when.leave";
	var DefeatMessage = "editor.rule.when.defeat";
	var CollectMessage = "editor.rule.when.collect";
	var HaveItemMessage = "editor.rule.if.item";
	var HaveItemsMessage = "editor.rule.if.items";
	var GoalActiveMessage = "editor.rule.if.goal-active";
	var GoalDoneMessage = "editor.rule.if.goal-done";
	var OtherStateMessage = "editor.rule.state.is";
	var SaysMessage = "editor.rule.then.says";
	var SaysMoreMessage = "editor.rule.then.says-more";
	var ReadMessage = "editor.rule.then.read";
	var ReadMoreMessage = "editor.rule.then.read-more";
	var NewGoalMessage = "editor.rule.then.goal-new";
	var FinishGoalMessage = "editor.rule.then.goal-done";
	var TravelMessage = "editor.rule.then.travel";
	var GetItemMessage = "editor.rule.then.item";
	var GetItemsMessage = "editor.rule.then.items";
	var AppearsMessage = "editor.rule.then.appears";
	var DisappearsMessage = "editor.rule.then.disappears";
	var ChangeStateMessage = "editor.rule.state.becomes";

	/** The thing or the goal of a card was removed. */
	var GoneMessage = "editor.rule.gone";

	/** The sentences of a talk were removed. */
	var GoneWordsMessage = "editor.rule.gone-words";

	/** Something inside a part that only the text can change was removed. */
	var GoneInTextMessage = "editor.rule.gone-in-text";

	var OnceMessage = "editor.rule.repeat.once";
	var AlwaysMessage = "editor.rule.repeat.always";
	var WaitMessage = "editor.rule.repeat.wait";
	var ActorOnceMessage = "editor.rule.repeat.actor-once";
	var ActorWaitMessage = "editor.rule.repeat.actor-wait";

	/** Head of one rule with its number among the rules of the thing. */
	var RuleNumberMessage = "editor.rule.number";

	var SharedRuleNumberMessage = "editor.rule.shared-number";

	var AddThenMessage = "editor.rule.add.then";
	var AddOnlyIfMessage = "editor.rule.add.only-if";
	var ChooseMessage = "editor.rule.choose";

	/** Shown below the rules while no card is marked. */
	var TapHintMessage = "editor.rule.tap-hint";

	// Simple words for the parts that only the text of the level can change.
	var NoteChangesMessage = "editor.rule.text.when.note";
	var GoalChangesMessage = "editor.rule.text.when.goal";
	var BlockChangesMessage = "editor.rule.text.when.block";
	var UseItemMessage = "editor.rule.text.when.use-item";
	var SignalComesMessage = "editor.rule.text.when.signal";
	var ClockRingsMessage = "editor.rule.text.when.timer";
	var LevelBeginsMessage = "editor.rule.text.when.level";
	var ExitUsedMessage = "editor.rule.text.when.exit";
	var AlwaysTrueMessage = "editor.rule.text.if.always";
	var AllTrueMessage = "editor.rule.text.if.all";
	var NotAllTrueMessage = "editor.rule.text.if.not-all";
	var OneTrueMessage = "editor.rule.text.if.any";
	var NoneTrueMessage = "editor.rule.text.if.none";
	var NotSoMessage = "editor.rule.text.if.not-so";
	var RemembersMessage = "editor.rule.text.if.note";
	var NotRemembersMessage = "editor.rule.text.if.no-note";
	var RemembersAsMessage = "editor.rule.text.if.note-as";
	var CountIsMessage = "editor.rule.text.if.count-is";
	var CountIsNotMessage = "editor.rule.text.if.count-is-not";
	var CountUnderMessage = "editor.rule.text.if.count-under";
	var CountUpToMessage = "editor.rule.text.if.count-up-to";
	var CountOverMessage = "editor.rule.text.if.count-over";
	var CountFromMessage = "editor.rule.text.if.count-from";
	var NotLikeThisMessage = "editor.rule.text.if.state-not";
	var HaveNotMessage = "editor.rule.text.if.no-item";
	var NumberHeldMessage = "editor.rule.text.if.number-held";
	var GoalSecretMessage = "editor.rule.text.if.goal-secret";
	var GoalFailedMessage = "editor.rule.text.if.goal-failed";
	var NearMessage = "editor.rule.text.if.near";
	var BuildModeMessage = "editor.rule.text.if.build-mode";
	var AdventureModeMessage = "editor.rule.text.if.adventure-mode";
	var DidItMessage = "editor.rule.text.if.actor";
	var PlayerDidItMessage = "editor.rule.text.if.player";
	var RushedMessage = "editor.rule.text.if.rushed";
	var NotRushedMessage = "editor.rule.text.if.not-rushed";
	var JournalMessage = "editor.rule.text.then.journal";
	var RememberMessage = "editor.rule.text.then.note";
	var ForgetMessage = "editor.rule.text.then.forget";
	var RememberAsMessage = "editor.rule.text.then.note-as";
	var SetCountMessage = "editor.rule.text.then.count";
	var AddCountMessage = "editor.rule.text.then.count-add";
	var OtherGetsMessage = "editor.rule.text.then.gets";
	var OtherLosesMessage = "editor.rule.text.then.loses";
	var LoseItemMessage = "editor.rule.text.then.lose";
	var CheckpointMessage = "editor.rule.text.then.checkpoint";
	var HideGoalMessage = "editor.rule.text.then.goal-secret";
	var FailGoalMessage = "editor.rule.text.then.goal-failed";
	var EffectMessage = "editor.rule.text.then.effect";
	var SendSignalMessage = "editor.rule.text.then.signal";
	var LaterMessage = "editor.rule.text.then.later";
	var StepsMessage = "editor.rule.text.then.steps";
	var ChanceMessage = "editor.rule.text.then.chance";

	/** Last row of the list of the world: the rules that no thing shows. */
	var OtherRulesMessage = "editor.rule.others";

	/** Says on that page why these rules stand there. */
	var OtherRulesHintMessage = "editor.rule.others-hint";

	/** Button that opens the sentences of a card. */
	var ChangeWordsMessage = "editor.rule.words";

	/** Button that goes from the sentences back to the rule. */
	var BackToRuleMessage = "editor.rule.back";

	/** Several places show these sentences, and a change gives this one its own copy. */
	var OnlyHereMessage = "editor.rule.only-here";

	/** Button for a new rule about the chosen thing. */
	var NewRuleMessage = "editor.rule.new";

	/** Question above the list of beginnings. */
	var HowBeginsMessage = "editor.rule.new.begins";

	/** Question above the list of what can happen. */
	var WhatHappensMessage = "editor.rule.new.happens";

	/** Choices of a new action: words of a character, words of nobody, and the older list. */
	var SaySomethingMessage = "editor.rule.new.says";

	var ReadSomethingMessage = "editor.rule.new.reads";
	var SomethingElseMessage = "editor.rule.new.other";

	/** Read this stable key as a message of the catalog. */
	public inline function messageId():MessageId
		return new MessageId(this);
}

/** Return every fixed key, so that the tests can find a missing text. */
function allEditorRuleMessages():Array<EditorRuleMessage>
	return [
		WhenWordMessage,
		OnlyIfWordMessage,
		AndWordMessage,
		ThenWordMessage,
		UseMessage,
		TalkMessage,
		EnterMessage,
		LeaveMessage,
		SomebodyEntersMessage,
		SomebodyLeavesMessage,
		DefeatMessage,
		CollectMessage,
		HaveItemMessage,
		HaveItemsMessage,
		GoalActiveMessage,
		GoalDoneMessage,
		OtherStateMessage,
		SaysMessage,
		SaysMoreMessage,
		ReadMessage,
		ReadMoreMessage,
		NewGoalMessage,
		FinishGoalMessage,
		TravelMessage,
		GetItemMessage,
		GetItemsMessage,
		AppearsMessage,
		DisappearsMessage,
		ChangeStateMessage,
		GoneMessage,
		GoneWordsMessage,
		GoneInTextMessage,
		OnceMessage,
		AlwaysMessage,
		WaitMessage,
		ActorOnceMessage,
		ActorWaitMessage,
		RuleNumberMessage,
		SharedRuleNumberMessage,
		AddThenMessage,
		AddOnlyIfMessage,
		ChooseMessage,
		TapHintMessage,
		NoteChangesMessage,
		GoalChangesMessage,
		BlockChangesMessage,
		UseItemMessage,
		SignalComesMessage,
		ClockRingsMessage,
		LevelBeginsMessage,
		ExitUsedMessage,
		AlwaysTrueMessage,
		AllTrueMessage,
		NotAllTrueMessage,
		OneTrueMessage,
		NoneTrueMessage,
		NotSoMessage,
		RemembersMessage,
		NotRemembersMessage,
		RemembersAsMessage,
		CountIsMessage,
		CountIsNotMessage,
		CountUnderMessage,
		CountUpToMessage,
		CountOverMessage,
		CountFromMessage,
		NotLikeThisMessage,
		HaveNotMessage,
		NumberHeldMessage,
		GoalSecretMessage,
		GoalFailedMessage,
		NearMessage,
		BuildModeMessage,
		AdventureModeMessage,
		DidItMessage,
		PlayerDidItMessage,
		RushedMessage,
		NotRushedMessage,
		JournalMessage,
		RememberMessage,
		ForgetMessage,
		RememberAsMessage,
		SetCountMessage,
		AddCountMessage,
		OtherGetsMessage,
		OtherLosesMessage,
		LoseItemMessage,
		CheckpointMessage,
		HideGoalMessage,
		FailGoalMessage,
		EffectMessage,
		SendSignalMessage,
		LaterMessage,
		StepsMessage,
		ChanceMessage,
		OtherRulesMessage,
		OtherRulesHintMessage,
		ChangeWordsMessage,
		BackToRuleMessage,
		OnlyHereMessage,
		NewRuleMessage,
		HowBeginsMessage,
		WhatHappensMessage,
		SaySomethingMessage,
		ReadSomethingMessage,
		SomethingElseMessage
	];

/** Return how many values one text takes. */
function editorRuleArgumentCount(message:EditorRuleMessage):Int
	return switch message {
		case UseMessage | TalkMessage | EnterMessage | LeaveMessage | SomebodyEntersMessage | SomebodyLeavesMessage | DefeatMessage | CollectMessage |
			HaveItemMessage | GoalActiveMessage | GoalDoneMessage | ReadMessage | NewGoalMessage | FinishGoalMessage | TravelMessage | GetItemMessage |
			AppearsMessage | DisappearsMessage | WaitMessage | ActorWaitMessage | RuleNumberMessage | SharedRuleNumberMessage | NoteChangesMessage |
			GoalChangesMessage | BlockChangesMessage | UseItemMessage | SignalComesMessage | ClockRingsMessage | ExitUsedMessage | AllTrueMessage |
			NotAllTrueMessage | OneTrueMessage | NoneTrueMessage | RemembersMessage | NotRemembersMessage | HaveNotMessage | GoalSecretMessage |
			GoalFailedMessage | DidItMessage | JournalMessage | RememberMessage | ForgetMessage | CheckpointMessage | HideGoalMessage | FailGoalMessage |
			SendSignalMessage | LaterMessage | StepsMessage | ChanceMessage | OtherRulesMessage | SaySomethingMessage: 1;
		case HaveItemsMessage | GetItemsMessage | OtherStateMessage | ChangeStateMessage | SaysMessage | ReadMoreMessage | RemembersAsMessage |
			CountIsMessage | CountIsNotMessage | CountUnderMessage | CountUpToMessage | CountOverMessage | CountFromMessage | NotLikeThisMessage |
			NumberHeldMessage | NearMessage | RememberAsMessage | SetCountMessage | AddCountMessage | LoseItemMessage: 2;
		case SaysMoreMessage | OtherGetsMessage | OtherLosesMessage: 3;
		case _: 0;
	};

/** Name the words for one state: how a thing is now, or how it changes. */
function editorRuleStateMessage(state:String, changes:Bool):MessageId
	return new MessageId((changes ? "editor.rule.state.becomes." : "editor.rule.state.is.") + state);
