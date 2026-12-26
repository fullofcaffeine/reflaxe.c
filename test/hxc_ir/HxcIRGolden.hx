import LivenessContract.verifyLiveness;
import ManagedRootFrameContract.verifyManagedRootFrames;
import haxe.Json;
import reflaxe.c.ir.HxcIR;
import reflaxe.c.ir.HxcIRBlockGraph;
import reflaxe.c.ir.HxcIRCheckedLocalProofs;
import reflaxe.c.ir.HxcIRControlFlowAnalysis.HxcIRControlFlowFacts;
import reflaxe.c.ir.HxcIRLocalExposure;
import reflaxe.c.ir.HxcIROwnedChildFlow;
import reflaxe.c.ir.HxcIRSavedPredicateFlow;
import reflaxe.c.ir.HxcIRDiagnostic;
import reflaxe.c.ir.HxcIRDumper;
import reflaxe.c.ir.HxcIRTraversal.HxcIRTraversalSite;
import reflaxe.c.ir.HxcIRTraversal.HxcIRTraversalVisitor;
import reflaxe.c.ir.HxcIRTraversal.HXC_IR_TRAVERSAL_SCHEMA_VERSION;
import reflaxe.c.ir.HxcIRTraversal.walkHxcIR;
import reflaxe.c.ir.HxcIRValidator;
import reflaxe.c.ir.HxcIRValidator.ValidatedHxcIRProgram;
import reflaxe.c.ir.HxcIRManagedRootPlanner;
import reflaxe.c.ir.HxcIRManagedRootPaths;
import reflaxe.c.ir.HxcSourceSpan;
import reflaxe.c.lowering.CBodyNullCheckCoalescing;

/** Select one focused mutation of the straight-line managed-owner protocol. */
private enum ManagedCarrierLinearMutation {
	LinearValid;
	LinearDuplicateAcquire;
	LinearDuplicateMove;
	LinearOwnedExit;
}

/** Check the exact-layout boundary without granting arbitrary pointer casts. */
private enum CollectorNodeViewMutation {
	NodeViewValid;
	NodeViewReverse;
	NodeViewOtherDeclaration;
	NodeViewOtherArguments;
}

/** Select one focused mutation of the mutable-record borrow contract. */
private enum MutableAggregateBorrowMutation {
	MutableBorrowValid;
	MutableBorrowNullableParameter;
	MutableBorrowImmutableField;
	MutableBorrowReturnEscape;
}

/** Each alternative changes one reason a saved decision might admit a null pointer. */
private enum SavedPredicateCase {
	Present;
	AbsentSavesFalse;
	AbsentSavesTrue;
	PointerAliasWrite;
	DecisionAliasWrite;
	FalseBranch;
	BothBranches;
	ReplacedOnBackedge;
}

/** Count each typed visitor family without taking ownership of recursion. */
private class HxcIRTraversalSentinel extends HxcIRTraversalVisitor {
	public var programs(default, null) = 0;
	public var modules(default, null) = 0;
	public var declarations(default, null) = 0;
	public var typeRefs(default, null) = 0;
	public var functions(default, null) = 0;
	public var blocks(default, null) = 0;
	public var instructions(default, null) = 0;
	public var places(default, null) = 0;
	public var implementations(default, null) = 0;
	public var failures(default, null) = 0;
	public var cleanupSteps(default, null) = 0;
	public var blockEdges(default, null) = 0;
	public var cleanupActions(default, null) = 0;
	public var terminators(default, null) = 0;
	public var boundsPolicies(default, null) = 0;
	public var nullPolicies(default, null) = 0;
	public var tagPolicies(default, null) = 0;
	public var managedRoots(default, null) = 0;
	public var managedRootProjections(default, null) = 0;

	public function new() {
		super();
	}

	override public function onProgram(program:ValidatedHxcIRProgram):Void
		programs++;

	override public function onModule(module:HxcIRModule, site:HxcIRTraversalSite):Void
		modules++;

	override public function onTypeDeclaration(declaration:HxcIRTypeDeclaration, site:HxcIRTraversalSite):Void
		declarations++;

	override public function onTypeRef(type:HxcIRTypeRef, site:HxcIRTraversalSite):Void
		typeRefs++;

	override public function onFunction(fn:HxcIRFunction, site:HxcIRTraversalSite):Void
		functions++;

	override public function onBlock(block:HxcIRBlock, site:HxcIRTraversalSite):Void
		blocks++;

	override public function onInstruction(instruction:HxcIRInstruction, site:HxcIRTraversalSite):Void
		instructions++;

	override public function onPlace(place:HxcIRPlace, site:HxcIRTraversalSite):Void
		places++;

	override public function onImplementation(implementation:HxcIRImplementation, site:HxcIRTraversalSite):Void
		implementations++;

	override public function onFailureEdge(edge:HxcIRFailureEdge, site:HxcIRTraversalSite):Void
		failures++;

	override public function onCleanupStep(step:HxcIRCleanupStep, site:HxcIRTraversalSite):Void
		cleanupSteps++;

	override public function onBlockEdge(edge:HxcIRBlockEdge, site:HxcIRTraversalSite):Void
		blockEdges++;

	override public function onCleanupAction(action:HxcIRCleanupAction, site:HxcIRTraversalSite):Void
		cleanupActions++;

	override public function onTerminator(terminator:HxcIRTerminator, site:HxcIRTraversalSite):Void
		terminators++;

	override public function onBoundsPolicy(policy:HxcIRBoundsPolicy, site:HxcIRTraversalSite):Void
		boundsPolicies++;

	override public function onNullCheckPolicy(policy:HxcIRNullCheckPolicy, site:HxcIRTraversalSite):Void
		nullPolicies++;

	override public function onTagCheckPolicy(policy:HxcIRTagCheckPolicy, site:HxcIRTraversalSite):Void
		tagPolicies++;

	override public function onManagedRoot(root:HxcIRManagedRoot, site:HxcIRTraversalSite):Void
		managedRoots++;

	override public function onManagedRootProjection(projection:HxcIRManagedRootProjection, site:HxcIRTraversalSite):Void
		managedRootProjections++;
}

/** Builds deterministic semantic IR fixtures without invoking C emission. */
class HxcIRGolden {
	static inline final REPORT_PREFIX = "HXC_IR_REPORT=";
	static inline final PROFILE = "portable";
	static inline final MAIN_SOURCE = "test/hxc_ir/fixtures/SideEffects.hx";
	static inline final SUPPORT_SOURCE = "test/hxc_ir/fixtures/SideEffectSupport.hx";
	static inline final COVERAGE_SOURCE = "test/hxc_ir/fixtures/IRCoverage.hx";

	static function main():Void {
		#if hxc_saved_predicate_only
		verifySavedPredicate(new HxcIRValidator());
		verifySavedPredicateLoopCut(new HxcIRValidator());
		verifySavedPredicateUnpublishedJoin(new HxcIRValidator());
		Sys.println("saved predicate contracts passed");
		return;
		#end
		#if hxc_owned_child_cleanup_flow_only
		final cleanupValidator = new HxcIRValidator();
		verifyOwnedChildCleanup(cleanupValidator);
		verifyOwnedChildCleanupFlow(cleanupValidator);
		Sys.println("owned-child cleanup-flow contracts passed");
		return;
		#end
		#if hxc_owned_child_proof_only
		verifyOwnedChildProofs(new HxcIRValidator());
		Sys.println("owned-child proof contracts passed");
		return;
		#end
		#if hxc_checked_local_reload_only
		verifyCheckedLocalReloads(new HxcIRValidator());
		Sys.println("checked-local reload contracts passed");
		return;
		#end
		HxcIRControlFlowGolden.run();
		BodyControlFlowOrderProbe.run();
		final validator = new HxcIRValidator();
		checkCollectorNodeViews(validator);
		checkInterfaceRoots();
		final dumper = new HxcIRDumper();
		if (HXC_IR_TRAVERSAL_SCHEMA_VERSION != HxcIRValidator.SCHEMA_VERSION)
			throw "HxcIR traversal schema sentinel was not reviewed with the validator schema";
		final semantic = semanticProgram(false);
		final validatedSemantic = validator.requireValid(semantic, PROFILE);
		requireValidatedFunctionOwnershipBoundary(validatedSemantic, semantic);
		final semanticDump = dumper.dump(validatedSemantic);
		verifyDumpSnapshot(dumper, validatedSemantic, semanticDump);
		final reorderedDump = dumper.dump(validator.requireValid(semanticProgram(true), PROFILE));
		if (semanticDump != reorderedDump) {
			throw "HxcIR dump changed when unordered program collections were reversed";
		}

		final coverage = coverageProgram();
		final validatedCoverage = validator.requireValid(coverage, PROFILE);
		final coverageBeforeTraversal = dumper.dump(validatedCoverage);
		verifyTraversalSentinel([
			validatedSemantic,
			validatedCoverage,
			validator.requireValid(managedRootProgram(false), PROFILE),
			validator.requireValid(dynamicContractProgram(), PROFILE)
		]);
		if (dumper.dump(validatedSemantic) != semanticDump || dumper.dump(validatedCoverage) != coverageBeforeTraversal)
			throw "HxcIR traversal mutated its validated read-only input";
		requireInvalidMarker(dynamicContractWrongOperationProgram(), "requires a box operation", "mismatched Dynamic operation");
		requireInvalidMarker(dynamicContractMissingRootProgram(), "missing exact root path `dynamic-payload`", "unrooted Dynamic payload");
		for (index in [4, 5])
			requireInvalidMarker(dynamicContractBoxedCallResultProgram(index), "does not match the exact result type of its call shape",
				"Dynamic call that boxes its own result");
		requireInvalidMarker(dynamicContractWrongFailureProgram(), "requires a result-error edge", "Dynamic failure kind");
		requireInvalidMarker(dynamicContractManagedGlobalProgram(), "require a general global-root plan", "managed Dynamic global");
		requireInvalidMarker(genericDynamicConversionProgram(), "require dedicated plan-owned instructions", "generic Dynamic conversion");
		requireInvalidMarker(containedExceptionWithoutRegionProgram(), "requires an explicit region or unwind terminator",
			"contained exception without an owner");
		requireInvalidMarker(unknownExceptionRegionProgram(), "unknown region", "unknown exception frame operation");
		validator.requireValid(floatDivisionProgram(IRIOConstant(IRCFloat("-0.5"))), PROFILE);
		for (text in ["0.0", "-0.0", "1e-320", "1e-9999"])
			requireInvalidMarker(floatDivisionProgram(IRIOConstant(IRCFloat(text))), "proven nonzero literal divisor", 'direct division by $text');
		requireInvalidMarker(floatDivisionProgram(IRIOConvert("value.updated", IRCNumericExact, IRTFloat(64), IRIStatic, null)),
			"proven nonzero literal divisor", "integer promotion alone cannot authorize direct Float division");
		validator.requireValid(integralDivisionProgram("6"), PROFILE);
		validator.requireValid(integralDivisionProgram("2147483647"), PROFILE);
		for (sample in [
			{text: "-128", width: 8, signed: true},
			{text: "127", width: 8, signed: true},
			{text: "255", width: 8, signed: false},
			{text: "-32768", width: 16, signed: true},
			{text: "32767", width: 16, signed: true},
			{text: "65535", width: 16, signed: false},
			{text: "-2147483648", width: 32, signed: true},
			{text: "2147483647", width: 32, signed: true},
			{text: "4294967295", width: 32, signed: false},
			{text: "-9223372036854775808", width: 64, signed: true},
			{text: "9223372036854775807", width: 64, signed: true},
			{text: "18446744073709551615", width: 64, signed: false},
		])
			validator.requireValid(fixedWidthConstantProgram(sample.text, sample.width, sample.signed), PROFILE);
		for (sample in [
			{text: "-129", width: 8, signed: true},
			{text: "128", width: 8, signed: true},
			{text: "256", width: 8, signed: false},
			{text: "-32769", width: 16, signed: true},
			{text: "32768", width: 16, signed: true},
			{text: "65536", width: 16, signed: false},
			{text: "-2147483649", width: 32, signed: true},
			{text: "2147483648", width: 32, signed: true},
			{text: "4294967296", width: 32, signed: false},
			{text: "-9223372036854775809", width: 64, signed: true},
			{text: "9223372036854775808", width: 64, signed: true},
			{text: "18446744073709551616", width: 64, signed: false},
			{text: "-1", width: 32, signed: false},
			{text: "9999999999999999999999999999999999999999", width: 64, signed: false},
		])
			requireInvalidMarker(fixedWidthConstantProgram(sample.text, sample.width, sample.signed),
				'integer constant `${sample.text}` is outside the ${sample.signed ? "signed" : "unsigned"} ${sample.width}-bit range',
				"fixed-width integer constant range");
		requireInvalidMarker(fixedWidthGlobalConstantProgram("2147483648"), "integer constant `2147483648` is outside the signed 32-bit range",
			"fixed-width global integer constant range");
		requireInvalidMarker(fixedWidthSwitchConstantProgram("2147483648"), "integer constant `2147483648` is outside the signed 32-bit range",
			"fixed-width switch integer constant range");
		requireInvalidMarker(integralDivisionProgram("0"), "requires two Int operands, a direct positive constant divisor", "zero integral division proof");
		requireInvalidMarker(integralDivisionProgram("-1"), "requires two Int operands, a direct positive constant divisor", "forged integral division proof");
		requireInvalidMarker(integralDivisionProgram("4294967297"), "integer constant `4294967297` is outside the signed 32-bit range",
			"out-of-range integral division proof");
		requireInvalidMarker(integralDivisionProgram("6", "value.updated"), "requires two Int operands, a direct positive constant divisor",
			"indirect integral division proof");
		requireInvalidMarker(integralDivisionProgram("6", null, IRIRuntime("runtime-base")), "requires two Int operands, a direct positive constant divisor",
			"runtime integral division proof");
		requireInvalidMarker(integralDivisionProgram("6", null, null, IRTInt(64, true)), "requires two Int operands, a direct positive constant divisor",
			"wrong-result integral division proof");
		validator.requireValid(nativeConstantAggregateProgram(), PROFILE);
		validator.requireValid(borrowedClassAliasProgram(), PROFILE);
		validator.requireValid(borrowedClassOwnedFieldReleaseProgram(), PROFILE);
		validator.requireValid(borrowedInterfaceAliasProgram(), PROFILE);
		validator.requireValid(mutableAggregateBorrowProgram(MutableBorrowValid), PROFILE);
		requireInvalidMarker(mutableAggregateBorrowProgram(MutableBorrowNullableParameter), "must be a non-null direct-record pointer",
			"nullable mutable-record borrow");
		requireInvalidMarker(mutableAggregateBorrowProgram(MutableBorrowImmutableField),
			"store cannot change immutable field `x` through a mutable-record borrow", "immutable field below mutable-record borrow");
		requireInvalidMarker(mutableAggregateBorrowProgram(MutableBorrowReturnEscape), "escapes through a return", "returned mutable-record borrow");
		requireInvalidMarker(borrowedInterfaceStoreProgram(true), "escapes through a managed carrier", "borrowed interface selected by control flow");
		validator.requireValid(borrowedSpanReturnProgram(false), PROFILE);
		validator.requireValid(borrowedSpanReturnProgram(false, true), PROFILE);
		verifyManagedRootFrames({makeProgram: () -> borrowedSpanReturnProgram(false, true), diagnose: invalidDiagnostics});
		final unrootedManagedSpanDiagnostics = invalidDiagnostics(unrootedManagedBorrowedSpanReturnProgram());
		var foundUnrootedSpanContract = false;
		for (diagnostic in unrootedManagedSpanDiagnostics)
			if (diagnostic.indexOf("requires caller-borrowed or directly rooted class parameter") != -1)
				foundUnrootedSpanContract = true;
		if (!foundUnrootedSpanContract)
			throw "collector-managed receiver span without its exact root did not fail closed";
		validator.requireValid(mutableCStringBufferProgram(1, false, false), PROFILE);
		validator.requireValid(callScopedCStringProgram(), PROFILE);
		final linearCallScopedValidator = new HxcIRValidator();
		linearCallScopedValidator.requireValid(callScopedCStringProgram(true, false, 64), PROFILE);
		final linearCallScopedWork = linearCallScopedValidator.workReport();
		if (linearCallScopedWork.callScopedFunctions != 1
			|| linearCallScopedWork.callScopedValues != 64
			|| linearCallScopedWork.callScopedInstructionVisits != 128
			|| linearCallScopedWork.callScopedTerminatorVisits != 1)
			throw 'call-scoped C-string validation repeated function work: ${Json.stringify(linearCallScopedWork)}';
		validator.requireValid(managedRootProgram(false), PROFILE);
		validator.requireValid(managedClassInheritanceProgram(false), PROFILE);
		validator.requireValid(managedCarrierLoopProgram(), PROFILE);
		validator.requireValid(managedStringStraightLineCarrierProgram(LinearValid), PROFILE);
		validator.requireValid(managedBytesCarrierValidationProgram(false), PROFILE);
		validator.requireValid(nullableBytesCleanupValidationProgram(false), PROFILE);
		validator.requireValid(arrayCarrierValidationProgram(false, false), PROFILE);
		validator.requireValid(managedAggregateCarrierValidationProgram(false), PROFILE);
		validator.requireValid(interfaceUpcastProgram(null), PROFILE);
		verifyReceiverReassignmentCoalescing(validator);
		verifySavedPredicate(validator);
		verifySavedPredicateLoopCut(validator);
		verifySavedPredicateUnpublishedJoin(validator);
		verifyOwnedChildProofs(validator);
		verifyCheckedLocalReloads(validator);
		verifyDominatorUnionCoalescing(validator);
		verifyDominatorUnionFailureJump(validator);
		verifyDominatorUnionDuplicateBlock();
		verifySharedExposure();
		verifyUseDef();
		verifyLiveness();
		verifyOwnedChildCleanupFlow(validator);
		final coverageDump = coverageBeforeTraversal;

		Sys.println(REPORT_PREFIX + Json.stringify({
			semantic: semanticDump,
			coverage: coverageDump,
			diagnostics: {
				missingTerminator: invalidDiagnostics(missingTerminatorProgram()),
				unknownFunctionReference: invalidDiagnostics(unknownFunctionReferenceProgram()),
				mismatchedFunctionReference: invalidDiagnostics(mismatchedFunctionReferenceProgram()),
				constantTypeMismatch: invalidDiagnostics(constantTypeMismatchProgram()),
				loadTypeMismatch: invalidDiagnostics(loadTypeMismatchProgram()),
				addressTypeMismatch: invalidDiagnostics(addressTypeMismatchProgram()),
				aggregateConstructionMismatch: invalidDiagnostics(aggregateConstructionMismatchProgram()),
				aggregateProjectionMismatch: invalidDiagnostics(aggregateProjectionMismatchProgram()),
				aggregateFieldPlaceMismatch: invalidDiagnostics(aggregateFieldPlaceMismatchProgram()),
				tagConstructionMismatch: invalidDiagnostics(tagConstructionMismatchProgram()),
				tagProjectionMismatch: invalidDiagnostics(tagProjectionMismatchProgram()),
				directPayloadRepresentation: invalidDiagnostics(directPayloadRepresentationProgram()),
				orphanVirtualSlot: invalidDiagnostics(orphanVirtualSlotProgram()),
				unknownVirtualImplementation: invalidDiagnostics(unknownVirtualImplementationProgram()),
				unknownInterfaceImplementation: invalidDiagnostics(unknownInterfaceImplementationProgram()),
				interfaceEntryWithForeignSlot: invalidDiagnostics(interfaceEntryWithForeignSlotProgram()),
				interfaceEntryIgnoresOverride: invalidDiagnostics(interfaceEntryIgnoresOverrideProgram()),
				mismatchedInterfaceTable: invalidDiagnostics(mismatchedInterfaceTableProgram()),
				mismatchedInterfaceObject: invalidDiagnostics(mismatchedInterfaceObjectProgram()),
				mismatchedInterfaceReceiver: invalidDiagnostics(mismatchedInterfaceReceiverProgram()),
				incompleteInterfaceUpcast: invalidDiagnostics(interfaceUpcastProgram([])),
				mismatchedInterfaceUpcastTable: invalidDiagnostics(interfaceUpcastProgram([
					{
						sourceTableId: "itable.coverage.Object",
						targetTableId: "vtable.coverage.Object"
					}
				])),
				unmanagedRetainedInterface: invalidDiagnostics(unmanagedRetainedInterfaceProgram()),
				mismatchedClassInheritanceStorage: invalidDiagnostics(managedClassInheritanceProgram(true)),
				mismatchedVirtualTableBind: invalidDiagnostics(mismatchedVirtualTableBindProgram()),
				uncheckedVirtualCall: invalidDiagnostics(uncheckedVirtualCallProgram()),
				nonExhaustiveTagSwitch: invalidDiagnostics(nonExhaustiveTagSwitchProgram()),
				redundantDefaultTagSwitch: invalidDiagnostics(redundantDefaultTagSwitchProgram()),
				recursiveDirectLayout: invalidDiagnostics(recursiveDirectLayoutProgram()),
				uncheckedClassDereference: invalidDiagnostics(uncheckedClassDereferenceProgram()),
				nonDominatingNullProof: invalidDiagnostics(nonDominatingNullProofProgram()),
				unsafeClassUpcast: invalidDiagnostics(unsafeClassUpcastProgram()),
				incompatiblePointerConversion: invalidDiagnostics(incompatiblePointerConversionProgram()),
				mismatchedClassEquality: invalidDiagnostics(mismatchedClassEqualityProgram()),
				invalidStringNonNullProof: invalidDiagnostics(invalidStringNonNullProofProgram()),
				mismatchedEnumTagEquality: invalidDiagnostics(mismatchedEnumTagEqualityProgram()),
				payloadEnumTagEquality: invalidDiagnostics(payloadEnumTagEqualityProgram()),
				storeTypeMismatch: invalidDiagnostics(storeTypeMismatchProgram()),
				switchCaseTypeMismatch: invalidDiagnostics(switchCaseTypeMismatchProgram()),
				initializerTypeMismatch: invalidDiagnostics(initializerTypeMismatchProgram()),
				borrowedClassStore: invalidDiagnostics(borrowedClassStoreProgram()),
				borrowedClassAliasEscape: invalidDiagnostics(borrowedClassAliasEscapeProgram()),
				borrowedInterfaceAliasEscape: invalidDiagnostics(borrowedInterfaceAliasEscapeProgram()),
				borrowedClassReturn: invalidDiagnostics(borrowedClassReturnProgram()),
				borrowedInterfaceStore: invalidDiagnostics(borrowedInterfaceStoreProgram()),
				borrowedSpanLocalReturn: invalidDiagnostics(borrowedSpanReturnProgram(true)),
				borrowedSpanCallerRetention: invalidDiagnostics(borrowedSpanCallerRetentionProgram()),
				mutableCStringBufferDoubleUse: invalidDiagnostics(mutableCStringBufferProgram(2, false, false)),
				mutableCStringBufferIndirectUse: invalidDiagnostics(mutableCStringBufferProgram(0, false, true)),
				mutableCStringBufferReturn: invalidDiagnostics(mutableCStringBufferProgram(0, true, false)),
				mutableCStringBufferStorage: invalidDiagnostics(mutableCStringBufferProgram(1, false, false, true)),
				callScopedCStringMissingBorrow: invalidDiagnostics(callScopedCStringProgram(false)),
				callScopedCStringParameter: invalidDiagnostics(callScopedCStringProgram(false, true)),
				invalidManagedRoot: invalidDiagnostics(managedRootProgram(true)),
				invalidManagedRootProjection: invalidDiagnostics(invalidManagedRootProjectionProgram()),
				deferredInitializerMissingWrite: invalidDiagnostics(deferredInitializerMissingWriteProgram()),
				fixedArrayInitializerMismatch: invalidDiagnostics(fixedArrayInitializerMismatchProgram()),
				zeroFixedArrayOverBudget: invalidDiagnostics(zeroFixedArrayOverBudgetProgram()),
				zeroFixedArrayNonAutomatic: invalidDiagnostics(zeroFixedArrayNonAutomaticProgram()),
				invalidStaticBoundsProof: invalidDiagnostics(invalidStaticBoundsProofProgram()),
				uncheckedCollectionAccess: invalidDiagnostics(uncheckedCollectionAccessProgram()),
				nonDominatingBoundsProof: invalidDiagnostics(nonDominatingBoundsProofProgram()),
				unknownLoopBoundsGuard: invalidDiagnostics(unknownLoopBoundsGuardProgram()),
				voidReturnWithValue: invalidDiagnostics(voidReturnWithValueProgram()),
				valueReturnWithoutValue: invalidDiagnostics(valueReturnWithoutValueProgram()),
				returnTypeMismatch: invalidDiagnostics(returnTypeMismatchProgram()),
				useBeforeDefinition: invalidDiagnostics(useBeforeDefinitionProgram()),
				cleanupOrder: invalidDiagnostics(cleanupOrderProgram()),
				absoluteSource: invalidDiagnostics(absoluteSourceProgram()),
				primitiveRuntimeConversion: invalidDiagnostics(primitiveRuntimeConversionProgram()),
				invalidFloat32Narrow: invalidDiagnostics(invalidFloat32NarrowProgram()),
				invalidFloat32Widen: invalidDiagnostics(invalidFloat32WidenProgram()),
				nullableUnwrapWithoutFailure: invalidDiagnostics(nullableUnwrapWithoutFailureProgram()),
				stringByteLengthMismatch: invalidDiagnostics(stringByteLengthMismatchProgram()),
				cstringByteLengthMismatch: invalidDiagnostics(cstringByteLengthMismatchProgram()),
				cstringEmbeddedNul: invalidDiagnostics(cstringEmbeddedNulProgram()),
				ioFailurePolicy: invalidDiagnostics(ioFailurePolicyProgram()),
				invalidManagedStringCall: invalidDiagnostics(invalidManagedStringCallProgram()),
				invalidStringSubstringCall: invalidDiagnostics(invalidStringSubstringCallProgram()),
				invalidStringMapShape: invalidDiagnostics(invalidStringMapShapeProgram()),
				invalidArrayPopShape: invalidDiagnostics(invalidArrayPopShapeProgram()),
				invalidArrayShiftShape: invalidDiagnostics(invalidArrayShiftShapeProgram()),
				invalidArrayResizeNullProof: invalidDiagnostics(invalidArrayResizeNullProofProgram()),
				defaultInitializationType: invalidDiagnostics(defaultInitializationTypeProgram()),
				uninitializedCarrierRead: invalidDiagnostics(uninitializedCarrierReadProgram()),
				uninitializedCarrierLoopReentryRead: invalidDiagnostics(uninitializedCarrierLoopReentryReadProgram()),
				uninitializedCarrierReadBeforeBranch: invalidDiagnostics(uninitializedCarrierReadBeforeBranchProgram()),
				uninitializedSwitchCarrierRead: invalidDiagnostics(uninitializedSwitchCarrierReadProgram()),
				managedUninitializedCarrier: invalidDiagnostics(managedUninitializedCarrierProgram()),
				managedCarrierBorrowMovedAsFresh: invalidDiagnostics(managedCarrierBorrowMovedAsFreshProgram()),
				managedCarrierMissingAcquire: invalidDiagnostics(managedCarrierMissingAcquireProgram()),
				managedSwitchCarrierMissingAcquire: invalidDiagnostics(managedSwitchCarrierMissingAcquireProgram()),
				managedLinearCarrierDuplicateAcquire: invalidDiagnostics(managedStringStraightLineCarrierProgram(LinearDuplicateAcquire)),
				managedLinearCarrierDuplicateMove: invalidDiagnostics(managedStringStraightLineCarrierProgram(LinearDuplicateMove)),
				managedLinearCarrierOwnedExit: invalidDiagnostics(managedStringStraightLineCarrierProgram(LinearOwnedExit)),
				managedCarrierLifecycleMismatch: invalidDiagnostics(managedCarrierLifecycleMismatchProgram()),
				managedStringCarrierLifecycleMismatch: invalidDiagnostics(managedStringCarrierLifecycleMismatchProgram()),
				managedBytesCarrierLifecycleMismatch: invalidDiagnostics(managedBytesCarrierValidationProgram(true)),
				nullableBytesCleanupLifecycleMismatch: invalidDiagnostics(nullableBytesCleanupValidationProgram(true)),
				arrayCarrierLifecycleMismatch: invalidDiagnostics(arrayCarrierValidationProgram(true, false)),
				collectorArrayCarrier: invalidDiagnostics(arrayCarrierValidationProgram(false, true)),
				managedAggregateCarrierLifecycleMismatch: invalidDiagnostics(managedAggregateCarrierValidationProgram(true)),
				statusConventionReturnType: invalidDiagnostics(statusConventionReturnTypeProgram()),
				statusCallWithoutFailure: invalidDiagnostics(statusCallWithoutFailureProgram()),
				throwWithoutStatus: invalidDiagnostics(throwWithoutStatusProgram()),
				unsupportedTypedNode: [
					HxcIRDiagnostic.unsupportedTypedAstNode(PROFILE, "TUnop(OpIncrement,Postfix)", "function app.Main.main expression", span(MAIN_SOURCE, 18))
						.render()]
			}
		}));
	}

	/** Prove the coverage corpus reaches every public structural visitor family. */
	static function verifyTraversalSentinel(programs:Array<ValidatedHxcIRProgram>):Void {
		final sentinel = new HxcIRTraversalSentinel();
		for (program in programs)
			walkHxcIR(program, sentinel);
		if (sentinel.programs != programs.length
			|| sentinel.modules == 0
			|| sentinel.declarations == 0
			|| sentinel.typeRefs == 0
			|| sentinel.functions == 0
			|| sentinel.blocks == 0
			|| sentinel.instructions == 0
			|| sentinel.places == 0
			|| sentinel.implementations == 0
			|| sentinel.failures == 0
			|| sentinel.cleanupSteps == 0
			|| sentinel.blockEdges == 0
			|| sentinel.cleanupActions == 0
			|| sentinel.terminators == 0
			|| sentinel.boundsPolicies == 0
			|| sentinel.nullPolicies == 0
			|| sentinel.tagPolicies == 0
			|| sentinel.managedRoots == 0
			|| sentinel.managedRootProjections == 0)
			throw 'HxcIR traversal sentinel lost one structural visitor family: cleanupSteps=${sentinel.cleanupSteps}, blockEdges=${sentinel.blockEdges}, managedRootProjections=${sentinel.managedRootProjections}';
	}

	/**
		Prove one exhaustive rendering can serve both reports and function keys.

		The warm control-flow cache must use exactly the same semantic text as the
		review dump, not a second partial serializer that could forget a new HxcIR
		child. This check also proves key-only mode does not retain the full
		program string.
	**/
	static function verifyDumpSnapshot(dumper:HxcIRDumper, program:reflaxe.c.ir.HxcIRValidator.ValidatedHxcIRProgram, expectedComplete:String):Void {
		final complete = dumper.dumpSnapshot(program, true);
		if (complete.complete != expectedComplete)
			throw "complete HxcIR snapshot differed from the canonical dump";
		final keyOnly = dumper.dumpSnapshot(program, false);
		if (keyOnly.complete != null)
			throw "key-only HxcIR snapshot retained complete report text";
		if (complete.functions.length == 0 || complete.functions.length != keyOnly.functions.length)
			throw "HxcIR snapshot omitted function fragments";
		final seen:Map<String, Bool> = [];
		for (index in 0...complete.functions.length) {
			final reported = complete.functions[index];
			final keyed = keyOnly.functions[index];
			if (reported.id != keyed.id || reported.text != keyed.text)
				throw "complete and key-only HxcIR snapshots disagreed";
			if (seen.exists(reported.id))
				throw 'HxcIR snapshot repeated function `${reported.id}`';
			seen.set(reported.id, true);
			if (expectedComplete.indexOf(reported.text) < 0)
				throw 'HxcIR snapshot function `${reported.id}` was not exact report text';
		}
	}

	static function semanticProgram(reverse:Bool):HxcIRProgram {
		final bufferType:HxcIRTypeDeclaration = {
			id: "type.buffer",
			displayName: "app.Buffer",
			kind: IRTKAggregate([
				{
					name: "data",
					type: IRTPointer(IRTInt(32, true), false),
					mutable: true,
					source: span(MAIN_SOURCE, 2)
				},
				{
					name: "length",
					type: IRTInt(32, true),
					mutable: false,
					source: span(MAIN_SOURCE, 3)
				}
			]),
			source: span(MAIN_SOURCE, 1, 4)
		};
		final errorType:HxcIRTypeDeclaration = {
			id: "type.error",
			displayName: "app.Error",
			kind: IRTKTaggedUnion([
				{
					name: "Message",
					tagValue: 0,
					payload: [{name: "text", type: IRTDynamic, source: span(MAIN_SOURCE, 6)}],
					source: span(MAIN_SOURCE, 6)
				},
				{
					name: "Unavailable",
					tagValue: 1,
					payload: [],
					source: span(MAIN_SOURCE, 7)
				}
			]),
			source: span(MAIN_SOURCE, 5, 8)
		};
		final types = [bufferType, errorType];
		final instances:Array<HxcIRTypeInstance> = [
			{
				id: "instance.buffer",
				declarationId: "type.buffer",
				arguments: [],
				representation: IRRDirect,
				source: span(MAIN_SOURCE, 1, 4)
			},
			{
				id: "instance.error",
				declarationId: "type.error",
				arguments: [],
				representation: IRRTagged,
				source: span(MAIN_SOURCE, 5, 8)
			}
		];
		final mainFunctions = [sideEffectFunction()];
		final supportFunctions = [
			constantFunction("fn.nextIndex", "nextIndex", "0", 2),
			constantFunction("fn.produce", "produce", "7", 6)
		];
		final mainModule:HxcIRModule = {
			id: "app.SideEffects",
			types: types,
			typeInstances: instances,
			globals: [
				{
					id: "global.calls",
					type: IRTInt(32, true),
					mutable: true,
					initialization: IRGIConstant(IRCInt("0")),
					source: span(MAIN_SOURCE, 10)
				}
			],
			functions: mainFunctions,
			source: span(MAIN_SOURCE, 1, 40)
		};
		final supportModule:HxcIRModule = {
			id: "app.SideEffectSupport",
			types: [],
			typeInstances: [],
			globals: [],
			functions: supportFunctions,
			source: span(SUPPORT_SOURCE, 1, 10)
		};
		final modules = [mainModule, supportModule];
		if (reverse) {
			types.reverse();
			instances.reverse();
			mainFunctions.reverse();
			supportFunctions.reverse();
			mainModule.globals.reverse();
			mainModule.functions[0].locals.reverse();
			mainModule.functions[0].cleanupRegions.reverse();
			mainModule.functions[0].blocks.reverse();
			modules.reverse();
		}
		return {
			schemaVersion: HxcIRValidator.SCHEMA_VERSION,
			dynamicPlan: emptyDynamic(),
			dispatch: emptyDispatch(),
			modules: modules
		};
	}

	static function sideEffectFunction():HxcIRFunction {
		final cleanup = fullCleanupPath();
		final entry:HxcIRBlock = {
			id: "entry",
			parameters: [],
			instructions: [
				instruction("i00.sequence", null, IRIOSequence("arr[nextIndex()] += produce()"), MAIN_SOURCE, 18),
				instruction("i01.next-index", result("value.index", IRTInt(32, true)), IRIOCall(call(IRCDDirect("fn.nextIndex"), [], IRTInt(32, true))),
					MAIN_SOURCE, 18),
				instruction("i02.slot-address", result("value.slot", IRTPointer(IRTInt(32, true), false)),
					IRIOAddress(IRPIndex(IRPLocal("local.array"), "value.index")), MAIN_SOURCE, 18),
				instruction("i03.current", result("value.current", IRTInt(32, true)), IRIOLoad(IRPDereference("value.slot")), MAIN_SOURCE, 18),
				instruction("i04.produce", result("value.rhs", IRTInt(32, true)), IRIOCall(call(IRCDDirect("fn.produce"), [], IRTInt(32, true),
					{
						kind: IRFException,
						target: IRFTBlock("catch"),
						arguments: [],
						cleanup: cleanup
					})),
					MAIN_SOURCE, 18),
				instruction("i05.add", result("value.updated", IRTInt(32, true)), IRIOBinary("haxe.i32.add", "value.current", "value.rhs", IRIStatic),
					MAIN_SOURCE, 18),
				instruction("i06.store", null, IRIOStore(IRPDereference("value.slot"), "value.updated"), MAIN_SOURCE, 18),
				instruction("i07.widen", result("value.widened", IRTFloat(64)), IRIOConvert("value.updated", IRCNumericExact, IRTFloat(64), IRIStatic, null),
					MAIN_SOURCE, 19)
			],
			terminator: terminator(IRTReturn("value.updated", cleanup), MAIN_SOURCE, 20),
			source: span(MAIN_SOURCE, 17, 21)
		};
		final catchBlock:HxcIRBlock = {
			id: "catch",
			parameters: [],
			instructions: [
				instruction("i08.fallback", result("value.fallback", IRTInt(32, true)), IRIOConstant(IRCInt("-1")), MAIN_SOURCE, 22)
			],
			terminator: terminator(IRTReturn("value.fallback", []), MAIN_SOURCE, 23),
			source: span(MAIN_SOURCE, 22, 24)
		};
		return {
			id: "fn.main",
			displayName: "app.SideEffects.main",
			parameters: [],
			borrowedClassParameterIds: [],
			borrowedClassLocalIds: [],
			managedRoots: [],
			locals: [
				local("local.array", IRTInstance("instance.buffer"), IRLSAutomatic, IRISInitialized, MAIN_SOURCE, 14),
				local("local.scratch", IRTInt(32, true), IRLSRegion("cleanup.inner"), IRISInitialized, MAIN_SOURCE, 15),
				local("local.token", IRTPointer(IRTVoid, true), IRLSRegion("cleanup.inner"), IRISInitialized, MAIN_SOURCE, 16)
			],
			returnType: IRTInt(32, true),
			failureConvention: IRFCInfallible,
			entryBlockId: "entry",
			blocks: [entry, catchBlock],
			cleanupRegions: [
				{
					id: "cleanup.outer",
					parentId: null,
					actions: [
						cleanupAction("destroy-array", IRCADestroy(IRPLocal("local.array"), IRISInitialized, IRISDestroyed), MAIN_SOURCE, 14)
					],
					source: span(MAIN_SOURCE, 13, 21)
				},
				{
					id: "cleanup.inner",
					parentId: "cleanup.outer",
					actions: [
						cleanupAction("destroy-scratch", IRCADestroy(IRPLocal("local.scratch"), IRISInitialized, IRISDestroyed), MAIN_SOURCE, 15),
						cleanupAction("release-token", IRCARelease(IRPLocal("local.token"), IRIProgramLocal("helper.release-token")), MAIN_SOURCE, 16)
					],
					source: span(MAIN_SOURCE, 15, 21)
				}
			],
			source: span(MAIN_SOURCE, 12, 24)
		};
	}

