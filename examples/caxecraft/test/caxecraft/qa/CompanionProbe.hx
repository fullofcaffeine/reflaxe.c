package caxecraft.qa;

import caxecraft.app.ActivePlayableLevel;
import caxecraft.app.ActivePlayableLevel.PlayableLevelCreationResult;
import caxecraft.app.ActivePlayableLevel.PlayableLevelPublicationResult;
import caxecraft.app.ActivePlayableLevel.PlayableLevelStageResult;
import caxecraft.app.ActivePlayableLevel.StagedPlayableLevel;
import caxecraft.app.CompanionPresentation.companionInView;
import caxecraft.app.CompanionPresentation.companionLook;
import caxecraft.app.CompanionPresentation.companionText;
import caxecraft.app.EditorTestPlayRuntime;
import caxecraft.app.EditorTestPlayRuntime.EditorTestPlayStartResult;
import caxecraft.content.CompanionSprite.CompanionPose;
import caxecraft.content.ContentGenerationSequence;
import caxecraft.content.LoadedContentGeneration.ContentGenerationId;
import caxecraft.content.RuntimeContentPack.RuntimeContentRegistry;
import caxecraft.content.RuntimeLevelLoader.RuntimeLevelCandidate;
import caxecraft.content.RuntimeLevelLoader.RuntimeLevelLoadResult;
import caxecraft.content.RuntimeLevelLoader.loadRuntimeLevel;
import caxecraft.domain.ActorControllerPhase;
import caxecraft.domain.Aquatics.input as aquaticInput;
import caxecraft.domain.Aquatics.observe as observeWater;
import caxecraft.domain.CharacterBody;
import caxecraft.domain.CharacterDamagePolicy;
import caxecraft.domain.CharacterMovementPolicy;
import caxecraft.domain.CharacterPhysics.body as createBody;
import caxecraft.domain.CharacterPhysics.fits;
import caxecraft.domain.Companion.CATCH_UP_TICKS;
import caxecraft.domain.Companion.CHECKPOINT_PURR_TICKS;
import caxecraft.domain.Companion.CompanionActivity;
import caxecraft.domain.Companion.CompanionOrder;
import caxecraft.domain.Companion.CompanionState;
import caxecraft.domain.Companion.PURR_TICKS;
import caxecraft.domain.EntityId;
import caxecraft.domain.GameSession;
import caxecraft.domain.GameSession.CharacterDamageCause;
import caxecraft.domain.PlayerBelongings.LevelStart;
import caxecraft.domain.PlayerBelongings.levelStart;
import caxecraft.domain.PlayerBelongings.menuStart;
import caxecraft.domain.PlayerBelongings.unpackBelongings;
import caxecraft.domain.Vitals.MAX_HEALTH;
import caxecraft.domain.World;
import caxecraft.gameplay.Inventory;
import caxecraft.scenario.ScenarioId;
import haxe.io.Bytes;

/**
	Prove how a companion behaves in small levels that this file builds.

	Each check starts from the level-change map, a flat floor with a few objects. It
	adds one companion through ordinary level text and walls through ordinary terrain
	edits. The player then walks with real movement ticks. Positions, distances, and
	the state that the session publishes are the oracle; no check repeats a rule from
	`Companion`.

	Every function returns zero or the number of the first broken step. The shared
	runner executes the same steps under Eval and as generated C.
**/
function checkCompanion(map:Bytes, registry:RuntimeContentRegistry):Int {
	final type = registry.companionIdAt(0);
	if (type == null)
		return 400;
	final maps = new CompanionMaps(map.getString(0, map.length), type.text());
	final checks = [
		checkAbsent(maps, registry),
		checkWaitAndAsk(maps, registry),
		checkFollowAroundCorner(maps, registry),
		checkGiveWay(maps, registry),
		checkFollowRunner(maps, registry),
		checkWaitForFlyer(maps, registry),
		checkFlyerAtEastSide(maps, registry),
		checkDoorway(maps, registry),
		checkStay(maps, registry),
		checkNeverTarget(maps, registry),
		checkPlacedBlock(maps, registry),
		checkLevelExits(maps, registry),
		checkArrivalInsideBlocks(maps, registry),
		checkWater(maps, registry),
		checkDefeat(maps, registry),
		checkEditorTestPlay(maps, registry),
		checkPurr(maps, registry),
		checkRepeatable(maps, registry),
		checkInvalidLevels(maps, registry),
		checkLooks(maps, registry),
		checkPurrInView(maps, registry),
		checkPurrWithLittleRoom(maps, registry),
		checkNoWayIntoView(maps, registry),
		checkNoPurr(maps, registry),
		checkBesideDoorway(maps, registry),
		checkHearing(maps, registry),
		checkOwnPlace(maps, registry),
		checkCatchUpPlaces(maps, registry),
		checkAuthoredDoor(maps, registry),
		checkSteps(maps, registry),
		checkRestart(maps, registry),
		checkRestartWhereMet(maps, registry),
		checkNewAdventure(maps, registry)
	];
	for (failure in checks)
		if (failure != 0)
			return failure;
	return 0;
}

/** A level without a companion has none, and the player moves exactly as before. */
private function checkAbsent(maps:CompanionMaps, registry:RuntimeContentRegistry):Int {
	final plain = open(maps.plain(), registry);
	final stepped = open(maps.plain(), registry);
	if (plain == null || stepped == null)
		return 401;
	final first = new CompanionWalk(plain);
	final second = new CompanionWalk(stepped);
	first.stepsCompanion = false;
	first.walkTo(9.5, 20.5);
	second.walkTo(9.5, 20.5);
	if (stepped.session().view().companion != null || stepped.session().companionInteractionAvailable(1.0, 0.0))
		return 402;
	stepped.session().askCompanion(1.0, 0.0);
	if (stepped.session().view().companion != null)
		return 403;
	return first.player().x == second.player().x
		&& first.player().z == second.player().z
		&& plain.session().worldStateHash() == stepped.session().worldStateHash() ? 0 : 404;
}

