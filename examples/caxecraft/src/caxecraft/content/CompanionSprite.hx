package caxecraft.content;

/**
	Names the pictures that every companion definition in a content pack supplies.

	The pack selects one atlas cell for each pose. The engine selects only the pose,
	so another pack can replace the companion without a Haxe change. The list is a
	closed enum and not a set of free names: a missing pose is then an invalid pack
	when it loads, and not an empty picture during play.
**/
enum CompanionPose {
	/** Sit and look at the player. */
	SittingPose;

	/** Walk toward the camera. */
	WalkingTowardPose;

	/** Walk away from the camera. */
	WalkingAwayPose;

	/** Walk to the right on the screen. The renderer mirrors it for the left. */
	WalkingRightPose;

	/** Jump, shown at the start of a catch-up. */
	HoppingPose;

	/** Enjoy the company of a calm player. */
	PurringPose;
}

/** One validated picture with the facts that put its feet on the ground. */
typedef CompanionSprite = {
	/** Atlas identity. */
	final asset:String;

	/** Cell in that atlas. */
	final cellIndex:Int;

	/** Width and height of the drawn cell in blocks. */
	final size:Float;

	/** Empty part below the feet, as a share of the cell height. */
	final emptyBelow:Float;
}
