package reflaxe.c.ir;

import haxe.ds.ReadOnlyArray;
import reflaxe.c.ir.HxcIR;

/**
	Which instructions read each SSA value of one HxcIR function, and which
	values each instruction reads, as integer tables.

	An SSA value is defined once (by a parameter or an instruction result) and
	then read by any number of later operations. Optimizers often ask "who
	reads this value?" and "what does this instruction read?". This class
	answers both from flat `Int` arrays, so a question costs a few array reads
	instead of a fresh scan of the whole function. Its first consumer is the
	null-check coalescer, which asks which checked values must keep an
	explicit check (`retainedForNullChecks`).

	It is also the one owner of the full value-use enumerators
	(`instructionValueUses`, `terminatorValueUses`): the validator delegates to
	them, so validation and every optimizer see the same operand set by
	construction. The validator keeps one narrower helper of its own,
	`atomicInstructionOperandValueUses`, which deliberately leaves out the
	values inside an atomic operation's place.

	## What counts as a use

	An instruction or terminator *uses* a value when the enumerators list it:
	plain operands, call receivers and callables, values inside places (a
	dereferenced pointer, an index), and the arguments of failure edges and
	block edges. A value read twice by one operation is listed twice. Cleanup
	actions are not uses: whatever a cleanup reads stays a separate,
	conservative question for its caller.

	## Layout

	Both directions use compressed sparse rows (CSR): one array of offsets plus
	one packed array of entries, so the entries of row `r` are
	`entries[offsets[r]]` up to but not including `entries[offsets[r + 1]]`.

	- **Definitions to uses.** Rows are value slots. `useInstr[k]` is either an
	  instruction position (`>= 0`) or, for a terminator, `-(p + 1)` where `p`
	  is the block's position in `fn.blocks`.
	- **Uses to definitions.** Rows are instruction positions: every
	  instruction in block order, then statement order, counted per occurrence
	  so a repeated instruction ID keeps its own operands. `operandValue[k]` is
	  a value slot.

	A small example. Block `b0` holds `i0: x = load a` and `i1: check x`, and
	ends with `return x`. Values: `x` is slot 0. Then

	```
	operandStart = [0, 0, 1]    i0 reads nothing (a local place), i1 reads x
	operandValue = [0]
	useStart     = [0, 2]       slot 0 has two uses
	useInstr     = [1, -1]      i1, then the terminator of block position 0
	```

	Value slots are `HxcIRInstructionIndex`'s, so a repeated value ID shares
	one slot. A used ID that nothing defines is malformed, but analyses run
	before validation, so it gets an extra slot after the defined ones and
	keeps its facts, exactly as a string-keyed map would. An ID that is
	neither defined nor used has no slot (`valueSlot` returns `-1`) and no
	facts.

	## Lifetime

	The tables describe the function as it was when they were built. Any edit
	to an instruction list makes them stale, including the null-check removals
	the coalescer makes. `HxcIRLocalExposure.useDef()` owns the per-pass copy:
	it calls `requireCurrent()`, which drops the use-def together with the
	instruction index whenever null checks were removed, and refuses every
	other edit, so the next request builds fresh tables. Value-ID lists inside
	instruction kinds and edges are never edited in place by the compiler; such
	an edit would not be detected.

	## Why this shape

	- The coalescer used to rescan the function into string-keyed maps for
	  each question, up to three times per function, plus two maps that counted
	  instruction IDs. Here each edit phase builds the tables at most once, and
	  a question without saved predicates is answered from flags computed
	  during that build.
	- Plain `Int` arrays rather than per-value `Array<Int>` lists: two
	  allocations per direction regardless of function size, and the layout
	  that a later liveness pass (`haxe_c-oogu.2`) can iterate directly.
	- A concrete class with no type parameters, so the all-sources gate, which
	  also lowers this module through haxe.c, keeps its pinned boundary.
**/
class HxcIRUseDef {
	/** The numbering these slots come from; its instruction-ID facts describe the same moment. */
	public final index:HxcIRInstructionIndex;

