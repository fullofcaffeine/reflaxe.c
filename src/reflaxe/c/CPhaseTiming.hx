package reflaxe.c;

#if (macro || reflaxe_runtime)
import haxe.Json;
import haxe.io.Bytes;
import haxe.macro.Context;
#if eval
import eval.integers.UInt64;
import eval.luv.Resource;
import eval.luv.Result;
import eval.luv.Time;
import eval.vm.Gc;
#end

/**
	Owns opt-in, request-local evidence about where haxe.c spends its time.

	A span is one timed region. Spans form a strict parent/child stack, so each
	record can report both its complete duration and the duration left after
	subtracting nested work. This prevents a parent such as "semantic lowering"
	from being added to its children and counted twice. A separate lightweight
	progress define emits timing-free phase transitions for interactive hosts.
	Normal builds create neither state, and profiling preserves its older text
	records and structured schema.
**/
/** Closed names for the compiler phases exposed by the opt-in profiler. */
enum abstract CPhaseTimingId(String) to String {
	var CPTypedInputCapture = "typed input capture";
	var CPTargetPipeline = "target pipeline";
	var CPConfigurationAndContracts = "configuration and contracts";
	var CPWholeProgramAnalysis = "whole program analysis";
	var CPSemanticLowering = "semantic lowering";
	var CPHxcIRConstruction = "HxcIR construction";
	var CPHxcIRValidation = "HxcIR validation";
	var CPSemanticAnalysesAndNaming = "semantic analyses and naming";
	var CPCASTBodyConstruction = "CAST body construction";
	var CPOptionalReports = "optional reports";
	var CPRuntimePlanning = "runtime planning";
	var CPCASTProjectPlanning = "CAST project planning";
	var CPCPrinting = "C printing";
	var CPArtifactPlanning = "artifact planning";
	var CPOutputOwnership = "output ownership";
}

