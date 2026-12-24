package caxecraft.qa;

import caxecraft.content.CampaignManifest;
import caxecraft.content.CampaignRuntime.loadCampaignLevel;
import caxecraft.content.CampaignRuntime.loadCampaignManifest;
import caxecraft.content.ContentPackageStore;
import caxecraft.content.LoadedContentGeneration.ContentGenerationId;
import caxecraft.content.RuntimeContentGeneration.loadRuntimeContent;
import caxecraft.content.RuntimeContentPack.RuntimeContentRegistry;
import caxecraft.domain.EntityId;
import caxecraft.domain.Vitals.MAX_HEALTH;
import caxecraft.scenario.CaxeFlow.FlowEvent;
import caxecraft.scenario.CaxeFlow.FlowEventContext;
import caxecraft.scenario.CaxeFlow.FlowEventPosition;
import caxecraft.scenario.CaxeFlowEventRegistry.flowEventContextMatches;
import caxecraft.scenario.CaxeFlowEventRegistry.flowEventOccurrence;
import caxecraft.scenario.CaxeFlowExecutor;
import caxecraft.scenario.CaxeFlowSnapshot;
import caxecraft.scenario.Scenario;
import caxecraft.scenario.ScenarioId;
import caxecraft.scenario.ScenarioLexer;
import caxecraft.scenario.ScenarioParser;
import caxecraft.scenario.ScenarioValidator;

/**
 * Proves that no order of play can lock a player inside a campaign level.
 *
 * A level is a set of rules, and a curious player can take an item or use a
 * control long before the goal that asks for it. This probe loads every level
 * of the real campaign and plays its rules in every possible order. It fails
 * when a level can reach a state with no way to finish it, or a state with two
 * goals at once, which shows the player a goal that is already done.
 *
 * The search ignores walls and distance on purpose: a player can build over a
 * wall, so a rule must not depend on one. It is an Eval-only content check.
 */
/** One thing that a player can do. An item or enemy exists only once. */
private typedef PlayerDeed = {
	final name:String;
	final event:FlowEvent;
	final onlyOnce:Bool;
}

/** One distinct rule state, the deeds already spent, and how play got here. */
private typedef VisitedState = {
	final snapshot:CaxeFlowSnapshot;
	final spent:Array<Bool>;
	final cameFrom:Int;
	final deed:String;
	final finished:Bool;
}

/** One authored story promise that the general search cannot see. */
private typedef StoryCheck = {
	final level:String;
	final deeds:Array<String>;
	final goal:String;
	final lastDialogue:String;
}

/**
 * What the player must see after an unusual order: the goal and the last words.
 * These few lines keep the text honest, for example nobody may ask for a
 * lantern that the player already carries.
 */
private final STORY_CHECKS:Array<StoryCheck> = [
	{
		level: "frostmere",
		deeds: [
			"caxecraft:lantern",
			"guide.nia",
			"snow.winch",
			"signal.wave",
			"signal.forge",
			"signal.flame",
			"guide.nia"
		],
		goal: "objective.seek-ashfall",
		lastDialogue: "dialogue.nia.ashfall"
	},
	{
		level: "frostmere",
		deeds: ["caxecraft:lantern", "ashfall.beacon"],
		goal: "objective.ask-nia",
		lastDialogue: "dialogue.beacon.marks"
	},
	{
		level: "frostmere",
		deeds: [
			"signal.wave",
			"signal.forge",
			"signal.flame",
			"snow.winch",
			"signal.wave",
			"guide.nia"
		],
		goal: "objective.recover-lantern",
		lastDialogue: "dialogue.nia.lantern"
	},
	{
		level: "ashfall",
		deeds: [
			"guide.nia",
			"ash.river-sluice",
			"ash.root-brace",
			"ash.bridge-beacon",
			"guide.nia"
		],
		goal: "objective.cool-anchors",
		lastDialogue: "dialogue.nia.ashfall"
	}
];

/** Stop a runaway search with a clear failure instead of a slow test. */
private inline final MAXIMUM_STATES:Int = 60000;

