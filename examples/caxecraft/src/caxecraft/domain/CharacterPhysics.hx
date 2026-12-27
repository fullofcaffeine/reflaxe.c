package caxecraft.domain;

import caxecraft.domain.WorldRead.query as queryWorld;

/**
	Fixed-step first-person collision and dry-land movement.

	This stateless module owns a character body's axis-aligned collision box and
	the order in which X, Z, and Y motion is resolved. `Aquatics` calculates
	water forces, then calls `resolveVelocity` so dry and wet movement cannot
	disagree about walls, floors, ceilings, or the finite world boundary.

	The functions with `skyHeight` can leave that many blocks free above the level.
	Only `GameSession` passes a number other than 0, and only for the local player.
**/
inline final FIXED_SECONDS:Float = 0.05;

inline final HEIGHT:Float = 1.80;
private inline final HALF_WIDTH:Float = 0.30;
private inline final WALK_SPEED:Float = 4.0;

/**
	Speed of a run on dry ground: 5.6 blocks per second, 0.28 block in each tick.

	This is 1.4 times the walk. A child notices the difference at once, one tick still
	covers less than the 0.4 block of free room in a one-block doorway, and a companion
	who hurries at 6.0 blocks per second still catches up.
**/
private inline final RUN_SPEED:Float = 5.6;

/**
	Level speed of a flying body: 8 blocks per second, 0.4 block in each tick.

	This is twice the walk, so a child crosses a whole level in a few seconds. The
	collision steps stay at most 0.2 block long, so a fast flight cannot pass through
	a wall.
**/
private inline final FLY_SPEED:Float = 8.0;

/** Speed of a flying body up and down; slower than level flight, so it is easy to stop at a height. */
private inline final FLY_VERTICAL_SPEED:Float = 5.0;

private inline final GRAVITY:Float = -18.0;
inline final JUMP_SPEED:Float = 6.5;
private inline final MAX_SUBSTEP:Float = 0.20;

/** Distance in blocks at which a swimmer touches the edge that stops the push. */
private inline final CLIMB_REACH:Float = 0.35;

private inline final EPSILON:Float = 0.0001;

/**
	Try one ordinary block-height step while another movement owner supplies speed.

	Water movement uses this only after horizontal collision blocks a held-rise
	request. The candidate must have clear body space both directly above and
	after the requested horizontal advance, so it cannot pass through a wall or
	ceiling. Returning the original body means no safe one-block exit existed.
**/
function tryStepUp(cells:WorldView, original:CharacterBody, velocityX:Float, velocityZ:Float):CharacterBody {
	final raisedY = floorToInt(original.y) + 1.0 + EPSILON;
	if (raisedY - original.y > 1.0 + EPSILON || overlaps(cells, original.x, raisedY, original.z))
		return original;
	final raised:CharacterBody = {
		x: original.x,
		y: raisedY,
		z: original.z,
		velocityX: original.velocityX,
		velocityY: 0.0,
		velocityZ: original.velocityZ,
		grounded: false
	};
	final advanced = resolveVelocity(cells, raised, velocityX, 0.0, velocityZ);
	return advanced.x != original.x || advanced.z != original.z ? advanced : original;
}

/** Try one block-height step against terrain and runtime-authored solid boxes. */
function tryStepUpWithCollisions(cells:WorldView, collisions:Array<DynamicCollisionBox>, original:CharacterBody, velocityX:Float, velocityZ:Float,
		skyHeight:Int = 0):CharacterBody {
	final raisedY = floorToInt(original.y) + 1.0 + EPSILON;
	if (raisedY - original.y > 1.0 + EPSILON || overlapsWithCollisions(cells, collisions, original.x, raisedY, original.z, skyHeight))
		return original;
	final raised:CharacterBody = {
		x: original.x,
		y: raisedY,
		z: original.z,
		velocityX: original.velocityX,
		velocityY: 0.0,
		velocityZ: original.velocityZ,
		grounded: false
	};
	final advanced = resolveVelocityWithCollisions(cells, collisions, raised, velocityX, 0.0, velocityZ, skyHeight);
	return advanced.x != original.x || advanced.z != original.z ? advanced : original;
}

