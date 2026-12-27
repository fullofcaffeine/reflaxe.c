package reflaxe.c.ir;

import reflaxe.c.ir.HxcIR;
import reflaxe.c.ir.HxcIRControlFlowAnalysis.HxcIRControlFlowFacts;
import reflaxe.c.ir.HxcIRDataflow.HxcIRFlowSchedule;
import reflaxe.c.ir.HxcIRDataflow.HxcIRForwardProblem;
import reflaxe.c.ir.HxcIRDataflow.solveForward;

/**
	Recover the meaning of a saved Boolean before a nullable class field read.
	For example, if `visible = item != null && item.enabled()`, every path
	that sets `visible` to true had a present item. Replacing the item invalidates
	that implication. A call can change the item itself, but can only replace the
	local pointer if the program exposes its storage.

	The analysis follows forward jump and branch edges. All incoming edges must
	agree before a fact survives a join. Each Boolean carries at most one implied
	pointer, which bounds the size of the proof even for nested conditions.

	The block loop is the shared `IRFSAcyclicCut` schedule of `HxcIRDataflow`:
	one pass in reverse postorder. A loop's back edge, or an edge from a block
	that published nothing, leaves its target with no facts, so a loop header
	never inherits a saved decision from its own body. The rules this analysis
	adds to that schedule are listed on `PredicateProblem` below.
**/
class HxcIRSavedPredicateFlow {
	final fields:Map<String, String> = [];

	/**
		Compute facts from ordinary instructions; neither consumer supplies
		proof annotations.

		Exposure, failure edges, and identity come from the shared per-function
		`exposure`, which must be built on `graph.graph`: the schedule walks
		that graph, and the block facts use its slots. This analysis gives
		up on a contained-runtime exception strategy or, as its cheap first
		filter, a function with no `haxe.class-reference.not-equal` presence
		test; then on any duplicate ID, a `setjmp` frame, or a `finally`
		cleanup. It skips blocks with a failure edge; `PredicateSlots` applies
		its own local eligibility.
	**/
	public function new(graph:HxcIRControlFlowFacts, exposure:HxcIRLocalExposure) {
		final fn = exposure.fn;
		if (fn.exceptionStrategy == IRESContainedRuntime || !hasPresenceTest(fn))
			return;
		exposure.requireCurrent();
		final identity = exposure.identity();
		if (exposure.hasDuplicateId() || identity.hasSetJmp || identity.hasFinallyCleanup)
			return;
		// The solver walks `graph`'s slots while the problem reads the
		// exposure's block table by the same slot numbers, so both must be the
		// one block graph (internal invariant; never reached from input).
		if (exposure.graph != graph.graph)
			throw new haxe.Exception("saved-predicate flow in `" + fn.id + "`: the exposure and the control-flow facts use different block graphs");
		solveForward(graph.graph, new PredicateProblem(exposure, new PredicateSlots(fn, exposure), fields), IRFSAcyclicCut);
	}

	/** Only an actual field-use instruction can consume this independently reconstructed fact. */
	public function forUse(instruction:HxcIRInstruction, durable:Map<String, Bool>):Map<String, Bool> {
		final receiver = fields.get(instruction.id);
		if (receiver == null || durable.exists(receiver))
			return durable;
		final result = durable.copy();
		result.set(receiver, true);
		return result;
	}

	/** A cold function or an unsupported control-flow shape requires no extra operand scan. */
	public function hasProvenFields():Bool
		return fields.iterator().hasNext();

	/** The optimizer may discard only a guard whose next field read uses this exact value. */
	public function fieldValue(instruction:HxcIRInstruction):Null<String>
		return fields.get(instruction.id);

	static function hasPresenceTest(fn:HxcIRFunction):Bool {
		for (block in fn.blocks)
			for (instruction in block.instructions)
				switch instruction.kind {
					case IRIOBinary("haxe.class-reference.not-equal", _, _, IRIStatic):
						return true;
					case _:
				}
		return false;
	}
}

/**
	Edge-local evidence for one published exit. A true branch may additionally
	establish one pointer's presence: `trueTarget` is the block slot of that
	true edge, or `-1` for a jump or a branch whose arms share one target.
**/
private typedef PredicateExit = {
	final base:PresenceFacts;
	final trueTarget:Int;
	final implied:Null<String>;
}

