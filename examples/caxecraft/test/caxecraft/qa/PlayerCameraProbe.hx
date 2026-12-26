package caxecraft.qa;

#if !c
import caxecraft.domain.CameraSight.PLAYER_VIEW_DEGREES;
import caxecraft.domain.CameraSight.PLAYER_VIEW_SLOPE;
#end
import caxecraft.domain.CameraSight.cameraSight;
import caxecraft.domain.CameraSight.mayBeSeen;
import caxecraft.domain.CharacterBody;
import caxecraft.domain.DynamicCollisionBox;
import caxecraft.domain.PlayerCamera.PlayerCameraMode;
import caxecraft.domain.PlayerCamera.PlayerCameraView;
import caxecraft.domain.PlayerCamera.advancePlayerLookFrame;
import caxecraft.domain.PlayerCamera.resolvePlayerCamera;
import caxecraft.domain.PlayerCamera.togglePlayerCamera;
import caxecraft.domain.World;
import caxecraft.domain.WorldCells;
import caxecraft.domain.WorldView;
import caxecraft.domain.WorldVolume;
#if c
import c.CArray;
import c.UInt8;
#end

/**
	Cross-target specification for the player camera and unchanged gameplay aim.

	The probe runs on Eval and native C. It checks the two admitted modes, terrain
	and authored-box obstruction, avatar visibility, the exact interaction ray, and
	which objects the renderer may leave out, without opening Raylib or depending on
	campaign content.
**/
var observed:Int = 0;

function main():Void {
	#if c
	observed = selfCheck();
	#else
	Sys.println(selfCheck());
	#end
}

/** Return zero, or the stable number of the first broken camera rule. */
function selfCheck():Int {
	#if c
	var storage:CArray<UInt8, WorldVolume> = CArray.zero(World.VOLUME);
	var cells:WorldCells = storage.span();
	var view:WorldView = storage.constSpan();
	#else
	var cells:WorldCells = [];
	for (_ in 0...World.VOLUME)
		cells.push(0);
	var view:WorldView = WorldView.borrow(cells);
	#end
	final player = body(10.0, 2.0, 10.0);
	final noCollisions:Array<DynamicCollisionBox> = [];
	final first = resolvePlayerCamera(view, noCollisions, PlayerCameraMode.FirstPerson, player, 0.0, 0.0, -2.0);
	if (!near(first.positionX, 10.0))
		return 1;
	if (!near(first.positionY, 3.62))
		return 2;
	if (!near(first.positionZ, 10.0))
		return 3;
	if (!near(first.interactionDirectionZ, -1.0))
		return 4;
	if (first.avatarVisible)
		return 5;
	if (first.boomDistance != 0.0)
		return 6;
	if (togglePlayerCamera(PlayerCameraMode.FirstPerson) != PlayerCameraMode.BehindPlayer
		|| togglePlayerCamera(PlayerCameraMode.BehindPlayer) != PlayerCameraMode.FirstPerson)
		return 7;
	final lookFrame = advancePlayerLookFrame({
		mode: PlayerCameraMode.FirstPerson,
		lookX: 0.0,
		lookY: 0.0,
		lookZ: -1.0,
		captured: true,
		blockedByConversation: false,
		togglePressed: true,
		yawDelta: 1.0,
		pitchDelta: 2.0,
		jumpPressed: true,
		jumpQueued: false
	});
	if (lookFrame.mode != PlayerCameraMode.BehindPlayer
		|| !near(lookFrame.lookX, -0.2421875)
		|| lookFrame.lookY != 0.90
		|| !lookFrame.jumpQueued)
		return 14;
	final blockedLook = advancePlayerLookFrame({
		mode: PlayerCameraMode.FirstPerson,
		lookX: 0.0,
		lookY: 0.0,
		lookZ: -1.0,
		captured: true,
		blockedByConversation: true,
		togglePressed: true,
		yawDelta: 0.25,
		pitchDelta: 0.25,
		jumpPressed: true,
		jumpQueued: false
	});
	if (blockedLook.mode != PlayerCameraMode.FirstPerson
		|| blockedLook.lookX != 0.0
		|| blockedLook.lookY != 0.0
		|| blockedLook.lookZ != -1.0
		|| blockedLook.jumpQueued)
		return 15;
	final behind = resolvePlayerCamera(view, noCollisions, PlayerCameraMode.BehindPlayer, player, 0.0, 0.0, -2.0);
	if (!near(behind.positionZ, 13.8)
		|| !near(behind.boomDistance, 3.8)
		|| !behind.avatarVisible
		|| !sameInteractionRay(first, behind))
		return 8;
	if (!World.replace(cells, World.coord(10, 3, 12), caxecraft.domain.BlockKind.Stone))
		return 9;
	final terrainBlocked = resolvePlayerCamera(view, noCollisions, PlayerCameraMode.BehindPlayer, player, 0.0, 0.0, -1.0);
	if (terrainBlocked.boomDistance < 1.6 || terrainBlocked.boomDistance > 1.9 || !sameInteractionRay(first, terrainBlocked))
		return 10;
	if (!World.replace(cells, World.coord(10, 3, 12), caxecraft.domain.BlockKind.Air))
		return 11;
	final authoredSolid:Array<DynamicCollisionBox> = [
		{
			minimumX: 9.5,
			maximumX: 10.5,
			minimumY: 3.0,
			maximumY: 4.0,
			minimumZ: 11.8,
			maximumZ: 12.2
		}
	];
	final objectBlocked = resolvePlayerCamera(view, authoredSolid, PlayerCameraMode.BehindPlayer, player, 0.0, 0.0, -1.0);
	if (objectBlocked.boomDistance < 1.5 || objectBlocked.boomDistance > 1.7 || !sameInteractionRay(first, objectBlocked))
		return 12;
	final zeroLook = resolvePlayerCamera(view, noCollisions, PlayerCameraMode.FirstPerson, player, 0.0, 0.0, 0.0);
	if (!near(zeroLook.interactionDirectionX, 0.0)
		|| !near(zeroLook.interactionDirectionY, 0.0)
		|| !near(zeroLook.interactionDirectionZ, -1.0))
		return 13;
	final brokenSight = sightRules(first, zeroLook);
	return brokenSight != 0 ? brokenSight : sweepRule(view, noCollisions);
}