/**
	Closed names for detailed timers nested below a public compiler phase.

	These names appear in the opt-in detail report and Haxe's `--times` table.
	They split a broad phase into useful diagnostic parts without changing the
	stable `HXC_PHASE_TIMING` report consumed by existing tooling.
**/
enum abstract CDetailTimingId(String) to String {
	var CDTAnalysisStaticInitialization = "analysis static initialization";
	var CDTAnalysisDispatchCatalog = "analysis dispatch catalog";
	var CDTAnalysisInputIndexing = "analysis reachable input indexing";
	var CDTAnalysisGraphTraversal = "analysis reachable graph traversal";
	var CDTAnalysisGraphFinalization = "analysis reachable graph finalization";
	var CDTHxcIRPreparationThrowAnalysis = "HxcIR preparation throw analysis";
	var CDTHxcIRPreparationStringScan = "HxcIR preparation string-creation scan";
	var CDTHxcIRPreparationRecordBorrows = "HxcIR preparation record-borrow planning";
	var CDTHxcIRPreparationFunctions = "HxcIR preparation function signatures";
	var CDTHxcIRPreparationDispatch = "HxcIR preparation dispatch tables";
	var CDTHxcIRPreparationConstructors = "HxcIR preparation constructors and initializers";
	var CDTHxcIRPreparationBorrowRefinement = "HxcIR preparation borrow refinement";
	var CDTHxcIRPreparationFunctionLiterals = "HxcIR preparation function-literal discovery";
	var CDTHxcIRPreparationEnumAdapters = "HxcIR preparation enum-adapter discovery";
	var CDTHxcIRPreparationFieldReplacement = "HxcIR preparation field-replacement discovery";
	var CDTHxcIRPreparationBuilders = "HxcIR preparation builder construction";
	var CDTHxcIRFunctionPreparation = "HxcIR function preparation";
	var CDTHxcIRRepresentationPlanning = "HxcIR representation planning";
	var CDTHxcIRRepresentationDynamicDiscovery = "HxcIR representation dynamic discovery";
	var CDTHxcIRRepresentationManagedDiscovery = "HxcIR representation managed discovery";
	var CDTHxcIRRepresentationManagedCompletion = "HxcIR representation managed completion";
	var CDTHxcIRRepresentationSharedBodyDiscovery = "HxcIR representation shared-body discovery";
	var CDTHxcIRRepresentationCanonicalExport = "HxcIR representation canonical export";
	var CDTHxcIRRepresentationReplayRevision = "HxcIR representation replay revision";
	var CDTHxcIRFunctionConstruction = "HxcIR function construction";
	var CDTHxcIRFunctionBuild = "HxcIR function build";
	var CDTHxcIRTypedBodyLowering = "HxcIR typed-body lowering";
	var CDTHxcIRFunctionFinalization = "HxcIR function finalization";
	var CDTHxcIRValueCoalescing = "HxcIR value coalescing";
	var CDTHxcIRValuePlanApplication = "HxcIR value-plan application";
	var CDTHxcIRProgramAssembly = "HxcIR program assembly";
	var CDTHxcIRManagedRootPlanning = "HxcIR managed-root planning";
	var CDTHxcIRNullCheckCoalescing = "HxcIR null-check coalescing";
	var CDTSemanticHelperSelection = "semantic helper selection";
	var CDTSemanticNameRegistration = "semantic name registration";
	var CDTSymbolFinalization = "symbol finalization";
	var CDTSymbolRequestOrdering = "symbol request ordering";
	var CDTSymbolDraftConstruction = "symbol draft construction";
	var CDTSymbolCollisionResolution = "symbol collision resolution";
	var CDTSymbolTableMaterialization = "symbol table materialization";
	var CDTSemanticRepresentationFinalization = "semantic representation finalization";
	var CDTSemanticNameProjection = "semantic name projection";
	var CDTBodySetupAndValuePlanning = "body setup and value planning";
	var CDTBodyControlFlowPlanning = "body control-flow planning";
	var CDTBodyControlFlowAnalysis = "body control-flow analysis";
	var CDTBodyControlFlowIndexing = "body control-flow indexing";
	var CDTBodyControlFlowDominators = "body control-flow dominators";
	var CDTBodyControlFlowPostDominators = "body control-flow post-dominators";
	var CDTBodyControlFlowLoopAnalysis = "body control-flow loop analysis";
	var CDTBodyControlFlowConstruction = "body control-flow construction";
	var CDTBodyControlFlowValidation = "body control-flow validation";
	var CDTBodyCASTEmission = "body CAST emission";
	var CDTRuntimeCatalogConstruction = "runtime catalog construction";
	var CDTRuntimeDirectEvidenceProjection = "runtime direct-evidence projection";
	var CDTRuntimeRequirementReconciliation = "runtime requirement reconciliation";
	var CDTRuntimeFeatureClosure = "runtime feature closure";
	var CDTRuntimeReasonCanonicalization = "runtime reason canonicalization";
	var CDTRuntimeDependencyPropagation = "runtime dependency propagation";
	var CDTRuntimePlanProjection = "runtime plan projection";
	var CDTCTranslationUnitPrinting = "C translation-unit printing";
	var CDTCGeneratedFileConstruction = "C generated-file construction";
	var CDTArtifactRuntimePackaging = "artifact runtime packaging";
	var CDTArtifactSpecializationReport = "artifact specialization report";
	var CDTArtifactProjectEmission = "artifact project emission";
	var CDTArtifactPlanValidation = "artifact plan validation";
	var CDTArtifactUnitCanonicalization = "artifact unit canonicalization";
	var CDTArtifactSidecarConstruction = "artifact sidecar construction";
	var CDTArtifactSymbolReportSerialization = "artifact symbol-report serialization";
	var CDTArtifactJsonSerialization = "artifact JSON text serialization";
	var CDTArtifactInitializationReportSerialization = "artifact initialization-report serialization";
	var CDTArtifactRuntimeReportProjection = "artifact runtime-report projection";
	var CDTArtifactRuntimeReportSerialization = "artifact runtime-report serialization";
	var CDTArtifactContractReportSerialization = "artifact contract-report serialization";
	var CDTArtifactSpecializationDispatchSerialization = "artifact specialization-dispatch serialization";
	var CDTArtifactBuildAdapterConstruction = "artifact build-adapter construction";
	var CDTArtifactManifestConstruction = "artifact manifest construction";
}

