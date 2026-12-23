package reflaxe.c.lowering;

#if (macro || reflaxe_runtime)
import reflaxe.c.ir.HxcIR;
import reflaxe.c.ir.HxcIRBlockGraph;

/**
	Finds the local variables whose last value a throw could lose.

	A `try` with a runtime handler uses the C functions `setjmp` and `longjmp`. A
	throw in a called function jumps back to the `setjmp` in this function. The C
	standard then gives no promise about an ordinary local that changed after that
	`setjmp`: the compiler may have kept the new value only in a register, and the
	jump restores the old register. In practice the local goes back to an older
	value. For a reference-counted value that can be a pointer to freed memory.

	Generated C therefore keeps a `volatile` copy of each such local, called its
	kept copy. Every write to the local also writes the copy, and the handler
	starts by reading the copy back. C does keep the last value of a `volatile`
	object across the jump.

	A local needs a copy when it is declared before a `try` and written inside
	it.

	A copy cannot work for a local whose address is used, such as a class object
	on the stack: other code can change it through that address, and an older copy
	would then undo the change. A fixed array has the same problem. Such a local
	is pinned instead: after its declaration, generated C writes its address to a
	`volatile` pointer. The C compiler must then assume that any later call can
	read the local, so it keeps the last value in memory before each call and
	reads it again in the handler. This is how C compilers work and tests check
	it, but it is not a promise of the C standard, unlike the kept copy.

	Every other local that is declared before a `try` is pinned too, also one with
	a kept copy. The handler gets the correct value without this pin. But GCC
	cannot always see that, and it warns with `-Wclobbered` when it keeps such a
	local in a register across `setjmp`. A pinned local stays in memory, so there
	is no register to warn about. The cost is that these locals cannot live in
	registers. Functions without a runtime `try` have no pinned local.

	The alternative is to make the local itself `volatile`. Then each runtime call
	that takes its address would have to remove that qualifier, and C gives no
	meaning to such an access.

	The plan reads one finished HxcIR function and stores no compiler state.
**/
class CBodyThrowStatePlan {
	/** Locals with a kept copy, in the order of the function's local list. */
	public final keptLocalIds:Array<String> = [];

	/** True when the function needs the `volatile` pointer that pins locals. */
	public var pinsAddresses(default, null):Bool = false;

	/** Key of the kept copy of one local among the function's local names. */
	public static function keptNameKey(localId:String):String
		return "kept-copy:" + localId;

	/** Key of the pinning pointer among the function's local names. */
	public static inline final PIN_NAME_KEY:String = "kept-address";

	final pinnedLocalByInstruction:Map<String, String> = [];
	final writtenLocalByInstruction:Map<String, String> = [];
	final keptLocalsByRegion:Map<String, Array<String>> = [];

	/** Analyze one function. A function without a runtime `try` costs one check. */
	public function new(fn:HxcIRFunction) {
		final regions = fn.exceptionRegions;
		if (regions == null || regions.length == 0)
			return;

		final addressed:Map<String, Bool> = [];
		for (block in fn.blocks)
			for (instruction in block.instructions)
				switch instruction.kind {
					case IRIOAddress(place) | IRIOBorrowClassField(place) | IRIOInitializeSpan(_, place, _, _) | IRIOBorrowSpan(place):
						final localId = rootLocal(place);
						if (localId != null)
							addressed.set(localId, true);
					case _:
				}

		for (local in fn.locals)
			switch local.type {
				case IRTFixedArray(_, _, _):
					addressed.set(local.id, true);
				case _:
			}

		final kept:Map<String, Bool> = [];
		final graph = HxcIRBlockGraph.of(fn);
		for (region in regions) {
			final written = writtenInsideOnly(graph, region.id);
			pinEarlierLocals(graph, region.id);
			final regionLocals:Array<String> = [];
			for (local in fn.locals)
				if (written.exists(local.id) && !addressed.exists(local.id)) {
					regionLocals.push(local.id);
					kept.set(local.id, true);
				}
			keptLocalsByRegion.set(region.id, regionLocals);
		}
		for (local in fn.locals)
			if (kept.exists(local.id))
				keptLocalIds.push(local.id);
		for (block in fn.blocks)
			for (instruction in block.instructions) {
				final written = writtenLocal(instruction.kind);
				// A carrier declaration makes the local empty again. Its copy must
				// follow, or a later loop turn could restore a released value.
				final localId = written != null ? written : emptiedLocal(instruction.kind);
				if (localId != null && kept.exists(localId))
					writtenLocalByInstruction.set(instruction.id, localId);
			}
	}

	/** The local whose kept copy must follow this instruction, or `null`. */
	public function localWrittenBy(instructionId:String):Null<String>
		return writtenLocalByInstruction.get(instructionId);

	/** The local whose address must be pinned after this instruction, or `null`. */
	public function localPinnedBy(instructionId:String):Null<String>
		return pinnedLocalByInstruction.get(instructionId);