/**
	Check which objects may be left out of the picture.

	The first camera looks north from (10, 3.62, 10). At ten blocks ahead, the
	picture of 1280x720 ends about 12.4 blocks to each side and 7 blocks above and
	below the middle.
**/
function sightRules(first:PlayerCameraView, zeroLook:PlayerCameraView):Int {
	#if !c
	if (!near(PLAYER_VIEW_SLOPE, Math.tan(PLAYER_VIEW_DEGREES * Math.PI / 360.0)))
		return 27;
	#end
	final sight = cameraSight(first, 1280, 720);
	if (!mayBeSeen(sight, 10.0, 3.0, 0.0, 1.0, 1.0, 1.0))
		return 16;
	// Far away is no reason to disappear: the level has no fog.
	if (!mayBeSeen(sight, 10.0, 3.0, -90.0, 1.0, 1.0, 1.0))
		return 17;
	if (mayBeSeen(sight, 10.0, 3.0, 20.0, 1.0, 1.0, 1.0))
		return 18;
	// The middle of this wide object is beyond the edge, but its near side is in the picture.
	if (!mayBeSeen(sight, 23.2, 3.0, 0.0, 2.0, 1.0, 1.0) || !mayBeSeen(sight, -3.2, 3.0, 0.0, 2.0, 1.0, 1.0))
		return 19;
	if (mayBeSeen(sight, 28.0, 3.0, 0.0, 2.0, 1.0, 1.0) || mayBeSeen(sight, -8.0, 3.0, 0.0, 2.0, 1.0, 1.0))
		return 20;
	// The foot of a high gate is below the picture; its top is in it. Then a floor far below.
	if (!mayBeSeen(sight, 10.0, -8.0, 0.0, 1.0, 5.0, 1.0) || mayBeSeen(sight, 10.0, -12.0, 0.0, 1.0, 1.0, 1.0))
		return 21;
	// The player stands inside a large thicket whose middle is behind the eye.
	if (!mayBeSeen(sight, 10.0, 2.0, 12.0, 6.0, 4.0, 6.0))
		return 22;
	// A narrow window shows less at the sides.
	final narrow = cameraSight(first, 400, 720);
	if (mayBeSeen(narrow, 18.0, 3.0, 0.0, 1.0, 1.0, 1.0) || !mayBeSeen(sight, 18.0, 3.0, 0.0, 1.0, 1.0, 1.0))
		return 23;
	// Without a look direction the camera looks north too.
	if (!mayBeSeen(cameraSight(zeroLook, 1280, 720), 10.0, 3.0, 0.0, 1.0, 1.0, 1.0))
		return 24;
	return 0;
}

