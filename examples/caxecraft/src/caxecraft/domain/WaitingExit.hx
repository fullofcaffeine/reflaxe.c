package caxecraft.domain;

import caxecraft.scenario.ScenarioGeometry.VoxelBounds;
import caxecraft.scenario.ScenarioId;

/**
	Remembers a level exit that could not open, so the player can try it again.

	An exit is the action of an authored rule, and that rule may run only once. When
	the next level cannot load, the rule is used up although nobody left. Running the
	rule again would also repeat its other actions, such as a gift. This module keeps
	only the exit and its place. The player walks away and comes back, and the
	session asks for the same exit once more.

	The value is a plain record because it has no owner or lifetime of its own.
	`GameSession` keeps one for each broken exit, and a new level starts without any.
**/
typedef WaitingExit = {
	/** Authored exit that the campaign must resolve again. */
	final exit:ScenarioId;

	/** Lowest corner of the place that asks for the exit, in blocks. */
	final minimumX:Float;

	final minimumY:Float;
	final minimumZ:Float;

	/** Highest corner of the same place. */
	final maximumX:Float;

	final maximumY:Float;
	final maximumZ:Float;

	/** True after the player walked away; only then can coming back count. */
	final left:Bool;
}

/** Half of the place around the player when no trigger zone owns the exit. */
private inline final POINT_REACH:Float = 1.5;

/** Extra distance that counts as walking away, so an edge cannot flicker. */
private inline final LEAVE_MARGIN:Float = 1.0;

/** Height that still counts as the same place, so a jump is not a departure. */
private inline final HEIGHT_MARGIN:Float = 2.0;

/**
	Remember one exit where the player stands now.

	`zone` is the authored trigger zone that opens the exit. It gives the place its
	real width. Without a zone, for example after a mechanism, the place is a small
	box around the player.
**/
function waitingExitAt(exit:ScenarioId, body:CharacterBody, zone:Null<VoxelBounds>):WaitingExit
	return zone == null ? {
		exit: exit,
		minimumX: body.x - POINT_REACH,
		minimumY: body.y - HEIGHT_MARGIN,
		minimumZ: body.z - POINT_REACH,
		maximumX: body.x + POINT_REACH,
		maximumY: body.y + HEIGHT_MARGIN,
		maximumZ: body.z + POINT_REACH,
		left: false
	} : {
		exit: exit,
		minimumX: zone.origin.x,
		minimumY: zone.origin.y - HEIGHT_MARGIN,
		minimumZ: zone.origin.z,
		maximumX: zone.origin.x + zone.size.width,
		maximumY: zone.origin.y + zone.size.height + HEIGHT_MARGIN,
		maximumZ: zone.origin.z + zone.size.depth,
		left: false
		};

/** Note that the player walked away. The same value comes back when nothing changed. */
function observeWaitingExit(waiting:WaitingExit, body:CharacterBody):WaitingExit
	return waiting.left || isNear(waiting, body, LEAVE_MARGIN) ? waiting : {
		exit: waiting.exit,
		minimumX: waiting.minimumX,
		minimumY: waiting.minimumY,
		minimumZ: waiting.minimumZ,
		maximumX: waiting.maximumX,
		maximumY: waiting.maximumY,
		maximumZ: waiting.maximumZ,
		left: true
	};

/** True when the player walked away before and is at the exit again. */
function waitingExitCalls(waiting:WaitingExit, body:CharacterBody):Bool
	return waiting.left && isNear(waiting, body, 0.0);

/** True inside the place, made wider by `margin` on each horizontal side. */
private function isNear(waiting:WaitingExit, body:CharacterBody, margin:Float):Bool
	return body.x >= waiting.minimumX - margin && body.x < waiting.maximumX + margin && body.y >= waiting.minimumY && body.y < waiting.maximumY
		&& body.z >= waiting.minimumZ - margin && body.z < waiting.maximumZ + margin;
