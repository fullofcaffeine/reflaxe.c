package caxecraft.app;

import caxecraft.app.EditorPointer.contains;
import caxecraft.app.HudLayout.HudRectangle;
import caxecraft.app.HudLayout.HudTextBox;
import caxecraft.app.HudLayout.textBox;
import caxecraft.editor.EditorFocus.EditorFocusTarget;
import caxecraft.editor.EditorFocus.mainFocusOrder;
import caxecraft.editor.EditorFocus.moreFocusOrder;

/**
 * Computes every rectangle of the editor screen from the size of the window.
 *
 * Why: the drawing code, the mouse, and the tests must agree about the place of
 * each control. The old screen kept these numbers inside its drawing code, and
 * at 800x450 buttons lay on top of each other without any test that noticed.
 *
 * How: the world fills the window above a wooden workbench. The workbench holds
 * Undo and Redo, four large tools, and More. The top row holds Worlds, Save, the
 * name, and Play. All functions here are pure: numbers go in, rectangles come out.
 *
 * `millimetre` is the number of pixels in one millimetre of a touch screen, or
 * zero for a mouse. A finger needs at least nine millimetres, so a touch screen
 * makes small controls larger. A mouse keeps the drawn sizes.
 */
/** All places of the editor screen for one window. */
typedef EditorLayout = {
	/** True for a small window, which uses smaller letters and gaps. */
	final compact:Bool;

	/** Visible part of the world. */
	final world:HudRectangle;

	/** Wooden workbench along the lower edge. */
	final bench:HudRectangle;

	final back:HudRectangle;
	final save:HudRectangle;
	final name:HudRectangle;
	final play:HudRectangle;
	final undo:HudRectangle;
	final redo:HudRectangle;
	final hand:HudRectangle;
	final blocks:HudRectangle;
	final dig:HudRectangle;
	final things:HudRectangle;
	final more:HudRectangle;

	/** Row of blocks. It shows only while Blocks is chosen. */
	final strip:HudRectangle;

	/** Number of square places in the row of blocks. */
	final stripPlaces:Int;

	/** Side of one square place in the row of blocks. */
	final stripSlot:Int;

	/** Picture of Ivvy, who says what to do now. */
	final ivvy:HudRectangle;

	/** Largest room for Ivvy's sentence. The drawn bubble is only as large as the text. */
	final sentence:HudTextBox;

	/** Room for the details at the right side, above the row of blocks. */
	final details:HudRectangle;

	/** The same down to the workbench, for the time without that row; see `editorDetailsArea`. */
	final tallDetails:HudRectangle;

	/** Size of ordinary letters on buttons. */
	final textSize:Int;

	/**
	 * Distance that a pressed pointer may move and still count as one tap.
	 *
	 * It grows with the drawn size: 8 pixels in a small window, 12 in a large one, and
	 * at least 1.5 millimetres on a touch screen. So a small shake of a child's hand
	 * is still a tap. One pixel more is a drag, which only looks around.
	 */
	final slack:Int;
}

/**
 * The one panel that takes all input now.
 *
 * Drawing, clicks, and keys ask for the same answer. So a click can never reach
 * something that another panel hides.
 */
enum abstract EditorOpenPanel(Int) {
	/** Only the world and its ordinary controls. */
	var NoPanel = 0;

	/** The question before unsaved work can be lost. */
	var LeaveQuestion = 1;

	var TextPanel = 2;
	var AssetPanel = 3;
	var EnvironmentPanel = 4;
	var FlowCardPanel = 5;
	var FlowDocumentPanel = 6;
	var FlowDefinitionPanel = 7;
	var MorePanel = 8;
}

/** Facts about every panel of the editor. Several can be open below one another. */
typedef EditorPanelFacts = {
	final question:Bool;
	final text:Bool;
	final assets:Bool;
	final environment:Bool;
	final flowCards:Bool;
	final flowDocuments:Bool;
	final flowDefinitions:Bool;
	final more:Bool;
}

/** Everything that can cover a part of the world in one frame. */
typedef EditorWorldCover = {
	/** An open panel covers the whole world. */
	final panel:EditorOpenPanel;

	/** The row of blocks, or the plate with the keys of the Hand at the same place. */
	final stripShown:Bool;

	final detailsShown:Bool;

	/** Ivvy's speech bubble as it was last drawn, or `null` before the first frame. */
	final bubble:Null<HudRectangle>;
}

