package caxecraft.qa;

import caxecraft.app.FlightControl;
import caxecraft.app.FlightControl.playerMovementPolicy;
import caxecraft.app.GameMode;
import caxecraft.domain.Aquatics.input as aquaticInput;
import caxecraft.domain.BlockKind;
import caxecraft.domain.Character.flyWithCollisions as flyCharacter;
import caxecraft.domain.Character.ranOnDryGround;
import caxecraft.domain.Character.start as startCharacter;
import caxecraft.domain.CharacterDamagePolicy;
import caxecraft.domain.CharacterMovementPolicy;
import caxecraft.domain.CharacterPhysics.body as createBody;
import caxecraft.domain.CharacterPhysics.flyWithCollisions;
import caxecraft.domain.EntityId;
import caxecraft.domain.GameSession;
import caxecraft.domain.World;
import caxecraft.gameplay.Inventory;
import caxecraft.qa.FocusedContentFixture.standardAquaticProfile;

/**
	Tests for flight in Creative: speeds, solid things, water, landing, and permission.

	They run through `GameSession`, because the session decides who may fly. The level is
	a flat floor whose top is at height 5, with one wall, one roof, and one deep pool.
	`GameSessionProbe` calls this module, so the tests run on Eval and as native C.
**/
/** Height on which a standing player rests. */
private inline final FLOOR:Float = 5.0;

private inline final TOLERANCE:Float = 0.0001;

/** Return zero, or the stable number of the first broken flight rule. */
function checkFlight():Int {
	final permission = checkPermission();
	if (permission != 0)
		return permission;
	final speeds = checkSpeeds();
	if (speeds != 0)
		return speeds;
	final solids = checkSolids();
	if (solids != 0)
		return solids;
	final water = checkWater();
	if (water != 0)
		return water;
	final end = checkEnd();
	return end != 0 ? end : checkControls();
}

/** Only a living, bound player in a session that allows flight can fly. */
private function checkPermission():Int {
	final unbound = new GameSession();
	unbound.setPlayerMovement(CharacterMovementPolicy.MayFly);
	if (unbound.togglePlayerFlight())
		return 100;

	// The Adventure: the wish is refused, and the player moves exactly as without it.
	final asking = openLevel(8.5, FLOOR, 8.5);
	final quiet = openLevel(8.5, FLOOR, 8.5);
	for (frame in 0...40) {
		if (asking.togglePlayerFlight() || asking.playerIsFlying())
			return 101;
		final jump = frame % 9 == 0;
		move(asking, 0.5, 0.0, jump, false);
		move(quiet, 0.5, 0.0, jump, false);
		final left = asking.readLocalPlayer().body;
		final right = quiet.readLocalPlayer().body;
		if (left.x != right.x || left.y != right.y || left.velocityY != right.velocityY)
			return 102;
	}

	// Taking the permission away ends a flight at once.
	final session = openLevel(8.5, 9.0, 8.5);
	session.setPlayerMovement(CharacterMovementPolicy.MayFly);
	if (session.playerIsFlying() || !session.togglePlayerFlight() || !session.playerIsFlying())
		return 103;
	session.setPlayerMovement(CharacterMovementPolicy.GroundOnly);
	if (session.playerIsFlying() || session.togglePlayerFlight())
		return 104;

	// A defeated player cannot start. Coming back to life never starts in the air.
	final hurt = openLevel(8.5, FLOOR, 8.5);
	hurt.setPlayerMovement(CharacterMovementPolicy.MayFly);
	hurt.togglePlayerFlight();
	hurt.reviveLocalPlayerAt(createBody(8.5, FLOOR, 8.5));
	if (hurt.playerIsFlying())
		return 105;
	hurt.restoreLocalPlayerHealth(1);
	for (frame in 0...200)
		hurt.receiveLocalPlayerAttack();
	if (hurt.readLocalPlayer().vitals.health != 0 || hurt.togglePlayerFlight())
		return 106;

	// Defeat ends a flight, and new health does not start it again.
	final beaten = flyingLevel(8.5, 9.0, 8.5);
	beaten.restoreLocalPlayerHealth(1);
	if (!beaten.playerIsFlying())
		return 150;
	beaten.receiveLocalPlayerAttack();
	if (beaten.playerIsFlying())
		return 151;
	beaten.restoreLocalPlayerHealth(6);
	if (beaten.playerIsFlying())
		return 152;
	final lying = beaten.readLocalPlayer();
	final still = flyCharacter(beaten.worldView(), [], {
		id: lying.id,
		body: lying.body,
		aquatic: lying.aquatic,
		aquaticProfile: lying.aquaticProfile,
		vitals: {health: 0, safeTicks: 0}
	}, aquaticInput(1.0, 0.0, true, false), CharacterDamagePolicy.Survival);
	if (still.character.body.x != lying.body.x || still.character.body.y != lying.body.y)
		return 153;

	// An application may repeat the same policy in every frame.
	final repeated = flyingLevel(8.5, 9.0, 8.5);
	repeated.setPlayerMovement(CharacterMovementPolicy.MayFly);
	if (!repeated.playerIsFlying())
		return 154;

	// Another character beside a flying player keeps its weight.
	final pair = flyingLevel(8.5, 9.0, 8.5);
	final other = EntityId.fromValidatedStorageCode(2);
	if (!pair.addCharacter(startCharacter(other, createBody(20.5, 9.0, 8.5), standardAquaticProfile(), 6)))
		return 107;
	final fallen = pair.stepCharacter(other, aquaticInput(0.0, 0.0, false, false), CharacterDamagePolicy.Invulnerable);
	if (!fallen.resolved || fallen.character.body.y >= 9.0)
		return 108;

	// The defeat of another character does not drop the player.
	final defeat = pair.damageCharacter({target: other, amount: 6, cause: Environment});
	if (!defeat.defeated || !pair.playerIsFlying())
		return 155;

	// A new player in the same session starts on foot and may still fly.
	final next = startCharacter(EntityId.fromValidatedStorageCode(3), createBody(12.5, 9.0, 8.5), standardAquaticProfile(), 6);
	return pair.bindLocalPlayer(next) && !pair.playerIsFlying() && pair.togglePlayerFlight() ? 0 : 109;
}

