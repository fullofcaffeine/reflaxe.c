package reflaxe.c.ir;

import haxe.ds.ReadOnlyArray;
import reflaxe.c.ir.HxcIR;
import reflaxe.c.ir.HxcIRTraversal.instructionFailureEdge;

/**
	The control-flow graph of one HxcIR function, over dense block slots.

	A block `A` dominates block `B` when every route from the function entry to
	`B` passes through `A`. Lowering and validation use that fact to reuse a
	safety check only when the check is guaranteed to have run first. This class
	computes the edges, a visiting order, and the dominator tree once, and then
	answers questions such as "does `A` dominate `B`?" in constant time.

	## What it holds

	All facts are `Int` arrays indexed by the block slots of `HxcIRFunctionIndex`.
	Accessors that return a list return the cached array itself, typed as
	`ReadOnlyArray` so a caller cannot change the graph by accident:

	- **Successors**, in the exact order the previous analysis used: first the
	  `IRFTBlock` failure targets of instructions, in instruction order, then the
	  terminator targets in their written order. A repeated target is kept only
	  at its first position. A target that names no block is dropped.
	- **Predecessors**, in block declaration order, keeping only blocks that can
	  be reached from the entry.
	- **Reverse postorder** (RPO): reachable blocks ordered so that, ignoring
	  loop back edges, a block comes after the blocks that lead to it. `rank` is
	  a block's position in that order, or `-1` when it is unreachable.
	- **Immediate dominators** (`idom`): the nearest strict dominator of each
	  reachable block. The entry points to itself; unreachable blocks hold `-1`.
	  The parent links form the dominator tree.
	- **Dominator-tree entry and exit times** from one depth-first walk of that
	  tree. `A` dominates `B` exactly when `B`'s interval lies inside `A`'s, so
	  `dominates` needs no list or set.
	- **Immediate post-dominators**, computed only on request: the same tree
	  built backward from the function's end.
	- **One failure predicate** per slot, described below.

	## How it is computed

	RPO comes from a depth-first search with an explicit stack, so deeply
	generated control flow cannot overflow the Eval host's call stack. The
	dominator tree uses the iterative Cooper-Harvey-Kennedy algorithm
	("A Simple, Fast Dominance Algorithm", 2001): visit blocks in RPO, and set
	each block's parent to the meeting point of its already-processed
	predecessors' parent chains, until nothing changes. Strict-dominator ID lists
	are only built on request, from the parent's cached list, and are cached.

	## Failure predicate

	`hasBlockTargetFailureJump` is true when some instruction can jump to
	another block of this function (`IRFTBlock`) before the terminator runs.
	Dominance-based null-check coalescing and validation use it: such a block
	cannot be credited as one indivisible proof for later blocks. It is per
	block ID: when an ID is declared twice, it is true if any declaration has
	such a jump.

	The owned-child and saved-predicate flows each count a different set of
	edges as "this block can fail", and their generated C depends on that
	difference. The saved-predicate meaning, "any instruction or `throw`
	failure edge", is computed by the shared exposure walk
	(`HxcIRLocalExposure.hasFailureEdge`). The owned-child clean-exit test
	stays beside its only user, `HxcIROwnedChildFlow`'s `cleanExit`, and runs
	only for the blocks that flow reconstructs; a graph field would compute it
	for every function. They are not one predicate: the owned-child test also
	rejects terminator cleanups and a missing terminator, and it looks at one
	declaration rather than OR-ing duplicates. That flow gives up on any
	duplicate block ID, so the difference never decides its answer.

	## Unknown targets

	`hasUnknownTarget` reports whether any block declaration, including a
	shadowed duplicate, names an edge or `IRFTBlock` failure target that no
	block declares. The edge lists above silently drop such a target, so an
	analysis that must not reason about a malformed graph asks this first. It
	is computed on the first request and cached.

	## Lifetime

	A graph depends only on block IDs, terminators, and the instructions that
	carry failure edges. Removing a null check keeps it valid, because
	`IRIONullCheck` has no failure edge. Any other edit to edges or block lists
	needs a new index and a new graph.

	## Why this shape

	Earlier code kept each block's strict dominators as a sorted string list,
	built eagerly for every block, and answered "does `A` dominate `B`?" with a
	binary search over strings in that list. Here `dominates` compares four
	integers, with no string comparison and no list. The sorted lists are still
	built the same way, by copying the parent's list and inserting one ID, but
	only for blocks somebody asks about. That saving is small in validation,
	which asks for almost every block; the null-check coalescer uses the
	immediate dominators instead and builds no list. Map-based sets keyed by
	block objects are ruled out by Eval cost rule 1, and a type-parameterized
	framework is avoided so that the all-sources gate, which also lowers this
	module through haxe.c, keeps its pinned boundary.
**/
class HxcIRBlockGraph {
	/** The numbering these slots refer to. */
	public final index:HxcIRFunctionIndex;

