package caxecraft.qa;

import caxecraft.app.ConversationFlow.MAXIMUM_WAITING_TALKS;
import caxecraft.app.ConversationFlow.queueTalk;
import caxecraft.content.CampaignManifest.CampaignManifest;
import caxecraft.content.ContentPackageModel.ContentPackageReadResult;
import caxecraft.content.ContentPackageStore;
import caxecraft.content.RuntimeContentPack.RuntimeContentRegistry;
import caxecraft.domain.GameSession.GameTickResult;
import caxecraft.domain.Vitals.MAX_HEALTH;
import caxecraft.gameplay.Inventory;
import caxecraft.qa.LevelProblemProbe.ProblemPlay;
import caxecraft.qa.LevelProblemProbe.openProbeLevel;
import caxecraft.qa.LevelProblemProbe.restartProbeLevel;
import caxecraft.scenario.CaxeFlowRuntime.FlowPresentationEvent;
import caxecraft.scenario.ScenarioId;
import haxe.io.Bytes;

/**
	Prove that the player reads the closing words of a level before it ends.

	One authored rule may open a talk and ask for the next level together. The game
	runs no tick while a talk is open, so one more tick here means "the player closed
	the talk". The exit must appear in that tick, and never next to the talk itself.

	The small map gives every case: a road that speaks and leaves, and a gate that
	leaves without a word. One shipped level proves that real content has this form.
	Every function returns zero or the number of the first broken step.
**/
function checkClosingWords(map:Bytes, registry:RuntimeContentRegistry, store:ContentPackageStore, campaign:CampaignManifest):Int {
	final shipped = checkShippedLevel(registry, store, campaign);
	if (shipped != 0)
		return shipped;
	final both = checkTwoTalksInOneTick(registry, store, campaign);
	if (both != 0)
		return both;
	if (!waitingTalksAreBounded())
		return 560;
	final road = checkTalkThenExit(map, registry);
	if (road != 0)
		return road;
	final two = checkTwoExitsInARow(map, registry);
	if (two != 0)
		return two;
	final saved = checkSavedExit(map, registry);
	if (saved != 0)
		return saved;
	final restart = checkRestart(map, registry);
	return restart != 0 ? restart : checkTalkInEveryTick(map, registry);
}

/** A flood of talks keeps the first ones in order and drops the rest. */
private function waitingTalksAreBounded():Bool {
	final waiting:Array<ScenarioId> = [];
	var shown = 0;
	for (index in 0...300)
		if (queueTalk(waiting, new ScenarioId('dialogue.n$index')))
			shown++;
	return shown == MAXIMUM_WAITING_TALKS
		&& waiting.length == MAXIMUM_WAITING_TALKS
		&& waiting[0].text() == "dialogue.n0"
		&& waiting[MAXIMUM_WAITING_TALKS - 1].text() == 'dialogue.n${MAXIMUM_WAITING_TALKS - 1}';
}

/** Castle Underworks says goodbye in the rule that opens the next level. */
private function checkShippedLevel(registry:RuntimeContentRegistry, store:ContentPackageStore, campaign:CampaignManifest):Int {
	var path = "";
	for (index in 0...campaign.levelCount())
		if (campaign.levelAt(index).id.text() == "castle-underworks")
			path = campaign.levelAt(index).logicalPath;
	final map = switch store.read(path) {
		case PackageBytesRead(value): value.bytes;
		case PackageBytesRejected(_): return 500;
	};
	final active = openProbeLevel(map, registry, 20);
	if (active == null)
		return 501;
	final session = active.session();
	final play = new ProblemPlay(session, Inventory.fromStacks(0, []));
	if (!play.step().committed
		|| !play.place(31.5, 5.0, 9.0)
		|| !session.interactWithStatefulObject(new ScenarioId("underworks.coolant-relay")))
		return 502;
	play.step();
	if (!play.place(58.5, 5.0, 16.5))
		return 503;
	final goodbye = play.step();
	if (!opensTalk(goodbye, "dialogue.archive-reached"))
		return 504;
	// Before the fix the exit came here, and the next level replaced the open talk.
	if (goodbye.exitRequest != null)
		return 505;
	return play.step().exitRequest == new ScenarioId("castle-underworks-archive") ? 0 : 506;
}

