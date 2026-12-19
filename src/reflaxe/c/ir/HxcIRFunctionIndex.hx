package reflaxe.c.ir;

import reflaxe.c.ir.HxcIR;

/**
	Gives every block of one HxcIR function a small integer number, called a
	slot.

	HxcIR names blocks with strings such as `"block.3.loop-body"`. Analyses that
	keep one fact per block are much cheaper when they can store those facts in
	plain arrays indexed by number instead of in string-keyed maps. This index is
	the one place that translates between the two: it is built once per
	analysis, and `HxcIRBlockGraph` works with slots and converts back to strings
	only at its public edge.

	Today the index numbers blocks only, because the block graph is its only
	consumer. Numbering values, instructions, and locals is planned for a later
	step of `haxe_c-oogu.2`, together with its first consumer; that layer goes
	stale when the null-check coalescer edits instruction lists, so it will be
	rebuildable rather than shared with this one.

	## Numbering order and duplicate IDs

	Blocks are numbered in `fn.blocks` order, so the same function always gets
	the same numbers. A string that names no block maps to `-1`.

	Valid HxcIR never repeats a block ID, but control-flow facts are also built
	before validation, so the index must not hide a duplicate from the
	validator. The policy matches the control-flow analysis it replaces:

	- A repeated ID keeps the slot of its **first** occurrence; later
	  declarations do not get a new number.
	- The graph node of that slot is the **last** declaration with the ID. This
	  reproduces the old `StringMap` behavior, where a later `set` replaced an
	  earlier one.
	- Every declaration, including a shadowed duplicate, stays visible through
	  `declaration(position)` and `declarationSlot(position)`, so a per-ID fact
	  can still be the OR over all declarations with that ID.

	## Lifetime

	The numbering depends only on the list of block declarations and their IDs.
	Editing the instructions inside a block does not change it; adding,
	removing, or renaming a block needs a new index.

	## Why this shape

	- Object-keyed maps are ruled out: on the pinned Eval interpreter an
	  `ObjectMap` lookup scans every key (Eval cost rule 1 in
	  `docs/test-performance.md`).
	- One `Map<String, Int>` translates an external block ID at the boundary;
	  every per-block fact after that is an array lookup.
	- The index is a concrete class, not a type-parameterized `Problem<S>`
	  framework: the all-sources gate also lowers these compiler modules through
	  haxe.c, and plain classes over `Int` arrays keep that gate's pinned
	  boundary in place.
**/
class HxcIRFunctionIndex {
	/** Number of distinct block IDs. */
	public final blockCount:Int;

	/** Slot of `fn.entryBlockId`, or `-1` when no block declares it. */
	public final entrySlot:Int;

	final declarations:Array<HxcIRBlock>;
	final declarationSlots:Array<Int> = [];
	final blockSlots:Map<String, Int> = [];
	final blockIds:Array<String> = [];
	final blockNodes:Array<HxcIRBlock> = [];

	/** Number the blocks of one function. The function itself is not changed. */
	public function new(fn:HxcIRFunction) {
		declarations = fn.blocks.copy();
		for (block in fn.blocks) {
			final previous = blockSlots.get(block.id);
			if (previous == null) {
				final slot = blockIds.length;
				blockSlots.set(block.id, slot);
				blockIds.push(block.id);
				blockNodes.push(block);
				declarationSlots.push(slot);
			} else {
				// The validator reports the duplicate. Keep the last declaration
				// as the graph node, as the former string map did.
				blockNodes[previous] = block;
				declarationSlots.push(previous);
			}
		}
		blockCount = blockIds.length;
		final entry = blockSlots.get(fn.entryBlockId);
		entrySlot = entry == null ? -1 : entry;
	}

	/** Slot of a block ID, or `-1` when no block declares it. */
	public function blockSlot(id:String):Int {
		final slot = blockSlots.get(id);
		return slot == null ? -1 : slot;
	}

	/** The block ID stored in a valid slot. */
	public inline function blockId(slot:Int):String
		return blockIds[slot];

	/** The graph node of a slot: the last declaration with that ID. */
	public inline function block(slot:Int):HxcIRBlock
		return blockNodes[slot];

	/** Number of block declarations, including duplicates. */
	public inline function declarationCount():Int
		return declarations.length;

	/** The `position`th entry of `fn.blocks` when this index was built. */
	public inline function declaration(position:Int):HxcIRBlock
		return declarations[position];

	/** The block slot that the `position`th declaration contributes to. */
	public inline function declarationSlot(position:Int):Int
		return declarationSlots[position];
}
