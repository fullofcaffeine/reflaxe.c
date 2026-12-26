package caxecraft.editor;

import caxecraft.editor.EditorTypes.EditorCommand;
import caxecraft.editor.EditorTypes.EditorValidationObservation;
import caxecraft.scenario.CaxeFlow.FlowRule;
import caxecraft.scenario.ScenarioId;

/**
	Removes one authored object with behavior that belongs to its trigger source.

	A trigger's enter and leave rules cannot run without that trigger. This module
	returns ordinary editor commands that remove those rules and the object in one
	atomic history entry. `RemoveObject` itself also takes the record of the object's
	name. Other rule references stay explicit, so object deletion does not silently
	remove behavior that another event source owns; `deletedObjectUse` finds them.
**/
/** One object removal and its trigger-owned rule removals. */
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
	Plan one object removal and each rule whose event source is that trigger.

	The object command remains last. If the object no longer exists, the atomic
	batch rejects without exposing the earlier rule removals.
**/
function deleteObjectWithConnectedRules(sourceId:ScenarioId, rules:Array<FlowRule>):EditorObjectDeletePlan {
	final commands:Array<EditorCommand> = [];
	for (rule in rules)
		switch rule.event {
			case EnterZone(id) | LeaveZone(id) if (id.text() == sourceId.text()):
				commands.push(RemoveRule(rule.id));
			case _:
		}
	commands.push(RemoveObject(sourceId));
	return {commands: commands};
}