/** Bounded entity and I/O counts recorded only at semantic boundaries. */
enum abstract CProfileCounterId(String) to String {
	var CPCounterTypedModules = "typed.modules";
	var CPCounterTypedDeclarations = "typed.declarations";
	var CPCounterTypedExpressionRoots = "typed.expression-roots";
	var CPCounterHxcIRModules = "hxcir.modules";
	var CPCounterHxcIRTypes = "hxcir.types";
	var CPCounterHxcIRTypeInstances = "hxcir.type-instances";
	var CPCounterHxcIRGlobals = "hxcir.globals";
	var CPCounterHxcIRFunctions = "hxcir.functions";
	var CPCounterHxcIRBlocks = "hxcir.blocks";
	var CPCounterHxcIRInstructions = "hxcir.instructions";
	var CPCounterHxcIRManagedRoots = "hxcir.managed-roots";
	var CPCounterHxcIRNamedRecordCacheHits = "hxcir.named-record-cache-hits";
	var CPCounterHxcIRNamedRecordCacheMisses = "hxcir.named-record-cache-misses";
	var CPCounterHxcIRExactNominalCacheHits = "hxcir.exact-nominal-cache-hits";
	var CPCounterHxcIRExactNominalCacheMisses = "hxcir.exact-nominal-cache-misses";
	var CPCounterHxcIRFunctionReplayCacheHits = "hxcir.function-replay-cache-hits";
	var CPCounterHxcIRFunctionReplayCacheMisses = "hxcir.function-replay-cache-misses";
	var CPCounterHxcIRFunctionReplayCacheMissingFunctionMisses = "hxcir.function-replay-cache-missing-function-misses";
	var CPCounterHxcIRFunctionReplayCacheChangedFunctionInputMisses = "hxcir.function-replay-cache-changed-function-input-misses";
	var CPCounterHxcIRFunctionReplayCacheProgramRevisionMatched = "hxcir.function-replay-cache-program-revision-matched";
	var CPCounterHxcIRFunctionReplayCacheRetainedFunctions = "hxcir.function-replay-cache-retained-functions";
	var CPCounterHxcIRFunctionReplayCacheRetainedProgramRevisionCodeUnits = "hxcir.function-replay-cache-retained-program-revision-code-units";
	var CPCounterHxcIRFunctionReplayCacheRetainedInputCodeUnits = "hxcir.function-replay-cache-retained-input-code-units";
	var CPCounterCASTFunctions = "cast.functions";
	var CPCounterControlFlowPlanCacheHits = "cast.control-flow-plan-cache-hits";
	var CPCounterControlFlowPlanCacheMisses = "cast.control-flow-plan-cache-misses";
	var CPCounterControlFlowPlanCacheRetainedFunctions = "cast.control-flow-plan-cache-retained-functions";
	var CPCounterControlFlowPlanCacheRetainedKeyCodeUnits = "cast.control-flow-plan-cache-retained-key-code-units";
	var CPCounterRuntimeRequirements = "runtime.requirements";
	var CPCounterSymbolAssignedSortComparisons = "symbols.assigned-sort-comparisons";
	var CPCounterSymbolCandidateSortComparisons = "symbols.candidate-sort-comparisons";
	var CPCounterSymbolCandidateSortUtf8CodeUnits = "symbols.candidate-sort-utf8-code-units";
	var CPCounterSymbolCandidateSortUtf8Encodings = "symbols.candidate-sort-utf8-encodings";
	var CPCounterSymbolInitialCandidates = "symbols.initial-candidates";
	var CPCounterSymbolCollisionRounds = "symbols.collision-rounds";
	var CPCounterSymbolCollisionCandidatesRechecked = "symbols.collision-candidates-rechecked";
	var CPCounterSymbolCollisionStatesMoved = "symbols.collision-states-moved";
	var CPCounterSymbolPrimaryRequestSortComparisons = "symbols.primary-request-sort-comparisons";
	var CPCounterSymbolRequests = "symbols.requests";
	var CPCounterSymbolTableRecords = "symbols.table-records";
	var CPCounterSymbolTableCacheHits = "symbols.table-cache-hits";
	var CPCounterSymbolTableCacheMisses = "symbols.table-cache-misses";
	var CPCounterSymbolTableCacheRetainedRequests = "symbols.table-cache-retained-requests";
	var CPCounterSymbolTableCacheRetainedKeyCodeUnits = "symbols.table-cache-retained-key-code-units";
	var CPCounterGeneratedDigestCacheHits = "artifacts.digest-cache-hits";
	var CPCounterGeneratedDigestCacheMisses = "artifacts.digest-cache-misses";
	var CPCounterGeneratedDigestCacheRetainedBytes = "artifacts.digest-cache-retained-bytes";
	var CPCounterGeneratedDigestCacheRetainedEntries = "artifacts.digest-cache-retained-entries";
	var CPCounterGeneratedFiles = "artifacts.files";
	var CPCounterDigestNativeCalls = "digest.native-sha256-calls";
	var CPCounterDigestNativeBytes = "digest.native-sha256-bytes";
	var CPCounterDigestEvalCalls = "digest.eval-sha256-calls";
	var CPCounterDigestEvalBytes = "digest.eval-sha256-bytes";
	var CPCounterDigestNativeHelpers = "digest.native-sha256-helpers";
	var CPCounterGeneratedBytes = "artifacts.bytes";
	var CPCounterPriorOwnedFiles = "output.prior-owned-files";
	var CPCounterPlannedOutputFiles = "output.planned-files";
	var CPCounterSavedOutputFiles = "output.saved-files";
	var CPCounterPrefixChecks = "output.prefix-checks";
}

#if eval
@:noCompletion
typedef CProfileWallStamp = UInt64;
#else
@:noCompletion
typedef CProfileWallStamp = Float;
#end

private typedef CProfileSpanRecord = {
	final schemaVersion:Int;
	final recordKind:String;
	final requestId:String;
	final spanId:Int;
	final parentSpanId:Null<Int>;
	final category:String;
	final name:String;
	final subject:Null<String>;
	final work:Null<CProfileSpanWork>;
	final status:String;
	final startOffsetMicroseconds:Float;
	final inclusiveWallMicroseconds:Float;
	final exclusiveWallMicroseconds:Float;
	final inclusiveCpuMicroseconds:Float;
	final exclusiveCpuMicroseconds:Float;
	final allocatedBytesDelta:Null<Float>;

	/** Complete walks over one typed body, including those of nested spans. */
	final typedBodyWalksDelta:Int;

	/** Typed expression nodes that those walks and partial walks visited. */
	final typedNodeVisitsDelta:Int;

	final residentBytesAtEnd:Null<Float>;
}

