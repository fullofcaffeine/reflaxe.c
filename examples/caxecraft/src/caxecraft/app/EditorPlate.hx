package caxecraft.app;

import caxecraft.app.EditorLayout.EditorLayout;
import caxecraft.app.HudLayout.HudRectangle;
import caxecraft.app.HudLayout.HudTextBox;
import caxecraft.app.HudLayout.textBox;
import caxecraft.editor.EditorFlowProjection.EditorTriggerOverlap;
import caxecraft.editor.EditorRuleCards.showsRuleOn;
import caxecraft.editor.EditorRuleCards.EditorRuleCard;
import caxecraft.editor.EditorRuleCards.EditorRuleSentence;
import caxecraft.editor.EditorRuleCards.editorRuleNestedCards;
import caxecraft.editor.EditorRuleCards.isRuleCardAsText;
import caxecraft.scenario.ScenarioId;

/**
 * Decides what the plate at the right side of the editor shows, and where.
 *
 * Why: the plate once stacked the details of a thing, its rules, and the list of the
 * world. At 800x450 most of them had no room, and nothing said so. Now the plate shows
 * one page at a time, and whatever does not fit goes to a further part of that page.
 *
 * How: `editorPlatePage` names the page from the state of the screen. The list and the
 * card each have one function that places their controls. `editorRuleRows` lists the
 * rows of all rules of one thing, and `editorRowParts` cuts that list into parts that
 * fit. All functions are pure, so the drawing code, the pointer, and the tests get the
 * same answers.
 *
 * A list with a scroll bar would be the plausible other design. Parts with two large
 * buttons need no drag, and a small hand hits them more easily.
 */
/** The one page of the plate. */
enum abstract EditorPlatePage(Int) {
	/** The plate is closed, and the world has its place. */
	var NoPage = 0;

	/** The names of all things in the world. */
	var ListPage = 1;

	/** One chosen thing. */
	var CardPage = 2;

	/** Chosen blocks. They have no name and no rules. */
	var PlacePage = 3;

	/** The rules that no thing shows. It opens from the list and goes back to it. */
	var OtherRulesPage = 4;
}

/** The sides of the card of one thing. */
enum abstract EditorCardTab(Int) {
	/** Place, moves, turns, copy, and delete. */
	var ChangeTab = 0;

	/** The rules that name this thing. */
	var RulesTab = 1;

	/** What a character says. Other things have no such side. */
	var SayTab = 2;
}

/** State of the screen that decides which page shows. */
typedef EditorPlateFacts = {
	/** False in the plan, which opens the card of a chosen thing by itself. */
	final buildActive:Bool;

	/** The plate belongs to the Hand. All other tools close it. */
	final handActive:Bool;

	final thingChosen:Bool;
	final placeChosen:Bool;
	final cardOpen:Bool;
	final listOpen:Bool;

	/** The creator went from the open list to the rules that no thing shows. */
	final otherRules:Bool;

	/** A typed name or sentence of the chosen thing was refused, so its field must stay visible. */
	final textRefused:Bool;
}

/** Places of the list of the world for one number of things. */
typedef EditorListPlaces = {
	final title:HudTextBox;

	/** Which part of the list shows, or `null` while all names fit. */
	final part:Null<HudTextBox>;

	/** Button to the part before, or `null` while all names fit. */
	final previous:Null<HudRectangle>;

	/** Button to the part after, or `null` while all names fit. */
	final next:Null<HudRectangle>;

	final close:HudRectangle;

	/** One row for each name in this part. */
	final names:Array<HudRectangle>;

	/** Position of the first name of this part among all things. */
	final first:Int;

	/** Number of this part, from zero. */
	final index:Int;

	/** Number of parts, at least one. */
	final count:Int;
}

/** Places of the card that never move while its page stays open. */
typedef EditorCardPlaces = {
	final name:HudRectangle;
	final close:HudRectangle;

	/** Room below the tabs. */
	final body:HudRectangle;

	/** Button to the rules before. It shows only when the rules need several parts. */
	final previous:HudRectangle;

	final part:HudTextBox;
	final next:HudRectangle;

	/** Room for rows below the two buttons above. */
	final rows:HudRectangle;
}

