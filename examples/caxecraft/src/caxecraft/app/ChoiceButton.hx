package caxecraft.app;

import caxecraft.app.HudLayout.HudRectangle;

/**
	The one size rule for the large menu buttons.

	The title, the pause panel, and every question use the same width, height, and distance,
	so a child meets one kind of button. The height and the distance also leave room for a
	finger, because these buttons will answer touch later. Nothing reads touch input yet.

	The module holds only numbers and rectangles, so tests check them without a window.
**/
/** Width of a large button; the longest answer in both languages fits. */
inline final CHOICE_BUTTON_WIDTH:Int = 360;

/** Height of a large button. */
inline final CHOICE_BUTTON_HEIGHT:Int = 54;

/** Free space between two buttons, so that a finger or a trembling mouse hits only one. */
inline final CHOICE_BUTTON_GAP:Int = 14;

/** Height of two large buttons with the space between them. */
inline final TWO_CHOICE_BUTTONS_HEIGHT:Int = CHOICE_BUTTON_HEIGHT * 2 + CHOICE_BUTTON_GAP;

/** Letters on a large button. */
inline final CHOICE_BUTTON_TEXT_SIZE:Int = 21;

/** Room for the words between the two sides of a button. */
inline final CHOICE_BUTTON_TEXT_WIDTH:Int = CHOICE_BUTTON_WIDTH - 56;

/** Return one button of a column that begins at `top` in the middle of the window. */
function choiceButton(screenWidth:Int, top:Int, index:Int):HudRectangle
	return {
		x: Std.int(screenWidth / 2) - Std.int(CHOICE_BUTTON_WIDTH / 2),
		y: top + index * (CHOICE_BUTTON_HEIGHT + CHOICE_BUTTON_GAP),
		width: CHOICE_BUTTON_WIDTH,
		height: CHOICE_BUTTON_HEIGHT
	};

/** Return the number of the button under the pointer, or minus one. */
function choiceButtonAt(screenWidth:Int, top:Int, count:Int, pointerX:Float, pointerY:Float):Int {
	for (index in 0...count) {
		final button = choiceButton(screenWidth, top, index);
		if (pointerX >= button.x
			&& pointerX < button.x + button.width
			&& pointerY >= button.y
			&& pointerY < button.y + button.height)
			return index;
	}
	return -1;
}
