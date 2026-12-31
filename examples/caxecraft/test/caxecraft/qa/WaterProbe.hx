package caxecraft.qa;

import caxecraft.app.WaterSurfaceGeometry.cornerHeight as waterCornerHeight;
import caxecraft.app.WaterSurfaceGeometry.sideAlpha as waterSideAlpha;
import caxecraft.app.WaterSurfaceGeometry.sideIsExposed as waterSideIsExposed;
import caxecraft.app.WaterSurfaceGeometry.surfaceTop as waterSurfaceTop;
import caxecraft.app.WaterRenderOrder.compareDepth as compareWaterDepth;
import caxecraft.app.WaterRenderOrder.faceDepthSquared as waterFaceDepthSquared;
import caxecraft.domain.BlockKind;
import caxecraft.domain.CaxecraftTrace;
import caxecraft.domain.WaterCellState;
import caxecraft.domain.WaterLevel;
import caxecraft.domain.WaterPendingCells;
import caxecraft.domain.WaterSimulation;
import caxecraft.domain.WaterSnapshot.capture as captureWaterSnapshot;
import caxecraft.domain.WaterSnapshot.restore as restoreWaterSnapshot;
import caxecraft.domain.WaterSnapshot.stateHash as waterSnapshotHash;
import caxecraft.app.WaterSurfaceGeometry.submergedHeight;
import caxecraft.domain.WaterCellCodec.sourceCode;
import caxecraft.domain.WorldView;
import caxecraft.domain.World;
import caxecraft.domain.WorldCells;
import caxecraft.domain.WorldStorage;
import caxecraft.domain.WorldVolume;
#if c
import c.CArray;
import c.UInt8;
#end

/**
	Executable specification for deterministic bounded voxel water.

	Eval prints the oracle. The C build executes the same checks and retains the
	public scalar functions for the strict native harness. Only fixed-storage
	construction differs at compile time; every water rule below is shared Haxe.
**/
final class WaterProbe {
	static var observed:Int = 0;

	public static function main():Void {
		#if c
		observed = selfCheck() + trace();
		#else
		Sys.println(selfCheck());
		Sys.println(trace());
		#end
	}