/** One tab of a card, and its place. */
typedef EditorCardTabPlace = {
	final tab:EditorCardTab;
	final place:HudRectangle;
}

/** Places of the side of a card that shows one sentence of a character. */
typedef EditorSayPlaces = {
	/** Button to the sentence before. It shows only when there are several. */
	final previous:HudRectangle;

	final part:HudTextBox;
	final next:HudRectangle;

	/** Field for typing. It shows one line and moves with the cursor. */
	final field:HudRectangle;

	/** The whole sentence in large letters, or a warning about it. */
	final preview:HudTextBox;

	/** Line that says that a change stays here, or `null` while no place shares them. */
	final note:Null<HudTextBox>;

	final add:HudRectangle;
	final remove:HudRectangle;
}

/** One row on the Rules side of a card. The numbers are positions in the lists of the screen. */
enum EditorRuleRow {
	/** Button that starts a new rule about this thing. */
	NewRuleRow;

	/** One entry of the choices for a new rule or a new action. */
	ChoiceRow(option:Int);

	/** Button that connects a zone with another thing. */
	ConnectRow;

	/** Warning that this zone shares room with another one. */
	OverlapRow(overlap:Int);

	/** Sentence for a thing that no rule names. */
	NoRulesRow;

	/** Head of rule number `number` of this thing. */
	RuleHeadRow(rule:Int, number:Int);

	/** One part of the sentence of a rule. */
	RuleCardRow(rule:Int, card:Int);

	/** One condition or action inside the marked card. */
	NestedCardRow(rule:Int, card:Int);

	/** Buttons that add a condition or an action. */
	RuleAddRow(rule:Int);

	/** How often a rule happens. It is the last part of the sentence. */
	RuleRepeatRow(rule:Int);

	/** Label the separate read-only log for the whole level. */
	TraceHeadingRow;

	/** One step that the rules did in the last test. */
	TraceRow(row:Int);

	/** The test did more steps than the list keeps. */
	TraceCutRow;
}

/** Movement of the mouse wheel over the plate. */
typedef EditorPlateWheel = {
	/** Movement that is not a whole step yet. */
	final moved:Float;

	/** Seconds for which more movement does nothing. */
	final rest:Float;

	/** Part to show now: -1 for the one before, 1 for the one after, or 0. */
	final step:Int;
}

/** What the creator tapped in a sentence. */
enum EditorRuleMark {
	/** The head of the sentence, and so the whole rule. */
	MarkedRule(rule:ScenarioId);

	/** One card, by its position in the sentence. */
	MarkedCard(rule:ScenarioId, card:Int);
}

/** Room of the Rules side. */
typedef EditorRuleRoom = {
	/** Room for the rows while all of them fit. */
	final all:HudRectangle;

	/** Room below the two buttons that turn the parts. */
	final part:HudRectangle;

	/** Line at the bottom with the buttons of the marked card. */
	final bar:HudRectangle;
}

/** What one button of the bottom line does. */
enum abstract EditorRuleAction(Int) {
	/** Choose another kind of card. */
	var ChangeCard = 0;

	/** Choose another thing, goal, or other words for this card. */
	var ChooseTarget = 1;

	var OpenRuleText = 2;
	var MoveCardUp = 3;
	var MoveCardDown = 4;
	var RemoveCard = 5;
	var RemoveWholeRule = 6;

	/** Open the sentences that this card shows. */
	var ChangeWords = 7;

	/** Give the card a first sentence, because its old ones were removed. */
	var WriteNewWords = 8;
}

/** One button of the bottom line. */
typedef EditorRuleButton = {
	final action:EditorRuleAction;
	final place:HudRectangle;
}

/** Rows that show at the same time: the first one, and how many. */
typedef EditorRowPart = {
	final first:Int;
	final count:Int;
}

