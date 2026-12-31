package caxecraft.qa;

import caxecraft.app.ActivePlayableLevel;
import caxecraft.app.PickupTarget.aimedPickup;
import caxecraft.gameplay.ItemDrop.collectAimed;
import caxecraft.app.PickupTarget.PickupTarget;
import caxecraft.app.ActivePlayableLevel.PlayableLevelCreationResult;
import caxecraft.app.EnemyRoster.EnemyAlert;
import caxecraft.app.EnemyRoster.EnemyObservation;
import caxecraft.app.EnemyRoster.alertEnemy;
import caxecraft.app.EnemyRoster.enemyAlertText;
import caxecraft.app.EnemyRoster.anyEnemyStanding;
import caxecraft.app.EnemyRoster.enemyCharacters;
import caxecraft.app.EnemyRoster.observeEnemies;
import caxecraft.app.EditorTestPlayRuntime;
import caxecraft.app.EditorTestPlayRuntime.EditorTestPlayError;
import caxecraft.app.EditorTestPlayRuntime.EditorTestPlayStartResult;
import caxecraft.content.ActiveContent;
import caxecraft.content.ActorContentResolver.ActorContentResolution;
import caxecraft.content.ActiveContent.ContentPublicationResult;
import caxecraft.content.ContentPackageModel.ContentPackageOpenResult;
import caxecraft.content.ContentPackageModel.ContentPackageReadResult;
import caxecraft.content.ContentPackageStore;
import caxecraft.content.ContentGenerationSequence;
import caxecraft.content.LoadedContentGeneration.ContentGenerationBuildError;
import caxecraft.content.LoadedContentGeneration.ContentGenerationBuildFault;
import caxecraft.content.LoadedContentGeneration.ContentGenerationId;
import caxecraft.content.LoadedContentGeneration.LoadedContentGenerationTrace;
import caxecraft.content.ResolvedLevelPlan.LevelPlayerOptions;
import caxecraft.content.RuntimeContentPack;
import caxecraft.content.RuntimeContentPack.RuntimeContentPackResult;
import caxecraft.content.RuntimeContentPack.RuntimeContentRegistry;
import caxecraft.content.RuntimeLevelLoader.RuntimeLevelAuthority;
import caxecraft.content.RuntimeLevelLoader.RuntimeLevelAuthoredTrace;
import caxecraft.content.RuntimeLevelLoader.RuntimeLevelEditableSourceClaim;
import caxecraft.content.RuntimeLevelLoader.RuntimeLevelLoadResult;
import caxecraft.content.RuntimeLevelLoader.RuntimeLevelSource;
import caxecraft.content.RuntimeLevelLoader.loadRuntimeLevel;
import caxecraft.content.RuntimeLevelLoader.loadRuntimeLevelWithFault;
import caxecraft.domain.ActorControllerPhase;
import caxecraft.domain.ActorControllerProfile;
import caxecraft.domain.Aquatics.input as aquaticInput;
import caxecraft.domain.BlockKind;
import caxecraft.domain.CaxecraftTrace;
import caxecraft.domain.CharacterDamagePolicy;
import caxecraft.domain.GameSession.CharacterDamageCause;
import caxecraft.domain.CharacterPhysics.body as createBody;
import caxecraft.domain.EntityId;
import caxecraft.domain.Vitals.MAX_HEALTH;
import caxecraft.domain.Vitals.applyDamage;
import caxecraft.domain.World;
import caxecraft.domain.WorldRead.query as queryWorld;
import caxecraft.gameplay.ItemDrop.anyInRange as anyItemDropInRange;
import caxecraft.gameplay.ItemDrop.fromDefeatedCharacter as itemDropFromDefeatedCharacter;
import caxecraft.gameplay.ItemDrop.withDrop as withItemDrop;
import caxecraft.gameplay.ItemDropState;
import caxecraft.gameplay.Inventory;
import caxecraft.gameplay.ItemDefinition;
import caxecraft.gameplay.ItemUse;
import caxecraft.gameplay.StarterKit.starterInventory;
import caxecraft.gameplay.SwordCombat.SwordStrike;
import caxecraft.gameplay.SwordCombat.decideAmong as decideSwordStrike;
import caxecraft.gameplay.SwordCombat.start as startSwordCombat;
import caxecraft.gameplay.SwordCombatDecision;
import caxecraft.qa.FocusedContentFixture.FocusedContentRegistry;
import caxecraft.qa.FocusedContentFixture.standardAquaticProfile;
import caxecraft.qa.FocusedContentFixture.testItem;
import caxecraft.qa.FocusedContentFixture.tideweaveEquipment;
import caxecraft.scenario.LocaleId;
import caxecraft.scenario.MessageId;
import caxecraft.scenario.ScenarioId;
import caxecraft.scenario.ContentId;
import caxecraft.scenario.CaxeFlow.FlowEvent;
import caxecraft.scenario.CaxeFlowEventRegistry.flowEventOccurrence;
import caxecraft.scenario.CaxeFlowRuntime.FlowPresentationEvent;
import caxecraft.scenario.CaxeFlowRuntime.FlowTickResult;
import caxecraft.scenario.CaxeFlowRuntime.FlowTraceEntry;
import haxe.io.Bytes;

/**
 * Proves that staged CAXEMAP bytes can become the native playable generation.
 *
 * The probe reads the checked-in map once through `ContentPackageStore`, then
 * sends those exact bytes through both the in-memory and native-file loading
 * authorities. Both requests must produce the same story, construction,
 * actor-mechanics, landmark, and session evidence before publication. This
 * keeps the product map runtime-authored: changing map data does not require a
 * matching Haxe byte-array fixture or a product rebuild. The smaller codec
 * probe separately retains a manually reviewed parser fixture.
 *
 * Malformed input, missing input, and a late injected construction failure
 * must leave the active generation unchanged.
 */
/** Complete Haxe-authored assertion result observed by the native harness. */
var observed:Int = 0;

/** Diagnostic fingerprint of the exact authored bytes read from the package. */
var traceInputHash:Int = 0;

/** Exact byte length reported by the native package receipt. */
var traceByteLength:Int = 0;

/** Final native generation identity after one successful publication. */
var traceGenerationId:Int = 0;

/** Deterministic state of the session built from the staged map bytes. */
var traceWorldState:Int = 0;

/** Folded dialogue, objective, and CaxeFlow source evidence. */
var traceAuthored:Int = 0;

/** Folded Nia and Mossling mechanics loaded through the shipped content pack. */
var traceActorMechanics:Int = 0;

/** Explicit byte source selected for the published generation. */
var traceAuthority:Int = 0;

/** Run the complete source-to-publication specification on Eval and native C. */
function main():Void {
	final status = selfCheck();
	#if c
	observed = status;
	#else
	Sys.println(status);
	Sys.println(traceInputHash);
	Sys.println(traceByteLength);
	Sys.println(traceGenerationId);
	Sys.println(traceWorldState);
	Sys.println(traceAuthored);
	Sys.println(traceActorMechanics);
	Sys.println(traceAuthority);
	// A printed number alone looks like a pass to a script or a person in a hurry.
	if (status != 0)
		Sys.exit(1);
	#end
}

