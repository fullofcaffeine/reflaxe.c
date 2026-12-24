package caxecraft.qa;

import caxecraft.app.ActivePlayableLevel;
import caxecraft.app.ActivePlayableLevel.PlayableLevelCreationResult;
import caxecraft.app.ActivePlayableLevel.PlayableLevelPublicationResult;
import caxecraft.app.ActivePlayableLevel.PlayableLevelStageResult;
import caxecraft.app.ActivePlayableLevel.StagedPlayableLevel;
import caxecraft.content.LoadedContentGeneration.ContentGenerationId;
import caxecraft.content.RuntimeContentPack.RuntimeContentRegistry;
import caxecraft.content.RuntimeLevelLoader.RuntimeLevelCandidate;
import caxecraft.content.RuntimeLevelLoader.RuntimeLevelLoadResult;
import caxecraft.content.RuntimeLevelLoader.loadRuntimeLevel;
import caxecraft.domain.AquaticEquipment;
import caxecraft.domain.CharacterPhysics.body as createBody;
import caxecraft.domain.EntityId;
import caxecraft.domain.GameSession;
import caxecraft.domain.PlayerBelongings.packBelongings;
import caxecraft.domain.PlayerBelongings.unpackBelongings;
import caxecraft.domain.Vitals.MAX_HEALTH;
import caxecraft.scenario.ContentId;
import haxe.io.Bytes;

/**
	Prove that a level change keeps what the player owns.

	The probe loads one small map several times, as separate levels, and moves the
	player between them with the calls that `CaxecraftApp` makes. It covers both kinds
	of exit. A visible doorway prepares the next level early, so that level cannot
	know about an item that is found later. A loading screen loads the level only
	after the player leaves.

	Every function returns zero or the number of the first broken step. The shared
	runner executes the same steps under Eval and as generated C.
**/
function checkLevelChange(map:Bytes, registry:RuntimeContentRegistry):Int {
	final first = load(map, registry, 1);
	if (first == null)
		return 200;
	final active = switch ActivePlayableLevel.create(first) {
		case PlayableLevelCreated(value): value;
		case PlayableLevelCreationRejected(_): return 201;
	};
	return checkWornSuit(active, map, registry);
}

/** The shown suit and the real breath limit agree in every level and after a defeat. */
private function checkWornSuit(active:ActivePlayableLevel, map:Bytes, registry:RuntimeContentRegistry):Int {
	final second = stage(map, registry, 2);
	if (second == null)
		return 202;
	final standardBreath = registry.defaultAquaticProfile().maximumBreathTicks;
	if (!wears(active.session(), null, standardBreath))
		return 203;
	final suit = registry.itemAquaticEquipment(registry.itemStorageCode(new ContentId("caxecraft:tideweave-suit")));
	if (suit == null || suit.profile.maximumBreathTicks <= standardBreath)
		return 204;
	final suitBreath = suit.profile.maximumBreathTicks;
	if (registry.itemAquaticEquipment(registry.itemStorageCode(new ContentId("caxecraft:bread"))) != null
		|| registry.itemAquaticEquipment(-1) != null)
		return 205;
	if (!active.session().collectAuthoredAquaticEquipment(0, suit).collected || !wears(active.session(), suit, suitBreath))
		return 206;

	if (!moveTo(active, second))
		return 207;
	if (!wears(active.session(), suit, suitBreath))
		return 208;
	// The player arrives with a full breath, not with the shorter ordinary one.
	if (active.session().view().localPlayer.aquatic.breathTicks != suitBreath)
		return 209;
	if (!active.session().reviveLocalPlayerAt(createBody(1.5, 1.0, 3.5)).resolved || !wears(active.session(), suit, suitBreath))
		return 210;

	// This level loads after the exit, and the player found no suit in the last one.
	final third = stage(map, registry, 3);
	if (third == null)
		return 213;
	if (!moveTo(active, third))
		return 211;
	return wears(active.session(), suit, suitBreath) ? 0 : 212;
}

/** Compare the item on the screen and the breath limit with one expected suit. */
private function wears(session:GameSession, suit:Null<AquaticEquipment>, breath:Int):Bool {
	final view = session.view();
	final worn = view.aquaticEquipment;
	final sameItem = if (suit == null || worn == null) suit == null && worn == null else worn.item.text() == suit.item.text();
	return sameItem && view.localPlayer.aquaticProfile.maximumBreathTicks == breath;
}

/** Publish one prepared level and take the player's belongings there. */
private function moveTo(active:ActivePlayableLevel, next:StagedPlayableLevel):Bool {
	final belongings = packBelongings(active.session().view());
	switch active.publishStaged(next) {
		case PlayableLevelPublished(_, _):
		case PlayableLevelPublicationRejected(_):
			return false;
	}
	return unpackBelongings(active.session(), belongings);
}

private function stage(map:Bytes, registry:RuntimeContentRegistry, generation:Int):Null<StagedPlayableLevel> {
	final candidate = load(map, registry, generation);
	if (candidate == null)
		return null;
	return switch ActivePlayableLevel.stage(candidate) {
		case PlayableLevelStaged(value): value;
		case PlayableLevelStageRejected(_): null;
	};
}

private function load(map:Bytes, registry:RuntimeContentRegistry, generation:Int):Null<RuntimeLevelCandidate>
	return switch loadRuntimeLevel(InMemoryBytes(map, "level-change", "test/level-change.caxemap"), ContentGenerationId.fromSequence(generation), registry,
		registry, {
			entityId: EntityId.fromValidatedStorageCode(1),
			initialHealth: MAX_HEALTH,
			aquaticProfile: registry.defaultAquaticProfile()
		}) {
			case RuntimeLevelReady(candidate): candidate;
			case RuntimeLevelRejected(_): null;
		};
