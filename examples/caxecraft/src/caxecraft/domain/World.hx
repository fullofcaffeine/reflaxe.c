package caxecraft.domain;

import caxecraft.scenario.ScenarioLimits;

/**
	Finite voxel storage, deterministic terrain, and edit rules.

	The physical envelope holds two 32-wide outdoor regions side by side. Level
	resolution can enclose a narrower authored map inside this storage, so world
	indexing and every gameplay system retain one fixed layout.
**/
final class World {
	/** Width used by existing compact mechanic and regression maps. */
	public static inline final COMPACT_WIDTH:Int = 32;

	public static inline final WIDTH:Int = 64;
	public static inline final HEIGHT:Int = 16;
	public static inline final DEPTH:Int = 32;

	/**
		Free blocks above a level in a session that lets the player fly.

		This sky has no storage: nothing can be built in it. Higher levels would give
		room to build too, but they would change the storage and every saved map.
	**/
	public static inline final SKY_HEIGHT:Int = ScenarioLimits.SKY_HEIGHT;

	public static inline final VOLUME:Int = WIDTH * HEIGHT * DEPTH;

	/**
		Return whether one authored map fits an admitted physical layout.

		The first larger-world stage accepts the established compact width and the
		complete outdoor width. General runtime dimensions remain deferred.
	**/
	public static function admitsAuthoredSize(width:Int, height:Int, depth:Int):Bool {
		return (width == COMPACT_WIDTH || width == WIDTH) && height == HEIGHT && depth == DEPTH;
	}

	public static function coord(x:Int, y:Int, z:Int):BlockCoord {
		return {x: x, y: y, z: z};
	}

	/** True when the level stores this cell. It is the room of `hasRoom` without a sky. **/
	public static inline function contains(coord:BlockCoord):Bool {
		return hasRoom(coord, 0);
	}

	/**
		True inside the level, and also in the free sky above it.

		`skyHeight` is the number of free blocks above the level. With 0 the top of the
		level is closed, as it is for enemies, the companion, and the Adventure. The sides
		and the bottom stay closed with every value. A reader of storage must still call
		`contains`, because a cell of the sky has no place there.

		`levelWidth` is the width of the level itself, at most `WIDTH`. A narrow level ends
		before its storage does.
	**/
	public static function hasRoom(coord:BlockCoord, skyHeight:Int, levelWidth:Int = WIDTH):Bool {
		return coord.x >= 0 && coord.x < levelWidth && coord.y >= 0 && coord.y < HEIGHT + skyHeight && coord.z >= 0 && coord.z < DEPTH;
	}

	/**
		Return a checked linear element index, or `-1` outside the finite world.

		Bounds are checked before arithmetic. The admitted dimensions prove the
		largest intermediate (`32767`) fits in Haxe `Int`, so no overflow-prone
		untrusted coordinate participates in the multiplication.
	**/
	public static function indexOf(coord:BlockCoord):Int {
		if (!contains(coord))
			return -1;
		return coord.x + WIDTH * (coord.y + HEIGHT * coord.z);
	}

	public static function kindCode(kind:BlockKind):Int {
		return switch (kind) {
			case Air: 0;
			case Grass: 1;
			case Dirt: 2;
			case Stone: 3;
			case Bedrock: 4;
			case Sand: 5;
			case Wood: 6;
			case Leaves: 7;
			case Snow: 8;
			case Ash: 9;
		};
	}

	public static function kindFromCode(code:Int):BlockKind {
		return switch (code) {
			case 1: Grass;
			case 2: Dirt;
			case 3: Stone;
			case 4: Bedrock;
			case 5: Sand;
			case 6: Wood;
			case 7: Leaves;
			case 8: Snow;
			case 9: Ash;
			default: Air;
		};
	}

	public static function isSolid(kind:BlockKind):Bool {
		return switch (kind) {
			case Air: false;
			case Grass | Dirt | Stone | Bedrock | Sand | Wood | Leaves | Snow | Ash: true;
		};
	}

	public static function isPlaceable(kind:BlockKind):Bool {
		return switch (kind) {
			case Grass | Dirt | Stone | Sand: true;
			case Air | Bedrock | Wood | Leaves | Snow | Ash: false;
		};
	}

	/** Highest solid block in one column, or `-1` outside/above empty ground. */
	public static function surfaceY(cells:WorldCells, x:Int, z:Int):Int {
		if (x < 0 || x >= WIDTH || z < 0 || z >= DEPTH)
			return -1;
		var y = HEIGHT - 1;
		while (y >= 0) {
			if (isSolid(query(cells, coord(x, y, z))))
				return y;
			y--;
		}
		return -1;
	}

