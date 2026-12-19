package reflaxe.c.ir;

/**
	A shared driver for forward dataflow analyses over one HxcIR function.

	A *forward dataflow analysis* carries a fact, such as "this pointer is not
	null", from the function entry along control-flow edges. At each block it
	combines the facts of the edges that enter the block (the *join*), then
	updates them by interpreting the block's instructions (the *transfer*). The
	result leaving a block is its *exit state*; a block *publishes* its exit
	state when its successors may use it.

	The analyses in this package used to repeat that block loop each time. This
	module keeps the visiting order, the edge rules, and the "has this block
	published?" bookkeeping in one place. An analysis keeps only its own facts
	and its own rules. It does that by extending `HxcIRForwardProblem` and
	overriding the hooks it needs, then calling `solveForward`.

	## The schedule

	`IRFSAcyclicCut` is the only schedule today. It is one pass, not a fixed
	point:

	1. Visit every reachable block once, in reverse postorder (RPO) from
	   `HxcIRBlockGraph`.
	2. If `visits(b)` is false, skip the block: it gets no join, no transfer,
	   and never publishes.
	3. The entry block gets `seedEntry(b)` and never joins, even when an edge
	   leads back to it.
	4. Any other block gets `beginJoin(b)` and then reads its reachable
	   predecessors in `HxcIRBlockGraph.predecessorsOf` order. An edge is
	   *cut* when the predecessor's RPO rank is not lower than the block's own
	   (a retreating edge, which includes a self-loop) or when the
	   predecessor did not publish. The first cut calls `joinCut(b)` and ends
	   the join. Otherwise `joinEdge(pred, b)` meets that edge's facts into
	   the state; when it returns `false`, the state can no longer change
	   (for example it is already empty) and the join ends early.
	5. `transfer(b)` interprets the block. Then the block publishes exactly
	   when `publishes(b)` returns `true`.

	A cut usually means "know nothing here". That is safe, because the block
	may be reached along a path the pass has not examined, and it keeps the
	cost at one visit per block.

	## Two small examples

	A diamond, `entry -> left | right -> join`, has RPO
	`entry, left, right, join` (or `entry, right, left, join`). Both arms rank
	below `join` and run before it, so if both publish, `join` meets their two
	exit states, and a fact survives only when both arms agree on it.

	A loop, `entry -> head`, `head -> body | exit`, `body -> head`, has RPO
	`entry, head, body, exit`. The edge `body -> head` is retreating, because
	`body` ranks above `head`. When `head` joins, that edge is cut, so `head`
	starts from the cut state even if `body` changes nothing. A fixed point
	would have proved more here. `HxcIRGolden.verifySavedPredicateLoopCut`
	pins this single-pass answer.

	## Why this shape

	- **No real fixed point yet.** The analyses ported to this driver were
	  written as one pass, and their answers decide which null checks the
	  generated C keeps. Iterating to a fixed point would prove more facts in
	  loops and would therefore change generated C. A fixed-point schedule
	  should be added together with its first consumer and that consumer's
	  tests, not in advance.
	- **No `Problem<S>` type parameter.** A generic problem would let the
	  driver hold each block's state itself. The all-sources gate also lowers
	  these compiler modules through haxe.c, and a type-parameterized
	  framework risks moving that gate's pinned boundary. The driver therefore
	  passes only block slots, and each problem subclass stores its own states
	  in plain arrays indexed by slot.
	- **Subclass hooks, not closures.** A closure costs more than a method
	  call on the pinned Eval interpreter (see "Eval cost rules" in
	  `docs/test-performance.md`), and a named hook documents its contract in
	  one place.
**/
/** How `solveForward` orders blocks and treats edges it has not yet examined. */
enum HxcIRFlowSchedule {
	/** One pass in reverse postorder; a retreating or unpublished edge is cut. */
	IRFSAcyclicCut;
}

/**
	The hooks one forward analysis supplies to `solveForward`.

	Every hook receives block slots of the `HxcIRBlockGraph` being solved. The
	default hooks visit every block, keep no facts, and never publish, so a
	subclass overrides only the steps where it has something to say. The
	subclass owns all lattice states; the driver keeps only which blocks
	published.

	A class with overridable methods, rather than an interface, so that a new
	hook can get a neutral default without touching every analysis.
**/
class HxcIRForwardProblem {
	public function new() {}

	/** Whether the analysis examines `block` at all; `false` skips it entirely. */
	public function visits(block:Int):Bool
		return true;

	/** Set the state on entry to the function's entry block. */
	public function seedEntry(block:Int):Void {}

	/** Start an empty join for a non-entry block, before any edge is met. */
	public function beginJoin(block:Int):Void {}

	/**
		Meet the published exit state of `predecessor`, along its edge to
		`block`, into the join. Return `false` when the join can no longer
		change, so the driver can stop reading edges.
	**/
	public function joinEdge(predecessor:Int, block:Int):Bool
		return true;

	/** An incoming edge was cut; set the join to the cut state. The join then ends. */
	public function joinCut(block:Int):Void {}

	/** Interpret the block from the state the seed or the join produced. */
	public function transfer(block:Int):Void {}

	/** Whether successors may read this block's exit state; asked after `transfer`. */
	public function publishes(block:Int):Bool
		return false;
}

/**
	Run `problem` over every reachable block of `graph` with `schedule`.

	The steps are listed in the module documentation above. The problem's own
	states hold the answers; this function returns nothing. Unreachable blocks
	are never visited.
**/
function solveForward(graph:HxcIRBlockGraph, problem:HxcIRForwardProblem, schedule:HxcIRFlowSchedule):Void {
	switch schedule {
		case IRFSAcyclicCut:
			solveAcyclicCut(graph, problem);
	}
}

/** The `IRFSAcyclicCut` loop: one RPO visit per block, as specified above. */
private function solveAcyclicCut(graph:HxcIRBlockGraph, problem:HxcIRForwardProblem):Void {
	final published:Array<Bool> = [for (_ in 0...graph.index.blockCount) false];
	final entry = graph.index.entrySlot;
	for (block in graph.reversePostorder) {
		if (!problem.visits(block))
			continue;
		if (block == entry)
			problem.seedEntry(block);
		else {
			problem.beginJoin(block);
			final rank = graph.rank(block);
			for (predecessor in graph.predecessorsOf(block)) {
				// In one RPO pass a retreating predecessor has not run yet, so it
				// could not have published; the rank test states the cut directly.
				if (graph.rank(predecessor) >= rank || !published[predecessor]) {
					problem.joinCut(block);
					break;
				}
				if (!problem.joinEdge(predecessor, block))
					break;
			}
		}
		problem.transfer(block);
		published[block] = problem.publishes(block);
	}
}