/** One deterministic progress marker for an interactive compiler request. */
private typedef CPhaseProgressRecord = {
	final schemaVersion:Int;
	final state:String;
	final phase:Null<String>;
	final profile:Null<String>;
	final buildMode:Null<String>;
	final status:Null<String>;
}

/**
	Stable algorithmic work attached to one detailed compiler span.

	Elapsed time varies with machine load. These counts describe the graph work
	the compiler actually requested, so a focused performance regression remains
	reviewable even when the host is busy.
**/
@:noCompletion
typedef CProfileSpanWork = {
	final kind:String;
	final controlFlow:Null<CProfileControlFlowWork>;
	final typedBody:Null<CProfileTypedBodyWork>;
	final functionBuild:Null<CProfileFunctionBuildWork>;
	final printer:Null<CProfilePrinterWork>;
}

/**
	Closed output and shared-program deltas for one HxcIR function build.

	The `built*` fields describe the function-owned result. Every `added*` field
	compares a shared request-local inventory immediately before and after that
	function. A positive shared delta identifies semantic work that a future
	function cache would have to reproduce; a zero delta does not by itself
	authorize reuse because input identity and validation remain separate proofs.
**/
@:noCompletion
typedef CProfileFunctionBuildWork = {
	final builtLocals:Int;
	final builtBlocks:Int;
	final builtInstructions:Int;
	final builtCleanupRegions:Int;
	final builtRuntimeRequirements:Int;
	final builtLocalNameRequests:Int;
	final builtSpanLengthNameRequests:Int;
	final builtTemporaryNameRequests:Int;
	final builtTailArgumentNameRequests:Int;
	final builtLabelNameRequests:Int;
	final addedAggregates:Int;
	final addedEnums:Int;
	final addedClasses:Int;
	final addedInterfaces:Int;
	final addedArrays:Int;
	final addedIntMaps:Int;
	final addedStringMaps:Int;
	final addedTypedMaps:Int;
	final addedBytes:Int;
	final addedOptionals:Int;
	final addedImportTypes:Int;
	final addedImportFunctions:Int;
	final addedImportConstants:Int;
	final addedImportOwners:Int;
	final addedEnumConstructorAdapters:Int;
	final addedFunctionLiterals:Int;
	final addedStaticFunctionAdapters:Int;
	final addedSymbolRequests:Int;
}

/**
	Graph-search counts for one structural C control-flow plan.

	The enclosing `kind` tag and null sibling payload make this a closed sum:
	consumers reject a control-flow payload attached to another work family.
**/
@:noCompletion
typedef CProfileControlFlowWork = {
	final blockCount:Int;
	final normalJoinSearches:Int;
	final normalJoinCandidateProofs:Int;
	final normalJoinDistanceSearches:Int;
	final normalJoinDistanceBlockVisits:Int;
	final completionSetSearches:Int;
	final completionSetInitialBlockScans:Int;
	final completionSetWorklistDequeues:Int;
	final abruptCompletionSetSearches:Int;
	final abruptCompletionSetInitialBlockScans:Int;
	final abruptCompletionSetWorklistDequeues:Int;
	final forwardReachabilitySearches:Int;
	final forwardReachabilityBlockVisits:Int;
	final prefixDisjointSearches:Int;
	final prefixDisjointBlockVisits:Int;
}

/**
	Typed-source and produced-HxcIR counts for one function body.

	The counts separate source size from compiler work. For example, a high
	`bodyValueTypeRequests` to `expressionNodeCount` ratio reveals repeated type
	classification even when a busy host makes elapsed time noisy. Source-span
	request, computation, and hit counts similarly show how often several HxcIR
	instructions reuse one exact Haxe source position; their accounting must
	remain `requests = computations + hits`.
**/
@:noCompletion
typedef CProfileTypedBodyWork = {
	final expressionNodeCount:Int;
	final statementLoweringCalls:Int;
	final valueLoweringCalls:Int;
	final bodyValueTypeRequests:Int;
	final directPrimitiveFastPaths:Int;
	final stringTypeClassifications:Int;
	final stringTypeCpuMicroseconds:Float;
	final recordTypeClassifications:Int;
	final recordTypeCpuMicroseconds:Float;
	final collectionTypeClassifications:Int;
	final collectionTypeCpuMicroseconds:Float;
	final nominalTypeClassifications:Int;
	final nominalTypeCpuMicroseconds:Float;
	final callableOptionalTypeClassifications:Int;
	final callableOptionalTypeCpuMicroseconds:Float;
	final otherTypeClassifications:Int;
	final otherTypeCpuMicroseconds:Float;
	final specializationRequests:Int;
	final specializationCpuMicroseconds:Float;
	final coercionRequests:Int;
	final coercionTypeComparisonCpuMicroseconds:Float;
	final sourceSpanRequests:Int;
	final sourceSpanComputations:Int;
	final sourceSpanCacheHits:Int;
	final sourceSpanCpuMicroseconds:Float;
	final producedBlockCount:Int;
	final producedInstructionCount:Int;
}

