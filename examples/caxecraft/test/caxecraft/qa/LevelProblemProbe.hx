package caxecraft.qa;

import caxecraft.app.ActivePlayableLevel;
import caxecraft.app.ActivePlayableLevel.PlayableLevelCreationResult;
import caxecraft.app.ActivePlayableLevel.PlayableLevelPublicationResult;
import caxecraft.app.ActivePlayableLevel.PlayableLevelStageResult;
import caxecraft.content.RuntimeLevelLoader.RuntimeLevelCandidate;
import caxecraft.app.EditorTestPlayRuntime;
import caxecraft.app.EditorTestPlayRuntime.EditorTestPlayStartResult;
import caxecraft.content.CampaignManifest.CampaignLevel;
import caxecraft.content.CampaignRuntime.CampaignLevelLoadResult;
import caxecraft.content.CampaignRuntime.loadCampaignLevel;
import caxecraft.content.ContentGenerationSequence;
import caxecraft.content.ContentPackageModel.ContentPackageReadResult;
import caxecraft.content.ContentPackageStore;
import caxecraft.content.LoadedContentGeneration.ContentGenerationId;
import caxecraft.content.RuntimeContentPack;
import caxecraft.content.RuntimeContentPack.RuntimeContentPackResult;
import caxecraft.content.RuntimeContentPack.RuntimeContentRegistry;
import caxecraft.content.RuntimeLevelLoader.RuntimeLevelLoadResult;
import caxecraft.content.RuntimeLevelLoader.loadRuntimeLevel;
import caxecraft.domain.Aquatics.input as aquaticInput;
import caxecraft.domain.BlockKind;
import caxecraft.domain.CharacterDamagePolicy;
import caxecraft.domain.CharacterMovementPolicy;
import caxecraft.domain.CharacterPhysics.body as createBody;
import caxecraft.domain.EntityId;
import caxecraft.domain.GameSession;
import caxecraft.domain.GameSession.CharacterDamageCause;
import caxecraft.domain.GameSession.GameTickResult;
import caxecraft.domain.PlayerBelongings.levelStart;
import caxecraft.domain.PlayerBelongings.unpackBelongings;
import caxecraft.domain.Vitals.MAX_HEALTH;
import caxecraft.domain.World;
import caxecraft.gameplay.Inventory;
import caxecraft.gameplay.InventoryState;
import caxecraft.gameplay.ItemDrop.undeliveredGifts;
import caxecraft.gameplay.ItemDefinition;
import caxecraft.gameplay.MiningOutcome;
import caxecraft.scenario.ContentId;
import caxecraft.scenario.ScenarioId;
import haxe.io.Bytes;

/**
	Prove that a mistake in a level never takes the game away from the player.

	The small map has one rule that asks for too much work, two exits, a friend, and
	some items. The probe plays it through the calls that `CaxecraftApp` makes.

	`broken` holds a missing and a damaged version of `nextLevel`. The third problem, a
	map with a good receipt that the level loader rejects, needs no campaign record.

	Every function returns zero or the number of the first broken step. The shared
	runner executes the same steps under Eval and as generated C.
**/
function checkLevelProblems(map:Bytes, registry:RuntimeContentRegistry, store:ContentPackageStore, nextLevel:CampaignLevel, broken:Array<CampaignLevel>):Int {
	final faultFailure = checkPlayAfterRuleFault(map, registry);
	if (faultFailure != 0)
		return faultFailure;
	final busyFailure = checkBusyRules(map, registry);
	if (busyFailure != 0)
		return busyFailure;
	for (index in 0...broken.length + 1) {
		final problem = index < broken.length ? broken[index] : null;
		final roadFailure = checkExitRetry(map, registry, store, problem, nextLevel, Road);
		if (roadFailure != 0)
			return roadFailure + index * 100;
		final gateFailure = checkExitRetry(map, registry, store, problem, nextLevel, Gate);
		if (gateFailure != 0)
			return gateFailure + index * 100;
	}
	final retryFailure = checkRetryAfterRuleFault(map, registry);
	if (retryFailure != 0)
		return retryFailure;
	final twoExitsFailure = checkTwoBrokenExits(map, registry);
	if (twoExitsFailure != 0)
		return twoExitsFailure;
	final placeFailure = checkExitPlace(map, registry);
	if (placeFailure != 0)
		return placeFailure;
	final sequenceFailure = checkFaultInSequence(map, registry);
	if (sequenceFailure != 0)
		return sequenceFailure;
	final skyFailure = checkRulesUnderSky(map, registry);
	return skyFailure != 0 ? skyFailure : checkRestart(map, registry);
}