function main():Void {
	final store = switch ContentPackageStore.open(".", "caxecraft-campaign", ContentPackageStore.MAXIMUM_PACKAGE_BYTES) {
		case PackageStoreOpened(value): value;
		case PackageStoreRejected(error): throw 'content package rejected: $error';
	};
	final registry = switch loadRuntimeContent(store, ContentGenerationId.fromSequence(1), {
		entityId: EntityId.fromValidatedStorageCode(1),
		initialHealth: MAX_HEALTH
	}) {
		case RuntimeContentReady(value): value.registry();
		case RuntimeContentRejected(error): throw 'runtime content rejected: $error';
	};
	final campaign = switch loadCampaignManifest(store, "campaigns/first-adventure/campaign.json") {
		case CampaignPackageReady(value): value;
		case CampaignPackageRejected(error): throw 'campaign rejected: $error';
	};
	final problems:Array<String> = [];
	for (index in 0...campaign.levelCount()) {
		final level = campaign.levelAt(index);
		final name = level.id.text();
		switch loadCampaignLevel(store, level, ContentGenerationId.fromSequence(2), registry, registry, {
			entityId: EntityId.fromValidatedStorageCode(1),
			initialHealth: MAX_HEALTH,
			aquaticProfile: registry.defaultAquaticProfile()
		}) {
			case CampaignLevelReady(_):
			case CampaignLevelRejected(error):
				problems.push('$name: the game cannot load this level: $error');
				continue;
		}
		final scenario = readScenario(store, level.logicalPath, registry);
		exploreEveryOrder(name, scenario, registry, problems);
		for (check in STORY_CHECKS)
			if (check.level == name)
				checkStory(check, scenario, registry, problems);
	}
	for (problem in problems)
		Sys.println(problem);
	if (problems.length > 0)
		Sys.exit(1);
	Sys.println('campaign-any-order: ${campaign.levelCount()} levels can be finished after every order of play');
}

/** Read the typed rules from the same package bytes that the game loads. */
private function readScenario(store:ContentPackageStore, path:String, registry:RuntimeContentRegistry):Scenario {
	final bytes = switch store.read(path) {
		case PackageBytesRead(value): value.bytes;
		case PackageBytesRejected(error): throw '$path: $error';
	};
	return switch ScenarioLexer.read(bytes) {
		case ReadOk(records): switch ScenarioParser.parse(records) {
				case ReadOk(parsed): switch ScenarioValidator.validate(parsed, registry) {
						case ReadOk(scenario): scenario;
						case ReadError(errors): throw '$path: $errors';
					}
				case ReadError(errors): throw '$path: $errors';
			}
		case ReadError(errors): throw '$path: $errors';
	};
}

/** List the deeds that at least one rule of this level listens to. */
private function deedsOf(scenario:Scenario):Array<PlayerDeed> {
	final deeds:Array<PlayerDeed> = [];
	for (rule in scenario.flow.rules) {
		final deed:Null<PlayerDeed> = switch rule.event {
			case EnterZone(id) | LeaveZone(id) | Interact(id): {name: id.text(), event: rule.event, onlyOnce: false};
			case ItemCollected(item): {name: item.text(), event: rule.event, onlyOnce: true};
			case EntityDefeated(id): {name: id.text(), event: rule.event, onlyOnce: true};
			case UseItem(item): {name: item.text(), event: rule.event, onlyOnce: false};
			case _: null;
		};
		if (deed != null && !Lambda.exists(deeds, known -> Type.enumEq(known.event, deed.event) || sameSource(known, deed)))
			deeds.push(deed);
	}
	return deeds;
}

/** IDs are objects, so two rules can hold equal but distinct event values. */
private function sameSource(left:PlayerDeed, right:PlayerDeed):Bool
	return left.name == right.name && Type.enumIndex(left.event) == Type.enumIndex(right.event);

/** What one deed showed the player. */
private typedef DeedResult = {
	final leftLevel:Bool;
	final lastDialogue:Null<String>;
}

/** Do one deed, then let every rule that it started come to rest. */
private function perform(executor:CaxeFlowExecutor, scenario:Scenario, deed:PlayerDeed):DeedResult {
	final player = playerOf(scenario);
	final nowhere:FlowEventPosition = {xMilli: 0, yMilli: 0, zMilli: 0};
	final contexts:Array<FlowEventContext> = [
		ActorEventContext(player),
		SpatialEventContext(player, nowhere, nowhere, false),
		NoEventContext
	];
	final context = Lambda.find(contexts, candidate -> flowEventContextMatches(deed.event, candidate));
	var events = [flowEventOccurrence(deed.event, context)];
	var leftLevel = false;
	var lastDialogue:Null<String> = null;
	do {
		final result = executor.runTick({events: events, positions: []});
		if (result.diagnostics.length > 0)
			throw '${scenario.id.text()}: ${deed.name}: ${result.diagnostics}';
		for (event in result.presentation)
			switch event {
				case CampaignExitRequested(_):
					leftLevel = true;
				case DialogueRequested(id):
					lastDialogue = id.text();
				case _:
			}
		events = [];
	} while (executor.snapshot().deferred.length > 0);
	return {leftLevel: leftLevel, lastDialogue: lastDialogue};
}

private function playerOf(scenario:Scenario):ScenarioId {
	for (object in scenario.objects)
		switch object.placement {
			case PlayerSpawn(_):
				return object.id;
			case _:
		}
	throw '${scenario.id.text()}: no player';
}

