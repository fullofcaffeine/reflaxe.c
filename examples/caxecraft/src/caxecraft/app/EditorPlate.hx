package caxecraft.app;

import caxecraft.app.EditorLayout.EditorLayout;
import caxecraft.app.HudLayout.HudRectangle;
import caxecraft.app.HudLayout.HudTextBox;
import caxecraft.app.HudLayout.textBox;
import caxecraft.editor.EditorFlowProjection.EditorFlowRuleProjection;
import caxecraft.editor.EditorFlowProjection.EditorTriggerOverlap;
import caxecraft.editor.EditorFlowProjection.flowRuleReferencesObject;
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

	final add:HudRectangle;
	final remove:HudRectangle;
}

/** One row on the Rules side of a card. The numbers are positions in the lists of the screen. */
enum EditorRuleRow {
	/** Button that connects a zone with another thing. */
	ConnectRow;

	/** Warning that this zone shares room with another one. */
	OverlapRow(overlap:Int);

	/** Sentence for a thing that no rule names. */
	NoRulesRow;

	RuleNameRow(rule:Int);

	/** How early and how often a rule runs. */
	RulePolicyRow(rule:Int);

	/** WHEN, IF, or DO of a rule. */
	RuleCardRow(rule:Int, card:Int);

	/** One condition or action inside another one. */
	NestedCardRow(rule:Int, card:Int);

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
	return if (facts.textRefused && facts.thingChosen) CardPage else if (!facts.handActive) NoPage else if (facts.listOpen) ListPage else if (!facts.cardOpen
		&& facts.buildActive) NoPage else if (facts.thingChosen) CardPage else if (facts.placeChosen) PlacePage else NoPage;

/** Place the list so that the thing at position `shown` is in the visible part. */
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

/** Place the controls for one sentence. The preview takes all room that the others leave. */
function editorSayPlaces(layout:EditorLayout):EditorSayPlaces {
	final card = editorCardPlaces(layout);
	final body = card.body;
	final head = card.name.height;
	final half = Std.int((body.width - GAP) / 2);
	final fieldTop = card.rows.y;
	final buttons = body.y + body.height - head;
	final previewTop = fieldTop + head + GAP * 2;
	final size = layout.compact ? 14 : 18;
	return {
		previous: card.previous,
		part: card.part,
		next: card.next,
		field: area(body.x, fieldTop, body.width, head),
		preview: textBox(body.x + GAP, previewTop, body.width - GAP * 2, buttons - GAP - previewTop, size, size + 4, false),
		add: area(body.x, buttons, half, head),
		remove: area(body.x + body.width - half, buttons, half, head)
	};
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

/** List every row that the rules of one thing need, in the order of the screen. */
function editorRuleRows(thing:ScenarioId, isZone:Bool, rules:Array<EditorFlowRuleProjection>, overlaps:Array<EditorTriggerOverlap>, traceRows:Int,
		traceCut:Bool):Array<EditorRuleRow> {
	final rows:Array<EditorRuleRow> = [];
	if (isZone) {
		rows.push(ConnectRow);
		for (index in 0...overlaps.length)
			if (overlaps[index].first.text() == thing.text() || overlaps[index].second.text() == thing.text())
				rows.push(OverlapRow(index));
	}
	var named = false;
	for (index in 0...rules.length) {
		final rule = rules[index];
		if (!flowRuleReferencesObject(rule, thing))
			continue;
		named = true;
		rows.push(RuleNameRow(index));
		rows.push(RulePolicyRow(index));
		for (card in 0...rule.cards.length)
			rows.push(RuleCardRow(index, card));
		for (card in 0...rule.nestedCards.length)
			rows.push(NestedCardRow(index, card));
	}
	if (!named)
		rows.push(NoRulesRow);
	for (row in 0...traceRows)
		rows.push(TraceRow(row));
	if (traceCut)
		rows.push(TraceCutRow);
	return rows;
}

/** Return the height of one row together with the free line below it. */
function editorRuleRowHeight(row:EditorRuleRow):Int
	return switch row {
		case ConnectRow: 38;
		case OverlapRow(_): 26;
		case NoRulesRow: 60;
		case RuleNameRow(_): 24;
		case RulePolicyRow(_): 28;
		case RuleCardRow(_, _): 34;
		case NestedCardRow(_, _): 30;
		case TraceRow(_) | TraceCutRow: 20;
	};

/**
 * Cut the rows into parts that fit into the card, without losing or repeating one.
 *
 * All rows show together when they fit without the two buttons that turn the parts.
 * The name of a rule never stands alone at the end of a part.
 */
function editorRowParts(rows:Array<EditorRuleRow>, places:EditorCardPlaces):Array<EditorRowPart> {
	var total = 0;
	for (row in rows)
		total += editorRuleRowHeight(row);
	if (total <= places.body.height)
		return [{first: 0, count: rows.length}];
	final parts:Array<EditorRowPart> = [];
	var first = 0;
	var used = 0;
	for (index in 0...rows.length) {
		final height = editorRuleRowHeight(rows[index]);
		final needed = height + (isRuleName(rows[index]) && index + 1 < rows.length ? editorRuleRowHeight(rows[index + 1]) : 0);
		if (used + needed > places.rows.height && index > first) {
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

private function isRuleName(row:EditorRuleRow):Bool
	return switch row {
		case RuleNameRow(_): true;
		case _: false;
	};

/** Construct one rectangle. */
private inline function area(x:Int, y:Int, width:Int, height:Int):HudRectangle
	return {
		x: x,
		y: y,
		width: width,
		height: height
	};