/**
	Tell whether a swimmer can climb onto the edge in front, with its top at `ledgeY`.

	The body must fit all the way up, must fit on the edge, and must find ground
	there. A ceiling, a higher wall, or a narrow gap therefore stops the climb. `pushX`
	and `pushZ` are the directions that the player pushes. In a corner one free
	direction is enough. The function only answers; `Aquatics` owns the speed.
**/
function canClimbOut(cells:WorldView, state:CharacterBody, ledgeY:Float, pushX:Float, pushZ:Float):Bool {
	if (ledgeY <= state.y)
		return false;
	var height = state.y;
	while (height < ledgeY) {
		if (overlaps(cells, state.x, height, state.z))
			return false;
		height += HEIGHT * 0.5;
	}
	if (overlaps(cells, state.x, ledgeY, state.z))
		return false;
	final sideX = pushX > 0.0 ? CLIMB_REACH : pushX < 0.0 ? -CLIMB_REACH : 0.0;
	final sideZ = pushZ > 0.0 ? CLIMB_REACH : pushZ < 0.0 ? -CLIMB_REACH : 0.0;
	final overX = sideX != 0.0
		&& !overlaps(cells, state.x + sideX, ledgeY, state.z)
		&& overlaps(cells, state.x + sideX, ledgeY - 0.02, state.z);
	return overX
		|| (sideZ != 0.0
			&& !overlaps(cells, state.x, ledgeY, state.z + sideZ)
			&& overlaps(cells, state.x, ledgeY - 0.02, state.z + sideZ));
}

/** Answer `canClimbOut` against terrain and runtime-authored solid boxes. */
function canClimbOutWithCollisions(cells:WorldView, collisions:Array<DynamicCollisionBox>, state:CharacterBody, ledgeY:Float, pushX:Float, pushZ:Float,
		skyHeight:Int = 0):Bool {
	if (ledgeY <= state.y)
		return false;
	var height = state.y;
	while (height < ledgeY) {
		if (overlapsWithCollisions(cells, collisions, state.x, height, state.z, skyHeight))
			return false;
		height += HEIGHT * 0.5;
	}
	if (overlapsWithCollisions(cells, collisions, state.x, ledgeY, state.z, skyHeight))
		return false;
	final sideX = pushX > 0.0 ? CLIMB_REACH : pushX < 0.0 ? -CLIMB_REACH : 0.0;
	final sideZ = pushZ > 0.0 ? CLIMB_REACH : pushZ < 0.0 ? -CLIMB_REACH : 0.0;
	final overX = sideX != 0.0
		&& !overlapsWithCollisions(cells, collisions, state.x + sideX, ledgeY, state.z, skyHeight)
		&& overlapsWithCollisions(cells, collisions, state.x + sideX, ledgeY - 0.02, state.z, skyHeight);
	return overX
		|| (sideZ != 0.0
			&& !overlapsWithCollisions(cells, collisions, state.x, ledgeY, state.z + sideZ, skyHeight)
			&& overlapsWithCollisions(cells, collisions, state.x, ledgeY - 0.02, state.z + sideZ, skyHeight));
}

/** Create one stationary character body at a feet-center position. */
function body(x:Float, y:Float, z:Float):CharacterBody {
	return {
		x: x,
		y: y,
		z: z,
		velocityX: 0.0,
		velocityY: 0.0,
		velocityZ: 0.0,
		grounded: false
	};
}

/** Create ordinary land input for one fixed simulation tick. */
function input(moveX:Float, moveZ:Float, jump:Bool, run:Bool = false):StepInput {
	return {
		moveX: moveX,
		moveZ: moveZ,
		jump: jump,
		run: run
	};
}

