package caxecraft.gameplay;

import caxecraft.domain.BlockKind;
import caxecraft.gameplay.InventoryState.InventoryStack;
import caxecraft.scenario.ContentId;

/**
	Deterministic operations for Caxecraft's bounded nine-slot hotbar.

	The number of slots is an engine rule. The items in them are content, so every
	operation works on an `ItemDefinition` or its `ContentId` and none of them
	names an item. Mining, pickups, item use, and CaxeFlow all change the hotbar
	through this one module, which keeps capacity rules identical for all of them.
**/
final class Inventory {
	/** Number of hotbar slots, and therefore of different items held at once. */
	public static inline final SLOT_COUNT:Int = 9;

	/** A hotbar without items and with its first slot selected. */
	public static function empty():InventoryState
		return {selected: 0, stacks: []};

	/** Select an exact slot. Invalid device/script values leave state unchanged. */
	public static function select(state:InventoryState, slot:Int):InventoryState {
		if (slot < 0 || slot >= SLOT_COUNT || slot == state.selected)
			return state;
		return {selected: slot, stacks: state.stacks};
	}

	/** Move one or more slots and wrap at either end. */
	public static function cycle(state:InventoryState, delta:Int):InventoryState {
		if (delta == 0)
			return state;
		var next = state.selected + delta;
		while (next < 0)
			next += SLOT_COUNT;
		while (next >= SLOT_COUNT)
			next -= SLOT_COUNT;
		return select(state, next);
	}

	/** The item shown in one slot, or null for an unused or invalid slot. */
	public static function itemAt(state:InventoryState, slot:Int):Null<ItemDefinition>
		return slot < 0 || slot >= state.stacks.length ? null : state.stacks[slot].item;

	/** The quantity in one slot; unused and invalid slots contain zero. */
	public static function countAt(state:InventoryState, slot:Int):Int
		return slot < 0 || slot >= state.stacks.length ? 0 : state.stacks[slot].quantity;

	/** The item in the selected slot, or null when that slot is unused. */
	public static function selectedItem(state:InventoryState):Null<ItemDefinition>
		return itemAt(state, state.selected);

	/** The mechanic of the selected item. An unused slot has no use. */
	public static function selectedUse(state:InventoryState):ItemUse {
		final item = selectedItem(state);
		return item == null ? NoItemUse : item.use;
	}

	/** The selected material, or Air when the selected item cannot be placed. */
	public static function selectedBlock(state:InventoryState):BlockKind {
		final item = selectedItem(state);
		return item == null ? Air : item.placedBlock;
	}

	/** Count one item by its content identity; an item not held counts as zero. */
	public static function countItem(state:InventoryState, id:ContentId):Int
		return countAt(state, slotOf(state, id));

	/** Count every held item that selects one engine mechanic. */
	public static function countUse(state:InventoryState, use:ItemUse):Int {
		var total = 0;
		for (stack in state.stacks)
			if (stack.item.use == use)
				total += stack.quantity;
		return total;
	}

	/** Count every held item that places one terrain material. */
	public static function countPlacing(state:InventoryState, kind:BlockKind):Int {
		var total = 0;
		for (stack in state.stacks)
			if (stack.item.use == PlaceBlock && stack.item.placedBlock == kind)
				total += stack.quantity;
		return total;
	}

	/**
		How much of one offered stack fits without discarding an existing item.

		Callers use this before changing a world drop or removing terrain. A new
		item fits only when some slot is unused or holds a stack of zero.
	**/
	public static function acceptedAmount(state:InventoryState, item:ItemDefinition, offered:Int):Int {
		if (offered <= 0)
			return 0;
		final slot = slotOf(state, item.id);
		if (slot < 0 && freeSlot(state) < 0)
			return 0;
		final space = item.maximumStack - countAt(state, slot);
		if (space <= 0)
			return 0;
		return offered < space ? offered : space;
	}

	/** Add the part of an offered stack that fits; a full hotbar is unchanged. */
	public static function collectItem(state:InventoryState, item:ItemDefinition, amount:Int):InventoryState {
		final accepted = acceptedAmount(state, item, amount);
		if (accepted <= 0)
			return state;
		final replacement = withQuantity(state, item, countItem(state, item.id) + accepted);
		return replacement == null ? state : replacement;
	}

	/** Remove one selected item. Empty and invalid slots fail without mutation. */
	public static function consumeSelected(state:InventoryState):InventoryState {
		final item = selectedItem(state);
		final count = countAt(state, state.selected);
		if (item == null || count <= 0)
			return state;
		final replacement = withQuantity(state, item, count - 1);
		return replacement == null ? state : replacement;
	}

	/**
		Set the exact quantity of one item, or return null when it cannot be held.

		Every single-item change goes through here. Null means that the quantity is
		outside the item's own limit or that a new item found no free slot; the
		caller keeps its previous state in both cases. Setting an item that is not
		held to zero is a successful no-op, because it takes no slot.
	**/
	public static function withQuantity(state:InventoryState, item:ItemDefinition, quantity:Int):Null<InventoryState> {
		if (quantity < 0 || quantity > item.maximumStack)
			return null;
		var slot = slotOf(state, item.id);
		if (slot < 0) {
			if (quantity == 0)
				return state;
			slot = freeSlot(state);
			if (slot < 0)
				return null;
		}
		return replaceSlot(state, slot, {item: item, quantity: quantity});
	}

	/**
		Build a hotbar in an exact slot order, including stacks of zero.

		This is for setup, where the order is a deliberate choice. Quantities are
		limited to each item's stack size, and slots after the ninth are ignored.
		The caller lists each item once.
	**/
	public static function fromStacks(selected:Int, source:Array<InventoryStack>):InventoryState {
		final stacks:Array<InventoryStack> = [];
		for (stack in source)
			if (stacks.length < SLOT_COUNT)
				stacks.push({item: stack.item, quantity: boundedQuantity(stack.item, stack.quantity)});
		return select({selected: 0, stacks: stacks}, selected);
	}

	/** Fill every held stack that places terrain, for full-capacity tests. */
	public static function fillPlaceable(state:InventoryState):InventoryState {
		final stacks:Array<InventoryStack> = [];
		for (stack in state.stacks)
			stacks.push({item: stack.item, quantity: stack.item.use == PlaceBlock ? stack.item.maximumStack : stack.quantity});
		return {selected: state.selected, stacks: stacks};
	}

	/** Copy the stacks with one slot replaced, or appended after the last one. */
	static function replaceSlot(state:InventoryState, slot:Int, stack:InventoryStack):InventoryState {
		final stacks = state.stacks.copy();
		if (slot == stacks.length)
			stacks.push(stack);
		else
			stacks[slot] = stack;
		return {selected: state.selected, stacks: stacks};
	}

	/** The slot that shows one item, including an emptied stack, or `-1`. */
	static function slotOf(state:InventoryState, id:ContentId):Int {
		for (slot in 0...state.stacks.length)
			if (state.stacks[slot].item.id.text() == id.text())
				return slot;
		return -1;
	}

	/** The first never-used slot, else the first emptied one, else `-1`. */
	static function freeSlot(state:InventoryState):Int {
		if (state.stacks.length < SLOT_COUNT)
			return state.stacks.length;
		for (slot in 0...state.stacks.length)
			if (state.stacks[slot].quantity == 0)
				return slot;
		return -1;
	}

	static function boundedQuantity(item:ItemDefinition, quantity:Int):Int {
		if (quantity < 0)
			return 0;
		return quantity > item.maximumStack ? item.maximumStack : quantity;
	}
}
