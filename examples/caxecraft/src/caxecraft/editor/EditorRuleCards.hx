package caxecraft.editor;

import caxecraft.editor.EditorAssetBrowser.contentLabel;
import caxecraft.editor.EditorCharacterWords.sentenceOf;
import caxecraft.editor.EditorAreaRule.isPlayerId;
import caxecraft.editor.EditorAreaRule.playerPart;
import caxecraft.editor.EditorFlowAuthoring.EditorFlowCardAddress;
import caxecraft.editor.EditorFlowAuthoring.isWorldPickableFlowRole;
import caxecraft.editor.EditorFlowCardLibrary.documentFlowReferenceChoices;
import caxecraft.editor.EditorFlowProjection.EditorFlowNestedCard;
import caxecraft.editor.EditorFlowProjection.EditorFlowRuleProjection;
import caxecraft.editor.EditorFlowProjection.flowRuleReferencesObject;
import caxecraft.editor.EditorFlowProjection.projectFlowRules;
import caxecraft.editor.EditorFlowReferences.EditorFlowReference;
import caxecraft.editor.EditorFlowReferences.collectActionFlowReferences;
import caxecraft.editor.EditorFlowReferences.collectEventFlowReferences;
import caxecraft.editor.EditorFlowReferences.collectPredicateFlowReferences;
import caxecraft.localization.EditorRuleMessage;
import caxecraft.localization.EditorRuleMessage.editorRuleStateMessage;
import caxecraft.localization.RuntimeUiCatalog;
import caxecraft.localization.UiTypes.LocaleCursor;
import caxecraft.scenario.CaxeFlow.FlowAction;
import caxecraft.scenario.CaxeFlow.FlowEvent;
import caxecraft.scenario.CaxeFlow.FlowPredicate;
import caxecraft.scenario.CaxeFlow.FlowRepeatPolicy;
import caxecraft.scenario.CaxeFlow.FlowRule;
import caxecraft.scenario.CaxeFlowRulePlanner;
import caxecraft.scenario.ContentId;
import caxecraft.scenario.LocaleId;
import caxecraft.scenario.Scenario;
import caxecraft.scenario.ScenarioId;

/**
	Shows the rules of a level as sentences of cards that a child can read.

	Why: a rule in the level names its things with IDs and has a number for its order. The
	older rows of the editor showed exactly that. A child needs "WHEN I talk to Nia" and
	"THEN the bridge goes down", so the words, the names, and the order come from here.

	How: `editorRuleSentences` turns each rule into cards. One condition of a group gets a
	card of its own, because "ONLY IF ... AND ..." is easy to read. A part that no card can
	change is an `AsTextCard`. It says in simple words what it does, and it is shown and never left out, so nobody changes a rule
	without a sign that it does more. The cards are only a view: every edit goes through
	`EditorFlowAuthoring`, and reading a rule changes nothing.

	The names and sentences of a level are resolved here, because they need the whole
	level. The words of the screen are resolved in `editorRuleCardText`, so that a longer
	name can be cut to fit without another look at the level.
**/
/** The word in front of a card. */
enum abstract EditorRuleWord(Int) {
	var WhenWord = 0;
	var OnlyIfWord = 1;

	/** A further condition. */
	var AndWord = 2;

	var ThenWord = 3;
}

/** The part of the rule that one card shows. */
enum EditorRulePart {
	EventPart;

	/** The only condition, or number `child` of a group in which all must be true. */
	ConditionPart(child:Null<Int>);

	ActionPart(index:Int);
}

/** A thing that a card names in its sentence. */
enum EditorRuleValue {
	/** A name or sentence of the level. It can be cut when the room is small. */
	LevelText(text:String);

	/** An item, which has a name in the words of the screen. */
	ItemName(type:ContentId);

	Amount(count:Int);
}

/** What stands behind the word of a card. */
enum EditorRuleCardText {
	SentenceCard(message:EditorRuleMessage, values:Array<EditorRuleValue>);

	/** The state of a thing. With `changes`, the rule gives it this state. */
	StateCard(thing:String, state:String, changes:Bool);

	/** A part that only the text can change. The sentence says in simple words what it does. */
	AsTextCard(message:EditorRuleMessage, values:Array<EditorRuleValue>);

