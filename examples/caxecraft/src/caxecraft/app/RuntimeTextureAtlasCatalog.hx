package caxecraft.app;

#if c
import caxecraft.app.RuntimeAssetReceipt.readRuntimeAssetReceipt;
import caxecraft.app.RuntimeAssetReceipt.RuntimeAssetRecord;
import caxecraft.app.HudLayout.HudRectangle;
import raylib.Rectangle;
import raylib.Vector2;
import raylib.Texture2D;
import raylib.Vector3;

/**
 * Owns reloadable grid atlases that are not part of the original fixed renderer.
 *
 * The launcher writes a validated runtime-asset receipt beside the executable.
 * This catalog reads that receipt, loads every additional tile, sprite, or icon atlas, and keeps
 * the GPU handle paired with its authored grid dimensions. New campaign art can
 * therefore be staged and drawn without adding its ID to compiled Haxe. The
 * original renderer atlases remain separate for now so this focused migration
 * does not load the same GPU resource twice.
 */
final class RuntimeTextureAtlasCatalog {
	final atlases:Array<RuntimeTextureAtlas>;

	/** Both the editor and play submit sprites to one list per view. */
	public final sprites:BillboardBatch = new BillboardBatch();

	/** Retain sole ownership of the already-loaded atlas records. */
	private function new(atlases:Array<RuntimeTextureAtlas>)
		this.atlases = atlases;

	/**
	 * Parse the staged receipt and load every additional grid atlas.
	 *
	 * A malformed receipt, duplicate ID, unsafe path, or failed texture load
	 * returns `null`. Any handles loaded before a later failure are released
	 * before returning, so callers either receive the complete catalog or no GPU
	 * ownership at all.
	 */
	public static function load(path:String, entities:Texture2D):Null<RuntimeTextureAtlasCatalog> {
		final records = readRuntimeAssetReceipt(path);
		if (records == null)
			return null;
		final loaded:Array<RuntimeTextureAtlas> = [];
		for (record in records) {
			// Borrow the existing entity handle for the same lifetime as the HUD.
			final borrowed = record.id == "entities";
			if (!runtimeAtlasKind(record.kind) || (!borrowed && isLegacyRendererAtlas(record.id)))
				continue;
			final texture = borrowed ? entities : CaxecraftTextures.loadRuntime("assets/" + record.path);
			if (borrowed && !CaxecraftTextures.isValid(texture))
				continue;
			if (!CaxecraftTextures.isValid(texture)) {
				unloadLoaded(loaded);
				return null;
			}
			loaded.push(new RuntimeTextureAtlas(record, texture, borrowed));
			for (frame in record.frames)
				if (frame.x + frame.width > texture.width || frame.y + frame.height > texture.height) {
					unloadLoaded(loaded);
					return null;
				}
		}
		return new RuntimeTextureAtlasCatalog(loaded);
	}

	/** Draw one authored atlas cell over a box, or report that this catalog does not own the asset. */
	public function drawBox(asset:String, cellIndex:Int, position:Vector3, width:Float, height:Float, depth:Float):Bool {
		final atlas = find(asset);
		return atlas == null ? false : CaxecraftAtlas.drawAtlasBox(atlas.texture, cellIndex, atlas.columns, atlas.rows, position, width, height, depth);
	}

	/** Draw one authored atlas cell as a world billboard when this catalog owns the asset. */
	public function drawSprite(asset:String, cellIndex:Int, position:Vector3, width:Float, height:Float, mirrored:Bool = false):Bool {
		final atlas = find(asset);
		if (atlas == null)
			return false;
		CaxecraftAtlas.drawAtlasSprite(sprites, atlas.texture, cellIndex, atlas.columns, atlas.rows, position, width, height, mirrored);
		return true;
	}