/** Return zero, or the stable number of the first broken loading invariant. */
function selfCheck():Int {
	final registry = new FocusedContentRegistry();
	final bread:Null<ItemDefinition> = registry.itemDefinition(new ContentId("caxecraft:bread"));
	if (bread == null)
		return 200;
	final options:LevelPlayerOptions = {
		entityId: EntityId.fromValidatedStorageCode(1),
		initialHealth: MAX_HEALTH,
		aquaticProfile: standardAquaticProfile()
	};
	final store = switch ContentPackageStore.open(".", "caxecraft-source", ContentPackageStore.MAXIMUM_PACKAGE_BYTES) {
		case PackageStoreOpened(value): value;
		case PackageStoreRejected(_): return 1;
	};
	if (!spatialFlowCheck(store, registry, options))
		return 141;
	final enemyRosterStatus = playableEnemyRosterCheck(store, registry, options);
	if (enemyRosterStatus != 0)
		return enemyRosterStatus;
	final unseenSpeakerStatus = unseenSpeakerCheck(store, registry, options);
	if (unseenSpeakerStatus != 0)
		return unseenSpeakerStatus;
	final presentationPath = "test/fixtures/caxemap/runtime-presentation.caxemap";
	final presentationCandidate = switch loadRuntimeLevel(NativePackageFile(store, presentationPath), ContentGenerationId.fromSequence(99), registry,
		registry, options) {
		case RuntimeLevelReady(candidate): candidate;
		case RuntimeLevelRejected(RuntimeLevelSourceRejected(_)): return 101;
		case RuntimeLevelRejected(RuntimeLevelScenarioRejected(_)): return 103;
		case RuntimeLevelRejected(RuntimeLevelPlanRejected(_)): return 104;
		case RuntimeLevelRejected(RuntimeLevelGenerationRejected(_)): return 105;
	};
	final presentation = presentationCandidate.presentation();
	final english = new LocaleId("en");
	final spanish = new LocaleId("es-mx");
	final fallback = new LocaleId("fr");
	if (presentation.scenarioTitle(english) != "Runtime presentation probe"
		|| presentation.scenarioTitle(spanish) != "Prueba de presentacion en ejecucion"
		|| presentation.scenarioTitle(fallback) != "Runtime presentation probe"
		|| presentation.message(new MessageId("objective.title"), english) != "Reach the test marker"
		|| presentation.message(new MessageId("objective.title"), spanish) != "Llega al marcador de prueba"
		|| presentation.message(new MessageId("objective.title"), fallback) != "Reach the test marker"
		|| presentation.message(new MessageId("missing.message"), english) != ""
		|| presentation.adventureTagline(english) != "A runtime-authored adventure"
		|| presentation.adventureTagline(spanish) != "Una aventura creada en tiempo de ejecucion"
		|| presentation.adventureTagline(fallback) != "A runtime-authored adventure"
		|| presentation.initialObjectiveTitle(english) != "Reach the test marker"
		|| presentation.initialObjectiveTitle(spanish) != "Llega al marcador de prueba"
		|| presentation.initialObjectiveBody(english) != "Cross the test bridge."
		|| presentation.initialObjectiveBody(spanish) != "Cruza el puente de prueba."
		|| presentation.speakerName(new ScenarioId("guide.nia"), english) != "Test Guide"
		|| presentation.speakerName(new ScenarioId("guide.nia"), spanish) != "Guia de prueba"
		|| presentation.speakerName(new ScenarioId("guide.nia"), fallback) != "Test Guide"
		|| presentation.speakerName(new ScenarioId("guide.missing"), english) != ""
		|| presentation.dialogueLine(new ScenarioId("dialogue.guide"), 0, english) != "Synthetic engine fixture"
		|| presentation.journalTitle(new ScenarioId("journal.fixture"), english) != "Runtime journal clue"
		|| presentation.journalTitle(new ScenarioId("journal.fixture"), spanish) != "Pista del diario en ejecucion"
		|| presentation.journalBody(new ScenarioId("journal.fixture"), english) != "Keep the clue available after dialogue closes."
		|| presentation.journalTitle(new ScenarioId("journal.missing"), english) != ""
		|| presentation.journalBody(new ScenarioId("journal.missing"), english) != ""
		|| presentation.dialogueLine(new ScenarioId("dialogue.missing"), 0, english) != ""
		|| presentation.dialogueLine(new ScenarioId("dialogue.guide"), 1, english) != "")
		return 102;
	final flowSession = presentationCandidate.generation().session();
	final flowActors = presentationCandidate.generation().actorBindings();
	var guideEntity = EntityId.invalid();
	var enemyEntity = EntityId.invalid();
	for (binding in flowActors) {
		if (binding.contentId.text() == "caxecraft:nia")
			guideEntity = binding.entityId;
		else if (binding.contentId.text() == "caxecraft:mossling")
			enemyEntity = binding.entityId;
	}
	final initialFlowTick = flowSession.tick({
		intent: aquaticInput(0.0, 0.0, false, false),
		damagePolicy: CharacterDamagePolicy.Invulnerable,
		waterUpdateBudget: 0,
		inventory: Inventory.empty()
	});
	if (!initialFlowTick.committed
		|| initialFlowTick.flow == null
		|| initialFlowTick.flow.firedRules.length != 1
		|| initialFlowTick.flow.firedRules[0].text() != "rule.fixture-zone-enter"
		|| initialFlowTick.flow.diagnostics.length != 0
		|| initialFlowTick.flow.activeObjective == null
		|| initialFlowTick.flow.activeObjective.text() != "objective.marker")
		return 111;
	final editedCell = World.coord(10, 1, 10);
	if (!flowSession.placeTerrain(editedCell, BlockKind.Grass, new ContentId("caxecraft:grass-block")))
		return 128;
	final placementFlow = idleFlowTick(flowSession);
	if (placementFlow == null
		|| !sameText(observedActors(placementFlow, "block-changed"), ["player.start"])
		|| !sameText(observedActors(placementFlow, "use-item"), ["player.start"]))
		return 129;
	if (!flowSession.removeTerrain(editedCell))
		return 130;
	final removalFlow = idleFlowTick(flowSession);
	if (removalFlow == null || !sameText(observedActors(removalFlow, "block-changed"), ["player.start"]))
		return 131;
	if (flowActors.length != 2
		|| !guideEntity.isValid()
		|| !enemyEntity.isValid()
		|| !flowSession.interactWithActor(guideEntity))
		return 106;
	final flowTick = flowSession.tick({
		intent: aquaticInput(0.0, 0.0, false, false),
		damagePolicy: CharacterDamagePolicy.Invulnerable,
		waterUpdateBudget: 0,
		inventory: Inventory.empty()
	});
	if (!flowTick.committed || flowTick.flow == null)
		return 107;
	final flow = flowTick.flow;
	if (flow.firedRules.length != 1
		|| flow.firedRules[0].text() != "rule.fixture-advance"
		|| flow.presentation.length != 3
		|| flow.diagnostics.length != 0
		|| flow.activeObjective == null
		|| flow.activeObjective.text() != "objective.next")
		return 108;
	switch flow.presentation[0] {
		case FlowPresentationEvent.JournalAdded(id) if (id.text() == "journal.fixture"):
		case _:
			return 109;
	}
	switch flow.presentation[1] {
		case FlowPresentationEvent.ObjectiveChanged(id, Complete) if (id.text() == "objective.marker"):
		case _:
			return 110;
	}
	switch flow.presentation[2] {
		case FlowPresentationEvent.ObjectiveChanged(id, Active) if (id.text() == "objective.next"):
		case _:
			return 112;
	}
	final statefulBindings = presentationCandidate.generation().statefulObjectBindings();
	if (statefulBindings.length != 1
		|| statefulBindings[0].authoredId.text() != "object.glyph-control"
		|| statefulBindings[0].contentId.text() != "caxecraft:glyph-control"
		|| statefulBindings[0].interactionRadiusMilli != 2500
		|| statefulBindings[0].bounds.widthMilli != 1000
		|| statefulBindings[0].bounds.heightMilli != 1000
		|| statefulBindings[0].bounds.depthMilli != 1000
		|| statefulBindings[0].states.length != 2
		|| flowSession.activeStatefulCollisionCount() != 1
		|| !flowSession.statefulObjectInteractionAvailable(statefulBindings[0].authoredId))
		return 119;
	final gateApproach = flowSession.tick({
		intent: aquaticInput(1.0, 0.0, false, false),
		damagePolicy: CharacterDamagePolicy.Invulnerable,
		waterUpdateBudget: 0,
		inventory: Inventory.empty()
	});
	final gateBlocked = flowSession.tick({
		intent: aquaticInput(1.0, 0.0, false, false),
		damagePolicy: CharacterDamagePolicy.Invulnerable,
		waterUpdateBudget: 0,
		inventory: Inventory.empty()
	});
	if (!gateApproach.committed
		|| !gateBlocked.committed
		|| gateApproach.character.body.x <= 1.5
		|| gateBlocked.character.body.x != gateApproach.character.body.x)
		return 122;
	if (!flowSession.interactWithStatefulObject(statefulBindings[0].authoredId))
		return 119;
	final statefulTick = flowSession.tick({
		intent: aquaticInput(0.0, 0.0, false, false),
		damagePolicy: CharacterDamagePolicy.Invulnerable,
		waterUpdateBudget: 0,
		inventory: Inventory.empty()
	});
	if (!statefulTick.committed
		|| statefulTick.flow == null
		|| statefulTick.flow.firedRules.length != 1
		|| statefulTick.flow.firedRules[0].text() != "rule.fixture-glyph"
		|| statefulTick.flow.presentation.length != 1
		|| flowSession.activeStatefulCollisionCount() != 0
		|| flowSession.statefulObjectState(statefulBindings[0].authoredId) == null
		|| flowSession.statefulObjectState(statefulBindings[0].authoredId).text() != "caxecraft:idle")
		return 120;
	switch statefulTick.flow.presentation[0] {
		case FlowPresentationEvent.ObjectStateChanged(id, state) if (id.text() == "object.glyph-control" && state.text() == "caxecraft:idle"):
		case _:
			return 121;
	}
	final gatePassed = flowSession.tick({
		intent: aquaticInput(1.0, 0.0, false, false),
		damagePolicy: CharacterDamagePolicy.Invulnerable,
		waterUpdateBudget: 0,
		inventory: Inventory.empty()
	});
	if (!gatePassed.committed || gatePassed.character.body.x <= gateBlocked.character.body.x)
		return 123;
	var leaveRuleCount = 0;
	var zoneExitTicks = 0;
	while (zoneExitTicks < 20) {
		final zoneExit = flowSession.tick({
			intent: aquaticInput(1.0, 0.0, false, false),
			damagePolicy: CharacterDamagePolicy.Invulnerable,
			waterUpdateBudget: 0,
			inventory: Inventory.empty()
		});
		if (!zoneExit.committed || zoneExit.flow == null || zoneExit.flow.diagnostics.length != 0)
			return 124;
		for (ruleId in zoneExit.flow.firedRules)
			if (ruleId.text() == "rule.fixture-zone-leave")
				leaveRuleCount++;
		zoneExitTicks++;
	}
	if (leaveRuleCount != 1)
		return 125;
	final collected = flowSession.collectAuthoredInventoryItem(0, Inventory.empty(), bread, 2);
	if (!collected.resolved
		|| collected.collected != 2
		|| Inventory.countItem(collected.inventory, bread.id) != 2
		|| flowSession.authoredItemIsActive(0))
		return 112;
	final collectionTick = flowSession.tick({
		intent: aquaticInput(0.0, 0.0, false, false),
		damagePolicy: CharacterDamagePolicy.Invulnerable,
		waterUpdateBudget: 0,
		inventory: Inventory.empty()
	});
	if (!collectionTick.committed
		|| collectionTick.flow == null
		|| collectionTick.flow.firedRules.length != 1
		|| collectionTick.flow.firedRules[0].text() != "rule.fixture-collect"
		|| collectionTick.flow.activeObjective == null
		|| collectionTick.flow.activeObjective.text() != "objective.collected")
		return 113;
	if (!flowSession.activateAuthoredItemDuringLoad(0))
		return 114;
	final fullInventory = Inventory.fromStacks(0, [{item: bread, quantity: bread.maximumStack}]);
	final rejectedCollection = flowSession.collectAuthoredInventoryItem(0, fullInventory, bread, 2);
	if (!rejectedCollection.resolved || rejectedCollection.collected != 0 || !flowSession.authoredItemIsActive(0))
		return 115;
	final rejectedCollectionTick = flowSession.tick({
		intent: aquaticInput(0.0, 0.0, false, false),
		damagePolicy: CharacterDamagePolicy.Invulnerable,
		waterUpdateBudget: 0,
		inventory: Inventory.empty()
	});
	if (!rejectedCollectionTick.committed || rejectedCollectionTick.flow == null || rejectedCollectionTick.flow.firedRules.length != 0)
		return 116;
	final equipped = flowSession.collectAuthoredAquaticEquipment(1, tideweaveEquipment());
	if (!equipped.resolved || !equipped.collected || equipped.character.aquaticProfile.maximumBreathTicks != 1200)
		return 117;
	final equipmentTick = flowSession.tick({
		intent: aquaticInput(0.0, 0.0, false, false),
		damagePolicy: CharacterDamagePolicy.Invulnerable,
		waterUpdateBudget: 0,
		inventory: Inventory.empty()
	});
	if (!equipmentTick.committed
		|| equipmentTick.flow == null
		|| equipmentTick.flow.firedRules.length != 1
		|| equipmentTick.flow.firedRules[0].text() != "rule.fixture-equip"
		|| equipmentTick.flow.activeObjective == null
		|| equipmentTick.flow.activeObjective.text() != "objective.equipped")
		return 118;
	final swordCause = CharacterDamageCause.LocalPlayerItem(new ContentId("caxecraft:copper-sword"));
	if (!flowSession.damageCharacter({target: enemyEntity, amount: 1, cause: swordCause}).resolved
		|| !flowSession.damageCharacter({target: enemyEntity, amount: 1, cause: swordCause}).resolved
		|| !flowSession.damageCharacter({target: enemyEntity, amount: 1, cause: swordCause}).defeated)
		return 126;
	final defeatTick = flowSession.tick({
		intent: aquaticInput(0.0, 0.0, false, false),
		damagePolicy: CharacterDamagePolicy.Invulnerable,
		waterUpdateBudget: 0,
		inventory: Inventory.empty()
	});
	if (!defeatTick.committed
		|| defeatTick.flow == null
		|| defeatTick.flow.firedRules.length != 1
		|| defeatTick.flow.firedRules[0].text() != "rule.fixture-defeat"
		|| defeatTick.flow.activeObjective == null
		|| defeatTick.flow.activeObjective.text() != "objective.defeated"
		|| !sameText(observedActors(defeatTick.flow, "use-item"), ["player.start", "player.start", "player.start"])
		|| !sameText(observedActors(defeatTick.flow, "entity-defeated"), ["player.start"]))
		return 127;
	final logicalPath = "scenarios/first-playable/map.caxemap";
	final checkedIn = switch store.read(logicalPath) {
		case PackageBytesRead(value): value;
		case PackageBytesRejected(_): return 2;
	};
	// The shipped level uses the shipped content pack, as in the game. A copy of
	// its facts in this test could be wrong without any failure.
	final shipped = switch store.read("packs/caxecraft/base/content.json") {
		case PackageBytesRead(value): switch RuntimeContentPack.decode(value.bytes) {
				case RuntimeContentPackReady(registry): registry;
				case RuntimeContentPackRejected(_): return 5;
			}
		case PackageBytesRejected(_): return 5;
	};
	final embedded = switch loadRuntimeLevel(InMemoryBytes(checkedIn.bytes, "checked-in-first-playable", logicalPath), ContentGenerationId.fromSequence(1),
		shipped, shipped, options) {
		case RuntimeLevelReady(candidate): candidate;
		case RuntimeLevelRejected(_): return 3;
	};
	final embeddedReceipt = embedded.receipt();
	if (embeddedReceipt.authority != InMemorySource
		|| embeddedReceipt.logicalPath != logicalPath
		|| embeddedReceipt.rootLabel != "checked-in-first-playable"
		|| embeddedReceipt.byteLength <= 0
		|| embeddedReceipt.byteLength != checkedIn.bytes.length
		|| embeddedReceipt.readAttempts != 1)
		return 4;
	if (enemyAlertText(embedded.presentation(), Approaching, english) == ""
		|| enemyAlertText(embedded.presentation(), Calm, english) != "")
		return 170;
	final embeddedFacts = embedded.authoredTrace();
	if (!expectedResolvedLevel(embedded, shipped))
		return 6;
	final generationSequence = new ContentGenerationSequence();
	if (generationSequence.allocate().value() != 1)
		return 141;
	final editorTestPlay = new EditorTestPlayRuntime(registry, registry, generationSequence);
	switch editorTestPlay.start({
		canonical: Bytes.ofString("CAXEMAP 1\nend-map\n"),
		playerOptions: options
	}) {
		case EditorTestPlayRejected(_):
		case EditorTestPlayStarted:
			return 128;
	};
	if (editorTestPlay.level() != null || editorTestPlay.stop())
		return 129;
	final editableSource = switch presentationCandidate.claimEditableSource() {
		case EditableSourceClaimed(source): source;
		case EditableSourceAlreadyClaimed: return 140;
	};
	switch presentationCandidate.claimEditableSource() {
		case EditableSourceAlreadyClaimed:
		case EditableSourceClaimed(_):
			return 140;
	}
	final editorTestPlayBytes = editableSource.bytes;
	// A player-made level needs no water, so a dry level must start and stop too.
	switch editorTestPlay.start({canonical: withoutFluidRecord(editorTestPlayBytes), playerOptions: options}) {
		case EditorTestPlayStarted:
		case EditorTestPlayRejected(_):
			return 138;
	};
	if (editorTestPlay.level() == null || !editorTestPlay.stop() || editorTestPlay.level() != null)
		return 139;
	// The game draws one liquid picture per level. Two different ones are refused
	// before the test starts; a separate sequence keeps the generation facts below.
	final twoLiquids = new EditorTestPlayRuntime(registry, registry, new ContentGenerationSequence());
	switch twoLiquids.start({canonical: withSecondFluid(editorTestPlayBytes), playerOptions: options}) {
		case EditorTestPlayRejected(EditorTestPlayPresentationRejected(FluidPresentationAmbiguous(6, 5))):
		case EditorTestPlayRejected(_) | EditorTestPlayStarted:
			return 146;
	};
	if (twoLiquids.level() != null || twoLiquids.stop())
		return 147;
	switch editorTestPlay.start({canonical: editorTestPlayBytes, playerOptions: options}) {
		case EditorTestPlayStarted:
		case EditorTestPlayRejected(_):
			return 130;
	};
	final firstEditorRun = editorTestPlay.level();
	if (firstEditorRun == null || firstEditorRun.generationId().value() != 4)
		return 131;
	final editorRunItemsBefore = firstEditorRun.semanticTrace().activeItems;
	// Both placements start underfoot. Looking down selects the first one.
	final testSession = firstEditorRun.session();
	final testLevel = firstEditorRun.level();
	final eyes = testSession.readLocalPlayer().body;
	final down = testSession.playerCamera(FirstPerson, eyes, 0, -1, 0);
	final ahead = testSession.playerCamera(FirstPerson, eyes, 0, 0, 1);
	final behind = testSession.playerCamera(FirstPerson, eyes, 0, 0, -1);
	final loose:ItemDropState = {
		item: bread,
		x: eyes.x,
		y: ahead.interactionOriginY - 0.18,
		z: eyes.z + 2.5,
		amount: 2,
		gift: false,
		active: true
	};
	final far:ItemDropState = {
		item: bread,
		x: eyes.x,
		y: loose.y,
		z: eyes.z + 5,
		amount: 1,
		gift: true,
		active: true
	};
	if (!aimedPickup(testSession, testLevel, [], down).match(PlacedItem(0))
		|| !aimedPickup(testSession, testLevel, [far, loose], ahead).match(LooseItem(1))
		|| !aimedPickup(testSession, testLevel, [far], ahead).match(NoPickup)
		|| !aimedPickup(testSession, testLevel, [loose], behind).match(NoPickup))
		return 231;
	final taken = collectAimed([far, loose], Inventory.empty(), 1);
	if (taken.collected != loose.amount || taken.remaining.length != 1 || !taken.remaining[0].gift || taken.remaining[0].amount != far.amount)
		return 234;
	final refused = collectAimed([far, loose], fullInventory, 1);
	if (refused.collected != 0 || refused.remaining.length != 2 || refused.remaining[1].amount != loose.amount)
		return 235;
	final obstruction = World.coord(Std.int(eyes.x), Std.int(ahead.interactionOriginY), Std.int(eyes.z) + 1);
	if (!testSession.placeTerrain(obstruction, BlockKind.Stone)
		|| !aimedPickup(testSession, testLevel, [loose], ahead).match(NoPickup)
		|| !testSession.removeTerrain(obstruction))
		return 232;
	final editorRunPickup = firstEditorRun.session().collectAuthoredInventoryItem(0, Inventory.empty(), bread, 2);
	if (!aimedPickup(testSession, testLevel, [], down).match(PlacedItem(1)))
		return 233;
	if (!editorRunPickup.resolved
		|| editorRunPickup.collected != 2
		|| firstEditorRun.semanticTrace().activeItems != editorRunItemsBefore - 1)
		return 132;
	if (!editorTestPlay.stop() || editorTestPlay.level() != null)
		return 133;
	switch editorTestPlay.start({canonical: editorTestPlayBytes, playerOptions: options}) {
		case EditorTestPlayStarted:
		case EditorTestPlayRejected(_):
			return 134;
	};
	final secondEditorRun = editorTestPlay.level();
	if (secondEditorRun == null
		|| secondEditorRun.generationId().value() != 5
		|| secondEditorRun.semanticTrace().activeItems != editorRunItemsBefore)
		return 135;
	if (!editorTestPlay.stop())
		return 136;
	// Exercise enough complete disposable graphs for the native harness to
	// distinguish a reclaimable lifecycle from a two-run coincidence. The
	// external collector observes zero live objects after this Haxe frame exits.
	for (cycle in 0...8) {
		switch editorTestPlay.start({canonical: editorTestPlayBytes, playerOptions: options}) {
			case EditorTestPlayStarted:
			case EditorTestPlayRejected(_):
				return 142;
		};
		final cycleOwner = editorTestPlay.level();
		if (cycleOwner == null
			|| cycleOwner.generationId().value() != 6 + cycle
			|| cycleOwner.semanticTrace().activeItems != editorRunItemsBefore)
			return 143;
		if (!editorTestPlay.stop() || editorTestPlay.level() != null)
			return 144;
	}
	if (generationSequence.allocate().value() != 14)
		return 145;

	final active = new ActiveContent(embedded.generation());
	final embeddedTrace = active.semanticTrace();
	final nativeCandidate = switch loadRuntimeLevel(NativePackageFile(store, logicalPath), ContentGenerationId.fromSequence(2), shipped, shipped, options) {
		case RuntimeLevelReady(candidate): candidate;
		case RuntimeLevelRejected(_): return 7;
	};
	final nativeReceipt = nativeCandidate.receipt();
	if (nativeReceipt.authority != NativePackage
		|| nativeReceipt.logicalPath != logicalPath
		|| nativeReceipt.rootLabel != "caxecraft-source"
		|| nativeReceipt.inputHash != embeddedReceipt.inputHash
		|| nativeReceipt.byteLength != embeddedReceipt.byteLength
		|| nativeReceipt.readAttempts != 1)
		return 8;
	if (!sameAuthoredTrace(embeddedFacts, nativeCandidate.authoredTrace())
		|| !sameGenerationSemantics(embeddedTrace, nativeCandidate.generation().semanticTrace())
		|| !expectedResolvedLevel(nativeCandidate, shipped))
		return 9;

	final beforeFailures = active.semanticTrace();
	switch loadRuntimeLevel(NativePackageFile(store, "scenarios/first-playable/missing.caxemap"), ContentGenerationId.fromSequence(2), registry, registry,
		options) {
		case RuntimeLevelRejected(RuntimeLevelSourceRejected(EntryMissing)):
		case _:
			return 10;
	}
	if (!sameGenerationTrace(beforeFailures, active.semanticTrace()))
		return 11;

	switch loadRuntimeLevel(InMemoryBytes(Bytes.ofString("CAXEMAP 1\nend-map\n"), "malformed-fixture", logicalPath), ContentGenerationId.fromSequence(2),
		shipped, shipped, options) {
		case RuntimeLevelRejected(RuntimeLevelScenarioRejected(diagnostics)) if (diagnostics.length > 0):
		case _:
			return 12;
	}
	if (!sameGenerationTrace(beforeFailures, active.semanticTrace()))
		return 13;

	switch loadRuntimeLevelWithFault(NativePackageFile(store, logicalPath), ContentGenerationId.fromSequence(2), shipped, shipped, options, FailBeforeActors) {
		case RuntimeLevelRejected(RuntimeLevelGenerationRejected(InjectedFailure(ActorConstruction))):
		case _:
			return 14;
	}
	if (!sameGenerationTrace(beforeFailures, active.semanticTrace()))
		return 15;

	switch active.publish(nativeCandidate.generation()) {
		case ContentPublished(retired, selected) if (retired.value() == 1 && selected.value() == 2):
		case _:
			return 16;
	}
	final finalTrace = active.semanticTrace();
	if (active.generationId().value() != 2 || active.publicationCount() != 1 || !sameGenerationSemantics(embeddedTrace, finalTrace))
		return 17;

	traceInputHash = nativeReceipt.inputHash;
	traceByteLength = nativeReceipt.byteLength;
	traceGenerationId = active.generationId().value();
	traceWorldState = finalTrace.worldState;
	traceAuthored = digestAuthored(nativeCandidate.authoredTrace());
	traceActorMechanics = digestActorMechanics(nativeCandidate);
	traceAuthority = authorityCode(nativeReceipt.authority);
	return traceByteLength == checkedIn.bytes.length && traceAuthority == 2 ? 0 : 18;
}