/** Return the exact world-space box occupied by one character body. */
function collisionBox(state:CharacterBody):DynamicCollisionBox {
	return {
		minimumX: state.x - HALF_WIDTH,
		maximumX: state.x + HALF_WIDTH,
		minimumY: state.y,
		maximumY: state.y + HEIGHT,
		minimumZ: state.z - HALF_WIDTH,
		maximumZ: state.z + HALF_WIDTH
	};
}

/** True when placing one unit block at `coord` cannot overlap the body. */
function canPlaceAt(state:CharacterBody, coord:BlockCoord):Bool {
	final bodyMinimumX = state.x - HALF_WIDTH;
	final bodyMaximumX = state.x + HALF_WIDTH;
	final bodyMinimumY = state.y;
	final bodyMaximumY = state.y + HEIGHT;
	final bodyMinimumZ = state.z - HALF_WIDTH;
	final bodyMaximumZ = state.z + HALF_WIDTH;
	var separated = false;
	if (bodyMaximumX <= coord.x)
		separated = true;
	if (bodyMinimumX >= coord.x + 1)
		separated = true;
	if (bodyMaximumY <= coord.y)
		separated = true;
	if (bodyMinimumY >= coord.y + 1)
		separated = true;
	if (bodyMaximumZ <= coord.z)
		separated = true;
	if (bodyMinimumZ >= coord.z + 1)
		separated = true;
	return separated;
}

/** Lift an invalid spawn by whole blocks until its AABB is free. */
function recoverSpawn(cells:WorldView, state:CharacterBody):CharacterBody {
	var recoveredY = state.y;
	var attempts = 0;
	while (overlaps(cells, state.x, recoveredY, state.z) && attempts < World.HEIGHT) {
		recoveredY += 1.0;
		attempts++;
	}
	return {
		x: state.x,
		y: recoveredY,
		z: state.z,
		velocityX: state.velocityX,
		velocityY: 0.0,
		velocityZ: state.velocityZ,
		grounded: false
	};
}

/**
	True when the head of this body is above the top layer of the level.

	Without a free sky, such a body counts as stuck in a wall. The limit is therefore
	exactly the one of the collision test, so no height exists between the two answers.
**/
function reachesAboveLevel(state:CharacterBody):Bool
	return state.y + HEIGHT - EPSILON >= World.HEIGHT;

/** True when a body of the shared size touches no terrain and no solid box here. */
function fits(cells:WorldView, collisions:Array<DynamicCollisionBox>, state:CharacterBody):Bool
	return !overlapsWithCollisions(cells, collisions, state.x, state.y, state.z);

/**
	Return the top of the first solid thing below a body, or its own feet level.

	Terrain counts, and so does every authored object that is solid now, such as a
	boulder, a closed door, or a lowered bridge. The search uses the whole width of
	the body, as walking does, so a body at the edge of a block still stands on that
	block. Water does not stop the search. The bottom of the world counts as solid,
	which gives every body an answer. A search that starts above the level needs the
	free sky as `skyHeight`; without it the body itself counts as standing up there.
**/
function groundBelow(cells:WorldView, collisions:Array<DynamicCollisionBox>, state:CharacterBody, skyHeight:Int = 0):Float {
	var blockY = floorToInt(state.y + EPSILON);
	while (!overlaps(cells, state.x, blockY - 1, state.z, skyHeight))
		blockY--;
	var ground:Float = blockY;
	for (box in collisions)
		if (box.maximumY > ground && box.maximumY <= state.y + EPSILON && state.x + HALF_WIDTH > box.minimumX && state.x - HALF_WIDTH < box.maximumX
			&& state.z + HALF_WIDTH > box.minimumZ && state.z - HALF_WIDTH < box.maximumZ)
			ground = box.maximumY;
	return ground;
}

/**
	Choose the level speed of one dry tick: running changes how fast, never where.

	Only a body that stands on the ground at the start of the tick can run. The tick
	that jumps and every tick in the air use the walking speed. A jump from one place
	therefore always covers the same distance, with or without the run wish, so no
	bridge or gap puzzle becomes easier. A longer running jump is a plausible other
	rule, but then every level needs a new check of its gaps.

	The rule keeps no state: when the wish ends, the next tick walks again.
**/
private function levelSpeed(state:CharacterBody, command:StepInput):Float
	return usesRunSpeed(state, command) ? RUN_SPEED : WALK_SPEED;

