package caxecraft.qa;

import caxecraft.app.HudLayout.hudWrappedTextFits;
import caxecraft.content.CampaignManifest;
import caxecraft.content.CampaignRuntime.loadCampaignLevel;
import caxecraft.content.CampaignRuntime.loadCampaignManifest;
import caxecraft.content.ContentPackageStore;
import caxecraft.content.LoadedContentGeneration.ContentGenerationId;
import caxecraft.content.RuntimeContentGeneration.loadRuntimeContent;
import caxecraft.content.RuntimeContentPack.RuntimeContentRegistry;
import caxecraft.domain.ActorControllerPhase;
import caxecraft.domain.Aquatics.input as aquaticInput;
import caxecraft.domain.CharacterDamagePolicy;
import caxecraft.domain.CharacterPhysics.body as characterBody;
import caxecraft.domain.EntityId;
import caxecraft.domain.GameSession;
import caxecraft.domain.Vitals.MAX_HEALTH;
import caxecraft.gameplay.Inventory;
import caxecraft.scenario.CaxeFlow.FlowEvent;
import caxecraft.scenario.CaxeFlow.FlowEventContext;
import caxecraft.scenario.CaxeFlow.FlowEventPosition;
import caxecraft.scenario.CaxeFlowEventRegistry.flowEventContextMatches;
import caxecraft.scenario.CaxeFlowEventRegistry.flowEventOccurrence;
import caxecraft.scenario.CaxeFlowExecutor;
import caxecraft.scenario.CaxeFlowSnapshot;
import caxecraft.scenario.Scenario;
import caxecraft.scenario.ScenarioGeometry.VoxelBounds;
import caxecraft.scenario.ScenarioId;
import caxecraft.scenario.ScenarioLexer;
import caxecraft.scenario.ScenarioMessages.ScenarioMessageCatalog;
import caxecraft.scenario.ScenarioParser;
import caxecraft.scenario.ScenarioStory.ScenarioDialogue;
import caxecraft.scenario.ScenarioText;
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
 *
 * The probe also stands still where the player reads a sign, because no enemy may
 * come there. And it checks that each page of a conversation fits its panel, in every
 * language. A longer page would lose its last words without any other error.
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
	final deeds:Array<StoryDeed>;
	final goal:String;

	/** Every conversation that the deeds start, in order, and no other one. */
	final dialogues:Array<String>;

	/** Objects that the player must now see in one exact state. */
	final ?objects:Array<{id:String, state:String}>;

	/** Every journal entry that the player must now have, in order. */
	final ?journal:Array<String>;
}

/** One step of an authored order. A plain name means that the player does it. */
private abstract StoryDeed({name:String, byCompanion:Bool}) {
	inline function new(name:String, byCompanion:Bool)
		this = {name: name, byCompanion: byCompanion};

	@:from static function byPlayer(name:String):StoryDeed
		return new StoryDeed(name, false);

	/** Ivvy walks everywhere, so a zone must know her from the player. */
	public static function byIvvy(name:String):StoryDeed
		return new StoryDeed(name, true);

	public var name(get, never):String;

	inline function get_name():String
		return this.name;

	public var byCompanion(get, never):Bool;

	inline function get_byCompanion():Bool
		return this.byCompanion;
}

/**
 * The message of every page of the conversations below, in reading order. A lost
 * page or a wrong message is a lost piece of the story, and the name of the
 * conversation does not change with it. Two levels may use the same name for
 * different words, so each name starts with its level.
 */