/** What decides which control lies under the pointer, compared from frame to frame. */
typedef EditorPicture = {
	final panel:EditorOpenPanel;
	final detailsShown:Bool;

	/** Row of the chosen thing in the world list, or -1 while nothing or a place is chosen. */
	final chosen:Int;

	/** True while a place is chosen. Its rows push down everything below them. */
	final placeChosen:Bool;

	/** Rule cards of the chosen thing, or -1 while More Details is closed; see `flowCardCount`. */
	final cards:Int;
}

/** Heights of the rows in the details of one chosen thing, from the top of the plate. */
typedef EditorDetailsRows = {
	final name:Int;
	final place:Int;
	final move:Int;

	/** Row that turns the thing, or -1 for a thing without a front. */
	final turn:Int;

	/** Row that changes the size of a trigger, or -1 for all other things. */
	final resize:Int;

	final actions:Int;

	/** First free row below the actions. */
	final after:Int;
}

/** Places of the question about unsaved work. */
typedef EditorLeaveLayout = {
	final panel:HudRectangle;
	final ivvy:HudRectangle;
	final title:HudTextBox;
	final explanation:HudTextBox;
	final keep:HudRectangle;
	final saveAndLeave:HudRectangle;
	final leave:HudRectangle;
}

/** Places of the row of blocks for one number of blocks. */
typedef EditorBlockStrip = {
	/** Name of the chosen block. */
	final label:HudTextBox;

	/** One square for each block on this page. */
	final slots:Array<HudRectangle>;

	/** Position of the first block on this page in the list of all blocks. */
	final first:Int;

	/** Button to the page before, or `null` when all blocks fit. */
	final previous:Null<HudRectangle>;

	/** Button to the page after, or `null` when all blocks fit. */
	final next:Null<HudRectangle>;
}

/** Smallest side of a control for a finger, in millimetres. */
final EDITOR_FINGER_MILLIMETRES:Int = 9;

/** Largest number of blocks in the row at one time. */
private final STRIP_PLACES:Int = 9;

/** Free space between two squares in the row of blocks. */
private final STRIP_GAP:Int = 4;

/** Place every control for one window. */
function editorLayout(width:Int, height:Int, millimetre:Float = 0.0):EditorLayout {
	final compact = width < 1180 || height < 640;
	final finger = pixels(millimetre, EDITOR_FINGER_MILLIMETRES);
	final margin = compact ? 10 : 18;
	final gap = compact ? 8 : 12;
	final button = atLeast(compact ? 40 : 52, finger);
	final back = area(margin, margin, compact ? 112 : 146, button);
	final save = area(right(back) + gap, margin, compact ? 122 : 146, button);
	final playWidth = compact ? 124 : 180;
	final play = area(width - margin - playWidth, margin, playWidth, button + (compact ? 4 : 10));
	final nameRoom = play.x - right(save) - gap * 2;
	final nameWidth = atMost(compact ? 260 : 340, nameRoom);
	final name = area(right(save) + gap + Std.int((nameRoom - nameWidth) / 2), margin, nameWidth, button);

	final small = atLeast(compact ? 36 : 44, finger);
	final smallGap = compact ? 6 : 10;
	final toolHeight = atLeast(compact ? 80 : 98, finger);
	final benchHeight = atLeast(small * 2 + smallGap, toolHeight) + (compact ? 20 : 34);
	final bench = area(0, height - benchHeight, width, benchHeight);
	final smallTop = bench.y + Std.int((benchHeight - small * 2 - smallGap) / 2);
	final undo = area(margin, smallTop, compact ? 122 : 146, small);
	final redo = area(margin, smallTop + small + smallGap, undo.width, small);
	final toolTop = bench.y + Std.int((benchHeight - toolHeight) / 2) + (compact ? 2 : 4);
	final moreWidth = atLeast(compact ? 84 : 118, finger);
	final more = area(width - margin - moreWidth, toolTop, moreWidth, toolHeight);
	final toolWidth = compact ? 112 : 158;
	final toolGap = compact ? 8 : 16;
	final toolRoom = more.x - right(undo);
	final toolLeft = right(undo) + Std.int((toolRoom - toolWidth * 4 - toolGap * 3) / 2);

	final slot = atLeast(compact ? 40 : 52, finger);
	final labelWidth = compact ? 150 : 210;
	final places = atMost(STRIP_PLACES, Std.int((width - margin * 2 - labelWidth - gap * 2) / (slot + STRIP_GAP)));
	final stripWidth = labelWidth + places * (slot + STRIP_GAP) + gap * 2;
	final strip = area(Std.int((width - stripWidth) / 2), bench.y - slot - (compact ? 18 : 24), stripWidth, slot + 10);

	final ivvySize = compact ? 58 : 84;
	final ivvy = area(margin, margin + play.height + (compact ? 4 : 10), ivvySize, ivvySize);
	final detailsTop = margin + play.height + gap;
	final details = area(width - margin - 270, detailsTop, 270, strip.y - detailsTop - gap);
	final sentenceLeft = right(ivvy) + (compact ? 22 : 30);
	final sentence = textBox(sentenceLeft, ivvy.y + (compact ? 12 : 18), atMost(760, details.x - sentenceLeft - gap * 2), compact ? 84 : 78,
		compact ? 16 : 20, compact ? 21 : 26, false);
	return {
		compact: compact,
		world: area(0, 0, width, bench.y),
		bench: bench,
		back: back,
		save: save,
		name: name,
		play: play,
		undo: undo,
		redo: redo,
		hand: area(toolLeft, toolTop, toolWidth, toolHeight),
		blocks: area(toolLeft + (toolWidth + toolGap), toolTop, toolWidth, toolHeight),
		dig: area(toolLeft + (toolWidth + toolGap) * 2, toolTop, toolWidth, toolHeight),
		things: area(toolLeft + (toolWidth + toolGap) * 3, toolTop, toolWidth, toolHeight),
		more: more,
		strip: strip,
		stripPlaces: places,
		stripSlot: slot,
		ivvy: ivvy,
		sentence: sentence,
		details: details,
		tallDetails: area(details.x, detailsTop, details.width, bench.y - detailsTop - gap),
		textSize: compact ? 16 : 20,
		slack: atLeast(compact ? 8 : 12, pixels(millimetre, 1.5))
	};
}