/** Eight blocks per second level, five up and down, and a full stop without a wish. */
private function checkSpeeds():Int {
	final session = flyingLevel(8.5, 8.0, 8.5);
	move(session, 1.0, 0.0, false, false);
	if (!at(session, 8.9, 8.0, 8.5))
		return 110;
	move(session, 0.0, -1.0, false, false);
	if (!at(session, 8.9, 8.0, 8.1))
		return 111;
	move(session, 0.0, 0.0, true, false);
	if (!at(session, 8.9, 8.25, 8.1))
		return 112;
	move(session, 0.0, 0.0, false, true);
	if (!at(session, 8.9, 8.0, 8.1))
		return 113;
	for (frame in 0...20)
		move(session, 0.0, 0.0, false, false);
	if (!at(session, 8.9, 8.0, 8.1))
		return 114;
	for (frame in 0...20)
		move(session, 0.0, 0.0, true, true);
	if (!at(session, 8.9, 8.0, 8.1) || !session.playerIsFlying())
		return 115;
	return 0;
}

/** Terrain, authored solid boxes, the roof, and the border of the level stop a flight. */
private function checkSolids():Int {
	// The wall stands at x 30; the body is 0.3 wide on each side.
	final wall = flyingLevel(26.5, 7.0, 8.5);
	for (frame in 0...40)
		move(wall, 1.0, 0.0, false, false);
	final beside = wall.readLocalPlayer().body.x;
	if (beside > 29.7 + TOLERANCE || beside < 29.4 || !wall.playerIsFlying())
		return 120;

	// The roof lies at height 10; the body is 1.8 high. Touching it does not end the flight.
	final roof = flyingLevel(40.5, 6.0, 8.5);
	for (frame in 0...40)
		move(roof, 0.0, 0.0, true, false);
	final below = roof.readLocalPlayer().body.y;
	if (below > 8.2 + TOLERANCE || below < 7.9 || !roof.playerIsFlying())
		return 121;

	// A block that appears inside the body lifts it out, as it does on the ground.
	final buried = flyingLevel(8.5, 7.0, 8.5);
	buried.replaceTerrainDuringLoad(World.coord(8, 7, 8), Grass);
	move(buried, 0.0, 0.0, false, false);
	if (!at(buried, 8.5, 8.0, 8.5))
		return 124;

	// Today the sky ends with the highest layer of the level.
	final sky = flyingLevel(8.5, 8.0, 8.5);
	for (frame in 0...80)
		move(sky, -1.0, -1.0, true, false);
	final corner = sky.readLocalPlayer().body;
	if (corner.y + 1.8 > World.HEIGHT + TOLERANCE || corner.x < 0.3 - TOLERANCE || corner.z < 0.3 - TOLERANCE)
		return 122;

	// A closed door is an authored box, not terrain.
	final cells = new GameSession();
	cells.resetEmptyWorld();
	var body = createBody(8.5, 8.0, 8.5);
	for (frame in 0...20)
		body = flyWithCollisions(cells.worldView(), [
			{
				minimumX: 12.0,
				maximumX: 12.5,
				minimumY: 7.0,
				maximumY: 11.0,
				minimumZ: 7.0,
				maximumZ: 10.0
			}
		], body, 1.0, 0.0, false, false);
	return body.x <= 11.7 + TOLERANCE && body.x > 11.4 ? 0 : 123;
}

