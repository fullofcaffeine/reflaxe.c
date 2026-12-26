package caxecraft.scenario;

import caxecraft.gameplay.ItemDefinition;

/**
	Compile-time game-content facts used by scenario validation and level loading.

	The file format names content; it never loads code. A game supplies this
	closed registry from ordinary typed Haxe before a candidate can become live.
**/
interface ScenarioContentRegistry {
	function supportsFeature(id:ContentId):Bool;
	function isAirBlock(id:ContentId):Bool;
	function hasBlock(id:ContentId):Bool;

	/** Return the compact world byte for a known block, or `-1` when unknown. */
	function blockStorageCode(id:ContentId):Int;

	/** Return the stable block ID for a compact world byte, or null when unknown. */
	function blockContentIdForStorageCode(code:Int):Null<ContentId>;

	function hasFluid(id:ContentId):Bool;
	function hasItem(id:ContentId):Bool;

	/** Return the pack-local item code for a known item, or `-1` when unknown. */
	function itemStorageCode(id:ContentId):Int;

	function hasEntity(id:ContentId):Bool;

	/**
		True when this entity is a companion.

		A level may place one, and no rule may wait for its defeat.
	**/
	function isCompanion(id:ContentId):Bool;

	function hasNpc(id:ContentId):Bool;
	function hasPrefab(id:ContentId):Bool;
	function hasStatefulObject(id:ContentId):Bool;
	function hasState(id:ContentId):Bool;

	/** True only when one state belongs to the named stateful-object type. */
	function statefulObjectHasState(objectType:ContentId, state:ContentId):Bool;

	function hasEffect(id:ContentId):Bool;
	function hasSignal(id:ContentId):Bool;
	function maximumItemQuantity(id:ContentId):Int;

	/**
		Return the carrying and use facts of one item, or null when unknown.

		CaxeFlow needs these facts to put an authored gift into the player's hotbar.
		`maximumStack` must equal `maximumItemQuantity` for the same item.
	**/
	function itemDefinition(id:ContentId):Null<ItemDefinition>;
}
