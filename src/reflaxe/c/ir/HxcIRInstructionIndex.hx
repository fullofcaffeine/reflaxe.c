package reflaxe.c.ir;

import reflaxe.c.ir.HxcIR;

/**
	How a function changed since an `HxcIRInstructionIndex` numbered it.

	A closed enum rather than a Boolean "stale" flag, because callers must
	treat the two kinds of change differently: removing null checks leaves the
	local-exposure facts true, while any other edit does not.
**/
enum HxcIRInstructionChange {
	/** Every array the index numbered still holds the same entries. */
	IRICUnchanged;

	/**
		The only difference is that some `IRIONullCheck` instructions were
		removed from block instruction lists. This is the edit the null-check
		coalescer makes between its analyses.
	**/
	IRICNullChecksRemoved;

	/** Anything else: an added, replaced, or moved entry, or another removal. */
	IRICChanged;
}

/**
	Gives every local, value, and instruction of one HxcIR function a small
	integer number, and records which of those IDs are declared more than
	once.

	This is the instruction layer of the dense numbering planned in
	`haxe_c-oogu.2`. The block layer, `HxcIRFunctionIndex`, numbers blocks and
	stays valid while instruction lists change; this layer does not, so it is a
	separate object that a caller can rebuild cheaply. `HxcIRLocalExposure`
	owns one per function per pass. It rebuilds the index only when the sole
	change is removed null checks, and throws on any other change.

	## What it numbers

	- **Locals** in `fn.locals` order.
	- **Values**, which share one namespace: the function parameters, then for
	  each block in `fn.blocks` order its parameters followed by the results of
	  its instructions.
	- **Instructions** in block order, then statement order.

	A repeated ID keeps the number of its first occurrence and sets the
	namespace's duplicate flag. For instruction IDs the index also counts the
	occurrences, so `hasUniqueInstructionId` can answer per ID. Valid HxcIR
	has no duplicates, but analyses run before validation too, and several of
	them turn themselves off when an ID is ambiguous so that the validator,
	not an optimizer, reports the problem.

	The index also records two whole-function facts that its loops already
	visit and that several analyses use to turn themselves off: a `setjmp`
	exception frame, and a `finally` cleanup action.

	## Lifetime

	The numbers describe the arrays as they were when the index was built: the
	function's parameters, locals, exception cleanups, cleanup regions and
	their actions, blocks, and each block's parameters and instructions. The
	index keeps a copy of each of those arrays' entries, and `compare` reports
	whether the function still matches them. HxcIR records have `final`
	fields, so comparing entries by reference is exact for every array whose
	entries feed the numbering or the `HxcIRLocalExposure` facts.

	Other arrays nested in the function are not copied and are outside this
	contract: edge arguments and edge cleanup, switch cases, `IRTReturn`
	cleanup, failure-edge cleanup, `managedRoots`, the `borrowed*Ids` lists,
	`exceptionRegions`, and the value-ID lists inside instruction kinds such as
	call arguments. None of them feeds a recorded fact: they hold value IDs,
	cleanup references, or targets, never a place, a failure edge, a `setjmp`,
	or a cleanup action. Switch-case and edge targets do feed the block graph's
	cached `hasUnknownTarget`, but that fact belongs to the graph's lifetime,
	not this index's. A block's terminator is a `final` field, so replacing it
	means replacing the block, which `compare` does see.

	The null-check coalescer removes `IRIONullCheck` instructions between its
	analyses, which makes the numbers stale, so the owner builds a new index.
	The copies cost one pass of reference comparisons, which is much cheaper
	than the per-analysis rescans they replace.

	## Why this shape

	- String maps translate IDs to numbers once; object-keyed maps are ruled
	  out by Eval cost rule 1 in `docs/test-performance.md`.
	- Plain loops, not the full `walkFunction` traversal: identity needs only
	  declarations, and the owned-child flow can then use it without paying for
	  a structural walk of types and places.
	- A separate class rather than more fields on `HxcIRFunctionIndex`, so the
	  block graph built on that index never goes stale when instructions are
	  removed.
**/
class HxcIRInstructionIndex {
	/** Number of distinct local IDs. */
	public final localCount:Int;

	/** Number of distinct value IDs; `HxcIRUseDef` sizes its value rows from it. */
	public final valueCount:Int;

	/** Number of distinct instruction IDs. */
	public final instructionCount:Int;

	/** Some local ID is declared twice. */
	public final duplicateLocalId:Bool;

	/** Some value ID (function parameter, block parameter, or result) is declared twice. */
	public final duplicateValueId:Bool;

	/** Some instruction ID is used twice. */
	public final duplicateInstructionId:Bool;