	/** Number of value slots: every defined value, then every used but undefined ID. */
	public final valueCount:Int;

	/** Number of instruction positions, counting a repeated ID once per occurrence. */
	public final instructionPositions:Int;

	/**
		Definitions to uses: the uses of slot `v` are `useInstr[useStart[v]]`
		up to `useInstr[useStart[v + 1]]`. Planned consumer: liveness
		(`haxe_c-oogu.2`, step 7); today only the golden test reads it.
	**/
	public final useStart:ReadOnlyArray<Int>;

	/**
		An instruction position (`>= 0`) or a terminator, `-(blockPosition + 1)`;
		see "Layout". Planned consumer: liveness (`haxe_c-oogu.2`, step 7); today
		only the golden test reads it.
	**/
	public final useInstr:ReadOnlyArray<Int>;

	/**
		Uses to definitions: the operands of position `i` are
		`operandValue[operandStart[i]]` up to `operandValue[operandStart[i + 1]]`.
	**/
	public final operandStart:ReadOnlyArray<Int>;

	/** The value slot of each instruction operand, in operand order. */
	public final operandValue:ReadOnlyArray<Int>;

	final undefinedSlots:Map<String, Int> = [];
	final undefinedIds:Array<String> = [];
	final instructions:Array<HxcIRInstruction> = [];
	final severalBlocks:Array<Bool>;
	final terminatorUses:Array<Bool>;

	/** A slot is retained for null checks before any saved-predicate rule applies. */
	final plainRetained:Array<Bool>;

	/**
		Build both tables for `fn`. `index` must have been built from `fn` as it
		is now, and `blocks` must number exactly `fn.blocks`; a block list that
		differs throws a plain `haxe.Exception` (internal invariant; never
		reached from input).
	**/
	public function new(fn:HxcIRFunction, index:HxcIRInstructionIndex, blocks:HxcIRFunctionIndex) {
		this.index = index;
		if (blocks.declarationCount() != fn.blocks.length)
			throw new haxe.Exception('HxcIR function `${fn.id}` no longer matches its block numbering');
		for (position in 0...fn.blocks.length)
			if (blocks.declaration(position) != fn.blocks[position])
				throw new haxe.Exception('HxcIR function `${fn.id}` no longer matches its block numbering');

		// Pass 1: translate every operand ID to a slot, once.
		final operandStarts:Array<Int> = [];
		final operandValues:Array<Int> = [];
		final blockStarts:Array<Int> = [];
		final terminatorStarts:Array<Int> = [];
		final terminatorValues:Array<Int> = [];
		for (block in fn.blocks) {
			blockStarts.push(instructions.length);
			for (instruction in block.instructions) {
				instructions.push(instruction);
				operandStarts.push(operandValues.length);
				for (id in instructionValueUses(instruction.kind))
					operandValues.push(slotForUse(index, undefinedSlots, undefinedIds, id));
			}
			terminatorStarts.push(terminatorValues.length);
			if (block.terminator != null)
				for (id in terminatorValueUses(block.terminator.kind))
					terminatorValues.push(slotForUse(index, undefinedSlots, undefinedIds, id));
		}
		blockStarts.push(instructions.length);
		operandStarts.push(operandValues.length);
		terminatorStarts.push(terminatorValues.length);
		final slots = index.valueCount + undefinedIds.length;

		// Pass 2: count uses and record the two block-level flags.
		final counts = [for (_ in 0...slots) 0];
		final firstBlock = [for (_ in 0...slots) -1];
		final several = [for (_ in 0...slots) false];
		final terminator = [for (_ in 0...slots) false];
		for (position in 0...fn.blocks.length) {
			final blockSlot = blocks.declarationSlot(position);
			for (k in operandStarts[blockStarts[position]]...operandStarts[blockStarts[position + 1]]) {
				final value = operandValues[k];
				counts[value]++;
				if (firstBlock[value] < 0)
					firstBlock[value] = blockSlot;
				else if (firstBlock[value] != blockSlot)
					several[value] = true;
			}
			for (k in terminatorStarts[position]...terminatorStarts[position + 1]) {
				final value = terminatorValues[k];
				counts[value]++;
				terminator[value] = true;
				if (firstBlock[value] < 0)
					firstBlock[value] = blockSlot;
				else if (firstBlock[value] != blockSlot)
					several[value] = true;
			}
		}

		// Pass 3: lay the uses out by value, in program order.
		final starts:Array<Int> = [0];
		for (value in 0...slots)
			starts.push(starts[value] + counts[value]);
		final cursor = [for (value in 0...slots) starts[value]];
		final sites = [for (_ in 0...starts[slots]) 0];
		for (position in 0...fn.blocks.length) {
			for (instruction in blockStarts[position]...blockStarts[position + 1])
				for (k in operandStarts[instruction]...operandStarts[instruction + 1])
					sites[cursor[operandValues[k]]++] = instruction;
			for (k in terminatorStarts[position]...terminatorStarts[position + 1])
				sites[cursor[terminatorValues[k]]++] = -(position + 1);
		}

		valueCount = slots;
		instructionPositions = instructions.length;
		useStart = starts;
		useInstr = sites;
		operandStart = operandStarts;
		operandValue = operandValues;
		severalBlocks = several;
		terminatorUses = terminator;
		plainRetained = [for (value in 0...slots) several[value] || terminator[value]];
	}

