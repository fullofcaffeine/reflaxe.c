package reflaxe.c.ir;

import reflaxe.c.ir.HxcIR;
import reflaxe.c.ir.HxcIRTraversal.instructionFailureEdge;

/**
	Control-flow facts for one HxcIR function, asked and answered by block ID.

	A block `A` dominates block `B` when every route from the function entry to
	`B` passes through `A`. Lowering and validation use that simple fact to reuse
	safety checks only when the check is guaranteed to have run first.

	This class is a thin string view over `HxcIRBlockGraph`, which does the work
	on dense block numbers. Existing passes keep asking questions by block ID;
	new passes can use `graph` directly and stay on numbers. The answers are the
	same ones the earlier string-list implementation gave, including for unknown
	IDs (no facts) and unreachable blocks (no order, predecessors, or
	dominators).
**/
class HxcIRControlFlowFacts {
	/** The numbered graph behind these answers, for passes that work on slots. */
	public final graph:HxcIRBlockGraph;

	final index:HxcIRFunctionIndex;
	final order:Array<String>;

	public function new(graph:HxcIRBlockGraph) {
		this.graph = graph;
		index = graph.index;
		order = [for (slot in graph.reversePostorder) index.blockId(slot)];
	}

	/** Reachable reverse postorder; a copy prevents callers from changing graph facts. */
	public function orderedBlockIds():Array<String>
		return order.copy();

	/**
		All reachable predecessor IDs in block declaration order, including
		predecessors later in the order. Each call returns a new array.
	**/
	public function predecessorsOf(blockId:String):Array<String> {
		final slot = index.blockSlot(blockId);
		if (slot < 0 || !graph.isReachable(slot))
			return [];
		return [for (predecessor in graph.predecessorsOf(slot)) index.blockId(predecessor)];
	}

	/** True when `candidateBlockId` lies on every route to `blockId`. */
	public function dominates(candidateBlockId:String, blockId:String):Bool {
		final slot = index.blockSlot(blockId);
		if (slot < 0 || !graph.isReachable(slot))
			return false;
		if (candidateBlockId == blockId)
			return true;
		final candidate = index.blockSlot(candidateBlockId);
		return candidate >= 0 && graph.dominates(candidate, slot);
	}

	/** True when the candidate dominates a different block. */
	public inline function strictlyDominates(candidateBlockId:String, blockId:String):Bool
		return candidateBlockId != blockId && dominates(candidateBlockId, blockId);

	/**
		Return strict dominators in stable UTF-8 order for deterministic proof
		searches. The caller owns the returned copy.
	**/
	public function strictDominatorsOf(blockId:String):Array<String>
		return strictDominatorsView(blockId).copy();

	/**
		The same list as `strictDominatorsOf`, without a copy.

		The graph builds the list once and caches it, so callers that only read
		it, such as a membership or union loop, should prefer this view.
	**/
	public function strictDominatorsView(blockId:String):haxe.ds.ReadOnlyArray<String> {
		final slot = index.blockSlot(blockId);
		return slot < 0 ? [] : graph.strictDominatorIdsOf(slot);
	}

	/**
		True when an instruction can jump to another block before the terminator.

		Such a block can still use a proof locally after it is established, but the
		whole block is not credited as one indivisible proof for later blocks.
		This is `HxcIRBlockGraph.hasBlockTargetFailureJump` by ID; an unknown ID
		has no failure jump.
	**/
	public function hasInstructionFailureJump(blockId:String):Bool {
		final slot = index.blockSlot(blockId);
		return slot >= 0 && graph.hasBlockTargetFailureJump(slot);
	}
}

/**
	Builds the shared control-flow facts used by HxcIR passes and validation.

	The graph includes normal terminator edges and explicit instruction failure
	edges, and considers only blocks reachable from the declared entry. The work
	happens in `HxcIRFunctionIndex` (dense block numbers) and `HxcIRBlockGraph`
	(edges, reverse postorder, and the Cooper-Harvey-Kennedy dominator tree);
	this class wraps the result in the string-ID view existing callers use.
**/
class HxcIRControlFlowAnalysis {
	public function new() {}

	public function analyze(fn:HxcIRFunction):HxcIRControlFlowFacts {
		return new HxcIRControlFlowFacts(HxcIRBlockGraph.of(fn));
	}

	/**
		Collect normal and explicit failure successors without trusting their IDs.

		This is the reference edge order: instruction `IRFTBlock` failure targets
		first, then terminator targets, each ID once. `HxcIRBlockGraph` reproduces
		it on slots, and its reverse postorder depends on it.
	**/
	public static function blockTargets(block:HxcIRBlock):Array<String> {
		final result:Array<String> = [];
		function add(target:String):Void {
			if (result.indexOf(target) == -1)
				result.push(target);
		}
		for (instruction in block.instructions) {
			final failure = instructionFailureEdge(instruction.kind);
			if (failure != null)
				switch failure.target {
					case IRFTBlock(target):
						add(target);
					case IRFTPropagate | IRFTUnwind | IRFTAbort:
				}
		}
		if (block.terminator != null)
			for (target in terminatorTargets(block.terminator.kind))
				add(target);
		return result;
	}

	/**
		The block IDs one terminator can jump to, in written order, including a
		`throw` to a block. A target named by two edges is listed twice.
		`blockTargets` adds the failure jumps of the instructions before it;
		liveness needs the two apart, because they leave the block at different
		points.
	**/
	public static function terminatorTargets(kind:HxcIRTerminatorKind):Array<String>
		return switch kind {
			case IRTJump(edge): [edge.targetBlockId];
			case IRTBranch(_, whenTrue, whenFalse): [whenTrue.targetBlockId, whenFalse.targetBlockId];
			case IRTSwitch(_, cases, defaultEdge): [for (item in cases) item.edge.targetBlockId].concat([defaultEdge.targetBlockId]);
			case IRTTagSwitch(_, cases, defaultEdge):
				final targets = [for (item in cases) item.edge.targetBlockId];
				if (defaultEdge != null)
					targets.push(defaultEdge.targetBlockId);
				targets;
			case IRTThrow(_, failure): switch failure.target {
					case IRFTBlock(target): [target];
					case IRFTPropagate | IRFTUnwind | IRFTAbort: [];
				};
			case IRTReturn(_, _) | IRTUnreachable: [];
		};
}