	/** Some block instruction is an `IREFrameSetJmp` exception frame. */
	public final hasSetJmp:Bool;

	/** Some cleanup region registers an `IRCAFinally` action. */
	public final hasFinallyCleanup:Bool;

	final localSlots:Map<String, Int> = [];
	final valueSlots:Map<String, Int> = [];
	final instructionSlots:Map<String, Int> = [];
	final localIds:Array<String> = [];
	final valueIds:Array<String> = [];
	final instructionIds:Array<String> = [];
	final instructionOccurrences:Array<Int> = [];

	final parameters:Array<HxcIRParameter>;
	final locals:Array<HxcIRLocal>;
	final exceptionCleanups:Null<Array<HxcIRExceptionCleanup>>;
	final cleanupRegions:Array<HxcIRCleanupRegion>;
	final cleanupActions:Array<Array<HxcIRCleanupAction>>;
	final blocks:Array<HxcIRBlock>;
	final blockParameters:Array<Array<HxcIRParameter>>;
	final blockInstructions:Array<Array<HxcIRInstruction>>;

	/** Number one function's declarations. The function itself is not changed. */
	public function new(fn:HxcIRFunction) {
		parameters = fn.parameters.copy();
		locals = fn.locals.copy();
		exceptionCleanups = fn.exceptionCleanups == null ? null : fn.exceptionCleanups.copy();
		cleanupRegions = fn.cleanupRegions.copy();
		cleanupActions = [for (region in fn.cleanupRegions) region.actions.copy()];
		blocks = fn.blocks.copy();
		blockParameters = [for (block in fn.blocks) block.parameters.copy()];
		blockInstructions = [for (block in fn.blocks) block.instructions.copy()];

		var repeatedLocal = false;
		for (local in fn.locals)
			if (!number(localSlots, localIds, local.id))
				repeatedLocal = true;
		var repeatedValue = false;
		var repeatedInstruction = false;
		var setJmp = false;
		for (parameter in fn.parameters)
			if (!number(valueSlots, valueIds, parameter.id))
				repeatedValue = true;
		for (block in fn.blocks) {
			for (parameter in block.parameters)
				if (!number(valueSlots, valueIds, parameter.id))
					repeatedValue = true;
			for (instruction in block.instructions) {
				final previous = instructionSlots.get(instruction.id);
				if (previous == null) {
					number(instructionSlots, instructionIds, instruction.id);
					instructionOccurrences.push(1);
				} else {
					repeatedInstruction = true;
					instructionOccurrences[previous]++;
				}
				if (instruction.result != null && !number(valueSlots, valueIds, instruction.result.id))
					repeatedValue = true;
				switch instruction.kind {
					case IRIOException(IREFrameSetJmp(_)):
						setJmp = true;
					case _:
				}
			}
		}
		var finallyCleanup = false;
		for (region in fn.cleanupRegions)
			for (action in region.actions)
				switch action.kind {
					case IRCAFinally(_):
						finallyCleanup = true;
					case IRCADestroy(_, _, _) | IRCARelease(_, _) | IRCADeallocate(_, _):
				}
		duplicateLocalId = repeatedLocal;
		duplicateValueId = repeatedValue;
		duplicateInstructionId = repeatedInstruction;
		hasSetJmp = setJmp;
		hasFinallyCleanup = finallyCleanup;
		localCount = localIds.length;
		valueCount = valueIds.length;
		instructionCount = instructionIds.length;
	}

	/** Slot of a local ID, or `-1` when no local declares it. */
	public function localSlot(id:String):Int {
		final slot = localSlots.get(id);
		return slot == null ? -1 : slot;
	}

	/** Slot of a value ID, or `-1` when nothing defines it. */
	public function valueSlot(id:String):Int {
		final slot = valueSlots.get(id);
		return slot == null ? -1 : slot;
	}

	/** Slot of an instruction ID, or `-1` when no instruction has it. */
	public function instructionSlot(id:String):Int {
		final slot = instructionSlots.get(id);
		return slot == null ? -1 : slot;
	}

	/**
		Whether exactly one instruction of the function has the ID `id`. An ID
		that no instruction has answers `false`.

		Removing a null check also removes its source envelope, which is safe
		only when no other instruction shares the ID; the coalescer asks this
		before each removal. The answer describes the function when this index
		was built, so a caller that removes checks in a loop gets the answer from
		before the loop, as the per-phase ID count maps it replaces did.
	**/
	public function hasUniqueInstructionId(id:String):Bool {
		final slot = instructionSlots.get(id);
		return slot != null && instructionOccurrences[slot] == 1;
	}

