package caxecraft.qa;

import caxecraft.content.RuntimeContentPack;
import caxecraft.content.RuntimeContentPack.RuntimeContentPackResult;
import caxecraft.content.RuntimeContentPack.RuntimeContentRegistry;
import caxecraft.editor.EditorAreaRule.changeBeginning;
import caxecraft.editor.EditorAreaRule.firstConditionEdit;
import caxecraft.editor.EditorAreaRule.isAreaEvent;
import caxecraft.editor.EditorAreaRule.writeBeginning;
import caxecraft.editor.EditorFlowAuthoring.editFlowCard;
import caxecraft.editor.EditorNewRule.newRuleWithWords;
import caxecraft.editor.EditorRuleCards.EditorRuleSentence;
import caxecraft.editor.EditorRuleCards.editorRuleSentences;
import caxecraft.editor.EditorRuleCards.withoutRuleCondition;
import caxecraft.editor.EditorSession;
import caxecraft.editor.EditorTypes;
import caxecraft.editor.EditorTypes.EditorCommand;
import caxecraft.gameplay.Inventory;
import caxecraft.qa.EditorRuleCardChecks.withObjects;
import caxecraft.qa.EditorRuleCardChecks.withRules;
import caxecraft.qa.KeyDoorProbe.withAmberKey;
import caxecraft.qa.LevelProblemProbe.ProblemPlay;
import caxecraft.qa.LevelProblemProbe.openProbeLevel;
import caxecraft.scenario.CaxeFlow.FlowEvent;
import caxecraft.scenario.CaxeFlow.FlowPredicate;
import caxecraft.scenario.CaxeFlow.FlowRule;
import caxecraft.scenario.CaxeFlowEventRegistry.allFlowEventDescriptors;
import caxecraft.scenario.CaxeFlowEventRegistry.flowEventDescriptor;
import caxecraft.scenario.CaxeFlowEventRegistry.flowEventSupportsActor;
import caxecraft.scenario.ContentId;
import caxecraft.scenario.LocaleId;
import caxecraft.scenario.Scenario;
import caxecraft.scenario.ScenarioId;
import caxecraft.scenario.ScenarioObject;
import caxecraft.scenario.ScenarioWriter;
import haxe.io.Bytes;
import sys.io.File;

/**
	Proves that a new rule about an area waits for the player.

	Why: the game also reports an area for a character that stands in it. A rule that happens
	one time would then be used up before the child arrives, and the level looks broken.

	How: the test makes the rule as the editor does, around a character, and plays the level
	with the real session. The same rule without its condition must fail the same way of
	playing, so the test shows that it can see the fault.
**/
private final AREA = new ScenarioId("zone.garden");

private final ENEMY = new ScenarioId("enemy.table");
private final TIMER = new ScenarioId("timer.table");
private final NOTE = new ScenarioId("note.table");
private final EXIT = new ScenarioId("exit.table");
private final EN = new LocaleId("en");

/** Run all checks and return their number. */
function checkAreaRules():Int {
	final pack = withAmberKey(File.getBytes("packs/caxecraft/base/content.json"));
	final registry = switch pack == null ? null : RuntimeContentPack.decode(pack) {
		case RuntimeContentPackReady(value): value;
		case _: throw "the content for an area is damaged";
	};
	for (event in [EnterZone(AREA), LeaveZone(AREA)]) {
		final level = levelWithRule(event, registry);
		require(plays(level, registry, event), "a new rule about an area does not wait for the player");
		// The character of this level stands still, so it goes in at the start but never out.
		if (event.match(EnterZone(_)))
			require(!plays(withPredicate(level, Always), registry, event), "the test cannot see a rule that a character starts");
		checkCards(level, event);
	}
	checkEveryBeginning(levelWithRule(EnterZone(AREA), registry), registry);
	return 5;
}

/** The player part has no card, stays beside a new condition, and stays after its removal. */
private function checkCards(level:Scenario, event:FlowEvent):Void {
	final rule = newRule(level);
	require(readable(level).always && readable(level).cards.length == 2, "the player part of an area shows as a card");
	require(readable(level).cards[0].text.match(SentenceCard(EnterMessage | LeaveMessage, _)), "an area rule of the player does not say I");
	require(readable(withPredicate(level, Always)).cards[0].text.match(SentenceCard(SomebodyEntersMessage | SomebodyLeavesMessage, _)),
		"an area rule of everybody says I");
	final wish = ModeIs(Creative);
	final edited = switch editFlowCard(rule, firstConditionEdit(rule, wish, level)) {
		case FlowRuleAuthored(next): next.predicate;
		case _: throw "an area rule takes no condition";
	};
	final conditional = readable(withPredicate(level, edited));
	require(edited.match(All([EventActorIs(_), ModeIs(Creative)])) && !conditional.always && conditional.cards.length == 3,
		"a new condition lost the player part of an area");
	require(conditional.cards[1].word == OnlyIfWord && conditional.cards[1].part.match(ConditionPart(1)),
		"the first shown condition has another word or place");
	final kept = withoutRuleCondition(edited, 1);
	require(kept != null && Type.enumEq(kept, rule.predicate), "a removed condition took the player part of an area with it");
	// A condition about somebody else is a fact that the first card does not say.
	require(readable(withPredicate(level, EventActorIs(new ScenarioId("guide.nia")))).cards.length == 3, "a condition about a character is hidden");
}

