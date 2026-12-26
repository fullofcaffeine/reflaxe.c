package caxecraft.qa;

import caxecraft.content.ActorContentResolver.ActorContentResolution;
import caxecraft.content.LevelContentResolver;
import caxecraft.content.LevelContentResolver.ActorPresentationResolution;
import caxecraft.content.LevelContentResolver.FluidContentResolution;
import caxecraft.content.LevelContentResolver.ItemContentResolution;
import caxecraft.content.LevelContentResolver.ItemStorageCode;
import caxecraft.content.LevelContentResolver.LevelFluidSimulation;
import caxecraft.content.LevelContentResolver.TerrainContentResolution;
import caxecraft.content.LevelContentResolver.TerrainStorageCode;
import caxecraft.content.LevelContentResolver.StatefulObjectContentResolution;
import caxecraft.content.LevelContentResolver.StatefulObjectCollisionProfile;
import caxecraft.content.LevelContentResolver.StatefulObjectBounds;
import caxecraft.content.LevelContentResolver.StatefulObjectStateMechanics;
import caxecraft.domain.Companion.CompanionProfile;
import caxecraft.domain.ActorControllerProfile;
import caxecraft.domain.AquaticEquipment;
import caxecraft.domain.AquaticProfile;
import caxecraft.domain.Aquatics.profile as createAquaticProfile;
import caxecraft.domain.BlockKind;
import caxecraft.gameplay.Inventory;
import caxecraft.gameplay.InventoryState;
import caxecraft.gameplay.ItemDefinition;
import caxecraft.gameplay.ItemUse;
import caxecraft.scenario.ContentId;
import caxecraft.scenario.ScenarioContentRegistry;

/**
 * Supplies the smallest manually reviewed content oracle used by focused tests.
 *
 * Product tests that prove JSON loading use `RuntimeContentRegistry` and the
 * real packaged files. Lower-level actor, level, and session tests need only a
 * few stable mechanics facts, so this module states those expectations by hand
 * and avoids making file I/O or schema decoding part of their failure surface.
 */
/** Standard movement and survival facts expected by focused game tests. */
function standardAquaticProfile():AquaticProfile
	return createAquaticProfile(120, 4, 0.35, 14.0, 20.0, 12.0, 0.18, 20, false, false);

/** One suit with the Tideweave movement and survival facts, for session tests. */
function tideweaveEquipment():AquaticEquipment
	return {
		item: new ContentId("caxecraft:tideweave-suit"),
		profile: createAquaticProfile(1200, 12, 0.9, 18.0, 22.0, 14.0, 0.1, 20, true, true)
	};

/** Build one synthetic item so mechanics tests do not depend on a content pack. */
function testItem(name:String, use:ItemUse, placedBlock:BlockKind):ItemDefinition
	return {
		id: new ContentId("test:" + name),
		maximumStack: 64,
		use: use,
		placedBlock: placedBlock
	};

/** Build a hotbar with one stack in its selected first slot. */
function holding(item:ItemDefinition, quantity:Int):InventoryState
	return Inventory.fromStacks(0, [{item: item, quantity: quantity}]);

/**
 * Resolves only the authored facts needed by focused engine regressions.
 *
 * A class is appropriate despite the lack of mutable state because the parser
 * and level planner require nominal `ScenarioContentRegistry` and
 * `LevelContentResolver` implementations. Module functions cannot satisfy
 * those interfaces. The real game never constructs this test-only type.
 */
final class FocusedContentRegistry implements ScenarioContentRegistry implements LevelContentResolver {
	/** Construct one stateless, manually reviewed test oracle. */
	public function new() {}

	/** Admit the one engine feature required by current focused maps. */
	public function supportsFeature(id:ContentId):Bool
		return id.text() == "caxecraft:core";

	/** Identify the one terrain value that means empty space. */
	public function isAirBlock(id:ContentId):Bool
		return id.text() == "caxecraft:air";

	/** Report whether the fixture owns a compact terrain code for this ID. */
	public function hasBlock(id:ContentId):Bool
		return terrainStorageCode(id) >= 0;

	/** Return the manually reviewed compact terrain byte, or `-1` if unknown. */
	public function blockStorageCode(id:ContentId):Int
		return terrainStorageCode(id);

	/** Reverse the fixed terrain table for authoritative event adapters. */
	public function blockContentIdForStorageCode(code:Int):Null<ContentId> {
		return switch code {
			case 0: new ContentId("caxecraft:air");
			case 1: new ContentId("caxecraft:grass");
			case 2: new ContentId("caxecraft:dirt");
			case 3: new ContentId("caxecraft:stone");
			case 4: new ContentId("caxecraft:bedrock");
			case 5: new ContentId("caxecraft:sand");
			case 6: new ContentId("caxecraft:wood");
			case 7: new ContentId("caxecraft:leaves");
			case 8: new ContentId("caxecraft:snow");
			case 9: new ContentId("caxecraft:ash");
			case _: null;
		};
	}

