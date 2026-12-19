package reflaxe.c.lowering;

import reflaxe.c.ir.HxcIR;
import reflaxe.c.ir.HxcIRCheckedLocalProofs;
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
		final retainedWitnesses = removeOwnedChildChecks(fn, controlFlow, exposure);
		if (expectedPolicy != null)
			removeSavedFieldChecks(fn, controlFlow, exposure, expectedPolicy, retainedWitnesses);
		final proofsByBlock = collectWholeBlockProofs(fn, controlFlow);
		for (block in fn.blocks) {
			final available:Map<String, Bool> = [];
			for (dominator in controlFlow.strictDominatorsView(block.id)) {
				final proofs = proofsByBlock.get(dominator);
				if (proofs != null)
					for (proofKey in proofs.keys())
						available.set(proofKey, true);
			}

			final kept:Array<HxcIRInstruction> = [];
			for (instruction in block.instructions)
				switch instruction.kind {
					case IRIONullCheck(valueId, policy):
						final proofKey = nullProofKey(valueId, policy);
						if (!available.exists(proofKey) || retainedWitnesses.exists(instruction.id)) {
							kept.push(instruction);
							available.set(proofKey, true);
						}
					case _:
						kept.push(instruction);
				}
			if (kept.length != block.instructions.length) {
				block.instructions.splice(0, block.instructions.length);
				for (instruction in kept)
					block.instructions.push(instruction);
			}
		}
		removeCheckedLocalReloadChecks(fn, exposure, retainedWitnesses);
		if (exposure.exposureWalks > mostExposureWalks)
			mostExposureWalks = exposure.exposureWalks;
		if (exposure.useDefBuilds > mostUseDefBuilds)
			mostUseDefBuilds = exposure.useDefBuilds;
	}

	/**
		Remove a check on a reload of a local that an earlier retained check in
		the same block already proved non-null, while nothing could change the
		local in between (haxe_c-rl9u.3; see `HxcIRCheckedLocalProofs`).

		A check stays when its value is used outside its block (other blocks only
		see explicit checks), when another proof uses it as a witness, when its
		policy differs from the proving check, or when its envelope could not be
		dropped cleanly. The validator replays the same tracker on the result.
	**/
	function removeCheckedLocalReloadChecks(fn:HxcIRFunction, exposure:HxcIRLocalExposure, witnesses:Map<String, Bool>):Void {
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
		// Rebuilt here when earlier passes removed checks; then fixed for the loop.
		final useDef = exposure.useDef();
		final retainedValues = useDef.retainedForNullChecks();
		final identity = useDef.index;
		for (block in fn.blocks) {
			final tracker = proofs.forBlock();
			final kept:Array<HxcIRInstruction> = [];
			for (instruction in block.instructions) {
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
					continue;
				kept.push(instruction);
				tracker.observe(instruction);
			}
			if (kept.length != block.instructions.length) {
				block.instructions.splice(0, block.instructions.length);
				for (instruction in kept)
					block.instructions.push(instruction);
			}
		}
	}

	/**
		Remove a guard immediately before a proven field read. Every other use of
		its operand must also be covered. The compilation policy must match because
		the comparison itself has no checked-abort policy to serve as a witness.
	**/
	function removeSavedFieldChecks(fn:HxcIRFunction, controlFlow:HxcIRControlFlowFacts, exposure:HxcIRLocalExposure, expectedPolicy:HxcIRNullCheckPolicy,
			witnesses:Map<String, Bool>):Void {
		final predicates = new HxcIRSavedPredicateFlow(controlFlow, exposure);
		if (!predicates.hasProvenFields())
			return;
		final useDef = exposure.useDef();
		final retained = useDef.retainedForNullChecks(predicates);
		for (block in fn.blocks) {
			var index = block.instructions.length - 1;
			while (--index >= 0) {
				final check = block.instructions[index];
				switch check.kind {
					case IRIONullCheck(id, policy)
						if (predicates.fieldValue(block.instructions[index + 1]) == id
							&& !retained.contains(id)
							&& !witnesses.exists(check.id)
							&& HxcIROwnedChildProofs.samePolicy(expectedPolicy, policy)
							&& HxcIRValidator.canDiscardNullCheckEnvelope(check, true)):
						block.instructions.splice(index, 1);
					case _:
				}
			}
		}
	}

	/**
		Remove child guards only from independently reconstructed branch-local facts.
		The shared transfer analysis intersects exact retained origins across every
		predecessor and cuts cycle/failure/cleanup edges. Its local-content facts never
		become legacy explicit checks. Keep guards on operands used outside their
		block, and retain all parent witnesses before the older dominance pass runs.
	**/
	function removeOwnedChildChecks(fn:HxcIRFunction, controlFlow:HxcIRControlFlowFacts, exposure:HxcIRLocalExposure):Map<String, Bool> {
		final flow = new HxcIROwnedChildFlow(controlFlow, exposure);
		final witnesses = flow.retainedWitnesses();
		if (!witnesses.iterator().hasNext())
			return witnesses;
		// Taken once, before this loop removes anything: like the scans they
		// replace, these answers describe the function as this phase began.
		final useDef = exposure.useDef();
		final retainedValues = useDef.retainedForNullChecks();
		final identity = useDef.index;
		for (block in fn.blocks) {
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
			final kept:Array<HxcIRInstruction> = [];
			for (instruction in block.instructions) {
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
				if (!remove) {
					kept.push(instruction);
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
			if (kept.length != block.instructions.length) {
				block.instructions.splice(0, block.instructions.length);
				for (instruction in kept)
					block.instructions.push(instruction);
			}
		}
		return witnesses;
	}

	/**
		Record proofs safe to reuse after leaving a block.

		An instruction-level failure edge can jump away before a later check, so a
		block with such an edge is conservatively denied whole-block proof credit.
		Local statement-order coalescing inside that block remains valid.
	**/
	static function collectWholeBlockProofs(fn:HxcIRFunction, controlFlow:HxcIRControlFlowFacts):Map<String, Map<String, Bool>> {
		final result:Map<String, Map<String, Bool>> = [];
		for (block in fn.blocks) {
			final proofs:Map<String, Bool> = [];
			if (!controlFlow.hasInstructionFailureJump(block.id))
				for (instruction in block.instructions)
					switch instruction.kind {
						case IRIONullCheck(valueId, policy):
							proofs.set(nullProofKey(valueId, policy), true);
						case _:
					}
			result.set(block.id, proofs);
		}
		return result;
	}

	/** Keep policy differences visible so validation cannot lose a bad policy. */
	static function nullProofKey(valueId:String, policy:HxcIRNullCheckPolicy):String
		return switch policy {
			case IRNCPCheckedAbort(profile, buildMode):
				'${valueId.length}:$valueId\x00${profile.length}:$profile\x00${buildMode.length}:$buildMode';
		};
}
