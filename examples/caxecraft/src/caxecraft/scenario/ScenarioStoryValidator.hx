package caxecraft.scenario;

import caxecraft.scenario.ScenarioDiagnostic.ScenarioDiagnosticKind;
import caxecraft.scenario.ScenarioDiagnostic.ScenarioLimitKind;
import caxecraft.scenario.ScenarioDiagnostic.ScenarioSpeakerProblem;
import caxecraft.scenario.ScenarioStory.ScenarioSpeakerName;

/**
	Checks dialogue speakers and the objective links that make up story routes.

	This class is used only by `ScenarioValidator`. `@:noCompletion` keeps the
	implementation helper out of editor suggestions; it does not change Haxe
	visibility, runtime behavior, or type safety.
**/
@:noCompletion
final class ScenarioStoryValidator {
	final context:ScenarioValidationContext;

	public function new(context:ScenarioValidationContext)
		this.context = context;

	public function validate():Void {
		final knownSpeakers = validateSpeakerNames();
		for (dialogue in context.scenario.story.dialogues) {
			final coordinate = context.coordinateForIdentity(dialogue.id, DialogueIdentity);
			if (dialogue.lines.length > ScenarioLimits.MAX_DIALOGUE_LINES)
				context.addAtCoordinate(LimitExceeded(DialogueLines, ScenarioLimits.MAX_DIALOGUE_LINES), coordinate);
			for (line in dialogue.lines)
				if (line.speaker != null && !context.hasObject(line.speaker) && !knownSpeakers.exists(line.speaker.text())) {
					knownSpeakers.set(line.speaker.text(), true);
					context.addAtCoordinate(InvalidSpeaker(line.speaker, Undeclared), coordinate);
				}
		}
		for (route in context.scenario.story.routes) {
			final coordinate = context.coordinateForIdentity(route.id, RouteIdentity);
			for (objective in route.objectives)
				if (!context.hasObjective(objective))
					context.addAtCoordinate(UnresolvedReference(objective), coordinate);
		}
	}

	/**
		Check every speaker record and return the speakers that have one.

		One wrong record gives one diagnostic. A speaker with a wrong record is still
		returned, so that its dialogue lines do not repeat the same mistake.
	**/
	function validateSpeakerNames():Map<String, Bool> {
		final named:Map<String, Bool> = [];
		final repeated:Map<String, Bool> = [];
		for (speakerName in context.scenario.story.speakerNames) {
			final key = speakerName.speaker.text();
			if (repeated.exists(key))
				continue;
			final problem = named.exists(key) ? Repeated : recordProblem(speakerName);
			if (named.exists(key))
				repeated.set(key, true);
			named.set(key, true);
			if (problem != null)
				context.addAtCoordinate(InvalidSpeaker(speakerName.speaker, problem), context.coordinateForSpeaker(speakerName.speaker));
		}
		return named;
	}

	/**
		Return the first problem of one speaker record, or null when it is correct.

		A record without a portrait names an NPC of the level, or an object with states,
		such as a mark or a gate. The game shows the name of such an object when the
		player can use it. A record with a portrait names a character of the content
		pack, and its ID must be free: with an object of the same ID, a line would have
		two possible pictures. Another object, such as the player, never has a record.
	**/
	function recordProblem(record:ScenarioSpeakerName):Null<ScenarioSpeakerProblem> {
		final portrait = record.portrait;
		if (context.hasObject(record.speaker))
			return portrait == null
				&& (context.hasNpc(record.speaker) || context.hasStatefulObject(record.speaker)) ? null : IsPlacedObject;
		if (portrait == null)
			return NotInLevel;
		return context.registry.hasNpc(portrait) || context.registry.hasEntity(portrait) ? null : UnknownCharacter(portrait);
	}
}
