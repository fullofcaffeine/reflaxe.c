package caxecraft.gameplay;

import caxecraft.domain.Character;
import caxecraft.domain.VitalsState;
import caxecraft.domain.Vitals.isDefeated;

/**
 * Owns target-neutral timing and hit decisions for the Copper Sword.
 *
 * A button press is queued by the device adapter, then consumed on the 50 ms
 * game clock. Four cooldown ticks therefore mean the same 200 ms wait on a
 * 60 Hz, 120 Hz, or temporarily slow display. These operations are module
 * functions because all changing state is explicit in `SwordCombatState`;
 * there is no long-lived object identity for a wrapper class to own.
 */
inline final COOLDOWN_TICKS:Int = 4;

/** Create the ready state used when a player or actor equips the sword. */
inline function start():SwordCombatState
	return make(0);

/** Advance one game tick, reducing a live cooldown by exactly one. */
function step(state:SwordCombatState):SwordCombatState {
	if (state.cooldownTicks <= 0)
		return state;
	return make(state.cooldownTicks - 1);
}

/**
	Classify one queued action against any committed character snapshot.

	The weapon knows reach and aim, not whether the target came from a player,
	NPC, or enemy placement. `GameSession.damageCharacter` owns the later
	stable-ID commit, so this pure decision cannot mutate actor health.
**/
function decide(state:SwordCombatState, inventory:InventoryState, vitals:VitalsState, target:Character, playerX:Float, playerZ:Float, lookX:Float,
		lookZ:Float):SwordCombatDecision
	return classify(state, inventory, vitals, canStrike(target, playerX, playerZ, lookX, lookZ));

/**
	One queued strike resolved against every enemy of a level.

	A closed enum, not a decision plus an index that is meaningless after a
	miss: only `Struck` carries a target, so no caller can read an index that
	names nobody, and `switch` makes every caller handle both outcomes.
**/
enum SwordStrike {
	/** The swing lands on the character at this index of the supplied list. */
	Struck(targetIndex:Int);

	/**
		The swing does not land. `reason` is the first readiness check that
		failed, or `TargetMissed` when nothing was in reach; it is never `Hit`.
	**/
	NotStruck(reason:SwordCombatDecision);
}

/**
	Classify one queued action against any number of targets, including none.

	The nearest target that a strike would reach wins; list order breaks a tie.
	This is deliberate and matches the familiar voxel-game rule that a swing
	lands on the body in front of the player. A nearer enemy that cannot be hurt
	right now, such as one that only takes damage while stunned, still takes the
	swing and starts the cooldown, and it shields an enemy behind it. The caller
	decides afterwards whether the struck enemy accepts the damage.

	With no target in reach the result is `TargetMissed`, but the readiness
	checks (sword selected, player standing, sword owned, cooldown) still come
	first, in the same order as `decide`. A level without enemies therefore
	behaves like a swing at empty air.
**/
function decideAmong(state:SwordCombatState, inventory:InventoryState, vitals:VitalsState, targets:Array<Character>, playerX:Float, playerZ:Float,
		lookX:Float, lookZ:Float):SwordStrike {
	var nearest = -1;
	var nearestDistance = 0.0;
	for (index in 0...targets.length) {
		final target = targets[index];
		if (!canStrike(target, playerX, playerZ, lookX, lookZ))
			continue;
		final dx = target.body.x - playerX;
		final dz = target.body.z - playerZ;
		final distance = dx * dx + dz * dz;
		if (nearest < 0 || distance < nearestDistance) {
			nearest = index;
			nearestDistance = distance;
		}
	}
	final decision = classify(state, inventory, vitals, nearest >= 0);
	return decision == Hit ? Struck(nearest) : NotStruck(decision);
}

/** The single-target decision that a resolved strike corresponds to. */
function strikeDecision(strike:SwordStrike):SwordCombatDecision
	return switch strike {
		case Struck(_): Hit;
		case NotStruck(reason): reason;
	};

/** Start the cooldown only after a confirmed hit. */
function after(decision:SwordCombatDecision, state:SwordCombatState):SwordCombatState {
	if (decision == Hit)
		return make(COOLDOWN_TICKS);
	return state;
}

/** Apply the readiness checks in their fixed order, then the reach result. */
private function classify(state:SwordCombatState, inventory:InventoryState, vitals:VitalsState, targetInReach:Bool):SwordCombatDecision {
	if (Inventory.selectedUse(inventory) != MeleeSword)
		return NotSword;
	if (isDefeated(vitals))
		return PlayerDefeated;
	if (Inventory.countAt(inventory, inventory.selected) <= 0)
		return SwordMissing;
	if (state.cooldownTicks > 0)
		return CoolingDown;
	if (!targetInReach)
		return TargetMissed;
	return Hit;
}

private inline function make(cooldownTicks:Int):SwordCombatState
	return {cooldownTicks: cooldownTicks};

/** Whether one living target is near enough and in front of the player. */
private function canStrike(target:Character, playerX:Float, playerZ:Float, lookX:Float, lookZ:Float):Bool {
	if (!target.id.isValid() || isDefeated(target.vitals))
		return false;
	final dx = target.body.x - playerX;
	final dz = target.body.z - playerZ;
	if (dx * dx + dz * dz > 9.0)
		return false;
	return dx * lookX + dz * lookZ >= 0.35;
}
