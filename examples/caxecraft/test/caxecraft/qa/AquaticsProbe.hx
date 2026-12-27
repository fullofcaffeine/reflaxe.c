package caxecraft.qa;

import caxecraft.gameplay.Inventory;
import caxecraft.domain.AquaticProfile;
import caxecraft.domain.AquaticState;
import caxecraft.domain.CaxecraftTrace;
import caxecraft.domain.Character.applyAttack as applyCharacterAttack;
import caxecraft.domain.Character.empty as emptyCharacter;
import caxecraft.domain.Character.isValid as isValidCharacter;
import caxecraft.domain.Character.ranOnDryGround;
import caxecraft.domain.Character.start as startCharacter;
import caxecraft.domain.Character.step as stepCharacter;
import caxecraft.domain.Character;
import caxecraft.domain.CharacterDamagePolicy;
import caxecraft.domain.EntityId;
import caxecraft.domain.EntityStore;
import caxecraft.domain.GameSession;
import caxecraft.domain.Aquatics.canMine;
import caxecraft.domain.Aquatics.classifyMedium;
import caxecraft.domain.Aquatics.adoptProfile;
import caxecraft.domain.Aquatics.hasColdProtection;
import caxecraft.domain.Aquatics.input as aquaticInput;
import caxecraft.domain.Aquatics.observe;
import caxecraft.domain.Aquatics.profile;
import caxecraft.domain.Aquatics.start as startAquatics;
import caxecraft.domain.Aquatics.step as stepAquatics;
import caxecraft.domain.Aquatics.stepWithCollisions as stepAquaticsWithCollisions;
import caxecraft.domain.AquaticMedium;
import caxecraft.domain.PlayerAgent.bind as bindPlayer;
import caxecraft.domain.CharacterPhysics.body as createPlayer;
import caxecraft.domain.CharacterBody;
import caxecraft.domain.CharacterIntent;
import caxecraft.domain.CharacterPhysics.canClimbOutWithCollisions;
import caxecraft.domain.DynamicCollisionBox;
import caxecraft.domain.BlockKind;
import caxecraft.domain.WaterCellCodec.encodeFlow;
import caxecraft.domain.WaterCellCodec.sourceCode;
import caxecraft.domain.WaterSimulation;
import caxecraft.domain.World;
import caxecraft.domain.WorldCells;
import caxecraft.domain.WorldStorage;
import caxecraft.domain.WorldView;
import caxecraft.domain.WorldVolume;
import caxecraft.gameplay.WorldItemPickup.isInRange as itemIsInRange;
#if c
import c.CArray;
import c.UInt8;
#end

/**
	Executable specification for fixed-tick swimming and breath.

	The setup creates shallow and deep source columns directly through the water
	API. Eval and native C then run the same observations, state transitions,
	forces, air loss, recovery, and generic capability checks. The native harness
	only prints the two scalar results; it contains no aquatic rule.
**/
var observed:Int = 0;

/** Native trace value retained while the generated runtime owns managed data. */
var traceObserved:Int = 0;

function main():Void {
	#if c
	observed = selfCheck();
	traceObserved = trace();
	#else
	Sys.println(selfCheck());
	Sys.println(trace());
	#end
}