	/** Build one valid or forged direct integral-division proof. */
	static function integralDivisionProgram(divisor:String, ?rightValueId:String, ?implementation:HxcIRImplementation,
			?quotientType:HxcIRTypeRef):HxcIRProgram {
		final program = semanticProgram(false);
		final entry = program.modules[0].functions[0].blocks[0];
		final selectedRight = rightValueId == null ? "value.divisor" : rightValueId;
		if (rightValueId == null)
			entry.instructions.push(instruction("i08.divisor", result(selectedRight, IRTInt(32, true)), IRIOConstant(IRCInt(divisor)), MAIN_SOURCE, 19));
		entry.instructions.push(instruction("i09.integral-division", result("value.quotient", quotientType == null ? IRTInt(32, true) : quotientType),
			IRIOBinary("haxe.i32.divide.positive-constant", "value.updated", selectedRight, implementation == null ? IRIStatic : implementation), MAIN_SOURCE,
			19));
		return program;
	}

	/** Present a claimed direct quotient to validation without running the source lowerer. */
	static function floatDivisionProgram(divisor:HxcIRInstructionKind):HxcIRProgram {
		final program = semanticProgram(false);
		final entry = program.modules[0].functions[0].blocks[0];
		entry.instructions.push(instruction("i08.numerator", result("value.numerator", IRTFloat(64)), IRIOConstant(IRCFloat("1.0")), MAIN_SOURCE, 19));
		entry.instructions.push(instruction("i09.divisor", result("value.divisor", IRTFloat(64)), divisor, MAIN_SOURCE, 19));
		entry.instructions.push(instruction("i10.quotient", result("value.quotient", IRTFloat(64)),
			IRIOBinary("haxe.f64.divide", "value.numerator", "value.divisor", IRIStatic), MAIN_SOURCE, 19));
		return program;
	}

	/** Build one fixed-width constant at its independent validation boundary. */
	static function fixedWidthConstantProgram(text:String, width:Int, signed:Bool):HxcIRProgram {
		final program = semanticProgram(false);
		final entry = program.modules[0].functions[0].blocks[0];
		entry.instructions.push(instruction("i08.fixed-width", result("value.fixed-width", IRTInt(width, signed)), IRIOConstant(IRCInt(text)), MAIN_SOURCE,
			19));
		return program;
	}

	/** Put one forged signed-32 literal at the global-initialization boundary. */
	static function fixedWidthGlobalConstantProgram(text:String):HxcIRProgram {
		final program = semanticProgram(false);
		program.modules[0].globals[0] = {
			id: "global.calls",
			type: IRTInt(32, true),
			mutable: true,
			initialization: IRGIConstant(IRCInt(text)),
			source: span(MAIN_SOURCE, 10)
		};
		return program;
	}

	/** Put one forged signed-32 literal at the switch-case boundary. */
	static function fixedWidthSwitchConstantProgram(text:String):HxcIRProgram {
		final file = "test/negative/FixedWidthSwitchConstant.hx";
		final loopEdge:HxcIRBlockEdge = {targetBlockId: "entry", arguments: [], cleanup: []};
		return minimalProgram("invalid.FixedWidthSwitchConstant", [
			instruction("switch.subject", result("value.subject", IRTInt(32, true)), IRIOConstant(IRCInt("0")), file, 2)
		], terminator(IRTSwitch("value.subject", [
			{
				value: IRCInt(text),
				edge: loopEdge
			}
			], loopEdge), file, 3), [], [], file);
	}

	/** Prove that a matching function ID from another raw graph cannot reuse a proof. */
	static function requireValidatedFunctionOwnershipBoundary(validated:ValidatedHxcIRProgram, program:HxcIRProgram):Void {
		validated.requireOwnedFunction(program.modules[0].functions[0]);
		final foreign = semanticProgram(false).modules[0].functions[0];
		var rejected = false;
		try {
			validated.requireOwnedFunction(foreign);
		} catch (error:String) {
			rejected = error.indexOf("does not belong to this program") != -1;
		}
		if (!rejected)
			throw "validated HxcIR accepted a foreign raw function with a matching ID";
	}

	static function fullCleanupPath():Array<HxcIRCleanupStep> {
		return [
			{regionId: "cleanup.inner", actionId: "release-token"},
			{regionId: "cleanup.inner", actionId: "destroy-scratch"},
			{regionId: "cleanup.outer", actionId: "destroy-array"}
		];
	}

	static function constantFunction(id:String, displayName:String, value:String, line:Int):HxcIRFunction {
		final valueId = '$id.result';
		return {
			id: id,
			displayName: 'app.SideEffectSupport.$displayName',
			parameters: [],
			borrowedClassParameterIds: [],
			borrowedClassLocalIds: [],
			managedRoots: [],
			locals: [],
			returnType: IRTInt(32, true),
			failureConvention: IRFCInfallible,
			entryBlockId: "entry",
			blocks: [
				{
					id: "entry",
					parameters: [],
					instructions: [
						instruction('$id.constant', result(valueId, IRTInt(32, true)), IRIOConstant(IRCInt(value)), SUPPORT_SOURCE, line)
					],
					terminator: terminator(IRTReturn(valueId, []), SUPPORT_SOURCE, line),
					source: span(SUPPORT_SOURCE, line)
				}
			],
			cleanupRegions: [],
			source: span(SUPPORT_SOURCE, line)
		};
	}

	static function coverageProgram():HxcIRProgram {
		final recordType:HxcIRTypeDeclaration = {
			id: "type.record",
			displayName: "coverage.Record",
			kind: IRTKAggregate([
				{
					name: "x",
					type: IRTInt(32, true),
					mutable: true,
					source: span(COVERAGE_SOURCE, 2)
				}
			]),
			source: span(COVERAGE_SOURCE, 1, 3)
		};
		final optionType:HxcIRTypeDeclaration = {
			id: "type.option",
			displayName: "coverage.Option",
			kind: IRTKTaggedUnion([
				{
					name: "Some",
					tagValue: 0,
					payload: [{name: "value", type: IRTInt(32, true), source: span(COVERAGE_SOURCE, 5)}],
					source: span(COVERAGE_SOURCE, 5)
				},
				{
					name: "None",
					tagValue: 1,
					payload: [],
					source: span(COVERAGE_SOURCE, 6)
				}
			]),
			source: span(COVERAGE_SOURCE, 4, 7)
		};
		final bytesType:HxcIRTypeDeclaration = {
			id: "type.managed-bytes",
			displayName: "haxe.io.Bytes",
			kind: IRTKReference,
			source: span(COVERAGE_SOURCE, 7)
		};
		final managedChoiceType:HxcIRTypeDeclaration = {
			id: "type.managed-choice",
			displayName: "coverage.ManagedChoice",
			kind: IRTKTaggedUnion([
				{
					name: "Text",
					tagValue: 0,
					payload: [
						{name: "value", type: IRTInstance("instance.managed-bytes"), source: span(COVERAGE_SOURCE, 7)}
					],
					source: span(COVERAGE_SOURCE, 7)
				},
				{
					name: "Empty",
					tagValue: 1,
					payload: [],
					source: span(COVERAGE_SOURCE, 7)
				}
			]),
			source: span(COVERAGE_SOURCE, 7)
		};
		final objectType:HxcIRTypeDeclaration = {
			id: "type.object",
			displayName: "coverage.Object",
			kind: IRTKClass({baseInstanceId: null, fields: [], header: IRCHVirtual("vtable.layout.coverage.Object")}),
			source: span(COVERAGE_SOURCE, 8)
		};
		final interfaceType:HxcIRTypeDeclaration = {
			id: "type.interface",
			displayName: "coverage.Interface",
			kind: IRTKReference,
			source: span(COVERAGE_SOURCE, 9)
		};
		final constructedType:HxcIRTypeDeclaration = {
			id: "type.constructed",
			displayName: "coverage.Constructed",
			kind: IRTKClass({baseInstanceId: null, fields: [], header: IRCHNone}),
			source: span(COVERAGE_SOURCE, 10)
		};
		final instances:Array<HxcIRTypeInstance> = [
			{
				id: "instance.record",
				declarationId: "type.record",
				arguments: [],
				representation: IRRDirect,
				source: span(COVERAGE_SOURCE, 1, 3)
			},
			{
				id: "instance.option",
				declarationId: "type.option",
				arguments: [],
				representation: IRRTagged,
				source: span(COVERAGE_SOURCE, 4, 7)
			},
			{
				id: "instance.managed-choice",
				declarationId: "type.managed-choice",
				arguments: [],
				representation: IRRTagged,
				source: span(COVERAGE_SOURCE, 7)
			},
			{
				id: "instance.managed-bytes",
				declarationId: "type.managed-bytes",
				arguments: [],
				representation: IRRManaged("bytes"),
				source: span(COVERAGE_SOURCE, 7)
			},
			{
				id: "instance.object",
				declarationId: "type.object",
				arguments: [],
				representation: IRRDirect,
				source: span(COVERAGE_SOURCE, 8)
			},
			{
				id: "instance.interface",
				declarationId: "type.interface",
				arguments: [],
				representation: IRRDirect,
				source: span(COVERAGE_SOURCE, 9)
			},
			{
				id: "instance.constructed",
				declarationId: "type.constructed",
				arguments: [],
				representation: IRRDirect,
				source: span(COVERAGE_SOURCE, 10)
			}
		];
		return {
			schemaVersion: HxcIRValidator.SCHEMA_VERSION,
			dynamicPlan: {
				types: [
					{
						id: "dynamic.type.int",
						typeId: 1,
						sourceType: IRTInt(32, true),
						category: IRDCInt,
						storage: IRDSInlineInt32,
						source: span(COVERAGE_SOURCE, 19)
					}
				],
				members: [],
				callShapes: [],
				operations: [
					{id: "dynamic.operation.box-int", kind: IRDOKBox("dynamic.type.int"), source: span(COVERAGE_SOURCE, 19)},
					{id: "dynamic.operation.unbox-int", kind: IRDOKUnbox("dynamic.type.int"), source: span(COVERAGE_SOURCE, 19)}
				]
			},
			dispatch: {
				layouts: [
					{
						id: "itable.layout.coverage.Interface",
						rootInstanceId: "instance.interface",
						slotIds: ["slot.measure"],
						source: span(COVERAGE_SOURCE, 9)
					},
					{
						id: "vtable.layout.coverage.Object",
						rootInstanceId: "instance.object",
						slotIds: ["slot.render"],
						source: span(COVERAGE_SOURCE, 8)
					}
				],
				slots: [
					{
						id: "slot.measure",
						ownerInstanceId: "instance.interface",
						parameterTypes: [IRTInt(32, true)],
						returnType: IRTInt(32, true),
						source: span(COVERAGE_SOURCE, 9)
					},
					{
						id: "slot.render",
						ownerInstanceId: "instance.object",
						parameterTypes: [IRTInt(32, true)],
						returnType: IRTInt(32, true),
						source: span(COVERAGE_SOURCE, 8)
					}
				],
				tables: [
					{
						id: "itable.coverage.Object",
						layoutId: "itable.layout.coverage.Interface",
						classInstanceId: "instance.object",
						entries: [
							{slotId: "slot.measure", implementationFunctionId: "fn.coverage.render", objectSlotId: null}
						],
						source: span(COVERAGE_SOURCE, 9)
					},
					{
						id: "vtable.coverage.Object",
						layoutId: "vtable.layout.coverage.Object",
						classInstanceId: "instance.object",
						entries: [
							{slotId: "slot.render", implementationFunctionId: "fn.coverage.render", objectSlotId: null}
						],
						source: span(COVERAGE_SOURCE, 8)
					}
				]
			},
			modules: [
				{
					id: "coverage.IR",
					types: [
						recordType,
						optionType,
						bytesType,
						managedChoiceType,
						objectType,
						interfaceType,
						constructedType
					],
					typeInstances: instances,
					globals: [],
					functions: [
						coverageTarget(),
						coverageVirtualTarget(),
						coverageThrowFunction(),
						coverageFunction(),
						coverageTagSwitchFunction(),
						managedCarrierFunction()
					],
					source: span(COVERAGE_SOURCE, 1, 80)
				}
			]
		};
	}

	/**
		Exercise every schema-28 Dynamic operation without selecting a C carrier.

		The object and function adapters use typed managed wrappers, so every
		Dynamic value has one explicit `dynamic-payload` root. This proves that the
		semantic plan, checked failures, value order, and collector projection agree
		before runtime representation or C spelling exists.
	**/
	static function dynamicContractProgram():HxcIRProgram {
		final source = span(COVERAGE_SOURCE, 76);
		final objectType:HxcIRTypeDeclaration = {
			id: "type.dynamic-object",
			displayName: "coverage.DynamicObject",
			kind: IRTKAggregate([
				{
					name: "value",
					type: IRTInt(32, true),
					mutable: true,
					source: source
				}
			]),
			source: source
		};
		final objectInstance:HxcIRTypeInstance = {
			id: "instance.dynamic-object",
			declarationId: objectType.id,
			arguments: [],
			representation: IRRDirect,
			source: source
		};
		final failure:HxcIRFailureEdge = {
			kind: IRFResultError,
			target: IRFTBlock("result-error"),
			arguments: [],
			cleanup: []
		};
		final instructions:Array<HxcIRInstruction> = [
			instruction("dynamic.01.box", result("value.boxed", IRTDynamic), IRIODynamic(IRDBox("value.int", "dynamic.operation.box-int")), COVERAGE_SOURCE,
				76),
			instruction("dynamic.02.unbox", result("value.unboxed", IRTInt(32, true)),
				IRIODynamic(IRDUnbox("value.boxed", "dynamic.operation.unbox-int", failure)), COVERAGE_SOURCE, 76),
			instruction("dynamic.03.get", result("value.got", IRTDynamic), IRIODynamic(IRDGet("value.receiver", "dynamic.operation.get-field", failure)),
				COVERAGE_SOURCE, 76),
			instruction("dynamic.04.set", result("value.set", IRTDynamic),
				IRIODynamic(IRDSet("value.receiver", "value.member", "dynamic.operation.set-field", failure)), COVERAGE_SOURCE, 76),
			instruction("dynamic.05.call", result("value.called", IRTInt(32, true)),
				IRIODynamic(IRDCall("value.callable", ["value.argument"], "dynamic.operation.call-function", failure)), COVERAGE_SOURCE, 76),
			instruction("dynamic.06.invoke", result("value.invoked", IRTInt(32, true)),
				IRIODynamic(IRDInvoke("value.receiver", ["value.argument"], "dynamic.operation.invoke-method", failure)), COVERAGE_SOURCE, 76),
			instruction("dynamic.07.equal", result("value.equal", IRTBool),
				IRIODynamic(IRDEqual("value.boxed", "value.argument", "dynamic.operation.equal-int")), COVERAGE_SOURCE, 76),
			instruction("dynamic.08.is-null", result("value.dynamic-is-null", IRTBool), IRIODynamic(IRDIsNull("value.boxed")), COVERAGE_SOURCE, 76)
		];
		final rootedValues = [
			"value.receiver",
			"value.member",
			"value.callable",
			"value.argument",
			"value.boxed",
			"value.got",
			"value.set"
		];
		final roots:Array<HxcIRManagedRoot> = [];
		for (valueId in rootedValues)
			roots.push({
				id: 'root.$valueId',
				valueId: valueId,
				projections: [IRMRPDynamicPayload],
				source: source
			});
		final fn:HxcIRFunction = {
			id: "fn.dynamic-contract",
			displayName: "coverage.dynamicContract",
			parameters: [
				parameter("value.int", IRTInt(32, true), COVERAGE_SOURCE, 76),
				parameter("value.receiver", IRTDynamic, COVERAGE_SOURCE, 76),
				parameter("value.member", IRTDynamic, COVERAGE_SOURCE, 76),
				parameter("value.callable", IRTDynamic, COVERAGE_SOURCE, 76),
				parameter("value.argument", IRTDynamic, COVERAGE_SOURCE, 76)
			],
			borrowedClassParameterIds: [],
			borrowedClassLocalIds: [],
			managedRoots: roots,
			locals: [],
			returnType: IRTVoid,
			failureConvention: IRFCInfallible,
			entryBlockId: "entry",
			blocks: [
				{
					id: "entry",
					parameters: [],
					instructions: instructions,
					terminator: terminator(IRTReturn(null, []), COVERAGE_SOURCE, 76),
					source: source
				},
				{
					id: "result-error",
					parameters: [],
					instructions: [],
					terminator: terminator(IRTReturn(null, []), COVERAGE_SOURCE, 76),
					source: source
				}
			],
			cleanupRegions: [],
			source: source
		};
		return {
			schemaVersion: HxcIRValidator.SCHEMA_VERSION,
			dynamicPlan: {
				types: [
					{
						id: "dynamic.type.function",
						typeId: 3,
						sourceType: IRTFunction([IRTInt(32, true)], IRTInt(32, true)),
						category: IRDCFunction,
						storage: IRDSManagedWrapper,
						source: source
					},
					{
						id: "dynamic.type.int",
						typeId: 1,
						sourceType: IRTInt(32, true),
						category: IRDCInt,
						storage: IRDSInlineInt32,
						source: source
					},
					{
						id: "dynamic.type.null",
						typeId: 0,
						category: IRDCNull,
						storage: IRDSInlineNull,
						source: source
					},
					{
						id: "dynamic.type.object",
						typeId: 2,
						sourceType: IRTInstance(objectInstance.id),
						category: IRDCObject,
						storage: IRDSManagedWrapper,
						source: source
					}
				],
				members: [
					{
						id: "dynamic.member.field",
						ownerTypeId: "dynamic.type.object",
						token: 1,
						sourceName: "value",
						kind: IRDMField("dynamic.type.int", true),
						source: source
					},
					{
						id: "dynamic.member.method",
						ownerTypeId: "dynamic.type.object",
						token: 2,
						sourceName: "measure",
						kind: IRDMMethod(["dynamic.shape.int-to-int"]),
						source: source
					}
				],
				callShapes: [
					{
						id: "dynamic.shape.int-to-int",
						parameterTypeIds: ["dynamic.type.int"],
						resultTypeId: "dynamic.type.int",
						source: source
					}
				],
				operations: [
					{id: "dynamic.operation.box-int", kind: IRDOKBox("dynamic.type.int"), source: source},
					{
						id: "dynamic.operation.call-function",
						kind: IRDOKCall("dynamic.type.function", "dynamic.shape.int-to-int"),
						source: source
					},
					{id: "dynamic.operation.equal-int", kind: IRDOKEqual("dynamic.type.int", "dynamic.type.int"), source: source},
					{id: "dynamic.operation.get-field", kind: IRDOKGet("dynamic.member.field"), source: source},
					{
						id: "dynamic.operation.invoke-method",
						kind: IRDOKInvoke("dynamic.member.method", "dynamic.shape.int-to-int"),
						source: source
					},
					{id: "dynamic.operation.set-field", kind: IRDOKSet("dynamic.member.field"), source: source},
					{id: "dynamic.operation.unbox-int", kind: IRDOKUnbox("dynamic.type.int"), source: source}
				]
			},
			dispatch: emptyDispatch(),
			modules: [
				{
					id: "coverage.DynamicContract",
					types: [objectType],
					typeInstances: [objectInstance],
					globals: [],
					functions: [fn],
					source: source
				}
			]
		};
	}

	static function dynamicContractWrongOperationProgram():HxcIRProgram {
		final program = dynamicContractProgram();
		final instructions = program.modules[0].functions[0].blocks[0].instructions;
		final original = instructions[0];
		instructions[0] = {
			id: original.id,
			result: original.result,
			kind: IRIODynamic(IRDBox("value.int", "dynamic.operation.unbox-int")),
			source: original.source
		};
		return program;
	}

	static function dynamicContractMissingRootProgram():HxcIRProgram {
		final program = dynamicContractProgram();
		final roots = program.modules[0].functions[0].managedRoots;
		if (roots == null)
			throw "Dynamic contract fixture lost its roots";
		roots.pop();
		return program;
	}

	static function dynamicContractWrongFailureProgram():HxcIRProgram {
		final program = dynamicContractProgram();
		final wrongFailure:HxcIRFailureEdge = {
			kind: IRFNativeStatus,
			target: IRFTBlock("result-error"),
			arguments: [],
			cleanup: []
		};
		final instructions = program.modules[0].functions[0].blocks[0].instructions;
		final original = instructions[1];
		instructions[1] = {
			id: original.id,
			result: original.result,
			kind: IRIODynamic(IRDUnbox("value.boxed", "dynamic.operation.unbox-int", wrongFailure)),
			source: original.source
		};
		return program;
	}

	static function dynamicContractManagedGlobalProgram():HxcIRProgram {
		final program = dynamicContractProgram();
		program.modules[0].globals.push({
			id: "global.dynamic",
			type: IRTDynamic,
			mutable: true,
			initialization: IRGIUninitialized,
			source: span(COVERAGE_SOURCE, 76)
		});
		return program;
	}

	/**
		Give the call (4) or method call (5) of the contract a Dynamic result.

		A call that boxed its own result would allocate while that result has no
		root, so the validator requires the exact typed result instead.
	**/
	static function dynamicContractBoxedCallResultProgram(index:Int):HxcIRProgram {
		final program = dynamicContractProgram();
		final instructions = program.modules[0].functions[0].blocks[0].instructions;
		final original = instructions[index];
		instructions[index] = {
			id: original.id,
			kind: original.kind,
			result: {id: "value.boxed-by-call", type: IRTDynamic},
			source: original.source
		};
		return program;
	}

	static function genericDynamicConversionProgram():HxcIRProgram {
		final file = "test/negative/GenericDynamicConversion.hx";
		return minimalProgram("invalid.GenericDynamicConversion", [
			instruction("value.one", result("value.one", IRTInt(32, true)), IRIOConstant(IRCInt("1")), file, 2),
			instruction("bad.box", result("value.boxed", IRTDynamic), IRIOConvert("value.one", IRCBox, IRTDynamic, IRIRuntime("dynamic"), null), file, 3)
		], terminator(IRTReturn(null, []), file, 4), [], [], file);
	}

	/**
		Exercise the schema-28 exact-root contract without involving C emission.

		The negative variant deliberately roots an Int. A collector cannot learn
		anything from that address-shaped mistake, so validation must reject it
		before the backend builds a root-slot array.
	**/
	static function managedRootProgram(invalid:Bool):HxcIRProgram {
		final source = span(COVERAGE_SOURCE, 75);
		final managedType:HxcIRTypeDeclaration = {
			id: "type.managed-root-object",
			displayName: "coverage.ManagedRootObject",
			kind: IRTKClass({baseInstanceId: null, fields: [], header: IRCHRuntime("gc")}),
			source: source
		};
		final managedInstance:HxcIRTypeInstance = {
			id: "instance.managed-root-object",
			declarationId: managedType.id,
			arguments: [],
			representation: IRRManaged("gc"),
			source: source
		};
		final parameterType = invalid ? IRTInt(32, true) : IRTPointer(IRTInstance(managedInstance.id), true);
		final fn:HxcIRFunction = {
			id: "fn.managed-root",
			displayName: "coverage.managedRoot",
			parameters: [parameter("parameter.managed", parameterType, COVERAGE_SOURCE, 75)],
			borrowedClassParameterIds: [],
			borrowedClassLocalIds: [],
			managedRoots: [
				{
					id: "root.parameter-managed",
					valueId: "parameter.managed",
					projections: [],
					source: source
				}
			],
			locals: [],
			returnType: IRTVoid,
			failureConvention: IRFCInfallible,
			entryBlockId: "entry",
			blocks: [
				{
					id: "entry",
					parameters: [],
					instructions: [],
					terminator: terminator(IRTReturn(null, []), COVERAGE_SOURCE, 75),
					source: source
				}
			],
			cleanupRegions: [],
			source: source
		};
		return {
			schemaVersion: HxcIRValidator.SCHEMA_VERSION,
			dynamicPlan: emptyDynamic(),
			dispatch: emptyDispatch(),
			modules: [
				{
					id: "coverage.ManagedRoot",
					types: [managedType],
					typeInstances: [managedInstance],
					globals: [],
					functions: [fn],
					source: source
				}
			]
		};
	}

	/** Reject a syntactically typed path that does not belong to its root value. */
	static function invalidManagedRootProjectionProgram():HxcIRProgram {
		final program = managedRootProgram(false);
		final roots = program.modules[0].functions[0].managedRoots;
		if (roots == null || roots.length != 1)
			throw "managed-root fixture lost its one root";
		roots[0].projections.push(IRMRPNullablePayload);
		return program;
	}

	static function coverageTarget():HxcIRFunction {
		return voidFunction("fn.coverage.target", "coverage.IR.target", COVERAGE_SOURCE, 12);
	}

	static function coverageVirtualTarget():HxcIRFunction {
		return {
			id: "fn.coverage.render",
			displayName: "coverage.Object.render",
			parameters: [
				parameter("parameter.self", IRTPointer(IRTInstance("instance.object"), true), COVERAGE_SOURCE, 12),
				parameter("parameter.value", IRTInt(32, true), COVERAGE_SOURCE, 12)
			],
			borrowedClassParameterIds: ["parameter.self"],
			borrowedClassLocalIds: [],
			managedRoots: [],
			locals: [],
			returnType: IRTInt(32, true),
			failureConvention: IRFCInfallible,
			entryBlockId: "entry",
			blocks: [
				{
					id: "entry",
					parameters: [],
					instructions: [],
					terminator: terminator(IRTReturn("parameter.value", []), COVERAGE_SOURCE, 12),
					source: span(COVERAGE_SOURCE, 12)
				}
			],
			cleanupRegions: [],
			source: span(COVERAGE_SOURCE, 12)
		};
	}

	static function coverageThrowFunction():HxcIRFunction {
		return {
			id: "fn.coverage.throw",
			displayName: "coverage.IR.throwValue",
			parameters: [parameter("value.thrown", IRTDynamic, COVERAGE_SOURCE, 14)],
			borrowedClassParameterIds: [],
			borrowedClassLocalIds: [],
			managedRoots: [],
			locals: [],
			returnType: IRTVoid,
			failureConvention: IRFCStatus(IRFException),
			entryBlockId: "entry",
			blocks: [
				{
					id: "entry",
					parameters: [],
					instructions: [],
					terminator: terminator(IRTThrow("value.thrown", {
						kind: IRFException,
						target: IRFTPropagate,
						arguments: [],
						cleanup: []
					}), COVERAGE_SOURCE, 14),
					source: span(COVERAGE_SOURCE, 14)
				}
			],
			cleanupRegions: [],
			source: span(COVERAGE_SOURCE, 14)
		};
	}

	static function coverageFunction():HxcIRFunction {
		final allocationFailure:HxcIRFailureEdge = {
			kind: IRFAllocationFailure,
			target: IRFTPropagate,
			arguments: [],
			cleanup: []
		};
		final nativeFailure:HxcIRFailureEdge = {
			kind: IRFNativeStatus,
			target: IRFTPropagate,
			arguments: [],
			cleanup: []
		};
		final bytesBorrowFailure:HxcIRFailureEdge = {
			kind: IRFNativeStatus,
			target: IRFTAbort,
			arguments: [],
			cleanup: []
		};
		final resultFailure:HxcIRFailureEdge = {
			kind: IRFResultError,
			target: IRFTBlock("result-error"),
			arguments: [],
			cleanup: []
		};
		return {
			id: "fn.coverage",
			displayName: "coverage.IR.coverage",
			parameters: [
				parameter("value.receiver", IRTPointer(IRTInstance("instance.object"), true), COVERAGE_SOURCE, 16),
				parameter("value.interface-parameter", IRTInstance("instance.interface"), COVERAGE_SOURCE, 16),
				parameter("value.callable", IRTFunction([IRTInt(32, true)], IRTInt(32, true)), COVERAGE_SOURCE, 16),
				parameter("value.argument", IRTInt(32, true), COVERAGE_SOURCE, 16),
				parameter("value.float-input", IRTFloat(64), COVERAGE_SOURCE, 16),
				parameter("value.size", IRTAbiInteger(IRAKSize), COVERAGE_SOURCE, 16),
				parameter("value.nullable-reference", IRTNullable(IRTInstance("instance.object"), IRNPointer), COVERAGE_SOURCE, 16),
				parameter("value.bytes", IRTInstance("instance.managed-bytes"), COVERAGE_SOURCE, 16)
			],
			borrowedClassParameterIds: [],
			borrowedInterfaceParameterIds: ["value.interface-parameter"],
			borrowedClassLocalIds: [],
			borrowedInterfaceLocalIds: [],
			managedRoots: [],
			locals: [
				local("local.fixed", IRTFixedArray(IRTInt(32, true), 2, "coverage.Length2"), IRLSAutomatic, IRISUninitialized, COVERAGE_SOURCE, 17),
				local("local.fixed-zero", IRTFixedArray(IRTInt(8, false), 16, "coverage.Length16"), IRLSAutomatic, IRISUninitialized, COVERAGE_SOURCE, 17),
				local("local.span", IRTSpan(IRTInt(32, true), false), IRLSAutomatic, IRISUninitialized, COVERAGE_SOURCE, 17),
				local("local.record", IRTInstance("instance.record"), IRLSAutomatic, IRISUninitialized, COVERAGE_SOURCE, 17),
				local("local.constructed", IRTInstance("instance.constructed"), IRLSAutomatic, IRISUninitialized, COVERAGE_SOURCE, 17),
				local("local.virtual-object", IRTInstance("instance.object"), IRLSAutomatic, IRISUninitialized, COVERAGE_SOURCE, 17),
				local("local.owned", IRTPointer(IRTInstance("instance.object"), false), IRLSAutomatic, IRISUninitialized, COVERAGE_SOURCE, 17)
			],
			returnType: IRTVoid,
			failureConvention: IRFCInfallible,
			entryBlockId: "entry",
			blocks: [
				{
					id: "entry",
					parameters: [],
					instructions: [
						instruction("c00.one", result("value.one", IRTInt(32, true)), IRIOConstant(IRCInt("1")), COVERAGE_SOURCE, 18),
						instruction("c00.string", result("value.string", IRTString), IRIOConstant(IRCString("line\x00é🙂", 11)), COVERAGE_SOURCE, 18),
						instruction("c00.cstring", result("value.cstring", IRTCString), IRIOConstant(IRCCStringLiteral("native-é", 9)), COVERAGE_SOURCE, 18),
						instruction("c00.native-constant", result("value.native-constant", IRTInt(32, true)),
							IRIOConstant(IRCNativeConstant("native.constant.coverage")), COVERAGE_SOURCE, 18),
						instruction("c00.output", null, IRIOCall(call(IRCDRuntime("io", "sys-println-literal"), ["value.string"], IRTVoid,
							{
								kind: IRFNativeStatus,
								target: IRFTAbort,
								arguments: [],
								cleanup: []
							})),
							COVERAGE_SOURCE, 18),
						instruction("c00.fixed", null,
							IRIOInitializeFixedArray(IRPLocal("local.fixed"), ["value.one", "value.one"], IRISUninitialized, IRISInitialized),
							COVERAGE_SOURCE, 18),
						instruction("c00.fixed-zero", null, IRIOZeroInitializeFixedArray(IRPLocal("local.fixed-zero"), IRISUninitialized, IRISInitialized),
							COVERAGE_SOURCE, 18),
						instruction("c00.span", null, IRIOInitializeSpan(IRPLocal("local.span"), IRPLocal("local.fixed"), IRISUninitialized, IRISInitialized),
							COVERAGE_SOURCE, 18),
						instruction("c00.bounds-static", null, IRIOBoundsCheck(IRPLocal("local.span"), "value.one", IRBPStaticProof(2, 1)), COVERAGE_SOURCE,
							18),
						instruction("c00.span-load", result("value.span-one", IRTInt(32, true)), IRIOLoad(IRPIndex(IRPLocal("local.span"), "value.one")),
							COVERAGE_SOURCE, 18),
						instruction("c00.default-initialize", null, IRIODefaultInitialize(IRPLocal("local.constructed"), IRISUninitialized, IRISInitialized),
							COVERAGE_SOURCE, 18),
						instruction("c00.virtual-initialize", null,
							IRIODefaultInitialize(IRPLocal("local.virtual-object"), IRISUninitialized, IRISInitialized), COVERAGE_SOURCE, 18),
						instruction("c00.virtual-bind", null, IRIOBindVirtualTable(IRPLocal("local.virtual-object"), "vtable.coverage.Object"),
							COVERAGE_SOURCE, 18),
						instruction("c00.bounds-checked", null,
							IRIOBoundsCheck(IRPLocal("local.span"), "value.argument", IRBPCheckedAbort("portable", "debug")), COVERAGE_SOURCE, 18),
						instruction("c01.convert", result("value.float", IRTFloat(64)),
							IRIOConvert("value.one", IRCNumericExact, IRTFloat(64), IRIStatic, null), COVERAGE_SOURCE, 19),
						instruction("c01.float32-narrow", result("value.float32", IRTFloat(32)),
							IRIOConvert("value.float-input", IRCNumericRoundBinary32, IRTFloat(32), IRIStatic, null), COVERAGE_SOURCE, 19),
						instruction("c01.float32-widen", result("value.float32-widened", IRTFloat(64)),
							IRIOConvert("value.float32", IRCNumericWidenBinary64, IRTFloat(64), IRIStatic, null), COVERAGE_SOURCE, 19),
						instruction("c01.saturating", result("value.saturated", IRTInt(32, true)),
							IRIOConvert("value.float-input", IRCNumericSaturating, IRTInt(32, true), IRIProgramLocal("hxc.f64.to.i32.saturating"), null),
							COVERAGE_SOURCE, 19),
						instruction("c01.checked", result("value.checked-i8", IRTInt(8, true)),
							IRIOConvert("value.argument", IRCNumericChecked, IRTInt(8, true), IRIProgramLocal("hxc.i32.to.i8.checked"), resultFailure),
							COVERAGE_SOURCE, 19),
						instruction("c01.nullable-inject", result("value.nullable-one", IRTNullable(IRTInt(32, true), IRNTagged)),
							IRIOConvert("value.one", IRCNullableInject, IRTNullable(IRTInt(32, true), IRNTagged), IRIStatic, null), COVERAGE_SOURCE, 19),
						instruction("c01.nullable-unwrap", result("value.unwrapped-one", IRTInt(32, true)),
							IRIOConvert("value.nullable-one", IRCNullableUnwrap, IRTInt(32, true), IRIStatic, resultFailure), COVERAGE_SOURCE, 19),
						instruction("c01.box", result("value.boxed", IRTDynamic), IRIODynamic(IRDBox("value.one", "dynamic.operation.box-int")),
							COVERAGE_SOURCE, 19),
						instruction("c01.unbox", result("value.unboxed", IRTInt(32, true)),
							IRIODynamic(IRDUnbox("value.boxed", "dynamic.operation.unbox-int", resultFailure)), COVERAGE_SOURCE, 19),
						instruction("c02.function-reference", result("value.direct-callable", IRTFunction([], IRTVoid)),
							IRIOFunctionReference("fn.coverage.target"), COVERAGE_SOURCE, 20),
						instruction("c02.function-reference-call", null, IRIOCall(call(IRCDClosure("value.direct-callable"), [], IRTVoid)), COVERAGE_SOURCE,
							20),
						instruction("c02.direct", null, IRIOCall(call(IRCDDirect("fn.coverage.target"), [], IRTVoid)), COVERAGE_SOURCE, 20),
						instruction("c02.result-edge", null, IRIOCall(call(IRCDDirect("fn.coverage.target"), [], IRTVoid, resultFailure)), COVERAGE_SOURCE, 20),
						instruction("c02.receiver-check", null, IRIONullCheck("value.receiver", IRNCPCheckedAbort("portable", "debug")), COVERAGE_SOURCE, 20),
						instruction("c02.interface-bind", result("value.interface-receiver", IRTInstance("instance.interface")),
							IRIOConstructInterface("instance.interface", "value.receiver", "itable.coverage.Object"), COVERAGE_SOURCE, 20),
						instruction("c03.virtual", result("value.virtual", IRTInt(32, true)),
							IRIOCall(call(IRCDVirtual("slot.render", "value.receiver"), ["value.argument"], IRTInt(32, true))), COVERAGE_SOURCE, 21),
						instruction("c04.interface", result("value.interface", IRTInt(32, true)),
							IRIOCall(call(IRCDInterface("instance.interface", "slot.measure", "value.interface-receiver"), ["value.argument"],
								IRTInt(32, true))),
							COVERAGE_SOURCE, 22),
						instruction("c05.closure", result("value.closure", IRTInt(32, true)),
							IRIOCall(call(IRCDClosure("value.callable"), ["value.argument"], IRTInt(32, true))), COVERAGE_SOURCE, 23),
						instruction("c06.native", result("value.native", IRTInt(32, true)),
							IRIOCall(call(IRCDNative("native.status"), ["value.argument"], IRTInt(32, true), nativeFailure)), COVERAGE_SOURCE, 24),
						instruction("c06.mutable-buffer-borrow", result("value.mutable-buffer", IRTMutableCStringBuffer),
							IRIOCall(call(IRCDRuntime("bytes", "borrow-mutable-cstring"), ["value.bytes"], IRTMutableCStringBuffer, bytesBorrowFailure)),
							COVERAGE_SOURCE, 24),
						instruction("c06.mutable-buffer-consume", null, IRIOCall(call(IRCDNative("native.mutable-text"), ["value.mutable-buffer"], IRTVoid)),
							COVERAGE_SOURCE, 24),
						instruction("c07.runtime", null, IRIOCall(call(IRCDRuntime("exception", "checkpoint"), [], IRTVoid)), COVERAGE_SOURCE, 25),
						instruction("c08.intrinsic", result("value.intrinsic", IRTInt(32, true)),
							IRIOCall(call(IRCDIntrinsic("haxe.i32.clamp"), ["value.argument"], IRTInt(32, true))), COVERAGE_SOURCE, 26),
						instruction("c09.unary", result("value.negative", IRTInt(32, true)), IRIOUnary("haxe.i32.negate", "value.one", IRIStatic),
							COVERAGE_SOURCE, 27),
						instruction("c10.record", result("value.record", IRTInstance("instance.record")), IRIOConstructAggregate("instance.record",
							[
								{
									name: "x",
									valueId: "value.one"
								}
							]),
							COVERAGE_SOURCE, 28),
						instruction("c10.record-zero", result("value.zero-record", IRTInstance("instance.record")), IRIOZeroAggregate("instance.record"),
							COVERAGE_SOURCE, 28),
						instruction("c10.record-initialize", null,
							IRIOInitialize(IRPLocal("local.record"), "value.record", IRISUninitialized, IRISInitialized), COVERAGE_SOURCE, 28),
						instruction("c10.field-address", result("value.field-address", IRTPointer(IRTInt(32, true), false)),
							IRIOAddress(IRPField(IRPLocal("local.record"), "x")), COVERAGE_SOURCE, 28),
						instruction("c10.field-load", result("value.field-load", IRTInt(32, true)), IRIOLoad(IRPDereference("value.field-address")),
							COVERAGE_SOURCE, 28),
						instruction("c11.project", result("value.projected", IRTInt(32, true)), IRIOProject("value.record", "x"), COVERAGE_SOURCE, 29),
						instruction("c12.tag", result("value.option", IRTInstance("instance.option")),
							IRIOConstructTag("instance.option", "Some", ["value.one"]), COVERAGE_SOURCE, 30),
						instruction("c13.match", result("value.is-some", IRTBool), IRIOMatchTag("value.option", "Some"), COVERAGE_SOURCE, 31),
						instruction("c13.project-tag", result("value.some-payload", IRTInt(32, true)),
							IRIOProjectTag("value.option", "Some", 0, IRTCPCheckedAbort("portable", "debug")), COVERAGE_SOURCE, 31),
						instruction("c14.allocate", result("value.allocation", IRTPointer(IRTInstance("instance.object"), false)),
							IRIOAllocate(IRTInstance("instance.object"), IRAOwned, IRIProgramLocal("helper.allocate-object"), allocationFailure),
							COVERAGE_SOURCE, 32),
						instruction("c15.initialize", null, IRIOInitialize(IRPLocal("local.owned"), "value.allocation", IRISUninitialized, IRISInitialized),
							COVERAGE_SOURCE, 33),
						instruction("c16.retain", null, IRIORetain(IRPLocal("local.owned"), IRIRuntime("object")), COVERAGE_SOURCE, 34),
						instruction("c17.release", null, IRIORelease(IRPLocal("local.owned"), IRIRuntime("object")), COVERAGE_SOURCE, 35),
						instruction("c18.trace", null, IRIOTrace(IRPLocal("local.owned"), IRIRuntime("gc")), COVERAGE_SOURCE, 36),
						instruction("c19.deallocate", null, IRIODeallocate(IRPLocal("local.owned"), IRIProgramLocal("helper.free-object")), COVERAGE_SOURCE,
							37),
						instruction("c20.lifetime", null,
							IRIOLifetime(IRPLocal("local.owned"), IRISInitialized, IRISDestroyed, "explicit deallocation completed"), COVERAGE_SOURCE, 38)
					],
					terminator: terminator(IRTBranch("value.is-some", {
						targetBlockId: "success",
						arguments: ["value.projected"],
						cleanup: []
					}, {
						targetBlockId: "result-error",
						arguments: [],
						cleanup: []
					}), COVERAGE_SOURCE, 38),
					source: span(COVERAGE_SOURCE, 18, 39)
				},
				{
					id: "success",
					parameters: [parameter("value.forwarded", IRTInt(32, true), COVERAGE_SOURCE, 39)],
					instructions: [
						instruction("c20.forwarded", result("value.forwarded-copy", IRTInt(32, true)),
							IRIOUnary("haxe.i32.identity", "value.forwarded", IRIStatic), COVERAGE_SOURCE, 39)
					],
					terminator: terminator(IRTReturn(null, []), COVERAGE_SOURCE, 39),
					source: span(COVERAGE_SOURCE, 39)
				},
				{
					id: "result-error",
					parameters: [],
					instructions: [],
					terminator: terminator(IRTReturn(null, []), COVERAGE_SOURCE, 40),
					source: span(COVERAGE_SOURCE, 40)
				}
			],
			cleanupRegions: [],
			source: span(COVERAGE_SOURCE, 15, 39)
		};
	}