/**
	A creator can leave Test Play after a rule fault and start a clean test.

	The failure is read before the test stops, because it lives in that session. The
	next test is a new session, so the same rule can be tried again.
**/
function checkStoppedTestPlay(store:ContentPackageStore):Int {
	final map = readBytes(store, "test/fixtures/caxemap/runtime-level-problem.caxemap");
	final pack = readBytes(store, "packs/caxecraft/base/content.json");
	if (map == null || pack == null)
		return 370;
	final registry = switch RuntimeContentPack.decode(pack) {
		case RuntimeContentPackReady(value): value;
		case RuntimeContentPackRejected(_): return 371;
	};
	final testPlay = new EditorTestPlayRuntime(registry, registry, new ContentGenerationSequence());
	for (_ in 0...2) {
		switch testPlay.start({
			canonical: map,
			playerOptions: {
				entityId: EntityId.fromValidatedStorageCode(1),
				initialHealth: MAX_HEALTH,
				aquaticProfile: registry.defaultAquaticProfile()
			}
		}) {
			case EditorTestPlayStarted:
			case EditorTestPlayRejected(_):
				return 372;
		}
		final level = testPlay.level();
		if (level == null || level.session().ruleFailure() != null)
			return 373;
		final session = level.session();
		final play = new ProblemPlay(session, Inventory.fromStacks(0, []));
		// This rule works in the new test, before the other rule stops everything.
		if (!session.interactWithStatefulObject(new ScenarioId("note.door")))
			return 374;
		play.step();
		if (Inventory.countItem(play.hotbar, new ContentId("caxecraft:lantern")) != 1)
			return 375;
		if (!session.interactWithStatefulObject(new ScenarioId("lever.tangled")))
			return 376;
		play.step();
		final failure = session.ruleFailure();
		if (failure == null || failure.rule == null || failure.rule.text() != "rule.tangled-lever")
			return 377;
		if (!testPlay.stop())
			return 378;
	}
	return 0;
}

private function readBytes(store:ContentPackageStore, path:String):Null<Bytes>
	return switch store.read(path) {
		case PackageBytesRead(value): value.bytes;
		case PackageBytesRejected(_): null;
	};

/**
	The two ways to reach an exit.

	A visible doorway and a loading screen both end in the same ordinary load when the
	next level is broken, so the way that the exit was asked for is what differs.
**/
private enum ExitKind {
	/** The player walks into a trigger zone that may ask only once and gives a lantern. */
	Road;

	/** The player pulls a lever, and a timer asks for the exit a moment later. */
	Gate;
}

/** A full event queue refuses an action but does not stop the level. */
private function checkBusyRules(map:Bytes, registry:RuntimeContentRegistry):Int {
	final active = openProbeLevel(map, registry, 2);
	if (active == null)
		return 330;
	final session = active.session();
	final play = new ProblemPlay(session, Inventory.fromStacks(0, []));
	final note = new ScenarioId("note.door");
	final garden = World.coord(3, 1, 3);
	final outside = World.coord(20, 1, 20);
	final sand = new ContentId("caxecraft:sand");
	if (!session.replaceTerrainDuringLoad(garden, Sand) || !session.rulesHaveRoomForBlockChange(garden, Air))
		return 334;
	var accepted = 0;
	while (accepted < 1000 && session.interactWithStatefulObject(note))
		accepted++;
	if (accepted == 0 || accepted == 1000 || session.ruleFailure() != null)
		return 331;
	// A block in a trigger zone and a used item both need room; plain building does not.
	if (session.removeTerrain(garden)
		|| session.rulesHaveRoomForBlockChange(garden, Air)
		|| session.placeTerrain(outside, Sand, sand)
		|| session.rulesHaveRoomForBlockChange(outside, Sand, sand)
		|| !session.rulesHaveRoomForBlockChange(outside, Sand)
		|| !session.placeTerrain(outside, Sand))
		return 335;
	final busy = play.step();
	if (!busy.committed || session.ruleFailure() != null)
		return 332;
	return session.interactWithStatefulObject(note) && play.step().committed ? 0 : 333;
}