/** The companion waits where the level puts it, and only a player who faces it can ask. */
private function checkWaitAndAsk(maps:CompanionMaps, registry:RuntimeContentRegistry):Int {
	final active = open(maps.withCompanion(18.5, 20.5), registry);
	if (active == null)
		return 410;
	final walk = new CompanionWalk(active);
	walk.place(16.5, 20.5);
	walk.wait(20);
	var friend = walk.friend();
	if (friend.order != StayHere || friend.body.x != 18.5 || friend.body.z != 20.5)
		return 411;
	final session = active.session();
	if (session.companionInteractionAvailable(-1.0, 0.0) || !session.companionInteractionAvailable(1.0, 0.0))
		return 412;
	session.askCompanion(-1.0, 0.0);
	if (walk.friend().order != StayHere)
		return 413;
	session.askCompanion(1.0, 0.0);
	friend = walk.friend();
	if (friend.order != FollowPlayer || companionText(friend, true, true) != "answer-follow")
		return 414;
	walk.lookX = 1.0;
	walk.lookZ = 0.0;
	walk.wait(80);
	if (companionText(walk.friend(), true, true) != "ask-stay" || companionText(walk.friend(), false, true) != "")
		return 415;
	session.askCompanion(1.0, 0.0);
	return walk.friend().order == StayHere && companionText(walk.friend(), true, true) == "answer-stay" ? 0 : 416;
}

/** The companion walks around a wall. It neither enters the wall nor needs a catch-up. */
private function checkFollowAroundCorner(maps:CompanionMaps, registry:RuntimeContentRegistry):Int {
	final walk = following(maps, registry, 16.5, 23.5);
	if (walk == null)
		return 420;
	for (x in 10...21)
		walk.block(x, 20, 3);
	if (!walk.walkTo(23.5, 23.5) || !walk.walkTo(23.5, 16.5) || !walk.walkTo(14.5, 16.5))
		return 421;
	walk.wait(60);
	if (walk.caughtUp || walk.wasInsideSolid)
		return 422;
	if (walk.friend().body.z > 19.0 || walk.distance() > 3.5)
		return 423;
	return walk.distance() >= 1.0 && walk.friend().activity == Resting ? 0 : 424;
}

/**
	A companion keeps up with a player who runs across the whole level and back.

	The player moves through `GameSession`, so this also proves that the run wish reaches
	the movement of a real level.
**/
private function checkFollowRunner(maps:CompanionMaps, registry:RuntimeContentRegistry):Int {
	final walk = following(maps, registry, 16.5, 23.5);
	if (walk == null)
		return 425;
	for (x in 10...21)
		walk.block(x, 20, 3);
	walk.running = true;
	walk.wait(2);
	final from = walk.player().x;
	walk.tick(1.0, 0.0);
	final step = walk.player().x - from;
	if (step < 0.2799 || step > 0.2801)
		return 426;
	walk.farthest = 0.0;
	for (_ in 0...4)
		if (!walk.walkTo(28.5, 23.5) || !walk.walkTo(28.5, 16.5) || !walk.walkTo(4.5, 16.5) || !walk.walkTo(4.5, 23.5))
			return 427;
	if (walk.caughtUp || walk.wasInsideSolid || walk.farthest > 8.0)
		return 428;
	walk.wait(80);
	return walk.distance() <= 3.5 && walk.friend().activity == Resting ? 0 : 429;
}

/**
	A companion stays on the ground while the player flies, and comes back after the landing.

	A companion that rose into the air, or that was lost for good, would frighten a child.
**/
private function checkWaitForFlyer(maps:CompanionMaps, registry:RuntimeContentRegistry):Int {
	final walk = following(maps, registry, 6.5, 23.5);
	if (walk == null)
		return 452;
	walk.session.setPlayerMovement(CharacterMovementPolicy.MayFly);
	if (!walk.session.togglePlayerFlight())
		return 453;
	walk.climb = 1;
	walk.wait(20);
	walk.climb = 0;
	if (!walk.walkTo(26.5, 23.5) || walk.player().y < 5.9)
		return 454;
	for (_ in 0...200) {
		walk.wait(1);
		if (walk.friend().body.y > 1.01 || walk.wasInsideSolid)
			return 455;
	}
	// The same when the player is in the free sky above the level.
	walk.climb = 1;
	walk.wait(60);
	walk.climb = 0;
	if (walk.player().y < 17.0)
		return 458;
	for (_ in 0...200) {
		walk.wait(1);
		if (walk.friend().body.y > 1.01 || walk.wasInsideSolid)
			return 459;
	}
	walk.climb = -1;
	walk.wait(100);
	walk.climb = 0;
	if (walk.session.playerIsFlying())
		return 456;
	walk.wait(200);
	return walk.distance() <= 3.5 && walk.friend().body.y < 1.01 && !walk.wasInsideSolid ? 0 : 457;
}

/**
	A player who flies against the east side of this narrow level stays in it, with the companion.

	The level comes through the ordinary loader, so this also proves that a loaded level
	tells the session its own width.
**/
private function checkFlyerAtEastSide(maps:CompanionMaps, registry:RuntimeContentRegistry):Int {
	final walk = following(maps, registry, 6.5, 23.5);
	if (walk == null || walk.session.levelWidth() != World.COMPACT_WIDTH)
		return 684;
	walk.session.setPlayerMovement(CharacterMovementPolicy.MayFly);
	if (!walk.session.togglePlayerFlight())
		return 685;
	walk.climb = 1;
	walk.wait(80);
	walk.climb = 0;
	if (walk.player().y < 17.0)
		return 686;
	for (tick in 0...500) {
		// The player goes east in the sky, and then down along the east side.
		walk.climb = tick < 200 ? 0 : -1;
		walk.tick(1.0, 0.0);
		if (walk.player().x > World.COMPACT_WIDTH - 0.29)
			return 687;
		if (walk.friend().body.x > World.COMPACT_WIDTH - 0.29 || walk.friend().body.y > 15.0 || walk.wasInsideSolid)
			return 688;
	}
	return walk.player().x > World.COMPACT_WIDTH - 0.7 && walk.player().y < 1.01 ? 0 : 689;
}

/** The companion never slows the player, leaves the player's place, and leaves the line of work. */
private function checkGiveWay(maps:CompanionMaps, registry:RuntimeContentRegistry):Int {
	final walk = following(maps, registry, 16.5, 23.5);
	final alone = open(maps.plain(), registry);
	if (walk == null || alone == null)
		return 430;
	final other = new CompanionWalk(alone);
	other.place(18.5, 23.5);
	walk.place(18.5, 23.5);
	walk.ticks = 0;
	walk.walkTo(24.5, 23.5);
	other.walkTo(24.5, 23.5);
	walk.wait(40);
	other.wait(40);
	// Walk back, straight through the place where the companion rests.
	walk.walkTo(17.5, 23.5);
	other.walkTo(17.5, 23.5);
	if (walk.ticks != other.ticks || walk.player().x != other.player().x || walk.player().z != other.player().z)
		return 431;
	walk.wait(30);
	if (walk.distance() < 0.9)
		return 432;
	// Looking is not enough to send the companion away, but work is.
	walk.wait(60);
	final looked = walk.friend().body;
	walk.lookX = looked.x - walk.player().x;
	walk.lookZ = looked.z - walk.player().z;
	walk.wait(30);
	if (walk.friend().body.x != looked.x || walk.friend().body.z != looked.z)
		return 433;
	walk.working = true;
	walk.wait(1);
	walk.working = false;
	if (walk.friend().activity != GivingWay)
		return 435;
	walk.wait(40);
	return (walk.ahead() < 0.0 || walk.aside() >= 0.9) && walk.distance() >= 0.9 ? 0 : 434;
}

