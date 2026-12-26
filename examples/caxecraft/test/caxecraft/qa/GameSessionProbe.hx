package caxecraft.qa;

import caxecraft.gameplay.ItemDefinition;
import caxecraft.content.ActorIdentityPlanner.ActorIdentityPlanError;
import caxecraft.content.ActorIdentityPlanner.ActorIdentityPlanResult;
import caxecraft.content.ActorIdentityPlanner.actorEntityId;
import caxecraft.content.ActorIdentityPlanner.planActorIdentities;
import caxecraft.domain.AquaticEquipment;
import caxecraft.domain.Aquatics.input as aquaticInput;
import caxecraft.domain.CaxecraftTrace;
import caxecraft.domain.Character.start as startCharacter;
import caxecraft.domain.CharacterDamagePolicy;
import caxecraft.domain.CharacterPhysics.body as createBody;
import caxecraft.domain.EntityId;
import caxecraft.domain.GameSession;
import caxecraft.domain.World;
import caxecraft.domain.WorldRead.query as queryWorld;
import caxecraft.domain.BlockKind;
import caxecraft.scenario.ContentId;
import caxecraft.gameplay.Inventory;
import caxecraft.gameplay.MiningOutcome;
import caxecraft.gameplay.RecoveryDecision;
import caxecraft.scenario.ScenarioId;
import caxecraft.qa.FocusedContentFixture.holding;
import caxecraft.qa.FocusedContentFixture.standardAquaticProfile;
import caxecraft.qa.FocusedContentFixture.testItem;
import caxecraft.qa.FocusedContentFixture.tideweaveEquipment;
import caxecraft.qa.FlightChecks.checkFlight;

/**
	Executable specification for session ownership and gameplay operations.

	Eval and generated native C construct the same small typed session fixture.
	Real CAXEMAP-to-generation assembly has its own focused runtime-loader owner;
	keeping parsing out of this probe preserves its fast, narrow runtime closure.
	The assertions never borrow the world's or item table's backing storage.
**/
var observed:Int = 0;

/** Native trace value retained while the generated runtime owns managed data. */
var traceObserved:Int = 0;

function main():Void {
	#if c
	observed = selfCheck();
	traceObserved = trace();
	#else
	Sys.println(selfCheck());
	Sys.println(trace());
	#end
}

