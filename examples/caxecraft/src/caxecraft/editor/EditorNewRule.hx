package caxecraft.editor;

import caxecraft.editor.EditorAreaRule.startCondition;
import caxecraft.editor.EditorCharacterWords.freeWordsId;
import caxecraft.editor.EditorCharacterWords.hasWords;
import caxecraft.editor.EditorFlowAuthoring.editFlowCard;
import caxecraft.editor.EditorRuleCards.EditorRuleCard;
import caxecraft.editor.EditorRuleCards.editorEventCard;
import caxecraft.editor.EditorRuleCards.editorSpeakerName;
import caxecraft.editor.EditorTypes.EditorCommand;
import caxecraft.scenario.CaxeFlow.FlowEvent;
import caxecraft.scenario.CaxeFlow.FlowRule;
import caxecraft.scenario.CaxeFlowRulePlanner;
import caxecraft.scenario.LocaleId;
import caxecraft.scenario.Scenario;
import caxecraft.scenario.ScenarioId;
import caxecraft.scenario.ScenarioLimits;
import caxecraft.scenario.ScenarioObject;

/**
	Offers the choices for a new rule, and makes the rule from them.

	Why: a child who looks at a thing wants "when I talk to Nia, she says something". The
	level needs an event, words with a speaker, and a rule with an ID for that. A half
	finished rule must never be in the level, because it would do nothing in a test.

	How: the first list has the ways in which a rule can begin with one thing. The second
	list has what can happen. Only the last choice makes commands, and they are one step
	for Undo. Until then, the screen keeps the choice, and the level does not change.

	Every choice is one that the game really does. For example, a companion cannot be
	defeated, so no rule can begin with that.
**/
/** One entry of a list of choices. */
enum EditorRuleOption {
	/** The rule begins with this event. */
	BeginsWith(event:FlowEvent);

	/** The player reads new words, and nobody says them. */
	ReadsWords;

	/** This character says new words. */
	SpeaksWords(speaker:ScenarioId);

	/** Open the older list, which has all other actions. */
	OtherActions;
}

/** Where a character already has the rule about its talk. */
typedef EditorTalkPlace = {
	final rule:ScenarioId;

	/** Position of the action that shows words, or `null` when the talk does something else. */
	final action:Null<Int>;
}

/** The commands for new words on a card, and where the card stands then. */
typedef EditorNewWordsPlan = {
	final commands:Array<EditorCommand>;
	final rule:ScenarioId;
	final action:Int;
}

/**
	Return the ways in which a rule can begin with this thing. An empty list means none.

	`usable` is true when the game lets the player use this kind of mechanism, and
	`companion` when the thing is the friend that follows the player.
**/
function newRuleStarts(object:ScenarioObject, usable:Bool, companion:Bool):Array<EditorRuleOption>
	return switch object.placement {
		case Npc(_, _, _): [BeginsWith(Interact(object.id))];
		case StatefulObject(_, _, _): usable ? [BeginsWith(Interact(object.id))] : [];
		case Entity(_, _): companion ? [] : [BeginsWith(EntityDefeated(object.id))];
		case TriggerZone(_): [BeginsWith(EnterZone(object.id)), BeginsWith(LeaveZone(object.id))];
		case Item(type, _, _): [BeginsWith(ItemCollected(type))];
		case PlayerSpawn(_) | Checkpoint(_) | Prefab(_, _): [];
	};

/**
	Return who can say the first words of a rule.

	In a talk, only the character itself speaks, because the player looks at it. In any
	other rule, "nobody" is the first choice, and then come the characters of the level.
**/
function newWordsOptions(event:FlowEvent, scenario:Scenario):Array<EditorRuleOption> {
	final character = talkingCharacter(event, scenario);
	if (character != null)
		return [SpeaksWords(character)];
	final options = [ReadsWords];
	for (object in scenario.objects)
		if (object.placement.match(Npc(_, _, _)))
			options.push(SpeaksWords(object.id));
	return options;
}

/** Return the first talk rule of a character in the order of the screen, or null. */
function talkPlaceOf(character:ScenarioId, scenario:Scenario):Null<EditorTalkPlace> {
	final rules = scenario.flow.rules.copy();
	rules.sort(CaxeFlowRulePlanner.compareRules);
	for (rule in rules)
		switch rule.event {
			case Interact(id) if (id.text() == character.text()):
				var action:Null<Int> = null;
				for (index in 0...rule.actions.length)
					if (action == null && rule.actions[index].match(ShowDialogue(_)))
						action = index;
				return {rule: rule.id, action: action};
			case _:
		}
	return null;
}

