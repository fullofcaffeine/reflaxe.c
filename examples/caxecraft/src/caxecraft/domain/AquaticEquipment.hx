package caxecraft.domain;

import caxecraft.scenario.ContentId;

/**
	One wearable item together with what it lets the player do in water.

	The screen draws `item`, and the simulation uses `profile`. Keeping them in one
	value means that the icon cannot promise an ability that the player lacks. The
	content registry is the only source of the pair; the engine names no item.

	An immutable record is enough because worn equipment has no state of its own.
	Spent breath belongs to the character, not to the suit.
**/
typedef AquaticEquipment = {
	/** Stable item identity, also the value that a saved game would keep. */
	final item:ContentId;

	/** Movement and breath rules that this item gives its wearer. */
	final profile:AquaticProfile;
}
