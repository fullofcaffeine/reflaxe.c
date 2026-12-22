package reflaxe.c.ir;

import haxe.ds.ReadOnlyArray;
import reflaxe.c.ir.HxcIR;
import reflaxe.c.ir.HxcIRBitWords.bitWordCount;
import reflaxe.c.ir.HxcIRBitWords.emptyBitWords;
import reflaxe.c.ir.HxcIRBitWords.hasBit;
import reflaxe.c.ir.HxcIRBitWords.setBit;
import reflaxe.c.ir.HxcIRTraversal.instructionFailureEdge;

/**
	Which values and locals of one HxcIR function can still be read later.

	A value or local is *live* at a point when some route from that point reads
	what it holds now, before anything replaces it. After its last read it is
	dead, and nothing needs to preserve it. The planned first consumer is the
	garbage-collector root planner (`haxe_c-oogu.3`), which today keeps every
	managed value rooted until the function exits. No production pass reads this
	analysis yet.

	## Why locals as well as values

	An HxcIR value is available only inside its own block, unless it is a
	function parameter. Anything else that crosses a block travels through a
	local: one block stores the value, a later block loads it into a new value.
	The stored value is then dead while the object it names is still needed. An
	analysis of values alone would report such an object as finished, so both
	kinds are facts here, in one numbering: the value slots of `HxcIRUseDef`,
	then the local slots of `HxcIRInstructionIndex`.

	## What it answers

	- `liveIn(block)`: live when the block starts, before its first instruction.
	  Block parameters are never in it when they have just been defined.
	- `liveAcross(block)[i]`: what instruction `i` must leave intact. A fact is
	  in the set when it was held before the instruction and is read after it,
	  on the normal route or on the route its failure edge takes. The
	  instruction's own operands and result are not in the set for that reason
	  alone; a value its failure edge passes on is. This is the question a possible collection point asks about
	  everything except its own operands.

	A small example, where `call` can fail and jump to `handler`, which loads `a`:

	```
	store a = x        liveAcross: x   (still an argument below)
	call f(x)          liveAcross: a   (only because `handler` loads it)
	store a = y        liveAcross:     (the old contents are replaced)
	```

	## What it does not answer

	Live is not the same as reachable. A local, a field address, a borrowed
	span, or a String loaded from a field without a retain can depend on an
	object whose own value is already dead. For example, `take(make(x).name, make(y))`
	loads `name`, never reads the first object again, and then allocates; if the
	object were collected there, its finalizer would release the String's bytes
	before `take` reads them. A consumer that
	ends an object's lifetime must also ask what else refers to it, and must
	keep an instruction's operands alive for as long as the operation needs
	them. This class only says which names are read again.

	## Always-live facts

	Some reads are not visible as instruction operands, so these facts are live
	everywhere:

	- a local that is not used only directly (`HxcIRLocalExposure`): its address
	  or part of it is used, so a pointer may read it;
	- a local whose storage is not automatic: it can outlive the block;
	- a local or value named by a cleanup action or an exception cleanup.

	Cleanup is deliberately not placed on the exact edges that run it. That
	would be more precise, and is worth adding only if a consumer shows that it
	loses something.

	`precise` is false when the block graph cannot describe the function: a
	`setjmp` frame or a `finally` action can continue at a place with no edge,
	and a repeated ID, a missing target, or a missing terminator is malformed
	input that the validator reports. Every fact is then live everywhere.

	## How it is computed

	Liveness flows backward. Within a block one walk from the end applies, for
	each instruction, "remove what it defines, then add what its failure target
	needs, then add what it reads". What the failure target needs includes the
	values the failure edge passes to it: `HxcIRUseDef` lists those as operands,
	but they are handed over only after the instruction has failed. The definition is not applied to the failure
	route, because an instruction that fails has produced no result. Blocks are
	visited in postorder, so successors usually come first, and passes repeat
	until no block's `liveIn` changes. Sets only grow, so this ends. Loops need
	the extra passes: the first one has not yet seen what the next iteration
	reads.

	## Lifetime

	The answers describe the function when this object was built. Any later
	instruction edit makes them stale; build a new object after the edit.

	## Why this shape

	- Bit words over dense slots, so joining two sets costs one `|` per 32 facts.
	- One walk serves both the solver and `liveAcross`, instead of separate
	  per-block summaries. A summary cannot describe a failure jump from the
	  middle of a block without a second rule, and two rules could disagree.
	- Its own small loop, not a schedule in `HxcIRDataflow`: that driver runs
	  forward and cuts loops, while liveness must run backward and complete them.
**/
class HxcIRLiveness {
	/** Whether the answers follow the control flow; when false, everything is live. */
	public final precise:Bool;

	final graph:HxcIRBlockGraph;
	final uses:HxcIRUseDef;
	final wordCount:Int;

	/** Facts that are live everywhere. */
	final always:Array<Int>;

	final blockLiveIn:Array<Array<Int>> = [];

	/** First instruction position of each block, for a precise function. */
	final blockStarts:Array<Int> = [];

