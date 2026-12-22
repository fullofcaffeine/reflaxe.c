import reflaxe.c.ir.HxcIR;
import reflaxe.c.ir.HxcIRCollectionEffects;
import reflaxe.c.ir.HxcIRManagedRootFrame.publishedManagedRoots;
import reflaxe.c.ir.HxcIRManagedRootFrame.requiresManagedRootFrame;
import reflaxe.c.ir.HxcIRManagedRootPlanner;
import reflaxe.c.runtime.RuntimeFeatureCatalog;

/** What the contract borrows from the golden: a program with a managed receiver, and the validator's messages. */
typedef ManagedRootFrameFixture = {
	/** A fresh valid program whose first function returns a span borrowed from its one managed parameter. */
	final makeProgram:() -> HxcIRProgram;

	/** Every validator message for an invalid program. */
	final diagnose:HxcIRProgram->Array<String>;
}

/** The class instance that the fixture program stores in the collector's heap. */
private inline final MANAGED_INSTANCE = "instance.class.root";

/** The start of the validator message that rejects a wrong `collectionFree` answer. */
private inline final REJECTION = "function is marked collection-free, but";

/** Part of the validator message that rejects a wrong `afterLastCollection` answer. */
private inline final LATE_REJECTION = "is marked as defined after the last possible collection, but";

/**
	Prove which functions lose their garbage-collector root frame, and that a
	wrong answer is caught.

	Each case adds operations to a small managed getter and asks two independent
	questions. Does the planner reach the expected answer? And when a function
	that may collect is marked collection-free by hand, does the validator reject
	it? The second question matters most: a missing frame would let the collector
	free an object that is still in use.
**/
function verifyManagedRootFrames(fixture:ManagedRootFrameFixture):Void {
	requireGetterWithoutFrame(fixture);
	requireOperationEffects(fixture);
	requireFunctionShapes(fixture);
	requireCallEffects(fixture);
	requireLateRoots(fixture);
	requireListedFeaturesAvoidCollector();
}

/** The getter keeps its semantic root, and `keepAllFrames` restores its frame. */
private function requireGetterWithoutFrame(fixture:ManagedRootFrameFixture):Void {
	final program = fixture.makeProgram();
	final getter = program.modules[0].functions[0];
	if (!requiresManagedRootFrame(getter))
		throw "an unplanned function must keep its root frame";
	new HxcIRManagedRootPlanner().run(program);
	if (requiresManagedRootFrame(getter))
		throw "receiver span getter kept a needless root frame";
	final roots = getter.managedRoots;
	if (roots == null || roots.length != 1)
		throw "leaving out the frame changed the semantic receiver root";
	new HxcIRManagedRootPlanner().run(program, true);
	if (!requiresManagedRootFrame(getter))
		throw "keepAllFrames did not restore the root frame";
}