/** Water does not slow a flight, and it takes no breath and no health. */
private function checkWater():Int {
	final session = flyingLevel(50.5, 2.0, 8.5);
	move(session, 0.0, 0.0, false, false);
	if (!session.readLocalPlayer().aquatic.headSubmerged)
		return 130;
	move(session, 0.0, 1.0, false, false);
	if (!at(session, 50.5, 2.0, 8.9))
		return 131;
	final full = standardAquaticProfile().maximumBreathTicks;
	for (frame in 0...(full + 200))
		if (session.tick({
			intent: aquaticInput(0.0, 0.0, false, false),
			damagePolicy: CharacterDamagePolicy.Survival,
			waterUpdateBudget: 0,
			inventory: Inventory.empty()
		}).drowningDamage != 0)
			return 132;
	final player = session.readLocalPlayer();
	if (player.vitals.health != 6 || player.aquatic.breathTicks != full)
		return 133;
	// The time of safety after a hit runs on during a flight.
	session.receiveLocalPlayerAttack();
	final safe = session.readLocalPlayer().vitals.safeTicks;
	session.tick({
		intent: aquaticInput(0.0, 0.0, false, false),
		damagePolicy: CharacterDamagePolicy.Survival,
		waterUpdateBudget: 0,
		inventory: Inventory.empty()
	});
	if (safe == 0 || session.readLocalPlayer().vitals.safeTicks != safe - 1)
		return 135;
	// After the flight the player swims: Jump lifts him, but far slower than a flight.
	session.togglePlayerFlight();
	final from = player.body.y;
	move(session, 0.0, 0.0, true, false);
	final risen = session.readLocalPlayer().body.y - from;
	return risen > -0.1 && risen < 0.24 ? 0 : 134;
}

/** Sinking to the ground ends a flight; a fall from a great height does no harm. */
private function checkEnd():Int {
	final landing = flyingLevel(8.5, 6.5, 8.5);
	var ticks = 0;
	while (landing.playerIsFlying() && ticks < 40) {
		move(landing, 0.0, 0.0, false, true);
		ticks++;
	}
	// 1.5 blocks take six ticks of 0.25 block; the tick that meets the floor ends the flight.
	if (landing.playerIsFlying() || ticks < 6 || ticks > 7 || !landing.readLocalPlayer().body.grounded)
		return 140;

	// Flying over the ground without the wish to sink is still a flight.
	final low = flyingLevel(8.5, FLOOR, 8.5);
	move(low, 1.0, 0.0, false, false);
	if (!low.playerIsFlying())
		return 141;
	// Jump and Sink together mean neither, also at the ground.
	move(low, 0.0, 0.0, true, true);
	if (!low.playerIsFlying())
		return 146;

	// The end of a rising flight must not throw the player upward.
	final session = flyingLevel(8.5, 6.0, 8.5);
	for (frame in 0...30)
		move(session, 0.0, 0.0, true, false);
	final top = session.readLocalPlayer().body.y;
	if (top < 13.0 || session.togglePlayerFlight())
		return 142;
	ticks = 0;
	while (!session.readLocalPlayer().body.grounded && ticks < 100) {
		move(session, 0.0, 0.0, false, false);
		if (session.readLocalPlayer().body.y > top)
			return 143;
		ticks++;
	}
	final landed = session.readLocalPlayer();
	if (!landed.body.grounded || landed.body.y < FLOOR - TOLERANCE || landed.body.y > FLOOR + 0.25)
		return 144;
	return landed.vitals.health == 6 ? 0 : 145;
}

/** Commit one tick in the way that Creative does. */
private function move(session:GameSession, moveX:Float, moveZ:Float, rise:Bool, sink:Bool):Void {
	session.tick({
		intent: aquaticInput(moveX, moveZ, rise, sink, sink),
		damagePolicy: CharacterDamagePolicy.Invulnerable,
		waterUpdateBudget: 0,
		inventory: Inventory.empty()
	});
}

