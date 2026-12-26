package caxecraft.scenario;

/** Player-facing names, dialogue, journal, objective, and route records for one scenario. */
typedef ScenarioStory = {
	/** Localized display names keyed by the same speaker identity used by dialogue. */
	final speakerNames:Array<ScenarioSpeakerName>;

	final dialogues:Array<ScenarioDialogue>;
	final journal:Array<ScenarioJournalEntry>;
	final objectives:Array<ScenarioObjective>;
	final routes:Array<ScenarioRoute>;
}

/**
	A reloadable player-facing name for one dialogue speaker.

	Most speakers stand in the level as an NPC object, and `speaker` is the ID of
	that object. A speaker can also be somewhere else, for example a voice on a
	radio. That speaker has no object, so `portrait` names the character whose
	picture the conversation shows. The null in `portrait` keeps the two kinds
	apart: a placed NPC already has a picture, and a second one could disagree.
**/
typedef ScenarioSpeakerName = {
	final speaker:ScenarioId;
	final name:ScenarioText;

	/** Character that supplies the picture of an absent speaker, or null for a placed NPC. */
	final portrait:Null<ContentId>;
}

typedef ScenarioDialogue = {
	final id:ScenarioId;
	final lines:Array<ScenarioDialogueLine>;
}

typedef ScenarioDialogueLine = {
	final speaker:Null<ScenarioId>;
	final text:ScenarioText;
}

typedef ScenarioJournalEntry = {
	final id:ScenarioId;
	final title:ScenarioText;
	final body:ScenarioText;
}

typedef ScenarioObjective = {
	final id:ScenarioId;
	final title:ScenarioText;
	final body:ScenarioText;
	final initialState:ObjectiveState;
}

enum ObjectiveState {
	Hidden;
	Active;
	Complete;
	Failed;
}

typedef ScenarioRoute = {
	final id:ScenarioId;
	final title:ScenarioText;
	final objectives:Array<ScenarioId>;
}
