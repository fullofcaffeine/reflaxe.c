package reflaxe.c.lowering;

import reflaxe.c.ir.HxcIR;
import reflaxe.c.ir.HxcIRBitWords.hasBit;
import reflaxe.c.ir.HxcIRBitWords.setBit;
import reflaxe.c.ir.HxcIRBlockGraph;
import reflaxe.c.ir.HxcIRCheckedLocalProofs;
import reflaxe.c.ir.HxcIRDominatorUnion;
import reflaxe.c.ir.HxcIRLocalExposure;
import reflaxe.c.ir.HxcIROwnedChildProofs;
import reflaxe.c.ir.HxcIROwnedChildFlow;
import reflaxe.c.ir.HxcIRSavedPredicateFlow;
import reflaxe.c.ir.HxcIRValidator;
import reflaxe.c.ir.HxcIRControlFlowAnalysis;
import reflaxe.c.ir.HxcIRControlFlowAnalysis.HxcIRControlFlowFacts;

/**
	Removes repeated class-reference null checks only when an earlier check proves
	the exact same immutable HxcIR value non-null on every route.

	Haxe class references are nullable, so field access and instance calls must
	fail predictably instead of letting C dereference a null pointer. The body
	builder deliberately starts with a check at every use because that local rule
	is easy to audit. This pass is the one owner that coalesces those conservative
	checks after the complete control-flow graph exists.

	Checks in the same block are processed in statement order. A check in another
	block is reusable only when that whole block strictly dominates the current
	block. A branch-local check therefore never escapes through a join, and a
	different load or block parameter has a different value ID and keeps its own
	check. Policy/profile differences also keep separate nodes so validation still
	sees them. The remaining `IRIONullCheck` stays explicit for validation and C
	AST emission; this pass never edits generated C text.

	## Four removal steps, each planned before it edits

	A function goes through four steps in a fixed order: owned-child checks,
	saved-field checks (only with an expected policy), dominated checks, and
	checked-local reloads. Each step first *plans*: it reads the function and
	records which checks to remove in a `NullCheckRemovals` set, without
	touching any instruction list. Only then does it *apply* the set. The next
	step plans on the result.

	Where a step's later decisions depend on its own earlier removals, the plan
	simulates them instead of reading an edited list:

	- The owned-child and checked-local trackers observe only the instructions
	  the plan keeps, as if the removed checks were already gone.
	- The owned-child step adds a witness while planning, and a later check in
	  the same pass consults it; that is analysis state, not an edit.
	- The saved-field step walks each block backwards and keeps the position
	  of the next instruction it keeps, so a run of removable checks before
	  one field read is removed as a whole, as the earlier in-place splice did.

	Planning first keeps every step's input fixed while it decides, and lets
	each step count what it removed (`ownedChildChecksRemoved` and its
	siblings).
**/
class CBodyNullCheckCoalescing {
	/**
		The most `HxcIRLocalExposure` walks any one function needed in this
		coalescer's runs; a cost counter. The three analyses share one exposure
		per function, so this stays at most 1. A test-only seam until a later
		`haxe_c-oogu.2` step plumbs it into `CPhaseTiming`.
	**/
	public var mostExposureWalks(default, null):Int = 0;

	/**
		The most `HxcIRUseDef` tables any one function needed in this
		coalescer's runs; a cost counter. The tables are built at most once per
		edit phase, so this is at most 3: once before the owned-child removal,
		once more if checks were removed before the saved-field removal, and
		once more if checks were removed before the checked-local removal. A
		test-only seam until a later `haxe_c-oogu.2` step plumbs it into
		`CPhaseTiming`.
	**/
	public var mostUseDefBuilds(default, null):Int = 0;

	/**
		Null checks the owned-child step removed over this coalescer's runs
		(`hxcir.null-checks-removed.owned-child`). This and the three counters
		below are deterministic for a given input, and are a test-only seam until
		they are plumbed into `CPhaseTiming`.
	**/
	public var ownedChildChecksRemoved(default, null):Int = 0;