	/** Reachable block slots in reverse postorder. */
	public final reversePostorder:ReadOnlyArray<Int>;

	/** How many strict-dominator ID lists have been built; a cost counter. */
	public var strictDominatorListsBuilt(default, null):Int = 0;

	final successors:Array<Array<Int>>;
	final predecessors:Array<Array<Int>>;
	final ranks:Array<Int>;
	final immediateDominators:Array<Int>;
	final treeEntry:Array<Int>;
	final treeExit:Array<Int>;
	final strictDominatorIds:Array<Null<Array<String>>>;
	final blockTargetFailureJumps:Array<Bool>;
	var unknownTarget:Null<Bool> = null;

	/** Build the graph for an index. The index is shared, not copied. */
	public function new(index:HxcIRFunctionIndex) {
		this.index = index;
		final count = index.blockCount;
		successors = [for (_ in 0...count) []];
		blockTargetFailureJumps = [for (_ in 0...count) false];
		strictDominatorIds = [for (_ in 0...count) null];

		// The failure predicate comes from every declaration, so a duplicate ID
		// is flagged when any of its declarations can jump.
		for (position in 0...index.declarationCount())
			if (hasInstructionBlockFailure(index.declaration(position)))
				blockTargetFailureJumps[index.declarationSlot(position)] = true;

		// Edges come from the graph node only: the last declaration of each ID.
		final seenFrom:Array<Int> = [for (_ in 0...count) -1];
		for (slot in 0...count)
			collectSuccessors(index, successors, index.block(slot), slot, seenFrom);

		final allPredecessors:Array<Array<Int>> = [for (_ in 0...count) []];
		for (source in 0...count)
			for (target in successors[source])
				allPredecessors[target].push(source);

		final order = index.entrySlot < 0 ? [] : computeReversePostorder(index.entrySlot, successors);
		reversePostorder = order;
		ranks = [for (_ in 0...count) -1];
		for (position => slot in order)
			ranks[slot] = position;
		predecessors = [for (_ in 0...count) []];
		for (slot in 0...count)
			for (predecessor in allPredecessors[slot])
				if (ranks[predecessor] >= 0)
					predecessors[slot].push(predecessor);
		immediateDominators = index.entrySlot < 0 ? [for (_ in 0...count) -1] : computeImmediateDominators(index.entrySlot, order, predecessors, ranks);
		treeEntry = [for (_ in 0...count) -1];
		treeExit = [for (_ in 0...count) -1];
		if (index.entrySlot >= 0)
			numberDominatorTree();
	}

	/** Build the index and graph for a function in one step. */
	public static function of(fn:HxcIRFunction):HxcIRBlockGraph
		return new HxcIRBlockGraph(new HxcIRFunctionIndex(fn));

	/** Successor slots of a block in edge order. */
	public inline function successorsOf(slot:Int):ReadOnlyArray<Int>
		return successors[slot];

	/** Reachable predecessor slots in declaration order. */
	public inline function predecessorsOf(slot:Int):ReadOnlyArray<Int>
		return predecessors[slot];

	/** Position of a block in reverse postorder, or `-1` when unreachable. */
	public inline function rank(slot:Int):Int
		return ranks[slot];

	/** True when the entry reaches this block. */
	public inline function isReachable(slot:Int):Bool
		return ranks[slot] >= 0;

	/**
		The nearest strict dominator of a reachable block. The entry returns
		itself; an unreachable block returns `-1`.
	**/
	public inline function immediateDominator(slot:Int):Int
		return immediateDominators[slot];

	/**
		True when `candidate` lies on every route from the entry to `slot`.

		Both slots must be reachable. Every block dominates itself.
	**/
	public inline function dominates(candidate:Int, slot:Int):Bool
		return ranks[slot] >= 0
			&& ranks[candidate] >= 0
			&& treeEntry[candidate] <= treeEntry[slot]
			&& treeExit[slot] <= treeExit[candidate];