/** Classify one added instruction at a time. */
private function requireOperationEffects(fixture:ManagedRootFrameFixture):Void {
	final receiver = fixture.makeProgram().modules[0].functions[0].parameters[0].id;
	final integer = IRTInt(32, true);
	final managed = IRTPointer(IRTInstance(MANAGED_INSTANCE), true);
	final field = IRPField(IRPDereference(receiver), "values");
	final unwinds:HxcIRFailureEdge = {
		kind: IRFException,
		target: IRFTUnwind,
		arguments: [],
		cleanup: []
	};
	function call(dispatch:HxcIRCallDispatch, returnType:HxcIRTypeRef = IRTVoid, ?failure:HxcIRFailureEdge):HxcIRInstructionKind
		return IRIOCall({
			dispatch: dispatch,
			arguments: [],
			returnType: returnType,
			failure: failure
		});
	function check(label:String, kind:HxcIRInstructionKind, type:Null<HxcIRTypeRef>, free:Bool):Void
		requireAnswer(fixture, label, free, fn -> fn.blocks[0].instructions.unshift({
			id: "extra",
			kind: kind,
			result: type == null ? null : {id: "extra.result", type: type},
			source: fn.source
		}));

	check("constant", IRIOConstant(IRCInt("1")), integer, true);
	check("store", IRIOStore(field, receiver), null, true);
	check("managed field load", IRIOLoad(field), managed, true);
	check("null check", IRIONullCheck(receiver, IRNCPCheckedAbort("portable", "debug")), null, true);
	check("static arithmetic", IRIOUnary("identity", receiver, IRIStatic), integer, true);
	check("compiler-written helper", IRIOUnary("identity", receiver, IRIProgramLocal("helper")), integer, true);
	check("String retain", IRIORetain(field, IRIRuntime("string")), null, true);
	check("retain through an unlisted feature", IRIORetain(field, IRIRuntime("typed-map")), null, false);
	check("opaque sequence", IRIOSequence("opaque"), null, false);
	check("carrier retain", IRIOAcquireManagedCarrier(field, receiver, IRMCARetainBorrowed(IRIRuntime("array"))), null, true);
	check("carrier retain through an unlisted feature", IRIOAcquireManagedCarrier(field, receiver, IRMCARetainBorrowed(IRIRuntime("typed-map"))), null, false);
	check("stack allocation", IRIOAllocate(integer, IRAStack, IRIStatic, null), integer, true);
	check("collector allocation", IRIOAllocate(IRTInstance(MANAGED_INSTANCE), IRAShared, IRIRuntime("gc"), null), managed, false);
	check("Dynamic box", IRIODynamic(IRDBox(receiver, "operation")), IRTDynamic, false);
	check("exception frame", IRIOException(IREFramePush("region")), null, false);
	check("trace", IRIOTrace(field, IRIStatic), null, false);

	check("String runtime call", call(IRCDRuntime("string", "concat")), IRTManagedString, true);
	check("runtime call that throws", call(IRCDRuntime("string", "concat"), IRTVoid, unwinds), null, false);
	check("Array element read", call(IRCDRuntime("array", "get-checked"), managed), managed, true);
	check("Array pop", call(IRCDRuntime("array", "pop"), managed), managed, true);
	check("Array push", call(IRCDRuntime("array", "push"), integer), integer, true);
	check("managed Array copy", call(IRCDRuntime("array", "copy"), managed), managed, false);
	check("managed Array literal", call(IRCDRuntime("array", "create-literal"), managed), managed, false);
	check("managed Array splice", call(IRCDRuntime("array", "splice-copy"), managed), managed, false);
	check("managed Array copy without a result", call(IRCDRuntime("array", "copy"), managed), null, false);
	check("Array sort", call(IRCDRuntime("array", "sort")), null, false);
	check("typed map", call(IRCDRuntime("object-map", "exists"), IRTBool), IRTBool, false);
	check("collector call", call(IRCDRuntime("gc", "collect")), null, false);
	check("unknown runtime feature", call(IRCDRuntime("future-feature", "work")), null, false);
	check("virtual call", call(IRCDVirtual("slot", receiver)), null, false);
	check("interface call", call(IRCDInterface("interface", "slot", receiver)), null, false);
	check("closure call", call(IRCDClosure(receiver)), null, false);
	check("native call", call(IRCDNative("may_call_back")), null, false);
	check("intrinsic call", call(IRCDIntrinsic("intrinsic")), null, false);
	check("call to a missing function", call(IRCDDirect("fn.missing")), null, false);
}