	static function coverageTagSwitchFunction():HxcIRFunction {
		final someEdge:HxcIRBlockEdge = {targetBlockId: "some", arguments: [], cleanup: []};
		final noneEdge:HxcIRBlockEdge = {targetBlockId: "none", arguments: [], cleanup: []};
		return {
			id: "fn.coverage.tag-switch",
			displayName: "coverage.IR.tagSwitch",
			parameters: [
				parameter("value.option-switch", IRTInstance("instance.option"), COVERAGE_SOURCE, 42)
			],
			borrowedClassParameterIds: [],
			borrowedClassLocalIds: [],
			managedRoots: [],
			locals: [],
			returnType: IRTVoid,
			failureConvention: IRFCInfallible,
			entryBlockId: "entry",
			blocks: [
				{
					id: "entry",
					parameters: [],
					instructions: [],
					terminator: terminator(IRTTagSwitch("value.option-switch", [{tagName: "Some", edge: someEdge}, {tagName: "None", edge: noneEdge}], null),
						COVERAGE_SOURCE, 43),
					source: span(COVERAGE_SOURCE, 43)
				},
				{
					id: "some",
					parameters: [],
					instructions: [],
					terminator: terminator(IRTReturn(null, []), COVERAGE_SOURCE, 44),
					source: span(COVERAGE_SOURCE, 44)
				},
				{
					id: "none",
					parameters: [],
					instructions: [],
					terminator: terminator(IRTReturn(null, []), COVERAGE_SOURCE, 45),
					source: span(COVERAGE_SOURCE, 45)
				}
			],
			cleanupRegions: [],
			source: span(COVERAGE_SOURCE, 42, 45)
		};
	}

	/**
	 * Exercise both legal ways to fill one managed conditional carrier.
	 *
	 * The true arm constructs and moves a fresh owner. The false arm receives a
	 * caller-owned value, so it copies and retains that borrow. The join then
	 * moves exactly one owner to the return value.
	 */
	static function managedCarrierFunction():HxcIRFunction {
		return buildManagedCarrierFunction(IRMCARetainBorrowed(IRIProgramLocal("enum-lifecycle:instance.managed-choice:retain")), true,
			"enum-lifecycle:instance.managed-choice:destroy");
	}

	/**
	 * Prove that one lexical carrier can safely serve successive loop iterations.
	 *
	 * Each visit acquires exactly one borrowed String owner, moves it into an
	 * ordinary iteration-local owner, and releases that owner before returning to
	 * the declaration. Re-entering while the carrier is empty or still owned would
	 * remain invalid: only a completed move starts the next dynamic protocol.
	 */
	static function managedCarrierLoopProgram():HxcIRProgram {
		final file = COVERAGE_SOURCE;
		final carrierPlace = IRPLocal("local.loop-carrier");
		final ownerPlace = IRPLocal("local.loop-owner");
		final fn:HxcIRFunction = {
			id: "fn.coverage.managed-carrier-loop",
			displayName: "coverage.IR.managedCarrierLoop",
			parameters: [
				parameter("value.condition", IRTBool, file, 53),
				parameter("value.borrowed", IRTManagedString, file, 53)
			],
			borrowedClassParameterIds: [],
			borrowedClassLocalIds: [],
			managedRoots: [],
			locals: [
				local("local.loop-carrier", IRTManagedString, IRLSAutomatic, IRISUninitialized, file, 54),
				local("local.loop-owner", IRTManagedString, IRLSAutomatic, IRISUninitialized, file, 54)
			],
			returnType: IRTVoid,
			failureConvention: IRFCInfallible,
			entryBlockId: "declare",
			blocks: [
				block("declare", [
					instruction("loop.declare", null, IRIODeclareManagedCarrier(carrierPlace, IRIRuntime("string")), file, 54)
				], IRTBranch("value.condition", edge("true"), edge("false")), file, 54),
				block("true", [
					instruction("loop.acquire-true", null,
						IRIOAcquireManagedCarrier(carrierPlace, "value.borrowed", IRMCARetainBorrowed(IRIRuntime("string"))), file, 55)
				], IRTJump(edge("join")), file, 55),
				block("false", [
					instruction("loop.acquire-false", null,
						IRIOAcquireManagedCarrier(carrierPlace, "value.borrowed", IRMCARetainBorrowed(IRIRuntime("string"))), file, 56)
				], IRTJump(edge("join")), file, 56),
				block("join", [
					instruction("loop.move", result("value.loop-owner", IRTManagedString), IRIOMoveManagedCarrier(carrierPlace), file, 57),
					instruction("loop.owner-initialize", null, IRIOInitialize(ownerPlace, "value.loop-owner", IRISUninitialized, IRISInitialized), file, 57),
					instruction("loop.owner-release", null, IRIORelease(ownerPlace, IRIRuntime("string")), file, 57)
				],
					IRTBranch("value.condition", edge("declare"), edge("exit")), file, 57),
				block("exit", [], IRTReturn(null, []), file, 58)
			],
			cleanupRegions: [],
			source: span(file, 53, 58)
		};
		return {
			schemaVersion: HxcIRValidator.SCHEMA_VERSION,
			dynamicPlan: emptyDynamic(),
			dispatch: emptyDispatch(),
			modules: [
				{
					id: "coverage.ManagedCarrierLoop",
					types: [],
					typeInstances: [],
					globals: [],
					functions: [fn],
					source: span(file, 53, 58)
				}
			]
		};
	}

	/**
		Build one straight-line String ownership handoff and its safety mutations.

		The valid shape retains a borrowed String into a carrier, moves that one
		owner into a normal local, and releases it. Mutations prove a second acquire,
		a second move, and leaving while still owned cannot pass validation merely
		because no branch is present.
	**/
	static function managedStringStraightLineCarrierProgram(mutation:ManagedCarrierLinearMutation):HxcIRProgram {
		final file = "test/hxc_ir/fixtures/ManagedCarrierLinear.hx";
		final carrierPlace = IRPLocal("local.carrier");
		final ownerPlace = IRPLocal("local.owner");
		final instructions:Array<HxcIRInstruction> = [
			instruction("linear.declare", null, IRIODeclareManagedCarrier(carrierPlace, IRIRuntime("string")), file, 2),
			instruction("linear.acquire", null, IRIOAcquireManagedCarrier(carrierPlace, "value.borrowed", IRMCARetainBorrowed(IRIRuntime("string"))), file, 3)
		];
		if (mutation == LinearDuplicateAcquire)
			instructions.push(instruction("linear.acquire-again", null,
				IRIOAcquireManagedCarrier(carrierPlace, "value.borrowed", IRMCARetainBorrowed(IRIRuntime("string"))), file, 4));
		if (mutation != LinearOwnedExit) {
			instructions.push(instruction("linear.move", result("value.owner", IRTManagedString), IRIOMoveManagedCarrier(carrierPlace), file, 5));
			if (mutation == LinearDuplicateMove)
				instructions.push(instruction("linear.move-again", result("value.duplicate", IRTManagedString), IRIOMoveManagedCarrier(carrierPlace), file, 6));
			instructions.push(instruction("linear.owner-initialize", null, IRIOInitialize(ownerPlace, "value.owner", IRISUninitialized, IRISInitialized),
				file, 7));
			instructions.push(instruction("linear.owner-release", null, IRIORelease(ownerPlace, IRIRuntime("string")), file, 8));
		}
		final moduleId = switch mutation {
			case LinearValid: "coverage.ManagedLinearCarrier";
			case LinearDuplicateAcquire: "invalid.ManagedLinearCarrierDuplicateAcquire";
			case LinearDuplicateMove: "invalid.ManagedLinearCarrierDuplicateMove";
			case LinearOwnedExit: "invalid.ManagedLinearCarrierOwnedExit";
		};
		final functionPlan:HxcIRFunction = {
			id: "fn.managed-linear-carrier",
			displayName: moduleId + ".main",
			parameters: [parameter("value.borrowed", IRTManagedString, file, 1)],
			borrowedClassParameterIds: [],
			borrowedClassLocalIds: [],
			managedRoots: [],
			locals: [
				local("local.carrier", IRTManagedString, IRLSAutomatic, IRISUninitialized, file, 2),
				local("local.owner", IRTManagedString, IRLSAutomatic, IRISUninitialized, file, 2)
			],
			returnType: IRTVoid,
			failureConvention: IRFCInfallible,
			entryBlockId: "entry",
			blocks: [block("entry", instructions, IRTReturn(null, []), file, 9)],
			cleanupRegions: [],
			source: span(file, 1, 9)
		};
		return {
			schemaVersion: HxcIRValidator.SCHEMA_VERSION,
			dynamicPlan: emptyDynamic(),
			dispatch: emptyDispatch(),
			modules: [
				{
					id: moduleId,
					types: [],
					typeInstances: [],
					globals: [],
					functions: [functionPlan],
					source: span(file, 1, 9)
				}
			]
		};
	}

	/** Build one carrier fixture so negative cases can alter policy without mutating final fields. */
	static function buildManagedCarrierFunction(borrowedAcquisition:HxcIRManagedCarrierAcquisition, includeBorrowedAcquire:Bool, destroyHelperId:String,
			switchDispatch:Bool = false):HxcIRFunction {
		final file = COVERAGE_SOURCE;
		final choiceType = IRTInstance("instance.managed-choice");
		final borrowedInstructions = if (includeBorrowedAcquire) [
			instruction("managed.acquire-borrowed", null, IRIOAcquireManagedCarrier(IRPLocal("local.managed-result"), "value.borrowed", borrowedAcquisition),
				file, 50)
		] else [];
		return {
			id: "fn.coverage.managed-carrier",
			displayName: "coverage.IR.managedCarrier",
			parameters: [
				parameter("value.condition", IRTBool, file, 47),
				parameter("value.borrowed", choiceType, file, 47),
				parameter("value.bytes", IRTInstance("instance.managed-bytes"), file, 47)
			],
			borrowedClassParameterIds: [],
			borrowedClassLocalIds: [],
			managedRoots: [],
			locals: [
				local("local.managed-result", choiceType, IRLSAutomatic, IRISUninitialized, file, 48)
			],
			returnType: choiceType,
			failureConvention: IRFCInfallible,
			entryBlockId: "entry",
			blocks: [
				block("entry", [
					instruction("managed.declare", null, IRIODeclareManagedCarrier(IRPLocal("local.managed-result"), IRIProgramLocal(destroyHelperId)), file,
						48)
				], switchDispatch ? IRTSwitch("value.condition", [
					{
						value: IRCBool(true),
						edge: edge("fresh")
					}
					],
					edge("borrowed")) : IRTBranch("value.condition", edge("fresh"), edge("borrowed")), file, 48),
				block("fresh", [
					instruction("managed.construct", result("value.fresh", choiceType), IRIOConstructTag("instance.managed-choice", "Text", ["value.bytes"]),
						file, 49),
					instruction("managed.acquire-fresh", null, IRIOAcquireManagedCarrier(IRPLocal("local.managed-result"), "value.fresh", IRMCAMoveFresh),
						file, 49)
				], IRTJump(edge("join")), file, 49),
				block("borrowed", borrowedInstructions, IRTJump(edge("join")), file, 50),
				block("join", [
					instruction("managed.move", result("value.joined", choiceType), IRIOMoveManagedCarrier(IRPLocal("local.managed-result")), file, 51)
				], IRTReturn("value.joined", []), file, 51)
			],
			cleanupRegions: [],
			source: span(file, 47, 51)
		};
	}

	static function missingTerminatorProgram():HxcIRProgram {
		return minimalProgram("invalid.MissingTerminator", [], null, [], [], "test/negative/MissingTerminator.hx");
	}

	static function unknownFunctionReferenceProgram():HxcIRProgram {
		final file = "test/negative/UnknownFunctionReference.hx";
		return minimalProgram("invalid.UnknownFunctionReference", [
			instruction("bad.function-reference", result("value.callable", IRTFunction([], IRTVoid)), IRIOFunctionReference("function.missing"), file, 2)
		], terminator(IRTReturn(null, []), file, 3), [], [], file);
	}

	static function mismatchedFunctionReferenceProgram():HxcIRProgram {
		final file = "test/negative/MismatchedFunctionReference.hx";
		final program = minimalProgram("invalid.MismatchedFunctionReference", [
			instruction("bad.function-reference", result("value.callable", IRTFunction([IRTInt(32, true)], IRTVoid)),
				IRIOFunctionReference("function.target"), file, 2)
		], terminator(IRTReturn(null, []), file, 3), [], [], file);
		program.modules[0].functions.push(voidFunction("function.target", "target", file, 5));
		return program;
	}

	static function useBeforeDefinitionProgram():HxcIRProgram {
		final file = "test/negative/UseBeforeDefinition.hx";
		return minimalProgram("invalid.UseBeforeDefinition", [
			instruction("bad.store", null, IRIOStore(IRPLocal("local.target"), "value.later"), file, 2),
			instruction("bad.constant", result("value.later", IRTInt(32, true)), IRIOConstant(IRCInt("1")), file, 3)
		],
			terminator(IRTReturn(null, []), file, 4), [local("local.target", IRTInt(32, true), IRLSAutomatic, IRISInitialized, file, 1)], [], file);
	}

	static function constantTypeMismatchProgram():HxcIRProgram {
		final file = "test/negative/ConstantTypeMismatch.hx";
		return minimalProgram("invalid.ConstantTypeMismatch", [
			instruction("bad.constant", result("value.bad", IRTInt(32, true)), IRIOConstant(IRCBool(true)), file, 2)
		], terminator(IRTReturn(null, []), file, 3), [], [], file);
	}

	/** An exact node view preserves its source root and cannot forge a GC owner. */
	static function checkCollectorNodeViews(validator:HxcIRValidator):Void {
		final program = collectorNodeViewProgram(NodeViewValid);
		validator.requireValid(program, PROFILE);
		final paths = new HxcIRManagedRootPaths(program).collect(IRTInstance("instance.node-value"));
		if (paths.length != 1 || HxcIRManagedRootPaths.key(paths[0]) != "tag(instance.node-value,Link,0)")
			throw "recursive node root planning lost its finite exact child pointer";
		for (mutation in [NodeViewReverse, NodeViewOtherDeclaration, NodeViewOtherArguments])
			requireInvalidMarker(collectorNodeViewProgram(mutation), "pointer conversion may only preserve its pointee type",
				"collector node view must preserve exact layout and ownership direction");
	}

	/**
		An interface value roots the object behind it, but only through the tables
		of collector-managed classes, and the validator rejects a plan without it.
	**/
	static function checkInterfaceRoots():Void {
		for (expected in [
			{stackClassOnly: false, key: "interface-object(instance.scored,[table.boxed])"},
			{stackClassOnly: true, key: ""}
		]) {
			final program = interfaceParameterProgram(expected.stackClassOnly);
			new HxcIRManagedRootPlanner().run(program);
			final roots = program.modules[0].functions[0].managedRoots;
			final keys = roots == null ? "" : roots.map(root -> HxcIRManagedRootPaths.key(root.projections)).join(";");
			if (keys != expected.key)
				throw 'interface parameter roots were `$keys`, expected `${expected.key}`';
		}
		final missing = "is missing exact root path `interface-object(instance.scored,[table.boxed])`";
		final program = interfaceParameterProgram(false);
		requireInvalidMarker(program, missing, "an interface parameter without its root");
		new HxcIRManagedRootPlanner().run(program);
		for (diagnostic in invalidDiagnostics(program))
			if (diagnostic.indexOf(missing) != -1)
				throw "the validator rejected the planned interface root";
	}

	/**
		One function with an interface parameter. A managed class and a class with
		direct storage implement the interface, or only the direct one does.

		The program is just large enough for root planning. Its method tables are
		empty, so the validator also reports unrelated dispatch problems.
	**/
	static function interfaceParameterProgram(stackClassOnly:Bool):HxcIRProgram {
		final file = "test/hxc_ir/fixtures/InterfaceRoots.hx";
		final source = span(file, 1);
		function table(name:String):HxcIRVirtualTable
			return {
				id: 'table.$name',
				layoutId: "layout.scored",
				classInstanceId: 'instance.$name',
				entries: [],
				source: source
			};
		function type(name:String, kind:HxcIRTypeKind):HxcIRTypeDeclaration
			return {
				id: 'type.$name',
				displayName: name,
				kind: kind,
				source: source
			};
		function instance(name:String, representation:HxcIRRepresentation):HxcIRTypeInstance
			return {
				id: 'instance.$name',
				declarationId: 'type.$name',
				arguments: [],
				representation: representation,
				source: source
			};
		final empty = IRTKClass({baseInstanceId: null, fields: [], header: IRCHNone});
		final base = minimalProgram("interface.roots", [], terminator(IRTReturn(null, []), file, 2), [], [], file);
		final fn = base.modules[0].functions[0];
		fn.parameters.push({
			id: "scored",
			type: IRTInstance("instance.scored"),
			source: source
		});
		return {
			schemaVersion: base.schemaVersion,
			dynamicPlan: base.dynamicPlan,
			dispatch: {
				layouts: [
					{
						id: "layout.scored",
						rootInstanceId: "instance.scored",
						slotIds: [],
						source: source
					}
				],
				slots: [],
				tables: stackClassOnly ? [table("direct")] : [table("boxed"), table("direct")]
			},
			modules: [
				{
					id: "interface.roots",
					types: [type("scored", IRTKReference), type("boxed", empty), type("direct", empty)],
					typeInstances: [
						instance("scored", IRRDirect),
						instance("boxed", IRRManaged("gc")),
						instance("direct", IRRDirect)
					],
					globals: [],
					functions: [fn],
					source: source
				}
			]
		};
	}

	/** Build a pointer view with one recursive tag and independently chosen identities. */
	static function collectorNodeViewProgram(mutation:CollectorNodeViewMutation):HxcIRProgram {
		final file = "test/hxc_ir/fixtures/CollectorNodeView.hx";
		final source = span(file, 1, 8);
		final nodeType = IRTPointer(IRTInstance("instance.node-storage"), true);
		final valueType = IRTPointer(IRTInstance("instance.node-value"), true);
		final fromType = mutation == NodeViewReverse ? valueType : nodeType;
		final toType = mutation == NodeViewReverse ? nodeType : valueType;
		final program = minimalProgram("coverage.CollectorNodeView", [
			instruction("view", result("value.view", toType), IRIOConvert("parameter.node", IRCPointer, toType, IRIStatic, null), file, 2)
		], terminator(IRTReturn(null, []), file, 3), [], [], file);
		final module = program.modules[0];
		module.types.push({
			id: "type.node-value",
			displayName: "NodeValue",
			kind: IRTKTaggedUnion([
				{
					name: "End",
					tagValue: 0,
					payload: [],
					source: source
				},
				{
					name: "Link",
					tagValue: 1,
					payload: [{name: "child", type: nodeType, source: source}],
					source: source
				}
			]),
			source: source
		});
		module.types.push({
			id: "type.other-value",
			displayName: "OtherValue",
			kind: IRTKTaggedUnion([
				{
					name: "End",
					tagValue: 0,
					payload: [],
					source: source
				}
			]),
			source: source
		});
		module.typeInstances.push({
			id: "instance.node-storage",
			declarationId: "type.node-value",
			arguments: [IRTInt(32, true)],
			representation: IRRManaged("gc"),
			source: source
		});
		module.typeInstances.push({
			id: "instance.node-value",
			declarationId: mutation == NodeViewOtherDeclaration ? "type.other-value" : "type.node-value",
			arguments: [mutation == NodeViewOtherArguments ? IRTBool : IRTInt(32, true)],
			representation: IRRTagged,
			source: source
		});
		module.functions[0].parameters.push(parameter("parameter.node", fromType, file, 1));
		new HxcIRManagedRootPlanner().run(program);
		return program;
	}

	/**
		Reject pointer type-punning that does not pass through an opaque context.

		Stack closures erase one exact environment pointer to `void *` and restore
		it after a null check. That narrow C operation must not become permission
		for unrelated HxcIR producers to reinterpret one typed pointer as another.
	**/
	static function incompatiblePointerConversionProgram():HxcIRProgram {
		final file = "test/negative/IncompatiblePointerConversion.hx";
		final integerPointer = IRTPointer(IRTInt(32, true), true);
		final floatPointer = IRTPointer(IRTFloat(64), true);
		return minimalProgram("invalid.IncompatiblePointerConversion", [
			instruction("value.null", result("value.null", integerPointer), IRIOConstant(IRCNull), file, 2),
			instruction("bad.pointer-conversion", result("value.bad", floatPointer), IRIOConvert("value.null", IRCPointer, floatPointer, IRIStatic, null),
				file, 3)
		], terminator(IRTReturn(null, []), file, 4), [], [], file);
	}

	static function nativeConstantAggregateProgram():HxcIRProgram {
		final file = "test/negative/NativeConstantAggregate.hx";
		return aggregateProgram(file, [
			instruction("bad.native-constant", result("value.bad", IRTInstance("instance.record")),
				IRIOConstant(IRCNativeConstant("native.constant.aggregate")), file, 2)
		], [], "invalid.NativeConstantAggregate");
	}

	static function loadTypeMismatchProgram():HxcIRProgram {
		final file = "test/negative/LoadTypeMismatch.hx";
		return minimalProgram("invalid.LoadTypeMismatch", [
			instruction("bad.load", result("value.bad", IRTBool), IRIOLoad(IRPLocal("local.value")), file, 2)
		],
			terminator(IRTReturn(null, []), file, 3), [local("local.value", IRTInt(32, true), IRLSAutomatic, IRISInitialized, file, 1)], [], file);
	}

	static function addressTypeMismatchProgram():HxcIRProgram {
		final file = "test/negative/AddressTypeMismatch.hx";
		return minimalProgram("invalid.AddressTypeMismatch", [
			instruction("bad.address", result("value.bad", IRTPointer(IRTBool, false)), IRIOAddress(IRPLocal("local.value")), file, 2)
		],
			terminator(IRTReturn(null, []), file, 3), [local("local.value", IRTInt(32, true), IRLSAutomatic, IRISInitialized, file, 1)], [], file);
	}

	static function aggregateConstructionMismatchProgram():HxcIRProgram {
		final file = "test/negative/AggregateConstructionMismatch.hx";
		return aggregateProgram(file, [
			instruction("bad.one", result("value.one", IRTInt(32, true)), IRIOConstant(IRCInt("1")), file, 2),
			instruction("bad.truth", result("value.truth", IRTBool), IRIOConstant(IRCBool(true)), file, 3),
			instruction("bad.construct", result("value.record", IRTBool), IRIOConstructAggregate("instance.record", [
				{
					name: "z",
					valueId: "value.one"
				},
				{name: "x", valueId: "value.truth"}
			]), file, 4)
		], [], "invalid.AggregateConstructionMismatch");
	}

	static function aggregateProjectionMismatchProgram():HxcIRProgram {
		final file = "test/negative/AggregateProjectionMismatch.hx";
		return aggregateProgram(file, [
			instruction("bad.one", result("value.one", IRTInt(32, true)), IRIOConstant(IRCInt("1")), file, 2),
			instruction("bad.truth", result("value.truth", IRTBool), IRIOConstant(IRCBool(true)), file, 3),
			instruction("bad.construct", result("value.record", IRTInstance("instance.record")), IRIOConstructAggregate("instance.record",
				[
					{
						name: "x",
						valueId: "value.one"
					},
					{name: "y", valueId: "value.truth"}
				]),
				file, 4),
			instruction("bad.project-type", result("value.projected", IRTBool), IRIOProject("value.record", "x"), file, 5),
			instruction("bad.project-name", result("value.missing", IRTInt(32, true)), IRIOProject("value.record", "z"), file, 6)
		], [], "invalid.AggregateProjectionMismatch");
	}

	static function aggregateFieldPlaceMismatchProgram():HxcIRProgram {
		final file = "test/negative/AggregateFieldPlaceMismatch.hx";
		return aggregateProgram(file, [
			instruction("bad.address", result("value.address", IRTPointer(IRTInt(32, true), false)), IRIOAddress(IRPField(IRPLocal("local.record"), "z")),
				file, 2)
		], [
			local("local.record", IRTInstance("instance.record"), IRLSAutomatic, IRISInitialized, file, 1)
		], "invalid.AggregateFieldPlaceMismatch");
	}

	static function tagConstructionMismatchProgram():HxcIRProgram {
		final file = "test/negative/TagConstructionMismatch.hx";
		return taggedUnionProgram(file, [
			instruction("bad.truth", result("value.truth", IRTBool), IRIOConstant(IRCBool(true)), file, 2),
			instruction("bad.construct", result("value.option", IRTBool), IRIOConstructTag("instance.option", "Some", ["value.truth"]), file, 3)
		], terminator(IRTReturn(null, []), file, 4), "invalid.TagConstructionMismatch");
	}

	static function tagProjectionMismatchProgram():HxcIRProgram {
		final file = "test/negative/TagProjectionMismatch.hx";
		return taggedUnionProgram(file, [
			instruction("bad.one", result("value.one", IRTInt(32, true)), IRIOConstant(IRCInt("1")), file, 2),
			instruction("bad.construct", result("value.option", IRTInstance("instance.option")), IRIOConstructTag("instance.option", "Some", ["value.one"]),
				file, 3),
			instruction("bad.project", result("value.payload", IRTBool), IRIOProjectTag("value.option", "Some", 0, IRTCPCheckedAbort("portable", "debug")),
				file, 4)
		], terminator(IRTReturn(null, []), file, 5), "invalid.TagProjectionMismatch");
	}

	static function nonExhaustiveTagSwitchProgram():HxcIRProgram {
		final file = "test/negative/NonExhaustiveTagSwitch.hx";
		final loopEdge:HxcIRBlockEdge = {targetBlockId: "entry", arguments: [], cleanup: []};
		return taggedUnionProgram(file, [
			instruction("bad.construct", result("value.option", IRTInstance("instance.option")), IRIOConstructTag("instance.option", "None", []), file, 2)
		], terminator(IRTTagSwitch("value.option", [
			{
				tagName: "Some",
				edge: loopEdge
			}
			], null), file, 3), "invalid.NonExhaustiveTagSwitch");
	}

	static function directPayloadRepresentationProgram():HxcIRProgram {
		final file = "test/negative/DirectPayloadRepresentation.hx";
		final program = taggedUnionProgram(file, [], terminator(IRTReturn(null, []), file, 3), "invalid.DirectPayloadRepresentation");
		program.modules[0].typeInstances[0] = {
			id: "instance.option",
			declarationId: "type.option",
			arguments: [],
			representation: IRRDirect,
			source: span(file, 1)
		};
		return program;
	}

	static function orphanVirtualSlotProgram():HxcIRProgram {
		final program = coverageProgram();
		program.dispatch.slots.push({
			id: "slot.zz-orphan",
			ownerInstanceId: "instance.object",
			parameterTypes: [],
			returnType: IRTVoid,
			source: span("test/negative/OrphanVirtualSlot.hx", 1)
		});
		return program;
	}

	static function unknownVirtualImplementationProgram():HxcIRProgram {
		final program = coverageProgram();
		for (table in program.dispatch.tables) {
			if (table.id != "vtable.coverage.Object")
				continue;
			final entry = table.entries[0];
			table.entries[0] = {slotId: entry.slotId, implementationFunctionId: "fn.missing", objectSlotId: null};
			return program;
		}
		throw "coverage virtual table is missing";
	}

	static function unknownInterfaceImplementationProgram():HxcIRProgram {
		final program = coverageProgram();
		for (table in program.dispatch.tables) {
			if (table.id != "itable.coverage.Object")
				continue;
			final entry = table.entries[0];
			table.entries[0] = {slotId: entry.slotId, implementationFunctionId: "fn.missing-interface", objectSlotId: null};
			return program;
		}
		throw "coverage interface table is missing";
	}

	/** An interface entry can read only a class slot from its object, not another interface slot. */
	static function interfaceEntryWithForeignSlotProgram():HxcIRProgram {
		final program = coverageProgram();
		final entries = program.dispatch.tables[0].entries;
		entries[0] = {slotId: entries[0].slotId, implementationFunctionId: entries[0].implementationFunctionId, objectSlotId: "slot.measure"};
		return program;
	}

	/**
		A second table with another body stands for a subclass that overrides the method.

		The first entry stays fixed, so a base-typed value would run the wrong body.
	**/
	static function interfaceEntryIgnoresOverrideProgram():HxcIRProgram {
		final program = coverageProgram();
		program.dispatch.tables.insert(1, {
			id: "itable.coverage.Object.override",
			layoutId: "itable.layout.coverage.Interface",
			classInstanceId: "instance.object",
			entries: [
				{slotId: "slot.measure", implementationFunctionId: "fn.missing-override", objectSlotId: null}
			],
			source: span("test/negative/InterfaceEntryIgnoresOverride.hx", 1)
		});
		return program;
	}

	static function mismatchedInterfaceTableProgram():HxcIRProgram {
		final program = coverageProgram();
		final instructions = coverageEntryInstructions(program);
		for (index in 0...instructions.length) {
			if (instructions[index].id != "c02.interface-bind")
				continue;
			instructions[index] = instruction("c02.interface-bind", result("value.interface-receiver", IRTInstance("instance.interface")),
				IRIOConstructInterface("instance.interface", "value.receiver", "vtable.coverage.Object"), "test/negative/MismatchedInterfaceTable.hx", 1);
			return program;
		}
		throw "coverage interface construction is missing";
	}

	static function mismatchedInterfaceObjectProgram():HxcIRProgram {
		final program = coverageProgram();
		final instructions = coverageEntryInstructions(program);
		for (index in 0...instructions.length) {
			if (instructions[index].id != "c02.interface-bind")
				continue;
			instructions[index] = instruction("c02.interface-bind", result("value.interface-receiver", IRTInstance("instance.interface")),
				IRIOConstructInterface("instance.interface", "value.one", "itable.coverage.Object"), "test/negative/MismatchedInterfaceObject.hx", 1);
			return program;
		}
		throw "coverage interface construction is missing";
	}

	static function mismatchedInterfaceReceiverProgram():HxcIRProgram {
		final program = coverageProgram();
		final instructions = coverageEntryInstructions(program);
		for (index in 0...instructions.length) {
			if (instructions[index].id != "c04.interface")
				continue;
			instructions[index] = instruction("c04.interface", result("value.interface", IRTInt(32, true)),
				IRIOCall(call(IRCDInterface("instance.interface", "slot.measure", "value.receiver"), ["value.argument"], IRTInt(32, true))),
				"test/negative/MismatchedInterfaceReceiver.hx", 1);
			return program;
		}
		throw "coverage interface call is missing";
	}

	/**
		Build one valid child-interface upcast or replace its table mapping.

		The ordinary Haxe type checker proves that a source interface extends its
		parent. HxcIR independently owns the lower-level representation proof:
		every concrete child table must map to the parent table for that same
		object class. Passing `null` keeps the complete valid mapping; a supplied
		array makes focused malformed-program diagnostics deterministic.
	**/
	static function interfaceUpcastProgram(replacement:Null<Array<HxcIRInterfaceUpcastTable>>):HxcIRProgram {
		final file = "test/hxc_ir/fixtures/InterfaceUpcast.hx";
		final program = coverageProgram();
		final module = program.modules[0];
		module.types.push({
			id: "type.parent-interface",
			displayName: "coverage.ParentInterface",
			kind: IRTKReference,
			source: span(file, 1)
		});
		module.typeInstances.push({
			id: "instance.parent-interface",
			declarationId: "type.parent-interface",
			arguments: [],
			representation: IRRDirect,
			source: span(file, 1)
		});
		program.dispatch.layouts.insert(1, {
			id: "itable.layout.coverage.ParentInterface",
			rootInstanceId: "instance.parent-interface",
			slotIds: ["slot.parent-measure"],
			source: span(file, 2)
		});
		program.dispatch.slots.insert(1, {
			id: "slot.parent-measure",
			ownerInstanceId: "instance.parent-interface",
			parameterTypes: [IRTInt(32, true)],
			returnType: IRTInt(32, true),
			source: span(file, 2)
		});
		program.dispatch.tables.insert(1, {
			id: "itable.coverage.Object.parent",
			layoutId: "itable.layout.coverage.ParentInterface",
			classInstanceId: "instance.object",
			entries: [
				{slotId: "slot.parent-measure", implementationFunctionId: "fn.coverage.render", objectSlotId: null}
			],
			source: span(file, 3)
		});
		final tables:Array<HxcIRInterfaceUpcastTable> = replacement == null ? [
			{
				sourceTableId: "itable.coverage.Object",
				targetTableId: "itable.coverage.Object.parent"
			}
		] : replacement;
		final instructions = coverageEntryInstructions(program);
		for (index in 0...instructions.length) {
			if (instructions[index].id != "c02.interface-bind")
				continue;
			instructions.insert(index + 1,
				instruction("c02.interface-upcast", result("value.parent-interface", IRTInstance("instance.parent-interface")),
					IRIOUpcastInterface("value.interface-receiver", "instance.interface", "instance.parent-interface", tables), file, 4));
			return program;
		}
		throw "coverage interface construction is missing";
	}

	/**
		Proves that HxcIR rejects a retained interface before C syntax is built.

		The normal coverage object and its interface implementation both use
		direct storage, which is safe while the interface stays inside one call.
		Adding an interface field makes the object pointer outlive that call. The
		validator must now require collector-managed storage for the field owner
		and for every concrete object that can be stored behind the interface.
	**/
	static function unmanagedRetainedInterfaceProgram():HxcIRProgram {
		final file = "test/negative/UnmanagedRetainedInterface.hx";
		final program = coverageProgram();
		for (type in program.modules[0].types) {
			if (type.id != "type.object")
				continue;
			switch type.kind {
				case IRTKClass(layout):
					layout.fields.push({
						name: "retained",
						type: IRTInstance("instance.interface"),
						mutable: false,
						source: span(file, 1)
					});
					return program;
				case _:
					throw "coverage object is not a class";
			}
		}
		throw "coverage object type is missing";
	}

	static function mismatchedVirtualTableBindProgram():HxcIRProgram {
		final program = coverageProgram();
		final instructions = coverageEntryInstructions(program);
		for (index in 0...instructions.length) {
			if (instructions[index].id == "c00.virtual-bind") {
				instructions[index] = instruction("c00.virtual-bind", null, IRIOBindVirtualTable(IRPLocal("local.record"), "vtable.coverage.Object"),
					"test/negative/MismatchedVirtualTableBind.hx", 1);
				return program;
			}
		}
		throw "coverage virtual-table bind instruction is missing";
	}

	static function uncheckedVirtualCallProgram():HxcIRProgram {
		final program = coverageProgram();
		final instructions = coverageEntryInstructions(program);
		for (index in 0...instructions.length) {
			if (instructions[index].id == "c02.receiver-check") {
				instructions.splice(index, 1);
				return program;
			}
		}
		throw "coverage virtual receiver check instruction is missing";
	}

	static function coverageEntryInstructions(program:HxcIRProgram):Array<HxcIRInstruction> {
		for (fn in program.modules[0].functions) {
			if (fn.id == "fn.coverage") {
				return fn.blocks[0].instructions;
			}
		}
		throw "coverage function is missing";
	}

