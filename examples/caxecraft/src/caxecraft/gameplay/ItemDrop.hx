package caxecraft.gameplay;

import caxecraft.domain.Character;
import caxecraft.domain.CharacterBody;
import caxecraft.domain.CharacterPhysics.body as createBody;
import caxecraft.domain.Vitals.isDefeated;
import caxecraft.gameplay.InventoryState.InventoryStack;

/**
	Deterministic spawn and pickup rules for items on the ground.

	Enemy drops and gifts that did not fit in the hotbar follow the same rules.
	Every function returns a new value and never loses a part of a stack: what the
	hotbar cannot accept stays on the ground. The caller owns the list of drops,
	so the editor can keep an earlier list while Test Play runs.
**/
inline final PICKUP_DISTANCE_SQUARED:Float = 2.25;

/** A drop floats this far above the ground, so its picture is not cut off. */
private inline final HOVER_HEIGHT:Float = 0.24;

/** Rounding below this height is not a fall. */
private inline final FALL_TOLERANCE:Float = 0.001;

/** Drops of one item closer than a quarter block count as the same pile. */
inline final SAME_PILE_DISTANCE_SQUARED:Float = 0.0625;

/** What one pickup attempt changed, with the facts that a notice needs. */
typedef DropCollection = {
	final inventory:InventoryState;

	/** Drops that still hold items, in their earlier order. */
	final remaining:Array<ItemDropState>;

	/** All items collected, of every kind. */
	final collected:Int;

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
		return make(item, character.body.x, character.body.y + HOVER_HEIGHT, character.body.z, 0, false);
	return make(item, character.body.x, character.body.y + HOVER_HEIGHT, character.body.z, amount, false);
}

/**
	Put the part of an authored gift that did not fit under one body.

	`groundY` is the top of the ground below the body, not the height of its feet.
	A player who gets a gift during a jump or a fall can then still reach it.
**/
function fromGift(body:CharacterBody, groundY:Float, rest:InventoryStack):ItemDropState
	return make(rest.item, body.x, groundY + HOVER_HEIGHT, body.z, rest.quantity, true);

/** A body that stands where one drop lies, for the shared search for ground. */
function restingBody(drop:ItemDropState):CharacterBody
	return createBody(drop.x, drop.y - HOVER_HEIGHT, drop.z);

/** Move one drop down to new ground. It never moves up. */
function fallenTo(drop:ItemDropState, groundY:Float):ItemDropState {
	final y = groundY + HOVER_HEIGHT;
	return y < drop.y - FALL_TOLERANCE ? make(drop.item, drop.x, y, drop.z, drop.amount, drop.gift) : drop;
}

/**
	List the gifts that still lie on the ground, one stack for each drop.

	The caller takes them to the next level. Enemy drops are not in the list. The
	quantity may be larger than one inventory stack, because several gifts can lie
	in one pile.
**/
function undeliveredGifts(drops:Array<ItemDropState>):Array<InventoryStack> {
	final result:Array<InventoryStack> = [];
	for (drop in drops)
		if (drop.gift && drop.active)
			result.push({item: drop.item, quantity: drop.amount});
	return result;
}

/** True when an active drop is close enough to collect. */
function isInRange(state:ItemDropState, playerX:Float, playerY:Float, playerZ:Float):Bool {
	return state.active && distanceSquared(state, playerX, playerY, playerZ) <= PICKUP_DISTANCE_SQUARED;
}

/**
	Return a new list with one more visible drop, or the same list for an empty drop.

	A drop joins a pile of the same item at practically the same place, and every
	other drop stays separate. A gift never joins an enemy's drop, because only the
	gift goes to the next level. Joining keeps the list short when a repeating rule gives an item to
	a player who stands still with a full hotbar.
**/
function withDrop(drops:Array<ItemDropState>, drop:ItemDropState):Array<ItemDropState> {
	if (!drop.active)
		return drops;
	final result = drops.copy();
	for (index in 0...result.length) {
		final present = result[index];
		if (present.gift == drop.gift
			&& present.item.id.text() == drop.item.id.text()
			&& distanceSquared(present, drop.x, drop.y, drop.z) <= SAME_PILE_DISTANCE_SQUARED) {
			result[index] = make(present.item, present.x, present.y, present.z, present.amount + drop.amount, present.gift);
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
	return make(state.item, state.x, state.y, state.z, state.amount - amount, state.gift);
}

/**
	Move everything that fits from the drops in reach into the hotbar.

	The rest stays on the ground, and the result says why. Drops are visited in
	list order, so equal input always gives an equal result.
**/
function collectInRange(drops:Array<ItemDropState>, inventory:InventoryState, playerX:Float, playerY:Float, playerZ:Float):DropCollection
	return collectSelected(drops, inventory, WithinReach(playerX, playerY, playerZ));

/** Take just the pile under the crosshair. The excess stays where it was. */
function collectAimed(drops:Array<ItemDropState>, inventory:InventoryState, index:Int):DropCollection
	return collectSelected(drops, inventory, AimedAt(index));

/** Walking can reach several piles in one tick. A press selects one. */
private enum DropSelection {
	WithinReach(x:Float, y:Float, z:Float);
	AimedAt(index:Int);
}

/** Apply the same capacity and gift rules to either method of collection. */
private function collectSelected(drops:Array<ItemDropState>, inventory:InventoryState, selection:DropSelection):DropCollection {
	var held = inventory;
	var collected = 0;
	var healing = 0;
	var refused = InventoryFullReason.None;
	final remaining:Array<ItemDropState> = [];
	for (index in 0...drops.length) {
		final drop = drops[index];
		var kept = drop;
		final selected = switch selection {
			case WithinReach(x, y, z): isInRange(drop, x, y, z);
			case AimedAt(target): index == target && drop.active;
		}
		if (selected) {
			final accepted = Inventory.acceptedAmount(held, drop.item, drop.amount);
			held = Inventory.collectItem(held, drop.item, accepted);
			collected += accepted;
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
		collected: collected,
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

private function make(item:ItemDefinition, x:Float, y:Float, z:Float, amount:Int, gift:Bool):ItemDropState
	return {
		item: item,
		x: x,
		y: y,
		z: z,
		amount: amount > 0 ? amount : 0,
		gift: gift,
		active: amount > 0
	};
