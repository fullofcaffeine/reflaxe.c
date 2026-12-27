package caxecraft.editor;

import caxecraft.editor.EditorTypes.EditorCommand;
import caxecraft.scenario.CaxeFlow.FlowAction;
import caxecraft.scenario.CaxeFlow.FlowChoice;
import caxecraft.scenario.CaxeFlow.FlowRule;
import caxecraft.scenario.MessageId;
import caxecraft.scenario.Scenario;
import caxecraft.scenario.ScenarioId;
import caxecraft.scenario.ScenarioMessages.ScenarioLocaleCatalog;
import caxecraft.scenario.ScenarioStory.ScenarioDialogue;
import caxecraft.scenario.ScenarioStory.ScenarioDialogueLine;

/**
	Finds and copies the talk of one character.

	A level keeps a character, the words, and the rule that opens the words as three
	records. For a child they are one thing. So the editor places, copies, and deletes
	them together, and this module knows which records belong together.

	Nothing new is stored for this. Words belong to one character when no other
	character and no other rule uses them. This also works for levels from before.
**/
/** The words of one character, and the rules that do nothing but open them. */
typedef EditorCharacterTalk = {
	final dialogue:ScenarioDialogue;

	/** Rules "when I talk to this character, show these words", with any condition. */
	final rules:Array<FlowRule>;

	/** True when another character, another rule, or a sequence also uses the words. */
	final shared:Bool;
}

/** Copied words: their new ID and the commands that create them with their texts. */
typedef EditorCharacterTalkCopy = {
	final id:ScenarioId;
	final commands:Array<EditorCommand>;
}

/** One translated text of the source and its own copy. */
private typedef CopiedMessage = {
	final before:MessageId;
	final after:MessageId;
}

/** Return the talk of this character, or null for another thing or missing words. */
function characterTalk(character:ScenarioId, scenario:Scenario):Null<EditorCharacterTalk> {
	final id = placedDialogue(character, scenario);
	if (id == null)
		return null;
	final dialogue = findDialogue(id.text(), scenario);
	if (dialogue == null)
		return null;
	final own:Array<FlowRule> = [];
	var shared = false;
	for (rule in scenario.flow.rules)
		if (opensOnlyTalk(rule, character, id))
			own.push(rule);
		else if (opensTalk(rule.actions, id))
			shared = true;
	for (sequence in scenario.flow.sequences)
		if (opensTalk(sequence.actions, id))
			shared = true;
	for (object in scenario.objects)
		if (object.id.text() != character.text())
			switch object.placement {
				case Npc(_, other, _) if (other.text() == id.text()):
					shared = true;
				case _:
			}
	return {dialogue: dialogue, rules: own, shared: shared};
}

/**
	Copy the words for another character, so that an edit of one never changes the other.

	A line that the first character speaks belongs to the copy afterwards. Other speakers
	stay. A line with a translated text gets its own text in every language, because two
	lines with the same text ID would change together.
**/
function copyCharacterTalk(source:ScenarioDialogue, from:ScenarioId, to:ScenarioId, scenario:Scenario):EditorCharacterTalkCopy {
	final id = freeCopyId(source.id, scenario);
	final commands:Array<EditorCommand> = [];
	final copied:Array<CopiedMessage> = [];
	final lines:Array<ScenarioDialogueLine> = [];
	for (line in source.lines) {
		final speaker = line.speaker;
		lines.push({
			speaker: speaker != null && speaker.text() == from.text() ? to : speaker,
			text: switch line.text {
				case Literal(text): Literal(text);
				case Message(before): Message(copiedMessage(before, scenario, copied, commands));
			}
		});
	}
	commands.push(PutDialogue({id: id, lines: lines}));
	return {id: id, commands: commands};
}

/** Return the copy of one translated text, and plan it when a line uses it first. */
private function copiedMessage(before:MessageId, scenario:Scenario, copied:Array<CopiedMessage>, commands:Array<EditorCommand>):MessageId {
	for (entry in copied)
		if (entry.before.text() == before.text())
			return entry.after;
	final after = freeMessageCopyId(before, scenario);
	copied.push({before: before, after: after});
	for (locale in localesOf(scenario))
		for (message in locale.messages)
			if (message.id.text() == before.text())
				commands.push(PutMessage(locale.id, {id: after, text: message.text}));
	return after;
}

/** Return the words that the placement of a character names. */
private function placedDialogue(character:ScenarioId, scenario:Scenario):Null<ScenarioId> {
	for (object in scenario.objects)
		if (object.id.text() == character.text())
			return switch object.placement {
				case Npc(_, dialogue, _): dialogue;
				case _: null;
			};
	return null;
}