	static function redundantDefaultTagSwitchProgram():HxcIRProgram {
		final file = "test/negative/RedundantDefaultTagSwitch.hx";
		final loopEdge:HxcIRBlockEdge = {targetBlockId: "entry", arguments: [], cleanup: []};
		return taggedUnionProgram(file, [
			instruction("bad.construct", result("value.option", IRTInstance("instance.option")), IRIOConstructTag("instance.option", "None", []), file, 2)
		], terminator(IRTTagSwitch("value.option", [
			{
				tagName: "Some",
				edge: loopEdge
			},
			{tagName: "None", edge: loopEdge}
			], loopEdge), file, 3), "invalid.RedundantDefaultTagSwitch");
	}

	static function recursiveDirectLayoutProgram():HxcIRProgram {
		final file = "test/negative/RecursiveDirectLayout.hx";
		final program = minimalProgram("invalid.RecursiveDirectLayout", [], terminator(IRTReturn(null, []), file, 4), [], [], file);
		program.modules[0].types.push({
			id: "type.recursive",
			displayName: "invalid.Recursive",
			kind: IRTKTaggedUnion([
				{
					name: "Loop",
					tagValue: 0,
					payload: [{name: "next", type: IRTInstance("instance.recursive"), source: span(file, 1)}],
					source: span(file, 1)
				},
				{
					name: "Stop",
					tagValue: 1,
					payload: [],
					source: span(file, 2)
				}
			]),
			source: span(file, 1, 2)
		});
		program.modules[0].typeInstances.push({
			id: "instance.recursive",
			declarationId: "type.recursive",
			arguments: [],
			representation: IRRTagged,
			source: span(file, 1, 2)
		});
		return program;
	}

	static function uncheckedClassDereferenceProgram():HxcIRProgram {
		final file = "test/negative/UncheckedClassDereference.hx";
		final program = classProgram(file, [
			instruction("bad.load", result("value.field", IRTInt(32, true)), IRIOLoad(IRPField(IRPDereference("value.object"), "value")), file, 3)
		], "invalid.UncheckedClassDereference");
		program.modules[0].functions[0].parameters.push(parameter("value.object", IRTPointer(IRTInstance("instance.class.root"), true), file, 2));
		return program;
	}

	/**
		Prove that a local receiver replacement creates a fresh check identity.

		The pass removes the second check of each immutable loaded value, but it must
		not reuse the proof made before the mutable local receives another object.
	**/
	static function verifyReceiverReassignmentCoalescing(validator:HxcIRValidator):Void {
		final file = "test/hxc_ir/fixtures/ReceiverReassignment.hx";
		final reference = IRTPointer(IRTInstance("instance.class.root"), true);
		final program = classProgram(file, [
			instruction("initialize.selected", null, IRIOInitialize(IRPLocal("local.selected"), "value.first", IRISUninitialized, IRISInitialized), file, 2),
			instruction("load.before", result("value.before", reference), IRIOLoad(IRPLocal("local.selected")), file, 3),
			instruction("check.before.0", null, IRIONullCheck("value.before", IRNCPCheckedAbort("portable", "debug")), file, 3),
			instruction("field.before.0", result("value.field.before.0", IRTInt(32, true)), IRIOLoad(IRPField(IRPDereference("value.before"), "value")), file,
				3),
			instruction("check.before.1", null, IRIONullCheck("value.before", IRNCPCheckedAbort("portable", "debug")), file, 4),
			instruction("field.before.1", result("value.field.before.1", IRTInt(32, true)), IRIOLoad(IRPField(IRPDereference("value.before"), "value")), file,
				4),
			instruction("replace.selected", null, IRIOStore(IRPLocal("local.selected"), "value.second"), file, 5),
			instruction("load.after", result("value.after", reference), IRIOLoad(IRPLocal("local.selected")), file, 6),
			instruction("check.after.0", null, IRIONullCheck("value.after", IRNCPCheckedAbort("portable", "debug")), file, 6),
			instruction("field.after.0", result("value.field.after.0", IRTInt(32, true)), IRIOLoad(IRPField(IRPDereference("value.after"), "value")), file, 6),
			instruction("check.after.1", null, IRIONullCheck("value.after", IRNCPCheckedAbort("portable", "debug")), file, 7),
			instruction("field.after.1", result("value.field.after.1", IRTInt(32, true)), IRIOLoad(IRPField(IRPDereference("value.after"), "value")), file, 7)
		], "valid.ReceiverReassignment");
		final fn = program.modules[0].functions[0];
		fn.parameters.push(parameter("value.first", reference, file, 1));
		fn.parameters.push(parameter("value.second", reference, file, 1));
		fn.locals.push(local("local.selected", reference, IRLSAutomatic, IRISUninitialized, file, 1));
		new CBodyNullCheckCoalescing().run(program);
		validator.requireValid(program, PROFILE);
		var checks = 0;
		for (instruction in fn.blocks[0].instructions)
			switch instruction.kind {
				case IRIONullCheck(_, _):
					checks++;
				case _:
			}
		if (checks != 2)
			throw 'receiver reassignment retained $checks null checks; expected one for each immutable load';
	}

	/**
		Check the storage boundary independently of the optimizer. An indirect store
		can replace the pointer or the Boolean that guards it. A false edge or a
		shared destination can also reach the read with a null pointer. Each guarded
		input must validate, then removing the guard must expose that exact unsafe read.
	**/
	/**
		The saved-predicate fixture for one variant: the entry saves
		`selected != null`, and block `read` reloads `selected` as `after`,
		guards it, and reads its field. `verifySavedPredicate` and
		`verifyUseDef` share it.
	**/
	static function savedPredicateProgram(variant:SavedPredicateCase):HxcIRProgram {
		final file = "test/class_layout/fixtures/saved_predicate/Main.hx";
		final reference = IRTPointer(IRTInstance("instance.class.root"), true);
		final program = classProgram(file, [], "fixture.SavedPredicate");
		final fn = program.modules[0].functions[0];
		fn.parameters.push(parameter("input", reference, file, 1));
		fn.locals.push(local("selected", reference, IRLSAutomatic, IRISUninitialized, file, 2));
		fn.locals.push(local("saved", IRTBool, IRLSAutomatic, IRISUninitialized, file, 3));
		final body = [
			instruction("init.selected", null, IRIOInitialize(IRPLocal("selected"), "input", IRISUninitialized, IRISInitialized), file, 2),
			instruction("load.selected", result("before", reference), IRIOLoad(IRPLocal("selected")), file, 3),
			instruction("literal.null", result("absent", reference), IRIOConstant(IRCNull), file, 3),
			instruction("compare", result("present", IRTBool), IRIOBinary("haxe.class-reference.not-equal", "before", "absent", IRIStatic), file, 3)
		];
		final acrossJoin = variant == AbsentSavesFalse || variant == AbsentSavesTrue;
		if (acrossJoin)
			body.push(instruction("declare.saved", null, IRIODeclareUninitialized(IRPLocal("saved")), file, 3));
		else
			body.push(instruction("init.saved", null, IRIOInitialize(IRPLocal("saved"), "present", IRISUninitialized, IRISInitialized), file, 3));
		switch variant {
			case PointerAliasWrite:
				body.push(instruction("take.address", result("address", IRTPointer(reference, false)), IRIOAddress(IRPLocal("selected")), file, 4));
				body.push(instruction("replace", null, IRIOStore(IRPDereference("address"), "absent"), file, 4));
			case DecisionAliasWrite:
				body.push(instruction("take.address", result("address", IRTPointer(IRTBool, false)), IRIOAddress(IRPLocal("saved")), file, 4));
				body.push(instruction("literal.true", result("yes", IRTBool), IRIOConstant(IRCBool(true)), file, 4));
				body.push(instruction("replace", null, IRIOStore(IRPDereference("address"), "yes"), file, 4));
			case Present | AbsentSavesFalse | AbsentSavesTrue | FalseBranch | BothBranches | ReplacedOnBackedge:
		}
		final load = instruction("load.saved", result("decision", IRTBool), IRIOLoad(IRPLocal("saved")), file, 5);
		if (acrossJoin) {
			// An inlined method can assign one Boolean local in two arms. Only the
			// present arm may supply a true value that protects the later field read.
			fn.parameters.push(parameter("enabled", IRTBool, file, 1));
			fn.blocks[0] = block(fn.entryBlockId, body, IRTBranch("present", edge("present.arm"), edge("absent.arm")), file, 3);
			fn.blocks.push(block("present.arm", [
				instruction("save.enabled", null, IRIOStore(IRPLocal("saved"), "enabled"), file, 4)
			], IRTJump(edge("join")), file, 4));
			fn.blocks.push(block("absent.arm", [
				instruction("fallback", result("literal", IRTBool), IRIOConstant(IRCBool(variant == AbsentSavesTrue)), file, 4),
				instruction("save.fallback", null, IRIOStore(IRPLocal("saved"), "literal"), file, 4)
			], IRTJump(edge("join")), file, 4));
			fn.blocks.push(block("join", [load], IRTBranch("decision", edge("read"), edge("exit")), file, 5));
		} else {
			body.push(load);
			fn.blocks[0] = block(fn.entryBlockId, body,
				IRTBranch("decision", edge(variant == FalseBranch ? "exit" : "read"),
					edge(variant == FalseBranch || variant == BothBranches ? "read" : "exit")),
				file, 5);
		}
		final guard = instruction("field.guard", null, IRIONullCheck("after", IRNCPCheckedAbort("portable", "debug")), file, 6);
		final access = block("read", [
			instruction("reload", result("after", reference), IRIOLoad(IRPLocal("selected")), file, 6),
			guard,
			instruction("read.field", result("answer", IRTInt(32, true)), IRIOLoad(IRPField(IRPDereference("after"), "value")), file, 6)
		],
			variant == ReplacedOnBackedge ? IRTBranch("again", edge("replace"), edge("exit")) : IRTReturn(null, []), file, 6);
		fn.blocks.push(access);
		if (variant == ReplacedOnBackedge) {
			fn.parameters.push(parameter("again", IRTBool, file, 1));
			fn.blocks.push(block("replace", [
				instruction("new.null", result("replacement", reference), IRIOConstant(IRCNull), file, 7),
				instruction("replace.it", null, IRIOStore(IRPLocal("selected"), "replacement"), file, 7)
			], IRTJump(edge("read")), file, 7));
		}
		fn.blocks.push(block("exit", [], IRTReturn(null, []), file, 7));
		return program;
	}

	static function verifySavedPredicate(validator:HxcIRValidator):Void {
		final file = "test/class_layout/fixtures/saved_predicate/Main.hx";
		final cases:Array<SavedPredicateCase> = [
			PointerAliasWrite,
			DecisionAliasWrite,
			FalseBranch,
			BothBranches,
			ReplacedOnBackedge,
			Present,
			AbsentSavesFalse,
			AbsentSavesTrue
		];
		for (variant in cases) {
			final program = savedPredicateProgram(variant);
			final fn = program.modules[0].functions[0];
			final access = [for (node in fn.blocks) if (node.id == "read") node][0];
			final guard = access.instructions[1];
			validator.requireValid(program, PROFILE);
			if (variant == Present) {
				for (policy in [
					{value: IRNCPCheckedAbort("metal", "debug"), marker: "does not match validator profile"},
					{value: IRNCPCheckedAbort("portable", "invalid"), marker: "unknown build mode"}
				]) {
					access.instructions[1] = instruction("field.guard", null, IRIONullCheck("after", policy.value), file, 6);
					new CBodyNullCheckCoalescing().run(program, IRNCPCheckedAbort("portable", "debug"));
					requireInvalidMarker(program, policy.marker, "saved predicate guard policy");
				}
				access.instructions[1] = guard;
			}
			new CBodyNullCheckCoalescing().run(program, IRNCPCheckedAbort("portable", "debug"));
			validator.requireValid(program, PROFILE);
			if (variant == Present || variant == AbsentSavesFalse) {
				if (access.instructions.indexOf(guard) != -1)
					throw "saved true decision retained its redundant field check";
			} else {
				if (!access.instructions.remove(guard))
					throw 'saved decision incorrectly removed the guard in ${variant}';
				requireInvalidMarker(program, "requires a preceding dominating null check", 'saved decision after ${variant}');
			}
		}

		// Two guards in a row before one proven read: removing the second makes
		// the first one "immediately before" the read, so both must go.
		final doubled = savedPredicateProgram(Present);
		final reads = [for (node in doubled.modules[0].functions[0].blocks) if (node.id == "read") node][0];
		reads.instructions.insert(1, instruction("field.guard.first", null, IRIONullCheck("after", IRNCPCheckedAbort("portable", "debug")), file, 6));
		validator.requireValid(doubled, PROFILE);
		final coalescer = new CBodyNullCheckCoalescing();
		coalescer.run(doubled, IRNCPCheckedAbort("portable", "debug"));
		validator.requireValid(doubled, PROFILE);
		if (coalescer.savedFieldChecksRemoved != 2 || reads.instructions.length != 2)
			throw "saved predicate: both repeated guards before one proven read must go, removed " + coalescer.savedFieldChecksRemoved;
	}

	/**
		Pin the saved-predicate flow's single-pass schedule (`IRFSAcyclicCut` in
		`HxcIRDataflow`, haxe_c-oogu.2).

		The entry saves `selected != null` in `saved` and jumps to `head`, which
		branches on `saved` into `read`, a guarded field read of `selected`.
		Nothing in the function ever replaces `selected` or `saved`.

		- When `read` leaves through `exit`, `head` has one forward predecessor,
		  so the true edge proves `selected` present and the guard is redundant.
		- When `read` jumps back to `head`, that edge is retreating: in reverse
		  postorder `read` comes after `head`. The schedule cuts it, so `head`
		  starts from no facts and the guard must stay, even though the loop
		  changes nothing. A fixed-point schedule would prove the read in both
		  shapes. Adopting one would remove this guard and change generated C,
		  so that change must be deliberate and must update this check.
	**/
	static function verifySavedPredicateLoopCut(validator:HxcIRValidator):Void {
		final file = "test/hxc_ir/fixtures/SavedPredicateLoop.hx";
		final reference = IRTPointer(IRTInstance("instance.class.root"), true);
		for (loops in [false, true]) {
			final program = classProgram(file, [], "fixture.SavedPredicateLoop");
			final fn = program.modules[0].functions[0];
			fn.parameters.push(parameter("input", reference, file, 1));
			fn.locals.push(local("selected", reference, IRLSAutomatic, IRISUninitialized, file, 2));
			fn.locals.push(local("saved", IRTBool, IRLSAutomatic, IRISUninitialized, file, 3));
			fn.blocks[0] = block(fn.entryBlockId, [
				instruction("init.selected", null, IRIOInitialize(IRPLocal("selected"), "input", IRISUninitialized, IRISInitialized), file, 2),
				instruction("load.selected", result("before", reference), IRIOLoad(IRPLocal("selected")), file, 3),
				instruction("literal.null", result("absent", reference), IRIOConstant(IRCNull), file, 3),
				instruction("compare", result("present", IRTBool), IRIOBinary("haxe.class-reference.not-equal", "before", "absent", IRIStatic), file, 3),
				instruction("init.saved", null, IRIOInitialize(IRPLocal("saved"), "present", IRISUninitialized, IRISInitialized), file, 3)
			], IRTJump(edge("head")), file, 3);
			fn.blocks.push(block("head", [
				instruction("load.saved", result("decision", IRTBool), IRIOLoad(IRPLocal("saved")), file, 4)
			], IRTBranch("decision", edge("read"), edge("exit")), file, 4));
			final guard = instruction("field.guard", null, IRIONullCheck("after", IRNCPCheckedAbort("portable", "debug")), file, 5);
			final fieldRead = instruction("read.field", result("answer", IRTInt(32, true)), IRIOLoad(IRPField(IRPDereference("after"), "value")), file, 5);
			final access = block("read", [
				instruction("reload", result("after", reference), IRIOLoad(IRPLocal("selected")), file, 5),
				guard,
				fieldRead
			], IRTJump(edge(loops ? "head" : "exit")), file, 5);
			fn.blocks.push(access);
			fn.blocks.push(block("exit", [], IRTReturn(null, []), file, 6));
			validator.requireValid(program, PROFILE);

			final graph = HxcIRBlockGraph.of(fn);
			final flow = new HxcIRSavedPredicateFlow(new HxcIRControlFlowFacts(graph), new HxcIRLocalExposure(fn, graph));
			final proven = flow.fieldValue(fieldRead);
			if (loops && (proven != null || flow.hasProvenFields()))
				throw "saved predicate loop cut: a retreating edge must give `head` an empty join, proved " + proven;
			if (!loops && proven != "after")
				throw "saved predicate loop cut: a forward-only path must prove the read through `after`, proved " + proven;

			new CBodyNullCheckCoalescing().run(program, IRNCPCheckedAbort("portable", "debug"));
			validator.requireValid(program, PROFILE);
			final kept = access.instructions.indexOf(guard) != -1;
			if (kept != loops)
				throw 'saved predicate loop cut: loops=${loops} must ${loops ? "keep" : "remove"} the field guard';
		}
	}

	/**
		Pin the other half of the `IRFSAcyclicCut` join rule: a FORWARD edge from
		a block that published nothing also cuts the join (haxe_c-oogu.2).

		The entry saves `selected != null` in `saved` and branches to `left` and
		`right`. Both jump forward to `head`, which branches on `saved` into
		`read`, a guarded field read of `selected`. Nothing replaces either
		local, so both edges into `head` carry the same saved decision.

		- `clean`: both arms publish, the join keeps the decision, and the guard
		  is redundant.
		- `cleanup`: `right` jumps to `head` through an edge that runs a cleanup,
		  so `right` does not publish.
		- `failure`: `right` holds a call whose failure edge also goes to
		  `head`, so the flow does not visit `right` at all.

		In the last two shapes `right` ranks below `head`, so the edge is not
		retreating; only the "did not publish" rule cuts it. A schedule that
		skipped such an edge instead of cutting would join `left` alone, prove
		the read, and remove a guard that the `right` route still needs.
		`verifyOwnedChildBranches` covers the same rule for the owned-child flow
		with its `failure` and `cleanup` effects.
	**/
	static function verifySavedPredicateUnpublishedJoin(validator:HxcIRValidator):Void {
		final file = "test/hxc_ir/fixtures/SavedPredicateUnpublishedJoin.hx";
		final reference = IRTPointer(IRTInstance("instance.class.root"), true);
		for (shape in ["clean", "cleanup", "failure"]) {
			final program = classProgram(file, [], "fixture.SavedPredicateUnpublishedJoin");
			final fn = program.modules[0].functions[0];
			fn.parameters.push(parameter("input", reference, file, 1));
			fn.parameters.push(parameter("choose", IRTBool, file, 1));
			fn.locals.push(local("selected", reference, IRLSAutomatic, IRISUninitialized, file, 2));
			fn.locals.push(local("saved", IRTBool, IRLSAutomatic, IRISUninitialized, file, 3));
			fn.blocks[0] = block(fn.entryBlockId, [
				instruction("init.selected", null, IRIOInitialize(IRPLocal("selected"), "input", IRISUninitialized, IRISInitialized), file, 2),
				instruction("load.selected", result("before", reference), IRIOLoad(IRPLocal("selected")), file, 3),
				instruction("literal.null", result("absent", reference), IRIOConstant(IRCNull), file, 3),
				instruction("compare", result("present", IRTBool), IRIOBinary("haxe.class-reference.not-equal", "before", "absent", IRIStatic), file, 3),
				instruction("init.saved", null, IRIOInitialize(IRPLocal("saved"), "present", IRISUninitialized, IRISInitialized), file, 3)
			], IRTBranch("choose", edge("left"), edge("right")), file, 3);
			fn.blocks.push(block("left", [], IRTJump(edge("head")), file, 4));
			switch shape {
				case "clean":
					fn.blocks.push(block("right", [], IRTJump(edge("head")), file, 5));
				case "cleanup":
					fn.locals.push(local("cleanup.scratch", IRTInt(32, true), IRLSAutomatic, IRISInitialized, file, 1));
					fn.cleanupRegions.push({
						id: "cleanup.tail",
						parentId: null,
						source: span(file, 5),
						actions: [
							cleanupAction("destroy", IRCADestroy(IRPLocal("cleanup.scratch"), IRISInitialized, IRISDestroyed), file, 5)
						]
					});
					fn.blocks.push(block("right", [], IRTJump({
						targetBlockId: "head",
						arguments: [],
						cleanup: [{regionId: "cleanup.tail", actionId: "destroy"}]
					}), file, 5));
				case "failure":
					program.modules[0].functions.push(voidFunction("fn.unpublished-join.effect", "unpublishedJoinEffect", file, 9, IRFCStatus(IRFException)));
					fn.blocks.push(block("right", [
						instruction("right.failure", null, IRIOCall(call(IRCDDirect("fn.unpublished-join.effect"), [], IRTVoid, {
							kind: IRFException,
							target: IRFTBlock("head"),
							arguments: [],
							cleanup: []
						})), file, 5)
					], IRTJump(edge("head")), file, 5));
				case _:
					throw 'saved predicate unpublished join: unknown shape $shape';
			}
			fn.blocks.push(block("head", [
				instruction("load.saved", result("decision", IRTBool), IRIOLoad(IRPLocal("saved")), file, 6)
			], IRTBranch("decision", edge("read"), edge("exit")), file, 6));
			final guard = instruction("field.guard", null, IRIONullCheck("after", IRNCPCheckedAbort("portable", "debug")), file, 7);
			final fieldRead = instruction("read.field", result("answer", IRTInt(32, true)), IRIOLoad(IRPField(IRPDereference("after"), "value")), file, 7);
			final access = block("read", [
				instruction("reload", result("after", reference), IRIOLoad(IRPLocal("selected")), file, 7),
				guard,
				fieldRead
			], IRTJump(edge("exit")), file, 7);
			fn.blocks.push(access);
			fn.blocks.push(block("exit", [], IRTReturn(null, []), file, 8));
			validator.requireValid(program, PROFILE);

			final clean = shape == "clean";
			final graph = HxcIRBlockGraph.of(fn);
			final flow = new HxcIRSavedPredicateFlow(new HxcIRControlFlowFacts(graph), new HxcIRLocalExposure(fn, graph));
			final proven = flow.fieldValue(fieldRead);
			if (!clean && (proven != null || flow.hasProvenFields()))
				throw 'saved predicate unpublished join: an unpublished forward edge ($shape) must cut `head`, proved $proven';
			if (clean && proven != "after")
				throw "saved predicate unpublished join: two clean arms must prove the read through `after`, proved " + proven;

			new CBodyNullCheckCoalescing().run(program, IRNCPCheckedAbort("portable", "debug"));
			validator.requireValid(program, PROFILE);
			final kept = access.instructions.indexOf(guard) != -1;
			if (kept == clean)
				throw 'saved predicate unpublished join: shape $shape must ${clean ? "remove" : "keep"} the field guard';
		}
	}

	/** Keep the nullable owner guard while proving a staged embedded-child address. */
	static function ownedChildProofProgram():HxcIRProgram {
		final file = "test/hxc_ir/fixtures/OwnedChildProof.hx";
		final child = IRTPointer(IRTInstance("instance.class.root"), true);
		final program = classProgram(file, [
			instruction("parent.check", null, IRIONullCheck("parent", IRNCPCheckedAbort("portable", "debug")), file, 2),
			instruction("child.borrow", result("child.address", IRTPointer(IRTInstance("instance.class.root"), false)),
				IRIOBorrowClassField(IRPField(IRPDereference("parent"), "child")), file, 3),
			instruction("child.inject", result("child.nullable", child), IRIOConvert("child.address", IRCNullableInject, child, IRIStatic, null), file, 3),
			instruction("child.initialize", null, IRIOInitialize(IRPLocal("selected"), "child.nullable", IRISUninitialized, IRISInitialized), file, 3),
			instruction("child.load", result("child.loaded", child), IRIOLoad(IRPLocal("selected")), file, 4),
			instruction("child.check", null, IRIONullCheck("child.loaded", IRNCPCheckedAbort("portable", "debug")), file, 4),
			instruction("child.field", result("answer", IRTInt(32, true)), IRIOLoad(IRPField(IRPDereference("child.loaded"), "value")), file, 4)
		], "valid.OwnedChildProof");
		program.modules[0].types.push({
			id: "type.parent",
			displayName: "Parent",
			kind: IRTKClass({
				baseInstanceId: null,
				fields: [
					{
						name: "child",
						type: IRTInstance("instance.class.root"),
						mutable: false,
						source: span(file, 1)
					}
				],
				header: IRCHNone
			}),
			source: span(file, 1)
		});
		program.modules[0].typeInstances.push({
			id: "instance.parent",
			declarationId: "type.parent",
			arguments: [],
			representation: IRRDirect,
			source: span(file, 1)
		});
		final fn = program.modules[0].functions[0];
		fn.parameters.push(parameter("parent", IRTPointer(IRTInstance("instance.parent"), true), file, 1));
		fn.locals.push(local("selected", child, IRLSAutomatic, IRISUninitialized, file, 1));
		fn.borrowedClassLocalIds.push("selected");
		return program;
	}

	/**
		One nullable local copied from a parameter, checked at its first use,
		then reloaded twice (haxe_c-rl9u.3).

		`variant` adds one hazard between the first and second read:
		`store-null` replaces the local with null, `address` exposes the local's
		address right after initialization, and `separate-block` moves the second
		and third reads into a successor block. With `laterChecks` false, the
		second and third reads have no null check of their own.
	**/
	static function checkedLocalReloadProgram(variant:String, laterChecks:Bool):HxcIRProgram {
		final file = "test/hxc_ir/fixtures/CheckedLocalReload.hx";
		final cell = IRTPointer(IRTInstance("instance.class.root"), true);
		final policy = IRNCPCheckedAbort("portable", "debug");
		final first:Array<HxcIRInstruction> = [];
		final later:Array<HxcIRInstruction> = [];
		first.push(instruction("selected.initialize", null, IRIOInitialize(IRPLocal("selected"), "value", IRISUninitialized, IRISInitialized), file, 2));
		if (variant == "address")
			first.push(instruction("selected.address", result("selected.pointer", IRTPointer(cell, false)), IRIOAddress(IRPLocal("selected")), file, 2));
		function read(name:String, checked:Bool, into:Array<HxcIRInstruction>, line:Int):Void {
			into.push(instruction('$name.load', result('$name.ref', cell), IRIOLoad(IRPLocal("selected")), file, line));
			if (checked)
				into.push(instruction('$name.check', null, IRIONullCheck('$name.ref', policy), file, line));
			into.push(instruction('$name.field', result('$name.value', IRTInt(32, true)), IRIOLoad(IRPField(IRPDereference('$name.ref'), "value")), file,
				line));
		}
		read("first", true, first, 3);
		if (variant == "store-null") {
			first.push(instruction("null.value", result("null.ref", cell), IRIOConstant(IRCNull), file, 4));
			first.push(instruction("selected.clear", null, IRIOStore(IRPLocal("selected"), "null.ref"), file, 4));
		}
		final reloads = variant == "separate-block" ? later : first;
		read("second", laterChecks, reloads, 5);
		if (variant == "policy")
			for (index => node in reloads)
				if (node.id == "second.check")
					reloads[index] = instruction("second.check", null, IRIONullCheck("second.ref", IRNCPCheckedAbort("portable", "release")), file, 5);
		read("third", laterChecks, reloads, 6);
		if (variant == "copy" || variant == "copy-checked") {
			// A proven reload copied into another local must not make that local
			// proven: only explicit checks feed the per-local keys.
			reloads.push(instruction("copy.initialize", null, IRIOInitialize(IRPLocal("copy"), "second.ref", IRISUninitialized, IRISInitialized), file, 7));
			reloads.push(instruction("copy.load", result("copy.ref", cell), IRIOLoad(IRPLocal("copy")), file, 7));
			if (variant == "copy-checked")
				reloads.push(instruction("copy.check", null, IRIONullCheck("copy.ref", policy), file, 7));
			reloads.push(instruction("copy.field", result("copy.value", IRTInt(32, true)), IRIOLoad(IRPField(IRPDereference("copy.ref"), "value")), file, 7));
		}
		final program = classProgram(file, first, "valid.CheckedLocalReload");
		final fn = program.modules[0].functions[0];
		fn.parameters.push(parameter("value", cell, file, 1));
		fn.locals.push(local("selected", cell, IRLSAutomatic, IRISUninitialized, file, 1));
		if (variant == "copy" || variant == "copy-checked")
			fn.locals.push(local("copy", cell, IRLSAutomatic, IRISUninitialized, file, 1));
		if (variant == "separate-block") {
			fn.blocks[0] = block(fn.blocks[0].id, first, IRTJump(edge("reloads")), file, 4);
			fn.blocks.push(block("reloads", later, IRTReturn(null, []), file, 5));
		}
		return program;
	}

	/** The null checks left in one block, by instruction ID. */
	static function remainingNullChecks(program:HxcIRProgram, blockIndex:Int):Array<String> {
		return [
			for (instruction in program.modules[0].functions[0].blocks[blockIndex].instructions)
				if (instruction.kind.match(IRIONullCheck(_, _))) instruction.id
		];
	}

	/**
		A retained null check proves later reloads of the same unchanged local
		non-null within its block; any replacement, exposure, or block boundary
		requires a new check (haxe_c-rl9u.3).
	**/
	static function verifyCheckedLocalReloads(validator:HxcIRValidator):Void {
		final plain = checkedLocalReloadProgram("plain", true);
		validator.requireValid(plain, PROFILE);
		new CBodyNullCheckCoalescing().run(plain);
		validator.requireValid(plain, PROFILE);
		if (remainingNullChecks(plain, 0).join(",") != "first.check")
			throw "checked-local reloads must keep only the first check, kept: " + remainingNullChecks(plain, 0).join(",");
		// The validator reconstructs the proof independently of the coalescer.
		validator.requireValid(checkedLocalReloadProgram("plain", false), PROFILE);

		final marker = "requires a preceding dominating null check";
		requireInvalidMarker(checkedLocalReloadProgram("store-null", false), marker, "store-null reload without a check");
		final cleared = checkedLocalReloadProgram("store-null", true);
		new CBodyNullCheckCoalescing().run(cleared);
		validator.requireValid(cleared, PROFILE);
		if (remainingNullChecks(cleared, 0).join(",") != "first.check,second.check")
			throw "a null store must keep the next check, kept: " + remainingNullChecks(cleared, 0).join(",");

		requireInvalidMarker(checkedLocalReloadProgram("address", false), marker, "address-exposed reload without a check");
		final exposed = checkedLocalReloadProgram("address", true);
		new CBodyNullCheckCoalescing().run(exposed);
		validator.requireValid(exposed, PROFILE);
		if (remainingNullChecks(exposed, 0).join(",") != "first.check,second.check,third.check")
			throw "an address-exposed local must keep every check, kept: " + remainingNullChecks(exposed, 0).join(",");

		requireInvalidMarker(checkedLocalReloadProgram("separate-block", false), marker, "reload in a successor block without a check");
		final successor = checkedLocalReloadProgram("separate-block", true);
		new CBodyNullCheckCoalescing().run(successor);
		validator.requireValid(successor, PROFILE);
		if (remainingNullChecks(successor, 0).join(",") != "first.check" || remainingNullChecks(successor, 1).join(",") != "second.check")
			throw "a successor block must rebuild its own proof, kept: " + remainingNullChecks(successor, 1).join(",");

		// A different policy keeps its check visible; the next same-policy check goes.
		final policies = checkedLocalReloadProgram("policy", true);
		new CBodyNullCheckCoalescing().run(policies);
		validator.requireValid(policies, PROFILE);
		if (remainingNullChecks(policies, 0).join(",") != "first.check,second.check")
			throw "a different policy must keep its check, kept: " + remainingNullChecks(policies, 0).join(",");

		requireInvalidMarker(checkedLocalReloadProgram("copy", false), marker, "copied reload without its own check");
		validator.requireValid(checkedLocalReloadProgram("copy-checked", false), PROFILE);
	}

	/**
		Dominance coalescing as a union over the dominator tree (haxe_c-oogu.2).

		In `entry -> left | right -> join`, a check in `entry` covers the same
		check in `left` and `join`; a check made only in `left` does not reach
		`join`, because the route through `right` skips it; a repeat inside one
		block goes; and a check with another policy stays. `join -> middle -> tail`
		has no check in `middle`, so `tail` proves that facts pass down the whole
		dominator tree, not only from the immediate dominator. Thirty-one other
		checks come first in `entry`, so `input` gets proof number 31 (the sign
		bit of the first 32-bit word) and `other` gets 32 (the second word).
		Only the dominance step removes anything here, and its counter says so.
	**/
	static function verifyDominatorUnionCoalescing(validator:HxcIRValidator):Void {
		final file = "test/hxc_ir/fixtures/DominatorUnion.hx";
		final reference = IRTPointer(IRTInstance("instance.class.root"), true);
		final debug = IRNCPCheckedAbort("portable", "debug");
		final program = classProgram(file, [], "fixture.DominatorUnion");
		final fn = program.modules[0].functions[0];
		final entry:Array<HxcIRInstruction> = [];
		for (number in 0...31) {
			fn.parameters.push(parameter('filler.$number', reference, file, 1));
			entry.push(instruction('entry.filler.$number', null, IRIONullCheck('filler.$number', debug), file, 2));
			entry.push(instruction('entry.filler.$number.again', null, IRIONullCheck('filler.$number', debug), file, 2));
		}
		fn.parameters.push(parameter("input", reference, file, 1));
		fn.parameters.push(parameter("other", reference, file, 1));
		fn.parameters.push(parameter("choose", IRTBool, file, 1));
		entry.push(instruction("entry.input", null, IRIONullCheck("input", debug), file, 2));
		fn.blocks[0] = block(fn.entryBlockId, entry, IRTBranch("choose", edge("left"), edge("right")), file, 2);
		fn.blocks.push(block("left", [
			instruction("left.input", null, IRIONullCheck("input", debug), file, 3),
			instruction("left.other", null, IRIONullCheck("other", debug), file, 3)
		], IRTJump(edge("join")), file, 3));
		fn.blocks.push(block("right", [], IRTJump(edge("join")), file, 4));
		fn.blocks.push(block("join", [
			instruction("join.input", null, IRIONullCheck("input", debug), file, 5),
			instruction("join.other", null, IRIONullCheck("other", debug), file, 5),
			instruction("join.other.again", null, IRIONullCheck("other", debug), file, 6),
			instruction("join.input.release", null, IRIONullCheck("input", IRNCPCheckedAbort("portable", "release")), file, 7)
		], IRTJump(edge("middle")), file, 5));
		fn.blocks.push(block("middle", [], IRTJump(edge("tail")), file, 8));
		fn.blocks.push(block("tail", [
			instruction("tail.input", null, IRIONullCheck("input", debug), file, 9),
			instruction("tail.other", null, IRIONullCheck("other", debug), file, 9)
		], IRTReturn(null, []), file, 9));
		validator.requireValid(program, PROFILE);
		final coalescer = new CBodyNullCheckCoalescing();
		coalescer.run(program);
		validator.requireValid(program, PROFILE);
		if (remainingNullChecks(program, 0).length != 32)
			throw "dominator union: the entry block must keep all 32 checks, kept " + remainingNullChecks(program, 0).length;
		if (remainingNullChecks(program, 1).join(",") != "left.other")
			throw "dominator union: `left` must reuse the entry check of `input`, kept: " + remainingNullChecks(program, 1).join(",");
		if (remainingNullChecks(program, 3).join(",") != "join.other,join.input.release")
			throw "dominator union: `join` must keep the branch-local and other-policy checks only, kept: " + remainingNullChecks(program, 3).join(",");
		if (remainingNullChecks(program, 5).length != 0)
			throw "dominator union: `tail` must inherit both proofs through the check-free `middle`, kept: " + remainingNullChecks(program, 5).join(",");
		final removed = [
			coalescer.ownedChildChecksRemoved,
			coalescer.savedFieldChecksRemoved,
			coalescer.dominanceChecksRemoved,
			coalescer.checkedLocalChecksRemoved
		];
		if (removed.join(",") != "0,0,36,0")
			throw "dominator union: removed-check counters (owned-child, saved-field, dominance, checked-local) must be 0,0,36,0, were " + removed.join(",");
	}

	/**
		A dominating block that can leave early proves nothing for later blocks.

		`entry` strictly dominates `join`, but its call can fail and jump there
		before `entry.input` runs. The check in `join` must therefore stay.
	**/
	static function verifyDominatorUnionFailureJump(validator:HxcIRValidator):Void {
		final file = "test/hxc_ir/fixtures/DominatorUnionFailureJump.hx";
		final reference = IRTPointer(IRTInstance("instance.class.root"), true);
		final debug = IRNCPCheckedAbort("portable", "debug");
		final program = classProgram(file, [], "fixture.DominatorUnionFailureJump");
		final fn = program.modules[0].functions[0];
		program.modules[0].functions.push(voidFunction("fn.dominator-union.effect", "dominatorUnionEffect", file, 9, IRFCStatus(IRFException)));
		fn.parameters.push(parameter("input", reference, file, 1));
		fn.blocks[0] = block(fn.entryBlockId, [
			instruction("entry.failure", null, IRIOCall(call(IRCDDirect("fn.dominator-union.effect"), [], IRTVoid, {
				kind: IRFException,
				target: IRFTBlock("join"),
				arguments: [],
				cleanup: []
			})), file, 2),
			instruction("entry.input", null, IRIONullCheck("input", debug), file, 3)
		], IRTJump(edge("join")), file, 2);
		fn.blocks.push(block("join", [instruction("join.input", null, IRIONullCheck("input", debug), file, 4)], IRTReturn(null, []), file, 4));
		validator.requireValid(program, PROFILE);
		new CBodyNullCheckCoalescing().run(program);
		validator.requireValid(program, PROFILE);
		if (remainingNullChecks(program, 1).join(",") != "join.input")
			throw "dominator union: a failure jump that skips `entry.input` must keep the check in `join`";
	}

