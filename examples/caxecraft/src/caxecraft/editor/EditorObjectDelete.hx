package caxecraft.editor;

import caxecraft.editor.EditorCharacterTalk.characterTalk;
import caxecraft.editor.EditorTypes.EditorCommand;
import caxecraft.editor.EditorTypes.EditorValidationObservation;
import caxecraft.scenario.Scenario;
import caxecraft.scenario.ScenarioId;

/**
	Removes one authored object with the records that belong only to it.

	A trigger's enter and leave rules cannot run without that trigger. In the same way,
	the rule that only opens the words of a character cannot run without it. This
	module returns ordinary editor commands that remove those rules, the words that
	nothing else uses, and the object in one atomic history entry. `RemoveObject`
	itself also takes the record of the object's name. Every other rule and talk that
	names the object stays, because it can do more; `deletedObjectUse` finds them.
**/
/** One object removal and the removals of the records that belong to it. */
typedef EditorObjectDeletePlan = {
	final commands:Array<EditorCommand>;
}

/** What still uses a deleted object, so that the editor can say it at once. */
enum EditorDeletedObjectUse {
	DeletedObjectUnused;

	/** A line of a talk still names the object as its speaker. */
	DeletedObjectInTalk;

	/** The event, a condition, or an action of a rule still names the object. */
	DeletedObjectInRule;
}

/**
	Find the first talk or rule that still names a deleted object.

	The delete does not remove them, because a creator can want to repair them. The
	answer comes from the ordinary check of the level, so this question and Save can
	never disagree. Other mistakes of the level do not count here.
**/
function deletedObjectUse(deleted:ScenarioId, validation:EditorValidationObservation):EditorDeletedObjectUse {
	final diagnostics = switch validation {
		case DraftInvalid(found): found;
		case DraftPlayable(_) | DraftUnreadable(_): return DeletedObjectUnused;
	};
	for (diagnostic in diagnostics)
		switch diagnostic.kind {
			case InvalidSpeaker(speaker, Undeclared) if (speaker.text() == deleted.text()):
				return DeletedObjectInTalk;
			case InvalidRuleReference(_, _, reference, _) if (reference.text() == deleted.text()):
				return DeletedObjectInRule;
			case _:
		}
	return DeletedObjectUnused;
}

/**
	Plan the removal of one object, the rules of a trigger, and the talk of a character.

	The words stay when another character, rule, or sequence uses them. Translated texts
	of removed words stay in the level, because other records can use them.

	The object command remains last. If the object no longer exists, the atomic
	batch rejects without exposing the earlier rule removals.
**/
function deleteObjectWithConnectedRules(sourceId:ScenarioId, scenario:Scenario):EditorObjectDeletePlan {
	final commands:Array<EditorCommand> = [];
	for (rule in scenario.flow.rules)
		switch rule.event {
			case EnterZone(id) | LeaveZone(id) if (id.text() == sourceId.text()):
				commands.push(RemoveRule(rule.id));
			case _:
		}
	final talk = characterTalk(sourceId, scenario);
	if (talk != null) {
		for (rule in talk.rules)
			commands.push(RemoveRule(rule.id));
		if (!talk.shared)
			commands.push(RemoveDialogue(talk.dialogue.id));
	}
	commands.push(RemoveObject(sourceId));
	return {commands: commands};
}
