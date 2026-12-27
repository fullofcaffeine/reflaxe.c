package caxecraft.qa;

import caxecraft.app.TerrainAtlas.TerrainSheet;
import caxecraft.app.TerrainAtlas.VoxelFace;
import caxecraft.app.TerrainChunkCache;
import caxecraft.app.TerrainChunkLayout.CHUNK_COUNT;
import caxecraft.app.TerrainChunkLayout.CHUNK_DEPTH;
import caxecraft.app.TerrainChunkLayout.CHUNK_WIDTH;
import caxecraft.app.TerrainChunkLayout.CHUNKS_X;
import caxecraft.app.TerrainChunkLayout.CHUNKS_Z;
import caxecraft.app.TerrainChunkLayout.FACE_CAPACITY;
import caxecraft.app.TerrainChunkLayout.FACES_PER_CHUNK;
import caxecraft.app.TerrainChunkLayout.chunkFor;
import caxecraft.app.TerrainChunkLayout.packFace;
import caxecraft.app.TerrainChunkLayout.unpackFace;
import caxecraft.app.TerrainChunkLayout.unpackKind;
import caxecraft.app.DistantHorizon.HorizonEdge;
import caxecraft.app.DistantHorizon.HorizonCorner;
import caxecraft.app.DistantHorizon.boundaryColumn;
import caxecraft.app.DistantHorizon.cornerEnabled;
import caxecraft.app.DistantHorizon.ridgeHeight;
import caxecraft.domain.BlockKind;
import caxecraft.domain.WaterCellCodec.sourceCode;
import caxecraft.domain.World;
import caxecraft.domain.WorldCells;
import caxecraft.domain.WorldStorage.writeCode;
import caxecraft.domain.WorldView;
#if c
import c.CArray;
import c.UInt8;
import caxecraft.domain.WorldVolume;
#end

/**
	Cross-target specification for terrain chunks and dirty-boundary rebuilds.

	These assertions exercise the same Haxe cache used by the Raylib renderer.
	Eval provides an independent array-backed result, while generated native C
	uses the fixed byte arrays and sanitizer lane. The test never opens a window;
	graphical pilots separately prove that cached faces reach the real renderer.
**/
var observed:Int = 0;

function main():Void {
	#if c
	observed = selfCheck();
	#else
	Sys.println(selfCheck());
	#end
}