/** Return zero, or the stable number of the first broken aquatic invariant. */
function selfCheck():Int {
	#if c
	var worldStorage:CArray<UInt8, WorldVolume> = CArray.zero(World.VOLUME);
	var cells:WorldCells = worldStorage.span();
	var view:WorldView = worldStorage.constSpan();
	#else
	var cells:WorldCells = zeroes();
	var view:WorldView = WorldView.borrow(cells);
	#end
	prepare(cells);
	final basic = basicProfile();
	final enhanced = enhancedProfile();

	final dryPlayer = createPlayer(12.5, 1.0, 12.5);
	final dry = observe(view, dryPlayer);
	if (dry.submersion != 0.0 || dry.feetWet || dry.bodyWet || dry.headWet || dry.cameraBlend != 0.0)
		return 1;
	if (classifyMedium(AquaticMedium.Dry, dry) != AquaticMedium.Dry)
		return 2;

	final wadingPlayer = createPlayer(4.5, 1.0, 4.5);
	final wading = observe(view, wadingPlayer);
	if (!near(wading.submersion, 1.0 / 1.8) || !wading.feetWet || !wading.bodyWet || wading.headWet)
		return 3;
	if (classifyMedium(AquaticMedium.Dry, wading) != AquaticMedium.Wading)
		return 4;

	final floatingPlayer = createPlayer(8.5, 1.4, 8.5);
	final floating = observe(view, floatingPlayer);
	if (floating.submersion < 0.80 || floating.headWet || floating.cameraBlend <= 0.0 || floating.cameraBlend >= 1.0)
		return 5;
	if (classifyMedium(AquaticMedium.Wading, floating) != AquaticMedium.Floating)
		return 6;

	final submergedPlayer = createPlayer(8.5, 1.2, 8.5);
	final submerged = observe(view, submergedPlayer);
	if (!near(submerged.submersion, 1.0) || !submerged.headWet || submerged.cameraBlend != 1.0)
		return 7;
	if (classifyMedium(AquaticMedium.Floating, submerged) != AquaticMedium.Submerged)
		return 8;

	final enterFloat = observe(view, createPlayer(8.5, 1.75, 8.5));
	final stayFloat = observe(view, createPlayer(8.5, 1.80, 8.5));
	if (classifyMedium(AquaticMedium.Wading, enterFloat) != AquaticMedium.Floating
		|| classifyMedium(AquaticMedium.Floating, stayFloat) != AquaticMedium.Floating
		|| classifyMedium(AquaticMedium.Wading, stayFloat) != AquaticMedium.Wading)
		return 9;

	final initial = startAquatics(basic);
	final rising = stepAquatics(view, submergedPlayer, initial, aquaticInput(0.0, 0.0, true, false), basic);
	final descending = stepAquatics(view, submergedPlayer, initial, aquaticInput(0.0, 0.0, false, true), basic);
	if (rising.body.velocityY <= 0.0 || descending.body.velocityY >= 0.0 || rising.body.y <= descending.body.y)
		return 10;

	final basicMove = stepAquatics(view, submergedPlayer, initial, aquaticInput(1.0, 0.0, false, false), basic);
	final enhancedMove = stepAquatics(view, submergedPlayer, startAquatics(enhanced), aquaticInput(1.0, 0.0, false, false), enhanced);
	if (enhancedMove.body.velocityX <= basicMove.body.velocityX || enhanced.maximumBreathTicks <= basic.maximumBreathTicks)
		return 11;
	if (canMine(basicMove.aquatic, basic)
		|| !canMine(enhancedMove.aquatic, enhanced)
		|| hasColdProtection(basic)
		|| !hasColdProtection(enhanced))
		return 12;

	setDeepPoolRoof(cells, true);
	var breathStep = stepAquatics(view, submergedPlayer, initial, aquaticInput(0.0, 0.0, false, false), basic);
	var ticks = 1;
	while (ticks < basic.maximumBreathTicks) {
		breathStep = stepAquatics(view, breathStep.body, breathStep.aquatic, aquaticInput(0.0, 0.0, false, false), basic);
		if (breathStep.drowningDamage != 0)
			return 13;
		ticks++;
	}
	if (breathStep.aquatic.breathTicks != 0)
		return 14;
	var drowningTicks = 0;
	var damage = 0;
	while (drowningTicks < basic.drowningIntervalTicks) {
		breathStep = stepAquatics(view, breathStep.body, breathStep.aquatic, aquaticInput(0.0, 0.0, false, false), basic);
		damage += breathStep.drowningDamage;
		drowningTicks++;
	}
	if (damage != 1)
		return 15;

	var recovered = breathStep.aquatic;
	var dryTicks = 0;
	while (dryTicks < 3) {
		final result = stepAquatics(view, dryPlayer, recovered, aquaticInput(0.0, 0.0, false, false), basic);
		recovered = result.aquatic;
		dryTicks++;
	}
	if (recovered.breathTicks != basic.maximumBreathTicks || recovered.medium != AquaticMedium.Dry)
		return 16;
	if (startAquatics(basic).breathTicks != basic.maximumBreathTicks || startAquatics(basic).drowningTicks != basic.drowningIntervalTicks)
		return 17;

	setDeepPoolRoof(cells, false);
	var breach = stepAquatics(view, submergedPlayer, initial, aquaticInput(0.0, 0.0, true, false), basic);
	var breachTicks = 0;
	while (breach.immersion.headWet && breachTicks < 40) {
		breach = stepAquatics(view, breach.body, breach.aquatic, aquaticInput(0.0, 0.0, true, false), basic);
		breachTicks++;
	}
	if (breach.immersion.headWet || breach.body.y <= submergedPlayer.y || breachTicks >= 40)
		return 18;

	// A held rise against a one-block shore must use the same collision box to
	// leave the pool; pure buoyancy intentionally remains too weak to hop walls.
	World.replace(cells, World.coord(6, 1, 8), caxecraft.domain.BlockKind.Stone);
	var shore = stepAquatics(view, createPlayer(7.3, 1.2, 8.5), startAquatics(enhanced), aquaticInput(-1.0, 0.0, true, false), enhanced);
	var shoreTicks = 1;
	while (shore.aquatic.medium != AquaticMedium.Dry && shoreTicks < 24) {
		shore = stepAquatics(view, shore.body, shore.aquatic, aquaticInput(-1.0, 0.0, true, false), enhanced);
		shoreTicks++;
	}
	if (shore.aquatic.medium != AquaticMedium.Dry || shore.body.x >= 7.3 || shore.body.y < 2.0 || shoreTicks >= 24)
		return 22;

	var spent = stepAquatics(view, submergedPlayer, initial, aquaticInput(0.0, 0.0, false, false), basic).aquatic;
	spent = stepAquatics(view, submergedPlayer, spent, aquaticInput(0.0, 0.0, false, false), basic).aquatic;
	final upgraded = adoptProfile(spent, basic, enhanced);
	if (upgraded.breathTicks != enhanced.maximumBreathTicks - 2
		|| upgraded.medium != spent.medium
		|| upgraded.headSubmerged != spent.headSubmerged)
		return 23;
	final downgraded = adoptProfile(upgraded, enhanced, basic);
	if (downgraded.breathTicks != basic.maximumBreathTicks - 2 || downgraded.drowningTicks > basic.drowningIntervalTicks)
		return 24;
	if (!itemIsInRange(4.5, 4.1, 4.5, 4500, 5000, 4500) || itemIsInRange(8.0, 4.1, 8.0, 4500, 5000, 4500))
		return 25;
	final sharedCharacterResult = sharedCharacterCheck(view, basic);
	if (sharedCharacterResult != 0)
		return 25 + sharedCharacterResult;
	final landResult = runningOnLandCheck(cells, view, basic);
	if (landResult != 0)
		return 100 + landResult;
	final waterResult = runningAndWaterCheck(cells, view, enhanced);
	if (waterResult != 0)
		return 130 + waterResult;
	final climbResult = climbOutCheck(cells, view, basic);
	if (climbResult != 0)
		return 160 + climbResult;
	final signResult = runningSignCheck(view, enhanced);
	if (signResult != 0)
		return 140 + signResult;
	return 0;
}

