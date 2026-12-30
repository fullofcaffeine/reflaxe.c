package caxecraft.app;

import caxecraft.domain.ActorControllerProfile;

/**
	Keeps actor sizing and sprite placement consistent in play and in the editor.

	The entity image has four columns and five rows. Keeping that fact here lets
	the renderer and the renderer-free presentation test use the same cell
	boundary without coupling gameplay or campaign content to pixel coordinates.
**/
/** Number of actor poses across one entity-atlas row. */
inline function entityAtlasColumns():Int
	return 4;

/** Number of actor rows in the entity atlas. */
inline function entityAtlasRows():Int
	return 5;

/** Total number of cells that the entity atlas can name. */
inline function entityAtlasCellCount():Int
	return entityAtlasColumns() * entityAtlasRows();

/** Report whether an index selects exactly one reviewed entity cell. */
inline function entityAtlasCellIsValid(cellIndex:Int):Bool
	return cellIndex >= 0 && cellIndex < entityAtlasCellCount();

/** Return the horizontal cell coordinate, or `-1` for an invalid index. */
inline function entityAtlasColumn(cellIndex:Int):Int
	return entityAtlasCellIsValid(cellIndex) ? cellIndex % entityAtlasColumns() : -1;

/** Return the vertical cell coordinate, or `-1` for an invalid index. */
inline function entityAtlasRow(cellIndex:Int):Int
	return entityAtlasCellIsValid(cellIndex) ? Std.int(cellIndex / entityAtlasColumns()) : -1;

/**
 * Compare vertical planes along the horizontal camera direction. Moving the
 * eye subtracts the same offset from every plane. Height, sideways distance
 * and the size of the picture must never change their order.
 */
inline function planeDepth(forwardX:Float, forwardZ:Float, x:Float, z:Float):Float
	return forwardX * x + forwardZ * z;

/** Keep one scale across poses. In particular a charging enemy is large even at rest. */
function actorHeight(controller:ActorControllerProfile):Float
	return switch controller {
		case StationaryDialogue(_): dialogueHeight();
		case WanderChaseMelee(_): 0.96;
		case TelegraphedCharge(_): 2.88;
	};

/** Height of a standing dialogue actor in world units. */
inline function dialogueHeight():Float
	return 1.52;
