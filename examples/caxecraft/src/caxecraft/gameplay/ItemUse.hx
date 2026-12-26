package caxecraft.gameplay;

/**
	The closed set of mechanics that a content pack may select for an item.

	An item's name, icon, and stack size are content. What happens when the player
	uses it is an engine mechanic, so that part stays a closed enum: a pack picks
	one of these values and an exhaustive `switch` still finds every rule that a
	new mechanic would need. `NoItemUse` covers items that only have to be
	carried, such as a key that an authored rule looks for.
**/
enum ItemUse {
	ConsumeOneHeart;
	EquipAquatic;
	HaxeforgeTool;
	LightSource;
	MeleeSword;
	NoItemUse;
	PlaceBlock;
}