	/**
		When malformed input declares one block ID twice, only the last
		declaration is the graph node, so only its checks count as proofs. The
		program is deliberately not validated: the validator rejects it, and this
		pins that coalescing does not credit the shadowed declaration first.
		The second program lists one block object twice, so both positions share
		one instruction list, which must be edited only once.
	**/
	static function verifyDominatorUnionDuplicateBlock():Void {
		final file = "test/hxc_ir/fixtures/DominatorUnionDuplicateBlock.hx";
		final reference = IRTPointer(IRTInstance("instance.class.root"), true);
		final debug = IRNCPCheckedAbort("portable", "debug");
		final program = classProgram(file, [], "fixture.DominatorUnionDuplicateBlock");
		final fn = program.modules[0].functions[0];
		fn.parameters.push(parameter("input", reference, file, 1));
		fn.parameters.push(parameter("other", reference, file, 1));
		fn.blocks[0] = block(fn.entryBlockId, [], IRTJump(edge("twice")), file, 2);
		fn.blocks.push(block("twice", [instruction("shadowed.input", null, IRIONullCheck("input", debug), file, 3)], IRTJump(edge("tail")), file, 3));
		fn.blocks.push(block("twice", [instruction("last.other", null, IRIONullCheck("other", debug), file, 4)], IRTJump(edge("tail")), file, 4));
		fn.blocks.push(block("tail", [
			instruction("tail.input", null, IRIONullCheck("input", debug), file, 5),
			instruction("tail.other", null, IRIONullCheck("other", debug), file, 5)
		], IRTReturn(null, []), file, 5));
		new CBodyNullCheckCoalescing().run(program);
		final shared = classProgram(file, [], "fixture.DominatorUnionSharedBlock");
		final sharedFn = shared.modules[0].functions[0];
		sharedFn.parameters.push(parameter("input", reference, file, 1));
		sharedFn.parameters.push(parameter("other", reference, file, 1));
		sharedFn.blocks[0] = block(sharedFn.entryBlockId, [], IRTJump(edge("same")), file, 6);
		final same = block("same", [
			instruction("same.input", null, IRIONullCheck("input", debug), file, 7),
			instruction("same.input.again", null, IRIONullCheck("input", debug), file, 7),
			instruction("same.other", null, IRIONullCheck("other", debug), file, 7)
		], IRTReturn(null, []), file, 7);
		sharedFn.blocks.push(same);
		sharedFn.blocks.push(same);
		final sharedCoalescer = new CBodyNullCheckCoalescing();
		sharedCoalescer.run(shared);
		if (remainingNullChecks(shared, 1).join(",") != "same.input,same.other" || sharedCoalescer.dominanceChecksRemoved != 1)
			throw "dominator union: one block object listed twice must lose only its repeated check, kept: " + remainingNullChecks(shared, 1).join(",");
		if (remainingNullChecks(program, 3).join(",") != "tail.input")
			throw "dominator union: only the last declaration of a repeated block ID may prove, kept: " + remainingNullChecks(program, 3).join(",");
	}

	/**
		The three null-check analyses share one exposure and identity scan per
		function per pass, and that scan follows the coalescer's edits honestly
		(haxe_c-oogu.2). The function below interests two walking analyses: a
		nullable local with repeated checks (checked-local reloads) and a
		presence test (saved predicates). Each used to walk it separately.
	**/
	static function verifySharedExposure():Void {
		function sharedProgram():HxcIRProgram {
			final program = checkedLocalReloadProgram("plain", true);
			final file = "test/hxc_ir/fixtures/CheckedLocalReload.hx";
			final cell = IRTPointer(IRTInstance("instance.class.root"), true);
			final body = program.modules[0].functions[0].blocks[0].instructions;
			body.push(instruction("presence.null", result("presence.absent", cell), IRIOConstant(IRCNull), file, 8));
			body.push(instruction("presence.test", result("presence.value", IRTBool),
				IRIOBinary("haxe.class-reference.not-equal", "first.ref", "presence.absent", IRIStatic), file, 8));
			return program;
		}
		final fn = sharedProgram().modules[0].functions[0];
		final graph = HxcIRBlockGraph.of(fn);
		final flow = new HxcIRControlFlowFacts(graph);
		final exposure = new HxcIRLocalExposure(fn, graph);
		// No borrow: the owned-child flow stops at its own first filter.
		new HxcIROwnedChildFlow(flow, exposure);
		if (exposure.identityBuilds != 0 || exposure.exposureWalks != 0)
			throw "shared exposure: a function without a borrow must not build owned-child facts";
		new HxcIRSavedPredicateFlow(flow, exposure);
		if (exposure.exposureWalks != 1)
			throw "shared exposure: the saved-predicate flow must make the one walk, made " + exposure.exposureWalks;
		if (!new HxcIRCheckedLocalProofs(exposure).active)
			throw "shared exposure: the checked-local analysis must still find `selected`";
		if (exposure.exposureWalks != 1)
			throw "shared exposure: three analyses must share one walk, made " + exposure.exposureWalks;

		// Removing a null check renumbers instructions but keeps the walk.
		final body = fn.blocks[0].instructions;
		for (index => node in body)
			if (node.id == "third.check") {
				body.splice(index, 1);
				break;
			}
		exposure.requireCurrent();
		if (!new HxcIRCheckedLocalProofs(exposure).active || exposure.exposureWalks != 1 || exposure.identityBuilds != 2)
			throw "shared exposure: a removed null check must rebuild identity only, walks="
				+ exposure.exposureWalks
				+ " builds="
				+ exposure.identityBuilds;

		// Any other edit could change exposure, so the stale facts are refused.
		// The baseline is the first fact request, so each case asks for one first.
		function refuses(label:String, edit:Array<HxcIRInstruction>->Void):Void {
			final edited = sharedProgram().modules[0].functions[0];
			final owner = new HxcIRLocalExposure(edited, HxcIRBlockGraph.of(edited));
			owner.identity();
			edit(edited.blocks[0].instructions);
			var refused = false;
			try {
				owner.requireCurrent();
			} catch (error:haxe.Exception) {
				refused = error.message.indexOf("changed beyond null-check removal") >= 0;
			}
			if (!refused)
				throw "shared exposure: " + label + " must be refused";
		}
		refuses("an added instruction", instructions -> instructions.push(instructions[0]));
		refuses("an equal-content replacement", instructions -> {
			final original = instructions[1];
			instructions[1] = {
				id: original.id,
				result: original.result,
				kind: original.kind,
				source: original.source
			};
		});
		refuses("removing an instruction that is not a null check", instructions -> {
			for (index => node in instructions)
				if (node.id == "first.field") {
					instructions.splice(index, 1);
					break;
				}
		});

		// The coalescer itself walks this function once, where it used to walk
		// twice, and still keeps only the first check of `selected`.
		final coalescer = new CBodyNullCheckCoalescing();
		final coalesced = sharedProgram();
		coalescer.run(coalesced, IRNCPCheckedAbort("portable", "debug"));
		if (coalescer.mostExposureWalks != 1)
			throw "shared exposure: the coalescer must walk a function at most once, made " + coalescer.mostExposureWalks;
		if (coalescer.mostUseDefBuilds != 1)
			throw "shared exposure: one removal phase must build the use-def tables once, built " + coalescer.mostUseDefBuilds;
		if (remainingNullChecks(coalesced, 0).join(",") != "first.check")
			throw "shared exposure: the coalescer must keep only the first check, kept: " + remainingNullChecks(coalesced, 0).join(",");

		// A borrow builds identity without a walk; a target that names no block
		// turns the owned-child flow off.
		function ownedChildFlow(fn:HxcIRFunction):{flow:HxcIROwnedChildFlow, exposure:HxcIRLocalExposure} {
			final graph = HxcIRBlockGraph.of(fn);
			final exposure = new HxcIRLocalExposure(fn, graph);
			return {flow: new HxcIROwnedChildFlow(new HxcIRControlFlowFacts(graph), exposure), exposure: exposure};
		}
		final borrowed = ownedChildFlow(ownedChildDiamond(false).modules[0].functions[0]);
		if (borrowed.exposure.identityBuilds != 1 || borrowed.exposure.exposureWalks != 0 || borrowed.flow.forBlock("entry") == null)
			throw "shared exposure: the owned-child flow must use identity only and stay active";
		final stray = ownedChildDiamond(false).modules[0].functions[0];
		stray.blocks.push(block("stray", [], IRTJump({targetBlockId: "missing", arguments: [], cleanup: []}), "test/hxc_ir/fixtures/OwnedChildBranches.hx", 5));
		if (ownedChildFlow(stray).flow.forBlock("entry") != null)
			throw "shared exposure: a jump to a missing block must turn the owned-child flow off";
	}

	/**
		`HxcIRUseDef` lays out both use-def directions as compressed sparse rows
		and answers which null checks must stay explicit (haxe_c-oogu.2). The
		function below has a value used in two blocks (`first.ref`), a value
		used only by a terminator (`first.value`), and an undefined ID used in
		two blocks (`ghost.ref`), which keeps an extra slot and its facts, so it
		is retained as a string map would retain it. With saved predicates, a
		value whose only other use is the proven field read is not retained,
		and one more use retains it. The exposure that owns the tables rebuilds
		them after a removed null check and reuses them otherwise.
	**/
	static function verifyUseDef():Void {
		final file = "test/hxc_ir/fixtures/CheckedLocalReload.hx";
		final policy = IRNCPCheckedAbort("portable", "debug");
		final fn = checkedLocalReloadProgram("separate-block", true).modules[0].functions[0];
		final reloads = fn.blocks[1].instructions.copy();
		reloads.push(instruction("first.again", result("again.value", IRTInt(32, true)), IRIOLoad(IRPField(IRPDereference("first.ref"), "value")), file, 7));
		reloads.push(instruction("ghost.check", null, IRIONullCheck("ghost.ref", policy), file, 7));
		fn.blocks[1] = block("reloads", reloads, IRTReturn("first.value", []), file, 7);
		fn.blocks.push(block("tail", [instruction("ghost.again", null, IRIONullCheck("ghost.ref", policy), file, 8)], IRTReturn(null, []), file, 8));

		final exposure = new HxcIRLocalExposure(fn, HxcIRBlockGraph.of(fn));
		final uses = exposure.useDef();
		function ints(values:haxe.ds.ReadOnlyArray<Int>):String
			return [for (value in values) Std.string(value)].join(",");
		// Slots: value 0, first.ref 1, first.value 2, second.ref 3, second.value 4,
		// third.ref 5, third.value 6, again.value 7, then undefined ghost.ref 8.
		final layout = [
			ints(uses.operandStart),
			ints(uses.operandValue),
			ints(uses.useStart),
			ints(uses.useInstr)
		].join(" | ");
		final expected = "0,1,1,2,3,3,4,5,5,6,7,8,9,10 | 0,1,1,3,3,5,5,1,8,8 | 0,1,4,5,7,7,9,9,9,11 | 0,2,3,10,-2,5,6,8,9,11,12";
		if (layout != expected || uses.valueCount != 9 || uses.instructionPositions != 13)
			throw "use-def: unexpected CSR layout " + layout;
		if (uses.valueSlot("ghost.ref") != 8 || uses.valueSlot("nothing") != -1)
			throw "use-def: an undefined use needs an extra slot and an unused ID none";
		if (!uses.usedInSeveralBlocks(1) || uses.usedInSeveralBlocks(3) || !uses.hasTerminatorUse(2) || uses.hasTerminatorUse(1))
			throw "use-def: wrong block-level flags";
		final retained = uses.retainedForNullChecks();
		final kept = [
			for (id in [
				"value",
				"first.ref",
				"first.value",
				"second.ref",
				"third.ref",
				"ghost.ref",
				"nothing"
			])
				if (retained.contains(id)) id
		].join(",");
		if (kept != "first.ref,first.value,ghost.ref")
			throw "use-def: retained values must be those used in two blocks or by a terminator, got " + kept;
		if (!retained.contains("ghost.ref"))
			throw "use-def: an undefined ID used in two blocks must be retained";

		// A saved decision authorizes only its own field read: `after` is used
		// by its guard and that read, so it is not retained; one more use of
		// `after` retains it, while the plain answer stays unretained.
		for (extraUse in [false, true]) {
			final saved = savedPredicateProgram(Present).modules[0].functions[0];
			final read = [for (node in saved.blocks) if (node.id == "read") node][0];
			if (extraUse)
				read.instructions.push(instruction("keep.after", null, IRIOStore(IRPLocal("selected"), "after"), file, 6));
			final graph = HxcIRBlockGraph.of(saved);
			final savedExposure = new HxcIRLocalExposure(saved, graph);
			final predicates = new HxcIRSavedPredicateFlow(new HxcIRControlFlowFacts(graph), savedExposure);
			if (predicates.fieldValue(read.instructions[2]) != "after")
				throw "use-def: the saved-predicate fixture must prove the read of `after`";
			final savedUses = savedExposure.useDef();
			if (savedUses.retainedForNullChecks().contains("after"))
				throw "use-def: `after` stays in one block, so the plain answer must not retain it";
			if (savedUses.retainedForNullChecks(predicates).contains("after") != extraUse)
				throw extraUse ? "use-def: a use of `after` other than its saved field read must retain it" : "use-def: the saved field read alone must not retain `after`";
		}
		if (!uses.index.hasUniqueInstructionId("first.check") || uses.index.hasUniqueInstructionId("missing"))
			throw "use-def: wrong unique-ID answers";

		// Within one edit phase the tables are shared; a removed check rebuilds them.
		if (exposure.useDef() != uses || exposure.useDefBuilds != 1)
			throw "use-def: an unchanged function must reuse its tables";
		for (index => node in fn.blocks[1].instructions)
			if (node.id == "second.check") {
				fn.blocks[1].instructions.splice(index, 1);
				break;
			}
		final rebuilt = exposure.useDef();
		final secondRef = rebuilt.valueSlot("second.ref");
		if (rebuilt == uses || exposure.useDefBuilds != 2 || rebuilt.useStart[secondRef + 1] - rebuilt.useStart[secondRef] != 1)
			throw "use-def: a removed null check must rebuild the tables without its use";

		// A repeated instruction ID is not unique, so its check keeps its envelope.
		final repeated = checkedLocalReloadProgram("plain", true).modules[0].functions[0];
		final body = repeated.blocks[0].instructions;
		body.push(instruction("first.check", null, IRIONullCheck("first.ref", policy), file, 8));
		final repeatedUses = new HxcIRLocalExposure(repeated, HxcIRBlockGraph.of(repeated)).useDef();
		if (repeatedUses.index.hasUniqueInstructionId("first.check") || !repeatedUses.index.hasUniqueInstructionId("second.check"))
			throw "use-def: a repeated instruction ID must not count as unique";
	}

	/** A checked parent seeds a local before a diamond, optionally inside a loop. */
	static function ownedChildDiamond(loop:Bool):HxcIRProgram {
		final program = ownedChildProofProgram();
		final fn = program.modules[0].functions[0];
		final file = "test/hxc_ir/fixtures/OwnedChildBranches.hx";
		final child = IRTPointer(IRTInstance("instance.class.root"), true);
		fn.parameters.push(parameter("choose", IRTBool, file, 1));
		fn.parameters.push(parameter("again", IRTBool, file, 1));
		fn.locals.push(local("scalar", IRTInt(32, true), IRLSAutomatic, IRISUninitialized, file, 1));
		final seed = fn.blocks[0].instructions.slice(0, 4);
		seed.push(instruction("scalar.zero", result("zero", IRTInt(32, true)), IRIOConstant(IRCInt("0")), file, 2));
		seed.push(instruction("scalar.initialize", null, IRIOInitialize(IRPLocal("scalar"), "zero", IRISUninitialized, IRISInitialized), file, 2));
		function edge(id:String):HxcIRBlockEdge
			return {targetBlockId: id, arguments: [], cleanup: []};
		function arm(id:String):HxcIRBlock {
			return block(id, [
				instruction(id + ".load", result(id + ".child", child), IRIOLoad(IRPLocal("selected")), file, 3),
				instruction(id + ".check", null, IRIONullCheck(id + ".child", IRNCPCheckedAbort("portable", "debug")), file, 3),
				instruction(id + ".field", result(id + ".answer", IRTInt(32, true)), IRIOLoad(IRPField(IRPDereference(id + ".child"), "value")), file, 3),
				instruction(id + ".scalar", null, IRIOStore(IRPLocal("scalar"), id + ".answer"), file, 3)
			], IRTJump(edge("join")), file, 3);
		}
		fn.blocks.splice(0, fn.blocks.length);
		if (loop) {
			fn.blocks.push(block("entry", [], IRTJump(edge("header")), file, 1));
			fn.blocks.push(block("header", [], IRTBranch("again", edge("seed"), edge("exit")), file, 1));
		}
		fn.blocks.push(block(loop ? "seed" : "entry", seed, IRTBranch("choose", edge("left"), edge("right")), file, 2));
		fn.blocks.push(arm("left"));
		fn.blocks.push(arm("right"));
		fn.blocks.push(block("join", [
			instruction("join.load", result("join.child", child), IRIOLoad(IRPLocal("selected")), file, 4),
			instruction("join.check", null, IRIONullCheck("join.child", IRNCPCheckedAbort("portable", "debug")), file, 4),
			instruction("join.field", result("join.answer", IRTInt(32, true)), IRIOLoad(IRPField(IRPDereference("join.child"), "value")), file, 4)
		], loop ? IRTJump(edge("header")) : IRTReturn(null, []), file, 4));
		if (loop)
			fn.blocks.push(block("exit", [], IRTReturn(null, []), file, 5));
		return program;
	}

	/** Independent branch, loop, mutation and escaping-value contracts for child proofs. */
	static function verifyOwnedChildBranches(validator:HxcIRValidator):Void {
		final file = "test/hxc_ir/fixtures/OwnedChildBranches.hx";
		final child = IRTPointer(IRTInstance("instance.class.root"), true);
		function find(fn:HxcIRFunction, id:String):HxcIRBlock {
			for (block in fn.blocks)
				if (block.id == id)
					return block;
			throw 'missing branch fixture block $id';
		}
		function hasCheck(block:HxcIRBlock, id:String):Bool {
			for (node in block.instructions)
				if (node.id == id)
					return true;
			return false;
		}
		for (loop in [false, true]) {
			final program = ownedChildDiamond(loop);
			final fn = program.modules[0].functions[0];
			validator.requireValid(program, PROFILE);
			for (_ in 0...2) {
				new CBodyNullCheckCoalescing().run(program);
				validator.requireValid(program, PROFILE);
				for (id in ["left", "right", "join"])
					if (hasCheck(find(fn, id), id + ".check"))
						throw 'borrow did not cross diamond $id (loop=$loop)';
				if (!hasCheck(find(fn, loop ? "seed" : "entry"), "parent.check"))
					throw "branch origin witness disappeared";
			}
		}
		final unreachable = ownedChildProofProgram();
		final unreachableFn = unreachable.modules[0].functions[0];
		final unreachableNodes = unreachableFn.blocks[0].instructions;
		unreachableFn.blocks[0] = block("entry", [], IRTReturn(null, []), file, 1);
		unreachableFn.blocks.push(block("orphan", unreachableNodes, IRTReturn(null, []), file, 2));
		validator.requireValid(unreachable, PROFILE);
		for (_ in 0...2) {
			new CBodyNullCheckCoalescing().run(unreachable);
			validator.requireValid(unreachable, PROFILE);
			if (unreachableNodes.length != 6 || !hasCheck(find(unreachableFn, "orphan"), "parent.check"))
				throw "unreachable block lost its local-only checked-child proof";
		}
		for (effect in ["one-sided", "alias", "lifetime", "default", "null-store", "failure", "cleanup"]) {
			final program = ownedChildDiamond(false);
			final fn = program.modules[0].functions[0];
			final right = find(fn, "right");
			final join = find(fn, "join");
			switch effect {
				case "one-sided":
					// Clearing the local on only one incoming route must defeat the meet.
					right.instructions.push(instruction("right.address", result("alias", IRTPointer(child, false)), IRIOAddress(IRPLocal("selected")), file,
						3));
				case "alias":
					right.instructions.push(instruction("right.address", result("alias", IRTPointer(child, false)), IRIOAddress(IRPLocal("selected")), file,
						3));
					right.instructions.push(instruction("right.null", result("nothing", child), IRIOConstant(IRCNull), file, 3));
					right.instructions.push(instruction("right.store", null, IRIOStore(IRPDereference("alias"), "nothing"), file, 3));
				case "lifetime":
					right.instructions.push(instruction("right.lifetime", null, IRIOLifetime(IRPLocal("selected"), IRISInitialized, IRISMoved, "move"), file,
						3));
				case "default":
					right.instructions.push(instruction("right.default", null,
						IRIODefaultInitialize(IRPLocal("selected"), IRISUninitialized, IRISInitialized), file, 3));
				case "null-store":
					right.instructions.push(instruction("right.null", result("nothing", child), IRIOConstant(IRCNull), file, 3));
					right.instructions.push(instruction("right.store", null, IRIOStore(IRPLocal("selected"), "nothing"), file, 3));
				case "failure":
					// Normal and exceptional edges share the SAME source/target pair.
					program.modules[0].functions.push(constantFunction("fn.branch.effect", "effect", "0", 1));
					right.instructions.push(instruction("right.failure", result("failure.result", IRTInt(32, true)),
						IRIOCall(call(IRCDDirect("fn.branch.effect"), [], IRTInt(32, true), {
							kind: IRFException,
							target: IRFTBlock("join"),
							arguments: [],
							cleanup: []
						})), file, 3));
				case "cleanup":
					fn.blocks[2] = block("right", right.instructions,
						IRTBranch("choose", {targetBlockId: "join", arguments: [], cleanup: []},
							{targetBlockId: "join", arguments: [], cleanup: [{regionId: "missing", actionId: "missing"}]}),
						file, 3);
				case _:
					throw "unknown branch barrier";
			}
			if (effect == "one-sided" || effect == "alias")
				validator.requireValid(program, PROFILE);
			new CBodyNullCheckCoalescing().run(program);
			if (!hasCheck(join, "join.check"))
				throw 'branch meet crossed $effect';
			if (effect == "one-sided" || effect == "alias")
				validator.requireValid(program, PROFILE);
			for (index in 0...join.instructions.length)
				if (join.instructions[index].id == "join.check") {
					join.instructions.splice(index, 1);
					break;
				}
			requireInvalidMarker(program, "requires a preceding dominating null check", 'branch missing check after $effect');
		}

		final distinct = ownedChildDiamond(false);
		final distinctFn = distinct.modules[0].functions[0];
		find(distinctFn, "entry").instructions.splice(0, 4);
		for (id in ["left", "right"]) {
			final nodes = find(distinctFn, id).instructions;
			final origins = [
				instruction(id + ".parent", null, IRIONullCheck("parent", IRNCPCheckedAbort("portable", "debug")), file, 2),
				instruction(id + ".borrow", result(id + ".address", IRTPointer(IRTInstance("instance.class.root"), false)),
					IRIOBorrowClassField(IRPField(IRPDereference("parent"), "child")), file, 2),
				instruction(id + ".inject", result(id + ".nullable", child), IRIOConvert(id + ".address", IRCNullableInject, child, IRIStatic, null), file, 2),
				instruction(id + ".initialize", null, IRIOInitialize(IRPLocal("selected"), id + ".nullable", IRISUninitialized, IRISInitialized), file, 2)
			];
			for (index in 0...origins.length)
				nodes.insert(index, origins[index]);
		}
		validator.requireValid(distinct, PROFILE);
		new CBodyNullCheckCoalescing().run(distinct);
		validator.requireValid(distinct, PROFILE);
		final distinctJoin = find(distinctFn, "join");
		if (!hasCheck(distinctJoin, "join.check"))
			throw "join conflated distinct present borrow origins";
		distinctJoin.instructions.splice(1, 1);
		requireInvalidMarker(distinct, "requires a preceding dominating null check", "different retained origins cannot meet");

		final loop = ownedChildDiamond(true);
		final loopFn = loop.modules[0].functions[0];
		final header = find(loopFn, "header");
		header.instructions.push(instruction("header.load", result("header.child", child), IRIOLoad(IRPLocal("selected")), file, 1));
		header.instructions.push(instruction("header.check", null, IRIONullCheck("header.child", IRNCPCheckedAbort("portable", "debug")), file, 1));
		header.instructions.push(instruction("header.field", result("header.answer", IRTInt(32, true)),
			IRIOLoad(IRPField(IRPDereference("header.child"), "value")), file, 1));
		new CBodyNullCheckCoalescing().run(loop);
		if (!hasCheck(header, "header.check"))
			throw "backedge established a loop-header proof";
		header.instructions.splice(1, 1);
		requireInvalidMarker(loop, "requires a preceding dominating null check", "loop header cannot inherit iteration facts");

		final escaped = ownedChildProofProgram();
		final escapedFn = escaped.modules[0].functions[0];
		final entry = escapedFn.blocks[0];
		escapedFn.blocks[0] = block("entry", entry.instructions, IRTJump({targetBlockId: "next", arguments: ["child.loaded"], cleanup: []}), file, 4);
		final next = block("next", [], IRTReturn(null, []), file, 5);
		next.parameters.push(parameter("next.child", child, file, 5));
		escapedFn.blocks.push(next);
		new CBodyNullCheckCoalescing().run(escaped);
		if (!hasCheck(entry, "child.check"))
			throw "edge argument lost its explicit operand check";
		// A direct successor use is malformed in this IR, but its diagnostic and
		// the check that legacy dominance may need must both survive optimization.
		next.instructions.push(instruction("next.field", result("next.answer", IRTInt(32, true)), IRIOLoad(IRPField(IRPDereference("child.loaded"), "value")),
			file, 5));
		new CBodyNullCheckCoalescing().run(escaped);
		if (!hasCheck(entry, "child.check"))
			throw "cross-block SSA use lost its check";
		requireInvalidMarker(escaped, "not available", "direct cross-block operand remains diagnosed");
	}

	/** Keep local proofs across a checked scalar comparison, never across unknown helpers. */
	static function verifyOwnedChildComparisons(validator:HxcIRValidator):Void {
		final file = "test/hxc_ir/fixtures/OwnedChildComparison.hx";
		function find(fn:HxcIRFunction, id:String):HxcIRBlock {
			for (node in fn.blocks)
				if (node.id == id)
					return node;
			throw 'missing comparison fixture block $id';
		}
		function hasCheck(node:HxcIRBlock, id:String):Bool {
			for (item in node.instructions)
				if (item.id == id)
					return true;
			return false;
		}
		function comparison(loop:Bool, variant:String):HxcIRProgram {
			final program = ownedChildDiamond(loop);
			final fn = program.modules[0].functions[0];
			final seed = find(fn, loop ? "seed" : "entry");
			fn.parameters.push(parameter("compare.left", variant == "left-type" ? IRTBool : IRTInt(32, true), file, 1));
			fn.parameters.push(parameter("compare.right", variant == "unsigned-right" ? IRTInt(32, false) : IRTInt(32, true), file, 1));
			final implementation = switch variant {
				case "program-helper" | "valid-helper": IRIProgramLocal("hxc.i32.add.wrapping");
				case "runtime-helper": IRIRuntime("runtime-base");
				case _: IRIStatic;
			};
			final operation = switch variant {
				case "valid-helper": "haxe.i32.add";
				case "unknown": "fixture.unknown-comparison";
				case _: "haxe.i32.less";
			};
			final comparisonResult = variant == "missing-result" ? null : result(variant == "result-id" ? " compare.result " : "compare.result",
				variant == "result-type"
				|| variant == "valid-helper" ? IRTInt(32, true) : IRTBool);
			seed.instructions.push(instruction(variant == "instruction-id" ? " compare " : "compare", comparisonResult,
				IRIOBinary(operation, variant == "missing-operand" ? "not.available" : "compare.left", "compare.right", implementation), file,
				variant == "source-range" ? 0 : 2));
			if (variant == "duplicate-id")
				seed.instructions.push(instruction("compare", result("duplicate.result", IRTBool), IRIOConstant(IRCBool(true)), file, 2));
			if (variant != "valid-helper") {
				final index = fn.blocks.indexOf(seed);
				fn.blocks[index] = block(seed.id, seed.instructions,
					IRTBranch("compare.result", {targetBlockId: "left", arguments: [], cleanup: []}, {targetBlockId: "right", arguments: [], cleanup: []}),
					file, 2);
			}
			return program;
		}
		for (loop in [false, true]) {
			final program = comparison(loop, "valid");
			final fn = program.modules[0].functions[0];
			validator.requireValid(program, PROFILE);
			for (_ in 0...2) {
				new CBodyNullCheckCoalescing().run(program);
				validator.requireValid(program, PROFILE);
				for (id in ["left", "right", "join"])
					if (hasCheck(find(fn, id), id + ".check"))
						throw 'scalar comparison lost child proof at $id (loop=$loop)';
				if (!hasCheck(find(fn, loop ? "seed" : "entry"), "parent.check")
					|| !hasCheck(find(fn, loop ? "seed" : "entry"), "compare"))
					throw "comparison or its parent witness disappeared";
			}
			// Validation must reconstruct the proof even when no optimizer ran.
			final independent = comparison(loop, "valid");
			for (id in ["left", "right", "join"])
				find(independent.modules[0].functions[0], id).instructions.splice(1, 1);
			validator.requireValid(independent, PROFILE);
		}
		for (variant in [
			"left-type",
			"unsigned-right",
			"missing-result",
			"result-type",
			"missing-operand",
			"instruction-id",
			"result-id",
			"source-range",
			"duplicate-id",
			"program-helper",
			"runtime-helper"
		]) {
			final program = comparison(false, variant);
			new CBodyNullCheckCoalescing().run(program);
			for (id in ["left", "right", "join"])
				if (!hasCheck(find(program.modules[0].functions[0], id), id + ".check"))
					throw 'invalid comparison $variant licensed removal at $id';
			requireInvalidMarker(program, variant == "duplicate-id" ? "duplicate" : "signed Int less-than requires", 'invalid comparison $variant');
		}
		for (variant in ["valid-helper", "unknown"]) {
			final program = comparison(false, variant);
			validator.requireValid(program, PROFILE);
			new CBodyNullCheckCoalescing().run(program);
			validator.requireValid(program, PROFILE);
			for (id in ["left", "right", "join"])
				if (!hasCheck(find(program.modules[0].functions[0], id), id + ".check"))
					throw 'unproven operation $variant licensed removal at $id';
			find(program.modules[0].functions[0], "join").instructions.splice(1, 1);
			requireInvalidMarker(program, "requires a preceding dominating null check", 'validator independently rejects proof through $variant');
		}
	}

	/** Find one authored block without depending on optimizer traversal order. */
	static function cleanupFlowBlock(fn:HxcIRFunction, id:String):HxcIRBlock {
		for (node in fn.blocks)
			if (node.id == id)
				return node;
		throw 'missing cleanup-flow block $id';
	}

	/** A terminal cleanup outside the loop does not execute inside its child-use interval. */
	static function ownedChildCleanupFlowProgram():HxcIRProgram {
		final program = ownedChildDiamond(true);
		final fn = program.modules[0].functions[0];
		final file = "test/hxc_ir/fixtures/OwnedChildCleanupFlow.hx";
		fn.locals.push(local("cleanup.scratch", IRTInt(32, true), IRLSAutomatic, IRISInitialized, file, 1));
		fn.cleanupRegions.push({
			id: "cleanup.tail",
			parentId: null,
			source: span(file, 5),
			actions: [
				cleanupAction("destroy", IRCADestroy(IRPLocal("cleanup.scratch"), IRISInitialized, IRISDestroyed), file, 5)
			]
		});
		final exit = cleanupFlowBlock(fn, "exit");
		fn.blocks[fn.blocks.indexOf(exit)] = block("exit", [], IRTReturn(null, [{regionId: "cleanup.tail", actionId: "destroy"}]), file, 5);
		return program;
	}

	/** Cleanup and failure routes each contribute an empty fact set to their join. */
	static function verifyOwnedChildCleanupEdgeCuts(validator:HxcIRValidator):Void {
		final file = "test/hxc_ir/fixtures/OwnedChildCleanupFlow.hx";
		for (kind in ["cleanup", "failure"]) {
			final program = kind == "cleanup" ? ownedChildDiamond(false) : ownedChildCleanupFlowProgram();
			final fn = program.modules[0].functions[0];
			final right = cleanupFlowBlock(fn, "right");
			if (kind == "cleanup") {
				fn.locals.push(local("cleanup.scratch", IRTInt(32, true), IRLSAutomatic, IRISInitialized, file, 1));
				fn.cleanupRegions.push({
					id: "cleanup.tail",
					parentId: null,
					source: span(file, 3),
					actions: [
						cleanupAction("destroy", IRCADestroy(IRPLocal("cleanup.scratch"), IRISInitialized, IRISDestroyed), file, 3)
					]
				});
				// The clean and cleanup routes deliberately share the same target.
				fn.blocks[fn.blocks.indexOf(right)] = block("right", right.instructions, IRTBranch("choose", edge("join"), {
					targetBlockId: "join",
					arguments: [],
					cleanup: [{regionId: "cleanup.tail", actionId: "destroy"}]
				}), file, 3);
			} else {
				program.modules[0].functions.push(voidFunction("fn.cleanup-flow.effect", "cleanupFlowEffect", file, 6, IRFCStatus(IRFException)));
				right.instructions.push(instruction("right.failure", null, IRIOCall(call(IRCDDirect("fn.cleanup-flow.effect"), [], IRTVoid, {
					kind: IRFException,
					target: IRFTBlock("join"),
					arguments: [],
					cleanup: []
				})), file, 3));
			}
			validator.requireValid(program, PROFILE);
			final join = cleanupFlowBlock(fn, "join");
			final required = [for (node in join.instructions) if (node.id == "join.check") node][0];
			for (_ in 0...2) {
				new CBodyNullCheckCoalescing().run(program);
				validator.requireValid(program, PROFILE);
				if (join.instructions.indexOf(required) < 0)
					throw 'owned-child proof crossed $kind edge';
			}
			join.instructions.remove(required);
			requireInvalidMarker(program, "requires a preceding dominating null check", 'cleanup-flow omitted check after $kind');
		}
	}

	/**
		Finally entry can bypass a checked predecessor, including through another block.
		The fallback route installs an independently borrowed, possibly null pointer.
		Ordinary reachability omits this cleanup route, so its checked normal neighbor
		must never supply the missing proof.
	**/
	static function ownedChildFinallyJoin(descendant:Bool):HxcIRProgram {
		final program = ownedChildProofProgram();
		final fn = program.modules[0].functions[0];
		final file = "test/hxc_ir/fixtures/OwnedChildFinallyJoin.hx";
		final child = IRTPointer(IRTInstance("instance.class.root"), true);
		final original = fn.blocks[0].instructions;
		fn.parameters.push(parameter("choose", IRTBool, file, 1));
		fn.parameters.push(parameter("fallback", child, file, 1));
		fn.borrowedClassParameterIds.push("fallback");
		fn.cleanupRegions.push({
			id: "cleanup.finally",
			parentId: null,
			source: span(file, 5),
			actions: [
				cleanupAction("run", IRCAFinally(descendant ? "finally.entry" : "join"), file, 5)
			]
		});
		fn.blocks.splice(0, fn.blocks.length);
		fn.blocks.push(block("entry", [], IRTBranch("choose", edge("checked"), edge("fallback")), file, 1));
		fn.blocks.push(block("checked", original.slice(0, 4), IRTJump(edge("join")), file, 2));
		fn.blocks.push(block("fallback", [
			instruction("fallback.initialize", null, IRIOInitialize(IRPLocal("selected"), "fallback", IRISUninitialized, IRISInitialized), file, 3)
		], IRTReturn(null, [
			{
				regionId: "cleanup.finally",
				actionId: "run"
			}
			]), file, 3));
		if (descendant)
			fn.blocks.push(block("finally.entry", [], IRTJump(edge("join")), file, 4));
		fn.blocks.push(block("join", original.slice(4), IRTReturn(null, []), file, 5));
		return program;
	}

	/** Guarded Finally shapes must validate; omitting their join guard must fail independently. */
	static function verifyOwnedChildFinallyCuts(validator:HxcIRValidator):Void {
		for (descendant in [false, true]) {
			final program = ownedChildFinallyJoin(descendant);
			validator.requireValid(program, PROFILE);
			final join = cleanupFlowBlock(program.modules[0].functions[0], "join");
			final required = [for (node in join.instructions) if (node.id == "child.check") node][0];
			for (_ in 0...2) {
				new CBodyNullCheckCoalescing().run(program);
				validator.requireValid(program, PROFILE);
				if (join.instructions.indexOf(required) < 0)
					throw "Finally route lost its explicit child check";
			}
			join.instructions.remove(required);
			final diagnostics = validator.validate(program, PROFILE);
			if (diagnostics.length == 0)
				throw 'OWNED_CHILD_FINALLY_JOIN_REQUIRES_GUARD descendant=$descendant';
			requireInvalidMarker(program, "requires a preceding dominating null check", 'implicit Finally join descendant=$descendant');
		}
	}

	/** Only child checks disappear; every other instruction, branch and cleanup stays identical. */
	static function verifyOwnedChildCleanupFlow(validator:HxcIRValidator):Void {
		verifyOwnedChildCleanupEdgeCuts(validator);
		verifyOwnedChildFinallyCuts(validator);
		final program = ownedChildCleanupFlowProgram();
		final fn = program.modules[0].functions[0];
		validator.requireValid(program, PROFILE);
		final removals = ["left.check", "right.check", "join.check"];
		final before = [
			for (node in fn.blocks)
				{node: node, instructions: node.instructions.copy(), tail: node.terminator}
		];
		final cleanup = fn.cleanupRegions[0];
		final action = cleanup.actions[0];
		for (_ in 0...2) {
			new CBodyNullCheckCoalescing().run(program);
			validator.requireValid(program, PROFILE);
			for (saved in before) {
				final expected = saved.instructions.filter(node -> removals.indexOf(node.id) == -1);
				if (saved.node.instructions.length != expected.length)
					throw "OWNED_CHILD_CLEANUP_FLOW_EXPECTED_ONLY_PARENT_GUARD";
				for (index in 0...expected.length)
					if (saved.node.instructions[index] != expected[index])
						throw "cleanup flow changed a retained instruction";
				if (saved.node.terminator != saved.tail)
					throw "cleanup flow changed a branch or cleanup edge";
			}
			if (fn.cleanupRegions[0] != cleanup || cleanup.actions[0] != action)
				throw "cleanup flow changed cleanup metadata";
		}
		// Check validator authority without relying on the optimizer to remove nodes.
		final independent = ownedChildCleanupFlowProgram();
		for (node in independent.modules[0].functions[0].blocks)
			for (instruction in node.instructions.copy())
				if (removals.indexOf(instruction.id) != -1)
					node.instructions.remove(instruction);
		validator.requireValid(independent, PROFILE);
	}

	/** Add terminal cleanup to the same independently validated child-borrow fixture. */
	static function ownedChildCleanupProgram(?strategy:HxcIRExceptionStrategy):HxcIRProgram {
		final seed = ownedChildProofProgram();
		final original = seed.modules[0].functions[0];
		final file = "test/hxc_ir/fixtures/OwnedChildProof.hx";
		final program = minimalProgram("valid.OwnedChildCleanup", original.blocks[0].instructions,
			terminator(IRTReturn(null, [{regionId: "cleanup.tail", actionId: "release"}]), file, 5), original.locals, [
			{
				id: "cleanup.tail",
				parentId: null,
				actions: [
					cleanupAction("release", IRCARelease(IRPLocal("scratch"), IRIProgramLocal("helper.release")), file, 5)
				],
				source: span(file, 5)
			}
		], file, null, null, strategy);
		for (type in seed.modules[0].types)
			program.modules[0].types.push(type);
		for (instance in seed.modules[0].typeInstances)
			program.modules[0].typeInstances.push(instance);
		final fn = program.modules[0].functions[0];
		for (parameter in original.parameters)
			fn.parameters.push(parameter);
		fn.borrowedClassLocalIds.push("selected");
		fn.locals.push(local("scratch", IRTPointer(IRTVoid, true), IRLSAutomatic, IRISInitialized, file, 1));
		return program;
	}