	/**
		The card names something that the level no longer has. The kind says what the child can
		do about it, because the sentence and the buttons must agree.
	 */
	GoneCard(what:EditorRuleLoss);
}

/** What a card has lost, and so how a child repairs it. */
enum EditorRuleLoss {
	/** A thing, a goal, or another target. Choose picks a new one. */
	LostThing;

	/** The sentences of a talk. Words writes new ones. */
	LostWords;

	/** One of the facts in a part that only the text can change. The card must not hide the others. */
	LostInText;
}

/** The small picture of a card. */
enum EditorRulePicture {
	ThingPicture(id:ScenarioId);
	ItemPicture(type:ContentId);
	GoalPicture;
	TravelPicture;
	TextPicture;
}

/** One card of a rule. */
typedef EditorRuleCard = {
	final word:EditorRuleWord;
	final part:EditorRulePart;
	final text:EditorRuleCardText;
	final picture:EditorRulePicture;

	/** The thing, words, or goal that the creator can choose anew, or `null`. */
	final target:Null<EditorRuleTarget>;
}

/** Names one reference of a card for the pickers of the editor. */
typedef EditorRuleTarget = {
	final address:EditorFlowCardAddress;

	/** Position in the depth-first list of `EditorFlowReferences`. */
	final index:Int;

	final reference:EditorFlowReference;
}

/** One whole rule in the order of reading. */
typedef EditorRuleSentence = {
	final cards:Array<EditorRuleCard>;

	/** True when no card shows a condition, so the creator can add one. */
	final always:Bool;

	/**
		True when no thing of the level shows this rule on its Rules side.

		It can wait for a goal or for an item with no placed copies. The list of the world
		then shows it below "Other rules", so that each rule can be reached.
	 */
	final other:Bool;

	/** Placed copies that can start this pickup rule. These are display links only. */
	final pickups:Array<ScenarioId>;

	/** The same rule with all technical facts, for the panels that need them. */
	final rule:EditorFlowRuleProjection;
}

/** Return all rules as sentences, in the order in which they run. */
function editorRuleSentences(scenario:Scenario, locale:LocaleId):Array<EditorRuleSentence> {
	final rules:Array<FlowRule> = scenario.flow.rules.copy();
	rules.sort(CaxeFlowRulePlanner.compareRules);
	final projected = projectFlowRules(rules);
	final result:Array<EditorRuleSentence> = [];
	for (index in 0...rules.length)
		result.push(ruleSentence(rules[index], projected[index], scenario, locale));
	return result;
}

/** True when a part of the rule can only be read completely as text. */
function editorRuleHasText(sentence:EditorRuleSentence):Bool {
	for (card in sentence.cards)
		if (isRuleCardAsText(card))
			return true;
	return false;
}

/** True for a card that is only a short view of its part, also when a thing in it is gone. */
function isRuleCardAsText(card:EditorRuleCard):Bool
	return card.text.match(AsTextCard(_, _) | GoneCard(LostInText));

/**
	Write a rule condition again without one card.

	The last remaining condition stands without its group, and a rule without any condition
	always runs. `null` means that the rule does not have this condition.
**/
function withoutRuleCondition(predicate:FlowPredicate, child:Null<Int>):Null<FlowPredicate> {
	if (child == null)
		return Always;
	return switch predicate {
		case All(children) if (child >= 0 && child < children.length):
			final kept:Array<FlowPredicate> = [];
			for (index in 0...children.length)
				if (index != child)
					kept.push(children[index]);
			kept.length == 0 ? Always : kept.length == 1 ? kept[0] : All(kept);
		case _: null;
	};
}

/** Return the rows inside a card that is written as text, for example the choices of a chance. */
function editorRuleNestedCards(sentence:EditorRuleSentence, part:EditorRulePart):Array<Int> {
	final nested = sentence.rule.nestedCards;
	final result:Array<Int> = [];
	for (index in 0...nested.length)
		if (nestedBelongsTo(nested[index], part))
			result.push(index);
	return result;
}