/**
 * Place the row for `count` blocks, so that the chosen one is on the page.
 *
 * All blocks share the row while they fit. With more blocks, the first and the
 * last place become page buttons.
 */
function editorBlockStrip(layout:EditorLayout, count:Int, chosen:Int):EditorBlockStrip {
	final row = layout.strip;
	final slot = layout.stripSlot;
	final top = row.y + Std.int((row.height - slot) / 2);
	final step = slot + STRIP_GAP;
	final left = right(row) - layout.stripPlaces * step - 4;
	final paged = count > layout.stripPlaces;
	final perPage = paged ? layout.stripPlaces - 2 : layout.stripPlaces;
	final selected = chosen < 0 || chosen >= count ? 0 : chosen;
	final first = paged ? selected - selected % perPage : 0;
	final shown = atMost(perPage, count - first);
	final slots:Array<HudRectangle> = [];
	for (index in 0...shown)
		slots.push(area(left + (index + (paged ? 1 : 0)) * step, top, slot, slot));
	return {
		label: textBox(row.x + 10, row.y, left - row.x - 18, row.height, layout.textSize, layout.textSize + 2, true),
		slots: slots,
		first: first,
		previous: paged ? area(left, top, slot, slot) : null,
		next: paged ? area(left + (layout.stripPlaces - 1) * step, top, slot, slot) : null
	};
}

/**
 * Return the room for the word on a button.
 *
 * With a picture, the picture takes the left side; a high button has a larger one.
 */
function editorButtonText(button:HudRectangle, size:Int, withPicture:Bool):HudTextBox {
	final picture = !withPicture ? 0 : button.height >= 50 ? 36 : 24;
	final left = button.x + (withPicture ? picture + 16 : 8);
	return textBox(left, button.y + Std.int((button.height - size) / 2) - 1, right(button) - 8 - left, size, size, size, false);
}

/** Place the question about unsaved work and its answers. */
function editorLeaveLayout(width:Int, height:Int, answers:Int, millimetre:Float = 0.0):EditorLeaveLayout {
	final compact = width < 1180 || height < 640;
	final button = atLeast(compact ? 50 : 60, pixels(millimetre, EDITOR_FINGER_MILLIMETRES));
	final gap = compact ? 12 : 16;
	final head = compact ? 112 : 136;
	final panelWidth = compact ? 596 : 720;
	final panelHeight = head + answers * (button + gap) + gap;
	final panel = area(Std.int((width - panelWidth) / 2), Std.int((height - panelHeight) / 2), panelWidth, panelHeight);
	final left = panel.x + 16;
	final wide = panelWidth - 32;
	final first = panel.y + head;
	final ivvySize = head - 16;
	final textLeft = left + ivvySize + 16;
	final textWide = right(panel) - textLeft - 16;
	return {
		panel: panel,
		ivvy: area(left + 8, panel.y + 10, ivvySize, ivvySize),
		title: textBox(textLeft, panel.y + (compact ? 14 : 20), textWide, compact ? 28 : 34, compact ? 22 : 28, compact ? 28 : 34, false),
		explanation: textBox(textLeft, panel.y + (compact ? 50 : 62), textWide, compact ? 42 : 52, compact ? 16 : 20, compact ? 21 : 26, false),
		keep: area(left, first, wide, button),
		saveAndLeave: area(left, first + button + gap, wide, button),
		leave: area(left, first + (answers - 1) * (button + gap), wide, button)
	};
}

