package caxecraft.domain;

import caxecraft.gameplay.InventoryState;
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

	What travels:

	- health, also zero: a defeated player arrives defeated and must still revive;
	- the worn suit;
	- gifts that still lie on the ground;
	- the hotbar, which is not listed below, because its owner lives outside the
	  session and keeps it through every level change.

	What does not travel:

	- breath: every level starts with full breath for the worn suit;
	- the short protection after a hit, and the player's position and movement;
	- enemy drops, and everything else that belongs to the old level.

	A level behind a doorway is prepared early, with the player's facts of that
	moment. The values here replace those old facts.
**/
/**
	Plain values that leave a level with the player.

	A record is used instead of a class because it holds no session, renderer, or
	resource. A later saved game can write the same facts as numbers and content IDs.
**/
typedef PlayerBelongings = {
	/** Health at the moment of leaving; zero means defeated. */
	final health:Int;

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
	return {health: view.localPlayer.vitals.health, aquaticEquipment: view.aquaticEquipment, gifts: undeliveredGifts(itemDrops)};

/** Give the packed belongings to the player of a newly published level. */
function unpackBelongings(session:GameSession, belongings:PlayerBelongings):PlayerArrival {
	final healthy = session.restoreLocalPlayerHealth(belongings.health).resolved;
	final equipment = belongings.aquaticEquipment;
	final dressed = equipment == null || session.wearAquaticEquipment(equipment).resolved;
	return {
		itemDrops: session.dropGifts(belongings.gifts),
		resolved: healthy && dressed};
}

/**
	Everything that the player had when a level began, so that level can begin again.

	Rules that stopped in the middle can have taken a key while its door is new and
	closed again. A restart therefore gives back these values and drops what the
	broken run took or gave. The application keeps the value of the present level only;
	it is not a saved game and ends with the program.
**/
typedef LevelStart = {
	final belongings:PlayerBelongings;

	/** The hotbar, whose owner is the application and not the session. */
	final hotbar:InventoryState;
}

/** Record what the player has now, for the level that comes next. */
function levelStart(view:GameView, itemDrops:Array<ItemDropState>, hotbar:InventoryState):LevelStart
	return {belongings: packBelongings(view, itemDrops), hotbar: hotbar};
