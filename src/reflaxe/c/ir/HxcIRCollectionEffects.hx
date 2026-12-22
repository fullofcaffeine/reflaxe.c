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
		if (fn.exceptionStrategy == IRESContainedRuntime
			|| (fn.exceptionRegions != null && fn.exceptionRegions.length > 0)
			|| (fn.exceptionCleanups != null && fn.exceptionCleanups.length > 0)) {
			onPossible("catches or unwinds exceptions", fn.source);
			return;
		}
		for (region in fn.cleanupRegions)
			for (action in region.actions) {
				final safe = switch action.kind {
					case IRCADestroy(_, _, _): true;
					case IRCARelease(_, implementation) | IRCADeallocate(_, implementation): isCollectorFree(implementation);
					case IRCAFinally(_): false;
				};
				if (!safe) {
					onPossible('cleanup `${action.id}` is not known to be collection-free', action.source);
					return;
				}
			}
		for (block in fn.blocks) {
			for (instruction in block.instructions)
				switch effectOf(instruction) {
					case Never:
					case SameAs(target):
						if (!onCall(target, instruction.source))
							return;
					case Possible(reason):
						onPossible('instruction `${instruction.id}` $reason', instruction.source);
						return;
				}
			final terminator = block.terminator;
			if (terminator == null) {
				onPossible('block `${block.id}` has no terminator', block.source);
				return;
			}
			switch terminator.kind {
				case IRTThrow(_, _):
					onPossible('block `${block.id}` throws', terminator.source);
					return;
				case IRTJump(_) | IRTBranch(_, _, _) | IRTSwitch(_, _, _) | IRTTagSwitch(_, _, _) | IRTReturn(_, _) | IRTUnreachable:
			}
		}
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
