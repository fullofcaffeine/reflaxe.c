package caxecraft.qa;

import caxecraft.app.EditorTestPlayRuntime;
import caxecraft.app.EditorTestPlayRuntime.EditorTestPlayStartResult;
import caxecraft.content.ContentGenerationSequence;
import caxecraft.content.ContentPackageModel.ContentPackageReadResult;
import caxecraft.content.ContentPackageStore;
import caxecraft.content.RuntimeContentPack;
import caxecraft.content.RuntimeContentPack.RuntimeContentPackResult;
import caxecraft.content.RuntimeContentPack.RuntimeContentRegistry;
import caxecraft.domain.Aquatics.input as aquaticInput;
import caxecraft.domain.CharacterDamagePolicy;
import caxecraft.domain.EntityId;
import caxecraft.domain.GameSession;
import caxecraft.domain.Vitals.MAX_HEALTH;
import caxecraft.gameplay.Inventory;
import caxecraft.gameplay.InventoryFullReason;
import caxecraft.gameplay.InventoryState;
import caxecraft.gameplay.ItemDefinition;
import caxecraft.gameplay.ItemDrop.collectInRange;
import caxecraft.gameplay.ItemDrop.withDrop;
import caxecraft.gameplay.ItemDropState;
import caxecraft.gameplay.StarterKit.starterInventory;
import caxecraft.qa.KeyDoorProbe.withAmberKey;
import caxecraft.scenario.ContentId;
import caxecraft.scenario.ScenarioId;
import haxe.io.Bytes;

/**
	Prove that a valid gift never stops a level, whatever the player holds.

	The starting items fill all nine slots, so ordinary play reaches a full hotbar.
	Each check replaces the one gift rule in the key-and-door map, plays the map
	through the real Test Play runtime, and counts every item afterwards: hotbar
	plus ground must equal what the player had plus what the rule gave.
**/
final class GiftOverflowProbe {
	static inline final GIFT = "  do give-item player.start caxecraft:amber-key 1\n";

	final registry:RuntimeContentRegistry;
	final map:String;

	/** Load the shipped pack with the amber key and the shared fixture map. */
	public function new(store:ContentPackageStore) {
		final pack = withAmberKey(read(store, "packs/caxecraft/base/content.json"));
		if (pack == null)
			throw "gift fixture could not extend the content pack";
		registry = switch RuntimeContentPack.decode(pack) {
			case RuntimeContentPackReady(value): value;
			case RuntimeContentPackRejected(_): throw "gift fixture pack was rejected";
		};
		final bytes = read(store, "test/fixtures/caxemap/runtime-key-door.caxemap");
		map = bytes.getString(0, bytes.length);
		require(map.indexOf(GIFT) > 0, "fixture map lost its gift rule");
	}

	public function run():Void {
		checkFullHotbar();
		checkSecondNewItem();
		checkPartialStack();
		checkSecondSword();
		checkOtherOwner();
		checkInvalidQuantity();
	}

	/** Nine held items: the key drops, later actions run, and it is collected later. */
	function checkFullHotbar():Void {
		final sand = item("sand-block");
		final play = begin(GIFT + "  do set-object-state door.vault caxecraft:open\n", holding(sand, 1));
		play.use("note.key-giver");
		require(play.count("amber-key") == 0 && play.onGround("amber-key") == 1, "a key that finds no slot lies on the ground");
		require(play.count("sand-block") == 1, "a gift never replaces an item that the player holds");
		require(play.state("door.vault") == "caxecraft:open", "actions after the gift still run");

		play.use("note.key-giver");
		require(play.onGround("amber-key") == 1, "a once rule gives only once");
		require(play.collect() == InventoryFullReason.GroundItem
			&& play.onGround("amber-key") == 1, "a full hotbar leaves the key and says why");
		play.requireStillPlayable("a full hotbar");

		play.hotbar = quantity(play.hotbar, sand, 0);
		require(play.collect() == InventoryFullReason.None, "the freed slot accepts the key");
		require(play.count("amber-key") == 1 && play.drops.length == 0, "the key moves from the ground exactly once");
		play.use("lock.vault");
		require(play.count("amber-key") == 0, "a rule can take a key that was on the ground");
	}

	/** Two new items for one reusable slot: the first is held, the second drops. */
	function checkSecondNewItem():Void {
		final play = begin(GIFT + "  do give-item player.start caxecraft:tideweave-suit 1\n", starterInventory(registry));
		play.use("note.key-giver");
		require(play.count("amber-key") == 1 && play.onGround("amber-key") == 0, "the first new item takes the empty slot");
		require(play.count("tideweave-suit") == 0 && play.onGround("tideweave-suit") == 1, "the second new item drops");
		play.requireStillPlayable("a second new item");
	}

	/** 63 of 64 berries plus two: one fits and one drops. */
	function checkPartialStack():Void {
		final play = begin("  do give-item player.start caxecraft:berries 2\n", holding(item("berries"), 63));
		play.use("note.key-giver");
		require(play.count("berries") == 64 && play.onGround("berries") == 1, "the hotbar takes the part of a gift that fits");
		require(play.collect() == InventoryFullReason.BerryStack, "berries that do not fit use the berry notice");
		play.requireStillPlayable("a partial stack");
	}

	/** The sword's stack limit is one, so a second sword drops. */
	function checkSecondSword():Void {
		final play = begin("  do give-item player.start caxecraft:copper-sword 1\n", starterInventory(registry));
		play.use("note.key-giver");
		require(play.count("copper-sword") == 1 && play.onGround("copper-sword") == 1, "a second sword drops");
		play.requireStillPlayable("a second sword");
	}