/**
 * Exercise the real loader-to-session spatial event boundary with synthetic data.
 *
 * The fixture keeps actor names, zone geometry, and rule outcomes reloadable. It
 * checks local-first actor order, spawn-inside events, a fast swept crossing,
 * the exclusive maximum face, and disable/re-enable membership reset.
 */
function spatialFlowCheck(store:ContentPackageStore, registry:FocusedContentRegistry, options:LevelPlayerOptions):Bool {
	final candidate = switch loadRuntimeLevel(NativePackageFile(store, "test/fixtures/caxemap/runtime-flow-spatial.caxemap"),
		ContentGenerationId.fromSequence(98), registry, registry, options) {
		case RuntimeLevelReady(value): value;
		case RuntimeLevelRejected(_): return false;
	};
	final session = candidate.generation().session();
	final initial = idleFlowTick(session);
	if (initial == null
		|| !sameText(observedActors(initial, "enter-zone"), ["player.start", "guide.nia"])
		|| !hasFired(initial, "rule.player-enter")
		|| !hasFired(initial, "rule.guide-enter"))
		return false;

	if (!session.reviveLocalPlayerAt(createBody(0.5, 1.0, 1.5)).resolved)
		return false;
	final ordinaryLeave = idleFlowTick(session);
	if (ordinaryLeave == null || observedActors(ordinaryLeave, "leave-zone").length != 1 || hasFired(ordinaryLeave, "rule.swept-leave"))
		return false;

	if (!session.reviveLocalPlayerAt(createBody(5.5, 1.0, 1.5)).resolved)
		return false;
	final swept = idleFlowTick(session);
	if (swept == null
		|| !sameText(observedActors(swept, "enter-zone"), ["player.start"])
		|| !sameText(observedActors(swept, "leave-zone"), ["player.start"])
		|| !hasFired(swept, "rule.player-enter")
		|| !hasFired(swept, "rule.swept-enter")
		|| !hasFired(swept, "rule.swept-leave"))
		return false;

	// Reaching the excluded maximum face does not enter the half-open zone.
	if (!session.reviveLocalPlayerAt(createBody(4.0, 1.0, 0.5)).resolved)
		return false;
	final maximumFace = idleFlowTick(session);
	if (maximumFace == null || zoneEventCount(maximumFace) != 0)
		return false;
	if (!session.reviveLocalPlayerAt(createBody(4.0, 1.0, 3.5)).resolved)
		return false;
	final tangent = idleFlowTick(session);
	if (tangent == null || zoneEventCount(tangent) != 0)
		return false;

	if (!session.reviveLocalPlayerAt(createBody(2.5, 1.0, 1.5)).resolved)
		return false;
	final entered = idleFlowTick(session);
	if (entered == null || observedActors(entered, "enter-zone").length != 1)
		return false;
	final saved = session.caxeFlowSnapshot();
	if (saved == null)
		return false;
	final restoredCandidate = switch loadRuntimeLevel(NativePackageFile(store, "test/fixtures/caxemap/runtime-flow-spatial.caxemap"),
		ContentGenerationId.fromSequence(97), registry, registry, options) {
		case RuntimeLevelReady(value): value;
		case RuntimeLevelRejected(_): return false;
	};
	final restoredSession = restoredCandidate.generation().session();
	if (restoredSession.restoreCaxeFlowSnapshot({
		executor: saved.executor,
		pendingEvents: [flowEventOccurrence(FlowEvent.LevelEntered(new ScenarioId("level.stale")))],
		actors: saved.actors,
		memberships: saved.memberships,
		waitingExits: saved.waitingExits
	}))
		return false;
	if (!restoredSession.restoreCaxeFlowSnapshot(saved))
		return false;
	final resumed = idleFlowTick(restoredSession);
	if (resumed == null || zoneEventCount(resumed) != 0)
		return false;

	if (!restoredSession.queueFlowEvent(flowEventOccurrence(FlowEvent.SignalReceived(new ContentId("caxecraft:disable-zone")))))
		return false;
	final disabled = idleFlowTick(restoredSession);
	if (disabled == null || !hasFired(disabled, "rule.disable-zone") || zoneEventCount(disabled) != 0)
		return false;
	if (!restoredSession.queueFlowEvent(flowEventOccurrence(FlowEvent.SignalReceived(new ContentId("caxecraft:enable-zone")))))
		return false;
	final enabled = idleFlowTick(restoredSession);
	if (enabled == null || !hasFired(enabled, "rule.enable-zone") || zoneEventCount(enabled) != 0)
		return false;
	final reentered = idleFlowTick(restoredSession);
	return reentered != null
		&& sameText(observedActors(reentered, "enter-zone"), ["player.start", "guide.nia"])
		&& hasFired(reentered, "rule.player-enter")
		&& hasFired(reentered, "rule.guide-enter");
}