	/** Cleanup follows the last use; it never grants a new lifetime or alias proof. */
	static function verifyOwnedChildCleanup(validator:HxcIRValidator):Void {
		final file = "test/hxc_ir/fixtures/OwnedChildProof.hx";
		final positive = ownedChildCleanupProgram();
		final fn = positive.modules[0].functions[0];
		final action = fn.cleanupRegions[0].actions[0];
		final tail = fn.blocks[0].terminator;
		validator.requireValid(positive, PROFILE);
		for (_ in 0...2) {
			new CBodyNullCheckCoalescing().run(positive);
			validator.requireValid(positive, PROFILE);
			final nodes = fn.blocks[0].instructions;
			if (nodes.length != 6
				|| nodes[0].id != "parent.check"
				|| fn.cleanupRegions[0].actions[0] != action
				|| fn.blocks[0].terminator != tail)
				throw "terminal cleanup must preserve the parent witness and exact cleanup while removing the child guard";
		}
		// Metadata alone does not invalidate a borrow before terminal cleanup.
		// Inline effects below occur before the parent check and fresh borrow.
		// Implicit finally/setjmp entries remain excluded from the shared proof.
		// These shape controls do not claim that malformed metadata is executable;
		// the independent malformed-cleanup assertions below retain that boundary.
		for (variant in [
			"finally",
			"inline-cleanup",
			"failure-cleanup",
			"failure-propagate",
			"borrowed",
			"multiple-blocks",
			"non-return",
			"exception",
			"setjmp",
			"field-place"
		]) {
			final guarded = ownedChildCleanupProgram(variant == "exception" ? IRESContainedRuntime : null);
			final target = guarded.modules[0].functions[0];
			final nodes = target.blocks[0].instructions;
			switch variant {
				case "finally":
					target.cleanupRegions[0].actions[0] = cleanupAction("release", IRCAFinally("entry"), file, 5);
				case "inline-cleanup":
					nodes.insert(0, instruction("inline.cleanup", null, IRIOException(IRECleanupRun("cleanup.tail")), file, 1));
				case "failure-cleanup" | "failure-propagate":
					nodes.insert(0, instruction("may.fail", result("allocated", IRTPointer(IRTVoid, true)), IRIOAllocate(IRTVoid, IRAOwned, IRIStatic, {
						kind: IRFAllocationFailure,
						target: variant == "failure-propagate" ? IRFTPropagate : IRFTAbort,
						arguments: [],
						cleanup: variant == "failure-cleanup" ? [
							{
								regionId: "cleanup.tail",
								actionId: "release"
							}
						] : []
					}), file, 1));
				case "borrowed":
					target.cleanupRegions[0].actions[0] = cleanupAction("release", IRCARelease(IRPLocal("selected"), IRIStatic), file, 5);
				case "multiple-blocks":
					target.blocks.push(block("other", [], IRTReturn(null, []), file, 6));
				case "non-return":
					target.blocks[0] = block("entry", nodes, IRTUnreachable, file, 5);
				case "exception":
				case "setjmp":
					nodes.insert(0,
						instruction("unmodeled.setjmp", result("jump.result", IRTInt(32, true)), IRIOException(IREFrameSetJmp("unmodeled.region")), file, 1));
				case "field-place":
					target.cleanupRegions[0].actions[0] = cleanupAction("release", IRCARelease(IRPField(IRPLocal("scratch"), "field"), IRIStatic), file, 5);
				case _:
					throw "unknown cleanup boundary";
			}
			new CBodyNullCheckCoalescing().run(guarded);
			final expectedChecks = switch variant {
				case "finally" | "exception" | "setjmp": 1;
				case _: 0;
			};
			if (nodes.filter(node -> node.id == "child.check").length != expectedChecks)
				throw 'owned-child cleanup proof disagrees with effect order for $variant';
		}
		for (barrier in ["call", "lifetime", "alias"]) {
			final guarded = ownedChildCleanupProgram();
			final target = guarded.modules[0].functions[0];
			final nodes = target.blocks[0].instructions;
			final child = IRTPointer(IRTInstance("instance.class.root"), true);
			switch barrier {
				case "call":
					guarded.modules[0].functions.push(constantFunction("fn.barrier", "barrier", "0", 1));
					nodes.insert(4,
						instruction("effect.call", result("effect.result", IRTInt(32, true)), IRIOCall(call(IRCDDirect("fn.barrier"), [], IRTInt(32, true))),
							file, 4));
				case "lifetime":
					nodes.insert(4, instruction("effect.lifetime", null, IRIOLifetime(IRPLocal("selected"), IRISInitialized, IRISMoved, "move"), file, 4));
				case "alias":
					nodes.insert(4, instruction("alias.address", result("alias", IRTPointer(child, false)), IRIOAddress(IRPLocal("selected")), file, 4));
					nodes.insert(5, instruction("alias.null", result("nothing", child), IRIOConstant(IRCNull), file, 4));
					nodes.insert(6, instruction("alias.store", null, IRIOStore(IRPDereference("alias"), "nothing"), file, 4));
				case _:
					throw "unknown cleanup proof barrier";
			}
			if (barrier != "lifetime")
				validator.requireValid(guarded, PROFILE);
			new CBodyNullCheckCoalescing().run(guarded);
			final checks = nodes.filter(node -> node.id == "child.check");
			if (checks.length != 1)
				throw 'terminal cleanup incorrectly proved a fresh load after $barrier';
			nodes.remove(checks[0]);
			requireInvalidMarker(guarded, "requires a preceding dominating null check", 'terminal cleanup after $barrier');
		}

		for (variant in ["place", "reference", "state", "type", "span", "id", "order"]) {
			final bad = ownedChildCleanupProgram();
			final target = bad.modules[0].functions[0];
			final actions = target.cleanupRegions[0].actions;
			final marker = switch variant {
				case "place":
					actions[0] = cleanupAction("release", IRCARelease(IRPDereference("child.loaded"), IRIStatic), file, 5);
					"cleanup actions require a stable local/global place";
				case "reference":
					target.blocks[0] = block("entry", target.blocks[0].instructions, IRTReturn(null, [{regionId: "cleanup.tail", actionId: "missing"}]), file,
						5);
					"cleanup step refers to unknown action";
				case "state":
					actions[0] = cleanupAction("release", IRCADestroy(IRPLocal("scratch"), IRISInitialized, IRISMoved), file, 5);
					"destroy cleanup must end in destroyed state";
				case "type":
					actions[0] = cleanupAction("release", IRCARelease(IRPLocal("scratch"), IRIRuntime("array")), file, 5);
					"array release cleanup requires a managed Array place";
				case "span":
					actions[0] = {
						id: "release",
						idempotence: IRCExactlyOnce,
						kind: actions[0].kind,
						source: new HxcSourceSpan(file, 0, 1, 0, 1)
					};
					"source line and column values must be one-based";
				case "id":
					actions[0] = cleanupAction(" bad ", actions[0].kind, file, 5);
					"stable identifier";
				case "order":
					actions.push(cleanupAction("second", IRCARelease(IRPLocal("scratch"), IRIStatic), file, 5));
					target.blocks[0] = block("entry", target.blocks[0].instructions, IRTReturn(null, [
						{regionId: "cleanup.tail", actionId: "release"},
						{regionId: "cleanup.tail", actionId: "second"}
					]), file, 5);
					"must execute in reverse registration order";
				case _: throw "unknown malformed cleanup";
			};
			requireInvalidMarker(bad, marker, 'guarded malformed cleanup $variant');
			new CBodyNullCheckCoalescing().run(bad);
			requireInvalidMarker(bad, marker, 'owned-child malformed cleanup $variant');
		}
	}

	/** Reject malformed discarded nodes and stop inferred facts at aliasing boundaries. */
	static function verifyOwnedChildProofs(validator:HxcIRValidator):Void {
		verifyOwnedChildCleanup(validator);
		verifyOwnedChildBranches(validator);
		verifyOwnedChildComparisons(validator);
		final program = ownedChildProofProgram();
		validator.requireValid(program, PROFILE);
		new CBodyNullCheckCoalescing().run(program);
		validator.requireValid(program, PROFILE);
		final instructions = program.modules[0].functions[0].blocks[0].instructions;
		if (instructions.length != 6 || instructions[0].id != "parent.check")
			throw "owned-child proof must remove only the child guard";
		for (variant in [
			"parent-policy",
			"child-span",
			"child-id",
			"child-result",
			"duplicate-id",
			"crossblock-duplicate-id",
			"borrow-type",
			"nonnull-check"
		]) {
			final bad = ownedChildProofProgram();
			final nodes = bad.modules[0].functions[0].blocks[0].instructions;
			final file = "test/hxc_ir/fixtures/OwnedChildProof.hx";
			switch variant {
				case "parent-policy":
					nodes[0] = instruction("parent.check", null, IRIONullCheck("parent", IRNCPCheckedAbort("invalid", "debug")), file, 2);
					nodes[5] = instruction("child.check", null, IRIONullCheck("child.loaded", IRNCPCheckedAbort("invalid", "debug")), file, 4);
				case "child-span":
					nodes[5] = {
						id: "child.check",
						result: null,
						kind: nodes[5].kind,
						source: new HxcSourceSpan(file, 0, 1, 4, 1)
					};
				case "child-id":
					nodes[5] = instruction(" bad.check ", null, nodes[5].kind, file, 4);
				case "child-result":
					nodes[5] = instruction("child.check", result("bad.result", IRTBool), nodes[5].kind, file, 4);
				case "duplicate-id":
					nodes[5] = instruction("parent.check", null, nodes[5].kind, file, 4);
				case "crossblock-duplicate-id":
					final fn = bad.modules[0].functions[0];
					fn.blocks.push(block("next", [instruction("child.check", null, IRIOSequence("duplicate instruction"), file, 6)], IRTReturn(null, []),
						file, 6));
				case "nonnull-check":
					nodes[5] = instruction("child.check", null, IRIONullCheck("child.address", IRNCPCheckedAbort("portable", "debug")), file, 4);
				case "borrow-type":
					nodes[1] = instruction("child.borrow", result("child.address", IRTPointer(IRTInt(32, true), false)), nodes[1].kind, file, 3);
				case _:
					throw "unknown owned-child test variant";
			}
			new CBodyNullCheckCoalescing().run(bad);
			final marker = switch variant {
				case "parent-policy": "null-check policy has unknown profile";
				case "child-span": "source line and column values must be one-based";
				case "child-id": "stable identifier";
				case "child-result": "side-effect-only instruction unexpectedly defines";
				case "duplicate-id" | "crossblock-duplicate-id": "duplicate instruction ID";
				case "borrow-type": "borrowed class field result must be a non-null pointer";
				case "nonnull-check": "null check requires a nullable pointer";
				case _: throw "unknown malformed variant";
			};
			requireInvalidMarker(bad, marker, 'malformed owned-child $variant');
		}
		final policyMismatch = ownedChildProofProgram();
		final mismatchNodes = policyMismatch.modules[0].functions[0].blocks[0].instructions;
		mismatchNodes[5] = instruction("child.check", null, IRIONullCheck("child.loaded", IRNCPCheckedAbort("portable", "release")),
			"test/hxc_ir/fixtures/OwnedChildProof.hx", 4);
		new CBodyNullCheckCoalescing().run(policyMismatch);
		validator.requireValid(policyMismatch, PROFILE);
		if (mismatchNodes.length != 7)
			throw "owned-child coalescing erased a different valid policy";

		final twice = ownedChildProofProgram();
		final twiceFn = twice.modules[0].functions[0];
		final fileTwice = "test/hxc_ir/fixtures/OwnedChildProof.hx";
		final childNodes = twiceFn.blocks[0].instructions;
		twiceFn.blocks[0] = block("entry", [
			instruction("entry.parent.check", null, IRIONullCheck("parent", IRNCPCheckedAbort("portable", "debug")), fileTwice, 1)
		], IRTJump({
			targetBlockId: "body",
			arguments: [],
			cleanup: []
		}), fileTwice, 1);
		twiceFn.blocks.push(block("body", childNodes, IRTReturn(null, []), fileTwice, 5));
		for (_ in 0...2) {
			new CBodyNullCheckCoalescing().run(twice);
			validator.requireValid(twice, PROFILE);
			if (childNodes.length != 6 || childNodes[0].id != "parent.check")
				throw "owned-child parent witness did not survive a repeated pass";
		}
		for (barrier in ["call", "lifetime", "default"]) {
			final guarded = ownedChildProofProgram();
			final fn = guarded.modules[0].functions[0];
			final nodes = fn.blocks[0].instructions;
			final file = "test/hxc_ir/fixtures/OwnedChildProof.hx";
			final operation = switch barrier {
				case "call":
					guarded.modules[0].functions.push(constantFunction("fn.barrier", "barrier", "0", 1));
					instruction("effect.call", result("effect.result", IRTInt(32, true)), IRIOCall(call(IRCDDirect("fn.barrier"), [], IRTInt(32, true))),
						file, 4);
				case "lifetime": instruction("effect.lifetime", null, IRIOLifetime(IRPLocal("selected"), IRISInitialized, IRISMoved, "move"), file, 4);
				case "default": instruction("effect.default", null, IRIODefaultInitialize(IRPLocal("selected"), IRISUninitialized, IRISInitialized), file, 4);
				case _: throw "unknown barrier";
			};
			nodes.insert(4, operation);
			new CBodyNullCheckCoalescing().run(guarded);
			if (nodes.length != 8)
				throw 'owned-child guard crossed $barrier barrier';
			nodes.splice(6, 1);
			requireInvalidMarker(guarded, "requires a preceding dominating null check", 'unguarded child after $barrier');
		}

		// A place-consuming effect may use the current immutable pointer, but a
		// subsequent fresh load must not reuse the old local-content fact.
		for (effect in ["field-store", "field-address", "call"]) {
			final retained = ownedChildProofProgram();
			final effectFn = retained.modules[0].functions[0];
			final effectNodes = effectFn.blocks[0].instructions;
			final effectFile = "test/hxc_ir/fixtures/OwnedChildProof.hx";
			final operation = switch effect {
				case "field-store": instruction("effect.store", null, IRIOStore(IRPField(IRPDereference("child.loaded"), "value"), "answer"), effectFile, 5);
				case "field-address": instruction("effect.address", result("field.address", IRTPointer(IRTInt(32, true), false)),
						IRIOAddress(IRPField(IRPDereference("child.loaded"), "value")), effectFile, 5);
				case "call":
					retained.modules[0].functions.push(constantFunction("fn.effect", "effect", "0", 1));
					instruction("effect.call", result("effect.result", IRTInt(32, true)), IRIOCall(call(IRCDDirect("fn.effect"), [], IRTInt(32, true))),
						effectFile, 5);
				case _: throw "unknown owned-child effect";
			};
			effectNodes.push(operation);
			effectNodes.push(instruction("later.same.value", result("later.answer", IRTInt(32, true)),
				IRIOLoad(IRPField(IRPDereference("child.loaded"), "value")), effectFile, 6));
			validator.requireValid(retained, PROFILE);
			new CBodyNullCheckCoalescing().run(retained);
			validator.requireValid(retained, PROFILE);
			for (node in effectNodes)
				if (node.id == "child.check")
					throw 'owned-child guard was not removed before $effect';
			effectNodes.push(instruction("fresh.load", result("fresh.child", IRTPointer(IRTInstance("instance.class.root"), true)),
				IRIOLoad(IRPLocal("selected")), effectFile, 7));
			effectNodes.push(instruction("fresh.use", result("fresh.answer", IRTInt(32, true)), IRIOLoad(IRPField(IRPDereference("fresh.child"), "value")),
				effectFile, 7));
			requireInvalidMarker(retained, "requires a preceding dominating null check", 'fresh child after $effect');
		}
		final outgoing = ownedChildProofProgram();
		final outgoingFn = outgoing.modules[0].functions[0];
		final outgoingFile = "test/hxc_ir/fixtures/OwnedChildProof.hx";
		final outgoingNodes = outgoingFn.blocks[0].instructions;
		outgoingFn.blocks[0] = block("entry", outgoingNodes, IRTJump({targetBlockId: "next", arguments: [], cleanup: []}), outgoingFile, 5);
		outgoingFn.blocks.push(block("next", [
			instruction("successor.load", result("successor.child", IRTPointer(IRTInstance("instance.class.root"), true)), IRIOLoad(IRPLocal("selected")),
				outgoingFile, 6),
			instruction("successor.check", null, IRIONullCheck("successor.child", IRNCPCheckedAbort("portable", "debug")), outgoingFile, 6),
			instruction("successor.field", result("successor.answer", IRTInt(32, true)), IRIOLoad(IRPField(IRPDereference("successor.child"), "value")),
				outgoingFile, 6)
		], IRTReturn(null, []), outgoingFile, 6));
		validator.requireValid(outgoing, PROFILE);
		new CBodyNullCheckCoalescing().run(outgoing);
		validator.requireValid(outgoing, PROFILE);
		if (outgoingNodes.length != 6 || outgoingFn.blocks[1].instructions.length != 2)
			throw "straight successor local load did not reuse the exact retained origin";

		final immutable = ownedChildProofProgram();
		final immutableNodes = immutable.modules[0].functions[0].blocks[0].instructions;
		final immutableFile = "test/hxc_ir/fixtures/OwnedChildProof.hx";
		final immutableChild = IRTPointer(IRTInstance("instance.class.root"), true);
		immutableNodes.push(instruction("immutable.alias", result("immutable.alias.value", IRTPointer(immutableChild, false)),
			IRIOAddress(IRPLocal("selected")), immutableFile, 5));
		immutableNodes.push(instruction("immutable.null", result("immutable.nothing", immutableChild), IRIOConstant(IRCNull), immutableFile, 5));
		immutableNodes.push(instruction("immutable.store", null, IRIOStore(IRPDereference("immutable.alias.value"), "immutable.nothing"), immutableFile, 5));
		immutableNodes.push(instruction("immutable.old.use", result("immutable.old.answer", IRTInt(32, true)),
			IRIOLoad(IRPField(IRPDereference("child.loaded"), "value")), immutableFile, 6));
		immutableNodes.push(instruction("immutable.new.load", result("immutable.new.child", immutableChild), IRIOLoad(IRPLocal("selected")), immutableFile, 7));
		immutableNodes.push(instruction("immutable.new.check", null, IRIONullCheck("immutable.new.child", IRNCPCheckedAbort("portable", "debug")),
			immutableFile, 7));
		immutableNodes.push(instruction("immutable.new.use", result("immutable.new.answer", IRTInt(32, true)),
			IRIOLoad(IRPField(IRPDereference("immutable.new.child"), "value")), immutableFile, 7));
		validator.requireValid(immutable, PROFILE);
		new CBodyNullCheckCoalescing().run(immutable);
		validator.requireValid(immutable, PROFILE);
		var freshCheckIndex = -1;
		for (index in 0...immutableNodes.length) {
			if (immutableNodes[index].id == "child.check")
				throw "an old captured value lost its nonnull proof after local mutation";
			if (immutableNodes[index].id == "immutable.new.check")
				freshCheckIndex = index;
		}
		if (freshCheckIndex < 0)
			throw "local mutation incorrectly proved a fresh nullable load";
		immutableNodes.splice(freshCheckIndex, 1);
		requireInvalidMarker(immutable, "requires a preceding dominating null check", "fresh load after alias mutation");

		final alias = ownedChildProofProgram();
		final nodes = alias.modules[0].functions[0].blocks[0].instructions;
		final file = "test/hxc_ir/fixtures/OwnedChildProof.hx";
		final child = IRTPointer(IRTInstance("instance.class.root"), true);
		nodes.insert(4, instruction("alias.address", result("alias", IRTPointer(child, false)), IRIOAddress(IRPLocal("selected")), file, 4));
		nodes.insert(5, instruction("alias.null", result("nothing", child), IRIOConstant(IRCNull), file, 4));
		nodes.insert(6, instruction("alias.store", null, IRIOStore(IRPDereference("alias"), "nothing"), file, 4));
		validator.requireValid(alias, PROFILE);
		// Removing the source guard makes this an independent validator negative.
		nodes.splice(8, 1);
		new CBodyNullCheckCoalescing().run(alias);
		requireInvalidMarker(alias, "requires a preceding dominating null check", "owned child after indirect null write");
	}

	/** A null check on only one branch must not authorize the shared join. */
	static function nonDominatingNullProofProgram():HxcIRProgram {
		final file = "test/negative/NonDominatingNullProof.hx";
		final program = classProgram(file, [], "invalid.NonDominatingNullProof");
		final fn = program.modules[0].functions[0];
		fn.parameters.push(parameter("value.object", IRTPointer(IRTInstance("instance.class.root"), true), file, 1));
		fn.parameters.push(parameter("value.condition", IRTBool, file, 1));
		final checkedEdge:HxcIRBlockEdge = {targetBlockId: "checked", arguments: [], cleanup: []};
		final uncheckedEdge:HxcIRBlockEdge = {targetBlockId: "unchecked", arguments: [], cleanup: []};
		final joinEdge:HxcIRBlockEdge = {targetBlockId: "join", arguments: [], cleanup: []};
		fn.blocks.resize(0);
		final replacementBlocks:Array<HxcIRBlock> = [
			{
				id: "entry",
				parameters: [],
				instructions: [],
				terminator: terminator(IRTBranch("value.condition", checkedEdge, uncheckedEdge), file, 2),
				source: span(file, 2)
			},
			{
				id: "checked",
				parameters: [],
				instructions: [
					instruction("checked.null", null, IRIONullCheck("value.object", IRNCPCheckedAbort("portable", "debug")), file, 3)
				],
				terminator: terminator(IRTJump(joinEdge), file, 4),
				source: span(file, 3, 4)
			},
			{
				id: "unchecked",
				parameters: [],
				instructions: [],
				terminator: terminator(IRTJump(joinEdge), file, 5),
				source: span(file, 5)
			},
			{
				id: "join",
				parameters: [],
				instructions: [
					instruction("bad.load", result("value.field", IRTInt(32, true)), IRIOLoad(IRPField(IRPDereference("value.object"), "value")), file, 6)
				],
				terminator: terminator(IRTReturn(null, []), file, 7),
				source: span(file, 6, 7)
			}
		];
		for (block in replacementBlocks)
			fn.blocks.push(block);
		return program;
	}

	static function unsafeClassUpcastProgram():HxcIRProgram {
		final file = "test/negative/UnsafeClassUpcast.hx";
		final program = classProgram(file, [
			instruction("bad.convert", result("value.leaf", IRTPointer(IRTInstance("instance.class.leaf"), true)),
				IRIOConvert("value.root", IRCRepresentation, IRTPointer(IRTInstance("instance.class.leaf"), true), IRIStatic, null), file, 3)
		], "invalid.UnsafeClassUpcast");
		program.modules[0].functions[0].parameters.push(parameter("value.root", IRTPointer(IRTInstance("instance.class.root"), true), file, 2));
		return program;
	}

	static function mismatchedClassEqualityProgram():HxcIRProgram {
		final file = "test/negative/MismatchedClassEquality.hx";
		final program = classProgram(file, [
			instruction("bad.equal", result("value.equal", IRTBool), IRIOBinary("haxe.class-reference.equal", "value.root", "value.leaf", IRIStatic), file, 3)
		], "invalid.MismatchedClassEquality");
		program.modules[0].functions[0].parameters.push(parameter("value.root", IRTPointer(IRTInstance("instance.class.root"), true), file, 2));
		program.modules[0].functions[0].parameters.push(parameter("value.leaf", IRTPointer(IRTInstance("instance.class.leaf"), true), file, 2));
		return program;
	}

	/**
		Reject an optimization that falsely labels Haxe null as a real String.

		The proof-bearing equality operation may skip a null branch in generated
		C, so its claimed side must be defined by `IRCString`, never `IRCNull` or
		an unproved call/load result.
	**/
	static function invalidStringNonNullProofProgram():HxcIRProgram {
		final file = "test/negative/StringNonNullProof.hx";
		return minimalProgram("invalid.StringNonNullProof", [
			instruction("bad.null", result("value.null", IRTString), IRIOConstant(IRCNull), file, 2),
			instruction("bad.literal", result("value.literal", IRTString), IRIOConstant(IRCString("", 0)), file, 2),
			instruction("bad.equal", result("value.equal", IRTBool), IRIOBinary("haxe.string.equal.left-non-null", "value.null", "value.literal", IRIStatic),
				file, 2)
		], terminator(IRTReturn(null, []), file, 3), [], [], file);
	}

	static function payloadEnumTagEqualityProgram():HxcIRProgram {
		final file = "test/negative/PayloadEnumTagEquality.hx";
		final program = taggedUnionProgram(file, [
			instruction("bad.equal", result("value.equal", IRTBool), IRIOBinary("haxe.enum-tag.equal", "value.left", "value.right", IRIStatic), file, 3)
		], terminator(IRTReturn(null, []), file, 4), "invalid.PayloadEnumTagEquality");
		program.modules[0].functions[0].parameters.push(parameter("value.left", IRTInstance("instance.option"), file, 2));
		program.modules[0].functions[0].parameters.push(parameter("value.right", IRTInstance("instance.option"), file, 2));
		return program;
	}

	static function mismatchedEnumTagEqualityProgram():HxcIRProgram {
		final file = "test/negative/MismatchedEnumTagEquality.hx";
		final program = minimalProgram("invalid.MismatchedEnumTagEquality", [
			instruction("bad.equal", result("value.equal", IRTBool), IRIOBinary("haxe.enum-tag.equal", "value.left", "value.right", IRIStatic), file, 3)
		], terminator(IRTReturn(null, []), file, 4), [], [], file);
		for (identity in [
			{typeId: "type.left", instanceId: "instance.left"},
			{typeId: "type.right", instanceId: "instance.right"}
		]) {
			program.modules[0].types.push({
				id: identity.typeId,
				displayName: identity.typeId,
				kind: IRTKTaggedUnion([
					{
						name: "Off",
						tagValue: 0,
						payload: [],
						source: span(file, 1)
					},
					{
						name: "On",
						tagValue: 1,
						payload: [],
						source: span(file, 1)
					}
				]),
				source: span(file, 1)
			});
			program.modules[0].typeInstances.push({
				id: identity.instanceId,
				declarationId: identity.typeId,
				arguments: [],
				representation: IRRDirect,
				source: span(file, 1)
			});
		}
		program.modules[0].functions[0].parameters.push(parameter("value.left", IRTInstance("instance.left"), file, 2));
		program.modules[0].functions[0].parameters.push(parameter("value.right", IRTInstance("instance.right"), file, 2));
		return program;
	}

	static function classProgram(file:String, instructions:Array<HxcIRInstruction>, moduleId:String):HxcIRProgram {
		final program = minimalProgram(moduleId, instructions, terminator(IRTReturn(null, []), file, 5), [], [], file);
		program.modules[0].types.push({
			id: "type.class.root",
			displayName: "invalid.Root",
			kind: IRTKClass({
				baseInstanceId: null,
				fields: [
					{
						name: "value",
						type: IRTInt(32, true),
						mutable: true,
						source: span(file, 1)
					}
				],
				header: IRCHNone
			}),
			source: span(file, 1)
		});
		program.modules[0].types.push({
			id: "type.class.leaf",
			displayName: "invalid.Leaf",
			kind: IRTKClass({baseInstanceId: "instance.class.root", fields: [], header: IRCHNone}),
			source: span(file, 1)
		});
		program.modules[0].typeInstances.push({
			id: "instance.class.root",
			declarationId: "type.class.root",
			arguments: [],
			representation: IRRDirect,
			source: span(file, 1)
		});
		program.modules[0].typeInstances.push({
			id: "instance.class.leaf",
			declarationId: "type.class.leaf",
			arguments: [],
			representation: IRRDirect,
			source: span(file, 1)
		});
		return program;
	}

	/**
		Build a managed base/derived pair, or deliberately mix lifetime models.

		The valid form proves collector promotion may include an inheritance
		chain. The invalid form keeps the derived class direct while its base is
		managed, which would make an upcast ambiguous at the C ABI boundary.
	**/
	static function managedClassInheritanceProgram(invalid:Bool):HxcIRProgram {
		final file = invalid ? "test/negative/MismatchedClassInheritanceStorage.hx" : "test/positive/ManagedClassInheritance.hx";
		final program = classProgram(file, [], invalid ? "invalid.MismatchedClassInheritanceStorage" : "valid.ManagedClassInheritance");
		final rootDeclaration = program.modules[0].types[0];
		program.modules[0].types[0] = switch rootDeclaration.kind {
			case IRTKClass(layout): {
					id: rootDeclaration.id,
					displayName: rootDeclaration.displayName,
					kind: IRTKClass({baseInstanceId: layout.baseInstanceId, fields: layout.fields, header: IRCHRuntime("gc")}),
					source: rootDeclaration.source
				};
			case _: throw "managed inheritance fixture root must remain a class";
		};
		final rootInstance = program.modules[0].typeInstances[0];
		program.modules[0].typeInstances[0] = {
			id: rootInstance.id,
			declarationId: rootInstance.declarationId,
			arguments: rootInstance.arguments,
			representation: IRRManaged("gc"),
			source: rootInstance.source
		};
		if (!invalid) {
			final leafDeclaration = program.modules[0].types[1];
			program.modules[0].types[1] = switch leafDeclaration.kind {
				case IRTKClass(layout): {
						id: leafDeclaration.id,
						displayName: leafDeclaration.displayName,
						kind: IRTKClass({baseInstanceId: layout.baseInstanceId, fields: layout.fields, header: IRCHRuntime("gc")}),
						source: leafDeclaration.source
					};
				case _: throw "managed inheritance fixture leaf must remain a class";
			};
			final leafInstance = program.modules[0].typeInstances[1];
			program.modules[0].typeInstances[1] = {
				id: leafInstance.id,
				declarationId: leafInstance.declarationId,
				arguments: leafInstance.arguments,
				representation: IRRManaged("gc"),
				source: leafInstance.source
			};
		}
		return program;
	}

	static function taggedUnionProgram(file:String, instructions:Array<HxcIRInstruction>, terminatorValue:HxcIRTerminator, moduleId:String):HxcIRProgram {
		final program = minimalProgram(moduleId, instructions, terminatorValue, [], [], file);
		program.modules[0].types.push({
			id: "type.option",
			displayName: "invalid.Option",
			kind: IRTKTaggedUnion([
				{
					name: "Some",
					tagValue: 0,
					payload: [{name: "value", type: IRTInt(32, true), source: span(file, 1)}],
					source: span(file, 1)
				},
				{
					name: "None",
					tagValue: 1,
					payload: [],
					source: span(file, 1)
				}
			]),
			source: span(file, 1)
		});
		program.modules[0].typeInstances.push({
			id: "instance.option",
			declarationId: "type.option",
			arguments: [],
			representation: IRRTagged,
			source: span(file, 1)
		});
		return program;
	}

	static function aggregateProgram(file:String, instructions:Array<HxcIRInstruction>, locals:Array<HxcIRLocal>,
			moduleId:String = "invalid.Aggregate"):HxcIRProgram {
		final program = minimalProgram(moduleId, instructions, terminator(IRTReturn(null, []), file, 8), locals, [], file);
		program.modules[0].types.push({
			id: "type.record",
			displayName: "invalid.Record",
			kind: IRTKAggregate([
				{
					name: "x",
					type: IRTInt(32, true),
					mutable: false,
					source: span(file, 1)
				},
				{
					name: "y",
					type: IRTBool,
					mutable: false,
					source: span(file, 1)
				}
			]),
			source: span(file, 1)
		});
		program.modules[0].typeInstances.push({
			id: "instance.record",
			declarationId: "type.record",
			arguments: [],
			representation: IRRDirect,
			source: span(file, 1)
		});
		return program;
	}

	/**
	 * Build the smallest explicit mutable-record borrow and malformed neighbors.
	 *
	 * The valid shape initializes one automatic pointer alias, reloads it, and
	 * stores through a mutable field. Variants independently test non-null ABI,
	 * field mutability, and the rule that caller-owned storage cannot be returned.
	 */
	static function mutableAggregateBorrowProgram(mutation:MutableAggregateBorrowMutation):HxcIRProgram {
		final file = mutation == MutableBorrowValid ? "test/hxc_ir/fixtures/MutableAggregateBorrow.hx" : "test/negative/MutableAggregateBorrow.hx";
		final nullable = mutation == MutableBorrowNullableParameter;
		final pointerType = IRTPointer(IRTInstance("instance.record"), nullable);
		final instructions = [
			instruction("borrow.alias-initialize", null, IRIOInitialize(IRPLocal("local.borrow"), "value.borrowed", IRISUninitialized, IRISInitialized), file,
				2),
			instruction("borrow.alias-load", result("value.reloaded", pointerType), IRIOLoad(IRPLocal("local.borrow")), file, 3),
			instruction("borrow.field-store", null, IRIOStore(IRPField(IRPDereference("value.reloaded"), "x"), "value.next"), file, 4)
		];
		final program = aggregateProgram(file, instructions, [local("local.borrow", pointerType, IRLSAutomatic, IRISUninitialized, file, 1)],
			"fixture.MutableAggregateBorrow");
		final declaration = program.modules[0].types[0];
		program.modules[0].types[0] = switch declaration.kind {
			case IRTKAggregate(fields):
				{
					id: declaration.id,
					displayName: declaration.displayName,
					kind: IRTKAggregate([
						{
							name: fields[0].name,
							type: fields[0].type,
							mutable: mutation != MutableBorrowImmutableField,
							source: fields[0].source
						},
						fields[1]
					]),
					source: declaration.source
				};
			case _: declaration;
		};
		final fn = program.modules[0].functions[0];
		fn.parameters.push(parameter("value.borrowed", pointerType, file, 1));
		fn.parameters.push(parameter("value.next", IRTInt(32, true), file, 1));
		final borrowParameters = fn.mutableAggregateBorrowParameterIds;
		final borrowLocals = fn.mutableAggregateBorrowLocalIds;
		if (borrowParameters == null || borrowLocals == null)
			throw "mutable-record borrow fixture lost its explicit ownership lists";
		borrowParameters.push("value.borrowed");
		borrowLocals.push("local.borrow");
		if (mutation == MutableBorrowReturnEscape) {
			program.modules[0].functions[0] = {
				id: fn.id,
				displayName: fn.displayName,
				parameters: fn.parameters,
				borrowedClassParameterIds: fn.borrowedClassParameterIds,
				mutableAggregateBorrowParameterIds: borrowParameters,
				borrowedClassLocalIds: fn.borrowedClassLocalIds,
				mutableAggregateBorrowLocalIds: borrowLocals,
				managedRoots: fn.managedRoots,
				locals: fn.locals,
				returnType: pointerType,
				failureConvention: fn.failureConvention,
				entryBlockId: fn.entryBlockId,
				blocks: [block("entry", instructions, IRTReturn("value.borrowed", []), file, 5)],
				cleanupRegions: fn.cleanupRegions,
				source: fn.source
			};
		}
		return program;
	}

	static function storeTypeMismatchProgram():HxcIRProgram {
		final file = "test/negative/StoreTypeMismatch.hx";
		return minimalProgram("invalid.StoreTypeMismatch", [
			instruction("bad.constant", result("value.bad", IRTBool), IRIOConstant(IRCBool(true)), file, 2),
			instruction("bad.store", null, IRIOStore(IRPLocal("local.value"), "value.bad"), file, 3)
		],
			terminator(IRTReturn(null, []), file, 4), [local("local.value", IRTInt(32, true), IRLSAutomatic, IRISInitialized, file, 1)], [], file);
	}

	static function borrowedClassStoreProgram():HxcIRProgram {
		final file = "test/negative/BorrowedClassStore.hx";
		final classReference = IRTPointer(IRTInstance("instance.class.root"), false);
		final program = classProgram(file, [
			instruction("bad.store", null, IRIOInitialize(IRPLocal("local.saved"), "value.borrowed", IRISUninitialized, IRISInitialized), file, 3)
		], "invalid.BorrowedClassStore");
		final fn = program.modules[0].functions[0];
		fn.parameters.push(parameter("value.borrowed", classReference, file, 2));
		fn.borrowedClassParameterIds.push("value.borrowed");
		fn.locals.push(local("local.saved", classReference, IRLSAutomatic, IRISUninitialized, file, 2));
		return program;
	}

	/** A declared automatic alias may reload a borrow without becoming an owner. */
	static function borrowedClassAliasProgram():HxcIRProgram {
		final file = "test/positive/BorrowedClassAlias.hx";
		final classReference = IRTPointer(IRTInstance("instance.class.root"), false);
		final program = classProgram(file, [
			instruction("alias.initialize", null, IRIOInitialize(IRPLocal("local.alias"), "value.borrowed", IRISUninitialized, IRISInitialized), file, 3),
			instruction("alias.load", result("value.reloaded", classReference), IRIOLoad(IRPLocal("local.alias")), file, 4)
		], "valid.BorrowedClassAlias");
		final fn = program.modules[0].functions[0];
		fn.parameters.push(parameter("value.borrowed", classReference, file, 2));
		fn.borrowedClassParameterIds.push("value.borrowed");
		fn.borrowedClassLocalIds.push("local.alias");
		fn.locals.push(local("local.alias", classReference, IRLSAutomatic, IRISUninitialized, file, 2));
		return program;
	}

	/**
	 * A borrowed method receiver still locates storage owned by that object.
	 *
	 * Releasing the managed field is required for replacement and destruction;
	 * the function does not release or retain the borrowed object pointer.
	 */
	static function borrowedClassOwnedFieldReleaseProgram():HxcIRProgram {
		final file = "test/positive/BorrowedClassOwnedFieldRelease.hx";
		final classReference = IRTPointer(IRTInstance("instance.class.root"), false);
		final program = classProgram(file, [
			instruction("field.release", null, IRIORelease(IRPField(IRPDereference("value.borrowed"), "value"), IRIRuntime("string")), file, 3)
		], "valid.BorrowedClassOwnedFieldRelease");
		final root = program.modules[0].types[0];
		program.modules[0].types[0] = switch root.kind {
			case IRTKClass(layout): {
					id: root.id,
					displayName: root.displayName,
					kind: IRTKClass({
						baseInstanceId: layout.baseInstanceId,
						fields: [
							{
								name: "value",
								type: IRTManagedString,
								mutable: true,
								source: span(file, 1)
							}
						],
						header: layout.header
					}),
					source: root.source
				};
			case _: throw "borrowed field-release fixture root must remain a class";
		};
		final fn = program.modules[0].functions[0];
		fn.parameters.push(parameter("value.borrowed", classReference, file, 2));
		fn.borrowedClassParameterIds.push("value.borrowed");
		return program;
	}