	/** A chest-like owner fills to one stack and leaves nothing on the ground. */
	function checkOtherOwner():Void {
		final play = begin("  do give-item door.vault caxecraft:berries 40\n  do give-item door.vault caxecraft:berries 40\n"
			+ "  do give-item player.start caxecraft:amber-key 1\n",
			starterInventory(registry), "inventory-has door.vault caxecraft:berries equal 64");
		play.use("note.key-giver");
		require(play.drops.length == 0 && play.count("berries") == 6, "a gift to another owner does not reach the player");
		play.use("lock.vault");
		require(play.state("door.vault") == "caxecraft:open", "another owner holds exactly one full stack");
		play.requireStillPlayable("a gift to a full owner");
	}

	/** More than one stack in one action is invalid content and does not load. */
	function checkInvalidQuantity():Void {
		require(start("  do give-item player.start caxecraft:berries 65\n", null) == null, "a gift above one stack must not load");
		require(start("  do give-item player.start caxecraft:berries 64\n", null) != null, "a gift of one full stack loads");
	}

	function begin(actions:String, hotbar:InventoryState, ?lockCondition:String):GiftPlay {
		final session = start(actions, lockCondition);
		if (session == null)
			throw "gift fixture map was rejected";
		return new GiftPlay(session, registry, hotbar);
	}

	/** Start Test Play with other gift actions, or return null when loading fails. */
	function start(actions:String, lockCondition:Null<String>):Null<GameSession> {
		var text = StringTools.replace(map, GIFT, actions);
		if (lockCondition != null)
			text = StringTools.replace(text, "inventory-has player.start caxecraft:amber-key greater-or-equal 1", lockCondition);
		final runtime = new EditorTestPlayRuntime(registry, registry, new ContentGenerationSequence());
		switch runtime.start({
			canonical: Bytes.ofString(text),
			playerOptions: {
				entityId: EntityId.fromValidatedStorageCode(1),
				initialHealth: MAX_HEALTH,
				aquaticProfile: registry.defaultAquaticProfile()
			}
		}) {
			case EditorTestPlayStarted:
			case EditorTestPlayRejected(_):
				return null;
		}
		final level = runtime.level();
		return level == null ? null : level.session();
	}

	function item(name:String):ItemDefinition {
		final found = registry.itemDefinition(new ContentId("caxecraft:" + name));
		if (found == null)
			throw 'gift fixture pack has no $name';
		return found;
	}

	/** The starting items with one quantity changed. */
	function holding(changed:ItemDefinition, amount:Int):InventoryState
		return quantity(starterInventory(registry), changed, amount);

	static function quantity(state:InventoryState, changed:ItemDefinition, amount:Int):InventoryState {
		final result = Inventory.withQuantity(state, changed, amount);
		if (result == null)
			throw "gift fixture quantity does not fit";
		return result;
	}

	static function read(store:ContentPackageStore, path:String):Bytes
		return switch store.read(path) {
			case PackageBytesRead(value): value.bytes;
			case PackageBytesRejected(_): throw 'gift fixture $path is unavailable';
		};

	public static inline function require(condition:Bool, message:String):Void {
		if (!condition)
			throw message;
	}
}

/**
	One running fixture with the two values that the application keeps for it.

	`CaxecraftApp` owns the hotbar and the list of drops between ticks. This class
	keeps them the same way and uses the same functions, so the checks cover the
	real hand-over without a window.
**/
private final class GiftPlay {
	public var hotbar:InventoryState;
	public var drops:Array<ItemDropState> = [];

	final session:GameSession;
	final registry:RuntimeContentRegistry;

	public function new(session:GameSession, registry:RuntimeContentRegistry, hotbar:InventoryState) {
		this.session = session;
		this.registry = registry;
		this.hotbar = hotbar;
		tick();
	}

	/** Interact with one object and advance the tick that runs its rule. */
	public function use(object:String):Void {
		GiftOverflowProbe.require(session.interactWithStatefulObject(new ScenarioId(object)), 'interaction with $object was refused');
		tick();
	}

	/** Collect what fits at the player's position and return why the rest stayed. */
	public function collect():InventoryFullReason {
		final body = session.readCharacter(EntityId.fromValidatedStorageCode(1)).body;
		final result = collectInRange(drops, hotbar, body.x, body.y, body.z);
		hotbar = result.inventory;
		drops = result.remaining;
		return result.refused;
	}

	public function count(name:String):Int
		return Inventory.countItem(hotbar, new ContentId("caxecraft:" + name));

	public function onGround(name:String):Int {
		var total = 0;
		for (drop in drops)
			if (drop.item.id.text() == "caxecraft:" + name)
				total += drop.amount;
		return total;
	}

	public function state(object:String):String {
		final value = session.statefulObjectState(new ScenarioId(object));
		return value == null ? "" : value.text();
	}

	/** After a stopped rule executor, both of these commands return unresolved. */
	public function requireStillPlayable(reason:String):Void {
		use("lock.vault");
		final bread = registry.itemDefinition(new ContentId("caxecraft:bread"));
		if (bread == null)
			throw "gift fixture pack has no bread";
		final pickup = session.collectAuthoredInventoryItem(0, hotbar, bread, 1);
		GiftOverflowProbe.require(pickup.resolved && pickup.collected == 1, 'a ground pickup must still work after $reason');
		hotbar = pickup.inventory;
		tick();
	}

	function tick():Void {
		final result = session.tick({
			intent: aquaticInput(0.0, 0.0, false, false),
			damagePolicy: CharacterDamagePolicy.Invulnerable,
			waterUpdateBudget: 0,
			inventory: hotbar
		});
		hotbar = result.inventory;
		for (drop in result.itemDrops)
			drops = withDrop(drops, drop);
		final flow = result.flow;
		GiftOverflowProbe.require(result.committed && flow != null && flow.diagnostics.length == 0, "a valid gift stopped the rules of the level");
	}
}
