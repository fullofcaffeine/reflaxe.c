package caxecraft.app;

import caxecraft.app.HudLayout.HudRectangle;

/**
 * Turns mouse input into one small value that a finger can fill later.
 *
 * Why: the editor used to ask the mouse directly in many places, and some work
 * needed a second mouse button or a captured mouse. Now one value for each frame
 * says where the pointer is and what it did. A touch screen can supply the same
 * value without a change of the editor's rules.
 *
 * How: the native edge reads the device once for each frame and calls
 * `nextEditorPointer`. A press only starts something. The work happens at the
 * release, and only when the pointer did not slide away. A slide is a look
 * around, so a child can always change its mind.
 *
 * A drag never changes the world. So one block is one tap and one Undo step. The
 * older rule "one drag is one Undo step" belonged to painting by dragging, which
 * this screen does not have.
 */
/** The kind of device behind the pointer. Only the mouse exists today. */
enum abstract EditorPointerKind(Int) {
	var MousePointer = 0;
	var FingerPointer = 1;
	var PenPointer = 2;
}

/** What the pointer finished in this frame. */
enum abstract EditorGesture(Int) {
	/** Nothing finished; the pointer moves, rests, or slides. */
	var NoGesture = 0;

	/** Pressed and released at one place. */
	var Tap = 1;

	/** The same with the second mouse button; always only a shortcut. */
	var SecondTap = 2;

	/** Held at one place for a while. The later release does nothing more. */
	var LongPress = 3;
}

/** Device facts of one frame, before any editor rule. */
typedef EditorPointerSample = {
	final kind:EditorPointerKind;
	final x:Int;
	final y:Int;

	/** The main button or the first finger is down. */
	final down:Bool;

	/** The second mouse button is down. */
	final secondDown:Bool;

	/** A second finger is on the screen. It cancels the work of the first one. */
	final otherFinger:Bool;

	/**
	 * True when a long press has its own meaning at the place of this press.
	 *
	 * Without one, a slow press stays an ordinary tap at its release. Many children
	 * press slowly, and a button must not ignore them.
	 */
	final longPressWorks:Bool;

	/** Length of this frame, for the long press and for the rest after a panel. */
	final seconds:Float;
}

/** The pointer in one frame, with the history that the rules need. */
typedef EditorPointer = {
	final kind:EditorPointerKind;
	final x:Int;
	final y:Int;

	/** Movement since the frame before. */
	final moveX:Int;

	final moveY:Int;

	/** True while either button or a finger is down. */
	final held:Bool;

	/** True when the second mouse button started the present press. */
	final second:Bool;

	/** Place where the present or the last press began. */
	final pressX:Int;

	final pressY:Int;

	/** True only in the first frame of a press. */
	final pressed:Bool;

	/** True when the pointer left the place of its press, or a second finger came. */
	final slid:Bool;

	/** True after the long press was reported once. */
	final spent:Bool;

	/** Duration of the present press. */
	final heldSeconds:Float;

	/** True only in the frame in which the last button or finger went up. */
	final released:Bool;

	/** Seconds in which a new press still does nothing, because a panel just changed. */
	final rest:Float;

	/** A strip of controls that stayed visible and in place while the picture changed. */
	final steady:Null<HudRectangle>;

	/** True for a press that began during the rest, until and in its release. */
	final ignored:Bool;

	final gesture:EditorGesture;
}

/** Time after which a press at one place counts as a long press. */
final EDITOR_LONG_PRESS_SECONDS:Float = 0.55;

/**
 * Time after a panel opened or closed in which new presses do nothing.
 *
 * Children often click twice. The first click opens or closes a panel, and the
 * second one would then press whatever lies at that place in the new picture.
 */
final EDITOR_PANEL_REST_SECONDS:Float = 0.3;

/** Largest part of the rest that one frame uses, so one slow frame cannot end it. */
private final REST_FRAME_SECONDS:Float = 0.1;

/** Start with a mouse that has never been pressed. */
function initialEditorPointer():EditorPointer
	return {
		kind: MousePointer,
		x: -1,
		y: -1,
		moveX: 0,
		moveY: 0,
		held: false,
		second: false,
		pressX: -1,
		pressY: -1,
		pressed: false,
		slid: false,
		spent: true,
		heldSeconds: 0.0,
		released: false,
		rest: 0.0,
		steady: null,
		ignored: false,
		gesture: NoGesture
	};

/**
 * Add the device facts of one frame to the pointer.
 *
 * `slack` is the distance in pixels that still counts as the same place. A hand
 * is never quite still, so a very small value would lose ordinary clicks.
 */