	public static function query(cells:WorldCells, coord:BlockCoord):BlockKind {
		final index = indexOf(coord);
		if (index < 0)
			return Air;
		return kindFromCode(WorldStorage.readCode(cells, index));
	}

	/** Direct checked replacement; higher-level remove/place rules build on it. */
	public static function replace(cells:WorldCells, coord:BlockCoord, kind:BlockKind):Bool {
		final index = indexOf(coord);
		if (index < 0)
			return false;
		WorldStorage.writeCode(cells, index, kindCode(kind));
		return true;
	}

	/**
	 * Remove only materials that have a bounded item-and-drop contract today.
	 *
	 * The bounded inventory has grass, dirt, stone, and sand items. Authored
	 * forest, snow, and ash remain scenery until the content pack gives them
	 * matching items; silently deleting them would lose data in Adventure and
	 * would make Creative promise an item model it does not have yet. This
	 * closed switch mirrors the validated built-in pack; `haxe_c-xge.20.4` owns
	 * the later migration where generic gameplay reads every pack edit rule.
	 */
	public static function remove(cells:WorldCells, coord:BlockCoord):Bool {
		final current = query(cells, coord);
		return switch (current) {
			case Air | Bedrock | Wood | Leaves | Snow | Ash: false;
			case Grass | Dirt | Stone | Sand: replace(cells, coord, Air);
		};
	}

	/** Place only a placeable material into an in-bounds air cell. */
	public static function place(cells:WorldCells, coord:BlockCoord, kind:BlockKind):Bool {
		if (!isPlaceable(kind))
			return false;
		return switch (query(cells, coord)) {
			case Air: replace(cells, coord, kind);
			case Grass | Dirt | Stone | Bedrock | Sand | Wood | Leaves | Snow | Ash: false;
		};
	}

	/** Reset and fill the finite world from a stable integer seed. */
	public static function generate(cells:WorldCells, seed:Int):Void {
		var index = 0;
		while (index < VOLUME) {
			WorldStorage.writeCode(cells, index, 0);
			index++;
		}

		var z = 0;
		while (z < DEPTH) {
			var x = 0;
			while (x < WIDTH) {
				final noise = terrainNoise(seed, x, z) & 0x7fffffff;
				final surface = 3 + noise % 5;
				var y = 0;
				while (y <= surface) {
					if (y == 0)
						replace(cells, coord(x, y, z), BlockKind.Bedrock);
					else if (y == surface)
						replace(cells, coord(x, y, z), BlockKind.Grass);
					else if (y + 2 >= surface)
						replace(cells, coord(x, y, z), BlockKind.Dirt);
					else
						replace(cells, coord(x, y, z), BlockKind.Stone);
					y++;
				}
				x++;
			}
			z++;
		}
	}

	/**
	 * Shape a small, level arrival meadow without changing the general seed.
	 *
	 * The first playable seconds need a safe place to learn movement, see Nia,
	 * and recognize the Mossling silhouette. Keeping this authored edit in the
	 * shared world layer makes Eval, C, future editors, and other renderers agree
	 * on the same blocks; the Raylib adapter does not own hidden level geometry.
	 */
	public static function prepareSpawnMeadow(cells:WorldCells):Void {
		var z = 10;
		while (z <= 21) {
			var x = 10;
			while (x <= 21) {
				var y = 0;
				while (y < HEIGHT) {
					var kind = BlockKind.Air;
					if (y == 0)
						kind = BlockKind.Bedrock;
					else if (y < 4)
						kind = BlockKind.Dirt;
					else if (y == 4)
						kind = BlockKind.Grass;
					replace(cells, coord(x, y, z), kind);
					y++;
				}
				x++;
			}
			z++;
		}
	}

	/** Stable world hash used by deterministic traces and edit regression tests. */
	public static function stateHash(cells:WorldCells):Int {
		var hash = -2128831035;
		var index = 0;
		while (index < VOLUME) {
			hash = (hash ^ WorldStorage.readCode(cells, index)) * 16777619;
			index++;
		}
		return hash;
	}

	static function terrainNoise(seed:Int, x:Int, z:Int):Int {
		var value = seed ^ (x * 374761393) ^ (z * 668265263);
		value = (value ^ (value >>> 13)) * 1274126177;
		return value ^ (value >>> 16);
	}
}
