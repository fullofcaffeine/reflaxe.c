package caxecraft.domain;

import caxecraft.domain.Aquatics.observe as observeWater;
import caxecraft.domain.CharacterPhysics.FIXED_SECONDS;
import caxecraft.domain.CharacterPhysics.body as standingBody;
import caxecraft.domain.CharacterPhysics.fits;
import caxecraft.domain.CharacterPhysics.groundBelow;
import caxecraft.domain.CharacterPhysics.input as walkInput;
import caxecraft.domain.CharacterPhysics.recoverSpawnWithCollisions;
import caxecraft.domain.CharacterPhysics.stepWithCollisions;
import caxecraft.scenario.ContentId;

/**
	Moves one friendly companion that waits for the player or walks behind them.

	A level or a content pack says who the companion is. This module knows only how
	any companion behaves, so it contains no name, text, or picture.

	The companion does not search for a path. A following companion walks along the
	player's own footsteps, which are places where a body of the same size already
	fitted. When that fails, because a door closed or the player crossed water, the
	companion disappears for a moment and appears at a safe place near the player.
	The player can see both parts, and equal input always gives an equal result.

	A companion is not a `Character`. It has no health, no `EntityId`, and no place in
	the character store, the trigger zones, or the collision boxes. Therefore no rule
	is needed to protect it: nothing can hit it, and it can block nothing. An
	ordinary character with a new controller was the other choice. It would share
	more storage, but each of those systems would then need an exception.

	`step` advances one 50 ms tick. All functions return new values and keep no state
	of their own. `GameSession` owns the current value.
**/
/** What the player asked for. It stays until the player asks again. */
enum CompanionOrder {
	/** Walk behind the player. */
	FollowPlayer;

	/** Stay at this place, however far the player goes. */
	StayHere;
}

/** What the companion does in this tick. */
enum CompanionActivity {
	/** Sit still. */
	Resting;

	/** Walk along the player's footsteps. */
	Walking;

	/** Walk to a free place, because the player needs this one. */
	GivingWay;

	/** Walk once to a place where a quiet player can see it. */
	ComingIntoView;

	/** Out of the way for a moment, before appearing at a safe place. */
	CatchingUp;

	/** Rest beside a calm player and show it. */
	Purring;
}

/** One place on the ground in world units. */
typedef CompanionPoint = {
	final x:Float;
	final y:Float;
	final z:Float;
}

/** The facts from content that change behavior. Looks and texts are not here. */
typedef CompanionProfile = {
	/** Content identity, used to find pictures and texts. */
	final type:ContentId;

	/** Longest distance in blocks at which the player can ask something. */
	final reach:Float;
}

/**
	The complete state of one companion between two ticks.

	It is a record of plain numbers and closed choices, so a saved game can write it
	as it is. A class would add an identity that nothing needs, because each tick
	replaces the whole value.
**/
typedef CompanionState = {
	final profile:CompanionProfile;
	final order:CompanionOrder;

	/** True after the player's first request. From then on the companion belongs to the player. */
	final met:Bool;

	final activity:CompanionActivity;

	/** Ticks since `activity` began. */
	final activityTicks:Int;

	/** Current body. It uses the player's size, so every footstep fits. */
	final body:CharacterBody;

	/** Place before the last tick, for smooth drawing. A jump to a new place sets both. */
	final previous:CompanionPoint;

	/** Horizontal direction of the head, with length one. */
	final facingX:Float;

	final facingZ:Float;

	/** Footsteps that are still ahead, oldest first. Never changed in place. */
	final trail:Array<CompanionPoint>;

	/** Ticks of walking since the last reached footstep. */
	final stuckTicks:Int;

	/** Ticks that the player has been calm near the companion. It reaches each number once in one calm time. */
	final calmTicks:Int;

	/** Remaining ticks in which the answer to the last request is shown. */
	final answerTicks:Int;
}

/** What one tick needs to know about the player and the level. */
typedef CompanionScene = {
	/** The player's body after this tick. */
	final player:CharacterBody;

	/** Horizontal view direction. It may have any length, also zero. */
	final lookX:Float;

	final lookZ:Float;

	/** True when the player mined, placed, or hit something since the last tick. */
	final working:Bool;

	/** False when the player is defeated or was hit a moment ago. */
	final unhurt:Bool;

	/** Places where a companion purrs sooner. */
	final checkpoints:Array<CompanionPoint>;
}