	/** Null checks the saved-field step removed (`hxcir.null-checks-removed.saved-field`). */
	public var savedFieldChecksRemoved(default, null):Int = 0;

	/**
		Null checks the dominance step removed (`hxcir.null-checks-removed.dominance`),
		including repeats inside one block.
	**/
	public var dominanceChecksRemoved(default, null):Int = 0;

	/** Null checks the checked-local step removed (`hxcir.null-checks-removed.checked-local`). */
	public var checkedLocalChecksRemoved(default, null):Int = 0;

	public function new() {}

	/** Optimize every reachable function without changing the HxcIR schema. */
	public function run(program:HxcIRProgram, ?expectedPolicy:HxcIRNullCheckPolicy):Void {
		for (module in program.modules)
			for (fn in module.functions)
				coalesceFunction(fn, expectedPolicy);
	}

	function coalesceFunction(fn:HxcIRFunction, expectedPolicy:Null<HxcIRNullCheckPolicy>):Void {
		final controlFlow = new HxcIRControlFlowAnalysis().analyze(fn);
		// Shared by the three analyses below. They only remove null checks in
		// between, which keeps its walk valid; see `HxcIRLocalExposure`.
		final exposure = new HxcIRLocalExposure(fn, controlFlow.graph);

		final ownedChild = new NullCheckRemovals(fn);
		final retainedWitnesses = planOwnedChildRemovals(fn, controlFlow, exposure, ownedChild);
		ownedChildChecksRemoved += ownedChild.apply();

		if (expectedPolicy != null) {
			final savedField = new NullCheckRemovals(fn);
			planSavedFieldRemovals(fn, controlFlow, exposure, expectedPolicy, retainedWitnesses, savedField);
			savedFieldChecksRemoved += savedField.apply();
		}

		final dominated = new NullCheckRemovals(fn);
		planDominatedRemovals(fn, controlFlow.graph, retainedWitnesses, dominated);
		dominanceChecksRemoved += dominated.apply();

		final reloads = new NullCheckRemovals(fn);
		planCheckedLocalReloadRemovals(fn, exposure, retainedWitnesses, reloads);
		checkedLocalChecksRemoved += reloads.apply();

		if (exposure.exposureWalks > mostExposureWalks)
			mostExposureWalks = exposure.exposureWalks;
		if (exposure.useDefBuilds > mostUseDefBuilds)
			mostUseDefBuilds = exposure.useDefBuilds;
	}

	/**
		Plan removing a check on a reload of a local that an earlier retained
		check in the same block already proved non-null, while nothing could
		change the local in between (haxe_c-rl9u.3; see `HxcIRCheckedLocalProofs`).

		A check stays when its value is used outside its block (other blocks only
		see explicit checks), when another proof uses it as a witness, when its
		policy differs from the proving check, or when its envelope could not be
		dropped cleanly. The tracker observes only the instructions the plan
		keeps, exactly as if the removed checks were already gone. The validator
		replays the same tracker on the result.
	**/
	function planCheckedLocalReloadRemovals(fn:HxcIRFunction, exposure:HxcIRLocalExposure, witnesses:Map<String, Bool>, removals:NullCheckRemovals):Void {
		// A removal needs at least two checks in one block; most functions have fewer.
		var hasRepeatedCheck = false;
		for (block in fn.blocks) {
			var checks = 0;
			for (instruction in block.instructions)
				if (instruction.kind.match(IRIONullCheck(_, _)) && ++checks > 1)
					break;
			if (checks > 1) {
				hasRepeatedCheck = true;
				break;
			}
		}
		if (!hasRepeatedCheck)
			return;
		final proofs = new HxcIRCheckedLocalProofs(exposure);
		if (!proofs.active)
			return;
		// Rebuilt here when earlier steps removed checks; then fixed for the plan.
		final useDef = exposure.useDef();
		final retainedValues = useDef.retainedForNullChecks();
		final identity = useDef.index;
		for (position => block in fn.blocks) {
			final tracker = proofs.forBlock();
			for (offset => instruction in block.instructions) {
				final redundant = switch instruction.kind {
					case IRIONullCheck(valueId, policy):
						final proving = tracker.provingPolicy(valueId);
						proving != null
						&& HxcIROwnedChildProofs.samePolicy(proving, policy)
						&& !retainedValues.contains(valueId)
						&& !witnesses.exists(instruction.id)
						&& HxcIRValidator.canDiscardNullCheckEnvelope(instruction, identity.hasUniqueInstructionId(instruction.id));
					case _:
						false;
				};
				if (redundant)
					removals.mark(position, offset);
				else
					tracker.observe(instruction);
			}
		}
	}