/** The companion does not stop in a doorway, and it catches up when the doorway closes. */
private function checkDoorway(maps:CompanionMaps, registry:RuntimeContentRegistry):Int {
	final walk = following(maps, registry, 15.5, 24.5);
	if (walk == null)
		return 440;
	for (x in 0...32)
		if (x != 15)
			walk.block(x, 20, 3);
	walk.walkTo(15.5, 17.9);
	walk.wait(60);
	if (walk.caughtUp || walk.friend().body.z > 19.7)
		return 441;
	walk.walkTo(15.5, 24.5);
	walk.wait(60);
	// Ask twice, so that it follows again. Then the player is on the other side of a closed way.
	walk.faceFriend();
	walk.session.askCompanion(walk.lookX, walk.lookZ);
	if (walk.friend().order != StayHere)
		return 442;
	walk.faceFriend();
	walk.session.askCompanion(walk.lookX, walk.lookZ);
	walk.place(15.5, 18.5);
	walk.block(15, 20, 3);
	walk.walkTo(15.5, 14.5);
	walk.wait(120);
	if (!walk.caughtUp)
		return 443;
	return walk.friend().body.z < 20.0 && walk.distance() <= 3.5 && !walk.wasInsideSolid ? 0 : 444;
}

/** An order to stay survives a long walk. */
private function checkStay(maps:CompanionMaps, registry:RuntimeContentRegistry):Int {
	final active = open(maps.withCompanion(18.5, 20.5), registry);
	if (active == null)
		return 450;
	final walk = new CompanionWalk(active);
	walk.place(16.5, 20.5);
	walk.walkTo(28.5, 28.5);
	walk.walkTo(5.5, 28.5);
	walk.wait(100);
	final friend = walk.friend();
	return friend.body.x == 18.5 && friend.body.z == 20.5 && !walk.caughtUp ? 0 : 451;
}

/** An enemy beside the companion ignores it, and the companion is no character at all. */
private function checkNeverTarget(maps:CompanionMaps, registry:RuntimeContentRegistry):Int {
	final guarded = open(maps.withEnemyBeside(24.5, 26.5), registry);
	final unguarded = open(maps.withEnemy(24.5, 26.5), registry);
	if (guarded == null || unguarded == null)
		return 460;
	final walk = new CompanionWalk(guarded);
	final session = guarded.session();
	final controllers = session.actorControllerStateSnapshots();
	final other = unguarded.session().actorControllerStateSnapshots();
	if (controllers.length != other.length)
		return 461;
	final snapshot = session.caxeFlowSnapshot();
	if (snapshot == null || snapshot.actors.length != controllers.length + 1)
		return 462;
	for (tick in 0...200) {
		walk.wait(1);
		session.stepAuthoredActorControllers(tick, CharacterDamagePolicy.Survival);
		for (controller in session.actorControllerStateSnapshots())
			if (controller.phase == ActorControllerPhase.Chasing || controller.phase == ActorControllerPhase.Windup)
				return 463;
	}
	final friend = walk.friend();
	return friend.body.x == 25.5 && friend.body.z == 26.5 ? 0 : 464;
}

/** A block can go where the companion sits. The companion moves to free ground beside it. */
private function checkPlacedBlock(maps:CompanionMaps, registry:RuntimeContentRegistry):Int {
	final active = open(maps.withCompanion(18.5, 20.5), registry);
	if (active == null)
		return 470;
	final walk = new CompanionWalk(active);
	walk.place(16.5, 20.5);
	walk.wait(5);
	if (!walk.session.placeTerrain(World.coord(18, 1, 20), Dirt))
		return 471;
	walk.wait(30);
	final friend = walk.friend();
	final movedX = friend.body.x - 18.5;
	final movedZ = friend.body.z - 20.5;
	if (friend.order != StayHere || walk.isInsideSolid() || movedX * movedX + movedZ * movedZ > 2.1)
		return 472;
	return movedX != 0.0 || movedZ != 0.0 || friend.body.y > 1.9 ? 0 : 473;
}

/** The companion goes through a doorway and through a loading screen, with its order. */
private function checkLevelExits(maps:CompanionMaps, registry:RuntimeContentRegistry):Int {
	for (prepared in [true, false])
		for (stays in [true, false]) {
			final active = open(maps.withCompanion(18.5, 20.5), registry);
			if (active == null)
				return 480;
			// The next level has its own companion, which must not become a second one.
			final early = prepared ? stage(maps.withCompanion(28.5, 28.5), registry, 2) : null;
			final walk = new CompanionWalk(active);
			walk.place(16.5, 20.5);
			walk.wait(2);
			walk.session.askCompanion(1.0, 0.0);
			if (stays)
				walk.session.askCompanion(1.0, 0.0);
			walk.walkTo(8.5, 24.5);
			final next = prepared ? early : stage(maps.withCompanion(28.5, 28.5), registry, 2);
			if (next == null || !moveTo(active, next))
				return 481;
			final arrived = new CompanionWalk(active);
			if (arrived.friend().order != (stays ? StayHere : FollowPlayer) || !arrived.friend().met)
				return 482;
			if (arrived.distance() > 2.0 || arrived.isInsideSolid())
				return 483;
			arrived.wait(40);
			if (arrived.distance() > 3.5 || arrived.isInsideSolid())
				return 484;
			// A level without its own companion receives the same one.
			final last = stage(maps.plain(), registry, 3);
			if (last == null || !moveTo(active, last) || active.session().view().companion == null)
				return 485;
		}

	// Before the first request, the companion of the next level waits at its own place.
	final unmet = open(maps.withCompanion(18.5, 20.5), registry);
	final home = stage(maps.withCompanion(28.5, 28.5), registry, 2);
	if (unmet == null || home == null || !moveTo(unmet, home))
		return 486;
	final waiting = unmet.session().view().companion;
	if (waiting == null || waiting.body.x != 28.5 || waiting.body.z != 28.5)
		return 487;
	// It is still not lost when the next level has none.
	final empty = stage(maps.plain(), registry, 3);
	return empty == null || !moveTo(unmet, empty) || unmet.session().view().companion == null ? 488 : 0;
}