	/** Reloading an alias remains borrowed and therefore cannot initialize an owner. */
	static function borrowedClassAliasEscapeProgram():HxcIRProgram {
		final file = "test/negative/BorrowedClassAliasEscape.hx";
		final classReference = IRTPointer(IRTInstance("instance.class.root"), false);
		final program = classProgram(file, [
			instruction("alias.initialize", null, IRIOInitialize(IRPLocal("local.alias"), "value.borrowed", IRISUninitialized, IRISInitialized), file, 3),
			instruction("alias.load", result("value.reloaded", classReference), IRIOLoad(IRPLocal("local.alias")), file, 4),
			instruction("bad.initialize", null, IRIOInitialize(IRPLocal("local.saved"), "value.reloaded", IRISUninitialized, IRISInitialized), file, 5)
		], "invalid.BorrowedClassAliasEscape");
		final fn = program.modules[0].functions[0];
		fn.parameters.push(parameter("value.borrowed", classReference, file, 2));
		fn.borrowedClassParameterIds.push("value.borrowed");
		fn.borrowedClassLocalIds.push("local.alias");
		fn.locals.push(local("local.alias", classReference, IRLSAutomatic, IRISUninitialized, file, 2));
		fn.locals.push(local("local.saved", classReference, IRLSAutomatic, IRISUninitialized, file, 2));
		return program;
	}

	/** A copied interface pair may rename its caller-owned object for this function. */
	static function borrowedInterfaceAliasProgram():HxcIRProgram {
		final file = "test/positive/BorrowedInterfaceAlias.hx";
		final interfaceType = IRTInstance("instance.interface");
		final program = coverageProgram();
		final fn = program.modules[0].functions.filter(candidate -> candidate.id == "fn.coverage")[0];
		final interfaceLocals = fn.borrowedInterfaceLocalIds;
		if (interfaceLocals == null)
			throw "coverage HxcIR omitted compiler-produced borrowed interface locals";
		interfaceLocals.push("local.interface-alias");
		fn.locals.push(local("local.interface-alias", interfaceType, IRLSAutomatic, IRISUninitialized, file, 1));
		final instructions = coverageEntryInstructions(program);
		instructions.insert(0,
			instruction("interface-alias.load", result("value.interface-reloaded", interfaceType), IRIOLoad(IRPLocal("local.interface-alias")), file, 3));
		instructions.insert(0,
			instruction("interface-alias.initialize", null,
				IRIOInitialize(IRPLocal("local.interface-alias"), "value.interface-parameter", IRISUninitialized, IRISInitialized), file, 2));
		return program;
	}

	/** Reloading a borrowed interface alias must not turn it into owned storage. */
	static function borrowedInterfaceAliasEscapeProgram():HxcIRProgram {
		final file = "test/negative/BorrowedInterfaceAliasEscape.hx";
		final interfaceType = IRTInstance("instance.interface");
		final program = coverageProgram();
		final fn = program.modules[0].functions.filter(candidate -> candidate.id == "fn.coverage")[0];
		final interfaceLocals = fn.borrowedInterfaceLocalIds;
		if (interfaceLocals == null)
			throw "coverage HxcIR omitted compiler-produced borrowed interface locals";
		interfaceLocals.push("local.interface-alias");
		fn.locals.push(local("local.interface-alias", interfaceType, IRLSAutomatic, IRISUninitialized, file, 1));
		fn.locals.push(local("local.saved-interface", interfaceType, IRLSAutomatic, IRISUninitialized, file, 1));
		final instructions = coverageEntryInstructions(program);
		instructions.insert(0,
			instruction("bad.interface-alias-save", null,
				IRIOInitialize(IRPLocal("local.saved-interface"), "value.interface-reloaded", IRISUninitialized, IRISInitialized), file, 4));
		instructions.insert(0,
			instruction("interface-alias.load", result("value.interface-reloaded", interfaceType), IRIOLoad(IRPLocal("local.interface-alias")), file, 3));
		instructions.insert(0,
			instruction("interface-alias.initialize", null,
				IRIOInitialize(IRPLocal("local.interface-alias"), "value.interface-parameter", IRISUninitialized, IRISInitialized), file, 2));
		return program;
	}

	static function borrowedClassReturnProgram():HxcIRProgram {
		final file = "test/negative/BorrowedClassReturn.hx";
		final classReference = IRTPointer(IRTInstance("instance.class.root"), false);
		final program = classProgram(file, [], "invalid.BorrowedClassReturn");
		program.modules[0].functions[0] = {
			id: "invalid.BorrowedClassReturn.main",
			displayName: "invalid.BorrowedClassReturn.main",
			parameters: [parameter("value.borrowed", classReference, file, 2)],
			borrowedClassParameterIds: ["value.borrowed"],
			borrowedClassLocalIds: [],
			managedRoots: [],
			locals: [],
			returnType: classReference,
			failureConvention: IRFCInfallible,
			entryBlockId: "entry",
			blocks: [
				{
					id: "entry",
					parameters: [],
					instructions: [],
					terminator: terminator(IRTReturn("value.borrowed", []), file, 3),
					source: span(file, 1, 4)
				}
			],
			cleanupRegions: [],
			source: span(file, 1, 4)
		};
		return program;
	}

	/**
		Build the exact receiver-field span contract or a dangling local variant.

		The valid program proves the semantic operation independently of source
		lowering. The negative form keeps the same declared receiver contract but
		points the borrow at automatic local storage, so the validator—not the C
		emitter—must identify the false ownership claim.
	**/
	static function borrowedSpanReturnProgram(invalidLocalOrigin:Bool, managedReceiver:Bool = false):HxcIRProgram {
		final file = invalidLocalOrigin ? "test/negative/BorrowedSpanLocalReturn.hx" : managedReceiver ? "test/positive/ManagedBorrowedSpanReceiverFieldReturn.hx" : "test/positive/BorrowedSpanReceiverFieldReturn.hx";
		final moduleId = invalidLocalOrigin ? "invalid.BorrowedSpanLocalReturn" : managedReceiver ? "valid.ManagedBorrowedSpanReceiverFieldReturn" : "valid.BorrowedSpanReceiverFieldReturn";
		final program = classProgram(file, [], moduleId);
		final fixedType = IRTFixedArray(IRTInt(8, false), 4, "Length4");
		final spanType = IRTSpan(IRTInt(8, false), false);
		final rootDeclaration = program.modules[0].types[0];
		program.modules[0].types[0] = switch rootDeclaration.kind {
			case IRTKClass(layout): {
					id: rootDeclaration.id,
					displayName: rootDeclaration.displayName,
					kind: IRTKClass({
						baseInstanceId: layout.baseInstanceId,
						fields: [
							{
								name: "values",
								type: fixedType,
								mutable: false,
								source: span(file, 1)
							}
						],
						header: managedReceiver ? IRCHRuntime("gc") : layout.header
					}),
					source: rootDeclaration.source
				};
			case _: throw "receiver span fixture root must remain a class";
		};
		if (managedReceiver) {
			final leafDeclaration = program.modules[0].types[1];
			program.modules[0].types[1] = switch leafDeclaration.kind {
				case IRTKClass(layout): {
						id: leafDeclaration.id,
						displayName: leafDeclaration.displayName,
						kind: IRTKClass({baseInstanceId: layout.baseInstanceId, fields: layout.fields, header: IRCHRuntime("gc")}),
						source: leafDeclaration.source
					};
				case _: throw "receiver span fixture leaf must remain a class";
			};
			for (index in 0...program.modules[0].typeInstances.length) {
				final instance = program.modules[0].typeInstances[index];
				program.modules[0].typeInstances[index] = {
					id: instance.id,
					declarationId: instance.declarationId,
					arguments: instance.arguments,
					representation: IRRManaged("gc"),
					source: instance.source
				};
			}
		}
		final receiverType = IRTPointer(IRTInstance("instance.class.root"), false);
		final borrowPlace = invalidLocalOrigin ? IRPLocal("local.values") : IRPField(IRPDereference("value.self"), "values");
		program.modules[0].functions[0] = {
			id: '$moduleId.view',
			displayName: '$moduleId.view',
			parameters: [parameter("value.self", receiverType, file, 2)],
			borrowedClassParameterIds: managedReceiver ? [] : ["value.self"],
			borrowedClassLocalIds: [],
			managedRoots: managedReceiver ? [
				{
					id: "root.value-self",
					valueId: "value.self",
					projections: [],
					source: span(file, 2)
				}
			] : [],
			locals: invalidLocalOrigin ? [local("local.values", fixedType, IRLSAutomatic, IRISInitialized, file, 3)] : [],
			returnType: spanType,
			borrowedSpanReturn: IRBSRReceiverField("value.self"),
			failureConvention: IRFCInfallible,
			entryBlockId: "entry",
			blocks: [
				{
					id: "entry",
					parameters: [],
					instructions: [
						instruction("borrow.result", result("value.borrow", spanType), IRIOBorrowSpan(borrowPlace), file, 4)
					],
					terminator: terminator(IRTReturn("value.borrow", []), file, 5),
					source: span(file, 2, 5)
				}
			],
			cleanupRegions: [],
			source: span(file, 2, 5)
		};
		return program;
	}

	/** Remove the exact receiver root while retaining the collector-managed shape. */
	static function unrootedManagedBorrowedSpanReturnProgram():HxcIRProgram {
		final program = borrowedSpanReturnProgram(false, true);
		final roots = program.modules[0].functions[0].managedRoots;
		if (roots == null)
			throw "managed receiver span fixture lost its root array";
		roots.resize(0);
		return program;
	}

	/** A valid receiver-return call cannot initialize a longer-lived caller local. */
	static function borrowedSpanCallerRetentionProgram():HxcIRProgram {
		final file = "test/negative/BorrowedSpanCallerRetention.hx";
		final program = borrowedSpanReturnProgram(false);
		final target = program.modules[0].functions[0];
		final receiverType = target.parameters[0].type;
		final spanType = target.returnType;
		program.modules[0].functions.push({
			id: "invalid.BorrowedSpanCallerRetention.main",
			displayName: "invalid.BorrowedSpanCallerRetention.main",
			parameters: [parameter("value.owner", receiverType, file, 2)],
			borrowedClassParameterIds: ["value.owner"],
			borrowedClassLocalIds: [],
			managedRoots: [],
			locals: [local("local.retained", spanType, IRLSAutomatic, IRISUninitialized, file, 3)],
			returnType: IRTVoid,
			failureConvention: IRFCInfallible,
			entryBlockId: "entry",
			blocks: [
				{
					id: "entry",
					parameters: [],
					instructions: [
						instruction("call.view", result("value.view", spanType), IRIOCall({
							dispatch: IRCDDirect(target.id),
							arguments: ["value.owner"],
							returnType: spanType,
							failure: null,
							borrowedSpanReturn: IRBSRReceiverField("value.self")
						}),
							file, 4),
						instruction("retain.view", null, IRIOInitialize(IRPLocal("local.retained"), "value.view", IRISUninitialized, IRISInitialized), file, 5)
					],
					terminator: terminator(IRTReturn(null, []), file, 6),
					source: span(file, 2, 6)
				}
			],
			cleanupRegions: [],
			source: span(file, 2, 6)
		});
		return program;
	}

	/** A borrowed interface pair cannot enter storage or a carrier that outlives its call. */
	static function borrowedInterfaceStoreProgram(intoCarrier:Bool = false):HxcIRProgram {
		final file = "test/negative/BorrowedInterfaceStore.hx";
		final program = coverageProgram();
		final fn = program.modules[0].functions.filter(candidate -> candidate.id == "fn.coverage")[0];
		fn.locals.push(local("local.saved-interface", IRTInstance("instance.interface"), IRLSAutomatic, IRISUninitialized, file, 1));
		coverageEntryInstructions(program).insert(0,
			instruction("bad.interface-store", null,
				intoCarrier ? IRIOAcquireManagedCarrier(IRPLocal("local.saved-interface"), "value.interface-parameter",
					IRMCAMoveFresh) : IRIOInitialize(IRPLocal("local.saved-interface"), "value.interface-parameter", IRISUninitialized, IRISInitialized),
				file, 2));
		return program;
	}

	static function switchCaseTypeMismatchProgram():HxcIRProgram {
		final file = "test/negative/SwitchCaseTypeMismatch.hx";
		final loopEdge:HxcIRBlockEdge = {targetBlockId: "entry", arguments: [], cleanup: []};
		return minimalProgram("invalid.SwitchCaseTypeMismatch", [
			instruction("bad.subject", result("value.subject", IRTBool), IRIOConstant(IRCBool(true)), file, 2)
		], terminator(IRTSwitch("value.subject", [
			{
				value: IRCInt("1"),
				edge: loopEdge
			}
			], loopEdge), file, 3), [], [], file);
	}

	static function initializerTypeMismatchProgram():HxcIRProgram {
		final file = "test/negative/InitializerTypeMismatch.hx";
		return minimalProgram("invalid.InitializerTypeMismatch", [
			instruction("bad.constant", result("value.bad", IRTBool), IRIOConstant(IRCBool(true)), file, 2),
			instruction("bad.initialize", null, IRIOInitialize(IRPLocal("local.value"), "value.bad", IRISUninitialized, IRISInitialized), file, 3)
		], terminator(IRTReturn(null, []), file, 4), [
			local("local.value", IRTInt(32, true), IRLSAutomatic, IRISUninitialized, file, 1)
		], [], file);
	}

	static function deferredInitializerMissingWriteProgram():HxcIRProgram {
		final file = "test/negative/DeferredInitializerMissingWrite.hx";
		final program = minimalProgram("invalid.DeferredInitializerMissingWrite", [], terminator(IRTReturn(null, []), file, 3), [], [], file);
		program.modules[0].globals.push({
			id: "global.value",
			type: IRTInt(32, true),
			mutable: true,
			initialization: IRGIDeferred("invalid.DeferredInitializerMissingWrite.main"),
			source: span(file, 1)
		});
		return program;
	}

	static function fixedArrayInitializerMismatchProgram():HxcIRProgram {
		final file = "test/negative/FixedArrayInitializerMismatch.hx";
		return minimalProgram("invalid.FixedArrayInitializerMismatch", [
			instruction("bad.value", result("value.one", IRTInt(32, true)), IRIOConstant(IRCInt("1")), file, 2),
			instruction("bad.initialize", null, IRIOInitializeFixedArray(IRPLocal("local.fixed"), ["value.one"], IRISUninitialized, IRISInitialized), file, 3)
		], terminator(IRTReturn(null, []), file, 4), [
			local("local.fixed", IRTFixedArray(IRTInt(32, true), 2, "invalid.Length2"), IRLSAutomatic, IRISUninitialized, file, 1)
		], [], file);
	}

	static function zeroFixedArrayOverBudgetProgram():HxcIRProgram {
		final file = "test/negative/ZeroFixedArrayOverBudget.hx";
		return minimalProgram("invalid.ZeroFixedArrayOverBudget", [
			instruction("bad.zero-initialize", null, IRIOZeroInitializeFixedArray(IRPLocal("local.fixed"), IRISUninitialized, IRISInitialized), file, 2)
		], terminator(IRTReturn(null, []), file, 3), [
			local("local.fixed", IRTFixedArray(IRTInt(8, false), 65537, "invalid.Length65537"), IRLSAutomatic, IRISUninitialized, file, 1)
		], [], file);
	}

	static function zeroFixedArrayNonAutomaticProgram():HxcIRProgram {
		final file = "test/negative/ZeroFixedArrayNonAutomatic.hx";
		return minimalProgram("invalid.ZeroFixedArrayNonAutomatic", [
			instruction("bad.zero-initialize", null, IRIOZeroInitializeFixedArray(IRPLocal("local.fixed"), IRISUninitialized, IRISInitialized), file, 2)
		], terminator(IRTReturn(null, []), file, 3), [
			local("local.fixed", IRTFixedArray(IRTInt(8, false), 16, "invalid.Length16"), IRLSStatic, IRISUninitialized, file, 1)
		], [], file);
	}

	static function invalidStaticBoundsProofProgram():HxcIRProgram {
		final file = "test/negative/InvalidStaticBoundsProof.hx";
		return minimalProgram("invalid.InvalidStaticBoundsProof", [
			instruction("bad.index-claimed", result("value.index-claimed", IRTInt(32, true)), IRIOConstant(IRCInt("1")), file, 2),
			instruction("bad.bounds-claimed", null, IRIOBoundsCheck(IRPLocal("local.fixed"), "value.index-claimed", IRBPStaticProof(2, 0)), file, 3),
			instruction("bad.index-range", result("value.index-range", IRTInt(32, true)), IRIOConstant(IRCInt("2")), file, 4),
			instruction("bad.bounds-range", null, IRIOBoundsCheck(IRPLocal("local.fixed"), "value.index-range", IRBPStaticProof(2, 2)), file, 5)
		], terminator(IRTReturn(null, []), file, 4), [
			local("local.fixed", IRTFixedArray(IRTInt(32, true), 2, "invalid.Length2"), IRLSAutomatic, IRISInitialized, file, 1)
		], [], file);
	}

	static function uncheckedCollectionAccessProgram():HxcIRProgram {
		final file = "test/negative/UncheckedCollectionAccess.hx";
		return minimalProgram("invalid.UncheckedCollectionAccess", [
			instruction("bad.index", result("value.index", IRTInt(32, true)), IRIOConstant(IRCInt("0")), file, 2),
			instruction("bad.load", result("value.element", IRTInt(32, true)), IRIOLoad(IRPIndex(IRPLocal("local.fixed"), "value.index")), file, 3)
		], terminator(IRTReturn(null, []), file, 4), [
			local("local.fixed", IRTFixedArray(IRTInt(32, true), 2, "invalid.Length2"), IRLSAutomatic, IRISInitialized, file, 1)
		], [], file);
	}

	/** A check on only one branch must not authorize the shared join block. */
	static function nonDominatingBoundsProofProgram():HxcIRProgram {
		final file = "test/negative/NonDominatingBoundsProof.hx";
		final program = minimalProgram("invalid.NonDominatingBoundsProof", [], null, [
			local("local.fixed", IRTFixedArray(IRTInt(32, true), 2, "invalid.Length2"), IRLSAutomatic, IRISInitialized, file, 1)
		], [], file);
		final fn = program.modules[0].functions[0];
		fn.parameters.push(parameter("value.index", IRTInt(32, true), file, 1));
		fn.parameters.push(parameter("value.condition", IRTBool, file, 1));
		final checkedEdge:HxcIRBlockEdge = {targetBlockId: "checked", arguments: [], cleanup: []};
		final uncheckedEdge:HxcIRBlockEdge = {targetBlockId: "unchecked", arguments: [], cleanup: []};
		final joinEdge:HxcIRBlockEdge = {targetBlockId: "join", arguments: [], cleanup: []};
		fn.blocks.resize(0);
		final replacementBlocks:Array<HxcIRBlock> = [
			{
				id: "entry",
				parameters: [],
				instructions: [],
				terminator: terminator(IRTBranch("value.condition", checkedEdge, uncheckedEdge), file, 2),
				source: span(file, 2)
			},
			{
				id: "checked",
				parameters: [],
				instructions: [
					instruction("checked.bounds", null, IRIOBoundsCheck(IRPLocal("local.fixed"), "value.index", IRBPCheckedAbort("portable", "debug")), file, 3)
				],
				terminator: terminator(IRTJump(joinEdge), file, 4),
				source: span(file, 3, 4)
			},
			{
				id: "unchecked",
				parameters: [],
				instructions: [],
				terminator: terminator(IRTJump(joinEdge), file, 5),
				source: span(file, 5)
			},
			{
				id: "join",
				parameters: [],
				instructions: [
					instruction("bad.load", result("value.element", IRTInt(32, true)), IRIOLoad(IRPIndex(IRPLocal("local.fixed"), "value.index")), file, 6)
				],
				terminator: terminator(IRTReturn(null, []), file, 7),
				source: span(file, 6, 7)
			}
		];
		for (block in replacementBlocks)
			fn.blocks.push(block);
		return program;
	}

	static function unknownLoopBoundsGuardProgram():HxcIRProgram {
		final file = "test/negative/UnknownLoopBoundsGuard.hx";
		return minimalProgram("invalid.UnknownLoopBoundsGuard", [
			instruction("bad.span", null, IRIOInitializeSpan(IRPLocal("local.span"), IRPLocal("local.fixed"), IRISUninitialized, IRISInitialized), file, 2),
			instruction("bad.index", result("value.index", IRTAbiInteger(IRAKSize)), IRIOLoad(IRPLocal("local.index")), file, 3),
			instruction("bad.bounds", null, IRIOBoundsCheck(IRPLocal("local.span"), "value.index", IRBPLoopGuarded("missing.guard", "local.index", 2)), file, 4)
		], terminator(IRTReturn(null, []), file, 4), [
			local("local.fixed", IRTFixedArray(IRTInt(32, true), 2, "invalid.Length2"), IRLSAutomatic, IRISInitialized, file, 1),
			local("local.span", IRTSpan(IRTInt(32, true), false), IRLSAutomatic, IRISUninitialized, file, 1),
			local("local.index", IRTAbiInteger(IRAKSize), IRLSAutomatic, IRISInitialized, file, 1)
		], [], file);
	}

	static function voidReturnWithValueProgram():HxcIRProgram {
		final file = "test/negative/VoidReturnWithValue.hx";
		return minimalProgram("invalid.VoidReturnWithValue", [
			instruction("bad.value", result("value.return", IRTInt(32, true)), IRIOConstant(IRCInt("1")), file, 2)
		], terminator(IRTReturn("value.return", []), file, 3), [], [], file);
	}

	static function valueReturnWithoutValueProgram():HxcIRProgram {
		final file = "test/negative/ValueReturnWithoutValue.hx";
		return minimalProgram("invalid.ValueReturnWithoutValue", [], terminator(IRTReturn(null, []), file, 2), [], [], file, IRTInt(32, true));
	}

	static function returnTypeMismatchProgram():HxcIRProgram {
		final file = "test/negative/ReturnTypeMismatch.hx";
		return minimalProgram("invalid.ReturnTypeMismatch", [
			instruction("bad.value", result("value.return", IRTBool), IRIOConstant(IRCBool(true)), file, 2)
		], terminator(IRTReturn("value.return", []), file, 3), [], [], file,
			IRTInt(32, true));
	}

	static function cleanupOrderProgram():HxcIRProgram {
		final file = "test/negative/CleanupOrder.hx";
		final locals = [
			local("local.first", IRTInt(32, true), IRLSRegion("cleanup.bad"), IRISInitialized, file, 1),
			local("local.second", IRTInt(32, true), IRLSRegion("cleanup.bad"), IRISInitialized, file, 2)
		];
		final regions:Array<HxcIRCleanupRegion> = [
			{
				id: "cleanup.bad",
				parentId: null,
				actions: [
					cleanupAction("first", IRCADestroy(IRPLocal("local.first"), IRISInitialized, IRISDestroyed), file, 3),
					cleanupAction("second", IRCADestroy(IRPLocal("local.second"), IRISInitialized, IRISDestroyed), file, 4)
				],
				source: span(file, 3, 5)
			}
		];
		return minimalProgram("invalid.CleanupOrder", [], terminator(IRTReturn(null, [
			{regionId: "cleanup.bad", actionId: "first"},
			{regionId: "cleanup.bad", actionId: "second"}
		]), file, 6), locals, regions, file);
	}

	static function absoluteSourceProgram():HxcIRProgram {
		final program = minimalProgram("invalid.AbsoluteSource", [], terminator(IRTReturn(null, []), "test/negative/AbsoluteSource.hx", 2), [], [],
			"test/negative/AbsoluteSource.hx");
		program.modules[0] = {
			id: program.modules[0].id,
			types: program.modules[0].types,
			typeInstances: program.modules[0].typeInstances,
			globals: program.modules[0].globals,
			functions: program.modules[0].functions,
			source: span("/tmp/private/AbsoluteSource.hx", 1)
		};
		return program;
	}

	static function primitiveRuntimeConversionProgram():HxcIRProgram {
		final file = "test/negative/PrimitiveRuntimeConversion.hx";
		return minimalProgram("invalid.PrimitiveRuntimeConversion", [
			instruction("bad.source", result("value.source", IRTInt(32, true)), IRIOConstant(IRCInt("1")), file, 2),
			instruction("bad.convert", result("value.target", IRTFloat(64)),
				IRIOConvert("value.source", IRCNumericExact, IRTFloat(64), IRIRuntime("primitive-conversion"), null), file, 3)
		], terminator(IRTReturn(null, []), file, 4), [], [], file);
	}

	static function invalidFloat32NarrowProgram():HxcIRProgram {
		final file = "test/negative/InvalidFloat32Narrow.hx";
		return minimalProgram("invalid.InvalidFloat32Narrow", [
			instruction("bad.source", result("value.source", IRTFloat(64)), IRIOConstant(IRCFloat("1.0")), file, 2),
			instruction("bad.convert", result("value.target", IRTFloat(64)),
				IRIOConvert("value.source", IRCNumericRoundBinary32, IRTFloat(64), IRIStatic, null), file, 3)
		], terminator(IRTReturn(null, []), file, 4), [], [], file);
	}

	static function invalidFloat32WidenProgram():HxcIRProgram {
		final file = "test/negative/InvalidFloat32Widen.hx";
		return minimalProgram("invalid.InvalidFloat32Widen", [
			instruction("bad.source", result("value.source", IRTFloat(32)), IRIOConstant(IRCFloat("1.0")), file, 2),
			instruction("bad.convert", result("value.target", IRTFloat(32)),
				IRIOConvert("value.source", IRCNumericWidenBinary64, IRTFloat(32), IRIStatic, null), file, 3)
		], terminator(IRTReturn(null, []), file, 4), [], [], file);
	}

	static function nullableUnwrapWithoutFailureProgram():HxcIRProgram {
		final file = "test/negative/NullableUnwrapWithoutFailure.hx";
		return minimalProgram("invalid.NullableUnwrapWithoutFailure", [
			instruction("bad.nullable", result("value.nullable", IRTNullable(IRTInt(32, true), IRNTagged)), IRIOConstant(IRCNull), file, 2),
			instruction("bad.unwrap", result("value.unwrapped", IRTInt(32, true)),
				IRIOConvert("value.nullable", IRCNullableUnwrap, IRTInt(32, true), IRIStatic, null), file, 3)
		], terminator(IRTReturn(null, []), file, 4), [], [], file);
	}

	static function stringByteLengthMismatchProgram():HxcIRProgram {
		final file = "test/negative/StringByteLengthMismatch.hx";
		return minimalProgram("invalid.StringByteLengthMismatch", [
			instruction("bad.string", result("value.string", IRTString), IRIOConstant(IRCString("é🙂", 3)), file, 2)
		], terminator(IRTReturn(null, []), file, 3), [], [], file);
	}

	static function cstringByteLengthMismatchProgram():HxcIRProgram {
		final file = "test/negative/CStringByteLengthMismatch.hx";
		return minimalProgram("invalid.CStringByteLengthMismatch", [
			instruction("bad.cstring", result("value.cstring", IRTCString), IRIOConstant(IRCCStringLiteral("é🙂", 3)), file, 2)
		], terminator(IRTReturn(null, []), file, 3), [], [], file);
	}

	static function cstringEmbeddedNulProgram():HxcIRProgram {
		final file = "test/negative/CStringEmbeddedNul.hx";
		return minimalProgram("invalid.CStringEmbeddedNul", [
			instruction("bad.cstring", result("value.cstring", IRTCString), IRIOConstant(IRCCStringLiteral("before\x00after", 12)), file, 2)
		], terminator(IRTReturn(null, []), file, 3), [], [], file);
	}

	static function ioFailurePolicyProgram():HxcIRProgram {
		final file = "test/negative/IoFailurePolicy.hx";
		return minimalProgram("invalid.IoFailurePolicy", [
			instruction("bad.string", result("value.string", IRTString), IRIOConstant(IRCString("output", 6)), file, 2),
			instruction("bad.output", null, IRIOCall(call(IRCDRuntime("io", "sys-println-literal"), ["value.string"], IRTVoid)), file, 3)
		], terminator(IRTReturn(null, []), file, 4), [], [], file);
	}

	/** Reject a forged allocation-backed String operation before C symbol choice. */
	static function invalidManagedStringCallProgram():HxcIRProgram {
		final file = "test/negative/InvalidManagedStringCall.hx";
		return minimalProgram("invalid.InvalidManagedStringCall", [
			instruction("bad.string", result("value.string", IRTManagedString), IRIOConstant(IRCString("", 0)), file, 2),
			instruction("bad.from-scalar", result("value.result", IRTBool), IRIOCall(call(IRCDRuntime("string", "from-scalar"), ["value.string"], IRTBool)),
				file, 3)
		], terminator(IRTReturn(null, []), file, 4), [], [], file);
	}

	/** Reject a substring call whose typed shape cannot match the runtime ABI. */
	static function invalidStringSubstringCallProgram():HxcIRProgram {
		final file = "test/negative/InvalidStringSubstringCall.hx";
		return minimalProgram("invalid.InvalidStringSubstringCall", [
			instruction("bad.string", result("value.string", IRTManagedString), IRIOConstant(IRCString("text", 4)), file, 2),
			instruction("bad.index", result("value.index", IRTInt(32, true)), IRIOConstant(IRCInt("1")), file, 3),
			instruction("bad.substring", result("value.result", IRTString),
				IRIOCall(call(IRCDRuntime("string-scalar", "substring"), ["value.string", "value.index"], IRTString)), file, 4)
		], terminator(IRTReturn(null, []), file, 5), [], [], file);
	}

	/**
		Reject a runtime family label whose generic shape is not String-keyed.

		Source lowering decides which exact `V` families have complete Map
		lifetimes; HxcIR independently proves the structural runtime contract
		`Map<String, V>`. A malformed producer must not attach the StringMap
		runtime family to `Map<Int, Bool>`, even though Bool itself is admitted.
	**/
	static function invalidStringMapShapeProgram():HxcIRProgram {
		final file = "test/negative/InvalidStringMapShape.hx";
		final mapType:HxcIRTypeDeclaration = {
			id: "type.invalid-string-map",
			displayName: "Map<Int, Bool>",
			kind: IRTKReference,
			source: span(file, 1)
		};
		final mapInstance:HxcIRTypeInstance = {
			id: "instance.invalid-string-map",
			declarationId: mapType.id,
			arguments: [IRTInt(32, true), IRTBool],
			representation: IRRManaged("string-map"),
			source: span(file, 1)
		};
		final program = minimalProgram("invalid.InvalidStringMapShape", [
			instruction("value.key", result("value.key", IRTString), IRIOConstant(IRCString("key", 3)), file, 2),
			instruction("bad.equal", result("value.equal", IRTBool), IRIOBinary("haxe.string-map-reference.equal", "value.map", "value.map", IRIStatic), file,
				3),
			instruction("bad.exists", result("value.exists", IRTBool),
				IRIOCall(call(IRCDRuntime("string-map", "exists"), ["value.map", "value.key"], IRTBool, {
					kind: IRFNativeStatus,
					target: IRFTAbort,
					arguments: [],
					cleanup: []
				})), file, 4)
		], terminator(IRTReturn(null, []), file, 5), [], [], file);
		program.modules[0].types.push(mapType);
		program.modules[0].typeInstances.push(mapInstance);
		program.modules[0].functions[0].parameters.push(parameter("value.map", IRTInstance(mapInstance.id), file, 1));
		return program;
	}

	/**
		Reject an Array.pop operation whose result cannot represent Haxe null.

		A nonempty pop moves one element out of the Array, while an empty pop
		returns `null`. The semantic IR must therefore name either a tagged
		optional of the exact element type or an exact element carrier, such as a
		managed pointer, whose null value already represents absence. Accepting
		plain `Bool` here would erase the empty-array case before C is selected.
	**/
	static function invalidArrayPopShapeProgram():HxcIRProgram {
		final file = "test/negative/InvalidArrayPopShape.hx";
		final arrayType:HxcIRTypeDeclaration = {
			id: "type.invalid-array-pop",
			displayName: "Array<Int>",
			kind: IRTKReference,
			source: span(file, 1)
		};
		final arrayInstance:HxcIRTypeInstance = {
			id: "instance.invalid-array-pop",
			declarationId: arrayType.id,
			arguments: [IRTInt(32, true)],
			representation: IRRManaged("array"),
			source: span(file, 1)
		};
		final program = minimalProgram("invalid.InvalidArrayPopShape", [
			instruction("bad.pop", result("value.result", IRTBool), IRIOCall(call(IRCDRuntime("array", "pop"), ["value.array"], IRTBool, {
				kind: IRFNativeStatus,
				target: IRFTAbort,
				arguments: [],
				cleanup: []
			})), file, 2)
		], terminator(IRTReturn(null, []), file, 3), [], [], file);
		program.modules[0].types.push(arrayType);
		program.modules[0].typeInstances.push(arrayInstance);
		program.modules[0].functions[0].parameters.push(parameter("value.array", IRTInstance(arrayInstance.id), file, 1));
		return program;
	}

	/**
		Reject an Array.shift operation whose result cannot represent Haxe null.

		Like `pop`, an empty `shift` returns `null`, while a nonempty operation
		transfers the exact element owner. Keeping a separate malformed operation
		proves the validator does not accidentally admit `shift` merely because
		its C projection resembles the older `pop` path.
	**/
	static function invalidArrayShiftShapeProgram():HxcIRProgram {
		final file = "test/negative/InvalidArrayShiftShape.hx";
		final arrayType:HxcIRTypeDeclaration = {
			id: "type.invalid-array-shift",
			displayName: "Array<Int>",
			kind: IRTKReference,
			source: span(file, 1)
		};
		final arrayInstance:HxcIRTypeInstance = {
			id: "instance.invalid-array-shift",
			declarationId: arrayType.id,
			arguments: [IRTInt(32, true)],
			representation: IRRManaged("array"),
			source: span(file, 1)
		};
		final program = minimalProgram("invalid.InvalidArrayShiftShape", [
			instruction("bad.shift", result("value.result", IRTBool), IRIOCall(call(IRCDRuntime("array", "shift"), ["value.array"], IRTBool, {
				kind: IRFNativeStatus,
				target: IRFTAbort,
				arguments: [],
				cleanup: []
			})), file, 2)
		], terminator(IRTReturn(null, []), file, 3), [], [], file);
		program.modules[0].types.push(arrayType);
		program.modules[0].typeInstances.push(arrayInstance);
		program.modules[0].functions[0].parameters.push(parameter("value.array", IRTInstance(arrayInstance.id), file, 1));
		return program;
	}

	/**
		Reject an Array clear whose receiver has not passed an earlier null check.

		The C projection reaches the low-level Array storage inside the managed
		reference. HxcIR must therefore prove the reference is non-null before
		the syntax layer is allowed to select that member access.
	**/
	static function invalidArrayResizeNullProofProgram():HxcIRProgram {
		final file = "test/negative/InvalidArrayResizeNullProof.hx";
		final arrayType:HxcIRTypeDeclaration = {
			id: "type.invalid-array-resize",
			displayName: "Array<Int>",
			kind: IRTKReference,
			source: span(file, 1)
		};
		final arrayInstance:HxcIRTypeInstance = {
			id: "instance.invalid-array-resize",
			declarationId: arrayType.id,
			arguments: [IRTInt(32, true)],
			representation: IRRManaged("array"),
			source: span(file, 1)
		};
		final program = minimalProgram("invalid.InvalidArrayResizeNullProof", [
			instruction("bad.resize", null, IRIOCall(call(IRCDRuntime("array", "resize-zero"), ["value.array"], IRTVoid, {
				kind: IRFNativeStatus,
				target: IRFTAbort,
				arguments: [],
				cleanup: []
			})), file, 2)
		], terminator(IRTReturn(null, []), file, 3), [], [], file);
		program.modules[0].types.push(arrayType);
		program.modules[0].typeInstances.push(arrayInstance);
		program.modules[0].functions[0].parameters.push(parameter("value.array", IRTInstance(arrayInstance.id), file, 1));
		return program;
	}

	static function defaultInitializationTypeProgram():HxcIRProgram {
		final file = "test/negative/DefaultInitializationType.hx";
		return minimalProgram("invalid.DefaultInitializationType", [
			instruction("bad.default", null, IRIODefaultInitialize(IRPLocal("local.value"), IRISUninitialized, IRISInitialized), file, 2)
		], terminator(IRTReturn(null, []), file, 3), [
			local("local.value", IRTInt(32, true), IRLSAutomatic, IRISUninitialized, file, 1)
		], [], file);
	}

	/** Reject a direct carrier when one conditional path reaches its load unwritten. */
	static function uninitializedCarrierReadProgram():HxcIRProgram {
		final file = "test/negative/UninitializedCarrierRead.hx";
		final program = aggregateProgram(file, [
			instruction("bad.declare", null, IRIODeclareUninitialized(IRPLocal("local.result")), file, 2)
		], [
			local("local.result", IRTInstance("instance.record"), IRLSAutomatic, IRISUninitialized, file, 1)
		], "invalid.UninitializedCarrierRead");
		final fn = program.modules[0].functions[0];
		fn.parameters.push(parameter("value.condition", IRTBool, file, 1));
		fn.parameters.push(parameter("value.record", IRTInstance("instance.record"), file, 1));
		fn.blocks.splice(0, 1);
		fn.blocks.push(block("entry", [
			instruction("bad.declare", null, IRIODeclareUninitialized(IRPLocal("local.result")), file, 2)
		], IRTBranch("value.condition", edge("true"), edge("false")), file, 2));
		fn.blocks.push(block("true", [
			instruction("true.store", null, IRIOStore(IRPLocal("local.result"), "value.record"), file, 3)
		], IRTJump(edge("join")), file, 3));
		fn.blocks.push(block("false", [], IRTJump(edge("join")), file, 4));
		fn.blocks.push(block("join", [
			instruction("bad.load", result("value.result", IRTInstance("instance.record")), IRIOLoad(IRPLocal("local.result")), file, 5)
		], IRTReturn(null, []), file, 5));
		return program;
	}

	/** Reject a loop re-entry that reads the prior iteration's direct carrier. */
	static function uninitializedCarrierLoopReentryReadProgram():HxcIRProgram {
		final file = "test/negative/UninitializedCarrierLoopReentryRead.hx";
		final program = aggregateProgram(file, [], [
			local("local.result", IRTInstance("instance.record"), IRLSAutomatic, IRISUninitialized, file, 1)
		], "invalid.UninitializedCarrierLoopReentryRead");
		final fn = program.modules[0].functions[0];
		fn.parameters.push(parameter("value.condition", IRTBool, file, 1));
		fn.parameters.push(parameter("value.record", IRTInstance("instance.record"), file, 1));
		fn.blocks.splice(0, 1);
		fn.blocks.push(block("entry", [
			instruction("entry.initialize", null, IRIOInitialize(IRPLocal("local.result"), "value.record", IRISUninitialized, IRISInitialized), file, 2)
		], IRTJump(edge("loop")), file, 2));
		fn.blocks.push(block("loop", [
			instruction("bad.prior-iteration-load", result("value.prior", IRTInstance("instance.record")), IRIOLoad(IRPLocal("local.result")), file, 3),
			instruction("loop.declare", null, IRIODeclareUninitialized(IRPLocal("local.result")), file, 4),
			instruction("loop.store", null, IRIOStore(IRPLocal("local.result"), "value.record"), file, 5)
		], IRTBranch("value.condition", edge("loop"), edge("exit")), file, 6));
		fn.blocks.push(block("exit", [
			instruction("exit.load", result("value.result", IRTInstance("instance.record")), IRIOLoad(IRPLocal("local.result")), file, 7)
		], IRTReturn(null, []), file, 7));
		return program;
	}