	/** Admit the bounded-water definition used by current focused maps. */
	public function hasFluid(id:ContentId):Bool
		return id.text() == "caxecraft:water" || id.text() == "caxecraft:mist";

	/** Report whether the fixture owns a stable item code for this ID. */
	public function hasItem(id:ContentId):Bool
		return itemStorageCode(id) >= 0;

	/** Return the manually reviewed pack-local item code, or `-1` if unknown. */
	public function itemStorageCode(id:ContentId):Int {
		return switch id.text() {
			case "caxecraft:berries": 0;
			case "caxecraft:bread": 1;
			case "caxecraft:copper-sword": 2;
			case "caxecraft:dirt-block": 3;
			case "caxecraft:grass-block": 4;
			case "caxecraft:haxeforge": 5;
			case "caxecraft:lantern": 6;
			case "caxecraft:stone-block": 7;
			case "caxecraft:tideweave-suit": 8;
			case _: -1;
		}
	}

	/** Admit the enemy of the focused maps, and Browser, who only speaks in Evergrove. */
	public function hasEntity(id:ContentId):Bool
		return id.text() == "caxecraft:mossling" || id.text() == "caxecraft:browser" || isCompanion(id);

	/** Admit the one companion that the shipped Evergrove level places. */
	public function isCompanion(id:ContentId):Bool
		return id.text() == "caxecraft:ivvy";

	/** Admit the guide of the focused maps, and Ceesh, who only speaks in Evergrove. */
	public function hasNpc(id:ContentId):Bool
		return id.text() == "caxecraft:nia" || id.text() == "caxecraft:ceesh";

	/** Prefab definitions are outside this fixture's admitted slice. */
	public function hasPrefab(id:ContentId):Bool
		return false;

	/** Admit the generic test control and the objects that the shipped Evergrove level places. */
	public function hasStatefulObject(id:ContentId):Bool
		return statefulObjectStates(id).length > 0;

	/** Admit every state that one of the known objects can have. */
	public function hasState(id:ContentId):Bool
		return switch id.text() {
			case "caxecraft:active" | "caxecraft:idle" | "caxecraft:raised" | "caxecraft:lowered" | "caxecraft:waiting" | "caxecraft:entered": true;
			case _: false;
		};

	/** Keep each state bound to the objects that own it. */
	public function statefulObjectHasState(objectType:ContentId, state:ContentId):Bool {
		for (known in statefulObjectStates(objectType))
			if (known.state.text() == state.text())
				return true;
		return false;
	}

	/** Admit the two feedback effects referenced by existing scenario tests. */
	public function hasEffect(id:ContentId):Bool
		return id.text() == "caxecraft:berry-pickup" || id.text() == "caxecraft:copper-strike";

	/** Admit the two synthetic controls used by the spatial Flow boundary probe. */
	public function hasSignal(id:ContentId):Bool
		return id.text() == "caxecraft:disable-zone" || id.text() == "caxecraft:enable-zone";

	/** Return the manually authored inventory bound, or zero if unknown. */
	public function maximumItemQuantity(id:ContentId):Int {
		return switch id.text() {
			case "caxecraft:berries", "caxecraft:bread", "caxecraft:dirt-block", "caxecraft:grass-block", "caxecraft:lantern", "caxecraft:stone-block": 64;
			case "caxecraft:copper-sword", "caxecraft:haxeforge", "caxecraft:tideweave-suit": 1;
			case _: 0;
		}
	}

	/** Return the manually authored carrying and use facts, or null if unknown. */
	public function itemDefinition(id:ContentId):Null<ItemDefinition> {
		return switch id.text() {
			case "caxecraft:berries": carried(id, ConsumeOneHeart, Air);
			case "caxecraft:bread": carried(id, NoItemUse, Air);
			case "caxecraft:copper-sword": carried(id, MeleeSword, Air);
			case "caxecraft:dirt-block": carried(id, PlaceBlock, Dirt);
			case "caxecraft:grass-block": carried(id, PlaceBlock, Grass);
			case "caxecraft:haxeforge": carried(id, HaxeforgeTool, Air);
			case "caxecraft:lantern": carried(id, LightSource, Air);
			case "caxecraft:stone-block": carried(id, PlaceBlock, Stone);
			case "caxecraft:tideweave-suit": carried(id, EquipAquatic, Air);
			case _: null;
		}
	}

	/** Combine one item's mechanic with the stack bound stated above. */
	function carried(id:ContentId, use:ItemUse, placedBlock:BlockKind):ItemDefinition
		return {
			id: id,
			maximumStack: maximumItemQuantity(id),
			use: use,
			placedBlock: placedBlock
		};

	/** Resolve one known terrain ID into its nominal storage value. */
	public function resolveTerrain(id:ContentId):TerrainContentResolution {
		final code = terrainStorageCode(id);
		return code < 0 ? UnknownTerrainContent : TerrainContentResolved(TerrainStorageCode.fromValidated(code));
	}