/** Return zero, or the stable number of the first broken assembly invariant. */
function selfCheck():Int {
	final identityFailure = checkActorIdentityPlanning();
	if (identityFailure != 0)
		return identityFailure;
	final sandFailure = checkSandMining();
	if (sandFailure != 0)
		return sandFailure;
	final jumpFailure = checkRunningJump();
	if (jumpFailure != 0)
		return jumpFailure;
	final flightFailure = checkFlight();
	if (flightFailure != 0)
		return flightFailure;

	final grass = testItem("grass", PlaceBlock, Grass);
	final berries = testItem("berries", ConsumeOneHeart, Air);
	final lantern = testItem("lantern", LightSource, Air);
	final loadedSession = new GameSession();
	if (loadedSession.writeTerrainRunDuringLoad(0, 0, World.VOLUME) != World.VOLUME)
		return 1;
	final editable = World.coord(16, 4, 16);
	if (!loadedSession.replaceTerrainDuringLoad(editable, Grass)
		|| !loadedSession.placeInitialWaterVolume(World.coord(1, 1, 1), 1, 1, 1)
		|| !loadedSession.activateAuthoredItemDuringLoad(0))
		return 2;
	final loadedPlayerId = EntityId.fromValidatedStorageCode(1);
	final loadedProfile = standardAquaticProfile();
	if (!loadedSession.bindLocalPlayer(startCharacter(loadedPlayerId, createBody(16.5, 5.0, 16.5), loadedProfile, 6))
		|| loadedSession.characterCount() != 1
		|| !loadedSession.hasLocalPlayer()
		|| loadedSession.readLocalPlayer().id.storageCode() != 1
		|| loadedSession.actorControllerSnapshots().length != 0)
		return 44;
	if (!loadedSession.authoredItemIsActive(0) || loadedSession.authoredItemIsActive(1))
		return 3;
	if (loadedSession.pendingWaterWork() <= 0 || loadedSession.worldStateHash() == 0)
		return 4;
	if (queryWorld(loadedSession.worldView(), editable) != Grass)
		return 15;
	final beforeFullInventory = loadedSession.worldStateHash();
	final fullInventory = holding(grass, grass.maximumStack);
	final rejectedMining = loadedSession.mineTerrain(editable, fullInventory, grass);
	if (loadedSession.playerChangedBlocks())
		return 156; // an untouched level counts as changed
	if (rejectedMining.outcome != MiningOutcome.InventoryFull
		|| loadedSession.worldStateHash() != beforeFullInventory
		|| queryWorld(loadedSession.worldView(), editable) != Grass)
		return 16;
	final mined = loadedSession.mineTerrain(editable, Inventory.empty(), grass);
	if (mined.outcome != MiningOutcome.Collected
		|| Inventory.countItem(mined.inventory, grass.id) != 1
		|| queryWorld(loadedSession.worldView(), editable) != Air)
		return 17;
	if (!loadedSession.playerChangedBlocks() || !changesCount(grass))
		return 157; // a dug, removed, or placed block was forgotten
	if (!loadedSession.placeTerrain(editable, Grass) || queryWorld(loadedSession.worldView(), editable) != Grass)
		return 18;
	if (loadedSession.removeTerrain(World.coord(16, 0, 16)))
		return 19;

	final beforeRejectedRun = loadedSession.worldStateHash();
	if (loadedSession.writeTerrainRunDuringLoad(World.VOLUME, 1, 1) != -1
		|| loadedSession.writeTerrainRunDuringLoad(0, 10, 1) != -1
		|| loadedSession.worldStateHash() != beforeRejectedRun)
		return 5;
	if (loadedSession.activateAuthoredItemDuringLoad(-1))
		return 6;

	final session = new GameSession();
	final unboundView = session.view();
	if (unboundView.valid || unboundView.localPlayer.id.isValid() || unboundView.completedTicks != 0)
		return 7;
	final recoveryInventory = holding(berries, 2);
	final rejectedRecovery = session.useSelectedRecovery(recoveryInventory);
	if (rejectedRecovery.resolved
		|| rejectedRecovery.character.id.isValid()
		|| Inventory.countAt(rejectedRecovery.inventory, 0) != 2
		|| session.authoredItemIsActive(0))
		return 20;
	final rejectedAttack = session.receiveLocalPlayerAttack();
	if (rejectedAttack.resolved || rejectedAttack.character.id.isValid())
		return 21;
	final pendingBeforeRejectedTick = session.pendingWaterWork();
	final missingPlayerTick = session.tick({
		intent: aquaticInput(0.0, 0.0, false, false),
		damagePolicy: CharacterDamagePolicy.Invulnerable,
		waterUpdateBudget: 0,
		inventory: Inventory.empty()
	});
	if (session.hasLocalPlayer()
		|| missingPlayerTick.committed
		|| missingPlayerTick.tickIndex != -1
		|| session.completedTickCount() != 0
		|| missingPlayerTick.water.processed != 0
		|| missingPlayerTick.water.remaining != pendingBeforeRejectedTick
		|| session.pendingWaterWork() != pendingBeforeRejectedTick)
		return 8;
	final localId = EntityId.fromValidatedStorageCode(11);
	final localProfile = standardAquaticProfile();
	if (!session.bindLocalPlayer(startCharacter(localId, createBody(8.5, 2.0, 8.5), localProfile, 4))
		|| !session.hasLocalPlayer()
		|| session.readLocalPlayer().id != localId)
		return 9;
	final boundView = session.view();
	if (!boundView.valid || boundView.localPlayer.id != localId || boundView.completedTicks != 0)
		return 10;
	final npcId = EntityId.fromValidatedStorageCode(12);
	final npcStart = startCharacter(npcId, createBody(10.5, 2.0, 8.5), localProfile, 4);
	if (!session.addCharacter(npcStart)
		|| session.addCharacter(npcStart)
		|| session.characterCount() != 2
		|| session.readCharacter(npcId).id != npcId)
		return 30;
	final localBeforeNpcStep = session.readLocalPlayer();
	final npcStep = session.stepCharacter(npcId, aquaticInput(-0.5, 0.0, false, false), CharacterDamagePolicy.Survival);
	if (!npcStep.resolved
		|| npcStep.character.id != npcId
		|| npcStep.character.body.x == npcStart.body.x
		|| session.readCharacter(npcId).body.x != npcStep.character.body.x
		|| session.readLocalPlayer().body.x != localBeforeNpcStep.body.x)
		return 31;
	final characterSnapshots = session.characterSnapshots();
	if (characterSnapshots.length != 2 || characterSnapshots[0].id != localId || characterSnapshots[1].id != npcId)
		return 32;
	characterSnapshots.push(npcStart);
	if (session.characterCount() != 2 || session.removeCharacter(localId) || !session.removeCharacter(npcId) || session.characterCount() != 1)
		return 33;
	if (!session.activateAuthoredItemDuringLoad(0))
		return 45;
	if (session.view().aquaticEquipment != null)
		return 51;
	final aquaticEquipment = session.collectAuthoredAquaticEquipment(0, tideweaveEquipment());
	if (!aquaticEquipment.resolved
		|| !aquaticEquipment.collected
		|| aquaticEquipment.character.id != localId
		|| aquaticEquipment.character.aquaticProfile.maximumBreathTicks != 1200
		|| session.authoredItemIsActive(0))
		return 22;
	final repeatedEquipment = session.collectAuthoredAquaticEquipment(0, {item: lantern.id, profile: localProfile});
	if (!repeatedEquipment.resolved
		|| repeatedEquipment.collected
		|| repeatedEquipment.character.aquaticProfile.maximumBreathTicks != 1200
		|| !wears(session, tideweaveEquipment())
		|| session.authoredItemIsActive(0))
		return 23;
	if (!session.activateAuthoredItemDuringLoad(0))
		return 46;
	final lanternPickup = session.collectAuthoredInventoryItem(0, Inventory.empty(), lantern, 1);
	if (!lanternPickup.resolved
		|| lanternPickup.collected != 1
		|| Inventory.countItem(lanternPickup.inventory, lantern.id) != 1
		|| session.authoredItemIsActive(0))
		return 47;
	if (!session.activateAuthoredItemDuringLoad(0))
		return 48;
	final fullLanternPickup = session.collectAuthoredInventoryItem(0, holding(lantern, lantern.maximumStack), lantern, 1);
	if (!fullLanternPickup.resolved
		|| fullLanternPickup.collected != 0
		|| Inventory.countItem(fullLanternPickup.inventory, lantern.id) != lantern.maximumStack
		|| !session.authoredItemIsActive(0))
		return 49;
	final invalidLanternPickup = session.collectAuthoredInventoryItem(-1, lanternPickup.inventory, lantern, 1);
	if (invalidLanternPickup.resolved
		|| invalidLanternPickup.collected != 0
		|| Inventory.countItem(invalidLanternPickup.inventory, lantern.id) != 1)
		return 50;
	final damaged = session.receiveLocalPlayerAttack();
	if (!damaged.resolved || damaged.character.vitals.health != 3 || damaged.character.vitals.safeTicks <= 0)
		return 24;
	final persistedDamage = session.tick({
		intent: aquaticInput(0.0, 0.0, false, false),
		damagePolicy: CharacterDamagePolicy.Survival,
		waterUpdateBudget: 0,
		inventory: Inventory.empty()
	});
	if (!persistedDamage.committed
		|| persistedDamage.tickIndex != 0
		|| persistedDamage.character.vitals.health != 3
		|| persistedDamage.character.vitals.safeTicks != damaged.character.vitals.safeTicks - 1
		|| persistedDamage.character.aquaticProfile.maximumBreathTicks != 1200)
		return 29;
	final recovered = session.useSelectedRecovery(recoveryInventory);
	if (!recovered.resolved
		|| recovered.decision != RecoveryDecision.UseBerries
		|| Inventory.countAt(recovered.inventory, 0) != 1
		|| recovered.character.vitals.health != 5
		|| session.readLocalPlayer().vitals.health != 5)
		return 25;
	final recoveredAgain = session.useSelectedRecovery(recovered.inventory);
	if (!recoveredAgain.resolved
		|| recoveredAgain.decision != RecoveryDecision.UseBerries
		|| Inventory.countAt(recoveredAgain.inventory, 0) != 0
		|| recoveredAgain.character.vitals.health != 6)
		return 26;
	final fullHealthRecovery = session.useSelectedRecovery(holding(berries, 1));
	if (!fullHealthRecovery.resolved
		|| fullHealthRecovery.decision != RecoveryDecision.HealthAlreadyFull
		|| Inventory.countAt(fullHealthRecovery.inventory, 0) != 1
		|| fullHealthRecovery.character.vitals.health != 6)
		return 27;
	final revived = session.reviveLocalPlayerAt(createBody(4.5, 2.0, 4.5));
	if (!revived.resolved
		|| revived.character.id != localId
		|| revived.character.body.x != 4.5
		|| revived.character.vitals.health != 6
		|| session.readLocalPlayer().body.x != 4.5
		|| !wears(session, tideweaveEquipment()))
		return 28;
	final firstTick = session.tick({
		intent: aquaticInput(0.0, 0.0, false, false),
		damagePolicy: CharacterDamagePolicy.Invulnerable,
		waterUpdateBudget: 0,
		inventory: Inventory.empty()
	});
	if (!firstTick.committed || firstTick.tickIndex != 1 || session.completedTickCount() != 2)
		return 12;
	final secondTick = session.tick({
		intent: aquaticInput(0.0, 0.0, false, false),
		damagePolicy: CharacterDamagePolicy.Invulnerable,
		waterUpdateBudget: 0,
		inventory: Inventory.empty()
	});
	if (!secondTick.committed || secondTick.tickIndex != 2 || session.completedTickCount() != 3)
		return 13;
	final committedView = session.view();
	if (!committedView.valid || committedView.localPlayer.id != localId || committedView.completedTicks != 3)
		return 14;
	return 0;
}