private function findDialogue(id:String, scenario:Scenario):Null<ScenarioDialogue> {
	for (dialogue in scenario.story.dialogues)
		if (dialogue.id.text() == id)
			return dialogue;
	return null;
}

/** True for a rule that only opens these words when the player talks to the character. */
private function opensOnlyTalk(rule:FlowRule, character:ScenarioId, words:ScenarioId):Bool {
	if (rule.actions.length != 1)
		return false;
	final talksToCharacter = switch rule.event {
		case Interact(id): id.text() == character.text();
		case _: false;
	};
	return talksToCharacter && switch rule.actions[0] {
		case ShowDialogue(dialogue): dialogue.text() == words.text();
		case _: false;
	};
}

/**
	Return every rule about a talk to this character that shows `before`, changed to `after`.

	The game shows the words that the rule names, and not the words that the character
	names. A rule can also do more than show words, for example give a berry. So a new
	copy of the words must go into each of these rules, or the game says the old ones.

	A sequence stays as it is, because rules of other characters can call it too.
**/
function talkRulesWithWords(character:ScenarioId, before:ScenarioId, after:ScenarioId, scenario:Scenario):Array<EditorCommand> {
	final commands:Array<EditorCommand> = [];
	for (rule in scenario.flow.rules) {
		final talks = switch rule.event {
			case Interact(id): id.text() == character.text();
			case _: false;
		};
		if (talks && opensTalk(rule.actions, before))
			commands.push(PutRule({
				id: rule.id,
				priority: rule.priority,
				repeat: rule.repeat,
				event: rule.event,
				predicate: rule.predicate,
				actions: actionsWithWords(rule.actions, before, after)
			}));
	}
	return commands;
}

/** Copy these actions with other words, also inside weighted choices. */
private function actionsWithWords(actions:Array<FlowAction>, before:ScenarioId, after:ScenarioId):Array<FlowAction> {
	final changed:Array<FlowAction> = [];
	for (action in actions)
		switch action {
			case ShowDialogue(dialogue) if (dialogue.text() == before.text()):
				changed.push(ShowDialogue(after));
			case ChooseSeeded(seed, choices):
				final others:Array<FlowChoice> = [];
				for (choice in choices) {
					final other:FlowChoice = {weight: choice.weight, actions: actionsWithWords(choice.actions, before, after)};
					others.push(other);
				}
				changed.push(ChooseSeeded(seed, others));
			case _:
				changed.push(action);
		}
	return changed;
}

/** Count every place that shows these words: characters, rules, sequences, and chances. */
function talkUses(words:ScenarioId, scenario:Scenario):Int {
	var count = 0;
	for (object in scenario.objects)
		switch object.placement {
			case Npc(_, dialogue, _) if (dialogue.text() == words.text()):
				count++;
			case _:
		}
	for (rule in scenario.flow.rules)
		count += countTalk(rule.actions, words);
	for (sequence in scenario.flow.sequences)
		count += countTalk(sequence.actions, words);
	return count;
}

private function countTalk(actions:Array<FlowAction>, words:ScenarioId):Int {
	var count = 0;
	for (action in actions)
		switch action {
			case ShowDialogue(dialogue) if (dialogue.text() == words.text()):
				count++;
			case ChooseSeeded(_, choices):
				for (choice in choices)
					count += countTalk(choice.actions, words);
			case _:
		}
	return count;
}

/** Look for these words in the actions, also inside weighted choices. */
private function opensTalk(actions:Array<FlowAction>, words:ScenarioId):Bool {
	for (action in actions)
		switch action {
			case ShowDialogue(dialogue):
				if (dialogue.text() == words.text())
					return true;
			case ChooseSeeded(_, choices):
				for (choice in choices)
					if (opensTalk(choice.actions, words))
						return true;
			case _:
		}
	return false;
}

private function localesOf(scenario:Scenario):Array<ScenarioLocaleCatalog>
	return switch scenario.messages {
		case NoMessageCatalog: [];
		case EmbeddedMessageCatalog(catalog): catalog.locales;
	};

/** Choose the first copy ID that no words of the level have. */
private function freeCopyId(source:ScenarioId, scenario:Scenario):ScenarioId {
	final prefix = source.text() + ".copy.n";
	var number = 1;
	while (findDialogue(prefix + number, scenario) != null)
		number++;
	return new ScenarioId(prefix + number);
}

/** Choose the first copy ID that no language of the level has. */
private function freeMessageCopyId(source:MessageId, scenario:Scenario):MessageId {
	final prefix = source.text() + ".copy.n";
	var number = 1;
	while (hasMessage(prefix + number, scenario))
		number++;
	return new MessageId(prefix + number);
}

private function hasMessage(id:String, scenario:Scenario):Bool {
	for (locale in localesOf(scenario))
		for (message in locale.messages)
			if (message.id.text() == id)
				return true;
	return false;
}