/** Return the card that shows one choice as a part of the sentence. */
function ruleOptionCard(option:EditorRuleOption, scenario:Scenario, locale:LocaleId):EditorRuleCard
	return switch option {
		case BeginsWith(event): editorEventCard(event, true, scenario, locale);
		case ReadsWords: {
				word: ThenWord,
				part: ActionPart(0),
				text: SentenceCard(ReadSomethingMessage, []),
				picture: TextPicture,
				target: null
			};
		case SpeaksWords(speaker): {
				word: ThenWord,
				part: ActionPart(0),
				text: SentenceCard(SaySomethingMessage, [LevelText(editorSpeakerName(speaker, scenario, locale))]),
				picture: ThingPicture(speaker),
				target: null
			};
		case OtherActions: {
				word: ThenWord,
				part: ActionPart(0),
				text: SentenceCard(SomethingElseMessage, []),
				picture: TextPicture,
				target: null
			};
	};

/**
	Plan a new rule whose first action shows words.

	A character already has words, so its new talk shows exactly these. Otherwise the
	words start with `first`. A talk happens every time, because a character that is silent
	at the second time looks broken. Every other new rule happens one time. Null means that
	the level has no room for another rule or other words.
**/
function newRuleWithWords(event:FlowEvent, option:EditorRuleOption, first:String, scenario:Scenario):Null<EditorNewWordsPlan> {
	if (scenario.flow.rules.length >= ScenarioLimits.MAX_RULES)
		return null;
	final character = talkingCharacter(event, scenario);
	final own = character == null ? null : wordsOfCharacter(character, scenario);
	final words = own == null ? freeWordsId(scenario) : own;
	final commands:Array<EditorCommand> = [];
	if (!hasWords(words.text(), scenario) && !planWords(commands, words, option, first, scenario))
		return null;
	final id = freeRuleId(scenario);
	commands.push(PutRule({
		id: id,
		priority: 0,
		repeat: character == null ? Once : Repeat,
		event: event,
		predicate: startCondition(event, scenario),
		actions: [ShowDialogue(words)]
	}));
	return {commands: commands, rule: id, action: 0};
}

/** Plan new words as the last action of a rule. Null means that the rule or the level is full. */
function moreWords(rule:FlowRule, option:EditorRuleOption, first:String, scenario:Scenario):Null<EditorNewWordsPlan> {
	final words = freeWordsId(scenario);
	final commands:Array<EditorCommand> = [];
	final action = rule.actions.length;
	if (action >= ScenarioLimits.MAX_ACTIONS_PER_RULE || !planWords(commands, words, option, first, scenario))
		return null;
	return switch editFlowCard(rule, InsertDo(action, ShowDialogue(words))) {
		case FlowRuleAuthored(next):
			commands.push(PutRule(next));
			{commands: commands, rule: rule.id, action: action};
		case FlowRuleUnchanged | FlowRuleAuthoringRejected(_): null;
	};
}

/** Add the command for new words. False means that the level has no room for them. */
private function planWords(commands:Array<EditorCommand>, words:ScenarioId, option:EditorRuleOption, first:String, scenario:Scenario):Bool {
	if (scenario.story.dialogues.length >= ScenarioLimits.MAX_DIALOGUES)
		return false;
	final speaker = switch option {
		case SpeaksWords(id): id;
		case BeginsWith(_) | ReadsWords | OtherActions: null;
	};
	commands.push(PutDialogue({id: words, lines: [{speaker: speaker, text: Literal(first)}]}));
	return true;
}

/** Return the character with which the player talks in this event, or null. */
private function talkingCharacter(event:FlowEvent, scenario:Scenario):Null<ScenarioId> {
	switch event {
		case Interact(id):
			for (object in scenario.objects)
				if (object.id.text() == id.text())
					return object.placement.match(Npc(_, _, _)) ? id : null;
		case _:
	}
	return null;
}

private function wordsOfCharacter(character:ScenarioId, scenario:Scenario):Null<ScenarioId> {
	for (object in scenario.objects)
		if (object.id.text() == character.text())
			switch object.placement {
				case Npc(_, words, _):
					return words;
				case _:
			}
	return null;
}

private function freeRuleId(scenario:Scenario):ScenarioId {
	var number = 1;
	while (hasRule('editor.rule.n$number', scenario))
		number++;
	return new ScenarioId('editor.rule.n$number');
}

private function hasRule(id:String, scenario:Scenario):Bool {
	for (rule in scenario.flow.rules)
		if (rule.id.text() == id)
			return true;
	return false;
}