	/** Reject a carrier read placed between its no-value declaration and conditional branch. */
	static function uninitializedCarrierReadBeforeBranchProgram():HxcIRProgram {
		final file = "test/negative/UninitializedCarrierReadBeforeBranch.hx";
		final program = aggregateProgram(file, [], [
			local("local.result", IRTInstance("instance.record"), IRLSAutomatic, IRISUninitialized, file, 1)
		], "invalid.UninitializedCarrierReadBeforeBranch");
		final fn = program.modules[0].functions[0];
		fn.parameters.push(parameter("value.condition", IRTBool, file, 1));
		fn.parameters.push(parameter("value.record", IRTInstance("instance.record"), file, 1));
		fn.blocks.splice(0, 1);
		fn.blocks.push(block("entry", [
			instruction("bad.declare", null, IRIODeclareUninitialized(IRPLocal("local.result")), file, 2),
			instruction("bad.early-load", result("value.early", IRTInstance("instance.record")), IRIOLoad(IRPLocal("local.result")), file, 2)
		], IRTBranch("value.condition", edge("true"), edge("false")), file, 2));
		fn.blocks.push(block("true", [
			instruction("true.store", null, IRIOStore(IRPLocal("local.result"), "value.record"), file, 3)
		], IRTJump(edge("join")), file, 3));
		fn.blocks.push(block("false", [
			instruction("false.store", null, IRIOStore(IRPLocal("local.result"), "value.record"), file, 4)
		], IRTJump(edge("join")), file, 4));
		fn.blocks.push(block("join", [
			instruction("join.load", result("value.result", IRTInstance("instance.record")), IRIOLoad(IRPLocal("local.result")), file, 5)
		], IRTReturn(null, []), file, 5));
		return program;
	}

	/** Reject a switch carrier when its default path reaches the join unwritten. */
	static function uninitializedSwitchCarrierReadProgram():HxcIRProgram {
		final file = "test/negative/UninitializedSwitchCarrierRead.hx";
		final program = aggregateProgram(file, [], [
			local("local.result", IRTInstance("instance.record"), IRLSAutomatic, IRISUninitialized, file, 1)
		], "invalid.UninitializedSwitchCarrierRead");
		final fn = program.modules[0].functions[0];
		fn.parameters.push(parameter("value.subject", IRTInt(32, true), file, 1));
		fn.parameters.push(parameter("value.record", IRTInstance("instance.record"), file, 1));
		fn.blocks.splice(0, 1);
		fn.blocks.push(block("entry", [
			instruction("bad.declare", null, IRIODeclareUninitialized(IRPLocal("local.result")), file, 2)
		], IRTSwitch("value.subject", [
			{
				value: IRCInt("0"),
				edge: edge("case")
			}
			], edge("default")), file, 2));
		fn.blocks.push(block("case", [
			instruction("case.store", null, IRIOStore(IRPLocal("local.result"), "value.record"), file, 3)
		], IRTJump(edge("join")), file, 3));
		fn.blocks.push(block("default", [], IRTJump(edge("join")), file, 4));
		fn.blocks.push(block("join", [
			instruction("bad.load", result("value.result", IRTInstance("instance.record")), IRIOLoad(IRPLocal("local.result")), file, 5)
		], IRTReturn(null, []), file, 5));
		return program;
	}

	/** Reject the no-initial-value carrier for a reference-counted value. */
	static function managedUninitializedCarrierProgram():HxcIRProgram {
		final file = "test/negative/ManagedUninitializedCarrier.hx";
		final managedType = IRTInstance("instance.managed");
		final program = minimalProgram("invalid.ManagedUninitializedCarrier", [
			instruction("bad.declare", null, IRIODeclareUninitialized(IRPLocal("local.result")), file, 2)
		],
			terminator(IRTBranch("value.condition", edge("true"), edge("false")), file, 2),
			[local("local.result", managedType, IRLSAutomatic, IRISUninitialized, file, 1)], [], file);
		program.modules[0].types.push({
			id: "type.managed",
			displayName: "invalid.Managed",
			kind: IRTKReference,
			source: span(file, 1)
		});
		program.modules[0].typeInstances.push({
			id: "instance.managed",
			declarationId: "type.managed",
			arguments: [],
			representation: IRRManaged("managed-test"),
			source: span(file, 1)
		});
		final fn = program.modules[0].functions[0];
		fn.parameters.push(parameter("value.condition", IRTBool, file, 1));
		fn.parameters.push(parameter("value.managed", managedType, file, 1));
		fn.blocks.push(block("true", [
			instruction("true.store", null, IRIOStore(IRPLocal("local.result"), "value.managed"), file, 3)
		], IRTJump(edge("join")), file, 3));
		fn.blocks.push(block("false", [
			instruction("false.store", null, IRIOStore(IRPLocal("local.result"), "value.managed"), file, 4)
		], IRTJump(edge("join")), file, 4));
		fn.blocks.push(block("join", [
			instruction("join.load", result("value.result", managedType), IRIOLoad(IRPLocal("local.result")), file, 5)
		], IRTReturn(null, []), file, 5));
		return program;
	}

	/** Reject a borrowed parameter falsely labeled as a fresh owner. */
	static function managedCarrierBorrowMovedAsFreshProgram():HxcIRProgram {
		return managedCarrierValidationProgram("invalid.ManagedCarrierBorrowMovedAsFresh", IRMCAMoveFresh, true,
			"enum-lifecycle:instance.managed-choice:destroy");
	}

	/** Reject a normal conditional arm that reaches the join without an owner. */
	static function managedCarrierMissingAcquireProgram():HxcIRProgram {
		return managedCarrierValidationProgram("invalid.ManagedCarrierMissingAcquire",
			IRMCARetainBorrowed(IRIProgramLocal("enum-lifecycle:instance.managed-choice:retain")), false, "enum-lifecycle:instance.managed-choice:destroy");
	}

	/** Reject a managed switch when its default path reaches the move without an owner. */
	static function managedSwitchCarrierMissingAcquireProgram():HxcIRProgram {
		return managedCarrierValidationProgram("invalid.ManagedSwitchCarrierMissingAcquire",
			IRMCARetainBorrowed(IRIProgramLocal("enum-lifecycle:instance.managed-choice:retain")), false, "enum-lifecycle:instance.managed-choice:destroy",
			true);
	}

	/** Reject lifecycle helpers belonging to a different enum specialization. */
	static function managedCarrierLifecycleMismatchProgram():HxcIRProgram {
		return managedCarrierValidationProgram("invalid.ManagedCarrierLifecycleMismatch",
			IRMCARetainBorrowed(IRIProgramLocal("enum-lifecycle:instance.managed-choice:retain")), true, "enum-lifecycle:instance.other:destroy");
	}

	/**
	 * Reject enum helpers accidentally paired with a managed String carrier.
	 *
	 * Both branches otherwise follow the valid carrier protocol. Keeping that
	 * flow valid isolates the exact lifecycle mismatch: String ownership must
	 * use the shared String runtime, never an unrelated generated enum helper.
	 */
	static function managedStringCarrierLifecycleMismatchProgram():HxcIRProgram {
		final file = "test/negative/ManagedStringCarrierLifecycleMismatch.hx";
		final parameterSource = span(file, 1);
		final carrierPlace = IRPLocal("local.result");
		final functionPlan:HxcIRFunction = {
			id: "fn.invalid.managed-string-carrier",
			displayName: "invalid.ManagedStringCarrierLifecycleMismatch.main",
			parameters: [
				{id: "value.condition", type: IRTBool, source: parameterSource},
				{id: "value.borrowed", type: IRTManagedString, source: parameterSource}
			],
			borrowedClassParameterIds: [],
			borrowedClassLocalIds: [],
			managedRoots: [],
			locals: [
				local("local.result", IRTManagedString, IRLSAutomatic, IRISUninitialized, file, 2)
			],
			returnType: IRTManagedString,
			failureConvention: IRFCInfallible,
			entryBlockId: "entry",
			blocks: [
				block("entry", [
					instruction("managed.declare", null, IRIODeclareManagedCarrier(carrierPlace, IRIProgramLocal("enum-lifecycle:instance.other:destroy")),
						file, 2)
				], IRTBranch("value.condition", edge("true"), edge("false")), file, 2),
				block("true", [
					instruction("managed.acquire-true", null,
						IRIOAcquireManagedCarrier(carrierPlace, "value.borrowed", IRMCARetainBorrowed(IRIRuntime("string"))), file, 3)
				], IRTJump(edge("join")), file, 3),
				block("false", [
					instruction("managed.acquire-false", null,
						IRIOAcquireManagedCarrier(carrierPlace, "value.borrowed", IRMCARetainBorrowed(IRIRuntime("string"))), file, 4)
				], IRTJump(edge("join")), file, 4),
				block("join", [
					instruction("managed.move", result("value.result", IRTManagedString), IRIOMoveManagedCarrier(carrierPlace), file, 5)
				], IRTReturn("value.result", []), file, 5)
			],
			cleanupRegions: [],
			source: span(file, 1, 5)
		};
		return {
			schemaVersion: HxcIRValidator.SCHEMA_VERSION,
			dynamicPlan: emptyDynamic(),
			dispatch: emptyDispatch(),
			modules: [
				{
					id: "invalid.ManagedStringCarrierLifecycleMismatch",
					types: [],
					typeInstances: [],
					globals: [],
					functions: [functionPlan],
					source: span(file, 1, 5)
				}
			]
		};
	}

	/**
	 * Build one Bytes carrier and optionally pair it with the wrong runtime.
	 *
	 * Bytes is a reference-counted handle, so both retaining a borrowed arm and
	 * releasing an unconsumed carrier must use the Bytes runtime. The malformed
	 * variant keeps the control flow valid and changes only that lifecycle.
	 */
	static function managedBytesCarrierValidationProgram(wrongLifecycle:Bool):HxcIRProgram {
		final file = wrongLifecycle ? "test/negative/ManagedBytesCarrierLifecycleMismatch.hx" : COVERAGE_SOURCE;
		final bytesType:HxcIRTypeDeclaration = {
			id: "type.carrier-bytes",
			displayName: "haxe.io.Bytes",
			kind: IRTKReference,
			source: span(file, 1)
		};
		final bytesInstance:HxcIRTypeInstance = {
			id: "instance.carrier-bytes",
			declarationId: bytesType.id,
			arguments: [],
			representation: IRRManaged("bytes"),
			source: span(file, 1)
		};
		final bytesRef = IRTInstance(bytesInstance.id);
		final lifecycle = IRIRuntime(wrongLifecycle ? "string" : "bytes");
		final carrierPlace = IRPLocal("local.bytes-result");
		final fn:HxcIRFunction = {
			id: "fn.coverage.bytes-carrier",
			displayName: "coverage.IR.bytesCarrier",
			parameters: [
				parameter("value.condition", IRTBool, file, 1),
				parameter("value.borrowed", bytesRef, file, 1)
			],
			borrowedClassParameterIds: [],
			borrowedClassLocalIds: [],
			managedRoots: [],
			locals: [local("local.bytes-result", bytesRef, IRLSAutomatic, IRISUninitialized, file, 2)],
			returnType: bytesRef,
			failureConvention: IRFCInfallible,
			entryBlockId: "entry",
			blocks: [
				block("entry", [
					instruction("bytes.declare", null, IRIODeclareManagedCarrier(carrierPlace, lifecycle), file, 2)
				], IRTBranch("value.condition", edge("true"), edge("false")), file, 2),
				block("true", [
					instruction("bytes.acquire-true", null, IRIOAcquireManagedCarrier(carrierPlace, "value.borrowed", IRMCARetainBorrowed(lifecycle)), file, 3)
				], IRTJump(edge("join")), file, 3),
				block("false", [
					instruction("bytes.acquire-false", null, IRIOAcquireManagedCarrier(carrierPlace, "value.borrowed", IRMCARetainBorrowed(lifecycle)), file, 4)
				], IRTJump(edge("join")), file, 4),
				block("join", [
					instruction("bytes.move", result("value.bytes-result", bytesRef), IRIOMoveManagedCarrier(carrierPlace), file, 5)
				], IRTReturn("value.bytes-result", []), file, 5)
			],
			cleanupRegions: [],
			source: span(file, 1, 5)
		};
		return {
			schemaVersion: HxcIRValidator.SCHEMA_VERSION,
			dynamicPlan: emptyDynamic(),
			dispatch: emptyDispatch(),
			modules: [
				{
					id: wrongLifecycle ? "invalid.ManagedBytesCarrierLifecycleMismatch" : "coverage.ManagedBytesCarrier",
					types: [bytesType],
					typeInstances: [bytesInstance],
					globals: [],
					functions: [fn],
					source: span(file, 1, 5)
				}
			]
		};
	}

	/**
	 * Build one initialized tagged Bytes optional with exact or invalid cleanup.
	 *
	 * The valid form proves the semantic IR admits explicit absence around a
	 * managed Bytes payload. The malformed form changes only the named payload
	 * family, so the validator must reject applying another owner's cleanup plan.
	 */
	static function nullableBytesCleanupValidationProgram(wrongLifecycle:Bool):HxcIRProgram {
		final file = wrongLifecycle ? "test/negative/NullableBytesCleanupLifecycleMismatch.hx" : COVERAGE_SOURCE;
		final bytesType:HxcIRTypeDeclaration = {
			id: "type.optional-bytes",
			displayName: "haxe.io.Bytes",
			kind: IRTKReference,
			source: span(file, 1)
		};
		final bytesInstance:HxcIRTypeInstance = {
			id: "instance.optional-bytes",
			declarationId: bytesType.id,
			arguments: [],
			representation: IRRManaged("bytes"),
			source: span(file, 1)
		};
		final optionalType = IRTNullable(IRTInstance(bytesInstance.id), IRNTagged);
		final cleanupStep:HxcIRCleanupStep = {regionId: "cleanup.optional-bytes", actionId: "release-optional-bytes"};
		final fn:HxcIRFunction = {
			id: wrongLifecycle ? "fn.invalid.nullable-bytes-cleanup" : "fn.coverage.nullable-bytes-cleanup",
			displayName: wrongLifecycle ? "invalid.NullableBytesCleanupLifecycleMismatch.main" : "coverage.IR.nullableBytesCleanup",
			parameters: [],
			borrowedClassParameterIds: [],
			borrowedClassLocalIds: [],
			managedRoots: [],
			locals: [
				local("local.optional-bytes", optionalType, IRLSAutomatic, IRISInitialized, file, 2)
			],
			returnType: IRTVoid,
			failureConvention: IRFCInfallible,
			entryBlockId: "entry",
			blocks: [block("entry", [], IRTReturn(null, [cleanupStep]), file, 3)],
			cleanupRegions: [
				{
					id: "cleanup.optional-bytes",
					parentId: null,
					actions: [
						cleanupAction("release-optional-bytes",
							IRCARelease(IRPLocal("local.optional-bytes"),
								wrongLifecycle ? IRIProgramLocal("optional-lifecycle:string:optional.bytes:destroy") : IRIProgramLocal("optional-lifecycle:bytes:optional.bytes:destroy")),
							file, 2)
					],
					source: span(file, 2, 3)
				}
			],
			source: span(file, 1, 3)
		};
		return {
			schemaVersion: HxcIRValidator.SCHEMA_VERSION,
			dynamicPlan: emptyDynamic(),
			dispatch: emptyDispatch(),
			modules: [
				{
					id: wrongLifecycle ? "invalid.NullableBytesCleanupLifecycleMismatch" : "coverage.NullableBytesCleanup",
					types: [bytesType],
					typeInstances: [bytesInstance],
					globals: [],
					functions: [fn],
					source: span(file, 1, 3)
				}
			]
		};
	}

	/**
	 * Build one Array carrier and optionally give it the wrong ownership model.
	 *
	 * A reference-counted Array must use the Array runtime for both retain and
	 * release. A collector-backed Array instead belongs to the precise root
	 * planner and cannot be treated as a reference-counted carrier merely because
	 * both representations use a C pointer.
	 */
	static function arrayCarrierValidationProgram(wrongLifecycle:Bool, collectorBacked:Bool):HxcIRProgram {
		final file = wrongLifecycle || collectorBacked ? "test/negative/ManagedArrayCarrier.hx" : COVERAGE_SOURCE;
		final arrayType:HxcIRTypeDeclaration = {
			id: "type.carrier-array",
			displayName: "Array<Int>",
			kind: IRTKReference,
			source: span(file, 1)
		};
		final arrayInstance:HxcIRTypeInstance = {
			id: "instance.carrier-array",
			declarationId: arrayType.id,
			arguments: [IRTInt(32, true)],
			representation: IRRManaged(collectorBacked ? "gc" : "array"),
			source: span(file, 1)
		};
		final arrayRef = IRTInstance(arrayInstance.id);
		final lifecycle = IRIRuntime(wrongLifecycle ? "string" : "array");
		final carrierPlace = IRPLocal("local.array-result");
		final fn:HxcIRFunction = {
			id: "fn.coverage.array-carrier",
			displayName: "coverage.IR.arrayCarrier",
			parameters: [
				parameter("value.condition", IRTBool, file, 1),
				parameter("value.borrowed", arrayRef, file, 1)
			],
			borrowedClassParameterIds: [],
			borrowedClassLocalIds: [],
			managedRoots: collectorBacked ? [
				{
					id: "root.array-parameter",
					valueId: "value.borrowed",
					projections: [],
					source: span(file, 1)
				},
				{
					id: "root.array-result",
					valueId: "value.array-result",
					projections: [],
					source: span(file, 5)
				}
			] : [],
			locals: [local("local.array-result", arrayRef, IRLSAutomatic, IRISUninitialized, file, 2)],
			returnType: arrayRef,
			failureConvention: IRFCInfallible,
			entryBlockId: "entry",
			blocks: [
				block("entry", [
					instruction("array.declare", null, IRIODeclareManagedCarrier(carrierPlace, lifecycle), file, 2)
				], IRTBranch("value.condition", edge("true"), edge("false")), file, 2),
				block("true", [
					instruction("array.acquire-true", null, IRIOAcquireManagedCarrier(carrierPlace, "value.borrowed", IRMCARetainBorrowed(lifecycle)), file, 3)
				], IRTJump(edge("join")), file, 3),
				block("false", [
					instruction("array.acquire-false", null, IRIOAcquireManagedCarrier(carrierPlace, "value.borrowed", IRMCARetainBorrowed(lifecycle)), file, 4)
				], IRTJump(edge("join")), file, 4),
				block("join", [
					instruction("array.move", result("value.array-result", arrayRef), IRIOMoveManagedCarrier(carrierPlace), file, 5)
				], IRTReturn("value.array-result", []), file, 5)
			],
			cleanupRegions: [],
			source: span(file, 1, 5)
		};
		return {
			schemaVersion: HxcIRValidator.SCHEMA_VERSION,
			dynamicPlan: emptyDynamic(),
			dispatch: emptyDispatch(),
			modules: [
				{
					id: wrongLifecycle ? "invalid.ManagedArrayCarrierLifecycle" : collectorBacked ? "invalid.CollectorArrayCarrier" : "coverage.ArrayCarrier",
					types: [arrayType],
					typeInstances: [arrayInstance],
					globals: [],
					functions: [fn],
					source: span(file, 1, 5)
				}
			]
		};
	}

	/**
	 * Build one managed closed-record carrier and optionally mismatch its helper.
	 *
	 * The fresh arm constructs a record whose String field already has one owner;
	 * the borrowed arm uses the record's generated retain helper. The join then
	 * moves exactly one complete record owner. This isolates the record-specific
	 * lifecycle contract from the larger Caxecraft program that exposed it.
	 */
	static function managedAggregateCarrierValidationProgram(wrongLifecycle:Bool):HxcIRProgram {
		final file = wrongLifecycle ? "test/negative/ManagedAggregateCarrier.hx" : COVERAGE_SOURCE;
		final aggregateType:HxcIRTypeDeclaration = {
			id: "type.managed-record",
			displayName: "coverage.ManagedRecord",
			kind: IRTKAggregate([
				{
					name: "text",
					type: IRTManagedString,
					mutable: false,
					source: span(file, 1)
				}
			]),
			source: span(file, 1)
		};
		final aggregateInstance:HxcIRTypeInstance = {
			id: "instance.managed-record",
			declarationId: aggregateType.id,
			arguments: [],
			representation: IRRDirect,
			source: span(file, 1)
		};
		final aggregateRef = IRTInstance(aggregateInstance.id);
		final retain = IRIProgramLocal("aggregate-lifecycle:instance.managed-record:retain");
		final destroy = IRIProgramLocal(wrongLifecycle ? "aggregate-lifecycle:instance.other:destroy" : "aggregate-lifecycle:instance.managed-record:destroy");
		final carrierPlace = IRPLocal("local.record-result");
		final fn:HxcIRFunction = {
			id: "fn.coverage.managed-record-carrier",
			displayName: "coverage.IR.managedRecordCarrier",
			parameters: [
				parameter("value.condition", IRTBool, file, 1),
				parameter("value.borrowed", aggregateRef, file, 1),
				parameter("value.text", IRTManagedString, file, 1)
			],
			borrowedClassParameterIds: [],
			borrowedClassLocalIds: [],
			managedRoots: [],
			locals: [
				local("local.record-result", aggregateRef, IRLSAutomatic, IRISUninitialized, file, 2)
			],
			returnType: aggregateRef,
			failureConvention: IRFCInfallible,
			entryBlockId: "entry",
			blocks: [
				block("entry", [
					instruction("record.declare", null, IRIODeclareManagedCarrier(carrierPlace, destroy), file, 2)
				], IRTBranch("value.condition", edge("fresh"), edge("borrowed")), file,
					2),
				block("fresh", [
					instruction("record.construct", result("value.fresh-record", aggregateRef), IRIOConstructAggregate(aggregateInstance.id,
						[
							{
								name: "text",
								valueId: "value.text"
							}
						]),
						file, 3),
					instruction("record.acquire-fresh", null, IRIOAcquireManagedCarrier(carrierPlace, "value.fresh-record", IRMCAMoveFresh), file, 3)
				], IRTJump(edge("join")), file, 3),
				block("borrowed", [
					instruction("record.acquire-borrowed", null, IRIOAcquireManagedCarrier(carrierPlace, "value.borrowed", IRMCARetainBorrowed(retain)), file,
						4)
				], IRTJump(edge("join")), file, 4),
				block("join", [
					instruction("record.move", result("value.record-result", aggregateRef), IRIOMoveManagedCarrier(carrierPlace), file, 5)
				], IRTReturn("value.record-result", []), file, 5)
			],
			cleanupRegions: [],
			source: span(file, 1, 5)
		};
		return {
			schemaVersion: HxcIRValidator.SCHEMA_VERSION,
			dynamicPlan: emptyDynamic(),
			dispatch: emptyDispatch(),
			modules: [
				{
					id: wrongLifecycle ? "invalid.ManagedAggregateCarrierLifecycle" : "coverage.ManagedAggregateCarrier",
					types: [aggregateType],
					typeInstances: [aggregateInstance],
					globals: [],
					functions: [fn],
					source: span(file, 1, 5)
				}
			]
		};
	}

	/** Build the valid managed carrier protocol used by focused negative mutations. */
	static function managedCarrierValidationProgram(moduleId:String, borrowedAcquisition:HxcIRManagedCarrierAcquisition, includeBorrowedAcquire:Bool,
			destroyHelperId:String, switchDispatch:Bool = false):HxcIRProgram {
		final fn = buildManagedCarrierFunction(borrowedAcquisition, includeBorrowedAcquire, destroyHelperId, switchDispatch);
		final managedType:HxcIRTypeDeclaration = {
			id: "type.managed-choice",
			displayName: "coverage.ManagedChoice",
			kind: IRTKTaggedUnion([
				{
					name: "Text",
					tagValue: 0,
					payload: [
						{name: "value", type: IRTInstance("instance.managed-bytes"), source: span(COVERAGE_SOURCE, 7)}
					],
					source: span(COVERAGE_SOURCE, 7)
				},
				{
					name: "Empty",
					tagValue: 1,
					payload: [],
					source: span(COVERAGE_SOURCE, 7)
				}
			]),
			source: span(COVERAGE_SOURCE, 7)
		};
		final managedInstance:HxcIRTypeInstance = {
			id: "instance.managed-choice",
			declarationId: managedType.id,
			arguments: [],
			representation: IRRTagged,
			source: span(COVERAGE_SOURCE, 7)
		};
		final bytesType:HxcIRTypeDeclaration = {
			id: "type.managed-bytes",
			displayName: "haxe.io.Bytes",
			kind: IRTKReference,
			source: span(COVERAGE_SOURCE, 7)
		};
		final bytesInstance:HxcIRTypeInstance = {
			id: "instance.managed-bytes",
			declarationId: bytesType.id,
			arguments: [],
			representation: IRRManaged("bytes"),
			source: span(COVERAGE_SOURCE, 7)
		};
		return {
			schemaVersion: HxcIRValidator.SCHEMA_VERSION,
			dynamicPlan: emptyDynamic(),
			dispatch: emptyDispatch(),
			modules: [
				{
					id: moduleId,
					types: [bytesType, managedType],
					typeInstances: [bytesInstance, managedInstance],
					globals: [],
					functions: [fn],
					source: span(COVERAGE_SOURCE, 7, 51)
				}
			]
		};
	}

	static function statusConventionReturnTypeProgram():HxcIRProgram {
		final file = "test/negative/StatusConventionReturnType.hx";
		final program = minimalProgram("invalid.StatusConventionReturnType", [
			instruction("bad.value", result("value.result", IRTInt(32, true)), IRIOConstant(IRCInt("1")), file, 2)
		],
			terminator(IRTReturn("value.result", []), file, 3), [], [], file, IRTInt(32, true), IRFCStatus(IRFException));
		return program;
	}

	static function statusCallWithoutFailureProgram():HxcIRProgram {
		final file = "test/negative/StatusCallWithoutFailure.hx";
		final program = minimalProgram("invalid.StatusCallWithoutFailure", [
			instruction("bad.call", null, IRIOCall(call(IRCDDirect("fn.status"), [], IRTVoid)), file, 2)
		], terminator(IRTReturn(null, []), file, 3), [], [], file);
		final target = voidFunction("fn.status", "invalid.StatusCallWithoutFailure.status", file, 4, IRFCStatus(IRFException));
		program.modules[0].functions.push(target);
		return program;
	}

	static function throwWithoutStatusProgram():HxcIRProgram {
		final file = "test/negative/ThrowWithoutStatus.hx";
		return minimalProgram("invalid.ThrowWithoutStatus", [
			instruction("bad.value", result("value.thrown", IRTInt(32, true)), IRIOConstant(IRCInt("1")), file, 2)
		], terminator(IRTThrow("value.thrown", {
			kind: IRFException,
			target: IRFTPropagate,
			arguments: [],
			cleanup: []
		}), file, 3), [], [], file);
	}

	/**
		Build the smallest independently validated mutable-Bytes borrow.

		One native consumer is valid. The variants deliberately add a second
		consumer, use the pointer as an indirect callable, or return it so the
		validator—not source-pattern recognition—proves the one-call lifetime.
	**/
	static function mutableCStringBufferProgram(nativeConsumers:Int, returnBuffer:Bool, indirect:Bool, stored:Bool = false):HxcIRProgram {
		final invalid = returnBuffer || indirect || stored || nativeConsumers != 1;
		final file = invalid ? "test/negative/MutableCStringBuffer.hx" : "test/hxc_ir/fixtures/MutableCStringBuffer.hx";
		final bytesType:HxcIRTypeDeclaration = {
			id: "type.mutable-buffer-bytes",
			displayName: "haxe.io.Bytes",
			kind: IRTKReference,
			source: span(file, 1)
		};
		final bytesInstance:HxcIRTypeInstance = {
			id: "instance.mutable-buffer-bytes",
			declarationId: bytesType.id,
			arguments: [],
			representation: IRRManaged("bytes"),
			source: span(file, 1)
		};
		final failure:HxcIRFailureEdge = {
			kind: IRFNativeStatus,
			target: IRFTAbort,
			arguments: [],
			cleanup: []
		};
		final instructions:Array<HxcIRInstruction> = [
			instruction("borrow.mutable-buffer", result("value.mutable-buffer", IRTMutableCStringBuffer),
				IRIOCall(call(IRCDRuntime("bytes", "borrow-mutable-cstring"), ["value.bytes"], IRTMutableCStringBuffer, failure)), file, 2)
		];
		if (indirect) {
			instructions.push(instruction("escape.indirect", null, IRIOCall(call(IRCDClosure("value.mutable-buffer"), [], IRTVoid)), file, 3));
		} else {
			for (index in 0...nativeConsumers)
				instructions.push(instruction('consume.native.$index', null,
					IRIOCall(call(IRCDNative('native.mutable-buffer.$index'), ["value.mutable-buffer"], IRTVoid)), file, 3 + index));
		}
		final locals = stored ? [
			local("local.mutable-buffer", IRTMutableCStringBuffer, IRLSAutomatic, IRISUninitialized, file, 4)
		] : [];
		final program = minimalProgram("fixture.MutableCStringBuffer", instructions,
			terminator(IRTReturn(returnBuffer ? "value.mutable-buffer" : null, []), file, 7), locals, [], file,
			returnBuffer ? IRTMutableCStringBuffer : IRTVoid);
		program.modules[0].types.push(bytesType);
		program.modules[0].typeInstances.push(bytesInstance);
		program.modules[0].functions[0].parameters.push(parameter("value.bytes", IRTInstance(bytesInstance.id), file, 1));
		return program;
	}

	/** Build one checked immutable String borrow with one same-block native use. */
	static function callScopedCStringProgram(checkedBorrow:Bool = true, parameterCarrier:Bool = false, valueCount:Int = 1):HxcIRProgram {
		final invalid = !checkedBorrow || parameterCarrier;
		final file = invalid ? "test/negative/CallScopedCString.hx" : "test/hxc_ir/fixtures/CallScopedCString.hx";
		final failure:HxcIRFailureEdge = {
			kind: IRFNativeStatus,
			target: IRFTAbort,
			arguments: [],
			cleanup: []
		};
		final instructions:Array<HxcIRInstruction> = [];
		for (index in 0...valueCount) {
			final suffix = valueCount == 1 ? "" : '.$index';
			final valueId = 'value.cstring$suffix';
			if (!parameterCarrier)
				instructions.push(checkedBorrow ? instruction('borrow.cstring$suffix', result(valueId, IRTCallScopedCString),
					IRIOCall(call(IRCDRuntime("string", "borrow-cstring"), ["value.text"], IRTCallScopedCString, failure)), file,
					2 + index * 2) : instruction('invent.cstring$suffix', result(valueId, IRTCallScopedCString), IRIOConstant(IRCString("text", 4)), file,
						2 + index * 2));
			instructions.push(instruction('consume.cstring$suffix', null, IRIOCall(call(IRCDNative("native.text"), [valueId], IRTVoid)), file, 3 + index * 2));
		}
		final program = minimalProgram("fixture.CallScopedCString", instructions, terminator(IRTReturn(null, []), file, 4), [], [], file);
		program.modules[0].functions[0].parameters.push(parameter(parameterCarrier ? "value.cstring" : "value.text",
			parameterCarrier ? IRTCallScopedCString : IRTManagedString, file, 1));
		return program;
	}

	/** Reject a runtime strategy that owns neither a handler frame nor an unwind. */
	static function containedExceptionWithoutRegionProgram():HxcIRProgram {
		final file = "test/hxc_ir/fixtures/InvalidContainedException.hx";
		return minimalProgram("fixture.InvalidContainedException", [], terminator(IRTReturn(null, []), file, 2), [], [], file, null, null,
			IRESContainedRuntime);
	}

	/** Reject an exception operation whose frame is absent from function metadata. */
	static function unknownExceptionRegionProgram():HxcIRProgram {
		final file = "test/hxc_ir/fixtures/UnknownExceptionRegion.hx";
		return minimalProgram("fixture.UnknownExceptionRegion", [
			instruction("exception.push", null, IRIOException(IREFramePush("exception.region.missing")), file, 2)
		], terminator(IRTReturn(null, []), file, 3), [], [], file, null, null,
			IRESContainedRuntime);
	}

	static function minimalProgram(moduleId:String, instructions:Array<HxcIRInstruction>, terminatorValue:Null<HxcIRTerminator>, locals:Array<HxcIRLocal>,
			regions:Array<HxcIRCleanupRegion>, file:String, ?returnType:HxcIRTypeRef, ?failureConvention:HxcIRFunctionFailureConvention,
			?exceptionStrategy:HxcIRExceptionStrategy, ?exceptionRegions:Array<HxcIRExceptionRegion>,
			?exceptionCleanups:Array<HxcIRExceptionCleanup>):HxcIRProgram {
		final functionReturnType = returnType == null ? IRTVoid : returnType;
		final functionFailureConvention = failureConvention == null ? IRFCInfallible : failureConvention;
		return {
			schemaVersion: HxcIRValidator.SCHEMA_VERSION,
			dynamicPlan: emptyDynamic(),
			dispatch: emptyDispatch(),
			modules: [
				{
					id: moduleId,
					types: [],
					typeInstances: [],
					globals: [],
					functions: [
						{
							id: '$moduleId.main',
							displayName: '$moduleId.main',
							parameters: [],
							borrowedClassParameterIds: [],
							mutableAggregateBorrowParameterIds: [],
							borrowedClassLocalIds: [],
							mutableAggregateBorrowLocalIds: [],
							managedRoots: [],
							locals: locals,
							exceptionStrategy: exceptionStrategy,
							exceptionRegions: exceptionRegions == null ? [] : exceptionRegions,
							exceptionCleanups: exceptionCleanups == null ? [] : exceptionCleanups,
							returnType: functionReturnType,
							failureConvention: functionFailureConvention,
							entryBlockId: "entry",
							blocks: [
								{
									id: "entry",
									parameters: [],
									instructions: instructions,
									terminator: terminatorValue,
									source: span(file, 1, 8)
								}
							],
							cleanupRegions: regions,
							source: span(file, 1, 8)
						}
					],
					source: span(file, 1, 8)
				}
			]
		};
	}

	static function emptyDispatch():HxcIRDispatchPlan
		return {layouts: [], slots: [], tables: []};

	static function emptyDynamic():HxcIRDynamicPlan
		return {
			types: [],
			members: [],
			callShapes: [],
			operations: []
		};

	static function invalidDiagnostics(program:HxcIRProgram):Array<String> {
		final diagnostics = new HxcIRValidator().validate(program, PROFILE);
		if (diagnostics.length == 0) {
			throw "invalid HxcIR fixture unexpectedly passed validation";
		}
		for (diagnostic in diagnostics) {
			final detail = diagnostic.compilerDetail();
			if (detail.indexOf('[ir=${diagnostic.irPath}; source=${diagnostic.source.display()}]') == -1) {
				throw "compiler-facing HxcIR diagnostic discarded its stable IR path or source";
			}
		}
		return diagnostics.map(diagnostic -> diagnostic.render());
	}

	/** Require one malformed focused fixture to expose its intended contract. */
	static function requireInvalidMarker(program:HxcIRProgram, marker:String, label:String):Void {
		final diagnostics = invalidDiagnostics(program);
		for (diagnostic in diagnostics)
			if (diagnostic.indexOf(marker) != -1)
				return;
		throw '$label did not report `$marker`';
	}

	static function voidFunction(id:String, displayName:String, file:String, line:Int, ?failureConvention:HxcIRFunctionFailureConvention):HxcIRFunction {
		return {
			id: id,
			displayName: displayName,
			parameters: [],
			borrowedClassParameterIds: [],
			borrowedClassLocalIds: [],
			managedRoots: [],
			locals: [],
			returnType: IRTVoid,
			failureConvention: failureConvention == null ? IRFCInfallible : failureConvention,
			entryBlockId: "entry",
			blocks: [
				{
					id: "entry",
					parameters: [],
					instructions: [],
					terminator: terminator(IRTReturn(null, []), file, line),
					source: span(file, line)
				}
			],
			cleanupRegions: [],
			source: span(file, line)
		};
	}

	static function call(dispatch:HxcIRCallDispatch, arguments:Array<String>, returnType:HxcIRTypeRef, ?failure:HxcIRFailureEdge):HxcIRCall {
		return {
			dispatch: dispatch,
			arguments: arguments,
			returnType: returnType,
			failure: failure
		};
	}

	static function instruction(id:String, resultValue:Null<HxcIRResult>, kind:HxcIRInstructionKind, file:String, line:Int):HxcIRInstruction {
		return {
			id: id,
			result: resultValue,
			kind: kind,
			source: span(file, line)
		};
	}

	static function result(id:String, type:HxcIRTypeRef):HxcIRResult
		return {id: id, type: type};

	static function parameter(id:String, type:HxcIRTypeRef, file:String, line:Int):HxcIRParameter
		return {id: id, type: type, source: span(file, line)};

	static function local(id:String, type:HxcIRTypeRef, storage:HxcIRLocalStorage, state:HxcIRInitializationState, file:String, line:Int):HxcIRLocal
		return {
			id: id,
			type: type,
			storage: storage,
			initialState: state,
			source: span(file, line)
		};

	static function cleanupAction(id:String, kind:HxcIRCleanupActionKind, file:String, line:Int):HxcIRCleanupAction
		return {
			id: id,
			idempotence: IRCExactlyOnce,
			kind: kind,
			source: span(file, line)
		};

	static function edge(targetBlockId:String):HxcIRBlockEdge
		return {targetBlockId: targetBlockId, arguments: [], cleanup: []};

	static function block(id:String, instructions:Array<HxcIRInstruction>, kind:HxcIRTerminatorKind, file:String, line:Int):HxcIRBlock
		return {
			id: id,
			parameters: [],
			instructions: instructions,
			terminator: terminator(kind, file, line),
			source: span(file, line)
		};

	static function terminator(kind:HxcIRTerminatorKind, file:String, line:Int):HxcIRTerminator
		return {kind: kind, source: span(file, line)};

	static function span(file:String, startLine:Int, ?endLine:Int):HxcSourceSpan {
		final resolvedEnd = endLine == null ? startLine : endLine;
		return new HxcSourceSpan(file, startLine, 1, resolvedEnd, 2);
	}
}
