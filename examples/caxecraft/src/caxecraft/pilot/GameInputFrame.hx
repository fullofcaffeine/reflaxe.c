package caxecraft.pilot;

/**
 * Device-independent player intent sampled once for one rendered frame.
 *
 * This is an immutable value record rather than an allocated input object.
 * Real devices and deterministic pilots can therefore feed the same game path
 * without per-frame allocation or virtual dispatch in generated C.
 *
 * Movement uses camera-relative axes in the inclusive range -1...1. Look
 * values are already-bounded changes for this frame, not raw mouse pixels.
 * Most Boolean actions, including the target-neutral `interactPressed` and
 * `travelPressed` intents, are one-frame presses. Three intents are held
 * instead. `riseHeld` and `descendHeld` stay true because water movement applies
 * acceleration over several simulation ticks. `runHeld` stays true because every
 * tick on dry ground asks for the speed again, so letting go always ends a run.
 * A hotbar selection of `-1` means “keep the current slot”; the cycle value is
 * a signed number of slots, normally -1, 0, or 1.
 */
typedef GameInputFrame = {
	final moveForward:Float;
	final moveRight:Float;
	final lookYaw:Float;
	final lookPitch:Float;
	final jumpPressed:Bool;

	/** Held upward-swim intent; dry movement still uses `jumpPressed`. */
	final riseHeld:Bool;

	/** Held downward-swim intent; ignored by ordinary land movement. */
	final descendHeld:Bool;

	/** Held run intent; only dry ground answers it. */
	final runHeld:Bool;

	/** Press of the button that starts or ends a flight; only Creative answers it. */
	final flyPressed:Bool;

	/** Primary world action: mine with a block selected, strike with a sword. */
	final primaryPressed:Bool;

	/** Secondary item action: place a block or use a selected consumable. */
	final secondaryPressed:Bool;

	final interactPressed:Bool;

	/** Continue through the sole unambiguous campaign exit, when one exists. */
	final travelPressed:Bool;

	/** Move between the title screen's Creative and Adventure choices. */
	final menuNextPressed:Bool;

	/** Launch the title screen's currently selected game mode. */
	final menuConfirmPressed:Bool;

	final pausePressed:Bool;

	/** A recorded journey asks a paused game to go on. Players choose a button instead. */
	final capturePressed:Bool;

	final quitPressed:Bool;
	final hotbarSelection:Int;
	final hotbarCycle:Int;
}

/** Allocation-free constructors and comparisons for `GameInputFrame`. */
final class GameInputFrames {
	public static inline function make(moveForward:Float, moveRight:Float, lookYaw:Float, lookPitch:Float, jumpPressed:Bool, primaryPressed:Bool,
			secondaryPressed:Bool, interactPressed:Bool, travelPressed:Bool, pausePressed:Bool, capturePressed:Bool, quitPressed:Bool,
			hotbarSelection:Int = -1, hotbarCycle:Int = 0, descendHeld:Bool = false, menuNextPressed:Bool = false, menuConfirmPressed:Bool = false,
			riseHeld:Bool = false, runHeld:Bool = false, flyPressed:Bool = false):GameInputFrame
		return {
			moveForward: moveForward,
			moveRight: moveRight,
			lookYaw: lookYaw,
			lookPitch: lookPitch,
			jumpPressed: jumpPressed,
			riseHeld: riseHeld,
			descendHeld: descendHeld,
			runHeld: runHeld,
			flyPressed: flyPressed,
			primaryPressed: primaryPressed,
			secondaryPressed: secondaryPressed,
			interactPressed: interactPressed,
			travelPressed: travelPressed,
			menuNextPressed: menuNextPressed,
			menuConfirmPressed: menuConfirmPressed,
			pausePressed: pausePressed,
			capturePressed: capturePressed,
			quitPressed: quitPressed,
			hotbarSelection: hotbarSelection,
			hotbarCycle: hotbarCycle
		};

	public static inline function idle():GameInputFrame
		return make(0.0, 0.0, 0.0, 0.0, false, false, false, false, false, false, false, false);

	public static inline function quit():GameInputFrame
		return make(0.0, 0.0, 0.0, 0.0, false, false, false, false, false, false, false, true);

	public static inline function move(moveForward:Float, moveRight:Float, lookYaw:Float, lookPitch:Float, jumpPressed:Bool):GameInputFrame
		return make(moveForward, moveRight, lookYaw, lookPitch, jumpPressed, false, false, false, false, false, false, false);

	public static inline function mine():GameInputFrame
		return make(0.0, 0.0, 0.0, 0.0, false, true, false, false, false, false, false, false);

	public static inline function secondary():GameInputFrame
		return make(0.0, 0.0, 0.0, 0.0, false, false, true, false, false, false, false, false);

	public static inline function interact():GameInputFrame
		return make(0.0, 0.0, 0.0, 0.0, false, false, false, true, false, false, false, false);

	public static inline function pause():GameInputFrame
		return make(0.0, 0.0, 0.0, 0.0, false, false, false, false, false, true, false, false);

	public static inline function capture():GameInputFrame
		return make(0.0, 0.0, 0.0, 0.0, false, false, false, false, false, false, true, false);

	/** Exact equality is intentional: pilot scripts contain fixed literal input. */
	public static function same(left:GameInputFrame, right:GameInputFrame):Bool {
		return left.moveForward == right.moveForward
			&& left.moveRight == right.moveRight
			&& left.lookYaw == right.lookYaw
			&& left.lookPitch == right.lookPitch
			&& left.jumpPressed == right.jumpPressed
			&& left.riseHeld == right.riseHeld
			&& left.descendHeld == right.descendHeld
			&& left.runHeld == right.runHeld
			&& left.flyPressed == right.flyPressed
			&& left.primaryPressed == right.primaryPressed
			&& left.secondaryPressed == right.secondaryPressed
			&& left.interactPressed == right.interactPressed
			&& left.travelPressed == right.travelPressed
			&& left.menuNextPressed == right.menuNextPressed
			&& left.menuConfirmPressed == right.menuConfirmPressed
			&& left.pausePressed == right.pausePressed
			&& left.capturePressed == right.capturePressed
			&& left.quitPressed == right.quitPressed
			&& left.hotbarSelection == right.hotbarSelection
			&& left.hotbarCycle == right.hotbarCycle;
	}
}