/**
	Structural formatting counts for one generated C source or header.

	The file path lives in the enclosing span's `subject`. These counts explain
	whether printer time follows the amount of C structure, indentation
	reconstruction, token joining, legality checking, or UTF-8 escaping without
	recording generated source text in the diagnostic profile.
**/
@:noCompletion
typedef CProfilePrinterWork = {
	final declarationCount:Int;
	final statementCount:Int;
	final expressionCount:Int;
	final outputBytes:Int;
	final indentationRequests:Int;
	final indentationUnitCopies:Int;
	final tokenJoinCalls:Int;
	final tokenJoinInputs:Int;
	final tokenJoinOutputs:Int;
	final uniquenessCheckCalls:Int;
	final uniquenessCheckInputs:Int;
	final utf8EncodingCalls:Int;
	final utf8InputCodeUnits:Int;
}

private typedef CProfileCounterRecord = {
	final schemaVersion:Int;
	final recordKind:String;
	final requestId:String;
	final name:String;
	final value:Float;
}

private typedef CProfileRequestRecord = {
	final schemaVersion:Int;
	final recordKind:String;
	final requestId:String;
	final status:String;
	final profile:String;
	final buildMode:String;
	final haxeVersion:String;
	final wallMicroseconds:Float;
	final cpuMicroseconds:Float;
	final allocatedBytesDelta:Null<Float>;
	final maximumObservedResidentBytes:Null<Float>;
	final spanCount:Int;
	final counterCount:Int;
}

/** One open region in the request-local profile stack. */
@:noCompletion
class CProfileSpan {
	public final id:Int;
	public final parent:Null<CProfileSpan>;
	public final category:String;
	public final name:String;
	public final subject:Null<String>;
	public final startedWall:CProfileWallStamp;
	public final startedCpu:Float;
	public final startedAllocatedBytes:Null<Float>;
	public final startedTypedBodyWalks:Int;
	public final startedTypedNodeVisits:Int;
	public final stopCompilerTimer:() -> Void;
	public var childWallMicroseconds:Float = 0.0;
	public var childCpuMicroseconds:Float = 0.0;
	public var work:Null<CProfileSpanWork> = null;
	public var stopped:Bool = false;

	public function new(id:Int, parent:Null<CProfileSpan>, category:String, name:String, subject:Null<String>, stopCompilerTimer:() -> Void) {
		this.id = id;
		this.parent = parent;
		this.category = category;
		this.name = name;
		this.subject = subject;
		this.startedWall = CPhaseTiming.wallNow();
		this.startedCpu = Sys.cpuTime();
		this.startedAllocatedBytes = CPhaseTiming.allocatedBytes();
		this.startedTypedBodyWalks = CPhaseTiming.typedBodyWalks;
		this.startedTypedNodeVisits = CPhaseTiming.typedNodeVisits;
		this.stopCompilerTimer = stopCompilerTimer;
	}
}

/** Mutable profile state exists for one compiler request and nowhere else. */
@:noCompletion
private class CProfileRequestState {
	public final requestId:String;
	public final startedWall:CProfileWallStamp;
	public final startedCpu:Float;
	public final startedAllocatedBytes:Null<Float>;
	public final spans:Array<CProfileSpan> = [];
	public final counters:Map<String, Float> = [];
	public var nextSpanId:Int = 1;
	public var emittedSpanCount:Int = 0;
	public var profile:String = "unresolved";
	public var buildMode:String = "unresolved";
	public var haxeVersion:String = "unknown";
	public var maximumObservedResidentBytes:Null<Float>;

	public function new(requestId:String) {
		this.requestId = requestId;
		this.startedWall = CPhaseTiming.wallNow();
		this.startedCpu = Sys.cpuTime();
		this.startedAllocatedBytes = CPhaseTiming.allocatedBytes();
		this.maximumObservedResidentBytes = CPhaseTiming.residentBytes();
	}

	public function observeResidentBytes(value:Null<Float>):Void {
		if (value == null)
			return;
		if (maximumObservedResidentBytes == null || value > maximumObservedResidentBytes)
			maximumObservedResidentBytes = value;
	}
}

/** One request-local detailed clock backed by Haxe's compiler timer. */
@:noCompletion
class CDetailTimer {
	final id:CDetailTimingId;
	final span:CProfileSpan;

	public function new(id:CDetailTimingId, subject:Null<String>) {
		this.id = id;
		this.span = CPhaseTiming.openSpan("detail", Std.string(id), subject, Context.timer("hxc " + Std.string(id)));
	}

	/** Attach stable work counts before the detailed span closes. */
	public function setWork(work:CProfileSpanWork):Void {
		if (span.work != null)
			throw new haxe.Exception("compiler profile span `" + span.name + "` received work twice");
		span.work = work;
	}

	public function stop():Void {
		final elapsedMicroseconds = CPhaseTiming.closeSpan(span, "ok");
		Sys.println(CPhaseTiming.DETAIL_REPORT_PREFIX + Std.string(id) + "\t" + CPhaseTiming.legacyDuration(elapsedMicroseconds));
	}
}

