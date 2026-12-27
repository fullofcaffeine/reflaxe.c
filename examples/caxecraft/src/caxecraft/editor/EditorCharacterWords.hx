package caxecraft.editor;

import caxecraft.editor.EditorCharacterTalk.characterTalk;
import caxecraft.editor.EditorCharacterTalk.copyCharacterTalk;
import caxecraft.editor.EditorCharacterTalk.talkRulesWithWords;
import caxecraft.editor.EditorTypes.EditorCommand;
import caxecraft.scenario.LocaleId;
import caxecraft.scenario.MessageId;
import caxecraft.scenario.Scenario;
import caxecraft.scenario.ScenarioId;
import caxecraft.scenario.ScenarioLimits;
import caxecraft.scenario.ScenarioMessages.ScenarioLocaleCatalog;
import caxecraft.scenario.ScenarioMessages.resolveScenarioMessage;
import caxecraft.scenario.ScenarioStory.ScenarioDialogueLine;
import caxecraft.scenario.ScenarioText;

/**
	Reads and changes what one character says.

	A child sees a list of sentences. The level keeps them as dialogue lines, and a
	translated level keeps the sentences of each language in another record. This module
	turns one change of a sentence into all commands that it needs. The screen sends
	them as one batch, so one Undo takes the whole change back.

	Two rules keep a change where the child made it. Words that another character also
	uses are copied first. A translated text that something else also uses gets an own
	copy. An alternative would be to change such words for everyone, but a child cannot
	see that two characters share them.
**/
/** One change of the sentences of a character. Positions count from zero. */
enum CharacterWordsEdit {
	/** Write another sentence. In a translated level, only one language changes. */
	ChangeSentence(index:Int, text:String);

	/** Add a sentence after another one. Every language starts with the same words. */
	AddSentence(after:Int, text:String);

	/** Take one sentence away. The last one stays, because an empty talk shows nothing. */
	RemoveSentence(index:Int);
}

/** Return the sentences of a character in one language, or null for a thing that cannot speak. */
function characterWords(character:ScenarioId, locale:LocaleId, scenario:Scenario):Null<Array<String>> {
	final talk = characterTalk(character, scenario);
	if (talk == null)
		return null;
	return [for (line in talk.dialogue.lines) sentenceOf(line.text, locale, scenario)];
}

/**
	Return the commands of one change.

	The list is empty when nothing changes. Null means that the change is not possible:
	the thing cannot speak, the position is wrong, the last sentence would go, or the
	talk already has as many sentences as a level may keep.
**/
function editCharacterWords(character:ScenarioId, locale:LocaleId, edit:CharacterWordsEdit, scenario:Scenario):Null<Array<EditorCommand>> {
	final talk = characterTalk(character, scenario);
	if (talk == null)
		return null;
	final count = talk.dialogue.lines.length;
	final possible = switch edit {
		case ChangeSentence(index, _): index >= 0 && index < count;
		case AddSentence(after, _): after >= 0 && after < count && count < ScenarioLimits.MAX_DIALOGUE_LINES;
		case RemoveSentence(index): index >= 0 && index < count && count > 1;
	};
	if (!possible)
		return null;
	final unchanged = switch edit {
		case ChangeSentence(index, text): sentenceOf(talk.dialogue.lines[index].text, locale, scenario) == text;
		case _: false;
	};
	if (unchanged)
		return [];

	var id = talk.dialogue.id;
	var lines = talk.dialogue.lines.copy();
	final commands:Array<EditorCommand> = [];
	if (usedByOtherCharacter(character, id, scenario)) {
		final copy = copyCharacterTalk(talk.dialogue, character, character, scenario);
		id = copy.id;
		for (command in copy.commands)
			switch command {
				case PutDialogue(dialogue):
					lines = dialogue.lines.copy();
				case _:
					commands.push(command);
			}
		for (object in scenario.objects)
			if (object.id.text() == character.text())
				switch object.placement {
					case Npc(npcType, _, transform):
						commands.push(PutObject({id: object.id, tags: object.tags, placement: Npc(npcType, id, transform)}));
					case _:
				}
		for (command in talkRulesWithWords(character, talk.dialogue.id, id, scenario))
			commands.push(command);
	}
	switch edit {
		case ChangeSentence(index, text):
			final before = lines[index];
			final source = talk.dialogue.lines[index].text;
			lines[index] = {speaker: before.speaker, text: changedText(before.text, source, text, locale, lines, scenario, commands)};
		case AddSentence(after, text):
			final translated = lines[after].text.match(Message(_));
			final added:ScenarioDialogueLine = {
				speaker: lines[after].speaker,
				text: translated ? newMessage(freeMessageId(id.text(), scenario), text, locale, text, scenario, commands) : Literal(text)
			};
			lines.insert(after + 1, added);
		case RemoveSentence(index):
			final removed = lines[index].text;
			dropMessage(removed, lines, scenario, commands);
			lines.splice(index, 1);
	}
	// The dialogue may name new objects or texts, so it comes after them.
	commands.push(PutDialogue({id: id, lines: lines}));
	return commands;
}

/** Return the position of the first sentence that differs, or -1 when both talks are the same. */
function changedSentence(before:Array<String>, after:Array<String>):Int {
	final common = before.length < after.length ? before.length : after.length;
	for (index in 0...common)
		if (before[index] != after[index])
			return index;
	return before.length == after.length ? -1 : after.length > before.length ? common : after.length - 1;
}

