package reflaxe.c.ir;

import reflaxe.c.ir.HxcIR;
import reflaxe.c.ir.HxcIRTraversal.HxcIRTraversalSite;
import reflaxe.c.ir.HxcIRTraversal.HxcIRTraversalVisitor;
import reflaxe.c.ir.HxcIRTraversal.walkFunction;

/**
	One function's shared answers to "which locals can only be reached by
	name?", "which blocks can fail?", and "are any IDs ambiguous?".

	Three null-check analyses need these facts: `HxcIRCheckedLocalProofs`,
	`HxcIRSavedPredicateFlow`, and `HxcIROwnedChildFlow`. Each used to scan the
	function on its own, two of them with a full `walkFunction` traversal, and
	each repeated the same duplicate-ID checks. The validator and the
	null-check coalescer now build one `HxcIRLocalExposure` per function per
	pass and hand it to all three, so a function is walked at most once per
	pass (`exposureWalks`).

	## What it answers

	- **Direct-only locals.** A local is used *directly* when every place that
	  names it, anywhere in the function (instructions, cleanup actions,
	  exception cleanups, and nested places), is the whole place of a load,
	  store, initialization, default initialization, or declaration of that
	  local, or of a destroy cleanup action. Taking its address, naming it
	  inside a field or index place, or changing its lifetime exposes it. No
	  other code can then change a direct-only local behind the analysis's
	  back, which is what lets the analyses trust a fact about its contents.
	  Each analysis then applies its own eligibility rule on top, for example
	  "automatic nullable pointer" or "automatic Boolean"; those rules stay in
	  the analyses because they differ.
	- **Failure blocks.** A block has a failure edge when one of its
	  instructions, or its `throw` terminator, carries an `HxcIRFailureEdge`.
	  For a repeated block ID the answer is the OR over its declarations.
	- **Identity.** The per-namespace duplicate flags and the `setjmp` and
	  `finally` presence flags of `HxcIRInstructionIndex`, plus the duplicate
	  block flag and the unknown-target flag of the block layer.
	- **Uses.** The `HxcIRUseDef` tables built on that identity: who reads
	  each value, and which values must keep explicit null checks.

	## How it is computed

	Nothing is computed until an analysis asks. Identity facts come from the
	plain loops of `HxcIRInstructionIndex`. The local and failure facts come
	from one `walkFunction` visit, so no nested place is missed. Each analysis
	asks only after its own cheap first filter passes, so a function that no
	analysis is interested in is never walked.

	## Lifetime

	The object belongs to one function and one pass, and to the block graph
	built for that function; the caller must build it on a graph that is
	current for the function. The baseline for the checks below is the
	function as it was at the first fact request, when the instruction index
	is built, not at construction. Analyses call `requireCurrent` before they
	read any fact in each edit phase:

	- If nothing changed, all facts stand.
	- If the only change is removed `IRIONullCheck` instructions, the
	  instruction numbering is rebuilt (its IDs changed) and the use-def
	  tables are dropped, because a removed check was a use; the walk's facts
	  stand. A null check names no place, has no failure edge, and is neither a
	  `setjmp` nor a cleanup action, so removing it cannot change a local's
	  exposure or a block's failure edges. This is what keeps the coalescer at
	  one walk per function even though it removes checks between analyses.
	- Any other change throws. The block graph may be stale as well, so the
	  caller must build a new graph and a new exposure.

	## Why this shape

	- One shared object passed explicitly, rather than a cache keyed by
	  function: a function-keyed map would be an object-keyed map, which Eval
	  cost rule 1 rules out, and an explicit owner makes the per-pass lifetime
	  visible at the call site.
	- Facts are arrays over dense local and block slots, not string sets.
	- The three analyses keep their own eligibility and bail-out rules. Merging
	  them into one rule would change generated C: for example, only the
	  saved-predicate and owned-child flows give up on a `finally` cleanup.
**/
class HxcIRLocalExposure {
	/** The function these facts describe. */
	public final fn:HxcIRFunction;

	/** The block graph whose slots the block facts use. */
	public final graph:HxcIRBlockGraph;