/**
	The controls of the player: the wish, the held button for down, and the permission.

	One frame has one tick here, except where a test says something else.
**/
private function checkControls():Int {
	// Only Creative, outside Test Play, and with input that may fly.
	if (playerMovementPolicy(GameMode.Creative, false, true) != CharacterMovementPolicy.MayFly
		|| playerMovementPolicy(GameMode.Adventure, false, true) != CharacterMovementPolicy.GroundOnly
		|| playerMovementPolicy(GameMode.Creative, true, true) != CharacterMovementPolicy.GroundOnly
		|| playerMovementPolicy(GameMode.Creative, false, false) != CharacterMovementPolicy.GroundOnly)
		return 160;

	// The button starts and ends a flight.
	final button = new FlightControl();
	final first = openLevel(8.5, 9.0, 8.5);
	play(button, first, FLY);
	if (!first.playerIsFlying())
		return 161;
	play(button, first, NOTHING);
	if (!first.playerIsFlying())
		return 162;
	play(button, first, FLY);
	if (first.playerIsFlying())
		return 163;

	// Two presses of Jump do the same when at most eight ticks lie between them.
	if (!fliesAfterTwoJumps(1) || !fliesAfterTwoJumps(8) || fliesAfterTwoJumps(9))
		return 164;
	// A third quick press begins a new pair, so three presses are not two wishes.
	final three = new FlightControl();
	final tapped = openLevel(8.5, FLOOR, 8.5);
	for (press in 0...3)
		play(three, tapped, JUMP);
	if (!tapped.playerIsFlying())
		return 165;
	play(three, tapped, JUMP);
	if (tapped.playerIsFlying())
		return 166;
	// Many drawn frames without a tick count as no time, also on a fast computer.
	final fast = new FlightControl();
	final drawn = openLevel(8.5, FLOOR, 8.5);
	fast.noteInput(false, true, false);
	for (frame in 0...30)
		fast.noteInput(false, false, false);
	fast.noteInput(false, true, false);
	play(fast, drawn, NOTHING);
	if (!drawn.playerIsFlying())
		return 167;

	// A pause or a talk between two presses forgets the first, and also an unanswered wish.
	final paused = new FlightControl();
	final waiting = openLevel(8.5, FLOOR, 8.5);
	play(paused, waiting, JUMP);
	paused.forgetInput();
	play(paused, waiting, JUMP);
	if (waiting.playerIsFlying())
		return 168;
	paused.noteInput(true, false, false);
	paused.forgetInput();
	play(paused, waiting, NOTHING);
	if (waiting.playerIsFlying())
		return 169;

	// A refused wish is gone. It must not start a flight when the permission comes later.
	final refused = new FlightControl();
	final story = openLevel(8.5, FLOOR, 8.5);
	play(refused, story, FLY, CharacterMovementPolicy.GroundOnly);
	play(refused, story, NOTHING);
	if (story.playerIsFlying())
		return 170;

	// Shift that a runner still holds does not sink the new flight. After one release it does.
	final runner = new FlightControl();
	final shift = openLevel(8.5, 9.0, 8.5);
	play(runner, shift, FLY + DOWN);
	for (frame in 0...10)
		play(runner, shift, DOWN);
	if (!shift.playerIsFlying() || !at(shift, 8.5, 9.0, 8.5))
		return 171;
	play(runner, shift, NOTHING);
	play(runner, shift, DOWN);
	if (!at(shift, 8.5, 8.75, 8.5))
		return 172;
	// The next flight asks for a new release.
	play(runner, shift, FLY);
	final fallen = shift.readLocalPlayer().body.y;
	play(runner, shift, FLY + DOWN);
	play(runner, shift, DOWN);
	if (!shift.playerIsFlying() || !near(shift.readLocalPlayer().body.y, fallen))
		return 173;

	// Shift runs on the ground. The boot mark never shows in a flight, however low it is.
	final walker = new FlightControl();
	final ground = openLevel(8.5, FLOOR, 8.5);
	play(walker, ground, NOTHING);
	if (!play(walker, ground, FORWARD + DOWN))
		return 174;
	if (play(walker, ground, FORWARD + DOWN + FLY))
		return 175;
	for (frame in 0...10)
		if (play(walker, ground, FORWARD + DOWN) || !ground.playerIsFlying())
			return 176;
	if (!near(ground.readLocalPlayer().body.y, FLOOR))
		return 177;

	// In flight a held Jump rises. On the ground it does nothing after the jump itself.
	final rising = new FlightControl();
	final up = openLevel(8.5, FLOOR, 8.5);
	play(rising, up, NOTHING);
	play(rising, up, RISE);
	if (!at(up, 8.5, FLOOR, 8.5))
		return 178;
	play(rising, up, FLY + RISE);
	play(rising, up, RISE);
	if (!at(up, 8.5, FLOOR + 0.5, 8.5))
		return 179;

	// A new level is a new session. Nobody arrives in flight, and the player may fly again.
	final arrival = openLevel(8.5, 9.0, 8.5);
	play(rising, arrival, NOTHING);
	if (arrival.playerIsFlying())
		return 180;
	play(rising, arrival, FLY);
	return arrival.playerIsFlying() ? 0 : 181;
}