	/** The locals that the handler of one region must read back first. */
	public function restoredBy(regionId:String):Array<String> {
		final locals = keptLocalsByRegion.get(regionId);
		return locals == null ? [] : locals;
	}

	/**
		Pin each local that is declared before one `try`.

		The walk goes backward from the block with the region's `setjmp`. A local
		declared later cannot be changed by this `try`, so it stays unpinned and the
		C compiler can still keep it in registers.
	**/
	function pinEarlierLocals(graph:HxcIRBlockGraph, regionId:String):Void {
		final index = graph.index;
		final seen = [for (_ in 0...index.blockCount) false];
		final pending:Array<Int> = [];
		for (slot in 0...index.blockCount)
			for (instruction in index.block(slot).instructions)
				switch instruction.kind {
					case IRIOException(IREFrameSetJmp(id)) if (id == regionId):
						seen[slot] = true;
						pending.push(slot);
					case _:
				}
		while (pending.length > 0) {
			final slot = pending.pop();
			if (slot == null)
				break;
			for (instruction in index.block(slot).instructions) {
				final declared = declaredLocal(instruction.kind);
				if (declared != null) {
					pinnedLocalByInstruction.set(instruction.id, declared);
					pinsAddresses = true;
				}
			}
			for (predecessor in graph.predecessorsOf(slot))
				if (!seen[predecessor]) {
					seen[predecessor] = true;
					pending.push(predecessor);
				}
		}
	}

	/**
		Collect the outer locals that one `try` body writes.

		The walk starts after the region's `setjmp` and stops on each path where the
		region's frame ends. A local that is declared on the way belongs to the body,
		and the handler cannot name it.
	**/
	static function writtenInsideOnly(graph:HxcIRBlockGraph, regionId:String):Map<String, Bool> {
		final written:Map<String, Bool> = [];
		final declared:Map<String, Bool> = [];
		final index = graph.index;
		final seen = [for (_ in 0...index.blockCount) false];
		final pending:Array<Int> = [];

		function enter(blockId:String):Void {
			final slot = index.blockSlot(blockId);
			if (slot >= 0 && !seen[slot]) {
				seen[slot] = true;
				pending.push(slot);
			}
		}

		for (slot in 0...index.blockCount) {
			final block = index.block(slot);
			for (instruction in block.instructions)
				switch instruction.kind {
					case IRIOException(IREFrameSetJmp(id)) if (id == regionId):
						final terminator = block.terminator;
						if (terminator != null)
							switch terminator.kind {
								case IRTBranch(_, whenTrue, _): enter(whenTrue.targetBlockId);
								case _:
							}
					case _:
				}
		}
		while (pending.length > 0) {
			final slot = pending.pop();
			if (slot == null)
				break;
			var ended = false;
			for (instruction in index.block(slot).instructions) {
				switch instruction.kind {
					case IRIOException(IREFramePop(id)) if (id == regionId):
						ended = true;
					case kind:
						final declaredId = declaredLocal(kind);
						if (declaredId != null)
							declared.set(declaredId, true);
						final writtenId = writtenLocal(kind);
						if (writtenId != null)
							written.set(writtenId, true);
				}
				if (ended)
					break;
			}
			if (!ended)
				for (successor in graph.successorsOf(slot))
					enter(index.blockId(successor));
		}
		for (localId in declared.keys())
			written.remove(localId);
		return written;
	}

	/** The local that starts to exist with this instruction, or `null`. */
	static function declaredLocal(kind:HxcIRInstructionKind):Null<String>
		return switch kind {
			case IRIOInitialize(IRPLocal(localId), _, _, _) | IRIODefaultInitialize(IRPLocal(localId), _, _) |
				IRIOInitializeFixedArray(IRPLocal(localId), _, _, _) | IRIOZeroInitializeFixedArray(IRPLocal(localId), _, _) |
				IRIOInitializeSpan(IRPLocal(localId), _, _, _): localId;
			case _: emptiedLocal(kind);
		};

	/** The local that a bare declaration sets to its empty value, or `null`. */
	static function emptiedLocal(kind:HxcIRInstructionKind):Null<String>
		return switch kind {
			case IRIODeclareUninitialized(IRPLocal(localId)) | IRIODeclareManagedCarrier(IRPLocal(localId), _): localId;
			case _: null;
		};

	/** The local that receives a new value from this instruction, or `null`. */
	static function writtenLocal(kind:HxcIRInstructionKind):Null<String>
		return switch kind {
			case IRIOStore(place, _) | IRIOAcquireManagedCarrier(place, _, _) | IRIOInitialize(place, _, _, _) | IRIODefaultInitialize(place, _, _) |
				IRIOBindVirtualTable(place, _): rootLocal(place);
			case _: null;
		};

	/** The local that stores this place directly, without a pointer in between. */
	static function rootLocal(place:HxcIRPlace):Null<String>
		return switch place {
			case IRPLocal(localId): localId;
			case IRPField(base, _) | IRPIndex(base, _): rootLocal(base);
			case IRPGlobal(_) | IRPDereference(_): null;
		};
}
#end
