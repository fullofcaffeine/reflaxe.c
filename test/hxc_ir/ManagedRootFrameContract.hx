import reflaxe.c.ir.HxcIR;
import reflaxe.c.ir.HxcIRCollectionEffects;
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
	for (message in fixture.diagnose(program))
		if (message.indexOf(REJECTION) >= 0)
			return;
	throw '$label: the validator accepted a wrong collection-free mark';
}

private function renamed(fn:HxcIRFunction, id:String):HxcIRFunction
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
		entryBlockId: fn.entryBlockId,
		blocks: fn.blocks,
		cleanupRegions: fn.cleanupRegions,
		source: fn.source
	};