/**
	Read an ID as a name.

	A name of a child is the ID of its thing, for example `old-bridge`. The first part of a
	ready-made ID says only which kind it is, and `n1` behind a name is its number.
**/
function editorThingName(id:ScenarioId):String {
	final parts = id.text().split(".");
	final first = parts.length > 1 && (parts[0] == "editor" || parts[0] == "zone") ? 1 : 0;
	var name = "";
	for (index in first...parts.length) {
		final part = parts[index];
		final word = index > first && index == parts.length - 1 && isNumbered(part) ? part.substr(1) : part.split("-").join(" ");
		name += name.length == 0 ? word : " " + word;
	}
	return name;
}

/**
	Write the sentence of one card without its word.

	Names that are longer than `longest` letters are cut. The words around them always stay,
	so a card with a very long name still says what happens.
**/
function editorRuleCardText(card:EditorRuleCard, catalog:RuntimeUiCatalog, locale:LocaleCursor, longest:Int):String
	return switch card.text {
		case SentenceCard(message, values):
			catalog.format(locale, message.messageId(), [for (value in values) valueText(value, catalog, locale, longest)]);
		case StateCard(thing, state, changes):
			final name = cutRuleName(thing, longest);
			final known = editorRuleStateMessage(state, changes);
			if (catalog.hasTemplate(known)) catalog.format(locale, known,
				[name]); else catalog.format(locale, (changes ? EditorRuleMessage.ChangeStateMessage : EditorRuleMessage.OtherStateMessage).messageId(),
				[name, state.split("-").join(" ")]);
		case AsTextCard(message, values):
			catalog.format(locale, message.messageId(), [for (value in values) valueText(value, catalog, locale, longest)]);
		case GoneCard(what):
			catalog.format(locale, (switch what {
				case LostThing: EditorRuleMessage.GoneMessage;
				case LostWords: EditorRuleMessage.GoneWordsMessage;
				case LostInText: EditorRuleMessage.GoneInTextMessage;
			}).messageId(), []);
	};

/**
	How many letters of a name a card shows, from the first try to the last.

	The screen takes the first length with which the sentence fits its card.
**/
function editorRuleNameLengths():Array<Int>
	return [120, 80, 60, 48, 40, 32, 26, 20, 16, 12, 8, 5];

/** Return the word in front of a card. */
function editorRuleWordText(word:EditorRuleWord, catalog:RuntimeUiCatalog, locale:LocaleCursor):String {
	final message = switch word {
		case WhenWord: EditorRuleMessage.WhenWordMessage;
		case OnlyIfWord: EditorRuleMessage.OnlyIfWordMessage;
		case AndWord: EditorRuleMessage.AndWordMessage;
		case ThenWord: EditorRuleMessage.ThenWordMessage;
	};
	return catalog.format(locale, message.messageId(), []);
}

/** Say how often a rule happens, as the last part of its sentence. */
function editorRuleRepeatText(repeat:FlowRepeatPolicy, catalog:RuntimeUiCatalog, locale:LocaleCursor):String
	return switch repeat {
		case Once: catalog.format(locale, EditorRuleMessage.OnceMessage.messageId(), []);
		case Repeat: catalog.format(locale, EditorRuleMessage.AlwaysMessage.messageId(), []);
		case Cooldown(ticks): catalog.format(locale, EditorRuleMessage.WaitMessage.messageId(), [secondsText(ticks)]);
		case OncePerActor: catalog.format(locale, EditorRuleMessage.ActorOnceMessage.messageId(), []);
		case CooldownPerActor(ticks): catalog.format(locale, EditorRuleMessage.ActorWaitMessage.messageId(), [secondsText(ticks)]);
	};

/**
	Change between "only one time" and "every time".

	`null` means that the text of the level gave the rule another way to repeat, for example
	a wait. A tap must not lose that value, so the screen opens the text instead.
**/
function nextEditorRuleRepeat(repeat:FlowRepeatPolicy):Null<FlowRepeatPolicy>
	return switch repeat {
		case Once: Repeat;
		case Repeat: Once;
		case Cooldown(_) | OncePerActor | CooldownPerActor(_): null;
	};

