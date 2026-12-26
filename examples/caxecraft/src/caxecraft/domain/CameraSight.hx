package caxecraft.domain;

import caxecraft.domain.PlayerCamera.PlayerCameraView;

/**
 * Decides which objects of a level can be in the picture of one camera.
 *
 * A level can hold many large voxel objects. Each one costs the same time to
 * draw, also behind the player. This module owns only the geometry of the
 * picture. It knows no Raylib type and no object kind, so a fast test runs the
 * same rule as the game.
 *
 * The answer is careful. A sphere around the object stands for it, so the turn
 * of the object does not matter. The answer is "no" only when the whole sphere is
 * outside one side of the picture. A wrong "yes" costs a little time; a wrong
 * "no" would let an object vanish at the edge of the screen. Distance is never a
 * reason: a level has no fog, so an object that appears in sight looks broken.
 */
/** Full vertical angle of the player's view, in degrees, as Raylib uses it. */
inline final PLAYER_VIEW_DEGREES = 70.0;

/**
 * Half of the picture height at a depth of one block: the tangent of half of
 * `PLAYER_VIEW_DEGREES`. It is a number here because haxe.c cannot compile
 * `Math.tan` yet (haxe_c-dr1.5). The camera test compares the two values.
 */
inline final PLAYER_VIEW_SLOPE = 0.7002075382097097;

/** The side slopes of one picture and the directions of its camera. */
typedef CameraSight = {
	final eyeX:Float;
	final eyeY:Float;
	final eyeZ:Float;
	final forwardX:Float;
	final forwardY:Float;
	final forwardZ:Float;
	final rightX:Float;
	final rightZ:Float;
	final upX:Float;
	final upY:Float;
	final upZ:Float;

	/** Half of the picture width at a depth of one block. */
	final halfWidth:Float;

	/** Half of the picture height at a depth of one block. */
	final halfHeight:Float;
}

/**
	Describe one picture before its objects are drawn.

	The width and height give only the shape of the window. The camera never looks
	straight up or down, because the player's look stops before that.
**/
function cameraSight(camera:PlayerCameraView, pictureWidth:Int, pictureHeight:Int):CameraSight {
	final dx = camera.targetX - camera.positionX;
	final dy = camera.targetY - camera.positionY;
	final dz = camera.targetZ - camera.positionZ;
	final length = Math.sqrt(dx * dx + dy * dy + dz * dz);
	final forwardX = dx / length;
	final forwardY = dy / length;
	final forwardZ = dz / length;
	final flat = Math.sqrt(forwardX * forwardX + forwardZ * forwardZ);
	final rightX = -forwardZ / flat;
	final rightZ = forwardX / flat;
	return {
		eyeX: camera.positionX,
		eyeY: camera.positionY,
		eyeZ: camera.positionZ,
		forwardX: forwardX,
		forwardY: forwardY,
		forwardZ: forwardZ,
		rightX: rightX,
		rightZ: rightZ,
		upX: -rightZ * forwardY,
		upY: flat,
		upZ: rightX * forwardY,
		halfWidth: PLAYER_VIEW_SLOPE * pictureWidth / pictureHeight,
		halfHeight: PLAYER_VIEW_SLOPE
	};
}

/**
	Return false only when the whole box is outside the picture, however it is turned.

	The box stands on `groundY`, with its middle at `centerX` and `centerZ`.
**/
function mayBeSeen(sight:CameraSight, centerX:Float, groundY:Float, centerZ:Float, width:Float, height:Float, depth:Float):Bool {
	final radius = Math.sqrt(width * width + height * height + depth * depth) * 0.5;
	final dx = centerX - sight.eyeX;
	final dy = groundY + height * 0.5 - sight.eyeY;
	final dz = centerZ - sight.eyeZ;
	final ahead = dx * sight.forwardX + dy * sight.forwardY + dz * sight.forwardZ;
	if (ahead < -radius)
		return false;
	final sideways = dx * sight.rightX + dz * sight.rightZ;
	final upward = dx * sight.upX + dy * sight.upY + dz * sight.upZ;
	final sideLimit = ahead * sight.halfWidth + radius * Math.sqrt(1.0 + sight.halfWidth * sight.halfWidth);
	final heightLimit = ahead * sight.halfHeight + radius * Math.sqrt(1.0 + sight.halfHeight * sight.halfHeight);
	return sideways <= sideLimit && sideways >= -sideLimit && upward <= heightLimit && upward >= -heightLimit;
}