/** Ticks between disappearing and appearing during a catch-up. */
inline final CATCH_UP_TICKS:Int = 12;

/** Ticks of calm before a following companion comes into view. */
private inline final INTO_VIEW_TICKS:Int = 20;

/** Ticks of calm before an ordinary purr. */
inline final PURR_TICKS:Int = 100;

/** Ticks of calm before a purr beside a checkpoint. */
inline final CHECKPOINT_PURR_TICKS:Int = 40;

/** Ticks in which the answer to a request is shown. */
inline final ANSWER_TICKS:Int = 60;

/** A resting companion starts to walk when the player is farther away. */
private inline final START_DISTANCE:Float = 3.5;

/** A walking companion stops when the player is nearer. */
private inline final NEAR_DISTANCE:Float = 2.1;

/** Beyond this distance walking takes too long, so a catch-up replaces it. */
private inline final FAR_DISTANCE:Float = 12.0;

private inline final CALM_DISTANCE:Float = 3.5;

/** A companion nearer than this gives way to work in its direction. */
private inline final WORK_DISTANCE:Float = 4.0;

/** Distance from the crosshair line at which a companion shows itself. */
private inline final VIEW_SIDE:Float = 1.5;

/** Largest height difference at which a companion hears the player, for example from a pit. */
private inline final HEARING_HEIGHT:Float = 3.0;

private inline final CHECKPOINT_DISTANCE:Float = 2.5;
private inline final STUCK_TICKS:Int = 30;
private inline final FOOTSTEP_SPACING:Float = 0.75;
private inline final MAXIMUM_FOOTSTEPS:Int = 24;

/** Largest distance between a resting body and the ground that carries it. */
private inline final GROUND_TOLERANCE:Float = 0.1;

/** Create a companion that waits at its place in a level. */
function placed(profile:CompanionProfile, x:Float, y:Float, z:Float):CompanionState
	return at(profile, StayHere, false, {x: x, y: y, z: z});

/**
	Put a companion that came from another level beside the arriving player.

	The order stays. Position, footsteps, and activity belonged to the old level. An
	arrival point inside a block is handled as for the player: the search begins
	where the next tick will lift the player. If no place beside the player is safe,
	the companion starts at the player's own place, and never outside the level.
**/
function arrived(cells:WorldView, solids:Array<DynamicCollisionBox>, state:CompanionState, player:CharacterBody):CompanionState {
	final lifted = recoverSpawnWithCollisions(cells, solids, player);
	final ground:CompanionPoint = {x: lifted.x, y: groundBelow(cells, solids, lifted), z: lifted.z};
	final beside = spotBeside(cells, solids, ground, 0.0, -1.0, true);
	return at(state.profile, state.order, state.met, beside == null ? ground : beside);
}

/** True when the player is close enough and looks roughly toward the companion. */
function canBeAsked(state:CompanionState, player:CharacterBody, lookX:Float, lookZ:Float):Bool {
	if (state.activity == CatchingUp || differsInHeight(state.body.y, player.y, HEARING_HEIGHT))
		return false;
	final toX = state.body.x - player.x;
	final toZ = state.body.z - player.z;
	final distance = length(toX, toZ);
	if (distance > state.profile.reach)
		return false;
	return distance < 0.8 || toX * lookX + toZ * lookZ > 0.7 * distance * length(lookX, lookZ);
}

/** Change between following and staying, and begin to show the answer. */
function asked(state:CompanionState):CompanionState {
	final order = switch state.order {
		case FollowPlayer: StayHere;
		case StayHere: FollowPlayer;
	};
	return {
		profile: state.profile,
		order: order,
		met: true,
		activity: Resting,
		activityTicks: 0,
		body: state.body,
		previous: state.previous,
		facingX: state.facingX,
		facingZ: state.facingZ,
		trail: [],
		stuckTicks: 0,
		calmTicks: 0,
		answerTicks: ANSWER_TICKS
	};
}

