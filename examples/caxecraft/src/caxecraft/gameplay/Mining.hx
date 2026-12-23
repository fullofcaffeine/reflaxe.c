package caxecraft.gameplay;

import caxecraft.domain.BlockCoord;
import caxecraft.domain.BlockKind;
import caxecraft.domain.World;
import caxecraft.domain.WorldCells;

/**
 * Try to collect the pointed-at block as one indivisible game operation.
 *
 * `drop` is the item that the content pack declares for the block at
 * `coordinate`, or null when the pack declares none. The caller resolves it,
 * because terrain-to-item mapping is content and this rule needs no registry.
 *
 * Capacity is checked before the world changes. This order matters: removing
 * first and discovering a full stack second would silently destroy the block.
 * Creative mode intentionally bypasses this rule and calls `World.remove`
 * directly because its building inventory is unlimited.
 */
function attempt(cells:WorldCells, coordinate:BlockCoord, inventory:InventoryState, drop:Null<ItemDefinition>):MiningResult {
	if (drop == null || World.query(cells, coordinate) == BlockKind.Air)
		return result(inventory, BlockUnavailable);
	if (Inventory.acceptedAmount(inventory, drop, 1) != 1)
		return result(inventory, InventoryFull);
	if (!World.remove(cells, coordinate))
		return result(inventory, BlockUnavailable);
	return result(Inventory.collectItem(inventory, drop, 1), Collected);
}

private inline function result(inventory:InventoryState, outcome:MiningOutcome):MiningResult
	return {inventory: inventory, outcome: outcome};