private function ruleSentence(rule:FlowRule, projection:EditorFlowRuleProjection, scenario:Scenario, locale:LocaleId):EditorRuleSentence {
	// The first card says this condition already.
	final said = playerPart(rule.event, rule.predicate, scenario);
	final cards:Array<EditorRuleCard> = [editorEventCard(rule.event, said >= 0, scenario, locale)];
	switch rule.predicate {
		case Always:
		case All(children):
			var before = 0;
			for (child in 0...children.length) {
				if (child != said)
					cards.push(conditionCard(children[child], child, cards.length == 1, before, scenario, locale));
				before += collectPredicateFlowReferences(children[child]).length;
			}
		case single:
			if (said < 0)
				cards.push(conditionCard(single, null, true, 0, scenario, locale));
	}
	final always = cards.length == 1;
	for (index in 0...rule.actions.length)
		cards.push(actionCard(rule.actions[index], index, scenario, locale));
	final pickups:Array<ScenarioId> = [];
	switch rule.event {
		case ItemCollected(type):
			for (object in scenario.objects)
				switch object.placement {
					case Item(placed, _, _) if (placed.text() == type.text()): pickups.push(object.id);
					case _:
				}
		case _:
	}
	return {
		cards: cards,
		always: always,
		pickups: pickups,
		other: pickups.length == 0 && !namesThing(projection, scenario),
		rule: projection
	};
}

/**
	Show a shared pickup rule on every matching item without turning a pickup
	into an explicit object reference. Deleting one copy must leave the rule
	intact for every other copy, including items acquired later.
**/
function showsRuleOn(sentence:EditorRuleSentence, thing:ScenarioId):Bool {
	for (item in sentence.pickups)
		if (item.text() == thing.text())
			return true;
	return flowRuleReferencesObject(sentence.rule, thing);
}

/** True when the rule names a specific thing that still exists. */
private function namesThing(rule:EditorFlowRuleProjection, scenario:Scenario):Bool {
	for (object in scenario.objects)
		if (flowRuleReferencesObject(rule, object.id))
			return true;
	return false;
}

/**
	Return the card of one event. A new rule offers its beginnings with the same words.

	`onlyPlayer` says if only the player can start this rule about an area. Otherwise the card
	says "somebody", because characters and enemies start it too.
**/
function editorEventCard(event:FlowEvent, onlyPlayer:Bool, scenario:Scenario, locale:LocaleId):EditorRuleCard {
	final references = collectEventFlowReferences(event);
	var text = eventAsText(event, scenario, locale);
	var picture = TextPicture;
	switch event {
		case Interact(thing):
			final talks = isCharacter(thing, scenario);
			text = SentenceCard(talks ? TalkMessage : UseMessage, [
				LevelText(talks ? editorSpeakerName(thing, scenario, locale) : editorThingName(thing))
			]);
			picture = ThingPicture(thing);
		case EnterZone(zone):
			text = SentenceCard(onlyPlayer ? EnterMessage : SomebodyEntersMessage, [LevelText(editorThingName(zone))]);
			picture = ThingPicture(zone);
		case LeaveZone(zone):
			text = SentenceCard(onlyPlayer ? LeaveMessage : SomebodyLeavesMessage, [LevelText(editorThingName(zone))]);
			picture = ThingPicture(zone);
		case EntityDefeated(entity):
			text = SentenceCard(DefeatMessage, [LevelText(editorThingName(entity))]);
			picture = ThingPicture(entity);
		case ItemCollected(item):
			text = SentenceCard(CollectMessage, [ItemName(item)]);
			picture = ItemPicture(item);
		case _:
	}
	return finishedCard(WhenWord, EventPart, text, picture, references, 0, WhenCardAddress, scenario);
}

private function conditionCard(predicate:FlowPredicate, child:Null<Int>, first:Bool, before:Int, scenario:Scenario, locale:LocaleId):EditorRuleCard {
	final references = collectPredicateFlowReferences(predicate);
	var text = conditionAsText(predicate, scenario, locale);
	var picture = TextPicture;
	switch predicate {
		case ObjectStateIs(thing, state):
			text = StateCard(editorThingName(thing), stateName(state), false);
			picture = ThingPicture(thing);
		case InventoryHas(owner, item, GreaterOrEqual, count) if (count > 0 && isPlayerId(owner, scenario)):
			text = count == 1 ? SentenceCard(HaveItemMessage, [ItemName(item)]) : SentenceCard(HaveItemsMessage, [ItemName(item), Amount(count)]);
			picture = ItemPicture(item);
		case ObjectiveIs(goal, Active):
			text = SentenceCard(GoalActiveMessage, [LevelText(goalName(goal, scenario, locale))]);
			picture = GoalPicture;
		case ObjectiveIs(goal, Complete):
			text = SentenceCard(GoalDoneMessage, [LevelText(goalName(goal, scenario, locale))]);
			picture = GoalPicture;
		case _:
	}
	return finishedCard(first ? OnlyIfWord : AndWord, ConditionPart(child), text, picture, references, before, IfCardAddress, scenario);
}