	/** Return zero, or the stable number of the first broken water invariant. */
	public static function selfCheck():Int {
		#if c
		var worldStorage:CArray<UInt8, WorldVolume> = CArray.zero(World.VOLUME);
		var snapshotStorage:CArray<UInt8, WorldVolume> = CArray.zero(World.VOLUME);
		var snapshotPendingStorage:CArray<UInt8, WorldVolume> = CArray.zero(World.VOLUME);
		var cells:WorldCells = worldStorage.span();
		var snapshotCells:WorldCells = snapshotStorage.span();
		var snapshotPending:WaterPendingCells = snapshotPendingStorage.span();
		#else
		var cells:WorldCells = zeroes();
		var snapshotCells:WorldCells = zeroes();
		var snapshotPending:WaterPendingCells = zeroes();
		#end
		// A half-submerged picture splits at the pool surface. A small one
		// below it stays fully covered, and a dry neighbor stays untouched.
		WorldStorage.writeCode(cells, World.indexOf(World.coord(3, 1, 3)), sourceCode());
		WorldStorage.writeCode(cells, World.indexOf(World.coord(3, 2, 3)), sourceCode());
		#if c
		final pool:WorldView = worldStorage.constSpan();
		#else
		final pool = WorldView.borrow(cells);
		#end
		if (submergedHeight(pool, 3.5, 2.25, 3.5, 1.5) != 0.75
			|| submergedHeight(pool, 3.5, 1.0, 3.5, 1.5) != 1.5
			|| submergedHeight(pool, 3.5, 3.0, 3.5, 1.5) != 0.0
			|| submergedHeight(pool, 4.5, 2.25, 3.5, 1.5) != 0.0)
			return 57;
		clear(cells);
		final water = new WaterSimulation();
		water.resetPending();

		final malformed = World.coord(1, 1, 1);
		WorldStorage.writeCode(cells, World.indexOf(malformed), 99);
		final malformedState = water.cellState(cells, malformed);
		switch malformedState {
			case InvalidStorage(code):
				if (code != 99)
					return 1;
			case Empty | Blocked | Source | Flowing(_, _):
				return 1;
		}
		water.schedule(malformed);
		water.tick(cells, 1);
		if (WorldStorage.readCode(cells, World.indexOf(malformed)) != 99)
			return 2;
		var solidCode = 5;
		while (solidCode <= 9) {
			WorldStorage.writeCode(cells, World.indexOf(malformed), solidCode);
			switch water.cellState(cells, malformed) {
				case Blocked:
				case Empty | Source | Flowing(_, _) | InvalidStorage(_):
					return 3;
			}
			solidCode++;
		}

		clear(cells);
		makeFloor(cells);
		water.resetPending();
		final dryFloorHash = water.stateHash(cells);
		if (!water.placeSource(cells, World.coord(8, 6, 8)) || !water.settle(cells, 32, 1000))
			return 10;
		if (!isFlow(water.cellState(cells, World.coord(8, 5, 8)), WaterLevel.Full, true))
			return 11;
		if (!isFlow(water.cellState(cells, World.coord(8, 1, 8)), WaterLevel.Full, false))
			return 12;
		if (!isFlow(water.cellState(cells, World.coord(9, 1, 8)), WaterLevel.One, false))
			return 13;
		if (!isFlow(water.cellState(cells, World.coord(15, 1, 8)), WaterLevel.Thin, false))
			return 14;
		if (!isEmpty(water.cellState(cells, World.coord(16, 1, 8))))
			return 15;
		if (!water.removeWater(cells, World.coord(8, 6, 8)) || !water.settle(cells, 32, 2000))
			return 16;
		if (water.stateHash(cells) != dryFloorHash || water.hasAnyWater(cells))
			return 17;

		clear(cells);
		makeFloor(cells);
		makeDam(cells, true);
		water.resetPending();
		if (!water.placeSource(cells, World.coord(8, 1, 8)) || !water.settle(cells, 16, 1000))
			return 20;
		if (!isWater(water.cellState(cells, World.coord(11, 1, 8))))
			return 21;
		if (!water.replaceTerrain(cells, World.coord(10, 1, 8), BlockKind.Stone) || !water.settle(cells, 16, 1000))
			return 22;
		if (!isEmpty(water.cellState(cells, World.coord(11, 1, 8))))
			return 23;
		if (!water.removeTerrain(cells, World.coord(10, 1, 8)) || !water.settle(cells, 16, 1000))
			return 24;
		if (!isWater(water.cellState(cells, World.coord(11, 1, 8))))
			return 25;
		if (!water.replaceTerrain(cells, World.coord(10, 1, 8), BlockKind.Stone) || !water.settle(cells, 16, 1000))
			return 26;
		if (!isEmpty(water.cellState(cells, World.coord(11, 1, 8))))
			return 27;

		clear(cells);
		makeFloor(cells);
		World.replace(cells, World.coord(9, 1, 8), BlockKind.Stone);
		water.resetPending();
		if (!water.placeSource(cells, World.coord(8, 1, 8)) || !water.settle(cells, 16, 1000))
			return 30;
		if (!isWater(water.cellState(cells, World.coord(10, 1, 8))))
			return 31;

		clear(cells);
		makeFloor(cells);
		water.resetPending();
		water.placeSource(cells, World.coord(8, 6, 8));
		final bounded = water.tick(cells, 1);
		if (bounded.processed != 1 || bounded.remaining <= 0 || water.pending() != bounded.remaining)
			return 40;

		clear(cells);
		makeFloor(cells);
		water.resetPending();
		final beforeRejectedVolume = water.stateHash(cells);
		if (water.placeInitialVolume(cells, World.coord(20, 0, 20), 2, 2, 2)
			|| water.stateHash(cells) != beforeRejectedVolume
			|| water.pending() != 0)
			return 42;
		if (!water.placeInitialVolume(cells, World.coord(20, 1, 20), 2, 2, 2))
			return 43;
		if (!isFlow(water.cellState(cells, World.coord(20, 1, 20)), WaterLevel.Full, false) || water.pending() <= 0)
			return 44;
		water.tick(cells, 3);
		if (!captureWaterSnapshot(cells, water, snapshotCells, snapshotPending))
			return 45;
		final savedHash = waterSnapshotHash(snapshotCells, snapshotPending);
		final savedPending = water.pending();
		if (!water.settle(cells, 16, 2000))
			return 46;
		final settledHash = water.stateHash(cells);
		if (!restoreWaterSnapshot(snapshotCells, snapshotPending, cells, water))
			return 47;
		if (!captureWaterSnapshot(cells, water, snapshotCells, snapshotPending)
			|| waterSnapshotHash(snapshotCells, snapshotPending) != savedHash
			|| water.pending() != savedPending)
			return 47;
		if (!water.settle(cells, 16, 2000) || water.stateHash(cells) != settledHash)
			return 48;
		final beforeRejectedRestore = water.stateHash(cells);
		WorldStorage.writeCode(snapshotCells, World.indexOf(World.coord(31, 15, 31)), 1);
		if (restoreWaterSnapshot(snapshotCells, snapshotPending, cells, water)
			|| water.stateHash(cells) != beforeRejectedRestore
			|| water.pending() != 0)
			return 49;

		final slow = deterministicHash(1, false);
		final grouped = deterministicHash(23, true);
		if (slow == 0 || slow != grouped)
			return 41;

		// Presentation joins neighboring discrete levels without changing any
		// simulation byte. Reordering the same four cells represents asking for
		// the shared corner from an adjacent top and must produce one height.
		final joined = waterCornerHeight(4, Source, Flowing(WaterLevel.One, false), Empty, Blocked);
		final adjacent = waterCornerHeight(4, Blocked, Source, Empty, Flowing(WaterLevel.One, false));
		if (joined != 4.9375 || adjacent != joined)
			return 50;
		if (waterCornerHeight(4, Empty, Blocked, InvalidStorage(99), Empty) != 4.0)
			return 51;
		if (waterSurfaceTop(Flowing(WaterLevel.Thin, false), 4) != 4.125 || waterSurfaceTop(Flowing(WaterLevel.Thin, true), 4) != 5.0)
			return 52;
		if (!waterSideIsExposed(Empty)
			|| waterSideIsExposed(Source)
			|| waterSideIsExposed(Flowing(WaterLevel.One, false))
			|| waterSideIsExposed(Blocked)
			|| waterSideIsExposed(InvalidStorage(99)))
			return 53;

		// Transparent faces use their center distance for camera-relative
		// back-to-front drawing. A stable key resolves equal-distance faces.
		final farDepth = waterFaceDepthSquared(0.5, 0.5, 0.5, 0.5, 8.5, 0.5);
		final nearDepth = waterFaceDepthSquared(0.5, 0.5, 0.5, 0.5, 2.5, 0.5);
		if (farDepth != 64.0 || nearDepth != 4.0 || compareWaterDepth(farDepth, 10, nearDepth, 20) >= 0)
			return 54;
		if (compareWaterDepth(nearDepth, 20, farDepth, 10) <= 0
			|| compareWaterDepth(nearDepth, 10, nearDepth, 20) >= 0
			|| compareWaterDepth(nearDepth, 20, nearDepth, 10) <= 0)
			return 55;
		// A falling curtain overlaps scenery across several vertical cells. It
		// must remain lighter than a supported pool wall without freezing an art
		// tuning value into this engine contract.
		final sourceAlpha = waterSideAlpha(Source);
		final supportedAlpha = waterSideAlpha(Flowing(WaterLevel.One, false));
		final fallingAlpha = waterSideAlpha(Flowing(WaterLevel.Full, true));
		if (sourceAlpha != supportedAlpha || fallingAlpha <= 0 || fallingAlpha >= supportedAlpha || waterSideAlpha(Empty) != 0)
			return 56;
		return 0;
	}

