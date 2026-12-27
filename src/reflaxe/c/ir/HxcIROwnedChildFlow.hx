package reflaxe.c.ir;

import reflaxe.c.ir.HxcIR;
import reflaxe.c.ir.HxcIRControlFlowAnalysis.HxcIRControlFlowFacts;
import reflaxe.c.ir.HxcIRDataflow.HxcIRFlowSchedule;
import reflaxe.c.ir.HxcIRDataflow.HxcIRForwardProblem;
import reflaxe.c.ir.HxcIRDataflow.solveForward;
import reflaxe.c.ir.HxcIROwnedChildProofs.OwnedChildFact;
import reflaxe.c.ir.HxcIROwnedChildProofs.OwnedChildLocals;
import reflaxe.c.ir.HxcIROwnedChildProofs.ParentCheck;
import reflaxe.c.ir.HxcIRTraversal.instructionFailureEdge;

/**
	Carry an embedded-child borrow through a branch without inferring loop invariants.

	An *embedded child* is a class value stored inside its parent object. After
	the parent passed a null check, a borrow of that child cannot be null, so a
	later null check of the borrowed value is redundant. This analysis finds,
	for each block, which locals still hold such a borrow when the block starts
	and which parent checks are still in force. The null-check coalescer uses
	the answer to remove guards; the validator uses it to accept their absence.

	A local fact crosses a join only when every reachable predecessor has the same
	retained borrow and parent-check witness. Edges going backward in reverse
	postorder contribute an empty fact set. Forward edges thus form an acyclic
	region even inside a loop; a fresh borrow in one iteration can cross its
	inner diamond, but cannot establish a fact for the next iteration.

	This analysis retains candidate evidence only. The validator reconstructs it
	from retained instructions and still validates every producer and lifetime.
	Loaded immutable values never cross an edge or enter legacy dominance maps.
	Cleanup edges clear transferred facts. Functions with implicit finally or
	setjmp entry paths keep embedded-child guards until this analysis models those paths.

	## How it runs

	The block loop is the shared `IRFSAcyclicCut` schedule of `HxcIRDataflow`:
	one pass in reverse postorder, where a retreating edge or an edge from a
	block that published nothing cuts the join to empty facts. The rules this
	analysis adds are listed on `OwnedChildProblem` below. After that pass, every
	unreachable block is reconstructed once from empty facts, in `fn.blocks`
	order, because validation checks those blocks too and the solver never
	visits them.

	## Results and lifetime

	`forBlock(id)` hands out a fresh tracker over a block's stored incoming
	facts, and `retainedWitnesses()` a copy of every parent check that some
	fact relies on, so a consumer can change neither the stored answers nor
	another consumer's tracker. The object belongs to one function and one
	pass. The coalescer reads every answer while it plans, before it removes
	any null check, so the stored answers describe the function as it was
	before those removals. The planned function must still support them, and
	it does for two reasons.
	First, the coalescer never removes a check that `retainedWitnesses()`
	names, so no stored fact loses the check it relies on. Second, removing a
	check changes no edge, failure edge, cleanup, or local declaration. A
	fresh flow on the edited function may publish fewer facts; the validator
	builds that fresh flow and rechecks every removal.

	## Why this shape

	- **The shared solver, not a private loop.** The flow used to keep its own
	  reverse-postorder loop with string-keyed rank, exit, and incoming maps.
	  Its join and cut rules are exactly `IRFSAcyclicCut`, so running on the
	  driver keeps that schedule in one tested place, and slot arrays replace
	  the per-block string maps, so each block costs an array read instead of
	  a string lookup.
	- **Its own clean-exit rule.** `cleanExit` is stricter than the shared
	  failure facts; see that function. Swapping in another predicate would
	  change which guards survive, and so the generated C.
	- **One shared locals table.** Every tracker reads one `OwnedChildLocals`
	  built per flow, instead of rebuilding a locals map per block: the pure
	  answer is computed once per owner (Eval cost rule 3 in
	  `docs/test-performance.md`).
**/
class HxcIROwnedChildFlow {
	final fn:HxcIRFunction;
	var problem:Null<OwnedChildProblem> = null;