/**
	Prove in a real session that a run never makes a jump longer.

	The game moves its player through `GameSession`, which uses the collision path with
	authored solid objects. The jump tests in `AquaticsProbe` use the path without them,
	so a fault in only this path would stay hidden there.
**/
function checkRunningJump():Int {
	if (!isWalkedJump(jumpInSession(false, false, false)))
		return 60;
	if (!isWalkedJump(jumpInSession(true, true, true)))
		return 61;
	// The wish alone in the first tick, and the wish alone in the air.
	if (!isWalkedJump(jumpInSession(false, true, false)))
		return 62;
	if (!isWalkedJump(jumpInSession(false, false, true)))
		return 63;
	return 0;
}

/** Sixteen ticks at the walking speed; one running tick would add 0.08 block. */
private function isWalkedJump(length:Float):Bool
	return length > 3.1999 && length < 3.2001;

/** Return how far one jump goes; a run before it must first move at its own speed. */
private function jumpInSession(runBefore:Bool, runTakeOff:Bool, runInAir:Bool):Float {
	final session = new GameSession();
	if (session.writeTerrainRunDuringLoad(0, 0, World.VOLUME) != World.VOLUME)
		return -1.0;
	for (x in 2...26)
		if (!session.replaceTerrainDuringLoad(World.coord(x, 4, 16), Grass))
			return -1.0;
	if (!session.bindLocalPlayer(startCharacter(EntityId.fromValidatedStorageCode(1), createBody(4.5, 5.0, 16.5), standardAquaticProfile(), 6)))
		return -1.0;
	moveInSession(session, 0.0, false, false);
	final before = session.readLocalPlayer().body.x;
	moveInSession(session, 1.0, false, runBefore);
	final from = session.readLocalPlayer().body.x;
	final step = from - before;
	if (step < (runBefore ? 0.2799 : 0.1999) || step > (runBefore ? 0.2801 : 0.2001))
		return -2.0;
	moveInSession(session, 1.0, true, runTakeOff);
	var ticks = 1;
	while (!session.readLocalPlayer().body.grounded && ticks < 60) {
		moveInSession(session, 1.0, false, runInAir);
		ticks++;
	}
	return session.readLocalPlayer().body.x - from;
}