private function actionCard(action:FlowAction, index:Int, scenario:Scenario, locale:LocaleId):EditorRuleCard {
	final references = collectActionFlowReferences(action);
	var text = actionAsText(action, scenario, locale);
	var picture = TextPicture;
	switch action {
		case ShowDialogue(words):
			// This card has words of its own. Only the talk behind it is gone, so it is no part of text.
			if (isGone({id: words, role: DialogueFlowReference}, scenario))
				text = GoneCard(LostWords);
			for (dialogue in scenario.story.dialogues)
				if (dialogue.id.text() == words.text() && dialogue.lines.length > 0) {
					final line = dialogue.lines[0];
					final speaker = line.speaker;
					final said = LevelText(sentenceOf(line.text, locale, scenario));
					final count = dialogue.lines.length;
					if (speaker == null) {
						text = count == 1 ? SentenceCard(ReadMessage, [said]) : SentenceCard(ReadMoreMessage, [said, Amount(count)]);
					} else {
						final name = LevelText(editorSpeakerName(speaker, scenario, locale));
						text = count == 1 ? SentenceCard(SaysMessage, [name, said]) : SentenceCard(SaysMoreMessage, [name, said, Amount(count)]);
						picture = ThingPicture(speaker);
					}
				}
		case SetObjectState(thing, state):
			text = StateCard(editorThingName(thing), stateName(state), true);
			picture = ThingPicture(thing);
		case SetObjective(goal, Active):
			text = SentenceCard(NewGoalMessage, [LevelText(goalName(goal, scenario, locale))]);
			picture = GoalPicture;
		case SetObjective(goal, Complete):
			text = SentenceCard(FinishGoalMessage, [LevelText(goalName(goal, scenario, locale))]);
			picture = GoalPicture;
		case RequestCampaignExit(exit):
			text = SentenceCard(TravelMessage, [LevelText(editorThingName(exit))]);
			picture = TravelPicture;
		case GiveItem(owner, item, count) if (isPlayerId(owner, scenario)):
			text = count == 1 ? SentenceCard(GetItemMessage, [ItemName(item)]) : SentenceCard(GetItemsMessage, [ItemName(item), Amount(count)]);
			picture = ItemPicture(item);
		case Spawn(thing):
			text = SentenceCard(AppearsMessage, [LevelText(editorThingName(thing))]);
			picture = ThingPicture(thing);
		case Despawn(thing):
			text = SentenceCard(DisappearsMessage, [LevelText(editorThingName(thing))]);
			picture = ThingPicture(thing);
		case _:
	}
	return finishedCard(ThenWord, ActionPart(index), text, picture, references, 0, DoCardAddress(index), scenario);
}

/** Say in simple words what an event does that has no card of its own. */
private function eventAsText(event:FlowEvent, scenario:Scenario, locale:LocaleId):EditorRuleCardText
	return switch event {
		case StateChanged(note): AsTextCard(NoteChangesMessage, [LevelText(noteName(note))]);
		case ObjectiveChanged(goal): AsTextCard(GoalChangesMessage, [LevelText(goalName(goal, scenario, locale))]);
		case BlockChanged(zone, _): AsTextCard(BlockChangesMessage, [LevelText(editorThingName(zone))]);
		case UseItem(item): AsTextCard(UseItemMessage, [ItemName(item)]);
		case SignalReceived(signal): AsTextCard(SignalComesMessage, [LevelText(contentName(signal))]);
		case TimerExpired(timer): AsTextCard(ClockRingsMessage, [LevelText(noteName(timer))]);
		case LevelEntered(_): AsTextCard(LevelBeginsMessage, []);
		case CampaignExitRequested(exit): AsTextCard(ExitUsedMessage, [LevelText(editorThingName(exit))]);
		// These have cards of their own, so this sentence never shows.
		case Interact(thing) | EnterZone(thing) | LeaveZone(thing) | EntityDefeated(thing): AsTextCard(UseMessage, [LevelText(editorThingName(thing))]);
		case ItemCollected(item): AsTextCard(CollectMessage, [ItemName(item)]);
	};

