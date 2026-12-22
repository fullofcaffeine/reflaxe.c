import reflaxe.c.ir.HxcIR;
import reflaxe.c.ir.HxcIRBlockGraph;
import reflaxe.c.ir.HxcIRLiveness;
import reflaxe.c.ir.HxcIRLocalExposure;
import reflaxe.c.ir.HxcSourceSpan;

/**
	Checks `HxcIRLiveness` against a slow search that cannot share its mistakes.

	A liveness bug is quiet: the analysis still answers, but a collector root
	that ends too early frees an object the program is about to use. Two kinds of
	evidence are kept here. Named cases pin each rule (loops, failure jumps,
	overwritten locals, cleanup, hidden control flow). Generated functions then
	compare every answer with an oracle that follows program paths one step at a
	time.

	The oracle reads the `Step` records that built each function, not the HxcIR,
	so it does not call the compiler's own use, definition, or edge enumerators.
	Module functions are enough because the checks keep no state between runs.
**/
private typedef Step = {
	final reads:Array<Int>;
	final readsLocal:Int;
	final writesLocal:Int;

	/** Value number this step defines, or `-1`. */
	final defines:Int;

	/** Block number an instruction failure jumps to, or `-1`. */
	final failsTo:Int;

	/** Values the failure jump hands to that block, read only after the step has failed. */
	final passes:Array<Int>;
}

private typedef Shape = {
	final values:Int;
	final locals:Int;
	final steps:Array<Array<Step>>;
	final ends:Array<{reads:Array<Int>, targets:Array<Int>}>;
}

private final SOURCE = new HxcSourceSpan("test/hxc_ir/LivenessContract.hx", 1, 1, 1, 1);
private final INT = IRTInt(32, true);

/** Run every liveness check; throws a descriptive string on the first failure. */
function verifyLiveness():Void {
	verifyNamedRules();
	verifyEveryTerminator();
	verifyBlockParameters();
	verifyAlwaysLive();
	verifyHiddenControlFlow();
	verifyAgainstPathSearch();
}

private function live(fn:HxcIRFunction):HxcIRLiveness
	return new HxcIRLiveness(new HxcIRLocalExposure(fn, HxcIRBlockGraph.of(fn)));

private function expect(condition:Bool, rule:String):Void
	if (!condition)
		throw 'liveness: $rule';

/** Loop carry, end at last use, overwrite, and a failure jump that skips the overwrite. */
private function verifyNamedRules():Void {
	// entry: store carried        -> head
	// head:  x = load carried; call(x) may fail to `handler`; store carried
	//        -> head or done
	// done:  return p0
	// handler: load carried
	final fn = build({
		values: 3,
		locals: 1,
		steps: [
			[step([0], -1, 0)],
			[step([], 0, -1, 1), step([1], -1, -1, -1, 3), step([0], -1, 0)],
			[],
			[step([], 0, -1, 2)]
		],
		ends: [end([], [1]), end([0], [1, 2]), end([0], []), end([], [])]
	});
	final facts = live(fn);
	expect(facts.precise, "a well-formed function gets precise answers");
	expect(!facts.isLocalLive(facts.liveIn(0), "l0"), "a local is dead before its first store");
	expect(facts.isLocalLive(facts.liveIn(1), "l0"), "a loop-carried local is live at the loop header");
	expect(!facts.isLocalLive(facts.liveIn(2), "l0"), "a local nobody reads again is dead after the loop");
	expect(facts.isValueLive(facts.liveIn(2), "v0"), "a parameter returned later is live");
	expect(!facts.isValueLive(facts.liveIn(3), "v0"), "a parameter is dead where no route uses it");
	final head = facts.liveAcross(1);
	expect(facts.isLocalLive(head[1], "l0"), "a failure jump keeps a local its handler reads, although the normal route overwrites it");
	expect(!facts.isValueLive(head[1], "v1"), "a value read only by the call is not needed after the call");
	expect(!facts.isLocalLive(head[2], "l0"), "a store replaces the old contents");
	expect(!facts.isValueLive(head[0], "v1"), "a result is not live across the instruction that defines it");
}