/**
	A speaker with a portrait talks in a level that holds no such character.

	The name follows the locale, and the picture comes from the content pack. The
	level gets no extra actor, so nobody can meet or fight a voice.
**/
function unseenSpeakerCheck(store:ContentPackageStore, registry:FocusedContentRegistry, options:LevelPlayerOptions):Int {
	final candidate = switch loadRuntimeLevel(NativePackageFile(store, "test/fixtures/caxemap/runtime-unseen-speaker.caxemap"),
		ContentGenerationId.fromSequence(122), registry, registry, options) {
		case RuntimeLevelReady(value): value;
		case RuntimeLevelRejected(_): return 160;
	};
	final owner = switch ActivePlayableLevel.create(candidate) {
		case PlayableLevelCreated(value): value;
		case PlayableLevelCreationRejected(_): return 161;
	};
	final level = owner.level();
	final presentation = level.presentation();
	final voice = presentation.dialogueSpeaker(new ScenarioId("dialogue.guide"), 0);
	if (voice == null || voice.text() != "voice.friend")
		return 162;
	if (presentation.speakerName(voice, new LocaleId("en")) != "Far Friend"
		|| presentation.speakerName(voice, new LocaleId("es-mx")) != "Amigo Lejano"
		|| presentation.dialogueLine(new ScenarioId("dialogue.guide"), 0, new LocaleId("en")) != "Can you hear me?")
		return 163;
	if (level.dialogueActorPresentationAsset(voice) != "fixture-actors" || level.dialogueActorPresentationCell(voice) != 4)
		return 164;
	// An enemy profile owns a picture too, so a villain can speak from far away.
	final villain = new ScenarioId("voice.enemy");
	if (level.dialogueActorPresentationAsset(villain) != "entities" || level.dialogueActorPresentationCell(villain) != 8)
		return 165;
	// The placed guide still uses the picture of its own object.
	final guide = new ScenarioId("guide.nia");
	if (level.dialogueActorPresentationAsset(guide) != "fixture-actors" || level.dialogueActorPresentationCell(guide) != 4)
		return 166;
	final missing = new ScenarioId("voice.missing");
	if (level.dialogueActorPresentationAsset(missing) != ""
		|| level.dialogueActorPresentationCell(missing) != -1
		|| level.dialogueActorPresentationCell(null) != -1)
		return 167;
	return level.dialogueActorCount() == 1 && level.enemyActorCount() == 0 && candidate.generation().actorBindings().length == 1 ? 0 : 168;
}