/** Commit one tick toward positive X. */
private function moveInSession(session:GameSession, moveX:Float, jump:Bool, run:Bool):Void {
	session.tick({
		intent: aquaticInput(moveX, 0.0, jump, false, run),
		damagePolicy: CharacterDamagePolicy.Invulnerable,
		waterUpdateBudget: 0,
		inventory: Inventory.empty()
	});
}

/** Each way in which a player changes a block counts alone, and loading and refused edits do not. */
private function changesCount(grass:ItemDefinition):Bool {
	final cell = World.coord(6, 3, 6);
	for (way in 0...3) {
		final session = new GameSession();
		if (session.writeTerrainRunDuringLoad(0, 0, World.VOLUME) != World.VOLUME
			|| (way != 2 && !session.replaceTerrainDuringLoad(cell, Grass))
			|| (way == 2 && session.removeTerrain(cell))
			|| session.playerChangedBlocks())
			return false;
		final changed = way == 0 ? session.mineTerrain(cell, Inventory.empty(), grass)
			.outcome == MiningOutcome.Collected : way == 1 ? session.removeTerrain(cell) : session.placeTerrain(cell, Grass);
		if (!changed || !session.playerChangedBlocks())
			return false;
	}
	return true;
}

/**
	Prove sand mining is lossless and not a scenery-only deletion shortcut.

	A full sand stack must leave the world untouched. Once space exists, one
	transaction removes one bank cell, schedules nearby water, and returns one
	typed block that can be selected, placed, and consumed again.
**/
function checkSandMining():Int {
	final sand = testItem("sand", PlaceBlock, Sand);
	final session = new GameSession();
	final bank = World.coord(6, 3, 6);
	if (session.writeTerrainRunDuringLoad(0, 0, World.VOLUME) != World.VOLUME || !session.replaceTerrainDuringLoad(bank, Sand))
		return 45;
	final before = session.worldStateHash();
	final full = holding(sand, sand.maximumStack);
	final rejected = session.mineTerrain(bank, full, sand);
	if (rejected.outcome != MiningOutcome.InventoryFull
		|| Inventory.countItem(rejected.inventory, sand.id) != sand.maximumStack
		|| session.worldStateHash() != before
		|| session.pendingWaterWork() != 0)
		return 46;
	final mined = session.mineTerrain(bank, Inventory.empty(), sand);
	if (mined.outcome != MiningOutcome.Collected
		|| Inventory.countItem(mined.inventory, sand.id) != 1
		|| queryWorld(session.worldView(), bank) != Air
		|| session.pendingWaterWork() <= 0)
		return 47;
	if (!session.placeTerrain(bank, Sand) || queryWorld(session.worldView(), bank) != Sand)
		return 48;
	final consumed = Inventory.consumeSelected(mined.inventory);
	return Inventory.countItem(consumed, sand.id) == 0 ? 0 : 49;
}