/** Distances of the rows of the Change side from the top of its room. */
typedef EditorChangeRows = {
	final place:Int;
	final move:Int;

	/** Row that turns the thing, or -1 for a thing without a front. */
	final turn:Int;

	/** Row that changes the size of a trigger, or -1 for all other things. */
	final resize:Int;

	final actions:Int;

	/** Exact size of the thing. */
	final size:Int;

	/** First free row below all of them. */
	final after:Int;
}

/** Name the page for the present state of the screen. */
function editorPlatePage(facts:EditorPlateFacts):EditorPlatePage
	return if (facts.listOpen && facts.otherRules && (facts.handActive || facts.textRefused)) OtherRulesPage else if (facts.textRefused && facts.thingChosen)
		CardPage else if (!facts.handActive) NoPage else if (facts.listOpen) ListPage else if (!facts.cardOpen
		&& facts.buildActive) NoPage else if (facts.thingChosen) CardPage else if (facts.placeChosen) PlacePage else NoPage;

/**
 * Place the list so that the row at position `shown` is in the visible part.
 *
 * `things` counts the rows: one for each thing, and one more for the other rules.
 */
function editorListPlaces(layout:EditorLayout, things:Int, shown:Int):EditorListPlaces {
	final plate = layout.details;
	final head = headHeight(layout);
	final edge = plateEdge(layout);
	final left = plate.x + edge;
	final top = plate.y + edge;
	final wide = plate.width - edge * 2;
	final listTop = top + head + GAP;
	final listHeight = plate.y + plate.height - edge - listTop;
	final perPart = Std.int(listHeight / NAME_ROW);
	final count = things <= perPart ? 1 : Std.int((things + perPart - 1) / perPart);
	final wanted = shown < 0 ? 0 : shown >= things ? things - 1 : shown;
	final index = wanted < 0 ? 0 : Std.int(wanted / perPart);
	final first = index * perPart;
	final row = Std.int(listHeight / perPart);
	final close = area(left + wide - head, top, head, head);
	final several = count > 1;
	final textLeft = left + (several ? head + GAP : 0);
	final textWide = close.x - GAP - textLeft - (several ? head + GAP : 0);
	final size = layout.compact ? 14 : 18;
	final remaining = things - first;
	return {
		title: textBox(textLeft, top + (several ? 0 : Std.int((head - size) / 2)), textWide, size + 2, size, size + 2, false),
		part: several ? textBox(textLeft, top + head - size - 2, textWide, size + 2, size, size + 2, false) : null,
		previous: several ? area(left, top, head, head) : null,
		next: several ? area(close.x - GAP - head, top, head, head) : null,
		close: close,
		names: [
			for (place in 0...(remaining < perPart ? remaining : perPart))
				area(left, listTop + place * row, wide, row)
		],
		first: first,
		index: index,
		count: count
	};
}

/** Place the tabs of a card. Only a character has the tab with its sentences. */
function editorCardTabs(layout:EditorLayout, speaks:Bool):Array<EditorCardTabPlace> {
	final card = editorCardPlaces(layout);
	final left = card.name.x;
	final top = card.name.y + card.name.height + GAP;
	final wide = card.body.width;
	final tabs = speaks ? [ChangeTab, SayTab, RulesTab] : [ChangeTab, RulesTab];
	final width = Std.int((wide - GAP * (tabs.length - 1)) / tabs.length);
	return [
		for (index in 0...tabs.length)
			{
				tab: tabs[index],
				place: area(index == tabs.length - 1 ? left + wide - width : left + index * (width + GAP), top, width, card.name.height)
			}
	];
}

/**
 * Place the controls for one sentence. The preview takes all room that the others leave.
 *
 * `shared` is true when another place shows the same words. Then a note stands below the preview.
 */
