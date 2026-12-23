package caxecraft.gameplay;

/**
	One item and how many of it the player holds.

	A quantity of zero is meaningful: the slot still shows its last item, so the
	hotbar does not rearrange itself when the player uses the last berry.
	`Inventory` gives such a slot to a new item only when no unused slot is left.
**/
typedef InventoryStack = {
	final item:ItemDefinition;
	final quantity:Int;
}

/**
	The immutable hotbar shared by gameplay, CaxeFlow rules, and the renderer.

	`stacks` lists the used slots from left to right. Its length is at most
	`Inventory.SLOT_COUNT`; later slots are empty. Each item occurs at most once.
	The stacks name content-pack items rather than fixed fields, so the engine
	does not limit which items a pack may define.

	Only `Inventory` builds these values. Every change returns a new state and
	leaves the old array untouched, so a caller may keep an earlier state, as the
	editor does while Test Play runs.
**/
typedef InventoryState = {
	/** Selected slot from zero to `Inventory.SLOT_COUNT - 1`; it may be empty. */
	final selected:Int;

	final stacks:Array<InventoryStack>;
}
