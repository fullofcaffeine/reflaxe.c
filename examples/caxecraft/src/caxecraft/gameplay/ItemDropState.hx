package caxecraft.gameplay;

/**
	One pickup that appeared in the world while a level runs.

	A defeated enemy leaves one, and so does the part of an authored gift that
	did not fit in the hotbar. It is separate from an item that the map author
	placed: those have a fixed slot in `AuthoredItemSlots`, while a drop appears
	at any position and disappears when the player has collected all of it.
**/
typedef ItemDropState = {
	/** Item that the player receives. */
	final item:ItemDefinition;

	final x:Float;
	final y:Float;
	final z:Float;

	/** Quantity that is still on the ground. */
	final amount:Int;

	/** False once nothing is left, so an empty drop is never drawn or kept. */
	final active:Bool;
}