/** Exceptions, `finally`, throwing, and incomplete blocks keep the frame; ordinary cleanup does not. */
private function requireFunctionShapes(fixture:ManagedRootFrameFixture):Void {
	function withEnd(fn:HxcIRFunction, terminator:Null<HxcIRTerminator>):Void
		fn.blocks.push({
			id: "other",
			parameters: [],
			instructions: [],
			terminator: terminator,
			source: fn.source
		});
	function withCleanup(kind:HxcIRCleanupActionKind):HxcIRFunction->Void
		return fn -> fn.cleanupRegions.push({
			id: "region",
			parentId: null,
			actions: [
				{
					id: "action",
					kind: kind,
					idempotence: IRCExactlyOnce,
					source: fn.source
				}
			],
			source: fn.source
		});
	final place = IRPLocal("local");
	requireAnswer(fixture, "a second returning block", true, fn -> withEnd(fn, {kind: IRTReturn(null, []), source: fn.source}));
	requireAnswer(fixture, "a throw", false, fn -> withEnd(fn, {
		kind: IRTThrow("value", {
			kind: IRFException,
			target: IRFTPropagate,
			arguments: [],
			cleanup: []
		}),
		source: fn.source
	}));
	requireAnswer(fixture, "a missing terminator", false, fn -> withEnd(fn, null));
	requireAnswer(fixture, "String cleanup", true, withCleanup(IRCARelease(place, IRIRuntime("string"))));
	requireAnswer(fixture, "cleanup through an unlisted feature", false, withCleanup(IRCARelease(place, IRIRuntime("typed-map"))));
	requireAnswer(fixture, "a finally block", false, withCleanup(IRCAFinally("other")));
}

/** A caller is as safe as its callees, through chains, cycles, and later replanning. */
private function requireCallEffects(fixture:ManagedRootFrameFixture):Void {
	// Each entry lists a function's callees; "allocate" stands for a managed allocation.
	function plan(calls:Array<{id:String, callees:Array<String>}>):HxcIRProgram {
		final program = fixture.makeProgram();
		final functions = program.modules[0].functions;
		functions.resize(0);
		for (entry in calls) {
			final fn = fixture.makeProgram().modules[0].functions[0];
			for (index => callee in entry.callees)
				fn.blocks[0].instructions.unshift({
					id: 'call.$index',
					kind: callee == "allocate" ? IRIOAllocate(IRTInstance(MANAGED_INSTANCE), IRAShared, IRIRuntime("gc"), null) : IRIOCall({
						dispatch: IRCDDirect(callee),
						arguments: [],
						returnType: IRTVoid,
						failure: null
					}),
					result: null,
					source: fn.source
				});
			functions.push(renamed(fn, entry.id));
		}
		new HxcIRManagedRootPlanner().run(program);
		return program;
	}
	function freeIds(program:HxcIRProgram):String
		return [for (fn in program.modules[0].functions) if (fn.collectionFree == true) fn.id].join(",");
	function require(label:String, calls:Array<{id:String, callees:Array<String>}>, expected:String):Void {
		final actual = freeIds(plan(calls));
		if (actual != expected)
			throw '$label: collection-free functions were [$actual], expected [$expected]';
	}
	require("chain", [{id: "a", callees: ["b"]}, {id: "b", callees: ["c"]}, {id: "c", callees: []}], "a,b,c");
	require("chain that allocates", [
		{id: "a", callees: ["b"]},
		{id: "b", callees: ["c"]},
		{id: "c", callees: ["allocate"]},
		{id: "d", callees: []}
	], "d");
	require("recursion", [{id: "a", callees: ["a", "b"]}, {id: "b", callees: ["a"]}], "a,b");
	require("recursion that allocates", [
		{id: "a", callees: ["b"]},
		{id: "b", callees: ["a", "c"]},
		{id: "c", callees: ["allocate"]}
	], "");
	require("caller that allocates", [{id: "a", callees: ["b", "allocate"]}, {id: "b", callees: []}], "b");

	// A body can change between compile-server requests, so an old answer must not survive.
	final program = plan([{id: "a", callees: ["b"]}, {id: "b", callees: []}]);
	final callee = program.modules[0].functions[1];
	callee.blocks[0].instructions.unshift({
		id: "late",
		kind: IRIOAllocate(IRTInstance(MANAGED_INSTANCE), IRAShared, IRIRuntime("gc"), null),
		result: null,
		source: callee.source
	});
	requireRejection(fixture, program, "a callee that allocates after planning");
	new HxcIRManagedRootPlanner().run(program);
	if (freeIds(program) != "")
		throw "planning again kept an outdated collection-free answer";
	program.modules[0].functions[0].collectionFree = true;
	requireRejection(fixture, program, "a marked caller of an unmarked function");
}

