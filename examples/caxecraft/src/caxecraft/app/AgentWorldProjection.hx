package caxecraft.app;

import caxecraft.app.ActivePlayableLevel.PlayableLevelView;
import caxecraft.app.CompanionPresentation.companionActivityName;
import caxecraft.domain.BlockKind;
import caxecraft.domain.ActorControllerPhase;
import caxecraft.domain.Character;
import caxecraft.domain.EntityId;
import caxecraft.domain.GameSession;
import caxecraft.domain.RaycastHit;
import caxecraft.domain.World;
import caxecraft.domain.WorldRead.query as queryWorld;
import caxecraft.domain.WorldRead.surfaceY as worldSurfaceY;
import caxecraft.domain.WorldView;
import caxecraft.gameplay.Inventory;
import caxecraft.gameplay.InventoryState;
import caxecraft.gameplay.ItemDefinition;
import caxecraft.pilot.AgentWorldObservation.AgentInventorySlot;
import caxecraft.pilot.AgentWorldObservation.AgentNearbyObservation;
import caxecraft.pilot.AgentWorldObservation.AgentTargetObservation;
import caxecraft.pilot.AgentWorldObservation.AgentTerrainColumn;

/**
 * Converts committed game values into the small read-only view used by agents.
 *
 * These functions borrow state for one call. They cannot move the player,
 * change terrain, or advance content logic. The agent protocol therefore sees
 * the same state as the renderer without receiving mutation authority.
 */
/** Copy all hotbar slots into stable item names and counts. */
function agentInventory(state:InventoryState):Array<AgentInventorySlot> {
	final slots:Array<AgentInventorySlot> = [];
	for (index in 0...Inventory.SLOT_COUNT)
		slots.push({id: itemName(Inventory.itemAt(state, index)), count: Inventory.countAt(state, index), selected: state.selected == index});
	return slots;
}

/** Describe the block under the crosshair without inventing a target on a miss. */
function agentTarget(hit:RaycastHit, world:WorldView):AgentTargetObservation {
	return {
		hit: hit.hit,
		material: hit.hit ? blockName(queryWorld(world, World.coord(hit.cellX, hit.cellY, hit.cellZ))) : "none",
		cellX: hit.hit ? hit.cellX : 0,
		cellY: hit.hit ? hit.cellY : 0,
		cellZ: hit.hit ? hit.cellZ : 0,
		distanceMilli: hit.hit ? Std.int(hit.distance * 1000.0) : 0
	};
}

/**
 * Describe actors, mechanisms, and a companion no more than 12 blocks from the player.
 *
 * Authored IDs make this result useful to content tools. Distance and current
 * interaction availability still come from the live session. A companion can hear
 * the player only from the front, so the view direction is needed too.
 */
function agentNearby(session:GameSession, level:PlayableLevelView, player:Character, lookX:Float, lookZ:Float):Array<AgentNearbyObservation> {
	final nearby:Array<AgentNearbyObservation> = [];
	for (index in 0...level.dialogueActorCount()) {
		final entityId = level.dialogueActorIdAt(index);
		final actor = session.readCharacter(entityId);
		final distanceSquared = horizontalDistanceSquaredMilliBlocks(player.body.x, player.body.z, actor.body.x, actor.body.z);
		if (distanceSquared <= 144000000)
			nearby.push({
				id: level.dialogueActorAuthoredIdAt(index).text(),
				kind: "actor",
				xMilli: Std.int(actor.body.x * 1000.0),
				yMilli: Std.int(actor.body.y * 1000.0),
				zMilli: Std.int(actor.body.z * 1000.0),
				distanceSquaredMilliBlocks: Std.int(distanceSquared),
				interactable: session.actorInteractionAvailable(entityId),
				state: actor.vitals.health > 0 ? "active" : "defeated"
			});
	}
	for (index in 0...level.enemyActorCount()) {
		final enemyId = level.enemyActorIdAt(index);
		final enemy = session.readCharacter(enemyId);
		final enemyDistanceSquared = horizontalDistanceSquaredMilliBlocks(player.body.x, player.body.z, enemy.body.x, enemy.body.z);
		if (enemyDistanceSquared <= 144000000)
			nearby.push({
				id: level.enemyActorScenarioIdAt(index).text(),
				kind: "enemy",
				xMilli: Std.int(enemy.body.x * 1000.0),
				yMilli: Std.int(enemy.body.y * 1000.0),
				zMilli: Std.int(enemy.body.z * 1000.0),
				distanceSquaredMilliBlocks: Std.int(enemyDistanceSquared),
				interactable: false,
				state: enemy.vitals.health <= 0 ? "defeated" : enemyPhase(session, enemyId)
			});
	}
	for (index in 0...level.statefulObjectCount()) {
		final id = level.statefulObjectIdAt(index);
		final transform = level.statefulObjectTransformAt(index);
		final x = transform.xMilli / 1000.0;
		final z = transform.zMilli / 1000.0;
		final distanceSquared = horizontalDistanceSquaredMilliBlocks(player.body.x, player.body.z, x, z);
		if (distanceSquared <= 144000000) {
			final state = session.statefulObjectState(id);
			nearby.push({
				id: id.text(),
				kind: "mechanism",
				xMilli: transform.xMilli,
				yMilli: transform.yMilli,
				zMilli: transform.zMilli,
				distanceSquaredMilliBlocks: Std.int(distanceSquared),
				interactable: session.statefulObjectInteractionAvailable(id),
				state: state == null ? "missing" : state.text()
			});
		}
	}
	final companion = session.view().companion;
	if (companion != null) {
		final distanceSquared = horizontalDistanceSquaredMilliBlocks(player.body.x, player.body.z, companion.body.x, companion.body.z);
		if (distanceSquared <= 144000000)
			nearby.push({
				id: companion.profile.type.text(),
				kind: "companion",
				xMilli: Std.int(companion.body.x * 1000.0),
				yMilli: Std.int(companion.body.y * 1000.0),
				zMilli: Std.int(companion.body.z * 1000.0),
				distanceSquaredMilliBlocks: Std.int(distanceSquared),
				interactable: session.companionInteractionAvailable(lookX, lookZ),
				state: companionActivityName(companion)
			});
	}
	return nearby;
}