/**
	Advance one companion by exactly one fixed tick.

	The player must already have moved in this tick. `solids` are the boxes that stop
	the player, such as closed doors, so both bodies obey the same walls.
**/
function step(cells:WorldView, solids:Array<DynamicCollisionBox>, state:CompanionState, scene:CompanionScene):CompanionState {
	final trail = withFootstep(cells, solids, state, scene);
	if (state.activity == CatchingUp)
		return finishCatchUp(cells, solids, state, scene, trail);

	final following = state.order == FollowPlayer;
	final away = length(state.body.x - scene.player.x, state.body.z - scene.player.z);
	final unsafe = !fits(cells, solids, state.body) || isWet(cells, state.body);
	final stuck = state.stuckTicks >= STUCK_TICKS;
	if (unsafe || (following && (stuck || away > FAR_DISTANCE)))
		if (safeSpot(cells, solids, state, scene, trail, unsafe) != null)
			return after(state, state.body, CatchingUp, trail, 0, 0);
	// No safe place exists now, so the companion waits here and looks again next tick.
	if (unsafe)
		return after(state, withoutMotion(state.body), Resting, trail, 0, 0);

	return switch state.activity {
		case Walking | GivingWay | ComingIntoView:
			walk(cells, solids, state, scene, trail, away);
		case Resting | Purring | CatchingUp:
			rest(cells, solids, state, scene, trail, away);
	};
}

/** Decide whether a resting companion walks, gives way, or enjoys the moment. */
private function rest(cells:WorldView, solids:Array<DynamicCollisionBox>, state:CompanionState, scene:CompanionScene, trail:Array<CompanionPoint>,
		away:Float):CompanionState {
	if (state.order == FollowPlayer) {
		if (away > START_DISTANCE && trail.length > 0 && state.stuckTicks < STUCK_TICKS)
			return after(state, state.body, Walking, withoutDetour(cells, solids, state.body, trail), 0, 0);
		if (isInTheWay(state.body, scene, away)) {
			final spot = spotBeside(cells, solids, groundUnder(cells, solids, scene.player), scene.lookX, scene.lookZ, false);
			if (spot != null && length(spot.x - state.body.x, spot.z - state.body.z) > 0.5)
				return after(state, state.body, GivingWay, [spot], 0, 0);
		}
	}
	final body = stepWithCollisions(cells, solids, state.body, walkInput(0.0, 0.0, false));
	final stuckTicks = away <= START_DISTANCE ? 0 : state.stuckTicks;
	if (!isCalm(cells, state, scene, away))
		return after(state, body, Resting, trail, stuckTicks, 0);
	final calmTicks = state.calmTicks + 1;
	if (state.order == FollowPlayer && calmTicks == INTO_VIEW_TICKS) {
		final way = wayIntoView(cells, solids, state.body, scene);
		if (way.length > 0)
			return after(state, body, ComingIntoView, way, 0, calmTicks);
	}
	final wanted = isNearCheckpoint(state.body, scene.checkpoints) ? CHECKPOINT_PURR_TICKS : PURR_TICKS;
	return after(state, body, state.activity == Purring || calmTicks >= wanted ? Purring : Resting, trail, stuckTicks, calmTicks);
}