/**
	Prove that a swimmer leaves the water at an edge one block above it, and only there.

	The deep pool fills the cells 7 to 9 up to height 3. A wall round it has its top at
	height 4. The basic player has no suit, because a child falls in before the suit is
	found. Every case starts below the surface and holds its keys for four seconds.
**/
private function climbOutCheck(cells:WorldCells, view:WorldView, capability:AquaticProfile):Int {
	final up = aquaticInput(0.0, 0.0, true, false);
	buildPoolWall(cells, 3, true);
	// All four sides, and a corner, where the player pushes against two walls at once.
	if (!climbsOut(view, capability, aquaticInput(-1.0, 0.0, true, false))
		|| !climbsOut(view, capability, aquaticInput(1.0, 0.0, true, false))
		|| !climbsOut(view, capability, aquaticInput(0.0, -1.0, true, false))
		|| !climbsOut(view, capability, aquaticInput(0.0, 1.0, true, false))
		|| !climbsOut(view, capability, aquaticInput(1.0, 1.0, true, false)))
		return 1;
	// The push alone and the jump alone do not climb.
	if (climbsOut(view, capability, up) || climbsOut(view, capability, aquaticInput(-1.0, 0.0, false, false)))
		return 2;
	// Moving water at the top does not fill its cell, but it still carries the swimmer.
	final water = new WaterSimulation();
	water.resetPending();
	WorldStorage.writeCode(cells, World.indexOf(World.coord(7, 2, 8)), encodeFlow(1, false));
	if (!climbsOut(view, capability, aquaticInput(-1.0, 0.0, true, false)))
		return 3;
	water.placeSource(cells, World.coord(7, 2, 8));
	// A thin layer of moving water above the pool raises the surface by less than a block.
	WorldStorage.writeCode(cells, World.indexOf(World.coord(7, 3, 8)), encodeFlow(5, false));
	if (!climbsOut(view, capability, aquaticInput(-1.0, 0.0, true, false)))
		return 7;
	WorldStorage.writeCode(cells, World.indexOf(World.coord(7, 3, 8)), 0);
	// An edge at the surface itself: the pool is one block higher and level with its wall.
	WorldStorage.writeCode(cells, World.indexOf(World.coord(7, 3, 8)), sourceCode());
	WorldStorage.writeCode(cells, World.indexOf(World.coord(8, 3, 8)), sourceCode());
	if (!climbsOut(view, capability, aquaticInput(-1.0, 0.0, true, false)))
		return 8;
	WorldStorage.writeCode(cells, World.indexOf(World.coord(7, 3, 8)), 0);
	WorldStorage.writeCode(cells, World.indexOf(World.coord(8, 3, 8)), 0);
	// A ceiling above the edge leaves no room for the body.
	World.replace(cells, World.coord(6, 5, 8), BlockKind.Stone);
	if (climbsOut(view, capability, aquaticInput(-1.0, 0.0, true, false)))
		return 4;
	World.replace(cells, World.coord(6, 5, 8), BlockKind.Air);
	// A closed gate on the edge is a solid object, not a block, and also stops the climb.
	final gate:DynamicCollisionBox = {
		minimumX: 6.0,
		maximumX: 7.0,
		minimumY: 4.0,
		maximumY: 6.0,
		minimumZ: 8.0,
		maximumZ: 9.0
	};
	final beside = createPlayer(7.32, 2.2, 8.5);
	if (!canClimbOutWithCollisions(view, [], beside, 4.0, -1.0, 0.0) || canClimbOutWithCollisions(view, [gate], beside, 4.0, -1.0, 0.0))
		return 6;
	// A wall of two blocks stays a wall. A thin layer of moving water lifts the player,
	// so each layer that is lower than seven eighths must still be too low.
	buildPoolWall(cells, 1, true);
	buildPoolWall(cells, 2, true);
	buildPoolWall(cells, 4, true);
	if (passesHighWall(cells, view, capability, []) || passesHighWall(cells, view, enhancedProfile(), []))
		return 5;
	buildPoolWall(cells, 4, false);
	// The same for a closed gate of two blocks on a bank that is level with the pool.
	buildPoolWall(cells, 3, false);
	final highGate:DynamicCollisionBox = {
		minimumX: 6.0,
		maximumX: 7.0,
		minimumY: 3.0,
		maximumY: 5.0,
		minimumZ: 5.0,
		maximumZ: 12.0
	};
	final passed = passesHighWall(cells, view, capability, [highGate]) || passesHighWall(cells, view, enhancedProfile(), [highGate]);
	buildPoolWall(cells, 2, false);
	buildPoolWall(cells, 1, false);
	return passed ? 9 : 0;
}

