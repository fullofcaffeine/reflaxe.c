package caxecraft.domain;

/**
	Moves what the player owns from one level to the next.

	Each level has its own `GameSession`, so a new level starts with a new
	character that wears nothing. The caller packs the belongings from the old
	session before it publishes the new one, then unpacks them into the new
	session. Both kinds of level change, the loading screen and the prepared
	doorway, use the same two functions.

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
}

/** Copy what the player has in one level. The session does not change. */
function packBelongings(view:GameView):PlayerBelongings
	return {aquaticEquipment: view.aquaticEquipment};

/**
	Give the packed belongings to the player of a newly published level.

	False means that the session has no valid player. That is an ownership defect,
	so the caller must stop instead of continuing without the items.
**/
function unpackBelongings(session:GameSession, belongings:PlayerBelongings):Bool {
	final equipment = belongings.aquaticEquipment;
	return equipment == null || session.wearAquaticEquipment(equipment).resolved;
}