/** An arrival point inside blocks still gives the companion a free place. */
private function checkArrivalInsideBlocks(maps:CompanionMaps, registry:RuntimeContentRegistry):Int {
	final active = open(maps.withCompanion(3.5, 5.5), registry);
	final next = stage(maps.plain(), registry, 2);
	if (active == null || next == null)
		return 490;
	for (x in 0...4)
		for (z in 1...6)
			for (height in 1...4)
				if (!next.session().replaceTerrainDuringLoad(World.coord(x, height, z), Bedrock))
					return 491;
	if (!moveTo(active, next))
		return 492;
	final walk = new CompanionWalk(active);
	if (walk.isInsideSolid())
		return 493;
	walk.wait(60);
	return !walk.wasInsideSolid && walk.player().y > 3.9 && walk.friend().body.y > 3.9 && walk.distance() <= 3.5 ? 0 : 494;
}

/** The companion waits on dry ground while the player swims, and then comes along. */
private function checkWater(maps:CompanionMaps, registry:RuntimeContentRegistry):Int {
	final walk = following(maps, registry, 12.5, 20.5, true);
	if (walk == null)
		return 500;
	if (!walk.walkTo(17.5, 20.5))
		return 501;
	walk.wait(100);
	if (walk.wasWet || walk.caughtUp || walk.friend().body.x > 16.0)
		return 502;
	if (!walk.walkTo(24.5, 20.5))
		return 503;
	walk.wait(80);
	if (walk.wasWet || walk.friend().body.x < 20.0 || walk.distance() > 3.5)
		return 504;

	// A companion that a level puts into water moves to dry ground at once.
	final wet = open(maps.withCompanionAndRiver(16.5, 20.5), registry);
	if (wet == null)
		return 505;
	final rescued = new CompanionWalk(wet);
	rescued.wait(30);
	return observeWater(wet.session().worldView(), rescued.friend().body).feetWet ? 506 : 0;
}

/** A defeated player gets no purr. After the return, a following companion is there again. */
private function checkDefeat(maps:CompanionMaps, registry:RuntimeContentRegistry):Int {
	final walk = following(maps, registry, 24.5, 24.5);
	if (walk == null)
		return 510;
	final hurt = walk.session.damageCharacter({
		target: walk.session.view().localPlayer.id,
		amount: MAX_HEALTH,
		cause: CharacterDamageCause.Environment
	});
	if (!hurt.defeated)
		return 511;
	walk.wait(PURR_TICKS + 20);
	walk.faceFriend();
	if (walk.friend().activity == Purring
		|| walk.friend().order != FollowPlayer
		|| walk.distance() > walk.friend().profile.reach
		|| walk.session.companionInteractionAvailable(walk.lookX, walk.lookZ))
		return 512;
	walk.place(5.5, 14.5);
	walk.wait(80);
	return walk.caughtUp && walk.distance() <= 3.5 && walk.friend().order == FollowPlayer ? 0 : 513;
}

/** Test Play in the editor has its own companion, so the adventure keeps its state. */
private function checkEditorTestPlay(maps:CompanionMaps, registry:RuntimeContentRegistry):Int {
	final walk = following(maps, registry, 16.5, 23.5);
	if (walk == null)
		return 520;
	final before = walk.friend();
	final runtime = new EditorTestPlayRuntime(registry, registry, new ContentGenerationSequence());
	switch runtime.start({
		canonical: maps.withCompanion(18.5, 20.5),
		playerOptions: {
			entityId: EntityId.fromValidatedStorageCode(1),
			initialHealth: MAX_HEALTH,
			aquaticProfile: registry.defaultAquaticProfile()
		}
	}) {
		case EditorTestPlayStarted:
		case EditorTestPlayRejected(_):
			return 521;
	}
	final level = runtime.level();
	if (level == null)
		return 522;
	level.session().stepCompanion(0.0, 1.0, false);
	final tested = level.session().view().companion;
	if (tested == null || tested.order != StayHere)
		return 523;
	runtime.stop();
	final after = walk.friend();
	return after.order == FollowPlayer && after.body.x == before.body.x && after.body.z == before.body.z ? 0 : 524;
}

/** A calm player hears a purr, sooner beside a checkpoint, and it ends with the calm. */
private function checkPurr(maps:CompanionMaps, registry:RuntimeContentRegistry):Int {
	for (checkpoint in [false, true]) {
		final active = open(checkpoint ? maps.withCompanionAndCheckpoint(18.5, 20.5) : maps.withCompanion(18.5, 20.5), registry);
		if (active == null)
			return 530;
		final walk = new CompanionWalk(active);
		walk.place(17.0, 20.5);
		final wanted = checkpoint ? CHECKPOINT_PURR_TICKS : PURR_TICKS;
		walk.wait(wanted - 10);
		if (walk.friend().activity != Resting)
			return 531;
		walk.wait(20);
		if (walk.friend().activity != Purring || companionText(walk.friend(), true, true) != "purr")
			return 532;
		walk.working = true;
		walk.wait(1);
		walk.working = false;
		if (walk.friend().activity != Resting)
			return 533;
		// Far away, the player has no purr, also not beside a checkpoint.
		walk.walkTo(12.5, 24.5);
		walk.wait(PURR_TICKS + 20);
		if (walk.friend().activity != Resting)
			return 534;
	}
	return 0;
}

/** The same walk gives the same state, number by number. */
private function checkRepeatable(maps:CompanionMaps, registry:RuntimeContentRegistry):Int {
	final states:Array<CompanionState> = [];
	for (_ in 0...2) {
		final walk = following(maps, registry, 16.5, 23.5);
		if (walk == null)
			return 540;
		walk.walkTo(26.5, 16.5);
		walk.walkTo(8.5, 18.5);
		walk.wait(7);
		states.push(walk.friend());
	}
	final first = states[0];
	final second = states[1];
	if (first.trail.length != second.trail.length)
		return 541;
	for (index in 0...first.trail.length)
		if (first.trail[index].x != second.trail[index].x || first.trail[index].z != second.trail[index].z)
			return 542;
	return first.body.x == second.body.x
		&& first.body.y == second.body.y
		&& first.body.z == second.body.z
		&& first.activity == second.activity
		&& first.activityTicks == second.activityTicks
		&& first.calmTicks == second.calmTicks
		&& first.stuckTicks == second.stuckTicks
		&& first.facingX == second.facingX
		&& first.facingZ == second.facingZ ? 0 : 543;
}

/** A level cannot have two companions, and no rule can wait for the defeat of one. */
private function checkInvalidLevels(maps:CompanionMaps, registry:RuntimeContentRegistry):Int {
	if (load(maps.withTwoCompanions(), registry, 1) != null)
		return 550;
	if (load(maps.withDefeatRule(false), registry, 1) != null)
		return 551;
	return load(maps.withDefeatRule(true), registry, 1) == null ? 552 : 0;
}