/**
	Say in simple words what a condition asks that has no card of its own.

	The variables of a level are what the world remembers and counts. A "not" reads as one
	sentence with the part behind it, because a lone "not" says nothing to a child.
**/
private function conditionAsText(predicate:FlowPredicate, scenario:Scenario, locale:LocaleId):EditorRuleCardText
	return switch predicate {
		case Always: AsTextCard(AlwaysTrueMessage, []);
		case All(children): AsTextCard(AllTrueMessage, [Amount(children.length)]);
		case AnyOf(children): AsTextCard(OneTrueMessage, [Amount(children.length)]);
		case Not(child):
			switch child {
				case All(children): AsTextCard(NotAllTrueMessage, [Amount(children.length)]);
				case AnyOf(children): AsTextCard(NoneTrueMessage, [Amount(children.length)]);
				case FlagIs(note, expected): AsTextCard(expected ? NotRemembersMessage : RemembersMessage, [LevelText(noteName(note))]);
				case ObjectStateIs(thing, state): AsTextCard(NotLikeThisMessage, [LevelText(editorThingName(thing)), LevelText(contentName(state))]);
				case InventoryHas(owner, item, GreaterOrEqual, 1) if (isPlayerId(owner, scenario)): AsTextCard(HaveNotMessage, [ItemName(item)]);
				case _: AsTextCard(NotSoMessage, []);
			}
		case FlagIs(note, expected): AsTextCard(expected ? RemembersMessage : NotRemembersMessage, [LevelText(noteName(note))]);
		case CounterCompare(count, comparison, value):
			AsTextCard(switch comparison {
				case Equal: CountIsMessage;
				case NotEqual: CountIsNotMessage;
				case Less: CountUnderMessage;
				case LessOrEqual: CountUpToMessage;
				case Greater: CountOverMessage;
				case GreaterOrEqual: CountFromMessage;
			}, [LevelText(noteName(count)), Amount(value)]);
		case StateIs(note, state): AsTextCard(RemembersAsMessage, [LevelText(noteName(note)), LevelText(contentName(state))]);
		case ObjectStateIs(thing, state): AsTextCard(OtherStateMessage, [LevelText(editorThingName(thing)), LevelText(contentName(state))]);
		case InventoryHas(owner, item, _, _): AsTextCard(NumberHeldMessage, [LevelText(editorThingName(owner)), ItemName(item)]);
		case ObjectiveIs(goal, state):
			AsTextCard(switch state {
				case Hidden: GoalSecretMessage;
				case Failed: GoalFailedMessage;
				case Active: GoalActiveMessage;
				case Complete: GoalDoneMessage;
			}, [LevelText(goalName(goal, scenario, locale))]);
		case NearObject(actor, thing, _): AsTextCard(NearMessage, [LevelText(editorThingName(actor)), LevelText(editorThingName(thing))]);
		case ModeIs(Creative): AsTextCard(BuildModeMessage, []);
		case ModeIs(Adventure): AsTextCard(AdventureModeMessage, []);
		case EventActorIs(actor): isPlayerId(actor,
				scenario) ? AsTextCard(PlayerDidItMessage, []) : AsTextCard(DidItMessage, [LevelText(editorThingName(actor))]);
		case EventSweptIs(expected): AsTextCard(expected ? RushedMessage : NotRushedMessage, []);
	};

