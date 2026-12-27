package reflaxe.c.ir;

import reflaxe.c.ir.HxcIR;
import reflaxe.c.ir.HxcIRTraversal.instructionFailureEdge;

/** Why one function might let the garbage collector run, and where. */
typedef HxcIRCollectionObstacle = {
	final reason:String;
	final source:HxcSourceSpan;
}

/** What one operation means for the question "can the collector run here?". */
private enum CollectionEffect {
	/** The operation is known never to start a collection. */
	Never;

	/** As safe as the named function in the same program. */
	SameAs(functionId:String);

	/** The operation starts a collection, or nothing proves that it does not. */
	Possible(reason:String);
}

/**
	Decide which HxcIR operations can let the garbage collector run.

	A generated function registers its managed references with the collector in a
	*root frame*, so that a collection during the call keeps them alive. A
	function during which no collection can happen gains nothing from that work.
	This module owns the rule that recognizes such a function; it is then called
	*collection-free*.

	## When a collection can happen

	The runtime collects only inside `hxc_gc_allocate`, `hxc_gc_collect`, and
	`hxc_gc_safepoint`. Generated C calls only the first, for a managed class,
	Array, typed map, `Dynamic` wrapper, or a node of a recursive enum that holds
	managed values. So a function is collection-free when
	none of its own operations does that and every function it calls is
	collection-free too.

	Leaving out the frame does not shorten any lifetime. The caller still owns the
	arguments, and its frame protects them from a collection after the call.

	## A closed rule

	An operation is safe only when this module lists it. Virtual, interface,
	closure, and native calls count as possible collections because this module
	does not look up which code they reach. So do `Array.sort`, which runs a Haxe
	comparator, every `Dynamic` operation, and everything that throws or catches.
	A new operation or runtime feature is therefore unsafe until someone reviews
	it and adds it here.

	The same rule answers a second question for functions that can collect:
	`resultsAfterLastCollection` finds the values that no collection can follow.

	## Two users, one rule

	`HxcIRManagedRootPlanner` finds the collection-free functions and records the
	result on each function. `HxcIRValidator` does not trust that record: it calls
	`obstacle` again for every marked function and accepts a direct call only when
	the target is marked as well. That local check also covers recursion. A
	collection needs a finite chain of calls that ends at an allocating
	operation, and no marked function contains a step that could start or
	continue such a chain.

	The rule depends on a collector that stops only at explicit points. A
	collector that suspends threads at any instruction, or runs beside them,
	would invalidate it (docs/gc-runtime.md).
**/
class HxcIRCollectionEffects {
	/**
		Runtime features whose operations never reach the collector.

		`HxcIRGolden` checks that none of them depends on the `gc` feature. Two
		exceptions are handled in `runtimeCall`: a feature here can still create a
		managed result, and `sort` calls back into Haxe.
	**/
	public static final COLLECTOR_FREE_FEATURES:haxe.ds.ReadOnlyArray<String> = [
		"alloc",
		"array",
		"array-join",
		"bytes",
		"bytes-string",
		"date-time",
		"int-map",
		"io",
		"iterator",
		"status",
		"string",
		"string-float",
		"string-literal",
		"string-lower-case",
		"string-map",
		"string-scalar",
		"string-split"
	];

	/** Array operations that return a managed element which already exists. */
	static final EXISTING_ELEMENT_OPERATIONS = ["get-checked", "pop", "shift"];

	final paths:HxcIRManagedRootPaths;

	/** `paths` must describe the program whose functions are asked about. */
	public function new(paths:HxcIRManagedRootPaths) {
		this.paths = paths;
	}

	/**
		The first place where `fn` might let a collection run, or `null` when it
		is collection-free.

		`isCollectionFree` answers for the functions that `fn` calls directly. It
		must answer `false` for an unknown ID.
	**/
	public function obstacle(fn:HxcIRFunction, isCollectionFree:String->Bool):Null<HxcIRCollectionObstacle> {
		var found:Null<HxcIRCollectionObstacle> = null;
		scan(fn, (target, source) -> {
			if (isCollectionFree(target))
				return true;
			found = {reason: 'calls `$target`, which is not collection-free', source: source};
			return false;
		}, (reason, source) -> found = {reason: reason, source: source});
		return found;
	}