	/** Slot of a value ID: its definition's slot, its extra slot when used but undefined, or `-1`. */
	public function valueSlot(id:String):Int {
		final defined = index.valueSlot(id);
		if (defined >= 0)
			return defined;
		final undefined = undefinedSlots.get(id);
		return undefined == null ? -1 : undefined;
	}

	/**
		Whether uses of the value in `slot` appear in two or more distinct block
		IDs, counting terminators.
	**/
	public inline function usedInSeveralBlocks(slot:Int):Bool
		return severalBlocks[slot];

	/** Whether some terminator uses the value in `slot`. */
	public inline function hasTerminatorUse(slot:Int):Bool
		return terminatorUses[slot];

	/**
		The values whose null checks must stay explicit: a check can be removed
		only while its operand stays inside one block's proof.

		A value is retained when its uses span two or more blocks, or when a
		terminator uses it, which includes edge arguments renamed by a successor
		block. With `predicates`, a saved decision authorizes only the one field
		read it names, so a value is also retained when any instruction other
		than a null check uses it, unless that instruction is the field read
		whose saved value is this one.

		Cleanup actions are outside this query; callers must prove cleanup
		safety separately or keep the checks. The answer grants no lifetime or
		cleanup-order authority. Without predicates it reuses flags computed
		while building; with them it makes one pass over the operand table.
	**/
	public function retainedForNullChecks(?predicates:HxcIRSavedPredicateFlow):HxcIRRetainedValues {
		if (predicates == null)
			return new HxcIRRetainedValues(this, plainRetained);
		final retained = plainRetained.copy();
		for (position in 0...instructions.length) {
			// An instruction with no operands can retain nothing; skip it before
			// any enum match or map lookup.
			if (operandStart[position] == operandStart[position + 1])
				continue;
			final instruction = instructions[position];
			if (instruction.kind.match(IRIONullCheck(_, _)))
				continue;
			final field = predicates.fieldValue(instruction);
			final fieldSlot = field == null ? -1 : valueSlot(field);
			for (k in operandStart[position]...operandStart[position + 1]) {
				final value = operandValue[k];
				if (value != fieldSlot)
					retained[value] = true;
			}
		}
		return new HxcIRRetainedValues(this, retained);
	}

	/** The slot for a used ID, giving an undefined ID the next extra slot. */
	static function slotForUse(index:HxcIRInstructionIndex, undefinedSlots:Map<String, Int>, undefinedIds:Array<String>, id:String):Int {
		final defined = index.valueSlot(id);
		if (defined >= 0)
			return defined;
		final known = undefinedSlots.get(id);
		if (known != null)
			return known;
		final slot = index.valueCount + undefinedIds.length;
		undefinedSlots.set(id, slot);
		undefinedIds.push(id);
		return slot;
	}