/**
	Prove authored actor IDs stay stable and fail closed before session mutation.

	The two `actor.a…` values below are valid CAXEMAP identifiers and an actual
	collision for the production FNV-1a mapping. Keeping that pair here exercises
	the real algorithm; the test does not gain a privileged hash override.
**/
function checkActorIdentityPlanning():Int {
	final nia = new ScenarioId("guide.nia");
	final mossling = new ScenarioId("enemy.mossling");
	final ivvy = new ScenarioId("companion.ivvy");
	final niaId = actorEntityId(nia);
	final mosslingId = actorEntityId(mossling);
	if (!niaId.isValid() || !mosslingId.isValid() || niaId == mosslingId)
		return 34;

	final first = switch planActorIdentities([nia, mossling]) {
		case Planned(bindings): bindings;
		case Rejected(_): return 35;
	};
	final reordered = switch planActorIdentities([mossling, nia]) {
		case Planned(bindings): bindings;
		case Rejected(_): return 36;
	};
	final extended = switch planActorIdentities([ivvy, nia, mossling]) {
		case Planned(bindings): bindings;
		case Rejected(_): return 37;
	};
	if (first.length != 2
		|| first[0].authoredId.text() != "guide.nia"
		|| first[0].entityId != niaId
		|| first[1].authoredId.text() != "enemy.mossling"
		|| first[1].entityId != mosslingId)
		return 38;
	if (reordered[0].entityId != mosslingId || reordered[1].entityId != niaId || extended[1].entityId != niaId || extended[2].entityId != mosslingId)
		return 39;

	switch planActorIdentities([]) {
		case Planned(bindings) if (bindings.length == 0):
		case _:
			return 40;
	}
	switch planActorIdentities([nia, nia]) {
		case Rejected(DuplicateAuthoredId(id)) if (id.text() == "guide.nia"):
		case _:
			return 41;
	}

	final collisionLeft = new ScenarioId("actor.abn8u2c");
	final collisionRight = new ScenarioId("actor.aowprp4");
	switch planActorIdentities([collisionLeft, collisionRight]) {
		case Rejected(StorageCodeCollision(firstId, secondId, storageCode))
			if (firstId.text() == "actor.abn8u2c" && secondId.text() == "actor.aowprp4" && storageCode == 2001336683):
		case _:
			return 42;
	}

	final tooMany:Array<ScenarioId> = [];
	for (index in 0...caxecraft.domain.EntityStore.MAX_CHARACTERS + 1)
		tooMany.push(new ScenarioId('actor.a$index'));
	switch planActorIdentities(tooMany) {
		case Rejected(CharacterCapacityExceeded(count, maximum))
			if (count == caxecraft.domain.EntityStore.MAX_CHARACTERS + 1 && maximum == caxecraft.domain.EntityStore.MAX_CHARACTERS):
		case _:
			return 43;
	}
	return 0;
}