/** The one test that separates a running tick from a walking one; `levelSpeed` explains it. */
inline function usesRunSpeed(state:CharacterBody, command:StepInput):Bool
	return command.run && state.grounded && !command.jump;

/** Advance exactly one 50 ms simulation tick. */
function step(cells:WorldView, original:CharacterBody, command:StepInput):CharacterBody {
	var state = original;
	if (overlaps(cells, original.x, original.y, original.z))
		state = recoverSpawn(cells, original);
	final speed = levelSpeed(state, command);
	final velocityX = command.moveX * speed;
	final velocityZ = command.moveZ * speed;
	final velocityY = command.jump && state.grounded ? JUMP_SPEED : state.velocityY + GRAVITY * FIXED_SECONDS;
	return resolveVelocity(cells, state, velocityX, velocityY, velocityZ);
}

/** Advance one tick against terrain and runtime-authored solid boxes. */
function stepWithCollisions(cells:WorldView, collisions:Array<DynamicCollisionBox>, original:CharacterBody, command:StepInput,
		skyHeight:Int = 0):CharacterBody {
	var state = original;
	if (overlapsWithCollisions(cells, collisions, original.x, original.y, original.z, skyHeight))
		state = recoverSpawnWithCollisions(cells, collisions, original, skyHeight);
	final speed = levelSpeed(state, command);
	final velocityX = command.moveX * speed;
	final velocityZ = command.moveZ * speed;
	final velocityY = command.jump && state.grounded ? JUMP_SPEED : state.velocityY + GRAVITY * FIXED_SECONDS;
	return resolveVelocityWithCollisions(cells, collisions, state, velocityX, velocityY, velocityZ, skyHeight);
}

/**
	Advance one tick of flight against terrain and runtime-authored solid boxes.

	There is no gravity and no drift: the speed comes only from the wishes of this
	tick, so a body without a wish stands still in the air. Rising and sinking at once
	cancel out. Blocks, closed doors, and the border of the level stay solid.

	The returned vertical velocity is always zero. When the flight ends, the next tick
	therefore starts an ordinary fall and does not throw the body upward. The level
	velocity stays, so a flight that ends under water glides on for about one block.
**/
function flyWithCollisions(cells:WorldView, collisions:Array<DynamicCollisionBox>, original:CharacterBody, moveX:Float, moveZ:Float, rise:Bool, sink:Bool,
		skyHeight:Int = 0):CharacterBody {
	var state = original;
	if (overlapsWithCollisions(cells, collisions, original.x, original.y, original.z, skyHeight))
		state = recoverSpawnWithCollisions(cells, collisions, original, skyHeight);
	final velocityY = rise == sink ? 0.0 : rise ? FLY_VERTICAL_SPEED : -FLY_VERTICAL_SPEED;
	final moved = resolveVelocityWithCollisions(cells, collisions, state, moveX * FLY_SPEED, velocityY, moveZ * FLY_SPEED, skyHeight);
	return {
		x: moved.x,
		y: moved.y,
		z: moved.z,
		velocityX: moved.velocityX,
		velocityY: 0.0,
		velocityZ: moved.velocityZ,
		grounded: moved.grounded
	};
}