/**
	One request-local phase clock. `@:noCompletion` keeps this compiler-only
	utility out of user-facing autocomplete; it does not change visibility or
	runtime behavior.
**/
@:noCompletion
class CPhaseTimer {
	final id:CPhaseTimingId;
	final span:Null<CProfileSpan>;
	final reportsProgress:Bool;

	public function new(id:CPhaseTimingId, collectsProfile:Bool, reportsProgress:Bool) {
		this.id = id;
		this.reportsProgress = reportsProgress;
		this.span = collectsProfile ? CPhaseTiming.openSpan("phase", Std.string(id), null, Context.timer("hxc " + Std.string(id))) : null;
		if (reportsProgress)
			CPhaseTiming.emitProgress("phase-started", Std.string(id));
	}

	public function stop():Void {
		if (span != null) {
			final elapsedMicroseconds = CPhaseTiming.closeSpan(span, "ok");
			Sys.println(CPhaseTiming.REPORT_PREFIX + Std.string(id) + "\t" + CPhaseTiming.legacyDuration(elapsedMicroseconds));
		}
		if (reportsProgress)
			CPhaseTiming.emitProgress("phase-completed", Std.string(id));
	}
}

/**
	Owns opt-in profiling and lightweight progress for the real C compiler pipeline.

	Call `beginRequest` before the first typed-input span and `finishRequest`
	after output ownership. `CDiagnostic.fatal` calls `abortRequest` so an
	expected compiler failure closes every open span and reports which phase was
	active. The independent progress stream reports deterministic phase changes
	without allocating the profiling graph. Both streams are diagnostic output,
	never generated artifacts or cross-request caches.
**/
@:noCompletion
class CPhaseTiming {
	public static inline final DEFINE = "reflaxe_c_phase_timing";
	public static inline final PROGRESS_DEFINE = "reflaxe_c_phase_progress";
	public static inline final REPORT_PREFIX = "HXC_PHASE_TIMING\t";
	public static inline final DETAIL_REPORT_PREFIX = "HXC_DETAIL_TIMING\t";
	public static inline final PROFILE_REPORT_PREFIX = "HXC_PROFILE\t";
	public static inline final PROGRESS_REPORT_PREFIX = "HXC_PHASE_PROGRESS\t";
	public static inline final PROFILE_SCHEMA_VERSION = 12;
	public static inline final PROGRESS_SCHEMA_VERSION = 1;

	static var active:Null<CProfileRequestState> = null;
	static var progressActive:Bool = false;

	/** Running totals; a span reports only the difference between its two ends. */
	@:noCompletion
	public static var typedBodyWalks(default, null):Int = 0;

	/** Running total of visited typed nodes; see `typedBodyWalks`. */
	@:noCompletion
	public static var typedNodeVisits(default, null):Int = 0;

	/**
		Count one walk that starts at the root of a function or initializer body.

		Many compiler passes walk the same bodies, each for one question. Walks
		per body and visited nodes show that repeated work also on a busy machine,
		where time does not. The profiling define guards the statement itself, so
		a normal build contains neither the call nor a test for it.
	**/
	public static inline function recordBodyWalk():Void {
		#if reflaxe_c_phase_timing
		typedBodyWalks++;
		#end
	}

	/** Count one typed node that a walk visits; `recordBodyWalk` explains the cost. */
	public static inline function recordNodeVisit():Void {
		#if reflaxe_c_phase_timing
		typedNodeVisits++;
		#end
	}

	/** Start fresh profile and progress state only for their independent defines. */
	public static function beginRequest():Void {
		if (active != null || progressActive)
			abortRequest("superseded");
		active = Context.defined(DEFINE) ? new CProfileRequestState("request-1") : null;
		progressActive = Context.defined(PROGRESS_DEFINE);
		if (progressActive)
			emitProgress("request-started");
	}

	/** Attach stable request configuration after normal profile resolution. */
	public static function describeRequest(profile:String, buildMode:String):Void {
		final state = active;
		if (state != null) {
			state.profile = profile;
			state.buildMode = buildMode;
			final version = Context.definedValue("haxe");
			state.haxeVersion = version == null || version == "" ? "unknown" : version;
		}
		if (progressActive)
			emitProgress("request-configured", null, profile, buildMode);
	}

	public static function start(id:CPhaseTimingId):Null<CPhaseTimer> {
		return active == null && !progressActive ? null : new CPhaseTimer(id, active != null, progressActive);
	}

	public static function stop(timer:Null<CPhaseTimer>):Void {
		if (timer != null)
			timer.stop();
	}

	/** Enter one progress-only nested phase without enabling the full profiler. */
	public static function startProgressDetail(name:String):Void {
		if (progressActive)
			emitProgress("phase-started", name);
	}

	/** Leave the matching progress-only nested phase after its work completes. */
	public static function stopProgressDetail(name:String):Void {
		if (progressActive)
			emitProgress("phase-completed", name);
	}

	public static function startDetail(id:CDetailTimingId, ?subject:String):Null<CDetailTimer> {
		return active == null ? null : new CDetailTimer(id, subject);
	}

