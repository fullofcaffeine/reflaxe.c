package caxecraft.qa;

import caxecraft.app.EditorLayout.EditorLayout;
import caxecraft.app.EditorLayout.editorLayout;
import caxecraft.app.EditorPlate.EditorRuleAction;
import caxecraft.app.EditorPlate.EditorRuleMark;
import caxecraft.app.EditorPlate.editorPartOfRow;
import caxecraft.app.EditorPlate.editorRowParts;
import caxecraft.app.EditorPlate.editorRuleBar;
import caxecraft.app.EditorPlate.editorRuleCardArea;
import caxecraft.app.EditorPlate.editorRuleMarkShows;
import caxecraft.app.EditorPlate.editorRuleRoom;
import caxecraft.app.EditorPlate.editorRuleRowHeight;
import caxecraft.app.EditorPlate.editorRuleRows;
import caxecraft.app.EditorPlate.editorOtherRuleRows;
import caxecraft.app.EditorPlate.EditorRuleRow;
import caxecraft.editor.EditorObjectDelete.deleteObjectWithConnectedRules;
import caxecraft.scenario.ScenarioObject;
import caxecraft.editor.EditorFlowAuthoring.applyFlowDocumentPick;
import caxecraft.editor.EditorFlowAuthoring.applyFlowWorldPick;
import caxecraft.editor.EditorFlowAuthoring.editFlowCard;
import caxecraft.editor.EditorFlowAuthoring.isWorldPickableFlowRole;
import caxecraft.editor.EditorFlowAuthoring.worldPickFor;
import caxecraft.editor.EditorFlowAuthoring.EditorFlowCardAddress;
import caxecraft.editor.EditorFlowProjection.flowRuleReferencesObject;
import caxecraft.editor.EditorFlowReferences.EditorFlowReferenceRole;
import caxecraft.editor.EditorFlowReferences.collectActionFlowReferences;
import caxecraft.editor.EditorFlowReferences.collectEventFlowReferences;
import caxecraft.editor.EditorFlowReferences.collectPredicateFlowReferences;
import caxecraft.editor.EditorRuleCards.EditorRuleCard;
import caxecraft.editor.EditorRuleCards.EditorRuleSentence;
import caxecraft.editor.EditorRuleCards.editorRuleCardText;
import caxecraft.editor.EditorRuleCards.editorRuleHasText;
import caxecraft.editor.EditorRuleCards.editorRuleNameLengths;
import caxecraft.editor.EditorRuleCards.editorRuleNestedCards;
import caxecraft.editor.EditorRuleCards.editorRuleRepeatText;
import caxecraft.editor.EditorRuleCards.editorRuleSentences;
import caxecraft.editor.EditorRuleCards.editorRuleWordText;
import caxecraft.editor.EditorFieldText.editorFieldText;
import caxecraft.editor.EditorFieldText.isFieldUntouched;
import caxecraft.editor.EditorRuleCards.editorThingName;
import caxecraft.editor.EditorThingNames.editorShownName;
import caxecraft.editor.EditorThingNames.editorThingNames;
import caxecraft.editor.EditorThingNames.thingIdOfName;
import caxecraft.editor.EditorRuleCards.isRuleCardAsText;
import caxecraft.editor.EditorRuleCards.nextEditorRuleRepeat;
import caxecraft.editor.EditorRuleCards.withoutRuleCondition;
import caxecraft.localization.EditorRuleMessage.allEditorRuleMessages;
import caxecraft.localization.EditorRuleMessage.editorRuleArgumentCount;
import caxecraft.localization.EditorRuleMessage.editorRuleStateMessage;
import caxecraft.localization.RuntimeUiCatalog;
import caxecraft.localization.UiTypes.LocaleCursor;
import caxecraft.scenario.CaxeFlow.FlowAction;
import caxecraft.scenario.CaxeFlow.FlowPredicate;
import caxecraft.scenario.CaxeFlow.FlowRepeatPolicy;
import caxecraft.scenario.CaxeFlow.FlowRule;
import caxecraft.scenario.ContentId;
import caxecraft.scenario.LocaleId;
import caxecraft.scenario.Scenario;
import caxecraft.scenario.ScenarioId;
import caxecraft.scenario.ScenarioId.isValidScenarioIdText;
import caxecraft.scenario.ScenarioLexer;
import caxecraft.scenario.ScenarioParser;
import caxecraft.scenario.ScenarioWriter;
import sys.FileSystem;
import sys.io.File;

