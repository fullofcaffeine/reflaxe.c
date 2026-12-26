package caxecraft.input;

/**
 * Owns what a held key means, apart from the library that reads the keyboard.
 *
 * The Raylib adapter only reports which keys are down. Tests can therefore check the
 * meaning of a key without a window or a real keyboard.
 */
/** What the player asks for while Shift is held. */
typedef ShiftWish = {
	/** Swim down. Only water answers this. */
	final descend:Bool;

	/** Run. Only dry ground answers this, and only while the game owns the pointer. */
	final run:Bool;
}

/**
 * Give both Shift keys the same meaning.
 *
 * One key can ask for two things, because no place answers both: dry ground runs and
 * water dives.
 */
function shiftWish(captured:Bool, leftHeld:Bool, rightHeld:Bool):ShiftWish
	return {
		descend: leftHeld || rightHeld,
		run: captured && (leftHeld || rightHeld)
	};