	/**
		The immediate post-dominator of every block slot, or `-1` for none.

		A block `P` post-dominates block `B` when every route from `B` to the end
		of the function passes through `P`. The nearest such block is where the
		arms of an `if` meet again, which is why the structured-C planner asks.

		This is the dominator problem on reversed edges, so it uses the same
		algorithm. The end is one synthetic exit slot, `blockCount`, that follows
		every block without a successor. The answer is `-1` when only
		that exit post-dominates a block, when the block is unreachable, and when
		it cannot reach the exit at all, such as `while (true) {}`: no route to
		the end exists, so no block can be the place where such routes meet.

		Failures that leave the function from the middle of a block are not
		edges, so they do not count as routes to the end. Each call computes the
		whole table; the caller keeps it.
	**/
	public function immediatePostDominators():Array<Int> {
		final exit = index.blockCount;
		final incoming:Array<Array<Int>> = [];
		final outgoing:Array<Array<Int>> = [];
		final exits:Array<Int> = [];
		for (slot in 0...exit) {
			outgoing.push(predecessors[slot]);
			if (successors[slot].length == 0) {
				exits.push(slot);
				incoming.push([exit]);
			} else
				incoming.push(successors[slot]);
		}
		outgoing.push(exits);
		incoming.push([]);
		final order = computeReversePostorder(exit, outgoing);
		final exitRanks = [for (_ in 0...exit + 1) -1];
		for (position => slot in order)
			exitRanks[slot] = position;
		final parents = computeImmediateDominators(exit, order, incoming, exitRanks);
		return [for (slot in 0...exit) parents[slot] == exit ? -1 : parents[slot]];
	}

	/**
		IDs of every block that strictly dominates `slot`, sorted by UTF-8 bytes.

		Unreachable blocks and the entry have none. The list is built on the
		first request and cached; the read-only type keeps callers from
		changing the shared copy.

		A block's strict dominators are its immediate dominator plus that
		block's own strict dominators. The walk therefore climbs the parent chain
		only to the nearest block whose list is already cached, then builds each
		missing list on the way back down by copying the parent's list and
		inserting one ID in sorted position. Sorting a whole chain per request
		would give the same lists, but callers ask for nearly every block, and the
		incremental build needs only a few comparisons per block.
	**/
	public function strictDominatorIdsOf(slot:Int):ReadOnlyArray<String> {
		final cached = strictDominatorIds[slot];
		if (cached != null)
			return cached;
		if (ranks[slot] < 0)
			return storeStrictDominatorIds(slot, []);
		final pending:Array<Int> = [];
		var current = slot;
		// Every reachable non-entry block has an immediate dominator of at least
		// 0, and so does every block on its parent chain. The climb therefore
		// always reaches a cached list or the entry, and never indexes `-1`.
		while (strictDominatorIds[current] == null) {
			if (current == index.entrySlot) {
				storeStrictDominatorIds(current, []);
				break;
			}
			pending.push(current);
			current = immediateDominators[current];
		}
		var position = pending.length - 1;
		while (position >= 0) {
			final child = pending[position];
			final parent = immediateDominators[child];
			final parentIds = strictDominatorIds[parent];
			final values = parentIds == null ? [] : parentIds.copy();
			insertUtf8(values, index.blockId(parent));
			storeStrictDominatorIds(child, values);
			position--;
		}
		final result = strictDominatorIds[slot];
		return result == null ? [] : result;
	}

	function storeStrictDominatorIds(slot:Int, values:Array<String>):Array<String> {
		strictDominatorIds[slot] = values;
		strictDominatorListsBuilt++;
		return values;
	}

	/** Insert one ID while preserving byte-wise UTF-8 order. */
	static function insertUtf8(values:Array<String>, value:String):Void {
		var low = 0;
		var high = values.length;
		while (low < high) {
			final middle = low + ((high - low) >> 1);
			if (reflaxe.c.CUtf8Order.compare(values[middle], value) < 0)
				low = middle + 1;
			else
				high = middle;
		}
		values.insert(low, value);
	}

	/** Some instruction can jump to a block of this function before the terminator. */
	public inline function hasBlockTargetFailureJump(slot:Int):Bool
		return blockTargetFailureJumps[slot];

	/** Some block declaration names a target block that no block declares. */
	public function hasUnknownTarget():Bool {
		final cached = unknownTarget;
		if (cached != null)
			return cached;
		var found = false;
		for (position in 0...index.declarationCount())
			if (declaresUnknownTarget(index, index.declaration(position))) {
				found = true;
				break;
			}
		unknownTarget = found;
		return found;
	}

