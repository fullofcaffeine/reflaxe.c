package caxecraft.domain;

import caxecraft.gameplay.InventoryState.InventoryStack;
import caxecraft.gameplay.ItemDrop.undeliveredGifts;
import caxecraft.gameplay.ItemDropState;

/**
	Moves what the player owns from one level to the next.

	Each level has its own `GameSession`, so a new level starts with a new
	character that wears nothing. The caller packs the belongings from the old
	session before it publishes the new one, then unpacks them into the new
	session. Both kinds of level change, the loading screen and the prepared
	doorway, use the same two functions.

	A gift that is still on the ground is a belonging too. A rule may give a key only
	once, so leaving the key behind could close a door for ever. The gift goes along
	and lands where the player arrives. Enemy drops stay in the old level.

	The hotbar is not listed here. Its owner lives outside the session and keeps it
	through every level change.
**/
/**
	Plain values that leave a level with the player.

	A record is used instead of a class because it holds no session, renderer, or
	resource. A later saved game can write the same facts by their content IDs.
**/
typedef PlayerBelongings = {
	/** The suit that the player wears, or null for ordinary swimming. */
	final aquaticEquipment:Null<AquaticEquipment>;

	/** Gifts that no hotbar slot has accepted yet, usually none. */
	final gifts:Array<InventoryStack>;
}

/** What the caller must keep after the belongings reach a new level. */
typedef PlayerArrival = {
	/** The gifts, now on the ground at the player's new position. */
	final itemDrops:Array<ItemDropState>;

	/**
		False when the session has no valid player.

		That is an ownership defect, so the caller must stop instead of continuing
		without the items.
	**/
	final resolved:Bool;
}

/**
	Copy what the player has in one level, without changing that level.

	`itemDrops` are the drops of the same level, including those of its last tick.
**/
function packBelongings(view:GameView, itemDrops:Array<ItemDropState>):PlayerBelongings
	return {aquaticEquipment: view.aquaticEquipment, gifts: undeliveredGifts(itemDrops)};

/** Give the packed belongings to the player of a newly published level. */
function unpackBelongings(session:GameSession, belongings:PlayerBelongings):PlayerArrival {
	final equipment = belongings.aquaticEquipment;
	final dressed = equipment == null || session.wearAquaticEquipment(equipment).resolved;
	return {
		itemDrops: session.dropGifts(belongings.gifts),
		resolved: dressed && session.hasLocalPlayer()
	};
}
