package caxecraft.editor;

import caxecraft.editor.EditorCharacterTalk.characterTalk;
import caxecraft.editor.EditorCharacterTalk.copyCharacterTalk;
import caxecraft.editor.EditorPlacement.talkRule;
import caxecraft.editor.EditorTypes.EditorCommand;
import caxecraft.scenario.CaxeFlow.FlowEvent;
import caxecraft.scenario.CaxeFlow.FlowRule;
import caxecraft.scenario.CaxeFlowCopy.copyFlowActions;
import caxecraft.scenario.CaxeFlowCopy.copyFlowPredicate;
import caxecraft.scenario.Scenario;
import caxecraft.scenario.ScenarioGeometry.ScenarioTransform;
import caxecraft.scenario.ScenarioGeometry.VoxelBounds;
import caxecraft.scenario.ScenarioId;
import caxecraft.scenario.ScenarioObject;
import caxecraft.scenario.ScenarioObject.ObjectPlacement;

/**
	Copies one authored object without creating a second editor-only model.

	The helper reads canonical CAXEMAP objects and returns the ordinary
	`PutObject` command already owned by `EditorSession`. It deep-copies record
	and array containers so later edits cannot mutate the source through aliases.
**/
/** One fresh identity paired with the canonical command that creates it. */
typedef EditorObjectDuplicate = {
	final id:ScenarioId;
	final command:EditorCommand;
}

/** One normal duplicate gesture, including the rules of a trigger or the talk of a character. */
typedef EditorObjectDuplicatePlan = {
	final id:ScenarioId;
	final commands:Array<EditorCommand>;
}

/**
	Copy one exact object in place, or return `null` when its ID is absent.

	Copy-in-place is deliberate: it cannot fail at a world edge and commits as
	one history entry. The editor selects the copy so existing movement controls
	can place it immediately.
**/
function duplicateObject(sourceId:ScenarioId, objects:Array<ScenarioObject>):Null<EditorObjectDuplicate> {
	final source = findObject(sourceId, objects);
	if (source == null)
		return null;
	final id = nextCopyId(source.id, objects);
	return {
		id: id,
		command: PutObject({
			id: id,
			tags: source.tags.copy(),
			placement: copyPlacement(source.placement)
		})
	};
}

/**
	Duplicate an object with the rules of a trigger volume or the talk of a character.

	Only the WHEN source changes to the copied trigger. Predicate and action
	references retain their original meaning, and every copied rule receives a
	fresh stable ID. A character gets its own words and one plain rule that opens them.
	So the copy always speaks, and new words for it do not change the source. Other
	objects produce the ordinary one-command plan.
**/
function duplicateObjectWithConnectedRules(sourceId:ScenarioId, scenario:Scenario):Null<EditorObjectDuplicatePlan> {
	final rules = scenario.flow.rules;
	final duplicate = duplicateObject(sourceId, scenario.objects);
	if (duplicate == null)
		return null;
	final commands:Array<EditorCommand> = [duplicate.command];
	for (rule in rules) {
		final copiedEvent:Null<FlowEvent> = switch rule.event {
			case EnterZone(id) if (id.text() == sourceId.text()): EnterZone(duplicate.id);
			case LeaveZone(id) if (id.text() == sourceId.text()): LeaveZone(duplicate.id);
			case _: null;
		};
		if (copiedEvent != null)
			commands.push(PutRule({
				id: nextCopiedRuleId(rule.id, rules, commands),
				priority: rule.priority,
				repeat: rule.repeat,
				event: copiedEvent,
				predicate: copyFlowPredicate(rule.predicate),
				actions: copyFlowActions(rule.actions)
			}));
	}
	final talk = characterTalk(sourceId, scenario);
	if (talk == null)
		return {id: duplicate.id, commands: commands};
	final words = copyCharacterTalk(talk.dialogue, sourceId, duplicate.id, scenario);
	commands[0] = withWords(duplicate.command, words.id);
	for (command in words.commands)
		commands.push(command);
	// A condition of the source can keep a copy silent for the whole level, so it stays out.
	final ruleSource = talk.rules.length == 0 ? new ScenarioId("editor.rule.talk") : talk.rules[0].id;
	commands.push(talkRule(nextCopiedRuleId(ruleSource, rules, commands), duplicate.id, words.id));
	return {id: duplicate.id, commands: commands};
}

