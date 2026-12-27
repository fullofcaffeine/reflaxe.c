package caxecraft.qa;

import caxecraft.app.AgentWorldProjection.agentTerrain;
import caxecraft.domain.BlockKind;
import caxecraft.domain.WaterCellCodec.sourceCode;
import caxecraft.domain.World;
import caxecraft.domain.WorldCells;
import caxecraft.domain.WorldStorage.writeCode;
import caxecraft.domain.WorldView;
import caxecraft.pilot.AgentWorldObservation.AgentTerrainColumn;

/**
	Checks which floor a playing agent sees around the player.

	The list must help an agent to walk. A tree crown or a roof is therefore not a
	floor, but a step and a wall are obstacles that it must show. Each case is one
	column of a small made-up world. The player's feet are in the cell `y = 5`,
	unless the case says something else.
**/
private inline final FEET:Int = 5;

/** Check every column kind and return the number of checked cases. */
function checkAgentTerrain():Int {
	final storage:Array<Int> = [for (_ in 0...World.VOLUME) 0];
	final cells:WorldCells = storage;
	final view:WorldView = WorldView.borrow(storage);
	var checks = 0;

	inline function expect(name:String, x:Int, feet:Int, floorY:Int, material:String, water:Bool):Void {
		final seen = column(view, x, feet);
		if (seen.floorY != floorY || seen.material != material || seen.water != water)
			throw 'agent floor "$name": expected $floorY $material water=$water, got ${seen.floorY} ${seen.material} water=${seen.water}';
		checks++;
	}

	fill(cells, 1, 0, 4, Grass);
	expect("open ground", 1, FEET, 4, "grass", false);

	fill(cells, 2, 0, 4, Grass);
	fill(cells, 2, 9, 10, Leaves);
	expect("below a tree crown", 2, FEET, 4, "grass", false);

	fill(cells, 3, 0, 4, Stone);
	fill(cells, 3, 7, 7, Wood);
	expect("below the lowest roof that lets the player stand", 3, FEET, 4, "stone", false);

	fill(cells, 4, 0, 5, Dirt);
	expect("one step up", 4, FEET, 5, "dirt", false);

	fill(cells, 5, 0, 12, Stone);
	expect("wall", 5, FEET, 6, "stone", false);

	fill(cells, 6, 0, 1, Sand);
	fill(cells, 6, 2, 2, Air, true);
	fill(cells, 6, 4, 4, Wood);
	expect("on a bridge of blocks above a river", 6, FEET, 4, "wood", false);
	expect("in the river below the bridge", 6, 2, 1, "sand", true);

	fill(cells, 7, 0, 1, Sand);
	fill(cells, 7, 2, 6, Air, true);
	expect("swimming in deep water", 7, FEET, 1, "sand", true);

	expect("open drop", 8, FEET, -1, "air", false);
	fill(cells, 9, 0, 0, Air, true);
	expect("water without a bed", 9, FEET, -1, "air", true);

	final top = World.HEIGHT - 1;
	fill(cells, 10, 0, top, Bedrock);
	expect("player in the highest cell", 10, top, top, "bedrock", false);
	expect("player above the world", 10, top + 20, top, "bedrock", false);
	expect("player in the lowest cell", 10, 0, 1, "bedrock", false);
	expect("player below the world", 10, -5, -1, "air", false);

	// Behind a level that is 32 wide there is a column of blocks that nobody sees.
	fill(cells, World.COMPACT_WIDTH - 1, 0, 4, Grass);
	fill(cells, World.COMPACT_WIDTH, 0, top, Bedrock);
	final edge = agentTerrain(view, World.COMPACT_WIDTH, World.COMPACT_WIDTH - 1, FEET, 0, 1);
	for (seen in edge)
		if (seen.x >= World.COMPACT_WIDTH || seen.material == "bedrock")
			throw 'the agent sees a block behind the level at x=${seen.x}';
	if (edge.length != 4)
		throw 'the agent must see four columns in this corner, got ${edge.length}';
	checks++;
	return checks;
}

/** Read the one column at `x`, with the player standing in it. */
private function column(view:WorldView, x:Int, feet:Int):AgentTerrainColumn {
	final columns = agentTerrain(view, World.WIDTH, x, feet, 0, 0);
	if (columns.length != 1)
		throw "an inspection radius of 0 must give one column";
	return columns[0];
}

/** Fill the cells `from` to `to` of one column with a block, or with still water. */
private function fill(cells:WorldCells, x:Int, from:Int, to:Int, kind:BlockKind, water:Bool = false):Void {
	for (y in from...to + 1)
		if (water)
			writeCode(cells, World.indexOf(World.coord(x, y, 0)), sourceCode());
		else
			World.replace(cells, World.coord(x, y, 0), kind);
}
