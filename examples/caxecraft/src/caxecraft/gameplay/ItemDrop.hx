package caxecraft.gameplay;

import caxecraft.domain.Character;
import caxecraft.domain.CharacterBody;
import caxecraft.domain.Vitals.isDefeated;

/**
	Deterministic spawn and pickup rules for items on the ground.

	Enemy drops and gifts that did not fit in the hotbar follow the same rules.
	Every function returns a new value and never loses a part of a stack: what the
	hotbar cannot accept stays on the ground. The caller owns the list of drops,
	so the editor can keep an earlier list while Test Play runs.
**/
inline final PICKUP_DISTANCE_SQUARED:Float = 2.25;

/** Drops of one item closer than a quarter block count as the same pile. */
inline final SAME_PILE_DISTANCE_SQUARED:Float = 0.0625;

/** What one pickup attempt changed, with the facts that a notice needs. */
typedef DropCollection = {
	final inventory:InventoryState;

	/** Drops that still hold items, in their earlier order. */
	final remaining:Array<ItemDropState>;

	/** Healing items collected; other items have no pickup notice yet. */
	final healingCollected:Int;

	/** Why something in reach stayed on the ground, or `None`. */
	final refused:InventoryFullReason;
}

/**
	Create one visible pickup from a committed defeated character.

	The actor controller event and the selected content pack decide the item and
	the quantity. A character that still stands leaves an inactive, empty drop.
**/
function fromDefeatedCharacter(character:Character, item:ItemDefinition, amount:Int):ItemDropState {
	if (!character.id.isValid() || !isDefeated(character.vitals))
		return atFeet(character.body, item, 0);
	return atFeet(character.body, item, amount);
}

/** Put a quantity on the ground at one body's feet; zero makes an empty drop. */
function atFeet(body:CharacterBody, item:ItemDefinition, amount:Int):ItemDropState
	return make(item, body.x, body.y + 0.24, body.z, amount);

/** True when an active drop is close enough to collect. */
function isInRange(state:ItemDropState, playerX:Float, playerY:Float, playerZ:Float):Bool {
	return state.active && distanceSquared(state, playerX, playerY, playerZ) <= PICKUP_DISTANCE_SQUARED;
}

/**
	Return a new list with one more visible drop, or the same list for an empty drop.

	A drop joins a pile of the same item at practically the same place, and every
	other drop stays separate. Joining keeps the list short when a repeating rule gives an item to
	a player who stands still with a full hotbar.
**/
function withDrop(drops:Array<ItemDropState>, drop:ItemDropState):Array<ItemDropState> {
	if (!drop.active)
		return drops;
	final result = drops.copy();
	for (index in 0...result.length) {
		final present = result[index];
		if (present.item.id.text() == drop.item.id.text()
			&& distanceSquared(present, drop.x, drop.y, drop.z) <= SAME_PILE_DISTANCE_SQUARED) {
			result[index] = make(present.item, present.x, present.y, present.z, present.amount + drop.amount);
			return result;
		}
	}
	result.push(drop);
	return result;
}

/** True when the player can pick up at least one listed drop this frame. */
function anyInRange(drops:Array<ItemDropState>, playerX:Float, playerY:Float, playerZ:Float):Bool {
	for (drop in drops)
		if (isInRange(drop, playerX, playerY, playerZ))
			return true;
	return false;
}

/** Remove only the amount that actually entered the inventory. */
function collectAmount(state:ItemDropState, amount:Int):ItemDropState {
	if (!state.active || amount <= 0)
		return state;
	return make(state.item, state.x, state.y, state.z, state.amount - amount);
}

/**
	Move everything that fits from the drops in reach into the hotbar.

	The rest stays on the ground, and the result says why. Drops are visited in
	list order, so equal input always gives an equal result.
**/
function collectInRange(drops:Array<ItemDropState>, inventory:InventoryState, playerX:Float, playerY:Float, playerZ:Float):DropCollection {
	var held = inventory;
	var healing = 0;
	var refused = InventoryFullReason.None;
	final remaining:Array<ItemDropState> = [];
	for (drop in drops) {
		var kept = drop;
		if (isInRange(drop, playerX, playerY, playerZ)) {
			final accepted = Inventory.acceptedAmount(held, drop.item, drop.amount);
			held = Inventory.collectItem(held, drop.item, accepted);
			kept = collectAmount(drop, accepted);
			final heals = drop.item.use == ConsumeOneHeart;
			if (heals)
				healing += accepted;
			if (kept.active)
				refused = heals ? InventoryFullReason.BerryStack : InventoryFullReason.GroundItem;
		}
		if (kept.active)
			remaining.push(kept);
	}
	return {
		inventory: held,
		remaining: remaining,
		healingCollected: healing,
		refused: refused
	};
}

private function distanceSquared(state:ItemDropState, x:Float, y:Float, z:Float):Float {
	final dx = state.x - x;
	final dy = state.y - y;
	final dz = state.z - z;
	return dx * dx + dy * dy + dz * dz;
}

private function make(item:ItemDefinition, x:Float, y:Float, z:Float, amount:Int):ItemDropState
	return {
		item: item,
		x: x,
		y: y,
		z: z,
		amount: amount > 0 ? amount : 0,
		active: amount > 0
	};
