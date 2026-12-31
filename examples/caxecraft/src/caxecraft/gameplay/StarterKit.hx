package caxecraft.gameplay;

import caxecraft.gameplay.InventoryState.InventoryStack;
import caxecraft.scenario.ContentId;
import caxecraft.scenario.Scenario;
import caxecraft.scenario.ScenarioContentRegistry;

/**
	The items a player holds when Adventure begins.

	This list is the one remaining place where Haxe names base-pack items. It is
	transitional: `docs/caxecraft-modding.md` assigns starting inventory to
	authored session setup, and `haxe_c-xge.20.4` owns that migration. No mechanic
	reads this list, so adding an item to a pack does not require a change here.

	The functions are module-level because the kit is a fixed description with no
	state, identity, or lifetime for a class to own.
**/
/** One requested starting stack before the content pack resolves its item. */
typedef StarterStack = {
	final itemType:ContentId;
	final quantity:Int;
}

/** Starting stacks in slot order. Sand starts empty but shows its slot. */
function starterStacks():Array<StarterStack>
	return [
		{itemType: new ContentId("caxecraft:grass-block"), quantity: 16},
		{itemType: new ContentId("caxecraft:dirt-block"), quantity: 24},
		{itemType: new ContentId("caxecraft:stone-block"), quantity: 12},
		{itemType: new ContentId("caxecraft:haxeforge"), quantity: 1},
		{itemType: new ContentId("caxecraft:copper-sword"), quantity: 1},
		{itemType: new ContentId("caxecraft:berries"), quantity: 6},
		{itemType: new ContentId("caxecraft:bread"), quantity: 3},
		{itemType: new ContentId("caxecraft:lantern"), quantity: 1},
		{itemType: new ContentId("caxecraft:sand-block"), quantity: 0}
	];

/**
	Resolve the kit through the selected pack and return a ready hotbar.

	An item that the pack does not define is left out. The other stacks move left,
	so a smaller pack still starts with a valid hotbar.
**/
function starterInventory(registry:ScenarioContentRegistry):InventoryState {
	final stacks:Array<InventoryStack> = [];
	for (requested in starterStacks()) {
		final item = registry.itemDefinition(requested.itemType);
		if (item != null)
			stacks.push({item: item, quantity: requested.quantity});
	}
	return Inventory.fromStacks(0, stacks);
}

/**
	Let the player test a pickup rule even when the kit already fills that stack.
	Keep the same slots and remove only enough units for the largest matching
	placement. Taking an item still uses the ordinary inventory transaction.
	The level and the kit for the game outside Test Play stay unchanged.
**/
function reservePickupSpace(kit:InventoryState, draft:Scenario):InventoryState {
	final stacks:Array<InventoryStack> = [];
	for (stack in kit.stacks) {
		var quantity = stack.quantity;
		if (quantity > 0 && hasPickupRule(draft, stack.item.id)) {
			for (object in draft.objects)
				switch object.placement {
					case Item(type, amount, _) if (type.text() == stack.item.id.text()):
						final room = stack.item.maximumStack - amount;
						if (room < quantity)
							quantity = room;
					case _:
				}
		}
		stacks.push({item: stack.item, quantity: quantity});
	}
	return Inventory.fromStacks(kit.selected, stacks);
}

/** Only an authored collection event needs space in the starting stack. */
private function hasPickupRule(draft:Scenario, item:ContentId):Bool {
	for (rule in draft.flow.rules)
		switch rule.event {
			case ItemCollected(type) if (type.text() == item.text()):
				return true;
			case _:
		}
	return false;
}