	/** Per instruction position: the value it defines, or `-1`. */
	final definedValues:Array<Int> = [];

	/** Per instruction position: the local fact it reads, or `-1`. Always-live locals are left out. */
	final readLocals:Array<Int> = [];

	/** Per instruction position: the local fact it replaces, or `-1`. Always-live locals are left out. */
	final replacedLocals:Array<Int> = [];

	/** Per instruction position: the block slot its failure edge jumps to, or `-1`. */
	final failureTargets:Array<Int> = [];

	/** Per instruction position: the values its failure edge passes to the target block. */
	final failureArguments:Array<Array<Int>> = [];

	/** Per block: the values its terminator reads. */
	final terminatorReads:Array<Array<Int>> = [];

	/**
		Per block: the slots its terminator jumps to. Not `graph.successorsOf`,
		which also lists failure targets: those leave from the middle of the
		block, before its later stores have run.
	**/
	final terminatorTargetSlots:Array<Array<Int>> = [];

	/**
		Analyse the function of `exposure` as it is now. Throws a plain
		`haxe.Exception` when that function changed in a way the exposure cannot
		follow (internal invariant; never reached from input).
	**/
	public function new(exposure:HxcIRLocalExposure) {
		graph = exposure.graph;
		uses = exposure.useDef();
		final fn = exposure.fn;
		final index = uses.index;
		final factCount = uses.valueCount + index.localCount;
		wordCount = bitWordCount(factCount);
		always = emptyBitWords(wordCount);
		precise = !exposure.hasDuplicateId() && !graph.hasUnknownTarget() && !index.hasSetJmp && !index.hasFinallyCleanup && everyBlockEnds(fn);
		if (!precise) {
			for (fact in 0...factCount)
				setBit(always, fact);
			for (_ in 0...graph.index.blockCount)
				blockLiveIn.push(always);
			return;
		}
		findAlwaysLive(fn, exposure);
		describeInstructions(fn);
		solve();
	}

	/** Facts live at the start of a block; read them with `isValueLive` and `isLocalLive`. */
	public function liveIn(blockSlot:Int):ReadOnlyArray<Int>
		return blockLiveIn[blockSlot];

	/**
		For each instruction of a block, the facts it must leave intact; see
		"What it answers". Each call walks the block once and returns fresh sets,
		so ask once per block, not once per instruction.
	**/
	public function liveAcross(blockSlot:Int):Array<ReadOnlyArray<Int>> {
		final result:Array<ReadOnlyArray<Int>> = [for (_ in graph.index.block(blockSlot).instructions) always];
		if (precise)
			walkBlock(blockSlot, result);
		return result;
	}

	/**
		Whether a set contains the value `id`. An ID that nothing defines or uses
		answers `true`: an unknown name must never look safe to discard.
	**/
	public function isValueLive(set:ReadOnlyArray<Int>, id:String):Bool {
		final slot = uses.valueSlot(id);
		return slot < 0 || contains(set, slot);
	}

	/** Whether a set contains the local `id`. An undeclared ID answers `true`, as above. */
	public function isLocalLive(set:ReadOnlyArray<Int>, id:String):Bool {
		final slot = uses.index.localSlot(id);
		return slot < 0 || contains(set, uses.valueCount + slot);
	}

	/** `hasBit` for the read-only view that callers hold. */
	static inline function contains(set:ReadOnlyArray<Int>, fact:Int):Bool
		return (set[fact >> 5] & (1 << (fact & 31))) != 0;

	static function everyBlockEnds(fn:HxcIRFunction):Bool {
		for (block in fn.blocks)
			if (block.terminator == null)
				return false;
		return true;
	}

	/** Collect the facts whose reads are not all visible as instruction operands. */
	function findAlwaysLive(fn:HxcIRFunction, exposure:HxcIRLocalExposure):Void {
		for (local in fn.locals) {
			final automatic = switch local.storage {
				case IRLSAutomatic: true;
				case IRLSStatic | IRLSFrame | IRLSRegion(_): false;
			};
			if (!automatic || !exposure.usedOnlyDirectly(local.id))
				setBit(always, uses.valueCount + uses.index.localSlot(local.id));
		}
		for (region in fn.cleanupRegions)
			for (action in region.actions)
				switch action.kind {
					case IRCADestroy(place, _, _) | IRCARelease(place, _) | IRCADeallocate(place, _):
						keepPlace(place);
					case IRCAFinally(_): // Makes the function imprecise, so it never gets here.
				}
		if (fn.exceptionCleanups != null)
			for (cleanup in fn.exceptionCleanups)
				keepPlace(cleanup.place);
	}

	/** Keep the local a cleanup place starts from and every value the place reads. */
	function keepPlace(place:HxcIRPlace):Void {
		switch place {
			case IRPLocal(id):
				final slot = uses.index.localSlot(id);
				if (slot >= 0)
					setBit(always, uses.valueCount + slot);
			case IRPGlobal(_):
			case IRPDereference(id):
				keepValue(id);
			case IRPField(base, _):
				keepPlace(base);
			case IRPIndex(base, id):
				keepPlace(base);
				keepValue(id);
		}
	}

