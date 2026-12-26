package caxecraft.qa;

import caxecraft.app.ActivePlayableLevel;
import caxecraft.app.ActivePlayableLevel.PlayableLevelCreationResult;
import caxecraft.app.ActivePlayableLevel.PlayableLevelPublicationResult;
import caxecraft.app.ActivePlayableLevel.PlayableLevelStageResult;
import caxecraft.app.ActivePlayableLevel.StagedPlayableLevel;
import caxecraft.content.LoadedContentGeneration.ContentGenerationId;
import caxecraft.content.RuntimeContentPack.RuntimeContentRegistry;
import caxecraft.content.RuntimeLevelLoader.RuntimeLevelCandidate;
import caxecraft.content.RuntimeLevelLoader.RuntimeLevelLoadResult;
import caxecraft.content.RuntimeLevelLoader.loadRuntimeLevel;
import caxecraft.domain.AquaticEquipment;
import caxecraft.domain.Aquatics.input as aquaticInput;
import caxecraft.domain.Character.start as startCharacter;
import caxecraft.domain.CharacterPhysics.body as createBody;
import caxecraft.domain.CharacterBody;
import caxecraft.domain.CharacterDamagePolicy;
import caxecraft.domain.EntityId;
import caxecraft.domain.GameSession;
import caxecraft.domain.GameSession.CharacterDamageCause;
import caxecraft.domain.PlayerBelongings.packBelongings;
import caxecraft.domain.PlayerBelongings.unpackBelongings;
import caxecraft.domain.Vitals.MAX_HEALTH;
import caxecraft.domain.World;
import caxecraft.gameplay.Inventory;
import caxecraft.gameplay.InventoryFullReason;
import caxecraft.gameplay.InventoryState;
import caxecraft.gameplay.InventoryState.InventoryStack;
import caxecraft.gameplay.ItemDefinition;
import caxecraft.gameplay.ItemDrop.collectInRange;
import caxecraft.gameplay.ItemDrop.fromDefeatedCharacter;
import caxecraft.gameplay.ItemDrop.fromGift;
import caxecraft.gameplay.ItemDrop.withDrop;
import caxecraft.gameplay.ItemDropState;
import caxecraft.scenario.CaxeFlowRuntime.FlowPresentationEvent;
import caxecraft.scenario.ContentId;
import caxecraft.scenario.ScenarioId;
import haxe.io.Bytes;

/**
	Prove that a level change keeps what the player owns.

	The probe loads one small map several times, as separate levels, and moves the
	player between them with the calls that `CaxecraftApp` makes. It covers both kinds
	of exit. A visible doorway prepares the next level early, so that level cannot
	know about an item that is found later. A loading screen loads the level only
	after the player leaves.

	Every function returns zero or the number of the first broken step. The shared
	runner executes the same steps under Eval and as generated C.
**/
function checkLevelChange(map:Bytes, registry:RuntimeContentRegistry):Int {
	final suitLevel = open(map, registry);
	if (suitLevel == null)
		return 200;
	final suitFailure = checkWornSuit(suitLevel, map, registry);
	if (suitFailure != 0)
		return suitFailure;
	final giftLevel = open(map, registry);
	if (giftLevel == null)
		return 201;
	final giftFailure = checkGiftOfTheLastTick(giftLevel, map, registry);
	if (giftFailure != 0)
		return giftFailure;
	final airFailure = checkGiftInTheAir(map, registry);
	if (airFailure != 0)
		return airFailure;
	final objectFailure = checkGiftOnAnObject(map, registry);
	if (objectFailure != 0)
		return objectFailure;
	final blockFailure = checkArrivalInsideBlocks(map, registry);
	return blockFailure != 0 ? blockFailure : checkHealth(map, registry);
}