/** Walk one tick toward the next place, and stop when the companion is near enough. */
private function walk(cells:WorldView, solids:Array<DynamicCollisionBox>, state:CompanionState, scene:CompanionScene, trail:Array<CompanionPoint>,
		away:Float):CompanionState {
	var reached = 0;
	while (reached < trail.length && hasReached(state.body, trail[reached]))
		reached++;
	final ahead = reached == 0 ? trail : trail.slice(reached);
	final stuckTicks = reached == 0 ? state.stuckTicks + 1 : 0;
	// The calm goes on while the companion comes into view, so one calm time has one such walk.
	final calmTicks = state.activity == ComingIntoView ? state.calmTicks + 1 : 0;
	if (state.activity == ComingIntoView) {
		if (!isCalm(cells, state, scene, away))
			return after(state, withoutMotion(state.body), Resting, [], 0, 0);
		if (ahead.length == 0 || stuckTicks >= STUCK_TICKS)
			return after(state, withoutMotion(state.body), Resting, [], 0, calmTicks);
	} else if (state.activity == GivingWay) {
		if (reached > 0 || stuckTicks >= STUCK_TICKS)
			return after(state, withoutMotion(state.body), Resting, ahead, 0, 0);
	} else {
		// A doorway is a bad place to stop, so walk on until there is more room. In a
		// long passage the player has no more room either, so stop at arm's length.
		final stops = away <= NEAR_DISTANCE
			&& (!isNarrow(cells, solids, state.body.x, state.body.y, state.body.z)
				|| (away <= 1.0 && isNarrow(cells, solids, scene.player.x, scene.player.y, scene.player.z)));
		if (stops)
			return after(state, withoutMotion(state.body), Resting, [], 0, 0);
	}
	if (ahead.length == 0)
		return after(state, withoutMotion(state.body), Resting, ahead, 0, 0);

	final target = ahead[0];
	final toX = target.x - state.body.x;
	final toZ = target.z - state.body.z;
	final distance = length(toX, toZ);
	final wantedSpeed = away > 6.0 ? 1.5 : 1.15;
	// Speed one is four blocks each second. Do not walk past a place that is very near.
	final enough = distance / (4.0 * FIXED_SECONDS);
	final speed = enough < wantedSpeed ? enough : wantedSpeed;
	final moveX = distance <= 0.001 ? 0.0 : toX / distance * speed;
	final moveZ = distance <= 0.001 ? 0.0 : toZ / distance * speed;
	final moved = stepWithCollisions(cells, solids, state.body, walkInput(moveX, moveZ, target.y > state.body.y + 0.3));
	if (isWet(cells, moved))
		return after(state, withoutMotion(state.body), Resting, ahead, STUCK_TICKS, 0);
	return after(state, moved, state.activity, ahead, stuckTicks, calmTicks);
}

/** Wait until the short absence ends, then choose the place that is safe at that moment. */
private function finishCatchUp(cells:WorldView, solids:Array<DynamicCollisionBox>, state:CompanionState, scene:CompanionScene,
		trail:Array<CompanionPoint>):CompanionState {
	if (state.activityTicks + 1 < CATCH_UP_TICKS)
		return after(state, state.body, CatchingUp, trail, 0, 0);
	final unsafe = !fits(cells, solids, state.body) || isWet(cells, state.body);
	final spot = safeSpot(cells, solids, state, scene, trail, unsafe);
	if (spot == null)
		return after(state, state.body, Resting, trail, 0, 0);
	final next = at(state.profile, state.order, state.met, spot);
	return {
		profile: next.profile,
		order: next.order,
		met: next.met,
		activity: next.activity,
		activityTicks: next.activityTicks,
		body: next.body,
		previous: next.previous,
		facingX: state.facingX,
		facingZ: state.facingZ,
		trail: [],
		stuckTicks: 0,
		calmTicks: 0,
		answerTicks: state.answerTicks
	};
}

/**
	Find a place for a companion that cannot walk to one.

	A companion in water or inside a new block first looks one block around itself, so
	an order to stay is kept as well as possible. Next come the places beside a player
	who stands on dry ground, and last the player's own footsteps.
**/
private function safeSpot(cells:WorldView, solids:Array<DynamicCollisionBox>, state:CompanionState, scene:CompanionScene, trail:Array<CompanionPoint>,
		unsafe:Bool):Null<CompanionPoint> {
	if (unsafe) {
		final here = spotAround(cells, solids, state.body);
		if (here != null)
			return here;
	}
	if (!scene.player.grounded || isWet(cells, scene.player))
		return null;
	final beside = spotBeside(cells, solids, groundUnder(cells, solids, scene.player), scene.lookX, scene.lookZ, true);
	if (beside != null)
		return beside;
	var index = trail.length - 1;
	while (index >= 0) {
		final step = trail[index];
		final fromPlayer = length(step.x - scene.player.x, step.z - scene.player.z);
		final fromHere = length(step.x - state.body.x, step.z - state.body.z);
		if (fromPlayer >= 1.0 && fromPlayer <= START_DISTANCE && (unsafe || fromHere >= 1.0) && isFreeGround(cells, solids, step))
			return step;
		index--;
	}
	return null;
}