/**
	The saved-predicate rules as hooks of the shared `IRFSAcyclicCut` driver.

	- A block with no terminator or with a failure edge is not visited.
	- The entry and a cut join start from empty facts.
	- An edge contributes a copy of its predecessor's exit facts; a branch's
	  true edge also makes the implied pointer present when the two arms go to
	  different blocks. Joins meet with `PresenceFacts.intersect`, and an empty
	  state absorbs every later meet, so the join stops there.
	- The transfer records each proven field read before it observes the
	  instruction, and the exit state is the very object the transfer changed.
	- Only a jump, or a branch, with no edge cleanup publishes. `transfer`
	  stores that exit in `exits`, and `publishes` reports whether it did.

	The join state lives in `state` between `beginJoin` and `transfer`; exits
	live in an array indexed by block slot, so no map is keyed by a block.
**/
private class PredicateProblem extends HxcIRForwardProblem {
	final blocks:HxcIRFunctionIndex;
	final exposure:HxcIRLocalExposure;
	final slots:PredicateSlots;
	final fields:Map<String, String>;
	final exits:Array<Null<PredicateExit>>;
	var state:Null<PresenceFacts> = null;

	public function new(exposure:HxcIRLocalExposure, slots:PredicateSlots, fields:Map<String, String>) {
		super();
		blocks = exposure.graph.index;
		this.exposure = exposure;
		this.slots = slots;
		this.fields = fields;
		exits = [for (_ in 0...blocks.blockCount) null];
	}

	override public function visits(block:Int):Bool
		return blocks.block(block).terminator != null && !exposure.hasFailureEdge(block);

	override public function seedEntry(block:Int):Void
		state = new PresenceFacts();

	override public function beginJoin(block:Int):Void
		state = null;

	override public function joinEdge(predecessor:Int, block:Int):Bool {
		final exit = exits[predecessor];
		// The driver joins only published predecessors (internal invariant).
		if (exit == null)
			throw new haxe.Exception('saved-predicate flow: block slot $predecessor joined without an exit');
		final incoming = exit.base.copy();
		if (exit.trueTarget == block && exit.implied != null)
			incoming.present = exit.implied;
		final current = state;
		if (current == null) {
			state = incoming;
			return !incoming.isEmpty();
		}
		current.intersect(incoming);
		return !current.isEmpty();
	}

	override public function joinCut(block:Int):Void
		state = new PresenceFacts();

	override public function transfer(block:Int):Void {
		final current = state;
		final facts = current == null ? new PresenceFacts() : current;
		state = null;
		final node = blocks.block(block);
		final transfer = new PredicateBlock(slots, facts);
		for (instruction in node.instructions) {
			final receiver = transfer.fieldReceiver(instruction);
			if (receiver != null)
				fields.set(instruction.id, receiver);
			transfer.observe(instruction);
		}
		final terminator = node.terminator;
		if (terminator != null)
			switch terminator.kind {
				case IRTJump(edge) if (edge.cleanup.length == 0):
					exits[block] = {base: facts, trueTarget: -1, implied: null};
				case IRTBranch(condition, yes, no) if (yes.cleanup.length == 0 && no.cleanup.length == 0):
					exits[block] = {
						base: facts,
						trueTarget: yes.targetBlockId == no.targetBlockId ? -1 : blocks.blockSlot(yes.targetBlockId),
						implied: transfer.pointerWhenTrue(condition)
					};
				case _:
			}
	}

	override public function publishes(block:Int):Bool
		return exits[block] != null;
}

/** A false literal cannot reach a true branch. Other known decisions require one present pointer. */
private enum SavedDecision {
	AlwaysFalse;
	RequiresPresence(pointer:String);
}

/** Only facts shared by all incoming paths can protect a field read after the paths meet. */
private class PresenceFacts {
	public var present:Null<String>;
	public var saved:Map<String, SavedDecision> = [];

	public function new() {}

	/** No present pointer and no saved decision: a meet cannot change this state. */
	public function isEmpty():Bool
		return present == null && !saved.keys().hasNext();

	public function copy():PresenceFacts {
		final result = new PresenceFacts();
		result.present = present;
		result.saved = saved.copy();
		return result;
	}

	/** A differing incoming decision cannot authorize a field read after a join. */
	public function intersect(other:PresenceFacts):Void {
		if (present != other.present)
			present = null;
		for (id in [for (id in saved.keys()) id]) {
			// If one arm saves false, a later true value came from the other arm.
			// An unknown arm can save true without establishing pointer presence.
			final common = switch [saved.get(id), other.saved.get(id)] {
				case [AlwaysFalse, decision] | [decision, AlwaysFalse]: decision;
				case [RequiresPresence(left), RequiresPresence(right)] if (left == right): RequiresPresence(left);
				case _: null;
			};
			if (common == null)
				saved.remove(id);
			else
				saved.set(id, common);
		}
	}
}