	/**
		True when one declaration names a target that no block declares.

		It visits the same targets as `collectSuccessors` here and the reference
		`HxcIRControlFlowAnalysis.blockTargets`: instruction `IRFTBlock` failure
		targets, then terminator targets, including a `throw` to a block. A new
		edge kind must be added to all three.
	**/
	static function declaresUnknownTarget(index:HxcIRFunctionIndex, block:HxcIRBlock):Bool {
		for (instruction in block.instructions) {
			final failure = instructionFailureEdge(instruction.kind);
			if (failure != null)
				switch failure.target {
					case IRFTBlock(target) if (index.blockSlot(target) < 0):
						return true;
					case IRFTBlock(_) | IRFTPropagate | IRFTUnwind | IRFTAbort:
				}
		}
		if (block.terminator == null)
			return false;
		return switch block.terminator.kind {
			case IRTJump(edge):
				unknown(index, edge);
			case IRTBranch(_, whenTrue, whenFalse): unknown(index, whenTrue) || unknown(index, whenFalse);
			case IRTSwitch(_, cases, defaultEdge): unknown(index, defaultEdge) || unknownSwitchCase(index, cases);
			case IRTTagSwitch(_, cases, null):
				unknownTagCase(index, cases);
			case IRTTagSwitch(_, cases, defaultEdge): unknown(index, defaultEdge) || unknownTagCase(index, cases);
			case IRTThrow(_, failure):
				switch failure.target {
					case IRFTBlock(target): index.blockSlot(target) < 0;
					case IRFTPropagate | IRFTUnwind | IRFTAbort: false;
				}
			case IRTReturn(_, _) | IRTUnreachable:
				false;
		};
	}

	static inline function unknown(index:HxcIRFunctionIndex, edge:HxcIRBlockEdge):Bool
		return index.blockSlot(edge.targetBlockId) < 0;

	/** Stops at the first case whose target names no block. */
	static function unknownSwitchCase(index:HxcIRFunctionIndex, cases:Array<HxcIRSwitchCase>):Bool {
		for (item in cases)
			if (unknown(index, item.edge))
				return true;
		return false;
	}

	/** Stops at the first case whose target names no block. */
	static function unknownTagCase(index:HxcIRFunctionIndex, cases:Array<HxcIRTagSwitchCase>):Bool {
		for (item in cases)
			if (unknown(index, item.edge))
				return true;
		return false;
	}

	/**
		True when one declaration has an instruction whose failure edge jumps to
		a block. This and the edge helpers below are static so the constructor
		can call them before every field is set, which the repository's
		null-safety checks require.
	**/
	static function hasInstructionBlockFailure(block:HxcIRBlock):Bool {
		for (instruction in block.instructions) {
			final failure = instructionFailureEdge(instruction.kind);
			if (failure != null)
				switch failure.target {
					case IRFTBlock(_):
						return true;
					case IRFTPropagate | IRFTUnwind | IRFTAbort:
				}
		}
		return false;
	}

	/**
		Append one block's successors in `HxcIRControlFlowAnalysis.blockTargets`
		order. `seenFrom[target] == source` marks a target already added for this
		source, which replaces a linear search of the list.
	**/
	static function collectSuccessors(index:HxcIRFunctionIndex, successors:Array<Array<Int>>, block:HxcIRBlock, source:Int, seenFrom:Array<Int>):Void {
		for (instruction in block.instructions) {
			final failure = instructionFailureEdge(instruction.kind);
			if (failure != null)
				switch failure.target {
					case IRFTBlock(target):
						addSuccessor(index, successors, source, target, seenFrom);
					case IRFTPropagate | IRFTUnwind | IRFTAbort:
				}
		}
		if (block.terminator != null)
			switch block.terminator.kind {
				case IRTJump(edge):
					addSuccessor(index, successors, source, edge.targetBlockId, seenFrom);
				case IRTBranch(_, whenTrue, whenFalse):
					addSuccessor(index, successors, source, whenTrue.targetBlockId, seenFrom);
					addSuccessor(index, successors, source, whenFalse.targetBlockId, seenFrom);
				case IRTSwitch(_, cases, defaultEdge):
					for (item in cases)
						addSuccessor(index, successors, source, item.edge.targetBlockId, seenFrom);
					addSuccessor(index, successors, source, defaultEdge.targetBlockId, seenFrom);
				case IRTTagSwitch(_, cases, defaultEdge):
					for (item in cases)
						addSuccessor(index, successors, source, item.edge.targetBlockId, seenFrom);
					if (defaultEdge != null)
						addSuccessor(index, successors, source, defaultEdge.targetBlockId, seenFrom);
				case IRTThrow(_, failure):
					switch failure.target {
						case IRFTBlock(target): addSuccessor(index, successors, source, target, seenFrom);
						case IRFTPropagate | IRFTUnwind | IRFTAbort:
					}
				case IRTReturn(_, _) | IRTUnreachable:
			}
	}

