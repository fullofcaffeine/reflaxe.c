package caxecraft.editor;

import caxecraft.editor.EditorFlowAuthoring.EditorFlowAuthoringResult;
import caxecraft.editor.EditorFlowAuthoring.EditorFlowCardEdit;
import caxecraft.editor.EditorFlowAuthoring.editFlowCard;
import caxecraft.scenario.CaxeFlow.FlowEvent;
import caxecraft.scenario.CaxeFlow.FlowPredicate;
import caxecraft.scenario.CaxeFlow.FlowRule;
import caxecraft.scenario.Scenario;
import caxecraft.scenario.ScenarioId;
import caxecraft.scenario.ScenarioObject;

/**
	Keeps "I walk into the area" true for rules about areas.

	Why: the game reports an area for everyone who goes in or out, also for a character that
	stands in it when the level starts. A rule for the player therefore needs the condition
	that the player did it. A child does not think of this, because "I walk into" says it.

	How: a rule that a card makes gets this condition. The first card then reads "I walk
	into", and the condition has no card of its own. Without it, the card reads "somebody
	walks into". An edit of another part keeps the condition.
**/
/** True for the two events that the game reports for every actor. */
function isAreaEvent(event:FlowEvent):Bool
	return event.match(EnterZone(_) | LeaveZone(_));

/**
	The first card of a rule, with every fact that it says.

	"I walk into" is one choice for a child, but two facts in the level: the event and the
	condition that the player did it. Reading and writing both together keeps them in step.
**/
typedef EditorRuleBeginning = {
	final event:FlowEvent;

	/** True when only the player can start this rule about an area. Other events never use it. */
	final onlyPlayer:Bool;

	/** The conditions that the first card does not say. They have cards of their own. */
	final others:Array<FlowPredicate>;
}

/** Read a rule into its first card and the other conditions. */
function readBeginning(event:FlowEvent, predicate:FlowPredicate, scenario:Scenario):EditorRuleBeginning {
	final others = conditionsOf(predicate);
	final said = playerPart(event, predicate, scenario);
	if (said >= 0)
		others.splice(said, 1);
	return {event: event, onlyPlayer: said >= 0, others: others};
}

/** Write the condition of a rule from its first card and the other conditions. */
function writeBeginning(beginning:EditorRuleBeginning, scenario:Scenario):FlowPredicate {
	final all = beginning.others.copy();
	final player = beginning.onlyPlayer && isAreaEvent(beginning.event) ? playerStart(scenario) : null;
	if (player != null)
		all.unshift(EventActorIs(player));
	return all.length == 0 ? Always : all.length == 1 ? all[0] : All(all);
}

/** Return the condition of a new rule: the player for an area, and none for other events. */
function startCondition(event:FlowEvent, scenario:Scenario):FlowPredicate
	return writeBeginning({event: event, onlyPlayer: isAreaEvent(event), others: []}, scenario);

/**
	Return the position of the condition that "I walk into" says, or -1.

	The first one counts. A level text can repeat it, and the second one keeps its card.
**/
function playerPart(event:FlowEvent, predicate:FlowPredicate, scenario:Scenario):Int {
	if (isAreaEvent(event)) {
		final conditions = conditionsOf(predicate);
		for (index in 0...conditions.length)
			switch conditions[index] {
				case EventActorIs(actor) if (isPlayerId(actor, scenario)):
					return index;
				case _:
			}
	}
	return -1;
}

/**
	Give a rule another beginning.

	The facts of the old first card go, and the ones of the new card come. A new area starts
	for the player. Another area keeps who starts the rule. The other conditions stay, also
	one from the level text that says who did it.
**/
function changeBeginning(rule:FlowRule, event:FlowEvent, scenario:Scenario):EditorFlowAuthoringResult {
	final old = readBeginning(rule.event, rule.predicate, scenario);
	final predicate = writeBeginning({
		event: event,
		onlyPlayer: isAreaEvent(event) && (!isAreaEvent(rule.event) || old.onlyPlayer),
		others: old.others
	}, scenario);
	return switch editFlowCard(rule, ReplaceWhen(event)) {
		case FlowRuleAuthored(next): editFlowCard(next, ReplaceIf(predicate));
		case other: other;
	};
}

/** Plan the first condition with a card. What the first card says stays. */
function firstConditionEdit(rule:FlowRule, condition:FlowPredicate, scenario:Scenario):EditorFlowCardEdit {
	final old = readBeginning(rule.event, rule.predicate, scenario);
	return ReplaceIf(writeBeginning({event: old.event, onlyPlayer: old.onlyPlayer, others: [condition]}, scenario));
}

private function conditionsOf(predicate:FlowPredicate):Array<FlowPredicate>
	return switch predicate {
		case Always: [];
		case All(children): children.copy();
		case single: [single];
	};

private function playerStart(scenario:Scenario):Null<ScenarioId> {
	for (object in scenario.objects)
		if (object.placement.match(PlayerSpawn(_)))
			return object.id;
	return null;
}

/** True when this ID is the start of the player. */
function isPlayerId(id:ScenarioId, scenario:Scenario):Bool {
	for (object in scenario.objects)
		if (object.id.text() == id.text())
			return object.placement.match(PlayerSpawn(_));
	return false;
}