private final STORY_PAGES:Map<String, Array<String>> = [
	"ashfall/dialogue.beacon.reset" => ["reset"],
	"ashfall/dialogue.nia.ashfall" => ["nia_welcome"],
	"ashfall/dialogue.support.river" => ["wave_ready"],
	"ashfall/dialogue.support.root" => ["root_ready"],
	"browser-chamber/dialogue.browser-defeated" => ["browser_defeated"],
	"browser-chamber/dialogue.ceesh.thanks" => ["ceesh_thanks"],
	"browser-chamber/dialogue.victory" => ["victory_plans", "victory_body"],
	"castle-underworks/dialogue.ceesh.archive" => ["ceesh_archive"],
	"castle-underworks/dialogue.ceesh.briefing" => ["ceesh_briefing"],
	"castle-underworks/dialogue.coolant-ready" => ["coolant_ready", "ceesh_plans"],
	"castle-underworks/dialogue.vent-ready" => ["vent_ready", "ceesh_plans"],
	"evergrove/dialogue.browser.sign" => ["browser_sign"],
	"evergrove/dialogue.ceesh.idea" => ["ceesh_idea", "ceesh_trail"],
	"evergrove/dialogue.nia.again" => ["guide_again"],
	"evergrove/dialogue.nia.broken-bridge" => ["bridge_broken"],
	"evergrove/dialogue.nia.late" => ["guide_home", "guide_ceesh", "guide_again"],
	"evergrove/dialogue.nia.story" => ["guide_story", "guide_forge"],
	"evergrove/dialogue.nia.welcome" => ["guide_home", "guide_ceesh", "guide_river"],
	"flooded-ruins/dialogue.air-pocket" => ["air_pocket_body"],
	"frostmere/dialogue.beacon.marks" => ["beacon_marks"],
	"frostmere/dialogue.lantern.early" => ["lantern_early"],
	"frostmere/dialogue.nia.ashfall" => ["nia_ashfall"],
	"frostmere/dialogue.nia.frostmere" => ["nia_welcome"],
	"frostmere/dialogue.nia.lantern" => ["nia_lantern"],
	"frostmere/dialogue.signals.solved" => ["signals_solved"],
	"frostmere/dialogue.signals.solved-with-lantern" => ["signals_solved_lantern"],
	"frostmere/dialogue.snow.winch" => ["ravine_winch_opened"],
	"frostmere/dialogue.snow.winch-late" => ["winch_late"],
	"western-falls/dialogue.survey.note" => ["survey_note_found"]
];

/**
 * What the player must see after an unusual order: the goal and every
 * conversation. The whole list matters, because a lost, repeated, or swapped
 * conversation can still end with the right last words. These few lines keep the text honest, for example nobody may ask for a
 * lantern that the player already carries.
 */
