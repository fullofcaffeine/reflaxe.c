package caxecraft.domain;

import caxecraft.scenario.ScenarioGeometry.VoxelBounds;
import caxecraft.scenario.ScenarioId;

/**
	Remembers a level exit that a rule asked for but that did not open yet.

	An exit is the action of an authored rule, and that rule may run only once. When
	the player cannot leave at that moment, the rule is used up although nobody left.
	Running the rule again would also repeat its other actions, such as a gift. This
	module keeps only the exit and what it waits for.

	There are two reasons to wait. The level still speaks, so the player must read
	the words first. Or the next level could not load, so the player walks away and
	comes back to try again. One list with a closed reason holds both, so an exit
	cannot wait twice or get lost between two mechanisms.

	The value is a plain record because it has no owner or lifetime of its own.
	`GameSession` keeps the list, and a new level starts without any.
**/
typedef WaitingExit = {
	/** Authored exit that the campaign must resolve. */
	final exit:ScenarioId;

	/** What must happen before the exit opens. */
	final reason:WaitingReason;
}

/** What must happen before a waiting exit opens. */
enum WaitingReason {
	/**
		The talks that opened with the exit must close, wherever the player stands.

		No tick runs while a talk is open or waits. The next tick is therefore the proof
		that the player read or skipped the words, and nothing has to report it. A talk
		that starts in that tick or later does not count.
	**/
	AfterTalk;

	/**
		The player must leave this place and come back to it.

		`left` is true after the player walked away; only then can coming back count.
	**/
	AfterReturn(place:ExitPlace, left:Bool);
}

/** The box, in blocks, that asks for an exit when the player comes back to it. */
typedef ExitPlace = {
	/** Lowest corner. */
	final minimumX:Float;

	final minimumY:Float;
	final minimumZ:Float;

	/** Highest corner. */
	final maximumX:Float;

	final maximumY:Float;
	final maximumZ:Float;
}

/** Half of the place around the player when no trigger zone owns the exit. */
private inline final POINT_REACH:Float = 1.5;

/** Extra distance that counts as walking away, so an edge cannot flicker. */
private inline final LEAVE_MARGIN:Float = 1.0;

/** Height that still counts as the same place, so a jump is not a departure. */
private inline final HEIGHT_MARGIN:Float = 2.0;

/**
	Remember one exit that could not open where the player stands now.

	`zone` is the authored trigger zone that opens the exit. It gives the place its
	real width. Without a zone, for example after a mechanism, the place is a small
	box around the player.
**/
function exitAfterReturn(exit:ScenarioId, body:CharacterBody, zone:Null<VoxelBounds>):WaitingExit {
	final place:ExitPlace = zone == null ? {
		minimumX: body.x - POINT_REACH,
		minimumY: body.y - HEIGHT_MARGIN,
		minimumZ: body.z - POINT_REACH,
		maximumX: body.x + POINT_REACH,
		maximumY: body.y + HEIGHT_MARGIN,
		maximumZ: body.z + POINT_REACH
	} : {
		minimumX: zone.origin.x,
		minimumY: zone.origin.y - HEIGHT_MARGIN,
		minimumZ: zone.origin.z,
		maximumX: zone.origin.x + zone.size.width,
		maximumY: zone.origin.y + zone.size.height + HEIGHT_MARGIN,
		maximumZ: zone.origin.z + zone.size.depth
		};
	return {exit: exit, reason: AfterReturn(place, false)};
}

/** Note that the player walked away. The same value comes back when nothing changed. */
function observeWaitingExit(waiting:WaitingExit, body:CharacterBody):WaitingExit
	return switch waiting.reason {
		case AfterReturn(place, false) if (!isNear(place, body, LEAVE_MARGIN)): {exit: waiting.exit, reason: AfterReturn(place, true)};
		case _: waiting;
	};

/** True when the player walked away before and is at the exit again. */
function waitingExitCalls(waiting:WaitingExit, body:CharacterBody):Bool
	return switch waiting.reason {
		case AfterReturn(place, left): left && isNear(place, body, 0.0);
		case AfterTalk: false;
	};

/** True while only the words of the level keep this exit closed. */
function waitsForTalk(waiting:WaitingExit):Bool
	return switch waiting.reason {
		case AfterTalk: true;
		case AfterReturn(_, _): false;
	};

/** True inside the place, made wider by `margin` on each horizontal side. */
private function isNear(place:ExitPlace, body:CharacterBody, margin:Float):Bool
	return body.x >= place.minimumX - margin && body.x < place.maximumX + margin && body.y >= place.minimumY && body.y < place.maximumY
		&& body.z >= place.minimumZ - margin && body.z < place.maximumZ + margin;