/**
	Resolve an already-computed velocity through the shared character collision box.

	The caller owns forces such as gravity, buoyancy, and drag. This function
	owns only collision and contact response, so new movement media reuse one
	wall/floor/ceiling implementation instead of copying it.
**/
function resolveVelocity(cells:WorldView, state:CharacterBody, velocityX:Float, requestedVelocityY:Float, velocityZ:Float):CharacterBody {
	var velocityY = requestedVelocityY;
	final movedX = moveAxis(cells, state.x, state.y, state.z, velocityX * FIXED_SECONDS, 0);
	final movedZ = moveAxis(cells, movedX.x, movedX.y, movedX.z, velocityZ * FIXED_SECONDS, 2);
	final movedY = moveAxis(cells, movedZ.x, movedZ.y, movedZ.z, velocityY * FIXED_SECONDS, 1);
	var grounded = movedY.blocked && velocityY <= 0.0;
	if (movedY.blocked)
		velocityY = 0.0;
	if (!grounded)
		grounded = overlaps(cells, movedY.x, movedY.y - 0.02, movedY.z);
	var finalVelocityX = velocityX;
	if (movedX.blocked)
		finalVelocityX = 0.0;
	var finalVelocityZ = velocityZ;
	if (movedZ.blocked)
		finalVelocityZ = 0.0;

	return {
		x: movedY.x,
		y: movedY.y,
		z: movedY.z,
		velocityX: finalVelocityX,
		velocityY: velocityY,
		velocityZ: finalVelocityZ,
		grounded: grounded
	};
}

/** Resolve velocity against terrain and runtime-authored solid boxes. */
function resolveVelocityWithCollisions(cells:WorldView, collisions:Array<DynamicCollisionBox>, state:CharacterBody, velocityX:Float, requestedVelocityY:Float,
		velocityZ:Float, skyHeight:Int = 0):CharacterBody {
	var velocityY = requestedVelocityY;
	final movedX = moveAxisWithCollisions(cells, collisions, state.x, state.y, state.z, velocityX * FIXED_SECONDS, 0, skyHeight);
	final movedZ = moveAxisWithCollisions(cells, collisions, movedX.x, movedX.y, movedX.z, velocityZ * FIXED_SECONDS, 2, skyHeight);
	final movedY = moveAxisWithCollisions(cells, collisions, movedZ.x, movedZ.y, movedZ.z, velocityY * FIXED_SECONDS, 1, skyHeight);
	var grounded = movedY.blocked && velocityY <= 0.0;
	if (movedY.blocked)
		velocityY = 0.0;
	if (!grounded)
		grounded = overlapsWithCollisions(cells, collisions, movedY.x, movedY.y - 0.02, movedY.z, skyHeight);
	var finalVelocityX = velocityX;
	if (movedX.blocked)
		finalVelocityX = 0.0;
	var finalVelocityZ = velocityZ;
	if (movedZ.blocked)
		finalVelocityZ = 0.0;

	return {
		x: movedY.x,
		y: movedY.y,
		z: movedY.z,
		velocityX: finalVelocityX,
		velocityY: velocityY,
		velocityZ: finalVelocityZ,
		grounded: grounded
	};
}

private function moveAxisWithCollisions(cells:WorldView, collisions:Array<DynamicCollisionBox>, x:Float, y:Float, z:Float, delta:Float, axis:Int,
		skyHeight:Int = 0):AxisMove {
	final magnitude = abs(delta);
	if (magnitude == 0.0)
		return {
			x: x,
			y: y,
			z: z,
			blocked: false
		};
	var count = Std.int(magnitude / MAX_SUBSTEP);
	if (count * MAX_SUBSTEP < magnitude)
		count++;
	if (count < 1)
		count = 1;
	final increment = delta / count;
	var currentX = x;
	var currentY = y;
	var currentZ = z;
	var blocked = false;
	var stepIndex = 0;
	while (stepIndex < count) {
		final candidateX = axis == 0 ? currentX + increment : currentX;
		final candidateY = axis == 1 ? currentY + increment : currentY;
		final candidateZ = axis == 2 ? currentZ + increment : currentZ;
		if (overlapsWithCollisions(cells, collisions, candidateX, candidateY, candidateZ, skyHeight)) {
			blocked = true;
			break;
		}
		currentX = candidateX;
		currentY = candidateY;
		currentZ = candidateZ;
		stepIndex++;
	}
	return {
		x: currentX,
		y: currentY,
		z: currentZ,
		blocked: blocked
	};
}