private final STORY_CHECKS:Array<StoryCheck> = [
	{
		level: "evergrove",
		deeds: ["guide.nia", "guide.nia", "zone.river-sign", "guide.nia"],
		goal: "objective.ask-forge",
		dialogues: [
			"dialogue.nia.welcome",
			"dialogue.nia.story",
			"dialogue.browser.sign",
			"dialogue.nia.story"
		],
		objects: [
			{
				id: "bridge.river",
				state: "caxecraft:raised"
			},
			{
				id: "forge.river",
				state: "caxecraft:waiting"
			}
		],
		journal: []
	},
	{
		level: "evergrove",
		deeds: ["guide.nia", "zone.river-sign", "forge.river"],
		goal: "objective.explore",
		dialogues: ["dialogue.nia.welcome", "dialogue.browser.sign", "dialogue.ceesh.idea"],
		objects: [
			{
				id: "bridge.river",
				state: "caxecraft:lowered"
			},
			{
				id: "forge.river",
				state: "caxecraft:entered"
			}
		],
		journal: ["journal.good-idea"]
	},
	{
		level: "evergrove",
		deeds: ["forge.river", "guide.nia"],
		goal: "objective.explore",
		dialogues: ["dialogue.ceesh.idea", "dialogue.nia.late"]
	},
	{
		level: "evergrove",
		deeds: ["guide.nia", "forge.river", "guide.nia", "forge.river", "guide.nia"],
		goal: "objective.explore",
		dialogues: [
			"dialogue.nia.welcome",
			"dialogue.ceesh.idea",
			"dialogue.nia.again",
			"dialogue.ceesh.idea",
			"dialogue.nia.again"
		]
	},
	{
		level: "evergrove",
		deeds: ["guide.nia", "zone.evergrove-west-road"],
		goal: "objective.ask-forge",
		dialogues: ["dialogue.nia.welcome", "dialogue.nia.broken-bridge"]
	},
	{
		level: "evergrove",
		deeds: [
			"forge.river",
			"zone.river-sign",
			"guide.nia",
			"forge.river",
			"guide.nia",
			"forge.river"
		],
		goal: "objective.explore",
		dialogues: [
			"dialogue.ceesh.idea",
			"dialogue.nia.late",
			"dialogue.ceesh.idea",
			"dialogue.nia.again",
			"dialogue.ceesh.idea"
		]
	},
	{
		level: "evergrove",
		deeds: [
			"guide.nia",
			StoryDeed.byIvvy("zone.river-sign"),
			StoryDeed.byIvvy("zone.evergrove-west-road")
		],
		goal: "objective.ask-forge",
		dialogues: ["dialogue.nia.welcome"]
	},
	{
		level: "evergrove",
		deeds: ["guide.nia", "forge.river", StoryDeed.byIvvy("zone.evergrove-west-road")],
		goal: "objective.explore",
		dialogues: ["dialogue.nia.welcome", "dialogue.ceesh.idea"]
	},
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
		dialogues: [
			"dialogue.lantern.early",
			"dialogue.nia.frostmere",
			"dialogue.snow.winch",
			"dialogue.signals.solved-with-lantern",
			"dialogue.nia.ashfall"
		]
	},
	{
		level: "frostmere",
		deeds: ["caxecraft:lantern", "ashfall.beacon"],
		goal: "objective.ask-nia",
		dialogues: ["dialogue.lantern.early", "dialogue.beacon.marks"]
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
		dialogues: ["dialogue.signals.solved", "dialogue.snow.winch-late", "dialogue.nia.lantern"]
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
		dialogues: [
			"dialogue.nia.ashfall",
			"dialogue.support.river",
			"dialogue.support.root",
			"dialogue.beacon.reset",
			"dialogue.nia.ashfall"
		]
	},
	{
		level: "castle-underworks",
		deeds: [
			"guide.ceesh",
			"underworks.coolant-relay",
			"underworks.vent-winch",
			"guide.ceesh"
		],
		goal: "objective.reach-archive",
		dialogues: ["dialogue.ceesh.briefing", "dialogue.coolant-ready", "dialogue.ceesh.archive"]
	},
	{
		level: "castle-underworks",
		deeds: ["underworks.vent-winch", "underworks.coolant-relay", "guide.ceesh"],
		goal: "objective.reach-archive",
		dialogues: ["dialogue.vent-ready", "dialogue.ceesh.archive"]
	},
	{
		level: "browser-chamber",
		deeds: ["enemy.browser", "zone.victory", "guide.ceesh"],
		goal: "",
		dialogues: ["dialogue.browser-defeated", "dialogue.victory", "dialogue.ceesh.thanks"],
		journal: ["journal.browser-defeated", "journal.victory"]
	},
	{
		level: "flooded-ruins",
		deeds: ["zone.air-pocket", "landmark.air-pocket-note"],
		goal: "objective.descend",
		dialogues: ["dialogue.air-pocket", "dialogue.air-pocket"],
		objects: [
			{
				id: "landmark.air-pocket-note",
				state: "caxecraft:entered"
			}
		],
		journal: ["journal.air-pocket"]
	},
	{
		level: "western-falls",
		deeds: ["landmark.ceesh-survey"],
		goal: "objective.find-fallskeeper",
		dialogues: ["dialogue.survey.note"],
		journal: ["journal.ceesh-river-survey"]
	}
];

/** The longest wait, in ticks of 50 ms, between a deed and the end of its result. */
private inline final MAXIMUM_WAIT_TICKS:Int = 40;

/** Stop a runaway search with a clear failure instead of a slow test. */
private inline final MAXIMUM_STATES:Int = 60000;

/** Letters in one line, and lines in one page, of the panel in a 1280 x 720 window. */
private inline final PAGE_CHARACTERS:Int = 70;

private inline final PAGE_LINES:Int = 3;

/** Zones in which the player reads and must be left alone. */
private final QUIET_ZONES:Array<{level:String, zone:String}> = [{level: "evergrove", zone: "zone.river-sign"}];

