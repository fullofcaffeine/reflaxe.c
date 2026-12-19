package reflaxe.c.ir;

import reflaxe.c.ir.HxcIR;
import reflaxe.c.ir.HxcIRControlFlowAnalysis.HxcIRControlFlowFacts;
import reflaxe.c.ir.HxcIROwnedChildProofs.OwnedChildFact;
import reflaxe.c.ir.HxcIROwnedChildProofs.ParentCheck;
import reflaxe.c.ir.HxcIRTraversal.instructionFailureEdge;

/**
	Carry an embedded-child borrow through a branch without inferring loop invariants.

	A local fact crosses a join only when every reachable predecessor has the same
	retained borrow and parent-check witness. Edges going backward in the existing
	reverse-postorder traversal contribute an empty fact set. Forward edges thus
	form an acyclic region even inside a loop; a fresh borrow in one iteration can
	cross its inner diamond, but cannot establish a fact for the next iteration.

	This analysis retains candidate evidence only. The validator reconstructs it
	from retained instructions and still validates every producer and lifetime.
	Loaded immutable values never cross an edge or enter legacy dominance maps.
	Cleanup edges clear transferred facts. Functions with implicit finally or
	setjmp entry paths keep embedded-child guards until this analysis models those paths.
**/
class HxcIROwnedChildFlow {
	final fn:HxcIRFunction;
	final incoming:Map<String, Map<String, OwnedChildFact>> = [];
	final incomingParents:Map<String, Map<String, ParentCheck>> = [];
	final active:Map<String, Bool> = [];
	final witnesses:Map<String, Bool> = [];

	/**
		Inspect only functions containing an embedded-child borrow; unrelated
		bodies stay cheap.

		Identity facts come from the shared per-function `exposure`, built on
		the same block graph as `flow`; this flow needs no structural walk. It
		gives up when the function has a `finally` cleanup, a contained-runtime
		exception strategy, a `setjmp` frame, any duplicate ID, or a block
		target that names no block.
	**/
	public function new(flow:HxcIRControlFlowFacts, exposure:HxcIRLocalExposure) {
		fn = exposure.fn;
		if (fn.exceptionStrategy == IRESContainedRuntime)
			return;
		var hasBorrow = false;
		for (block in fn.blocks) {
			for (instruction in block.instructions)
				if (instruction.kind.match(IRIOBorrowClassField(_))) {
					hasBorrow = true;
					break;
				}
			if (hasBorrow)
				break;
		}
		if (!hasBorrow)
			return;
		exposure.requireCurrent();
		final identity = exposure.identity();
		// The ordinary graph omits implicit entries into finally blocks. Such a
		// block can also reach a normal join, so clearing only its entry is unsafe.
		// Keep this exclusion shared with validation: an omitted guard must fail
		// validation even when no optimizer produced the input.
		if (identity.hasFinallyCleanup)
			return;
		// C emission can defer setjmp until its result is consumed. Until
		// validation fixes that placement, the IR instruction is not a
		// sufficient boundary for facts after runtime re-entry.
		if (identity.hasSetJmp)
			return;
		// Ambiguous identities and unknown targets must remain visible to
		// ordinary validation, never become a reason to erase a check before
		// that validation occurs.
		if (exposure.hasDuplicateId() || exposure.graph.hasUnknownTarget())
			return;
		final blocks = exposure.graph.index;
		final order = flow.orderedBlockIds();
		final rank:Map<String, Int> = [];
		for (index => id in order)
			rank.set(id, index);
		final outgoing:Map<String, Map<String, OwnedChildFact>> = [];
		final outgoingParents:Map<String, Map<String, ParentCheck>> = [];
		for (id in order) {
			final slot = blocks.blockSlot(id);
			if (slot < 0)
				continue;
			final block = blocks.block(slot);
			var parents:Map<String, ParentCheck> = [];
			var joined:Null<Map<String, OwnedChildFact>> = null;
			if (id != fn.entryBlockId)
				for (predecessor in flow.predecessorsOf(id)) {
					// A cut edge participates as EMPTY, even if another predecessor
					// has already established the same local's type and policy.
					final predecessorRank = rank.get(predecessor);
					final blockRank = rank.get(id);
					final prior = predecessorRank != null
						&& blockRank != null
						&& predecessorRank < blockRank ? outgoing.get(predecessor) : null;
					final priorParents = outgoingParents.get(predecessor);
					if (prior == null || priorParents == null) {
						joined = [];
						parents = [];
						break;
					}
					if (joined == null) {
						parents = priorParents.copy();
						joined = prior.copy();
					} else {
						for (key in [for (key in parents.keys()) key]) {
							final candidate = priorParents.get(key);
							final current = parents.get(key);
							if (current == null)
								parents.remove(key);
							else if (candidate == null)
								parents.remove(key);
							else if (candidate.id != current.id)
								parents.remove(key);
						}
						for (local in [for (key in joined.keys()) key]) {
							final candidate = prior.get(local);
							final current = joined.get(local);
							if (current == null)
								joined.remove(local);
							else if (candidate == null)
								joined.remove(local);
							else if (!HxcIROwnedChildProofs.sameOrigin(current, candidate))
								joined.remove(local);
						}
					}
				}
			if (joined == null)
				joined = [];
			final tracker = reconstructBlock(block, joined, parents);
			// Any exceptional/cleanup route empties the whole source's output.
			// This deliberately handles parallel clean and unsafe edges to the
			// same target without relying on the graph's deduplicated adjacency.
			if (tracker != null && cleanExit(block)) {
				outgoing.set(id, tracker.localSnapshot());
				outgoingParents.set(id, tracker.parentSnapshot());
			}
		}
		// Validation also checks unreachable blocks. Preserve their existing
		// straight-line proof domain without inventing predecessor transport.
		for (block in fn.blocks)
			if (!rank.exists(block.id))
				reconstructBlock(block, [], []);
	}