	/**
		Plan removing a guard immediately before a proven field read. Every other
		use of its operand must also be covered. The compilation policy must match
		because the comparison itself has no checked-abort policy to serve as a
		witness.

		The walk goes backwards through each block. "Immediately before" means
		before the next instruction that stays, so `next` tracks that position: a
		removed check leaves it unchanged, and a kept instruction becomes the new
		`next`. For example, in `check v; check v; read v.field` both checks go,
		as they did when this step spliced each removed check out in place.
	**/
	function planSavedFieldRemovals(fn:HxcIRFunction, controlFlow:HxcIRControlFlowFacts, exposure:HxcIRLocalExposure, expectedPolicy:HxcIRNullCheckPolicy,
			witnesses:Map<String, Bool>, removals:NullCheckRemovals):Void {
		final predicates = new HxcIRSavedPredicateFlow(controlFlow, exposure);
		if (!predicates.hasProvenFields())
			return;
		final useDef = exposure.useDef();
		final retained = useDef.retainedForNullChecks(predicates);
		for (position => block in fn.blocks) {
			final instructions = block.instructions;
			var next = instructions.length - 1;
			var index = next;
			while (--index >= 0) {
				final check = instructions[index];
				switch check.kind {
					case IRIONullCheck(id, policy)
						if (predicates.fieldValue(instructions[next]) == id
							&& !retained.contains(id)
							&& !witnesses.exists(check.id)
							&& HxcIROwnedChildProofs.samePolicy(expectedPolicy, policy)
							&& HxcIRValidator.canDiscardNullCheckEnvelope(check, true)):
						removals.mark(position, index);
					case _:
						next = index;
				}
			}
		}
	}

	/**
		Plan removing child guards only from independently reconstructed
		branch-local facts. The shared transfer analysis intersects exact retained
		origins across every predecessor and cuts cycle/failure/cleanup edges. Its
		local-content facts never become legacy explicit checks. Keep guards on
		operands used outside their block, and retain all parent witnesses before
		the older dominance step runs.

		Fills `removals` and returns the witness set: instruction IDs of checks
		that later steps must keep because a removed child check relies on them.
		The witness set grows while planning, and a later check consults it; the
		per-block facts observe only the instructions the plan keeps.
	**/
	function planOwnedChildRemovals(fn:HxcIRFunction, controlFlow:HxcIRControlFlowFacts, exposure:HxcIRLocalExposure,
			removals:NullCheckRemovals):Map<String, Bool> {
		final flow = new HxcIROwnedChildFlow(controlFlow, exposure);
		final witnesses = flow.retainedWitnesses();
		if (!witnesses.iterator().hasNext())
			return witnesses;
		// Taken once, before anything is removed: like the scans they replace,
		// these answers describe the function as this step began.
		final useDef = exposure.useDef();
		final retainedValues = useDef.retainedForNullChecks();
		final identity = useDef.index;
		for (position => block in fn.blocks) {
			if (controlFlow.hasInstructionFailureJump(block.id))
				continue;
			final facts = flow.forBlock(block.id);
			if (facts == null)
				continue;
			final types:Map<String, HxcIRTypeRef> = [];
			for (parameter in fn.parameters)
				types.set(parameter.id, parameter.type);
			for (parameter in block.parameters)
				types.set(parameter.id, parameter.type);
			for (offset => instruction in block.instructions) {
				var remove = false;
				switch instruction.kind {
					case IRIONullCheck(valueId, policy):
						final known = facts.policy(valueId);
						final witness = facts.witness(valueId);
						if (!witnesses.exists(instruction.id)
							&& !retainedValues.contains(valueId)
							&& known != null
							&& witness != null
							&& HxcIROwnedChildProofs.samePolicy(known, policy)
							&& HxcIRValidator.canDiscardNullCheckEnvelope(instruction, identity.hasUniqueInstructionId(instruction.id))) {
							remove = true;
							witnesses.set(witness, true);
						}
					case _:
				}
				if (remove)
					removals.mark(position, offset);
				else {
					facts.observe(instruction, types);
					// Keep origins of already optimized uses when this pass runs again.
					switch instruction.kind {
						case IRIOBorrowClassField(_) if (instruction.result != null):
							final witness = facts.witness(instruction.result.id);
							if (witness != null)
								witnesses.set(witness, true);
						case _:
					}
				}
				if (instruction.result != null)
					types.set(instruction.result.id, instruction.result.type);
			}
		}
		return witnesses;
	}