/**
	Change every kind of beginning to every other kind, as the panel of cards does.

	Each step must leave a valid level, show no card that the child did not make, and start
	an area only for the player. The table asks the registry of events for its kinds, so a new
	kind of event cannot be forgotten.
**/
private function checkEveryBeginning(level:Scenario, registry:RuntimeContentRegistry):Void {
	final full = withEveryFact(level);
	final beginnings:Array<FlowEvent> = [
		EnterZone(AREA),
		LeaveZone(AREA),
		Interact(new ScenarioId("guide.nia")),
		Interact(new ScenarioId("lock.vault")),
		BlockChanged(AREA, new ContentId("caxecraft:bedrock")),
		UseItem(new ContentId("caxecraft:amber-key")),
		ItemCollected(new ContentId("caxecraft:amber-key")),
		EntityDefeated(ENEMY),
		TimerExpired(TIMER),
		ObjectiveChanged(new ScenarioId("objective.open-door")),
		StateChanged(NOTE),
		LevelEntered(level.id),
		CampaignExitRequested(EXIT)
	];
	for (descriptor in allFlowEventDescriptors()) {
		final listed = beginnings.filter(event -> flowEventDescriptor(event).id == descriptor.id).length > 0;
		// No content pack has a signal yet, so the editor cannot offer this beginning.
		require(listed != (descriptor.id == SignalEvent), 'the table of beginnings misses ${descriptor.traceName}');
	}
	// Many pairs end in the same level, and each level needs only one full check.
	final checked:Map<String, Bool> = [];
	final wish = ModeIs(Creative);
	for (from in beginnings)
		for (to in beginnings) {
			final place = '${flowEventDescriptor(from).traceName} to ${flowEventDescriptor(to).traceName}';
			final plain = begins(full, from);
			for (step in [plain, begins(plain, to), begins(begins(plain, to), from)]) {
				final rule = newRule(step);
				requireValid(step, registry, checked, place);
				require(readable(step).cards.length == 2 && readable(step).always, '$place: a card appeared that nobody made');
				require(isAreaEvent(rule.event) ? rule.predicate.match(EventActorIs(_)) : rule.predicate.match(Always),
					'$place: somebody else than the player starts the rule');
			}
			// A condition that the child made stays, alone and beside another one.
			for (count in [1, 2]) {
				final kept = begins(withPredicate(plain, writeBeginning({
					event: from,
					onlyPlayer: isAreaEvent(from),
					others: [for (_ in 0...count) wish]
				}, full)), to);
				requireValid(kept, registry, checked, place);
				require(readable(kept).cards.length == 2 + count, '$place: a condition is lost or came from nowhere');
			}
			// The level text can say who did it beside another event. That card stays as it is.
			if (!isAreaEvent(from) && flowEventSupportsActor(from)) {
				final written = begins(withPredicate(plain, EventActorIs(new ScenarioId("player.start"))), to);
				final shown = isAreaEvent(to) ? begins(written, from) : written;
				require(newRule(shown).predicate.match(EventActorIs(_)) && readable(shown).cards.length == 3,
					'$place: a condition from the level text disappeared');
			}
		}
	// A rule for everybody from the level text stays one at the other side of the area.
	final open = withPredicate(level, Always);
	for (event in [EnterZone(AREA), LeaveZone(AREA)])
		require(newRule(begins(open, event)).predicate.match(Always), "another side of the area changed who starts the rule");
}

/** Change the first card of the area rule. */
private function begins(level:Scenario, event:FlowEvent):Scenario {
	final next = switch changeBeginning(newRule(level), event, level) {
		case FlowRuleAuthored(rule): rule;
		case _: throw "a rule takes no other beginning";
	};
	return withRules(level, [for (rule in level.flow.rules) rule.id.text() == next.id.text() ? next : rule]);
}

private function requireValid(level:Scenario, registry:RuntimeContentRegistry, checked:Map<String, Bool>, place:String):Void {
	final bytes = ScenarioWriter.write(level);
	final text = bytes.toString();
	if (checked.exists(text))
		return;
	checked.set(text, true);
	switch openLevel(bytes, registry).validate() {
		case ValidationPassed(_):
		case ValidationFailed(problems):
			throw '$place: the level is invalid: $problems';
		case ValidationBlocked(_):
			throw '$place: the level cannot be checked';
	}
}