	/**
		How many `walkFunction` exposure visits this object has made; a cost
		counter. A test-only seam until a later `haxe_c-oogu.2` step plumbs it
		into `CPhaseTiming`.
	**/
	public var exposureWalks(default, null):Int = 0;

	/**
		How many instruction indexes this object has built, including rebuilds;
		a cost counter. A test-only seam until a later `haxe_c-oogu.2` step
		plumbs it into `CPhaseTiming`.
	**/
	public var identityBuilds(default, null):Int = 0;

	/**
		How many `HxcIRUseDef` tables this object has built, including
		rebuilds after removed null checks; a cost counter. A test-only seam
		until a later `haxe_c-oogu.2` step plumbs it into `CPhaseTiming`.
	**/
	public var useDefBuilds(default, null):Int = 0;

	var instructions:Null<HxcIRInstructionIndex> = null;
	var uses:Null<HxcIRUseDef> = null;
	var exposedLocals:Null<Array<Bool>> = null;
	var failureBlocks:Null<Array<Bool>> = null;

	/**
		Prepare shared facts for `fn`. No work happens until an analysis asks.
		`graph` must be current for `fn`; the first fact request checks that its
		block list still matches.
	**/
	public function new(fn:HxcIRFunction, graph:HxcIRBlockGraph) {
		this.fn = fn;
		this.graph = graph;
	}

	/**
		Make the facts describe the function as it is now; see "Lifetime" above.
		Before the first fact request there is no baseline, so nothing is
		checked. Throws a plain `haxe.Exception` when the function changed in a
		way these facts cannot follow (internal invariant; never reached from
		input).
	**/
	public function requireCurrent():Void {
		final current = instructions;
		if (current == null)
			return;
		switch current.compare(fn) {
			case IRICUnchanged:
			case IRICNullChecksRemoved:
				// Locals are unchanged, so the walk's local slots still match
				// the new numbering, and the block slots come from the graph.
				// The removed checks were uses, so the use-def is rebuilt on
				// its next request.
				instructions = buildIdentity();
				uses = null;
			case IRICChanged:
				throw new haxe.Exception("HxcIR function `" + fn.id + "` changed beyond null-check removal; build a new block graph and exposure");
		}
	}

	/**
		The instruction layer: value, instruction, and local numbers and their
		identity flags. Valid only after `requireCurrent()` in the current edit
		phase, on an exposure built for a current graph. The first call builds
		the index and throws a plain `haxe.Exception` if the function's blocks
		no longer match the graph (internal invariant; never reached from
		input).
	**/
	public function identity():HxcIRInstructionIndex {
		final current = instructions;
		if (current != null)
			return current;
		final built = buildIdentity();
		instructions = built;
		return built;
	}

	/**
		The use-def tables for the function as it is now. Calls
		`requireCurrent()` first, so after removed null checks it builds fresh
		tables on fresh identity, and after any other edit it throws; it never
		returns tables that describe an earlier instruction list. Within one
		edit phase the tables are built once and shared.
	**/
	public function useDef():HxcIRUseDef {
		requireCurrent();
		final current = uses;
		if (current != null)
			return current;
		final built = new HxcIRUseDef(fn, identity(), graph.index);
		useDefBuilds++;
		uses = built;
		return built;
	}

	/** Some block ID is declared twice. */
	public inline function duplicateBlockId():Bool
		return graph.index.blockCount != graph.index.declarationCount();

	/**
		Some ID in any namespace (local, value, block, instruction) is declared
		twice. Valid only after `requireCurrent()` in the current edit phase, on
		an exposure built for a current graph.
	**/
	public function hasDuplicateId():Bool {
		final index = identity();
		return index.duplicateLocalId || index.duplicateValueId || index.duplicateInstructionId || duplicateBlockId();
	}

	/**
		Whether every place naming `localId` is a direct use, as defined above.
		A local that no declaration names answers `false`. Valid only after
		`requireCurrent()` in the current edit phase, on an exposure built for a
		current graph; the first call makes the one walk.
	**/
	public function usedOnlyDirectly(localId:String):Bool {
		final slot = identity().localSlot(localId);
		return slot >= 0 && !requireWalk()[slot];
	}