/**
	Checks the rule cards against the rules that the game really ships.

	Why: a card is a simpler view of a rule, so the danger is a view that hides a part or an
	edit that loses one. The shipped levels hold every kind of rule that authors use, and
	they are the best source of surprises. Counts of rules and prose stay out of the checks,
	because authors change both.

	How: each shipped level is read, shown as cards in both languages, and written again. The
	bytes must not change. Small changes of the same rules then prove that a missing thing
	says so, and that a new choice repairs exactly the missing part.
**/
/** Run all checks and return their number. It does not depend on how many rules the levels have. */
function checkRuleCards():Int {
	final catalog = readCatalog();
	final checks = checkWords(catalog) + checkNames() + checkConditions() + checkRepeats(catalog);
	checkShippedRules(catalog);
	checkEveryRuleHasOnePage();
	final fixture = readLevel("scenarios/first-playable/map.caxemap");
	checkOrder(fixture);
	checkMissingTargets(fixture);
	checkEditsKeepText(fixture);
	checkGoneInsideText(fixture);
	checkOtherOwner(fixture);
	checkMarkShows(fixture);
	checkDeletedThings(fixture);
	return checks + 9;
}

private final EN = new LocaleId("en");
private final ES = new LocaleId("es-MX");

private function readCatalog():RuntimeUiCatalog
	return switch RuntimeUiCatalog.decode(File.getBytes("locales/ui.json")) {
		case RuntimeUiCatalogReady(value): value;
		case RuntimeUiCatalogRejected(error): throw 'the catalog of the screen is damaged: $error';
	};

private function readLevel(path:String):Scenario
	return switch ScenarioLexer.read(File.getBytes(path)) {
		case ReadError(error): throw '$path cannot be read: $error';
		case ReadOk(records):
			switch ScenarioParser.parse(records) {
				case ReadOk(value): value.candidate;
				case ReadError(error): throw '$path cannot be read: $error';
			}
	};

private function shippedLevels():Array<String> {
	final result:Array<String> = [];
	for (folder in FileSystem.readDirectory("scenarios"))
		if (FileSystem.isDirectory('scenarios/$folder'))
			for (file in FileSystem.readDirectory('scenarios/$folder'))
				if (StringTools.endsWith(file, ".caxemap"))
					result.push('scenarios/$folder/$file');
	result.sort((left, right) -> left < right ? -1 : left > right ? 1 : 0);
	return result;
}

/** Every text exists in both languages and shows all of its values. */
private function checkWords(catalog:RuntimeUiCatalog):Int {
	var checks = 0;
	for (message in allEditorRuleMessages())
		for (locale in [Locale0, Locale1]) {
			final values = [for (index in 0...editorRuleArgumentCount(message)) 'value$index'];
			final text = catalog.format(locale, message.messageId(), values);
			require(text.length > 0 && text.indexOf("{") < 0, 'rule text ${message.messageId().text()} is missing or shows a mark');
			for (value in values)
				require(text.indexOf(value) >= 0, 'rule text ${message.messageId().text()} drops a value');
			checks++;
		}
	return checks;
}

/** No shipped rule loses a part or a byte, and every sentence can be read. */
private function checkShippedRules(catalog:RuntimeUiCatalog):Void {
	var rules = 0;
	for (path in shippedLevels()) {
		final level = readLevel(path);
		final before = ScenarioWriter.write(level);
		for (locale in [Locale0, Locale1]) {
			final sentences = editorRuleSentences(level, locale == Locale0 ? EN : ES);
			require(sentences.length == level.flow.rules.length, '$path: the cards lose a rule');
			for (sentence in sentences) {
				final rule = ruleOf(level, sentence);
				final place = '$path ${rule.id.text()}';
				final conditions = switch rule.predicate {
					case Always: 0;
					case All(children): children.length;
					case _: 1;
				};
				// The first card says "I walk into" for the condition that the player did it.
				final said = saidByFirstCard(rule);
				require(sentence.cards.length == 1 + conditions - said + rule.actions.length, '$place: a part of the rule has no card');
				if (rule.event.match(EnterZone(_) | LeaveZone(_)))
					require(sentence.cards[0].text.match(SentenceCard(EnterMessage | LeaveMessage, _)) == (said > 0),
						'$place: the first card says I or somebody wrongly');
				for (card in sentence.cards)
					checkSentence(card, catalog, locale, place);
				if (locale == Locale0)
					rules += checkRows(sentences, sentence, level, place);
			}
		}
		require(ScenarioWriter.write(level).compare(before) == 0, '$path: reading the cards changed the level');
	}
	require(rules > 0, "no shipped rule was found");
}