function editorSayPlaces(layout:EditorLayout, shared:Bool):EditorSayPlaces {
	final card = editorCardPlaces(layout);
	final body = card.body;
	final head = card.name.height;
	final half = Std.int((body.width - GAP) / 2);
	final fieldTop = card.rows.y;
	final buttons = body.y + body.height - head;
	final previewTop = fieldTop + head + GAP * 2;
	final size = layout.compact ? 14 : 18;
	final noteLine = layout.compact ? 16 : 20;
	final noteTop = buttons - GAP - noteLine;
	return {
		previous: card.previous,
		part: card.part,
		next: card.next,
		field: area(body.x, fieldTop, body.width, head),
		preview: textBox(body.x + GAP, previewTop, body.width - GAP * 2, (shared ? noteTop : buttons) - GAP - previewTop, size, size + 4, false),
		note: shared ? textBox(body.x + GAP, noteTop, body.width - GAP * 2, noteLine, layout.compact ? 14 : 16, noteLine, true) : null,
		add: area(body.x, buttons, half, head),
		remove: area(body.x + body.width - half, buttons, half, head)
	};
}

/** Place the button that goes from the words of a card back to its rule. It has the room of the tabs. */
function editorBackToRule(layout:EditorLayout):HudRectangle {
	final card = editorCardPlaces(layout);
	return area(card.name.x, card.name.y + card.name.height + GAP, card.body.width, card.name.height);
}

/** Place the name, the close button, and the room below the tabs. */
function editorCardPlaces(layout:EditorLayout):EditorCardPlaces {
	final plate = layout.details;
	final head = headHeight(layout);
	final edge = plateEdge(layout);
	final left = plate.x + edge;
	final top = plate.y + edge;
	final wide = plate.width - edge * 2;
	final tabs = top + head + GAP;
	final bodyTop = tabs + head + GAP;
	final body = area(left, bodyTop, wide, plate.y + plate.height - edge - bodyTop);
	final pager = layout.compact ? 32 : 36;
	final size = layout.compact ? 16 : 18;
	return {
		name: area(left, top, wide - head - GAP, head),
		close: area(left + wide - head, top, head, head),
		body: body,
		previous: area(left, bodyTop, PAGER_WIDTH, pager),
		part: textBox(left + PAGER_WIDTH + GAP, bodyTop + Std.int((pager - size) / 2), wide - (PAGER_WIDTH + GAP) * 2, size, size, size, false),
		next: area(left + wide - PAGER_WIDTH, bodyTop, PAGER_WIDTH, pager),
		rows: area(left, bodyTop + pager + GAP, wide, body.height - pager - GAP)
	};
}

/** Place the rows of the Change side, so that all of them fit in the smallest window. */
function editorChangeRows(layout:EditorLayout, turns:Bool, resizes:Bool):EditorChangeRows {
	final step = layout.compact ? 30 : 36;
	final move = layout.compact ? 24 : 32;
	final afterMove = move + step;
	final afterTurn = afterMove + (turns ? step : 0);
	final actions = afterTurn + (resizes ? step : 0);
	final size = actions + step + 4;
	return {
		place: 0,
		move: move,
		turn: turns ? afterMove : -1,
		resize: resizes ? afterTurn : -1,
		actions: actions,
		size: size,
		after: size + 24
	};
}

/**
 * List every row that the rules of one thing need, in the order of the screen.
 *
 * `rules` stand in the order in which they run. A card that is written as text shows what
 * is inside it only while it is marked, so that the other rules stay short.
 */
function editorRuleRows(thing:ScenarioId, isZone:Bool, rules:Array<EditorRuleSentence>, overlaps:Array<EditorTriggerOverlap>,
		mark:Null<EditorRuleMark>):Array<EditorRuleRow> {
	final rows:Array<EditorRuleRow> = [NewRuleRow];
	if (isZone) {
		rows.push(ConnectRow);
		for (index in 0...overlaps.length)
			if (overlaps[index].first.text() == thing.text() || overlaps[index].second.text() == thing.text())
				rows.push(OverlapRow(index));
	}
	var number = 0;
	for (index in 0...rules.length) {
		final sentence = rules[index];
		if (!showsRuleOn(sentence, thing))
			continue;
		number++;
		pushRuleRows(rows, sentence, index, number, mark);
	}
	if (number == 0)
		rows.push(NoRulesRow);
	return rows;
}

