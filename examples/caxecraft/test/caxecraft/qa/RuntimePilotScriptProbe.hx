package caxecraft.qa;

import caxecraft.pilot.PilotScript.PilotAction;
import caxecraft.pilot.PilotScript;
import caxecraft.pilot.RuntimePilotScript;
import caxecraft.pilot.RuntimePilotScript.RuntimePilotExpectationKind;
import caxecraft.pilot.RuntimePilotScript.RuntimePilotObservation;
import caxecraft.pilot.RuntimePilotScript.RuntimePilotReadResult;
import caxecraft.pilot.RuntimePilotScript.RuntimePilotRunResult;
import haxe.io.Bytes;
import caxecraft.qa.AgentWorldObservationChecks.checkAgentWorldObservations;

/**
 * Proves the generic parser and observer for reloadable content journeys.
 *
 * The fixture uses synthetic names, so this test cannot teach the runner about
 * a shipped campaign. Eval and generated C must accept the same valid bytes and
 * reject malformed bytes with the same source line.
 */
final class RuntimePilotScriptProbe {
	/** Native harness result. Zero means that all Haxe-owned checks passed. */
	@:expose("hxc_caxecraft_qa_RuntimePilotScriptProbe_observed")
	public static var observed:Int = -1;

	/** Identity of the run recording below, taken before recordings could allow flight. */
	static inline final RUNNER_HASH:Int = -2062436058;

	/** Run the complete focused contract under Eval or generated native C. */
	static function main():Void {
		observed = runChecks();
		#if eval
		Sys.println(observed);
		#end
	}