/** Count the conditions "the player did it" of a rule about an area. All shipped levels name the player alike. */
private function saidByFirstCard(rule:FlowRule):Int {
	if (!rule.event.match(EnterZone(_) | LeaveZone(_)))
		return 0;
	final conditions = switch rule.predicate {
		case All(children): children;
		case single: [single];
	};
	var said = 0;
	for (condition in conditions)
		switch condition {
			case EventActorIs(actor) if (actor.text() == "player.start"):
				said++;
			case _:
		}
	return said;
}

/** A card says something in every length, and never shows a technical name to a child. */
private function checkSentence(card:EditorRuleCard, catalog:RuntimeUiCatalog, locale:LocaleCursor, place:String):Void {
	require(!card.text.match(GoneCard(_)), '$place: a card of a complete level says that its thing is gone');
	require(editorRuleWordText(card.word, catalog, locale).length > 0, '$place: a card has no word');
	for (longest in editorRuleNameLengths()) {
		final text = editorRuleCardText(card, catalog, locale, longest);
		require(text.length > 0 && text.indexOf("{") < 0, '$place: a card has no sentence');
		require(text.indexOf("caxecraft:") < 0, '$place: a card shows a technical name: $text');
	}
	switch card.text {
		case StateCard(_, state, changes):
			// The words for a state are data. A state of the base pack without them would read badly.
			require(catalog.hasTemplate(editorRuleStateMessage(state, changes)), '$place: the state $state has no words');
		case _:
	}
}

/**
	Every shipped rule stands on the Rules side of a thing or on the page of the other rules.

	Never neither, because nobody could reach it then, and never both, because it would look
	like two rules. The rows of the screen itself are the evidence.
**/
private function checkEveryRuleHasOnePage():Void {
	var others = 0;
	for (path in shippedLevels())
		others += requireOnePage(readLevel(path), path);
	require(others > 0, "no shipped rule waits for something else than a thing, so this check proves nothing");
}

/** Check the pages of one level, and return how many rules no thing shows. */
private function requireOnePage(level:Scenario, place:String):Int {
	final sentences = editorRuleSentences(level, EN);
	final atThings = [for (_ in sentences) 0];
	final atOthers = [for (_ in sentences) 0];
	for (object in level.objects)
		countHeads(editorRuleRows(object.id, false, sentences, [], 0, false, null), atThings);
	final rows = editorOtherRuleRows(sentences, null);
	countHeads(rows, atOthers);
	var others = 0;
	for (index in 0...sentences.length) {
		final name = sentences[index].rule.ruleId.text();
		require((atThings[index] > 0) != (atOthers[index] > 0) && atOthers[index] < 2, '$place $name: a rule has no page, or two');
		others += atOthers[index];
	}
	for (layout in [editorLayout(800, 450), editorLayout(1280, 720)]) {
		var next = 0;
		final parts = others == 0 ? [] : editorRowParts(rows, layout);
		for (part in parts) {
			require(part.first == next, '$place: the other rules lose or repeat a row');
			next += part.count;
		}
		require(next == rows.length, '$place: the last of the other rules does not show');
	}
	return others;
}

private function countHeads(rows:Array<EditorRuleRow>, counts:Array<Int>):Void
	for (row in rows)
		switch row {
			case RuleHeadRow(rule, _):
				counts[rule]++;
			case _:
		}