	/** Attach deterministic work counts to an active detailed span. */
	public static function setDetailWork(timer:Null<CDetailTimer>, work:CProfileSpanWork):Void {
		if (timer != null)
			timer.setWork(work);
	}

	public static function stopDetail(timer:Null<CDetailTimer>):Void {
		if (timer != null)
			timer.stop();
	}

	/** True only while the opt-in structured profiler owns this request. */
	public static function collectsWork():Bool
		return active != null;

	/** Set one closed counter; conflicting repeated values are an internal error. */
	public static function setCounter(id:CProfileCounterId, value:Int):Void {
		setCounterFloat(id, value);
	}

	/** Record a byte/count value that may exceed a 32-bit Haxe `Int`. */
	public static function setCounterFloat(id:CProfileCounterId, value:Float):Void {
		final state = active;
		if (state == null)
			return;
		if (!Math.isFinite(value) || value < 0.0)
			throw new haxe.Exception("compiler profile counter `" + Std.string(id) + "` must be finite and non-negative");
		final name = Std.string(id);
		final previous = state.counters.get(name);
		if (previous != null && previous != value)
			throw new haxe.Exception('compiler profile counter `$name` changed from $previous to $value in one request');
		state.counters.set(name, value);
	}

	/** Emit counters and the final request record after every successful span closed. */
	public static function finishRequest():Void {
		final state = active;
		if (state != null) {
			if (state.spans.length != 0)
				throw new haxe.Exception("compiler profile request ended with " + state.spans.length + " open span(s)");
			emitRequest(state, "ok");
			active = null;
		}
		if (progressActive) {
			emitProgress("request-completed", null, null, null, "ok");
			progressActive = false;
		}
	}

	/**
		Close every open span as failed before Haxe aborts compilation.

		This hook is called by the central diagnostic boundary, so expected
		negative fixtures retain useful profile evidence instead of losing the
		phase that rejected them.
	**/
	public static function abortRequest(status:String = "failed"):Void {
		final state = active;
		if (state != null) {
			while (state.spans.length > 0) {
				final span = state.spans[state.spans.length - 1];
				closeSpan(span, status);
			}
			emitRequest(state, status);
			active = null;
		}
		if (progressActive) {
			emitProgress("request-aborted", null, null, null, status);
			progressActive = false;
		}
	}

	/** Emit one flushed, timing-free marker that a launcher can retain on timeout. */
	@:noCompletion
	public static function emitProgress(state:String, ?phase:String, ?profile:String, ?buildMode:String, ?status:String):Void {
		final record:CPhaseProgressRecord = {
			schemaVersion: PROGRESS_SCHEMA_VERSION,
			state: state,
			phase: phase,
			profile: profile,
			buildMode: buildMode,
			status: status
		};
		Sys.println(PROGRESS_REPORT_PREFIX + Json.stringify(record));
		Sys.stdout().flush();
	}

	/**
		Open one compiler-internal span beneath the currently active span.

		This is public only because Haxe module helper types own the lightweight
		timer handles. The enclosing class is hidden from completion and this
		method is not a target API.
	**/
	@:noCompletion
	public static function openSpan(category:String, name:String, subject:Null<String>, stopCompilerTimer:() -> Void):CProfileSpan {
		final state = requireState();
		final parent = state.spans.length == 0 ? null : state.spans[state.spans.length - 1];
		final span = new CProfileSpan(state.nextSpanId++, parent, category, name, subject, stopCompilerTimer);
		state.spans.push(span);
		return span;
	}

	/** Close the latest span, emit its structured record, and return wall time. */
	@:noCompletion
	public static function closeSpan(span:CProfileSpan, status:String):Float {
		final state = requireState();
		if (span.stopped)
			throw new haxe.Exception("compiler profile span `" + span.name + "` was stopped twice");
		if (state.spans.length == 0 || state.spans[state.spans.length - 1] != span)
			throw new haxe.Exception("compiler profile span `" + span.name + "` violated strict nesting");

		span.stopped = true;
		span.stopCompilerTimer();
		final endedWall = wallNow();
		final endedCpu = Sys.cpuTime();
		final inclusiveWall = elapsedWallMicroseconds(span.startedWall, endedWall);
		final inclusiveCpu = elapsedSecondsMicroseconds(span.startedCpu, endedCpu);
		final exclusiveWall = Math.max(0.0, inclusiveWall - span.childWallMicroseconds);
		final exclusiveCpu = Math.max(0.0, inclusiveCpu - span.childCpuMicroseconds);
		final endedAllocatedBytes = allocatedBytes();
		final allocatedDelta = optionalDifference(span.startedAllocatedBytes, endedAllocatedBytes);
		final resident = residentBytes();
		state.observeResidentBytes(resident);
		state.spans.pop();
		if (span.parent != null) {
			span.parent.childWallMicroseconds += inclusiveWall;
			span.parent.childCpuMicroseconds += inclusiveCpu;
		}
		state.emittedSpanCount++;
		final record:CProfileSpanRecord = {
			schemaVersion: PROFILE_SCHEMA_VERSION,
			recordKind: "span",
			requestId: state.requestId,
			spanId: span.id,
			parentSpanId: span.parent == null ? null : span.parent.id,
			category: span.category,
			name: span.name,
			subject: span.subject,
			work: span.work,
			status: status,
			startOffsetMicroseconds: elapsedWallMicroseconds(state.startedWall, span.startedWall),
			inclusiveWallMicroseconds: inclusiveWall,
			exclusiveWallMicroseconds: exclusiveWall,
			inclusiveCpuMicroseconds: inclusiveCpu,
			exclusiveCpuMicroseconds: exclusiveCpu,
			allocatedBytesDelta: allocatedDelta,
			typedBodyWalksDelta: typedBodyWalks - span.startedTypedBodyWalks,
			typedNodeVisitsDelta: typedNodeVisits - span.startedTypedNodeVisits,
			residentBytesAtEnd: resident
		};
		emitSpan(record);
		return inclusiveWall;
	}