/**
	Turn the camera around and prove that no visible corner is ever left out.

	For every look direction and both camera modes, objects stand around the player
	in all distances. When one corner of an object lies in the picture, the object
	must be drawn, also when the object is turned by a quarter. The count proves that
	the rule still leaves out most of what is behind the player.
**/
function sweepRule(view:WorldView, noCollisions:Array<DynamicCollisionBox>):Int {
	final player = body(16.0, 6.0, 16.0);
	var leftOut = 0;
	// Start a little beside south, then turn by 30 degrees each time.
	var lookX = 0.1;
	var lookZ = 0.995;
	for (heading in 0...12) {
		for (tilt in 0...5) {
			final camera = resolvePlayerCamera(view, noCollisions, heading % 2 == 0 ? PlayerCameraMode.FirstPerson : PlayerCameraMode.BehindPlayer, player,
				lookX, (tilt - 2) * 0.45, lookZ);
			final sight = cameraSight(camera, 1280, 720);
			for (column in 0...9)
				for (row in 0...9)
					for (level in 0...3) {
						final x = column * 4.0;
						final y = level * 5.0 - 2.0;
						final z = row * 4.0;
						final seen = mayBeSeen(sight, x, y, z, 3.0, 2.0, 0.5);
						if (!seen)
							leftOut++;
						if (!seen
							&& (cornerInPicture(camera, x, y, z, 1.5, 2.0, 0.25) || cornerInPicture(camera, x, y, z, 0.25, 2.0, 1.5)))
							return 25;
					}
		}
		final turnedX = lookX * 0.8660254 + lookZ * 0.5;
		lookZ = lookZ * 0.8660254 - lookX * 0.5;
		lookX = turnedX;
	}
	// 60 cameras look at 243 places each.
	return leftOut > 7290 ? 0 : 26;
}

/** Return true when one corner of this upright box lies inside the 1280x720 picture. */
function cornerInPicture(camera:PlayerCameraView, centerX:Float, groundY:Float, centerZ:Float, halfX:Float, height:Float, halfZ:Float):Bool {
	final aheadX = camera.targetX - camera.positionX;
	final aheadY = camera.targetY - camera.positionY;
	final aheadZ = camera.targetZ - camera.positionZ;
	final length = Math.sqrt(aheadX * aheadX + aheadY * aheadY + aheadZ * aheadZ);
	final flat = Math.sqrt(aheadX * aheadX + aheadZ * aheadZ);
	for (corner in 0...8) {
		final x = centerX + (corner % 2 == 0 ? halfX : -halfX) - camera.positionX;
		final y = groundY + (corner % 4 < 2 ? height : 0.0) - camera.positionY;
		final z = centerZ + (corner < 4 ? halfZ : -halfZ) - camera.positionZ;
		final depth = (x * aheadX + y * aheadY + z * aheadZ) / length;
		final side = (z * aheadX - x * aheadZ) / flat;
		final high = (y * flat * flat - aheadY * (x * aheadX + z * aheadZ)) / (flat * length);
		// 0.70021 is the tangent of half the vertical angle of 70 degrees.
		if (depth > 0.0
			&& high <= depth * 0.70021
			&& high >= -depth * 0.70021
			&& side <= depth * 1.24481
			&& side >= -depth * 1.24481)
			return true;
	}
	return false;
}

/** Compare the complete world-action ray across presentation modes. */
function sameInteractionRay(left:PlayerCameraView, right:PlayerCameraView):Bool
	return near(left.interactionOriginX, right.interactionOriginX)
		&& near(left.interactionOriginY, right.interactionOriginY)
		&& near(left.interactionOriginZ, right.interactionOriginZ)
		&& near(left.interactionDirectionX, right.interactionDirectionX)
		&& near(left.interactionDirectionY, right.interactionDirectionY)
		&& near(left.interactionDirectionZ, right.interactionDirectionZ);

/** Build one committed-body-shaped fixture. */
function body(x:Float, y:Float, z:Float):CharacterBody
	return {
		x: x,
		y: y,
		z: z,
		velocityX: 0.0,
		velocityY: 0.0,
		velocityZ: 0.0,
		grounded: true
	};

/** Small deterministic tolerance shared by Eval and native C. */
inline function near(actual:Float, expected:Float):Bool {
	final difference = actual - expected;
	return difference >= -0.000001 && difference <= 0.000001;
}