/** Swim from the middle of the deep pool and tell whether the player stands on its wall. */
private function climbsOut(view:WorldView, capability:AquaticProfile, intent:CharacterIntent):Bool {
	var now = stepAquatics(view, createPlayer(8.5, 1.2, 8.5), startAquatics(capability), intent, capability);
	var ticks = 1;
	while (ticks < 80) {
		if (now.body.grounded && now.body.y >= 4.0)
			return true;
		now = stepAquatics(view, now.body, now.aquatic, intent, capability);
		ticks++;
	}
	return false;
}

/**
	Swim at the west wall below each thin layer of moving water, and tell whether one lets the player pass.

	The wall or gate has its top at height 5, two blocks above the still pool. The body
	also gets past it when it reaches the ground behind, west of x 6.
**/
private function passesHighWall(cells:WorldCells, view:WorldView, capability:AquaticProfile, solids:Array<DynamicCollisionBox>):Bool {
	final intent = aquaticInput(-1.0, 0.0, true, false);
	var passed = false;
	for (level in 1...8) {
		// Level one is seven eighths high: with it, the wall is one block above the water.
		// The still pool without a layer takes its place in this loop.
		final code = level == 1 ? 0 : encodeFlow(level, false);
		WorldStorage.writeCode(cells, World.indexOf(World.coord(7, 3, 8)), code);
		WorldStorage.writeCode(cells, World.indexOf(World.coord(8, 3, 8)), code);
		var now = stepAquaticsWithCollisions(view, solids, createPlayer(8.5, 1.2, 8.5), startAquatics(capability), intent, capability);
		for (_ in 0...200) {
			passed = passed || now.body.x < 6.6 || now.body.y >= 5.0;
			now = stepAquaticsWithCollisions(view, solids, now.body, now.aquatic, intent, capability);
		}
	}
	WorldStorage.writeCode(cells, World.indexOf(World.coord(7, 3, 8)), 0);
	WorldStorage.writeCode(cells, World.indexOf(World.coord(8, 3, 8)), 0);
	return passed;
}

/** Put one layer of wall around the deep pool, or take it away. */
private function buildPoolWall(cells:WorldCells, y:Int, closed:Bool):Void {
	var z = 5;
	while (z <= 11) {
		var x = 5;
		while (x <= 11) {
			if (x < 7 || x > 9 || z < 7 || z > 9)
				World.replace(cells, World.coord(x, y, z), closed ? BlockKind.Stone : BlockKind.Air);
			x++;
		}
		z++;
	}
}