/** Resolve the current controller phase for the observed hostile actor. */
private function enemyPhase(session:GameSession, enemyId:EntityId):String {
	for (controller in session.actorControllerStateSnapshots())
		if (controller.characterId == enemyId)
			return switch controller.phase {
				case Stationary: "stationary";
				case Resting: "resting";
				case Wandering: "wandering";
				case Chasing: "chasing";
				case Returning: "returning";
				case Windup: "windup";
				case Recovering: "recovering";
				case Roaring: "roaring";
				case Charging: "charging";
				case TailSweep: "tail-sweep";
				case Stunned: "stunned";
				case Defeated: "defeated";
			};
	return "missing";
}

/** Build one clipped surface map with the parser-validated radius. */
function agentTerrain(world:WorldView, playerCellX:Int, playerCellZ:Int, radius:Int):Array<AgentTerrainColumn> {
	final terrain:Array<AgentTerrainColumn> = [];
	var z = playerCellZ - radius;
	while (z <= playerCellZ + radius) {
		var x = playerCellX - radius;
		while (x <= playerCellX + radius) {
			if (x >= 0 && x < World.WIDTH && z >= 0 && z < World.DEPTH) {
				final surfaceY = worldSurfaceY(world, x, z);
				terrain.push({
					x: x,
					z: z,
					surfaceY: surfaceY,
					material: surfaceY < 0 ? "air" : blockName(queryWorld(world, World.coord(x, surfaceY, z)))
				});
			}
			x++;
		}
		z++;
	}
	return terrain;
}

/**
 * Name one hotbar item as agents already know it, without the pack prefix.
 *
 * Only one pack is active, so `berries` identifies `caxecraft:berries`. A slot
 * that never held an item reports `empty`.
 */
private function itemName(item:Null<ItemDefinition>):String {
	if (item == null)
		return "empty";
	final id = item.id.text();
	return id.substring(id.indexOf(":") + 1);
}

/** Convert one closed terrain value to its stable external spelling. */
private function blockName(kind:BlockKind):String
	return switch kind {
		case Air: "air";
		case Grass: "grass";
		case Dirt: "dirt";
		case Stone: "stone";
		case Bedrock: "bedrock";
		case Sand: "sand";
		case Wood: "wood";
		case Leaves: "leaves";
		case Snow: "snow";
		case Ash: "ash";
	};

/**
 * Calculate one exact squared distance without overflowing a Haxe `Int`.
 *
 * The deltas keep the existing whole-milliblock precision. They widen before
 * multiplication because valid points across the finite world can exceed the
 * 32-bit range. The admitted world bounds keep the result in the exact integer
 * range of `Float`. Callers convert it back only after the nearby limit proves
 * that the value fits the observation's `Int` field.
 */
function horizontalDistanceSquaredMilliBlocks(fromX:Float, fromZ:Float, toX:Float, toZ:Float):Float {
	final dxMilli = Std.int((toX - fromX) * 1000.0);
	final dzMilli = Std.int((toZ - fromZ) * 1000.0);
	return (dxMilli * 1.0) * dxMilli + (dzMilli * 1.0) * dzMilli;
}
