package caxecraft.app;

import caxecraft.app.ActivePlayableLevel.PlayableLevelView;
import caxecraft.app.InteractionPrompt.InteractionPrompt;
import caxecraft.app.InteractionPrompt.InteractionTargetKind;
import caxecraft.app.InteractionPrompt.interactionPrompt;
import caxecraft.domain.EntityId;
import caxecraft.domain.GameSession;
import caxecraft.scenario.LocaleId;
import caxecraft.scenario.ScenarioId;

/**
	Finds what the player can use now, and what the prompt says about it.

	The application asks here for each frame and for each press of the use key, so
	the prompt and the key always mean the same target. This home is separate from
	`CaxecraftApp`, because a test can then ask the same question without a window.
	The nearest actor or object that accepts an interaction wins. The enum holds that
	one target without any campaign-specific ID.
**/
enum AvailableInteractionTarget {
	/** No authored interaction is currently valid. */
	NoAvailableInteraction;

	/** A dialogue actor owns the nearest valid interaction. */
	DialogueInteraction(id:EntityId);

	/** A generic stateful object owns the nearest valid interaction. */
	StatefulObjectInteraction(id:ScenarioId);
}

/** Select the nearest available semantic target, with published order as the tie-break. */
function nearestAvailableInteraction(session:GameSession, level:PlayableLevelView):AvailableInteractionTarget {
	final view = session.view();
	if (!view.valid)
		return NoAvailableInteraction;
	final player = view.localPlayer;
	var selected:AvailableInteractionTarget = NoAvailableInteraction;
	var hasSelection = false;
	var selectedDistance = 0.0;
	for (index in 0...level.dialogueActorCount()) {
		final id = level.dialogueActorIdAt(index);
		if (session.actorInteractionAvailable(id)) {
			final actor = session.readCharacter(id);
			final dx = actor.body.x - player.body.x;
			final dz = actor.body.z - player.body.z;
			final distance = dx * dx + dz * dz;
			if (!hasSelection || distance < selectedDistance) {
				selected = DialogueInteraction(id);
				hasSelection = true;
				selectedDistance = distance;
			}
		}
	}
	for (index in 0...level.statefulObjectCount()) {
		final id = level.statefulObjectIdAt(index);
		if (session.statefulObjectInteractionAvailable(id)) {
			final transform = level.statefulObjectTransformAt(index);
			final dx = transform.xMilli / 1000.0 - player.body.x;
			final dz = transform.zMilli / 1000.0 - player.body.z;
			final distance = dx * dx + dz * dz;
			if (!hasSelection || distance < selectedDistance) {
				selected = StatefulObjectInteraction(id);
				hasSelection = true;
				selectedDistance = distance;
			}
		}
	}
	return selected;
}

/** Return the name that the level gives to the nearest usable object, or empty text. */
function usableObjectName(session:GameSession, level:PlayableLevelView, locale:LocaleId):String
	return switch nearestAvailableInteraction(session, level) {
		case StatefulObjectInteraction(id): level.presentation().speakerName(id, locale);
		case NoAvailableInteraction | DialogueInteraction(_): "";
	};

/** Reduce one identity-bearing target to the prompt meaning needed by the HUD. */
function promptForAvailableInteraction(target:AvailableInteractionTarget):InteractionPrompt
	return interactionPrompt(switch target {
		case NoAvailableInteraction: InteractionTargetKind.NoInteractionTarget;
		case DialogueInteraction(_): InteractionTargetKind.DialogueInteractionTarget;
		case StatefulObjectInteraction(_): InteractionTargetKind.MechanismInteractionTarget;
	});