/**
	Prove when the game may tell the player "you are running".

	The answer must follow the speed that the last tick really used. A held key alone
	is not enough: a player who stands, pushes into a wall, flies through the air, or
	swims does not run. The course is the one that `runningOnLandCheck` built.
**/
private function runningSignCheck(cells:WorldView, capability:AquaticProfile):Int {
	final id = EntityId.fromValidatedStorageCode(1);
	final standing = signedStep(cells, startCharacter(id, createPlayer(20.5, 1.0, 20.5), capability, 6), 0.0, 0.0, false, true);
	if (standing.ran || !standing.character.body.grounded)
		return 1;
	if (signedStep(cells, standing.character, 0.0, 0.0, false, true).ran
		|| signedStep(cells, standing.character, 1.0, 0.0, false, false).ran)
		return 2;
	final running = signedStep(cells, standing.character, 1.0, 0.0, false, true);
	if (!running.ran || !signedStep(cells, running.character, 0.0, -1.0, false, true).ran)
		return 3;
	if (signedStep(cells, running.character, 1.0, 0.0, false, false).ran)
		return 4;

	// A defeated player stays where he fell, although his last speed is still in the body.
	if (signedStep(cells, startCharacter(id, running.character.body, capability, 0), 1.0, 0.0, false, true).ran)
		return 10;

	// The jump and the whole flight use the walking speed. The tick after the landing runs.
	var flight = signedStep(cells, running.character, 1.0, 0.0, true, true);
	var ticks = 0;
	while (!flight.character.body.grounded && ticks < 60) {
		if (flight.ran)
			return 5;
		flight = signedStep(cells, flight.character, 1.0, 0.0, false, true);
		ticks++;
	}
	if (flight.ran || ticks < 10 || !signedStep(cells, flight.character, 1.0, 0.0, false, true).ran)
		return 6;

	// A wall stops the run. A run along the same wall is still a run.
	var blocked = signedStep(cells, startCharacter(id, createPlayer(29.0, 1.0, 14.0), capability, 6), 0.0, 0.0, false, true);
	ticks = 0;
	while (ticks < 10) {
		blocked = signedStep(cells, blocked.character, 1.0, 0.0, false, true);
		ticks++;
	}
	if (blocked.ran || !signedStep(cells, blocked.character, 0.7071067811865476, -0.7071067811865476, false, true).ran)
		return 7;

	// Run into the shallow pool: the sign ends with the first wet tick, although Shift stays held.
	var swimmer = signedStep(cells, startCharacter(id, createPlayer(8.0, 1.0, 4.5), capability, 6), 0.0, 0.0, false, true);
	var landTicks = 0;
	var wetTicks = 0;
	ticks = 0;
	while (ticks < 20) {
		swimmer = signedStep(cells, swimmer.character, -1.0, 0.0, false, true);
		if (swimmer.character.aquatic.medium == AquaticMedium.Dry) {
			if (swimmer.ran)
				landTicks++;
		} else {
			if (swimmer.ran)
				return 8;
			wetTicks++;
		}
		ticks++;
	}
	return landTicks >= 4 && wetTicks >= 4 ? 0 : 9;
}

/** One committed tick and the answer to "did this tick run?". */
private typedef SignedStep = {
	final character:Character;
	final ran:Bool;
}

/** Move one character for one tick with the keys that a keyboard player holds. */
private function signedStep(cells:WorldView, before:Character, moveX:Float, moveZ:Float, jump:Bool, shift:Bool):SignedStep {
	final intent = aquaticInput(moveX, moveZ, jump, shift, shift);
	final after = stepCharacter(cells, before, intent, CharacterDamagePolicy.Survival).character;
	return {character: after, ran: ranOnDryGround(before, intent, after)};
}

/**
	Prove the rule "running changes how fast, never where".

	The first half reads the speed of single ticks. The second half jumps five times
	from one exact place, with the run wish in a different part of each jump, and
	demands the same landing place. The last part runs into walls from many starting
	places, because a longer tick could stop in a different place in front of a block.
**/
private function runningOnLandCheck(cells:WorldCells, view:WorldView, capability:AquaticProfile):Int {
	final dry = startAquatics(capability);
	final standing = stepAquatics(view, createPlayer(20.5, 1.0, 20.5), dry, aquaticInput(0.0, 0.0, false, false, true), capability);
	if (!standing.body.grounded || standing.body.x != 20.5 || standing.body.z != 20.5)
		return 1;
	final walked = stepAquatics(view, standing.body, dry, aquaticInput(1.0, 0.0, false, false, false), capability);
	if (!near(walked.body.x, 20.70))
		return 2;
	final ran = stepAquatics(view, standing.body, dry, aquaticInput(1.0, 0.0, false, false, true), capability);
	if (!near(ran.body.x, 20.78) || !near(ran.body.velocityX, 5.6))
		return 3;
	final back = stepAquatics(view, standing.body, dry, aquaticInput(0.0, -1.0, false, false, true), capability);
	if (!near(back.body.z, 20.22) || back.body.x != 20.5)
		return 4;
	// The application gives a diagonal wish the length one, so its run has it too.
	final diagonal = stepAquatics(view, standing.body, dry, aquaticInput(0.7071067811865476, 0.7071067811865476, false, false, true), capability);
	if (!near(diagonal.body.x, 20.5 + 0.28 * 0.7071067811865476) || !near(diagonal.body.z, diagonal.body.x))
		return 5;
	// Letting go ends the run on the next tick. No speed is remembered.
	final slowed = stepAquatics(view, ran.body, dry, aquaticInput(1.0, 0.0, false, false, false), capability);
	if (!near(slowed.body.x - ran.body.x, 0.20))
		return 6;
	final stopped = stepAquatics(view, ran.body, dry, aquaticInput(0.0, 0.0, false, false, true), capability);
	if (stopped.body.x != ran.body.x || stopped.body.velocityX != 0.0)
		return 7;

	final landedWalking = landingAfterJump(view, ran.body, dry, capability, 99, 99);
	if (landedWalking.ticks != 16 || !near(landedWalking.x - ran.body.x, 3.2))
		return 8;
	var variant = 0;
	while (variant < 4) {
		final from = variant == 1 ? 1 : variant == 2 ? 6 : 0;
		final until = variant == 3 ? 6 : 99;
		final landed = landingAfterJump(view, ran.body, dry, capability, from, until);
		if (landed.ticks != landedWalking.ticks || landed.x != landedWalking.x)
			return 9 + variant;
		variant++;
	}

	buildRunningCourse(cells);
	var phase = 0;
	while (phase < 28) {
		final result = runningCourseCheck(view, dry, capability, phase * 0.01);
		if (result != 0)
			return 13 + result;
		phase++;
	}
	return 0;
}