/**
	A gift from the tick that ends a level opens a door in the next level.

	The lantern stands for a story key. Nine full slots refuse it, and the rule that
	gives it also leaves the level, so the player never had a chance to collect it.
**/
private function checkGiftOfTheLastTick(active:ActivePlayableLevel, map:Bytes, registry:RuntimeContentRegistry):Int {
	final second = stage(map, registry, 2);
	final third = stage(map, registry, 3);
	final key = registry.itemDefinition(new ContentId("caxecraft:lantern"));
	final bread = registry.itemDefinition(new ContentId("caxecraft:bread"));
	if (second == null || third == null || key == null || bread == null)
		return 220;
	final walk = new LevelWalk(active, fullHotbarWithout(key));
	// An enemy's drop of the same item, in the same place, must stay behind.
	final body = walk.position();
	final defeated = startCharacter(EntityId.fromValidatedStorageCode(9), createBody(body.x, body.y, body.z), registry.defaultAquaticProfile(), 0);
	walk.drops = withDrop(walk.drops, fromDefeatedCharacter(defeated, key, 4));
	if (walk.onGround(key) != 4)
		return 221;
	if (!walk.use("note.farewell") || !walk.leaving)
		return 222;
	if (Inventory.countItem(walk.hotbar, key.id) != 0 || walk.onGround(key) != 5 || walk.drops.length != 2)
		return 223;

	if (!walk.moveTo(second))
		return 224;
	if (walk.onGround(key) != 1)
		return 225;
	// The hotbar is still full, so the key waits, and it follows once more.
	if (walk.collect() != InventoryFullReason.GroundItem || !walk.moveTo(third) || walk.onGround(key) != 1)
		return 226;

	final lighter = Inventory.withQuantity(walk.hotbar, bread, 0);
	if (lighter == null)
		return 227;
	walk.hotbar = lighter;
	if (walk.collect() != InventoryFullReason.None || walk.drops.length != 0 || Inventory.countItem(walk.hotbar, key.id) != 1)
		return 228;
	if (!walk.use("lock.vault") || walk.state("door.vault") != "caxecraft:open")
		return 229;
	return Inventory.countItem(walk.hotbar, key.id) == 0 ? 0 : 230;
}

/** A gift during a fall lands on the ground, also beside a block that the player only half covers. */
private function checkGiftInTheAir(map:Bytes, registry:RuntimeContentRegistry):Int {
	final active = open(map, registry);
	final key = registry.itemDefinition(new ContentId("caxecraft:lantern"));
	if (active == null || key == null)
		return 240;
	final walk = new LevelWalk(active, fullHotbarWithout(key));
	if (!walk.place(2.5, 9.0, 4.5) || !walk.tick())
		return 241;
	if (walk.drops.length != 1 || walk.position().y < 8.0)
		return 242;
	// The ground is one block thick, so its top is at height one.
	if (walk.drops[0].y < 1.0 || walk.drops[0].y > 1.5)
		return 243;
	if (!walk.wait(60))
		return 244;
	if (walk.collect() != InventoryFullReason.GroundItem)
		return 245;

	// A new level gives its gift above a three-block pillar. The player's centre is
	// beside the pillar, but the body would land on it, so the gift does too.
	final next = stage(map, registry, 2);
	if (next == null || !walk.moveTo(next))
		return 246;
	for (height in 1...4)
		if (!active.session().replaceTerrainDuringLoad(World.coord(2, height, 6), Bedrock))
			return 247;
	walk.drops = [];
	if (!walk.place(1.8, 9.0, 6.5) || !walk.tick() || walk.drops.length != 1)
		return 248;
	return walk.drops[0].y >= 4.0 && walk.drops[0].y <= 4.5 ? 0 : 249;
}