/** Track immutable values only while interpreting their defining block. */
private class PredicateBlock {
	final slots:PredicateSlots;
	final facts:PresenceFacts;
	final loads:Map<String, String> = [];
	final nulls:Map<String, String> = [];
	final implications:Map<String, SavedDecision> = [];

	public function new(slots:PredicateSlots, facts:PresenceFacts) {
		this.slots = slots;
		this.facts = facts;
	}

	/** Only a decision tied to a specific slot can add a presence fact on a true edge. */
	public function pointerWhenTrue(value:String):Null<String>
		return switch implications.get(value) {
			case RequiresPresence(pointer): pointer;
			case AlwaysFalse | null: null;
		};

	/** The field must read through an immutable load of the currently proven pointer. */
	public function fieldReceiver(instruction:HxcIRInstruction):Null<String>
		return switch instruction.kind {
			case IRIOLoad(IRPField(IRPDereference(value), _)) if (facts.present != null && loads.get(value) == facts.present): value;
			case _: null;
		};

	/** Constant, comparison and copy operations retain their source-language meanings. */
	public function observe(instruction:HxcIRInstruction):Void {
		final result = instruction.result;
		switch instruction.kind {
			case IRIOConstant(IRCNull) if (result != null):
				switch result.type {
					case IRTPointer(IRTInstance(instance), true): nulls.set(result.id, instance);
					case _:
				}
			case IRIOConstant(IRCBool(false)) if (result != null && result.type == IRTBool):
				implications.set(result.id, AlwaysFalse);
			case IRIOLoad(IRPLocal(id)) if (result != null):
				switch result.type {
					case IRTPointer(IRTInstance(instance), true) if (slots.pointers.get(id) == instance):
						loads.set(result.id, id);
					case IRTBool if (slots.booleans.exists(id)):
						final implied = facts.saved.get(id);
						if (implied != null) implications.set(result.id, implied);
					case _:
				}
			case IRIOBinary("haxe.class-reference.not-equal", left, right, IRIStatic) if (result != null && result.type == IRTBool):
				final pointer = nulls.exists(right) ? loads.get(left) : loads.get(right);
				final instance = nulls.exists(right) ? nulls.get(right) : nulls.get(left);
				if (instance != null && pointer != null && slots.pointers.get(pointer) == instance)
					implications.set(result.id, RequiresPresence(pointer));
			case IRIODeclareUninitialized(IRPLocal(id)) | IRIODefaultInitialize(IRPLocal(id), _, _):
				clearSlot(id);
			case IRIOInitialize(IRPLocal(id), value, _, _) | IRIOStore(IRPLocal(id), value):
				if (slots.pointers.exists(id))
					clearSlot(id);
				else if (slots.booleans.exists(id)) {
					final decision = implications.get(value);
					if (decision != null)
						facts.saved.set(id, decision);
					else if (facts.present != null)
						facts.saved.set(id, RequiresPresence(facts.present));
					else
						facts.saved.remove(id);
				}
			case _:
		}
	}

	/** A declaration or write starts a new slot lifetime for the purposes of this proof. */
	function clearSlot(id:String):Void {
		if (slots.booleans.exists(id))
			facts.saved.remove(id);
		if (!slots.pointers.exists(id))
			return;
		if (facts.present == id)
			facts.present = null;
		for (value in [for (value in loads.keys()) if (loads.get(value) == id) value])
			loads.remove(value);
		discardDecisions(implications, id);
		discardDecisions(facts.saved, id);
	}

	static function discardDecisions(decisions:Map<String, SavedDecision>, pointer:String):Void {
		for (id in [for (id in decisions.keys()) id])
			switch decisions.get(id) {
				case RequiresPresence(source) if (source == pointer):
					decisions.remove(id);
				case _:
			}
	}
}

/**
	The locals this analysis may reason about: automatic nullable class
	references and automatic Booleans that the shared exposure scan found are
	used only directly. A plain class, not a traversal visitor: the walk itself
	belongs to `HxcIRLocalExposure`.
**/
private class PredicateSlots {
	/** Qualifying pointer local -> the class instance it refers to. */
	public final pointers:Map<String, String> = [];

	/** Qualifying Boolean locals. */
	public final booleans:Map<String, Bool> = [];

	public function new(fn:HxcIRFunction, exposure:HxcIRLocalExposure) {
		for (local in fn.locals)
			if (local.storage == IRLSAutomatic && exposure.usedOnlyDirectly(local.id))
				switch local.type {
					case IRTPointer(IRTInstance(instance), true):
						pointers.set(local.id, instance);
					case IRTBool:
						booleans.set(local.id, true);
					case _:
				}
	}
}
