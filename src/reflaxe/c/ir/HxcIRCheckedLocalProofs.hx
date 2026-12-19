package reflaxe.c.ir;

import reflaxe.c.ir.HxcIR;
import reflaxe.c.ir.HxcIRTraversal.instructionFailureEdge;

/**
	Proves later reloads of an unchanged local non-null after one retained null
	check (haxe_c-rl9u.3).

	Haxe class references are nullable, so the body builder checks a reference
	before every field read. For a local that a function reads several times,

	```haxe
	var selected = value;          // nullable
	final first = selected.left;   // load, null check, field read
	final extra = unrelated(1);
	final second = selected.right; // load, null check, field read
	```

	each read loads the local again and gets a new HxcIR value, so the older
	value-ID coalescing cannot see that the second check repeats the first. This
	owner adds one narrow fact: once a check succeeds on a value loaded from a
	local, every later load of that same local in the same block is non-null,
	until something could change the local's contents.

	What ends the fact:
	- a store, initialization, default initialization, or declaration of the
	  local itself, which can change its contents;
	- an exception operation, such as an inline cleanup run;
	- an instruction with a failure edge (from the shared
	  `instructionFailureEdge`). The failure path leaves the block and nothing
	  on the success path can change a qualifying local, so this is defensive;
	- the end of the block: facts never cross an edge, so each block rebuilds
	  its own.

	An ordinary call cannot replace the local, because only an exposed address
	could reach it from elsewhere. Exposure is decided once per function by the
	shared `HxcIRLocalExposure` scan: a local qualifies only if it is an
	automatic nullable pointer whose every use in the whole function
	(instructions, cleanup actions, exception cleanups, and nested places) is a
	direct load, store, initialization, default initialization, declaration, or
	destroy cleanup of the local itself. Taking its address, using it inside
	another place, or a lifetime change disqualifies only that local. A
	duplicate local, value, block, or instruction ID, or a `setjmp` frame, turns
	the analysis off for the whole function, so every check stays.

	The facts are transient: they name exact SSA values, are offered only to
	consumers that do not write the validator's older per-local keys (see
	`forUse`), and never enter dominance summaries. The validator and
	`CBodyNullCheckCoalescing` both replay the same tracker, so the validator
	re-derives every removal instead of trusting the optimizer.
**/
class HxcIRCheckedLocalProofs {
	final eligible:Map<String, Bool> = [];

	/**
		Whether any local qualifies. Most functions have no automatic nullable
		pointer local, so consumers can skip the per-block replay entirely.
	**/
	public var active(get, never):Bool;

	function get_active():Bool
		return eligible.keys().hasNext();

	/**
		Decide which locals qualify. Pure: reads the function, retains no
		instruction.

		The direct-use scan and the identity flags come from the shared
		per-function `exposure`. This analysis's own rule, applied on top, is:
		an automatic nullable pointer that is used only directly, in a function
		with no duplicate ID and no `setjmp` frame. Unlike the saved-predicate
		and owned-child flows, a `finally` cleanup does not turn it off: its
		facts never leave the block that proves them.
	**/
	public function new(exposure:HxcIRLocalExposure) {
		final fn = exposure.fn;
		// Cheap first filter: without a candidate local, skip the whole-function walk.
		var hasCandidate = false;
		for (local in fn.locals)
			if (isCandidate(local)) {
				hasCandidate = true;
				break;
			}
		if (!hasCandidate)
			return;
		exposure.requireCurrent();
		if (exposure.hasDuplicateId() || exposure.identity().hasSetJmp)
			return;
		for (local in fn.locals)
			if (isCandidate(local) && exposure.usedOnlyDirectly(local.id))
				eligible.set(local.id, true);
	}

	/** This analysis's eligibility: an automatic nullable pointer of any pointee. */
	static function isCandidate(local:HxcIRLocal):Bool
		return local.storage == IRLSAutomatic && local.type.match(IRTPointer(_, true));

	/** A fresh tracker for one block; facts from other blocks never enter it. */
	public function forBlock():HxcIRCheckedLocalTracker
		return new HxcIRCheckedLocalTracker(eligible);
}

/**
	Replays one block's instructions in order and records which loaded values a
	retained check has proven non-null.

	A class because it owns mutable per-block state that the validator and the
	coalescer advance one instruction at a time; neither consumer keeps it after
	the block.
**/
class HxcIRCheckedLocalTracker {
	final eligible:Map<String, Bool>;