/** A gift rests on a solid object, and it falls when that object opens. */
private function checkGiftOnAnObject(map:Bytes, registry:RuntimeContentRegistry):Int {
	final active = open(map, registry);
	final next = stage(map, registry, 2);
	final key = registry.itemDefinition(new ContentId("caxecraft:lantern"));
	if (active == null || next == null || key == null)
		return 250;
	// The boulder never opens. It is three blocks high and stands on height one.
	final walk = new LevelWalk(active, fullHotbarWithout(key));
	if (!walk.place(14.5, 9.0, 4.0) || !walk.tick() || walk.drops.length != 1)
		return 251;
	if (walk.drops[0].y < 4.0 || walk.drops[0].y > 4.5)
		return 252;
	if (!walk.wait(60) || walk.position().y < 3.9 || walk.collect() != InventoryFullReason.GroundItem)
		return 253;

	// The closed door is as high, and the gift stays on it for as long as it is closed.
	if (!walk.moveTo(next))
		return 254;
	walk.drops = [];
	if (!walk.place(4.5, 9.0, 3.5) || !walk.tick() || !walk.wait(60) || walk.drops.length != 1)
		return 255;
	if (walk.drops[0].y < 4.0 || walk.drops[0].y > 4.5)
		return 256;
	walk.hotbar = Inventory.fromStacks(0, [{item: key, quantity: 1}]);
	if (!walk.place(2.0, 1.0, 5.0) || !walk.use("lock.vault") || walk.state("door.vault") != "caxecraft:open")
		return 257;
	return walk.drops.length == 1 && walk.drops[0].amount == 1 && walk.drops[0].y > 1.0 && walk.drops[0].y < 1.5 ? 0 : 258;
}

/** The first tick lifts a player out of blocks, and the gifts wait there as one pile. */
private function checkArrivalInsideBlocks(map:Bytes, registry:RuntimeContentRegistry):Int {
	final active = open(map, registry);
	final next = stage(map, registry, 2);
	final key = registry.itemDefinition(new ContentId("caxecraft:lantern"));
	if (active == null || next == null || key == null)
		return 260;
	for (height in 1...4)
		if (!next.session().replaceTerrainDuringLoad(World.coord(1, height, 3), Bedrock))
			return 261;
	final walk = new LevelWalk(active, fullHotbarWithout(key));
	final gift:InventoryStack = {item: key, quantity: 1};
	walk.drops = [
		fromGift(createBody(3.5, 1.0, 3.5), 1.0, gift),
		fromGift(createBody(9.5, 1.0, 9.5), 1.0, gift)
	];
	if (!walk.moveTo(next) || !walk.tick())
		return 262;
	if (walk.drops.length != 1 || walk.drops[0].amount != 2)
		return 263;
	return walk.position().y >= 3.9 && walk.collect() == InventoryFullReason.GroundItem ? 0 : 264;
}

/** Health after an exit equals the health before it, for both kinds of exit. */
private function checkHealth(map:Bytes, registry:RuntimeContentRegistry):Int {
	final hurtAtDoorway = healthAfterExit(map, registry, MAX_HEALTH, 1, true);
	if (hurtAtDoorway != 1)
		return 270;
	final healedAtDoorway = healthAfterExit(map, registry, 1, MAX_HEALTH, true);
	if (healedAtDoorway != MAX_HEALTH)
		return 271;
	final hurtAtLoading = healthAfterExit(map, registry, MAX_HEALTH, 1, false);
	if (hurtAtLoading != 1)
		return 272;
	final healedAtLoading = healthAfterExit(map, registry, 1, MAX_HEALTH, false);
	if (healedAtLoading != MAX_HEALTH)
		return 273;

	// A defeated player who still goes through a doorway does not arrive alive.
	final active = open(map, registry);
	final next = stage(map, registry, 2);
	if (active == null || next == null)
		return 279;
	final walk = new LevelWalk(active, Inventory.empty());
	if (!walk.hurt(MAX_HEALTH) || !walk.moveTo(next) || walk.health() != 0)
		return 280;
	return walk.place(1.5, 1.0, 3.5) && walk.health() == MAX_HEALTH ? 0 : 281;
}

/**
	Enter a level with one health, leave it with another, and return the health there.

	A doorway level is `prepared` before the health changes, a loading level after it.
	A result of -1 means that a step before the arrival failed.
**/
private function healthAfterExit(map:Bytes, registry:RuntimeContentRegistry, entering:Int, leaving:Int, prepared:Bool):Int {
	final active = open(map, registry, entering);
	final early = prepared ? stage(map, registry, 2, entering) : null;
	final berries = registry.itemDefinition(new ContentId("caxecraft:berries"));
	if (active == null || berries == null)
		return -1;
	final walk = new LevelWalk(active, Inventory.fromStacks(0, [{item: berries, quantity: 9}]));
	if (leaving < entering && !walk.hurt(entering - leaving))
		return -1;
	while (walk.health() < leaving)
		if (!walk.eat())
			return -1;
	final next = prepared ? early : stage(map, registry, 2, leaving);
	return walk.health() == leaving && next != null && walk.moveTo(next) ? walk.health() : -1;
}