	/**
		Inspect only functions containing an embedded-child borrow; unrelated
		bodies stay cheap.

		Identity facts come from the shared per-function `exposure`, which must
		be built on `flow.graph`: the schedule walks that graph, and the stored
		facts use its slots. This flow needs no structural walk. It gives up
		when the function has a `finally` cleanup, a contained-runtime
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
		// The solver walks `flow`'s slots while the problem reads the
		// exposure's block table by the same slot numbers, so both must be the
		// one block graph (internal invariant; never reached from input).
		if (exposure.graph != flow.graph)
			throw new haxe.Exception("owned-child flow in `" + fn.id + "`: the exposure and the control-flow facts use different block graphs");
		final solved = new OwnedChildProblem(fn, exposure.graph, new OwnedChildLocals(fn));
		solveForward(flow.graph, solved, IRFSAcyclicCut);
		solved.reconstructUnreachable();
		problem = solved;
	}

	/**
		A fresh tracker for the start of block `id`, or `null` when the flow
		gave up, `id` names no block, or the block holds no borrow and receives
		no fact. No
		optimizer-owned mutable state is shared with validation.
	**/
	public function forBlock(id:String):Null<HxcIROwnedChildProofs> {
		final solved = problem;
		return solved == null ? null : solved.forBlock(id);
	}

	/** Keep every reconstructed origin explicit, including on repeated optimization passes. */
	public function retainedWitnesses():Map<String, Bool> {
		final solved = problem;
		return solved == null ? [] : solved.witnesses.copy();
	}
}

/**
	The owned-child rules as hooks of the shared `IRFSAcyclicCut` driver.

	- Every reachable block is visited; the entry and a cut join start from
	  empty local and parent maps.
	- A join meets each predecessor's published maps by key: a parent check
	  survives when every edge has the same check instruction for that value,
	  and a local survives when every edge has a fact of the same origin
	  (`HxcIROwnedChildProofs.sameOrigin`). `joinEdge` always returns `true`:
	  the join reads every edge, as the loop this replaced did, so a later
	  retreating or unpublished edge still cuts it.
	- The transfer builds a tracker only when the block receives a fact or
	  holds a borrow. It records the block's incoming maps, marks the block
	  active, and adds the witness of every incoming fact and of every result
	  with a fact.
	- A block publishes only when it built a tracker and `cleanExit` holds; its
	  exit maps are then snapshots of the tracker's final state.

	Every per-block map lives in an array indexed by block slot, so no map is
	keyed by a block ID; `forBlock` translates an ID once at its edge.
**/
private class OwnedChildProblem extends HxcIRForwardProblem {
	/** Every parent-check instruction ID some reconstructed fact relies on. */
	public final witnesses:Map<String, Bool> = [];

	/** The slots this problem's arrays use. */
	final index:HxcIRFunctionIndex;

	/** Local facts on entry to each active block; `null` when not active. */
	final incoming:Array<Null<Map<String, OwnedChildFact>>>;

	/** Parent checks on entry to each active block; `null` when not active. */
	final incomingParents:Array<Null<Map<String, ParentCheck>>>;

	final fn:HxcIRFunction;
	final graph:HxcIRBlockGraph;
	final scope:OwnedChildLocals;
	final outgoing:Array<Null<Map<String, OwnedChildFact>>>;
	final outgoingParents:Array<Null<Map<String, ParentCheck>>>;
	var joined:Null<Map<String, OwnedChildFact>> = null;
	var parents:Map<String, ParentCheck> = [];

	public function new(fn:HxcIRFunction, graph:HxcIRBlockGraph, scope:OwnedChildLocals) {
		super();
		this.fn = fn;
		this.graph = graph;
		this.scope = scope;
		index = graph.index;
		incoming = [for (_ in 0...index.blockCount) null];
		incomingParents = [for (_ in 0...index.blockCount) null];
		outgoing = [for (_ in 0...index.blockCount) null];
		outgoingParents = [for (_ in 0...index.blockCount) null];
	}

	override public function seedEntry(block:Int):Void {
		joined = null;
		parents = [];
	}

	override public function beginJoin(block:Int):Void {
		joined = null;
		parents = [];
	}

	override public function joinEdge(predecessor:Int, block:Int):Bool {
		final prior = outgoing[predecessor];
		final priorParents = outgoingParents[predecessor];
		// The driver joins only published predecessors (internal invariant).
		if (prior == null || priorParents == null)
			throw new haxe.Exception('owned-child flow: block slot $predecessor joined without an exit');
		final current = joined;
		if (current == null) {
			parents = priorParents.copy();
			joined = prior.copy();
			return true;
		}
		for (key in [for (key in parents.keys()) key])
			if (!sameCheck(parents.get(key), priorParents.get(key)))
				parents.remove(key);
		for (local in [for (key in current.keys()) key])
			if (!sameFact(current.get(local), prior.get(local)))
				current.remove(local);
		return true;
	}

