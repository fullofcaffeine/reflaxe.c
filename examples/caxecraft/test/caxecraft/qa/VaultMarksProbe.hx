package caxecraft.qa;

import caxecraft.app.AvailableInteraction.usableObjectName;
import caxecraft.content.ContentPackageModel.ContentPackageReadResult;
import caxecraft.content.ContentPackageStore;
import caxecraft.content.RuntimeContentPack.RuntimeContentRegistry;
import caxecraft.domain.GameSession;
import caxecraft.domain.GameSession.GameTickResult;
import caxecraft.domain.VoxelRaycast;
import caxecraft.domain.World;
import caxecraft.domain.WorldRead.query as queryWorld;
import caxecraft.gameplay.Inventory;
import caxecraft.gameplay.MiningOutcome;
import caxecraft.gameplay.WorldItemPickup.isInRange;
import caxecraft.qa.LevelProblemProbe.ProblemPlay;
import caxecraft.qa.LevelProblemProbe.openProbeLevel;
import caxecraft.scenario.CaxeFlowRuntime.FlowPresentationEvent;
import caxecraft.scenario.ContentId;
import caxecraft.scenario.LocaleId;
import caxecraft.scenario.MessageId;
import caxecraft.scenario.ScenarioId;
import haxe.io.Bytes;

/** The marks of the shipped vault in the order that the Fallskeeper tells, with the ground in front of each. */
private function vaultMarks():Array<{id:String, x:Float, z:Float}>
	return [
		{id: "vault.glyph-river", x: 14.0, z: 22.6},
		{id: "vault.glyph-leaf", x: 11.0, z: 22.6},
		{id: "vault.glyph-moon", x: 8.0, z: 23.6},
		{id: "vault.glyph-flame", x: 5.0, z: 23.6}
	];

/** The dug box around the vault: this many cells in each direction, from this north edge. */
private inline final DIG_SIZE:Int = 13;

private inline final DIG_NORTH:Int = 13;

/**
	Press every mark in every state of the vault puzzle.

	The right mark lights up. A lit mark does nothing, because a child often presses
	twice. Every other mark turns all marks off and says so, also as the first press.
	Each answer has its own sound effect, and the last mark also says "open".
	Both wave signs light up together with the open gate. The result is zero, or 600
	plus ten times the lit marks plus the pressed mark.
**/
function checkVaultMarks(registry:RuntimeContentRegistry, store:ContentPackageStore):Int {
	final map = switch store.read("scenarios/first-adventure/western-falls.caxemap") {
		case PackageBytesRead(value): value.bytes;
		case PackageBytesRejected(_): return 690;
	};
	final marks = vaultMarks();
	for (lit in 0...marks.length + 1)
		for (pressed in 0...marks.length) {
			final active = openProbeLevel(map, registry, 40 + lit * marks.length + pressed);
			if (active == null)
				return 691;
			final session = active.session();
			final play = new ProblemPlay(session, Inventory.fromStacks(0, []));
			play.step();
			for (index in 0...lit)
				if (pressMark(session, play, index) == null)
					return 692;
			final answer = pressMark(session, play, pressed);
			final reset = answer == null || says(answer, "dialogue.vault.reset");
			final wrong = pressed > lit;
			final expected = wrong ? 0 : pressed == lit ? lit + 1 : lit;
			final opens = pressed == lit && expected == marks.length;
			var right = answer != null
				&& reset == wrong
				&& says(answer, "dialogue.vault.open") == opens
				&& effectOf(answer) == (wrong ? "caxecraft:marks-go-out" : opens ? "caxecraft:vault-gate-opens" : pressed == lit ? "caxecraft:mark-lights" : "");
			for (index in 0...marks.length) {
				final state = session.statefulObjectState(new ScenarioId(marks[index].id));
				if (state == null || (state.text() == "caxecraft:entered") != (index < expected))
					right = false;
			}
			if (hasState(session, "vault.gate", "caxecraft:open") != (expected == marks.length)
				|| hasState(session, "vault.sign", "caxecraft:entered") != (expected == marks.length)
				|| hasState(session, "vault.sign-corner", "caxecraft:entered") != (expected == marks.length))
				right = false;
			if (!right)
				return 600 + lit * 10 + pressed;
		}
	final names = checkMarkNames(map, registry);
	if (names != 0)
		return names;
	final shell = checkVaultShell(map, registry);
	if (shell != 0)
		return shell;
	final walk = checkBridgeWalk(map, registry);
	if (walk != 0)
		return walk;
	final exits = checkWaterExits(map, registry);
	return exits != 0 ? exits : checkVaultGates(map, registry);
}

