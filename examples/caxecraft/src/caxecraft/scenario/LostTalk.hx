package caxecraft.scenario;

import caxecraft.scenario.CaxeFlow.FlowAction;
import caxecraft.scenario.CaxeFlow.FlowEvent;
import caxecraft.scenario.CaxeFlow.FlowSequence;
import caxecraft.scenario.ScenarioDiagnosticText.ScenarioDiagnosticMessage;

/**
	Finds a talk that nobody can read, because the level ends before it opens.

	A rule on `campaign-exit-requested` runs one tick after the request. A silent exit
	has opened by then, and an exit that waited for words opens in that same tick. The
	next level replaces the talk in both cases. The level still works, so this is advice and not a reason
	to refuse it: a world that a child saved must always open. That is why the check
	is not part of `ScenarioValidator`, which decides what can be played.

	The content command refuses such a rule in a shipped level, and the editor shows
	the same sentence as a hint.
**/
typedef LostTalk = {
	final rule:ScenarioId;
	final dialogue:ScenarioId;
}

/** Return the first talk that comes after an exit, or null when every talk can be read. */
function firstLostTalk(flow:CaxeFlow):Null<LostTalk> {
	for (rule in flow.rules)
		switch rule.event {
			case CampaignExitRequested(_):
				final dialogue = firstDialogue(rule.actions, flow.sequences, []);
				if (dialogue != null)
					return {rule: rule.id, dialogue: dialogue};
			case _:
		}
	return null;
}

/** Name the catalog sentence that tells the author where the talk belongs. */
function lostTalkMessage(lost:LostTalk):ScenarioDiagnosticMessage
	return {message: new MessageId("scenario.diagnostic.talk-after-exit"), arguments: [lost.rule.text(), lost.dialogue.text()]};

/** Look through these actions and every sequence they start; `seen` stops a circle of sequences. */
private function firstDialogue(actions:Array<FlowAction>, sequences:Array<FlowSequence>, seen:Map<String, Bool>):Null<ScenarioId> {
	for (action in actions) {
		var found:Null<ScenarioId> = null;
		switch action {
			case ShowDialogue(dialogue):
				found = dialogue;
			case CallSequence(id, _) | Schedule(_, _, id, _):
				if (!seen.exists(id.text())) {
					seen.set(id.text(), true);
					for (sequence in sequences)
						if (found == null && sequence.id == id)
							found = firstDialogue(sequence.actions, sequences, seen);
				}
			case ChooseSeeded(_, choices):
				for (choice in choices)
					if (found == null)
						found = firstDialogue(choice.actions, sequences, seen);
			case _:
		}
		if (found != null)
			return found;
	}
	return null;
}