/** The generated functions only return, jump, and branch; check the other targets here. */
private function verifyEveryTerminator():Void {
	function reached(rule:String, kind:HxcIRTerminatorKind, routed:Bool = true):Void {
		// b2 reads the local; b1 does not. Only a route to b2 keeps it alive.
		final fn = build({
			values: 2,
			locals: 1,
			steps: [[step([0], -1, 0), step([], -1, -1)], [], [step([], 0, -1, 1)]],
			ends: [end([], []), end([], []), end([], [])]
		});
		fn.blocks[0] = block("b0", fn.blocks[0].instructions, kind);
		final facts = live(fn);
		expect(facts.isLocalLive(facts.liveAcross(0)[1], "l0") == routed, rule);
	}
	function thrown(target:HxcIRFailureTarget):HxcIRTerminatorKind
		return IRTThrow("v0", {
			kind: IRFException,
			target: target,
			arguments: [],
			cleanup: []
		});
	reached("a switch case target is a route", IRTSwitch("v0", [{value: IRCInt("1"), edge: edge("b2")}], edge("b1")));
	reached("a switch default is a route", IRTSwitch("v0", [{value: IRCInt("1"), edge: edge("b1")}], edge("b2")));
	reached("a tag case target is a route", IRTTagSwitch("v0", [{tagName: "A", edge: edge("b2")}], null));
	reached("a tag default is a route", IRTTagSwitch("v0", [{tagName: "A", edge: edge("b1")}], edge("b2")));
	reached("a throw to a block is a route", thrown(IRFTBlock("b2")));
	reached("a throw that leaves the function is not a route", thrown(IRFTPropagate), false);
}

/** An edge argument is read by the edge; the parameter it fills starts in the target. */
private function verifyBlockParameters():Void {
	final fn = build({
		values: 1,
		locals: 0,
		steps: [[step([], -1, -1)], [step([], -1, -1)]],
		ends: [end([], [1]), end([], [])]
	});
	fn.blocks[0] = block("b0", fn.blocks[0].instructions, IRTJump({targetBlockId: "b1", arguments: ["v0"], cleanup: []}));
	fn.blocks[1].parameters.push({id: "joined", type: INT, source: SOURCE});
	fn.blocks[1] = {
		id: "b1",
		parameters: fn.blocks[1].parameters,
		instructions: fn.blocks[1].instructions,
		terminator: {kind: IRTReturn("joined", []), source: SOURCE},
		source: SOURCE
	};
	final facts = live(fn);
	expect(facts.isValueLive(facts.liveAcross(0)[0], "v0"), "an edge argument is live until the edge");
	expect(facts.isValueLive(facts.liveAcross(1)[0], "joined"), "a block parameter is live until its last read");
	expect(!facts.isValueLive(facts.liveIn(1), "joined")
		&& !facts.isValueLive(facts.liveIn(0), "joined"), "a block parameter starts in its own block");

	// A failing call reads `v0` itself and hands `v1` to its handler afterwards.
	final failing = live(build({
		values: 3,
		locals: 0,
		steps: [[step([0], -1, -1, 2, 1, [1])], []],
		ends: [end([], []), end([], [])]
	}));
	final across = failing.liveAcross(0)[0];
	expect(failing.isValueLive(across, "v1"), "a value that a failure edge passes on is needed after the instruction fails");
	expect(!failing.isValueLive(across, "v0"), "an operand that nothing reads again is not needed after the instruction");
}