/**
	Flooded Ruins can ask for two talks in one tick, so the game must keep both.

	The player greets the Fallskeeper and steps into the nave at the same moment. The
	arrival talk comes only once, so a game that shows only the last talk loses it.
**/
private function checkTwoTalksInOneTick(registry:RuntimeContentRegistry, store:ContentPackageStore, campaign:CampaignManifest):Int {
	var path = "";
	for (index in 0...campaign.levelCount())
		if (campaign.levelAt(index).id.text() == "flooded-ruins")
			path = campaign.levelAt(index).logicalPath;
	final map = switch store.read(path) {
		case PackageBytesRead(value): value.bytes;
		case PackageBytesRejected(_): return 550;
	};
	final active = openProbeLevel(map, registry, 24);
	if (active == null)
		return 551;
	final session = active.session();
	final play = new ProblemPlay(session, Inventory.fromStacks(0, []));
	if (!play.place(7.6, 5.0, 18.5)
		|| !play.step().committed
		|| !session.interactWithActor(active.level().dialogueActorIdAt(0))
		|| !play.place(8.3, 5.0, 18.5))
		return 552;
	final both = play.step();
	return opensTalk(both, "dialogue.arrival") && opensTalk(both, "dialogue.fallskeeper.ruins") ? 0 : 553;
}

/** The talk comes first, a defeat or a second talk cannot lose the exit, and a silent exit does not wait. */
private function checkTalkThenExit(map:Bytes, registry:RuntimeContentRegistry):Int {
	final active = openProbeLevel(map, registry, 21);
	if (active == null)
		return 510;
	final session = active.session();
	final play = new ProblemPlay(session, Inventory.fromStacks(0, []));
	final road = new ScenarioId("exit.road");
	final gate = new ScenarioId("exit.gate");
	if (!play.step().committed || session.exitWaitsForTalk() || !play.place(13.0, 1.0, 15.0))
		return 511;
	final goodbye = play.step();
	if (!opensTalk(goodbye, "dialogue.guide") || goodbye.exitRequest != null)
		return 512;
	// An exit behind a talk is no problem, so Pause must not offer the way out.
	if (!session.exitWaitsForTalk() || session.hasLevelProblem())
		return 513;
	// The player falls and returns at the friend. The exit still opens, and only once.
	if (!play.hurt(MAX_HEALTH) || !play.place(8.5, 1.0, 7.0) || !session.interactWithActor(active.level().dialogueActorIdAt(0)))
		return 514;
	final secondTalk = play.step();
	if (!opensTalk(secondTalk, "dialogue.guide") || secondTalk.exitRequest != road)
		return 515;
	if (session.exitWaitsForTalk() || play.countExitRequests(road, 5) != 0)
		return 516;
	// The next level cannot load. Now it is a problem, and the player must come back.
	session.keepExitOpen();
	if (!session.hasLevelProblem() || session.exitWaitsForTalk() || play.countExitRequests(road, 5) != 0)
		return 517;

	// The gate has no words. Its request comes in the same tick as its rule.
	if (!play.place(24.5, 1.0, 23.0) || !session.interactWithStatefulObject(new ScenarioId("lever.exit")))
		return 518;
	for (_ in 0...6) {
		final result = play.step();
		if (asksForExit(result))
			return result.exitRequest == gate ? 0 : 519;
	}
	return 520;
}

/** The exit whose words were read goes first. The other one opens when the first cannot. */
private function checkTwoExitsInARow(map:Bytes, registry:RuntimeContentRegistry):Int {
	final active = openProbeLevel(map, registry, 22);
	if (active == null)
		return 530;
	final session = active.session();
	final play = new ProblemPlay(session, Inventory.fromStacks(0, []));
	// Go around the road, because a straight line to the lever would cross it.
	if (!play.step().committed
		|| !play.place(2.0, 1.0, 26.0)
		|| !play.step().committed
		|| !play.place(24.5, 1.0, 23.0)
		|| !session.interactWithStatefulObject(new ScenarioId("lever.exit")))
		return 531;
	// The lever asks in the third tick. The road speaks in the second one.
	if (play.step().exitRequest != null || !play.place(13.0, 1.0, 15.0) || play.step().exitRequest != null)
		return 532;
	final both = play.step();
	if (!asksForExit(both) || both.exitRequest != new ScenarioId("exit.road"))
		return 533;
	session.keepExitOpen();
	return play.step().exitRequest == new ScenarioId("exit.gate") ? 0 : 534;
}