/** Delete each thing as the editor does. A rule that stays is still on exactly one page, and says what is gone. */
private function checkDeletedThings(level:Scenario):Void {
	var moved = 0;
	for (object in level.objects) {
		final plan = deleteObjectWithConnectedRules(object.id, level);
		final removed = [
			for (command in plan.commands)
				switch command {
					case RemoveRule(id):
						id.text();
					case _:
						"";
				}
		];
		final rules = [for (rule in level.flow.rules) if (removed.indexOf(rule.id.text()) < 0) rule];
		final after = withObjects(withRules(level, rules), [for (other in level.objects) if (other.id.text() != object.id.text()) other]);
		requireOnePage(after, 'without ${object.id.text()}');
		for (sentence in editorRuleSentences(after, EN))
			if (sentence.other && flowRuleReferencesObject(sentence.rule, object.id)) {
				require([for (card in sentence.cards) if (card.text.match(GoneCard(_))) card].length > 0,
					'${sentence.rule.ruleId.text()}: a rule without its thing looks healthy');
				moved++;
			}
	}
	require(moved > 0, "no rule lost its last thing, so this check proves nothing");
}

/** Every row is on exactly one part in both windows, also with the longest card marked. */
private function checkRows(sentences:Array<EditorRuleSentence>, sentence:EditorRuleSentence, level:Scenario, place:String):Int {
	var checks = 0;
	for (layout in [editorLayout(800, 450), editorLayout(1280, 720)]) {
		final room = editorRuleRoom(layout);
		for (marked in 0...sentence.cards.length + 1) {
			final mark = marked == sentence.cards.length ? MarkedRule(sentence.rule.ruleId) : MarkedCard(sentence.rule.ruleId, marked);
			final shown = firstThing(sentence, level);
			if (shown == null)
				continue;
			final rows = editorRuleRows(shown, false, sentences, [], 2, true, mark);
			final parts = editorRowParts(rows, layout);
			var next = 0;
			for (index in 0...parts.length) {
				final part = parts[index];
				var height = 0;
				require(part.first == next && part.count > 0, '$place: a part loses or repeats a row');
				for (row in part.first...part.first + part.count) {
					height += editorRuleRowHeight(rows[row], layout.compact);
					require(editorPartOfRow(parts, row) == index, '$place: a row is on another part');
				}
				require(height <= (parts.length == 1 ? room.all : room.part).height, '$place: a card leaves the plate');
				next += part.count;
			}
			require(next == rows.length, '$place: the last card has no part');
			checkBar(layout, marked == sentence.cards.length ? null : sentence.cards[marked], place);
			checks++;
		}
	}
	return checks;
}

/** The buttons of a marked card stay on their line, side by side, and are wide enough to hit. */
private function checkBar(layout:EditorLayout, card:Null<EditorRuleCard>, place:String):Void {
	final room = editorRuleRoom(layout).bar;
	var end = room.x;
	final buttons = editorRuleBar(layout, card);
	require(buttons.length > 0, '$place: a marked card has no button');
	for (button in buttons) {
		require(button.place.x >= end && button.place.width >= 24 && button.place.y == room.y && button.place.height == room.height,
			'$place: two buttons of a card overlap');
		end = button.place.x + button.place.width;
	}
	require(end <= room.x + room.width, '$place: a button of a card leaves the plate');
	final areas = editorRuleCardArea(layout, room.x, 0, room.width);
	require(areas.text.x >= areas.picture.x + areas.picture.width && areas.text.x + areas.text.width <= room.x + room.width,
		'$place: the text of a card lies on its picture');
}