/** Exposed, cleanup-owned, and non-automatic locals never go dead. */
private function verifyAlwaysLive():Void {
	function unused(storage:HxcIRLocalStorage, ?edit:HxcIRFunction->Void):Bool {
		final fn = build({
			values: 1,
			locals: 1,
			steps: [[step([0], -1, 0)]],
			ends: [end([], [])]
		}, storage);
		if (edit != null)
			edit(fn);
		final facts = live(fn);
		expect(facts.precise, "an always-live local does not make the function imprecise");
		return facts.isLocalLive(facts.liveAcross(0)[0], "l0") && facts.isLocalLive(facts.liveIn(0), "l0");
	}
	expect(!unused(IRLSAutomatic), "an unread automatic local is dead");
	expect(unused(IRLSStatic) && unused(IRLSFrame) && unused(IRLSRegion("r")), "storage that can outlive the block is always live");
	expect(unused(IRLSAutomatic,
		fn -> fn.blocks[0].instructions.push(instruction("address", {id: "a", type: IRTPointer(INT, false)}, IRIOAddress(IRPLocal("l0"))))),
		"a local whose address was taken is always live");
	expect(unused(IRLSAutomatic, fn -> cleanup(fn, IRCADestroy(IRPLocal("l0"), IRISInitialized, IRISDestroyed))),
		"a local that a cleanup action destroys is always live");

	// A cleanup can also read a value inside its place, at any depth.
	for (place in [
		IRPDereference("v1"),
		IRPField(IRPDereference("v1"), "f"),
		IRPIndex(IRPGlobal("g"), "v1"),
		IRPIndex(IRPDereference("v1"), "other")
	]) {
		final fn = build({
			values: 2,
			locals: 0,
			steps: [[step([], -1, -1)]],
			ends: [end([], [])]
		}, IRLSAutomatic, 2);
		cleanup(fn, IRCADeallocate(place, IRIStatic));
		final facts = live(fn);
		final across = facts.liveAcross(0)[0];
		expect(facts.isValueLive(across, "v1") && !facts.isValueLive(across, "v0"), 'only the value inside cleanup place $place is always live');
	}
	final registered = live(build({
		values: 2,
		locals: 0,
		steps: [[step([], -1, -1)]],
		ends: [end([], [])]
	}, IRLSAutomatic, 2, IRPDereference("v1")));
	final kept = registered.liveAcross(0)[0];
	expect(registered.isValueLive(kept, "v1") && !registered.isValueLive(kept, "v0"), "only the value inside an exception cleanup place is always live");
}

/** Control flow or IDs the block graph cannot describe make every fact live. */
private function verifyHiddenControlFlow():Void {
	function hidden(rule:String, edit:HxcIRFunction->Void):Void {
		final fn = build({
			values: 1,
			locals: 1,
			steps: [[step([0], -1, 0)]],
			ends: [end([], [])]
		});
		edit(fn);
		final facts = live(fn);
		final across = facts.liveAcross(0)[0];
		expect(!facts.precise
			&& facts.isValueLive(facts.liveIn(0), "v0")
			&& facts.isValueLive(across, "v0")
			&& facts.isLocalLive(across, "l0"), rule);
	}
	hidden("setjmp makes everything live",
		fn -> fn.blocks[0].instructions.push(instruction("jump", {id: "j", type: IRTBool}, IRIOException(IREFrameSetJmp("r")))));
	hidden("a finally action makes everything live", fn -> cleanup(fn, IRCAFinally("b0")));
	hidden("a repeated block ID makes everything live", fn -> fn.blocks.push(fn.blocks[0]));
	hidden("a repeated value ID makes everything live", fn -> fn.parameters.push(fn.parameters[0]));
	hidden("a missing terminator makes everything live", fn -> fn.blocks[0] = {
		id: "b0",
		parameters: [],
		instructions: fn.blocks[0].instructions,
		terminator: null,
		source: SOURCE
	});
	hidden("an unknown target makes everything live", fn -> fn.blocks.push(block("extra", [], IRTJump(edge("missing")))));
}

