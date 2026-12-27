package caxecraft.domain;

import caxecraft.domain.Aquatics.adoptProfile as adoptAquaticProfile;
import caxecraft.domain.Aquatics.flyWithCollisions as flyAquaticsWithCollisions;
import caxecraft.domain.Aquatics.observe as observeAquatics;
import caxecraft.domain.Aquatics.start as startAquatics;
import caxecraft.domain.Aquatics.step as stepAquatics;
import caxecraft.domain.Aquatics.stepWithCollisions as stepAquaticsWithCollisions;
import caxecraft.domain.CharacterPhysics.body as createBody;
import caxecraft.domain.CharacterPhysics.input as landInput;
import caxecraft.domain.CharacterPhysics.usesRunSpeed;
import caxecraft.domain.Vitals.applyAttack as applyVitalsAttack;
import caxecraft.domain.Vitals.applyDamage as applyVitalsDamage;
import caxecraft.domain.Vitals.isDefeated as vitalsAreDefeated;
import caxecraft.domain.Vitals.revive as reviveVitals;
import caxecraft.domain.Vitals.startAt as startVitalsAt;
import caxecraft.domain.Vitals.step as stepVitals;

/**
	One committed character made from reusable simulation components.

	This record deliberately contains no input device, camera, sprite, dialogue,
	name, or player/NPC tag. Those are controller, presentation, and authored
	content concerns. The same body, aquatic state, capability profile, and vitals
	therefore work for Haxirio, an NPC, a companion, an enemy, or a test fixture.

	This is an immutable `typedef` record rather than a class because it is a
	committed snapshot: systems calculate a replacement, and `EntityStore` owns the
	one authoritative identity and lifetime. A mutable character object here would
	let systems change shared state out of tick order. Haxe.c lowers the admitted
	record to a direct C struct value with no separate object allocation.
**/
typedef Character = {
	final id:EntityId;
	final body:CharacterBody;
	final aquatic:AquaticState;
	final aquaticProfile:AquaticProfile;
	final vitals:VitalsState;
}

/** Build a live character from validated identity, placement, and profile. */
function start(id:EntityId, body:CharacterBody, aquaticProfile:AquaticProfile, health:Int):Character {
	return {
		id: id,
		body: body,
		aquatic: startAquatics(aquaticProfile),
		aquaticProfile: aquaticProfile,
		vitals: startVitalsAt(health)
	};
}

/**
	Create the invalid sentinel returned when a character lookup misses.

	It is an explicit failed-observation value, not a playable default or a slot
	inside the multi-character store. `EntityStore.put` rejects it, and callers
	can use `isValid` without receiving nullable or dynamically typed storage.
**/
function empty():Character {
	final emptyProfile = Aquatics.profile(1, 1, 0.0, 0.0, 0.0, 0.0, 0.0, 1, false, false);
	return {
		id: EntityId.invalid(),
		body: createBody(0.0, 0.0, 0.0),
		aquatic: startAquatics(emptyProfile),
		aquaticProfile: emptyProfile,
		vitals: startVitalsAt(0)
	};
}

/** True when this value can be committed as a live character. */
inline function isValid(character:Character):Bool
	return character.id.isValid();

/**
	Advance shared body, water, breath, and health rules by one exact tick.

	The damage policy is explicit because Creative mode intentionally moves and
	swims without advancing survival damage. Role names never enter this system.
**/
function step(cells:WorldView, original:Character, intent:CharacterIntent, damagePolicy:CharacterDamagePolicy):CharacterStep {
	if (vitalsAreDefeated(original.vitals)) {
		return {
			character: original,
			immersion: observeAquatics(cells, original.body),
			drowningDamage: 0
		};
	}

	final aquaticStep = stepAquatics(cells, original.body, original.aquatic, intent, original.aquaticProfile);
	var vitals = original.vitals;
	if (damagePolicy == CharacterDamagePolicy.Survival) {
		vitals = stepVitals(vitals);
		vitals = applyVitalsAttack(vitals, aquaticStep.drowningDamage > 0);
	}
	return {
		character: {
			id: original.id,
			body: aquaticStep.body,
			aquatic: aquaticStep.aquatic,
			aquaticProfile: original.aquaticProfile,
			vitals: vitals
		},
		immersion: aquaticStep.immersion,
		drowningDamage: aquaticStep.drowningDamage
	};
}