	/**
		How `fn` differs from the arrays this index numbered.

		Every array is compared entry by entry, by reference. A block's
		instruction list may also be a subsequence of the recorded one in which
		every missing entry is an `IRIONullCheck`; that is reported as
		`IRICNullChecksRemoved`. Matching greedily is exact here: when the next
		recorded entry equals the next current one, keeping it can never prevent
		a match that skipping it would allow, because a skipped duplicate of the
		same check could be skipped later instead.
	**/
	public function compare(fn:HxcIRFunction):HxcIRInstructionChange {
		if (!sameParameters(parameters, fn.parameters)
			|| !sameLocals(locals, fn.locals)
			|| !sameRegions(cleanupRegions, fn.cleanupRegions)
			|| !sameBlocks(blocks, fn.blocks))
			return IRICChanged;
		final currentCleanups = fn.exceptionCleanups;
		final recordedCleanups = exceptionCleanups;
		if (recordedCleanups == null || currentCleanups == null) {
			if (recordedCleanups != currentCleanups)
				return IRICChanged;
		} else if (!sameExceptionCleanups(recordedCleanups, currentCleanups))
			return IRICChanged;
		for (position => region in fn.cleanupRegions)
			if (!sameActions(cleanupActions[position], region.actions))
				return IRICChanged;
		var removed = false;
		for (position => block in fn.blocks) {
			if (!sameParameters(blockParameters[position], block.parameters))
				return IRICChanged;
			final recorded = blockInstructions[position];
			final current = block.instructions;
			if (sameInstructions(recorded, current))
				continue;
			var next = 0;
			for (instruction in current) {
				while (next < recorded.length && recorded[next] != instruction) {
					if (!isNullCheck(recorded[next]))
						return IRICChanged;
					next++;
				}
				if (next == recorded.length)
					return IRICChanged;
				next++;
			}
			while (next < recorded.length) {
				if (!isNullCheck(recorded[next]))
					return IRICChanged;
				next++;
			}
			removed = true;
		}
		return removed ? IRICNullChecksRemoved : IRICUnchanged;
	}

	/** Give `id` the next slot unless it has one; returns `false` for a repeat. */
	static function number(slots:Map<String, Int>, ids:Array<String>, id:String):Bool {
		if (slots.exists(id))
			return false;
		slots.set(id, ids.length);
		ids.push(id);
		return true;
	}

	static inline function isNullCheck(instruction:HxcIRInstruction):Bool
		return instruction.kind.match(IRIONullCheck(_, _));

	// One comparison per record type: a type-parameterized helper would be
	// shorter, but the all-sources gate also lowers this module through haxe.c,
	// and plain monomorphic loops keep its pinned boundary in place.

	static function sameParameters(recorded:Array<HxcIRParameter>, current:Array<HxcIRParameter>):Bool {
		if (recorded.length != current.length)
			return false;
		for (position in 0...recorded.length)
			if (recorded[position] != current[position])
				return false;
		return true;
	}

	static function sameLocals(recorded:Array<HxcIRLocal>, current:Array<HxcIRLocal>):Bool {
		if (recorded.length != current.length)
			return false;
		for (position in 0...recorded.length)
			if (recorded[position] != current[position])
				return false;
		return true;
	}

	static function sameExceptionCleanups(recorded:Array<HxcIRExceptionCleanup>, current:Array<HxcIRExceptionCleanup>):Bool {
		if (recorded.length != current.length)
			return false;
		for (position in 0...recorded.length)
			if (recorded[position] != current[position])
				return false;
		return true;
	}

	static function sameRegions(recorded:Array<HxcIRCleanupRegion>, current:Array<HxcIRCleanupRegion>):Bool {
		if (recorded.length != current.length)
			return false;
		for (position in 0...recorded.length)
			if (recorded[position] != current[position])
				return false;
		return true;
	}

	static function sameActions(recorded:Array<HxcIRCleanupAction>, current:Array<HxcIRCleanupAction>):Bool {
		if (recorded.length != current.length)
			return false;
		for (position in 0...recorded.length)
			if (recorded[position] != current[position])
				return false;
		return true;
	}

	static function sameBlocks(recorded:Array<HxcIRBlock>, current:Array<HxcIRBlock>):Bool {
		if (recorded.length != current.length)
			return false;
		for (position in 0...recorded.length)
			if (recorded[position] != current[position])
				return false;
		return true;
	}

	static function sameInstructions(recorded:Array<HxcIRInstruction>, current:Array<HxcIRInstruction>):Bool {
		if (recorded.length != current.length)
			return false;
		for (position in 0...recorded.length)
			if (recorded[position] != current[position])
				return false;
		return true;
	}
}
