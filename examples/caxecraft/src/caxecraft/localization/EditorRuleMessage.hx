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

	/** A part of a rule that has no card of its own. */
	var AsTextMessage = "editor.rule.as-text";

	/** The thing, the words, or the goal of a card was removed. */
	var GoneMessage = "editor.rule.gone";

	var GoneInTextMessage = "editor.rule.gone-in-text";

	var OnceMessage = "editor.rule.repeat.once";
	var AlwaysMessage = "editor.rule.repeat.always";
	var WaitMessage = "editor.rule.repeat.wait";
	var ActorOnceMessage = "editor.rule.repeat.actor-once";
	var ActorWaitMessage = "editor.rule.repeat.actor-wait";

	/** Head of one rule with its number among the rules of the thing. */
	var RuleNumberMessage = "editor.rule.number";

	var AddThenMessage = "editor.rule.add.then";
	var AddOnlyIfMessage = "editor.rule.add.only-if";
	var ChooseMessage = "editor.rule.choose";

	/** Shown below the rules while no card is marked. */
	var TapHintMessage = "editor.rule.tap-hint";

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
		AsTextMessage,
		GoneMessage,
		GoneInTextMessage,
		OnceMessage,
		AlwaysMessage,
		WaitMessage,
		ActorOnceMessage,
		ActorWaitMessage,
		RuleNumberMessage,
		AddThenMessage,
		AddOnlyIfMessage,
		ChooseMessage,
		TapHintMessage
	];

/** Return how many values one text takes. */
function editorRuleArgumentCount(message:EditorRuleMessage):Int
	return switch message {
		case UseMessage | TalkMessage | EnterMessage | LeaveMessage | DefeatMessage | CollectMessage | HaveItemMessage | GoalActiveMessage | GoalDoneMessage |
			ReadMessage | NewGoalMessage | FinishGoalMessage | TravelMessage | GetItemMessage | AppearsMessage | DisappearsMessage | AsTextMessage |
			WaitMessage | ActorWaitMessage | RuleNumberMessage: 1;
		case HaveItemsMessage | GetItemsMessage | OtherStateMessage | ChangeStateMessage | SaysMessage | ReadMoreMessage: 2;
		case SaysMoreMessage: 3;
		case _: 0;
	};

/** Name the words for one state: how a thing is now, or how it changes. */
function editorRuleStateMessage(state:String, changes:Bool):MessageId
	return new MessageId((changes ? "editor.rule.state.becomes." : "editor.rule.state.is.") + state);