	/** Value loaded from a qualifying local since that local last changed -> the local. */
	final loadedFrom:Map<String, String> = [];

	/** The same loads grouped by local, so ending one local's contents costs only its own loads. */
	final loadsByLocal:Map<String, Array<String>> = [];

	/** Local proven non-null in its current contents -> the policy of the check that proved it. */
	final checked:Map<String, HxcIRNullCheckPolicy> = [];

	/** Loaded values proven non-null by an earlier check of the same unchanged local. */
	final proven:Map<String, Bool> = [];

	public function new(eligible:Map<String, Bool>) {
		this.eligible = eligible;
	}

	/** Whether `valueId` is a reload that an earlier retained check proves non-null. */
	public function proves(valueId:String):Bool
		return proven.exists(valueId);

	/**
		The policy of the check that proved `valueId`'s local, or `null`. A
		coalescer removes a later check only when its policy matches, so the
		validator still sees every distinct policy.
	**/
	public function provingPolicy(valueId:String):Null<HxcIRNullCheckPolicy> {
		if (!proven.exists(valueId))
			return null;
		final localId = loadedFrom.get(valueId);
		return localId == null ? null : checked.get(localId);
	}

	/**
		The null proofs to use while validating `instruction`.

		A local load, store, or initialization, and a null check, receive `base`
		itself and never a derived fact: they feed the validator's older
		per-local keys, which these transient facts must not reach. Every other
		instruction sees `base` plus the proven reloads it actually consumes, as
		a copy; an instruction that consumes none gets `base` itself, so the
		common case copies nothing. A proven reload also counts as checked for a
		nullable unwrap, which therefore must not carry its own failure edge.
	**/
	public function forUse(instruction:HxcIRInstruction, base:Map<String, Bool>):Map<String, Bool> {
		if (!proven.keys().hasNext())
			return base;
		switch instruction.kind {
			case IRIOLoad(IRPLocal(_)) | IRIOStore(IRPLocal(_), _) | IRIOInitialize(IRPLocal(_), _, _, _) | IRIONullCheck(_, _):
				return base;
			case _:
		}
		var union:Null<Map<String, Bool>> = null;
		for (valueId in HxcIRValidator.instructionValueUses(instruction.kind))
			if (proven.exists(valueId) && !base.exists(valueId)) {
				if (union == null)
					union = base.copy();
				union.set(valueId, true);
			}
		return union == null ? base : union;
	}

	/** Advance past `instruction`, which the consumer has already accepted or kept. */
	public function observe(instruction:HxcIRInstruction):Void {
		switch instruction.kind {
			case IRIOLoad(IRPLocal(localId)) if (instruction.result != null && eligible.exists(localId)):
				loadedFrom.set(instruction.result.id, localId);
				final loads = loadsByLocal.get(localId);
				if (loads == null)
					loadsByLocal.set(localId, [instruction.result.id]);
				else
					loads.push(instruction.result.id);
				if (checked.exists(localId))
					proven.set(instruction.result.id, true);
			case IRIONullCheck(valueId, policy):
				final localId = loadedFrom.get(valueId);
				if (localId != null && !checked.exists(localId))
					checked.set(localId, policy);
			case IRIOStore(IRPLocal(localId), _) | IRIOInitialize(IRPLocal(localId), _, _, _) | IRIODefaultInitialize(IRPLocal(localId), _, _) |
				IRIODeclareUninitialized(IRPLocal(localId)) | IRIOLifetime(IRPLocal(localId), _, _, _):
				forget(localId);
			case IRIOException(_):
				forgetAll();
			case _:
				if (instructionFailureEdge(instruction.kind) != null)
					forgetAll();
		}
	}

	/** End the current contents of one local; values already proven stay proven, since SSA values never change. */
	function forget(localId:String):Void {
		checked.remove(localId);
		final loads = loadsByLocal.get(localId);
		if (loads == null)
			return;
		for (valueId in loads)
			loadedFrom.remove(valueId);
		loadsByLocal.remove(localId);
	}

	function forgetAll():Void {
		checked.clear();
		loadedFrom.clear();
		loadsByLocal.clear();
	}
}