private function moveAxis(cells:WorldView, x:Float, y:Float, z:Float, delta:Float, axis:Int):AxisMove {
	final magnitude = abs(delta);
	if (magnitude == 0.0)
		return {
			x: x,
			y: y,
			z: z,
			blocked: false
		};
	var count = Std.int(magnitude / MAX_SUBSTEP);
	if (count * MAX_SUBSTEP < magnitude)
		count++;
	if (count < 1)
		count = 1;
	final increment = delta / count;
	var currentX = x;
	var currentY = y;
	var currentZ = z;
	var blocked = false;
	var stepIndex = 0;
	while (stepIndex < count) {
		final candidateX = axis == 0 ? currentX + increment : currentX;
		final candidateY = axis == 1 ? currentY + increment : currentY;
		final candidateZ = axis == 2 ? currentZ + increment : currentZ;
		if (overlaps(cells, candidateX, candidateY, candidateZ)) {
			blocked = true;
			break;
		}
		currentX = candidateX;
		currentY = candidateY;
		currentZ = candidateZ;
		stepIndex++;
	}
	return {
		x: currentX,
		y: currentY,
		z: currentZ,
		blocked: blocked
	};
}

private function overlaps(cells:WorldView, x:Float, y:Float, z:Float, skyHeight:Int = 0):Bool {
	final minimumX = floorToInt(x - HALF_WIDTH + EPSILON);
	final maximumX = floorToInt(x + HALF_WIDTH - EPSILON);
	final minimumY = floorToInt(y + EPSILON);
	final maximumY = floorToInt(y + HEIGHT - EPSILON);
	final minimumZ = floorToInt(z - HALF_WIDTH + EPSILON);
	final maximumZ = floorToInt(z + HALF_WIDTH - EPSILON);
	var blockY = minimumY;
	while (blockY <= maximumY) {
		var blockZ = minimumZ;
		while (blockZ <= maximumZ) {
			var blockX = minimumX;
			while (blockX <= maximumX) {
				final coord = World.coord(blockX, blockY, blockZ);
				if (!World.hasRoom(coord, skyHeight) || World.isSolid(queryWorld(cells, coord)))
					return true;
				blockX++;
			}
			blockZ++;
		}
		blockY++;
	}
	return false;
}

private function overlapsWithCollisions(cells:WorldView, collisions:Array<DynamicCollisionBox>, x:Float, y:Float, z:Float, skyHeight:Int = 0):Bool {
	if (overlaps(cells, x, y, z, skyHeight))
		return true;
	final bodyMinimumX = x - HALF_WIDTH;
	final bodyMaximumX = x + HALF_WIDTH;
	final bodyMinimumY = y;
	final bodyMaximumY = y + HEIGHT;
	final bodyMinimumZ = z - HALF_WIDTH;
	final bodyMaximumZ = z + HALF_WIDTH;
	for (box in collisions)
		if (bodyMaximumX > box.minimumX && bodyMinimumX < box.maximumX && bodyMaximumY > box.minimumY && bodyMinimumY < box.maximumY
			&& bodyMaximumZ > box.minimumZ && bodyMinimumZ < box.maximumZ)
			return true;
	return false;
}

/** Lift an invalid body until terrain and dynamic boxes both leave it clear. */
function recoverSpawnWithCollisions(cells:WorldView, collisions:Array<DynamicCollisionBox>, state:CharacterBody, skyHeight:Int = 0):CharacterBody {
	var recoveredY = state.y;
	var attempts = 0;
	while (overlapsWithCollisions(cells, collisions, state.x, recoveredY, state.z, skyHeight) && attempts < World.HEIGHT) {
		recoveredY += 1.0;
		attempts++;
	}
	return {
		x: state.x,
		y: recoveredY,
		z: state.z,
		velocityX: state.velocityX,
		velocityY: 0.0,
		velocityZ: state.velocityZ,
		grounded: false
	};
}

private function floorToInt(value:Float):Int {
	final truncated = Std.int(value);
	return value < truncated ? truncated - 1 : truncated;
}

private function abs(value:Float):Float {
	return value < 0.0 ? -value : value;
}