/** Each direction selects its own picture, and every picture has its feet on the ground. */
private function checkLooks(maps:CompanionMaps, registry:RuntimeContentRegistry):Int {
	final walk = following(maps, registry, 16.5, 23.5);
	if (walk == null)
		return 560;
	walk.walkTo(26.5, 23.5);
	final friend = walk.friend();
	if (friend.activity != Walking || friend.facingX < 0.9)
		return 561;
	// The companion walks along positive X. A view along negative Z has positive X on its right.
	final right = companionLook(friend, 0.0, -1.0);
	final left = companionLook(friend, 0.0, 1.0);
	final away = companionLook(friend, 1.0, 0.0);
	final toward = companionLook(friend, -1.0, 0.0);
	if (right == null || left == null || away == null || toward == null)
		return 562;
	if (right.pose != WalkingRightPose || right.mirrored || left.pose != WalkingRightPose || !left.mirrored)
		return 563;
	if (away.pose != WalkingAwayPose || toward.pose != WalkingTowardPose)
		return 564;
	for (pose in [
		SittingPose,
		WalkingTowardPose,
		WalkingAwayPose,
		WalkingRightPose,
		HoppingPose,
		PurringPose
	]) {
		final sprite = registry.companionSprite(friend.profile.type, pose);
		if (sprite == null || sprite.size <= 0.0 || sprite.size > 1.2 || sprite.emptyBelow < 0.0 || sprite.emptyBelow >= 0.5)
			return 565;
	}
	return 0;
}

/**
	After a walk, a following companion comes once into the view of a quiet player and purrs there.

	It is not on the line of the crosshair, it does not circle when the player looks
	around, and it follows again when the player goes on.
**/
private function checkPurrInView(maps:CompanionMaps, registry:RuntimeContentRegistry):Int {
	final walk = following(maps, registry, 16.5, 28.5);
	if (walk == null)
		return 570;
	walk.walkTo(16.5, 18.5);
	walk.wait(PURR_TICKS + 40);
	if (walk.friend().activity != Purring || walk.ahead() < 2.7 || walk.aside() < 1.2 || walk.aside() > walk.ahead())
		return 571;
	if (walk.wasInsideSolid || walk.caughtUp || !walk.session.companionInteractionAvailable(walk.lookX, walk.lookZ))
		return 572;
	// The player looks around. The companion has found its place and stays there.
	final place = walk.friend().body;
	walk.lookZ = 1.0;
	walk.wait(PURR_TICKS);
	if (walk.friend().body.x != place.x || walk.friend().body.z != place.z)
		return 573;
	walk.walkTo(16.5, 27.5);
	return walk.distance() <= 4.0 && walk.friend().activity == Walking ? 0 : 574;
}

/** With a wall ahead, the companion uses a nearer place, and in front of a wall it stays behind the player. */
private function checkPurrWithLittleRoom(maps:CompanionMaps, registry:RuntimeContentRegistry):Int {
	for (near in [false, true]) {
		final walk = following(maps, registry, 16.5, 28.5);
		if (walk == null)
			return 580;
		for (x in 5...28)
			walk.block(x, 14, 3);
		walk.walkTo(16.5, near ? 15.7 : 17.7);
		walk.wait(PURR_TICKS + 10);
		final friend = walk.friend();
		if (friend.activity != Purring || walk.wasInsideSolid || walk.distance() > 3.5)
			return 581;
		final seen = companionInView(friend, walk.player(), walk.lookX, walk.lookZ);
		if (seen == near || (!near && walk.ahead() < 1.7))
			return 582;
		// A purr that the player cannot see has no text, and neither has a request.
		if (companionText(friend, false, seen) != (near ? "" : "purr") || companionText(friend, true, false) != "")
			return 583;
	}
	return 0;
}

/** A pillar before the player hides both places, and a player who walks on ends the walk into view. */
private function checkNoWayIntoView(maps:CompanionMaps, registry:RuntimeContentRegistry):Int {
	final hidden = following(maps, registry, 16.5, 28.5);
	final called = following(maps, registry, 16.5, 28.5);
	if (hidden == null || called == null)
		return 584;
	hidden.block(16, 17, 3);
	hidden.walkTo(16.5, 18.6);
	hidden.wait(PURR_TICKS + 10);
	if (hidden.ahead() > 0.0 || hidden.friend().activity != Purring)
		return 585;
	called.walkTo(16.5, 18.5);
	for (_ in 0...60)
		if (called.friend().activity != ComingIntoView)
			called.wait(1);
	if (called.friend().activity != ComingIntoView)
		return 586;
	called.walkTo(16.5, 19.0);
	return called.friend().activity != ComingIntoView ? 0 : 587;
}

/** A player who moves or stands in water gets no purr. */
private function checkNoPurr(maps:CompanionMaps, registry:RuntimeContentRegistry):Int {
	final active = open(maps.withCompanion(18.5, 20.5), registry);
	final river = open(maps.withCompanionAndRiver(15.4, 20.5), registry);
	if (active == null || river == null)
		return 590;
	final walk = new CompanionWalk(active);
	walk.place(17.0, 20.5);
	for (_ in 0...20) {
		walk.walkTo(17.0, 21.5);
		walk.walkTo(17.0, 19.5);
	}
	if (walk.ticks < PURR_TICKS * 2 || walk.purred)
		return 591;
	final swim = new CompanionWalk(river);
	swim.place(16.6, 20.5);
	swim.wait(PURR_TICKS * 2);
	return observeWater(swim.session.worldView(), swim.player()).feetWet && swim.distance() < 2.0 && !swim.purred ? 0 : 592;
}

/** The companion leaves a door opening free, wherever the player stops behind it. */
private function checkBesideDoorway(maps:CompanionMaps, registry:RuntimeContentRegistry):Int {
	final walk = following(maps, registry, 15.5, 24.5);
	if (walk == null)
		return 600;
	for (x in 0...32)
		if (x != 15)
			walk.block(x, 20, 3);
	for (step in 0...16) {
		walk.walkTo(15.5, 24.5);
		walk.wait(60);
		walk.walkTo(15.5, 19.6 - step * 0.1);
		walk.wait(28);
		final z = walk.friend().body.z;
		if ((z > 19.71 && z < 21.29) || walk.distance() < 0.9)
			return 601;
	}
	return 0;
}

