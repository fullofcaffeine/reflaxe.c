package caxecraft.qa;

import caxecraft.app.EditorTestPlayRuntime;
import caxecraft.app.EditorTestPlayRuntime.EditorTestPlayStartResult;
import caxecraft.content.ContentGenerationSequence;
import caxecraft.content.ContentPackageModel.ContentPackageReadResult;
import caxecraft.content.ContentPackageStore;
import caxecraft.content.RuntimeContentPack;
import caxecraft.content.RuntimeContentPack.RuntimeContentPackResult;
import caxecraft.domain.Aquatics.input as aquaticInput;
import caxecraft.domain.BlockKind;
import caxecraft.domain.CharacterDamagePolicy;
import caxecraft.domain.CharacterMovementPolicy;
import caxecraft.domain.EntityId;
import caxecraft.domain.GameSession;
import caxecraft.domain.Vitals.MAX_HEALTH;
import caxecraft.gameplay.Inventory;
import caxecraft.gameplay.InventoryState;
import caxecraft.gameplay.ItemUse;
import caxecraft.gameplay.StarterKit.starterInventory;
import caxecraft.scenario.ContentId;
import caxecraft.scenario.ScenarioId;
import haxe.io.Bytes;

/**
	Prove that a key defined only by content opens a door in editor Test Play.

	The probe takes the shipped content pack and adds one item record, the amber
	key. No Haxe source under `src` knows that item. A small CaxeMap holds a door,
	a lock, a key on the ground, and a note that gives a key. The real Test Play
	runtime then plays it, so this covers the pack decoder, the level loader,
	CaxeFlow, collision, and the hotbar together.

	The function returns zero, or the number of the first broken step. It is
	module-level because the probe has no state of its own.
**/
function checkKeyDoor(store:ContentPackageStore):Int {
	final pack = switch store.read("packs/caxecraft/base/content.json") {
		case PackageBytesRead(value): value.bytes;
		case PackageBytesRejected(_): return 300;
	};
	final map = switch store.read("test/fixtures/caxemap/runtime-key-door.caxemap") {
		case PackageBytesRead(value): value.bytes;
		case PackageBytesRejected(_): return 301;
	};
	final extended = withAmberKey(pack);
	if (extended == null)
		return 302;
	final registry = switch RuntimeContentPack.decode(extended) {
		case RuntimeContentPackReady(value): value;
		case RuntimeContentPackRejected(_): return 303;
	};
	final keyId = new ContentId("caxecraft:amber-key");
	final key = registry.itemDefinition(keyId);
	if (key == null || key.maximumStack != 2 || key.use != ItemUse.NoItemUse || key.placedBlock != BlockKind.Air)
		return 304;
	// The hotbar asks for exactly this presentation, so the key has a picture.
	final icon = registry.itemPresentation(registry.itemStorageCode(keyId));
	if (icon == null || icon.asset != "items" || icon.cellIndex != 8)
		return 305;

	final testPlay = new EditorTestPlayRuntime(registry, registry, new ContentGenerationSequence());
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
			return 306;
	}
	final level = testPlay.level();
	if (level == null)
		return 307;
	final session = level.session();
	final door = new ScenarioId("door.vault");
	final lock = new ScenarioId("lock.vault");
	final note = new ScenarioId("note.key-giver");
	final open = "caxecraft:open";

	// Without a key, the lock does nothing and the door blocks the way.
	var hotbar = tick(session, starterInventory(registry), 0.0);
	if (!session.interactWithStatefulObject(lock))
		return 308;
	hotbar = tick(session, hotbar, 0.0);
	if (stateOf(session, door) == open || Inventory.countItem(hotbar, keyId) != 0)
		return 309;
	hotbar = walk(session, hotbar, 1.0);
	if (playerX(session) > 4.5)
		return 310;
	hotbar = walk(session, hotbar, -1.0);

	// The closed door also stops a player who flies.
	session.setPlayerMovement(CharacterMovementPolicy.MayFly);
	if (!session.togglePlayerFlight())
		return 319;
	hotbar = walk(session, hotbar, 1.0);
	if (playerX(session) > 4.5 || !session.playerIsFlying())
		return 320;
	session.setPlayerMovement(CharacterMovementPolicy.GroundOnly);
	hotbar = walk(session, hotbar, -1.0);

	// An authored gift appears in the hotbar beside the starting items.
	if (!session.interactWithStatefulObject(note))
		return 311;
	hotbar = tick(session, hotbar, 0.0);
	if (Inventory.countItem(hotbar, keyId) != 1 || Inventory.countItem(hotbar, new ContentId("caxecraft:berries")) != 6)
		return 312;

	// A key taken from the ground joins the same stack.
	final pickup = session.collectAuthoredInventoryItem(0, hotbar, key, 1);
	hotbar = pickup.inventory;
	if (!pickup.resolved || pickup.collected != 1 || Inventory.countItem(hotbar, keyId) != 2)
		return 313;

	// The lock sees the hotbar, takes one key, and opens the door.
	if (!session.interactWithStatefulObject(lock))
		return 314;
	hotbar = tick(session, hotbar, 0.0);
	if (stateOf(session, door) != open)
		return 315;
	if (Inventory.countItem(hotbar, keyId) != 1)
		return 316;
	hotbar = walk(session, hotbar, 1.0);
	if (playerX(session) < 5.5)
		return 317;
	return testPlay.stop() ? 0 : 318;
}

/** Advance one real session tick and keep the hotbar that rules returned. */
private function tick(session:GameSession, hotbar:InventoryState, moveX:Float):InventoryState
	return session.tick({
		intent: aquaticInput(moveX, 0.0, false, false),
		damagePolicy: CharacterDamagePolicy.Invulnerable,
		waterUpdateBudget: 0,
		inventory: hotbar
	}).inventory;

/**
	Hold one move key long enough to pass the door when nothing blocks it.

	A `moveX` of 1 walks toward the door, and -1 returns to the lock and stops there.
**/
private function walk(session:GameSession, hotbar:InventoryState, moveX:Float):InventoryState {
	var current = hotbar;
	for (_ in 0...150) {
		if (moveX < 0.0 && playerX(session) <= 1.5)
			break;
		current = tick(session, current, moveX);
	}
	return current;
}

private function playerX(session:GameSession):Float
	return session.readCharacter(EntityId.fromValidatedStorageCode(1)).body.x;

private function stateOf(session:GameSession, id:ScenarioId):String {
	final state = session.statefulObjectState(id);
	return state == null ? "" : state.text();
}

/**
	Insert the key before the first item, which keeps the list in ID order.

	The test edits the shipped bytes instead of keeping a second pack, so the two
	cannot drift apart. Null means that the expected first item was not found.
**/
function withAmberKey(pack:Bytes):Null<Bytes> {
	final text = pack.getString(0, pack.length);
	final marker = '    {\n      "id": "caxecraft:berries",';
	final at = text.indexOf(marker);
	if (at < 0)
		return null;
	final record = '    {\n      "id": "caxecraft:amber-key",\n      "maxStack": 2,\n      "useProfile": "none",\n'
		+ '      "placementBlock": null,\n      "aquaticProfile": null,\n'
		+ '      "icon": {\n        "asset": "items",\n        "cell": "amber-shard"\n      }\n    },\n';
	return Bytes.ofString(text.substring(0, at) + record + text.substring(at));
}