/** A state saved during the talk still leads to the next level. */
private function checkSavedExit(map:Bytes, registry:RuntimeContentRegistry):Int {
	final active = openProbeLevel(map, registry, 23);
	final later = openProbeLevel(map, registry, 24);
	if (active == null || later == null)
		return 540;
	final play = new ProblemPlay(active.session(), Inventory.fromStacks(0, []));
	if (!play.step().committed || !play.place(13.0, 1.0, 15.0) || !opensTalk(play.step(), "dialogue.guide"))
		return 541;
	final saved = active.session().caxeFlowSnapshot();
	if (saved == null || !later.session().restoreCaxeFlowSnapshot(saved) || !later.session().exitWaitsForTalk())
		return 542;
	final resumed = new ProblemPlay(later.session(), Inventory.fromStacks(0, []));
	return resumed.step().exitRequest == new ScenarioId("exit.road") ? 0 : 543;
}

/** A restart during the last words forgets the exit. The level then speaks and ends once more. */
private function checkRestart(map:Bytes, registry:RuntimeContentRegistry):Int {
	final active = openProbeLevel(map, registry, 25);
	if (active == null)
		return 570;
	final road = new ScenarioId("exit.road");
	final first = new ProblemPlay(active.session(), Inventory.fromStacks(0, []));
	if (!first.step().committed || !first.place(13.0, 1.0, 15.0) || !opensTalk(first.step(), "dialogue.guide"))
		return 571;
	if (!active.session().exitWaitsForTalk() || !restartProbeLevel(active, map, registry, 26))
		return 572;
	final session = active.session();
	final again = new ProblemPlay(session, Inventory.fromStacks(0, []));
	if (session.exitWaitsForTalk() || again.countExitRequests(road, 5) != 0)
		return 573;
	if (!again.place(13.0, 1.0, 15.0) || !opensTalk(again.step(), "dialogue.guide"))
		return 574;
	return again.countExitRequests(road, 5) == 1 ? 0 : 575;
}

/**
	A level that never stops talking still ends.

	The exit waits for the talks of its own tick. A talk that starts later cannot hold
	the player, or a small mistake of a level author would close the way out for good.
**/
private function checkTalkInEveryTick(map:Bytes, registry:RuntimeContentRegistry):Int {
	final text = map.toString();
	final leaving = insertBefore(text, "  do campaign-exit exit.road", "  do call sequence.chatter\n");
	final chatter = insertBefore(leaving, "sequence sequence.tangle-one",
		"sequence sequence.chatter\n  do dialogue dialogue.guide\n  do schedule timer.chatter 1 sequence.chatter\nend sequence\n");
	final active = openProbeLevel(Bytes.ofString(chatter), registry, 27);
	if (leaving == text || chatter == leaving || active == null)
		return 580;
	final session = active.session();
	final play = new ProblemPlay(session, Inventory.fromStacks(0, []));
	final road = new ScenarioId("exit.road");
	if (!play.step().committed || !play.place(13.0, 1.0, 15.0) || play.step().exitRequest != null)
		return 581;
	final next = play.step();
	if (!opensTalk(next, "dialogue.guide") || next.exitRequest != road)
		return 582;
	// The next level cannot load. The player walks away, comes back, and may leave again.
	session.keepExitOpen();
	if (!play.place(8.5, 1.0, 7.0) || play.countExitRequests(road, 3) != 0 || !play.place(13.0, 1.0, 15.0))
		return 583;
	return play.countExitRequests(road, 2) == 1 ? 0 : 584;
}

/** Put one more line in front of the first `marker`. The same text comes back when it is missing. */
private function insertBefore(text:String, marker:String, added:String):String {
	final at = text.indexOf(marker);
	return at < 0 ? text : text.substring(0, at) + added + text.substring(at);
}

/** True when this tick opens exactly the named talk. */
private function opensTalk(result:GameTickResult, dialogue:String):Bool {
	final flow = result.flow;
	if (flow != null)
		for (event in flow.presentation)
			switch event {
				case FlowPresentationEvent.DialogueRequested(id) if (id.text() == dialogue):
					return true;
				case _:
			}
	return false;
}

/** True when a rule of this tick wants to leave, no matter when the player may go. */
private function asksForExit(result:GameTickResult):Bool {
	final flow = result.flow;
	if (flow != null)
		for (event in flow.presentation)
			switch event {
				case FlowPresentationEvent.CampaignExitRequested(_):
					return true;
				case _:
			}
	return false;
}
