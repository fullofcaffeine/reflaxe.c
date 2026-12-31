package caxecraft.app;

#if c
import c.ConstSpan;
import caxecraft.app.PickupTarget.PLACED_LIFT;
import caxecraft.app.PickupTarget.DROP_LIFT;
import caxecraft.gameplay.ItemDropState;
import caxecraft.gameplay.ItemUse;
import caxecraft.app.ActivePlayableLevel.PlayableLevelView;
import caxecraft.content.RuntimeContentPack.RuntimeContentRegistry;
import raylib.Texture2D;
import raylib.Vector3;

/**
	Render validated map items without naming campaign content in the game loop.

	The selected runtime generation supplies positions and pack-local item codes.
	The content pack resolves each code to its reviewed atlas and cell. This
	module only picks the corresponding loaded texture and draws a camera-facing
	sprite; collection and equipment remain fixed-tick gameplay decisions.
**/
function drawWorldItems(registry:RuntimeContentRegistry, sprites:BillboardBatch, active:ConstSpan<Int>, level:PlayableLevelView, itemTexture:Texture2D,
		itemTextureReady:Bool, adventureTexture:Texture2D, adventureTextureReady:Bool, runtimeTextures:RuntimeTextureAtlasCatalog):Void {
	final inactive = 0;
	var index = 0;
	while (index < level.loadedItemCount()) {
		if (active[index] != inactive) {
			final loaded = level.loadedItemAt(index);
			final code = loaded.storageCode;
			final presentation = registry.itemPresentation(code);
			if (presentation != null) {
				final position = Vector3.fromFloat(loaded.xMilli / 1000.0, loaded.yMilli / 1000.0 + PLACED_LIFT, loaded.zMilli / 1000.0);
				drawPresentation(sprites, presentation.asset, presentation.cellIndex, position, itemTexture, itemTextureReady, adventureTexture,
					adventureTextureReady, runtimeTextures, 0.72, 0.72);
			}
		}
		index++;
	}
}

/**
	Draw items on the ground that no map author placed there.

	Healing items are left to `CaxecraftApp.drawActors`, which draws them as red
	cubes. Every other drop shows its pack icon, like an authored item.
**/
function drawItemDrops(registry:RuntimeContentRegistry, sprites:BillboardBatch, drops:Array<ItemDropState>, itemTexture:Texture2D, itemTextureReady:Bool,
		adventureTexture:Texture2D, adventureTextureReady:Bool, runtimeTextures:RuntimeTextureAtlasCatalog):Void {
	for (drop in drops) {
		final presentation = registry.itemPresentation(registry.itemStorageCode(drop.item.id));
		if (drop.active && drop.item.use != ConsumeOneHeart && presentation != null)
			drawPresentation(sprites, presentation.asset, presentation.cellIndex, Vector3.fromFloat(drop.x, drop.y + DROP_LIFT, drop.z), itemTexture,
				itemTextureReady, adventureTexture, adventureTextureReady, runtimeTextures, 0.72, 0.72);
	}
}

/**
	Draw one item's reviewed icon in screen space.

	The hotbar and the equipment badge share this function. The icon comes from
	the content pack, so a new item appears in the hotbar without a Haxe change.
	An atlas other than the two built-in item sheets comes from `runtimeTextures`.
**/
function drawItemIcon(registry:RuntimeContentRegistry, code:Int, itemTexture:Texture2D, itemTextureReady:Bool, adventureTexture:Texture2D,
		adventureTextureReady:Bool, runtimeTextures:RuntimeTextureAtlasCatalog, x:Int, y:Int, size:Int):Void {
	final presentation = registry.itemPresentation(code);
	if (presentation == null)
		return;
	if (presentation.asset == "items" && itemTextureReady)
		CaxecraftTextures.drawAtlasCell(itemTexture, presentation.cellIndex % 4, Std.int(presentation.cellIndex / 4), 4, 4, x, y, size, size,
			CaxecraftPalette.textureTint());
	else if (presentation.asset == "adventure-items" && adventureTextureReady)
		CaxecraftTextures.drawAtlasCell(adventureTexture, presentation.cellIndex % 4, Std.int(presentation.cellIndex / 4), 4, 4, x, y, size, size,
			CaxecraftPalette.textureTint());
	else
		runtimeTextures.drawCell(presentation.asset, presentation.cellIndex, x, y, size, size);
}

/** Select one loaded atlas for an already validated content presentation. */
private function drawPresentation(sprites:BillboardBatch, asset:String, cellIndex:Int, position:Vector3, itemTexture:Texture2D, itemTextureReady:Bool,
		adventureTexture:Texture2D, adventureTextureReady:Bool, runtimeTextures:RuntimeTextureAtlasCatalog, width:Float, height:Float):Void {
	if (asset == "items" && itemTextureReady)
		CaxecraftTextures.drawAtlasBillboard(sprites, itemTexture, cellIndex % 4, Std.int(cellIndex / 4), 4, 4, position, width, height,
			CaxecraftPalette.textureTint());
	else if (asset == "adventure-items" && adventureTextureReady)
		CaxecraftTextures.drawAtlasBillboard(sprites, adventureTexture, cellIndex % 4, Std.int(cellIndex / 4), 4, 4, position, width, height,
			CaxecraftPalette.textureTint());
	else
		runtimeTextures.drawSprite(asset, cellIndex, position, width, height);
}
#end