/** The companion hears a player within its reach, also from a pit two blocks deep, and not from farther away. */
private function checkHearing(maps:CompanionMaps, registry:RuntimeContentRegistry):Int {
	final active = open(maps.withCompanion(18.5, 20.5), registry);
	if (active == null)
		return 610;
	final walk = new CompanionWalk(active);
	final session = walk.session;
	final reach = walk.friend().profile.reach;
	walk.place(18.5 - reach + 0.1, 20.5);
	if (!session.companionInteractionAvailable(1.0, 0.0))
		return 611;
	walk.place(18.5 - reach - 0.1, 20.5);
	if (session.companionInteractionAvailable(1.0, 0.0))
		return 612;
	walk.placeAt(16.5, 5.0, 20.5);
	if (session.companionInteractionAvailable(1.0, 0.0))
		return 613;
	walk.placeAt(16.5, 3.0, 20.5);
	if (!session.companionInteractionAvailable(1.0, 0.0))
		return 614;
	// At the player's own feet it hears, but the player cannot see it.
	walk.place(18.4, 20.5);
	return session.companionInteractionAvailable(-1.0, 0.0) && !companionInView(walk.friend(), walk.player(), 1.0, 0.0) ? 0 : 615;
}

/** The companion gives its place to a player who comes to it, before they meet and also afterwards. */
private function checkOwnPlace(maps:CompanionMaps, registry:RuntimeContentRegistry):Int {
	final walk = following(maps, registry, 16.5, 20.5);
	if (walk == null)
		return 620;
	walk.wait(5);
	walk.walkTo(14.5, 20.5);
	if (walk.gaveWayAt < 1.0)
		return 621;
	final again = following(maps, registry, 16.5, 20.5);
	if (again == null)
		return 622;
	again.place(again.friend().body.x, again.friend().body.z);
	again.wait(15);
	return again.distance() >= 0.9 ? 0 : 623;
}

/** A catch-up begins beyond 12 blocks, and it ends neither in water nor behind a wall. */
private function checkCatchUpPlaces(maps:CompanionMaps, registry:RuntimeContentRegistry):Int {
	final far = following(maps, registry, 6.5, 20.5);
	if (far == null)
		return 630;
	far.place(14.5, 20.5);
	far.wait(2);
	if (far.friend().activity != Walking)
		return 631;
	far.place(24.5, 20.5);
	far.wait(2);
	if (far.friend().activity != CatchingUp)
		return 632;
	// First a short jump out of sight, then nothing, and no slide to the new place.
	if (companionLook(far.friend(), 1.0, 0.0) == null)
		return 633;
	far.wait(CATCH_UP_TICKS - 3);
	if (companionLook(far.friend(), 1.0, 0.0) != null)
		return 634;
	while (far.friend().activity == CatchingUp)
		far.wait(1);
	if (far.friend().previous.x != far.friend().body.x || far.distance() > 2.0 || far.ahead() > 0.1)
		return 635;

	// The river is behind the player's back.
	final shore = following(maps, registry, 5.5, 20.5, true);
	if (shore == null)
		return 636;
	shore.place(20.6, 20.5);
	shore.lookX = 1.0;
	shore.lookZ = 0.0;
	shore.wait(30);
	if (!shore.caughtUp || shore.wasWet || shore.friend().body.x < 20.0)
		return 637;

	// The player stands with the back to the thin closed door, between two walls. Behind the
	// door is the only free ground, but no way. The companion must walk and not appear there.
	final niche = following(maps, registry, 26.5, 3.5);
	if (niche == null)
		return 638;
	for (z in [1, 2, 4, 5])
		niche.block(3, z, 3);
	niche.place(3.9, 3.5);
	niche.lookX = -1.0;
	niche.lookZ = 0.0;
	niche.wait(30);
	return niche.friend().body.x > 12.0 ? 0 : 639;
}

/** An authored door stops the companion, and it opens for the companion in the same tick. */
private function checkAuthoredDoor(maps:CompanionMaps, registry:RuntimeContentRegistry):Int {
	for (opens in [false, true]) {
		final active = open(maps.withCompanionAndDoor(6.5, 3.5), registry);
		if (active == null)
			return 640;
		final walk = new CompanionWalk(active);
		walk.place(8.5, 3.5);
		walk.wait(2);
		walk.session.askCompanion(-1.0, 0.0);
		walk.place(1.5, 3.5);
		walk.wait(20);
		final waiting = walk.friend().body.x;
		if (walk.friend().activity != Walking || waiting < 5.0 || waiting > 5.3)
			return 641;
		if (opens) {
			if (!walk.session.interactWithStatefulObject(new ScenarioId("note.farewell")))
				return 642;
			walk.wait(1);
			if (walk.friend().body.x >= waiting)
				return 643;
			walk.wait(30);
			if (walk.caughtUp || walk.friend().body.x > 4.0)
				return 644;
		} else {
			while (!walk.caughtUp && walk.ticks < 200) {
				walk.wait(1);
				if (walk.friend().body.x < 5.0)
					return 645;
			}
			walk.wait(20);
			if (walk.friend().body.x > 4.0)
				return 646;
		}
	}
	return 0;
}

/** The companion climbs one block without a catch-up, and it falls when its ground is gone. */
private function checkSteps(maps:CompanionMaps, registry:RuntimeContentRegistry):Int {
	final walk = following(maps, registry, 14.5, 20.5);
	if (walk == null)
		return 650;
	for (x in 16...24)
		for (z in 17...24)
			walk.block(x, z, 1);
	walk.placeAt(19.5, 2.0, 20.5);
	walk.wait(60);
	if (walk.caughtUp || walk.friend().body.y < 1.99)
		return 651;
	walk.faceFriend();
	walk.session.askCompanion(walk.lookX, walk.lookZ);
	for (x in 16...24)
		for (z in 17...24)
			if (!walk.session.replaceTerrainDuringLoad(World.coord(x, 1, z), Air))
				return 652;
	walk.wait(30);
	return walk.friend().order == StayHere && walk.friend().body.y < 1.01 ? 0 : 653;
}