	/**
	 * Place the bottom of the visible pose at the actor's feet. The standing
	 * picture sets pixels per world unit for all poses, so an attack can
	 * crouch or extend sideways without rescaling the character.
	 */
	public function drawActor(asset:String, standing:Int, pose:Int, foot:Vector3, height:Float):Bool {
		final atlas = find(asset);
		if (atlas == null || standing < 0 || pose < 0 || standing >= atlas.frames.length || pose >= atlas.frames.length)
			return false;
		final frame = atlas.frames[pose];
		final scale = height / atlas.frames[standing].height;
		final center = Vector3.fromFloat(foot.x.toFloat(), foot.y.toFloat() + frame.height * scale * 0.5, foot.z.toFloat());
		sprites.add(atlas.texture, frameSource(frame), center, Vector2.fromFloat(frame.width * scale, frame.height * scale), CaxecraftPalette.textureTint());
		return true;
	}

	/** Sample between the outer pixel centers so filtering cannot reach another pose. */
	private static function frameSource(frame:HudRectangle):Rectangle {
		final dx = frame.width > 1 ? 0.5 : 0.0;
		final dy = frame.height > 1 ? 0.5 : 0.0;
		return Rectangle.fromFloat(frame.x + dx, frame.y + dy, frame.width - 2 * dx, frame.height - 2 * dy);
	}

	/** Draw one authored atlas cell in screen space for portraits and other UI previews. */
	public function drawCell(asset:String, cellIndex:Int, x:Int, y:Int, width:Int, height:Int):Bool {
		final atlas = find(asset);
		if (atlas == null || cellIndex < 0 || cellIndex >= atlas.columns * atlas.rows)
			return false;
		if (atlas.frames.length > 0) {
			final frame = atlas.frames[cellIndex];
			final scale = CaxecraftTextures.containedScale(frame.width, frame.height, width, height);
			final w = frame.width * scale;
			final h = frame.height * scale;
			CaxecraftTextures.drawPortrait(atlas.texture, frameSource(frame), Rectangle.fromFloat(x + (width - w) * 0.5, y + (height - h) * 0.5, w, h));
			return true;
		}
		CaxecraftTextures.drawAtlasCell(atlas.texture, cellIndex % atlas.columns, Std.int(cellIndex / atlas.columns), atlas.columns, atlas.rows, x, y, width,
			height, CaxecraftPalette.textureTint());
		return true;
	}

	/** Release every valid GPU texture exactly once before the graphics device closes. */
	public function unload():Void
		unloadLoaded(atlases);

	/** Return the one matching owned atlas without exposing the mutable backing array. */
	private function find(id:String):Null<RuntimeTextureAtlas> {
		for (atlas in atlases)
			if (atlas.id == id)
				return atlas;
		return null;
	}

	/** Admit only manifest kinds whose files carry an authored rectangular cell grid. */
	private static function runtimeAtlasKind(kind:String):Bool
		return kind == "tile-atlas" || kind == "sprite-atlas" || kind == "icon-atlas";

	/** Keep original fixed atlas owners out of this migration to avoid loading one GPU resource twice. */
	private static function isLegacyRendererAtlas(id:String):Bool
		return id == "hud" || id == "items" || id == "adventure-items" || id == "adventure-terrain" || id == "terrain";

	/** Release a complete or partially loaded list in reverse acquisition order. */
	private static function unloadLoaded(values:Array<RuntimeTextureAtlas>):Void {
		var index = values.length - 1;
		while (index >= 0) {
			if (!values[index].borrowed)
				CaxecraftTextures.unload(values[index].texture);
			index--;
		}
	}
}

/** A validated atlas. Only the fixed entity texture is borrowed from the HUD. */
private final class RuntimeTextureAtlas {
	public final id:String;
	public final columns:Int;
	public final rows:Int;
	public final texture:Texture2D;

	/** Visible pose bounds in atlas pixels, in cell order. */
	public final frames:Array<HudRectangle>;

	/** A borrowed texture must be released by its original owner. */
	public final borrowed:Bool;

	/** Pair a checked texture with the geometry of that same staged file. */
	public function new(record:RuntimeAssetRecord, texture:Texture2D, borrowed:Bool) {
		this.id = record.id;
		this.columns = record.columns;
		this.rows = record.rows;
		this.frames = record.frames;
		this.borrowed = borrowed;
		this.texture = texture;
	}
}
#end