/**
	Choose a free place behind or beside the player, never in the view direction.

	The order is fixed: behind on the left, behind on the right, left, right, straight
	behind, and then the same nearer to the player. The straight way from the player
	must be free, so the companion cannot appear behind a wall.
**/
private function spotBeside(cells:WorldView, solids:Array<DynamicCollisionBox>, player:CompanionPoint, lookX:Float, lookZ:Float,
		acceptNarrow:Bool):Null<CompanionPoint> {
	final lookLength = length(lookX, lookZ);
	final forwardX = lookLength <= 0.001 ? 0.0 : lookX / lookLength;
	final forwardZ = lookLength <= 0.001 ? -1.0 : lookZ / lookLength;
	var narrow:Null<CompanionPoint> = null;
	for (round in 0...2) {
		final radius = round == 0 ? 1.6 : 1.1;
		for (choice in 0...5) {
			final back = switch choice {
				case 0 | 1: 0.7071;
				case 2 | 3: 0.0;
				case _: 1.0;
			};
			final side = switch choice {
				case 0: 0.7071;
				case 1: -0.7071;
				case 2: 1.0;
				case 3: -1.0;
				case _: 0.0;
			};
			final spot:CompanionPoint = {
				x: player.x + (forwardZ * side - forwardX * back) * radius,
				y: player.y,
				z: player.z + (-forwardX * side - forwardZ * back) * radius
			};
			if (!isFreeWalk(cells, solids, player, spot))
				continue;
			if (!isNarrow(cells, solids, spot.x, spot.y, spot.z))
				return spot;
			if (narrow == null)
				narrow = spot;
		}
	}
	return acceptNarrow ? narrow : null;
}

/**
	Plan the short walk from behind a quiet player into the player's view.

	The place is three blocks ahead and 1.5 blocks to the side. At three blocks the
	feet are above the item bar, and at that side the companion hides neither the
	crosshair nor the block behind it. With less room it is two blocks ahead, where
	the companion is seen beside the item bar. The companion prefers its own side, and
	it passes beside the player, not through the player.

	The result is empty when the companion is already in view or when no such place is
	free. The companion then stays where it is.
**/
private function wayIntoView(cells:WorldView, solids:Array<DynamicCollisionBox>, body:CharacterBody, scene:CompanionScene):Array<CompanionPoint> {
	final lookLength = length(scene.lookX, scene.lookZ);
	if (lookLength <= 0.001)
		return [];
	final forwardX = scene.lookX / lookLength;
	final forwardZ = scene.lookZ / lookLength;
	final player = groundUnder(cells, solids, scene.player);
	final here = groundUnder(cells, solids, body);
	final ahead = (here.x - player.x) * forwardX + (here.z - player.z) * forwardZ;
	final side = (here.x - player.x) * forwardZ - (here.z - player.z) * forwardX;
	if (ahead >= 1.9 && absolute(side) >= 0.9 && absolute(side) <= ahead)
		return [];
	for (distance in [3.0, 2.0])
		for (direction in [1.0, -1.0]) {
			final toSide = (side < 0.0 ? -direction : direction) * VIEW_SIDE;
			final beside:CompanionPoint = {x: player.x + forwardZ * toSide, y: player.y, z: player.z - forwardX * toSide};
			final spot:CompanionPoint = {x: beside.x + forwardX * distance, y: player.y, z: beside.z + forwardZ * distance};
			if (!isFreeWalk(cells, solids, player, spot) || isNarrow(cells, solids, spot.x, spot.y, spot.z))
				continue;
			if (ahead > 0.0 && isFreeWalk(cells, solids, here, spot))
				return [spot];
			if (ahead <= 0.0 && isFreeWalk(cells, solids, here, beside) && isFreeWalk(cells, solids, beside, spot))
				return [beside, spot];
		}
	return [];
}