/** Where one jump ends, and how many ticks it took. */
private typedef JumpLanding = {
	final x:Float;
	final ticks:Int;
}

/** Jump toward positive X and hold the run wish from one tick until another. */
private function landingAfterJump(view:WorldView, takeOff:CharacterBody, dry:AquaticState, capability:AquaticProfile, runFrom:Int, runUntil:Int):JumpLanding {
	var body = takeOff;
	var ticks = 0;
	do {
		body = stepAquatics(view, body, dry, aquaticInput(1.0, 0.0, ticks == 0, false, ticks >= runFrom && ticks < runUntil), capability).body;
		ticks++;
	} while (!body.grounded && ticks < 60);
	return {x: body.x, ticks: ticks};
}

/** A wall at x 30, a one-block step at x 40, and a doorway at x 50 in a wall along z 24. */
private function buildRunningCourse(cells:WorldCells):Void {
	var z = 12;
	while (z < 16) {
		World.replace(cells, World.coord(30, 1, z), caxecraft.domain.BlockKind.Stone);
		World.replace(cells, World.coord(30, 2, z), caxecraft.domain.BlockKind.Stone);
		World.replace(cells, World.coord(40, 1, z), caxecraft.domain.BlockKind.Stone);
		World.replace(cells, World.coord(41, 1, z), caxecraft.domain.BlockKind.Stone);
		z++;
	}
	var x = 44;
	while (x < 56) {
		if (x != 50) {
			World.replace(cells, World.coord(x, 1, 24), caxecraft.domain.BlockKind.Stone);
			World.replace(cells, World.coord(x, 2, 24), caxecraft.domain.BlockKind.Stone);
		}
		x++;
	}
}

/** Run through the whole course from one starting offset. */
private function runningCourseCheck(view:WorldView, dry:AquaticState, capability:AquaticProfile, offset:Float):Int {
	final toward = aquaticInput(1.0, 0.0, false, false, true);
	var body = createPlayer(27.0 + offset, 1.0, 14.0);
	var tick = 0;
	while (tick < 30) {
		body = stepAquatics(view, body, dry, toward, capability).body;
		if (body.x > 29.7001)
			return 1;
		tick++;
	}
	if (body.x < 29.5 || body.velocityX != 0.0)
		return 2;
	// A player who pushes against a wall can still run along it and away from it.
	final along = stepAquatics(view, body, dry, aquaticInput(1.0, -1.0, false, false, true), capability).body;
	if (!near(body.z - along.z, 0.28))
		return 3;
	final away = stepAquatics(view, body, dry, aquaticInput(-1.0, 0.0, false, false, true), capability).body;
	if (!near(body.x - away.x, 0.28))
		return 4;

	// A step needs a jump, as it does for a walking player.
	body = createPlayer(37.0 + offset, 1.0, 14.0);
	tick = 0;
	while (tick < 20) {
		body = stepAquatics(view, body, dry, toward, capability).body;
		tick++;
	}
	if (body.y > 1.0001 || body.x > 39.7001)
		return 5;
	body = stepAquatics(view, body, dry, aquaticInput(1.0, 0.0, true, false, true), capability).body;
	tick = 0;
	while (!body.grounded && tick < 30) {
		body = stepAquatics(view, body, dry, toward, capability).body;
		tick++;
	}
	if (!near(body.y, 2.0) && body.y < 2.0)
		return 6;

	// Slide along a wall and push into it: the player must find the one-block doorway.
	body = createPlayer(46.0 + offset, 1.0, 23.6);
	tick = 0;
	while (tick < 40 && body.z < 25.4) {
		body = stepAquatics(view, body, dry, aquaticInput(1.0, 1.0, false, false, true), capability).body;
		tick++;
	}
	if (body.z < 25.4)
		return 7;
	return 0;
}