	/** Check parsing, bounds, generic observations, and located rejection. */
	static function runChecks():Int {
		checkAgentWorldObservations();
		final source = Bytes.ofString("PILOSCRIPT 1\n" + "name synthetic-journey\n" + "frames 9\n" + "action 0 menu-next\n" + "action 1 menu-confirm\n"
			+ "hold 2 4 forward\n" + "checkpoint 1 capture title-selection\n" + "expect 1 screen campaign\n" + "expect 1 level synthetic-level\n"
			+ "expect 1 objective objective.synthetic\n" + "expect 1 dialogue dialogue.synthetic\n" + "expect 1 journal journal.synthetic\n"
			+ "expect 1 generation 2\n" + "expect 1 publications 1\n" + "action 5 forward-descend\n" + "expect 5 medium submerged\n"
			+ "expect 5 equipment synthetic-gear\n" + "expect 5 lanterns 2\n" + "expect 5 sand 1\n" + "expect 5 position 4,3,2\n"
			+ "expect 5 object-state synthetic.gate=synthetic:open\n" + "action 6 toggle-camera\n" + "action 7 change-language\n" + "end\n");
		final script = switch RuntimePilotScript.read(source, "synthetic.piloscript") {
			case RuntimePilotReady(value): value;
			case RuntimePilotRejected(diagnostic):
				throw 'valid synthetic Piloscript was rejected at ${diagnostic.line}: ${diagnostic.message}';
		};
		require(script.stableName() == "synthetic-journey", "the stable script name changed");
		require(script.frameLimit() == 9, "the frame limit changed");
		require(script.actionAt(0) == PilotAction.MenuNext, "the first action changed");
		require(script.actionAt(1) == PilotAction.MenuConfirm, "the second action changed");
		require(script.actionAt(2) == PilotAction.Forward && script.actionAt(4) == PilotAction.Forward, "the held action range changed");
		require(script.actionAt(5) == PilotAction.ForwardDescend, "the downward-swim action changed");
		require(PilotScript.changeLanguagePressed(script.actionAt(7)), "the language action changed");
		require(script.actionAt(6) == PilotAction.ToggleCamera
			&& PilotScript.cameraTogglePressed(script.actionAt(6)), "the camera-toggle action changed");
		require(script.actionAt(8) == PilotAction.Quit && script.actionAt(9) == PilotAction.Quit, "the bounded quit rule changed");
		final checkpoint = script.checkpointAt(1);
		require(checkpoint != null && checkpoint.label == "title-selection", "the capture checkpoint changed");
		require(script.expectationCountAt(1) == 7, "the expectation count changed");
		require(script.expectationAt(1, 0).kind == RuntimePilotExpectationKind.Screen, "the first expectation kind changed");

		final matching:RuntimePilotObservation = {
			screen: "campaign",
			mode: "adventure",
			level: "synthetic-level",
			objective: "objective.synthetic",
			dialogue: "dialogue.synthetic",
			journal: "journal.synthetic",
			generation: 2,
			publications: 1,
			cellX: 4,
			cellY: 3,
			cellZ: 2,
			aquaticMedium: "submerged",
			aquaticEquipment: "synthetic-gear",
			lanterns: 2,
			sand: 1,
			statefulObjectIds: ["synthetic.gate"],
			statefulObjectStates: ["synthetic:open"]
		};
		switch script.observe(1, matching) {
			case RuntimePilotFrameAccepted:
			case RuntimePilotFrameRejected(_):
				throw "matching semantic state was rejected";
		}
		switch script.observe(5, matching) {
			case RuntimePilotFrameAccepted:
			case RuntimePilotFrameRejected(_):
				throw "matching generic object state was rejected";
		}
		final wrong:RuntimePilotObservation = {
			screen: "campaign",
			mode: "adventure",
			level: "wrong-level",
			objective: "objective.synthetic",
			dialogue: "dialogue.synthetic",
			journal: "journal.synthetic",
			generation: 2,
			publications: 1,
			cellX: 4,
			cellY: 3,
			cellZ: 2,
			aquaticMedium: "submerged",
			aquaticEquipment: "synthetic-gear",
			lanterns: 2,
			sand: 1,
			statefulObjectIds: ["synthetic.gate"],
			statefulObjectStates: ["synthetic:sealed"]
		};
		switch script.observe(1, wrong) {
			case RuntimePilotFrameRejected(diagnostic):
				require(diagnostic.line == 9, "the mismatch lost its expectation line");
				require(diagnostic.message.indexOf("synthetic-level") >= 0, "the mismatch lost its independent expectation");
			case RuntimePilotFrameAccepted:
				throw "wrong semantic state passed";
		}

		expectRejected("PILOSCRIPT 1\nname bad\nframes 3\naction 1 unknown\nend\n", 4, "unknown action");
		expectRejected("PILOSCRIPT 1\nname bad\nframes 501\nend\n", 3, "frame limit");
		expectRejected("PILOSCRIPT 1\nname bad\nframes 3\ncheckpoint 1 capture ../escape\nend\n", 4, "capture label");
		expectRejected("PILOSCRIPT 1\nname bad\nframes 3\naction 0 idle\naction 0 menu-next\nend\n", 5, "duplicate action");
		expectRejected("PILOSCRIPT 1\nname bad\nframes 4\nhold 1 3 forward\nend\n", 4, "held final frame");
		expectRejected("PILOSCRIPT 1\nname bad\nframes 5\nhold 1 3 forward\naction 2 idle\nend\n", 5, "overlapping action");
		expectRejected("PILOSCRIPT 1\nname bad\nframes 3\nexpect 1 object-state missing-pair\nend\n", 4, "object-state pair");
		expectRejected("PILOSCRIPT 1\nname bad\nframes 3\ninspect-radius 7\nend\n", 4, "inspect radius");
		final explicitQuit = switch RuntimePilotScript.read(Bytes.ofString("PILOSCRIPT 1\nname live-session\nframes 2\ninspect-radius 5\naction 0 quit\nend\n"),
			"live-session.piloscript") {
			case RuntimePilotReady(value): value;
			case RuntimePilotRejected(diagnostic):
				throw 'explicit quit was rejected at ${diagnostic.line}: ${diagnostic.message}';
		};
		require(explicitQuit.actionAt(0) == PilotAction.Quit, "the explicit live-session quit action changed");
		final runner = switch RuntimePilotScript.read(Bytes.ofString("PILOSCRIPT 1\nname runner\nframes 5\nhold 0 1 forward-run\naction 2 forward\naction 3 run\nend\n"),
			"runner.piloscript") {
			case RuntimePilotReady(value): value;
			case RuntimePilotRejected(diagnostic):
				throw 'the run action was rejected at ${diagnostic.line}: ${diagnostic.message}';
		};
		final run = runner.actionAt(1);
		require(run == PilotAction.ForwardRun && PilotScript.runHeld(run) && PilotScript.moveForward(run) == 1.0, "the run action changed");
		require(!PilotScript.descendHeld(run) && !PilotScript.jumpPressed(run), "the run action asks for something else, too");
		require(!PilotScript.runHeld(runner.actionAt(2)) && !PilotScript.runHeld(PilotAction.ForwardDescend), "an older action runs now");
		final waiting = runner.actionAt(3);
		require(PilotScript.runHeld(waiting)
			&& !PilotScript.descendHeld(waiting)
			&& PilotScript.moveForward(waiting) == 0.0
			&& PilotScript.moveRight(waiting) == 0.0,
			"the held run key alone changed");
		// Only a recording that says so may fly. An older one keeps its old results and identity.
		final flightRecords = "action 0 jump\naction 1 jump\naction 2 fly\nend\n";
		final grounded = readFlight("PILOSCRIPT 1\nname flight\nframes 5\n" + flightRecords);
		final flier = readFlight("PILOSCRIPT 1\nname flight\nframes 5\nallow flight\n" + flightRecords);
		require(!runner.allowsFlight() && !grounded.allowsFlight() && flier.allowsFlight(), "the permission of a recording changed");
		require(flier.inputHash() != grounded.inputHash(), "the identity of a recording omits its permission");
		require(runner.inputHash() == RUNNER_HASH, "an older recording lost its identity");
		require(flier.actionAt(2) == PilotAction.Fly
			&& PilotScript.flyPressed(PilotAction.Fly)
			&& !PilotScript.flyPressed(PilotAction.Jump)
			&& !PilotScript.jumpPressed(PilotAction.Fly),
			"the flight action changed");
		expectRejected("PILOSCRIPT 1\nname bad\nframes 3\nallow swimming\nend\n", 4, "unknown permission");
		expectRejected("PILOSCRIPT 1\nname bad\nframes 3\nallow flight\nallow flight\nend\n", 5, "repeated permission");
		require(explicitQuit.inspectionRadius() == 5, "the bounded live-session inspection radius changed");
		return 0;
	}

	/** Read one recording that must be valid. */
	static function readFlight(source:String):RuntimePilotScript
		return switch RuntimePilotScript.read(Bytes.ofString(source), "flight.piloscript") {
			case RuntimePilotReady(value): value;
			case RuntimePilotRejected(diagnostic):
				throw 'the flight recording was rejected at ${diagnostic.line}: ${diagnostic.message}';
		};

	/** Require one malformed source to fail at the manually authored line. */
	static function expectRejected(source:String, line:Int, fragment:String):Void {
		switch RuntimePilotScript.read(Bytes.ofString(source), "malformed.piloscript") {
			case RuntimePilotReady(_):
				throw 'malformed Piloscript passed: $fragment';
			case RuntimePilotRejected(diagnostic):
				require(diagnostic.line == line, '$fragment reported line ${diagnostic.line} instead of $line');
		}
	}

	/** Stop at the first contract error with a useful Eval diagnostic. */
	static inline function require(condition:Bool, message:String):Void {
		if (!condition)
			throw message;
	}
}