/** Visit every reachable rule state, then walk back from the finished ones. */
private function exploreEveryOrder(name:String, scenario:Scenario, registry:RuntimeContentRegistry, problems:Array<String>):Void {
	final deeds = deedsOf(scenario);
	final executor = new CaxeFlowExecutor(scenario, registry);
	final states:Array<VisitedState> = [
		{
			snapshot: executor.snapshot(),
			spent: [for (_ in deeds) false],
			cameFrom: -1,
			deed: "",
			finished: false
		}
	];
	final known:Map<String, Int> = [stateKey(states[0], scenario) => 0];
	final arrivals:Array<Array<Int>> = [[]];
	var twoGoals = false;
	var next = 0;
	while (next < states.length) {
		final here = next++;
		final state = states[here];
		final goals = [
			for (goal in state.snapshot.state.objectives)
				if (goal.state == Active) goal.id.text()
		];
		if (goals.length > 1 && !twoGoals) {
			twoGoals = true;
			problems.push('$name: two goals at once (${goals.join(", ")}) after ${history(states, here)}');
		}
		if (state.finished)
			continue;
		for (index in 0...deeds.length) {
			if (state.spent[index])
				continue;
			if (!executor.restore(state.snapshot))
				throw '$name: a snapshot of this level was rejected';
			final leftLevel = perform(executor, scenario, deeds[index]).leftLevel;
			final snapshot = executor.snapshot();
			final spent = state.spent.copy();
			spent[index] = deeds[index].onlyOnce;
			final candidate:VisitedState = {
				snapshot: snapshot,
				spent: spent,
				cameFrom: here,
				deed: deeds[index].name,
				finished: leftLevel || !Lambda.exists(snapshot.state.objectives, goal -> goal.state == Active)
			};
			final key = stateKey(candidate, scenario);
			var target = known.get(key);
			if (target == null) {
				target = states.length;
				if (target >= MAXIMUM_STATES)
					throw '$name: more than $MAXIMUM_STATES rule states';
				known.set(key, target);
				states.push(candidate);
				arrivals.push([]);
			}
			arrivals[target].push(here);
		}
	}
	final canFinish = [for (state in states) state.finished];
	final queue = [for (index in 0...states.length) if (states[index].finished) index];
	while (queue.length > 0)
		for (source in arrivals[queue.pop()])
			if (!canFinish[source]) {
				canFinish[source] = true;
				queue.push(source);
			}
	for (index in 0...states.length)
		if (!canFinish[index]) {
			problems.push('$name: the player cannot finish after ${history(states, index)}');
			break;
		}
}

/** The deeds from the start of the level to one state, in order. */
private function history(states:Array<VisitedState>, index:Int):String {
	final names:Array<String> = [];
	while (states[index].cameFrom >= 0) {
		names.unshift(states[index].deed);
		index = states[index].cameFrom;
	}
	return names.join(" > ");
}

/** Equal keys behave the same from now on. Time and object places do not matter. */
private function stateKey(state:VisitedState, scenario:Scenario):String {
	final parts:Array<String> = [state.finished ? "end" : "play", state.spent.join("")];
	for (variable in state.snapshot.state.variables)
		parts.push(Std.string(variable.value));
	for (object in state.snapshot.state.objects)
		if (object.state != null)
			parts.push(object.active + object.state.text());
	for (goal in state.snapshot.state.objectives)
		parts.push(Std.string(goal.state));
	// A rule that repeats does not remember anything. The history has one record
	// for each rule, in the order of the level file.
	for (index in 0...scenario.flow.rules.length)
		switch scenario.flow.rules[index].repeat {
			case Repeat:
			case _:
				parts.push(state.snapshot.ruleHistory[index].hasFired ? "1" : "0");
		}
	return parts.join(",");
}

/** Play one authored order and compare the goal and last words with the story. */
private function checkStory(check:StoryCheck, scenario:Scenario, registry:RuntimeContentRegistry, problems:Array<String>):Void {
	final executor = new CaxeFlowExecutor(scenario, registry);
	final deeds = deedsOf(scenario);
	var lastDialogue:Null<String> = null;
	for (name in check.deeds) {
		final deed = Lambda.find(deeds, candidate -> candidate.name == name);
		if (deed == null)
			throw '${check.level}: no rule listens to $name';
		final spoken = perform(executor, scenario, deed).lastDialogue;
		if (spoken != null)
			lastDialogue = spoken;
	}
	final goals = [
		for (goal in executor.snapshot().state.objectives)
			if (goal.state == Active) goal.id.text()
	].join(", ");
	if (goals != check.goal || lastDialogue != check.lastDialogue)
		problems.push('${check.level}: after ${check.deeds.join(" > ")} the player sees goal $goals and $lastDialogue, not ${check.goal} and ${check.lastDialogue}');
}