/** Outer edge of the More panel. */
function editorMorePanel(width:Int, height:Int, millimetre:Float = 0.0):HudRectangle {
	final compact = width < 1180 || height < 640;
	final row = moreRow(compact, millimetre);
	final panelWidth = atMost(compact ? 780 : 1036, width - 20);
	final panelHeight = Std.int((MORE_CONTROLS + moreColumns(millimetre) - 1) / moreColumns(millimetre)) * (row + 6) + moreHead(compact, millimetre) + 12;
	return area(Std.int((width - panelWidth) / 2), Std.int((height - panelHeight) / 2), panelWidth, panelHeight);
}

/** Controls in the rows of the More panel. Close has its place beside the title. */
private final MORE_CONTROLS:Int = 12;

/** Controls in one row of the More panel. High touch controls need fewer rows. */
private function moreColumns(millimetre:Float):Int
	return millimetre > 0.0 ? 3 : 2;

/** Height of one row in the More panel. */
private function moreRow(compact:Bool, millimetre:Float):Int
	return atLeast(compact ? 52 : 68, pixels(millimetre, EDITOR_FINGER_MILLIMETRES));

/** Height of the title line of the More panel. */
private function moreHead(compact:Bool, millimetre:Float):Int
	return atLeast(compact ? 44 : 60, pixels(millimetre, EDITOR_FINGER_MILLIMETRES) + 6);

/** Return the place of a control that is always on the screen, or `null` for a control of a panel. */
function editorMainArea(layout:EditorLayout, target:EditorFocusTarget):Null<HudRectangle>
	return switch target {
		case Back: layout.back;
		case Save: layout.save;
		case WorldName: layout.name;
		case Play: layout.play;
		case Undo: layout.undo;
		case Redo: layout.redo;
		case SelectTool: layout.hand;
		case GroundTool: layout.blocks;
		case EraseTool: layout.dig;
		case CatalogObjectTool: layout.things;
		case More: layout.more;
		case BlockStrip: layout.strip;
		case _: null;
	};

/** Return the place of a control in the More panel, or `null` for another control. */
function editorMoreArea(target:EditorFocusTarget, width:Int, height:Int, millimetre:Float = 0.0):Null<HudRectangle> {
	final index = moreFocusOrder().indexOf(target);
	if (index < 0)
		return null;
	final compact = width < 1180 || height < 640;
	final panel = editorMorePanel(width, height, millimetre);
	final head = moreHead(compact, millimetre);
	if (target == CloseMore)
		return area(right(panel) - (compact ? 142 : 172), panel.y + 6, compact ? 130 : 160, head - 6);
	final row = moreRow(compact, millimetre);
	final columns = moreColumns(millimetre);
	final cell = Std.int((panel.width - 12 * (columns + 1)) / columns);
	return area(panel.x + 12 + (index % columns) * (cell + 12), panel.y + head + 6 + Std.int(index / columns) * (row + 6), cell, row);
}

/**
 * Return the panel that is in front.
 *
 * The question about unsaved work always wins. A child must see it before a key can
 * answer it, also when the window was closed while another panel was open.
 */
function editorOpenPanel(facts:EditorPanelFacts):EditorOpenPanel
	return if (facts.question) LeaveQuestion else if (facts.text) TextPanel else if (facts.assets) AssetPanel else if (facts.environment) EnvironmentPanel else
		if (facts.flowCards) FlowCardPanel else if (facts.flowDocuments) FlowDocumentPanel else if (facts.flowDefinitions) FlowDefinitionPanel else
			if (facts.more) MorePanel else NoPanel;

/**
 * Say if other controls can lie under the pointer now than in the frame before.
 *
 * The list of raygui works at the press, but its buttons work at the release,
 * wherever the press began. So one click on a name could choose a thing and then
 * delete it, because the buttons of that thing push the list away. A double click
 * can hit a moved button in the same way. The pointer rests after each such change.
 *
 * The number of cards notices every reason for a change: an edit, Undo, or a removed
 * card. The place where the drawn rows end would not do. It stays the same when
 * another card moves up from below the end of the plate. It also differs for one
 * frame after each edit, because the drawing stops there. A thing that only moves,
 * or a rule with another priority, changes nothing here, so quick clicks on their
 * buttons still count.
 */