/** A failed level change keeps the player here, and the exit works again later. */
private function checkExitRetry(map:Bytes, registry:RuntimeContentRegistry, store:ContentPackageStore, broken:Null<CampaignLevel>, good:CampaignLevel,
		kind:ExitKind):Int {
	final active = openProbeLevel(map, registry, 3);
	if (active == null)
		return 341;
	final session = active.session();
	final play = new ProblemPlay(session, Inventory.fromStacks(0, []));
	final lantern = new ContentId("caxecraft:lantern");
	final exit = new ScenarioId(kind == Road ? "exit.road" : "exit.gate");
	final x = kind == Road ? 13.0 : 24.5;
	final z = kind == Road ? 15.0 : 23.0;
	// Go around the road exit, because a straight line to the lever would cross it.
	if (play.step().exitRequest != null
		|| !play.place(2.0, 1.0, 26.0)
		|| play.step().exitRequest != null
		|| !play.place(x, 1.0, z))
		return 342;
	if (kind == Gate && !session.interactWithStatefulObject(new ScenarioId("lever.exit")))
		return 343;
	if (play.countExitRequests(exit, 6) != 1)
		return 344;
	final gifts = Inventory.countItem(play.hotbar, lantern);

	if (broken == null ? loadsText(registry) : loadsLevel(store, broken, registry, active))
		return 345;
	session.keepExitOpen();
	// Standing still asks for nothing, so the message can be read in peace.
	if (session.ruleFailure() != null || play.countExitRequests(exit, 30) != 0)
		return 346;
	if (!play.place(2.0, 1.0, 26.0) || play.countExitRequests(exit, 5) != 0 || !play.place(x, 1.0, z))
		return 347;
	if (play.countExitRequests(exit, 10) != 1)
		return 348;
	// The rule did not run again, so its gift came only once.
	if (Inventory.countItem(play.hotbar, lantern) != gifts || gifts != (kind == Road ? 1 : 0))
		return 349;

	// The second failure also leaves the exit open, and then the level is repaired.
	session.keepExitOpen();
	if (!play.place(2.0, 1.0, 26.0) || play.countExitRequests(exit, 5) != 0 || !play.place(x, 1.0, z))
		return 350;
	if (play.countExitRequests(exit, 10) != 1)
		return 351;
	return loadsLevel(store, good, registry, active) && active.publicationCount() == 1 ? 0 : 352;
}

/** An exit that waits for the player still works after the rules stopped. */
private function checkRetryAfterRuleFault(map:Bytes, registry:RuntimeContentRegistry):Int {
	final active = openProbeLevel(map, registry, 4);
	if (active == null)
		return 360;
	final session = active.session();
	final play = new ProblemPlay(session, Inventory.fromStacks(0, []));
	final exit = new ScenarioId("exit.road");
	if (!play.step().committed || !play.place(13.0, 1.0, 15.0) || play.countExitRequests(exit, 3) != 1)
		return 361;
	session.keepExitOpen();
	if (!play.place(2.0, 1.0, 5.0) || !session.interactWithStatefulObject(new ScenarioId("lever.tangled")))
		return 362;
	if (play.countExitRequests(exit, 3) != 0 || session.ruleFailure() == null)
		return 363;
	return play.place(13.0, 1.0, 15.0) && play.countExitRequests(exit, 3) == 1 ? 0 : 364;
}