/** The last test belongs to the whole world. It has its own pages and no rule actions. */
function editorTraceRows(traceRows:Int, traceCut:Bool):Array<EditorRuleRow> {
	final rows:Array<EditorRuleRow> = [TraceHeadingRow];
	for (row in 0...traceRows)
		rows.push(TraceRow(row));
	if (traceCut)
		rows.push(TraceCutRow);
	return rows;
}

/** List every row of the rules that no thing shows. They have no zone and no steps of a test. */
function editorOtherRuleRows(rules:Array<EditorRuleSentence>, mark:Null<EditorRuleMark>):Array<EditorRuleRow> {
	final rows:Array<EditorRuleRow> = [];
	var number = 0;
	for (index in 0...rules.length)
		if (rules[index].other) {
			number++;
			pushRuleRows(rows, rules[index], index, number, mark);
		}
	return rows;
}

/** Add the head, the cards, and the last two rows of one rule. */
private function pushRuleRows(rows:Array<EditorRuleRow>, sentence:EditorRuleSentence, index:Int, number:Int, mark:Null<EditorRuleMark>):Void {
	rows.push(RuleHeadRow(index, number));
	for (card in 0...sentence.cards.length) {
		rows.push(RuleCardRow(index, card));
		if (isMarkedCard(mark, sentence, card) && isRuleCardAsText(sentence.cards[card]))
			for (nested in editorRuleNestedCards(sentence, sentence.cards[card].part))
				rows.push(NestedCardRow(index, nested));
	}
	rows.push(RuleAddRow(index));
	rows.push(RuleRepeatRow(index));
}

/** True when the creator marked this whole rule. */
function isMarkedRule(mark:Null<EditorRuleMark>, sentence:EditorRuleSentence):Bool {
	if (mark == null)
		return false;
	return switch mark {
		case MarkedRule(rule): rule.text() == sentence.rule.ruleId.text();
		case MarkedCard(_, _): false;
	};
}

/** True when the creator marked this card. */
function isMarkedCard(mark:Null<EditorRuleMark>, sentence:EditorRuleSentence, card:Int):Bool {
	if (mark == null)
		return false;
	return switch mark {
		case MarkedCard(rule, marked): marked == card && rule.text() == sentence.rule.ruleId.text();
		case MarkedRule(_): false;
	};
}

/** Return the rule of a mark. */
function ruleOfMark(mark:EditorRuleMark):ScenarioId
	return switch mark {
		case MarkedRule(rule) | MarkedCard(rule, _): rule;
	};

/**
 * True when the marked card, or the head of the marked rule, is on the part that shows.
 *
 * The buttons at the bottom ask this first, so they can never change a card that the
 * creator does not see.
 */
function editorRuleMarkShows(mark:EditorRuleMark, rules:Array<EditorRuleSentence>, rows:Array<EditorRuleRow>, part:EditorRowPart):Bool {
	for (row in part.first...part.first + part.count) {
		final marked = switch rows[row] {
			case RuleHeadRow(rule, _): isMarkedRule(mark, rules[rule]);
			case RuleCardRow(rule, card): isMarkedCard(mark, rules[rule], card);
			case _: false;
		};
		if (marked)
			return true;
	}
	return false;
}

/** Return the height of one row together with the free line below it. */
function editorRuleRowHeight(row:EditorRuleRow, compact:Bool):Int
	return switch row {
		case ConnectRow | NewRuleRow: compact ? 34 : 42;
		case OverlapRow(_): compact ? 46 : 50;
		case NoRulesRow: compact ? 44 : 60;
		case RuleHeadRow(_, _): compact ? 24 : 32;
		case RuleCardRow(_, _) | ChoiceRow(_): compact ? 44 : 62;
		case NestedCardRow(_, _): 30;
		case RuleAddRow(_): compact ? 32 : 42;
		case RuleRepeatRow(_): compact ? 46 : 54;
		case TraceHeadingRow: compact ? 30 : 38;
		case TraceRow(_) | TraceCutRow: compact ? 24 : 30;
	};