/** Let the copied character name its own words. */
private function withWords(command:EditorCommand, words:ScenarioId):EditorCommand
	return switch command {
		case PutObject(object):
			switch object.placement {
				case Npc(npcType, _, transform): PutObject({id: object.id, tags: object.tags, placement: Npc(npcType, words, transform)});
				case _: command;
			}
		case _: command;
	};

/** Find one object by semantic ID without trusting a presentation index. */
private function findObject(expected:ScenarioId, objects:Array<ScenarioObject>):Null<ScenarioObject> {
	final text = expected.text();
	for (object in objects)
		if (object.id.text() == text)
			return object;
	return null;
}

/** Choose the first positive source-derived copy ID absent from the draft. */
private function nextCopyId(sourceId:ScenarioId, objects:Array<ScenarioObject>):ScenarioId {
	// A CAXEMAP ID segment must start with a lowercase letter. Keep `n` before
	// the counter so every generated identity remains valid after save/reload.
	final prefix = sourceId.text() + ".copy.n";
	var number = 1;
	while (hasObjectId(prefix + number, objects))
		number++;
	return new ScenarioId(prefix + number);
}

/** Choose a rule ID absent from both the draft and this atomic copy plan. */
private function nextCopiedRuleId(sourceId:ScenarioId, rules:Array<FlowRule>, commands:Array<EditorCommand>):ScenarioId {
	final prefix = sourceId.text() + ".copy.n";
	var number = 1;
	while (hasRuleId(prefix + number, rules, commands))
		number++;
	return new ScenarioId(prefix + number);
}

/** True when a source or already planned rule owns one exact identity. */
private function hasRuleId(expected:String, rules:Array<FlowRule>, commands:Array<EditorCommand>):Bool {
	for (rule in rules)
		if (rule.id.text() == expected)
			return true;
	for (command in commands)
		switch command {
			case PutRule(rule) if (rule.id.text() == expected):
				return true;
			case _:
		}
	return false;
}

/** True when any placement role already owns one exact semantic identity. */
private function hasObjectId(expected:String, objects:Array<ScenarioObject>):Bool {
	for (object in objects)
		if (object.id.text() == expected)
			return true;
	return false;
}

/** Deep-copy every closed placement role while preserving its semantic links. */
private function copyPlacement(placement:ObjectPlacement):ObjectPlacement {
	return switch placement {
		case PlayerSpawn(transform): PlayerSpawn(copyTransform(transform));
		case Checkpoint(transform): Checkpoint(copyTransform(transform));
		case Item(itemType, quantity, transform): Item(itemType, quantity, copyTransform(transform));
		case Entity(entityType, transform): Entity(entityType, copyTransform(transform));
		case Npc(npcType, dialogue, transform): Npc(npcType, dialogue, copyTransform(transform));
		case Prefab(prefabType, transform): Prefab(prefabType, copyTransform(transform));
		case TriggerZone(bounds): TriggerZone(copyBounds(bounds));
		case StatefulObject(objectType, initialState, transform): StatefulObject(objectType, initialState, copyTransform(transform));
	};
}

/** Copy one millimeter transform into a separately owned record. */
private function copyTransform(value:ScenarioTransform):ScenarioTransform
	return {
		xMilli: value.xMilli,
		yMilli: value.yMilli,
		zMilli: value.zMilli,
		yawDegrees: value.yawDegrees
	};

/** Copy nested trigger records so resizing the copy cannot resize the source. */
private function copyBounds(value:VoxelBounds):VoxelBounds
	return {
		origin: {x: value.origin.x, y: value.origin.y, z: value.origin.z},
		size: {width: value.size.width, height: value.size.height, depth: value.size.depth}
	};