/**
	Check that a level's enemy count is creator data, not an engine requirement.

	A peaceful level and a level with two enemies must both become playable
	views (haxe_c-xge.20.4.15). Before this rule the application shell accepted
	exactly one enemy and left any other level on the campaign screen.
	Returns zero, or the stable number of the first broken expectation.
**/
function playableEnemyRosterCheck(store:ContentPackageStore, registry:FocusedContentRegistry, options:LevelPlayerOptions):Int {
	final peaceful = switch loadRuntimeLevel(NativePackageFile(store, "test/fixtures/caxemap/runtime-peaceful.caxemap"),
		ContentGenerationId.fromSequence(120), registry, registry, options) {
		case RuntimeLevelReady(candidate): candidate;
		case RuntimeLevelRejected(_): return 146;
	};
	final peacefulOwner = switch ActivePlayableLevel.create(peaceful) {
		case PlayableLevelCreated(owner): owner;
		case PlayableLevelCreationRejected(_): return 147;
	};
	final swordReady = Inventory.select(starterInventory(registry), 4);
	if (Inventory.selectedUse(swordReady) != ItemUse.MeleeSword || Inventory.countAt(swordReady, 4) != 1)
		return 150;
	final peacefulSession = peacefulOwner.session();
	final peacefulPlayer = peacefulSession.view().localPlayer;
	final peacefulEnemies = observeEnemies(peacefulSession, peacefulOwner.level(), peacefulSession.actorControllerStateSnapshots());
	if (peacefulOwner.level().enemyActorCount() != 0
		|| peacefulEnemies == null
		|| peacefulEnemies.length != 0
		|| anyEnemyStanding(peacefulEnemies)
		|| alertEnemy(peacefulEnemies, peacefulPlayer.body.x, peacefulPlayer.body.z) != Calm)
		return 151;
	final emptySwing = decideSwordStrike(startSwordCombat(), swordReady, peacefulPlayer.vitals, enemyCharacters(peacefulEnemies), peacefulPlayer.body.x,
		peacefulPlayer.body.z, 1.0, 0.0);
	if (!missesWith(emptySwing, SwordCombatDecision.TargetMissed))
		return 152;
	// A peaceful level keeps running: one idle tick commits, and the roster
	// read afterwards is still a valid empty list.
	if (idleFlowTick(peacefulSession) == null)
		return 156;
	final tickedEnemies = observeEnemies(peacefulSession, peacefulOwner.level(), peacefulSession.actorControllerStateSnapshots());
	if (tickedEnemies == null || tickedEnemies.length != 0)
		return 159;

	final twoEnemies = switch loadRuntimeLevel(NativePackageFile(store, "test/fixtures/caxemap/runtime-two-enemies.caxemap"),
		ContentGenerationId.fromSequence(121), registry, registry, options) {
		case RuntimeLevelReady(candidate): candidate;
		case RuntimeLevelRejected(_): return 148;
	};
	final twoOwner = switch ActivePlayableLevel.create(twoEnemies) {
		case PlayableLevelCreated(owner): owner;
		case PlayableLevelCreationRejected(_): return 149;
	};
	final twoLevel = twoOwner.level();
	if (twoLevel.enemyActorCount() != 2
		|| twoLevel.enemyActorScenarioIdAt(0).text() != "enemy.alpha"
		|| twoLevel.enemyActorScenarioIdAt(1).text() != "enemy.beta"
		|| !twoLevel.hasEnemyActor(twoLevel.enemyActorIdAt(1))
		|| twoLevel.hasEnemyActor(EntityId.invalid()))
		return 153;
	final twoSession = twoOwner.session();
	final twoPlayer = twoSession.view().localPlayer;
	final twoObserved = observeEnemies(twoSession, twoLevel, twoSession.actorControllerStateSnapshots());
	if (twoObserved == null
		|| twoObserved.length != 2
		|| twoObserved[0].entityId != twoLevel.enemyActorIdAt(0)
		|| twoObserved[1].entityId != twoLevel.enemyActorIdAt(1)
		|| !anyEnemyStanding(twoObserved))
		return 154;
	// enemy.alpha stands 2 blocks east of the spawn and enemy.beta 2.5 east
	// and 1 north, so facing east both are in reach and the nearer one wins.
	final characters = enemyCharacters(twoObserved);
	final eastSwing = decideSwordStrike(startSwordCombat(), swordReady, twoPlayer.vitals, characters, twoPlayer.body.x, twoPlayer.body.z, 1.0, 0.0);
	final reversed = [characters[1], characters[0]];
	final reversedSwing = decideSwordStrike(startSwordCombat(), swordReady, twoPlayer.vitals, reversed, twoPlayer.body.x, twoPlayer.body.z, 1.0, 0.0);
	final northSwing = decideSwordStrike(startSwordCombat(), swordReady, twoPlayer.vitals, characters, twoPlayer.body.x, twoPlayer.body.z, 0.0, 1.0);
	final westSwing = decideSwordStrike(startSwordCombat(), swordReady, twoPlayer.vitals, characters, twoPlayer.body.x, twoPlayer.body.z, -1.0, 0.0);
	if (!strikes(eastSwing, 0)
		|| !strikes(reversedSwing, 1)
		|| !strikes(northSwing, 1)
		|| !missesWith(westSwing, SwordCombatDecision.TargetMissed))
		return 155;

	// The HUD warns about the nearest standing enemy in a warning phase, in
	// either list order: a resting enemy nearby never hides a charging one
	// farther away, and a defeated enemy never raises a warning.
	final alpha = twoObserved[0];
	final beta = twoObserved[1];
	final px = twoPlayer.body.x;
	final pz = twoPlayer.body.z;
	if (alertEnemy([withPhase(alpha, Resting), withPhase(beta, Charging)], px, pz) != Approaching
		|| alertEnemy([withPhase(alpha, Stunned), withPhase(beta, Windup)], px, pz) != Vulnerable
		|| alertEnemy([withPhase(beta, Windup), withPhase(alpha, Stunned)], px, pz) != Vulnerable
		|| alertEnemy([defeatedObservation(withPhase(alpha, TailSweep)), withPhase(beta, Roaring)], px, pz) != WindingUp
		|| alertEnemy([withPhase(alpha, Resting), withPhase(beta, Wandering)], px, pz) != Calm)
		return 157;
	// This level has enemies but no words for a warning, so nothing hides a goal sign.
	for (alert in [Calm, WindingUp, Approaching, Attacking, Vulnerable])
		if (enemyAlertText(twoLevel.presentation(), alert, new LocaleId("en")) != "")
			return 169;

	// Each defeated enemy adds its own drop, a standing one adds none, and a
	// drop in reach is found even when it is not the first one listed.
	final berries = testItem("berries", ConsumeOneHeart, Air);
	final alphaDrop = itemDropFromDefeatedCharacter(defeatedObservation(alpha).character, berries, 2);
	final betaDrop = itemDropFromDefeatedCharacter(defeatedObservation(beta).character, berries, 3);
	final standingDrop = itemDropFromDefeatedCharacter(alpha.character, berries, 2);
	final noDrops:Array<ItemDropState> = [];
	final drops = withItemDrop(withItemDrop(noDrops, alphaDrop), betaDrop);
	// One block east and half a block north of enemy.beta reaches its drop
	// but not enemy.alpha's.
	final nearBetaX = beta.character.body.x + 1.0;
	final nearBetaY = beta.character.body.y;
	final nearBetaZ = beta.character.body.z + 0.5;
	if (standingDrop.active
		|| drops.length != 2
		|| drops[0].amount != 2
		|| drops[1].amount != 3
		|| withItemDrop(drops, standingDrop).length != 2
		|| noDrops.length != 0
		|| anyItemDropInRange(drops, px, twoPlayer.body.y, pz)
		|| anyItemDropInRange([alphaDrop], nearBetaX, nearBetaY, nearBetaZ)
		|| !anyItemDropInRange(drops, nearBetaX, nearBetaY, nearBetaZ))
		return 158;
	return 0;
}