/**
	A restart of a later level keeps the companion and the order that she had on arrival.

	The player changes the order after the arrival, so the check also finds a restart
	that uses the present values. The level is tested with and without its own companion.
**/
private function checkRestart(maps:CompanionMaps, registry:RuntimeContentRegistry):Int {
	for (hasOwn in [true, false])
		for (stays in [true, false]) {
			final active = open(maps.withCompanion(18.5, 20.5), registry);
			final second = hasOwn ? maps.withCompanion(28.5, 28.5) : maps.plain();
			final arrival = stage(second, registry, 2);
			final again = stage(second, registry, 3);
			if (active == null || arrival == null || again == null)
				return 660;
			final adventure = levelStart(active.session().view(), [], Inventory.empty());
			final first = new CompanionWalk(active);
			first.place(16.5, 20.5);
			first.wait(2);
			first.session.askCompanion(1.0, 0.0);
			if (stays)
				first.session.askCompanion(1.0, 0.0);
			final present = levelStart(active.session().view(), [], Inventory.empty());
			final order = stays ? StayHere : FollowPlayer;
			if (first.friend().order != order || !begin(active, arrival, present))
				return 661;
			final broken = new CompanionWalk(active);
			broken.wait(20);
			broken.faceFriend();
			broken.session.askCompanion(broken.lookX, broken.lookZ);
			if (broken.friend().order == order)
				return 662;
			if (!begin(active, again, menuStart(present, adventure, true, false)))
				return 663;
			final restarted = new CompanionWalk(active);
			if (!restarted.friend().met || restarted.friend().order != order)
				return 664;
			if (restarted.distance() > 2.0 || restarted.isInsideSolid())
				return 665;
		}
	return 0;
}

/** A restart of the level where she was first met gives back that level's companion, at her own place. */
private function checkRestartWhereMet(maps:CompanionMaps, registry:RuntimeContentRegistry):Int {
	final map = maps.withCompanion(18.5, 20.5);
	final active = open(map, registry);
	final again = stage(map, registry, 2);
	if (active == null || again == null)
		return 670;
	final adventure = levelStart(active.session().view(), [], Inventory.empty());
	final walk = new CompanionWalk(active);
	walk.place(16.5, 20.5);
	walk.wait(2);
	walk.session.askCompanion(1.0, 0.0);
	walk.walkTo(8.5, 24.5);
	if (!walk.friend().met || !begin(active, again, menuStart(adventure, adventure, true, true)))
		return 671;
	return isUnmetAt(active.session(), 18.5, 20.5) ? 0 : 672;
}

/**
	A new adventure never brings the companion of an old one; a jump to another level does.

	Only a developer build can choose another level in the menu. That jump stays in the
	same adventure, so the companion comes along, as through an ordinary level exit.
**/
private function checkNewAdventure(maps:CompanionMaps, registry:RuntimeContentRegistry):Int {
	final map = maps.withCompanion(18.5, 20.5);
	final active = open(map, registry);
	final other = stage(maps.withCompanion(28.5, 28.5), registry, 2);
	final first = stage(map, registry, 3);
	if (active == null || other == null || first == null)
		return 680;
	final adventure = levelStart(active.session().view(), [], Inventory.empty());
	final walk = new CompanionWalk(active);
	walk.place(16.5, 20.5);
	walk.wait(2);
	walk.session.askCompanion(1.0, 0.0);
	final present = levelStart(active.session().view(), [], Inventory.empty());
	if (!begin(active, other, menuStart(present, adventure, false, false)))
		return 681;
	final jumped = new CompanionWalk(active);
	if (!jumped.friend().met || jumped.friend().order != FollowPlayer || jumped.distance() > 2.0)
		return 682;
	if (!begin(active, first, menuStart(present, adventure, false, true)))
		return 683;
	return isUnmetAt(active.session(), 18.5, 20.5) ? 0 : 684;
}

/** True when the level's own companion waits at its authored place, before the first meeting. */
private function isUnmetAt(session:GameSession, x:Float, z:Float):Bool {
	final friend = session.view().companion;
	return friend != null && !friend.met && friend.order == StayHere && friend.body.x == x && friend.body.z == z;
}

/** Start a level in which the companion already follows a player who stands two blocks to the left. */
private function following(maps:CompanionMaps, registry:RuntimeContentRegistry, x:Float, z:Float, river:Bool = false):Null<CompanionWalk> {
	final active = open(river ? maps.withCompanionAndRiver(x - 2.0, z) : maps.withCompanion(x - 2.0, z), registry);
	if (active == null)
		return null;
	final walk = new CompanionWalk(active);
	walk.place(x, z);
	walk.wait(3);
	active.session().askCompanion(-1.0, 0.0);
	return walk.friend().order == FollowPlayer ? walk : null;
}

/**
	Builds the level texts of this probe from one flat map.

	Objects must be in the order of their IDs, so each addition goes before one known
	object of the map.
**/
private final class CompanionMaps {
	final base:String;
	final type:String;

	public function new(base:String, type:String) {
		this.base = base;
		this.type = type;
	}

	public function plain():Bytes
		return Bytes.ofString(base);

	public function withCompanion(x:Float, z:Float):Bytes
		return Bytes.ofString(with(base, "door.vault", object("companion.friend", type, x, z)));

	public function withTwoCompanions():Bytes
		return Bytes.ofString(with(base, "door.vault", object("companion.friend", type, 18.5, 20.5) + object("companion.other", type, 20.5, 20.5)));

	public function withCompanionAndRiver(x:Float, z:Float):Bytes
		return Bytes.ofString(swap(with(base, "door.vault", object("companion.friend", type, x, z)), "volume 30 1 30 1 1 1", "volume 16 1 0 4 1 32"));

	public function withCompanionAndCheckpoint(x:Float, z:Float):Bytes
		return Bytes.ofString(with(with(base, "door.vault", object("companion.friend", type, x, z)), "companion.friend",
			'object checkpoint.rest\n  tag rest\n  placement checkpoint ${milli(x)} 1000 ${milli(z + 1.0)} 0\nend object\n'));

	/** The gift rule opens the sealed door instead of leaving the level. */
	public function withCompanionAndDoor(x:Float, z:Float):Bytes
		return Bytes.ofString(swap(with(base, "door.vault", object("companion.friend", type, x, z)), "do campaign-exit next-level",
			"do set-object-state door.vault caxecraft:open"));

	public function withEnemy(x:Float, z:Float):Bytes
		return Bytes.ofString(with(base, "guide.nia", object("enemy.near", "caxecraft:mossling", x, z)));

	public function withEnemyBeside(x:Float, z:Float):Bytes
		return Bytes.ofString(with(with(base, "guide.nia", object("enemy.near", "caxecraft:mossling", x, z)), "door.vault",
			object("companion.friend", type, x + 1.0, z)));

	/** Let one rule wait for the defeat of the enemy, or of the companion. */
	public function withDefeatRule(ofEnemy:Bool):Bytes {
		final both = with(with(base, "guide.nia", object("enemy.near", "caxecraft:mossling", 24.5, 26.5)), "door.vault",
			object("companion.friend", type, 18.5, 20.5));
		return Bytes.ofString(swap(both, "when interact note.farewell", "when entity-defeated " + (ofEnemy ? "enemy.near" : "companion.friend")));
	}