	function keepValue(id:String):Void {
		final slot = uses.valueSlot(id);
		if (slot >= 0)
			setBit(always, slot);
	}

	/** Translate each instruction and terminator to slots once, before the repeated passes. */
	function describeInstructions(fn:HxcIRFunction):Void {
		for (block in fn.blocks) {
			blockStarts.push(definedValues.length);
			terminatorReads.push(emptyBitWords(wordCount));
			terminatorTargetSlots.push(block.terminator == null ? [] : [
				for (target in HxcIRControlFlowAnalysis.terminatorTargets(block.terminator.kind))
					graph.index.blockSlot(target)
			]);
			for (instruction in block.instructions) {
				definedValues.push(instruction.result == null ? -1 : uses.valueSlot(instruction.result.id));
				var read = -1;
				var replaced = -1;
				// A local reached in any other way is exposed, so it is always live.
				switch instruction.kind {
					case IRIOLoad(IRPLocal(id)):
						read = trackedLocal(id);
					case IRIOStore(IRPLocal(id), _) | IRIOInitialize(IRPLocal(id), _, _, _) | IRIODefaultInitialize(IRPLocal(id), _, _) |
						IRIODeclareUninitialized(IRPLocal(id)):
						replaced = trackedLocal(id);
					case _:
				}
				readLocals.push(read);
				replacedLocals.push(replaced);
				final failure = instructionFailureEdge(instruction.kind);
				failureArguments.push(failure == null ? [] : [for (id in failure.arguments) uses.valueSlot(id)]);
				failureTargets.push(failure == null ? -1 : switch failure.target {
					case IRFTBlock(target): graph.index.blockSlot(target);
					case IRFTPropagate | IRFTUnwind | IRFTAbort: -1;
				});
			}
		}
		for (value in 0...uses.valueCount)
			for (k in uses.useStart[value]...uses.useStart[value + 1])
				if (uses.useInstr[k] < 0)
					setBit(terminatorReads[-uses.useInstr[k] - 1], value);
	}

	/** The fact of a local whose reads are all visible, or `-1`. */
	function trackedLocal(id:String):Int {
		final slot = uses.index.localSlot(id);
		if (slot < 0 || hasBit(always, uses.valueCount + slot))
			return -1;
		return uses.valueCount + slot;
	}

	/** Repeat backward passes until every block's `liveIn` is stable. */
	function solve():Void {
		final order:Array<Int> = [];
		// Reachable blocks in postorder, then unreachable ones: the validator
		// checks those too, so they need answers.
		var position = graph.reversePostorder.length - 1;
		while (position >= 0)
			order.push(graph.reversePostorder[position--]);
		for (slot in 0...graph.index.blockCount) {
			if (!graph.isReachable(slot))
				order.push(slot);
			blockLiveIn.push(always);
		}
		var changed = true;
		while (changed) {
			changed = false;
			for (slot in order) {
				final next = walkBlock(slot, null);
				if (!sameWords(next, blockLiveIn[slot])) {
					blockLiveIn[slot] = next;
					changed = true;
				}
			}
		}
	}

	/**
		Walk one block backward from its successors' current `liveIn` and return
		its own. When `across` is given, also record each instruction's set.
	**/
	function walkBlock(slot:Int, across:Null<Array<ReadOnlyArray<Int>>>):Array<Int> {
		final block = graph.index.block(slot);
		final live = terminatorReads[slot].copy();
		addWords(live, always);
		for (target in terminatorTargetSlots[slot])
			addWords(live, blockLiveIn[target]);
		var offset = block.instructions.length - 1;
		while (offset >= 0) {
			final position = blockStarts[slot] + offset;
			remove(live, definedValues[position]);
			remove(live, replacedLocals[position]);
			if (failureTargets[position] >= 0)
				addWords(live, blockLiveIn[failureTargets[position]]);
			for (value in failureArguments[position])
				setBit(live, value);
			if (across != null)
				across[offset] = live.copy();
			for (k in uses.operandStart[position]...uses.operandStart[position + 1])
				setBit(live, uses.operandValue[k]);
			if (readLocals[position] >= 0)
				setBit(live, readLocals[position]);
			offset--;
		}
		for (parameter in block.parameters)
			remove(live, uses.valueSlot(parameter.id));
		return live;
	}

	/** Take a fact out of a set, unless it is always live. `-1` names no fact. */
	function remove(live:Array<Int>, fact:Int):Void
		if (fact >= 0 && !hasBit(always, fact))
			live[fact >> 5] = live[fact >> 5] & ~(1 << (fact & 31));

	static function addWords(into:Array<Int>, from:Array<Int>):Void
		for (word in 0...into.length)
			into[word] = into[word] | from[word];

	static function sameWords(left:Array<Int>, right:Array<Int>):Bool {
		for (word in 0...left.length)
			if (left[word] != right[word])
				return false;
		return true;
	}
}