/** Return zero, or the stable number of the first broken cache rule. */
function selfCheck():Int {
	// The current bounded stack-object slice requires construction in the entry
	// block. haxe_c-71g owns the broader, path-dominated lifetime rule; keeping
	// this test owner unconditional does not change the renderer's semantics.
	final cache = new TerrainChunkCache();
	if (CHUNK_WIDTH * CHUNKS_X != World.WIDTH
		|| CHUNK_DEPTH * CHUNKS_Z != World.DEPTH
		|| World.WIDTH != 64
		|| CHUNK_COUNT != 32
		|| FACE_CAPACITY != 98304
		|| chunkFor(World.coord(63, 15, 31)) != 31
		|| chunkFor(World.coord(64, 0, 0)) != -1)
		return 1;
	if (unpackKind(packFace(BlockKind.Ash, VoxelFace.West)) != BlockKind.Ash
		|| unpackFace(packFace(BlockKind.Ash, VoxelFace.West)) != VoxelFace.West)
		return 2;

	#if c
	var storage:CArray<UInt8, WorldVolume> = CArray.zero(World.VOLUME);
	var cells:WorldCells = storage.span();
	var view:WorldView = storage.constSpan();
	#else
	var cells:WorldCells = [];
	var emptyIndex = 0;
	while (emptyIndex < World.VOLUME) {
		cells.push(0);
		emptyIndex++;
	}
	var view:WorldView = WorldView.borrow(cells);
	#end
	var preparation = cache.prepare(view, World.WIDTH);
	if (!preparation.valid || preparation.rebuiltChunks != 32 || preparation.faces != 0 || preparation.visibleBlocks != 0)
		return 3;
	preparation = cache.prepare(view, World.WIDTH);
	if (!preparation.valid || preparation.rebuiltChunks != 0)
		return 4;

	final interior = World.coord(2, 2, 2);
	World.replace(cells, interior, BlockKind.Stone);
	if (cache.invalidate(interior) != 1 || cache.invalidate(interior) != 0)
		return 5;
	preparation = cache.prepare(view, World.WIDTH);
	if (!preparation.valid || preparation.rebuiltChunks != 1 || preparation.faces != 6 || preparation.visibleBlocks != 1)
		return 6;

	final adjacent = World.coord(3, 2, 2);
	World.replace(cells, adjacent, BlockKind.Stone);
	if (cache.invalidate(adjacent) != 1)
		return 7;
	preparation = cache.prepare(view, World.WIDTH);
	if (!preparation.valid || preparation.rebuiltChunks != 1 || preparation.faces != 10 || preparation.visibleBlocks != 2)
		return 8;

	clear(cells);
	cache.invalidateAll();
	final west = World.coord(7, 2, 2);
	final east = World.coord(8, 2, 2);
	World.replace(cells, west, BlockKind.Stone);
	World.replace(cells, east, BlockKind.Stone);
	preparation = cache.prepare(view, World.WIDTH);
	if (!preparation.valid || preparation.faces != 10 || cache.chunkFaceCount(0) != 5 || cache.chunkFaceCount(1) != 5)
		return 9;
	World.replace(cells, east, BlockKind.Air);
	if (cache.invalidate(east) != 2)
		return 10;
	preparation = cache.prepare(view, World.WIDTH);
	if (!preparation.valid || preparation.rebuiltChunks != 2 || preparation.faces != 6 || cache.chunkFaceCount(0) != 6 || cache.chunkFaceCount(1) != 0)
		return 11;

	preparation = cache.prepare(view, World.WIDTH);
	if (preparation.rebuiltChunks != 0 || cache.invalidate(World.coord(7, 2, 7)) != 3 || cache.invalidate(World.coord(7, 2, 7)) != 0)
		return 12;
	preparation = cache.prepare(view, World.WIDTH);
	if (!preparation.valid || preparation.rebuiltChunks != 3)
		return 13;

	clear(cells);
	var z = 0;
	while (z < CHUNK_DEPTH) {
		var y = 0;
		while (y < World.HEIGHT) {
			var x = 0;
			while (x < CHUNK_WIDTH) {
				if (((x + y + z) & 1) == 0)
					World.replace(cells, World.coord(x, y, z), BlockKind.Snow);
				x++;
			}
			y++;
		}
		z++;
	}
	cache.invalidateAll();
	preparation = cache.prepare(view, World.WIDTH);
	if (!preparation.valid
		|| cache.chunkFaceCount(0) != FACES_PER_CHUNK
		|| preparation.faces != FACES_PER_CHUNK
		|| cache.visibleBlocks(TerrainSheet.Base) != 0
		|| cache.visibleBlocks(TerrainSheet.Adventure) != 512)
		return 14;

	clear(cells);
	z = 16;
	while (z < 16 + CHUNK_DEPTH) {
		var y = 0;
		while (y < World.HEIGHT) {
			var x = 0;
			while (x < CHUNK_WIDTH) {
				if (((x + y + z) & 1) == 0)
					World.replace(cells, World.coord(x, y, z), BlockKind.Snow);
				x++;
			}
			y++;
		}
		z++;
	}
	cache.invalidateAll();
	preparation = cache.prepare(view, World.WIDTH);
	if (!preparation.valid || cache.chunkFaceCount(16) != FACES_PER_CHUNK || preparation.faces != FACES_PER_CHUNK)
		return 15;

	// The column behind a narrow level stops the player, but it is not drawn. The last
	// blocks of the level show their east faces, as on the other three sides.
	clear(cells);
	for (edgeZ in 0...World.DEPTH) {
		World.replace(cells, World.coord(World.COMPACT_WIDTH - 1, 0, edgeZ), BlockKind.Grass);
		for (edgeY in 0...World.HEIGHT)
			World.replace(cells, World.coord(World.COMPACT_WIDTH, edgeY, edgeZ), BlockKind.Bedrock);
	}
	cache.invalidateAll();
	preparation = cache.prepare(view, World.WIDTH);
	final facesWithColumn = preparation.faces;
	// No `invalidateAll` here: the other width alone must renew the faces.
	preparation = cache.prepare(view, World.COMPACT_WIDTH);
	if (!preparation.valid || preparation.rebuiltChunks != CHUNK_COUNT || preparation.visibleBlocks != World.DEPTH)
		return 39;
	// Each row block shows top, bottom, west, and east; the two ends show one face more.
	if (preparation.faces != World.DEPTH * 4 + 2 || facesWithColumn <= preparation.faces)
		return 40;
	if (cache.prepare(view, World.COMPACT_WIDTH).rebuiltChunks != 0)
		return 41;

	// A distant horizon is presentation only, but its first layer must continue
	// the actual authored boundary. This north-edge stream fixture protects that
	// generic ownership without naming a campaign or freezing screen pixels.
	clear(cells);
	World.replace(cells, World.coord(36, 0, 0), BlockKind.Bedrock);
	World.replace(cells, World.coord(36, 1, 0), BlockKind.Dirt);
	World.replace(cells, World.coord(36, 2, 0), BlockKind.Grass);
	writeCode(cells, World.indexOf(World.coord(36, 3, 0)), sourceCode());
	final streamEdge = boundaryColumn(view, World.WIDTH, HorizonEdge.North, 36);
	if (streamEdge.surfaceY != 2 || streamEdge.material != BlockKind.Grass || streamEdge.waterTop != 4.0)
		return 16;
	if (ridgeHeight(streamEdge, 0, 36) != streamEdge.surfaceY
		|| ridgeHeight(streamEdge, 1, 36) <= streamEdge.surfaceY
		|| ridgeHeight(streamEdge, 2, 36) <= ridgeHeight(streamEdge, 1, 36))
		return 17;
	// Two selected edges must own their shared corner. The corner surface meets
	// each straight apron at the same height, so a diagonal camera cannot see sky
	// between otherwise continuous terrain. Disabling either edge opts out.
	if (!cornerEnabled(1 | 8, HorizonCorner.NorthWest)
		|| !cornerEnabled(2 | 4, HorizonCorner.SouthEast)
		|| cornerEnabled(1, HorizonCorner.NorthWest)
		|| cornerEnabled(8, HorizonCorner.NorthWest))
		return 18;
	// Scenery outside the map continues the ground, not the thing above it. If a
	// tree crown at the edge became the ground, the player would see sky below a
	// row of floating leaves (haxe_c-xge.20.42).
	clear(cells);
	World.replace(cells, World.coord(0, 0, 5), BlockKind.Bedrock);
	World.replace(cells, World.coord(0, 1, 5), BlockKind.Dirt);
	World.replace(cells, World.coord(0, 2, 5), BlockKind.Grass);
	World.replace(cells, World.coord(0, 9, 5), BlockKind.Leaves);
	final crownEdge = boundaryColumn(view, World.WIDTH, HorizonEdge.West, 5);
	if (crownEdge.surfaceY != 2 || crownEdge.material != BlockKind.Grass)
		return 19;
	// The same rule selects the floor of a cave or the ground below an overhang.
	// The column at z=6 has no lowest blocks, so its first solid run starts higher.
	World.replace(cells, World.coord(0, 3, 6), BlockKind.Stone);
	World.replace(cells, World.coord(0, 4, 6), BlockKind.Sand);
	World.replace(cells, World.coord(0, 7, 6), BlockKind.Stone);
	World.replace(cells, World.coord(0, 8, 6), BlockKind.Stone);
	final caveEdge = boundaryColumn(view, World.WIDTH, HorizonEdge.West, 6);
	if (caveEdge.surfaceY != 4 || caveEdge.material != BlockKind.Sand)
		return 20;
	// An empty column has no ground, so the renderer must receive no material.
	final emptyEdge = boundaryColumn(view, World.WIDTH, HorizonEdge.West, 7);
	if (emptyEdge.surfaceY != -1 || emptyEdge.material != BlockKind.Air || emptyEdge.waterTop != -1.0)
		return 21;
	// Shape decides, not material: a bush that stands on the grass is ground.
	World.replace(cells, World.coord(0, 0, 8), BlockKind.Bedrock);
	World.replace(cells, World.coord(0, 1, 8), BlockKind.Grass);
	World.replace(cells, World.coord(0, 2, 8), BlockKind.Leaves);
	final bushEdge = boundaryColumn(view, World.WIDTH, HorizonEdge.West, 8);
	if (bushEdge.surfaceY != 2 || bushEdge.material != BlockKind.Leaves)
		return 22;
	// One empty block is enough to end the ground.
	World.replace(cells, World.coord(0, 1, 9), BlockKind.Grass);
	World.replace(cells, World.coord(0, 3, 9), BlockKind.Stone);
	final gapEdge = boundaryColumn(view, World.WIDTH, HorizonEdge.West, 9);
	if (gapEdge.surfaceY != 1 || gapEdge.material != BlockKind.Grass)
		return 23;
	// The ground has no fixed height, so a hill at the edge continues at its top.
	var hillY = 0;
	while (hillY < 10) {
		World.replace(cells, World.coord(0, hillY, 10), BlockKind.Dirt);
		hillY++;
	}
	World.replace(cells, World.coord(0, 10, 10), BlockKind.Snow);
	final hillEdge = boundaryColumn(view, World.WIDTH, HorizonEdge.West, 10);
	if (hillEdge.surfaceY != 10 || hillEdge.material != BlockKind.Snow)
		return 24;
	// Water continues only from the chosen ground. Water on a bridge above a gap
	// would otherwise float outside the map.
	World.replace(cells, World.coord(0, 2, 11), BlockKind.Grass);
	World.replace(cells, World.coord(0, 6, 11), BlockKind.Stone);
	writeCode(cells, World.indexOf(World.coord(0, 7, 11)), sourceCode());
	final aqueductEdge = boundaryColumn(view, World.WIDTH, HorizonEdge.West, 11);
	if (aqueductEdge.surfaceY != 2 || aqueductEdge.waterTop != -1.0)
		return 25;
	// Below the bridge, the river itself still continues with its full depth.
	writeCode(cells, World.indexOf(World.coord(0, 3, 11)), sourceCode());
	writeCode(cells, World.indexOf(World.coord(0, 4, 11)), sourceCode());
	final riverEdge = boundaryColumn(view, World.WIDTH, HorizonEdge.West, 11);
	if (riverEdge.surfaceY != 2 || riverEdge.waterTop != 5.0)
		return 26;
	return 0;
}

/** Reset the shared fixture without adding a second terrain implementation. */
function clear(cells:WorldCells):Void {
	var index = 0;
	while (index < World.VOLUME) {
		final x = index % World.WIDTH;
		final layer = Std.int(index / World.WIDTH);
		final y = layer % World.HEIGHT;
		final z = Std.int(layer / World.HEIGHT);
		World.replace(cells, World.coord(x, y, z), BlockKind.Air);
		index++;
	}
}