/** Two minutes, in ticks of 50 ms. An enemy walks around its home many times in it. */
private inline final QUIET_TICKS:Int = 2400;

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
			case CampaignLevelReady(value):
				final quiet = Lambda.filter(QUIET_ZONES, candidate -> candidate.level == name);
				for (place in quiet)
					checkQuietZone(name, place.zone, readScenario(store, level.logicalPath, registry), value.generation().session(), problems);
			case CampaignLevelRejected(error):
				problems.push('$name: the game cannot load this level: $error');
				continue;
		}
		final scenario = readScenario(store, level.logicalPath, registry);
		exploreEveryOrder(name, scenario, registry, problems);
		checkPages(name, scenario, problems);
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

/** Report each conversation page that needs more lines than the panel shows. */
private function checkPages(name:String, scenario:Scenario, problems:Array<String>):Void {
	final catalog:Null<ScenarioMessageCatalog> = switch scenario.messages {
		case EmbeddedMessageCatalog(value): value;
		case NoMessageCatalog: null;
	};
	if (catalog == null)
		return;
	for (dialogue in scenario.story.dialogues)
		for (line in dialogue.lines)
			switch line.text {
				case Message(id):
					for (locale in catalog.locales)
						for (message in locale.messages)
							if (message.id.text() == id.text() && !hudWrappedTextFits(message.text, PAGE_CHARACTERS, PAGE_LINES))
								problems.push('$name: ${id.text()} (${locale.id.text()}) is too long for one conversation page');
				case Literal(_):
			}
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
	final dialogues:Array<String>;
	final ticks:Int;
}