	/** Resolve water into the bounded simulator and reviewed atlas cell. */
	public function resolveFluid(id:ContentId):FluidContentResolution // Mist has another picture than water, so one level with both is ambiguous.
		return hasFluid(id) ? FluidContentResolved(LevelFluidSimulation.BoundedWater, id.text() == "caxecraft:water" ? 5 : 6) : UnknownFluidContent;

	/** Resolve one known item ID into its pack-local storage value. */
	public function resolveItem(id:ContentId):ItemContentResolution {
		final code = itemStorageCode(id);
		return code < 0 ? UnknownItemContent : ItemContentResolved(ItemStorageCode.fromValidated(code));
	}

	/** Resolve one synthetic supplemental atlas and one legacy entity cell for focused maps. */
	public function resolveActorPresentation(id:ContentId):ActorPresentationResolution {
		return switch id.text() {
			case "caxecraft:nia": ActorPresentationResolved("fixture-actors", 4);
			case "caxecraft:mossling": ActorPresentationResolved("entities", 8);
			case "caxecraft:browser" | "caxecraft:ceesh": ActorPresentationResolved("fixture-actors", 5);
			case _: UnknownActorPresentation;
		}
	}

	/**
	 * Resolve one known object in one of its states.
	 *
	 * Every object has the same size and picture here, because the focused tests
	 * compare states and rules. The real sizes belong to the content pack.
	 */
	public function resolveStatefulObject(id:ContentId, state:ContentId):StatefulObjectContentResolution {
		final states = statefulObjectStates(id);
		final bounds:StatefulObjectBounds = {widthMilli: 1000, heightMilli: 1000, depthMilli: 1000};
		for (index in 0...states.length)
			if (states[index].state.text() == state.text())
				return StatefulObjectContentResolved(2500, bounds, states, "adventure-items", index + 1);
		return UnknownStatefulObjectContent;
	}

	/** List the states of one known object, or no state for an unknown object. */
	function statefulObjectStates(id:ContentId):Array<StatefulObjectStateMechanics> {
		return switch id.text() {
			case "caxecraft:glyph-control": [
					{state: new ContentId("caxecraft:active"), collision: StatefulObjectSolid, visible: true},
					{state: new ContentId("caxecraft:idle"), collision: StatefulObjectPassable, visible: false}
				];
			case "caxecraft:plank-bridge": [
					{state: new ContentId("caxecraft:lowered"), collision: StatefulObjectSolid, visible: true},
					{state: new ContentId("caxecraft:raised"), collision: StatefulObjectPassable, visible: false}
				];
			case "caxecraft:gate-relay": [
					{state: new ContentId("caxecraft:waiting"), collision: StatefulObjectSolid, visible: true},
					{state: new ContentId("caxecraft:entered"), collision: StatefulObjectSolid, visible: true}
				];
			case "caxecraft:sign-board" | "caxecraft:sign-browser": [
					{state: new ContentId("caxecraft:waiting"), collision: StatefulObjectPassable, visible: true}
				];
			case _: [];
		};
	}

	/** Resolve Nia's manually reviewed mechanics or report exact kind/absence. */
	public function resolveNpc(id:ContentId):ActorContentResolution {
		if (id.text() == "caxecraft:nia")
			return ActorContentResolved({
				maximumHealth: 6,
				aquaticProfile: standardAquaticProfile(),
				controller: StationaryDialogue(3500)
			});
		return id.text() == "caxecraft:mossling" ? WrongActorContentKind(EnemyContent) : UnknownActorContent;
	}

	/** Resolve the admitted companion with a reviewed reach. */
	public function resolveCompanion(id:ContentId):Null<CompanionProfile>
		return isCompanion(id) ? {type: id, reach: 3.0} : null;

	/** Resolve Mossling's manually reviewed mechanics or report exact kind/absence. */
	public function resolveEnemy(id:ContentId):ActorContentResolution {
		if (id.text() == "caxecraft:mossling")
			return ActorContentResolved({
				maximumHealth: 3,
				aquaticProfile: standardAquaticProfile(),
				controller: WanderChaseMelee({
					noticeRadiusMilli: 6000,
					strikeRadiusMilli: 3000,
					attackRadiusMilli: 1400,
					windupTicks: 8,
					recoveryTicks: 12,
					stepMilli: 80,
					drop: new ContentId("caxecraft:mossling-berries")
				})
			});
		return id.text() == "caxecraft:nia" ? WrongActorContentKind(NpcContent) : UnknownActorContent;
	}

	/** Map one authored terrain ID to the exact byte asserted by level tests. */
	function terrainStorageCode(id:ContentId):Int {
		return switch id.text() {
			case "caxecraft:air": 0;
			case "caxecraft:ash": 9;
			case "caxecraft:bedrock": 4;
			case "caxecraft:dirt": 2;
			case "caxecraft:grass": 1;
			case "caxecraft:leaves": 7;
			case "caxecraft:sand": 5;
			case "caxecraft:snow": 8;
			case "caxecraft:stone": 3;
			case "caxecraft:wood": 6;
			case _: -1;
		}
	}
}