/**
	Walk past all four marks to the east bank and back to the Flame mark, without a jump.

	The real body of the player, with its real width, must have free ground in front of
	every mark. Along the walk, the prompt must offer the mark that the player stands at,
	so that a child does not use the last mark a second time. The result is zero, 670
	when the walk stops or falls, 671 for a wrong prompt, or 672 without a level.
**/
private function checkBridgeWalk(map:Bytes, registry:RuntimeContentRegistry):Int {
	final active = openProbeLevel(map, registry, 73);
	if (active == null)
		return 672;
	final session = active.session();
	final play = new ProblemPlay(session, Inventory.fromStacks(0, []));
	play.step();
	if (!play.place(5.0, 6.0, 23.5))
		return 670;
	final english = new LocaleId("en");
	final turns = [
		{x: 9.5, z: 23.5},
		{x: 9.5, z: 22.5},
		{x: 15.5, z: 22.5},
		{x: 9.5, z: 22.5},
		{x: 9.5, z: 23.5},
		{x: 5.0, z: 23.5}
	];
	for (turn in turns) {
		var ticks = 0;
		while (true) {
			final body = session.view().localPlayer.body;
			final east = turn.x - body.x;
			final south = turn.z - body.z;
			if (east * east + south * south < 0.03)
				break;
			// Below the planks, or no progress for five seconds: the way is not free.
			if (body.y < 5.9 || ticks++ > 100)
				return 670;
			play.swim(east > 0.1 ? 1.0 : east < -0.1 ? -1.0 : 0.0, south > 0.1 ? 1.0 : south < -0.1 ? -1.0 : 0.0, true);
			final here = session.view().localPlayer.body.x;
			for (mark in vaultMarks()) {
				final own = active.level().presentation().message(new MessageId("name_mark_" + mark.id.substr("vault.glyph-".length)), english);
				if (here > mark.x - 1.2 && here < mark.x + 1.2 && usableObjectName(session, active.level(), english) != own)
					return 671;
			}
		}
	}
	return 0;
}

/**
	Fall into the water at the bridge and in the stream, and climb out without help.

	The player has no suit yet and only holds jump and one direction, as a child does.
	The surface at the bridge is one block below the planks and the banks. The stream
	is shallow at its south end, so the player follows it north to the deeper water.
	The result is zero, 673 when the player is still in the water after ten seconds, or
	674 without a level.
**/
private function checkWaterExits(map:Bytes, registry:RuntimeContentRegistry):Int {
	final active = openProbeLevel(map, registry, 74);
	if (active == null)
		return 674;
	final session = active.session();
	final play = new ProblemPlay(session, Inventory.fromStacks(0, []));
	play.step();
	final falls = [
		// To the bridge from the north, at two places without a mark, then from the moving water in the south.
		{
			x: 9.4,
			z: 20.0,
			east: 0.0,
			south: 1.0,
			ground: 6.0
		},
		{
			x: 12.5,
			z: 20.5,
			east: 0.0,
			south: 1.0,
			ground: 6.0
		},
		{
			x: 11.5,
			z: 25.5,
			east: 0.0,
			south: -1.0,
			ground: 6.0
		},
		// To the east bank, to the north bank, and into a corner.
		{
			x: 13.5,
			z: 19.5,
			east: 1.0,
			south: 0.0,
			ground: 6.0
		},
		{
			x: 14.5,
			z: 19.5,
			east: 0.0,
			south: -1.0,
			ground: 6.0
		},
		{
			x: 13.5,
			z: 19.5,
			east: 1.0,
			south: 1.0,
			ground: 6.0
		},
		// Straight in front of the River mark, which is solid: a push to either side is enough.
		{
			x: 14.0,
			z: 20.0,
			east: 1.0,
			south: 1.0,
			ground: 6.0
		},
		{
			x: 14.0,
			z: 20.0,
			east: -1.0,
			south: 1.0,
			ground: 6.0
		},
		// Up the stream from its closed south end, along each bank.
		{
			x: 37.5,
			z: 20.7,
			east: 1.0,
			south: -1.0,
			ground: 5.0
		},
		{
			x: 37.5,
			z: 20.7,
			east: -1.0,
			south: -1.0,
			ground: 5.0
		}
	];
	for (fall in falls) {
		if (!play.place(fall.x, 3.2, fall.z))
			return 674;
		var ticks = 0;
		while (!session.view().localPlayer.body.grounded || session.view().localPlayer.body.y < fall.ground) {
			if (ticks++ > 200)
				return 673;
			play.swim(fall.east, fall.south, false);
		}
	}
	return 0;
}