	/**
		The instruction results that no collection inside `fn` can follow.

		A root exists to survive a collection, so a value defined after the last
		one gains nothing from it:

		```
		final a = new Node();     // rooted: the next line may collect
		final b = new Node();     // last possible collection
		final c = a.next;         // not rooted
		return c == null ? b : c; // neither is b: it exists only after its own allocation
		```

		"After" means on every route: a result inside a loop that also allocates
		is never in the answer, because the next turn collects. This asks only
		whether a collection can still happen, not whether the value is still
		used. It therefore needs no proof about Strings, field addresses, or spans
		that borrow from the object.

		The answer is empty when something other than one instruction can collect:
		exception handling, cleanup that is not known to be safe, or a block graph
		that names an unknown or repeated block. Function parameters are never in
		it, because they exist before every instruction. `isCollectionFree` is the
		same question as for `obstacle`.
	**/
	public function resultsAfterLastCollection(fn:HxcIRFunction, graph:HxcIRBlockGraph, isCollectionFree:String->Bool):Map<String, Bool> {
		final late:Map<String, Bool> = [];
		if (functionWideObstacle(fn) != null || graph.hasUnknownTarget() || graph.index.blockCount != fn.blocks.length)
			return late;
		// Per block slot: the position of its last possible collection, or -1.
		final lastCollection:Array<Int> = [];
		// Whether a collection can happen from the start of the block onward.
		final canCollect:Array<Bool> = [];
		for (slot in 0...graph.index.blockCount) {
			final last = lastCollectionIn(graph.index.block(slot), isCollectionFree);
			lastCollection.push(last);
			canCollect.push(last >= 0);
		}
		// Carry the answer back along the edges until no block changes.
		var changed = true;
		while (changed) {
			changed = false;
			var slot = canCollect.length - 1;
			while (slot >= 0) {
				if (!canCollect[slot] && successorCanCollect(graph, slot, canCollect)) {
					canCollect[slot] = true;
					changed = true;
				}
				slot--;
			}
		}
		for (slot in 0...canCollect.length)
			if (!successorCanCollect(graph, slot, canCollect)) {
				final instructions = graph.index.block(slot).instructions;
				// The collecting instruction itself counts: its result is
				// published only after the operation has finished.
				for (position in (lastCollection[slot] < 0 ? 0 : lastCollection[slot])...instructions.length) {
					final result = instructions[position].result;
					if (result != null)
						late.set(result.id, true);
				}
			}
		return late;
	}

	/** The position of the last possible collection in a block, its instruction count when the end collects, or `-1`. */
	function lastCollectionIn(block:HxcIRBlock, isCollectionFree:String->Bool):Int {
		var position = block.instructions.length;
		if (terminatorObstacle(block) != null)
			return position;
		while (--position >= 0) {
			final collects = switch effectOf(block.instructions[position]) {
				case Never: false;
				case SameAs(target): !isCollectionFree(target);
				case Possible(_): true;
			};
			if (collects)
				return position;
		}
		return -1;
	}

	static function successorCanCollect(graph:HxcIRBlockGraph, slot:Int, canCollect:Array<Bool>):Bool {
		for (successor in graph.successorsOf(slot))
			if (canCollect[successor])
				return true;
		return false;
	}

	/**
		The functions that `fn` calls directly, or `null` when an operation of its
		own might collect whatever those functions do.
	**/
	public function directCallees(fn:HxcIRFunction):Null<Array<String>> {
		final callees:Array<String> = [];
		var collects = false;
		scan(fn, (target, _) -> {
			if (callees.indexOf(target) < 0)
				callees.push(target);
			return true;
		}, (_, _) -> collects = true);
		return collects ? null : callees;
	}

	/**
		Visit the operations of `fn` in order. `onCall` receives each direct call
		and returns whether to continue; `onPossible` receives the first possible
		collection, which also ends the visit.
	**/
	function scan(fn:HxcIRFunction, onCall:(target:String, source:HxcSourceSpan) -> Bool, onPossible:(reason:String, source:HxcSourceSpan) -> Void):Void {
		final functionWide = functionWideObstacle(fn);
		if (functionWide != null) {
			onPossible(functionWide.reason, functionWide.source);
			return;
		}
		for (block in fn.blocks) {
			for (instruction in block.instructions)
				switch effectOf(instruction) {
					case Never:
					case SameAs(target):
						if (!onCall(target, instruction.source))
							return;
					case Possible(reason):
						onPossible("instruction `" + instruction.id + "` " + reason, instruction.source);
						return;
				}
			final atEnd = terminatorObstacle(block);
			if (atEnd != null) {
				onPossible(atEnd.reason, atEnd.source);
				return;
			}
		}
	}

	/** A possible collection that no single instruction explains: exception handling or unsafe cleanup. */
	static function functionWideObstacle(fn:HxcIRFunction):Null<HxcIRCollectionObstacle> {
		if (fn.exceptionStrategy == IRESContainedRuntime
			|| (fn.exceptionRegions != null && fn.exceptionRegions.length > 0)
			|| (fn.exceptionCleanups != null && fn.exceptionCleanups.length > 0))
			return {reason: "catches or unwinds exceptions", source: fn.source};
		for (region in fn.cleanupRegions)
			for (action in region.actions) {
				final safe = switch action.kind {
					case IRCADestroy(_, _, _): true;
					case IRCARelease(_, implementation) | IRCADeallocate(_, implementation): isCollectorFree(implementation);
					case IRCAFinally(_): false;
				};
				if (!safe)
					return {reason: "cleanup `" + action.id + "` is not known to be collection-free", source: action.source};
			}
		return null;
	}

