package caxecraft.editor;

import caxecraft.scenario.ContentId;
import caxecraft.scenario.LogicalPath;
import caxecraft.scenario.Scenario;
import caxecraft.scenario.Scenario.ScenarioMode;
import caxecraft.scenario.ScenarioId;
import caxecraft.scenario.ScenarioText;
import caxecraft.scenario.ScenarioMessages;

/**
	Starts editor documents from ordinary typed Haxe values.

	A child's first world comes from a shipped CAXEMAP file, called a starter.
	`createFromStarter` gives a private copy of that level its own identity and
	name. The alternative was to place blocks from Haxe code, but level facts
	then need a rebuild to change and no creator can edit them. `create` remains
	for focused tools that need the smallest valid document.

	The functions have no hidden configuration or persistent state. Keeping them
	at module level makes every input visible and avoids a static-only class whose
	name would merely repeat the source module.
**/
/**
	Give one parsed level a new identity and a plain name.

	The caller transfers `starter` and must not use its arrays again. Terrain,
	objects, rules, and translated messages stay exactly as the starter author
	wrote them. The name is literal text, so the creator can edit it directly.
**/
function createFromStarter(starter:Scenario, mapId:ScenarioId, title:String):Scenario {
	return {
		formatVersion: starter.formatVersion,
		requiredFeatures: starter.requiredFeatures,
		optionalFeatures: starter.optionalFeatures,
		id: mapId,
		assetPack: starter.assetPack,
		messages: starter.messages,
		title: Literal(title),
		mode: starter.mode,
		environment: starter.environment,
		world: starter.world,
		objects: starter.objects,
		story: starter.story,
		flow: starter.flow,
		extensions: starter.extensions
	};
}

/** Create a one-voxel world with one player spawn and optional messages. */
function create(mapId:ScenarioId, assetPack:LogicalPath, title:ScenarioText, mode:ScenarioMode, airBlock:ContentId, playerSpawnId:ScenarioId,
		?messageCatalog:ScenarioMessages):Scenario {
	return {
		formatVersion: 1,
		requiredFeatures: [new ContentId("caxecraft:core")],
		optionalFeatures: [],
		id: mapId,
		assetPack: assetPack,
		messages: messageCatalog == null ? NoMessageCatalog : messageCatalog,
		title: title,
		mode: mode,
		environment: null,
		world: {
			size: {width: 1, height: 1, depth: 1},
			palette: [{code: 0, blockType: airBlock}],
			chunks: [
				{
					id: new ScenarioId("editor.chunk.x0.y0.z0"),
					origin: {x: 0, y: 0, z: 0},
					size: {width: 1, height: 1, depth: 1},
					runs: [{paletteCode: 0, count: 1}]
				}
			],
			fluids: []
		},
		objects: [
			{
				id: playerSpawnId,
				tags: [],
				placement: PlayerSpawn({
					xMilli: 500,
					yMilli: 0,
					zMilli: 500,
					yawDegrees: 0
				})
			}
		],
		story: {
			speakerNames: [],
			dialogues: [],
			journal: [],
			objectives: [],
			routes: []
		},
		flow: {variables: [], sequences: [], rules: []},
		extensions: []
	};
}