/** Ready-made IDs and names of a child both read as words. */
private function checkNames():Int {
	final names = [
		"old-bridge" => "old bridge",
		"zone.castle-road" => "castle road",
		"editor.bridge-switch.source.n12" => "bridge switch source 12",
		"guide.moss.copy.n2" => "guide moss copy 2",
		"n1" => "n1",
		"zone" => "zone",
		"nest" => "nest"
	];
	var checks = 0;
	for (id => name in names) {
		require(editorThingName(new ScenarioId(id)) == name, 'the ID $id reads as "${editorThingName(new ScenarioId(id))}"');
		checks++;
	}
	// A name without room leaves its field empty, and an empty field that was not touched changes nothing.
	for (room in [["Castle", "Castle"], ["Castles", "Castles"], ["Castles!", ""], ["Niñas 2", ""]]) {
		require(editorFieldText(room[0], 8) == room[1], 'the field shows "${editorFieldText(room[0], 8)}" for ${room[0]}');
		require(isFieldUntouched(room[1], room[0], 8)
			&& !isFieldUntouched("Nia", room[0], 8), 'the field of ${room[0]} does not know its own text');
		checks++;
	}
	// The card and the list tell all things apart, whatever their IDs are.
	final ids = [
		"nia",
		"zone.nia",
		"editor.nia.n2",
		"castle",
		"zone.castle",
		"nia.n4",
		"editor.nia.n4"
	];
	final shown = editorThingNames([for (id in ids) new ScenarioId(id)]);
	require(shown.join("|") == "Nia|Nia 3|Nia 2|Castle|Castle 2|Nia 4|Nia 5", 'things that read alike have the names $shown');
	// A typed name becomes an ID that reads as the same name.
	final typed = [
		"Garden wheel" => "garden-wheel",
		" big  old Bridge " => "big-old-bridge",
		"Nia 2" => "nia.n2",
		"Zone 2" => "zone.zone.n2",
		"N5" => "n5",
		"editor.nia.n1" => "editor.nia.n1"
	];
	for (name => id in typed) {
		final made = thingIdOfName(name);
		require(made.text() == id && isValidScenarioIdText(id), 'the name $name becomes the ID ${made.text()}');
		if (name.indexOf(".") < 0)
			require(editorShownName(made).toLowerCase() == [for (word in name.split(" ")) if (word.length > 0) word].join(" ").toLowerCase(),
				'the name $name reads as ${editorShownName(made)}');
		checks++;
	}
	for (name in ["", "   ", "Niña", "2 bridges", "wrong name!", "gate 2 north"])
		require(!isValidScenarioIdText(thingIdOfName(name).text()), 'the name $name is not refused');
	return checks + 2;
}

/** Removing one condition keeps all others, and removing the last one leaves a rule that always runs. */
private function checkConditions():Int {
	final first = FlagIs(new ScenarioId("flag.first"), true);
	final second = Not(FlagIs(new ScenarioId("flag.second"), true));
	final third = ModeIs(Creative);
	require(Type.enumEq(withoutRuleCondition(All([first, third]), 0), third), "the last condition did not stand alone");
	switch withoutRuleCondition(All([first, second, third]), 1) {
		case All([kept, last]) if (Type.enumEq(kept, first) && Type.enumEq(last, third)):
		case other:
			throw 'another condition was removed: $other';
	}
	require(withoutRuleCondition(first, null).match(Always) && withoutRuleCondition(All([first]), 0).match(Always),
		"a rule without its only condition does not always run");
	require(withoutRuleCondition(All([first]), 1) == null && withoutRuleCondition(AnyOf([first, third]), 0) == null,
		"a condition that does not exist was removed");
	return 5;
}

/** The two easy ways change into each other, and a value from the text is never lost by a tap. */
private function checkRepeats(catalog:RuntimeUiCatalog):Int {
	require(nextEditorRuleRepeat(Once).match(Repeat)
		&& nextEditorRuleRepeat(Repeat).match(Once), "only once and every time do not change into each other");
	for (kept in [Cooldown(40), OncePerActor, CooldownPerActor(1)])
		require(nextEditorRuleRepeat(kept) == null, "a tap would lose a way to repeat that only the text can write");
	for (ticks => seconds in [1 => "0.05", 10 => "0.5", 20 => "1", 25 => "1.25", 60 => "3"])
		require((" " + editorRuleRepeatText(Cooldown(ticks), catalog, Locale0)).indexOf(' $seconds ') >= 0, '$ticks steps are not $seconds seconds');
	return 10;
}