/** Say in simple words what an action does that has no card of its own. */
private function actionAsText(action:FlowAction, scenario:Scenario, locale:LocaleId):EditorRuleCardText
	return switch action {
		// Words without a sentence or a speaker still open a talk.
		case ShowDialogue(_): AsTextCard(ReadMessage, [LevelText("…")]);
		case AddJournal(entry): AsTextCard(JournalMessage, [LevelText(pageName(entry, scenario, locale))]);
		case SetFlag(note, value): AsTextCard(value ? RememberMessage : ForgetMessage, [LevelText(noteName(note))]);
		case SetCounter(count, value): AsTextCard(SetCountMessage, [LevelText(noteName(count)), Amount(value)]);
		case AddCounter(count, delta): AsTextCard(AddCountMessage, [LevelText(noteName(count)), LevelText(delta > 0 ? '+$delta' : '$delta')]);
		case SetState(note, state): AsTextCard(RememberAsMessage, [LevelText(noteName(note)), LevelText(contentName(state))]);
		case GiveItem(owner, item, count): AsTextCard(OtherGetsMessage, [LevelText(editorThingName(owner)), ItemName(item), Amount(count)]);
		case TakeItem(owner, item,
			count): isPlayerId(owner,
				scenario) ? AsTextCard(LoseItemMessage,
				[ItemName(item), Amount(count)]) : AsTextCard(OtherLosesMessage, [LevelText(editorThingName(owner)), ItemName(item), Amount(count)]);
		case Spawn(thing): AsTextCard(AppearsMessage, [LevelText(editorThingName(thing))]);
		case Despawn(thing): AsTextCard(DisappearsMessage, [LevelText(editorThingName(thing))]);
		case SetObjectState(thing, state): AsTextCard(ChangeStateMessage, [LevelText(editorThingName(thing)), LevelText(contentName(state))]);
		case SetCheckpoint(place): AsTextCard(CheckpointMessage, [LevelText(editorThingName(place))]);
		case SetObjective(goal, state):
			AsTextCard(switch state {
				case Hidden: HideGoalMessage;
				case Failed: FailGoalMessage;
				case Active: NewGoalMessage;
				case Complete: FinishGoalMessage;
			}, [LevelText(goalName(goal, scenario, locale))]);
		case PlayEffect(_, _): AsTextCard(EffectMessage, []);
		case RequestCampaignExit(exit): AsTextCard(TravelMessage, [LevelText(editorThingName(exit))]);
		case EmitSignal(signal): AsTextCard(SendSignalMessage, [LevelText(contentName(signal))]);
		case Schedule(_, ticks, _, _): AsTextCard(LaterMessage, [LevelText(secondsText(ticks))]);
		case CallSequence(steps, _): AsTextCard(StepsMessage, [LevelText(noteName(steps))]);
		case ChooseSeeded(_, choices): AsTextCard(ChanceMessage, [Amount(choices.length)]);
	};

/**
	Add the target to a card, and say so when it is gone.

	This also holds for a part that is written as text: it cannot work either, and choosing
	a new target repairs it without a look at the text. The card then keeps the fact that it
	is text, because the part can hold more than the missing thing.
**/
private function finishedCard(word:EditorRuleWord, part:EditorRulePart, text:EditorRuleCardText, picture:EditorRulePicture,
		references:Array<EditorFlowReference>, before:Int, address:EditorFlowCardAddress, scenario:Scenario):EditorRuleCard {
	for (index in 0...references.length)
		if (isGone(references[index], scenario))
			return {
				word: word,
				part: part,
				text: GoneCard(text.match(AsTextCard(_, _)) ? LostInText : references[index].role == DialogueFlowReference ? LostWords : LostThing),
				picture: TextPicture,
				target: {
					address: address,
					index: before + index,
					reference: references[index]
				}
			};
	final chosen = switch text {
		// The child is the only one who can have or get an item, so there is nothing to choose.
		case SentenceCard(HaveItemMessage | HaveItemsMessage | GetItemMessage | GetItemsMessage, _) | AsTextCard(_, _): -1;
		case _: references.length == 0 ? -1 : 0;
	};
	return {
		word: word,
		part: part,
		text: text,
		picture: picture,
		target: chosen < 0 ? null : {address: address, index: before + chosen, reference: references[chosen]}
	};
}

/** True when the level has no thing, goal, or words with this ID. */
private function isGone(reference:EditorFlowReference, scenario:Scenario):Bool {
	final wanted = reference.id.text();
	if (isWorldPickableFlowRole(reference.role)) {
		for (object in scenario.objects)
			if (object.id.text() == wanted)
				return false;
		return true;
	}
	switch reference.role {
		case ObjectiveFlowReference | DialogueFlowReference | JournalFlowReference | SequenceFlowReference:
			for (choice in documentFlowReferenceChoices(scenario, reference.role))
				if (choice.text() == wanted)
					return false;
			return true;
		// The rules themselves create variables of a sequence, timers, and exits.
		case _:
			return false;
	}
}