/** Nine different items, each with one piece, and none of them is `missing`. */
private function fullHotbarWithout(missing:ItemDefinition):InventoryState {
	final stacks:Array<InventoryStack> = [];
	for (index in 0...Inventory.SLOT_COUNT)
		stacks.push({
			item: {
				id: new ContentId(index == 0 ? "caxecraft:bread" : 'caxecraft:filler-$index'),
				maximumStack: 1,
				use: missing.use,
				placedBlock: missing.placedBlock
			},
			quantity: 1
		});
	return Inventory.fromStacks(0, stacks);
}

/** The shown suit and the real breath limit agree in every level and after a defeat. */
private function checkWornSuit(active:ActivePlayableLevel, map:Bytes, registry:RuntimeContentRegistry):Int {
	final second = stage(map, registry, 2);
	if (second == null)
		return 202;
	final standardBreath = registry.defaultAquaticProfile().maximumBreathTicks;
	if (!wears(active.session(), null, standardBreath))
		return 203;
	final suit = registry.itemAquaticEquipment(registry.itemStorageCode(new ContentId("caxecraft:tideweave-suit")));
	if (suit == null || suit.profile.maximumBreathTicks <= standardBreath)
		return 204;
	final suitBreath = suit.profile.maximumBreathTicks;
	if (registry.itemAquaticEquipment(registry.itemStorageCode(new ContentId("caxecraft:bread"))) != null
		|| registry.itemAquaticEquipment(-1) != null)
		return 205;
	if (!active.session().collectAuthoredAquaticEquipment(0, suit).collected || !wears(active.session(), suit, suitBreath))
		return 206;

	final walk = new LevelWalk(active, Inventory.empty());
	if (!walk.moveTo(second))
		return 207;
	if (!wears(active.session(), suit, suitBreath))
		return 208;
	// The player arrives with a full breath, not with the shorter ordinary one.
	if (active.session().view().localPlayer.aquatic.breathTicks != suitBreath)
		return 209;
	if (!active.session().reviveLocalPlayerAt(createBody(1.5, 1.0, 3.5)).resolved || !wears(active.session(), suit, suitBreath))
		return 210;

	// This level loads after the exit, and the player found no suit in the last one.
	final third = stage(map, registry, 3);
	if (third == null)
		return 213;
	if (!walk.moveTo(third))
		return 211;
	return wears(active.session(), suit, suitBreath) ? 0 : 212;
}

/** Compare the item on the screen and the breath limit with one expected suit. */
private function wears(session:GameSession, suit:Null<AquaticEquipment>, breath:Int):Bool {
	final view = session.view();
	final worn = view.aquaticEquipment;
	final sameItem = if (suit == null || worn == null) suit == null && worn == null else worn.item.text() == suit.item.text();
	return sameItem && view.localPlayer.aquaticProfile.maximumBreathTicks == breath;
}

/**
	One player's walk through several levels.

	`CaxecraftApp` keeps the hotbar and the drops between ticks and moves them at a
	level change. This class keeps the same two values and calls the same functions.
**/
private final class LevelWalk {
	public var hotbar:InventoryState;
	public var drops:Array<ItemDropState> = [];

	/** True after a rule asked to leave the level. */
	public var leaving:Bool = false;

	final active:ActivePlayableLevel;

	public function new(active:ActivePlayableLevel, hotbar:InventoryState) {
		this.active = active;
		this.hotbar = hotbar;
	}

	/** Run one tick and keep everything that it hands back. False means a stopped level. */
	public function tick():Bool {
		final result = active.session().tick({
			intent: aquaticInput(0.0, 0.0, false, false),
			damagePolicy: CharacterDamagePolicy.Invulnerable,
			waterUpdateBudget: 0,
			inventory: hotbar
		});
		hotbar = result.inventory;
		for (drop in result.itemDrops)
			drops = withDrop(drops, drop);
		drops = active.session().settleGifts(drops);
		final flow = result.flow;
		if (!result.committed || flow == null || flow.diagnostics.length != 0)
			return false;
		for (event in flow.presentation)
			switch event {
				case CampaignExitRequested(_):
					leaving = true;
				case _:
			}
		return true;
	}

