package caxecraft.app;

import caxecraft.app.HudLayout.HudTextBox;
import caxecraft.app.HudLayout.textBox;
import caxecraft.input.NavigationInput.NavigationCommand;

/**
 * Decides what one frame of the My Worlds list means.
 *
 * What: rows, selection, and hit areas for the list of player-made worlds.
 *
 * Why: mouse, keyboard, controller, and scripted play must agree, and the list
 * must fit the smallest window. Keeping this apart from drawing lets a quick
 * test check both facts without a window.
 *
 * How: row zero is always New World, then each saved world, and last a copy of
 * the shipped level. The caller owns the names and the files. Rows are plain
 * integers here, because the list has no identity between frames.
 */
/** The one thing under the pointer. */
enum MyWorldsHit {
	NothingHit;
	RowHit(row:Int);
	BackHit;
}

/** Everything that can influence the list during one frame. */
typedef MyWorldsFrameInput = {
	final selectedRow:Int;
	final worldCount:Int;
	final command:NavigationCommand;
	final pointerHit:MyWorldsHit;
	final pointerMoved:Bool;
	final pointerPressed:Bool;
}

/** Selection and requested action after one frame. */
typedef MyWorldsFrameOutcome = {
	final selectedRow:Int;

	/** True when the selected row must now open. */
	final openRequested:Bool;

	final backRequested:Bool;
}

/** Pixel plan shared by drawing and pointer hits. */
typedef MyWorldsLayout = {
	final left:Int;
	final top:Int;
	final width:Int;
	final height:Int;
	final newWorldTop:Int;
	final rowsTop:Int;
	final firstVisibleRow:Int;
	final visibleRows:Int;
	final noticeTop:Int;
	final backTop:Int;
}

/** Height of the large New World card. */
inline final NEW_WORLD_HEIGHT:Int = 60;

/** Distance between two list rows. */
inline final ROW_HEIGHT:Int = 42;

/** Height and width of the Back button. */
inline final BACK_HEIGHT:Int = 40;

inline final BACK_WIDTH:Int = 180;

/** Space between the panel edge and its rows. */
inline final PANEL_INSET:Int = 24;

/** Number of rows: New World, each saved world, and the copy of a level. */
function myWorldsRowCount(worldCount:Int):Int
	return worldCount + 2;

/** True for the last row, which copies the shipped level. */
function isCopyRow(row:Int, worldCount:Int):Bool
	return row == worldCount + 1;

/** Apply one complete input sample. Back wins over opening a row. */
function advanceMyWorldsFrame(input:MyWorldsFrameInput):MyWorldsFrameOutcome {
	final rows = myWorldsRowCount(input.worldCount);
	var selected = input.selectedRow < 0 || input.selectedRow >= rows ? 0 : input.selectedRow;
	var open = false;
	var back = false;
	switch input.command {
		case Up | Left:
			selected = (selected + rows - 1) % rows;
		case Down | Right:
			selected = (selected + 1) % rows;
		case Confirm:
			open = true;
		case Cancel:
			back = true;
		case None:
	}
	switch input.pointerHit {
		case NothingHit:
		case BackHit:
			if (input.pointerPressed)
				back = true;
		case RowHit(row):
			// A resting pointer must not fight the arrow keys for the selection.
			if (row >= 0 && row < rows && (input.pointerMoved || input.pointerPressed)) {
				selected = row;
				if (input.pointerPressed)
					open = true;
			}
	}
	return {selectedRow: selected, openRequested: open && !back, backRequested: back};
}

/** Fit the list into the window and keep the selected row visible. */
function myWorldsLayout(width:Int, height:Int, worldCount:Int, selectedRow:Int):MyWorldsLayout {
	final panelWidth = width < 760 ? width - 40 : 720;
	final panelHeight = height < 640 ? height - 40 : 600;
	final top = Std.int((height - panelHeight) / 2);
	final newWorldTop = top + 62;
	final rowsTop = newWorldTop + NEW_WORLD_HEIGHT + 14;
	final backTop = top + panelHeight - BACK_HEIGHT - 16;
	final noticeTop = backTop - 30;
	// Row zero has its own card, so the scrolling part starts at row one.
	final listRows = worldCount + 1;
	var visible = Std.int((noticeTop - rowsTop - 4) / ROW_HEIGHT);
	if (visible < 1)
		visible = 1;
	if (visible > listRows)
		visible = listRows;
	var first = selectedRow <= visible ? 1 : selectedRow - visible + 1;
	if (first + visible > listRows + 1)
		first = listRows + 1 - visible;
	return {
		left: Std.int((width - panelWidth) / 2),
		top: top,
		width: panelWidth,
		height: panelHeight,
		newWorldTop: newWorldTop,
		rowsTop: rowsTop,
		firstVisibleRow: first,
		visibleRows: visible,
		noticeTop: noticeTop,
		backTop: backTop
	};
}

/** Find the control under the pointer from the same plan that is drawn. */
function myWorldsHitAt(layout:MyWorldsLayout, x:Float, y:Float):MyWorldsHit {
	final left = layout.left + PANEL_INSET;
	if (x < left || x >= layout.left + layout.width - PANEL_INSET)
		return NothingHit;
	if (y >= layout.newWorldTop && y < layout.newWorldTop + NEW_WORLD_HEIGHT)
		return RowHit(0);
	if (y >= layout.rowsTop && y < layout.rowsTop + layout.visibleRows * ROW_HEIGHT)
		return RowHit(layout.firstVisibleRow + Std.int((y - layout.rowsTop) / ROW_HEIGHT));
	if (y >= layout.backTop && y < layout.backTop + BACK_HEIGHT && x < left + BACK_WIDTH)
		return BackHit;
	return NothingHit;
}

/** Place the words on the New World card. */
function myWorldsNewWorldText(layout:MyWorldsLayout):HudTextBox
	return line(layout.left + PANEL_INSET + 20, layout.newWorldTop + 17, layout.width - PANEL_INSET * 2 - 40, 26);

/** Place the name of the world in the row that starts at `rowTop`. */
function myWorldsNameText(layout:MyWorldsLayout, rowTop:Int):HudTextBox
	return line(layout.left + PANEL_INSET + 64, rowTop + 8, layout.width - PANEL_INSET * 2 - 80, 20);

/** Place the message about a problem or a new number. */
function myWorldsNoticeText(layout:MyWorldsLayout):HudTextBox
	return line(layout.left + PANEL_INSET, layout.noticeTop + 4, layout.width - PANEL_INSET * 2, 18);

/** Place the word on the Back button. */
function myWorldsBackText(layout:MyWorldsLayout):HudTextBox
	return line(layout.left + PANEL_INSET + 20, layout.backTop + 10, BACK_WIDTH - 40, 20);

/** Place the help line beside the Back button. */
function myWorldsHelpText(layout:MyWorldsLayout):HudTextBox
	return line(layout.left + PANEL_INSET + BACK_WIDTH + 16, layout.backTop + 13, layout.width - PANEL_INSET * 2 - BACK_WIDTH - 16, 14);

/** Make room for one line of text. */
private function line(x:Int, y:Int, width:Int, size:Int):HudTextBox
	return textBox(x, y, width, size + 2, size, size + 2, false);