/** Stand at one mark, use it, and return the next tick, or null when it cannot be used. */
private function pressMark(session:GameSession, play:ProblemPlay, index:Int):Null<GameTickResult> {
	final marks = vaultMarks();
	if (!play.place(marks[index].x, 6.0, marks[index].z) || !session.interactWithStatefulObject(new ScenarioId(marks[index].id)))
		return null;
	return play.step();
}

/**
	Stand at each mark and read its name as the prompt shows it.

	Each mark must show its own name in both languages, because the name is what a
	player compares with the order that the Fallskeeper tells.
**/
private function checkMarkNames(map:Bytes, registry:RuntimeContentRegistry):Int {
	final active = openProbeLevel(map, registry, 71);
	if (active == null)
		return 680;
	final session = active.session();
	final play = new ProblemPlay(session, Inventory.fromStacks(0, []));
	play.step();
	for (locale in ["en", "es-mx"]) {
		final seen:Array<String> = [];
		for (mark in vaultMarks()) {
			if (!play.place(mark.x, 6.0, mark.z))
				return 681;
			final name = usableObjectName(session, active.level(), new LocaleId(locale));
			final own = new MessageId("name_mark_" + mark.id.substr("vault.glyph-".length));
			if (name == "" || seen.contains(name) || name != active.level().presentation().message(own, new LocaleId(locale)))
				return 682;
			seen.push(name);
		}
	}
	return 0;
}