/** The cards stand in the order in which the game runs the rules, and no number changes. */
private function checkOrder(level:Scenario):Void {
	final base = level.flow.rules[0];
	final changed = withRules(level, [
		renumbered(base, "rule.b", 5),
		renumbered(base, "rule.a", 5),
		renumbered(base, "rule.z", -1)
	]);
	final sentences = editorRuleSentences(changed, EN);
	require([for (sentence in sentences) sentence.rule.ruleId.text()].join(" ") == "rule.z rule.a rule.b", "the cards show another order than the game");
	require([for (rule in changed.flow.rules) rule.id.text()].join(" ") == "rule.b rule.a rule.z", "showing the cards moved a rule in the level");
	require([for (sentence in sentences) sentence.rule.priority].join(" ") == "-1 5 5", "a number of a rule changed");
}

/** Each card whose thing is gone says so, and one new choice repairs only that part. */
private function checkMissingTargets(level:Scenario):Void {
	final first = level.objects[0];
	final gone = new ScenarioId("thing.gone");
	var repaired = 0;
	for (rule in level.flow.rules) {
		final sentence = sentenceOf(level, rule);
		for (index in 0...sentence.cards.length) {
			final target = sentence.cards[index].target;
			// A rule creates its exit by naming it, so an exit can never be missing.
			if (target == null || target.reference.role == CampaignExitFlowReference)
				continue;
			// Put an ID that nothing has into exactly this part of the rule.
			final broken = switch applyPick(rule, target.address, target.index, target.reference.role, gone, level) {
				case null: continue;
				case value: value;
			};
			final brokenLevel = withRules(level, [broken]);
			final cards = sentenceOf(brokenLevel, broken).cards;
			for (other in 0...cards.length)
				require(cards[other].text.match(GoneCard(_)) == (other == index), '${rule.id.text()}: card $other does not say truly if its thing is gone');
			final missing = cards[index].target;
			require(missing != null && missing.reference.id.text() == gone.text() && missing.index == target.index,
				'${rule.id.text()}: a card with a missing thing offers no new choice');
			if (missing == null)
				continue;
			final again = applyPick(broken, missing.address, missing.index, missing.reference.role, target.reference.id, level);
			require(again != null && same(level, again, rule), '${rule.id.text()}: a new choice changed another part of the rule');
			repaired++;
		}
	}
	require(repaired > 10 && first != null, "too few cards were broken and repaired");
}

/** Moving or removing cards with words never changes a part that is written as text. */
private function checkEditsKeepText(level:Scenario):Void {
	final signal = EmitSignal(new ContentId("caxecraft:kept"));
	final base = level.flow.rules[0];
	final rule = withActions(base, [signal, base.actions[0]]);
	final sentence = sentenceOf(withRules(level, [rule]), rule);
	require(editorRuleHasText(sentence), "an action without words does not count as text");
	final moved = switch editFlowCard(rule, MoveDo(1, 0)) {
		case FlowRuleAuthored(next): next;
		case _: throw "a card could not pass a part that is written as text";
	};
	require(moved.actions.length == 2 && moved.actions[1].match(EmitSignal(_)), "a card that moved past a text part lost it");
	final removed = switch editFlowCard(moved, RemoveDo(0)) {
		case FlowRuleAuthored(next): next;
		case _: throw "a card with words could not be removed";
	};
	require(removed.actions.length == 1 && Type.enumEq(removed.actions[0], signal), "removing a card with words took a text part");
}