/** Copy an observed enemy with another controller phase, for HUD warning checks. */
function withPhase(enemy:EnemyObservation, phase:ActorControllerPhase):EnemyObservation
	return {
		entityId: enemy.entityId,
		presentationAsset: enemy.presentationAsset,
		presentationCellIndex: enemy.presentationCellIndex,
		standingHeight: enemy.standingHeight,
		character: enemy.character,
		phase: phase
	};

/** Copy an observed enemy whose health has run out. */
function defeatedObservation(enemy:EnemyObservation):EnemyObservation {
	final character = enemy.character;
	return {
		entityId: enemy.entityId,
		presentationAsset: enemy.presentationAsset,
		presentationCellIndex: enemy.presentationCellIndex,
		standingHeight: enemy.standingHeight,
		character: {
			id: character.id,
			body: character.body,
			aquatic: character.aquatic,
			aquaticProfile: character.aquaticProfile,
			vitals: applyDamage(character.vitals, character.vitals.health)
		},
		phase: enemy.phase
	};
}

/** True when the strike lands on the character at `index` of the supplied list. */
function strikes(strike:SwordStrike, index:Int):Bool
	return switch strike {
		case Struck(targetIndex): targetIndex == index;
		case NotStruck(_): false;
	};

/** True when the strike does not land, for exactly `reason`. */
function missesWith(strike:SwordStrike, reason:SwordCombatDecision):Bool
	return switch strike {
		case Struck(_): false;
		case NotStruck(actual): actual == reason;
	};