function editorPictureChanged(before:EditorPicture, now:EditorPicture):Bool
	return before.panel != now.panel
		|| before.detailsShown != now.detailsShown
		|| (now.detailsShown && (before.chosen != now.chosen || before.placeChosen != now.placeChosen || before.cards != now.cards));

/** Place the rows of the details, so that all of them fit in the smallest window. */
function editorDetailsRows(layout:EditorLayout, turns:Bool, resizes:Bool):EditorDetailsRows {
	final small = layout.compact;
	final name = small ? 36 : 42;
	final place = name + (small ? 34 : 38);
	final move = place + (small ? 24 : 32);
	final step = small ? 30 : 34;
	final afterMove = move + step;
	final afterTurn = afterMove + (turns ? step : 0);
	final actions = afterTurn + (resizes ? step : 0);
	return {
		name: name,
		place: place,
		move: move,
		turn: turns ? afterMove : -1,
		resize: resizes ? afterTurn : -1,
		actions: actions,
		after: actions + (small ? 34 : 38)
	};
}

/**
 * Return the room of the details in this frame.
 *
 * The rule cards need every free row. So the details stop above the row of blocks
 * only while that row, or the plate with the keys of the Hand, is really there.
 */
function editorDetailsArea(layout:EditorLayout, stripShown:Bool):HudRectangle
	return stripShown ? layout.details : layout.tallDetails;

/** Height of the row with the exact size of a thing, which More Details adds. */
final DETAILS_SIZE_ROW:Int = 28;

/** Height of the button that connects a zone with another thing. */
final DETAILS_CONNECT_ROW:Int = 38;

/** Height of the name of one rule. */
final DETAILS_RULE_NAME_ROW:Int = 20;

/** Height of the row that says how often and how early a rule runs. */
final DETAILS_RULE_POLICY_ROW:Int = 28;

/** Height of one WHEN, IF, or DO card with its buttons. */
final DETAILS_RULE_CARD_ROW:Int = 34;

/** Return the end of the button that connects a zone, counted from the top of the plate. */
function editorConnectEnd(rows:EditorDetailsRows):Int
	return rows.after + DETAILS_SIZE_ROW + DETAILS_CONNECT_ROW;

/** Return the end of the first rule of a zone in More Details, counted from the top of the plate. */
function editorFirstRuleEnd(rows:EditorDetailsRows, cards:Int):Int
	return editorConnectEnd(rows) + DETAILS_RULE_NAME_ROW + DETAILS_RULE_POLICY_ROW + DETAILS_RULE_CARD_ROW * cards;

/**
 * Say if a press at one point belongs to the world and not to a control.
 *
 * An open panel covers the whole world. The row of blocks, the details, and Ivvy's
 * bubble cover their own places, and only while they are shown.
 */
function worldOwnsPoint(layout:EditorLayout, x:Int, y:Int, cover:EditorWorldCover):Bool {
	final bubble = cover.bubble;
	if (cover.panel != NoPanel
		|| !contains(layout.world, x, y)
		|| contains(layout.ivvy, x, y)
		|| (bubble != null && contains(bubble, x, y))
		|| (cover.detailsShown && contains(editorDetailsArea(layout, cover.stripShown), x, y)))
		return false;
	for (target in mainFocusOrder()) {
		final place = editorMainArea(layout, target);
		if (place != null && contains(place, x, y) && (target != BlockStrip || cover.stripShown))
			return false;
	}
	return true;
}

/**
 * Change a length on a touch screen into pixels, rounded up.
 *
 * Remove this when `Math.ceil` lowers to C; `haxe_c-dr1.5` owns that.
 */
private function pixels(millimetre:Float, length:Float):Int {
	final exact = millimetre * length;
	final whole = Std.int(exact);
	return whole < exact ? whole + 1 : whole;
}

/** Construct one rectangle. */
private inline function area(x:Int, y:Int, width:Int, height:Int):HudRectangle
	return {
		x: x,
		y: y,
		width: width,
		height: height
	};

/** Return the first pixel column to the right of a rectangle. */
private inline function right(value:HudRectangle):Int
	return value.x + value.width;

private inline function atLeast(value:Int, minimum:Int):Int
	return value < minimum ? minimum : value;

private inline function atMost(value:Int, maximum:Int):Int
	return value > maximum ? maximum : value;