	/** Reconstruct one local scope; callers alone decide whether its contents can leave. */
	function reconstructBlock(block:HxcIRBlock, joined:Map<String, OwnedChildFact>, parents:Map<String, ParentCheck>):Null<HxcIROwnedChildProofs> {
		var needed = joined.iterator().hasNext() || parents.iterator().hasNext();
		for (instruction in block.instructions)
			switch instruction.kind {
				case IRIOBorrowClassField(_):
					needed = true;
				case _:
			}
		if (!needed)
			return null;
		incoming.set(block.id, joined);
		incomingParents.set(block.id, parents);
		active.set(block.id, true);
		final tracker = new HxcIROwnedChildProofs(fn, joined, parents);
		final available:Map<String, HxcIRTypeRef> = [];
		for (parameter in fn.parameters)
			available.set(parameter.id, parameter.type);
		for (parameter in block.parameters)
			available.set(parameter.id, parameter.type);
		for (fact in joined)
			witnesses.set(fact.witness, true);
		for (instruction in block.instructions) {
			tracker.observe(instruction, available);
			if (instruction.result != null) {
				final witness = tracker.witness(instruction.result.id);
				if (witness != null)
					witnesses.set(witness, true);
				available.set(instruction.result.id, instruction.result.type);
			}
		}
		return tracker;
	}

	/** A fresh block tracker; no optimizer-owned mutable state is shared with validation. */
	public function forBlock(id:String):Null<HxcIROwnedChildProofs>
		return active.exists(id) ? new HxcIROwnedChildProofs(fn, incoming.get(id), incomingParents.get(id)) : null;

	/** Keep every reconstructed origin explicit, including on repeated optimization passes. */
	public function retainedWitnesses():Map<String, Bool>
		return witnesses.copy();

	static function cleanExit(block:HxcIRBlock):Bool {
		for (instruction in block.instructions)
			if (instructionFailureEdge(instruction.kind) != null)
				return false;
		if (block.terminator == null)
			return false;
		return switch block.terminator.kind {
			case IRTJump(edge): edge.cleanup.length == 0;
			case IRTBranch(_, left, right): left.cleanup.length == 0 && right.cleanup.length == 0;
			case IRTSwitch(_, cases, otherwise): otherwise.cleanup.length == 0 && !cases.filter(item -> item.edge.cleanup.length != 0)
					.iterator()
					.hasNext();
			case IRTTagSwitch(_, cases, otherwise): (otherwise == null || otherwise.cleanup.length == 0) && !cases.filter(item -> item.edge.cleanup.length != 0)
					.iterator()
					.hasNext();
			case IRTReturn(_, cleanup): cleanup.length == 0;
			case IRTThrow(_, _): false;
			case IRTUnreachable: true;
		};
	}
}
