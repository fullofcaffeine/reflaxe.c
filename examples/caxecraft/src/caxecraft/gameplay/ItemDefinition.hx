package caxecraft.gameplay;

import caxecraft.domain.BlockKind;
import caxecraft.scenario.ContentId;

/**
	The facts gameplay needs about one item from the selected content pack.

	The content registry builds this value from validated pack data, and an
	inventory stack keeps it beside its quantity. Gameplay rules can therefore ask
	what an item does without a registry and without knowing its name. That is why
	a pack can add a key or a gem without a Haxe change.

	An immutable record is used instead of a class because two definitions with
	the same facts are interchangeable. An item has no identity beyond its `id`.
**/
typedef ItemDefinition = {
	/** Stable namespaced identity, also used by CaxeMap and CaxeFlow. */
	final id:ContentId;

	/** Largest quantity that one inventory stack may hold; at least one. */
	final maximumStack:Int;

	/** Engine mechanic that the pack selected for this item. */
	final use:ItemUse;

	/** Terrain created by `PlaceBlock`, or `Air` for every other mechanic. */
	final placedBlock:BlockKind;
}