	/** Both edges carry a parent check for this value, from the same instruction. */
	static function sameCheck(kept:Null<ParentCheck>, candidate:Null<ParentCheck>):Bool {
		if (kept == null || candidate == null)
			return false;
		return candidate.id == kept.id;
	}

	/** Both edges carry a local fact with the same origin. */
	static function sameFact(kept:Null<OwnedChildFact>, candidate:Null<OwnedChildFact>):Bool {
		if (kept == null || candidate == null)
			return false;
		return HxcIROwnedChildProofs.sameOrigin(kept, candidate);
	}

	override public function joinCut(block:Int):Void {
		joined = [];
		parents = [];
	}

	override public function transfer(block:Int):Void {
		final current = joined;
		final facts:Map<String, OwnedChildFact> = current == null ? [] : current;
		final checks = parents;
		joined = null;
		parents = [];
		final tracker = reconstruct(block, facts, checks);
		// Any exceptional/cleanup route empties the whole source's output.
		// This deliberately handles parallel clean and unsafe edges to the
		// same target without relying on the graph's deduplicated adjacency.
		if (tracker != null && cleanExit(index.block(block))) {
			outgoing[block] = tracker.localSnapshot();
			outgoingParents[block] = tracker.parentSnapshot();
		}
	}

	override public function publishes(block:Int):Bool
		return outgoing[block] != null;

	/**
		Validation also checks unreachable blocks. Preserve their existing
		straight-line proof domain without inventing predecessor transport:
		each starts from empty facts, in `fn.blocks` order. Their exits are
		never read, so they do not publish.
	**/
	public function reconstructUnreachable():Void {
		for (block in fn.blocks) {
			final slot = index.blockSlot(block.id);
			if (slot >= 0 && !graph.isReachable(slot))
				reconstruct(slot, [], []);
		}
	}

	/** A fresh tracker over the stored incoming maps of block `id`. */
	public function forBlock(id:String):Null<HxcIROwnedChildProofs> {
		final slot = index.blockSlot(id);
		if (slot < 0)
			return null;
		final facts = incoming[slot];
		final checks = incomingParents[slot];
		return facts == null || checks == null ? null : new HxcIROwnedChildProofs(scope, facts, checks);
	}

	/** Reconstruct one local scope; callers alone decide whether its contents can leave. */
	function reconstruct(slot:Int, facts:Map<String, OwnedChildFact>, checks:Map<String, ParentCheck>):Null<HxcIROwnedChildProofs> {
		final block = index.block(slot);
		var needed = facts.iterator().hasNext() || checks.iterator().hasNext();
		if (!needed)
			for (instruction in block.instructions)
				if (instruction.kind.match(IRIOBorrowClassField(_))) {
					needed = true;
					break;
				}
		if (!needed)
			return null;
		incoming[slot] = facts;
		incomingParents[slot] = checks;
		final tracker = new HxcIROwnedChildProofs(scope, facts, checks);
		final available:Map<String, HxcIRTypeRef> = [];
		for (parameter in fn.parameters)
			available.set(parameter.id, parameter.type);
		for (parameter in block.parameters)
			available.set(parameter.id, parameter.type);
		for (fact in facts)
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
}

/**
	Whether facts may leave `block` along its normal edges.

	This is the owned-child flow's own rule, not a shared failure predicate:
	no instruction may have a failure edge of any target, the block must have
	a terminator, and no outgoing edge, switch case, or return may run
	cleanup. A `throw` is never clean; `unreachable` is, because nothing
	follows it. The block graph's `hasBlockTargetFailureJump` counts only
	block-target failures and the exposure's `hasFailureEdge` ignores
	cleanups, so neither gives the same answer.
**/
private function cleanExit(block:HxcIRBlock):Bool {
	for (instruction in block.instructions)
		if (instructionFailureEdge(instruction.kind) != null)
			return false;
	final terminator = block.terminator;
	if (terminator == null)
		return false;
	return switch terminator.kind {
		case IRTJump(edge): edge.cleanup.length == 0;
		case IRTBranch(_, left, right): left.cleanup.length == 0 && right.cleanup.length == 0;
		case IRTSwitch(_, cases, otherwise):
			if (otherwise.cleanup.length != 0)
				return false;
			for (item in cases)
				if (item.edge.cleanup.length != 0)
					return false;
			true;
		case IRTTagSwitch(_, cases, otherwise):
			if (otherwise != null && otherwise.cleanup.length != 0)
				return false;
			for (item in cases)
				if (item.edge.cleanup.length != 0)
					return false;
			true;
		case IRTReturn(_, cleanup): cleanup.length == 0;
		case IRTThrow(_, _): false;
		case IRTUnreachable: true;
	};
}