/** Compare every answer for generated functions with the path search. */
private function verifyAgainstPathSearch():Void {
	// A fixed linear congruential sequence: the same functions on every run.
	var seed = 20261222;
	function below(limit:Int):Int {
		seed = (seed * 1103515245 + 12345) & 0x3fffffff;
		return (seed >> 8) % limit;
	}
	var liveAnswers = 0;
	var deadAnswers = 0;
	for (round in 0...120) {
		final blocks = 1 + below(6);
		// Every eighth function needs more than one 32-bit word of facts.
		final locals = round % 8 == 0 ? 36 : 1 + below(4);
		var values = 2;
		final steps:Array<Array<Step>> = [];
		for (_ in 0...blocks)
			steps.push([
				for (_ in 0...below(5))
					switch below(4) {
						case 0:
							step([], below(locals), -1, values++);
						case 1:
							step([below(values)], -1, below(locals));
						case 2:
							step([below(values), below(values)], -1, -1, values++, below(blocks), below(2) == 0 ? [] : [below(values)]);
						case _:
							step([below(values)], -1, -1, values++);
					}
			]);
		final shape:Shape = {
			values: values,
			locals: locals,
			steps: steps,
			ends: [
				for (_ in 0...blocks)
					switch below(3) {
						case 0:
							end([below(values)], []);
						case 1:
							end([], [below(blocks)]);
						case _:
							end([below(values)], [below(blocks), below(blocks)]);
					}
			]
		};
		final facts = live(build(shape));
		expect(facts.precise, 'generated function $round must be precise');
		for (position in 0...blocks) {
			final across = facts.liveAcross(position);
			expect(across.length == steps[position].length, 'generated function $round needs one answer per instruction');
			for (fact in 0...values + locals) {
				final isLocal = fact >= values;
				final id = isLocal ? 'l${fact - values}' : 'v$fact';
				for (at in -1...across.length) {
					final set = at < 0 ? facts.liveIn(position) : across[at];
					final actual = isLocal ? facts.isLocalLive(set, id) : facts.isValueLive(set, id);
					final expected = at < 0 ? reaches(shape, position, 0, fact, []) : neededAfter(shape, position, at, fact);
					expect(actual == expected, 'generated function $round, block $position, instruction $at: `$id` must be ${expected ? "live" : "dead"}');
					if (expected)
						liveAnswers++
					else
						deadAnswers++;
				}
			}
		}
	}
	expect(liveAnswers > 1000 && deadAnswers > 1000, "the generated functions must exercise both answers");
}

/** Oracle: what `fact` holds before step `at` is read once that step has finished. */
private function neededAfter(shape:Shape, position:Int, at:Int, fact:Int):Bool {
	final current = shape.steps[position][at];
	if (current.passes.contains(fact) || (current.failsTo >= 0 && reaches(shape, current.failsTo, 0, fact, [])))
		return true;
	return !writes(shape, current, fact) && reaches(shape, position, at + 1, fact, []);
}

/** Oracle: some path from step `at` reads `fact` before replacing it. */
private function reaches(shape:Shape, position:Int, at:Int, fact:Int, visited:Array<String>):Bool {
	final key = '$position:$at';
	if (visited.contains(key))
		return false;
	visited.push(key);
	if (at < shape.steps[position].length) {
		final current = shape.steps[position][at];
		if (current.reads.contains(fact)
			|| current.passes.contains(fact)
			|| (current.readsLocal >= 0 && shape.values + current.readsLocal == fact))
			return true;
		if (current.failsTo >= 0 && reaches(shape, current.failsTo, 0, fact, visited))
			return true;
		return !writes(shape, current, fact) && reaches(shape, position, at + 1, fact, visited);
	}
	if (shape.ends[position].reads.contains(fact))
		return true;
	for (target in shape.ends[position].targets)
		if (reaches(shape, target, 0, fact, visited))
			return true;
	return false;
}

private function writes(shape:Shape, step:Step, fact:Int):Bool
	return step.defines == fact || (step.writesLocal >= 0 && shape.values + step.writesLocal == fact);

private function step(reads:Array<Int>, readsLocal:Int, writesLocal:Int, defines:Int = -1, failsTo:Int = -1, ?passes:Array<Int>):Step
	return {
		reads: reads,
		readsLocal: readsLocal,
		writesLocal: writesLocal,
		defines: defines,
		failsTo: failsTo,
		passes: passes == null ? [] : passes
	};

private function end(reads:Array<Int>, targets:Array<Int>):{reads:Array<Int>, targets:Array<Int>}
	return {reads: reads, targets: targets};