/** Advance one character against terrain and runtime-authored solid boxes. */
function stepWithCollisions(cells:WorldView, collisions:Array<DynamicCollisionBox>, original:Character, intent:CharacterIntent,
		damagePolicy:CharacterDamagePolicy, skyHeight:Int = 0):CharacterStep {
	if (vitalsAreDefeated(original.vitals)) {
		return {
			character: original,
			immersion: observeAquatics(cells, original.body),
			drowningDamage: 0
		};
	}

	final aquaticStep = stepAquaticsWithCollisions(cells, collisions, original.body, original.aquatic, intent, original.aquaticProfile, skyHeight);
	var vitals = original.vitals;
	if (damagePolicy == CharacterDamagePolicy.Survival) {
		vitals = stepVitals(vitals);
		vitals = applyVitalsAttack(vitals, aquaticStep.drowningDamage > 0);
	}
	return {
		character: {
			id: original.id,
			body: aquaticStep.body,
			aquatic: aquaticStep.aquatic,
			aquaticProfile: original.aquaticProfile,
			vitals: vitals
		},
		immersion: aquaticStep.immersion,
		drowningDamage: aquaticStep.drowningDamage
	};
}

/**
	Advance one flying character against terrain and runtime-authored solid boxes.

	This function does not ask whether flight is allowed. `GameSession` owns that
	answer and calls this only for a local player who flies. The damage policy still
	decides about health, so harm from other sources follows the usual rules.
**/
function flyWithCollisions(cells:WorldView, collisions:Array<DynamicCollisionBox>, original:Character, intent:CharacterIntent,
		damagePolicy:CharacterDamagePolicy, skyHeight:Int = 0):CharacterStep {
	if (vitalsAreDefeated(original.vitals)) {
		return {
			character: original,
			immersion: observeAquatics(cells, original.body),
			drowningDamage: 0
		};
	}

	final aquaticStep = flyAquaticsWithCollisions(cells, collisions, original.body, original.aquatic, intent, original.aquaticProfile, skyHeight);
	return {
		character: {
			id: original.id,
			body: aquaticStep.body,
			aquatic: aquaticStep.aquatic,
			aquaticProfile: original.aquaticProfile,
			vitals: damagePolicy == CharacterDamagePolicy.Survival ? stepVitals(original.vitals) : original.vitals
		},
		immersion: aquaticStep.immersion,
		drowningDamage: aquaticStep.drowningDamage
	};
}

/** Apply one shared attack decision without changing other components. */
function applyAttack(original:Character, attacked:Bool):Character {
	return withVitals(original, applyVitalsAttack(original.vitals, attacked));
}

/** Apply one already rate-limited damage amount without changing components. */
function applyDamage(original:Character, amount:Int):Character
	return withVitals(original, applyVitalsDamage(original.vitals, amount));

/** Replace the aquatic capability without granting back spent breath. */
function adoptProfile(original:Character, replacement:AquaticProfile):Character {
	return {
		id: original.id,
		body: original.body,
		aquatic: adoptAquaticProfile(original.aquatic, original.aquaticProfile, replacement),
		aquaticProfile: replacement,
		vitals: original.vitals
	};
}

/** Revive at a validated body placement while retaining the current profile. */
function reviveAt(original:Character, body:CharacterBody):Character {
	return {
		id: original.id,
		body: body,
		aquatic: startAquatics(original.aquaticProfile),
		aquaticProfile: original.aquaticProfile,
		vitals: reviveVitals(original.vitals)
	};
}

/**
	True when one committed tick really moved a character at the running speed.

	The run wish alone is not enough. A character who stands still, pushes straight
	into a wall, flies through the air, or touches water does not run. The answer uses the
	speed test of the movement. It is wrong for one tick when an object becomes solid
	inside a running character: that tick lifts the character out at the walking speed.

	This is a question about two snapshots and not a field of `Character`: the answer
	belongs to one tick, and a stored copy would have to be kept true by every system
	that replaces a character. A field would be the better home if several systems
	needed the answer later in the same tick.
**/
function ranOnDryGround(before:Character, intent:CharacterIntent, after:Character):Bool
	return !vitalsAreDefeated(before.vitals)
		&& before.aquatic.medium == AquaticMedium.Dry
		&& after.aquatic.medium == AquaticMedium.Dry
		&& usesRunSpeed(before.body, landInput(intent.moveX, intent.moveZ, intent.jump, intent.run))
		&& (after.body.velocityX != 0.0 || after.body.velocityZ != 0.0);

/** Replace only health/safe-time after another shared mechanic resolves it. */
function withVitals(original:Character, vitals:VitalsState):Character {
	return {
		id: original.id,
		body: original.body,
		aquatic: original.aquatic,
		aquaticProfile: original.aquaticProfile,
		vitals: vitals
	};
}