/** A missing thing never hides the other facts of a part that is written as text. */
private function checkGoneInsideText(level:Scenario):Void {
	final base = level.flow.rules[0];
	final gone = ObjectStateIs(new ScenarioId("thing.gone"), new ContentId("caxecraft:open"));
	final flag = FlagIs(new ScenarioId("flag.first"), true);
	final group = AnyOf([gone, flag, Not(flag)]);
	for (predicate in [group, Not(gone), All([group, AnyOf([flag, Not(flag)])])]) {
		final rule = withPredicate(base, predicate);
		final sentence = sentenceOf(withRules(level, [rule]), rule);
		final card = sentence.cards[1];
		require(card.text.match(GoneCard(LostInText)) && isRuleCardAsText(card) && editorRuleHasText(sentence),
			"a missing thing hides that its part is written as text");
		final actions = [for (button in editorRuleBar(editorLayout(800, 450), card)) button.action];
		require(actions.join(" ") == [ChooseTarget, OpenRuleText, RemoveCard].join(" "), 'a part of text with a missing thing has the buttons $actions');
		// Only the rows of this condition show, and never those of its neighbor.
		final inside = editorRuleNestedCards(sentence, card.part);
		require(inside.length > 0, "a part of text with a missing thing shows no rows inside");
		final neighbor = predicate.match(All(_)) ? editorRuleNestedCards(sentence, sentence.cards[2].part) : [];
		for (row in inside)
			require(neighbor.indexOf(row) < 0, "a condition shows a row of another condition");
		require(!predicate.match(All(_)) || neighbor.length > 0, "the other condition shows no rows inside");
	}
	final alone = withPredicate(base, gone);
	final plain = sentenceOf(withRules(level, [alone]), alone).cards[1];
	require(plain.text.match(GoneCard(LostThing)), "a card with words counts as text because its thing is gone");
	final known = editorRuleBar(editorLayout(800, 450), plain);
	require(known[known.length - 1].action == RemoveCard, "a condition cannot be removed");
	final silent = withActions(base, [ShowDialogue(new ScenarioId("words.gone"))]);
	final spoken = sentenceOf(withRules(level, [silent]), silent).cards;
	final talk = spoken[spoken.length - 1];
	require(talk.text.match(GoneCard(LostWords)), "a card does not say that its words are gone");
	final buttons = editorRuleBar(editorLayout(800, 450), talk);
	require(buttons[0].action == ChangeCard && buttons[1].action == WriteNewWords, "a card whose words are gone does not offer new words");
	final empty = withPredicate(base, All([]));
	require(sentenceOf(withRules(level, [empty]), empty).always, "a rule without a condition card offers no way to add one");
}

/** "I get" is only true for the player. An item for somebody else is a part of text. */
private function checkOtherOwner(level:Scenario):Void {
	var player:Null<ScenarioId> = null;
	var other:Null<ScenarioId> = null;
	for (object in level.objects)
		if (object.placement.match(PlayerSpawn(_)))
			player = object.id;
		else
			other = object.id;
	if (player == null || other == null)
		throw "rule cards: the level has no player or nothing else";
	final item = new ContentId("caxecraft:berries");
	final rule = withActions(withPredicate(level.flow.rules[0], InventoryHas(other, item, GreaterOrEqual, 1)),
		[GiveItem(other, item, 1), GiveItem(player, item, 1)]);
	final cards = sentenceOf(withRules(level, [rule]), rule).cards;
	require(cards[1].text.match(AsTextCard(_, _))
		&& cards[2].text.match(AsTextCard(_, _)), "an item of somebody else reads as an item of the player");
	require(cards[3].text.match(SentenceCard(GetItemMessage, _)), "an item for the player has no words");
}

/** The buttons work only on a mark that shows, and every mark shows on exactly one part. */
private function checkMarkShows(level:Scenario):Void {
	final layout = editorLayout(800, 450);
	final sentences = editorRuleSentences(level, EN);
	var hidden = 0;
	for (sentence in sentences)
		for (object in level.objects) {
			if (!flowRuleReferencesObject(sentence.rule, object.id))
				continue;
			for (marked in 0...sentence.cards.length + 1) {
				final mark = marked == sentence.cards.length ? MarkedRule(sentence.rule.ruleId) : MarkedCard(sentence.rule.ruleId, marked);
				final rows = editorRuleRows(object.id, false, sentences, [], 0, false, mark);
				final parts = editorRowParts(rows, layout);
				final showing = [for (part in parts) if (editorRuleMarkShows(mark, sentences, rows, part)) part];
				require(showing.length == 1, '${sentence.rule.ruleId.text()}: a mark shows on ${showing.length} parts');
				if (showing[0].first != 0)
					hidden++;
			}
			final other = MarkedCard(new ScenarioId("rule.other"), 0);
			final rows = editorRuleRows(object.id, false, sentences, [], 0, false, other);
			for (part in editorRowParts(rows, layout))
				require(!editorRuleMarkShows(other, sentences, rows, part), "the mark of another rule shows");
		}
	require(hidden > 0, "no mark was on a later part, so this check proves nothing");
}