/** Keys that a test holds or presses in one frame; add them up for several keys. */
private inline final NOTHING:Int = 0;

private inline final FLY:Int = 1;
private inline final JUMP:Int = 2;
private inline final RISE:Int = 4;
private inline final DOWN:Int = 8;
private inline final FORWARD:Int = 16;

/**
	Play one frame with one tick as the application does.

	The held button for down also asks to run, as both Shift keys do. The result says if the
	boot mark would show.
**/
private function play(control:FlightControl, session:GameSession, keys:Int, policy:CharacterMovementPolicy = CharacterMovementPolicy.MayFly):Bool {
	final jump = keys & JUMP != 0;
	final down = keys & DOWN != 0;
	control.noteInput(keys & FLY != 0, jump, down);
	control.prepareTick(session, policy);
	final before = session.readLocalPlayer();
	final intent = control.tickIntent(session.playerIsFlying(), keys & FORWARD != 0 ? 1.0 : 0.0, 0.0, jump, false, keys & RISE != 0, down, down);
	session.tick({
		intent: intent,
		damagePolicy: CharacterDamagePolicy.Invulnerable,
		waterUpdateBudget: 0,
		inventory: Inventory.empty()
	});
	return ranOnDryGround(before, intent, session.readLocalPlayer());
}

/** Press Jump twice with this many ticks from the first press to the second. */
private function fliesAfterTwoJumps(ticks:Int):Bool {
	final control = new FlightControl();
	final session = openLevel(8.5, FLOOR, 8.5);
	play(control, session, JUMP);
	for (tick in 1...ticks)
		play(control, session, NOTHING);
	play(control, session, JUMP);
	return session.playerIsFlying();
}

/** Compare the committed place with an expected one. */
private function at(session:GameSession, x:Float, y:Float, z:Float):Bool {
	final body = session.readLocalPlayer().body;
	return near(body.x, x) && near(body.y, y) && near(body.z, z);
}

private function near(left:Float, right:Float):Bool
	return left - right < TOLERANCE && right - left < TOLERANCE;

/** Open the test level with a player who already flies. */
private function flyingLevel(x:Float, y:Float, z:Float):GameSession {
	final session = openLevel(x, y, z);
	session.setPlayerMovement(CharacterMovementPolicy.MayFly);
	session.togglePlayerFlight();
	return session;
}

/** Build the floor, the wall at x 30, the roof around x 40, and the pool around x 50. */
private function openLevel(x:Float, y:Float, z:Float):GameSession {
	final session = new GameSession();
	session.resetEmptyWorld();
	for (blockZ in 0...World.DEPTH)
		for (blockX in 0...World.WIDTH) {
			final pool = blockX >= 48 && blockX < 54 && blockZ >= 5 && blockZ < 14;
			for (blockY in 0...5)
				if (blockY == 0 || !pool)
					session.replaceTerrainDuringLoad(World.coord(blockX, blockY, blockZ), Grass);
		}
	for (blockY in 5...World.HEIGHT)
		for (blockZ in 0...World.DEPTH)
			session.replaceTerrainDuringLoad(World.coord(30, blockY, blockZ), Grass);
	for (blockX in 38...43)
		for (blockZ in 6...11)
			session.replaceTerrainDuringLoad(World.coord(blockX, 10, blockZ), Grass);
	session.placeInitialWaterVolume(World.coord(48, 1, 5), 6, 4, 9);
	session.bindLocalPlayer(startCharacter(EntityId.fromValidatedStorageCode(1), createBody(x, y, z), standardAquaticProfile(), 6));
	return session;
}