	/**
		Every SSA value one instruction consumes, including call receivers and
		failure arguments, in operand order. A value used twice appears twice.
		Cleanup actions are not instructions, so their places are never listed.
	**/
	public static function instructionValueUses(kind:HxcIRInstructionKind):Array<String> {
		return switch kind {
			case IRIOCall(call): call.arguments.concat(dispatchValueUses(call.dispatch)).concat(call.failure == null ? [] : call.failure.arguments);
			case _: nonCallInstructionValueUses(kind);
		};
	}

	/** The receiver or callable value that a virtual, interface, or closure call reads. */
	public static function dispatchValueUses(dispatch:HxcIRCallDispatch):Array<String>
		return switch dispatch {
			case IRCDVirtual(_, receiver) | IRCDInterface(_, _, receiver) | IRCDClosure(receiver): [receiver];
			case IRCDDirect(_) | IRCDNative(_) | IRCDRuntime(_, _) | IRCDIntrinsic(_): [];
		};

	/** Every SSA value consumed by a non-call instruction, including values inside its places. */
	public static function nonCallInstructionValueUses(kind:HxcIRInstructionKind):Array<String> {
		return switch kind {
			case IRIOSequence(_) | IRIOConstant(_) | IRIOFunctionReference(_): [];
			case IRIOLoad(place) | IRIOAddress(place) | IRIOBorrowClassField(place) | IRIODeallocate(place, _) | IRIORetain(place, _) |
				IRIORelease(place, _) | IRIOTrace(place, _) | IRIODeclareUninitialized(place) | IRIODeclareManagedCarrier(place, _) |
				IRIOMoveManagedCarrier(place) | IRIODefaultInitialize(place, _, _) | IRIOZeroInitializeFixedArray(place, _, _) | IRIOBorrowSpan(place) |
				IRIOBindVirtualTable(place, _) | IRIOLifetime(place, _, _, _):
				placeValueUses(place);
			case IRIOStore(place, valueId) | IRIOInitialize(place, valueId, _, _) | IRIOAcquireManagedCarrier(place, valueId, _):
				placeValueUses(place).concat([valueId]);
			case IRIOUnary(_, valueId, _) | IRIOProject(valueId, _) | IRIOMatchTag(valueId, _) | IRIOProjectTag(valueId, _, _, _) | IRIONullCheck(valueId, _):
				[valueId];
			case IRIOConvert(valueId, _, _, _, failure):
				failure == null ? [valueId] : [valueId].concat(failure.arguments);
			case IRIOAllocate(_, _, _, failure):
				failure == null ? [] : failure.arguments.copy();
			case IRIOBinary(_, left, right, _): [left, right];
			case IRIOConstructAggregate(_, fields): fields.map(field -> field.valueId);
			case IRIOZeroAggregate(_): [];
			case IRIOConstructInterface(_, objectValueId, _): [objectValueId];
			case IRIOUpcastInterface(valueId, _, _, _): [valueId];
			case IRIOConstructTag(_, _, payload): payload.copy();
			case IRIOInitializeFixedArray(place, valueIds, _, _): placeValueUses(place).concat(valueIds);
			case IRIOInitializeSpan(place, sourceArray, _, _): placeValueUses(place).concat(placeValueUses(sourceArray));
			case IRIOBoundsCheck(collection, indexValueId, _): placeValueUses(collection).concat([indexValueId]);
			case IRIODynamic(operation): dynamicInstructionValueUses(operation);
			case IRIOAtomic(operation): atomicInstructionValueUses(operation);
			case IRIOException(_): [];
			case IRIOCall(_): [];
		};
	}