/** Give the level an enemy, a clock, a note, and an exit, so that each event has something to name. */
private function withEveryFact(level:Scenario):Scenario {
	final steps = new ScenarioId("sequence.steps");
	final facts:FlowRule = {
		id: new ScenarioId("rule.facts"),
		priority: 0,
		repeat: Once,
		event: LevelEntered(level.id),
		predicate: Always,
		actions: [Schedule(TIMER, 20, steps, []), RequestCampaignExit(EXIT)]
	};
	final enemy:ScenarioObject = {
		id: ENEMY,
		tags: [],
		placement: Entity(new ContentId("caxecraft:mossling"), {
			xMilli: 12500,
			yMilli: 1000,
			zMilli: 12500,
			yawDegrees: 0
		})
	};
	final full = withObjects(level, level.objects.concat([enemy]));
	return {
		formatVersion: full.formatVersion,
		requiredFeatures: full.requiredFeatures,
		optionalFeatures: full.optionalFeatures,
		id: full.id,
		assetPack: full.assetPack,
		messages: full.messages,
		title: full.title,
		mode: full.mode,
		environment: full.environment,
		world: full.world,
		objects: full.objects,
		story: full.story,
		flow: {
			variables: [{id: NOTE, scope: Map, initial: Flag(false)}],
			sequences: [{id: steps, parameters: [], actions: []}],
			rules: full.flow.rules.concat([facts])
		},
		extensions: full.extensions
	};
}

/** True when nobody but the player starts the rule, and the player still can. */
private function plays(level:Scenario, registry:RuntimeContentRegistry, event:FlowEvent):Bool {
	final active = openProbeLevel(ScenarioWriter.write(level), registry, 1);
	if (active == null)
		throw "the level with an area does not start";
	final play = new ProblemPlay(active.session(), Inventory.fromStacks(0, []));
	final words = switch newRule(level).actions[0] {
		case ShowDialogue(id): id.text();
		case _: throw "a new rule shows no words";
	};
	var early = false;
	final stepped = () -> play.step().flow;
	final opens = () -> {
		final flow = stepped();
		var found = false;
		if (flow != null)
			for (shown in flow.presentation)
				if (shown.match(DialogueRequested(_)) && Std.string(shown).indexOf(words) >= 0)
					found = true;
		return found;
	};
	for (_ in 0...5)
		if (opens())
			early = true;
	final away = () -> require(play.place(1.5, 1.0, 3.5), "the player cannot stand outside the area");
	require(play.place(7.5, 1.0, 7.5), "the player cannot stand in the area");
	final entered = opens();
	away();
	final left = opens();
	return !early && (event.match(EnterZone(_)) ? entered && !left : left && !entered);
}

/** Put an area around a character and make the rule with the commands of the editor. */
private function levelWithRule(event:FlowEvent, registry:RuntimeContentRegistry):Scenario {
	final session = openLevel(File.getBytes("test/fixtures/caxemap/runtime-key-door.caxemap"), registry);
	final area:EditorCommand = PutObject({
		id: AREA,
		tags: [],
		placement: TriggerZone({origin: {x: 7, y: 1, z: 7}, size: {width: 3, height: 3, depth: 3}})
	});
	apply(session, [area]);
	final plan = newRuleWithWords(event, SpeaksWords(new ScenarioId("guide.nia")), "Welcome!", session.draftSnapshot());
	if (plan == null)
		throw "an area rule has no plan";
	apply(session, plan.commands);
	return session.draftSnapshot();
}

private function openLevel(source:Bytes, registry:RuntimeContentRegistry):EditorSession
	return switch EditorSession.openBytes(source, registry) {
		case EditorOpened(value): value;
		case EditorOpenRejected(error): throw 'the level for an area did not open: $error';
	};

private function apply(session:EditorSession, commands:Array<EditorCommand>):Void
	require(session.mutate({baseRevision: session.revision(), mutation: ApplyBatch(commands)}).match(MutationApplied(_, _, _, _, _, _)),
		"the level refused an area or its rule");

private function newRule(level:Scenario):FlowRule {
	for (rule in level.flow.rules)
		if (rule.id.text() == "editor.rule.n1")
			return rule;
	throw "the level lost its area rule";
}

private function readable(level:Scenario):EditorRuleSentence {
	final wanted = newRule(level).id.text();
	for (sentence in editorRuleSentences(level, EN))
		if (sentence.rule.ruleId.text() == wanted)
			return sentence;
	throw "an area rule has no cards";
}

/** Return the level with another condition on its area rule. */
private function withPredicate(level:Scenario, predicate:FlowPredicate):Scenario {
	final rule = newRule(level);
	final changed:FlowRule = {
		id: rule.id,
		priority: rule.priority,
		repeat: rule.repeat,
		event: rule.event,
		predicate: predicate,
		actions: rule.actions
	};
	return withRules(level, [
		for (other in level.flow.rules)
			other.id.text() == rule.id.text() ? changed : other
	]);
}

private function require(condition:Bool, message:String):Void
	if (!condition)
		throw message;
