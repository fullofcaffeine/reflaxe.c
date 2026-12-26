package caxecraft.app;

#if c
import caxecraft.app.RuntimeAssetReceipt.readRuntimeAssetReceipt;
import raylib.Camera3D;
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
	public static function load(path:String):Null<RuntimeTextureAtlasCatalog> {
		final records = readRuntimeAssetReceipt(path);
		if (records == null)
			return null;
		final loaded:Array<RuntimeTextureAtlas> = [];
		for (record in records) {
			if (!runtimeAtlasKind(record.kind) || isLegacyRendererAtlas(record.id))
				continue;
			final texture = CaxecraftTextures.loadRuntime("assets/" + record.path);
			if (!CaxecraftTextures.isValid(texture)) {
				unloadLoaded(loaded);
				return null;
			}
			loaded.push(new RuntimeTextureAtlas(record.id, record.columns, record.rows, texture));
		}
		return new RuntimeTextureAtlasCatalog(loaded);
	}

	/** Draw one authored atlas cell over a box, or report that this catalog does not own the asset. */
	public function drawBox(asset:String, cellIndex:Int, position:Vector3, width:Float, height:Float, depth:Float):Bool {
		final atlas = find(asset);
		return atlas == null ? false : CaxecraftAtlas.drawAtlasBox(atlas.texture, cellIndex, atlas.columns, atlas.rows, position, width, height, depth);
	}

	/** Draw one authored atlas cell as a world billboard when this catalog owns the asset. */
	public function drawSprite(camera:Camera3D, asset:String, cellIndex:Int, position:Vector3, width:Float, height:Float, mirrored:Bool = false):Bool {
		final atlas = find(asset);
		if (atlas == null)
			return false;
		CaxecraftAtlas.drawAtlasSprite(camera, atlas.texture, cellIndex, atlas.columns, atlas.rows, position, width, height, mirrored);
		return true;
	}

	/** Draw one authored atlas cell in screen space for portraits and other UI previews. */
	public function drawCell(asset:String, cellIndex:Int, x:Int, y:Int, width:Int, height:Int):Bool {
		final atlas = find(asset);
		if (atlas == null || cellIndex < 0 || cellIndex >= atlas.columns * atlas.rows)
			return false;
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
		return id == "hud"
			|| id == "items"
			|| id == "adventure-items"
			|| id == "adventure-terrain"
			|| id == "entities"
			|| id == "terrain";

	/** Release a complete or partially loaded list in reverse acquisition order. */
	private static function unloadLoaded(values:Array<RuntimeTextureAtlas>):Void {
		var index = values.length - 1;
		while (index >= 0) {
			CaxecraftTextures.unload(values[index].texture);
			index--;
		}
	}
}

/** One owned GPU texture paired with its authored atlas layout. */
private final class RuntimeTextureAtlas {
	public final id:String;
	public final columns:Int;
	public final rows:Int;
	public final texture:Texture2D;

	/** Construct one owner only after Raylib confirms that the handle is valid. */
	public function new(id:String, columns:Int, rows:Int, texture:Texture2D) {
		this.id = id;
		this.columns = columns;
		this.rows = rows;
		this.texture = texture;
	}
}
#end