/**
	Write one sentence at its place, or into an own text when something else also shows it.

	`before` can be the text of a copy that this change makes. The level does not have
	it yet, so `source` is the text of the level with the same words in all languages.
**/
private function changedText(before:ScenarioText, source:ScenarioText, text:String, locale:LocaleId, lines:Array<ScenarioDialogueLine>, scenario:Scenario,
		commands:Array<EditorCommand>):ScenarioText
	return switch before {
		case Literal(_): Literal(text);
		case Message(message):
			if (messageUses(message, lines, scenario) > 1) {
				final known = switch source {
					case Message(id): id;
					case Literal(_): message;
				};
				final old = resolveScenarioMessage(scenario.messages, locale, known);
				newMessage(freeMessageId(known.text(), scenario), text, locale, old == null ? text : old, scenario, commands, known);
			} else {
				commands.push(PutMessage(writtenLocale(locale, scenario), {id: message, text: text}));
				before;
			}
	};

/**
	Plan one new text in every language of the level.

	A level is only valid when each language has each text. The language in use gets the
	new words. The others keep the words of `source`, or get `other` without a source.
**/
private function newMessage(id:MessageId, text:String, locale:LocaleId, other:String, scenario:Scenario, commands:Array<EditorCommand>,
		source:Null<MessageId> = null):ScenarioText {
	final written = writtenLocale(locale, scenario);
	for (catalog in localesOf(scenario)) {
		var words = other;
		if (source != null)
			for (message in catalog.messages)
				if (message.id.text() == source.text())
					words = message.text;
		commands.push(PutMessage(catalog.id, {id: id, text: catalog.id.text() == written.text() ? text : words}));
	}
	return Message(id);
}

/** Take a translated text away in every language when only the removed sentence used it. `lines` still has it. */
private function dropMessage(text:ScenarioText, lines:Array<ScenarioDialogueLine>, scenario:Scenario, commands:Array<EditorCommand>):Void
	switch text {
		case Literal(_):
		case Message(id):
			if (messageUses(id, lines, scenario) == 1)
				for (catalog in localesOf(scenario))
					commands.push(RemoveMessage(catalog.id, id));
	}

/**
	Return the language that a change writes.

	A level without the language of the game shows its default language, so the child
	reads that one and changes it.
**/
private function writtenLocale(locale:LocaleId, scenario:Scenario):LocaleId
	return switch scenario.messages {
		case NoMessageCatalog: locale;
		case EmbeddedMessageCatalog(catalog):
			var found = catalog.defaultLocale;
			for (value in catalog.locales)
				if (value.id.text() == locale.text())
					found = value.id;
			found;
	};

/** Read one text of the level in a language. A text that is missing gives an empty line. */
function sentenceOf(text:ScenarioText, locale:LocaleId, scenario:Scenario):String
	return switch text {
		case Literal(value): value;
		case Message(id):
			final value = resolveScenarioMessage(scenario.messages, locale, id);
			value == null ? "" : value;
	};

/** True when a second character has the same words. Its own rules do not matter here. */
private function usedByOtherCharacter(character:ScenarioId, words:ScenarioId, scenario:Scenario):Bool {
	for (object in scenario.objects)
		switch object.placement {
			case Npc(_, dialogue, _) if (object.id.text() != character.text() && dialogue.text() == words.text()):
				return true;
			case _:
		}
	return false;
}

/**
	Count every place that shows one translated text.

	The texts of a new copy are only in `lines`, because the level gets them with this
	change. All other texts are in the level, and `lines` are then a part of it.
**/
private function messageUses(id:MessageId, lines:Array<ScenarioDialogueLine>, scenario:Scenario):Int {
	final here = countMessage(id, [for (line in lines) line.text]);
	final all = countMessage(id, shownTexts(scenario));
	return here > all ? here : all;
}

/** List every text of the level that a player can see. */
private function shownTexts(scenario:Scenario):Array<ScenarioText> {
	final story = scenario.story;
	final texts = [scenario.title];
	for (speaker in story.speakerNames)
		texts.push(speaker.name);
	for (dialogue in story.dialogues)
		for (line in dialogue.lines)
			texts.push(line.text);
	for (entry in story.journal) {
		texts.push(entry.title);
		texts.push(entry.body);
	}
	for (objective in story.objectives) {
		texts.push(objective.title);
		texts.push(objective.body);
	}
	for (route in story.routes)
		texts.push(route.title);
	return texts;
}

private function countMessage(id:MessageId, texts:Array<ScenarioText>):Int {
	var count = 0;
	for (text in texts)
		switch text {
			case Message(value) if (value.text() == id.text()):
				count++;
			case _:
		}
	return count;
}

private function localesOf(scenario:Scenario):Array<ScenarioLocaleCatalog>
	return switch scenario.messages {
		case NoMessageCatalog: [];
		case EmbeddedMessageCatalog(catalog): catalog.locales;
	};

/** Choose the first text ID for this source that no language of the level has. */
private function freeMessageId(source:String, scenario:Scenario):MessageId {
	final prefix = source + ".say.n";
	var number = 1;
	while (hasMessage(prefix + number, scenario))
		number++;
	return new MessageId(prefix + number);
}

private function hasMessage(id:String, scenario:Scenario):Bool {
	for (catalog in localesOf(scenario))
		for (message in catalog.messages)
			if (message.id.text() == id)
				return true;
	return false;
}