private function nestedBelongsTo(nested:EditorFlowNestedCard, part:EditorRulePart):Bool
	return switch nested {
		case NestedIfFlowCard(path, _, _, _, _):
			switch part {
				case ConditionPart(null): true;
				case ConditionPart(child): path.length > 1 && path[0] == child;
				case EventPart | ActionPart(_): false;
			}
		case NestedDoFlowCard(parent, _, _, _, _, _, _, _):
			switch part {
				case ActionPart(index): parent == index;
				case EventPart | ConditionPart(_): false;
			}
	};

private function isCharacter(id:ScenarioId, scenario:Scenario):Bool {
	for (object in scenario.objects)
		if (object.id.text() == id.text())
			return object.placement.match(Npc(_, _, _));
	return false;
}

/** Return the name that a level gives a speaker, or else the readable ID in quotes. */
function editorSpeakerName(id:ScenarioId, scenario:Scenario, locale:LocaleId):String {
	for (entry in scenario.story.speakerNames)
		if (entry.speaker.text() == id.text())
			return sentenceOf(entry.name, locale, scenario);
	return '"${editorThingName(id)}"';
}

private function goalName(id:ScenarioId, scenario:Scenario, locale:LocaleId):String {
	for (goal in scenario.story.objectives)
		if (goal.id.text() == id.text())
			return sentenceOf(goal.title, locale, scenario);
	return editorThingName(id);
}

/** Return the title of a page of the journal. */
private function pageName(id:ScenarioId, scenario:Scenario, locale:LocaleId):String {
	for (entry in scenario.story.journal)
		if (entry.id.text() == id.text())
			return sentenceOf(entry.title, locale, scenario);
	return editorThingName(id);
}

/**
	Return the name of something that the world remembers, counts, or does.

	The first part of such an ID often only says what it is, as in `quest.nia-met`.
**/
private function noteName(id:ScenarioId):String {
	final text = id.text();
	final dot = text.indexOf(".");
	final kinds = ["quest", "map", "player", "flag", "counter", "state", "timer", "sequence"];
	return dot > 0
		&& kinds.indexOf(text.substr(0, dot)) >= 0 ? editorThingName(new ScenarioId(text.substr(dot + 1))) : editorThingName(id);
}

/** Return the name of a state or a signal as words, without its pack. */
private function contentName(id:ContentId):String
	return stateName(id).split("-").join(" ");

/** Drop the pack from the name of a state: `caxecraft:open` is `open`. */
private function stateName(state:ContentId):String {
	final parts = state.text().split(":");
	return parts[parts.length - 1];
}

private function valueText(value:EditorRuleValue, catalog:RuntimeUiCatalog, locale:LocaleCursor, longest:Int):String
	return switch value {
		case LevelText(text): cutRuleName(text, longest);
		case Amount(count): '$count';
		case ItemName(type):
			final known = contentLabel(catalog, type, locale);
			known.length > 0 ? known : cutRuleName(stateName(type).split("-").join(" "), longest);
	};

/** Cut a name of the level to a number of letters, with a sign for the missing part. */
function cutRuleName(name:String, longest:Int):String
	return name.length <= longest ? name : name.substr(0, longest - 1) + "…";

/** True for the last part of a ready-made ID, such as `n12`. */
private function isNumbered(part:String):Bool {
	if (part.length < 2 || part.charCodeAt(0) != "n".code)
		return false;
	for (index in 1...part.length) {
		final code = part.charCodeAt(index);
		if (code == null || code < "0".code || code > "9".code)
			return false;
	}
	return true;
}

/** Write game steps as seconds with at most two digits after the point. */
private function secondsText(ticks:Int):String {
	final hundredths = ticks % TICKS_IN_A_SECOND * 5;
	final whole = Std.int(ticks / TICKS_IN_A_SECOND);
	if (hundredths == 0)
		return '$whole';
	return hundredths % 10 == 0 ? '$whole.${Std.int(hundredths / 10)}' : hundredths < 10 ? '$whole.0$hundredths' : '$whole.$hundredths';
}

/** The rules of a level run twenty times in one second. */
private inline final TICKS_IN_A_SECOND = 20;