/**
	Dig away everything that a player can dig around the vault while its gate is closed.

	The marks must matter, so no hole may lead to the suit, from the roof, a side, the
	floor, or through the gate. The aim of the pick passes a closed gate, so this probe
	first digs with the real aim from the pool. Then it mines every block around the
	vault, which covers every order and every way. A walk through all open cells must
	still not reach the vault or stand near enough to collect the suit.
**/
private function checkVaultShell(map:Bytes, registry:RuntimeContentRegistry):Int {
	final active = openProbeLevel(map, registry, 72);
	if (active == null)
		return 683;
	final session = active.session();
	final play = new ProblemPlay(session, Inventory.fromStacks(0, []));
	play.step();
	final aim = VoxelRaycast.trace(session.worldView(), 5.0, 4.6, 20.5, 0.0, 0.0, -1.0, 7.0);
	if (!aim.hit || digs(session, play, registry, aim.cellX, aim.cellY, aim.cellZ))
		return 684;
	for (y in 1...DIG_SIZE)
		for (z in DIG_NORTH...DIG_NORTH + DIG_SIZE)
			for (x in 1...DIG_SIZE)
				digs(session, play, registry, x, y, z);
	// The rock above the vault is ordinary stone, so the digging itself must have worked.
	if (World.isSolid(queryWorld(session.worldView(), World.coord(7, 6, 19))))
		return 685;
	final level = active.level();
	var suitIndex = 0;
	while (level.loadedItemAt(suitIndex).storageCode != registry.itemStorageCode(new ContentId("caxecraft:tideweave-suit")))
		suitIndex++;
	final suit = level.loadedItemAt(suitIndex);
	final seen = [for (_ in 0...DIG_SIZE * DIG_SIZE * DIG_SIZE) false];
	final open = [{x: 8, y: 4, z: 20}];
	while (open.length > 0) {
		final cell = open.pop();
		if (cell == null)
			break;
		final index = cell.x + DIG_SIZE * (cell.y + DIG_SIZE * (cell.z - DIG_NORTH));
		if (cell.x < 1 || cell.y < 1 || cell.z < DIG_NORTH || cell.x >= DIG_SIZE || cell.y >= DIG_SIZE || cell.z >= DIG_NORTH + DIG_SIZE || seen[index])
			continue;
		seen[index] = true;
		final gate = cell.z == 19 && cell.x >= 4 && cell.x < 7 && (cell.y == 3 || cell.y == 4);
		if (gate || World.isSolid(queryWorld(session.worldView(), World.coord(cell.x, cell.y, cell.z))))
			continue;
		for (dx in [0.3, 0.7])
			for (dy in [0.0, 0.5])
				for (dz in [0.3, 0.7])
					if (isInRange(cell.x + dx, cell.y + dy, cell.z + dz, suit.xMilli, suit.yMilli, suit.zMilli))
						return 686;
		for (step in [-1, 1]) {
			open.push({x: cell.x + step, y: cell.y, z: cell.z});
			open.push({x: cell.x, y: cell.y + step, z: cell.z});
			open.push({x: cell.x, y: cell.y, z: cell.z + step});
		}
	}
	return 0;
}

/** Mine one block as the game does, with an empty hotbar, and tell whether it came out. */
private function digs(session:GameSession, play:ProblemPlay, registry:RuntimeContentRegistry, x:Int, y:Int, z:Int):Bool {
	final place = World.coord(x, y, z);
	final drop = registry.itemDroppedByBlock(queryWorld(session.worldView(), place));
	final result = session.mineTerrain(place, Inventory.fromStacks(0, []), drop);
	if (result.outcome != MiningOutcome.FlowEventUnavailable)
		return result.outcome == MiningOutcome.Collected;
	// The rules had no room for one more event. A tick handles the waiting ones.
	play.step();
	return session.mineTerrain(place, Inventory.fromStacks(0, []), drop).outcome == MiningOutcome.Collected;
}