	static function atomicInstructionValueUses(operation:HxcIRAtomicInstruction):Array<String> {
		return switch operation {
			case IRALoad(place, _): placeValueUses(place);
			case IRAInitialize(place, valueId) | IRAStore(place, valueId, _) | IRAExchange(place, valueId, _) | IRAFetchAdd(place, valueId, _) |
				IRAFetchSub(place, valueId,
					_) | IRAFetchAnd(place, valueId, _) | IRAFetchOr(place, valueId, _) | IRAFetchXor(place, valueId, _): placeValueUses(place)
					.concat([valueId]);
			case IRACompareExchange(place, expectedValueId, replacementValueId, _, _):
				placeValueUses(place).concat([expectedValueId, replacementValueId]);
		};
	}

	static function dynamicInstructionValueUses(operation:HxcIRDynamicInstruction):Array<String>
		return switch operation {
			case IRDBox(valueId, _): [valueId];
			case IRDBoxNull(_) | IRDBoxTypeToken(_): [];
			case IRDUnbox(valueId, _, failure) | IRDGet(valueId, _, failure): [valueId].concat(failure.arguments);
			case IRDSet(receiverValueId, valueId, _, failure): [receiverValueId, valueId].concat(failure.arguments);
			case IRDCall(callableValueId, arguments, _, failure) | IRDInvoke(callableValueId, arguments, _, failure):
				[callableValueId].concat(arguments).concat(failure.arguments);
			case IRDEqual(leftValueId, rightValueId, _): [leftValueId, rightValueId];
		};

	static function placeValueUses(place:HxcIRPlace):Array<String> {
		return switch place {
			case IRPLocal(_) | IRPGlobal(_): [];
			case IRPDereference(valueId): [valueId];
			case IRPField(base, _): placeValueUses(base);
			case IRPIndex(base, indexValueId): placeValueUses(base).concat([indexValueId]);
		};
	}

	/**
		Every SSA value one terminator consumes: its condition, switched value,
		returned or thrown value, and every edge argument, in written order.
		Edge cleanup is not listed.
	**/
	public static function terminatorValueUses(kind:HxcIRTerminatorKind):Array<String> {
		function edgeUses(edge:HxcIRBlockEdge):Array<String>
			return edge.arguments.copy();
		return switch kind {
			case IRTJump(edge): edgeUses(edge);
			case IRTBranch(condition, whenTrue, whenFalse): [condition].concat(edgeUses(whenTrue)).concat(edgeUses(whenFalse));
			case IRTSwitch(valueId, cases, defaultEdge):
				final result = [valueId];
				for (item in cases)
					for (argument in edgeUses(item.edge))
						result.push(argument);
				result.concat(edgeUses(defaultEdge));
			case IRTTagSwitch(valueId, cases, defaultEdge):
				final result = [valueId];
				for (item in cases)
					for (argument in edgeUses(item.edge))
						result.push(argument);
				defaultEdge == null ? result : result.concat(edgeUses(defaultEdge));
			case IRTReturn(valueId, _): valueId == null ? [] : [valueId];
			case IRTThrow(valueId, edge): [valueId].concat(edge.arguments);
			case IRTUnreachable: [];
		};
	}
}

/**
	The answer of `HxcIRUseDef.retainedForNullChecks`: one flag per value slot.

	A small class rather than a `Map<String, Bool>`, so building the answer
	costs one `Bool` array and a lookup costs one string-to-slot translation.
	Only `HxcIRUseDef` constructs it (`@:allow`), because the flags are
	meaningful only with that use-def's slot numbering.
**/
class HxcIRRetainedValues {
	final useDef:HxcIRUseDef;
	final flags:Array<Bool>;

	@:allow(reflaxe.c.ir.HxcIRUseDef)
	function new(useDef:HxcIRUseDef, flags:Array<Bool>) {
		this.useDef = useDef;
		this.flags = flags;
	}

	/** Whether the null checks of `valueId` must stay explicit. An ID with no slot has no fact. */
	public function contains(valueId:String):Bool {
		final slot = useDef.valueSlot(valueId);
		return slot >= 0 && flags[slot];
	}
}