/** Return the visible place of one row. The free line below it does not answer a tap. */
function editorRuleRowPlace(layout:EditorLayout, row:EditorRuleRow, left:Int, top:Int, width:Int):HudRectangle
	return area(left, top, width, editorRuleRowHeight(row, layout.compact) - GAP);

/** Place the rows of the rules and the line with the buttons below them. */
function editorRuleRoom(layout:EditorLayout):EditorRuleRoom {
	final card = editorCardPlaces(layout);
	final high = layout.compact ? 32 : 40;
	final top = card.body.y + card.body.height - high;
	return {
		all: area(card.body.x, card.body.y, card.body.width, top - GAP - card.body.y),
		part: area(card.rows.x, card.rows.y, card.rows.width, top - GAP - card.rows.y),
		bar: area(card.body.x, top, card.body.width, high)
	};
}

/**
 * Place the picture and the text of one card inside its row.
 *
 * The text has two lines in a small window and three in a large one. Longer names are cut
 * by `editorRuleCardText`, so the words of the sentence always have room.
 */
function editorRuleCardArea(layout:EditorLayout, left:Int, top:Int, width:Int):{final picture:HudRectangle; final text:HudTextBox;} {
	final height = editorRuleRowHeight(RuleCardRow(0, 0), layout.compact) - GAP;
	final side = layout.compact ? 28 : 36;
	final size = layout.compact ? 14 : 16;
	final line = layout.compact ? 17 : 18;
	final lines = layout.compact ? 2 : 3;
	final textLeft = left + side + 14;
	return {
		picture: area(left + 6, top + Std.int((height - side) / 2), side, side),
		text: textBox(textLeft, top + Std.int((height - line * lines) / 2), left + width - 8 - textLeft, line * lines, size, line, true)
	};
}

/** Place a full line of text on a button that is as wide as the plate. */
function editorRuleLineText(layout:EditorLayout, row:HudRectangle):HudTextBox {
	final size = layout.compact ? 14 : 16;
	final line = layout.compact ? 17 : 20;
	return textBox(row.x + 8, row.y + 2, row.width - 16, row.height - 5, size, line, true);
}

/** Split one row into the buttons that add a condition and an action. */
function editorRuleAddPlaces(left:Int, top:Int, width:Int, compact:Bool, needsCondition:Bool):{final condition:Null<HudRectangle>; final action:HudRectangle;} {
	final height = editorRuleRowHeight(RuleAddRow(0), compact) - GAP;
	final half = Std.int((width - GAP) / 2);
	return {
		condition: needsCondition ? area(left, top, half, height) : null,
		action: area(left + width - half, top, half, height)
	};
}

/**
 * Place the buttons for the marked card, or for the whole rule when `card` is `null`.
 *
 * Only actions can move, because the order of conditions changes nothing. A part that is
 * written as text has a button to the text. It offers no other kind of card, because that would
 * silently drop everything inside it. When a thing in it is gone, choosing a new one comes
 * first. A card with words opens its sentences. The event cannot be removed alone: a rule without it would never start.
 */
function editorRuleBar(layout:EditorLayout, card:Null<EditorRuleCard>):Array<EditorRuleButton> {
	final room = editorRuleRoom(layout).bar;
	final actions:Array<EditorRuleAction> = [];
	if (card == null) {
		actions.push(OpenRuleText);
		actions.push(RemoveWholeRule);
	} else {
		final asText = isRuleCardAsText(card);
		final target = card.target;
		if (!asText)
			actions.push(ChangeCard);
		if (target != null)
			actions.push(asText
				|| target.reference.role != DialogueFlowReference ? ChooseTarget : card.text.match(GoneCard(_)) ? WriteNewWords : ChangeWords);
		if (asText)
			actions.push(OpenRuleText);
		switch card.part {
			case EventPart:
			case ConditionPart(_):
				actions.push(RemoveCard);
			case ActionPart(_):
				actions.push(MoveCardUp);
				actions.push(MoveCardDown);
				actions.push(RemoveCard);
		}
	}
	final gap = 4;
	final narrow = layout.compact ? 24 : 36;
	var words = 0;
	for (action in actions)
		if (!isRuleArrow(action))
			words++;
	final free = room.width - gap * (actions.length - 1) - narrow * (actions.length - words);
	final result:Array<EditorRuleButton> = [];
	var left = room.x;
	for (action in actions) {
		final width = isRuleArrow(action) ? narrow : Std.int(free / words);
		result.push({action: action, place: area(left, room.y, width, room.height)});
		left += width + gap;
	}
	return result;
}

