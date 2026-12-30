package caxecraft.app;

import caxecraft.app.ActivePlayableLevel.PlayableLevelView;
import caxecraft.domain.GameSession;
import caxecraft.domain.Character;
import caxecraft.gameplay.InventoryState;
import caxecraft.content.RuntimeContentPack.RuntimeContentRegistry;
import caxecraft.domain.PlayerCamera.PlayerCameraView;
import caxecraft.gameplay.ItemDropState;

/**
	Choose one loose item for the Use key and its on-screen prompt.
	Indices refer to the current frame only. Placed items and drops use separate
	stores, so only a placed item can issue its authored pickup event.
**/
enum PickupTarget {
	NoPickup;
	PlacedItem(index:Int);
	LooseItem(index:Int);
}

/** The center of the same picture that the player aims at, in blocks. */
inline final PLACED_LIFT = 0.42;

/** Dropped icons already hover above the ground. */
inline final DROP_LIFT = 0.18;

/** Allow a little space around the edges of a small moving picture. */
private inline final AIM_RADIUS = 0.45;

/** Use reaches farther than the automatic pickup radius. */
private inline final REACH = 3.5;

/**
	Use the committed eye for both camera modes. The closest visible center
	wins, with level order breaking ties. Ignore spent items immediately.
**/
function aimedPickup(session:GameSession, level:PlayableLevelView, drops:Array<ItemDropState>, view:PlayerCameraView):PickupTarget {
	var nearest = REACH * REACH;
	var selected = NoPickup;
	for (index in 0...level.loadedItemCount()) {
		if (!session.authoredItemIsActive(index))
			continue;
		final item = level.loadedItemAt(index);
		final distance = visibleDistanceSquared(session, view, item.xMilli / 1000.0, item.yMilli / 1000.0 + PLACED_LIFT, item.zMilli / 1000.0, nearest);
		if (distance < nearest) {
			nearest = distance;
			selected = PlacedItem(index);
		}
	}
	for (index in 0...drops.length) {
		final drop = drops[index];
		if (!drop.active)
			continue;
		final y = drop.item.use == ConsumeOneHeart ? drop.y : drop.y + DROP_LIFT;
		final distance = visibleDistanceSquared(session, view, drop.x, y, drop.z, nearest);
		if (distance < nearest) {
			nearest = distance;
			selected = LooseItem(index);
		}
	}
	return selected;
}

/** Reject an off-axis or hidden item before it can replace the current target. */
private function visibleDistanceSquared(session:GameSession, view:PlayerCameraView, x:Float, y:Float, z:Float, nearest:Float):Float {
	final dx = x - view.interactionOriginX;
	final dy = y - view.interactionOriginY;
	final dz = z - view.interactionOriginZ;
	final distance = dx * dx + dy * dy + dz * dz;
	if (distance >= nearest)
		return nearest;
	final forward = dx * view.interactionDirectionX + dy * view.interactionDirectionY + dz * view.interactionDirectionZ;
	if (forward <= 0 || distance - forward * forward > AIM_RADIUS * AIM_RADIUS)
		return nearest;
	return session.clearPathToItem(view, x, y, z) ? distance : nearest;
}

/** Report only a committed change or the reason a placed item stayed put. */
enum PlacedPickup {
	Stored(updated:InventoryState);
	Equipped(wearer:Character);
	NoRoom;
	EventRejected;
}

/**
	Use and automatic collection must produce the same single pickup event.
	The session owns both the active flag and the rule queue. The view gives
	us the matching stack and the content pack supplies its mechanics.
**/
function takePlaced(session:GameSession, level:PlayableLevelView, registry:RuntimeContentRegistry, inventory:InventoryState, index:Int):PlacedPickup {
	final item = level.loadedItemAt(index);
	final code = item.storageCode;
	final gear = registry.itemAquaticEquipment(code);
	if (registry.itemUseProfile(code) == EquipAquatic && gear != null) {
		final result = session.collectAuthoredAquaticEquipment(index, gear);
		return result.resolved && result.collected ? Equipped(result.character) : EventRejected;
	}
	final definition = registry.itemDefinitionAt(code);
	if (definition == null)
		return EventRejected;
	final pickup = session.collectAuthoredInventoryItem(index, inventory, definition, item.quantity);
	if (!pickup.resolved)
		return EventRejected;
	return pickup.collected > 0 ? Stored(pickup.inventory) : NoRoom;
}