function nextEditorPointer(before:EditorPointer, sample:EditorPointerSample, slack:Int):EditorPointer {
	final held = sample.down || sample.secondDown;
	final rest = before.rest - (sample.seconds > REST_FRAME_SECONDS ? REST_FRAME_SECONDS : sample.seconds);
	final began = held && !before.held;
	final steady = before.steady;
	final blocked = rest > 0.0 && (steady == null || !contains(steady, sample.x, sample.y));
	final ignored = began ? blocked : before.ignored && (held || before.held);
	final pressed = began && !ignored;
	final pressX = pressed ? sample.x : ignored ? -1 : before.pressX;
	final pressY = pressed ? sample.y : ignored ? -1 : before.pressY;
	final second = began ? !sample.down : before.second;
	final far = distance(sample.x, pressX) > slack || distance(sample.y, pressY) > slack;
	final slid = ignored || (pressed ? sample.otherFinger : before.slid || ((held || before.held) && (far || sample.otherFinger)));
	final heldSeconds = began ? 0.0 : held ? before.heldSeconds + sample.seconds : before.heldSeconds;
	final alreadySpent = ignored || (!pressed && before.spent);
	final long = sample.longPressWorks
		&& held
		&& !pressed
		&& !second
		&& !slid
		&& !alreadySpent
		&& heldSeconds >= EDITOR_LONG_PRESS_SECONDS;
	final released = before.held && !held && !slid && !alreadySpent;
	return {
		kind: sample.kind,
		x: sample.x,
		y: sample.y,
		moveX: before.x < 0 ? 0 : sample.x - before.x,
		moveY: before.x < 0 ? 0 : sample.y - before.y,
		held: held,
		second: second,
		pressX: pressX,
		pressY: pressY,
		pressed: pressed,
		slid: slid,
		spent: alreadySpent || long || (before.held && !held),
		heldSeconds: heldSeconds,
		released: before.held && !held,
		rest: rest > 0.0 ? rest : 0.0,
		steady: rest > 0.0 ? steady : null,
		ignored: ignored,
		gesture: long ? LongPress : !released ? NoGesture : second ? SecondTap : Tap
	};
}

/** Forget the present press, for example when another panel opens under the pointer. */
function cancelEditorPointer(pointer:EditorPointer):EditorPointer
	return {
		kind: pointer.kind,
		x: pointer.x,
		y: pointer.y,
		moveX: 0,
		moveY: 0,
		held: pointer.held,
		second: pointer.second,
		pressX: -1,
		pressY: -1,
		pressed: false,
		slid: true,
		spent: true,
		heldSeconds: pointer.heldSeconds,
		released: pointer.released,
		rest: pointer.rest,
		steady: pointer.steady,
		ignored: pointer.ignored,
		gesture: NoGesture
	};

/**
 * Forget the present press and protect controls that just moved under the pointer.
 *
 * Only a fresh press inside the steady strip can start early. A change to a side
 * card must also respect any remaining pause from a panel that covered the screen.
 */
function restEditorPointer(pointer:EditorPointer, ?steady:HudRectangle):EditorPointer
	return {
		kind: pointer.kind,
		x: pointer.x,
		y: pointer.y,
		moveX: 0,
		moveY: 0,
		held: pointer.held,
		second: pointer.second,
		pressX: -1,
		pressY: -1,
		pressed: false,
		slid: true,
		spent: true,
		heldSeconds: pointer.heldSeconds,
		released: pointer.released,
		rest: EDITOR_PANEL_REST_SECONDS,
		steady: pointer.rest > 0.0 && pointer.steady == null ? null : steady,
		ignored: pointer.held,
		gesture: NoGesture
	};

/**
 * Say if the ready-made buttons of raygui inside `area` may use the mouse now.
 *
 * raygui reads the mouse itself and works at a release, wherever the press began.
 * So it must sleep while a press belongs to something else: a look around that
 * ends above a button, or a press that began during the rest. The rest itself does
 * not lock anything, because a locked text field would also lose letters. The first
 * frame of a press is free, because a click outside a text field ends its typing. A
 * press that began inside `area` may slide there, because a list has a scroll bar.
 */
function nativeWidgetsMayPress(pointer:EditorPointer, area:HudRectangle):Bool {
	if (pointer.ignored)
		return false;
	final afterFirstFrame = pointer.released || (pointer.held && pointer.heldSeconds > 0.0);
	return !afterFirstFrame || contains(area, pointer.pressX, pointer.pressY);
}

/** True when a finished tap began and ended inside one rectangle. */
function tappedIn(pointer:EditorPointer, area:HudRectangle):Bool
	return pointer.gesture == Tap && contains(area, pointer.x, pointer.y) && contains(area, pointer.pressX, pointer.pressY);

/** True while the pointer rests on one rectangle or presses it. */
function pointsAt(pointer:EditorPointer, area:HudRectangle):Bool
	return contains(area, pointer.x, pointer.y);

/** True when one point lies inside a rectangle. The right and lower edges are outside. */
function contains(area:HudRectangle, x:Int, y:Int):Bool
	return x >= area.x && y >= area.y && x < area.x + area.width && y < area.y + area.height;

/** Return the positive difference of two places on one axis. */
private function distance(first:Int, second:Int):Int
	return first > second ? first - second : second - first;