/**
	Two broken exits of one level both stay open.

	The second failure must not remove the first exit. A rule that asks for an exit
	in the same tick goes first, and the exit that waits then still answers.
**/
private function checkTwoBrokenExits(map:Bytes, registry:RuntimeContentRegistry):Int {
	final active = openProbeLevel(map, registry, 5);
	if (active == null)
		return 380;
	final session = active.session();
	final play = new ProblemPlay(session, Inventory.fromStacks(0, []));
	final road = new ScenarioId("exit.road");
	final gate = new ScenarioId("exit.gate");
	if (!play.step().committed || !play.place(13.0, 1.0, 15.0) || play.countExitRequests(road, 3) != 1)
		return 381;
	session.keepExitOpen();
	if (!play.place(24.5, 1.0, 23.0) || !session.interactWithStatefulObject(new ScenarioId("lever.exit")))
		return 382;
	// The lever asks after three ticks. The player is back on the road by then.
	if (play.countExitRequests(gate, 2) != 0 || !play.place(13.0, 1.0, 15.0))
		return 383;
	final together = play.step().exitRequest;
	if (together == null || together != gate)
		return 384;
	session.keepExitOpen();
	if (play.countExitRequests(road, 5) != 1)
		return 385;
	session.keepExitOpen();
	// Both exits failed. Each one still answers at its own place.
	if (!play.place(2.0, 1.0, 26.0) || play.countExitRequests(gate, 5) != 0)
		return 386;
	if (!play.place(13.0, 1.0, 15.0) || play.countExitRequests(gate, 1) != 1)
		return 387;
	return play.countExitRequests(road, 5) == 1 ? 0 : 388;
}

/** An exit that waits covers its whole zone, and a small step is not a departure. */
private function checkExitPlace(map:Bytes, registry:RuntimeContentRegistry):Int {
	final active = openProbeLevel(map, registry, 6);
	if (active == null)
		return 390;
	final session = active.session();
	final play = new ProblemPlay(session, Inventory.fromStacks(0, []));
	final road = new ScenarioId("exit.road");
	final gate = new ScenarioId("exit.gate");
	// Enter one corner of the zone from x 10 to 16 and z 14 to 16.
	if (!play.step().committed || !play.place(10.5, 1.0, 14.5) || play.countExitRequests(road, 3) != 1)
		return 391;
	session.keepExitOpen();
	// One short step over the edge and back asks for nothing.
	if (!play.place(9.5, 1.0, 14.5)
		|| play.countExitRequests(road, 3) != 0
		|| !play.place(10.5, 1.0, 14.5)
		|| play.countExitRequests(road, 3) != 0)
		return 392;
	// After a real departure the opposite corner of the zone works too.
	if (!play.place(2.0, 1.0, 26.0)
		|| play.countExitRequests(road, 3) != 0
		|| !play.place(15.5, 1.0, 15.5)
		|| play.countExitRequests(road, 3) != 1)
		return 393;

	// A lever has no zone, so its place is a small box around the player.
	if (!play.place(24.5, 1.0, 23.0)
		|| !session.interactWithStatefulObject(new ScenarioId("lever.exit"))
		|| play.countExitRequests(gate, 6) != 1)
		return 394;
	session.keepExitOpen();
	if (!play.place(26.5, 1.0, 23.0)
		|| play.countExitRequests(gate, 3) != 0
		|| !play.place(24.5, 1.0, 23.0)
		|| play.countExitRequests(gate, 3) != 0)
		return 395;
	return play.place(28.0, 1.0, 23.0)
		&& play.countExitRequests(gate, 3) == 0
		&& play.place(25.5, 1.0, 23.0)
		&& play.countExitRequests(gate, 3) == 1 ? 0 : 396;
}

/** A fault inside a sequence that a timer started names that sequence. */
private function checkFaultInSequence(map:Bytes, registry:RuntimeContentRegistry):Int {
	final active = openProbeLevel(map, registry, 7);
	if (active == null)
		return 400;
	final session = active.session();
	final play = new ProblemPlay(session, Inventory.fromStacks(0, []));
	if (!play.step().committed || !play.place(5.5, 1.0, 2.5) || !session.interactWithStatefulObject(new ScenarioId("lever.slow-tangle")))
		return 401;
	for (_ in 0...6)
		play.step();
	final failure = session.ruleFailure();
	return failure != null && failure.rule != null && failure.rule.text() == "sequence.tangle-all" ? 0 : 402;
}

