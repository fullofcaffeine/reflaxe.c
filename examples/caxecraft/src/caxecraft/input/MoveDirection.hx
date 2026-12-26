package caxecraft.input;

/**
 * Turns "forward" and "right" into one direction in the world.
 *
 * A keyboard, a stick, and a pilot all give two numbers. Read together, they are one
 * arrow, and the length of that arrow is the part of the full speed that the player
 * asks for. This module owns the rule for that length, so no device and no frame of
 * the application can have a different one.
 */
/** One level direction in the world; its length is never greater than one. */
typedef WorldDirection = {
	final x:Float;
	final z:Float;
}

/**
 * Turn a movement wish into the world and cut its length to one.
 *
 * `lookX` and `lookZ` are the level look direction with the length one. An arrow up to
 * the length one stays as it is, so a half push walks slowly. Only a longer arrow is
 * cut: two keys together have the length 1.41, and without the cut a player would be
 * faster on a diagonal. A stick at its rim already has the length one in every
 * direction and must not be cut a second time.
 */
function worldDirection(forward:Float, right:Float, lookX:Float, lookZ:Float):WorldDirection {
	final lengthSquared = forward * forward + right * right;
	// The root of the inverse gives a keyboard diagonal the exact number that older
	// recordings and pilots used; the inverse of the root differs in the last digit.
	final scale = lengthSquared > 1.0 ? Math.sqrt(1.0 / lengthSquared) : 1.0;
	return {x: (forward * lookX - right * lookZ) * scale, z: (forward * lookZ + right * lookX) * scale};
}