	/**
		Whether the block in `blockSlot` has an instruction or terminator failure
		edge. Valid only after `requireCurrent()` in the current edit phase, on
		an exposure built for a current graph; the first call makes the one
		walk.
	**/
	public function hasFailureEdge(blockSlot:Int):Bool {
		requireWalk();
		final failures = failureBlocks;
		return failures != null && failures[blockSlot];
	}

	function buildIdentity():HxcIRInstructionIndex {
		// The block slots come from the graph; a different block list means the
		// graph no longer describes this function.
		final blocks = graph.index;
		if (blocks.declarationCount() != fn.blocks.length)
			throw new haxe.Exception("HxcIR function `" + fn.id + "` no longer matches its block graph");
		for (position in 0...fn.blocks.length)
			if (blocks.declaration(position) != fn.blocks[position])
				throw new haxe.Exception("HxcIR function `" + fn.id + "` no longer matches its block graph");
		identityBuilds++;
		return new HxcIRInstructionIndex(fn);
	}

	function requireWalk():Array<Bool> {
		final cached = exposedLocals;
		if (cached != null)
			return cached;
		final visitor = new ExposureVisitor(identity(), graph.index);
		walkFunction(fn, new HxcIRTraversalSite(null, fn.id, null, fn.source), visitor);
		exposureWalks++;
		exposedLocals = visitor.exposed;
		failureBlocks = visitor.failures;
		return visitor.exposed;
	}
}

/**
	The single structural walk behind `HxcIRLocalExposure`.

	`direct` names the one local that the node being visited may name without
	exposing it. Each instruction, terminator, cleanup action, and block sets it
	afresh before the walker visits that node's places, so a place inherits
	permission only from its own owner.
**/
private class ExposureVisitor extends HxcIRTraversalVisitor {
	public final exposed:Array<Bool>;
	public final failures:Array<Bool>;

	final index:HxcIRInstructionIndex;
	final blocks:HxcIRFunctionIndex;
	var direct:Null<String> = null;
	var declaration = 0;
	var blockSlot = -1;

	public function new(index:HxcIRInstructionIndex, blocks:HxcIRFunctionIndex) {
		super();
		this.index = index;
		this.blocks = blocks;
		exposed = [for (_ in 0...index.localCount) false];
		failures = [for (_ in 0...blocks.blockCount) false];
	}

	override public function onBlock(block:HxcIRBlock, site:HxcIRTraversalSite):Void {
		// Blocks are visited in declaration order, which the index numbered.
		blockSlot = blocks.declarationSlot(declaration++);
		direct = null;
	}

	override public function onInstruction(instruction:HxcIRInstruction, site:HxcIRTraversalSite):Void {
		direct = switch instruction.kind {
			case IRIOLoad(IRPLocal(id)) | IRIOInitialize(IRPLocal(id), _, _, _) | IRIOStore(IRPLocal(id), _) | IRIODeclareUninitialized(IRPLocal(id)) |
				IRIODefaultInitialize(IRPLocal(id), _, _): id;
			case _: null;
		};
	}

	override public function onTerminator(terminator:HxcIRTerminator, site:HxcIRTraversalSite):Void
		direct = null;

	override public function onCleanupAction(action:HxcIRCleanupAction, site:HxcIRTraversalSite):Void {
		direct = switch action.kind {
			case IRCADestroy(IRPLocal(id), _, _): id;
			case _: null;
		};
	}

	override public function onFailureEdge(edge:HxcIRFailureEdge, site:HxcIRTraversalSite):Void {
		if (site.blockId != null && blockSlot >= 0)
			failures[blockSlot] = true;
	}

	override public function onPlace(place:HxcIRPlace, site:HxcIRTraversalSite):Void {
		switch place {
			case IRPLocal(id) if (id != direct):
				final slot = index.localSlot(id);
				if (slot >= 0)
					exposed[slot] = true;
			case _:
		}
	}
}