	/** Run several ticks. */
	public function wait(ticks:Int):Bool {
		for (_ in 0...ticks)
			if (!tick())
				return false;
		return true;
	}

	/** Interact with one object and run the tick that handles it. */
	public function use(object:String):Bool
		return active.session().interactWithStatefulObject(new ScenarioId(object)) && tick();

	/** Publish one prepared level and take the player's belongings there. */
	public function moveTo(next:StagedPlayableLevel):Bool {
		final belongings = packBelongings(active.session().view(), drops);
		switch active.publishStaged(next) {
			case PlayableLevelPublished(_, _):
			case PlayableLevelPublicationRejected(_):
				return false;
		}
		final arrival = unpackBelongings(active.session(), belongings);
		drops = arrival.itemDrops;
		leaving = false;
		return arrival.resolved;
	}

	/** Collect what fits here and return why the rest stayed. */
	public function collect():InventoryFullReason {
		final body = position();
		final result = collectInRange(drops, hotbar, body.x, body.y, body.z);
		hotbar = result.inventory;
		drops = result.remaining;
		return result.refused;
	}

	public function place(x:Float, y:Float, z:Float):Bool
		return active.session().reviveLocalPlayerAt(createBody(x, y, z)).resolved;

	public function health():Int
		return active.session().view().localPlayer.vitals.health;

	public function hurt(amount:Int):Bool
		return active.session().damageCharacter({
			target: active.session().view().localPlayer.id,
			amount: amount,
			cause: CharacterDamageCause.Environment
		}).resolved;

	/** Eat one piece of the selected food. False means that nothing was eaten. */
	public function eat():Bool {
		final before = health();
		final food = Inventory.selectedItem(hotbar);
		final meal = active.session().useSelectedRecovery(hotbar, food == null ? null : food.id);
		hotbar = meal.inventory;
		return meal.resolved && health() > before;
	}

	public function position():CharacterBody
		return active.session().view().localPlayer.body;

	public function state(object:String):String {
		final value = active.session().statefulObjectState(new ScenarioId(object));
		return value == null ? "" : value.text();
	}

	/** Count one item in all drops. */
	public function onGround(item:ItemDefinition):Int {
		var total = 0;
		for (drop in drops)
			if (drop.item.id.text() == item.id.text())
				total += drop.amount;
		return total;
	}
}

/** Open the map as the first level of a new walk. */
private function open(map:Bytes, registry:RuntimeContentRegistry, health:Int = MAX_HEALTH):Null<ActivePlayableLevel> {
	final first = load(map, registry, 1, health);
	if (first == null)
		return null;
	return switch ActivePlayableLevel.create(first) {
		case PlayableLevelCreated(value): value;
		case PlayableLevelCreationRejected(_): null;
	};
}

private function stage(map:Bytes, registry:RuntimeContentRegistry, generation:Int, health:Int = MAX_HEALTH):Null<StagedPlayableLevel> {
	final candidate = load(map, registry, generation, health);
	if (candidate == null)
		return null;
	return switch ActivePlayableLevel.stage(candidate) {
		case PlayableLevelStaged(value): value;
		case PlayableLevelStageRejected(_): null;
	};
}

private function load(map:Bytes, registry:RuntimeContentRegistry, generation:Int, health:Int = MAX_HEALTH):Null<RuntimeLevelCandidate>
	return switch loadRuntimeLevel(InMemoryBytes(map, "level-change", "test/level-change.caxemap"), ContentGenerationId.fromSequence(generation), registry,
		registry, {
			entityId: EntityId.fromValidatedStorageCode(1),
			initialHealth: health,
			aquaticProfile: registry.defaultAquaticProfile()
		}) {
			case RuntimeLevelReady(candidate): candidate;
			case RuntimeLevelRejected(_): null;
		};