/** Do one deed, then let every rule that it started come to rest. */
private function perform(executor:CaxeFlowExecutor, scenario:Scenario, deed:PlayerDeed, actor:ScenarioId):DeedResult {
	final nowhere:FlowEventPosition = {xMilli: 0, yMilli: 0, zMilli: 0};
	final contexts:Array<FlowEventContext> = [
		ActorEventContext(actor),
		SpatialEventContext(actor, nowhere, nowhere, false),
		NoEventContext
	];
	final context = Lambda.find(contexts, candidate -> flowEventContextMatches(deed.event, candidate));
	var events = [flowEventOccurrence(deed.event, context)];
	var leftLevel = false;
	final dialogues:Array<String> = [];
	var ticks = 0;
	do {
		ticks++;
		final result = executor.runTick({events: events, positions: []});
		if (result.diagnostics.length > 0)
			throw '${scenario.id.text()}: ${deed.name}: ${result.diagnostics}';
		for (event in result.presentation)
			switch event {
				case CampaignExitRequested(_):
					leftLevel = true;
				case DialogueRequested(id):
					dialogues.push(id.text());
				case _:
			}
		events = [];
	} while (executor.snapshot().deferred.length > 0);
	return {leftLevel: leftLevel, dialogues: dialogues, ticks: ticks};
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
	final player = playerOf(scenario);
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
			final leftLevel = perform(executor, scenario, deeds[index], player).leftLevel;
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

/** Play one authored order and compare what the player saw with the story. */
private function checkStory(check:StoryCheck, scenario:Scenario, registry:RuntimeContentRegistry, problems:Array<String>):Void {
	final executor = new CaxeFlowExecutor(scenario, registry);
	final player = playerOf(scenario);
	final deeds = deedsOf(scenario);
	final dialogues:Array<String> = [];
	final names:Array<String> = [];
	for (step in check.deeds) {
		final deed = Lambda.find(deeds, candidate -> candidate.name == step.name);
		if (deed == null)
			throw '${check.level}: no rule listens to ${step.name}';
		names.push(step.byCompanion ? 'Ivvy at ${step.name}' : step.name);
		final result = perform(executor, scenario, deed, step.byCompanion ? new ScenarioId("companion.ivvy") : player);
		for (dialogue in result.dialogues)
			dialogues.push(dialogue);
		if (result.ticks > MAXIMUM_WAIT_TICKS)
			problems.push('${check.level}: ${names.join(" > ")} takes ${result.ticks} ticks, and the player waits at most $MAXIMUM_WAIT_TICKS');
	}
	final state = executor.snapshot().state;
	final after = '${check.level}: after ${names.join(" > ")} the player sees';
	final goals = [for (goal in state.objectives) if (goal.state == Active) goal.id.text()].join(", ");
	if (goals != check.goal)
		problems.push('$after goal $goals, not ${check.goal}');
	for (dialogue in scenario.story.dialogues)
		if (dialogues.indexOf(dialogue.id.text()) >= 0)
			checkStoryPages(check.level, dialogue, problems);
	final spoken = dialogues.join(", ");
	if (spoken != check.dialogues.join(", "))
		problems.push('$after conversations [$spoken], not [${check.dialogues.join(", ")}]');
	if (check.objects != null)
		for (expected in check.objects) {
			final object = Lambda.find(state.objects, candidate -> candidate.id.text() == expected.id);
			final shown = object == null || object.state == null ? "nothing" : object.state.text();
			if (shown != expected.state)
				problems.push('$after ${expected.id} as $shown, not ${expected.state}');
		}
	if (check.journal != null) {
		final entries = [for (entry in state.journal) entry.text()].join(", ");
		if (entries != check.journal.join(", "))
			problems.push('$after journal [$entries], not [${check.journal.join(", ")}]');
	}
}

/** Compare the pages of one spoken conversation with the story, by message name and in order. */
private function checkStoryPages(level:String, dialogue:ScenarioDialogue, problems:Array<String>):Void {
	final name = '$level/${dialogue.id.text()}';
	final pages = [
		for (line in dialogue.lines)
			switch line.text {
				case Message(id):
					id.text();
				case Literal(text):
					text;
			}
	].join(", ");
	final known = STORY_PAGES.get(name);
	final expected = known == null ? "a line in STORY_PAGES" : '[${known.join(", ")}]';
	final problem = '$name has the pages [$pages], not $expected';
	if ((known == null || pages != known.join(", ")) && problems.indexOf(problem) < 0)
		problems.push(problem);
}

/**
 * Stand still in one place where the player reads, for two minutes, at each
 * corner, in the middle of each side, and in the middle of the zone. No enemy may notice the player.
 *
 * This runs the real level, because an enemy walks around its home. A fight near
 * a sign must be the choice of the child, not the price for reading slowly.
 */
private function checkQuietZone(level:String, zone:String, scenario:Scenario, session:GameSession, problems:Array<String>):Void {
	var bounds:Null<VoxelBounds> = null;
	for (object in scenario.objects)
		switch object.placement {
			case TriggerZone(value) if (object.id.text() == zone):
				bounds = value;
			case _:
		}
	if (bounds == null)
		throw '$level: no zone $zone';
	final ground = session.view().localPlayer.body.y;
	// A corner itself belongs to the zone on one side only, so stand just inside.
	final west = bounds.origin.x + 0.01;
	final east = bounds.origin.x + bounds.size.width - 0.01;
	final north = bounds.origin.z + 0.01;
	final south = bounds.origin.z + bounds.size.depth - 0.01;
	final columns = [west, (west + east) / 2, east];
	final rows = [north, (north + south) / 2, south];
	for (place in [for (x in columns) for (z in rows) {x: x, z: z}]) {
		if (!session.reviveLocalPlayerAt(characterBody(place.x, ground, place.z)).resolved)
			throw '$level: nobody can stand in $zone';
		var noticed = false;
		for (_ in 0...QUIET_TICKS) {
			final tick = session.tick({
				intent: aquaticInput(0.0, 0.0, false, false),
				damagePolicy: CharacterDamagePolicy.Survival,
				waterUpdateBudget: 64,
				inventory: Inventory.fromStacks(0, [])
			});
			session.stepAuthoredActorControllers(tick.tickIndex, CharacterDamagePolicy.Survival);
			for (actor in session.actorControllerStateSnapshots())
				noticed = noticed || actor.phase == ActorControllerPhase.Chasing || actor.phase == ActorControllerPhase.Windup;
		}
		// The enemy is still near the player now, so the next places would prove nothing.
		if (noticed) {
			problems.push('$level: an enemy notices a player who stands still in $zone at ${place.x}, ${place.z}');
			return;
		}
	}
}
