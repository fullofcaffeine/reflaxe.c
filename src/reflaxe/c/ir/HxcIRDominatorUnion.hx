package reflaxe.c.ir;

import reflaxe.c.ir.HxcIRBitWords.bitWordCount;
import reflaxe.c.ir.HxcIRBitWords.emptyBitWords;
import reflaxe.c.ir.HxcIRBitWords.setBit;

/**
	For every block of one HxcIR function, the numbered facts that some
	strict dominator of that block established.

	A block `A` *strictly dominates* block `B` when `A` is not `B` and every
	route from the function entry to `B` passes through `A`. If `A` finishes a
	piece of work, such as a null check, then that work has always happened by
	the time `B` starts. The null-check coalescer uses this to drop a check in
	`B` that some dominator already made.

	## What it computes

	The caller numbers its facts `0, 1, 2, ...` and says which facts each
	block *generates* (`generate`). Then, for each block `b`:

	```
	available(b) = the union of generated(d) over every strict dominator d of b
	```

	The entry block and every unreachable block have no strict dominator, so
	nothing is available there.

	## Example

	A diamond `entry -> left | right -> join`, where `entry` and `left` both
	check a value `v`:

	- `left`, `right`, and `join` all have `entry` as their only strict
	  dominator, so `v` is available in all three;
	- `left` is not a dominator of `join` (the route through `right` misses
	  it), so a fact generated only in `left` is not available in `join`.

	## Why a union over dominators, not "available on every path"

	A classic *available-expressions* dataflow would intersect facts over all
	incoming paths. It can prove more: if both `left` and `right` checked a
	value `w`, it would know `w` is checked in `join`, even though neither arm
	dominates `join`. That extra knowledge would remove more checks and so
	change the generated C. The coalescer this replaces used exactly the
	dominator union above, and its output must stay byte-identical, so this
	class computes that union and nothing more. A path-intersecting analysis
	would be a separate, deliberate output change with its own tests.

	## How it is computed

	The strict dominators of `b` are its immediate dominator `idom(b)` plus
	the strict dominators of `idom(b)`. So:

	```
	available(b) = available(idom(b)) | generated(idom(b))
	```

	A dominator always comes before the blocks it dominates in reverse
	postorder, so one pass over `HxcIRBlockGraph.reversePostorder` computes
	every reachable block from an already computed parent. Each set is an
	array of 32-bit words (`HxcIRBitWords`), so a union is one `|` per word.
	The pass runs once, on the first `availableAt` request; `generate` is
	refused after that.

	## Slots and duplicate block IDs

	Facts are indexed by the block slots of `HxcIRFunctionIndex`. A repeated
	block ID has one slot (its first occurrence), and the graph uses the last
	declaration of that ID as the node. Which declaration's facts a slot
	generates is the caller's decision; the null-check coalescer documents
	its own rule.

	## Why this shape

	- Fact numbers come from the caller, not from a key type parameter:
	  the all-sources gate also lowers this module through haxe.c, and plain
	  `Int` arrays keep that gate's pinned boundary in place.
	- Per-block sets are stored for every slot, including blocks that
	  generate nothing, so the cost is `2 * blocks * words` integers whatever
	  the tree shape. String-keyed maps would be smaller when most blocks have
	  few facts, but slower to combine. A caller should therefore number only
	  facts that can matter; the null-check coalescer leaves out every check
	  that occurs once.
**/
class HxcIRDominatorUnion {
	/** The graph whose dominator tree this union follows. */
	public final graph:HxcIRBlockGraph;

	/** How many 32-bit words one block's set uses. */
	public final wordCount:Int;

	final generated:Array<Array<Int>>;
	final available:Array<Array<Int>>;
	var solved = false;

	/**
		Prepare empty sets for facts numbered `0` to `factCount - 1` over the
		blocks of `graph`.
	**/
	public function new(graph:HxcIRBlockGraph, factCount:Int) {
		this.graph = graph;
		wordCount = bitWordCount(factCount);
		final blockCount = graph.index.blockCount;
		generated = [for (_ in 0...blockCount) emptyBitWords(wordCount)];
		available = [for (_ in 0...blockCount) emptyBitWords(wordCount)];
	}

	/**
		Record that block `slot` generates fact `fact`. Throws a plain
		`haxe.Exception` after the union was computed (internal invariant;
		never reached from input).
	**/
	public function generate(slot:Int, fact:Int):Void {
		if (solved)
			throw new haxe.Exception('dominator union: fact $fact added to slot $slot after the union was computed');
		setBit(generated[slot], fact);
	}

	/**
		A new copy of the facts available on entry to block `slot`, which the
		caller may change. The first call computes every block's set.
	**/
	public function availableAt(slot:Int):Array<Int> {
		if (!solved)
			solve();
		return available[slot].copy();
	}

	/** One reverse-postorder pass; see "How it is computed" above. */
	function solve():Void {
		solved = true;
		final entry = graph.index.entrySlot;
		for (slot in graph.reversePostorder) {
			if (slot == entry)
				continue;
			final parent = graph.immediateDominator(slot);
			final target = available[slot];
			final inherited = available[parent];
			final added = generated[parent];
			for (word in 0...wordCount)
				target[word] = inherited[word] | added[word];
		}
	}
}