/**
	Swim to both gates of the level, before and after the four marks.

	The closed vault gate stops a diving player, also from the side. The open gate
	lets the player through. The other gate is not the vault: it says so one time
	while the vault is closed, and one more time after the vault opened.
**/
private function checkVaultGates(map:Bytes, registry:RuntimeContentRegistry):Int {
	final active = openProbeLevel(map, registry, 70);
	if (active == null)
		return 693;
	final session = active.session();
	final play = new ProblemPlay(session, Inventory.fromStacks(0, []));
	play.step();
	// The Fallskeeper is the only person near his ledge. His first talk starts the quest.
	if (!play.place(13.5, 8.0, 24.2))
		return 694;
	for (index in 0...active.level().dialogueActorCount())
		session.interactWithActor(active.level().dialogueActorIdAt(index));
	if (!says(play.step(), "dialogue.fallskeeper.marks"))
		return 694;
	for (open in [false, true]) {
		if (open)
			for (mark in vaultMarks()) {
				if (!play.place(mark.x, 6.0, mark.z) || !session.interactWithStatefulObject(new ScenarioId(mark.id)))
					return 695;
				play.step();
			}
		// This line runs close along the rock, behind a gate that stands free in the pool.
		if (!play.place(10.5, 3.1, 19.35))
			return 696;
		for (_ in 0...300)
			play.swim(-1.0, 0.0, true);
		final x = session.view().localPlayer.body.x;
		if (open ? x > 5.0 : x < 7.0)
			return open ? 698 : 697;
		// The way in is free: nothing has to be mined behind the open gate.
		for (_ in 0...60)
			play.swim(0.0, -1.0, true);
		if (open != (session.view().localPlayer.body.z < 18.0))
			return open ? 698 : 697;
		// This line goes close along the gate to its west end, and then north.
		if (!play.place(5.4, 3.1, 19.56))
			return 696;
		for (_ in 0...60)
			play.swim(-1.0, 0.0, true);
		for (_ in 0...120)
			play.swim(0.0, -1.0, true);
		if (open != (session.view().localPlayer.body.z < 18.0))
			return open ? 698 : 697;
		// This line goes straight north through the middle of the gate.
		if (!play.place(5.4, 3.1, 20.4))
			return 696;
		for (_ in 0...120)
			play.swim(0.0, -1.0, true);
		if (open != (session.view().localPlayer.body.z < 18.0))
			return open ? 698 : 697;
		if (open) {
			for (index in 0...active.level().dialogueActorCount())
				if (play.place(13.5, 8.0, 24.2))
					session.interactWithActor(active.level().dialogueActorIdAt(index));
			if (!says(play.step(), "dialogue.vault.again"))
				return 694;
			// Moss stands farther east. He must also know that the vault is open.
			for (index in 0...active.level().dialogueActorCount())
				if (play.place(20.5, 7.0, 24.2))
					session.interactWithActor(active.level().dialogueActorIdAt(index));
			final english = new LocaleId("en");
			final presentation = active.level().presentation();
			if (!says(play.step(), "dialogue.moss.vault-open")
				|| presentation.dialogueLine(new ScenarioId("dialogue.moss.vault-open"), 0,
					english) != presentation.message(new MessageId("vault_again"), english))
				return 690;
			final air = airOnTheWayIn(session, play);
			if (air < 60)
				return 1000 + air;
		}
		for (visit in 0...2) {
			if (!play.place(12.9, 3.1, 25.5))
				return 696;
			play.step();
			if (!play.place(12.9, 3.1, 27.5) || says(play.step(), "dialogue.vault.wrong-gate") != (visit == 0))
				return 699;
		}
	}
	return 0;
}

/**
	Swim from the surface of the pool into the vault, and return the least air on the way.

	The water has run for some hundred ticks here. The player must
	come up in the air pocket inside. Air is 120 ticks, or six seconds.
	The result is -1 when the pool ran dry at the gate or at its far side, -2 when there is no
	air inside, and -3 when the player has no room to start.
**/
private function airOnTheWayIn(session:GameSession, play:ProblemPlay):Int {
	// A pool drains when it has no lasting source, first where the waterfall is far away.
	for (place in [{x: 5.5, z: 20.5}, {x: 12.5, z: 21.5}]) {
		if (!play.place(place.x, 3.0, place.z))
			return -3;
		for (_ in 0...10)
			play.swim(0.0, 0.0, true);
		if (!session.view().localPlayer.aquatic.headSubmerged)
			return -1;
	}
	if (!play.place(8.5, 4.2, 20.5))
		return -3;
	for (_ in 0...40)
		play.swim(0.0, 0.0, false);
	final full = session.view().localPlayer.aquatic.breathTicks;
	var least = full;
	for (_ in 0...160) {
		final body = session.view().localPlayer.body;
		final west = body.x > 5.2;
		final north = body.x < 7.0 && body.z > 18.5;
		play.swim(west ? -1.0 : 0.0, north ? -1.0 : 0.0, north || west);
		final air = session.view().localPlayer.aquatic.breathTicks;
		if (air < least)
			least = air;
	}
	return session.view().localPlayer.aquatic.breathTicks < full ? -2 : least;
}

/** The effect that one answer asks for, or empty text. */
private function effectOf(result:GameTickResult):String {
	final flow = result.flow;
	if (flow != null)
		for (event in flow.presentation)
			switch event {
				case FlowPresentationEvent.EffectRequested(effect, _):
					return effect.text();
				case _:
			}
	return "";
}

private function hasState(session:GameSession, object:String, state:String):Bool {
	final present = session.statefulObjectState(new ScenarioId(object));
	return present != null && present.text() == state;
}

private function says(result:GameTickResult, dialogue:String):Bool {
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