	/**
		Plan removing a check whose exact proof a strict dominator, or an earlier
		check in the same block, already made.

		## The rule

		A check's *proof key* is its value ID plus its policy (`nullProofKey`). A
		block's *whole-block proofs* are the keys of all its checks, read before
		this step removes anything. A block in which some instruction can jump to
		another block (`HxcIRBlockGraph.hasBlockTargetFailureJump`) gets no
		whole-block proofs, because it can leave before a later check runs; its
		checks still serve the rest of their own block.

		Walking a block in statement order, a check is removed when its key is
		already available and it is not an owned-child witness. Otherwise it is
		kept and its key becomes available for the rest of the block. A key is
		available on entry when some strict dominator has it as a whole-block
		proof.

		For example, with `entry -> left | right -> join` and `check v` in
		`entry`, a later `check v` in `left` or `join` goes. A `check w` that
		only `left` makes stays in `join`, because the route through `right`
		skips it. This is deliberately a union over the dominator tree
		(`HxcIRDominatorUnion`), not a dataflow that intersects proofs over every
		path: that could also remove `check w` in `join` when both arms checked
		`w`, which would change the generated C this step must preserve.

		## Key numbering and repeated block IDs

		- Keys are first numbered per function, in `fn.blocks` and statement
		  order, with a `Map<String, Int>` over the key strings. The strings stay
		  the identity, so distinct policies keep distinct numbers.
		- Only a key that occurs at least twice can lead to a removal, so only
		  those keys become numbered facts of the union. This keeps the bit sets
		  narrow when a large function makes many one-time checks; a function
		  with no repeated key is not analyzed further.
		- When a block ID is declared more than once, its slot is the first
		  declaration (`HxcIRFunctionIndex`), the whole-block proofs of that slot
		  come from the **last** declaration, and the failure-jump test is true if
		  any declaration has such a jump. Every declaration is still walked and
		  planned on its own, with the slot's available keys.
	**/
	static function planDominatedRemovals(fn:HxcIRFunction, graph:HxcIRBlockGraph, witnesses:Map<String, Bool>, removals:NullCheckRemovals):Void {
		final index = graph.index;
		final numbers:Map<String, Int> = [];
		final keysByDeclaration:Array<Array<Int>> = [];
		final occurrences:Array<Int> = [];
		for (block in fn.blocks) {
			final keys:Array<Int> = [];
			for (instruction in block.instructions)
				switch instruction.kind {
					case IRIONullCheck(valueId, policy):
						final proofKey = nullProofKey(valueId, policy);
						final known = numbers.get(proofKey);
						if (known == null) {
							numbers.set(proofKey, occurrences.length);
							keys.push(occurrences.length);
							occurrences.push(1);
						} else {
							occurrences[known]++;
							keys.push(known);
						}
					case _:
				}
			keysByDeclaration.push(keys);
		}
		// Fact number of each repeated key; -1 for a key that occurs only once.
		var factCount = 0;
		final facts = [for (times in occurrences) times > 1 ? factCount++ : -1];
		if (factCount == 0)
			return;
		final union = new HxcIRDominatorUnion(graph, factCount);
		for (position in 0...index.declarationCount()) {
			final slot = index.declarationSlot(position);
			if (index.block(slot) == index.declaration(position) && !graph.hasBlockTargetFailureJump(slot))
				for (key in keysByDeclaration[position])
					if (facts[key] >= 0)
						union.generate(slot, facts[key]);
		}
		for (position => block in fn.blocks) {
			final keys = keysByDeclaration[position];
			if (keys.length == 0)
				continue;
			final available = union.availableAt(index.declarationSlot(position));
			var check = 0;
			for (offset => instruction in block.instructions)
				switch instruction.kind {
					case IRIONullCheck(_, _):
						final fact = facts[keys[check++]];
						if (fact >= 0) {
							if (hasBit(available, fact) && !witnesses.exists(instruction.id))
								removals.mark(position, offset);
							else
								setBit(available, fact);
						}
					case _:
				}
		}
	}