/**
	Which roots get a slot in a function that can collect.

	Each case replaces the getter's body with small blocks. An instruction is
	written as `allocate:x`, `load:x`, `call:x` (a function that allocates), or
	`safe:x` (a collection-free function), where `x` names its managed result. The
	expected list names the values that must be published; the receiver is always
	one of them, because it exists before the first instruction.

	Every root that must be published is then marked by hand, one at a time, and
	the validator has to object.
**/
private function requireLateRoots(fixture:ManagedRootFrameFixture):Void {
	final managed = IRTPointer(IRTInstance(MANAGED_INSTANCE), true);
	function build(blocks:Array<{id:String, code:Array<String>, next:Array<String>}>, ?change:HxcIRFunction->Void):HxcIRProgram {
		final program = fixture.makeProgram();
		final functions = program.modules[0].functions;
		final template = functions[0];
		final source = template.source;
		function direct(target:String):HxcIRInstructionKind
			return IRIOCall({
				dispatch: IRCDDirect(target),
				arguments: [],
				returnType: managed,
				failure: null
			});
		final allocate = IRIOAllocate(IRTInstance(MANAGED_INSTANCE), IRAShared, IRIRuntime("gc"), null);
		function bodyOf(blocks:Array<{id:String, code:Array<String>, next:Array<String>}>):Array<HxcIRBlock>
			return [
				for (block in blocks)
					{
						id: block.id,
						parameters: [],
						instructions: [
							for (text in block.code) {
								final parts = text.split(":");
								{
									id: "instruction." + parts[1],
									kind: switch parts[0] {
										case "allocate": allocate;
										case "call": direct("fn.allocates");
										case "safe": direct("fn.safe");
										case "load": IRIOLoad(IRPField(IRPDereference(template.parameters[0].id), "values"));
										case other: throw 'unknown test operation `$other`';
									},
									result: {id: parts[1], type: managed},
									source: source
								};
							}
						],
						terminator: {
							kind: switch block.next {
								case []: IRTReturn(null, []);
								case [only]: IRTJump({targetBlockId: only, arguments: [], cleanup: []});
								case [yes, no]: IRTBranch(template.parameters[0].id, {targetBlockId: yes, arguments: [], cleanup: []},
										{targetBlockId: no, arguments: [], cleanup: []});
								case _: throw "a test block has at most two successors";
							},
							source: source
						},
						source: source
					}
			];
		functions.resize(0);
		final tested = withBlocks(template, "fn.tested", bodyOf(blocks));
		if (change != null)
			change(tested);
		functions.push(tested);
		functions.push(withBlocks(fixture.makeProgram().modules[0].functions[0], "fn.allocates", bodyOf([{id: "entry", code: ["allocate:x"], next: []}])));
		functions.push(withBlocks(fixture.makeProgram().modules[0].functions[0], "fn.safe", bodyOf([{id: "entry", code: ["load:x"], next: []}])));
		return program;
	}
	function require(label:String, blocks:Array<{id:String, code:Array<String>, next:Array<String>}>, expected:String, ?change:HxcIRFunction->Void):Void {
		final program = build(blocks, change);
		new HxcIRManagedRootPlanner().run(program);
		final fn = program.modules[0].functions[0];
		final receiver = fn.parameters[0].id;
		final published = [
			for (root in publishedManagedRoots(fn))
				if (root.valueId != receiver) root.valueId
		].join(",");
		if (published != expected)
			throw '$label: published roots were [$published], expected [$expected]';
		final roots = fn.managedRoots;
		if (roots == null)
			throw '$label: the semantic roots disappeared';
		if (hasMessage(fixture, program, LATE_REJECTION))
			throw '$label: the validator rejected a correct mark';
		for (root in roots)
			if (root.afterLastCollection != true) {
				root.afterLastCollection = true;
				if (!hasMessage(fixture, program, LATE_REJECTION))
					throw '$label: the validator accepted a wrong mark on `${root.valueId}`';
				root.afterLastCollection = false;
			}
		new HxcIRManagedRootPlanner().run(program, true);
		if (publishedManagedRoots(fn).length != roots.length)
			throw '$label: keepAllFrames did not publish every root';
	}

	require("only the last allocation", [{id: "entry", code: ["allocate:a", "allocate:b"], next: []}], "a");
	require("reads after the last allocation", [{id: "entry", code: ["load:a", "allocate:b", "load:c"], next: []}], "a");
	require("a call that allocates", [{id: "entry", code: ["allocate:a", "load:b", "call:c", "load:d"], next: []}], "a,b");
	require("a collection-free call", [{id: "entry", code: ["allocate:a", "load:b", "safe:c"], next: []}], "");
	require("an allocation in a later block", [
		{id: "entry", code: ["allocate:a"], next: ["middle"]},
		{id: "middle", code: ["load:b"], next: ["last"]},
		{id: "last", code: ["allocate:c", "load:d"], next: []}
	], "a,b");
	require("an allocation on one of two routes", [
		{id: "entry", code: ["allocate:a"], next: ["left", "right"]},
		{id: "left", code: ["load:b", "allocate:c"], next: ["join"]},
		{id: "right", code: ["load:d"], next: ["join"]},
		{id: "join", code: ["load:e"], next: []}
	], "a,b");
	require("a loop", [
		{id: "entry", code: ["load:a"], next: ["loop"]},
		{id: "loop", code: ["load:b", "allocate:c", "load:d"], next: ["loop", "exit"]},
		{id: "exit", code: ["load:e"], next: []}
	], "a,b,c,d");
	require("a loop through a later block", [
		{id: "entry", code: ["load:a"], next: ["loop"]},
		{id: "loop", code: ["load:b"], next: ["back", "exit"]},
		{id: "back", code: ["allocate:c", "load:d"], next: ["loop"]},
		{id: "exit", code: ["load:e"], next: []}
	], "a,b,c,d");
	// Blocks listed against the direction of flow need more than one pass. The plan lists roots in block order.
	require("blocks in an unusual order", [
		{id: "entry", code: ["load:a"], next: ["second"]},
		{id: "third", code: ["load:c"], next: ["fourth"]},
		{id: "second", code: ["load:b"], next: ["third"]},
		{id: "fourth", code: ["allocate:d", "load:e"], next: []}
	], "a,c,b");
	// Exception handling and unsafe cleanup can collect at places that no instruction shows.
	function endWith(fn:HxcIRFunction, terminator:Null<HxcIRTerminator>):Void {
		final entry = fn.blocks[0];
		fn.blocks[0] = {
			id: entry.id,
			parameters: entry.parameters,
			instructions: entry.instructions,
			terminator: terminator,
			source: entry.source
		};
	}
	final straight = [{id: "entry", code: ["allocate:a", "load:b"], next: []}];
	require("a throw at the end", straight, "a,b", fn -> endWith(fn, {
		kind: IRTThrow("b", {
			kind: IRFException,
			target: IRFTPropagate,
			arguments: [],
			cleanup: []
		}),
		source: fn.source
	}));
	require("a missing terminator", straight, "a,b", fn -> endWith(fn, null));
	require("an unknown jump target", straight, "a,b", fn -> endWith(fn, {
		kind: IRTJump({targetBlockId: "missing", arguments: [], cleanup: []}),
		source: fn.source
	}));
	require("unsafe cleanup", straight, "a,b", fn -> fn.cleanupRegions.push({
		id: "region",
		parentId: null,
		actions: [
			{
				id: "action",
				kind: IRCARelease(IRPLocal("local"), IRIRuntime("typed-map")),
				idempotence: IRCExactlyOnce,
				source: fn.source
			}
		],
		source: fn.source
	}));
	require("a failure that is caught in a block that allocates", [
		{id: "entry", code: ["allocate:a", "load:b"], next: []},
		{id: "handler", code: ["allocate:c"], next: []}
	], "a,b", fn -> fn.blocks[0].instructions.push({
		id: "fails",
		kind: IRIOCall({
			dispatch: IRCDRuntime("string", "concat"),
			arguments: [],
			returnType: IRTVoid,
			failure: {
				kind: IRFException,
				target: IRFTBlock("handler"),
				arguments: [],
				cleanup: []
			}
		}),
		result: null,
		source: fn.source
	}));
}

