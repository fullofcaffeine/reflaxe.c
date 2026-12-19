import reflaxe.c.ir.HxcIR;
import reflaxe.c.ir.HxcIRManagedRootFrame.requiresManagedRootFrame;

/**
	Keep the physical-frame optimization narrower than semantic root validation.

	The supplied factory creates the independently validated managed receiver
	fixture. Each mutation asks whether an extra operation could silently inherit
	its frame exemption. Malformed-root rejection remains in HxcIRGolden.
**/
function verifyManagedRootFrames(makeGetter:() -> HxcIRFunction):Void {
	final getter = makeGetter();
	if (requiresManagedRootFrame(getter))
		throw "immediate receiver span getter retained a needless physical frame";
	if (getter.managedRoots == null || getter.managedRoots.length != 1)
		throw "physical-frame decision changed the semantic receiver root";
	final receiver = getter.parameters[0].id;
	final forbidden = [
		IRIOSequence("unreviewed-operation"),
		IRIOConstant(IRCInt("1")),
		IRIOStore(IRPField(IRPDereference(receiver), "values"), receiver),
		IRIOUnary("identity", receiver, IRIStatic),
		IRIOCall({
			dispatch: IRCDNative("may_collect"),
			arguments: [],
			returnType: IRTVoid,
			failure: null
		}),
		IRIOAllocate(IRTInt(32, true), IRAShared, IRIRuntime("gc"), null),
		IRIOException(IREFramePush("region"))
	];
	for (kind in forbidden) {
		final fn = makeGetter();
		fn.blocks[0].instructions.unshift({
			id: "extra",
			kind: kind,
			result: null,
			source: fn.source
		});
		requireFrame(fn, 'additional $kind');
	}
	final withBlock = makeGetter();
	withBlock.blocks.push(withBlock.blocks[0]);
	requireFrame(withBlock, "extra block");
	final withLocal = makeGetter();
	withLocal.locals.push({
		id: "local",
		type: IRTInt(32, true),
		storage: IRLSAutomatic,
		initialState: IRISInitialized,
		source: withLocal.source
	});
	requireFrame(withLocal, "local storage");
	final withParameter = makeGetter();
	withParameter.parameters.push({id: "other", type: IRTInt(32, true), source: withParameter.source});
	requireFrame(withParameter, "additional parameter");
	final withCleanup = makeGetter();
	final original = withCleanup.blocks[0];
	withCleanup.blocks[0] = {
		id: original.id,
		parameters: [],
		instructions: original.instructions,
		terminator: {kind: IRTReturn(original.instructions[0].result.id, [{regionId: "region", actionId: "cleanup"}]), source: original.source},
		source: original.source
	};
	requireFrame(withCleanup, "return cleanup");
	final checked = makeGetter();
	checked.blocks[0].instructions.unshift({
		id: "check",
		kind: IRIONullCheck(receiver, IRNCPCheckedAbort("portable", "debug")),
		result: null,
		source: checked.source
	});
	if (requiresManagedRootFrame(checked))
		throw "fail-stop receiver null check incorrectly required collection support";

	// A scalar field getter is the other admitted shape: replace the span borrow
	// with a scalar load into the same returned result.
	final scalar = withResultLoad(makeGetter, receiver, IRTInt(32, true));
	if (requiresManagedRootFrame(scalar))
		throw "scalar receiver field getter retained a needless physical frame";
	// A load whose result is itself managed must keep its frame.
	requireFrame(withResultLoad(makeGetter, receiver, IRTInstance("instance.other")), "managed field result");

	final otherCheck = makeGetter();
	otherCheck.blocks[0].instructions.unshift({
		id: "check-other",
		kind: IRIONullCheck("other-value", IRNCPCheckedAbort("portable", "debug")),
		result: null,
		source: otherCheck.source
	});
	requireFrame(otherCheck, "null check of a value other than the receiver");

	final secondResult = makeGetter();
	final resultInstruction = secondResult.blocks[0].instructions[secondResult.blocks[0].instructions.length - 1];
	secondResult.blocks[0].instructions.push(resultInstruction);
	requireFrame(secondResult, "second result instruction");

	final unreachable = makeGetter();
	final entry = unreachable.blocks[0];
	unreachable.blocks[0] = {
		id: entry.id,
		parameters: [],
		instructions: entry.instructions,
		terminator: {kind: IRTUnreachable, source: entry.source},
		source: entry.source
	};
	requireFrame(unreachable, "unreachable terminator");

	final projected = makeGetter();
	final root = projected.managedRoots[0];
	projected.managedRoots[0] = {
		id: root.id,
		valueId: root.valueId,
		projections: [IRMRPNullablePayload],
		source: root.source
	};
	requireFrame(projected, "root with a projection");
}

/**
	Copy the factory's getter with its single result instruction replaced by a
	field load of `type` into the same result ID, so the returned value stays
	the instruction's result.
**/
private function withResultLoad(makeGetter:() -> HxcIRFunction, receiver:String, type:HxcIRTypeRef):HxcIRFunction {
	final fn = makeGetter();
	final instructions = fn.blocks[0].instructions;
	final index = instructions.length - 1;
	final original = instructions[index];
	if (original.result == null)
		throw "getter fixture has no result instruction";
	instructions[index] = {
		id: original.id,
		kind: IRIOLoad(IRPField(IRPDereference(receiver), "count")),
		result: {id: original.result.id, type: type},
		source: original.source
	};
	return fn;
}

/** An unproved operation must preserve the collector's conservative protection. */
private function requireFrame(fn:HxcIRFunction, label:String):Void {
	if (!requiresManagedRootFrame(fn))
		throw 'physical root frame incorrectly omitted for $label';
}