/**
	The rules go on while the player flies above the level, and answer after the landing.

	Each tick gives the place of the player to the rules, and a refused place stops them
	all. A flight in a level without rules cannot show that.
**/
private function checkRulesUnderSky(map:Bytes, registry:RuntimeContentRegistry):Int {
	final active = openProbeLevel(map, registry, 10);
	if (active == null)
		return 750;
	final session = active.session();
	final play = new ProblemPlay(session, Inventory.fromStacks(0, []));
	session.setPlayerMovement(CharacterMovementPolicy.MayFly);
	if (!session.togglePlayerFlight())
		return 751;
	for (_ in 0...100)
		play.rise();
	if (session.view().localPlayer.body.y < World.HEIGHT + 6.0)
		return 752;
	if (session.ruleFailure() != null)
		return 753;
	session.togglePlayerFlight();
	for (_ in 0...80)
		play.step();
	if (!session.view().localPlayer.body.grounded || !session.interactWithStatefulObject(new ScenarioId("note.door")))
		return 754;
	play.step();
	return Inventory.countItem(play.hotbar, new ContentId("caxecraft:lantern")) == 1 && session.ruleFailure() == null ? 0 : 755;
}

/** A restart gives back what the player had on arrival, not what the broken run left. */
private function checkRestart(map:Bytes, registry:RuntimeContentRegistry):Int {
	final active = openProbeLevel(map, registry, 8);
	final next = openProbeLevel(map, registry, 9);
	final berries = registry.itemDefinition(new ContentId("caxecraft:berries"));
	final suit = registry.itemAquaticEquipment(registry.itemStorageCode(new ContentId("caxecraft:tideweave-suit")));
	if (active == null || next == null || berries == null || suit == null)
		return 410;
	final session = active.session();
	final play = new ProblemPlay(session, Inventory.fromStacks(0, [{item: berries, quantity: 3}]));
	final lantern = new ContentId("caxecraft:lantern");
	final lanternItem = registry.itemDefinition(lantern);
	if (lanternItem == null)
		return 410;
	// One gift still lies on the ground at the arrival. It can be a key, so a restart must keep it.
	final start = levelStart(session.view(), session.dropGifts([{item: lanternItem, quantity: 1}]), play.hotbar);
	// The run gives a lantern, uses a berry, finds the suit, and hurts the player.
	if (!play.step().committed || !session.interactWithStatefulObject(new ScenarioId("lever.tangled")))
		return 411;
	play.step();
	if (session.ruleFailure() == null
		|| Inventory.countItem(play.hotbar, lantern) != 1
		|| !play.hurt(2)
		|| !session.collectAuthoredAquaticEquipment(1, suit).collected)
		return 412;
	play.hotbar = session.useSelectedRecovery(play.hotbar, berries.id).inventory;
	if (Inventory.countItem(play.hotbar, berries.id) != 2)
		return 413;
	final arrival = unpackBelongings(next.session(), start.belongings);
	final view = next.session().view();
	if (!arrival.resolved
		|| arrival.itemDrops.length != 1
		|| view.localPlayer.vitals.health != MAX_HEALTH
		|| view.aquaticEquipment != null)
		return 414;
	final waiting = undeliveredGifts(arrival.itemDrops);
	if (waiting.length != 1 || waiting[0].item.id != lantern || waiting[0].quantity != 1)
		return 416;
	return Inventory.countItem(start.hotbar, lantern) == 0
		&& Inventory.countItem(start.hotbar, berries.id) == 3
		&& next.session().ruleFailure() == null ? 0 : 415;
}

/** Give the level loader a file that is not a level; it must reject it. */
private function loadsText(registry:RuntimeContentRegistry):Bool
	return openProbeLevel(Bytes.ofString("CAXEMAP 1\nthis is not a level\n"), registry, 8) != null;