/**
	Turn a shape into HxcIR: value `n` is `vn`, local `n` is `ln`, block `n` is
	`bn`. Every value without a defining step is a parameter; `parameters` limits
	that to the first few. `exceptionPlace` registers one exception cleanup. The result is input for
	an analysis that runs before validation, so its types stay minimal.
**/
private function build(shape:Shape, ?storage:HxcIRLocalStorage, parameters:Int = -1, ?exceptionPlace:HxcIRPlace):HxcIRFunction {
	final defined = [
		for (steps in shape.steps)
			for (step in steps)
				if (step.defines >= 0)
					step.defines
	];
	return {
		id: "liveness",
		displayName: "liveness",
		parameters: [
			for (value in 0...(parameters < 0 ? shape.values : parameters))
				if (!defined.contains(value)) {id: 'v$value', type: INT, source: SOURCE}
		],
		borrowedClassParameterIds: [],
		borrowedClassLocalIds: [],
		managedRoots: [],
		locals: [
			for (local in 0...shape.locals)
				{
					id: 'l$local',
					type: INT,
					storage: storage == null ? IRLSAutomatic : storage,
					initialState: IRISUninitialized,
					source: SOURCE
				}
		],
		returnType: IRTVoid,
		failureConvention: IRFCInfallible,
		entryBlockId: "b0",
		blocks: [
			for (position in 0...shape.steps.length)
				block('b$position', [
					for (at in 0...shape.steps[position].length)
						instruction('i$position.$at', shape.steps[position][at].defines < 0 ? null : {
							id: 'v${shape.steps[position][at].defines}',
							type: INT
						},
							kindOf(shape.steps[position][at]))
				], endOf(shape.ends[position]))
		],
		cleanupRegions: [],
		exceptionCleanups: exceptionPlace == null ? [] : [
			{
				id: "registered",
				storageId: "registered.storage",
				actionId: "action",
				place: exceptionPlace,
				implementation: IRIStatic,
				source: SOURCE
			}
		],
		source: SOURCE
	};
}

private function kindOf(step:Step):HxcIRInstructionKind {
	if (step.readsLocal >= 0)
		return IRIOLoad(IRPLocal('l${step.readsLocal}'));
	if (step.writesLocal >= 0)
		return IRIOStore(IRPLocal('l${step.writesLocal}'), 'v${step.reads[0]}');
	return IRIOCall({
		dispatch: IRCDDirect("callee"),
		arguments: [for (value in step.reads) 'v$value'],
		returnType: INT,
		failure: step.failsTo < 0 ? null : {
			kind: IRFException,
			target: IRFTBlock('b${step.failsTo}'),
			arguments: [for (value in step.passes) 'v$value'],
			cleanup: []
		}
	});
}

private function endOf(end:{reads:Array<Int>, targets:Array<Int>}):HxcIRTerminatorKind
	return switch end.targets {
		case []: IRTReturn(end.reads.length == 0 ? null : 'v${end.reads[0]}', []);
		case [target]: IRTJump(edge('b$target'));
		case targets: IRTBranch('v${end.reads[0]}', edge('b${targets[0]}'), edge('b${targets[1]}'));
	};

private function cleanup(fn:HxcIRFunction, kind:HxcIRCleanupActionKind):Void
	fn.cleanupRegions.push({
		id: "region",
		parentId: null,
		actions: [
			{
				id: "action",
				idempotence: IRCExactlyOnce,
				kind: kind,
				source: SOURCE
			}
		],
		source: SOURCE
	});

private function instruction(id:String, result:Null<HxcIRResult>, kind:HxcIRInstructionKind):HxcIRInstruction
	return {
		id: id,
		result: result,
		kind: kind,
		source: SOURCE
	};

private function edge(target:String):HxcIRBlockEdge
	return {targetBlockId: target, arguments: [], cleanup: []};

private function block(id:String, instructions:Array<HxcIRInstruction>, kind:HxcIRTerminatorKind):HxcIRBlock
	return {
		id: id,
		parameters: [],
		instructions: instructions,
		terminator: {kind: kind, source: SOURCE},
		source: SOURCE
	};