	/** Why the end of a block might collect, or `null`. */
	static function terminatorObstacle(block:HxcIRBlock):Null<HxcIRCollectionObstacle> {
		final terminator = block.terminator;
		if (terminator == null)
			return {reason: "block `" + block.id + "` has no terminator", source: block.source};
		return switch terminator.kind {
			case IRTThrow(_, _): {reason: "block `" + block.id + "` throws", source: terminator.source};
			case IRTJump(_) | IRTBranch(_, _, _) | IRTSwitch(_, _, _) | IRTTagSwitch(_, _, _) | IRTReturn(_, _) | IRTUnreachable: null;
		};
	}

	/** Classify one instruction. The switch has no default, so a new kind needs a decision here. */
	function effectOf(instruction:HxcIRInstruction):CollectionEffect {
		final failure = instructionFailureEdge(instruction.kind);
		if (failure != null && failure.target == IRFTUnwind)
			return Possible("can throw");
		return switch instruction.kind {
			case IRIOConstant(_) | IRIOFunctionReference(_) | IRIOLoad(_) | IRIOStore(_, _) | IRIOAddress(_) | IRIOBorrowClassField(_) | IRIOAtomic(_) |
				IRIOConstructAggregate(_, _) | IRIOZeroAggregate(_) | IRIOConstructInterface(_, _, _) | IRIOUpcastInterface(_, _, _, _) | IRIOProject(_, _) |
				IRIOConstructTag(_, _, _) | IRIOMatchTag(_, _) | IRIOProjectTag(_, _, _, _) | IRIODeclareUninitialized(_) |
				IRIOAcquireManagedCarrier(_, _, IRMCAMoveFresh) | IRIOMoveManagedCarrier(_) | IRIODefaultInitialize(_, _, _) | IRIOInitialize(_, _, _, _) |
				IRIOInitializeFixedArray(_, _, _, _) | IRIOZeroInitializeFixedArray(_, _, _) | IRIOInitializeSpan(_, _, _, _) | IRIOBorrowSpan(_) |
				IRIOBindVirtualTable(_, _) | IRIOBoundsCheck(_, _, _) | IRIONullCheck(_, _) | IRIOLifetime(_, _, _, _):
				Never;
			case IRIOUnary(_, _, implementation) | IRIOBinary(_, _, _, implementation) | IRIOConvert(_, _, _, implementation, _) |
				IRIORetain(_, implementation) | IRIORelease(_, implementation) | IRIODeallocate(_, implementation) |
				IRIODeclareManagedCarrier(_, implementation) | IRIOAcquireManagedCarrier(_, _, IRMCARetainBorrowed(implementation)):
				isCollectorFree(implementation) ? Never : Possible("uses a runtime feature that is not known to be collection-free");
			case IRIOSequence(_):
				Possible("is an opaque sequence point");
			case IRIOAllocate(_, _, implementation, _):
				implementation == IRIStatic ? Never : Possible("allocates through the runtime");
			case IRIOTrace(_, _):
				Possible("takes part in a collection");
			case IRIODynamic(_):
				Possible("is a Dynamic operation");
			case IRIOException(_):
				Possible("is an exception operation");
			case IRIOCall(call):
				switch call.dispatch {
					case IRCDDirect(functionId): SameAs(functionId);
					case IRCDRuntime(featureId, operationId): runtimeCall(featureId, operationId, call.returnType);
					case IRCDVirtual(_, _) | IRCDInterface(_, _, _) | IRCDClosure(_): Possible("calls a target chosen at run time");
					case IRCDNative(symbol): Possible('calls native `$symbol`');
					case IRCDIntrinsic(intrinsicId): Possible('calls intrinsic `$intrinsicId`');
				}
		};
	}

	/**
		A listed feature is safe unless the operation creates a managed object. A
		managed result reveals that: `Array.copy` of a managed Array allocates its
		result, while reading an element returns an object that already exists.
	**/
	function runtimeCall(featureId:String, operationId:String, returnType:HxcIRTypeRef):CollectionEffect {
		if (COLLECTOR_FREE_FEATURES.indexOf(featureId) < 0)
			return Possible('calls runtime feature `$featureId`, which is not known to be collection-free');
		if (featureId == "array" && operationId == "sort")
			return Possible("calls a Haxe comparator");
		final returnsExistingElement = featureId == "array" && EXISTING_ELEMENT_OPERATIONS.indexOf(operationId) >= 0;
		if (!returnsExistingElement && paths.collect(returnType).length > 0)
			return Possible('may allocate the managed result of `$featureId.$operationId`');
		return Never;
	}

	/** Static C and compiler-written helpers never allocate managed objects; runtime features must be listed. */
	static function isCollectorFree(implementation:HxcIRImplementation):Bool
		return switch implementation {
			case IRIStatic | IRIProgramLocal(_): true;
			case IRIRuntime(featureId): COLLECTOR_FREE_FEATURES.indexOf(featureId) >= 0;
		};
}