/** Load one campaign level and make it the active one, as the application does. */
private function loadsLevel(store:ContentPackageStore, level:CampaignLevel, registry:RuntimeContentRegistry, active:ActivePlayableLevel):Bool
	return switch loadCampaignLevel(store, level, ContentGenerationId.fromSequence(9), registry, registry, {
		entityId: EntityId.fromValidatedStorageCode(1),
		initialHealth: MAX_HEALTH,
		aquaticProfile: registry.defaultAquaticProfile()
	}) {
		case CampaignLevelRejected(_): false;
		case CampaignLevelReady(candidate):
			switch ActivePlayableLevel.stage(candidate) {
				case PlayableLevelStageRejected(_): false;
				case PlayableLevelStaged(staged):
					switch active.publishStaged(staged) {
						case PlayableLevelPublished(_, _): true;
						case PlayableLevelPublicationRejected(_): false;
					};
			};
	};

/** Every ordinary action still works after the rules of the level stopped. */
private function checkPlayAfterRuleFault(map:Bytes, registry:RuntimeContentRegistry):Int {
	final active = openProbeLevel(map, registry, 1);
	final bread = registry.itemDefinition(new ContentId("caxecraft:bread"));
	final berries = registry.itemDefinition(new ContentId("caxecraft:berries"));
	final sand = registry.itemDroppedByBlock(BlockKind.Sand);
	final suit = registry.itemAquaticEquipment(registry.itemStorageCode(new ContentId("caxecraft:tideweave-suit")));
	if (active == null || bread == null || berries == null || sand == null || suit == null)
		return 300;
	final session = active.session();
	final play = new ProblemPlay(session, Inventory.fromStacks(0, [{item: berries, quantity: 9}]));
	if (!session.replaceTerrainDuringLoad(World.coord(3, 1, 3), Sand) || !session.replaceTerrainDuringLoad(World.coord(4, 1, 3), Sand))
		return 301;
	if (!play.step().committed || !session.interactWithStatefulObject(new ScenarioId("lever.tangled")))
		return 302;
	if (session.ruleFailure() != null)
		return 303;
	final fault = play.step();
	final failure = session.ruleFailure();
	if (fault.flow == null || fault.flow.failure == null || failure == null)
		return 304;
	// The faulty rule also asked for an exit, but a stopped rule leads nowhere.
	if (fault.exitRequest != null)
		return 307;
	// The failure names the rule that a creator must repair, not the inner sequence.
	if (failure.rule == null || failure.rule.text() != "rule.tangled-lever" || session.caxeFlowSnapshot() != null)
		return 305;
	if (play.step().flow != null)
		return 306;

	// E on a mechanism, and E on a friend.
	if (!session.interactWithStatefulObject(new ScenarioId("lever.tangled")))
		return 310;
	final guide = active.level().dialogueActorIdAt(0);
	if (!play.place(8.5, 1.0, 7.0) || !session.actorInteractionAvailable(guide) || !session.interactWithActor(guide))
		return 311;
	// Both kinds of pickup.
	final bag = session.collectAuthoredInventoryItem(0, play.hotbar, bread, 1);
	if (!bag.resolved || bag.collected != 1 || session.authoredItemIsActive(0))
		return 312;
	final worn = session.collectAuthoredAquaticEquipment(1, suit);
	if (!worn.resolved || !worn.collected)
		return 313;
	// Mining and building inside a trigger zone, in both game modes.
	final mined = session.mineTerrain(World.coord(3, 1, 3), play.hotbar, sand);
	if (mined.outcome != MiningOutcome.Collected)
		return 314;
	if (!session.removeTerrain(World.coord(4, 1, 3)) || !session.placeTerrain(World.coord(4, 1, 3), Sand, sand.id))
		return 315;
	// A hit with an item, and food.
	if (!session.damageCharacter({target: guide, amount: 1, cause: CharacterDamageCause.LocalPlayerItem(bread.id)}).resolved)
		return 316;
	if (!play.hurt(2))
		return 317;
	final meal = session.useSelectedRecovery(play.hotbar, berries.id);
	if (!meal.resolved || Inventory.countItem(meal.inventory, berries.id) != 8)
		return 318;
	// Nobody reads events after the stop, so none may be kept for ever.
	if (session.waitingRuleEvents() != 0)
		return 322;
	// Time goes on, and the player can fall and return.
	final before = session.completedTickCount();
	for (_ in 0...30)
		if (!play.step().committed)
			return 319;
	if (session.completedTickCount() != before + 30 || !play.hurt(MAX_HEALTH) || play.health() != 0)
		return 320;
	return play.place(1.5, 1.0, 3.5) && play.health() == MAX_HEALTH && play.step().committed ? 0 : 321;
}