/** Advance one no-input session tick and return only a successful Flow result. */
function idleFlowTick(session:caxecraft.domain.GameSession):Null<FlowTickResult> {
	final result = session.tick({
		intent: aquaticInput(0.0, 0.0, false, false),
		damagePolicy: CharacterDamagePolicy.Invulnerable,
		waterUpdateBudget: 0,
		inventory: Inventory.empty()
	});
	return result.committed && result.flow != null && result.flow.diagnostics.length == 0 ? result.flow : null;
}

/** Return actor IDs for one observed event while preserving runtime order. */
function observedActors(result:FlowTickResult, eventName:String):Array<String> {
	final actors:Array<String> = [];
	for (entry in result.trace)
		switch entry {
			case FlowTraceEntry.EventObserved(event, actor) if (event.text() == eventName && actor != null):
				actors.push(actor.text());
			case _:
		}
	return actors;
}

/** Count enter and leave observations without exposing executor state. */
function zoneEventCount(result:FlowTickResult):Int {
	var count = 0;
	for (entry in result.trace)
		switch entry {
			case FlowTraceEntry.EventObserved(event, _) if (event.text() == "enter-zone" || event.text() == "leave-zone"):
				count++;
			case _:
		}
	return count;
}

/** True when one exact reloadable rule fired in this tick. */
function hasFired(result:FlowTickResult, expected:String):Bool {
	for (id in result.firedRules)
		if (id.text() == expected)
			return true;
	return false;
}

/** Compare short ordered text observations without a test-framework dependency. */
function sameText(left:Array<String>, right:Array<String>):Bool {
	if (left.length != right.length)
		return false;
	for (index in 0...left.length)
		if (left[index] != right[index])
			return false;
	return true;
}

/** Add a second liquid with another picture at the end of the complete level. */
function withSecondFluid(source:Bytes):Bytes {
	final text = source.toString();
	final marker = "fluid water.fixture ";
	final at = text.indexOf(marker);
	return Bytes.ofString(text.substr(0, at) + "fluid mist.fixture caxecraft:mist volume 28 1 28 1 1 1\n" + text.substr(at));
}

/** Remove the one reviewed fluid record without adding string conversion to C. */
function withoutFluidRecord(source:Bytes):Bytes {
	var recordStart = -1;
	var recordEnd = -1;
	var index = 0;
	var atLineStart = true;
	while (index < source.length && recordStart < 0) {
		if (atLineStart && index + 6 <= source.length && source.get(index) == 102 && source.get(index + 1) == 108 && source.get(index + 2) == 117
			&& source.get(index + 3) == 105 && source.get(index + 4) == 100 && source.get(index + 5) == 32) {
			recordStart = index;
			while (index < source.length && source.get(index) != 10)
				index++;
			recordEnd = index < source.length ? index + 1 : index;
		} else {
			atLineStart = source.get(index) == 10;
			index++;
		}
	}
	if (recordStart < 0 || recordEnd <= recordStart)
		return source.sub(0, source.length);
	final result = Bytes.alloc(source.length - (recordEnd - recordStart));
	result.blit(0, source, 0, recordStart);
	result.blit(recordStart, source, recordEnd, source.length - recordEnd);
	return result;
}

/**
 * Verify construction and authored identities that must originate in CAXEMAP.
 *
 * Health, controller radii, and attack timings belong to the shipped content
 * pack. The check compares them with the pack itself and repeats no number, so
 * a balance change needs no edit here.
 */