	static function addSuccessor(index:HxcIRFunctionIndex, successors:Array<Array<Int>>, source:Int, targetId:String, seenFrom:Array<Int>):Void {
		final target = index.blockSlot(targetId);
		if (target < 0 || seenFrom[target] == source)
			return;
		seenFrom[target] = source;
		successors[source].push(target);
	}

	/**
		Return reachable blocks in reverse postorder without recursive host calls.

		Parents usually appear before children in this order. That lets the
		immediate-dominator fixed point converge quickly even for loops.
	**/
	static function computeReversePostorder(entrySlot:Int, successors:Array<Array<Int>>):Array<Int> {
		final visited:Array<Bool> = [for (_ in successors) false];
		final nodes = [entrySlot];
		final nextSuccessors = [0];
		final postorder:Array<Int> = [];
		visited[entrySlot] = true;
		while (nodes.length > 0) {
			final stackIndex = nodes.length - 1;
			final slot = nodes[stackIndex];
			final successorIndex = nextSuccessors[stackIndex];
			if (successorIndex < successors[slot].length) {
				nextSuccessors[stackIndex] = successorIndex + 1;
				final target = successors[slot][successorIndex];
				if (!visited[target]) {
					visited[target] = true;
					nodes.push(target);
					nextSuccessors.push(0);
				}
			} else {
				nodes.pop();
				nextSuccessors.pop();
				postorder.push(slot);
			}
		}
		postorder.reverse();
		return postorder;
	}

	/**
		Compute one immediate parent in the dominator tree for each reachable block.

		`-1` means that the fixed point has not reached the block yet. The entry
		points to itself, giving `intersectDominators` a finite root. A
		predecessor that the entry cannot reach is skipped, because its parent
		stays `-1`. `immediatePostDominators` relies on that: there the entry is
		the synthetic exit and a "predecessor" is a block's successor.
	**/
	static function computeImmediateDominators(entrySlot:Int, reversePostorder:Array<Int>, predecessors:Array<Array<Int>>, ranks:Array<Int>):Array<Int> {
		final immediateDominators:Array<Int> = [for (_ in ranks) -1];
		immediateDominators[entrySlot] = entrySlot;
		var changed = true;
		while (changed) {
			changed = false;
			for (position in 1...reversePostorder.length) {
				final slot = reversePostorder[position];
				var nextImmediate = -1;
				for (predecessor in predecessors[slot]) {
					if (immediateDominators[predecessor] < 0)
						continue;
					nextImmediate = nextImmediate < 0 ? predecessor : intersectDominators(predecessor, nextImmediate, immediateDominators, ranks);
				}
				if (nextImmediate >= 0 && immediateDominators[slot] != nextImmediate) {
					immediateDominators[slot] = nextImmediate;
					changed = true;
				}
			}
		}
		return immediateDominators;
	}

	/** Walk two known parent chains until they meet at the nearest shared proof. */
	static function intersectDominators(leftSlot:Int, rightSlot:Int, immediateDominators:Array<Int>, ranks:Array<Int>):Int {
		var left = leftSlot;
		var right = rightSlot;
		while (left != right) {
			while (ranks[left] > ranks[right])
				left = immediateDominators[left];
			while (ranks[right] > ranks[left])
				right = immediateDominators[right];
		}
		return left;
	}

	/**
		Give each reachable block an entry and exit time from one depth-first walk
		of the dominator tree, using an explicit stack.

		A block is entered before every block below it and left after them, so a
		dominator's interval contains the interval of every block it dominates.
		Children are visited in reverse postorder; the order does not change any
		dominance answer.
	**/
	function numberDominatorTree():Void {
		final children:Array<Array<Int>> = [for (_ in ranks) []];
		for (slot in reversePostorder)
			if (slot != index.entrySlot)
				children[immediateDominators[slot]].push(slot);
		var clock = 0;
		final nodes = [index.entrySlot];
		final nextChildren = [0];
		treeEntry[index.entrySlot] = clock++;
		while (nodes.length > 0) {
			final stackIndex = nodes.length - 1;
			final slot = nodes[stackIndex];
			final childIndex = nextChildren[stackIndex];
			if (childIndex < children[slot].length) {
				nextChildren[stackIndex] = childIndex + 1;
				final child = children[slot][childIndex];
				treeEntry[child] = clock++;
				nodes.push(child);
				nextChildren.push(0);
			} else {
				nodes.pop();
				nextChildren.pop();
				treeExit[slot] = clock++;
			}
		}
	}
}