/** No feature in the safe list may bring in the collector, directly or through another feature. */
private function requireListedFeaturesAvoidCollector():Void {
	final dependencies:Map<String, Array<String>> = [];
	for (definition in RuntimeFeatureCatalog.definitions())
		dependencies.set(definition.id.text(), [for (dependency in definition.dependencies) dependency.text()]);
	for (feature in HxcIRCollectionEffects.COLLECTOR_FREE_FEATURES) {
		final pending = [feature];
		final seen:Map<String, Bool> = [];
		while (pending.length > 0) {
			final current = pending.pop();
			if (seen.exists(current))
				continue;
			seen.set(current, true);
			final next = dependencies.get(current);
			if (next == null)
				throw 'collection-free runtime feature `$feature` reaches unknown feature `$current`';
			if (current == "gc")
				throw 'runtime feature `$feature` is listed as collection-free but depends on the collector';
			for (dependency in next)
				pending.push(dependency);
		}
	}
}

/**
	Change the getter, plan the program, and compare the answer. When a
	collection is possible, also mark the function by hand and require the
	validator to object.
**/
private function requireAnswer(fixture:ManagedRootFrameFixture, label:String, free:Bool, change:HxcIRFunction->Void):Void {
	final program = fixture.makeProgram();
	final fn = program.modules[0].functions[0];
	change(fn);
	new HxcIRManagedRootPlanner().run(program);
	if ((fn.collectionFree == true) != free)
		throw '$label: collection-free was ${fn.collectionFree}, expected $free';
	if (requiresManagedRootFrame(fn) == free)
		throw '$label: the root frame does not follow the collection-free answer';
	if (!free) {
		fn.collectionFree = true;
		requireRejection(fixture, program, label);
	}
}

