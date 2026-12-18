package reflaxe.c.ir;

import reflaxe.c.ir.HxcIR;

/**
	Decide whether validated HxcIR needs a physical garbage-collector root frame.

	Semantic roots still prove which owner keeps a borrowed value alive. A frame
	publishes those roots to the collector while collection can occur. A bounded
	getter needs no frame when its only work is a scalar field load or an immediate
	fixed-array borrow. Neither operation can allocate, call, or reach a safepoint
	(a place where a running thread permits collection).

	This module owns one closed rule shared by C emission, runtime reports, and
	the frame symbol names. Unknown operations retain the frame. The rule relies
	on the collector's stopped-execution contract and thread-gc's explicit
	cooperative safepoints; it does not permit asynchronous collection or a
	longer borrowed lifetime. A collector that suspends threads asynchronously,
	or collects while a thread runs, would invalidate this rule
	(docs/gc-runtime.md).

	Keep frames unless one validated getter has no possible collection point.

	The caller must supply validated HxcIR. This function never changes roots or
	replaces lifetime validation. All callers and allocating functions retain
	their frames, including a caller that consumes a returned span after allocation.
**/
function requiresManagedRootFrame(fn:HxcIRFunction):Bool {
	final roots = fn.managedRoots;
	if (roots == null || roots.length == 0)
		return false;
	return !isCollectionFreeGetter(fn, roots);
}

/** Admit only one receiver, one field result, optional null guards, and return. */
private function isCollectionFreeGetter(fn:HxcIRFunction, roots:Array<HxcIRManagedRoot>):Bool {
	if (fn.parameters.length != 1
		|| roots.length != 1
		|| fn.locals.length != 0
		|| fn.blocks.length != 1
		|| fn.cleanupRegions.length != 0
		|| fn.failureConvention != IRFCInfallible
		|| fn.exceptionStrategy == IRESContainedRuntime
		|| (fn.exceptionRegions != null && fn.exceptionRegions.length != 0)
		|| (fn.exceptionCleanups != null && fn.exceptionCleanups.length != 0))
		return false;
	final receiver = fn.parameters[0];
	switch receiver.type {
		case IRTPointer(IRTInstance(_), _):
		case _:
			return false;
	}
	final root = roots[0];
	if (root.valueId != receiver.id || root.projections.length != 0)
		return false;
	final block = fn.blocks[0];
	if (block.id != fn.entryBlockId || block.parameters.length != 0 || block.terminator == null)
		return false;
	final returned = switch block.terminator.kind {
		case IRTReturn(valueId, cleanup) if (cleanup.length == 0): valueId;
		case _: return false;
	};
	if (returned == null)
		return false;
	var foundResult = false;
	for (instruction in block.instructions) {
		final result = instruction.result;
		switch instruction.kind {
			case IRIONullCheck(valueId, IRNCPCheckedAbort(_, _)):
				// This guard follows the runtime's fail-stop contract, not a managed safepoint.
				if (valueId != receiver.id || result != null)
					return false;
			case IRIOLoad(IRPField(IRPDereference(valueId), _)):
				if (result == null)
					return false;
				if (valueId != receiver.id || foundResult || result.id != returned)
					return false;
				switch result.type {
					case IRTBool | IRTInt(_, _) | IRTAbiInteger(_) | IRTFloat(_):
					case _: return false;
				}
				foundResult = true;
			case IRIOBorrowSpan(IRPField(IRPDereference(valueId), _)):
				if (result == null)
					return false;
				if (valueId != receiver.id || foundResult || result.id != returned)
					return false;
				switch [result.type, fn.borrowedSpanReturn] {
					case [IRTSpan(_, false), IRBSRReceiverField(ownerId)] if (ownerId == receiver.id):
					case _: return false;
				}
				foundResult = true;
			case _:
				return false;
		}
	}
	return foundResult;
}