function expectedResolvedLevel(candidate:caxecraft.content.RuntimeLevelLoader.RuntimeLevelCandidate, registry:RuntimeContentRegistry):Bool {
	final plan = candidate.generation().plan();
	final terrain = plan.terrainRuns();
	final fluids = plan.fluids();
	final items = plan.items();
	final actors = plan.actors();
	final player = plan.player();
	if (terrain.length == 0
		|| fluids.length < 5
		|| fluids[0].authoredId.text() != "water.evergrove-stream-north"
		|| fluids[1].authoredId.text() != "water.evergrove-stream-south"
		|| fluids[2].authoredId.text() != "water.evergrove-stream-under-bridge"
		|| fluids[3].authoredId.text() != "water.village-well"
		|| fluids[4].authoredId.text() != "water.evergrove-stream-source"
		|| items.length != 2
		|| items[0].authoredId.text() != "item.nia-berries"
		|| items[0].contentId.text() != "caxecraft:berries"
		|| items[0].quantity != 2
		|| items[1].authoredId.text() != "item.stream-berries"
		|| items[1].contentId.text() != "caxecraft:berries"
		|| items[1].quantity != 2
		|| actors.length != 2
		|| actors[0].authoredId.text() != "enemy.mossling"
		|| actors[0].contentId.text() != "caxecraft:mossling"
		|| actors[1].authoredId.text() != "guide.nia"
		|| actors[1].contentId.text() != "caxecraft:nia"
		|| player.authoredId.text() != "player.start"
		|| player.transform.xMilli != 16500
		|| player.transform.yMilli != 5000
		|| player.transform.zMilli != 16500)
		return false;
	final mossling = switch [actors[0].controller, registry.resolveEnemy(actors[0].contentId)] {
		case [WanderChaseMelee(planned), ActorContentResolved(mechanics)]: actors[0].maximumHealth == mechanics.maximumHealth && switch mechanics.controller {
				case WanderChaseMelee(shipped):
					planned.noticeRadiusMilli == shipped.noticeRadiusMilli
					&& planned.strikeRadiusMilli == shipped.strikeRadiusMilli
					&& planned.attackRadiusMilli == shipped.attackRadiusMilli
					&& planned.windupTicks == shipped.windupTicks
					&& planned.recoveryTicks == shipped.recoveryTicks
					&& planned.stepMilli == shipped.stepMilli
					&& planned.drop.text() == shipped.drop.text();
				case _:
					false;
			};
		case _:
			false;
	};
	final nia = switch actors[1].controller {
		case StationaryDialogue(radius): radius > 0;
		case _:
			false;
	};
	return mossling && nia && expectedEvergroveLandmarks(candidate);
}

/**
 * Check a small independent coordinate oracle for the village's readable shape.
 *
 * These expectations were selected by hand from the content brief, not derived
 * from the map's run encoder. Together they protect the arrival road, north
 * gate, house, broken bridge, stream, well, and forest edge without freezing every
 * decorative voxel into a snapshot.
 */
function expectedEvergroveLandmarks(candidate:caxecraft.content.RuntimeLevelLoader.RuntimeLevelCandidate):Bool {
	final session = candidate.generation().session();
	return queryWorld(session.worldView(), World.coord(15, 4, 12)) == Sand
		&& queryWorld(session.worldView(), World.coord(13, 7, 6)) == Wood
		&& queryWorld(session.worldView(), World.coord(22, 6, 23)) == Wood
		&& queryWorld(session.worldView(), World.coord(22, 5, 24)) == Air
		&& queryWorld(session.worldView(), World.coord(22, 4, 23)) == Stone
		&& queryWorld(session.worldView(), World.coord(5, 4, 21)) == Air
		&& queryWorld(session.worldView(), World.coord(5, 4, 20)) == Air
		&& queryWorld(session.worldView(), World.coord(5, 3, 20)) == Air
		&& queryWorld(session.worldView(), World.coord(5, 2, 20)) == Sand
		&& queryWorld(session.worldView(), World.coord(5, 3, 21)) == Air
		&& queryWorld(session.worldView(), World.coord(12, 5, 22)) == Air
		&& queryWorld(session.worldView(), World.coord(9, 7, 7)) == Wood;
}

/** Compare source facts produced by the generated and native byte authorities. */
function sameAuthoredTrace(left:RuntimeLevelAuthoredTrace, right:RuntimeLevelAuthoredTrace):Bool
	return left.dialogues == right.dialogues
		&& left.dialogueDigest == right.dialogueDigest
		&& left.objectives == right.objectives
		&& left.objectiveDigest == right.objectiveDigest
		&& left.flowVariables == right.flowVariables
		&& left.flowSequences == right.flowSequences
		&& left.flowRules == right.flowRules
		&& left.flowDigest == right.flowDigest;

/** Compare complete session semantics while allowing different generation IDs. */
function sameGenerationSemantics(left:LoadedContentGenerationTrace, right:LoadedContentGenerationTrace):Bool
	return left.scenarioDigest == right.scenarioDigest
		&& left.resolvedDigest == right.resolvedDigest
		&& left.presentationDigest == right.presentationDigest
		&& left.worldState == right.worldState
		&& left.pendingWater == right.pendingWater
		&& left.activeItems == right.activeItems
		&& left.activeItemDigest == right.activeItemDigest
		&& left.characters == right.characters
		&& left.controllers == right.controllers
		&& left.localPlayerId == right.localPlayerId;

/** Compare every active-generation field when a rejected request must be inert. */
function sameGenerationTrace(left:LoadedContentGenerationTrace, right:LoadedContentGenerationTrace):Bool
	return left.generationId == right.generationId && sameGenerationSemantics(left, right);

/** Fold the authored trace into one compact cross-target output value. */
function digestAuthored(trace:RuntimeLevelAuthoredTrace):Int {
	var digest = CaxecraftTrace.mix(trace.dialogues, trace.dialogueDigest);
	digest = CaxecraftTrace.mix(digest, trace.objectives);
	digest = CaxecraftTrace.mix(digest, trace.objectiveDigest);
	digest = CaxecraftTrace.mix(digest, trace.flowVariables);
	digest = CaxecraftTrace.mix(digest, trace.flowSequences);
	digest = CaxecraftTrace.mix(digest, trace.flowRules);
	return CaxecraftTrace.mix(digest, trace.flowDigest);
}

/** Fold the exact shipped actor mechanics paired with loaded IDs. */
function digestActorMechanics(candidate:caxecraft.content.RuntimeLevelLoader.RuntimeLevelCandidate):Int {
	var digest = 0;
	for (actor in candidate.generation().plan().actors()) {
		digest = CaxecraftTrace.mix(digest, actor.maximumHealth);
		digest = switch actor.controller {
			case StationaryDialogue(radius):
				CaxecraftTrace.mix(digest, radius);
			case WanderChaseMelee(profile):
				var controller = CaxecraftTrace.mix(digest, profile.noticeRadiusMilli);
				controller = CaxecraftTrace.mix(controller, profile.strikeRadiusMilli);
				controller = CaxecraftTrace.mix(controller, profile.attackRadiusMilli);
				controller = CaxecraftTrace.mix(controller, profile.windupTicks);
				controller = CaxecraftTrace.mix(controller, profile.recoveryTicks);
				CaxecraftTrace.mix(controller, profile.stepMilli);
			case TelegraphedCharge(profile):
				var controller = CaxecraftTrace.mix(digest, profile.noticeRadiusMilli);
				controller = CaxecraftTrace.mix(controller, profile.strikeRadiusMilli);
				controller = CaxecraftTrace.mix(controller, profile.attackRadiusMilli);
				controller = CaxecraftTrace.mix(controller, profile.windupTicks);
				controller = CaxecraftTrace.mix(controller, profile.recoveryTicks);
				CaxecraftTrace.mix(controller, profile.stepMilli);
		};
	}
	return digest;
}

/** Convert the explicit byte source into a stable output scalar. */
function authorityCode(authority:RuntimeLevelAuthority):Int
	return switch authority {
		case InMemorySource: 1;
		case NativePackage: 2;
	};