/**
	Prove that water keeps its own movement while the run wish is held.

	The same key means "run" and "dive", so the wish is present in every wet tick of
	a keyboard player. Wet ticks with and without it must be exactly equal, and the
	first dry tick on the shore runs again without a new key press.
**/
private function runningAndWaterCheck(cells:WorldCells, view:WorldView, capability:AquaticProfile):Int {
	// The shallow pool covers x 3 to 5 and z 3 to 5. Run in from the east with Shift held.
	var body = createPlayer(8.0, 1.0, 4.5);
	var aquatic = startAquatics(capability);
	var landTicks = 0;
	var wetTicks = 0;
	var shoreTicks = 0;
	var tick = 0;
	while (tick < 80 && shoreTicks < 3) {
		final wasDry = aquatic.medium == AquaticMedium.Dry;
		final before = body;
		final held = stepAquatics(view, body, aquatic, aquaticInput(-1.0, 0.0, false, true, true), capability);
		final diving = stepAquatics(view, body, aquatic, aquaticInput(-1.0, 0.0, false, true, false), capability);
		if (wasDry && before.grounded && classifyMedium(aquatic.medium, observe(view, before)) == AquaticMedium.Dry) {
			if (!near(before.x - held.body.x, 0.28))
				return 1;
			if (wetTicks == 0)
				landTicks++;
			else
				shoreTicks++;
		} else if (!wasDry) {
			if (held.body.x != diving.body.x || held.body.y != diving.body.y || held.aquatic.medium != diving.aquatic.medium)
				return 2;
			wetTicks++;
		}
		body = held.body;
		aquatic = held.aquatic;
		tick++;
		if (body.x < 1.2)
			break;
	}
	if (landTicks < 4 || wetTicks < 6)
		return 3;
	if (shoreTicks < 1)
		return 4;
	return 0;
}

/**
	Prove player and non-player controllers share one character implementation.

	One store deliberately begins with equal component state but different stable
	IDs. Equal intents must produce equal movement, water, and health; the player
	binding contains only the local ID and cannot replace the NPC snapshot.
**/
private function sharedCharacterCheck(cells:WorldView, capability:AquaticProfile):Int {
	final store = new EntityStore();
	final localId = EntityId.fromValidatedStorageCode(1);
	final npcId = EntityId.fromValidatedStorageCode(2);
	final localAgent = bindPlayer(localId);
	final startBody = createPlayer(8.5, 1.2, 8.5);
	if (!store.put(startCharacter(localId, startBody, capability, 6)) || !store.put(startCharacter(npcId, startBody, capability, 6)))
		return 1;
	if (!store.contains(localAgent.characterId) || !store.contains(npcId) || store.count() != 2)
		return 2;

	final intent = aquaticInput(0.5, -0.25, true, false);
	final localStep = stepCharacter(cells, store.read(localAgent.characterId), intent, CharacterDamagePolicy.Survival);
	final npcStep = stepCharacter(cells, store.read(npcId), intent, CharacterDamagePolicy.Survival);
	if (localStep.character.body.x != npcStep.character.body.x
		|| localStep.character.body.y != npcStep.character.body.y
		|| localStep.character.body.z != npcStep.character.body.z
		|| localStep.character.aquatic.medium != npcStep.character.aquatic.medium
		|| localStep.character.aquatic.breathTicks != npcStep.character.aquatic.breathTicks
		|| localStep.character.vitals.health != npcStep.character.vitals.health)
		return 3;
	if (!store.replace(localAgent.characterId, localStep.character) || !store.replace(npcId, npcStep.character))
		return 4;
	if (store.replace(localAgent.characterId, npcStep.character) || store.put(localStep.character))
		return 5;
	final snapshots = store.snapshots();
	if (snapshots.length != 2 || snapshots[0].id != localId || snapshots[1].id != npcId)
		return 6;
	snapshots.push(localStep.character);
	if (store.count() != 2)
		return 7;
	final attackedLocal = applyCharacterAttack(store.read(localAgent.characterId), true);
	final attackedNpc = applyCharacterAttack(store.read(npcId), true);
	if (attackedLocal.vitals.health != attackedNpc.vitals.health || attackedLocal.vitals.safeTicks != attackedNpc.vitals.safeTicks)
		return 8;
	final missingId = EntityId.fromValidatedStorageCode(99);
	if (store.put(emptyCharacter())
		|| store.contains(EntityId.invalid())
		|| store.replace(missingId, startCharacter(missingId, startBody, capability, 6))
		|| store.remove(missingId))
		return 9;
	if (!store.remove(npcId) || store.remove(npcId) || store.count() != 1 || !store.contains(localId) || isValidCharacter(store.read(npcId)))
		return 10;
	final bounded = new EntityStore();
	for (code in 1...(EntityStore.MAX_CHARACTERS + 1))
		if (!bounded.put(startCharacter(EntityId.fromValidatedStorageCode(code), startBody, capability, 6)))
			return 11;
	if (bounded.count() != EntityStore.MAX_CHARACTERS
		|| bounded.put(startCharacter(EntityId.fromValidatedStorageCode(EntityStore.MAX_CHARACTERS + 1), startBody, capability, 6)))
		return 12;
	return 0;
}