private function withPredicate(rule:FlowRule, predicate:FlowPredicate):FlowRule
	return {
		id: rule.id,
		priority: rule.priority,
		repeat: rule.repeat,
		event: rule.event,
		predicate: predicate,
		actions: rule.actions
	};

/** Replace one reference as the pickers of the screen do. */
private function applyPick(rule:FlowRule, address:EditorFlowCardAddress, index:Int, role:EditorFlowReferenceRole, id:ScenarioId,
		level:Scenario):Null<FlowRule> {
	var result = applyFlowDocumentPick(rule, address, index, id, role, level);
	if (isWorldPickableFlowRole(role)) {
		// Borrow the kind of the old thing, because only its ID may differ.
		final old = referenceOf(rule, address, index);
		for (object in level.objects)
			if (object.id.text() == (id.text() == "thing.gone" && old != null ? old : id.text()))
				result = applyFlowWorldPick(rule, address, index, worldPickFor({id: id, tags: object.tags, placement: object.placement}));
	}
	return switch result {
		case FlowRuleAuthored(next): next;
		case _: null;
	};
}

private function referenceOf(rule:FlowRule, address:EditorFlowCardAddress, index:Int):Null<String> {
	final references = switch address {
		case WhenCardAddress: collectEventFlowReferences(rule.event);
		case IfCardAddress: collectPredicateFlowReferences(rule.predicate);
		case DoCardAddress(action): collectActionFlowReferences(rule.actions[action]);
	};
	return index < references.length ? references[index].id.text() : null;
}

private function same(level:Scenario, left:FlowRule, right:FlowRule):Bool
	return ScenarioWriter.write(withRules(level, [left])).compare(ScenarioWriter.write(withRules(level, [right]))) == 0;

private function firstThing(sentence:EditorRuleSentence, level:Scenario):Null<ScenarioId> {
	for (object in level.objects)
		if (flowRuleReferencesObject(sentence.rule, object.id))
			return object.id;
	return null;
}

private function ruleOf(level:Scenario, sentence:EditorRuleSentence):FlowRule {
	for (rule in level.flow.rules)
		if (rule.id.text() == sentence.rule.ruleId.text())
			return rule;
	throw "a card belongs to no rule";
}

private function sentenceOf(level:Scenario, rule:FlowRule):EditorRuleSentence {
	for (sentence in editorRuleSentences(level, EN))
		if (sentence.rule.ruleId.text() == rule.id.text())
			return sentence;
	throw "a rule has no cards";
}

private function renumbered(rule:FlowRule, id:String, priority:Int):FlowRule
	return {
		id: new ScenarioId(id),
		priority: priority,
		repeat: rule.repeat,
		event: rule.event,
		predicate: rule.predicate,
		actions: rule.actions
	};

private function withActions(rule:FlowRule, actions:Array<FlowAction>):FlowRule
	return {
		id: rule.id,
		priority: rule.priority,
		repeat: rule.repeat,
		event: rule.event,
		predicate: rule.predicate,
		actions: actions
	};

function withObjects(source:Scenario, objects:Array<ScenarioObject>):Scenario
	return {
		formatVersion: source.formatVersion,
		requiredFeatures: source.requiredFeatures,
		optionalFeatures: source.optionalFeatures,
		id: source.id,
		assetPack: source.assetPack,
		messages: source.messages,
		title: source.title,
		mode: source.mode,
		environment: source.environment,
		world: source.world,
		objects: objects,
		story: source.story,
		flow: source.flow,
		extensions: source.extensions
	};

function withRules(source:Scenario, rules:Array<FlowRule>):Scenario
	return {
		formatVersion: source.formatVersion,
		requiredFeatures: source.requiredFeatures,
		optionalFeatures: source.optionalFeatures,
		id: source.id,
		assetPack: source.assetPack,
		messages: source.messages,
		title: source.title,
		mode: source.mode,
		environment: source.environment,
		world: source.world,
		objects: source.objects,
		story: source.story,
		flow: {
			variables: source.flow.variables,
			sequences: source.flow.sequences,
			rules: rules
		},
		extensions: source.extensions
	};

private function require(condition:Bool, message:String):Void
	if (!condition)
		throw 'rule cards: $message';