/** True for a button that shows an arrow and not a word. */
function isRuleArrow(action:EditorRuleAction):Bool
	return action == MoveCardUp || action == MoveCardDown;

/**
 * Cut the rows into parts that fit into the card, without losing or repeating one.
 *
 * All rows show together when they fit without the two buttons that turn the parts.
 * The head of a rule never stands alone at the end of a part.
 */
function editorRowParts(rows:Array<EditorRuleRow>, layout:EditorLayout):Array<EditorRowPart> {
	final room = editorRuleRoom(layout);
	final compact = layout.compact;
	var total = 0;
	for (row in rows)
		total += editorRuleRowHeight(row, compact);
	if (total <= room.all.height)
		return [{first: 0, count: rows.length}];
	final parts:Array<EditorRowPart> = [];
	var first = 0;
	var used = 0;
	for (index in 0...rows.length) {
		final height = editorRuleRowHeight(rows[index], compact);
		final needed = height + (isRuleHead(rows[index]) && index + 1 < rows.length ? editorRuleRowHeight(rows[index + 1], compact) : 0);
		if (used + needed > room.part.height && index > first) {
			parts.push({first: first, count: index - first});
			first = index;
			used = 0;
		}
		used += height;
	}
	parts.push({first: first, count: rows.length - first});
	return parts;
}

/** The wheel before its first movement. */
function restingEditorPlateWheel():EditorPlateWheel
	return {moved: 0.0, rest: 0.0, step: 0};

/**
 * Turn the movement of a wheel into single steps.
 *
 * A mouse sends one whole number for each notch. A trackpad sends many small numbers
 * during one swipe. They are collected here, and after a step the wheel rests for a
 * moment, so that one swipe does not run through the whole list. Another direction
 * starts again from zero.
 */
function nextEditorPlateWheel(before:EditorPlateWheel, wheel:Float, seconds:Float):EditorPlateWheel {
	final rest = before.rest > seconds ? before.rest - seconds : 0.0;
	if (rest > 0.0)
		return {moved: 0.0, rest: rest, step: 0};
	final turned = before.moved * wheel < 0.0;
	final moved = turned ? wheel : before.moved + wheel;
	final step = moved >= 1.0 ? -1 : moved <= -1.0 ? 1 : 0;
	return {moved: step == 0 ? moved : 0.0, rest: step == 0 ? 0.0 : WHEEL_REST_SECONDS, step: step};
}

/** Return the position of the part that holds one row. A row behind the end gives the last part. */
function editorPartOfRow(parts:Array<EditorRowPart>, row:Int):Int {
	for (index in 0...parts.length)
		if (row < parts[index].first + parts[index].count)
			return index;
	return parts.length - 1;
}

/** Free space between two controls of the plate. */
private final GAP:Int = 4;

/** Width of the two buttons that turn the parts of the rules. */
private final PAGER_WIDTH:Int = 60;

/** Time after one step of the wheel in which more movement does nothing. */
private final WHEEL_REST_SECONDS:Float = 0.15;

/** Smallest height of one name in the list. */
private final NAME_ROW:Int = 28;

/** Height of the top row and of the tabs. */
private function headHeight(layout:EditorLayout):Int
	return layout.compact ? 36 : 44;

/** Free space inside the edge of the plate. */
private function plateEdge(layout:EditorLayout):Int
	return layout.compact ? 8 : 10;

private function isRuleHead(row:EditorRuleRow):Bool
	return row.match(RuleHeadRow(_, _));

/** Construct one rectangle. */
private inline function area(x:Int, y:Int, width:Int, height:Int):HudRectangle
	return {
		x: x,
		y: y,
		width: width,
		height: height
	};