/** Find dry, free ground in the eight neighboring cells, on this level or one block higher or lower. */
private function spotAround(cells:WorldView, solids:Array<DynamicCollisionBox>, body:CharacterBody):Null<CompanionPoint> {
	final centerX = Std.int(body.x) + 0.5;
	final centerZ = Std.int(body.z) + 0.5;
	final level = Std.int(body.y + GROUND_TOLERANCE);
	for (heightChoice in 0...3) {
		final height = heightChoice == 2 ? -1 : heightChoice;
		for (offsetZ in -1...2)
			for (offsetX in -1...2) {
				final spot:CompanionPoint = {x: centerX + offsetX, y: level + height, z: centerZ + offsetZ};
				if (isFreeGround(cells, solids, spot))
					return spot;
			}
	}
	return null;
}

/**
	Add the player's place to the footsteps when the player stands on dry ground.

	A swimming or jumping player leaves none. That is why the companion waits at the
	shore and does not walk over an edge that the player jumped across. A companion
	that comes into view has its own short way, which must not get the player's place.
**/
private function withFootstep(cells:WorldView, solids:Array<DynamicCollisionBox>, state:CompanionState, scene:CompanionScene):Array<CompanionPoint> {
	if (state.order != FollowPlayer || state.activity == ComingIntoView || !scene.player.grounded || isWet(cells, scene.player))
		return state.trail;
	final trail = state.trail;
	if (trail.length > 0) {
		final last = trail[trail.length - 1];
		if (length(scene.player.x - last.x, scene.player.z - last.z) < FOOTSTEP_SPACING && !differsInHeight(scene.player.y, last.y, 0.5))
			return trail;
	}
	final longer = trail.length >= MAXIMUM_FOOTSTEPS ? trail.slice(1) : trail.copy();
	longer.push(groundUnder(cells, solids, scene.player));
	return longer;
}

/** Begin at the newest footstep that a straight, level walk can reach. */
private function withoutDetour(cells:WorldView, solids:Array<DynamicCollisionBox>, body:CharacterBody, trail:Array<CompanionPoint>):Array<CompanionPoint> {
	final here = groundUnder(cells, solids, body);
	var index = trail.length - 1;
	while (index > 0) {
		if (!differsInHeight(trail[index].y, here.y, GROUND_TOLERANCE) && isFreeWalk(cells, solids, here, trail[index]))
			return trail.slice(index);
		index--;
	}
	return trail;
}

/**
	True when the companion should leave its place to the player.

	Looking at a companion is not enough, because the player looks at it to ask
	something. It gives way when the player stands on its place, walks toward it, or
	works in its direction.
**/
private function isInTheWay(body:CharacterBody, scene:CompanionScene, away:Float):Bool {
	if (differsInHeight(body.y, scene.player.y, 1.2))
		return false;
	if (away < 0.9)
		return true;
	final toX = body.x - scene.player.x;
	final toZ = body.z - scene.player.z;
	if (scene.working && away < WORK_DISTANCE && isAhead(toX, toZ, scene.lookX, scene.lookZ))
		return true;
	return away < 1.8
		&& length(scene.player.velocityX, scene.player.velocityZ) > 0.5
		&& isAhead(toX, toZ, scene.player.velocityX, scene.player.velocityZ);
}

/** True when a line from the player passes within about one body of an offset. */
private function isAhead(toX:Float, toZ:Float, directionX:Float, directionZ:Float):Bool {
	final size = length(directionX, directionZ);
	if (size <= 0.001 || toX * directionX + toZ * directionZ <= 0.0)
		return false;
	return absolute(toX * directionZ - toZ * directionX) < 0.7 * size;
}

/** True when a quiet player stands near the companion on dry ground. */
private function isCalm(cells:WorldView, state:CompanionState, scene:CompanionScene, away:Float):Bool
	return away <= CALM_DISTANCE
		&& scene.unhurt
		&& !scene.working
		&& scene.player.grounded
		&& length(scene.player.velocityX, scene.player.velocityZ) < 0.1
		&& !differsInHeight(state.body.y, scene.player.y, 1.2)
		&& !isWet(cells, scene.player);

private function isNearCheckpoint(body:CharacterBody, checkpoints:Array<CompanionPoint>):Bool {
	for (checkpoint in checkpoints)
		if (length(checkpoint.x - body.x, checkpoint.z - body.z) <= CHECKPOINT_DISTANCE && !differsInHeight(checkpoint.y, body.y, 1.5))
			return true;
	return false;
}