	/** Keep policy differences visible so validation cannot lose a bad policy. */
	static function nullProofKey(valueId:String, policy:HxcIRNullCheckPolicy):String
		return switch policy {
			case IRNCPCheckedAbort(profile, buildMode):
				""
				+ valueId.length
				+ ":"
				+ valueId
				+ "\x00"
				+ profile.length
				+ ":"
				+ profile
				+ "\x00"
				+ buildMode.length
				+ ":"
				+ buildMode;
		};
}

/**
	The null checks one removal step has decided to remove, by block
	declaration and instruction position, before any list is edited.

	A step marks positions while it plans (`mark`), then `apply` edits every
	marked block once. Positions refer to the instruction lists as they were
	when planning began, so planning must finish before `apply` runs.
	Positions are used rather than instruction IDs because an ID can repeat in
	malformed input, and rather than instruction objects because a map keyed
	by objects is slow on Eval (cost rule 1 in `docs/test-performance.md`).

	Malformed input can list the same block object twice. Both positions then
	share one instruction list and carry the same marks, so `apply` edits that
	list for the first position only; see there.
**/
private class NullCheckRemovals {
	final fn:HxcIRFunction;
	var marked:Null<Array<Null<Array<Bool>>>> = null;

	public function new(fn:HxcIRFunction) {
		this.fn = fn;
	}

	/** Mark instruction `offset` of block declaration `position` for removal. */
	public function mark(position:Int, offset:Int):Void {
		var blocks = marked;
		if (blocks == null) {
			blocks = [for (_ in fn.blocks) null];
			marked = blocks;
		}
		var flags = blocks[position];
		if (flags == null) {
			flags = [for (_ in fn.blocks[position].instructions) false];
			blocks[position] = flags;
		}
		flags[offset] = true;
	}

	/**
		Remove every marked instruction, keeping the order of the rest and each
		block's own list object, and return how many were removed.

		Marks exist only for a block that loses at least one instruction. A
		list whose length no longer matches its marks was therefore already
		edited through an earlier position of the same block object. It is
		skipped, because the marked offsets would now name other instructions.
	**/
	public function apply():Int {
		final blocks = marked;
		if (blocks == null)
			return 0;
		var removed = 0;
		for (position in 0...blocks.length) {
			final flags = blocks[position];
			if (flags == null)
				continue;
			final instructions = fn.blocks[position].instructions;
			if (instructions.length != flags.length)
				continue;
			final kept:Array<HxcIRInstruction> = [];
			for (offset in 0...instructions.length)
				if (!flags[offset])
					kept.push(instructions[offset]);
			removed += instructions.length - kept.length;
			instructions.splice(0, instructions.length);
			for (instruction in kept)
				instructions.push(instruction);
		}
		marked = null;
		return removed;
	}
}