/** One player in one level, with the hotbar that `CaxecraftApp` keeps between ticks. */
final class ProblemPlay {
	public var hotbar:InventoryState;

	final session:GameSession;

	public function new(session:GameSession, hotbar:InventoryState) {
		this.session = session;
		this.hotbar = hotbar;
	}

	/** Run one tick without movement and keep the hotbar that it returns. */
	public function step():GameTickResult {
		final result = session.tick({
			intent: aquaticInput(0.0, 0.0, false, false),
			damagePolicy: CharacterDamagePolicy.Invulnerable,
			waterUpdateBudget: 0,
			inventory: hotbar
		});
		hotbar = result.inventory;
		return result;
	}

	/**
		Swim one tick in one direction, and dive or rise.

		The water moves here as in the game, so a pool without a lasting source runs dry.
	**/
	public function swim(moveX:Float, moveZ:Float, dive:Bool):Void
		hotbar = session.tick({
			intent: aquaticInput(moveX, moveZ, !dive, dive),
			damagePolicy: CharacterDamagePolicy.Invulnerable,
			waterUpdateBudget: 64,
			inventory: hotbar
		}).inventory;

	/** Fly up for one tick; the session must allow the flight and have it started. */
	public function rise():Void
		swim(0.0, 0.0, false);

	/** Run some ticks and count the requests for one exit; another exit counts as many. */
	public function countExitRequests(exit:ScenarioId, ticks:Int):Int {
		var count = 0;
		for (_ in 0...ticks) {
			final request = step().exitRequest;
			if (request != null)
				count += request == exit ? 1 : 100;
		}
		return count;
	}

	/** Put the player at one place; the application uses the same call after a defeat. */
	public function place(x:Float, y:Float, z:Float):Bool
		return session.reviveLocalPlayerAt(createBody(x, y, z)).resolved;

	public function health():Int
		return session.view().localPlayer.vitals.health;

	public function hurt(amount:Int):Bool
		return session.damageCharacter({
			target: session.view().localPlayer.id,
			amount: amount,
			cause: CharacterDamageCause.Environment
		}).resolved;
}

/** Load the map as one fresh level. `ClosingWordsProbe` opens its maps in the same way. */
function openProbeLevel(map:Bytes, registry:RuntimeContentRegistry, generation:Int):Null<ActivePlayableLevel> {
	final candidate = loadProbeCandidate(map, registry, generation);
	if (candidate == null)
		return null;
	return switch ActivePlayableLevel.create(candidate) {
		case PlayableLevelCreated(value): value;
		case PlayableLevelCreationRejected(_): null;
	};
}

/** Start the level again in the same owner, as the level menu of the game does. */
function restartProbeLevel(active:ActivePlayableLevel, map:Bytes, registry:RuntimeContentRegistry, generation:Int):Bool {
	final candidate = loadProbeCandidate(map, registry, generation);
	if (candidate == null)
		return false;
	return switch ActivePlayableLevel.stage(candidate) {
		case PlayableLevelStageRejected(_): false;
		case PlayableLevelStaged(staged):
			switch active.publishStaged(staged) {
				case PlayableLevelPublished(_, _): true;
				case PlayableLevelPublicationRejected(_): false;
			}
	};
}

private function loadProbeCandidate(map:Bytes, registry:RuntimeContentRegistry, generation:Int):Null<RuntimeLevelCandidate>
	return switch loadRuntimeLevel(InMemoryBytes(map, "level-problem", "test/level-problem.caxemap"), ContentGenerationId.fromSequence(generation), registry,
		registry, {
			entityId: EntityId.fromValidatedStorageCode(1),
			initialHealth: MAX_HEALTH,
			aquaticProfile: registry.defaultAquaticProfile()
		}) {
			case RuntimeLevelReady(value): value;
			case RuntimeLevelRejected(_): null;
		};