	/** Stable cross-target summary used by the native differential harness. */
	public static function trace():Int {
		var hash = deterministicHash(7, false);
		hash = CaxecraftTrace.mix(hash, deterministicHash(19, true));
		return CaxecraftTrace.mix(hash, 0x57415452);
	}

	static function deterministicHash(budget:Int, reverseScheduling:Bool):Int {
		#if c
		var worldStorage:CArray<UInt8, WorldVolume> = CArray.zero(World.VOLUME);
		var cells:WorldCells = worldStorage.span();
		#else
		var cells:WorldCells = zeroes();
		#end
		makeFloor(cells);
		makeDam(cells, true);
		final water = new WaterSimulation();
		water.resetPending();
		water.placeSource(cells, World.coord(8, 6, 8));
		if (reverseScheduling) {
			water.schedule(World.coord(14, 1, 8));
			water.schedule(World.coord(4, 1, 8));
		} else {
			water.schedule(World.coord(4, 1, 8));
			water.schedule(World.coord(14, 1, 8));
		}
		if (!water.settle(cells, budget, 10000))
			return 0;
		var hash = water.stateHash(cells);
		hash = CaxecraftTrace.mix(hash, water.pending());
		return hash;
	}

	static function clear(cells:WorldCells):Void {
		var index = 0;
		while (index < World.VOLUME) {
			WorldStorage.writeCode(cells, index, 0);
			index++;
		}
	}

	static function makeFloor(cells:WorldCells):Void {
		var z = 0;
		while (z < World.DEPTH) {
			var x = 0;
			while (x < World.WIDTH) {
				World.replace(cells, World.coord(x, 0, z), BlockKind.Bedrock);
				x++;
			}
			z++;
		}
	}

	static function makeDam(cells:WorldCells, opening:Bool):Void {
		var z = 0;
		while (z < World.DEPTH) {
			World.replace(cells, World.coord(10, 1, z), BlockKind.Stone);
			z++;
		}
		if (opening)
			World.replace(cells, World.coord(10, 1, 8), BlockKind.Air);
	}

	static function isWater(state:WaterCellState):Bool {
		return switch state {
			case Source | Flowing(_, _): true;
			case Empty | Blocked | InvalidStorage(_): false;
		};
	}

	static function isEmpty(state:WaterCellState):Bool {
		return switch state {
			case Empty: true;
			case Blocked | Source | Flowing(_, _) | InvalidStorage(_): false;
		};
	}

	static function isFlow(state:WaterCellState, expected:WaterLevel, falling:Bool):Bool {
		return switch state {
			case Flowing(level, actualFalling): level == expected && actualFalling == falling;
			case Empty | Blocked | Source | InvalidStorage(_): false;
		};
	}

	#if !c
	static function zeroes():Array<Int> {
		final values:Array<Int> = [];
		var index = 0;
		while (index < World.VOLUME) {
			values.push(0);
			index++;
		}
		return values;
	}
	#end
}