/** Stable cross-target summary for movement, breath, and capability changes. */
function trace():Int {
	final session = new GameSession();
	prepareSession(session);
	final capability = enhancedProfile();
	final characterId = EntityId.fromValidatedStorageCode(7);
	if (!session.bindLocalPlayer(startCharacter(characterId, createPlayer(8.5, 1.0, 8.5), capability, 6)))
		return 0;
	var hash = 0x41515541;
	var tick = 0;
	while (tick < 12) {
		final ascend = tick >= 4 && tick < 9;
		final descend = tick >= 9;
		final result = session.tick({
			intent: aquaticInput(1.0, 0.25, ascend, descend),
			damagePolicy: CharacterDamagePolicy.Survival,
			waterUpdateBudget: 0,
			inventory: Inventory.empty()
		});
		if (!result.committed)
			return 0;
		hash = CaxecraftTrace.mix(hash, Std.int(result.character.body.x * 1000.0));
		hash = CaxecraftTrace.mix(hash, Std.int(result.character.body.y * 1000.0));
		hash = CaxecraftTrace.mix(hash, result.character.aquatic.breathTicks);
		hash = CaxecraftTrace.mix(hash, result.character.aquatic.medium);
		tick++;
	}
	return hash;
}

/** Populate the session through target-neutral level-loading operations. */
private function prepareSession(session:GameSession):Void {
	session.resetEmptyWorld();
	var z = 0;
	while (z < World.DEPTH) {
		var x = 0;
		while (x < World.WIDTH) {
			session.replaceTerrainDuringLoad(World.coord(x, 0, z), caxecraft.domain.BlockKind.Bedrock);
			x++;
		}
		z++;
	}
	placeSessionLayer(session, 4, 4, 1, 0);
	placeSessionLayer(session, 8, 8, 1, 1);
}

/** Add the same small source layers used by the independent aquatic checks. */
private function placeSessionLayer(session:GameSession, centerX:Int, centerZ:Int, bottomY:Int, extraLayers:Int):Void {
	var layer = 0;
	while (layer <= extraLayers) {
		var z = centerZ - 1;
		while (z <= centerZ + 1) {
			var x = centerX - 1;
			while (x <= centerX + 1) {
				session.placeWaterSource(World.coord(x, bottomY + layer, z));
				x++;
			}
			z++;
		}
		layer++;
	}
}

private function basicProfile():AquaticProfile
	return profile(4, 2, 0.35, 14.0, 20.0, 12.0, 0.18, 3, false, false);

private function enhancedProfile():AquaticProfile
	return profile(12, 4, 0.90, 18.0, 22.0, 14.0, 0.10, 3, true, true);

/**
	Build the small deterministic floor and two pools used by every aquatic case.

	The helper owns its temporary water scheduler while `cells` remains the
	caller's world. This mirrors the production ownership rule without exposing
	queue storage as another test argument.
**/
private function prepare(cells:WorldCells):Void {
	clear(cells);
	makeFloor(cells);
	final water = new WaterSimulation();
	water.resetPending();
	placeLayer(cells, water, 4, 4, 1, 0);
	placeLayer(cells, water, 8, 8, 1, 1);
}

/**
	Place one three-by-three authored water column through the public mechanic.

	Reusing the supplied scheduler keeps all source placement and pending-work
	invariants in the same object while this helper only describes test geometry.
**/
private function placeLayer(cells:WorldCells, water:WaterSimulation, centerX:Int, centerZ:Int, bottomY:Int, extraLayers:Int):Void {
	var layer = 0;
	while (layer <= extraLayers) {
		var z = centerZ - 1;
		while (z <= centerZ + 1) {
			var x = centerX - 1;
			while (x <= centerX + 1) {
				water.placeSource(cells, World.coord(x, bottomY + layer, z));
				x++;
			}
			z++;
		}
		layer++;
	}
}

/** Add or remove a low test roof that keeps the breath case submerged. */
private function setDeepPoolRoof(cells:WorldCells, closed:Bool):Void {
	var z = 7;
	while (z <= 9) {
		var x = 7;
		while (x <= 9) {
			if (closed)
				World.replace(cells, World.coord(x, 3, z), caxecraft.domain.BlockKind.Stone);
			else
				World.replace(cells, World.coord(x, 3, z), caxecraft.domain.BlockKind.Air);
			x++;
		}
		z++;
	}
}

private function clear(cells:WorldCells):Void {
	var index = 0;
	while (index < World.VOLUME) {
		WorldStorage.writeCode(cells, index, 0);
		index++;
	}
}

private function makeFloor(cells:WorldCells):Void {
	var z = 0;
	while (z < World.DEPTH) {
		var x = 0;
		while (x < World.WIDTH) {
			World.replace(cells, World.coord(x, 0, z), caxecraft.domain.BlockKind.Bedrock);
			x++;
		}
		z++;
	}
}

private function near(left:Float, right:Float):Bool {
	final difference = left < right ? right - left : left - right;
	return difference < 0.00001;
}

#if !c
private function zeroes():Array<Int> {
	final values:Array<Int> = [];
	var index = 0;
	while (index < World.VOLUME) {
		values.push(0);
		index++;
	}
	return values;
}
#end
