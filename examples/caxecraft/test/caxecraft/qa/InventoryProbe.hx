package caxecraft.qa;

import caxecraft.domain.BlockKind;
import caxecraft.gameplay.Inventory;
import caxecraft.gameplay.InventoryState;
import caxecraft.gameplay.InventoryState.InventoryStack;
import caxecraft.gameplay.ItemDefinition;
import caxecraft.gameplay.ItemUse;
import caxecraft.gameplay.StarterKit.starterInventory;
import caxecraft.qa.FocusedContentFixture.FocusedContentRegistry;
import caxecraft.qa.FocusedContentFixture.holding;
import caxecraft.qa.FocusedContentFixture.testItem;
import caxecraft.scenario.ContentId;

/**
	Renderer-independent acceptance proof for the bounded hotbar.

	The items here are synthetic on purpose. The engine has never heard of
	`test:key`, so these checks fail if a hotbar rule starts to depend on a list of
	known items.
**/
final class InventoryProbe {
	static function main():Void {
		checkStarterKit();
		checkSelection();
		checkStacks();
		checkUnknownItems();
		Sys.println("caxecraft-inventory: 9 content-defined slots; selection, wrap, consume, " + "lossless collect, slot reuse, and full bounds passed");
	}

	/** The base kit keeps its familiar order when the pack defines its items. */
	static function checkStarterKit():Void {
		final state = starterInventory(new FocusedContentRegistry());
		require(state.selected == 0 && Inventory.countAt(state, 0) == 16, "starter grass slot");
		require(Inventory.selectedBlock(state) == BlockKind.Grass, "selected block mapping");
		require(Inventory.selectedUse(Inventory.select(state, 4)) == ItemUse.MeleeSword, "starter sword slot");
		require(Inventory.countItem(state, new ContentId("caxecraft:lantern")) == 1
			&& Inventory.countUse(state, ItemUse.LightSource) == 1, "starter lantern");
		require(state.stacks.length == 8, "an item that the pack does not define is left out");
	}

	static function checkSelection():Void {
		var state = Inventory.empty();
		require(Inventory.SLOT_COUNT == 9, "hotbar keeps nine slots");
		require(Inventory.selectedItem(state) == null
			&& Inventory.selectedUse(state) == ItemUse.NoItemUse
			&& Inventory.selectedBlock(state) == BlockKind.Air,
			"an unused slot has no item, use, or block");
		state = Inventory.cycle(state, -1);
		require(state.selected == 8, "negative cycle wraps");
		state = Inventory.cycle(state, 2);
		require(state.selected == 1, "positive cycle wraps");
		state = Inventory.select(state, 99);
		require(state.selected == 1, "invalid selection is inert");
	}

	static function checkStacks():Void {
		final dirt = testItem("dirt", PlaceBlock, Dirt);
		var state = holding(dirt, 24);
		final before = state;
		state = Inventory.consumeSelected(state);
		require(Inventory.countAt(state, 0) == 23 && Inventory.countAt(before, 0) == 24, "consume takes exactly one and keeps the earlier state");
		state = Inventory.collectItem(state, dirt, 1);
		require(Inventory.countAt(state, 0) == 24 && state.stacks.length == 1, "a collected item returns to its own stack");
		require(Inventory.countPlacing(state, BlockKind.Dirt) == 24
			&& Inventory.countPlacing(state, BlockKind.Sand) == 0, "materials are counted by effect");

		require(Inventory.countAt(holding(dirt, -4), 0) == 0
			&& Inventory.countAt(holding(dirt, 200), 0) == 64, "setup counts clamp to the item's bound");
		final emptied = holding(dirt, 0);
		require(Inventory.consumeSelected(emptied) == emptied, "empty consume is inert");
		require(Inventory.selectedItem(emptied) != null, "an emptied stack keeps showing its item");

		var partial = holding(dirt, 63);
		require(Inventory.acceptedAmount(partial, dirt, 2) == 1, "partial stack reports exact remaining capacity");
		partial = Inventory.collectItem(partial, dirt, 2);
		require(Inventory.countAt(partial, 0) == 64, "collection accepts only the amount that fits");
		require(Inventory.acceptedAmount(partial, dirt, 2) == 0 && Inventory.collectItem(partial, dirt, 2) == partial,
			"full item stack rejects collection without mutation");
		require(Inventory.countAt(Inventory.fillPlaceable(holding(dirt, 1)), 0) == 64, "setup fills a placeable stack");
	}

	/** New items need no engine list, and nine slots stay the only limit. */
	static function checkUnknownItems():Void {
		final key:ItemDefinition = {
			id: new ContentId("test:key"),
			maximumStack: 1,
			use: ItemUse.NoItemUse,
			placedBlock: BlockKind.Air
		};
		final stacks:Array<InventoryStack> = [
			for (index in 0...8)
				{item: testItem("gem-" + index, NoItemUse, Air), quantity: 1}
		];
		var state:InventoryState = Inventory.fromStacks(0, stacks);
		state = Inventory.collectItem(state, key, 5);
		require(Inventory.countItem(state, key.id) == 1
			&& Inventory.itemAt(state, 8) != null, "a new item takes the unused slot up to its own bound");
		require(Inventory.withQuantity(state, key, 2) == null, "a quantity above the item's bound is rejected");

		final ninth = testItem("late", NoItemUse, Air);
		require(Inventory.acceptedAmount(state, ninth, 1) == 0
			&& Inventory.collectItem(state, ninth, 1) == state
			&& Inventory.withQuantity(state, ninth, 1) == null,
			"nine held items leave no slot for a tenth");
		require(Inventory.withQuantity(state, ninth, 0) == state, "removing an item that is not held changes nothing");
		state = Inventory.consumeSelected(state);
		state = Inventory.collectItem(state, ninth, 1);
		require(Inventory.countAt(state, 0) == 1
			&& Inventory.countItem(state, ninth.id) == 1
			&& state.stacks.length == 9, "a new item reuses an emptied slot");
	}

	static inline function require(condition:Bool, message:String):Void {
		if (!condition)
			throw message;
	}
}