/** True when a level walk between two places stays on dry, solid ground. */
private function isFreeWalk(cells:WorldView, solids:Array<DynamicCollisionBox>, from:CompanionPoint, to:CompanionPoint):Bool {
	final toX = to.x - from.x;
	final toZ = to.z - from.z;
	final parts = Std.int(length(toX, toZ) / 0.4) + 1;
	for (index in 1...parts + 1)
		if (!isFreeGround(cells, solids, {x: from.x + toX * index / parts, y: from.y, z: from.z + toZ * index / parts}))
			return false;
	return true;
}

/** True when a body can stand at this place without water. */
private function isFreeGround(cells:WorldView, solids:Array<DynamicCollisionBox>, place:CompanionPoint):Bool {
	final body = standingBody(place.x, place.y, place.z);
	return fits(cells, solids, body)
		&& !isWet(cells, body)
		&& !differsInHeight(groundBelow(cells, solids, body), place.y, GROUND_TOLERANCE);
}

/** True in a passage that is one block wide, for example a doorway. */
private function isNarrow(cells:WorldView, solids:Array<DynamicCollisionBox>, x:Float, y:Float, z:Float):Bool
	return (!fits(cells, solids, standingBody(x - 0.75, y, z)) && !fits(cells, solids, standingBody(x + 0.75, y, z)))
		|| (!fits(cells, solids, standingBody(x, y, z - 0.75)) && !fits(cells, solids, standingBody(x, y, z + 0.75)));

private function hasReached(body:CharacterBody, place:CompanionPoint):Bool
	return length(place.x - body.x, place.z - body.z) < 0.3 && !differsInHeight(place.y, body.y, 0.6);

private function groundUnder(cells:WorldView, solids:Array<DynamicCollisionBox>, body:CharacterBody):CompanionPoint
	return {x: body.x, y: groundBelow(cells, solids, body), z: body.z};

private inline function isWet(cells:WorldView, body:CharacterBody):Bool
	return observeWater(cells, body).feetWet;

/** Keep a body at its place, for example at the edge of water. */
private function withoutMotion(body:CharacterBody):CharacterBody
	return {
		x: body.x,
		y: body.y,
		z: body.z,
		velocityX: 0.0,
		velocityY: 0.0,
		velocityZ: 0.0,
		grounded: body.grounded
	};

/** Create a fresh resting state at one place. */
private function at(profile:CompanionProfile, order:CompanionOrder, met:Bool, place:CompanionPoint):CompanionState
	return {
		profile: profile,
		order: order,
		met: met,
		activity: Resting,
		activityTicks: 0,
		body: standingBody(place.x, place.y, place.z),
		previous: place,
		facingX: 0.0,
		facingZ: 1.0,
		trail: [],
		stuckTicks: 0,
		calmTicks: 0,
		answerTicks: 0
	};

/** Build the state after one tick. The head follows the motion, or keeps its direction. */
private function after(state:CompanionState, body:CharacterBody, activity:CompanionActivity, trail:Array<CompanionPoint>, stuckTicks:Int,
		calmTicks:Int):CompanionState {
	final speed = length(body.velocityX, body.velocityZ);
	return {
		profile: state.profile,
		order: state.order,
		met: state.met,
		activity: activity,
		activityTicks: activity == state.activity ? state.activityTicks + 1 : 0,
		body: body,
		previous: {
			x: state.body.x,
			y: state.body.y,
			z: state.body.z
		},
		facingX: speed < 0.5 ? state.facingX : body.velocityX / speed,
		facingZ: speed < 0.5 ? state.facingZ : body.velocityZ / speed,
		trail: trail,
		stuckTicks: stuckTicks,
		calmTicks: calmTicks,
		answerTicks: state.answerTicks > 0 ? state.answerTicks - 1 : 0
	};
}

private inline function differsInHeight(first:Float, second:Float, limit:Float):Bool
	return absolute(first - second) > limit;

private inline function length(x:Float, z:Float):Float
	return Math.sqrt(x * x + z * z);

private inline function absolute(value:Float):Float
	return value < 0.0 ? -value : value;