	static function emitRequest(state:CProfileRequestState, status:String):Void {
		final counterNames = [for (name in state.counters.keys()) name];
		counterNames.sort(compareUtf8);
		for (name in counterNames) {
			final value = state.counters.get(name);
			if (value == null)
				throw new haxe.Exception('compiler profile lost counter `$name`');
			final counter:CProfileCounterRecord = {
				schemaVersion: PROFILE_SCHEMA_VERSION,
				recordKind: "counter",
				requestId: state.requestId,
				name: name,
				value: value
			};
			emitCounter(counter);
		}
		final endedWall = wallNow();
		final endedCpu = Sys.cpuTime();
		final endedAllocatedBytes = allocatedBytes();
		final resident = residentBytes();
		state.observeResidentBytes(resident);
		final request:CProfileRequestRecord = {
			schemaVersion: PROFILE_SCHEMA_VERSION,
			recordKind: "request",
			requestId: state.requestId,
			status: status,
			profile: state.profile,
			buildMode: state.buildMode,
			haxeVersion: state.haxeVersion,
			wallMicroseconds: elapsedWallMicroseconds(state.startedWall, endedWall),
			cpuMicroseconds: elapsedSecondsMicroseconds(state.startedCpu, endedCpu),
			allocatedBytesDelta: optionalDifference(state.startedAllocatedBytes, endedAllocatedBytes),
			maximumObservedResidentBytes: state.maximumObservedResidentBytes,
			spanCount: state.emittedSpanCount,
			counterCount: counterNames.length
		};
		emitRequestRecord(request);
	}

	static function emitSpan(value:CProfileSpanRecord):Void
		Sys.println(PROFILE_REPORT_PREFIX + Json.stringify(value));

	static function emitCounter(value:CProfileCounterRecord):Void
		Sys.println(PROFILE_REPORT_PREFIX + Json.stringify(value));

	static function emitRequestRecord(value:CProfileRequestRecord):Void
		Sys.println(PROFILE_REPORT_PREFIX + Json.stringify(value));

	static function requireState():CProfileRequestState {
		final state = active;
		if (state == null)
			throw new haxe.Exception("compiler profile span was used outside an active request");
		return state;
	}

	/** Read the monotonic clock used by request and span helper records. */
	@:noCompletion
	public static function wallNow():CProfileWallStamp {
		#if eval
		return Time.hrTime();
		#else
		return Sys.time();
		#end
	}

	private static function elapsedWallMicroseconds(started:CProfileWallStamp, ended:CProfileWallStamp):Float {
		#if eval
		return Std.parseFloat((ended - started).toString()) / 1000.0;
		#else
		return Math.max(0.0, ended - started) * 1000000.0;
		#end
	}

	private static function elapsedSecondsMicroseconds(started:Float, ended:Float):Float
		return Math.max(0.0, ended - started) * 1000000.0;

	/** Read cumulative Eval allocation when the host exposes that counter. */
	@:noCompletion
	public static function allocatedBytes():Null<Float> {
		#if eval
		return Gc.allocated_bytes();
		#else
		return null;
		#end
	}

	/** Sample resident process memory when the Eval host exposes it. */
	@:noCompletion
	public static function residentBytes():Null<Float> {
		#if eval
		return switch Resource.residentSetMemory() {
			case Ok(value): Std.parseFloat(value.toString());
			case Error(_): null;
		};
		#else
		return null;
		#end
	}

	private static function optionalDifference(started:Null<Float>, ended:Null<Float>):Null<Float> {
		if (started == null || ended == null)
			return null;
		return Math.max(0.0, ended - started);
	}

	/** Preserve the bounded integer-microsecond format of the legacy report. */
	@:noCompletion
	public static function legacyDuration(value:Float):String
		return Std.string(Math.round(Math.min(value, 2147483647.0)));

	static function compareUtf8(left:String, right:String):Int {
		return CUtf8Order.compare(left, right);
	}
}
#else

/** Compiler phase timing exists only while the compiler macro is running. */
@:noCompletion
class CPhaseTiming {}
#end