	static function object(id:String, type:String, x:Float, z:Float):String
		return 'object $id\n  tag friend\n  placement entity $type ${milli(x)} 1000 ${milli(z)} 0\nend object\n';

	static function with(text:String, before:String, added:String):String {
		final marker = 'object $before\n';
		return swap(text, marker, added + marker);
	}

	/** Change the first match. `StringTools.replace` would add array joining to the checked runtime. */
	static function swap(text:String, old:String, changed:String):String {
		final at = text.indexOf(old);
		if (at < 0)
			throw "the check could not find its marker";
		return text.substring(0, at) + changed + text.substring(at + old.length);
	}

	static function milli(value:Float):Int
		return Std.int(value * 1000.0);
}

/**
	One player who walks through one level with the calls that `CaxecraftApp` makes.

	It also records facts that must hold in every tick, not only at the end.
**/
private final class CompanionWalk {
	public final session:GameSession;
	public var lookX:Float = 0.0;
	public var lookZ:Float = -1.0;
	public var working:Bool = false;

	/** True while the player holds the run key. */
	public var running:Bool = false;

	/** One holds Jump, minus one holds the button for down, and zero holds neither. */
	public var climb:Int = 0;

	/** Greatest distance to the companion so far. */
	public var farthest:Float = 0.0;

	/** False leaves out the companion call, to prove that it changes nothing for a level without one. */
	public var stepsCompanion:Bool = true;

	public var ticks:Int = 0;
	public var caughtUp:Bool = false;
	public var wasInsideSolid:Bool = false;
	public var wasWet:Bool = false;
	public var purred:Bool = false;

	/** Distance at which the companion began to give way, or zero. */
	public var gaveWayAt:Float = 0.0;

	public function new(active:ActivePlayableLevel)
		this.session = active.session();

	public function player():CharacterBody
		return session.view().localPlayer.body;

	/** Read the companion of this level. A level without one is a defect of the check. */
	public function friend():CompanionState {
		final found = session.view().companion;
		if (found == null)
			throw "the companion is lost";
		return found;
	}

	public function distance():Float {
		final x = friend().body.x - player().x;
		final z = friend().body.z - player().z;
		return Math.sqrt(x * x + z * z);
	}

	/** Distance of the companion in the view direction. Negative means behind the player. */
	public function ahead():Float
		return (friend().body.x - player().x) * lookX + (friend().body.z - player().z) * lookZ;

	/** Distance of the companion from the line of the crosshair. */
	public function aside():Float {
		final side = (friend().body.x - player().x) * lookZ - (friend().body.z - player().z) * lookX;
		return side < 0.0 ? -side : side;
	}

	public function faceFriend():Void {
		lookX = friend().body.x - player().x;
		lookZ = friend().body.z - player().z;
	}

	public function isInsideSolid():Bool
		return !fits(session.worldView(), [], friend().body);

	public function place(x:Float, z:Float):Void
		placeAt(x, 1.0, z);

	public function placeAt(x:Float, y:Float, z:Float):Void
		session.reviveLocalPlayerAt(createBody(x, y, z));

	/** Build a bedrock pillar on the floor. */
	public function block(x:Int, z:Int, height:Int):Void
		for (y in 1...height + 1)
			if (!session.replaceTerrainDuringLoad(World.coord(x, y, z), Bedrock))
				throw "the check could not build its wall";

	public function wait(count:Int):Void
		for (_ in 0...count)
			tick(0.0, 0.0);

	/** Walk in a straight line and look forward. False means that something stopped the player. */
	public function walkTo(x:Float, z:Float):Bool {
		for (_ in 0...400) {
			final toX = x - player().x;
			final toZ = z - player().z;
			final left = Math.sqrt(toX * toX + toZ * toZ);
			if (left < 0.15)
				return true;
			lookX = toX / left;
			lookZ = toZ / left;
			tick(lookX, lookZ);
		}
		return false;
	}

	public function tick(moveX:Float, moveZ:Float):Void {
		session.tick({
			intent: aquaticInput(moveX, moveZ, climb > 0, running || climb < 0, running),
			damagePolicy: CharacterDamagePolicy.Survival,
			waterUpdateBudget: 0,
			inventory: Inventory.empty()
		});
		ticks++;
		if (stepsCompanion)
			session.stepCompanion(lookX, lookZ, working);
		final found = session.view().companion;
		if (found == null)
			return;
		if (distance() > farthest)
			farthest = distance();
		if (found.activity == CatchingUp)
			caughtUp = true;
		if (found.activity == Purring)
			purred = true;
		if (found.activity == GivingWay && gaveWayAt == 0.0)
			gaveWayAt = distance();
		if (isInsideSolid())
			wasInsideSolid = true;
		if (observeWater(session.worldView(), found.body).feetWet)
			wasWet = true;
	}
}

/** Publish one level and take the player's belongings there, as the application does. */
private function moveTo(active:ActivePlayableLevel, next:StagedPlayableLevel):Bool {
	return begin(active, next, levelStart(active.session().view(), [], Inventory.empty()));
}

/** Publish the next level and give the player the values of one level start. */
private function begin(active:ActivePlayableLevel, next:StagedPlayableLevel, start:LevelStart):Bool {
	switch active.publishStaged(next) {
		case PlayableLevelPublished(_, _):
		case PlayableLevelPublicationRejected(_):
			return false;
	}
	return unpackBelongings(active.session(), start.belongings).resolved;
}

private function open(map:Bytes, registry:RuntimeContentRegistry):Null<ActivePlayableLevel> {
	final candidate = load(map, registry, 1);
	if (candidate == null)
		return null;
	return switch ActivePlayableLevel.create(candidate) {
		case PlayableLevelCreated(value): value;
		case PlayableLevelCreationRejected(_): null;
	};
}

private function stage(map:Bytes, registry:RuntimeContentRegistry, generation:Int):Null<StagedPlayableLevel> {
	final candidate = load(map, registry, generation);
	if (candidate == null)
		return null;
	return switch ActivePlayableLevel.stage(candidate) {
		case PlayableLevelStaged(value): value;
		case PlayableLevelStageRejected(_): null;
	};
}

private function load(map:Bytes, registry:RuntimeContentRegistry, generation:Int):Null<RuntimeLevelCandidate>
	return switch loadRuntimeLevel(InMemoryBytes(map, "companion", "test/companion.caxemap"), ContentGenerationId.fromSequence(generation), registry,
		registry, {
			entityId: EntityId.fromValidatedStorageCode(1),
			initialHealth: MAX_HEALTH,
			aquaticProfile: registry.defaultAquaticProfile()
		}) {
			case RuntimeLevelReady(candidate): candidate;
			case RuntimeLevelRejected(_): null;
		};