/** True when the shown item and the real ability both belong to one suit. */
private function wears(session:GameSession, expected:AquaticEquipment):Bool {
	final view = session.view();
	final worn = view.aquaticEquipment;
	return worn != null
		&& worn.item.text() == expected.item.text()
		&& view.localPlayer.aquaticProfile.maximumBreathTicks == expected.profile.maximumBreathTicks;
}

/** Stable cross-target summary of the assembled candidate's owned state. */
function trace():Int {
	final session = new GameSession();
	if (session.writeTerrainRunDuringLoad(0, 0, World.VOLUME) != World.VOLUME
		|| !session.replaceTerrainDuringLoad(World.coord(2, 2, 2), Grass)
		|| !session.placeInitialWaterVolume(World.coord(1, 1, 1), 1, 1, 1)
		|| !session.activateAuthoredItemDuringLoad(0))
		return -1;
	final playerId = EntityId.fromValidatedStorageCode(1);
	final profile = standardAquaticProfile();
	if (!session.bindLocalPlayer(startCharacter(playerId, createBody(2.5, 3.0, 2.5), profile, 6)))
		return -1;
	var hash = CaxecraftTrace.mix(session.worldStateHash(), 5);
	hash = CaxecraftTrace.mix(hash, session.pendingWaterWork());
	hash = CaxecraftTrace.mix(hash, session.authoredItemIsActive(0) ? 1 : 0);
	hash = CaxecraftTrace.mix(hash, session.actorControllerSnapshots().length);
	return CaxecraftTrace.mix(hash, session.characterCount());
}