private function requireRejection(fixture:ManagedRootFrameFixture, program:HxcIRProgram, label:String):Void {
	if (!hasMessage(fixture, program, REJECTION))
		throw '$label: the validator accepted a wrong collection-free mark';
}

private function hasMessage(fixture:ManagedRootFrameFixture, program:HxcIRProgram, text:String):Bool
	return Lambda.exists(fixture.diagnose(program), message -> message.indexOf(text) >= 0);

private function renamed(fn:HxcIRFunction, id:String):HxcIRFunction
	return withBlocks(fn, id, fn.blocks);

private function withBlocks(fn:HxcIRFunction, id:String, blocks:Array<HxcIRBlock>):HxcIRFunction
	return {
		id: id,
		displayName: id,
		parameters: fn.parameters,
		borrowedClassParameterIds: fn.borrowedClassParameterIds,
		borrowedClassLocalIds: fn.borrowedClassLocalIds,
		managedRoots: fn.managedRoots,
		locals: fn.locals,
		returnType: fn.returnType,
		borrowedSpanReturn: fn.borrowedSpanReturn,
		failureConvention: fn.failureConvention,
		entryBlockId: blocks[0].id,
		blocks: blocks,
		cleanupRegions: fn.cleanupRegions,
		source: fn.source
	};
