package reflaxe.c.lowering;

#if (macro || reflaxe_runtime)
import haxe.io.Bytes;
import haxe.macro.Context;
import haxe.macro.Expr.Position;
import haxe.macro.Expr.Binop;
import haxe.macro.Expr.Unop;
import haxe.macro.Type;
import haxe.macro.TypeTools;
import haxe.macro.TypedExprTools;
import reflaxe.c.lowering.CBodyEscapingThrowAnalysis.findUnsupportedCrossFunctionCatch;
import reflaxe.c.lowering.CBodyBorrowRefinement.CBodyBorrowFunction;
import reflaxe.c.lowering.CBodyParameterBorrowSummary.CBodyBorrowSummaryMode;
import reflaxe.c.lowering.CBodyBorrowRefinement.refineBorrowing;
import reflaxe.c.lowering.CBodyBorrowRefinement.isDirectParameterValue as directBorrowParameterValue;
import reflaxe.c.CProfile;
import reflaxe.c.CompilationContext;
import reflaxe.c.CPhaseTiming;
import reflaxe.c.CPhaseTiming.CProfileCounterId;
import reflaxe.c.CPhaseTiming.CDetailTimingId;
import reflaxe.c.CPhaseTiming.CProfileFunctionBuildWork;
import reflaxe.c.CPhaseTiming.CPhaseTimingId;
import reflaxe.c.ast.CAST;
import reflaxe.c.contract.TypedCContract.TypedCBuildFact;
import reflaxe.c.contract.TypedCContract.TypedCContractSnapshot;
import reflaxe.c.frontend.TypedProgramInput;
import reflaxe.c.frontend.TypedFunctionSourceProvenance;
import reflaxe.c.frontend.TypedFunctionSourceProvenance.TypedFunctionSourcePlan;
import reflaxe.c.ir.HxcIR;
import reflaxe.c.lowering.CBodyManagedTypeDiscovery.directManagedTypeFacts;
import reflaxe.c.ir.HxcIRManagedRootFrame.publishedManagedRoots;
import reflaxe.c.ir.HxcIRManagedRootFrame.requiresManagedRootFrame;
import reflaxe.c.ir.HxcIRFixedArrayPolicy;
import reflaxe.c.ir.HxcIRFixedArrayPolicy.HxcIRFixedArrayStorageDecision;
import reflaxe.c.ir.HxcIRDiagnostic;
import reflaxe.c.ir.HxcIRDumper;
import reflaxe.c.ir.HxcIRValidator;
import reflaxe.c.ir.HxcIRValidator.ValidatedHxcIRProgram;
import reflaxe.c.ir.HxcIRManagedRootPlanner;
import reflaxe.c.ir.HxcIRTraversal.HxcIRTraversalSite;
import reflaxe.c.ir.HxcIRTraversal.HxcIRTraversalVisitor;
import reflaxe.c.ir.HxcIRTraversal.walkHxcIR;
import reflaxe.c.ir.HxcUtf8;
import reflaxe.c.ir.HxcSourceSpan;
import reflaxe.c.lowering.HaxeSourceSpan;
import reflaxe.c.lowering.HaxeSourceSpan.HaxeSourceSpanResolver;
import reflaxe.c.interop.CImportRegistry.CLoweredImports;
import reflaxe.c.interop.CImportRegistry.CImportTypeKind;
import reflaxe.c.interop.CImportRegistry.CPreparedImportFunction;
import reflaxe.c.interop.CImportRegistry.CPreparedImportType;
import reflaxe.c.naming.CSymbolRegistry.CSymbolTableSnapshot;
import reflaxe.c.naming.CSymbolRequest;
import reflaxe.c.lowering.CBodyAggregate.CBodyAggregateRegistry;
import reflaxe.c.lowering.CBodyAggregate.CBodyProgramContributionInventory;
import reflaxe.c.lowering.CBodyAggregate.CBodyValueKind;
import reflaxe.c.lowering.CBodyAggregate.CBodyValueType;
import reflaxe.c.lowering.CBodyAggregate.CBodyStackClosureCapture;
import reflaxe.c.lowering.CBodyAggregate.CLoweredBodyAggregate;
import reflaxe.c.lowering.CBodyAggregate.CPreparedBodyAggregate;
import reflaxe.c.lowering.CBodyAggregate.CPreparedBodyAggregateField;
import reflaxe.c.lowering.CBodyDynamic.CBodyDynamicContributionInventory;
import reflaxe.c.lowering.CBodyDynamic.CBodyDynamicRegistry;
import reflaxe.c.lowering.CBodyDynamic.CLoweredBodyDynamicPlan;
import reflaxe.c.lowering.CBodyDynamic.CPreparedBodyDynamicCallShape;
import reflaxe.c.lowering.CBodyDynamic.CPreparedBodyDynamicType;
import reflaxe.c.lowering.CBodyArray.CPreparedBodyArray;
import reflaxe.c.lowering.CBodyArray.CLoweredBodyArray;
import reflaxe.c.lowering.CBodyArray.CBodyArrayRecognition;
import reflaxe.c.lowering.CBodyBytes.CPreparedBodyBytes;
import reflaxe.c.lowering.CBodyBytes.CBodyBytesRecognition;
import reflaxe.c.lowering.CBodyDate.CBodyDateRecognition;
import reflaxe.c.lowering.CBodyClass.CLoweredBodyClass;
import reflaxe.c.lowering.CBodyClass.CBodyInterfaceImplementation;
import reflaxe.c.lowering.CBodyClass.CPreparedBodyClass;
import reflaxe.c.lowering.CBodyClass.CPreparedBodyClassField;
import reflaxe.c.lowering.CBodyConstructor.CBodyConstructorInput;
import reflaxe.c.lowering.CBodyConstructor.CLoweredBodyConstructor;
import reflaxe.c.lowering.CBodyDispatch.CBodyDispatchGraph;
import reflaxe.c.lowering.CBodyDispatch.CBodyDispatchCatalog;
import reflaxe.c.lowering.CBodyDispatch.CBodyDispatchPreparer;
import reflaxe.c.lowering.CBodyDispatch.CLoweredBodyDispatch;
import reflaxe.c.lowering.CBodyDispatch.CPreparedBodyDispatch;
import reflaxe.c.lowering.CBodyEnum.CLoweredBodyEnum;
import reflaxe.c.lowering.CBodyEnum.CBodyEnumRepresentation;
import reflaxe.c.lowering.CBodyValueCoalescing.CBodyValueCoalescingPlanner;
import reflaxe.c.lowering.CBodyEnum.CPreparedBodyEnumCase;
import reflaxe.c.lowering.CBodyEnum.CPreparedBodyEnumInstance;
import reflaxe.c.lowering.CBodyEnum.CPreparedBodyEnumPayload;
import reflaxe.c.lowering.CBodyInterface.CPreparedBodyInterface;
import reflaxe.c.lowering.CBodyIntrinsicReceiver.CBodyIntrinsicReceiverFamily;
import reflaxe.c.lowering.CBodyIntMap.CBodyIntMapRecognition;
import reflaxe.c.lowering.CBodyIntMap.CPreparedBodyIntMap;
import reflaxe.c.lowering.CBodyIterator.CPreparedBodyIterator;
import reflaxe.c.lowering.CBodyIterator.CBodyArrayIteratorKind;
import reflaxe.c.lowering.CBodyIterator.CBodyIteratorRecognition;
import reflaxe.c.lowering.CBodyOptional.CLoweredBodyOptional;
import reflaxe.c.lowering.CBodyOptional.CPreparedBodyOptional;
import reflaxe.c.lowering.CBodyStringMap.CBodyStringMapRecognition;
import reflaxe.c.lowering.CBodyStringMap.CLoweredBodyStringMap;
import reflaxe.c.lowering.CBodyStringMap.CPreparedBodyStringMap;
import reflaxe.c.lowering.CBodyTypedMap.CBodyTypedMapRecognition;
import reflaxe.c.lowering.CBodyTypedMap.CLoweredBodyTypedMap;
import reflaxe.c.lowering.CBodyTypedMap.CPreparedBodyTypedMap;
import reflaxe.c.lowering.CGenericSpecialization.CGenericCallResolver;
import reflaxe.c.lowering.CGenericSpecialization.CGenericFunctionSpecialization;
import reflaxe.c.lowering.CGenericSpecialization.CGenericTypeCanonicalizer;
import reflaxe.c.lowering.CGenericSpecialization.CResolvedGenericCall;
import reflaxe.c.lowering.CBodyNullCheckCoalescing;
import reflaxe.c.lowering.CBodyFunctionReplayCache;
import reflaxe.c.lowering.CBodyFunctionReplayCache.CBodyFunctionReplayData;
import reflaxe.c.lowering.CBodyFunctionReplayCache.CBodyFunctionReplayEnumReason;
import reflaxe.c.lowering.CBodyFunctionReplayCache.CBodyFunctionReplayIdentity;
import reflaxe.c.lowering.CPrimitiveHelperEmitter.CPrimitiveHelperPlan;
import reflaxe.c.lowering.CPrimitiveHelperEmitter.CPrimitiveHelperSelection;
import reflaxe.c.semantics.CPrimitiveTypeMapper;
import reflaxe.c.semantics.CPrimitiveSemantics;
import reflaxe.c.semantics.CPrimitiveTypes;

/** Stable semantic coordinates plus one real pinned-compiler function expression. */
typedef CBodyFunctionInput = {
	final modulePath:String;
	final declarationPath:String;

	/** Source-facing owner used only to make generated C names readable. */
	final ?readableDeclarationPath:String;

	final sourcePath:String;
	final fieldName:String;
	final sourceOrder:Int;
	final fieldType:Type;
	final expression:TypedExpr;

	/**
		The declaration owned by this function, independent of its typed body.

		Haxe's compiler server can rebuild the outer `TFunction` position from a
		cached one-expression body. Production collection therefore supplies the
		owning `ClassField.pos`; focused lowering probes that construct an input
		directly may omit it and retain the expression position as their anchor.
	**/
	final ?declarationPosition:Position;

	/** Current compiler positions mapped to content-verified authored positions. */
	final ?sourcePositionOverrides:Map<String, Position>;

	/** Request-local canonical text and expression order prepared by the frontend. */
	final ?functionSourcePlan:TypedFunctionSourcePlan;

	final ?typeParameters:Array<TypeParameter>;

	/** Declaring class or abstract parameters closed before method parameters. */
	final ?ownerTypeParameters:Array<TypeParameter>;

	final ?specialization:CGenericFunctionSpecialization;
	final ?instanceOwner:Ref<ClassType>;
}

/** Captured primitive static-field facts; expressions must come from `filterTypes`. */
typedef CBodyGlobalInput = {
	final modulePath:String;
	final declarationPath:String;

	/** Source-facing owner used only to make generated C names readable. */
	final ?readableDeclarationPath:String;

	final sourcePath:String;
	final fieldName:String;
	final sourceOrder:Int;
	final fieldType:Type;
	final mutable:Bool;
	final position:Position;
	final expression:Null<TypedExpr>;
}

/** The semantic work performed by one compiler-owned initializer body. */
enum CBodyInitializerKind {
	CBIClass;
	CBIStaticField(globalId:String);
}

/** One constant pattern admitted by a String-valued Haxe switch. */
private enum CBodyStringSwitchConstant {
	CBSSCNull;
	CBSSCText(value:String);
}

/** One source pattern and the HxcIR block that owns its matching arm. */
private typedef CBodyStringSwitchDispatchCase = {
	final value:CBodyStringSwitchConstant;
	final targetBlockId:String;
	final source:HxcSourceSpan;
	final position:Position;
}

/**
 * One Haxe-created local that carries a managed owner across control flow.
 *
 * Haxe may replace a block-valued `if` or `switch` with an empty local,
 * assignments in every normal arm, and one later read. The binding keeps the
 * local's exact String, reference-counted Array or Bytes, closed-record, or
 * tagged-enum lifecycle beside that compiler ID so assignments can acquire one
 * owner and the read can move it out once.
 */
private typedef CBodyManagedFlowCarrier = {
	final localId:String;
	final mapping:CBodyValueType;
	final managedEnum:Null<CPreparedBodyEnumInstance>;
}

/**
 * The one owner behind a borrowed value returned by managed Array indexing.
 *
 * `Array.get` copies a managed element into this automatic local before user
 * code sees it. Most expressions borrow that copy and let `cleanupId` destroy
 * it. A return may instead move the same owner to the caller by omitting that
 * one cleanup action; no second deep or reference-counted copy is needed.
 */
private typedef CBodyManagedArrayElementOwner = {
	final cleanupId:String;
}

/** Stable coordinates plus one real typed initializer expression. */
typedef CBodyInitializerInput = {
	final id:String;
	final modulePath:String;
	final declarationPath:String;

	/** Source-facing owner used only to make generated C names readable. */
	final ?readableDeclarationPath:String;

	final sourcePath:String;
	final displayName:String;
	final sourceOrder:Int;
	final expression:TypedExpr;
	final kind:CBodyInitializerKind;
}

/** Choose whether a caller needs the diagnostic-only `#line` body copy. */
enum abstract CBodySourceMappingMode(Int) {
	var CBSMNormalOnly = 0;
	var CBSMNormalAndLineMapped = 1;
}

/** One validated body with finalized C names and an optional mapped copy. */
class CLoweredBodyFunction {
	public final modulePath:String;
	public final declarationPath:String;
	public final fieldName:String;
	public final ir:HxcIRFunction;
	public final cName:CIdentifier;
	public final parameterNames:Map<String, CIdentifier>;
	public final localNames:Map<String, CIdentifier>;
	public final spanLengthNames:Map<String, CIdentifier>;
	public final temporaryNames:Map<String, CIdentifier>;
	public final tailArgumentNames:Map<String, Array<CIdentifier>>;
	public final labelNames:Map<String, CIdentifier>;
	public final requiredHeaders:Array<String>;
	public final body:CStmt;
	public final lineMappedBody:Null<CStmt>;

	public function new(modulePath:String, declarationPath:String, fieldName:String, ir:HxcIRFunction, cName:CIdentifier,
			parameterNames:Map<String, CIdentifier>, localNames:Map<String, CIdentifier>, spanLengthNames:Map<String, CIdentifier>,
			temporaryNames:Map<String, CIdentifier>, tailArgumentNames:Map<String, Array<CIdentifier>>, labelNames:Map<String, CIdentifier>,
			requiredHeaders:Array<String>, body:CStmt, lineMappedBody:Null<CStmt>) {
		this.modulePath = modulePath;
		this.declarationPath = declarationPath;
		this.fieldName = fieldName;
		this.ir = ir;
		this.cName = cName;
		this.parameterNames = parameterNames;
		this.localNames = localNames;
		this.spanLengthNames = spanLengthNames;
		this.temporaryNames = temporaryNames;
		this.tailArgumentNames = tailArgumentNames;
		this.labelNames = labelNames;
		this.requiredHeaders = requiredHeaders.copy();
		this.body = body;
		this.lineMappedBody = lineMappedBody;
	}
}

/** One referenced primitive static field with a finalized internal C object name. */
class CLoweredBodyGlobal {
	public final modulePath:String;
	public final ir:HxcIRGlobal;
	public final cName:CIdentifier;

	public function new(modulePath:String, ir:HxcIRGlobal, cName:CIdentifier) {
		this.modulePath = modulePath;
		this.ir = ir;
		this.cName = cName;
	}
}

/** One source-rooted runtime requirement retained for planning and diagnostics. */
class CBodyRuntimeRequirement {
	public final featureId:String;
	public final operationId:String;
	public final surface:String;
	public final source:HxcSourceSpan;
	public final position:Null<Position>;
	public final kind:String;

	/**
		Semantic ordering key: feature, operation, surface, then source span.

		Requirements are sorted many times while plans are built. Building this
		text once here, from fields that never change, avoids re-concatenating
		both sides on every comparison; the order is exactly the same.
	**/
	public final sortKey:String;

	public function new(featureId:String, operationId:String, surface:String, source:HxcSourceSpan, position:Null<Position>,
			kind:String = "runtime-operation") {
		this.featureId = featureId;
		this.operationId = operationId;
		this.surface = surface;
		this.source = source;
		this.position = position;
		this.kind = kind;
		this.sortKey = featureId + "\x00" + operationId + "\x00" + surface + "\x00" + source.display();
	}
}

/** Final collision-checked names for the generated executable collector state. */
class CManagedProgramNames {
	public final collector:CIdentifier;
	public final thread:CIdentifier;
	public final rootArrays:Map<String, CIdentifier>;
	public final rootFrames:Map<String, CIdentifier>;
	public final rootExceptionCleanups:Map<String, CIdentifier>;

	public function new(collector:CIdentifier, thread:CIdentifier, rootArrays:Map<String, CIdentifier>, rootFrames:Map<String, CIdentifier>,
			rootExceptionCleanups:Map<String, CIdentifier>) {
		this.collector = collector;
		this.thread = thread;
		this.rootArrays = rootArrays;
		this.rootFrames = rootFrames;
		this.rootExceptionCleanups = rootExceptionCleanups;
	}
}

private typedef CManagedProgramRequests = {
	final collector:CSymbolRequest;
	final thread:CSymbolRequest;
	final rootArrays:Map<String, CSymbolRequest>;
	final rootFrames:Map<String, CSymbolRequest>;
	final rootExceptionCleanups:Map<String, CSymbolRequest>;
}

/** Find every semantic path that requires the generated fail-stop symbol. */
private class CAbortRequirementVisitor extends HxcIRTraversalVisitor {
	public var required(default, null) = false;

	public function new() {
		super();
	}

	override public function onManagedRoot(root:HxcIRManagedRoot, site:HxcIRTraversalSite):Void
		required = true;

	override public function onBoundsPolicy(policy:HxcIRBoundsPolicy, site:HxcIRTraversalSite):Void {
		switch policy {
			case IRBPCheckedAbort(_, _):
				required = true;
			case IRBPStaticProof(_, _) | IRBPLoopGuarded(_, _, _):
		}
	}

	override public function onNullCheckPolicy(policy:HxcIRNullCheckPolicy, site:HxcIRTraversalSite):Void
		required = true;

	override public function onTagCheckPolicy(policy:HxcIRTagCheckPolicy, site:HxcIRTraversalSite):Void
		required = true;

	override public function onFailureEdge(edge:HxcIRFailureEdge, site:HxcIRTraversalSite):Void {
		switch edge.target {
			case IRFTAbort:
				required = true;
			case IRFTBlock(_) | IRFTPropagate | IRFTUnwind:
		}
	}

	override public function onInstruction(instruction:HxcIRInstruction, site:HxcIRTraversalSite):Void {
		switch instruction.kind {
			case IRIODynamic(_) | IRIOException(_):
				required = true;
			case _:
		}
	}

	override public function onTerminator(terminator:HxcIRTerminator, site:HxcIRTraversalSite):Void {
		switch terminator.kind {
			case IRTUnreachable | IRTTagSwitch(_, _, null):
				required = true;
			case IRTJump(_) | IRTBranch(_, _, _) | IRTSwitch(_, _, _) | IRTTagSwitch(_, _, _) | IRTReturn(_, _) | IRTThrow(_, _):
		}
	}
}

/** Complete deterministic result for the admitted body subset. */
class CBodyLoweringResult {
	/** Validated frozen HxcIR required by every downstream consumer. */
	public final program:ValidatedHxcIRProgram;

	public final functions:Array<CLoweredBodyFunction>;
	public final globals:Array<CLoweredBodyGlobal>;
	public final aggregates:Array<CLoweredBodyAggregate>;
	public final enums:Array<CLoweredBodyEnum>;
	public final classes:Array<CLoweredBodyClass>;
	public final arrays:Array<CLoweredBodyArray>;
	public final iterators:Array<CPreparedBodyIterator>;
	public final intMaps:Array<CPreparedBodyIntMap>;
	public final stringMaps:Array<CLoweredBodyStringMap>;
	public final typedMaps:Array<CLoweredBodyTypedMap>;
	public final bytes:Array<CPreparedBodyBytes>;
	public final optionals:Array<CLoweredBodyOptional>;
	public final dynamicPlan:CLoweredBodyDynamicPlan;
	public final constructors:Array<CLoweredBodyConstructor>;
	public final dispatch:CLoweredBodyDispatch;
	public final imports:CLoweredImports;
	public final helpers:Array<CPrimitiveHelperPlan>;
	public final buildFacts:Array<TypedCBuildFact>;
	public final symbolTable:CSymbolTableSnapshot;
	public final boundsAbortName:Null<CIdentifier>;
	public final runtimeRequirements:Array<CBodyRuntimeRequirement>;
	public final managedProgram:Null<CManagedProgramNames>;
	public final hxcirDump:Null<String>;

	public function new(program:ValidatedHxcIRProgram, functions:Array<CLoweredBodyFunction>, globals:Array<CLoweredBodyGlobal>,
			aggregates:Array<CLoweredBodyAggregate>, enums:Array<CLoweredBodyEnum>, classes:Array<CLoweredBodyClass>, arrays:Array<CLoweredBodyArray>,
			iterators:Array<CPreparedBodyIterator>, intMaps:Array<CPreparedBodyIntMap>, stringMaps:Array<CLoweredBodyStringMap>,
			typedMaps:Array<CLoweredBodyTypedMap>, bytes:Array<CPreparedBodyBytes>, optionals:Array<CLoweredBodyOptional>,
			dynamicPlan:CLoweredBodyDynamicPlan, constructors:Array<CLoweredBodyConstructor>, dispatch:CLoweredBodyDispatch, imports:CLoweredImports,
			helpers:Array<CPrimitiveHelperPlan>, buildFacts:Array<TypedCBuildFact>, symbolTable:CSymbolTableSnapshot, boundsAbortName:Null<CIdentifier>,
			runtimeRequirements:Array<CBodyRuntimeRequirement>, managedProgram:Null<CManagedProgramNames>, ?hxcirDump:String) {
		this.program = program;
		this.functions = functions.copy();
		this.globals = globals.copy();
		this.aggregates = aggregates.copy();
		this.enums = enums.copy();
		this.classes = classes.copy();
		this.arrays = arrays.copy();
		this.iterators = iterators.copy();
		this.intMaps = intMaps.copy();
		this.stringMaps = stringMaps.copy();
		this.typedMaps = typedMaps.copy();
		this.bytes = bytes.copy();
		this.optionals = optionals.copy();
		this.dynamicPlan = dynamicPlan;
		this.constructors = constructors.copy();
		this.dispatch = dispatch;
		this.imports = imports;
		this.helpers = helpers.copy();
		this.buildFacts = buildFacts.copy();
		this.symbolTable = symbolTable;
		this.boundsAbortName = boundsAbortName;
		this.runtimeRequirements = runtimeRequirements.copy();
		this.managedProgram = managedProgram;
		this.hxcirDump = hxcirDump;
	}
}

/** Typed Haxe body -> HxcIR -> validated structural C body pipeline. */
class CBodyLowering {
	final context:CompilationContext;
	final sourceMappingMode:CBodySourceMappingMode;

	public function new(context:CompilationContext, ?sourceMappingMode:CBodySourceMappingMode) {
		this.context = context;
		this.sourceMappingMode = sourceMappingMode == null ? CBSMNormalOnly : sourceMappingMode;
	}

	/**
		Lower the reached bodies of one program and finalize their names.

		`captureHxcIRDump` keeps the complete HxcIR text for a report.
		`keepAllRootFrames` publishes every managed root in C; see
		`HxcIRManagedRootPlanner.run`.
	**/
	public function lower(inputFunctions:Array<CBodyFunctionInput>, ?inputGlobals:Array<CBodyGlobalInput>, ?inputInitializers:Array<CBodyInitializerInput>,
			?inputConstructors:Array<CBodyConstructorInput>, ?inputDispatch:CBodyDispatchGraph, ?typedProgram:TypedProgramInput,
			?typedContract:TypedCContractSnapshot, captureHxcIRDump:Bool = false, keepAllRootFrames:Bool = false):CBodyLoweringResult {
		if (inputFunctions.length == 0) {
			throw new CBodyEmissionError("body lowering requires at least one typed function input");
		}
		// The profiler enables these request-local clocks explicitly. They describe
		// semantic boundaries rather than helper calls, so reports survive refactors.
		final hxcIRConstructionTimer = CPhaseTiming.start(CPHxcIRConstruction);
		CPhaseTiming.startProgressDetail(Std.string(CDTHxcIRFunctionPreparation));
		final functionPreparationTimer = CPhaseTiming.startDetail(CDTHxcIRFunctionPreparation);
		final inputs = inputFunctions.copy();
		inputs.sort(compareInputs);
		final constructorInputs = inputConstructors == null ? [] : inputConstructors.copy();
		constructorInputs.sort((left, right) -> compareUtf8(left.id, right.id));
		final initializers = inputInitializers == null ? [] : inputInitializers.copy();
		initializers.sort(compareInitializerInputs);
		// Fail closed before lowering: a throw cannot yet travel from a called
		// body to a caller's catch in every case Haxe allows, so such a call
		// would compile to C that aborts where Haxe catches (haxe_c-53k.10).
		final crossFunctionCatch = findUnsupportedCrossFunctionCatch(inputs, constructorInputs, initializers);
		if (crossFunctionCatch != null) {
			throw new CBodyLoweringError(HxcIRDiagnostic.unsupportedTypedAstNode(Std.string(context.profile), crossFunctionCatch.node,
				crossFunctionCatch.ownerContext, HaxeSourceSpan.fromPosition(crossFunctionCatch.position, crossFunctionCatch.sourcePath)),
				crossFunctionCatch.position);
		}
		final dispatchGraph = inputDispatch == null ? CBodyDispatchGraph.empty() : inputDispatch;
		final aggregateRegistry = new CBodyAggregateRegistry(context, typedProgram, typedContract,
			programCreatesStrings(inputFunctions, inputGlobals, inputInitializers, inputConstructors, context.profile));
		final mutableAggregateBorrowPlan = MutableAggregateBorrowPlanner.plan(context, inputs, dispatchGraph);
		final prepared:Array<PreparedBodyFunction> = [];
		final preparedById:Map<String, PreparedBodyFunction> = [];
		for (input in inputs) {
			final fn = new FunctionPreparer(context, input, aggregateRegistry, mutableAggregateBorrowPlan.get(functionInputId(input))).prepare();
			if (preparedById.exists(fn.irId)) {
				throw new CBodyEmissionError(("body lowering received duplicate semantic function `" + fn.irId + "`"));
			}
			prepared.push(fn);
			preparedById.set(fn.irId, fn);
		}
		final preparedDispatch:CPreparedBodyDispatch = new CBodyDispatchPreparer(context, dispatchGraph, aggregateRegistry).prepare();
		final constructorSignaturesById:Map<String, PreparedConstructorSignature> = [];
		for (input in constructorInputs) {
			final constructorPreparer = new ConstructorPreparer(context, input, aggregateRegistry);
			final signature = constructorPreparer.prepareSignature();
			if (constructorSignaturesById.exists(input.id)) {
				throw new CBodyEmissionError(("body lowering received duplicate constructor `" + input.id + "`"));
			}
			constructorSignaturesById.set(input.id, signature);
			if (!input.elided) {
				final fn = constructorPreparer.prepareFunction(signature);
				if (preparedById.exists(fn.irId)) {
					throw new CBodyEmissionError(("body lowering received duplicate semantic function `" + fn.irId + "`"));
				}
				prepared.push(fn);
				preparedById.set(fn.irId, fn);
			}
		}
		final deferredInitializersByGlobal:Map<String, String> = [];
		for (input in initializers) {
			final fn = new InitializerPreparer(context, input).prepare();
			if (preparedById.exists(fn.irId)) {
				throw new CBodyEmissionError(("body lowering received duplicate semantic function `" + fn.irId + "`"));
			}
			switch input.kind {
				case CBIStaticField(globalId):
					if (deferredInitializersByGlobal.exists(globalId)) {
						throw new CBodyEmissionError('body lowering received duplicate initializer for global `$globalId`');
					}
					deferredInitializersByGlobal.set(globalId, input.id);
				case CBIClass:
			}
			prepared.push(fn);
			preparedById.set(fn.irId, fn);
		}
		final globalRegistry = new BodyGlobalRegistry(context, inputGlobals == null ? [] : inputGlobals, deferredInitializersByGlobal);
		final dynamicRegistry = new CBodyDynamicRegistry(context);
		BorrowContractRefiner.refine(prepared, preparedById);
		final functionLiterals = new FunctionLiteralRegistry(context, aggregateRegistry);
		for (fn in prepared.copy())
			functionLiterals.discover(fn, preparedById);
		final literalFunctions = functionLiterals.preparedFunctions();
		for (closure in literalFunctions) {
			if (preparedById.exists(closure.irId))
				throw new CBodyEmissionError(("function literal collides with semantic function `" + closure.irId + "`"));
			prepared.push(closure);
			preparedById.set(closure.irId, closure);
		}
		// Nested literals are deliberately rejected, but an admitted literal body
		// can still pass a named function or enum constructor to another proven
		// synchronous helper. Give those values the same contextual adapter prepass
		// as named function bodies before symbol finalization.
		for (closure in literalFunctions)
			functionLiterals.discover(closure, preparedById);
		for (adapter in functionLiterals.preparedStaticAdapters()) {
			if (preparedById.exists(adapter.irId))
				throw new CBodyEmissionError(("synchronous callback adapter collides with semantic function `" + adapter.irId + "`"));
			preparedById.set(adapter.irId, adapter);
		}
		final enumConstructorAdapters = new EnumConstructorAdapterRegistry(context, aggregateRegistry);
		for (fn in prepared)
			enumConstructorAdapters.discover(fn, functionLiterals);
		for (adapter in enumConstructorAdapters.preparedFunctions()) {
			if (preparedById.exists(adapter.irId))
				throw new CBodyEmissionError(("enum-constructor adapter collides with semantic function `" + adapter.irId + "`"));
			preparedById.set(adapter.irId, adapter);
		}
		final fieldReplacement = new CBodyFieldReplacement();
		for (fn in prepared)
			fieldReplacement.discover(fn.bodyExpression, fn.role.match(PBRConstructor(_)));
		final builders:Array<FunctionBuilder> = [];
		for (fn in prepared)
			builders.push(new FunctionBuilder(context, fn, preparedById, constructorSignaturesById, globalRegistry, aggregateRegistry, dynamicRegistry,
				enumConstructorAdapters, functionLiterals, preparedDispatch, fieldReplacement));
		CPhaseTiming.stopDetail(functionPreparationTimer);
		CPhaseTiming.stopProgressDetail(Std.string(CDTHxcIRFunctionPreparation));
		// Representation is a whole-program decision. Discover local typed containers
		// first so an earlier function cannot choose stack storage merely because a
		// later body is the first place that retains the same class in an Array or map.
		CPhaseTiming.startProgressDetail(Std.string(CDTHxcIRRepresentationPlanning));
		final representationTimer = CPhaseTiming.startDetail(CDTHxcIRRepresentationPlanning);
		// Generic calls use specialized function IDs. Index their source IDs once
		// for this discovery pass, so an intrinsic or external call cannot trigger
		// a scan of every prepared function. Later adapters do not share this index.
		final representationDynamicDiscoveryTimer = CPhaseTiming.startDetail(CDTHxcIRRepresentationDynamicDiscovery);
		final specializationBases:Map<String, Bool> = [];
		for (fn in preparedById)
			if (fn.specialization != null)
				specializationBases.set(fn.specialization.baseFunctionId, true);
		for (builder in builders)
			builder.discoverDynamicSemantics(specializationBases);
		CPhaseTiming.stopDetail(representationDynamicDiscoveryTimer);
		final representationManagedDiscoveryTimer = CPhaseTiming.startDetail(CDTHxcIRRepresentationManagedDiscovery);
		for (builder in builders)
			builder.discoverManagedRepresentations();
		CPhaseTiming.stopDetail(representationManagedDiscoveryTimer);
		// A returned class outlives its callee regardless of where its constructor
		// appears in that body. Mark these signature-proven escape boundaries before
		// the fixed point so a factory may validate input, allocate the object, and
		// return it without ever exposing a pointer to automatic C storage.
		final representationManagedCompletionTimer = CPhaseTiming.startDetail(CDTHxcIRRepresentationManagedCompletion);
		for (fn in prepared)
			aggregateRegistry.requireEscapingReturnClasses(fn.returnMapping);
		final interfaceImplementations:Array<CBodyInterfaceImplementation> = [];
		for (table in preparedDispatch.tables) {
			final interfaceValue = table.layout.rootInterface;
			if (interfaceValue != null)
				interfaceImplementations.push(new CBodyInterfaceImplementation(interfaceValue, table.classValue));
		}
		aggregateRegistry.completeManagedRepresentations(interfaceImplementations);
		for (builder in builders)
			builder.completeManagedRepresentations();
		// A type-only class can embed an interface value without making any
		// implementation or call reachable. Complete that pair layout after all
		// aggregate discovery and before the shared HxcIR snapshot is built.
		preparedDispatch.completeInterfaceValueLayouts(aggregateRegistry.canonicalInterfaces(), context);
		CPhaseTiming.stopDetail(representationManagedCompletionTimer);
		// Function replay needs the shared representation and C-import plan to be
		// settled before any individual body can be skipped. Discover the narrow
		// body-only families here, in the same canonical function/source order as
		// ordinary lowering. The post-build assertion below remains authoritative:
		// if this prepass misses a family, compilation stops instead of publishing a
		// cache entry whose replay would silently omit program semantics.
		final representationSharedBodyDiscoveryTimer = CPhaseTiming.startDetail(CDTHxcIRRepresentationSharedBodyDiscovery);
		for (builder in builders)
			builder.discoverSharedBodySemantics();
		CPhaseTiming.stopDetail(representationSharedBodyDiscoveryTimer);
		// Materialize the shared type and global plan before any body lookup. The
		// resulting function-free HxcIR snapshot is the program-wide half of the
		// replay key: a layout, dispatch, global, profile, or callable-signature
		// change makes every function take the ordinary construction path.
		final representationCanonicalExportTimer = CPhaseTiming.startDetail(CDTHxcIRRepresentationCanonicalExport);
		aggregateRegistry.completeClassLayouts();
		final preparedGlobals = globalRegistry.canonicalGlobals();
		final preparedAggregates = aggregateRegistry.canonicalAggregates();
		final preparedEnums = aggregateRegistry.canonicalEnums();
		final preparedClasses = aggregateRegistry.canonicalClasses();
		final preparedInterfaces = aggregateRegistry.canonicalInterfaces();
		final preparedArrays = aggregateRegistry.canonicalArrays();
		final preparedIterators = aggregateRegistry.canonicalIterators();
		final preparedIntMaps = aggregateRegistry.canonicalIntMaps();
		final preparedStringMaps = aggregateRegistry.canonicalStringMaps();
		final preparedTypedMaps = aggregateRegistry.canonicalTypedMaps();
		final preparedBytes = aggregateRegistry.canonicalBytes();
		final preparedImports = aggregateRegistry.canonicalImports();
		final sharedProgram = buildProgram([], preparedGlobals, preparedAggregates, preparedEnums, preparedClasses, preparedInterfaces, preparedArrays,
			preparedIterators, preparedIntMaps, preparedStringMaps, preparedTypedMaps, preparedBytes, preparedImports, preparedDispatch,
			dynamicRegistry.plan());
		CPhaseTiming.stopDetail(representationCanonicalExportTimer);
		final representationReplayRevisionTimer = CPhaseTiming.startDetail(CDTHxcIRRepresentationReplayRevision);
		CBodyFunctionReplayCache.settleProgramRevision(functionReplayProgramRevision(sharedProgram, preparedById, constructorSignaturesById, fieldReplacement));
		CPhaseTiming.stopDetail(representationReplayRevisionTimer);
		CPhaseTiming.stopDetail(representationTimer);
		CPhaseTiming.stopProgressDetail(Std.string(CDTHxcIRRepresentationPlanning));
		final settledFunctionBuildContributions = functionContributionSnapshot(aggregateRegistry, dynamicRegistry, enumConstructorAdapters, functionLiterals);
		CPhaseTiming.startProgressDetail(Std.string(CDTHxcIRFunctionConstruction));
		final functionConstructionTimer = CPhaseTiming.startDetail(CDTHxcIRFunctionConstruction);
		final built:Array<BuiltBodyFunction> = [];
		for (builder in builders) {
			#if reflaxe_c_phase_progress_functions
			final functionProgress = ("" + (Std.string(CDTHxcIRFunctionBuild)) + ": " + (builder.profileId()));
			CPhaseTiming.startProgressDetail(functionProgress);
			#end
			if (!CPhaseTiming.collectsWork()) {
				built.push(builder.buildWithReplay().result);
				#if reflaxe_c_phase_progress_functions
				CPhaseTiming.stopProgressDetail(functionProgress);
				#end
				continue;
			}
			final before = functionContributionSnapshot(aggregateRegistry, dynamicRegistry, enumConstructorAdapters, functionLiterals);
			final functionTimer = CPhaseTiming.startDetail(CDTHxcIRFunctionBuild, builder.profileId());
			final replay = builder.buildWithReplay();
			final result = replay.result;
			final after = functionContributionSnapshot(aggregateRegistry, dynamicRegistry, enumConstructorAdapters, functionLiterals);
			CPhaseTiming.setDetailWork(functionTimer, {
				kind: "hxcir-function-build-contributions-v1",
				controlFlow: null,
				typedBody: null,
				functionBuild: functionBuildWork(result, before, after),
				printer: null
			});
			CPhaseTiming.stopDetail(functionTimer);
			built.push(result);
			#if reflaxe_c_phase_progress_functions
			CPhaseTiming.stopProgressDetail(functionProgress);
			#end
		}
		for (adapter in functionLiterals.builtStaticAdapters())
			built.push(adapter);
		for (adapter in enumConstructorAdapters.builtFunctions())
			built.push(adapter);
		// Contextual enum-constructor adapters can be admitted while a caller body
		// is built, after the direct adapter discovery pass. Register those late
		// but still request-local owners before managed-root naming and emission.
		for (adapter in enumConstructorAdapters.preparedFunctions())
			if (!preparedById.exists(adapter.irId))
				preparedById.set(adapter.irId, adapter);
		requireSettledFunctionBuildContributions(settledFunctionBuildContributions,
			functionContributionSnapshot(aggregateRegistry, dynamicRegistry, enumConstructorAdapters, functionLiterals));
		CPhaseTiming.stopDetail(functionConstructionTimer);
		CPhaseTiming.stopProgressDetail(Std.string(CDTHxcIRFunctionConstruction));
		final retainedIterators = hasRuntimeFeature(built, "iterator") ? preparedIterators : [];
		CPhaseTiming.startProgressDetail(Std.string(CDTHxcIRProgramAssembly));
		final programAssemblyTimer = CPhaseTiming.startDetail(CDTHxcIRProgramAssembly);
		final program = buildProgram(built, preparedGlobals, preparedAggregates, preparedEnums, preparedClasses, preparedInterfaces, preparedArrays,
			retainedIterators, preparedIntMaps, preparedStringMaps, preparedTypedMaps, preparedBytes, preparedImports, preparedDispatch,
			dynamicRegistry.plan());
		CPhaseTiming.stopDetail(programAssemblyTimer);
		CPhaseTiming.stopProgressDetail(Std.string(CDTHxcIRProgramAssembly));
		CPhaseTiming.startProgressDetail(Std.string(CDTHxcIRManagedRootPlanning));
		final managedRootTimer = CPhaseTiming.startDetail(CDTHxcIRManagedRootPlanning);
		new HxcIRManagedRootPlanner().run(program, keepAllRootFrames);
		CPhaseTiming.stopDetail(managedRootTimer);
		CPhaseTiming.stopProgressDetail(Std.string(CDTHxcIRManagedRootPlanning));
		CPhaseTiming.startProgressDetail(Std.string(CDTHxcIRNullCheckCoalescing));
		final nullCheckTimer = CPhaseTiming.startDetail(CDTHxcIRNullCheckCoalescing);
		new CBodyNullCheckCoalescing().run(program, IRNCPCheckedAbort(Std.string(context.profile), Std.string(context.buildMode)));
		CPhaseTiming.stopDetail(nullCheckTimer);
		CPhaseTiming.stopProgressDetail(Std.string(CDTHxcIRNullCheckCoalescing));
		recordProgramCounters(program);
		CPhaseTiming.setCounter(CPCounterHxcIRNamedRecordCacheHits, aggregateRegistry.namedRecordHits());
		CPhaseTiming.setCounter(CPCounterHxcIRNamedRecordCacheMisses, aggregateRegistry.namedRecordMisses());
		CPhaseTiming.setCounter(CPCounterHxcIRExactNominalCacheHits, aggregateRegistry.exactNominalHits());
		CPhaseTiming.setCounter(CPCounterHxcIRExactNominalCacheMisses, aggregateRegistry.exactNominalMisses());
		CPhaseTiming.stop(hxcIRConstructionTimer);
		final hxcIRValidationTimer = CPhaseTiming.start(CPHxcIRValidation);
		final validatedProgram = new HxcIRValidator().requireValid(program, Std.string(context.profile));
		CPhaseTiming.stop(hxcIRValidationTimer);
		final canonicalFunctions:Map<String, String> = [];
		var completeHxcIRDump:Null<String> = null;
		if (captureHxcIRDump || CBodyControlFlowPlanCache.needsFunctionKeys()) {
			final snapshot = new HxcIRDumper().dumpSnapshot(validatedProgram, captureHxcIRDump);
			completeHxcIRDump = snapshot.complete;
			for (fn in snapshot.functions)
				// The function fragment deliberately omits the program header so reports
				// can assemble one canonical document. Reuse keys must retain the schema:
				// a schema change can alter a planner contract even when the printed
				// function body happens to remain byte-identical.
				canonicalFunctions.set(fn.id, ("hxcir schema=" + program.schemaVersion + "\n" + fn.text));
		}
		final analysisTimer = CPhaseTiming.start(CPSemanticAnalysesAndNaming);
		final helperSelectionTimer = CPhaseTiming.startDetail(CDTSemanticHelperSelection);
		final helperSelection = new CPrimitiveHelperSelection();
		helperSelection.collect(validatedProgram);
		helperSelection.register(context.symbols);
		CPhaseTiming.stopDetail(helperSelectionTimer);
		final nameRegistrationTimer = CPhaseTiming.startDetail(CDTSemanticNameRegistration);
		final boundsAbortRequest = registerBoundsAbort(validatedProgram);
		final managedProgramRequests = registerManagedProgramNames(validatedProgram, preparedById);
		CPhaseTiming.stopDetail(nameRegistrationTimer);
		final symbolFinalizationTimer = CPhaseTiming.startDetail(CDTSymbolFinalization);
		final symbolTable = context.symbols.finalizeSymbols();
		CPhaseTiming.stopDetail(symbolFinalizationTimer);
		final representationFinalizationTimer = CPhaseTiming.startDetail(CDTSemanticRepresentationFinalization);
		final loweredAggregates = aggregateRegistry.finalize(context.symbols);
		final loweredEnums = aggregateRegistry.finalizeEnums(context.symbols);
		final loweredClasses = aggregateRegistry.finalizeClasses(context.symbols);
		final loweredArrays = aggregateRegistry.finalizeArrays(context.symbols);
		final loweredStringMaps = aggregateRegistry.finalizeStringMaps(context.symbols);
		final loweredTypedMaps = aggregateRegistry.finalizeTypedMaps(context.symbols);
		final loweredOptionals = aggregateRegistry.finalizeOptionals(context.symbols);
		final loweredDynamicPlan = dynamicRegistry.finalize(context.symbols);
		final loweredDispatch = preparedDispatch.finalize(context.symbols);
		final loweredImports = aggregateRegistry.finalizeImports(context.symbols);
		CPhaseTiming.stopDetail(representationFinalizationTimer);
		final nameProjectionTimer = CPhaseTiming.startDetail(CDTSemanticNameProjection);
		final loweredConstructors:Array<CLoweredBodyConstructor> = [];
		for (input in constructorInputs) {
			final signature = constructorSignaturesById.get(input.id);
			if (signature == null)
				throw new CBodyEmissionError(("constructor lowering lost signature `" + input.id + "`"));
			final preparedConstructor = preparedById.get(input.id);
			final cName = preparedConstructor == null ? null : context.symbols.identifierFor(preparedConstructor.functionRequest);
			loweredConstructors.push(new CLoweredBodyConstructor(input.id, input.declarationPath, signature.classValue.instanceId, input.elided,
				input.canFail, cName));
		}
		final boundsAbortName = boundsAbortRequest == null ? null : context.symbols.identifierFor(boundsAbortRequest);
		final managedProgram = finalizeManagedProgramNames(managedProgramRequests);
		final helpers = helperSelection.finalize(context.symbols);
		final helperNames:Map<String, CIdentifier> = [];
		for (helper in helpers) {
			helperNames.set(helper.helperId, helper.cName);
		}
		final functionNames:Map<String, CIdentifier> = [];
		for (item in built) {
			functionNames.set(item.ir.id, context.symbols.identifierFor(item.prepared.functionRequest));
		}
		final globalNames:Map<String, CIdentifier> = [];
		final loweredGlobals:Array<CLoweredBodyGlobal> = [];
		for (global in preparedGlobals) {
			final cName = context.symbols.identifierFor(global.request);
			globalNames.set(global.ir.id, cName);
			loweredGlobals.push(new CLoweredBodyGlobal(global.modulePath, global.ir, cName));
		}
		CPhaseTiming.stopDetail(nameProjectionTimer);
		CPhaseTiming.stop(analysisTimer);
		final castBodyTimer = CPhaseTiming.start(CPCASTBodyConstruction);
		final emitter = new CBodyEmitter(loweredAggregates, loweredEnums, loweredClasses, loweredArrays, retainedIterators, preparedIntMaps,
			loweredStringMaps, loweredTypedMaps, preparedBytes, loweredOptionals, loweredDispatch, loweredImports, managedProgram, loweredDynamicPlan);
		final lowered:Array<CLoweredBodyFunction> = [];
		for (item in built) {
			validatedProgram.requireOwnedFunction(item.ir);
			final controlFlow = CBodyEmitter.resolveControlFlow(item.ir, canonicalFunctions.get(item.ir.id));
			final parameterNames:Map<String, CIdentifier> = [];
			for (parameterId => request in item.prepared.parameterRequests) {
				parameterNames.set(parameterId, context.symbols.identifierFor(request));
			}
			final localNames:Map<String, CIdentifier> = [];
			for (localId => request in item.localRequests) {
				localNames.set(localId, context.symbols.identifierFor(request));
			}
			final spanLengthNames:Map<String, CIdentifier> = [];
			for (localId => request in item.spanLengthRequests) {
				spanLengthNames.set(localId, context.symbols.identifierFor(request));
			}
			final temporaryNames:Map<String, CIdentifier> = [];
			for (valueId => request in item.temporaryRequests) {
				temporaryNames.set(valueId, context.symbols.identifierFor(request));
			}
			final tailArgumentNames:Map<String, Array<CIdentifier>> = [];
			for (instructionId => requests in item.tailArgumentRequests) {
				tailArgumentNames.set(instructionId, requests.map(request -> context.symbols.identifierFor(request)));
			}
			final labelNames:Map<String, CIdentifier> = [];
			for (blockId => request in item.labelRequests) {
				labelNames.set(blockId, context.symbols.identifierFor(request));
			}
			final preparedFunction = item.prepared;
			final body = emitter.emitBody(item.ir, parameterNames, localNames, temporaryNames, functionNames, globalNames, helperNames, false,
				tailArgumentNames, labelNames, null, spanLengthNames, boundsAbortName, controlFlow);
			final lineMappedBody = sourceMappingMode == CBSMNormalAndLineMapped ? emitter.emitBody(item.ir, parameterNames, localNames, temporaryNames,
				functionNames, globalNames, helperNames, true, tailArgumentNames, labelNames, null, spanLengthNames, boundsAbortName, controlFlow) : null;
			lowered.push(new CLoweredBodyFunction(preparedFunction.modulePath, preparedFunction.declarationPath, preparedFunction.displayName, item.ir,
				context.symbols.identifierFor(item.prepared.functionRequest), parameterNames, localNames, spanLengthNames, temporaryNames, tailArgumentNames,
				labelNames, emitter.requiredHeaders(item.ir), body, lineMappedBody));
		}
		lowered.sort((left, right) -> compareUtf8(left.ir.id, right.ir.id));
		CPhaseTiming.setCounter(CPCounterCASTFunctions, lowered.length);
		CPhaseTiming.stop(castBodyTimer);
		final runtimeRequirements:Array<CBodyRuntimeRequirement> = [];
		for (item in built) {
			for (requirement in item.runtimeRequirements) {
				runtimeRequirements.push(requirement);
			}
		}
		for (array in preparedArrays) {
			final feature = array.managedByCollector ? "gc" : "array";
			runtimeRequirements.push(new CBodyRuntimeRequirement(feature, "managed-type-representation",
				"ordinary Haxe Array<T> shared container representation", array.source, array.position));
		}
		for (iterator in retainedIterators) {
			runtimeRequirements.push(new CBodyRuntimeRequirement("iterator", "managed-type-representation",
				"standard Haxe Iterator<T> shared cursor representation", iterator.source, iterator.position));
			collectDeclarationTypeRuntimeRequirements(runtimeRequirements, iterator.element.irType, iterator.source, iterator.position,
				"standard Haxe Iterator element carrier");
		}
		for (map in preparedStringMaps) {
			runtimeRequirements.push(new CBodyRuntimeRequirement("string-map", "managed-type-representation",
				"ordinary Haxe Map<String, V> shared hash-table representation", map.source, map.position));
			collectDeclarationTypeRuntimeRequirements(runtimeRequirements, map.value.irType, map.source, map.position, "ordinary Haxe StringMap value carrier");
		}
		for (map in preparedIntMaps)
			runtimeRequirements.push(new CBodyRuntimeRequirement("int-map", "managed-type-representation",
				"ordinary Haxe Map<Int, Bool> shared membership-table representation", map.source, map.position));
		for (map in preparedTypedMaps) {
			runtimeRequirements.push(new CBodyRuntimeRequirement("gc", "managed-type-representation",
				("ordinary Haxe " + (map.featureId()) + " exact typed table object"), map.source, map.position));
			collectDeclarationTypeRuntimeRequirements(runtimeRequirements, map.key.irType, map.source, map.position,
				("ordinary Haxe " + (map.featureId()) + " key carrier"));
			collectDeclarationTypeRuntimeRequirements(runtimeRequirements, map.value.irType, map.source, map.position,
				("ordinary Haxe " + (map.featureId()) + " value carrier"));
		}
		for (value in preparedEnums)
			if (value.collectorNode())
				runtimeRequirements.push(new CBodyRuntimeRequirement("gc", "managed-type-representation",
					("recursive Haxe enum `" + value.haxePath + "` shared traced node"), value.source, null));
		for (value in preparedClasses) {
			if (!value.managedByCollector)
				continue;
			runtimeRequirements.push(new CBodyRuntimeRequirement("gc", "managed-type-representation",
				("escaping Haxe class `" + value.haxePath + "` stable identity"), value.source, null));
			runtimeRequirements.push(new CBodyRuntimeRequirement("gc", "class-object-header",
				("escaping Haxe class `" + value.haxePath + "` exact object layout"), value.source, null));
		}
		for (bytes in preparedBytes)
			runtimeRequirements.push(new CBodyRuntimeRequirement("bytes", "managed-type-representation",
				"ordinary haxe.io.Bytes shared fixed-length binary storage", bytes.source, bytes.position));
		collectDeclarationRuntimeRequirements(runtimeRequirements, preparedAggregates, preparedEnums, preparedClasses);
		for (module in validatedProgram.modules)
			for (fn in module.functions) {
				for (root in publishedManagedRoots(fn))
					runtimeRequirements.push(new CBodyRuntimeRequirement("gc", "root-frame", "compiler-emitted exact managed root frame", root.source, null));
			}
		runtimeRequirements.sort(compareRuntimeRequirements);
		CPhaseTiming.setCounter(CPCounterRuntimeRequirements, runtimeRequirements.length);
		return new CBodyLoweringResult(validatedProgram, lowered, loweredGlobals, loweredAggregates, loweredEnums, loweredClasses, loweredArrays,
			retainedIterators, preparedIntMaps, loweredStringMaps, loweredTypedMaps, preparedBytes, loweredOptionals, loweredDynamicPlan, loweredConstructors,
			loweredDispatch, loweredImports, helpers, helperSelection.buildFacts().concat(loweredImports.buildFacts), symbolTable, boundsAbortName,
			runtimeRequirements, managedProgram, completeHxcIRDump);
	}

	/**
	 * Keep iterator declarations only when final HxcIR retained iterator work.
	 *
	 * Typed Haxe exposes an `Iterator<T>` while the compiler examines every
	 * `for` loop. Structural span lowering replaces that cursor before final
	 * HxcIR, so its preparation record is type inventory rather than executable
	 * runtime use. A real iterator contributes at least one iterator operation,
	 * ownership transfer, or cleanup requirement from its lowered function.
	 */
	static function hasRuntimeFeature(functions:Array<BuiltBodyFunction>, featureId:String):Bool {
		for (fn in functions)
			for (requirement in fn.runtimeRequirements)
				if (requirement.featureId == featureId)
					return true;
		return false;
	}

	/**
	 * Retain runtime-backed carriers required by emitted type declarations.
	 *
	 * Function-body operations already contribute their own requirements. A
	 * reachable record, enum payload, or class field can still require a runtime
	 * header even when the selected entry point never constructs that value.
	 * Reading the prepared source types here and reconciling them independently
	 * against validated HxcIR prevents C header emission from outrunning the
	 * runtime artifact plan.
	 */
	static function collectDeclarationRuntimeRequirements(output:Array<CBodyRuntimeRequirement>, aggregates:Array<CPreparedBodyAggregate>,
			enums:Array<CPreparedBodyEnumInstance>, classes:Array<CPreparedBodyClass>):Void {
		for (aggregate in aggregates)
			for (field in aggregate.fields)
				collectDeclarationTypeRuntimeRequirements(output, field.type.irType, field.source, null, ("closed Haxe record field `" + field.name + "`"));
		for (value in enums)
			for (tagCase in value.cases)
				for (payload in tagCase.payload)
					collectDeclarationTypeRuntimeRequirements(output, payload.storageType(), payload.source, null,
						("Haxe enum `" + value.haxePath + "` payload `" + tagCase.name + "." + payload.name + "`"));
		for (value in classes)
			for (field in value.fields)
				collectDeclarationTypeRuntimeRequirements(output, field.type.irType, field.source, null,
					("Haxe class `" + value.haxePath + "` field `" + field.name + "`"));
	}

	/** Add the direct runtime carriers nested in one stored source type. */
	static function collectDeclarationTypeRuntimeRequirements(output:Array<CBodyRuntimeRequirement>, type:HxcIRTypeRef, source:HxcSourceSpan,
			position:Null<Position>, surface:String):Void {
		switch type {
			case IRTString:
				output.push(new CBodyRuntimeRequirement("string-literal", "type-carrier", surface, source, position, "runtime-representation"));
			case IRTManagedString:
				output.push(new CBodyRuntimeRequirement("string", "type-carrier", surface, source, position, "runtime-representation"));
			case IRTPointer(pointee, _) | IRTNullable(pointee, _) | IRTFixedArray(pointee, _, _) | IRTSpan(pointee, _):
				collectDeclarationTypeRuntimeRequirements(output, pointee, source, position, surface);
			case IRTFunction(parameters, result):
				for (parameter in parameters)
					collectDeclarationTypeRuntimeRequirements(output, parameter, source, position, surface);
				collectDeclarationTypeRuntimeRequirements(output, result, source, position, surface);
			case _:
		}
	}

	/**
		Describe every shared fact that may change an unchanged function's HxcIR.

		The function-free dump owns layouts, globals, imports, and dispatch. The
		callable index adds signatures and typed defaults because a caller can
		change when its callee changes even if the caller's own source text does
		not. Complete length-prefixed values are retained and compared; the cache
		does not trust a shortened digest as semantic evidence.
	**/
	function functionReplayProgramRevision(sharedProgram:HxcIRProgram, functionsById:Map<String, PreparedBodyFunction>,
			constructorSignaturesById:Map<String, PreparedConstructorSignature>, fieldReplacement:CBodyFieldReplacement):String {
		final haxeVersion = Context.definedValue("haxe");
		final lines = [
			("body-function-replay schema=" + CBodyFunctionReplayCache.SCHEMA_VERSION),
			("haxe=" + (replayPart(haxeVersion == null || haxeVersion == "" ? "unknown" : haxeVersion))),
			("profile=" + (replayPart(Std.string(context.profile)))),
			("build-mode=" + (replayPart(Std.string(context.buildMode)))),
			"shared-program",
			new HxcIRDumper().dumpBuilderProgram(sharedProgram),
			"replaced-fields=" + replayPart(fieldReplacement.revision()),
			"callables"
		];
		final functionIds = [for (id in functionsById.keys()) id];
		functionIds.sort(compareUtf8);
		for (id in functionIds) {
			final fn = functionsById.get(id);
			if (fn == null)
				throw new CBodyEmissionError('function replay revision lost callable `$id`');
			lines.push(preparedFunctionReplaySignature(fn));
		}
		final constructorIds = [for (id in constructorSignaturesById.keys()) id];
		constructorIds.sort(compareUtf8);
		lines.push("constructor-signatures");
		for (id in constructorIds) {
			final signature = constructorSignaturesById.get(id);
			if (signature == null)
				throw new CBodyEmissionError('function replay revision lost constructor `$id`');
			final arguments = signature.arguments.map(preparedParameterReplaySignature).join("");
			lines.push(("constructor="
				+ (replayPart(id))
				+ " class="
				+ (replayPart(signature.classValue.instanceId))
				+ " self="
				+ (replayPart(FunctionBuilder.typeKey(signature.selfMapping.irType)))
				+ " args="
				+ (replayPart(arguments))));
		}
		return lines.join("\n");
	}

	static function preparedFunctionReplaySignature(fn:PreparedBodyFunction):String {
		final role = switch fn.role {
			case PBRFunction: "function";
			case PBRConstructor(signature): ("constructor:" + signature.classValue.instanceId + ":" + signature.input.canFail);
			case PBRClassInitializer: "class-initializer";
			case PBRStaticFieldInitializer(globalId): 'static-field-initializer:$globalId';
		};
		final parameters = fn.parameters.map(preparedParameterReplaySignature).join("");
		final closure = if (fn.closureEnvironment == null) {
			"none";
		} else {
			final environment = fn.closureEnvironment;
			final captures = environment.captures.map(capture -> [
				replayPart(capture.sourceName),
				replayPart(FunctionBuilder.typeKey(capture.mapping.irType)),
				replayPart(capture.field.name)
			].join("")).join("");
			[
				replayPart(environment.aggregate.instanceId),
				replayPart(environment.contextParameterId),
				replayPart(captures)
			].join("");
		}
		return [
			"callable=",
			replayPart(fn.irId),
			replayPart(fn.modulePath),
			replayPart(fn.declarationPath),
			replayPart(fn.fieldName),
			replayPart(role),
			replayPart(fn.functionRequest.stableKey()),
			replayPart(fn.functionRequest.namingFingerprint()),
			replayPart(parameters),
			replayPart(fn.mutableAggregateIdentityIds.join(",")),
			replayPart(FunctionBuilder.typeKey(fn.returnMapping.irType)),
			replayPart(Std.string(fn.borrowedSpanReturn)),
			replayPart(closure)
		].join("");
	}

	static function preparedParameterReplaySignature(parameter:PreparedParameter):String {
		final defaultValue = parameter.defaultValue == null ? "none" : typedExpressionReplayText(parameter.defaultValue, parameter.ir.source.file);
		return [
			replayPart(parameter.ir.id),
			replayPart(FunctionBuilder.typeKey(parameter.mapping.irType)),
			replayPart(FunctionBuilder.typeKey(parameter.ir.type)),
			replayPart(Std.string(parameter.passing)),
			replayPart(parameter.ir.source.display()),
			replayPart(Std.string(parameter.borrowedReference)),
			replayPart(defaultValue)
		].join("");
	}

	static function typedExpressionReplayText(expression:TypedExpr, fallbackPath:String):String {
		final spans:Array<String> = [];
		function visit(value:TypedExpr):Void {
			spans.push(HaxeSourceSpan.fromPosition(value.pos, fallbackPath).display());
			TypedExprTools.iter(value, visit);
		}
		visit(expression);
		return replayPart(canonicalTypedExpressionText(expression)) + replayPart(spans.join("\n"));
	}

	/**
		Print a fully typed tree with stable function-local binding identities.

		Haxe's structural typed-expression printer includes each `TVar` compiler
		ID. Those numbers distinguish shadowed variables within one request, but
		the compiler server may allocate different numbers after retyping an
		unrelated module. The printer spells every declaration and reference as a
		`Var` or `Local` marker, so replacing each original ID with its first-seen
		function-local number preserves binding equality while removing that
		request-allocation noise. All expression kinds, resolved field owners, and
		types remain in the structural text.
	**/
	@:noCompletion
	public static function canonicalTypedExpressionText(expression:TypedExpr):String
		return TypedFunctionSourceProvenance.canonicalTypedExpressionText(expression);

	static inline function replayPart(value:String):String
		return ("" + value.length + ":" + value);

	function functionContributionSnapshot(aggregateRegistry:CBodyAggregateRegistry, dynamicRegistry:CBodyDynamicRegistry,
			enumConstructorAdapters:EnumConstructorAdapterRegistry, functionLiterals:FunctionLiteralRegistry):CBodyFunctionContributionSnapshot {
		return {
			program: aggregateRegistry.contributionInventory(),
			dynamicContributions: dynamicRegistry.contributionInventory(),
			enumConstructorAdapters: enumConstructorAdapters.preparedCount(),
			functionLiterals: functionLiterals.preparedFunctionCount(),
			staticFunctionAdapters: functionLiterals.preparedStaticAdapterCount(),
			symbolRequests: context.symbols.registeredRequestCount()
		};
	}

	static function functionBuildWork(result:BuiltBodyFunction, before:CBodyFunctionContributionSnapshot,
			after:CBodyFunctionContributionSnapshot):CProfileFunctionBuildWork {
		return {
			builtLocals: result.ir.locals.length,
			builtBlocks: result.ir.blocks.length,
			builtInstructions: functionInstructionCount(result.ir),
			builtCleanupRegions: result.ir.cleanupRegions.length,
			builtRuntimeRequirements: result.runtimeRequirements.length,
			builtLocalNameRequests: countValues(result.localRequests),
			builtSpanLengthNameRequests: countValues(result.spanLengthRequests),
			builtTemporaryNameRequests: countValues(result.temporaryRequests),
			builtTailArgumentNameRequests: tailArgumentRequestCount(result.tailArgumentRequests),
			builtLabelNameRequests: countValues(result.labelRequests),
			addedAggregates: contributionDelta("aggregates", before.program.aggregates, after.program.aggregates),
			addedEnums: contributionDelta("enums", before.program.enums, after.program.enums),
			addedClasses: contributionDelta("classes", before.program.classes, after.program.classes),
			addedInterfaces: contributionDelta("interfaces", before.program.interfaces, after.program.interfaces),
			addedArrays: contributionDelta("arrays", before.program.arrays, after.program.arrays),
			addedIntMaps: contributionDelta("IntMap representations", before.program.intMaps, after.program.intMaps),
			addedStringMaps: contributionDelta("StringMap representations", before.program.stringMaps, after.program.stringMaps),
			addedTypedMaps: contributionDelta("typed Map representations", before.program.typedMaps, after.program.typedMaps),
			addedBytes: contributionDelta("Bytes representations", before.program.bytes, after.program.bytes),
			addedOptionals: contributionDelta("optional representations", before.program.optionals, after.program.optionals),
			addedImportTypes: contributionDelta("import types", before.program.importTypes, after.program.importTypes),
			addedImportFunctions: contributionDelta("import functions", before.program.importFunctions, after.program.importFunctions),
			addedImportConstants: contributionDelta("import constants", before.program.importConstants, after.program.importConstants),
			addedImportOwners: contributionDelta("import owners", before.program.importOwners, after.program.importOwners),
			addedEnumConstructorAdapters: contributionDelta("enum constructor adapters", before.enumConstructorAdapters, after.enumConstructorAdapters),
			addedFunctionLiterals: contributionDelta("function literals", before.functionLiterals, after.functionLiterals),
			addedStaticFunctionAdapters: contributionDelta("static function adapters", before.staticFunctionAdapters, after.staticFunctionAdapters),
			addedSymbolRequests: contributionDelta("symbol requests", before.symbolRequests, after.symbolRequests)
		};
	}

	static function functionInstructionCount(fn:HxcIRFunction):Int {
		var count = 0;
		for (block in fn.blocks)
			count += block.instructions.length;
		return count;
	}

	static function tailArgumentRequestCount(requests:Map<String, Array<CSymbolRequest>>):Int {
		var count = 0;
		for (values in requests)
			count += values.length;
		return count;
	}

	static function countValues<T>(values:Map<String, T>):Int {
		var count = 0;
		for (_ in values)
			count++;
		return count;
	}

	static function contributionDelta(name:String, before:Int, after:Int):Int {
		if (after < before)
			throw new CBodyEmissionError('HxcIR function build unexpectedly removed $name from its shared program inventory');
		return after - before;
	}

	/**
		Reject a function build that changes the already-settled shared plan.

		A replayed function restores function-owned HxcIR, name requests, runtime
		requirements, and its generic-enum provenance ranges. Aggregate layouts,
		collection representations, C imports, and generated adapters belong to the
		program, so they must be discovered before cache lookup. Failing at this
		boundary turns an incomplete prepass into a compiler error instead of a
		plausible stale cache hit.
	**/
	static function requireSettledFunctionBuildContributions(before:CBodyFunctionContributionSnapshot, after:CBodyFunctionContributionSnapshot):Void {
		final changes = functionBuildContributionChanges(before, after);
		if (changes.length != 0)
			throw new CBodyEmissionError("HxcIR function construction changed the settled shared semantic plan: " + changes.join(", "));
	}

	static function functionBuildContributionChanges(before:CBodyFunctionContributionSnapshot, after:CBodyFunctionContributionSnapshot):Array<String> {
		final changes:Array<String> = [];
		function changed(name:String, earlier:Int, later:Int):Void {
			if (later != earlier)
				changes.push('$name:$earlier->$later');
		}
		changed("aggregates", before.program.aggregates, after.program.aggregates);
		changed("enums", before.program.enums, after.program.enums);
		changed("classes", before.program.classes, after.program.classes);
		changed("interfaces", before.program.interfaces, after.program.interfaces);
		changed("arrays", before.program.arrays, after.program.arrays);
		changed("Iterator representations", before.program.iterators, after.program.iterators);
		changed("IntMap representations", before.program.intMaps, after.program.intMaps);
		changed("StringMap representations", before.program.stringMaps, after.program.stringMaps);
		changed("typed Map representations", before.program.typedMaps, after.program.typedMaps);
		changed("Bytes representations", before.program.bytes, after.program.bytes);
		changed("optional representations", before.program.optionals, after.program.optionals);
		changed("import types", before.program.importTypes, after.program.importTypes);
		changed("import functions", before.program.importFunctions, after.program.importFunctions);
		changed("import constants", before.program.importConstants, after.program.importConstants);
		changed("import owners", before.program.importOwners, after.program.importOwners);
		changed("Dynamic types", before.dynamicContributions.types, after.dynamicContributions.types);
		changed("Dynamic members", before.dynamicContributions.members, after.dynamicContributions.members);
		changed("Dynamic call shapes", before.dynamicContributions.callShapes, after.dynamicContributions.callShapes);
		changed("Dynamic operations", before.dynamicContributions.operations, after.dynamicContributions.operations);
		if (before.dynamicContributions.operationKeys != after.dynamicContributions.operationKeys) {
			final earlier = [for (key in before.dynamicContributions.operationKeys.split("\n")) key => true];
			final added = after.dynamicContributions.operationKeys.split("\n").filter(key -> key != "" && !earlier.exists(key));
			if (added.length != 0)
				changes.push(("late Dynamic operation keys: " + (added.join(", "))));
		}
		changed("enum constructor adapters", before.enumConstructorAdapters, after.enumConstructorAdapters);
		changed("function literals", before.functionLiterals, after.functionLiterals);
		changed("static function adapters", before.staticFunctionAdapters, after.staticFunctionAdapters);
		// Name requests owned by the function are expected to grow here and are
		// replayed explicitly, so they are intentionally excluded.
		return changes;
	}

	/**
		Count semantic entities once, immediately after HxcIR construction.

		These counters describe scale; they do not cache analysis facts or walk
		instruction children. Recording them here keeps the profiling pass bounded
		to the arrays that define the program's structural ownership.
	**/
	static function recordProgramCounters(program:HxcIRProgram):Void {
		var typeCount = 0;
		var typeInstanceCount = 0;
		var globalCount = 0;
		var functionCount = 0;
		var blockCount = 0;
		var instructionCount = 0;
		var managedRootCount = 0;
		for (module in program.modules) {
			typeCount += module.types.length;
			typeInstanceCount += module.typeInstances.length;
			globalCount += module.globals.length;
			functionCount += module.functions.length;
			for (fn in module.functions) {
				blockCount += fn.blocks.length;
				managedRootCount += fn.managedRoots == null ? 0 : fn.managedRoots.length;
				for (block in fn.blocks)
					instructionCount += block.instructions.length;
			}
		}
		CPhaseTiming.setCounter(CPCounterHxcIRModules, program.modules.length);
		CPhaseTiming.setCounter(CPCounterHxcIRTypes, typeCount);
		CPhaseTiming.setCounter(CPCounterHxcIRTypeInstances, typeInstanceCount);
		CPhaseTiming.setCounter(CPCounterHxcIRGlobals, globalCount);
		CPhaseTiming.setCounter(CPCounterHxcIRFunctions, functionCount);
		CPhaseTiming.setCounter(CPCounterHxcIRBlocks, blockCount);
		CPhaseTiming.setCounter(CPCounterHxcIRInstructions, instructionCount);
		CPhaseTiming.setCounter(CPCounterHxcIRManagedRoots, managedRootCount);
	}

	function registerManagedProgramNames(program:ValidatedHxcIRProgram, preparedById:Map<String, PreparedBodyFunction>):Null<CManagedProgramRequests> {
		var required = false;
		for (module in program.modules)
			for (fn in module.functions)
				if (fn.managedRoots != null && fn.managedRoots.length > 0)
					required = true;
		if (!required)
			return null;
		final collector = new CSymbolRequest(CSKRuntimePrivate, ["compiler", "gc", "collector"], CNSOrdinary("translation-unit"), CSVInternal, null, [], [],
			0, ["program", "gc"]);
		final thread = new CSymbolRequest(CSKRuntimePrivate, ["compiler", "gc", "thread"], CNSOrdinary("translation-unit"), CSVInternal, null, [], [], 1,
			["program", "gc", "thread"]);
		context.symbols.register(collector);
		context.symbols.register(thread);
		final rootArrays:Map<String, CSymbolRequest> = [];
		final rootFrames:Map<String, CSymbolRequest> = [];
		final rootExceptionCleanups:Map<String, CSymbolRequest> = [];
		for (module in program.modules)
			for (fn in module.functions) {
				// A function without a physical frame (see HxcIRManagedRootFrame)
				// emits no root array or frame, so it registers no names for them
				// and the symbol report lists only names that appear in C.
				if (!requiresManagedRootFrame(fn))
					continue;
				final prepared = preparedById.get(fn.id);
				if (prepared == null)
					throw new CBodyEmissionError(("managed-root function `" + fn.id + "` lost its prepared symbol owner"));
				final roots = new CSymbolRequest(CSKRuntimePrivate, ["compiler", "gc", fn.id, "roots"], CNSOrdinary(prepared.functionRequest.stableKey()),
					CSVInternal, null, [], [], 0, ["gc", "roots"]);
				final frame = new CSymbolRequest(CSKRuntimePrivate, ["compiler", "gc", fn.id, "frame"], CNSOrdinary(prepared.functionRequest.stableKey()),
					CSVInternal, null, [], [], 1, ["gc", "frame"]);
				context.symbols.register(roots);
				context.symbols.register(frame);
				rootArrays.set(fn.id, roots);
				rootFrames.set(fn.id, frame);
				if (fn.exceptionStrategy == IRESContainedRuntime) {
					final cleanup = new CSymbolRequest(CSKRuntimePrivate, ["compiler", "gc", fn.id, "exception-cleanup"],
						CNSOrdinary(prepared.functionRequest.stableKey()), CSVInternal, null, [], [], 2, ["gc", "roots", "exception"]);
					context.symbols.register(cleanup);
					rootExceptionCleanups.set(fn.id, cleanup);
				}
			}
		return {
			collector: collector,
			thread: thread,
			rootArrays: rootArrays,
			rootFrames: rootFrames,
			rootExceptionCleanups: rootExceptionCleanups
		};
	}

	function finalizeManagedProgramNames(requests:Null<CManagedProgramRequests>):Null<CManagedProgramNames> {
		if (requests == null)
			return null;
		final roots:Map<String, CIdentifier> = [];
		final frames:Map<String, CIdentifier> = [];
		final exceptionCleanups:Map<String, CIdentifier> = [];
		for (id => request in requests.rootArrays)
			roots.set(id, context.symbols.identifierFor(request));
		for (id => request in requests.rootFrames)
			frames.set(id, context.symbols.identifierFor(request));
		for (id => request in requests.rootExceptionCleanups)
			exceptionCleanups.set(id, context.symbols.identifierFor(request));
		return new CManagedProgramNames(context.symbols.identifierFor(requests.collector), context.symbols.identifierFor(requests.thread), roots, frames,
			exceptionCleanups);
	}

	function registerBoundsAbort(program:ValidatedHxcIRProgram):Null<CSymbolRequest> {
		final visitor = new CAbortRequirementVisitor();
		walkHxcIR(program, visitor);
		if (!visitor.required)
			return null;
		final request = new CSymbolRequest(CSKMethod, ["c-standard-library", "abort"], CNSOrdinary("translation-unit"), CSVExternal, "abort");
		context.symbols.register(request);
		return request;
	}

	static function buildProgram(functions:Array<BuiltBodyFunction>, globals:Array<PreparedBodyGlobal>, aggregates:Array<CPreparedBodyAggregate>,
			enums:Array<CPreparedBodyEnumInstance>, classes:Array<CPreparedBodyClass>, interfaces:Array<CPreparedBodyInterface>,
			arrays:Array<CPreparedBodyArray>, iterators:Array<CPreparedBodyIterator>, intMaps:Array<CPreparedBodyIntMap>,
			stringMaps:Array<CPreparedBodyStringMap>, typedMaps:Array<CPreparedBodyTypedMap>, bytes:Array<CPreparedBodyBytes>,
			imports:Array<CPreparedImportType>, dispatch:CPreparedBodyDispatch, dynamicPlan:HxcIRDynamicPlan):HxcIRProgram {
		final byModule:Map<String, Array<BuiltBodyFunction>> = [];
		for (fn in functions) {
			var moduleFunctions = byModule.get(fn.prepared.modulePath);
			if (moduleFunctions == null) {
				moduleFunctions = [];
				byModule.set(fn.prepared.modulePath, moduleFunctions);
			}
			moduleFunctions.push(fn);
		}
		final globalsByModule:Map<String, Array<PreparedBodyGlobal>> = [];
		for (global in globals) {
			var moduleGlobals = globalsByModule.get(global.modulePath);
			if (moduleGlobals == null) {
				moduleGlobals = [];
				globalsByModule.set(global.modulePath, moduleGlobals);
			}
			moduleGlobals.push(global);
		}
		final aggregatesByModule:Map<String, Array<CPreparedBodyAggregate>> = [];
		for (aggregate in aggregates) {
			var moduleAggregates = aggregatesByModule.get(aggregate.ownerModule);
			if (moduleAggregates == null) {
				moduleAggregates = [];
				aggregatesByModule.set(aggregate.ownerModule, moduleAggregates);
			}
			moduleAggregates.push(aggregate);
		}
		final enumsByModule:Map<String, Array<CPreparedBodyEnumInstance>> = [];
		for (value in enums) {
			var moduleEnums = enumsByModule.get(value.ownerModule);
			if (moduleEnums == null) {
				moduleEnums = [];
				enumsByModule.set(value.ownerModule, moduleEnums);
			}
			moduleEnums.push(value);
		}
		final classesByModule:Map<String, Array<CPreparedBodyClass>> = [];
		for (value in classes) {
			var moduleClasses = classesByModule.get(value.ownerModule);
			if (moduleClasses == null) {
				moduleClasses = [];
				classesByModule.set(value.ownerModule, moduleClasses);
			}
			moduleClasses.push(value);
		}
		final interfacesByModule:Map<String, Array<CPreparedBodyInterface>> = [];
		for (value in interfaces) {
			var moduleInterfaces = interfacesByModule.get(value.ownerModule);
			if (moduleInterfaces == null) {
				moduleInterfaces = [];
				interfacesByModule.set(value.ownerModule, moduleInterfaces);
			}
			moduleInterfaces.push(value);
		}
		final arraysByModule:Map<String, Array<CPreparedBodyArray>> = [];
		for (value in arrays) {
			var moduleArrays = arraysByModule.get(value.ownerModule);
			if (moduleArrays == null) {
				moduleArrays = [];
				arraysByModule.set(value.ownerModule, moduleArrays);
			}
			moduleArrays.push(value);
		}
		final iteratorsByModule:Map<String, Array<CPreparedBodyIterator>> = [];
		for (value in iterators) {
			var moduleIterators = iteratorsByModule.get(value.ownerModule);
			if (moduleIterators == null) {
				moduleIterators = [];
				iteratorsByModule.set(value.ownerModule, moduleIterators);
			}
			moduleIterators.push(value);
		}
		final stringMapsByModule:Map<String, Array<CPreparedBodyStringMap>> = [];
		for (value in stringMaps) {
			var moduleMaps = stringMapsByModule.get(value.ownerModule);
			if (moduleMaps == null) {
				moduleMaps = [];
				stringMapsByModule.set(value.ownerModule, moduleMaps);
			}
			moduleMaps.push(value);
		}
		final intMapsByModule:Map<String, Array<CPreparedBodyIntMap>> = [];
		for (value in intMaps) {
			var moduleMaps = intMapsByModule.get(value.ownerModule);
			if (moduleMaps == null) {
				moduleMaps = [];
				intMapsByModule.set(value.ownerModule, moduleMaps);
			}
			moduleMaps.push(value);
		}
		final typedMapsByModule:Map<String, Array<CPreparedBodyTypedMap>> = [];
		for (value in typedMaps) {
			var moduleMaps = typedMapsByModule.get(value.ownerModule);
			if (moduleMaps == null) {
				moduleMaps = [];
				typedMapsByModule.set(value.ownerModule, moduleMaps);
			}
			moduleMaps.push(value);
		}
		final bytesByModule:Map<String, Array<CPreparedBodyBytes>> = [];
		for (value in bytes) {
			var moduleBytes = bytesByModule.get(value.ownerModule);
			if (moduleBytes == null) {
				moduleBytes = [];
				bytesByModule.set(value.ownerModule, moduleBytes);
			}
			moduleBytes.push(value);
		}
		final importsByModule:Map<String, Array<CPreparedImportType>> = [];
		for (value in imports) {
			var moduleImports = importsByModule.get(value.ownerModule);
			if (moduleImports == null) {
				moduleImports = [];
				importsByModule.set(value.ownerModule, moduleImports);
			}
			moduleImports.push(value);
		}
		final moduleIdSet:Map<String, Bool> = [];
		for (moduleId in byModule.keys()) {
			moduleIdSet.set(moduleId, true);
		}
		for (moduleId in globalsByModule.keys()) {
			moduleIdSet.set(moduleId, true);
		}
		for (moduleId in aggregatesByModule.keys()) {
			moduleIdSet.set(moduleId, true);
		}
		for (moduleId in enumsByModule.keys()) {
			moduleIdSet.set(moduleId, true);
		}
		for (moduleId in classesByModule.keys()) {
			moduleIdSet.set(moduleId, true);
		}
		for (moduleId in interfacesByModule.keys()) {
			moduleIdSet.set(moduleId, true);
		}
		for (moduleId in arraysByModule.keys()) {
			moduleIdSet.set(moduleId, true);
		}
		for (moduleId in iteratorsByModule.keys())
			moduleIdSet.set(moduleId, true);
		for (moduleId in stringMapsByModule.keys())
			moduleIdSet.set(moduleId, true);
		for (moduleId in intMapsByModule.keys())
			moduleIdSet.set(moduleId, true);
		for (moduleId in typedMapsByModule.keys())
			moduleIdSet.set(moduleId, true);
		for (moduleId in bytesByModule.keys())
			moduleIdSet.set(moduleId, true);
		for (moduleId in importsByModule.keys()) {
			moduleIdSet.set(moduleId, true);
		}
		final moduleIds = [for (moduleId in moduleIdSet.keys()) moduleId];
		moduleIds.sort(compareUtf8);
		final modules:Array<HxcIRModule> = [];
		for (moduleId in moduleIds) {
			final entries = byModule.get(moduleId);
			final moduleFunctions = entries == null ? [] : entries;
			moduleFunctions.sort((left, right) -> compareUtf8(left.ir.id, right.ir.id));
			final globalEntries = globalsByModule.get(moduleId);
			final moduleGlobals = globalEntries == null ? [] : globalEntries;
			moduleGlobals.sort((left, right) -> compareUtf8(left.ir.id, right.ir.id));
			final aggregateEntries = aggregatesByModule.get(moduleId);
			final moduleAggregates = aggregateEntries == null ? [] : aggregateEntries;
			moduleAggregates.sort((left, right) -> compareUtf8(left.declarationId, right.declarationId));
			final enumEntries = enumsByModule.get(moduleId);
			final moduleEnums = enumEntries == null ? [] : enumEntries;
			moduleEnums.sort((left, right) -> compareUtf8(left.declarationId, right.declarationId));
			final classEntries = classesByModule.get(moduleId);
			final moduleClasses = classEntries == null ? [] : classEntries;
			moduleClasses.sort((left, right) -> compareUtf8(left.declarationId, right.declarationId));
			final interfaceEntries = interfacesByModule.get(moduleId);
			final moduleInterfaces = interfaceEntries == null ? [] : interfaceEntries;
			moduleInterfaces.sort((left, right) -> compareUtf8(left.declarationId, right.declarationId));
			final arrayEntries = arraysByModule.get(moduleId);
			final moduleArrays = arrayEntries == null ? [] : arrayEntries;
			moduleArrays.sort((left, right) -> compareUtf8(left.declarationId, right.declarationId));
			final iteratorEntries = iteratorsByModule.get(moduleId);
			final moduleIterators = iteratorEntries == null ? [] : iteratorEntries;
			moduleIterators.sort((left, right) -> compareUtf8(left.declarationId, right.declarationId));
			final stringMapEntries = stringMapsByModule.get(moduleId);
			final moduleStringMaps = stringMapEntries == null ? [] : stringMapEntries;
			moduleStringMaps.sort((left, right) -> compareUtf8(left.declarationId, right.declarationId));
			final intMapEntries = intMapsByModule.get(moduleId);
			final moduleIntMaps = intMapEntries == null ? [] : intMapEntries;
			moduleIntMaps.sort((left, right) -> compareUtf8(left.declarationId, right.declarationId));
			final typedMapEntries = typedMapsByModule.get(moduleId);
			final moduleTypedMaps = typedMapEntries == null ? [] : typedMapEntries;
			moduleTypedMaps.sort((left, right) -> compareUtf8(left.declarationId, right.declarationId));
			final bytesEntries = bytesByModule.get(moduleId);
			final moduleBytes = bytesEntries == null ? [] : bytesEntries;
			final importEntries = importsByModule.get(moduleId);
			final moduleImports = importEntries == null ? [] : importEntries;
			moduleImports.sort((left, right) -> compareUtf8(left.declarationId, right.declarationId));
			final spans = moduleFunctions.map(entry -> entry.ir.source)
				.concat(moduleGlobals.map(global -> global.ir.source))
				.concat(moduleAggregates.map(aggregate -> aggregate.source))
				.concat(moduleEnums.map(value -> value.source))
				.concat(moduleClasses.map(value -> value.source))
				.concat(moduleInterfaces.map(value -> value.source))
				.concat(moduleArrays.map(value -> value.source))
				.concat(moduleIterators.map(value -> value.source))
				.concat(moduleIntMaps.map(value -> value.source))
				.concat(moduleStringMaps.map(value -> value.source))
				.concat(moduleTypedMaps.map(value -> value.source))
				.concat(moduleBytes.map(value -> value.source))
				.concat(moduleImports.map(value -> value.source));
			if (spans.length == 0) {
				throw new CBodyEmissionError('body lowering lost module `$moduleId` while building HxcIR');
			}
			modules.push({
				id: moduleId,
				types: moduleAggregates.map(aggregate -> aggregate.declaration())
					.concat(moduleEnums.map(value -> value.declaration()))
					.concat(moduleClasses.map(value -> value.declaration()))
					.concat(moduleInterfaces.map(value -> value.declaration()))
					.concat(moduleArrays.map(value -> value.declaration()))
					.concat(moduleIterators.map(value -> value.declaration()))
					.concat(moduleIntMaps.map(value -> value.declaration()))
					.concat(moduleStringMaps.map(value -> value.declaration()))
					.concat(moduleTypedMaps.map(value -> value.declaration()))
					.concat(moduleBytes.map(value -> value.declaration()))
					.concat(moduleImports.map(value -> value.declaration())),
				typeInstances: moduleAggregates.map(aggregate -> aggregate.instance())
					.concat(moduleEnums.map(value -> value.instance()))
					.concat([for (value in moduleEnums) if (value.collectorNode()) value.nodeInstance()])
					.concat(moduleClasses.map(value -> value.instance()))
					.concat(moduleInterfaces.map(value -> value.instance()))
					.concat(moduleArrays.map(value -> value.instance()))
					.concat(moduleIterators.map(value -> value.instance()))
					.concat(moduleIntMaps.map(value -> value.instance()))
					.concat(moduleStringMaps.map(value -> value.instance()))
					.concat(moduleTypedMaps.map(value -> value.instance()))
					.concat(moduleBytes.map(value -> value.instance()))
					.concat(moduleImports.map(value -> value.instance())),
				globals: moduleGlobals.map(global -> global.ir),
				functions: moduleFunctions.map(entry -> entry.ir),
				source: enclosingSpan(spans)
			});
		}
		return {
			schemaVersion: HxcIRValidator.SCHEMA_VERSION,
			dynamicPlan: dynamicPlan,
			dispatch: dispatch.ir(),
			modules: modules
		};
	}

	static function enclosingSpan(spans:Array<HxcSourceSpan>):HxcSourceSpan {
		if (spans.length == 0) {
			throw new CBodyEmissionError("cannot construct a module span from no function spans");
		}
		final file = spans[0].file;
		var startLine = spans[0].startLine;
		var startColumn = spans[0].startColumn;
		var endLine = spans[0].endLine;
		var endColumn = spans[0].endColumn;
		for (span in spans) {
			if (span.file != file) {
				throw new CBodyEmissionError(("logical HxcIR module crosses source files `" + file + "` and `" + span.file + "`"));
			}
			if (span.startLine < startLine || span.startLine == startLine && span.startColumn < startColumn) {
				startLine = span.startLine;
				startColumn = span.startColumn;
			}
			if (span.endLine > endLine || span.endLine == endLine && span.endColumn > endColumn) {
				endLine = span.endLine;
				endColumn = span.endColumn;
			}
		}
		return new HxcSourceSpan(file, startLine, startColumn, endLine, endColumn);
	}

	static function compareInputs(left:CBodyFunctionInput, right:CBodyFunctionInput):Int {
		final identity = compareUtf8(functionInputId(left), functionInputId(right));
		return identity != 0 ? identity : left.sourceOrder - right.sourceOrder;
	}

	static function compareInitializerInputs(left:CBodyInitializerInput, right:CBodyInitializerInput):Int {
		final identity = compareUtf8(left.id, right.id);
		return identity != 0 ? identity : left.sourceOrder - right.sourceOrder;
	}

	static function compareRuntimeRequirements(left:CBodyRuntimeRequirement, right:CBodyRuntimeRequirement):Int
		return compareUtf8(left.sortKey, right.sortKey);

	public static function functionId(declarationPath:String, fieldName:String):String
		return 'function.$declarationPath.$fieldName';

	public static function methodId(declarationPath:String, fieldName:String):String
		return 'method.$declarationPath.$fieldName';

	public static function functionInputId(input:CBodyFunctionInput):String
		return input.specialization != null ? input.specialization.instanceId : input.instanceOwner != null ? methodId(input.declarationPath,
			input.fieldName) : functionId(input.declarationPath, input.fieldName);

	public static function functionInputDisplayName(input:CBodyFunctionInput):String
		return input.specialization == null ? input.fieldName : input.specialization.displayName;

	public static function applyFunctionType(input:CBodyFunctionInput, type:Type):Type
		return input.specialization == null ? type : input.specialization.apply(type);

	public static function globalId(declarationPath:String, fieldName:String):String
		return 'global.$declarationPath.$fieldName';

	/**
		Order compiler identities by their UTF-8 bytes without allocating during
		every comparison.

		Deterministic lowering sorts functions, constructors, modules, and emitted
		declarations with this helper. The Haxe Eval host already stores strings as
		UTF-8 and compares those bytes lexicographically, so its native comparison
		has the exact ordering this compiler requires. Using it avoids constructing
		two temporary `Bytes` wrappers for every comparison. Other Haxe hosts keep
		the explicit byte walk so this optimization cannot silently change the
		portable ordering contract.
	**/
	public static function compareUtf8(left:String, right:String):Int {
		return reflaxe.c.CUtf8Order.compare(left, right);
	}

	/**
		Decide once whether this program needs the owner-capable String plan.

		A literal-only program keeps the smaller allocation-free lifecycle: its
		String views point at compiler-owned bytes and need no cleanup. The first
		reachable scalar constructor or String concatenation changes the whole
		program's private String carrier policy because a runtime-created value can
		later cross an ordinary function, record, enum, optional, or Array boundary.
		Choosing the policy before type preparation keeps those independently built
		consumers consistent.
	**/
	static function programCreatesStrings(inputFunctions:Array<CBodyFunctionInput>, inputGlobals:Null<Array<CBodyGlobalInput>>,
			inputInitializers:Null<Array<CBodyInitializerInput>>, inputConstructors:Null<Array<CBodyConstructorInput>>, profile:CProfile):Bool {
		for (input in inputFunctions)
			if (expressionCreatesString(input.expression, profile))
				return true;
		if (inputGlobals != null)
			for (input in inputGlobals)
				if (input.expression != null && expressionCreatesString(input.expression, profile))
					return true;
		if (inputInitializers != null)
			for (input in inputInitializers)
				if (expressionCreatesString(input.expression, profile))
					return true;
		if (inputConstructors != null)
			for (input in inputConstructors)
				if (expressionCreatesString(input.expression, profile))
					return true;
		return false;
	}

	/** Find an ownership-creating String operation in one typed expression tree. */
	static function expressionCreatesString(root:TypedExpr, profile:CProfile):Bool {
		var found = false;
		function visit(expression:TypedExpr):Void {
			if (found)
				return;
			final creates = switch expression.expr {
				case TCall(callee, arguments):
					isStringFromCharCode(callee)
					|| isStringToLowerCaseCall(callee)
					|| isArrayJoinCall(callee)
					|| isBytesStringCall(callee)
					|| isStringBufferToStringCall(callee)
					|| isMapOwnedStringCall(callee)
					|| (arguments.length == 1
						&& isStringFormattingCall(callee)
						&& stdStringArgumentCreatesOwnedString(arguments[0].t, profile));
				case TBinop(OpAdd, _, _) | TBinop(OpAssignOp(OpAdd), _, _):
					CBodyAggregateRegistry.staticStringIdentity(expression.t) != null;
				case _: false;
			};
			if (creates) {
				found = true;
				return;
			}
			TypedExprTools.iter(expression, visit);
		}
		visit(root);
		return found;
	}

	/** Identify typed formatting inputs whose resulting text needs ownership. */
	static function stdStringArgumentCreatesOwnedString(type:Type, profile:CProfile):Bool {
		final primitiveCreates = switch CPrimitiveTypeMapper.map(type, profile) {
			case CTPrimitive(mapping): mapping.nullability == CPNonNullable && switch mapping.sourceType {
					case CPHaxeInt | CPHaxeFloat | CPCExactInteger(64, false): true;
					case _: false;
				};
			case _: false;
		};
		return primitiveCreates || isEnumStringPlanningType(type);
	}

	/** Recognize an exact enum or an enum-constrained generic during early planning. */
	@:noCompletion
	public static function isEnumStringPlanningType(type:Type):Bool
		return switch TypeTools.follow(type) {
			case TEnum(_, _): true;
			case TAbstract(reference, _): final value = reference.get(); value.pack.length == 0 && value.name == "EnumValue";
			case TInst(reference, _): switch reference.get().kind {
					case KTypeParameter(constraints): Lambda.exists(constraints, isEnumStringPlanningType);
					case _: false;
				};
			case _: false;
		};

	/** Recognize map calls that publish owned String values or String fields. */
	static function isMapOwnedStringCall(expression:TypedExpr):Bool {
		return switch expression.expr {
			case TField(_, FInstance(reference, _, field)): final owner = reference.get(); final method = field.get()
					.name; owner.pack.join(".") == "haxe.ds" && ((owner.name == "IntMap" && method == "toString")
					|| ((owner.name == "ObjectMap" || owner.name == "EnumValueMap") && method == "toString")
					|| (owner.name == "StringMap" && (method == "toString" || method == "keys" || method == "keyValueIterator")));
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _):
				isMapOwnedStringCall(inner);
			case _: false;
		};
	}

	/** Recognize the pinned core `Array.join` instance method. */
	static function isArrayJoinCall(expression:TypedExpr):Bool {
		return switch expression.expr {
			case TField(_, FInstance(reference, _, field)): final owner = reference.get(); owner.pack.length == 0 && owner.name == "Array" && field.get()
					.name == "join";
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _):
				isArrayJoinCall(inner);
			case _:
				false;
		};
	}

	/**
	 * Recognize the pinned core `StringBuf.toString` instance method.
	 *
	 * The result can outlive the mutable buffer and cross records, enums,
	 * optionals, or ordinary calls. Marking that result as managed before type
	 * preparation keeps every later carrier on the same owned String ABI.
	 */
	static function isStringBufferToStringCall(expression:TypedExpr):Bool {
		return switch expression.expr {
			case TField(_, FInstance(reference, _, field)): final owner = reference.get(); owner.pack.length == 0 && owner.name == "StringBuf" && field.get()
					.name == "toString";
			case TField(_, FClosure(reference, field)) if (reference != null): final owner = reference.c.get(); owner.pack.length == 0 && owner.name == "StringBuf" && field.get()
					.name == "toString";
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _):
				isStringBufferToStringCall(inner);
			case _:
				false;
		};
	}

	/**
	 * Recognize the pinned `haxe.io.Bytes` operations that create Strings.
	 *
	 * Both methods validate and copy mutable byte storage into a fresh immutable
	 * String owner. Discovering that ownership before function signatures are
	 * prepared ensures a helper returning the result uses the managed String ABI
	 * at both the producer and every caller.
	 */
	static function isBytesStringCall(expression:TypedExpr):Bool {
		return switch expression.expr {
			case TField(_, FInstance(reference, _, field)):
				final owner = reference.get();
				final name = field.get().name;
				owner.pack.length == 2
				&& owner.pack[0] == "haxe"
				&& owner.pack[1] == "io"
				&& owner.name == "Bytes"
				&& (name == "getString" || name == "toString" || name == "toHex");
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _):
				isBytesStringCall(inner);
			case _:
				false;
		};
	}

	/** Recognize the pinned standard library's exact static scalar constructor. */
	public static function isStringFromCharCode(expression:TypedExpr):Bool {
		return switch expression.expr {
			case TField(_, FStatic(reference, field)): final owner = reference.get(); owner.pack.length == 0 && owner.name == "String" && field.get()
					.name == "fromCharCode";
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _):
				isStringFromCharCode(inner);
			case _:
				false;
		};
	}

	/** Recognize the pinned core instance method that publishes a fresh String. **/
	static function isStringToLowerCaseCall(expression:TypedExpr):Bool {
		return switch expression.expr {
			case TField(_, FInstance(reference, _, field)): final owner = reference.get(); owner.pack.length == 0 && owner.name == "String" && field.get()
					.name == "toLowerCase";
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _):
				isStringToLowerCaseCall(inner);
			case _:
				false;
		};
	}

	/** Recognize standard calls that format a concrete value as text. */
	static function isStringFormattingCall(expression:TypedExpr):Bool {
		return switch expression.expr {
			case TField(_, FStatic(reference, field)): final owner = reference.get(); final method = field.get()
					.name; owner.pack.length == 0 && ((owner.name == "Std" && method == "string")
					|| (owner.name == "Sys" && method == "println"));
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _):
				isStringFormattingCall(inner);
			case _:
				false;
		};
	}
}

private typedef BuiltBodyFunction = {
	final prepared:PreparedBodyFunction;
	final ir:HxcIRFunction;
	final localRequests:Map<String, CSymbolRequest>;
	final spanLengthRequests:Map<String, CSymbolRequest>;
	final temporaryRequests:Map<String, CSymbolRequest>;
	final tailArgumentRequests:Map<String, Array<CSymbolRequest>>;
	final labelRequests:Map<String, CSymbolRequest>;
	final runtimeRequirements:Array<CBodyRuntimeRequirement>;
}

private typedef BuiltBodyFunctionReplayResolution = {
	final result:BuiltBodyFunction;
	final reused:Bool;
}

/**
	A before-or-after count of shared facts visible to one function build.

	Only the opt-in profiler creates this shallow value. Comparing two snapshots
	reveals dependencies that a future cache must replay without retaining any
	typed Haxe expression, HxcIR node, or mutable registry.
**/
private typedef CBodyFunctionContributionSnapshot = {
	final program:CBodyProgramContributionInventory;
	final dynamicContributions:CBodyDynamicContributionInventory;
	final enumConstructorAdapters:Int;
	final functionLiterals:Int;
	final staticFunctionAdapters:Int;
	final symbolRequests:Int;
}

private typedef BodyConstructedObject = {
	final backingLocalId:String;
	final partialActionId:String;
	final initializedActionId:String;
	final fieldCleanupActionIds:Array<String>;
	final source:HxcSourceSpan;
}

private enum BodyCollectionKind {
	BCKFixedArray(witnessId:String);
	BCKSpan(mutable:Bool);
}

private enum BodyFixedArrayInitializer {
	BFAIValues(values:Array<String>);
	BFAIZero;
}

private typedef BodyCollectionType = {
	final kind:BodyCollectionKind;
	final element:CPrimitiveTypeMapping;
}

private typedef BodyCollectionBinding = {
	final localId:String;
	final kind:BodyCollectionKind;
	final element:CPrimitiveTypeMapping;
	final length:Null<Int>;
}

/** One checked index base, whether it is a local collection or an owned field. */
private typedef BodyIndexedCollection = {
	final place:HxcIRPlace;
	final kind:BodyCollectionKind;
	final element:CPrimitiveTypeMapping;
	final length:Null<Int>;
}

/** One addressable fixed array borrowed only while the current function runs. */
private typedef BodyFixedArrayBorrowSource = {
	final place:HxcIRPlace;
	final element:CPrimitiveTypeMapping;
	final length:Int;
	final witnessId:String;
}

/**
	Names the compiler-generated iterator protocol that direct span lowering erases.

	This immutable record lets shared-type discovery and body construction use the
	same syntax match without requiring discovery to create local storage bindings.
**/
private typedef SpanLoopSyntax = {
	final iteratorCompilerId:Int;
	final spanVariable:TVar;
	final loopVariable:TVar;
	final loopVariablePosition:Position;
	final body:Array<TypedExpr>;
	final sourceExpression:TypedExpr;
}

private typedef SpanLoopPattern = {
	final iteratorCompilerId:Int;
	final loopVariable:TVar;
	final span:BodyCollectionBinding;
	final length:Int;
	final body:Array<TypedExpr>;
	final sourceExpression:TypedExpr;
}

/** What an assignment needs to know about one reference-counted runtime object. */
private typedef CBodySharedReference = {
	/** Runtime feature that owns the retain and release functions, such as `int-map`. */
	final feature:String;

	/** Haxe type name for diagnostics and runtime reasons. */
	final typeName:String;

	/** Values that already carry a reference, so storing one needs no retain. */
	final freshValueIds:Map<String, Bool>;

	/** Locals that own a reference, by compiler id, with the cleanup that releases it. */
	final cleanupIds:Map<Int, String>;
}

private typedef LoweredValue = {
	final id:String;
	final type:HxcIRTypeRef;
	final mapping:CBodyValueType;
	final ?dynamicTypeId:String;
}

/**
 * One enum switch subject plus the cleanup stack depth that precedes it.
 *
 * A direct call can return a fresh managed enum without a Haxe local to own it.
 * The lowering gives that result a short-lived owner, keeps the owner active
 * while tag tests and payload reads run, then releases every temporary created
 * by the subject before control continues after the match.
 */
private typedef CBodyScopedEnumSubject = {
	final value:LoweredValue;
	final cleanupDepth:Int;
}

/** One left-to-right value, optionally saved across later expression flow. */
private typedef StagedFlowValue = {
	final value:LoweredValue;
	final localId:Null<String>;
	final position:Position;
}

/** One source record identity backed by owned storage or an incoming pointer. */
private enum MutableAggregateIdentityBinding {
	MAIBOwned(place:HxcIRPlace, mapping:CBodyValueType);
	MAIBBorrowed(pointerValueId:String, mapping:CBodyValueType);
}

/** One direct-call argument with either source-value or borrow-pointer staging. */
private enum StagedDirectCallArgument {
	SDCAValue(value:StagedFlowValue);
	SDCAMutableAggregateBorrow(valueId:String, type:HxcIRTypeRef, localId:Null<String>, position:Position);
}

private typedef LoweredPlace = {
	final place:HxcIRPlace;
	final mapping:CBodyValueType;
	final mutable:Bool;
}

/** The managed-lifetime family selected for one recursive class-field scan. */
private enum CBodyManagedClassFieldFamily {
	CBMCFArray;
	CBMCFStringMap;
	CBMCFString;
	CBMCFDirect;
}

/**
 * One managed field reached through zero or more inline-owned child objects.
 *
 * `path` starts at the outer object whose construction cleanup owns the
 * storage. Keeping the complete typed path lets a failed outer constructor
 * release `child.history`, for example, without pretending that the inline
 * child is a separately allocated pointer.
 */
private typedef CBodyManagedClassFieldPath = {
	final field:CPreparedBodyClassField;
	final path:Array<String>;
}

/**
	A stack local that keeps one captured-variable address available across blocks.

	HxcIR values are immutable and local to the basic block that creates them.
	Automatic locals, by contrast, are stable function storage. The closure entry
	block saves each environment pointer here; a read or write loads that pointer
	in its current block before dereferencing it.
**/
private typedef CapturedPlaceBinding = {
	final pointerLocalId:String;
	final pointerMapping:CBodyValueType;
	final valueMapping:CBodyValueType;
	final mutable:Bool;
}

/** An assignment destination, optionally saved as one checked element address. */
private typedef StagedFlowPlace = {
	final target:LoweredPlace;
	final addressLocalId:Null<String>;
	final position:Position;
}

private enum UIntIntrinsicResult {
	UIIntrinsicLowered(value:LoweredValue);
	UIIntrinsicNotMatched;
}

private enum IntegerConversionMode {
	ICExact;
	ICModulo;
}

private enum Float32ConversionMode {
	FCNarrow;
	FCWiden;
}

private typedef MutableBodyBlock = {
	final id:String;
	final source:HxcSourceSpan;
	final instructions:Array<HxcIRInstruction>;
	final generatedOrdinal:Null<Int>;
	final generatedRole:Null<String>;
	var active:Bool;
	var terminator:Null<HxcIRTerminator>;
}

private typedef LoopControlTargets = {
	final breakTargetBlockId:String;
	final continueTargetBlockId:String;

	/** Cleanup stack depth owned by the scope outside this loop. */
	final cleanupDepth:Int;

	/** Number of runtime exception frames that were active outside this loop. */
	final exceptionDepth:Int;

	var usedBreak:Bool;
	var usedContinue:Bool;
}

/** One Dynamic comparison that discovery registers after all flows are known. */
private typedef DynamicComparison = {
	final left:TypedExpr;
	final right:TypedExpr;
	final leftAdapter:CPreparedBodyDynamicType;
	final rightAdapter:CPreparedBodyDynamicType;
	final source:HxcSourceSpan;
}

/** One source catch that a statically typed throw may enter directly. */
private typedef BodyExceptionHandler = {
	final variable:TVar;
	final mapping:CBodyValueType;
	final localId:Null<String>;
	final block:MutableBodyBlock;
	var used:Bool;
}

/** The lexical catch set and cleanup boundary surrounding one try body. */
private typedef BodyExceptionRegion = {
	final handlers:Array<BodyExceptionHandler>;
	final cleanupDepth:Int;
}

/** The kind of use that a Dynamic receiver must support. */
private enum DynamicMember {
	DMField(name:String);
	DMMethod(name:String);
	DMCall;
}

/** What the compiler knows about one member of one exact Dynamic type. */
private enum DynamicMemberSupport {
	/** The type has the member, and generated C can use it. */
	DMSReady;

	/** The type does not have the member, so using it is an error in the program. */
	DMSMissing;

	/** The type can have the member, but the compiler cannot use it yet. */
	DMSUnsupported;
}

/** The types found so far for one assignment to a Dynamic local. */
private typedef DynamicDefinitionTypes = {
	final types:Array<CPreparedBodyDynamicType>;
	var unknown:Bool;
}

private typedef TypedSwitchArm = {
	final values:Array<TypedExpr>;
	final expr:TypedExpr;
}

private typedef EnumConstructorAccess = {
	final reference:Ref<EnumType>;
	final field:EnumField;
}

/** Select how one authored parameter crosses the settled HxcIR call boundary. */
private enum PreparedParameterPassing {
	/** Pass the authored value with the same source and HxcIR representation. */
	PPValue;

	/** Pass a non-null pointer to caller-owned mutable record storage. */
	PPMutableAggregateBorrow;
}

private typedef BodyNewExpression = {
	final classReference:Ref<ClassType>;
	final parameters:Array<Type>;
	final arguments:Array<TypedExpr>;
}

private typedef PreparedParameter = {
	final compilerId:Int;
	final ir:HxcIRParameter;

	/** The authored Haxe value type used for field lookup and source coercion. */
	final mapping:CBodyValueType;

	/** The checked relationship between the authored type and settled HxcIR ABI. */
	final passing:PreparedParameterPassing;

	/**
		Whether the parameter may name caller-owned object storage for this call.

		Concrete class pointers and interface `{ object, table }` values use
		different HxcIR ownership lists, but source-level escape checks need the
		same answer: the callee may use this reference and must not keep it.
	**/
	final borrowedReference:Bool;

	/**
	 * The Haxe-typed value used when a direct call omits this parameter.
	 *
	 * Haxe validates default expressions before the custom target runs. Keeping
	 * that typed expression preserves nominal enum, abstract, and nullability
	 * information that would be lost if haxe.c copied the value into an
	 * untyped flag or C token. The call lowerer consumes it exactly once when it
	 * turns a shorter direct call into the function's full C arity.
	 */
	final defaultValue:Null<TypedExpr>;
}

private typedef PreparedConstructorSignature = {
	final input:CBodyConstructorInput;
	final classValue:CPreparedBodyClass;
	final selfMapping:CBodyValueType;
	final arguments:Array<PreparedParameter>;
}

/** One captured outer variable and its pointer field in a stack environment. */
private typedef PreparedStackClosureCapture = {
	final compilerId:Int;
	final sourceName:String;
	final mapping:CBodyValueType;
	final field:CPreparedBodyAggregateField;
}

/**
	The caller-owned environment read by one promoted capturing function literal.

	The hidden adapter parameter is always opaque `void *` at the C ABI. The
	function body converts it back to this exact aggregate before loading the
	typed capture pointers.
**/
private typedef PreparedStackClosureEnvironment = {
	final aggregate:CPreparedBodyAggregate;
	final captures:Array<PreparedStackClosureCapture>;
	final contextParameterId:String;
}

private typedef PreparedBodyFunction = {
	final modulePath:String;
	final declarationPath:String;
	final sourcePath:String;
	final displayName:String;
	final fieldName:String;
	final specialization:Null<CGenericFunctionSpecialization>;
	final sourceExpression:TypedExpr;
	final sourcePosition:Position;
	final sourcePositionOverrides:Map<String, Position>;
	final functionSourcePlan:Null<TypedFunctionSourcePlan>;
	final bodyExpression:TypedExpr;
	final role:PreparedBodyRole;
	final irId:String;
	final parameters:Array<PreparedParameter>;
	final returnMapping:CBodyValueType;
	final borrowedSpanReturn:Null<HxcIRBorrowedSpanReturn>;
	final functionRequest:CSymbolRequest;
	final parameterRequests:Map<String, CSymbolRequest>;

	/** Source compiler IDs that share a mutable record identity in this body. */
	final mutableAggregateIdentityIds:Array<Int>;

	final closureEnvironment:Null<PreparedStackClosureEnvironment>;
}

private enum PreparedBodyRole {
	PBRFunction;
	PBRConstructor(signature:PreparedConstructorSignature);
	PBRClassInitializer;
	PBRStaticFieldInitializer(globalId:String);
}

private typedef PreparedBodyGlobal = {
	final modulePath:String;
	final declarationPath:String;
	final fieldName:String;
	final mapping:CPrimitiveTypeMapping;
	final ir:HxcIRGlobal;
	final request:CSymbolRequest;
}

/** Request-local registry for referenced primitive static fields. */
private class BodyGlobalRegistry {
	final context:CompilationContext;
	final byId:Map<String, PreparedBodyGlobal> = [];
	final inputsById:Map<String, CBodyGlobalInput> = [];
	final deferredInitializersByGlobal:Map<String, String>;

	public function new(context:CompilationContext, inputs:Array<CBodyGlobalInput>, deferredInitializersByGlobal:Map<String, String>) {
		this.context = context;
		this.deferredInitializersByGlobal = deferredInitializersByGlobal;
		for (input in inputs) {
			final id = globalId(input.declarationPath, input.fieldName);
			if (inputsById.exists(id)) {
				throw new CBodyEmissionError('body lowering received duplicate captured global `$id`');
			}
			inputsById.set(id, input);
		}
	}

	public function require(classReference:Ref<ClassType>, fieldReference:Ref<ClassField>, expression:TypedExpr,
			fail:(Position, String) -> Void):PreparedBodyGlobal {
		final owner = classReference.get();
		final field = fieldReference.get();
		final declarationPath = owner.pack.concat([owner.name]).join(".");
		final id = globalId(declarationPath, field.name);
		return requireId(id, expression, fail);
	}

	/**
		Return whether discovery can add this global without choosing a diagnostic.

		The replay prepass runs before ordinary source-order lowering. It may add a
		primitive global whose initializer is already proven valid: either a
		separate initializer function owns the write, or the captured field has a
		direct constant that `requireId` accepts without another semantic decision.
		It must not reject an unsupported or uncaptured field early. The real body
		visit still owns that source-positioned error. This keeps cache discovery
		output-inert while ensuring successful functions see every static place in
		the shared program.
	**/
	public function admittedForReplayPrepass(id:String):Bool {
		if (byId.exists(id))
			return true;
		final input = inputsById.get(id);
		if (input == null)
			return false;
		final mapping = switch CPrimitiveTypeMapper.map(input.fieldType, context.profile) {
			case CTPrimitive(value) if (value.nullability == CPNonNullable):
				switch value.sourceType {
					case CPHaxeBool | CPHaxeInt | CPHaxeUInt | CPHaxeFloat: value;
					case _: null;
				}
			case CTPrimitive(_) | CTReference(_, _) | CTNativePointer(_, _) | CTUnsupported(_):
				null;
		};
		if (mapping == null)
			return false;
		if (deferredInitializersByGlobal.exists(id))
			return true;
		return input.expression != null && admittedConstantInitializer(input.expression, mapping.irType);
	}

	public function requireId(id:String, expression:TypedExpr, fail:(Position, String) -> Void):PreparedBodyGlobal {
		final existing = byId.get(id);
		if (existing != null) {
			return existing;
		}
		final input = inputsById.get(id);
		if (input == null) {
			return rejected(fail, expression.pos, 'TField(static:$id:outside-captured-program)');
		}
		final fieldName = input.fieldName;
		final mapping = switch CPrimitiveTypeMapper.map(input.fieldType, context.profile) {
			case CTPrimitive(value):
				final admitted = value.nullability == CPNonNullable && switch value.sourceType {
					case CPHaxeBool | CPHaxeInt | CPHaxeUInt | CPHaxeFloat: true;
					case _: false;
				};
				if (!admitted) {
					return rejected(fail, expression.pos, ("TField(static:" + fieldName + ":type:" + value.cSpelling + ")"));
				}
				value;
			case CTReference(identity, nullable):
				return rejected(fail, expression.pos,
					("TField(static:" + fieldName + ":reference-" + identity + "-" + (nullable ? "nullable" : "non-null") + ")"));
			case CTNativePointer(identity, nullable):
				return rejected(fail, expression.pos,
					("TField(static:" + fieldName + ":native-pointer-" + identity + "-" + (nullable ? "nullable" : "non-null") + ")"));
			case CTUnsupported(reason):
				return rejected(fail, expression.pos, 'TField(static:$fieldName:$reason)');
		};
		final deferredInitializerId = deferredInitializersByGlobal.get(id);
		final initializer = if (deferredInitializerId != null) {
			IRGIDeferred(deferredInitializerId);
		} else if (input.expression == null) {
			return rejected(fail, input.position, 'TField(static:$fieldName:uninitialized)');
		} else {
			globalInitializer(input.expression, mapping.irType, fail, fieldName);
		}
		final declarationPath = input.declarationPath;
		final readableName = input.readableDeclarationPath == null ? null : input.readableDeclarationPath.split(".").concat([fieldName]);
		final request = new CSymbolRequest(CSKField, declarationPath.split(".").concat([fieldName]), CNSOrdinary("translation-unit"), CSVInternal, null, [],
			[], null, readableName);
		context.symbols.register(request);
		final prepared:PreparedBodyGlobal = {
			modulePath: input.modulePath,
			declarationPath: declarationPath,
			fieldName: fieldName,
			mapping: mapping,
			ir: {
				id: id,
				type: mapping.irType,
				mutable: input.mutable,
				initialization: initializer,
				source: HaxeSourceSpan.fromPosition(input.position, input.sourcePath)
			},
			request: request
		};
		byId.set(id, prepared);
		return prepared;
	}

	public function canonicalGlobals():Array<PreparedBodyGlobal> {
		final result = [for (global in byId) global];
		result.sort((left, right) -> CBodyLowering.compareUtf8(left.ir.id, right.ir.id));
		return result;
	}

	public static function globalId(declarationPath:String, fieldName:String):String
		return CBodyLowering.globalId(declarationPath, fieldName);

	static function globalInitializer(expression:TypedExpr, type:HxcIRTypeRef, fail:(Position, String) -> Void, fieldName:String):HxcIRGlobalInitialization {
		return switch expression.expr {
			case TConst(constant): IRGIConstant(globalConstant(constant, type, expression.pos, fail, fieldName));
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): globalInitializer(inner, type, fail, fieldName);
			case _: rejected(fail, expression.pos, ("TField(static:" + fieldName + ":non-constant-initializer)"));
		};
	}

	/**
		Prove that `globalInitializer` can consume one captured expression.

		Discovery calls this pure predicate before `requireId`, so it cannot move an
		unsupported-initializer diagnostic ahead of ordinary source-order lowering.
		Keep its cases identical to the successful branches of `globalConstant`.
	**/
	static function admittedConstantInitializer(expression:TypedExpr, type:HxcIRTypeRef):Bool {
		return switch expression.expr {
			case TConst(TInt(_)): switch type {
					case IRTInt(_, _): true;
					case _: false;
				};
			case TConst(TBool(_)): type == IRTBool;
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): admittedConstantInitializer(inner, type);
			case _: false;
		};
	}

	static function globalConstant(constant:TConstant, type:HxcIRTypeRef, position:Position, fail:(Position, String) -> Void, fieldName:String):HxcIRConstant {
		return switch constant {
			case TInt(value):
				switch type {
					case IRTInt(_, _): IRCInt(Std.string(value));
					case _: return rejected(fail, position, ("TField(static:" + fieldName + ":integer-initializer-type-mismatch)"));
				}
			case TBool(value):
				type == IRTBool ? IRCBool(value) : return rejected(fail, position, ("TField(static:" + fieldName + ":boolean-initializer-type-mismatch)"));
			case TFloat(_):
				return rejected(fail, position, ("TField(static:" + fieldName + ":floating-initializer-not-yet-canonicalized)"));
			case TString(_) | TNull | TThis | TSuper:
				return rejected(fail, position, ("TField(static:" + fieldName + ":unsupported-initializer)"));
		};
	}

	static function rejected<T>(fail:(Position, String) -> Void, position:Position, node:String):T {
		fail(position, node);
		throw new CBodyEmissionError("body-global rejection callback returned unexpectedly");
	}
}

/**
	Turns a Haxe enum constructor used as a value into one real typed function.

	Haxe permits `parse(token, ShowDialogue)`: the constructor itself has a
	function type even though no named Haxe method exists. C function pointers can
	point only at functions, so the compiler creates one deterministic adapter
	whose parameters match the constructor payload and whose body constructs that
	enum case. The adapter stays in validated HxcIR and ordinary project emission;
	it is not printer-invented C or runtime reflection.
**/
private class EnumConstructorAdapterRegistry {
	final context:CompilationContext;
	final aggregateRegistry:CBodyAggregateRegistry;
	final byId:Map<String, PreparedBodyFunction> = [];
	final casesById:Map<String, CPreparedBodyEnumCase> = [];

	public function new(context:CompilationContext, aggregateRegistry:CBodyAggregateRegistry) {
		this.context = context;
		this.aggregateRegistry = aggregateRegistry;
	}

	/** Count constructor adapters discovered so far without sorting them. */
	public function preparedCount():Int
		return countValues(byId);

	/** Discover constructor values with the callback context proven by the source prepass. */
	public function discover(owner:PreparedBodyFunction, functionLiterals:FunctionLiteralRegistry):Void {
		function visit(expression:TypedExpr):Void {
			switch expression.expr {
				case TCall(callee, arguments):
					if (enumConstructor(callee) == null)
						visit(callee);
					for (argument in arguments)
						visit(argument);
				case TField(_, FEnum(reference, field)) if (isFunctionType(expression.t)):
					require(expression, reference, field, owner, functionLiterals.expectedMapping(expression, owner));
				case _:
					TypedExprTools.iter(expression, visit);
			}
		}
		visit(owner.bodyExpression);
	}

	public function require(expression:TypedExpr, reference:Ref<EnumType>, field:EnumField, owner:PreparedBodyFunction,
			?expected:CBodyValueType):PreparedBodyFunction {
		final callable = aggregateRegistry.valueType(expression.t, expression.pos, owner.modulePath, owner.sourcePath,
			(position, node) -> reject(owner, position, node), ("enum-constructor-function:" + field.name));
		final signature = callable.functionValue();
		if (signature == null)
			return reject(owner, expression.pos, ("enum-constructor-function:" + field.name + ":signature-lost"));
		final enumValue = signature.result.enumValue();
		if (enumValue == null)
			return reject(owner, expression.pos, ("enum-constructor-function:" + field.name + ":result-not-enum"));
		final definition = reference.get();
		if (definition.pack.concat([definition.name]).join(".") != enumValue.haxePath)
			return reject(owner, expression.pos, ("enum-constructor-function:" + field.name + ":owner-type-mismatch"));
		final tagCase = enumValue.tagCase(field.name);
		if (tagCase == null)
			return reject(owner, expression.pos, ("enum-constructor-function:" + field.name + ":unknown-case"));
		if (signature.parameters.length != tagCase.payload.length)
			return reject(owner, expression.pos,
				("enum-constructor-function:"
					+ field.name
					+ ":parameter-count="
					+ signature.parameters.length
					+ ",expected="
					+ tagCase.payload.length));
		for (index in 0...signature.parameters.length) {
			final parameter = signature.parameters[index];
			final payload = tagCase.payload[index];
			if (FunctionBuilder.typeKey(parameter.irType) != FunctionBuilder.typeKey(payload.valueType.irType))
				return reject(owner, expression.pos, ("enum-constructor-function:" + field.name + ":parameter-" + index + "-type-mismatch"));
			if (payload.indirect || (hasManagedLifetime(payload.valueType) && !isManagedString(payload.valueType)))
				return reject(owner, expression.pos,
					("enum-constructor-function:" + field.name + ":parameter-" + index + "-managed-or-recursive-adapter-not-yet-admitted"));
		}
		final closure = expected == null ? null : expected.stackClosureValue();
		if (expected != null && closure == null)
			return reject(owner, expression.pos, ("enum-constructor-function:" + field.name + ":contextual-value-is-not-stack-closure"));
		if (closure != null) {
			if (closure.parameters.length != signature.parameters.length)
				return reject(owner, expression.pos, ("enum-constructor-function:" + field.name + ":stack-closure-parameter-count"));
			for (index in 0...signature.parameters.length)
				if (FunctionBuilder.typeKey(closure.parameters[index].irType) != FunctionBuilder.typeKey(signature.parameters[index].irType))
					return reject(owner, expression.pos, ("enum-constructor-function:" + field.name + ":stack-closure-parameter-" + index + "-type"));
			if (FunctionBuilder.typeKey(closure.result.irType) != FunctionBuilder.typeKey(signature.result.irType))
				return reject(owner, expression.pos, ("enum-constructor-function:" + field.name + ":stack-closure-result-type"));
		}
		final id = adapterId(enumValue, field.name, closure == null ? null : closure.carrier.instanceId);
		final existing = byId.get(id);
		if (existing != null)
			return existing;
		// The adapter belongs to the enum's logical module, so anchor it at the
		// constructor declaration rather than whichever caller happened to discover
		// the value first. HxcIR modules must stay within one source file, and using
		// the caller here would also make output depend on discovery order.
		final source = tagCase.source;
		final requestPath = ["compiler", "enum-constructor-adapter", enumValue.digest, field.name];
		if (closure != null)
			requestPath.push("stack-" + closure.carrier.instanceId);
		final request = new CSymbolRequest(CSKMethod, requestPath, CNSOrdinary("translation-unit"), CSVInternal, null, [],
			enumValue.typeArguments.map(argument -> argument.key), null, [
				enumValue.displayName,
				field.name,
				closure == null ? "adapter" : "synchronous callback adapter"
			]);
		context.symbols.register(request);
		final parameters:Array<PreparedParameter> = [];
		final parameterRequests:Map<String, CSymbolRequest> = [];
		if (closure != null) {
			final contextMapping = CBodyValueType.closureContext();
			final contextId = "parameter.context";
			parameters.push({
				compilerId: -2147483647,
				ir: {id: contextId, type: contextMapping.irType, source: source},
				mapping: contextMapping,
				passing: PPValue,
				borrowedReference: false,
				defaultValue: null
			});
			final contextRequest = new CSymbolRequest(CSKLocal, [
				"compiler",
				"enum-constructor-adapter",
				enumValue.digest,
				field.name,
				"stack-context"
			], CNSOrdinary(request.stableKey()), CSVInternal, null, [], [], 0, ["context"]);
			context.symbols.register(contextRequest);
			parameterRequests.set(contextId, contextRequest);
		}
		for (index in 0...tagCase.payload.length) {
			final payload = tagCase.payload[index];
			final parameterId = 'parameter.$index';
			parameters.push({
				compilerId: -1 - index,
				ir: {id: parameterId, type: payload.valueType.irType, source: source},
				mapping: payload.valueType,
				passing: PPValue,
				borrowedReference: false,
				defaultValue: null
			});
			final parameterRequest = new CSymbolRequest(CSKLocal, [
				"compiler",
				"enum-constructor-adapter",
				enumValue.digest,
				field.name,
				payload.name
			], CNSOrdinary(request.stableKey()), CSVInternal,
				null, [], [], index + (closure == null ? 0 : 1), [payload.name]);
			context.symbols.register(parameterRequest);
			parameterRequests.set(parameterId, parameterRequest);
		}
		final prepared:PreparedBodyFunction = {
			modulePath: enumValue.ownerModule,
			declarationPath: enumValue.haxePath,
			sourcePath: source.file,
			displayName: ("" + field.name + " constructor adapter" + (closure == null ? "" : " for synchronous callback")),
			fieldName: closure == null ? field.name : ("" + field.name + ".synchronous-callback-adapter"),
			specialization: null,
			sourceExpression: expression,
			sourcePosition: expression.pos,
			sourcePositionOverrides: [],
			functionSourcePlan: null,
			bodyExpression: expression,
			role: PBRFunction,
			irId: id,
			parameters: parameters,
			returnMapping: signature.result,
			borrowedSpanReturn: null,
			functionRequest: request,
			parameterRequests: parameterRequests,
			mutableAggregateIdentityIds: [],
			closureEnvironment: null
		};
		byId.set(id, prepared);
		casesById.set(id, tagCase);
		return prepared;
	}

	public function preparedFunctions():Array<PreparedBodyFunction> {
		final result = [for (value in byId) value];
		result.sort((left, right) -> CBodyLowering.compareUtf8(left.irId, right.irId));
		return result;
	}

	static function countValues<T>(values:Map<String, T>):Int {
		var count = 0;
		for (_ in values)
			count++;
		return count;
	}

	public function builtFunctions():Array<BuiltBodyFunction>
		return preparedFunctions().map(build);

	function build(prepared:PreparedBodyFunction):BuiltBodyFunction {
		final tagCase = casesById.get(prepared.irId);
		if (tagCase == null)
			throw new CBodyEmissionError(("enum-constructor adapter `" + prepared.irId + "` lost its case plan"));
		final source = tagCase.source;
		final enumValue = prepared.returnMapping.enumValue();
		if (enumValue == null)
			throw new CBodyEmissionError(("enum-constructor adapter `" + prepared.irId + "` lost its enum result representation"));
		final result:HxcIRResult = {id: "value.0", type: prepared.returnMapping.irType};
		final payloadParameters = prepared.parameters.filter(parameter -> parameter.ir.id != "parameter.context");
		final locals:Array<HxcIRLocal> = [];
		final localRequests:Map<String, CSymbolRequest> = [];
		final instructions:Array<HxcIRInstruction> = [];
		final runtimeRequirements:Array<CBodyRuntimeRequirement> = [];
		for (index in 0...payloadParameters.length) {
			final parameter = payloadParameters[index];
			if (!isManagedString(parameter.mapping))
				continue;
			final payload = tagCase.payload[index];
			final localId = 'local.payload-owner.$index';
			locals.push({
				id: localId,
				type: parameter.mapping.irType,
				storage: IRLSAutomatic,
				initialState: IRISUninitialized,
				source: source
			});
			final localRequest = new CSymbolRequest(CSKTemporary, [
				"compiler",
				"enum-constructor-adapter",
				enumValue.digest,
				tagCase.name,
				payload.name,
				"owner"
			],
				CNSOrdinary(prepared.functionRequest.stableKey()), CSVInternal, null, [], [], index, [payload.name, "owner"]);
			context.symbols.register(localRequest);
			localRequests.set(localId, localRequest);
			instructions.push({
				id: 'instruction.payload-owner.$index.initialize',
				result: null,
				kind: IRIOInitialize(IRPLocal(localId), parameter.ir.id, IRISUninitialized, IRISInitialized),
				source: source
			});
			instructions.push({
				id: 'instruction.payload-owner.$index.retain',
				result: null,
				kind: IRIORetain(IRPLocal(localId), IRIRuntime("string")),
				source: source
			});
			runtimeRequirements.push(new CBodyRuntimeRequirement("string", "retain", "managed String transferred through an enum constructor callback",
				source, prepared.sourceExpression.pos));
		}
		// Each retained owner is deliberately not cleaned up in this adapter: the
		// returned enum carries the same String bits and receives that logical owner.
		instructions.push({
			id: "instruction.0.construct-enum-adapter",
			result: result,
			kind: IRIOConstructTag(enumValue.instanceId, tagCase.name, payloadParameters.map(parameter -> parameter.ir.id)),
			source: source
		});
		final ir:HxcIRFunction = {
			id: prepared.irId,
			displayName: ("" + prepared.declarationPath + "." + prepared.displayName),
			parameters: prepared.parameters.map(parameter -> parameter.ir),
			borrowedClassParameterIds: [],
			borrowedInterfaceParameterIds: [],
			borrowedAggregateParameterIds: [],
			mutableAggregateBorrowParameterIds: [],
			borrowedClassLocalIds: [],
			borrowedInterfaceLocalIds: [],
			borrowedAggregateLocalIds: [],
			mutableAggregateBorrowLocalIds: [],
			managedRoots: [],
			locals: locals,
			returnType: prepared.returnMapping.irType,
			failureConvention: IRFCInfallible,
			entryBlockId: "entry",
			blocks: [
				{
					id: "entry",
					parameters: [],
					instructions: instructions,
					terminator: {kind: IRTReturn(result.id, []), source: source},
					source: source
				}
			],
			cleanupRegions: [],
			source: source
		};
		return {
			prepared: prepared,
			ir: ir,
			localRequests: localRequests,
			spanLengthRequests: [],
			temporaryRequests: [],
			tailArgumentRequests: [],
			labelRequests: [],
			runtimeRequirements: runtimeRequirements
		};
	}

	static function adapterId(value:CPreparedBodyEnumInstance, caseName:String, carrierId:Null<String>):String
		return carrierId == null ? ("function.enum-constructor-adapter." + value.instanceId + "." + caseName) : ("function.enum-constructor-adapter."
			+ value.instanceId + "." + caseName + ".stack." + carrierId);

	static function hasManagedLifetime(value:CBodyValueType):Bool
		return switch value.kind {
			case CBVKManagedString(_) | CBVKArray(_) | CBVKBytes(_): true;
			case CBVKEnum(nested): nested.managedLifetime;
			case CBVKAggregate(aggregate): aggregate.managedLifetime;
			case CBVKOptional(optional): optional.managedLifetime;
			case _: false;
		};

	/** Managed String is the first adapter payload with an exact typed retain plan. */
	static function isManagedString(value:CBodyValueType):Bool
		return switch value.kind {
			case CBVKManagedString(_): true;
			case _: false;
		};

	static function isFunctionType(type:Type):Bool
		return switch TypeTools.follow(type) {
			case TFun(_, _): true;
			case _: false;
		};

	static function enumConstructor(expression:TypedExpr):Null<EnumConstructorAccess>
		return switch expression.expr {
			case TField(_, FEnum(reference, field)): {reference: reference, field: field};
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): enumConstructor(inner);
			case _: null;
		};

	function reject<T>(owner:PreparedBodyFunction, position:Position, node:String):T {
		final source = HaxeSourceSpan.fromPosition(position, owner.sourcePath);
		throw new CBodyLoweringError(HxcIRDiagnostic.unsupportedTypedAstNode(Std.string(context.profile), node,
			("function " + owner.declarationPath + "." + owner.displayName + " body"), source),
			position);
	}
}

/**
	Promote each reachable Haxe function literal with its smallest safe carrier.

	A literal used as an ordinary non-capturing value remains one exact C function
	pointer. A literal passed to a parameter proven to invoke synchronously becomes
	a typed `{ invoke, context }` value. Captured variables live in a caller-owned
	stack record and are stored by address, preserving Haxe's shared mutation
	semantics without heap allocation. Any use that could retain that record still
	fails closed under the broader escaping-closure task.
**/
private class FunctionLiteralRegistry {
	final context:CompilationContext;
	final aggregateRegistry:CBodyAggregateRegistry;
	final byKey:Map<String, PreparedBodyFunction> = [];
	final expectedByKey:Map<String, Null<CBodyValueType>> = [];
	final staticAdaptersById:Map<String, PreparedBodyFunction> = [];
	final staticAdapterTargetsById:Map<String, PreparedBodyFunction> = [];
	final staticAdapterTemporaryRequestsById:Map<String, Map<String, CSymbolRequest>> = [];

	/** Printed function values per source position, in discovery order. */
	final copiesByPosition:Map<String, Array<String>> = [];

	public function new(context:CompilationContext, aggregateRegistry:CBodyAggregateRegistry) {
		this.context = context;
		this.aggregateRegistry = aggregateRegistry;
	}

	/** Count function literals discovered by the prepass. */
	public function preparedFunctionCount():Int
		return countValues(byKey);

	/** Count context-discarding static adapters discovered by the prepass. */
	public function preparedStaticAdapterCount():Int
		return countValues(staticAdaptersById);

	/**
		Discover literals with the direct call's already-proven parameter mapping.

		This is a representation prepass, not call lowering. Unknown, virtual, or
		generic call shapes deliberately provide no stack-closure authority.
	**/
	public function discover(owner:PreparedBodyFunction, functionsById:Map<String, PreparedBodyFunction>):Void {
		function visit(expression:TypedExpr, expected:Null<CBodyValueType>):Void {
			switch expression.expr {
				case TFunction(_):
					require(expression, owner, expected);
				case TField(_, FStatic(classReference, fieldReference))
					if (expected != null && expected.stackClosureValue() != null && isFunctionType(expression.t)):
					final field = fieldReference.get();
					if (field.params.length == 0) {
						final definition = classReference.get();
						final targetId = CBodyLowering.functionId(definition.pack.concat([definition.name]).join("."), field.name);
						final target = functionsById.get(targetId);
						if (target != null)
							requireStaticAdapter(expression, owner, expected, target);
					}
				case TField(_, FEnum(_, _)) if (expected != null && expected.stackClosureValue() != null && isFunctionType(expression.t)):
					expectedByKey.set(expressionKey(expression, owner), expected);
				case TCall(callee, arguments):
					visit(callee, null);
					final mappings = directArgumentMappings(callee, arguments, functionsById);
					for (index => argument in arguments)
						visit(argument, mappings == null || index >= mappings.length ? null : mappings[index]);
				case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _):
					visit(inner, expected);
				case _:
					TypedExprTools.iter(expression, child -> visit(child, null));
			}
		}
		visit(owner.bodyExpression, null);
	}

	/** Return the source-stable private function prepared during discovery. */
	public function require(expression:TypedExpr, owner:PreparedBodyFunction, ?expected:CBodyValueType):PreparedBodyFunction {
		final baseKey = expressionKey(expression, owner);
		final expectedClosure = expected == null ? null : expected.stackClosureValue();
		final key = ("" + baseKey + "\x00" + (expectedClosure == null ? "direct" : "stack"));
		final existing = byKey.get(key);
		if (existing != null)
			return existing;
		final value = switch expression.expr {
			case TFunction(found): found;
			case _: return reject(owner, expression.pos, "function-literal-registry-received-non-function");
		};
		final captures = captureVariables(value, expression, owner);
		if (captures.length > 0 && expectedClosure == null)
			return reject(owner, expression.pos, ("TFunction(capturing-closure:outer-local:" + (captures[0].sourceName) + ")"));
		final declared = switch TypeTools.follow(expression.t) {
			case TFun(arguments, result): {
					arguments: arguments.map(argument -> {name: argument.name, opt: argument.opt, t: closedType(argument.t, owner)}),
					result: closedType(result, owner)
				};
			case _: return reject(owner, expression.pos, "TFunction(literal-type-not-function)");
		};
		if (declared.arguments.length != value.args.length)
			return reject(owner, expression.pos,
				("TFunction(literal-argument-count:declared=" + declared.arguments.length + ",body=" + value.args.length + ")"));
		if (expectedClosure != null && expectedClosure.parameters.length != value.args.length)
			return reject(owner, expression.pos,
				("TFunction(stack-closure-argument-count:expected="
					+ expectedClosure.parameters.length
					+ ",actual="
					+ value.args.length
					+ ")"));
		final source = HaxeSourceSpan.fromPosition(expression.pos, owner.sourcePath);
		final info = Context.getPosInfos(expression.pos);
		final mode = expectedClosure == null ? "direct" : "stack";
		// Each concrete type of a generic function has its own callback, because the
		// callback body can use the type parameter.
		final specialization = owner.specialization;
		final ownerArguments = specialization == null ? [] : specialization.arguments.map(argument -> argument.key);
		// Only a later copy at the same position needs a longer name.
		final copy = copyIndex(expression, owner);
		final copyParts = copy == 0 ? [] : ["copy", Std.string(copy)];
		final copySuffix = copy == 0 ? "" : '.copy.$copy';
		final request = new CSymbolRequest(CSKClosure,
			owner.declarationPath.split(".").concat([owner.fieldName, "lambda", mode, Std.string(info.min), Std.string(info.max)]).concat(copyParts),
			CNSOrdinary("translation-unit"), CSVInternal, null, [], ownerArguments, info.min,
			[owner.displayName, "lambda", mode, Std.string(info.min)].concat(copyParts));
		context.symbols.register(request);
		final parameters:Array<PreparedParameter> = [];
		final parameterRequests:Map<String, CSymbolRequest> = [];
		var closureEnvironment:Null<PreparedStackClosureEnvironment> = null;
		if (expectedClosure != null) {
			final contextMapping = CBodyValueType.closureContext();
			final contextId = "parameter.context";
			parameters.push({
				compilerId: -2147483647,
				ir: {id: contextId, type: contextMapping.irType, source: source},
				mapping: contextMapping,
				passing: PPValue,
				borrowedReference: false,
				defaultValue: null
			});
			final contextRequest = new CSymbolRequest(CSKLocal,
				owner.declarationPath.split(".").concat([owner.fieldName, "lambda", mode, Std.string(info.min), "context"]), CNSOrdinary(request.stableKey()),
				CSVInternal, null, [], [], 0, ["context"]);
			context.symbols.register(contextRequest);
			parameterRequests.set(contextId, contextRequest);
			if (captures.length > 0) {
				final environment = aggregateRegistry.requireStackClosureEnvironment(baseKey,
					("" + owner.declarationPath + "." + owner.fieldName + ".LambdaEnvironment"), captures, owner.modulePath, owner.sourcePath, expression.pos);
				final preparedCaptures:Array<PreparedStackClosureCapture> = [];
				for (index => capture in captures)
					preparedCaptures.push({
						compilerId: capture.compilerId,
						sourceName: capture.sourceName,
						mapping: capture.type,
						field: environment.fields[index]
					});
				closureEnvironment = {aggregate: environment, captures: preparedCaptures, contextParameterId: contextId};
			}
		}
		for (index in 0...value.args.length) {
			final argument = value.args[index];
			final declaredArgument = declared.arguments[index];
			if (declaredArgument.opt || argument.value != null || isRestType(argument.v.t))
				return reject(owner, expression.pos, 'TFunction(lambda-argument-$index:optional-or-rest-not-admitted)');
			final mapping = aggregateRegistry.valueType(declaredArgument.t, expression.pos, owner.modulePath, owner.sourcePath,
				(position, node) -> reject(owner, position, node), ("TFunction(lambda-argument:" + argument.v.name + ")"));
			// Exact direct function parameters remain plain values. This lets a
			// non-capturing comparator receive two Array<Function> elements without
			// inventing closure storage or erasing either signature.
			if (mapping.irType == IRTVoid || mapping.spanElement() != null)
				return reject(owner, expression.pos, ("TFunction(lambda-argument-" + index + ":not-direct-value:" + mapping.cSpelling + ")"));
			if (expectedClosure != null
				&& FunctionBuilder.typeKey(mapping.irType) != FunctionBuilder.typeKey(expectedClosure.parameters[index].irType))
				return reject(owner, expression.pos, 'TFunction(stack-closure-argument-$index:contextual-signature-mismatch)');
			final parameterId = 'parameter.$index';
			parameters.push({
				compilerId: argument.v.id,
				ir: {id: parameterId, type: mapping.irType, source: source},
				mapping: mapping,
				passing: PPValue,
				borrowedReference: mapping.classValue() != null,
				defaultValue: null
			});
			final parameterRequest = new CSymbolRequest(CSKLocal,
				owner.declarationPath.split(".").concat([owner.fieldName, "lambda", mode, Std.string(info.min), argument.v.name]),
				CNSOrdinary(request.stableKey()), CSVInternal, null, [], [], index + (expectedClosure == null ? 0 : 1), [argument.v.name]);
			context.symbols.register(parameterRequest);
			parameterRequests.set(parameterId, parameterRequest);
		}
		final returnMapping = aggregateRegistry.valueType(declared.result, expression.pos, owner.modulePath, owner.sourcePath,
			(position, node) -> reject(owner, position, node), "TFunction(lambda-result)");
		if (returnMapping.spanElement() != null || returnMapping.functionValue() != null)
			return reject(owner, expression.pos, ("TFunction(lambda-result:not-direct-value:" + returnMapping.cSpelling + ")"));
		if (expectedClosure != null
			&& FunctionBuilder.typeKey(returnMapping.irType) != FunctionBuilder.typeKey(expectedClosure.result.irType))
			return reject(owner, expression.pos, "TFunction(stack-closure-contextual-signature-mismatch)");
		final prepared:PreparedBodyFunction = {
			modulePath: owner.modulePath,
			declarationPath: owner.declarationPath,
			sourcePath: owner.sourcePath,
			displayName: ("" + owner.displayName + " lambda at " + source.startLine + ":" + source.startColumn),
			fieldName: ("" + owner.fieldName + ".lambda." + mode + "." + info.min + copySuffix),
			specialization: owner.specialization,
			sourceExpression: expression,
			sourcePosition: expression.pos,
			sourcePositionOverrides: [],
			functionSourcePlan: null,
			bodyExpression: value.expr,
			role: PBRFunction,
			irId: ("function.lambda." + owner.irId + "." + mode + "." + info.min + "." + info.max + copySuffix),
			parameters: parameters,
			returnMapping: returnMapping,
			borrowedSpanReturn: null,
			functionRequest: request,
			parameterRequests: parameterRequests,
			mutableAggregateIdentityIds: [],
			closureEnvironment: closureEnvironment
		};
		byKey.set(key, prepared);
		expectedByKey.set(baseKey, expected);
		return prepared;
	}

	public function preparedFunctions():Array<PreparedBodyFunction> {
		final result = [for (value in byKey) value];
		result.sort((left, right) -> CBodyLowering.compareUtf8(left.irId, right.irId));
		return result;
	}

	static function countValues<T>(values:Map<String, T>):Int {
		var count = 0;
		for (_ in values)
			count++;
		return count;
	}

	/** Return the context-discarding adapters required by static callback values. */
	public function preparedStaticAdapters():Array<PreparedBodyFunction> {
		final result = [for (value in staticAdaptersById) value];
		result.sort((left, right) -> CBodyLowering.compareUtf8(left.irId, right.irId));
		return result;
	}

	/** Build each static adapter directly in HxcIR; no printer-only C is needed. */
	public function builtStaticAdapters():Array<BuiltBodyFunction>
		return preparedStaticAdapters().map(buildStaticAdapter);

	/** Find the adapter discovered for one static function and carrier ABI. */
	public function staticAdapter(targetId:String, mapping:CBodyValueType):Null<PreparedBodyFunction> {
		final closure = mapping.stackClosureValue();
		return closure == null ? null : staticAdaptersById.get(staticAdapterId(targetId, closure.carrier.instanceId));
	}

	/** Recover the contextual closure carrier recorded for a literal or enum constructor. */
	public function expectedMapping(expression:TypedExpr, owner:PreparedBodyFunction):Null<CBodyValueType>
		return expectedByKey.get(expressionKey(expression, owner));

	/**
		Create a typed adapter that ignores an empty closure context.

		A stack-closure carrier has one uniform invoke signature:
		`invoke(void *context, arguments...)`. A named static Haxe function has no
		context parameter, so pointing the carrier at it directly would be an
		incompatible C function-pointer call. This small HxcIR function accepts and
		ignores the null context, then forwards the real arguments to the original
		target. It allocates nothing and is shared by every use of the same target
		and carrier ABI.
	**/
	function requireStaticAdapter(expression:TypedExpr, owner:PreparedBodyFunction, mapping:CBodyValueType, target:PreparedBodyFunction):PreparedBodyFunction {
		final closure = mapping.stackClosureValue();
		if (closure == null)
			return reject(owner, expression.pos, "synchronous-callback-adapter:carrier-lost");
		if (target.parameters.length != closure.parameters.length)
			return reject(owner, expression.pos,
				("synchronous-callback-adapter:"
					+ target.irId
					+ ":parameter-count="
					+ target.parameters.length
					+ ",expected="
					+ closure.parameters.length));
		for (parameter in target.parameters)
			if (parameter.passing == PPMutableAggregateBorrow)
				return reject(owner, expression.pos, ("synchronous-callback-adapter:" + target.irId + ":mutable-record-borrow-function-value-not-admitted"));
		for (index in 0...target.parameters.length)
			if (FunctionBuilder.typeKey(target.parameters[index].mapping.irType) != FunctionBuilder.typeKey(closure.parameters[index].irType))
				return reject(owner, expression.pos, ("synchronous-callback-adapter:" + target.irId + ":parameter-" + index + "-type-mismatch"));
		if (FunctionBuilder.typeKey(target.returnMapping.irType) != FunctionBuilder.typeKey(closure.result.irType))
			return reject(owner, expression.pos, ("synchronous-callback-adapter:" + target.irId + ":return-type-mismatch"));
		final id = staticAdapterId(target.irId, closure.carrier.instanceId);
		final existing = staticAdaptersById.get(id);
		if (existing != null)
			return existing;
		final source = HaxeSourceSpan.fromPosition(target.sourceExpression.pos, target.sourcePath);
		final sourceOrdinal = Context.getPosInfos(target.sourceExpression.pos).min;
		final request = new CSymbolRequest(CSKClosure,
			target.declarationPath.split(".").concat([target.fieldName, "synchronous-callback-adapter", closure.carrier.digest]),
			CNSOrdinary("translation-unit"), CSVInternal, null, [], [], sourceOrdinal, [target.displayName, "synchronous callback adapter"]);
		context.symbols.register(request);
		final contextMapping = CBodyValueType.closureContext();
		final parameters:Array<PreparedParameter> = [
			{
				compilerId: -2147483647,
				ir: {id: "parameter.context", type: contextMapping.irType, source: source},
				mapping: contextMapping,
				passing: PPValue,
				borrowedReference: false,
				defaultValue: null
			}
		];
		final parameterRequests:Map<String, CSymbolRequest> = [];
		final contextRequest = new CSymbolRequest(CSKLocal,
			target.declarationPath.split(".").concat([target.fieldName, "synchronous-callback-adapter", "context"]), CNSOrdinary(request.stableKey()),
			CSVInternal, null, [], [], 0, ["context"]);
		context.symbols.register(contextRequest);
		parameterRequests.set("parameter.context", contextRequest);
		for (index in 0...target.parameters.length) {
			final sourceParameter = target.parameters[index];
			final parameterId = 'parameter.$index';
			parameters.push({
				compilerId: -2147483646 + index,
				ir: {id: parameterId, type: sourceParameter.mapping.irType, source: source},
				mapping: sourceParameter.mapping,
				passing: sourceParameter.passing,
				borrowedReference: sourceParameter.borrowedReference,
				defaultValue: null
			});
			final parameterRequest = new CSymbolRequest(CSKLocal,
				target.declarationPath.split(".").concat([target.fieldName, "synchronous-callback-adapter", "argument", Std.string(index)]),
				CNSOrdinary(request.stableKey()), CSVInternal, null, [], [], index + 1, ['argument $index']);
			context.symbols.register(parameterRequest);
			parameterRequests.set(parameterId, parameterRequest);
		}
		final prepared:PreparedBodyFunction = {
			modulePath: target.modulePath,
			declarationPath: target.declarationPath,
			sourcePath: target.sourcePath,
			displayName: ("" + target.displayName + " synchronous callback adapter"),
			fieldName: ("" + target.fieldName + ".synchronous-callback-adapter"),
			specialization: null,
			sourceExpression: target.sourceExpression,
			sourcePosition: target.sourcePosition,
			sourcePositionOverrides: target.sourcePositionOverrides,
			functionSourcePlan: target.functionSourcePlan,
			bodyExpression: target.bodyExpression,
			role: PBRFunction,
			irId: id,
			parameters: parameters,
			returnMapping: target.returnMapping,
			borrowedSpanReturn: null,
			functionRequest: request,
			parameterRequests: parameterRequests,
			mutableAggregateIdentityIds: [],
			closureEnvironment: null
		};
		staticAdaptersById.set(id, prepared);
		staticAdapterTargetsById.set(id, target);
		final temporaryRequests:Map<String, CSymbolRequest> = [];
		if (target.returnMapping.irType != IRTVoid) {
			final temporaryRequest = new CSymbolRequest(CSKTemporary,
				target.declarationPath.split(".").concat([target.fieldName, "synchronous-callback-adapter", "result"]), CNSOrdinary(request.stableKey()),
				CSVInternal, null, [], [], 0, ["result"]);
			context.symbols.register(temporaryRequest);
			temporaryRequests.set("value.0", temporaryRequest);
		}
		staticAdapterTemporaryRequestsById.set(id, temporaryRequests);
		return prepared;
	}

	function buildStaticAdapter(prepared:PreparedBodyFunction):BuiltBodyFunction {
		final target = staticAdapterTargetsById.get(prepared.irId);
		if (target == null)
			throw new CBodyEmissionError(("synchronous callback adapter `" + prepared.irId + "` lost its direct target"));
		final source = prepared.parameters[0].ir.source;
		final arguments = [for (index in 1...prepared.parameters.length) prepared.parameters[index].ir.id];
		final instructions:Array<HxcIRInstruction> = [];
		var returnedValue:Null<String> = null;
		if (prepared.returnMapping.irType == IRTVoid) {
			instructions.push({
				id: "instruction.0.forward",
				result: null,
				kind: IRIOCall({
					dispatch: IRCDDirect(target.irId),
					arguments: arguments,
					returnType: IRTVoid,
					failure: null
				}),
				source: source
			});
		} else {
			final result:HxcIRResult = {id: "value.0", type: prepared.returnMapping.irType};
			instructions.push({
				id: "instruction.0.forward",
				result: result,
				kind: IRIOCall({
					dispatch: IRCDDirect(target.irId),
					arguments: arguments,
					returnType: prepared.returnMapping.irType,
					failure: null
				}),
				source: source
			});
			returnedValue = result.id;
		}
		final ir:HxcIRFunction = {
			id: prepared.irId,
			displayName: ("" + prepared.declarationPath + "." + prepared.displayName),
			parameters: prepared.parameters.map(parameter -> parameter.ir),
			borrowedClassParameterIds: prepared.parameters.filter(parameter -> {
				final value = parameter.mapping.classValue();
				return parameter.borrowedReference && value != null && !value.managedByCollector;
			}).map(parameter -> parameter.ir.id),
			borrowedInterfaceParameterIds: prepared.parameters.filter(parameter -> parameter.borrowedReference
				&& parameter.mapping.interfaceValue() != null)
				.map(parameter -> parameter.ir.id),
			borrowedAggregateParameterIds: prepared.parameters.filter(parameter -> parameter.borrowedReference
				&& parameter.mapping.aggregateValue() != null
				&& parameter.mapping.containsInterfaceReference())
				.map(parameter -> parameter.ir.id),
			mutableAggregateBorrowParameterIds: prepared.parameters.filter(parameter -> parameter.passing == PPMutableAggregateBorrow)
				.map(parameter -> parameter.ir.id),
			borrowedClassLocalIds: [],
			borrowedInterfaceLocalIds: [],
			borrowedAggregateLocalIds: [],
			mutableAggregateBorrowLocalIds: [],
			managedRoots: [],
			locals: [],
			returnType: prepared.returnMapping.irType,
			failureConvention: IRFCInfallible,
			entryBlockId: "entry",
			blocks: [
				{
					id: "entry",
					parameters: [],
					instructions: instructions,
					terminator: {kind: IRTReturn(returnedValue, []), source: source},
					source: source
				}
			],
			cleanupRegions: [],
			source: source
		};
		final temporaryRequests = staticAdapterTemporaryRequestsById.get(prepared.irId);
		if (temporaryRequests == null)
			throw new CBodyEmissionError(("synchronous callback adapter `" + prepared.irId + "` lost its temporary-name plan"));
		return {
			prepared: prepared,
			ir: ir,
			localRequests: [],
			spanLengthRequests: [],
			temporaryRequests: temporaryRequests,
			tailArgumentRequests: [],
			labelRequests: [],
			runtimeRequirements: []
		};
	}

	static function staticAdapterId(targetId:String, carrierId:String):String
		return 'function.synchronous-callback-adapter.$targetId.$carrierId';

	/**
		Collect each outer local once in stable source order.

		Locals declared inside the literal belong to its own frame. A nested
		literal or `this`/`super` capture has a different lifetime and remains
		outside this stack-only slice.
	**/
	function captureVariables(value:TFunc, expression:TypedExpr, owner:PreparedBodyFunction):Array<CBodyStackClosureCapture> {
		final owned:Map<Int, Bool> = [];
		for (argument in value.args)
			owned.set(argument.v.id, true);
		var nested = false;
		function collect(current:TypedExpr):Void {
			switch current.expr {
				case TFunction(_):
					nested = true;
				case TVar(variable, initializer):
					owned.set(variable.id, true);
					if (initializer != null)
						collect(initializer);
				case TFor(variable, iterator, body):
					owned.set(variable.id, true);
					collect(iterator);
					collect(body);
				case TTry(body, catches):
					collect(body);
					for (item in catches) {
						owned.set(item.v.id, true);
						collect(item.expr);
					}
				case _:
					TypedExprTools.iter(current, collect);
			}
		}
		collect(value.expr);
		if (nested)
			reject(owner, expression.pos, "TFunction(nested-function-literal-not-yet-admitted)");
		final capturedById:Map<Int, TVar> = [];
		final positionsById:Map<Int, Position> = [];
		var capturesSelf = false;
		function inspect(current:TypedExpr):Void {
			switch current.expr {
				case TFunction(_):
				case TLocal(variable) if (!owned.exists(variable.id)):
					capturedById.set(variable.id, variable);
					if (!positionsById.exists(variable.id))
						positionsById.set(variable.id, current.pos);
				case TConst(TThis) | TConst(TSuper):
					capturesSelf = true;
				case _:
					TypedExprTools.iter(current, inspect);
			}
		}
		inspect(value.expr);
		if (capturesSelf)
			reject(owner, expression.pos, "TFunction(capturing-closure:this-or-super)");
		final result:Array<CBodyStackClosureCapture> = [];
		for (variable in capturedById) {
			final variablePosition = positionsById.get(variable.id);
			if (variablePosition == null)
				reject(owner, expression.pos, ("TFunction(capture:" + variable.name + ":missing-source-position)"));
			final position = Context.getPosInfos(variablePosition);
			final mapping = aggregateRegistry.valueType(closedType(variable.t, owner), variablePosition, owner.modulePath, owner.sourcePath,
				(pos, node) -> reject(owner, pos, node), ("TFunction(capture:" + variable.name + ")"));
			if (mapping.irType == IRTVoid || mapping.spanElement() != null || mapping.functionValue() != null)
				reject(owner, variablePosition, ("TFunction(capture:" + variable.name + ":not-addressable-direct-value:" + mapping.cSpelling + ")"));
			result.push({
				compilerId: variable.id,
				sourceName: variable.name,
				identity: ("" + position.file + ":" + position.min + ":" + position.max + ":" + variable.name),
				type: mapping,
				position: variablePosition
			});
		}
		result.sort(compareCaptureSource);
		return result;
	}

	function directArgumentMappings(callee:TypedExpr, arguments:Array<TypedExpr>, functionsById:Map<String, PreparedBodyFunction>):Null<Array<CBodyValueType>> {
		final unwrapped = unwrap(callee);
		switch unwrapped.expr {
			case TField(_, FStatic(classReference, fieldReference)):
				if (fieldReference.get().params.length != 0)
					return null;
				final owner = classReference.get();
				final target = functionsById.get(CBodyLowering.functionId(owner.pack.concat([owner.name]).join("."), fieldReference.get().name));
				return target == null
					|| target.parameters.length != arguments.length ? null : target.parameters.map(parameter -> parameter.mapping);
			case _:
		}
		final access = CBodyDispatchCatalog.instanceAccess(unwrapped);
		if (access == null)
			return null;
		final declaration = CBodyDispatchCatalog.declaringClass(access.owner, access.field);
		final field = access.field.get();
		if (field.params.length != 0 || CBodyDispatchCatalog.directReason(access.receiver, declaration, field) == null)
			return null;
		final target = functionsById.get(CBodyDispatchCatalog.methodIdForAccess(access.owner, access.field));
		if (target == null || target.parameters.length != arguments.length + 1)
			return null;
		return [for (index in 1...target.parameters.length) target.parameters[index].mapping];
	}

	static function unwrap(expression:TypedExpr):TypedExpr
		return switch expression.expr {
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): unwrap(inner);
			case _: expression;
		};

	static function compareCaptureSource(left:CBodyStackClosureCapture, right:CBodyStackClosureCapture):Int {
		final leftPosition = Context.getPosInfos(left.position);
		final rightPosition = Context.getPosInfos(right.position);
		final file = CBodyLowering.compareUtf8(leftPosition.file, rightPosition.file);
		if (file != 0)
			return file;
		if (leftPosition.min != rightPosition.min)
			return leftPosition.min - rightPosition.min;
		if (leftPosition.max != rightPosition.max)
			return leftPosition.max - rightPosition.max;
		return CBodyLowering.compareUtf8(left.sourceName, right.sourceName);
	}

	/** Name one function value of this owner. A later copy at the same position gets its own key. */
	function expressionKey(expression:TypedExpr, owner:PreparedBodyFunction):String {
		final position = positionKey(expression, owner);
		final copy = copyIndex(expression, owner);
		return copy == 0 ? position : position + "\x00copy\x00" + copy;
	}

	/** Replace the type parameters of the generic function that contains the callback. */
	static function closedType(type:Type, owner:PreparedBodyFunction):Type
		return owner.specialization == null ? type : owner.specialization.apply(type);

	static function positionKey(expression:TypedExpr, owner:PreparedBodyFunction):String {
		final info = Context.getPosInfos(expression.pos);
		return ("" + owner.irId + "\x00" + info.file + "\x00" + info.min + "\x00" + info.max);
	}

	/**
		Count the different function values that Haxe placed at one source position.

		Haxe copies a callback when it unrolls a loop or inlines a function. Each
		copy keeps the position but can hold other constants and variables, so a
		position alone would run the first copy for all of them. The printed typed
		expression contains the constants and the variable numbers. Copies with
		equal text do the same work and share one function. The numbers can change
		between builds, so only the order of discovery reaches a generated name.
	**/
	function copyIndex(expression:TypedExpr, owner:PreparedBodyFunction):Int {
		final position = positionKey(expression, owner);
		var copies = copiesByPosition.get(position);
		if (copies == null) {
			copies = [];
			copiesByPosition.set(position, copies);
		}
		final text = TypedExprTools.toString(expression);
		final known = copies.indexOf(text);
		return known >= 0 ? known : copies.push(text) - 1;
	}

	static function isRestType(type:Type):Bool
		return switch TypeTools.follow(type) {
			case TAbstract(reference, _) if (reference.get().pack.join(".") == "haxe" && reference.get().name == "Rest"): true;
			case _: false;
		};

	static function isFunctionType(type:Type):Bool
		return switch TypeTools.follow(type) {
			case TFun(_, _): true;
			case _: false;
		};

	function reject<T>(owner:PreparedBodyFunction, position:Position, node:String):T {
		final source = HaxeSourceSpan.fromPosition(position, owner.sourcePath);
		throw new CBodyLoweringError(HxcIRDiagnostic.unsupportedTypedAstNode(Std.string(context.profile), node,
			("function " + owner.declarationPath + "." + owner.displayName + " body"), source),
			position);
	}
}

/** One exact direct-call edge that can carry a source record identity. */
private typedef MutableAggregateBorrowForward = {
	final sourceParameterId:Int;
	final targetFunctionId:String;
	final targetParameterId:Int;
}

/** Source facts for one function before any ABI-dependent symbol is requested. */
private typedef MutableAggregateBorrowFunctionInfo = {
	final input:CBodyFunctionInput;
	final id:String;
	final body:TypedExpr;
	final parameterIds:Array<Int>;
	final aliases:Map<Int, Int>;
	final required:Map<Int, Bool>;
	final escapes:Map<Int, TypedExpr>;
	final forwards:Array<MutableAggregateBorrowForward>;
}

/**
	Settle mutable-record pointer parameters before function symbols are registered.

	A field write seeds the grow-only analysis. Exact direct calls propagate that
	requirement back to their callers, including recursive cycles. Transparent
	local aliases belong to the same source identity. Any use that can outlive an
	exact synchronous call stops with a source-positioned diagnostic.
**/
private class MutableAggregateBorrowPlanner {
	public static function plan(context:CompilationContext, inputs:Array<CBodyFunctionInput>, dispatch:CBodyDispatchGraph):Map<String, Map<Int, Bool>> {
		final byId:Map<String, MutableAggregateBorrowFunctionInfo> = [];
		final ordered:Array<MutableAggregateBorrowFunctionInfo> = [];
		for (input in inputs) {
			final functionValue = switch input.expression.expr {
				case TFunction(value): value;
				case _: continue;
			};
			final aliases:Map<Int, Int> = [];
			final parameterIds = functionValue.args.map(argument -> argument.v.id);
			for (argument in functionValue.args)
				if (isAnonymousRecordType(argument.v.t))
					aliases.set(argument.v.id, argument.v.id);
			final info:MutableAggregateBorrowFunctionInfo = {
				input: input,
				id: CBodyLowering.functionInputId(input),
				body: functionValue.expr,
				parameterIds: parameterIds,
				aliases: aliases,
				required: [],
				escapes: [],
				forwards: []
			};
			byId.set(info.id, info);
			ordered.push(info);
		}

		for (info in ordered)
			discoverAliases(info.body, info.aliases);
		for (info in ordered)
			discoverFacts(context, info, byId, dispatch);

		final reverseForwards:Map<String, Array<{info:MutableAggregateBorrowFunctionInfo, sourceId:Int}>> = [];
		for (info in ordered)
			for (forward in info.forwards) {
				final key = borrowKey(forward.targetFunctionId, forward.targetParameterId);
				var incoming = reverseForwards.get(key);
				if (incoming == null) {
					incoming = [];
					reverseForwards.set(key, incoming);
				}
				incoming.push({info: info, sourceId: forward.sourceParameterId});
			}
		final pending:Array<{info:MutableAggregateBorrowFunctionInfo, sourceId:Int}> = [];
		for (info in ordered)
			for (sourceId in sortedRequiredIds(info))
				pending.push({info: info, sourceId: sourceId});
		var pendingIndex = 0;
		while (pendingIndex < pending.length) {
			final settled = pending[pendingIndex++];
			final incoming = reverseForwards.get(borrowKey(settled.info.id, settled.sourceId));
			if (incoming == null)
				continue;
			for (predecessor in incoming)
				if (!predecessor.info.required.exists(predecessor.sourceId)) {
					predecessor.info.required.set(predecessor.sourceId, true);
					pending.push(predecessor);
				}
		}

		final result:Map<String, Map<Int, Bool>> = [];
		for (info in ordered) {
			for (parameterId in sortedRequiredIds(info)) {
				final escape = info.escapes.get(parameterId);
				if (escape != null)
					reject(context, info.input, escape, 'TLocal(parameter.$parameterId:mutable-record-identity-escapes-direct-call)');
			}
			result.set(info.id, info.required);
		}
		return result;
	}

	/** Build one collision-free lookup key for a direct parameter identity. */
	static function borrowKey(functionId:String, parameterId:Int):String
		return '$functionId\x00$parameterId';

	/** Keep diagnostics and queue seeds stable across map iteration orders. */
	static function sortedRequiredIds(info:MutableAggregateBorrowFunctionInfo):Array<Int> {
		final result = [for (parameterId in info.required.keys()) parameterId];
		result.sort((left, right) -> left - right);
		return result;
	}

	/** Build exact local-alias components in source order and ignore nested bodies. */
	static function discoverAliases(expression:TypedExpr, aliases:Map<Int, Int>):Void {
		switch expression.expr {
			case TFunction(_):
			case TVar(variable, initializer):
				if (initializer != null) {
					discoverAliases(initializer, aliases);
					final root = directAliasRoot(initializer, aliases);
					if (root != null) {
						aliases.set(variable.id, root);
					} else if (isAnonymousRecordType(variable.t)) {
						aliases.set(variable.id, variable.id);
					}
				}
			case _:
				TypedExprTools.iter(expression, nested -> discoverAliases(nested, aliases));
		}
	}

	/** Find writes, forwarding edges, and uses that can keep one identity. */
	static function discoverFacts(context:CompilationContext, info:MutableAggregateBorrowFunctionInfo, byId:Map<String, MutableAggregateBorrowFunctionInfo>,
			dispatch:CBodyDispatchGraph):Void {
		function markEscape(root:Null<Int>, expression:TypedExpr):Void
			if (root != null && !info.escapes.exists(root))
				info.escapes.set(root, expression);

		function visit(expression:TypedExpr):Void {
			switch expression.expr {
				case TFunction(_):
					final captured = firstReferencedRoot(expression, info.aliases);
					markEscape(captured, expression);
				case TBinop(OpAssign, left, right):
					final fieldRoot = mutableFieldRoot(left, info.aliases);
					if (fieldRoot != null)
						info.required.set(fieldRoot, true);
					markEscape(directAliasRoot(left, info.aliases), left);
					markEscape(directAliasRoot(right, info.aliases), right);
					visit(left);
					visit(right);
				case TBinop(OpAssignOp(_), left, right):
					final fieldRoot = mutableFieldRoot(left, info.aliases);
					if (fieldRoot != null)
						info.required.set(fieldRoot, true);
					markEscape(directAliasRoot(left, info.aliases), left);
					visit(left);
					visit(right);
				case TUnop(OpIncrement, _, target) | TUnop(OpDecrement, _, target):
					final fieldRoot = mutableFieldRoot(target, info.aliases);
					if (fieldRoot != null)
						info.required.set(fieldRoot, true);
					visit(target);
				case TReturn(value) if (value != null):
					markEscape(directAliasRoot(value, info.aliases), value);
					visit(value);
				case TThrow(value):
					markEscape(directAliasRoot(value, info.aliases), value);
					visit(value);
				case TCall(callee, arguments):
					final argumentRoots = arguments.map(argument -> directAliasRoot(argument, info.aliases));
					final hasTrackedIdentity = Lambda.exists(argumentRoots, root -> root != null);
					final target = hasTrackedIdentity ? directTarget(context, info, expression.pos, callee, arguments, byId, dispatch) : null;
					for (index => argument in arguments) {
						final root = argumentRoots[index];
						if (root != null) {
							if (target == null || index >= target.parameterIds.length) {
								markEscape(root, argument);
							} else {
								info.forwards.push({
									sourceParameterId: root,
									targetFunctionId: target.id,
									targetParameterId: target.parameterIds[index]
								});
							}
						}
						visit(argument);
					}
					visit(callee);
				case TObjectDecl(fields):
					for (field in fields) {
						markEscape(directAliasRoot(field.expr, info.aliases), field.expr);
						visit(field.expr);
					}
				case TArrayDecl(values):
					for (value in values) {
						markEscape(directAliasRoot(value, info.aliases), value);
						visit(value);
					}
				case TVar(_, initializer):
					if (initializer != null)
						visit(initializer);
				case _:
					TypedExprTools.iter(expression, visit);
			}
		}
		visit(info.body);
	}

	/** Resolve a direct local spelling to its root parameter identity. */
	static function directAliasRoot(expression:TypedExpr, aliases:Map<Int, Int>):Null<Int>
		return switch expression.expr {
			case TLocal(variable): aliases.get(variable.id);
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): directAliasRoot(inner, aliases);
			case _: null;
		};

	/** Recognize the closed anonymous source shape that can own stable storage. */
	static function isAnonymousRecordType(type:Type):Bool
		return switch TypeTools.follow(type) {
			case TAnonymous(_): true;
			case _: false;
		};

	/** Admit one immediate anonymous field below an exact identity component. */
	static function mutableFieldRoot(expression:TypedExpr, aliases:Map<Int, Int>):Null<Int>
		return switch expression.expr {
			case TField(receiver, FAnon(_)): directAliasRoot(receiver, aliases);
			case TParenthesis(inner) | TMeta(_, inner): mutableFieldRoot(inner, aliases);
			case _: null;
		};

	/** Find one captured alias without treating nested declarations as new owners. */
	static function firstReferencedRoot(expression:TypedExpr, aliases:Map<Int, Int>):Null<Int> {
		var found:Null<Int> = null;
		function visit(value:TypedExpr):Void {
			if (found != null)
				return;
			switch value.expr {
				case TLocal(variable):
					found = aliases.get(variable.id);
				case _:
					TypedExprTools.iter(value, visit);
			}
		}
		visit(expression);
		return found;
	}

	/** Reuse the authoritative dispatch decision for one exact instance call. */
	static function directTarget(context:CompilationContext, caller:MutableAggregateBorrowFunctionInfo, callPosition:Position, callee:TypedExpr,
			arguments:Array<TypedExpr>, byId:Map<String, MutableAggregateBorrowFunctionInfo>,
			dispatch:CBodyDispatchGraph):Null<MutableAggregateBorrowFunctionInfo> {
		return switch callee.expr {
			case TField(_, FStatic(classReference, fieldReference)):
				final owner = classReference.get();
				final field = fieldReference.get();
				final baseId = CBodyLowering.functionId(owner.pack.concat([owner.name]).join("."), field.name);
				if (!hasReachableFunctionBase(byId, baseId))
					return null;
				final targetId = CGenericCallResolver.resolve(baseId, field.type, field.params, callee.t, arguments.map(argument -> argument.t),
					caller.input.specialization, context.profile, callee.pos, (position, node) -> rejectAt(context, caller.input, position, node))
					.instanceId();
				byId.get(targetId);
			case TField(receiver, FInstance(owner, _, fieldReference)):
				final field = fieldReference.get();
				final declaration = CBodyDispatchCatalog.declaringClass(owner, fieldReference);
				final planned = dispatch.callFor(caller.id, HaxeSourceSpan.fromPosition(callPosition, caller.input.sourcePath));
				if (planned != null) {
					switch planned.kind {
						case CBDDirect(targetFunctionId, _): byId.get(targetFunctionId);
						case CBDVirtual(_, _) | CBDInterface(_, _): null;
					}
				} else if (declaration.get().params.length != 0
					|| CBodyDispatchCatalog.directReason(receiver, declaration, field) == null) {
					null;
				} else {
					final baseId = CBodyDispatchCatalog.methodIdForAccess(owner, fieldReference);
					final targetId = CGenericCallResolver.resolve(baseId, field.type, field.params, callee.t, arguments.map(argument -> argument.t),
						caller.input.specialization, context.profile, callee.pos, (position, node) -> rejectAt(context, caller.input, position, node))
						.instanceId();
					byId.get(targetId);
				}
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _):
				directTarget(context, caller, callPosition, inner, arguments, byId, dispatch);
			case _: null;
		};
	}

	/** Resolve only functions selected by the authoritative reachable graph. */
	static function hasReachableFunctionBase(byId:Map<String, MutableAggregateBorrowFunctionInfo>, baseId:String):Bool {
		if (byId.exists(baseId))
			return true;
		for (candidate in byId) {
			final specialization = candidate.input.specialization;
			if (specialization != null && specialization.baseFunctionId == baseId)
				return true;
		}
		return false;
	}

	/** Report one unsupported identity lifetime at its authored source position. */
	static function reject<T>(context:CompilationContext, input:CBodyFunctionInput, expression:TypedExpr, node:String):T {
		return rejectAt(context, input, expression.pos, node);
	}

	/** Report a resolver failure when only the exact compiler position remains. */
	static function rejectAt<T>(context:CompilationContext, input:CBodyFunctionInput, position:Position, node:String):T {
		final source = HaxeSourceSpan.fromPosition(position, input.sourcePath);
		throw new CBodyLoweringError(HxcIRDiagnostic.unsupportedTypedAstNode(Std.string(context.profile), node,
			("function " + input.declarationPath + "." + input.fieldName + " mutable-record borrow plan"), source),
			position);
	}
}

private class FunctionPreparer {
	final context:CompilationContext;
	final input:CBodyFunctionInput;
	final aggregateRegistry:CBodyAggregateRegistry;
	final functionContext:String;
	final mutableAggregateBorrowParameterIds:Map<Int, Bool>;

	public function new(context:CompilationContext, input:CBodyFunctionInput, aggregateRegistry:CBodyAggregateRegistry,
			?mutableAggregateBorrowParameterIds:Map<Int, Bool>) {
		this.context = context;
		this.input = input;
		this.aggregateRegistry = aggregateRegistry;
		this.functionContext = ("function " + input.declarationPath + "." + input.fieldName + " signature");
		this.mutableAggregateBorrowParameterIds = mutableAggregateBorrowParameterIds == null ? [] : mutableAggregateBorrowParameterIds;
	}

	public function prepare():PreparedBodyFunction {
		final functionValue = switch input.expression.expr {
			case TFunction(value): value;
			case _: unsupported(input.expression.pos, FunctionBuilder.nodeName(input.expression));
		};
		final declaredSignature = switch TypeTools.follow(CBodyLowering.applyFunctionType(input, input.fieldType)) {
			case TFun(arguments, result): {arguments: arguments, result: result};
			case _: unsupported(input.expression.pos, "TFunction(field-type-not-function)");
		};
		final declaredArguments = declaredSignature.arguments;
		if (declaredArguments.length != functionValue.args.length) {
			unsupported(input.expression.pos,
				("TFunction(signature-argument-count="
					+ declaredArguments.length
					+ ",body-argument-count="
					+ functionValue.args.length
					+ ")"));
		}

		final parameters:Array<PreparedParameter> = [];
		final parameterRequests:Map<String, CSymbolRequest> = [];
		// Ordinary functions admit immutable local aliases: the forwarding
		// refiner below follows the same aliases (haxe_c-s0bp).
		final borrowSummary = new CBodyParameterBorrowSummary(functionValue, LocalAliases);
		for (index in 0...functionValue.args.length) {
			final argument = functionValue.args[index];
			final declared = declaredArguments[index];
			if (isRestType(argument.v.t)) {
				unsupported(input.expression.pos, ("TFunction(rest-argument:" + argument.v.name + ")"));
			}
			if (declared.opt && argument.value == null)
				unsupported(input.expression.pos, ("TFunction(optional-argument-without-typed-default:" + argument.v.name + ")"));
			var mapping = admittedValueType(declared.t, input.expression.pos, ("TFunction(argument:" + argument.v.name + ")"));
			if (mapping.irType == IRTVoid) {
				unsupported(input.expression.pos, ("TFunction(argument:" + argument.v.name + ":Void)"));
			}
			final hasMethodSpecialization = input.specialization != null && input.specialization.methodArguments.length != 0;
			final hasExactCallbackBody = !hasMethodSpecialization && (input.instanceOwner == null || input.instanceOwner.get().isFinal);
			if (mapping.kind.match(CBVKFunction(_, _))
				&& hasExactCallbackBody
				&& parameterIsSynchronousCallback(functionValue.expr, argument.v.id))
				mapping = aggregateRegistry.requireStackClosureCarrier(mapping, input.modulePath, input.sourcePath, input.expression.pos, reject,
					("TFunction(argument:" + argument.v.name + ":stack-closure-carrier)"));
			if (mapping.spanElement() != null) {
				// A final class has no subclasses, so this method can only use the
				// compiler-known body prepared here. That makes a span parameter a
				// short-lived borrow for one direct call, just like a static helper.
				// Keep overridable instance methods closed: an unknown override could
				// retain the pointer after its caller-owned storage has gone away.
				if (input.instanceOwner != null && !input.instanceOwner.get().isFinal) {
					unsupported(input.expression.pos, ("TFunction(argument:" + argument.v.name + ":borrowed-span-requires-static-function)"));
				}
				if (hasMethodSpecialization) {
					unsupported(input.expression.pos, ("TFunction(argument:" + argument.v.name + ":borrowed-span-generic-specialization-not-admitted)"));
				}
			}
			final parameterId = 'parameter.$index';
			final declarationPosition = input.declarationPosition == null ? input.expression.pos : input.declarationPosition;
			final source = HaxeSourceSpan.fromPosition(declarationPosition, input.sourcePath);
			final mutableAggregateBorrow = this.mutableAggregateBorrowParameterIds.exists(argument.v.id);
			if (mutableAggregateBorrow) {
				if (mapping.aggregateValue() == null)
					unsupported(input.expression.pos, ("TFunction(argument:" + argument.v.name + ":mutable-borrow-requires-exact-record)"));
				if (hasMethodSpecialization)
					unsupported(input.expression.pos, ("TFunction(argument:" + argument.v.name + ":mutable-borrow-generic-specialization-not-admitted)"));
				if (input.instanceOwner != null && !input.instanceOwner.get().isFinal)
					unsupported(input.expression.pos, ("TFunction(argument:" + argument.v.name + ":mutable-borrow-requires-static-or-final-method)"));
				if (argument.value != null)
					unsupported(input.expression.pos, ("TFunction(argument:" + argument.v.name + ":mutable-borrow-default-not-admitted)"));
			}
			final callBoundedReference = !mutableAggregateBorrow && (mapping.classValue() != null || mapping.containsInterfaceReference());
			final parameterType = mutableAggregateBorrow ? IRTPointer(mapping.irType, false) : mapping.irType;
			parameters.push({
				compilerId: argument.v.id,
				ir: {id: parameterId, type: parameterType, source: source},
				mapping: mapping,
				passing: mutableAggregateBorrow ? PPMutableAggregateBorrow : PPValue,
				// A direct static function can borrow either a concrete class
				// pointer or a class-plus-table interface value when its typed body
				// proves the reference never leaves the call. This lets ordinary
				// Haxe pass a stack-constructed final object through an interface
				// without pretending the callee owns or retains it.
				borrowedReference: callBoundedReference && borrowSummary.canBorrow(argument.v.id),
				defaultValue: argument.value
			});
		}
		final borrowedSpanReturn = if (isBorrowedSpanType(declaredSignature.result)) {
			if (borrowedSpanIsMutable(declaredSignature.result))
				unsupported(input.expression.pos, "TFunction(return-type:mutable-borrowed-span-escape)");
			final owner = input.instanceOwner;
			if (owner == null || !owner.get().isFinal)
				unsupported(input.expression.pos, "TFunction(return-type:borrowed-span-requires-final-instance-method)");
			if (input.specialization != null && input.specialization.methodArguments.length != 0)
				unsupported(input.expression.pos, "TFunction(return-type:borrowed-span-generic-specialization-not-admitted)");
			IRBSRReceiverField("parameter.self");
		} else {
			null;
		};
		final returnMapping = admittedValueType(declaredSignature.result, input.expression.pos, "TFunction(return-type)");
		final returnEnum = returnMapping.enumValue();
		final instanceOwner = input.instanceOwner;
		var selfParameter:Null<PreparedParameter> = null;
		if (instanceOwner != null) {
			final ownerArguments = input.specialization == null ? [] : input.specialization.ownerArguments.map(argument -> argument.type);
			if (instanceOwner.get().params.length != ownerArguments.length)
				unsupported(input.expression.pos, ("TFunction(instance-owner-generic:" + input.declarationPath + ")"));
			final selfType = admittedValueType(TInst(instanceOwner, ownerArguments), input.expression.pos, "TFunction(instance-self-type)");
			final selfClass = selfType.classValue();
			if (selfClass == null)
				unsupported(input.expression.pos, "TFunction(instance-self-not-concrete-class)");
			final selfMapping = CBodyValueType.classReference(selfClass, true);
			selfParameter = {
				compilerId: -1,
				ir: {
					id: "parameter.self",
					type: selfMapping.irType,
					source: HaxeSourceSpan.fromPosition(input.declarationPosition == null ? input.expression.pos : input.declarationPosition, input.sourcePath)
				},
				mapping: selfMapping,
				passing: PPValue,
				borrowedReference: !selfClass.managedByCollector,
				defaultValue: null
			};
		}
		final signatureParameters = parameters.copy();
		if (selfParameter != null)
			signatureParameters.unshift(selfParameter);
		final overloadSignature = signatureParameters.length == 0 ? [] : signatureParameters.map(parameter -> switch parameter.passing {
			case PPValue: valueTypeKey(parameter.ir.type);
			case PPMutableAggregateBorrow: ("mutable-record-borrow:" + parameter.mapping.cSpelling);
		});
		final specializationArguments = input.specialization == null ? [] : input.specialization.arguments.map(argument -> argument.key);
		final readableName = input.readableDeclarationPath == null ? null : input.readableDeclarationPath.split(".").concat([input.fieldName]);
		final functionRequest = new CSymbolRequest(CSKMethod, input.declarationPath.split(".").concat([input.fieldName]), CNSOrdinary("translation-unit"),
			CSVInternal, null, overloadSignature, specializationArguments, null, readableName);
		context.symbols.register(functionRequest);
		if (selfParameter != null) {
			final request = new CSymbolRequest(CSKLocal, input.declarationPath.split(".").concat([input.fieldName, "self"]),
				CNSOrdinary(functionRequest.stableKey()), CSVInternal, null, [], [], 0);
			context.symbols.register(request);
			parameterRequests.set(selfParameter.ir.id, request);
		}
		for (index in 0...parameters.length) {
			final parameter = parameters[index];
			final argument = functionValue.args[index];
			final request = new CSymbolRequest(CSKLocal, input.declarationPath.split(".").concat([input.fieldName, argument.v.name]),
				CNSOrdinary(functionRequest.stableKey()), CSVInternal, null, [], [], index + (selfParameter == null ? 0 : 1));
			context.symbols.register(request);
			parameterRequests.set(parameter.ir.id, request);
		}
		final mutableAggregateIdentityIds = [for (compilerId in this.mutableAggregateBorrowParameterIds.keys()) compilerId];
		mutableAggregateIdentityIds.sort((left, right) -> left - right);
		return {
			modulePath: input.modulePath,
			declarationPath: input.declarationPath,
			sourcePath: input.sourcePath,
			displayName: CBodyLowering.functionInputDisplayName(input),
			fieldName: input.fieldName,
			specialization: input.specialization,
			sourceExpression: input.expression,
			sourcePosition: input.declarationPosition == null ? input.expression.pos : input.declarationPosition,
			sourcePositionOverrides: input.sourcePositionOverrides == null ? [] : input.sourcePositionOverrides,
			functionSourcePlan: input.functionSourcePlan,
			bodyExpression: functionValue.expr,
			role: PBRFunction,
			irId: CBodyLowering.functionInputId(input),
			parameters: signatureParameters,
			returnMapping: returnMapping,
			borrowedSpanReturn: borrowedSpanReturn,
			functionRequest: functionRequest,
			parameterRequests: parameterRequests,
			mutableAggregateIdentityIds: mutableAggregateIdentityIds,
			closureEnvironment: null
		};
	}

	function admittedValueType(type:Type, position:Position, node:String):CBodyValueType
		return aggregateRegistry.valueType(type, position, input.modulePath, input.sourcePath, reject, node);

	function reject(position:Position, node:String):Void
		unsupported(position, node);

	function unsupported<T>(position:Position, node:String):T {
		final source = HaxeSourceSpan.fromPosition(position, input.sourcePath);
		throw new CBodyLoweringError(HxcIRDiagnostic.unsupportedTypedAstNode(Std.string(context.profile), node, functionContext, source), position);
	}

	static function isRestType(type:Type):Bool {
		return switch type {
			case TAbstract(reference, _): final abstractType = reference.get(); abstractType.name == "Rest" && (abstractType.pack.join(".") == "haxe"
					|| abstractType.pack.join(".") == "haxe.extern");
			case TType(reference, parameters):
				final definition = reference.get();
				if (definition.name == "Rest" && definition.pack.join(".") == "haxe.extern") {
					true;
				} else {
					isRestType(TypeTools.applyTypeParameters(definition.type, definition.params, parameters));
				}
			case TMono(reference):
				final resolved = reference.get();
				resolved == null ? false : isRestType(resolved);
			case TLazy(resolve): isRestType(resolve());
			case _: false;
		};
	}

	static function isBorrowedSpanType(type:Type):Bool {
		return switch type {
			case TAbstract(reference, _): final abstractType = reference.get(); abstractType.pack.join(".") == "c" && (abstractType.name == "Span"
					|| abstractType.name == "ConstSpan");
			case TType(reference, parameters):
				final definition = reference.get();
				isBorrowedSpanType(TypeTools.applyTypeParameters(definition.type, definition.params, parameters));
			case TMono(reference):
				final resolved = reference.get();
				resolved == null ? false : isBorrowedSpanType(resolved);
			case TLazy(resolve): isBorrowedSpanType(resolve());
			case _: false;
		};
	}

	/** Distinguish the mutable `Span` return, which this lifetime slice rejects. */
	static function borrowedSpanIsMutable(type:Type):Bool {
		return switch type {
			case TAbstract(reference, _): final abstractType = reference.get(); abstractType.pack.join(".") == "c" && abstractType.name == "Span";
			case TType(reference, parameters):
				final definition = reference.get();
				borrowedSpanIsMutable(TypeTools.applyTypeParameters(definition.type, definition.params, parameters));
			case TMono(reference):
				final resolved = reference.get();
				resolved == null ? false : borrowedSpanIsMutable(resolved);
			case TLazy(resolve): borrowedSpanIsMutable(resolve());
			case _: false;
		};
	}

	/**
		Prove that a function parameter can only run before its call returns.

		Every occurrence must be the callee of a direct `parameter(arguments...)`
		expression. Storing, returning, forwarding, comparing, or capturing the
		value fails the proof. This deliberately small rule is what permits a
		caller to place captured storage on its own stack: the callee has no typed
		operation with which to retain the closure after the direct call.
	**/
	public static function parameterIsSynchronousCallback(body:TypedExpr, compilerId:Int):Bool {
		var safe = true;
		var callCount = 0;
		function visit(expression:TypedExpr):Void {
			if (!safe)
				return;
			switch expression.expr {
				case TCall(callee, arguments) if (isDirectParameterValue(callee, compilerId)):
					callCount++;
					for (argument in arguments)
						visit(argument);
				case TFunction(_) if (referencesParameter(expression, compilerId)):
					safe = false;
				case TLocal(variable) if (variable.id == compilerId):
					safe = false;
				case _:
					TypedExprTools.iter(expression, visit);
			}
		}
		visit(body);
		return safe && callCount > 0;
	}

	/**
		Prove that every escaping use of an interface parameter is `this.field = value`.

		A self-field store gives the representation planner one concrete ownership
		boundary: the constructed object traces the interface's object pointer.
		Aliases, returns, throws, closures, and storage through another object do not
		have that proof and remain rejected. Ordinary reads, receiver calls, and
		forwarding to a separately checked direct call stay permitted. A direct
		constructor argument is also forwarding: its exact prepared signature later
		proves whether the child borrows or retains the same managed interface value.
	**/
	public static function parameterRetainedOnlyBySelfField(body:TypedExpr, compilerId:Int):Bool {
		var safe = true;
		var retained = false;
		var forwardedToConstructor = false;
		function visit(expression:TypedExpr):Void {
			if (!safe)
				return;
			switch expression.expr {
				case TVar(_, initializer) if (initializer != null && isDirectParameterValue(initializer, compilerId)):
					safe = false;
				case TBinop(OpAssign, left, right) if (isDirectParameterValue(right, compilerId)):
					if (isThisInstanceField(left)) {
						retained = true;
						visit(left);
					} else {
						safe = false;
					}
					return;
				case TReturn(value) if (value != null && isDirectParameterValue(value, compilerId)):
					safe = false;
				case TThrow(value) if (isDirectParameterValue(value, compilerId)):
					safe = false;
				case TNew(_, _, arguments):
					for (argument in arguments) {
						if (isDirectParameterValue(argument, compilerId))
							forwardedToConstructor = true;
						else
							visit(argument);
					}
					return;
				case TFunction(_) if (referencesParameter(expression, compilerId)):
					safe = false;
				case _:
			}
			if (safe)
				TypedExprTools.iter(expression, visit);
		}
		visit(body);
		return safe && (retained || forwardedToConstructor);
	}

	/** Recognize the typed left side of an assignment to the object being built. */
	static function isThisInstanceField(expression:TypedExpr):Bool {
		return switch expression.expr {
			case TField(owner, FInstance(_, _, _)): isThisValue(owner);
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): isThisInstanceField(inner);
			case _: false;
		};
	}

	static function isThisValue(expression:TypedExpr):Bool {
		return switch expression.expr {
			case TConst(TThis): true;
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): isThisValue(inner);
			case _: false;
		};
	}

	/** True when this expression's value is the parameter itself, not a field/call result. */
	public static function isDirectParameterValue(expression:TypedExpr, compilerId:Int):Bool {
		return directBorrowParameterValue(expression, compilerId);
	}

	static function referencesParameter(expression:TypedExpr, compilerId:Int):Bool {
		var found = false;
		function visit(value:TypedExpr):Void {
			if (found)
				return;
			switch value.expr {
				case TLocal(variable) if (variable.id == compilerId):
					found = true;
				case _:
					TypedExprTools.iter(value, visit);
			}
		}
		visit(expression);
		return found;
	}

	static function valueTypeKey(type:HxcIRTypeRef):String {
		return switch type {
			case IRTBool: "bool";
			case IRTInt(width, signed): ("" + (signed ? "i" : "u") + width);
			case IRTAbiInteger(kind): 'abi:$kind';
			case IRTFloat(width): 'f$width';
			case IRTString: "string-utf8-static-view";
			case IRTManagedString: "string-utf8-managed-view";
			case IRTCString: "cstring-borrowed-literal";
			case IRTCallScopedCString: "cstring-call-borrow";
			case IRTMutableCStringBuffer: "mutable-cstring-buffer-call-borrow";
			case IRTSpan(element, mutable): ("span:" + (mutable ? "mutable" : "const") + "<" + (valueTypeKey(element)) + ">");
			case IRTVoid: "void";
			case IRTInstance(instanceId): 'instance:$instanceId';
			case IRTPointer(IRTInstance(instanceId), nullable): ("class-reference:" + (nullable ? "nullable" : "nonnull") + ":" + instanceId);
			case IRTNullable(inner, representation): ("nullable:" + representation + "<" + (valueTypeKey(inner)) + ">");
			case IRTFunction(parameters, result): ("function(" + (parameters.map(valueTypeKey).join(",")) + ")->" + (valueTypeKey(result)));
			case IRTDynamic: "dynamic";
			case _:
				throw new CBodyEmissionError(("function signature contains non-admitted HxcIR type `" + (Std.string(type)) + "`"));
		};
	}
}

private typedef BorrowForwardTarget = {
	final target:PreparedBodyFunction;
	final explicitParameterOffset:Int;
}

/**
	Propagates exact direct-call ownership requirements back to their callers.

	The first syntax pass can prove that a parameter is not returned, stored,
	thrown, captured, or handed to a constructor in its own body. A direct helper
	may still require an owning argument because *its* body retains the reference.
	This fixed point revokes the caller's borrow in that case. Revocation can move
	through several helpers, and it never turns an owning parameter into a borrow.
**/
private class BorrowContractRefiner {
	/** Settle all direct function and method parameters before representation planning. */
	public static function refine(functions:Array<PreparedBodyFunction>, byId:Map<String, PreparedBodyFunction>):Void {
		final inputs:Array<CBodyBorrowFunction> = [];
		for (fn in functions) {
			final refinable = fn.role == PBRFunction;
			var borrowsAny = false;
			for (parameter in fn.parameters)
				if (parameter.borrowedReference)
					borrowsAny = true;
			// The initial summary admitted immutable local aliases for these
			// functions, so passing an alias must count as forwarding its
			// parameter. Only functions with a borrowed parameter are scanned.
			final aliases = refinable
				&& borrowsAny ? CBodyParameterBorrowSummary.collectParameterAliases(fn.bodyExpression, [for (parameter in fn.parameters) parameter.compilerId])
					.roots : null;
			inputs.push({
				id: fn.irId,
				body: fn.bodyExpression,
				parameters: [
					for (parameter in fn.parameters)
						{compilerId: parameter.compilerId, borrowed: parameter.borrowedReference}
				],
				refinable: refinable,
				parameterAliases: aliases
			});
		}
		final result = refineBorrowing(inputs, callee -> {
			final target = directForwardTarget(callee, byId);
			return target == null ? null : {functionId: target.target.irId, parameterOffset: target.explicitParameterOffset};
		});
		for (index in 0...functions.length) {
			final fn = functions[index];
			final flags = result.borrowedByFunction.get(fn.irId);
			if (flags == null)
				throw new CBodyEmissionError("borrow-contract refinement lost a prepared function");
			var changed = false;
			for (parameterIndex in 0...fn.parameters.length)
				if (flags[parameterIndex] != fn.parameters[parameterIndex].borrowedReference) {
					changed = true;
					break;
				}
			if (!changed)
				continue;
			final parameters:Array<PreparedParameter> = [];
			for (parameterIndex in 0...fn.parameters.length) {
				final parameter = fn.parameters[parameterIndex];
				parameters.push({
					compilerId: parameter.compilerId,
					ir: parameter.ir,
					mapping: parameter.mapping,
					passing: parameter.passing,
					borrowedReference: flags[parameterIndex],
					defaultValue: parameter.defaultValue
				});
			}
			final replacement = copyWithParameters(fn, parameters);
			functions[index] = replacement;
			byId.set(replacement.irId, replacement);
		}
	}

	/**
		Resolve only non-generic calls whose exact body is already compiler-known.

		Instance methods use the same private/final/non-virtual proof as call lowering.
		Their prepared signature begins with the implicit receiver, so explicit Haxe
		argument zero maps to prepared parameter one. Unknown virtual, interface, and
		indirect calls deliberately return null and revoke the caller's borrow.
	**/
	static function directForwardTarget(callee:TypedExpr, byId:Map<String, PreparedBodyFunction>):Null<BorrowForwardTarget> {
		return switch callee.expr {
			case TField(_, FStatic(classReference, fieldReference)):
				final owner = classReference.get();
				final field = fieldReference.get();
				final target = field.params.length == 0 ? byId.get(CBodyLowering.functionId(owner.pack.concat([owner.name]).join("."), field.name)) : null;
				target == null ? null : {target: target, explicitParameterOffset: 0};
			case TField(receiver, FInstance(owner, _, fieldReference)):
				final field = fieldReference.get();
				final declaration = CBodyDispatchCatalog.declaringClass(owner, fieldReference);
				final direct = field.params.length == 0 && CBodyDispatchCatalog.directReason(receiver, declaration, field) != null;
				final target = direct ? byId.get(CBodyDispatchCatalog.methodIdForAccess(owner, fieldReference)) : null;
				target == null ? null : {target: target, explicitParameterOffset: 1};
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): directForwardTarget(inner, byId);
			case _: null;
		};
	}

	/** Rebuild one immutable prepared record with its settled parameter contracts. */
	static function copyWithParameters(fn:PreparedBodyFunction, parameters:Array<PreparedParameter>):PreparedBodyFunction
		return {
			modulePath: fn.modulePath,
			declarationPath: fn.declarationPath,
			sourcePath: fn.sourcePath,
			displayName: fn.displayName,
			fieldName: fn.fieldName,
			specialization: fn.specialization,
			sourceExpression: fn.sourceExpression,
			sourcePosition: fn.sourcePosition,
			sourcePositionOverrides: fn.sourcePositionOverrides,
			functionSourcePlan: fn.functionSourcePlan,
			bodyExpression: fn.bodyExpression,
			role: fn.role,
			irId: fn.irId,
			parameters: parameters,
			returnMapping: fn.returnMapping,
			borrowedSpanReturn: fn.borrowedSpanReturn,
			functionRequest: fn.functionRequest,
			parameterRequests: fn.parameterRequests,
			mutableAggregateIdentityIds: fn.mutableAggregateIdentityIds,
			closureEnvironment: fn.closureEnvironment
		};
}

private class ConstructorPreparer {
	final context:CompilationContext;
	final input:CBodyConstructorInput;
	final aggregateRegistry:CBodyAggregateRegistry;
	final functionContext:String;

	public function new(context:CompilationContext, input:CBodyConstructorInput, aggregateRegistry:CBodyAggregateRegistry) {
		this.context = context;
		this.input = input;
		this.aggregateRegistry = aggregateRegistry;
		this.functionContext = ("constructor " + input.declarationPath + " signature");
	}

	public function prepareSignature():PreparedConstructorSignature {
		final functionValue = switch input.expression.expr {
			case TFunction(value): value;
			case _: unsupported(input.expression.pos, FunctionBuilder.nodeName(input.expression));
		};
		final declaredSignature = switch TypeTools.follow(input.specialization == null ? input.fieldType : input.specialization.apply(input.fieldType)) {
			case TFun(arguments, result): {arguments: arguments, result: result};
			case _: unsupported(input.expression.pos, "TFunction(constructor-field-type-not-function)");
		};
		if (declaredSignature.arguments.length != functionValue.args.length) {
			unsupported(input.expression.pos,
				("TFunction(constructor-signature-argument-count=" + declaredSignature.arguments.length + ",body-argument-count="
					+ functionValue.args.length + ")"));
		}
		final returnMapping = admittedValueType(declaredSignature.result, input.expression.pos, "TFunction(constructor-return-type)");
		if (returnMapping.irType != IRTVoid)
			unsupported(input.expression.pos, "TFunction(constructor-return-type-not-Void)");

		final classMapping = admittedValueType(TInst(input.classReference, input.classParameters), input.expression.pos, "TFunction(constructor-owner-type)");
		final classValue = classMapping.classValue();
		if (classValue == null)
			return unsupported(input.expression.pos, "TFunction(constructor-owner-not-concrete-class)");
		final selfMapping = CBodyValueType.classReference(classValue, false);
		final arguments:Array<PreparedParameter> = [];
		final borrowSummary = new CBodyParameterBorrowSummary(functionValue);
		for (index in 0...functionValue.args.length) {
			final argument = functionValue.args[index];
			final declared = declaredSignature.arguments[index];
			if (isRestType(argument.v.t))
				unsupported(input.expression.pos, ("TFunction(constructor-rest-argument:" + argument.v.name + ")"));
			if (declared.opt && argument.value == null)
				unsupported(input.expression.pos, ("TFunction(constructor-optional-argument-without-typed-default:" + argument.v.name + ")"));
			final mapping = admittedValueType(declared.t, input.expression.pos, ("TFunction(constructor-argument:" + argument.v.name + ")"));
			if (mapping.irType == IRTVoid)
				unsupported(input.expression.pos, ("TFunction(constructor-argument:" + argument.v.name + ":Void)"));
			if (mapping.spanElement() != null)
				unsupported(input.expression.pos, ("TFunction(constructor-argument:" + argument.v.name + ":borrowed-span-constructor-not-admitted)"));
			final borrowedInterface = mapping.interfaceValue() != null;
			final interfaceRemainsCallBounded = borrowedInterface && borrowSummary.canBorrow(argument.v.id);
			final interfaceRetainedBySelf = borrowedInterface
				&& !interfaceRemainsCallBounded
				&& FunctionPreparer.parameterRetainedOnlyBySelfField(functionValue.expr, argument.v.id);
			if (borrowedInterface && !interfaceRemainsCallBounded && !interfaceRetainedBySelf)
				unsupported(input.expression.pos, ("TFunction(constructor-argument:" + argument.v.name + ":interface-retention-must-target-this-field)"));
			arguments.push({
				compilerId: argument.v.id,
				ir: {
					id: 'parameter.$index',
					type: mapping.irType,
					source: HaxeSourceSpan.fromPosition(input.declarationPosition == null ? input.expression.pos : input.declarationPosition, input.sourcePath)
				},
				mapping: mapping,
				passing: PPValue,
				// A call-bounded interface may still point at caller-owned stack
				// storage. A `this.field` capture instead enters the collector graph
				// settled before this body is lowered.
				borrowedReference: interfaceRemainsCallBounded,
				defaultValue: argument.value
			});
		}
		return {
			input: input,
			classValue: classValue,
			selfMapping: selfMapping,
			arguments: arguments
		};
	}

	public function prepareFunction(signature:PreparedConstructorSignature):PreparedBodyFunction {
		if (input.elided)
			throw new CBodyEmissionError(("elided constructor `" + input.id + "` requested a generated function"));
		final functionValue = switch input.expression.expr {
			case TFunction(value): value;
			case _: unsupported(input.expression.pos, FunctionBuilder.nodeName(input.expression));
		};
		final overloadSignature = [constructorTypeKey(signature.selfMapping, "self")];
		for (index in 0...signature.arguments.length)
			overloadSignature.push(constructorTypeKey(signature.arguments[index].mapping, 'argument:$index'));
		final specializationArguments = input.specialization == null ? [] : input.specialization.arguments.map(argument -> argument.key);
		final functionRequest = new CSymbolRequest(CSKMethod, ["compiler", "constructor"].concat(input.declarationPath.split(".")),
			CNSOrdinary("translation-unit"), CSVInternal, null, overloadSignature, specializationArguments, input.sourceOrder);
		context.symbols.register(functionRequest);
		final source = HaxeSourceSpan.fromPosition(input.declarationPosition == null ? input.expression.pos : input.declarationPosition, input.sourcePath);
		final self:PreparedParameter = {
			compilerId: -1,
			ir: {id: "parameter.self", type: signature.selfMapping.irType, source: source},
			mapping: signature.selfMapping,
			passing: PPValue,
			borrowedReference: false,
			defaultValue: null
		};
		final parameters = [self].concat(signature.arguments);
		final parameterRequests:Map<String, CSymbolRequest> = [];
		for (index in 0...parameters.length) {
			final parameter = parameters[index];
			final sourceName = index == 0 ? "self" : functionValue.args[index - 1].v.name;
			final request = new CSymbolRequest(CSKLocal, input.declarationPath.split(".").concat(["new", sourceName]),
				CNSOrdinary(functionRequest.stableKey()), CSVInternal, null, [], [], index);
			context.symbols.register(request);
			parameterRequests.set(parameter.ir.id, request);
		}
		final voidMapping = switch CPrimitiveTypeMapper.map(Context.getType("Void"), context.profile) {
			case CTPrimitive(mapping) if (mapping.sourceType == CPHaxeVoid && mapping.nullability == CPNonNullable): CBodyValueType.primitive(mapping);
			case _: throw new CBodyEmissionError(("constructor `" + input.id + "` could not resolve target Void"));
		};
		return {
			modulePath: input.modulePath,
			declarationPath: input.declarationPath,
			sourcePath: input.sourcePath,
			displayName: "new",
			fieldName: "new",
			specialization: input.specialization,
			sourceExpression: input.expression,
			sourcePosition: input.declarationPosition == null ? input.expression.pos : input.declarationPosition,
			sourcePositionOverrides: input.sourcePositionOverrides == null ? [] : input.sourcePositionOverrides,
			functionSourcePlan: null,
			bodyExpression: functionValue.expr,
			role: PBRConstructor(signature),
			irId: input.id,
			parameters: parameters,
			returnMapping: voidMapping,
			borrowedSpanReturn: null,
			functionRequest: functionRequest,
			parameterRequests: parameterRequests,
			mutableAggregateIdentityIds: [],
			closureEnvironment: null
		};
	}

	function admittedValueType(type:Type, position:Position, node:String):CBodyValueType
		return aggregateRegistry.valueType(type, position, input.modulePath, input.sourcePath, reject, node);

	function reject(position:Position, node:String):Void
		unsupported(position, node);

	function unsupported<T>(position:Position, node:String):T {
		final source = HaxeSourceSpan.fromPosition(position, input.sourcePath);
		throw new CBodyLoweringError(HxcIRDiagnostic.unsupportedTypedAstNode(Std.string(context.profile), node, functionContext, source), position);
	}

	static function isRestType(type:Type):Bool {
		return switch type {
			case TAbstract(reference, _): final value = reference.get(); value.name == "Rest" && (value.pack.join(".") == "haxe"
					|| value.pack.join(".") == "haxe.extern");
			case TType(reference, parameters): final definition = reference.get(); definition.name == "Rest" && definition.pack.join(".") == "haxe.extern" ? true : isRestType(TypeTools.applyTypeParameters(definition.type,
					definition.params, parameters));
			case TMono(reference): final resolved = reference.get(); resolved != null && isRestType(resolved);
			case TLazy(resolve): isRestType(resolve());
			case _: false;
		};
	}

	/**
	 * Build one constructor overload component without erasing its Haxe family.
	 *
	 * Several unrelated values use `IRTInstance` after semantic lowering. A raw
	 * IR match therefore cannot tell a direct closed record from an enum, Array,
	 * map, interface value, or managed object. Constructor admission uses the
	 * prepared `CBodyValueType` instead, so each family earns this boundary
	 * independently and an unsupported family receives a source diagnostic.
	 */
	function constructorTypeKey(value:CBodyValueType, role:String):String {
		// Enum recursion and payload ownership are whole-graph facts. Type
		// discovery has already reached this enum and its payload dependencies,
		// but the registry computes those lifecycle flags lazily. Recompute before
		// admitting a constructor key so an early recursive or managed enum cannot
		// look like an unmanaged by-value carrier.
		if (value.enumValue() != null)
			aggregateRegistry.canonicalEnums();
		return switch value.kind {
			case CBVKPrimitive(_):
				switch value.irType {
					case IRTBool: "bool";
					case IRTInt(width, signed): ("" + (signed ? "i" : "u") + width);
					case IRTFloat(width): 'f$width';
					case _: throw new CBodyEmissionError(("constructor primitive `" + role + "` has unexpected IR type `" + (Std.string(value.irType)) + "`"));
				}
			case CBVKImport(value):
				("c-import:" + (Std.string(value.semanticValueType())));
			case CBVKClass(classValue, nullable):
				("class-reference:" + (nullable ? "nullable" : "nonnull") + ":" + classValue.instanceId);
			case CBVKAggregate(aggregate):
				("closed-record:" + aggregate.instanceId);
			case CBVKArray(array):
				("array-reference:" + array.instanceId);
			case CBVKStaticString(sourceIdentity):
				'string-utf8-static-view:$sourceIdentity';
			case CBVKManagedString(sourceIdentity):
				'string-utf8-managed-view:$sourceIdentity';
			case CBVKBytes(value):
				("bytes-reference:" + CPreparedBodyBytes.INSTANCE_ID);
			case CBVKEnum(value) if (value.managedLifetime):
				("managed-enum:" + value.instanceId);
			case CBVKOptional(optional) if (optional.managedLifetime):
				("managed-optional:" + optional.planId);
			case CBVKEnum(value) if (value.representation == CBERNativeEnum && !value.managedLifetime):
				("direct-enum:" + value.instanceId);
			case CBVKEnum(value) if (value.representation == CBERTaggedUnion && !value.managedLifetime):
				("unmanaged-payload-enum:" + value.instanceId);
			case CBVKOptional(optional) if (!optional.managedLifetime):
				("direct-optional:" + optional.planId);
			case CBVKInterface(interfaceValue):
				("interface-reference:" + interfaceValue.instanceId);
			case _:
				unsupported(input.expression.pos, ("TFunction(constructor-" + role + "-type-not-admitted:" + value.cSpelling + ")"));
		};
	}
}

private class InitializerPreparer {
	final context:CompilationContext;
	final input:CBodyInitializerInput;

	public function new(context:CompilationContext, input:CBodyInitializerInput) {
		this.context = context;
		this.input = input;
	}

	public function prepare():PreparedBodyFunction {
		final returnMapping = switch CPrimitiveTypeMapper.map(Context.getType("Void"), context.profile) {
			case CTPrimitive(mapping) if (mapping.sourceType == CPHaxeVoid && mapping.nullability == CPNonNullable): CBodyValueType.primitive(mapping);
			case _: throw new CBodyEmissionError(("static initializer `" + input.id + "` could not resolve the target Void representation"));
		};
		final role = switch input.kind {
			case CBIClass: PBRClassInitializer;
			case CBIStaticField(globalId): PBRStaticFieldInitializer(globalId);
		};
		final symbolPath = ["compiler", "static-initialization"].concat(input.declarationPath.split(".")).concat([input.displayName]);
		final readableName = input.readableDeclarationPath == null ? null : input.readableDeclarationPath.split(".").concat([input.displayName]);
		final functionRequest = new CSymbolRequest(CSKStaticInitializer, symbolPath, CNSOrdinary("translation-unit"), CSVInternal, null, [], [],
			input.sourceOrder, readableName);
		context.symbols.register(functionRequest);
		return {
			modulePath: input.modulePath,
			declarationPath: input.declarationPath,
			sourcePath: input.sourcePath,
			displayName: input.displayName,
			fieldName: input.displayName,
			specialization: null,
			sourceExpression: input.expression,
			sourcePosition: input.expression.pos,
			sourcePositionOverrides: [],
			functionSourcePlan: null,
			bodyExpression: input.expression,
			role: role,
			irId: input.id,
			parameters: [],
			returnMapping: returnMapping,
			borrowedSpanReturn: null,
			functionRequest: functionRequest,
			parameterRequests: [],
			mutableAggregateIdentityIds: [],
			closureEnvironment: null
		};
	}
}

private class FunctionBuilder {
	final context:CompilationContext;
	final prepared:PreparedBodyFunction;
	final input:PreparedBodyFunction;
	final functionsById:Map<String, PreparedBodyFunction>;
	final constructorSignaturesById:Map<String, PreparedConstructorSignature>;
	final globalRegistry:BodyGlobalRegistry;
	final aggregateRegistry:CBodyAggregateRegistry;
	final dynamicRegistry:CBodyDynamicRegistry;
	final enumConstructorAdapters:EnumConstructorAdapterRegistry;
	final functionLiterals:FunctionLiteralRegistry;
	final dispatch:CPreparedBodyDispatch;
	final fieldReplacement:CBodyFieldReplacement;
	final functionContext:String;
	final parameterValuesByCompilerId:Map<Int, LoweredValue> = [];
	final capturedPlacesByCompilerId:Map<Int, CapturedPlaceBinding> = [];
	final mutableAggregateIdentityIds:Map<Int, Bool> = [];
	final mutableAggregateIdentitiesByCompilerId:Map<Int, MutableAggregateIdentityBinding> = [];

	/** The assignments that can reach each Dynamic local read. Built on first use. */
	var dynamicFlow:Null<CBodyDynamicFlow> = null;

	/** The types of each assignment to a Dynamic local, by definition ID. */
	final dynamicDefinitionTypes:Map<Int, DynamicDefinitionTypes> = [];

	/** Assignments that the current search has visited, or `null` between searches. */
	var dynamicTypeRound:Null<Map<Int, Bool>> = null;

	/** Assignments whose types are final. */
	final settledDynamicDefinitions:Map<Int, Bool> = [];

	/** True when the current round of the search found something new. */
	var dynamicTypeRoundChanged:Bool = false;

	/**
		Addressable storage for a parameter whose Haxe value may change.

		HxcIR parameters are immutable incoming values. Ordinary reassignment and
		stack-closure capture instead share one automatic local initialized from
		that incoming value, so every later read observes the latest write without
		teaching C emission a special parameter-mutation rule.
	**/
	final parameterShadowPlaces:Map<Int, LoweredPlace> = [];

	final directMutableParameterIds:Map<Int, Bool> = [];
	final localIdsByCompilerId:Map<Int, String> = [];
	final localTypesByCompilerId:Map<Int, CBodyValueType> = [];
	final discoveryTypedMapsByCompilerId:Map<Int, CBodyValueType> = [];
	final collectionBindingsByCompilerId:Map<Int, BodyCollectionBinding> = [];
	final localRequests:Map<String, CSymbolRequest> = [];
	final spanLengthRequests:Map<String, CSymbolRequest> = [];
	final temporaryRequests:Map<String, CSymbolRequest> = [];
	final tailArgumentRequests:Map<String, Array<CSymbolRequest>> = [];
	final labelRequests:Map<String, CSymbolRequest> = [];
	final locals:Array<HxcIRLocal> = [];
	final blocks:Array<MutableBodyBlock> = [];
	final loopControlStack:Array<LoopControlTargets> = [];
	final exceptionRegionStack:Array<BodyExceptionRegion> = [];
	final runtimeExceptionRegions:Array<HxcIRExceptionRegion> = [];
	final runtimeExceptionCleanups:Array<HxcIRExceptionCleanup> = [];
	final runtimeExceptionCleanupDepths:Array<Int> = [];
	final runtimeExceptionRegionIds:Array<String> = [];
	final runtimeCleanupIdsByActionId:Map<String, String> = [];
	final runtimeRequirements:Array<CBodyRuntimeRequirement> = [];
	final constructionCleanupActions:Array<HxcIRCleanupAction> = [];
	final constructedObjects:Array<BodyConstructedObject> = [];
	final normalCleanupActionIds:Array<String> = [];
	final freshManagedArrayValueIds:Map<String, Bool> = [];
	final freshManagedIteratorValueIds:Map<String, Bool> = [];
	final freshManagedIntMapValueIds:Map<String, Bool> = [];
	final freshManagedStringMapValueIds:Map<String, Bool> = [];
	final freshManagedBytesValueIds:Map<String, Bool> = [];
	final freshManagedStringValueIds:Map<String, Bool> = [];
	final freshManagedStringValueRoles:Map<String, String> = [];
	final freshManagedEnumValueIds:Map<String, Bool> = [];
	final freshManagedAggregateValueIds:Map<String, Bool> = [];
	final freshManagedOptionalValueIds:Map<String, Bool> = [];
	final borrowedManagedArrayElementOwners:Map<String, CBodyManagedArrayElementOwner> = [];
	final arrayCleanupActionIdsByCompilerId:Map<Int, String> = [];

	/**
		How many enclosing expressions can still hold an operand.

		Replacing a reference-counted local releases its old object. An enclosing
		expression can have read that object without a reference of its own, as in
		`use(list, { list = [4]; 5; })`. `lowerAssignment` therefore rejects such a
		replacement while the count is not zero. The count needs no reset after an
		error, because an unsupported node ends the build of this function.

		Each place counts inline instead of through a helper with a callback. Haxe
		limits the call depth of macros, and nested source uses a frame per level.
	**/
	var openOperandDepth:Int = 0;

	/**
		Whether an open expression can run code that replaces a field.

		Set when `openOperandDepth` leaves zero. An inner expression narrows the
		answer to itself while it is lowered, when its result cannot point into a
		field value: in `use(o.xs[i], o.reset())` the element is already copied
		when `reset` runs.
	**/
	var openOperandsRunCode:Bool = false;

	/**
		Answer of `CBodyFieldReplacement.replacedLocals` for this function.

		It is computed before the body is lowered. The first read of a variable can
		stand deep inside nested calls, and a second recursive walk from there would
		use up the small stack of Haxe's macro interpreter.
	**/
	var replacedLocalIds:Map<Int, Bool> = [];

	/** Answer of `stableLocals`, or `null` before the first question. */
	var stableLocalIds:Null<Map<Int, Bool>> = null;

	final intMapCleanupActionIdsByCompilerId:Map<Int, String> = [];
	final iteratorCleanupActionIdsByCompilerId:Map<Int, String> = [];
	final stringMapCleanupActionIdsByCompilerId:Map<Int, String> = [];
	final bytesCleanupActionIdsByCompilerId:Map<Int, String> = [];
	final stringCleanupActionIdsByCompilerId:Map<Int, String> = [];
	final enumCleanupActionIdsByCompilerId:Map<Int, String> = [];
	final aggregateCleanupActionIdsByCompilerId:Map<Int, String> = [];
	final optionalCleanupActionIdsByCompilerId:Map<Int, String> = [];
	final stackConstructedCompilerIds:Map<Int, Bool> = [];
	final stackConstructedObjectsByCompilerId:Map<Int, BodyConstructedObject> = [];
	final managedFlowCarriersByCompilerId:Map<Int, CBodyManagedFlowCarrier> = [];
	final movedManagedFlowCarrierIds:Map<Int, Bool> = [];

	/** Ordinary owned locals created when a joined managed value is read. */
	final materializedManagedFlowCarrierLocalIds:Map<Int, String> = [];

	/** Automatic pointer locals that name parent-owned class storage without owning it. */
	final borrowedClassLocalIds:Map<String, Bool> = [];

	/** Automatic interface-pair locals whose concrete object remains caller-owned. */
	final borrowedInterfaceLocalIds:Map<String, Bool> = [];

	final borrowedAggregateLocalIds:Map<String, Bool> = [];

	/** Pointer locals that stage a mutable record borrow across expression flow. */
	final mutableAggregateBorrowLocalIds:Map<String, Bool> = [];

	/** Class pointers and interface pairs whose referenced object remains borrowed. */
	final borrowedReferenceValueIds:Map<String, Bool> = [];

	final initializedOwnedFixedArrayFields:Map<String, Bool> = [];
	final initializedOwnedClassFields:Map<String, Bool> = [];
	final initializedRetainedInterfaceFields:Map<String, Bool> = [];
	final initializedManagedClassFields:Map<String, Bool> = [];
	final initializedStaticStringFields:Map<String, Bool> = [];
	final initializedManagedStringFields:Map<String, Bool> = [];
	final initializedManagedDirectFields:Map<String, Bool> = [];
	final initializedFinalImportFields:Map<String, Bool> = [];
	final initializedFinalPrimitiveFields:Map<String, Bool> = [];
	final initializedAtomicFields:Map<String, Bool> = [];
	final initializedDirectAggregateFields:Map<String, Bool> = [];
	final initializedUnmanagedEnumFields:Map<String, Bool> = [];
	final initializedManagedArrayFields:Map<String, Bool> = [];
	final initializedManagedStringMapFields:Map<String, Bool> = [];
	var selfValue:Null<LoweredValue> = null;
	var localOrdinal = 0;
	var temporaryOrdinal = 0;

	/** Role and number pairs that `claimGeneratedName` gave out. */
	final claimedGeneratedNames:Map<String, Bool> = [];

	var instructionOrdinal = 0;
	var valueOrdinal = 0;
	var blockOrdinal = 0;
	var exceptionOrdinal = 0;
	var currentBlock:MutableBodyBlock;

	/**
	 * Count active statement sequences so construction can distinguish a
	 * function-level declaration from storage created inside an expression.
	 *
	 * A function's outer `TBlock` is depth one. Haxe can also place statement
	 * prefixes inside value-producing blocks, such as a conditional expression;
	 * those enter a second sequence and cannot own function-lifetime automatic
	 * class storage yet.
	 */
	var statementSequenceDepth = 0;

	/**
	 * Count branch, loop, and switch bodies whose cleanup ends at that body.
	 *
	 * A local declared after a completed root-level guard still runs on every
	 * surviving path and may live until the function exits. A local declared
	 * inside one control-flow arm is different: the arm can rejoin while the
	 * object must already be destroyed. This depth distinguishes those scopes
	 * from the outer sequence and from the exact statement-if arms admitted below.
	 */
	var nestedControlBodyDepth = 0;

	/**
	 * Count nested statement `if` arms with an explicit cleanup boundary.
	 *
	 * A class local is path-scoped only when every active nested control body is
	 * such an arm. This excludes loops, switches, catches, and value-producing
	 * conditionals until each neighboring shape has its own lifetime proof.
	 */
	var conditionalArmBodyDepth = 0;

	final collectProfileWork:Bool;
	var profileStatementLoweringCalls = 0;
	var profileValueLoweringCalls = 0;
	var profileBodyValueTypeRequests = 0;
	var profileDirectPrimitiveFastPaths = 0;
	var profileStringTypeClassifications = 0;
	var profileStringTypeCpuSeconds = 0.0;
	var profileRecordTypeClassifications = 0;
	var profileRecordTypeCpuSeconds = 0.0;
	var profileCollectionTypeClassifications = 0;
	var profileCollectionTypeCpuSeconds = 0.0;
	var profileNominalTypeClassifications = 0;
	var profileNominalTypeCpuSeconds = 0.0;
	var profileCallableOptionalTypeClassifications = 0;
	var profileCallableOptionalTypeCpuSeconds = 0.0;
	var profileOtherTypeClassifications = 0;
	var profileOtherTypeCpuSeconds = 0.0;
	var profileSpecializationRequests = 0;
	var profileSpecializationCpuSeconds = 0.0;
	var profileCoercionRequests = 0;
	var profileCoercionTypeComparisonCpuSeconds = 0.0;
	final sourceSpans:HaxeSourceSpanResolver;

	public function new(context:CompilationContext, prepared:PreparedBodyFunction, functionsById:Map<String, PreparedBodyFunction>,
			constructorSignaturesById:Map<String, PreparedConstructorSignature>, globalRegistry:BodyGlobalRegistry, aggregateRegistry:CBodyAggregateRegistry,
			dynamicRegistry:CBodyDynamicRegistry, enumConstructorAdapters:EnumConstructorAdapterRegistry, functionLiterals:FunctionLiteralRegistry,
			dispatch:CPreparedBodyDispatch, fieldReplacement:CBodyFieldReplacement) {
		this.context = context;
		this.prepared = prepared;
		this.fieldReplacement = fieldReplacement;
		this.input = prepared;
		this.functionsById = functionsById;
		this.constructorSignaturesById = constructorSignaturesById;
		this.globalRegistry = globalRegistry;
		this.aggregateRegistry = aggregateRegistry;
		this.dynamicRegistry = dynamicRegistry;
		this.enumConstructorAdapters = enumConstructorAdapters;
		this.functionLiterals = functionLiterals;
		this.dispatch = dispatch;
		this.functionContext = ("function " + input.declarationPath + "." + input.displayName + " body");
		this.collectProfileWork = CPhaseTiming.collectsWork();
		this.sourceSpans = new HaxeSourceSpanResolver(input.sourcePath, collectProfileWork, prepared.sourcePositionOverrides);
		for (compilerId in prepared.mutableAggregateIdentityIds)
			mutableAggregateIdentityIds.set(compilerId, true);
		this.localOrdinal = prepared.parameters.length;
		this.currentBlock = createEntryBlock(sourceSpan(prepared.sourcePosition));
		if (prepared.borrowedSpanReturn != null) {
			final request = new CSymbolRequest(CSKLocal, input.declarationPath.split(".").concat([input.fieldName, "returned-span-length"]),
				CNSOrdinary(prepared.functionRequest.stableKey()), CSVInternal, null, [], [], localOrdinal++);
			context.symbols.register(request);
			spanLengthRequests.set(returnedSpanLengthId(), request);
		}
		for (parameter in prepared.parameters) {
			if (parameter.passing == PPMutableAggregateBorrow) {
				if (!mutableAggregateIdentityIds.exists(parameter.compilerId))
					throw new CBodyEmissionError(("mutable aggregate parameter `" + parameter.ir.id + "` in `" + prepared.irId
						+ "` lost its source identity plan"));
				mutableAggregateIdentitiesByCompilerId.set(parameter.compilerId, MAIBBorrowed(parameter.ir.id, parameter.mapping));
				continue;
			}
			final value:LoweredValue = {id: parameter.ir.id, type: parameter.ir.type, mapping: parameter.mapping};
			if (parameter.borrowedReference)
				borrowedReferenceValueIds.set(parameter.ir.id, true);
			if (parameter.ir.id == "parameter.self") {
				selfValue = value;
			} else {
				parameterValuesByCompilerId.set(parameter.compilerId, value);
			}
			switch parameter.mapping.kind {
				case CBVKSpan(element, mutable):
					final parameterRequest = prepared.parameterRequests.get(parameter.ir.id);
					if (parameterRequest == null)
						throw new CBodyEmissionError(("span parameter `" + parameter.ir.id + "` in `" + prepared.irId + "` has no symbol request"));
					final parameterLengthRequest = new CSymbolRequest(CSKLocal, parameterRequest.qualifiedName.concat(["length"]), parameterRequest.namespace,
						CSVInternal, null, [], [], parameterRequest.sourceOrdinal);
					context.symbols.register(parameterLengthRequest);
					spanLengthRequests.set(parameter.ir.id, parameterLengthRequest);

					// HxcIR keeps the borrow as one semantic value. A local span place gives
					// indexing and bounds checks the same representation used by local CArray
					// borrows; only the final C signature expands it to pointer + length.
					final ordinal = localOrdinal++;
					final localId = 'local.$ordinal';
					final localRequest = new CSymbolRequest(CSKLocal, parameterRequest.qualifiedName.concat(["borrow"]), parameterRequest.namespace,
						CSVInternal, null, [], [], ordinal);
					context.symbols.register(localRequest);
					localRequests.set(localId, localRequest);
					final localLengthRequest = new CSymbolRequest(CSKTemporary, parameterRequest.qualifiedName.concat(["borrow", "length"]),
						parameterRequest.namespace, CSVInternal, null, [], [], ordinal);
					context.symbols.register(localLengthRequest);
					spanLengthRequests.set(localId, localLengthRequest);
					locals.push({
						id: localId,
						type: parameter.ir.type,
						storage: IRLSAutomatic,
						initialState: IRISUninitialized,
						source: parameter.ir.source
					});
					appendInstruction(null, IRIOInitialize(IRPLocal(localId), parameter.ir.id, IRISUninitialized, IRISInitialized), parameter.ir.source,
						"span-parameter-borrow");
					collectionBindingsByCompilerId.set(parameter.compilerId, {
						localId: localId,
						kind: BCKSpan(mutable),
						element: element,
						length: null
					});
				case _:
			}
		}
		prepareMutableParameterPlaces();
		prepareSharedParameterPlaces();
		replacedLocalIds = CBodyFieldReplacement.replacedLocals(prepared.bodyExpression);
		prepareClosureCapturePlaces();
	}

	/**
		Materialize direct primitive parameters that the current function mutates.

		The discovery walk runs before body lowering because a read may precede the
		first assignment in source order. Each admitted parameter therefore starts
		as an initialized local at function entry. `prepareSharedParameterPlaces`
		does the same for a parameter that only a nested function changes.
	**/
	function prepareMutableParameterPlaces():Void {
		final parameterIds:Map<Int, Bool> = [];
		for (parameter in prepared.parameters)
			if (parameter.compilerId >= 0)
				parameterIds.set(parameter.compilerId, true);
		final mutations = directParameterMutations(prepared.bodyExpression, parameterIds);
		for (parameter in prepared.parameters) {
			if (parameter.compilerId < 0)
				continue;
			final mutation = mutations.get(parameter.compilerId);
			if (mutation == null)
				continue;
			switch parameter.mapping.kind {
				case CBVKPrimitive(primitive):
					switch primitive.irType {
						case IRTBool | IRTInt(_, _) | IRTFloat(_):
						case _:
							unsupportedAt(mutation.pos,
								("TLocal(parameter." + parameter.compilerId + ":mutable-parameter-type-not-admitted:" + parameter.mapping.cSpelling + ")"));
					}
				case _:
					unsupportedAt(mutation.pos,
						("TLocal(parameter." + parameter.compilerId + ":mutable-parameter-type-not-admitted:" + parameter.mapping.cSpelling + ")"));
			}
			{
				final parameterRequest = prepared.parameterRequests.get(parameter.ir.id);
				if (parameterRequest == null)
					throw new CBodyEmissionError(("mutable parameter `" + parameter.ir.id + "` in `" + prepared.irId + "` has no symbol request"));
				final ordinal = localOrdinal++;
				final localId = 'local.$ordinal';
				final source = sourceSpan(mutation.pos);
				locals.push({
					id: localId,
					type: parameter.ir.type,
					storage: IRLSAutomatic,
					initialState: IRISUninitialized,
					source: source
				});
				final mutableName = parameterRequest.qualifiedName.copy();
				final sourceName = mutableName.pop();
				if (sourceName == null)
					throw new CBodyEmissionError(("mutable parameter `" + parameter.ir.id + "` in `" + prepared.irId + "` has an empty symbol path"));
				mutableName.push(sourceName + "-mutable");
				final localRequest = new CSymbolRequest(CSKLocal, mutableName, parameterRequest.namespace, CSVInternal, null, [], [], ordinal);
				context.symbols.register(localRequest);
				localRequests.set(localId, localRequest);
				appendInstruction(null, IRIOInitialize(IRPLocal(localId), parameter.ir.id, IRISUninitialized, IRISInitialized), source,
					"mutable-parameter-initialize");
				parameterShadowPlaces.set(parameter.compilerId, {
					place: IRPLocal(localId),
					mapping: parameter.mapping,
					mutable: true
				});
				directMutableParameterIds.set(parameter.compilerId, true);
			}
		}
	}

	/**
		Give each parameter that a callback assigns one variable with its own value.

		In `function g(t:String) { run(() -> t = t + "z"); return t; }` the callback
		and `g` must see the same `t`. The assignment releases the old text, but the
		caller still owns the text that it passed. The variable therefore takes its
		own reference and releases it when the function ends. It is made at function
		entry, because a callback can stand in an `if` or a loop, and C would not
		know a variable from that inner block after the block.
	**/
	function prepareSharedParameterPlaces():Void {
		final candidates:Map<Int, Bool> = [];
		for (parameter in prepared.parameters)
			if (parameter.compilerId >= 0 && !parameterShadowPlaces.exists(parameter.compilerId))
				candidates.set(parameter.compilerId, true);
		final assignments = callbackParameterAssignments(prepared.bodyExpression, candidates);
		for (parameter in prepared.parameters) {
			final assignment = assignments.get(parameter.compilerId);
			final value = parameterValuesByCompilerId.get(parameter.compilerId);
			if (assignment == null || value == null)
				continue;
			final role = "stack-closure-capture:" + assignment.name;
			final owned = ownValueCopy(value, assignment.position, role, "parameter that a callback assigns");
			final localId = owned == null ? createFlowLocal(value.mapping, value.id, sourceSpan(assignment.position), role) : owned;
			parameterShadowPlaces.set(parameter.compilerId, {place: IRPLocal(localId), mapping: value.mapping, mutable: true});
		}
	}

	/** Find the first assignment to each parameter inside a nested function. */
	static function callbackParameterAssignments(body:TypedExpr, parameterIds:Map<Int, Bool>):Map<Int, {name:String, position:Position}> {
		final found:Map<Int, {name:String, position:Position}> = [];
		function record(target:TypedExpr, position:Position):Void
			switch unwrapExpression(target).expr {
				case TLocal(variable) if (parameterIds.exists(variable.id) && !found.exists(variable.id)):
					found.set(variable.id, {name: variable.name, position: position});
				case _:
			}
		function visit(expression:TypedExpr, inCallback:Bool):Void {
			switch expression.expr {
				case TBinop(OpAssign | OpAssignOp(_), target, _) | TUnop(OpIncrement | OpDecrement, _, target) if (inCallback):
					record(target, expression.pos);
				case _:
			}
			final nested = inCallback || expression.expr.match(TFunction(_));
			TypedExprTools.iter(expression, child -> visit(child, nested));
		}
		visit(body, false);
		return found;
	}

	/**
		Find the first mutation of every parameter in this function's own body.

		Assignment, compound assignment, and prefix/postfix updates all require an
		addressable place. A nested `TFunction` has its own builder and capture
		plan, so this walk deliberately does not claim mutations inside it. One
		shared traversal keeps discovery proportional to body size rather than
		rescanning a large function once per parameter.
	**/
	static function directParameterMutations(body:TypedExpr, parameterIds:Map<Int, Bool>):Map<Int, TypedExpr> {
		final found:Map<Int, TypedExpr> = [];
		function visit(expression:TypedExpr):Void {
			switch expression.expr {
				case TFunction(_):
				case TBinop(OpAssign, target, _) | TBinop(OpAssignOp(_), target, _):
					recordDirectParameterMutation(found, parameterIds, target, expression);
					TypedExprTools.iter(expression, visit);
				case TUnop(OpIncrement, _, target) | TUnop(OpDecrement, _, target):
					recordDirectParameterMutation(found, parameterIds, target, expression);
					TypedExprTools.iter(expression, visit);
				case _:
					TypedExprTools.iter(expression, visit);
			}
		}
		visit(body);
		return found;
	}

	/** Retain the first source mutation for one admitted parameter ID. */
	static function recordDirectParameterMutation(found:Map<Int, TypedExpr>, parameterIds:Map<Int, Bool>, target:TypedExpr, mutation:TypedExpr):Void {
		final compilerId = directParameterPlaceCompilerId(target);
		if (compilerId != null && parameterIds.exists(compilerId) && !found.exists(compilerId))
			found.set(compilerId, mutation);
	}

	/** Recover the compiler ID from the exact local-place spelling admitted by `lowerPlace`. */
	static function directParameterPlaceCompilerId(expression:TypedExpr):Null<Int> {
		return switch expression.expr {
			case TLocal(variable): variable.id;
			case TParenthesis(inner) | TMeta(_, inner): directParameterPlaceCompilerId(inner);
			case _: null;
		};
	}

	/**
		Return the stable semantic function ID used as profiler context.

		The outer lowering coordinator reads this diagnostic label without
		exposing the builder's mutable implementation state.
	**/
	public function profileId():String
		return prepared.irId;

	/**
		Recover typed capture places from the adapter's opaque context pointer.

		The caller always supplies a non-null address for capturing literals. HxcIR
		still checks that invariant before converting `void *` back to the exact
		environment pointer, then loads each stored variable address once. Reads and
		writes in the lambda use those dereferenced places just like ordinary locals.
	**/
	function prepareClosureCapturePlaces():Void {
		final environment = prepared.closureEnvironment;
		if (environment == null)
			return;
		var contextValue:Null<LoweredValue> = null;
		for (parameter in prepared.parameters)
			if (parameter.ir.id == environment.contextParameterId) {
				contextValue = {id: parameter.ir.id, type: parameter.ir.type, mapping: parameter.mapping};
				break;
			}
		if (contextValue == null)
			throw new CBodyEmissionError(("capturing function `" + prepared.irId + "` lost its hidden context parameter"));
		final source = environment.aggregate.source;
		appendInstruction(null, IRIONullCheck(contextValue.id, IRNCPCheckedAbort(Std.string(context.profile), Std.string(context.buildMode))), source,
			"closure-context-null-check");
		final environmentMapping = CBodyValueType.aggregate(environment.aggregate);
		final environmentPointer = CBodyValueType.closureCapturePointer(environmentMapping);
		final converted:HxcIRResult = {id: nextValueId(), type: environmentPointer.irType};
		appendInstruction(converted, IRIOConvert(contextValue.id, IRCPointer, environmentPointer.irType, IRIStatic, null), source, "closure-context-cast");
		registerValueTemporary(converted.id, "closure-environment");
		for (capture in environment.captures) {
			final pointerMapping = CBodyValueType.closureCapturePointer(capture.mapping);
			final pointer:HxcIRResult = {id: nextValueId(), type: pointerMapping.irType};
			appendInstruction(pointer, IRIOLoad(IRPField(IRPDereference(converted.id), capture.field.name)), capture.field.source,
				("closure-capture-address:" + capture.sourceName));
			registerValueTemporary(pointer.id, ("closure-capture-address:" + capture.sourceName));
			final pointerLocalId = createFlowLocal(pointerMapping, pointer.id, capture.field.source, ("closure-capture-address:" + capture.sourceName));
			capturedPlacesByCompilerId.set(capture.compilerId, {
				pointerLocalId: pointerLocalId,
				pointerMapping: pointerMapping,
				valueMapping: capture.mapping,
				mutable: true
			});
		}
	}

	/**
		Discover every explicit Dynamic boundary before representation planning freezes.

		The walk keeps a narrow source-type fact for Dynamic locals initialized from
		one exact value. That fact is enough for the first closed-world slice: field,
		method, function-call, cast, and equality adapters remain exact and ambiguous
		flows fail during authoritative lowering instead of growing reflection data.

		`specializationBases` contains the source function IDs represented by the
		prepared specializations for this pass. It is rebuilt for each lowering
		request and is not retained across later additions to the function map.
	**/
	public function discoverDynamicSemantics(specializationBases:Map<String, Bool>):Void {
		final comparisons:Array<DynamicComparison> = [];
		function hasReachableStaticTarget(callee:TypedExpr):Bool {
			final baseId = switch unwrapExpression(callee).expr {
				case TField(_, FStatic(classReference, fieldReference)):
					final owner = classReference.get();
					CBodyLowering.functionId(owner.pack.concat([owner.name]).join("."), fieldReference.get().name);
				case _: null;
			};
			if (baseId == null)
				return false;
			if (functionsById.exists(baseId))
				return true;
			return specializationBases.exists(baseId);
		}

		function visit(expression:TypedExpr):Void {
			switch expression.expr {
				case TVar(variable, initializer):
					if (initializer != null) {
						discoverDynamicBoundary(initializer, variable.t, ("TVar(" + variable.name + ")"));
						visit(initializer);
					}
				case TBinop(OpAssign, left, right):
					switch unwrapExpression(left).expr {
						case TField(receiver, FDynamic(name)):
							discoverDynamicField(receiver, name, right, true, expression.pos);
							visit(receiver);
							visit(right);
						case TLocal(variable) if (isDynamicSourceType(left.t)):
							discoverDynamicBoundary(right, left.t, "TBinop(OpAssign)");
							visit(left);
							// The right side still reads the value from before the assignment.
							visit(right);
						case _:
							discoverDynamicBoundary(right, left.t, "TBinop(OpAssign)");
							visit(left);
							visit(right);
					}
				case TField(receiver, FDynamic(name)):
					discoverDynamicField(receiver, name, null, false, expression.pos);
					visit(receiver);
				case TCall(callee, arguments):
					switch unwrapExpression(callee).expr {
						case TField(receiver, FDynamic(name)):
							discoverDynamicInvoke(receiver, name, arguments, expression.pos);
							visit(receiver);
							for (argument in arguments)
								visit(argument);
						case _ if (isDynamicSourceType(callee.t)):
							discoverDynamicCall(callee, arguments, expression.pos);
							visit(callee);
							for (argument in arguments)
								visit(argument);
						case _:
							if (isDirectStaticFunctionExpression(callee) && hasReachableStaticTarget(callee)) {
								final targetId = directStaticFunctionId(callee, arguments);
								final target = functionsById.get(targetId);
								if (target != null) {
									for (index in arguments.length...target.parameters.length)
										if (target.parameters[index].mapping.kind == CBVKDynamic)
											discoverDynamicNull(expression.pos);
									for (index in 0...arguments.length)
										if (index < target.parameters.length) {
											final argument = arguments[index];
											final parameter = target.parameters[index];
											if (parameter.mapping.kind == CBVKDynamic) {
												final adapter = dynamicAdapterForBoxSource(argument, 'TCall(argument:$index,target=$targetId)');
												if (adapter != null)
													dynamicRegistry.requireBox(adapter, sourceSpan(argument.pos));
											} else if (isDynamicSourceType(argument.t)) {
												final adapter = dynamicRegistry.requireType(parameter.mapping, sourceSpan(argument.pos));
												if (adapter != null)
													dynamicRegistry.requireUnbox(adapter, sourceSpan(argument.pos));
											}
										}
								}
							} else
								discoverDynamicArguments(callee, arguments);
							TypedExprTools.iter(expression, visit);
					}
				case TBinop(OpEq | OpNotEq, left, right) if (isDynamicSourceType(left.t) || isDynamicSourceType(right.t)):
					final leftAdapter = discoverDynamicOperand(left, "Dynamic equality left");
					final rightAdapter = discoverDynamicOperand(right, "Dynamic equality right");
					if (leftAdapter != null && rightAdapter != null)
						comparisons.push({
							left: left,
							right: right,
							leftAdapter: leftAdapter,
							rightAdapter: rightAdapter,
							source: sourceSpan(expression.pos)
						});
					visit(left);
					visit(right);
				case TConst(TNull) if (isDynamicSourceType(expression.t)):
					// Haxe already gives this null the type Dynamic, so no type
					// boundary shows that it still needs a box.
					discoverDynamicNull(expression.pos);
				case TCast(inner, _):
					discoverDynamicBoundary(inner, expression.t, "TCast");
					visit(inner);
				case TReturn(value) if (value != null):
					if (prepared.returnMapping.kind == CBVKDynamic) {
						final adapter = dynamicAdapterForBoxSource(value, "TReturn");
						if (adapter != null)
							dynamicRegistry.requireBox(adapter, sourceSpan(value.pos));
					} else if (isDynamicSourceType(value.t)) {
						final adapter = dynamicRegistry.requireType(prepared.returnMapping, sourceSpan(value.pos));
						if (adapter != null)
							dynamicRegistry.requireUnbox(adapter, sourceSpan(value.pos));
					}
					visit(value);
				case _:
					TypedExprTools.iter(expression, visit);
			}
		}

		visit(prepared.bodyExpression);
		for (comparison in comparisons) {
			final leftTypes = possibleDynamicTypes(comparison.left, comparison.leftAdapter);
			final rightTypes = possibleDynamicTypes(comparison.right, comparison.rightAdapter);
			if (leftTypes != null && rightTypes != null)
				for (pair in comparableDynamicPairs(leftTypes, rightTypes))
					dynamicRegistry.requireEqual(pair.left, pair.right, comparison.source);
		}
	}

	/**
		Register the boxes for arguments of a method or a stored function.

		The callee's own type tells which parameters are Dynamic. Static calls that
		are not direct Haxe calls stay out: the compiler gives some of them, such as
		`Sys.println`, special code that boxes nothing.
	**/
	function discoverDynamicArguments(callee:TypedExpr, arguments:Array<TypedExpr>):Void {
		switch unwrapExpression(callee).expr {
			case TField(_, FStatic(_, _) | FEnum(_, _)) | TConst(TSuper):
				return;
			case _:
		}
		switch TypeTools.follow(callee.t) {
			case TFun(parameters, _):
				for (index in 0...arguments.length)
					if (index < parameters.length)
						discoverDynamicBoundary(arguments[index], parameters[index].t, 'TCall(argument:$index)');
				for (index in arguments.length...parameters.length)
					if (isDynamicSourceType(parameters[index].t))
						discoverDynamicNull(callee.pos);
			case _:
		}
	}

	/** Register the box for a null, also for an argument that the caller leaves out. */
	function discoverDynamicNull(position:Position):Void {
		final source = sourceSpan(position);
		dynamicRegistry.requireBox(dynamicRegistry.requireNull(source), source);
	}

	/** The Dynamic local that this expression reads directly, or `null`. */
	function dynamicLocal(expression:TypedExpr):Null<{read:TypedExpr, variable:TVar}> {
		final read = dynamicSource(expression);
		return switch read.expr {
			case TLocal(variable) if (isDynamicSourceType(variable.t)): {read: read, variable: variable};
			case _: null;
		};
	}

	/**
		Remove casts that only turn a value into Dynamic, with parentheses and metadata.

		Haxe also adds such a cast when it inlines a function with a Dynamic
		parameter. The value behind it still has its exact type. A cast to any other
		type stays, because it checks the value and gives it a new static type.
	**/
	function dynamicSource(expression:TypedExpr):TypedExpr
		return switch expression.expr {
			case TParenthesis(inner) | TMeta(_, inner): dynamicSource(inner);
			case TCast(inner, _) if (isDynamicSourceType(expression.t)): dynamicSource(inner);
			case _: expression;
		};

	/**
		List every exact type that a Dynamic operand can have here.

		The result is `null` when one of the values that can reach a local has no
		known type. `known` is the type that the compiler found for the operand
		itself. It answers for an operand that is not a local.
	**/
	function possibleDynamicTypes(expression:TypedExpr, known:CPreparedBodyDynamicType):Null<Array<CPreparedBodyDynamicType>> {
		final local = dynamicLocal(expression);
		if (local == null)
			return [known];
		final types = reachingDynamicTypes(local.read, local.variable);
		return types != null && types.length == 0 ? [known] : types;
	}

	/**
		List the type of each value that can reach a read, or `null` when one is unknown.

		The list is empty when no assignment has a type yet. After a search that
		means that every one of them stops the program before it stores a value.
	**/
	function reachingDynamicTypes(read:TypedExpr, variable:TVar):Null<Array<CPreparedBodyDynamicType>> {
		final flow = dynamicFlow ?? new CBodyDynamicFlow(prepared.bodyExpression, type -> isDynamicSourceType(type),
			(subject, cases) -> isExhaustiveEnumAbstractSwitch(subject, cases) || isExhaustiveEnumValueSwitch(subject, cases));
		dynamicFlow = flow;
		final types:Array<CPreparedBodyDynamicType> = [];
		for (definition in flow.reaching(read, variable)) {
			final value = definition.value;
			final found = value == null ? null : dynamicTypesOfDefinition(definition.id, value);
			if (found == null)
				return null;
			for (type in found)
				if (!types.contains(type))
					types.push(type);
		}
		return types;
	}

	/**
		Find the types of one assignment, or `null` when they are unknown.

		An assignment can depend on itself through a loop, as in `d = d.next`. The
		search therefore repeats in rounds. A round visits each assignment once and
		uses the types that are known so far. A round that finds nothing new ends the
		search, and its answers are kept. Types are only added, so the search ends.
	**/
	function dynamicTypesOfDefinition(id:Int, value:TypedExpr):Null<Array<CPreparedBodyDynamicType>> {
		final round = dynamicTypeRound;
		final known = dynamicDefinitionTypes.get(id);
		if (known != null && (round == null || round.exists(id)))
			return known.unknown ? null : known.types;
		if (round != null)
			return updateDynamicDefinition(id, value, round);

		var visited:Map<Int, Bool>;
		var result:Null<Array<CPreparedBodyDynamicType>>;
		do {
			visited = [for (settled in settledDynamicDefinitions.keys()) settled => true];
			dynamicTypeRound = visited;
			dynamicTypeRoundChanged = false;
			result = updateDynamicDefinition(id, value, visited);
		} while (dynamicTypeRoundChanged);
		dynamicTypeRound = null;
		// An earlier round can visit an assignment that the last one did not need.
		for (candidate in [for (candidate in dynamicDefinitionTypes.keys()) candidate])
			if (visited.exists(candidate))
				settledDynamicDefinitions.set(candidate, true);
			else
				dynamicDefinitionTypes.remove(candidate);
		return result;
	}

	/** Visit one assignment in the current round and add the types that it has now. */
	function updateDynamicDefinition(id:Int, value:TypedExpr, round:Map<Int, Bool>):Null<Array<CPreparedBodyDynamicType>> {
		round.set(id, true);
		final entry:DynamicDefinitionTypes = dynamicDefinitionTypes.get(id) ?? {types: [], unknown: false};
		dynamicDefinitionTypes.set(id, entry);
		final found = dynamicTypesForExpression(value, "Dynamic assignment");
		if (found == null) {
			dynamicTypeRoundChanged = dynamicTypeRoundChanged || !entry.unknown;
			entry.unknown = true;
		} else
			for (type in found)
				if (!entry.types.contains(type)) {
					entry.types.push(type);
					dynamicTypeRoundChanged = true;
				}
		return entry.unknown ? null : entry.types;
	}

	/** Ask Haxe itself whether String or Array declares a member. */
	static function coreTypeHasMember(typeName:String, member:String):Bool
		return switch Context.getType(typeName) {
			case TInst(reference, _): reference.get().fields.get().filter(field -> field.name == member).length > 0;
			case _: false;
		};

	/** Look up one member of one exact type. */
	function dynamicMemberSupport(type:CPreparedBodyDynamicType, member:DynamicMember):DynamicMemberSupport {
		final mapping = type.mapping;
		final ready = mapping != null && switch member {
			case DMField(name): dynamicField(mapping, name) != null;
			case DMMethod(name): dynamicMethod(mapping, name) != null;
			case DMCall: mapping.functionValue() != null;
		};
		if (ready)
			return DMSReady;
		return switch member {
			case DMCall: DMSMissing;
			case DMField(name) | DMMethod(name):
				switch type.category {
					case IRDCNull | IRDCBool | IRDCInt | IRDCFloat | IRDCEnum: DMSMissing;
					case IRDCString: coreTypeHasMember("String", name) ? DMSUnsupported : DMSMissing;
					case IRDCArray: coreTypeHasMember("Array", name) ? DMSUnsupported : DMSMissing;
					case IRDCObject:
						final classValue = mapping == null ? null : mapping.classValue();
						final declared = classValue != null ? classValue.hasMember(name) : mapping != null && dynamicField(mapping, name) != null;
						declared ? DMSUnsupported : DMSMissing;
					case IRDCFunction | IRDCTypeValue: DMSUnsupported;
				}
		};
	}

	/**
		Select the possible receiver types that have the requested member.

		One entry is an exact answer. A type without the member, such as null, is
		left out: the generated type check stops the program before it reads one.
		The result is `null` when a type can have the member but generated C cannot
		use it, such as `length` of a String. Leaving that type out would stop a
		valid program.
	**/
	function dynamicMemberOwners(types:Array<CPreparedBodyDynamicType>, member:DynamicMember):Null<Array<CPreparedBodyDynamicType>> {
		final owners:Array<CPreparedBodyDynamicType> = [];
		for (type in types)
			switch dynamicMemberSupport(type, member) {
				case DMSReady:
					owners.push(type);
				case DMSMissing:
				case DMSUnsupported:
					return null;
			}
		return owners;
	}

	/** The only type that has the member, or `null` when there is none or a choice. */
	function onlyDynamicMemberOwner(receiver:TypedExpr, member:DynamicMember):Null<CPreparedBodyDynamicType> {
		final types = dynamicTypesForExpression(receiver, "Dynamic member receiver");
		final owners = types == null ? null : dynamicMemberOwners(types, member);
		return owners != null && owners.length == 1 ? owners[0] : null;
	}

	/**
		List the types that a member of a Dynamic receiver can give.

		`typeOf` reads the declared type from the only owner. The list is empty when
		no owner is known yet, and `null` when the owner is not exact.
	**/
	function dynamicMemberTypes(receiver:TypedExpr, member:DynamicMember, position:Position,
			typeOf:CBodyValueType->Null<CBodyValueType>):Null<Array<CPreparedBodyDynamicType>> {
		final types = dynamicTypesForExpression(receiver, "Dynamic member receiver");
		final owners = types == null ? null : dynamicMemberOwners(types, member);
		if (owners == null || owners.length > 1)
			return null;
		if (owners.length == 0)
			return [];
		final owner = owners[0].mapping;
		final result = owner == null ? null : typeOf(owner);
		final adapter = result == null ? null : dynamicRegistry.requireType(result, sourceSpan(position));
		return adapter == null ? null : [adapter];
	}

	/**
		Return the exact receiver type for lowering, or reject the use.

		Two possible types with the same member need a run-time choice that generated
		C does not have yet. Using one of them would stop a valid program.
	**/
	function requireDynamicMemberOwner(value:LoweredValue, receiver:TypedExpr, role:String, member:DynamicMember):CPreparedBodyDynamicType {
		final known = requireDynamicAdapter(value, receiver.pos, role);
		final types = possibleDynamicTypes(receiver, known) ?? [known];
		final owners = dynamicMemberOwners(types, member);
		if (owners == null && types.length > 1)
			return unsupported(receiver, 'Dynamic($role can-hold-a-type-with-an-unsupported-member)');
		if (owners != null && owners.length > 1)
			return unsupported(receiver, 'Dynamic($role can-hold-several-types-with-this-member)');
		return owners != null && owners.length == 1 ? owners[0] : known;
	}

	/** Recognize the `null` literal for a slot whose type has a null value. */
	static function isNullForDynamicSlot(operand:TypedExpr, slot:CPreparedBodyDynamicType):Bool
		return switch unwrapExpression(operand).expr {
			case TConst(TNull): switch slot.category {
					case IRDCString | IRDCArray: true;
					case IRDCObject: slot.storage == IRDSManagedReference;
					case _: false;
				}
			case _: false;
		};

	/** Accept a value of the slot's exact type, or `null` when the slot can hold it. */
	function fitsDynamicSlot(operand:TypedExpr, actual:CPreparedBodyDynamicType, slot:CPreparedBodyDynamicType):Bool
		return isNullForDynamicSlot(operand, slot) || hasOnlyDynamicType(operand, actual, slot);

	/** Register the box that a typed slot needs for one operand. */
	function discoverDynamicSlotOperand(operand:TypedExpr, slot:CPreparedBodyDynamicType, role:String):Null<CPreparedBodyDynamicType> {
		if (!isNullForDynamicSlot(operand, slot))
			return discoverDynamicOperand(operand, role);
		// Dynamic can hold an object only when the collector owns its class. This
		// null can be the only Dynamic value of the class, so ask for that here.
		final mapping = slot.mapping;
		if (mapping != null && slot.storage == IRDSManagedReference)
			aggregateRegistry.requireEscapingReturnClasses(mapping);
		dynamicRegistry.requireBox(slot, sourceSpan(operand.pos));
		return slot;
	}

	/** Tell whether an operand always has the exact type that a typed slot needs. */
	function hasOnlyDynamicType(operand:TypedExpr, actual:CPreparedBodyDynamicType, expected:CPreparedBodyDynamicType):Bool {
		final types = possibleDynamicTypes(operand, actual);
		return types != null && types.length == 1 && types[0].id == expected.id;
	}

	/**
		Select the type pairs that a comparison must test.

		Pairs that can never be equal, such as a String with an Int, add nothing.
		One pair always remains, so that a comparison with a constant answer is
		still an ordinary operation.
	**/
	static function comparableDynamicPairs(left:Array<CPreparedBodyDynamicType>,
			right:Array<CPreparedBodyDynamicType>):Array<{left:CPreparedBodyDynamicType, right:CPreparedBodyDynamicType}> {
		final pairs = [
			for (leftType in left)
				for (rightType in right)
					if (leftType.canEqual(rightType))
						{left: leftType, right: rightType}
		];
		return pairs.length > 0 ? pairs : [{left: left[0], right: right[0]}];
	}

	/** Register one typed-to-Dynamic box or Dynamic-to-typed checked cast. */
	function discoverDynamicBoundary(sourceExpression:TypedExpr, targetType:Type, role:String):Null<CPreparedBodyDynamicType> {
		final sourceDynamic = isDynamicSourceType(sourceExpression.t);
		final targetDynamic = isDynamicSourceType(targetType);
		if (sourceDynamic == targetDynamic)
			return sourceDynamic ? dynamicAdapterForExpression(sourceExpression, role) : null;
		final source = sourceSpan(sourceExpression.pos);
		if (targetDynamic) {
			final adapter = dynamicAdapterForBoxSource(sourceExpression, role);
			if (adapter != null)
				dynamicRegistry.requireBox(adapter, source);
			return adapter;
		}
		final mapping = bodyValueType(targetType, sourceExpression.pos, '$role:Dynamic-unbox-target');
		final adapter = dynamicRegistry.requireType(mapping, source);
		if (adapter != null)
			dynamicRegistry.requireUnbox(adapter, source);
		return adapter;
	}

	/** Return the exact adapter that a source expression contributes to Dynamic. */
	function dynamicAdapterForBoxSource(boxed:TypedExpr, role:String):Null<CPreparedBodyDynamicType> {
		final expression = dynamicSource(boxed);
		return switch unwrapExpression(expression).expr {
			case TConst(TNull): dynamicRegistry.requireNull(sourceSpan(expression.pos));
			case TTypeExpr(moduleType): dynamicRegistry.requireTypeValue(dynamicTypeValueKey(moduleType), sourceSpan(expression.pos));
			case TLocal(variable) if (isDynamicSourceType(expression.t)): dynamicAdapterForExpression(expression, role);
			case _:
				final mapping = bodyValueType(expression.t, expression.pos, '$role:Dynamic-box-source');
				final adapter = dynamicRegistry.requireType(mapping, sourceSpan(expression.pos));
				if (adapter != null && adapter.storage == IRDSManagedReference)
					aggregateRegistry.requireEscapingReturnClasses(mapping);
				adapter;
		};
	}

	/** Resolve one Dynamic operand without widening its known source family. */
	function dynamicAdapterForExpression(operand:TypedExpr, role:String):Null<CPreparedBodyDynamicType> {
		final types = dynamicTypesForExpression(operand, role);
		return types != null && types.length > 0 ? types[0] : null;
	}

	/**
		List the exact types that one operand can have, or `null` when one is unknown.

		A cast to a concrete type decides the type of its value, also when the cast
		contains a Dynamic value. For example, an Int that becomes a Float is stored
		as a Float. Only an operand that is still Dynamic needs a search.
	**/
	function dynamicTypesForExpression(operand:TypedExpr, role:String):Null<Array<CPreparedBodyDynamicType>> {
		final expression = dynamicSource(operand);
		if (!isDynamicSourceType(expression.t))
			return onlyDynamicType(dynamicAdapterForBoxSource(expression, role));
		return switch expression.expr {
			case TLocal(variable) if (isDynamicSourceType(variable.t)): reachingDynamicTypes(expression, variable);
			case TField(receiver, FDynamic(name)): dynamicMemberTypes(receiver, DMField(name), expression.pos, owner -> {
					final field = dynamicField(owner, name);
					field == null ? null : field.mapping;
				});
			case TCall(callee, _):
				switch unwrapExpression(callee).expr {
					case TField(receiver, FDynamic(name)): dynamicMemberTypes(receiver, DMMethod(name), expression.pos, owner -> {
							final method = dynamicMethod(owner, name);
							method == null ? null : method.result;
						});
					case _: dynamicMemberTypes(callee, DMCall, expression.pos, owner -> {
							final signature = owner.functionValue();
							signature == null ? null : signature.result;
						});
				}
			case TConst(TNull) | TTypeExpr(_): onlyDynamicType(dynamicAdapterForBoxSource(expression, role));
			case _: null;
		};
	}

	/** Put one known type in a list; an unknown type stays unknown. */
	static function onlyDynamicType(type:Null<CPreparedBodyDynamicType>):Null<Array<CPreparedBodyDynamicType>>
		return type == null ? null : [type];

	/** Ensure a typed equality operand is boxed before exact Dynamic comparison. */
	function discoverDynamicOperand(expression:TypedExpr, role:String):Null<CPreparedBodyDynamicType> {
		final adapter = isDynamicSourceType(expression.t) ? dynamicAdapterForExpression(expression, role) : dynamicAdapterForBoxSource(expression, role);
		final operandFreeBox = switch unwrapExpression(expression).expr {
			case TConst(TNull) | TTypeExpr(_): true;
			case _: false;
		};
		if (adapter != null && (!isDynamicSourceType(expression.t) || operandFreeBox))
			dynamicRegistry.requireBox(adapter, sourceSpan(expression.pos));
		return adapter;
	}

	/** Register one exact field get or set with a numeric member token. */
	function discoverDynamicField(receiver:TypedExpr, name:String, assigned:Null<TypedExpr>, write:Bool, position:Position):Void {
		final owner = onlyDynamicMemberOwner(receiver, DMField(name));
		if (owner == null || owner.mapping == null)
			return;
		final field = dynamicField(owner.mapping, name);
		if (field == null)
			return;
		final valueAdapter = dynamicRegistry.requireType(field.mapping, sourceSpan(position));
		if (valueAdapter == null)
			return;
		final member = dynamicRegistry.requireField(owner, name, valueAdapter, field.mutable, sourceSpan(position));
		if (write) {
			if (assigned != null) {
				final assignedAdapter = discoverDynamicSlotOperand(assigned, valueAdapter, 'Dynamic field `$name` assignment');
				if (assignedAdapter == null)
					return;
			}
			dynamicRegistry.requireSet(member, sourceSpan(position));
		} else {
			dynamicRegistry.requireGet(member, sourceSpan(position));
		}
	}

	/** Register a direct Dynamic member call without creating a bound method. */
	function discoverDynamicInvoke(receiver:TypedExpr, name:String, arguments:Array<TypedExpr>, position:Position):Void {
		final owner = onlyDynamicMemberOwner(receiver, DMMethod(name));
		if (owner == null || owner.mapping == null)
			return;
		final method = dynamicMethod(owner.mapping, name);
		if (method == null)
			return;
		final shape = dynamicRegistry.requireCallShape(method.parameters, method.result, sourceSpan(position));
		if (shape == null || arguments.length != method.parameters.length)
			return;
		for (index in 0...arguments.length)
			discoverDynamicSlotOperand(arguments[index], shape.parameterTypes[index], 'Dynamic method `$name` argument $index');
		final member = dynamicRegistry.requireMethod(owner, name, shape, method.targetId, sourceSpan(position));
		dynamicRegistry.requireInvoke(member, shape, sourceSpan(position));
	}

	/** Register a checked call through one exact non-capturing function adapter. */
	function discoverDynamicCall(callee:TypedExpr, arguments:Array<TypedExpr>, position:Position):Void {
		final callable = onlyDynamicMemberOwner(callee, DMCall);
		if (callable == null || callable.mapping == null)
			return;
		final signature = callable.mapping.functionValue();
		if (signature == null || arguments.length != signature.parameters.length)
			return;
		final shape = dynamicRegistry.requireCallShape(signature.parameters, signature.result, sourceSpan(position));
		if (shape == null)
			return;
		for (index in 0...arguments.length)
			discoverDynamicSlotOperand(arguments[index], shape.parameterTypes[index], 'Dynamic function argument $index');
		dynamicRegistry.requireCall(callable, shape, sourceSpan(position));
	}

	/** Canonical identity for one opaque source type value. */
	static function dynamicTypeValueKey(moduleType:ModuleType):String {
		return switch moduleType {
			case TClassDecl(reference):
				final value = reference.get();
				value.pack.concat([value.name]).join(".");
			case TEnumDecl(reference):
				final value = reference.get();
				value.pack.concat([value.name]).join(".");
			case TTypeDecl(reference):
				final value = reference.get();
				value.pack.concat([value.name]).join(".");
			case TAbstract(reference):
				final value = reference.get();
				value.pack.concat([value.name]).join(".");
		};
	}

	/** Resolve a field from the exact record or class adapter. */
	function dynamicField(owner:CBodyValueType, name:String):Null<{mapping:CBodyValueType, mutable:Bool}> {
		final aggregate = owner.aggregateValue();
		if (aggregate != null)
			for (field in aggregate.fields)
				if (field.name == name)
					return {mapping: field.type, mutable: field.mutable};
		final classValue = owner.classValue();
		if (classValue != null) {
			final field = classValue.field(name);
			if (field != null)
				return {mapping: field.type, mutable: field.mutable};
		}
		return null;
	}

	/**
		Resolve one exact concrete-class method from the prepared callable index.

		Only an instance method has the `parameter.self` receiver. A static function
		can have the same name and take the same class first, but Haxe never calls
		it through an object.
	**/
	function dynamicMethod(owner:CBodyValueType, name:String):Null<{targetId:String, parameters:Array<CBodyValueType>, result:CBodyValueType}> {
		final ownerClass = owner.classValue();
		if (ownerClass == null)
			return null;
		for (candidate in functionsById) {
			if (candidate.fieldName != name || candidate.parameters.length == 0 || candidate.parameters[0].ir.id != "parameter.self")
				continue;
			final receiver = candidate.parameters[0].mapping.classValue();
			if (receiver == null || receiver.instanceId != ownerClass.instanceId)
				continue;
			return {
				targetId: candidate.irId,
				parameters: [
					for (index in 1...candidate.parameters.length)
						candidate.parameters[index].mapping
				],
				result: candidate.returnMapping
			};
		}
		return null;
	}

	/**
		Recognize Dynamic through typedef aliases without classifying it as data.

		`Null<Dynamic>` is Dynamic too, because Dynamic already has a null value.
		Haxe writes this type itself for an optional parameter such as `?d:Dynamic`.
	**/
	function isDynamicSourceType(type:Type, depth:Int = 0):Bool {
		if (depth > 32)
			return false;
		return switch applyCurrentSpecialization(type) {
			case TDynamic(_): true;
			case TAbstract(reference, [inner]) if (reference.get().name == "Null" && reference.get().pack.length == 0):
				isDynamicSourceType(inner, depth + 1);
			case TMono(reference): final resolved = reference.get(); resolved != null && isDynamicSourceType(resolved, depth + 1);
			case TLazy(resolve): isDynamicSourceType(resolve(), depth + 1);
			case TType(reference, parameters):
				final definition = reference.get();
				isDynamicSourceType(TypeTools.applyTypeParameters(definition.type, definition.params, parameters), depth + 1);
			case _: false;
		};
	}

	/**
		Discover representation-changing types without emitting instructions.

		Function bodies are built only after every builder completes this walk. That
		makes `Array<Class>` selection independent of module or function discovery
		order: all uses of one nominal class see the same direct or collector-backed
		representation.
	**/
	public function discoverManagedRepresentations():Void
		discoverManagedExpression(prepared.bodyExpression);

	/**
		Remove stack-borrow restrictions after a class gains collector ownership.

		Function signatures are prepared before the whole-program representation
		fixed point. A parameter initially looks like a caller-owned stack pointer,
		but `Array<Class>` can later prove that every instance has stable traced
		storage. Such a pointer may safely be stored in another traced object; exact
		root planning, rather than the old stack-borrow rule, owns its lifetime.
	**/
	public function completeManagedRepresentations():Void {
		for (parameter in prepared.parameters) {
			final classValue = parameter.mapping.classValue();
			if (classValue != null && classValue.managedByCollector)
				borrowedReferenceValueIds.remove(parameter.ir.id);
		}
	}

	/**
		Settle shared facts that are first visible inside a typed function body.

		Function preparation already owns signatures and most type layouts. This
		prepass adds only facts whose first reachable use can occur in an
		expression: imported C calls/constants, local enum values, `Null<T>`
		wrappers, map specializations, and imported or typedef-backed values that
		reveal one of those families. It deliberately does not materialize every
		anonymous literal; authoritative lowering may use such a literal only as
		input to an imported C struct. It emits no HxcIR and retains no expression;
		ordinary construction still validates and lowers the body afterward.
	**/
	public function discoverSharedBodySemantics():Void {
		// A static-field initializer writes its destination even when its source
		// expression never reads that field. Register the destination before the
		// replay revision freezes the function-free program. Otherwise the cached
		// function can retain an initialize-global instruction whose global is
		// absent from the program, and validation correctly stops compilation.
		switch prepared.role {
			case PBRStaticFieldInitializer(globalId):
				if (globalRegistry.admittedForReplayPrepass(globalId))
					globalRegistry.requireId(globalId, prepared.bodyExpression, unsupportedAt);
			case PBRFunction | PBRConstructor(_) | PBRClassInitializer:
		}
		function visit(expression:TypedExpr):Void {
			// `trace(value)` includes compiler-created source metadata whose Array
			// is not application data. Match the representation prepass and inspect
			// only the user value that ordinary trace lowering consumes.
			switch expression.expr {
				case TCall(callee, arguments) if (isHaxeLogTrace(callee)):
					if (arguments.length > 0)
						visit(arguments[0]);
					return;
				case _:
			}
			// Haxe types a fixed `CArray` literal as an ordinary Array expression
			// before the destination abstract supplies its storage contract.
			// Authoritative lowering consumes that literal contextually and the
			// admitted element types are direct primitives, so entering its
			// compiler-shaped subtree here would invent a managed Array and hxrt
			// dependency that the program never uses.
			switch expression.expr {
				case TVar(variable, _) if (CBodyFixedArray.isCArrayType(applyCurrentSpecialization(variable.t))):
					return;
				case _:
			}

			switch expression.expr {
				case TCall(callee, arguments):
					aggregateRegistry.importFunction(callee, expression.pos, input.sourcePath);
					switch unwrapExpression(callee).expr {
						case TField(receiver, FInstance(owner, _, fieldReference))
							if (CBodyArrayRecognition.isCoreArray(owner) && fieldReference.get().name == "sort"):
							final receiverType = bodyValueType(receiver.t, receiver.pos, "shared-body-plan:Array.sort-receiver");
							final array = receiverType.arrayValue();
							if (array == null)
								unsupportedAt(receiver.pos, "TCall(Array.sort:shared-plan-receiver-identity-lost)");
							aggregateRegistry.requireArraySort(array);
						case _:
					}
				case TField(_, FEnum(enumReference, enumField)) if (!isFunctionType(expression.t)):
					aggregateRegistry.importEnumConstant(enumReference, enumField, expression.pos, input.sourcePath);
				case TField(_, FStatic(classReference, fieldReference)) if (!isFunctionType(expression.t)):
					final imported = aggregateRegistry.importStaticConstant(classReference, fieldReference, expression.pos, input.sourcePath);
					// Existing C constants belong to the import plan. An ordinary
					// Haxe static field instead belongs to the program's global set.
					// Discovering it here gives a replayed load the same destination
					// that authoritative body construction would register.
					final owner = classReference.get();
					final globalId = BodyGlobalRegistry.globalId(owner.pack.concat([owner.name]).join("."), fieldReference.get().name);
					if (imported == null && globalRegistry.admittedForReplayPrepass(globalId))
						globalRegistry.require(classReference, fieldReference, expression, unsupportedAt);
				case _:
			}

			// A type expression names a declaration; it is not itself a runtime
			// value. Mapping its compiler-internal `Class<T>` carrier would invent a
			// representation that ordinary body lowering never requests.
			switch expression.expr {
				case TTypeExpr(_):
					return;
				case _:
			}
			// A bare `null` carries no representation by itself. Its surrounding
			// declaration, assignment, call parameter, or return contract supplies
			// the value type that authoritative lowering must map. Trying to map
			// the compiler-inferred `Null<T>` on the constant can instead inspect an
			// unsupported `T` earlier than ordinary lowering and move the useful
			// `CDiagnosticId.UnsupportedExpression` diagnostic to this output-inert
			// discovery pass.
			switch expression.expr {
				case TConst(TNull):
					return;
				case _:
			}
			// A declaration expression itself is typed `Void`; the declared local
			// carries the Map/optional type. Authoritative TVar lowering maps that
			// type at the full declaration range before it lowers the initializer.
			// Preserve both the discovery order and the useful source location,
			// rather than first discovering the family at a narrow `[]` literal.
			switch expression.expr {
				case TVar(variable, initializer):
					final variableType = applyCurrentSpecialization(variable.t);
					// A local can be the first storage boundary that makes a
					// non-signature enum or closed-record layout reachable. Discover
					// the layout at this same full declaration range that
					// authoritative TVar lowering uses. This is deliberately about
					// the declared local, not every object-literal child: an imported
					// C struct may consume a literal contextually without ever
					// materializing that anonymous Haxe record.
					if (isLocalEnumType(variableType) || isLocalAggregateType(variableType) || mayDiscoverSharedBodyType(variableType))
						localStorageValueType(variable, initializer, expression.pos, ("shared-body-plan:TVar(" + variable.name + ")"));
				case _:
			}
			if (mayDiscoverSharedBodyType(applyCurrentSpecialization(expression.t)))
				bodyValueType(expression.t, expression.pos, ("shared-body-plan:" + (nodeName(expression))));
			switch expression.expr {
				case TCall(callee, [argument]) if (isAbstractMethod(callee, "c.StructInit", "make")):
					// StructInit uses the object literal only as named input for an
					// imported C struct. Authoritative lowering maps the call's result
					// type, then lowers each field against that imported layout; it
					// never materializes the literal's anonymous Haxe record. Visit
					// the field values but skip the wrapper so the replay prepass
					// cannot add unused anonymous structs to generated headers.
					visit(callee);
					switch unwrapExpression(argument).expr {
						case TObjectDecl(fields):
							for (field in fields)
								visit(field.expr);
						case _:
							visit(argument);
					}
				case TCall(callee, []) if (isAbstractMethod(callee, "c.StructInit", "zero")):
					visit(callee);
				case TBlock(expressions):
					var index = 0;
					while (index < expressions.length) {
						final spanLoop = index + 1 < expressions.length ? spanLoopSyntax(expressions[index], expressions[index + 1]) : null;
						if (spanLoop != null) {
							// Direct span lowering consumes the generated cursor, condition,
							// and primitive element binding. Only the user body can add
							// shared representations; registering Iterator<T> here would
							// invent a runtime dependency before replay freezes its plan.
							for (nested in spanLoop.body)
								visit(nested);
							index += 2;
						} else {
							visit(expressions[index]);
							index++;
						}
					}
				case _:
					TypedExprTools.iter(expression, visit);
			}
		}
		visit(prepared.bodyExpression);
	}

	/**
		Identify only type families proven to be discovered during body lowering.

		Primitive values and ordinary nominal classes named by signatures are
		already planned during preparation. A local enum can first appear only
		inside a function body, so discovery must register that closed layout before
		the replay revision freezes. The contribution inventory also found
		body-time optionals, map carriers, and imported values. Typedefs and
		non-core abstracts are unwrapped only so they can reveal one of those proven
		families. Anonymous literals remain excluded because authoritative lowering
		may consume one only as contextual input without materializing its record.
	**/
	static function mayDiscoverSharedBodyType(type:Type, depth:Int = 0):Bool {
		if (depth > 32)
			return false;
		return switch type {
			case TMono(reference): final resolved = reference.get(); resolved != null && mayDiscoverSharedBodyType(resolved, depth + 1);
			case TLazy(resolve):
				mayDiscoverSharedBodyType(resolve(), depth + 1);
			case TType(reference, parameters):
				final value = reference.get();
				if (value.pack.length == 0
					&& (value.name == "Iterator" || value.name == "KeyValueIterator")) true; else
					mayDiscoverSharedBodyType(TypeTools.applyTypeParameters(value.type, value.params, parameters), depth
					+ 1);
			case TAnonymous(_):
				false;
			case TAbstract(reference, parameters):
				final value = reference.get();
				final path = value.pack.concat([value.name]).join(".");
				if (value.name == "Null" || value.name == "Map") {
					true;
				} else if (value.meta.has(":coreType") || value.pack.join(".") == "c") {
					false;
				} else {
					mayDiscoverSharedBodyType(TypeTools.applyTypeParameters(value.type, value.params, parameters), depth + 1);
				}
			case TInst(reference, _):
				final value = reference.get();
				final packageName = value.pack.join(".");
				// Concrete standard Array cursors are runtime Iterator carriers, not
				// ordinary generic classes. Discover each element specialization before
				// replay freezes so authoritative lowering cannot change the plan.
				CBodyDateRecognition.isCoreDateClass(value)
				|| CBodyIteratorRecognition.arrayKindClass(value) != null
				|| value.meta.has(":c.layout")
				|| (packageName == "haxe.ds"
					&& (value.name == "IntMap" || value.name == "StringMap")) // A local may be the program's first and only Bytes owner. Register
				// that managed representation during the output-inert prepass so
				// authoritative lowering cannot change the settled replay plan.
				|| (packageName == "haxe.io" && value.name == "Bytes");
			case TEnum(_, _):
				false;
			case _:
				false;
		};
	}

	/** Recognize an enum whose first runtime storage can be a local declaration. */
	static function isLocalEnumType(type:Type, depth:Int = 0):Bool {
		if (depth > 32)
			return false;
		return switch type {
			case TMono(reference): final resolved = reference.get(); resolved != null && isLocalEnumType(resolved, depth + 1);
			case TLazy(resolve):
				isLocalEnumType(resolve(), depth + 1);
			case TType(reference, parameters):
				final value = reference.get();
				isLocalEnumType(TypeTools.applyTypeParameters(value.type, value.params, parameters), depth + 1);
			case TEnum(_, _):
				true;
			case _:
				false;
		};
	}

	/** Recognize a closed-record type whose first real storage is a local. */
	static function isLocalAggregateType(type:Type, depth:Int = 0):Bool {
		if (depth > 32)
			return false;
		return switch type {
			case TMono(reference): final resolved = reference.get(); resolved != null && isLocalAggregateType(resolved, depth + 1);
			case TLazy(resolve):
				isLocalAggregateType(resolve(), depth + 1);
			case TType(reference, parameters):
				final value = reference.get();
				isLocalAggregateType(TypeTools.applyTypeParameters(value.type, value.params, parameters), depth + 1);
			case TAnonymous(reference):
				final anonymous = reference.get();
				switch anonymous.status {
					case AClosed | AConst:
						var dataOnly = anonymous.fields.length > 0;
						for (field in anonymous.fields)
							switch field.kind {
								case FVar(_, _):
								case FMethod(_):
									dataOnly = false;
							}
						dataOnly;
					case AOpened | AExtend(_) | AClassStatics(_) | AEnumStatics(_) | AAbstractStatics(_):
						false;
				}
			case _:
				false;
		};
	}

	function discoverManagedExpression(expression:TypedExpr):Void {
		// `trace(value)` arrives from Haxe as `haxe.Log.trace(value, info)`. The
		// second argument is compiler-built source metadata; custom trace values are
		// nested inside it as an Array. The trace lowerer validates that metadata and
		// currently rejects custom parameters. Treating the synthesized object as
		// ordinary gameplay/application data here would discover a managed Array and
		// replace the useful trace diagnostic with an unrelated representation error.
		switch expression.expr {
			case TCall(callee, arguments) if (isHaxeLogTrace(callee)):
				if (arguments.length > 0)
					discoverManagedExpression(arguments[0]);
				return;
			case _:
		}
		final expressionType = applyCurrentSpecialization(expression.t);
		// A fixed CArray literal is typed as an ordinary Array expression by the
		// Haxe frontend before its destination abstract supplies the storage
		// contract. The fixed-array lowering owns that contextual conversion.
		// Skipping the literal subtree here prevents discovery from inventing an
		// unused managed Array representation (and an hxrt dependency) for
		// runtime-free fixed storage. CArray elements are deliberately restricted
		// to direct primitive values, so no nested managed representation is lost.
		switch expression.expr {
			case TVar(variable, _) if (CBodyFixedArray.isCArrayType(applyCurrentSpecialization(variable.t))):
				return;
			case _:
		}
		final direct = directManagedTypeFacts(expressionType);
		if (direct == null ? CBodyArrayRecognition.isCoreArrayType(expressionType) : direct.array)
			bodyValueType(expressionType, expression.pos, "managed-representation-discovery:Array");
		if ((direct == null ? CBodyTypedMapRecognition.familyForMapType(expressionType) : direct.mapFamily) != null) {
			final knownLocal = switch expression.expr {
				case TLocal(variable): discoveryTypedMapsByCompilerId.get(variable.id);
				case _: null;
			};
			// `IMap` alone does not name a map representation. A local takes it from
			// its initializer. A cast takes it from the value inside, which the walk
			// visits next: Haxe writes `map.copy()` as a cast to `IMap` around the
			// exact map, and value lowering checks that inner type again.
			final deferredInterfaceView = switch expression.expr {
				case TVar(variable, _): CBodyTypedMapRecognition.isIMapType(applyCurrentSpecialization(variable.t));
				case TCast(_, _): CBodyTypedMapRecognition.isIMapType(expressionType);
				case _: false;
			};
			if (knownLocal == null && !deferredInterfaceView)
				bodyValueType(expressionType, expression.pos, "managed-representation-discovery:typed-map");
		}
		if (direct == null ? CBodyDateRecognition.isCoreDateType(expressionType) : direct.date) {
			final dateType = bodyValueType(expressionType, expression.pos, "managed-representation-discovery:Date");
			aggregateRegistry.requireEscapingReturnClasses(dateType);
		}
		switch expression.expr {
			case TVar(variable, initializer):
				final variableType = applyCurrentSpecialization(variable.t);
				final directVariable = directManagedTypeFacts(variableType);
				if (directVariable == null ? CBodyArrayRecognition.isCoreArrayType(variableType) : directVariable.array)
					bodyValueType(variableType, expression.pos, ("managed-representation-discovery:local:" + variable.name));
				if ((directVariable == null ? CBodyTypedMapRecognition.familyForMapType(variableType) : directVariable.mapFamily) != null) {
					final mapping = CBodyTypedMapRecognition.isIMapType(variableType)
						&& initializer != null ? discoveryTypedMapInitializerMapping(initializer,
							("managed-representation-discovery:typed-map-local:" + variable.name)) : bodyValueType(variableType, expression.pos,
							("managed-representation-discovery:typed-map-local:" + variable.name));
					discoveryTypedMapsByCompilerId.set(variable.id, mapping);
				}
				if (directVariable == null ? CBodyDateRecognition.isCoreDateType(variableType) : directVariable.date) {
					final dateType = bodyValueType(variableType, expression.pos, ("managed-representation-discovery:Date-local:" + variable.name));
					aggregateRegistry.requireEscapingReturnClasses(dateType);
				}
			case _:
		}
		TypedExprTools.iter(expression, discoverManagedExpression);
	}

	/** Recover an exact typed map through aliases introduced by standard-library inlining. */
	function discoveryTypedMapInitializerMapping(expression:TypedExpr, node:String):CBodyValueType {
		final unwrapped = unwrapExpression(expression);
		final local = switch unwrapped.expr {
			case TLocal(variable): discoveryTypedMapsByCompilerId.get(variable.id);
			case _: null;
		};
		if (local != null)
			return local;
		return bodyValueType(applyCurrentSpecialization(unwrapped.t), expression.pos, node);
	}

	/**
		Reuse this function's prior semantic result or build it normally.

		Function preparation and the shared representation prepass still run on
		every request. A hit skips only typed-body construction, then registers the
		exact function-owned names in the fresh symbol registry so whole-program
		collision resolution remains identical to a cold build.
	**/
	public function buildWithReplay():BuiltBodyFunctionReplayResolution {
		final resolution = CBodyFunctionReplayCache.resolve(prepared.irId, replayIdentity(), () -> {
			final reasonsBefore = aggregateRegistry.enumReasonCheckpoint();
			final built = build();
			final enumReasons = enumReplayReasons(aggregateRegistry.enumReasonsSince(reasonsBefore));
			return {
				ir: built.ir,
				localRequests: built.localRequests,
				spanLengthRequests: built.spanLengthRequests,
				temporaryRequests: built.temporaryRequests,
				tailArgumentRequests: built.tailArgumentRequests,
				labelRequests: built.labelRequests,
				enumReasons: enumReasons,
				runtimeRequirements: built.runtimeRequirements.map(requirement -> {
					featureId: requirement.featureId,
					operationId: requirement.operationId,
					surface: requirement.surface,
					source: requirement.source,
					position: requirement.position,
					kind: requirement.kind
				})
			};
		});
		final data = resolution.data;
		registerReplayRequests(data);
		for (reason in data.enumReasons)
			aggregateRegistry.addEnumReason(reason.instanceId, reason.source);
		return {
			result: {
				prepared: prepared,
				ir: data.ir,
				localRequests: data.localRequests,
				spanLengthRequests: data.spanLengthRequests,
				temporaryRequests: data.temporaryRequests,
				tailArgumentRequests: data.tailArgumentRequests,
				labelRequests: data.labelRequests,
				runtimeRequirements: data.runtimeRequirements.map(requirement -> new CBodyRuntimeRequirement(requirement.featureId, requirement.operationId,
					requirement.surface, requirement.source, requirement.position, requirement.kind))
			},
			reused: resolution.reused
		};
	}

	/** Sort this function's new ranges without revisiting the program's prior ranges. */
	static function enumReplayReasons(added:Map<String, Array<HxcSourceSpan>>):Array<CBodyFunctionReplayEnumReason> {
		final result:Array<CBodyFunctionReplayEnumReason> = [];
		for (instanceId => current in added) {
			for (source in current)
				result.push({instanceId: instanceId, source: source});
		}
		result.sort((left, right) -> {
			final byInstance = CBodyLowering.compareUtf8(left.instanceId, right.instanceId);
			return byInstance != 0 ? byInstance : CBodyLowering.compareUtf8(left.source.display(), right.source.display());
		});
		return result;
	}

	/**
		Build the complete per-function key without retaining compiler-owned nodes.

		The printed typed tree proves resolved Haxe structure and types. The
		separate pre-order range ledger makes comments, whitespace, and line moves
		observable whenever they change diagnostic/source-map coordinates. It also
		provides the current request's opaque positions for replayed diagnostics.
	**/
	function replayIdentity():CBodyFunctionReplayIdentity {
		final positionsBySource:Map<String, Position> = [];
		final spans:Array<String> = [];
		final functionSpan = sourceSpans.resolve(prepared.sourcePosition);
		positionsBySource.set(functionSpan.display(), prepared.sourcePosition);
		final sourcePlan = prepared.functionSourcePlan;
		final expressionPositions = if (sourcePlan == null) {
			final positions:Array<Position> = [];
			function visit(expression:TypedExpr):Void {
				positions.push(expression.pos);
				TypedExprTools.iter(expression, visit);
			}
			visit(prepared.sourceExpression);
			positions;
		} else {
			sourcePlan.expressionPositions;
		};
		for (position in expressionPositions) {
			final span = sourceSpans.resolve(position);
			final key = span.display();
			spans.push(key);
			if (!positionsBySource.exists(key))
				positionsBySource.set(key, position);
		}
		final canonicalTypedExpression = sourcePlan == null ? CBodyLowering.canonicalTypedExpressionText(prepared.sourceExpression) : sourcePlan.canonicalTypedExpressionText;
		final canonical = [
			("body-function-input schema=" + CBodyFunctionReplayCache.SCHEMA_VERSION),
			("id=" + prepared.irId),
			("module=" + prepared.modulePath),
			("declaration=" + prepared.declarationPath),
			("source=" + prepared.sourcePath),
			("declaration-span=" + (functionSpan.display())),
			"typed-expression",
			canonicalTypedExpression,
			"source-spans",
			spans.join("\n")
		].join("\n");
		return new CBodyFunctionReplayIdentity(canonical, positionsBySource, sourcePlan != null);
	}

	/** Register every name restored from the prior function in the current request. */
	function registerReplayRequests(data:CBodyFunctionReplayData):Void {
		for (request in data.localRequests)
			context.symbols.register(request);
		for (request in data.spanLengthRequests)
			context.symbols.register(request);
		for (request in data.temporaryRequests)
			context.symbols.register(request);
		for (requests in data.tailArgumentRequests)
			for (request in requests)
				context.symbols.register(request);
		for (request in data.labelRequests)
			context.symbols.register(request);
	}

	public function build():BuiltBodyFunction {
		final bodyExpression = prepared.bodyExpression;
		final expressionNodeCount = collectProfileWork ? countTypedExpressionNodes(bodyExpression) : 0;
		profileStatementLoweringCalls = 0;
		profileValueLoweringCalls = 0;
		profileBodyValueTypeRequests = 0;
		profileDirectPrimitiveFastPaths = 0;
		profileStringTypeClassifications = 0;
		profileStringTypeCpuSeconds = 0.0;
		profileRecordTypeClassifications = 0;
		profileRecordTypeCpuSeconds = 0.0;
		profileCollectionTypeClassifications = 0;
		profileCollectionTypeCpuSeconds = 0.0;
		profileNominalTypeClassifications = 0;
		profileNominalTypeCpuSeconds = 0.0;
		profileCallableOptionalTypeClassifications = 0;
		profileCallableOptionalTypeCpuSeconds = 0.0;
		profileOtherTypeClassifications = 0;
		profileOtherTypeCpuSeconds = 0.0;
		profileSpecializationRequests = 0;
		profileSpecializationCpuSeconds = 0.0;
		profileCoercionRequests = 0;
		profileCoercionTypeComparisonCpuSeconds = 0.0;
		final sourceSpanRequestsBefore = sourceSpans.requestCount;
		final sourceSpanComputationsBefore = sourceSpans.computationCount;
		final sourceSpanCacheHitsBefore = sourceSpans.cacheHitCount;
		final sourceSpanCpuSecondsBefore = sourceSpans.cpuSeconds;
		final instructionCountBefore = instructionOrdinal;
		final blockCountBefore = blocks.length;
		// The function ID lets the opt-in profiler distinguish one expensive
		// source body from repeated whole-program work. It is diagnostic context
		// only: normal compilation and the generated HxcIR remain unchanged.
		final typedBodyLoweringTimer = CPhaseTiming.startDetail(CDTHxcIRTypedBodyLowering, prepared.irId);
		switch prepared.role {
			case PBRFunction | PBRConstructor(_) | PBRClassInitializer:
				lowerStatement(bodyExpression);
			case PBRStaticFieldInitializer(globalId):
				final global = globalRegistry.requireId(globalId, bodyExpression, unsupportedAt);
				final globalType = CBodyValueType.primitive(global.mapping);
				final value = coerce(lowerValue(bodyExpression, globalType), globalType, bodyExpression.pos, "static-field-initializer");
				appendInstruction(null, IRIOInitialize(IRPGlobal(global.ir.id), value.id, IRISUninitialized, IRISInitialized), sourceSpan(bodyExpression.pos),
					"initialize-global");
		}
		CPhaseTiming.setDetailWork(typedBodyLoweringTimer, {
			kind: "typed-body-lowering-v1",
			controlFlow: null,
			typedBody: {
				expressionNodeCount: expressionNodeCount,
				statementLoweringCalls: profileStatementLoweringCalls,
				valueLoweringCalls: profileValueLoweringCalls,
				bodyValueTypeRequests: profileBodyValueTypeRequests,
				directPrimitiveFastPaths: profileDirectPrimitiveFastPaths,
				stringTypeClassifications: profileStringTypeClassifications,
				stringTypeCpuMicroseconds: profileStringTypeCpuSeconds * 1000000.0,
				recordTypeClassifications: profileRecordTypeClassifications,
				recordTypeCpuMicroseconds: profileRecordTypeCpuSeconds * 1000000.0,
				collectionTypeClassifications: profileCollectionTypeClassifications,
				collectionTypeCpuMicroseconds: profileCollectionTypeCpuSeconds * 1000000.0,
				nominalTypeClassifications: profileNominalTypeClassifications,
				nominalTypeCpuMicroseconds: profileNominalTypeCpuSeconds * 1000000.0,
				callableOptionalTypeClassifications: profileCallableOptionalTypeClassifications,
				callableOptionalTypeCpuMicroseconds: profileCallableOptionalTypeCpuSeconds * 1000000.0,
				otherTypeClassifications: profileOtherTypeClassifications,
				otherTypeCpuMicroseconds: profileOtherTypeCpuSeconds * 1000000.0,
				specializationRequests: profileSpecializationRequests,
				specializationCpuMicroseconds: profileSpecializationCpuSeconds * 1000000.0,
				coercionRequests: profileCoercionRequests,
				coercionTypeComparisonCpuMicroseconds: profileCoercionTypeComparisonCpuSeconds * 1000000.0,
				sourceSpanRequests: sourceSpans.requestCount - sourceSpanRequestsBefore,
				sourceSpanComputations: sourceSpans.computationCount - sourceSpanComputationsBefore,
				sourceSpanCacheHits: sourceSpans.cacheHitCount - sourceSpanCacheHitsBefore,
				sourceSpanCpuMicroseconds: (sourceSpans.cpuSeconds - sourceSpanCpuSecondsBefore) * 1000000.0,
				producedBlockCount: blocks.length - blockCountBefore,
				producedInstructionCount: instructionOrdinal - instructionCountBefore
			},
			functionBuild: null,
			printer: null
		});
		CPhaseTiming.stopDetail(typedBodyLoweringTimer);
		final functionFinalizationTimer = CPhaseTiming.startDetail(CDTHxcIRFunctionFinalization);
		validateConstructorManagedFields(bodyExpression.pos);
		if (freshManagedArrayValueIds.keys().hasNext()) {
			final ids = [for (id in freshManagedArrayValueIds.keys()) id];
			ids.sort((left, right) -> left < right ? -1 : left > right ? 1 : 0);
			final id = ids[0];
			final producerSource = valueProducerSource(id);
			unsupportedAt(bodyExpression.pos,
				("function-exit:unowned-fresh-managed-Array-value:"
					+ id
					+ ":"
					+ (producerSource == null ? "unknown-source" : producerSource.display())));
		}
		if (freshManagedStringMapValueIds.keys().hasNext())
			unsupportedAt(bodyExpression.pos, "function-exit:unowned-fresh-managed-StringMap-value");
		if (freshManagedIteratorValueIds.keys().hasNext())
			unsupportedAt(bodyExpression.pos, "function-exit:unowned-fresh-managed-Iterator-value");
		if (freshManagedIntMapValueIds.keys().hasNext())
			unsupportedAt(bodyExpression.pos, "function-exit:unowned-fresh-managed-IntMap-value");
		if (freshManagedBytesValueIds.keys().hasNext())
			unsupportedAt(bodyExpression.pos, "function-exit:unowned-fresh-managed-Bytes-value");
		if (freshManagedStringValueIds.keys().hasNext()) {
			final ids = [for (id in freshManagedStringValueIds.keys()) id];
			ids.sort((left, right) -> left < right ? -1 : left > right ? 1 : 0);
			final id = ids[0];
			final role = freshManagedStringValueRoles.get(id);
			final producerSource = valueProducerSource(id);
			unsupportedAt(bodyExpression.pos,
				("function-exit:unowned-fresh-managed-String-value:"
					+ id
					+ ":"
					+ (role == null ? "unknown-producer" : role)
					+ ":"
					+ (producerSource == null ? "unknown-source" : producerSource.display())));
		}
		if (freshManagedEnumValueIds.keys().hasNext()) {
			final ids = [for (id in freshManagedEnumValueIds.keys()) id];
			ids.sort((left, right) -> left < right ? -1 : left > right ? 1 : 0);
			final id = ids[0];
			final producerSource = valueProducerSource(id);
			unsupportedAt(bodyExpression.pos,
				("function-exit:unowned-fresh-managed-enum-value:"
					+ id
					+ ":"
					+ (producerSource == null ? "unknown-source" : producerSource.display())));
		}
		if (freshManagedAggregateValueIds.keys().hasNext()) {
			final ids = [for (id in freshManagedAggregateValueIds.keys()) id];
			ids.sort((left, right) -> left < right ? -1 : left > right ? 1 : 0);
			final id = ids[0];
			final producerSource = valueProducerSource(id);
			unsupportedAt(bodyExpression.pos,
				("function-exit:unowned-fresh-managed-record-value:"
					+ id
					+ ":"
					+ (producerSource == null ? "unknown-source" : producerSource.display())));
		}
		if (freshManagedOptionalValueIds.keys().hasNext())
			unsupportedAt(bodyExpression.pos, "function-exit:unowned-fresh-managed-optional-value");
		if (currentBlock.terminator == null) {
			currentBlock.terminator = {
				kind: IRTReturn(null, normalCleanupSteps()),
				source: sourceSpan(bodyExpression.pos)
			};
		}
		final functionSpan = sourceSpan(input.sourcePosition);
		final borrowedClassLocals = [for (localId in borrowedClassLocalIds.keys()) localId];
		borrowedClassLocals.sort((left, right) -> left < right ? -1 : left > right ? 1 : 0);
		final borrowedInterfaceLocals = [for (localId in borrowedInterfaceLocalIds.keys()) localId];
		borrowedInterfaceLocals.sort((left, right) -> left < right ? -1 : left > right ? 1 : 0);
		final borrowedAggregateLocals = [for (localId in borrowedAggregateLocalIds.keys()) localId];
		borrowedAggregateLocals.sort((left, right) -> left < right ? -1 : left > right ? 1 : 0);
		final mutableAggregateBorrowLocals = [for (localId in mutableAggregateBorrowLocalIds.keys()) localId];
		mutableAggregateBorrowLocals.sort((left, right) -> left < right ? -1 : left > right ? 1 : 0);
		final ir:HxcIRFunction = {
			id: prepared.irId,
			displayName: ("" + input.declarationPath + "." + input.displayName),
			parameters: prepared.parameters.map(parameter -> parameter.ir),
			borrowedClassParameterIds: prepared.parameters.filter(parameter -> {
				final classValue = parameter.mapping.classValue();
				return parameter.borrowedReference && classValue != null && !classValue.managedByCollector;
			}).map(parameter -> parameter.ir.id),
			borrowedInterfaceParameterIds: prepared.parameters.filter(parameter -> parameter.borrowedReference
				&& parameter.mapping.interfaceValue() != null)
				.map(parameter -> parameter.ir.id),
			borrowedAggregateParameterIds: prepared.parameters.filter(parameter -> parameter.borrowedReference
				&& parameter.mapping.aggregateValue() != null
				&& parameter.mapping.containsInterfaceReference())
				.map(parameter -> parameter.ir.id),
			mutableAggregateBorrowParameterIds: prepared.parameters.filter(parameter -> parameter.passing == PPMutableAggregateBorrow)
				.map(parameter -> parameter.ir.id),
			borrowedClassLocalIds: borrowedClassLocals,
			borrowedInterfaceLocalIds: borrowedInterfaceLocals,
			borrowedAggregateLocalIds: borrowedAggregateLocals,
			mutableAggregateBorrowLocalIds: mutableAggregateBorrowLocals,
			managedRoots: [],
			exceptionStrategy: hasRuntimeExceptionControlFlow() ? IRESContainedRuntime : (hasClosedExceptionControlFlow() ? IRESClosedResult : null),
			exceptionRegions: runtimeExceptionRegions,
			exceptionCleanups: runtimeExceptionCleanups,
			locals: locals,
			returnType: prepared.returnMapping.irType,
			borrowedSpanReturn: prepared.borrowedSpanReturn,
			failureConvention: switch prepared.role {
				case PBRConstructor(signature) if (signature.input.canFail): IRFCStatus(IRFException);
				case _: IRFCInfallible;
			},
			entryBlockId: "entry",
			blocks: blocks.map(block -> {
				id: block.id,
				parameters: [],
				instructions: block.instructions,
				terminator: block.terminator,
				source: block.source
			}),
			cleanupRegions: constructionCleanupActions.length == 0 ? [] : [
				{
					id: "cleanup.construction",
					parentId: null,
					actions: constructionCleanupActions,
					source: functionSpan
				}
			],
			source: functionSpan
		};
		CPhaseTiming.stopDetail(functionFinalizationTimer);
		final valueCoalescingTimer = CPhaseTiming.startDetail(CDTHxcIRValueCoalescing);
		final coalescing = new CBodyValueCoalescingPlanner().plan(ir);
		CPhaseTiming.stopDetail(valueCoalescingTimer);
		final valuePlanApplicationTimer = CPhaseTiming.startDetail(CDTHxcIRValuePlanApplication);
		// Lowering helpers may reserve a descriptive temporary early, but they
		// cannot know whether a later expression will reuse the result or place
		// an effect barrier before its final sink. The completed HxcIR graph can.
		// Fill every missing required request here, in deterministic block and
		// instruction order, before the symbol registry is finalized.
		for (block in ir.blocks)
			for (instruction in block.instructions)
				if (instruction.result != null
					&& coalescing.requiresStableTemporary(instruction.result.id)
					&& instructionMayNeedNamedResult(instruction.kind)
					&& !temporaryRequests.exists(instruction.result.id))
					registerValueTemporary(instruction.result.id, "materialized-value");
		final inlinedValueIds:Array<String> = [];
		for (valueId => request in temporaryRequests) {
			if (coalescing.shouldInline(valueId)) {
				inlinedValueIds.push(valueId);
			} else {
				context.symbols.register(request);
			}
		}
		for (valueId in inlinedValueIds)
			temporaryRequests.remove(valueId);
		CPhaseTiming.stopDetail(valuePlanApplicationTimer);
		registerThrowStateNames(ir);
		return {
			prepared: prepared,
			ir: ir,
			localRequests: localRequests,
			spanLengthRequests: spanLengthRequests,
			temporaryRequests: temporaryRequests,
			tailArgumentRequests: tailArgumentRequests,
			labelRequests: labelRequests,
			runtimeRequirements: runtimeRequirements
		};
	}

	/** Report whether this function retained an ordinary direct catch edge. */
	function hasClosedExceptionControlFlow():Bool {
		for (block in blocks)
			if (block.terminator != null)
				switch block.terminator.kind {
					case IRTThrow(_, {target: IRFTBlock(_)}):
						return true;
					case _:
				}
		return false;
	}

	/** Report whether this function owns a frame or raises through an outer one. */
	function hasRuntimeExceptionControlFlow():Bool {
		if (runtimeExceptionRegions.length > 0)
			return true;
		for (block in blocks)
			if (block.terminator != null)
				switch block.terminator.kind {
					case IRTThrow(_, {target: IRFTUnwind}):
						return true;
					case _:
				}
		return false;
	}

	/**
		Report whether this instruction family may ask the C emitter for a name.

		Constants, function symbols, pure unary/binary operations, and
		conversions are recorded as C expressions by their dedicated emitters;
		reserving a symbol for them would only pollute the temporary ledger.
		Loads, calls, aggregate/tag operations, allocations, and future effectful
		result families use declaration-capable emitters, so the completed use
		plan may fill a missing request for those families.

		The conservative final arm is intentional: a newly admitted result
		family receives a stable name until its emitter explicitly proves that it
		is always expression-only.
	**/
	static function instructionMayNeedNamedResult(kind:HxcIRInstructionKind):Bool
		return switch kind {
			case IRIOConstant(_) | IRIOFunctionReference(_) | IRIOUnary(_, _, _) | IRIOBinary(_, _, _, _) | IRIOConvert(_, _, _, _, _): false;
			case _: true;
		};

	/** Find the source expression that created one still-unconsumed HxcIR value. */
	function valueProducerSource(valueId:String):Null<HxcSourceSpan> {
		for (block in blocks)
			for (instruction in block.instructions)
				if (instruction.result != null && instruction.result.id == valueId)
					return instruction.source;
		return null;
	}

	function lowerStatement(expression:TypedExpr):Void {
		if (collectProfileWork)
			profileStatementLoweringCalls++;
		if (currentBlock.terminator != null) {
			unsupported(expression, ("unreachable " + (nodeName(expression))));
		}
		switch expression.expr {
			case TBlock(expressions):
				lowerStatementBlock(expressions);
			case TVar(variable, initializer):
				lowerVariable(variable, initializer, expression.pos);
			case TReturn(value):
				lowerReturn(value, expression.pos);
			case TParenthesis(inner):
				lowerStatement(inner);
			case TMeta(_, inner):
				lowerStatement(inner);
			case TBinop(OpAssign, left, right) if (lowerOwnedFixedArrayInitializer(left, right)):
				// The enclosing object was structurally zero-initialized before its
				// constructor call. The exact source field initializer is therefore
				// already satisfied without an illegal C whole-array assignment.
			case TBinop(OpAssign, left, right) if (lowerAtomicFieldInitializer(left, right)):
				// Atomic storage has identity and cannot be assigned by value. Its first
				// constructor write becomes C11 atomic initialization at the field address.
			case TBinop(OpAssign, left, right) if (lowerRetainedInterfaceFieldInitializer(left, right)):
				// The interface value copies a concrete object pointer and its exact
				// table into the newly allocated owner. The owner's trace callback
				// follows that object pointer for the rest of the field's lifetime.
			case TBinop(OpAssign, left, right) if (lowerManagedClassFieldInitializer(left, right)):
				// A persistent concrete-class reference requires the same stable
				// collector graph as a retained interface. The first constructor
				// assignment publishes the already rooted object into that graph.
			case TBinop(OpAssign, left, right) if (lowerStaticStringFieldInitializer(left, right)):
				// The immutable view is copied by value. Its bytes come from
				// compiler-owned literal storage and therefore outlive every object;
				// no retain, release, or owned-String runtime operation is needed.
			case TBinop(OpAssign, left, right) if (lowerManagedStringFieldInitializer(left, right)):
				// The field takes one runtime-created String owner. A borrowed
				// constructor argument is retained; a fresh expression transfers.
			case TBinop(OpAssign, left, right) if (lowerManagedDirectFieldInitializer(left, right)):
				// A managed enum, record, optional, or Bytes value receives one
				// exact owner through its already prepared lifecycle plan.
			case TBinop(OpAssign, left, right) if (lowerFinalImportFieldInitializer(left, right)):
				// Header-owned structs, enums, and typedef values cross this boundary
				// by value. The constructor establishes the final field exactly once.
			case TBinop(OpAssign, left, right) if (lowerFinalPrimitiveFieldInitializer(left, right)):
				// A primitive is an ownership-free scalar. The declaring
				// constructor may establish its final value exactly once.
			case TBinop(OpAssign, left, right) if (lowerDirectAggregateFieldInitializer(left, right)):
				// A closed record with no owned children is a direct C struct value.
				// Its first constructor assignment initializes the final field by
				// value; later assignment remains an immutable-place error.
			case TBinop(OpAssign, left, right) if (lowerUnmanagedEnumFieldInitializer(left, right)):
				// The prepared enum needs no retain, tracing, or destruction. The
				// first assignment initializes the final field by value.
			case TBinop(OpAssign, left, right) if (lowerManagedArrayFieldInitializer(left, right)):
				// A final Haxe Array field receives the one newly allocated shared
				// container. Later local aliases retain that identity; the enclosing
				// class cleanup releases this owning field exactly once.
			case TBinop(OpAssign, left, right) if (lowerManagedStringMapFieldInitializer(left, right)):
				// A final Haxe Map field receives the fresh table created by its
				// source initializer. The field owns that reference until its class
				// instance is destroyed.
			case TBinop(OpAssign, left, right) if (lowerOwnedClassInitializer(left, right)):
				// The child occupies an inline subobject of the parent. Its own
				// constructor runs against that stable address exactly once.
			case TBinop(OpAssign, left, right):
				// A statement can still sit in a block that is part of a larger
				// expression, so ask whether an enclosing operand is open. An
				// object or index on the left side is such an operand for the right.
				final statementPosition = openOperandDepth == 0;
				if (isLocalPlace(left))
					lowerAssignment(expression, left, right, statementPosition);
				else {
					if (openOperandDepth == 0)
						openOperandsRunCode = CBodyFieldReplacement.runsOtherCode(right) || CBodyFieldReplacement.runsOtherCode(left);
					openOperandDepth++;
					lowerAssignment(expression, left, right, statementPosition);
					openOperandDepth--;
				}
			case TConst(_) | TLocal(_) | TArray(_, _) | TField(_, _) | TCast(_, _) | TBinop(_, _, _) | TUnop(_, _, _):
				lowerValue(expression);
			case TCall(_, _) if (isEnumConstructorExpression(expression)):
				lowerValue(expression);
			case TCall(callee, arguments) if (isSuperCall(callee)):
				if (openOperandDepth == 0)
					openOperandsRunCode = true;
				openOperandDepth++;
				lowerSuperCall(expression, arguments);
				openOperandDepth--;
			case TCall(_, _):
				if (openOperandDepth == 0)
					openOperandsRunCode = CBodyFieldReplacement.runsOtherCode(expression);
				openOperandDepth++;
				lowerIgnoredCall(expression);
				openOperandDepth--;
			case TThrow(value):
				lowerThrow(expression, value);
			case TTry(body, catches):
				lowerTry(expression, body, catches);
			case TIf(condition, whenTrue, whenFalse):
				lowerStatementConditional(expression, condition, whenTrue, whenFalse);
			case TWhile(condition, body, normalWhile):
				lowerLoop(expression, condition, body, normalWhile);
			case TSwitch(subject, cases, defaultExpression):
				lowerStatementSwitch(expression, subject, cases, defaultExpression);
			case TBreak:
				lowerLoopJump(expression, true);
			case TContinue:
				lowerLoopJump(expression, false);
			case TNew(_, _, _):
				lowerValue(expression);
			case _:
				unsupported(expression, nodeName(expression));
		}
	}

	/**
		Lower a call whose result the program does not use.

		The result still matters for memory. A reference that belongs to the caller
		is released here. An object that the collector manages needs a C name,
		because the root plan registers every managed result unless no collection
		can follow it. The emitter drops the name when nothing reads it.
	**/
	function lowerIgnoredCall(expression:TypedExpr):Void {
		final result = lowerCall(expression, false);
		if (result == null)
			return;
		if (result.mapping.containsCollectorManagedReference())
			registerValueTemporary(result.id, "ignored-call-result");
		destroyDiscardedFreshManagedCallResult(result, expression.pos);
	}

	/**
		Destroy one ignored fresh managed call result at the statement boundary.

		Haxe still evaluates a call whose result is unused. Every fresh-result map
		proves that the returned value carries one transferable owner. This one
		boundary selects the family's existing destroy implementation, then moves
		the value into automatic storage before releasing it. Borrowed results have
		no fresh marker and pass through untouched.
	**/
	function destroyDiscardedFreshManagedCallResult(value:LoweredValue, position:Position):Void {
		if (freshManagedArrayValueIds.remove(value.id)) {
			final array = value.mapping.arrayValue();
			if (array == null || array.managedByCollector)
				throw new CBodyEmissionError(("fresh managed Array `" + value.id + "` lost its reference-counted Array representation"));
			destroyDiscardedManagedCallResult(value, position, IRIRuntime("array"), "array");
			return;
		}
		if (freshManagedStringMapValueIds.remove(value.id)) {
			if (value.mapping.stringMapValue() == null)
				throw new CBodyEmissionError(("fresh managed StringMap `" + value.id + "` lost its StringMap representation"));
			destroyDiscardedManagedCallResult(value, position, IRIRuntime("string-map"), "string-map");
			return;
		}
		if (freshManagedIteratorValueIds.remove(value.id)) {
			if (value.mapping.iteratorValue() == null)
				throw new CBodyEmissionError(("fresh managed Iterator `" + value.id + "` lost its Iterator representation"));
			destroyDiscardedManagedCallResult(value, position, IRIRuntime("iterator"), "iterator");
			return;
		}
		if (freshManagedIntMapValueIds.remove(value.id)) {
			if (value.mapping.intMapValue() == null)
				throw new CBodyEmissionError(("fresh managed IntMap `" + value.id + "` lost its IntMap representation"));
			destroyDiscardedManagedCallResult(value, position, IRIRuntime("int-map"), "int-map");
			return;
		}
		if (freshManagedBytesValueIds.remove(value.id)) {
			if (value.mapping.bytesValue() == null)
				throw new CBodyEmissionError(("fresh managed Bytes `" + value.id + "` lost its Bytes representation"));
			destroyDiscardedManagedCallResult(value, position, IRIRuntime("bytes"), "bytes");
			return;
		}
		if (freshManagedStringValueIds.remove(value.id)) {
			freshManagedStringValueRoles.remove(value.id);
			if (value.mapping.irType != IRTManagedString)
				throw new CBodyEmissionError(("fresh managed String `" + value.id + "` lost its managed String representation"));
			destroyDiscardedManagedCallResult(value, position, IRIRuntime("string"), "string");
			return;
		}
		if (freshManagedEnumValueIds.remove(value.id)) {
			final managed = value.mapping.enumValue();
			if (managed == null || !managed.managedLifetime)
				throw new CBodyEmissionError(("fresh managed enum `" + value.id + "` lost its managed enum representation"));
			final destroyId = managed.destroyImplementationId();
			if (destroyId == null)
				throw new CBodyEmissionError(("managed enum `" + managed.instanceId + "` lost its destroy plan"));
			destroyDiscardedManagedCallResult(value, position, IRIProgramLocal(destroyId), "enum");
			return;
		}
		if (freshManagedAggregateValueIds.remove(value.id)) {
			final managed = value.mapping.aggregateValue();
			if (managed == null || !managed.managedLifetime)
				throw new CBodyEmissionError(("fresh managed record `" + value.id + "` lost its managed record representation"));
			final destroyId = managed.destroyImplementationId();
			if (destroyId == null)
				throw new CBodyEmissionError(("managed record `" + managed.instanceId + "` lost its destroy plan"));
			destroyDiscardedManagedCallResult(value, position, IRIProgramLocal(destroyId), "record");
			return;
		}
		if (!freshManagedOptionalValueIds.remove(value.id))
			return;
		final optional = value.mapping.optionalValue();
		if (optional == null || !optional.managedLifetime)
			throw new CBodyEmissionError(("fresh managed optional `" + value.id + "` lost its managed optional representation"));
		final destroyId = optional.destroyImplementationId();
		if (destroyId == null)
			throw new CBodyEmissionError(("managed optional `" + optional.planId + "` lost its destroy plan"));
		destroyDiscardedManagedCallResult(value, position, IRIProgramLocal(destroyId), "optional");
	}

	/**
		Materialize one ignored owning result and release it immediately.

		Statement calls normally avoid naming unused C return values. Destruction
		needs the exact returned bits, so this helper reserves a typed result name,
		initializes one automatic owner, and emits its family's release operation
		with no intervening control-flow edge.
	**/
	function destroyDiscardedManagedCallResult(value:LoweredValue, position:Position, implementation:HxcIRImplementation, role:String):Void {
		final source = sourceSpan(position);
		registerValueTemporary(value.id, 'discarded-$role-call-result');
		final ownerLocalId = createFlowLocal(value.mapping, value.id, source, 'discarded-$role-owner');
		appendInstruction(null, IRIORelease(IRPLocal(ownerLocalId), implementation), source, 'destroy-discarded-$role');
		switch implementation {
			case IRIRuntime(featureId):
				runtimeRequirements.push(new CBodyRuntimeRequirement(featureId, "cleanup-release", 'ignored ordinary Haxe managed $role call result', source,
					position));
			case IRIStatic | IRIProgramLocal(_):
		}
	}

	function lowerStatementBlock(expressions:Array<TypedExpr>):Void {
		lowerStatementSequence(expressions, expressions.length);
	}

	/**
		Recognize only Haxe's constructor assignment for a validated zeroed array field.

		Ordinary whole-array assignment remains unsupported. Class preparation first
		proves that the field declares this exact initializer. Haxe then places that
		assignment before the authored constructor body, so only the first assignment
		for each prepared array field is construction; a later reset or copy is still
		rejected by ordinary assignment lowering.
	**/
	function lowerOwnedFixedArrayInitializer(left:TypedExpr, right:TypedExpr):Bool {
		switch prepared.role {
			case PBRConstructor(_):
			case _:
				return false;
		}
		final access = switch unwrapExpression(left).expr {
			case TField(receiver, FInstance(_, _, fieldReference)):
				switch unwrapExpression(receiver).expr {
					case TConst(TThis): fieldReference.get();
					case _: return false;
				}
			case _: return false;
		};
		if (!CBodyFixedArray.isZeroInitializer(right) || initializedOwnedFixedArrayFields.exists(access.name))
			return false;
		final self = selfValue;
		if (self == null)
			throw new CBodyEmissionError(("constructor `" + prepared.irId + "` lost its self parameter while validating `" + access.name + "`"));
		final owner = self.mapping.classValue();
		final field = owner == null ? null : owner.field(access.name);
		final fixed = field == null ? null : field.type.fixedArrayShape();
		if (fixed == null)
			return false;
		final length = CBodyFixedArray.zeroLength(right, fixed.element.irType, rejectAggregateType, ("TField(" + access.name + ":CArray.zero)"));
		if (length != fixed.length)
			unsupported(right, ("TField(" + access.name + ":fixed-array-length-mismatch:planned=" + fixed.length + ",constructor=" + length + ")"));
		initializedOwnedFixedArrayFields.set(access.name, true);
		return true;
	}

	/** Initialize one embedded `c.Atomic<T>` field exactly once in its constructor. */
	function lowerAtomicFieldInitializer(left:TypedExpr, right:TypedExpr):Bool {
		switch prepared.role {
			case PBRConstructor(_):
			case _:
				return false;
		}
		final fieldName = switch unwrapExpression(left).expr {
			case TField(receiver, FInstance(_, _, fieldReference)):
				switch unwrapExpression(receiver).expr {
					case TConst(TThis): fieldReference.get().name;
					case _: return false;
				}
			case _: return false;
		};
		if (initializedAtomicFields.exists(fieldName))
			return false;
		final initializer = switch unwrapExpression(right).expr {
			case TCall(callee, [value]) if (isAbstractMethod(callee, "c.Atomic", "_hx_new")): value;
			case _: return false;
		};
		final target = lowerPlace(left);
		final element = target.mapping.atomicElement();
		if (element == null)
			return false;
		final value = coerce(lowerValue(initializer, element), element, initializer.pos, 'TField($fieldName:atomic-initializer)');
		appendInstruction(null, IRIOAtomic(IRAInitialize(target.place, value.id)), sourceSpan(left.pos), "initialize-atomic-field");
		initializedAtomicFields.set(fieldName, true);
		return true;
	}

	/**
		Initialize one interface field retained by the object under construction.

		Haxe emits final-field constructor assignments as ordinary typed `=` nodes.
		Normal assignment rejects a final destination, so this owner recognizes only
		the first `this.field = value` for an interface field. Whole-program planning
		has already selected collector storage for the owner and every reachable
		concrete implementation; a stack-backed interface therefore cannot enter
		this store.
	**/
	function lowerRetainedInterfaceFieldInitializer(left:TypedExpr, right:TypedExpr):Bool {
		switch prepared.role {
			case PBRConstructor(_):
			case _:
				return false;
		}
		final fieldName = switch unwrapExpression(left).expr {
			case TField(receiver, FInstance(_, _, fieldReference)):
				switch unwrapExpression(receiver).expr {
					case TConst(TThis): fieldReference.get().name;
					case _: return false;
				}
			case _:
				return false;
		};
		if (initializedRetainedInterfaceFields.exists(fieldName))
			return false;
		final self = selfValue;
		if (self == null)
			throw new CBodyEmissionError(("constructor `"
				+ prepared.irId
				+ "` lost its self parameter while initializing interface field `"
				+ fieldName
				+ "`"));
		final owner = self.mapping.classValue();
		final field = owner == null ? null : owner.field(fieldName);
		if (field == null || field.type.interfaceValue() == null)
			return false;
		final value = coerce(lowerValue(right, field.type), field.type, right.pos, 'TField($fieldName:retained-interface-initializer)');
		rejectOwnedClassBorrow(value, right.pos, 'TField($fieldName:retained-interface-stack-escape)');
		appendInstruction(null, IRIOStore(IRPField(IRPDereference(self.id), fieldName), value.id), sourceSpan(left.pos), "initialize-retained-interface-field");
		initializedRetainedInterfaceFields.set(fieldName, true);
		return true;
	}

	/**
	 * Initialize one concrete class-reference field in a managed object.
	 *
	 * A class pointer stored in `this.field` remains observable after the
	 * constructor returns, so call-only borrowing is not enough. Whole-program
	 * representation planning has already placed both the owner and referenced
	 * class in the precise nonmoving collector graph. The owner is rooted while
	 * its constructor runs, and its generated trace callback follows this field
	 * after the store. A fresh right side is therefore allocated and rooted
	 * before this instruction; an existing managed reference is copied without
	 * reference counting.
	 *
	 * This constructor-only path also owns the first assignment to a Haxe `final`
	 * field. Later assignment still reaches the ordinary mutability check.
	 */
	function lowerManagedClassFieldInitializer(left:TypedExpr, right:TypedExpr):Bool {
		switch prepared.role {
			case PBRConstructor(_):
			case _:
				return false;
		}
		final fieldName = switch unwrapExpression(left).expr {
			case TField(receiver, FInstance(_, _, fieldReference)):
				switch unwrapExpression(receiver).expr {
					case TConst(TThis): fieldReference.get().name;
					case _: return false;
				}
			case _:
				return false;
		};
		if (initializedManagedClassFields.exists(fieldName))
			return false;
		final self = selfValue;
		if (self == null)
			throw new CBodyEmissionError(("constructor `" + prepared.irId + "` lost its self parameter while initializing class field `" + fieldName + "`"));
		final owner = self.mapping.classValue();
		final field = owner == null ? null : owner.field(fieldName);
		final referenced = field == null ? null : field.type.classValue();
		if (owner == null || !owner.managedByCollector || referenced == null || !referenced.managedByCollector)
			return false;
		final value = coerce(lowerValue(right, field.type), field.type, right.pos, 'TField($fieldName:managed-class-initializer)');
		rejectOwnedClassBorrow(value, right.pos, 'TField($fieldName:managed-class-stack-escape)');
		appendInstruction(null, IRIOStore(IRPField(IRPDereference(self.id), fieldName), value.id), sourceSpan(left.pos), "initialize-managed-class-field");
		initializedManagedClassFields.set(fieldName, true);
		return true;
	}

	/**
	 * Initialize one final literal-backed String field during construction.
	 *
	 * The currently admitted Haxe String representation is a small immutable
	 * `(bytes, length)` view into compiler-owned literal storage. Copying that
	 * view into a field preserves the source value, and the bytes remain valid
	 * for the complete program. This rule therefore emits one by-value store
	 * without selecting the owned-String runtime or inventing reference counting.
	 *
	 * Haxe types the first `this.field = value` for a final field as an ordinary
	 * assignment. Normal assignment must reject immutable destinations, so this
	 * constructor-only owner recognizes exactly the first assignment to the
	 * prepared final String field. Any later assignment falls through and fails
	 * closed. Future runtime-created Strings need a separate owned-storage plan;
	 * this literal-backed rule must not be widened to cover them implicitly.
	 */
	function lowerStaticStringFieldInitializer(left:TypedExpr, right:TypedExpr):Bool {
		switch prepared.role {
			case PBRConstructor(_):
			case _:
				return false;
		}
		final fieldName = switch unwrapExpression(left).expr {
			case TField(receiver, FInstance(_, _, fieldReference)):
				switch unwrapExpression(receiver).expr {
					case TConst(TThis): fieldReference.get().name;
					case _: return false;
				}
			case _:
				return false;
		};
		if (initializedStaticStringFields.exists(fieldName))
			return false;
		final self = selfValue;
		if (self == null)
			throw new CBodyEmissionError(("constructor `" + prepared.irId + "` lost its self parameter while initializing String field `" + fieldName + "`"));
		final owner = self.mapping.classValue();
		final field = owner == null ? null : owner.field(fieldName);
		if (field == null || field.mutable || !field.type.kind.match(CBVKStaticString(_)))
			return false;
		final value = coerce(lowerValue(right, field.type), field.type, right.pos, 'TField($fieldName:static-String-initializer)');
		appendInstruction(null, IRIOStore(IRPField(IRPDereference(self.id), fieldName), value.id), sourceSpan(left.pos), "initialize-static-string-field");
		initializedStaticStringFields.set(fieldName, true);
		return true;
	}

	/**
	 * Establish the first value of one owner-capable String field.
	 *
	 * Both final and mutable fields begin in the zero/null state supplied by the
	 * enclosing object allocation. Their first constructor assignment therefore
	 * stores the captured value without releasing an earlier String owner. Later
	 * writes to a mutable field use the ordinary replacement path, which captures
	 * the new value before releasing the old one.
	 */
	function lowerManagedStringFieldInitializer(left:TypedExpr, right:TypedExpr):Bool {
		switch prepared.role {
			case PBRConstructor(_):
			case _:
				return false;
		}
		final fieldName = switch unwrapExpression(left).expr {
			case TField(receiver, FInstance(_, _, fieldReference)):
				switch unwrapExpression(receiver).expr {
					case TConst(TThis): fieldReference.get().name;
					case _: return false;
				}
			case _:
				return false;
		};
		if (initializedManagedStringFields.exists(fieldName))
			return false;
		final self = selfValue;
		if (self == null)
			throw new CBodyEmissionError(("constructor `"
				+ prepared.irId
				+ "` lost its self parameter while initializing managed String field `"
				+ fieldName
				+ "`"));
		final owner = self.mapping.classValue();
		final field = owner == null ? null : owner.field(fieldName);
		if (field == null || field.type.irType != IRTManagedString)
			return false;
		final raw = coerce(lowerValue(right, field.type), field.type, right.pos, 'TField($fieldName:managed-String-initializer)');
		final value = captureManagedValue(raw, field.type, right.pos, 'TField($fieldName:managed-String-initializer)');
		appendInstruction(null, IRIOStore(IRPField(IRPDereference(self.id), fieldName), value.id), sourceSpan(left.pos), "initialize-managed-string-field");
		initializedManagedStringFields.set(fieldName, true);
		return true;
	}

	/**
		Establish the first owner for one managed by-value class field.

		Both final and mutable Haxe fields start as zeroed C storage while their
		constructor runs. The first `this.field = value` therefore acquires or
		transfers exactly one owner and stores it without trying to destroy an old
		value. Final fields use this path once; later writes to a mutable field use
		the separate replacement rule, which acquires the new owner before
		releasing the old one.
	**/
	function lowerManagedDirectFieldInitializer(left:TypedExpr, right:TypedExpr):Bool {
		switch prepared.role {
			case PBRConstructor(_):
			case _:
				return false;
		}
		final fieldName = switch unwrapExpression(left).expr {
			case TField(receiver, FInstance(_, _, fieldReference)):
				switch unwrapExpression(receiver).expr {
					case TConst(TThis): fieldReference.get().name;
					case _: return false;
				}
			case _:
				return false;
		};
		if (initializedManagedDirectFields.exists(fieldName))
			return false;
		final self = selfValue;
		if (self == null)
			throw new CBodyEmissionError(("constructor `" + prepared.irId + "` lost its self parameter while initializing managed field `" + fieldName + "`"));
		final owner = self.mapping.classValue();
		final field = owner == null ? null : owner.field(fieldName);
		if (field == null || managedDirectFieldRelease(field.type) == null)
			return false;
		final raw = coerce(lowerValue(right, field.type), field.type, right.pos, 'TField($fieldName:managed-field-initializer)');
		final value = captureManagedValue(raw, field.type, right.pos, 'TField($fieldName:managed-field-initializer)');
		appendInstruction(null, IRIOStore(IRPField(IRPDereference(self.id), fieldName), value.id), sourceSpan(left.pos), "initialize-managed-field");
		initializedManagedDirectFields.set(fieldName, true);
		return true;
	}

	/**
	 * Initialize one final header-owned C value in its declaring constructor.
	 *
	 * A prepared C import is already proven to be a direct by-value ABI carrier;
	 * pointer-like and call-bounded borrow abstracts never enter `CBVKImport`.
	 * Copying that value into a zero-initialized owned Haxe object therefore adds
	 * no hidden ownership. Only the first direct `this.field = value` is accepted.
	 */
	function lowerFinalImportFieldInitializer(left:TypedExpr, right:TypedExpr):Bool {
		switch prepared.role {
			case PBRConstructor(_):
			case _:
				return false;
		}
		final fieldName = switch unwrapExpression(left).expr {
			case TField(receiver, FInstance(_, _, fieldReference)):
				switch unwrapExpression(receiver).expr {
					case TConst(TThis): fieldReference.get().name;
					case _: return false;
				}
			case _:
				return false;
		};
		if (initializedFinalImportFields.exists(fieldName))
			return false;
		final self = selfValue;
		if (self == null)
			throw new CBodyEmissionError(("constructor `"
				+ prepared.irId
				+ "` lost its self parameter while initializing C-import field `"
				+ fieldName
				+ "`"));
		final owner = self.mapping.classValue();
		final field = owner == null ? null : owner.field(fieldName);
		if (field == null || field.mutable || field.type.importedValue() == null)
			return false;
		final value = coerce(lowerValue(right, field.type), field.type, right.pos, 'TField($fieldName:C-import-field-initializer)');
		appendInstruction(null, IRIOStore(IRPField(IRPDereference(self.id), fieldName), value.id), sourceSpan(left.pos), "initialize-C-import-field");
		initializedFinalImportFields.set(fieldName, true);
		return true;
	}

	/**
		Initialize one final primitive field in its declaring constructor.

		Haxe represents the legal constructor-only write as the same typed `=`
		node used for later assignment. A primitive `Bool`, integer, or float owns
		no nested storage, so construction needs only one typed store into the
		already zero-initialized object. This recognizer accepts the first direct
		`this.field = value` for a prepared final primitive field; subsequent writes
		fall through to the ordinary immutable-place diagnostic.
	**/
	function lowerFinalPrimitiveFieldInitializer(left:TypedExpr, right:TypedExpr):Bool {
		switch prepared.role {
			case PBRConstructor(_):
			case _:
				return false;
		}
		final fieldName = switch unwrapExpression(left).expr {
			case TField(receiver, FInstance(_, _, fieldReference)):
				switch unwrapExpression(receiver).expr {
					case TConst(TThis): fieldReference.get().name;
					case _: return false;
				}
			case _:
				return false;
		};
		if (initializedFinalPrimitiveFields.exists(fieldName))
			return false;
		final self = selfValue;
		if (self == null)
			throw new CBodyEmissionError(("constructor `"
				+ prepared.irId
				+ "` lost its self parameter while initializing primitive field `"
				+ fieldName
				+ "`"));
		final owner = self.mapping.classValue();
		final field = owner == null ? null : owner.field(fieldName);
		if (field == null || field.mutable || field.type.primitiveMapping() == null || field.type.irType == IRTVoid)
			return false;
		final value = coerce(lowerValue(right, field.type), field.type, right.pos, 'TField($fieldName:final-primitive-initializer)');
		appendInstruction(null, IRIOStore(IRPField(IRPDereference(self.id), fieldName), value.id), sourceSpan(left.pos), "initialize-final-primitive-field");
		initializedFinalPrimitiveFields.set(fieldName, true);
		return true;
	}

	/**
		Initialize one final ownership-free closed-record field exactly once.

		Haxe checks that a constructor supplies the field's value, then represents
		that initialization as the same typed `=` node used for ordinary
		assignment. At the C level an unmanaged closed record is already one
		concrete struct value, so copying the constructor expression into the
		zero-initialized field is both the natural representation and free of
		retain/release work.

		This recognizer is deliberately narrower than “write an immutable field”:
		it runs only in the declaring constructor, accepts the first direct
		`this.field = value`, and requires a prepared record whose complete graph
		has `managedLifetime == false`. A later write, an Array/Bytes/String child,
		or any other owner-bearing value still follows its dedicated rule or fails
		closed.
	**/
	function lowerDirectAggregateFieldInitializer(left:TypedExpr, right:TypedExpr):Bool {
		switch prepared.role {
			case PBRConstructor(_):
			case _:
				return false;
		}
		final fieldName = switch unwrapExpression(left).expr {
			case TField(receiver, FInstance(_, _, fieldReference)):
				switch unwrapExpression(receiver).expr {
					case TConst(TThis): fieldReference.get().name;
					case _: return false;
				}
			case _:
				return false;
		};
		if (initializedDirectAggregateFields.exists(fieldName))
			return false;
		final self = selfValue;
		if (self == null)
			throw new CBodyEmissionError(("constructor `" + prepared.irId + "` lost its self parameter while initializing record field `" + fieldName + "`"));
		final owner = self.mapping.classValue();
		final field = owner == null ? null : owner.field(fieldName);
		final aggregate = field == null ? null : field.type.aggregateValue();
		if (field == null || field.mutable || aggregate == null || aggregate.managedLifetime)
			return false;
		final value = coerce(lowerValue(right, field.type), field.type, right.pos, 'TField($fieldName:direct-record-initializer)');
		appendInstruction(null, IRIOStore(IRPField(IRPDereference(self.id), fieldName), value.id), sourceSpan(left.pos), "initialize-direct-record-field");
		initializedDirectAggregateFields.set(fieldName, true);
		return true;
	}

	/**
	 * Initialize one final unmanaged-enum field during construction.
	 *
	 * A fieldless Haxe enum is one nominal C tag. An unmanaged payload enum is a
	 * tagged C value whose complete active payload is safe to copy by value.
	 * Preparation proves the shared requirement through `managedLifetime ==
	 * false`, so construction can store either representation directly.
	 *
	 * A `Null<E>` field over such an enum is the same kind of value: a tagged
	 * optional with a presence flag and an unmanaged payload, copied by value.
	 * For example `public final screenshot:Null<PilotScreenshot>` set from an
	 * optional constructor argument. Only that exact shape is admitted; other
	 * unmanaged optionals keep their existing diagnostics.
	 *
	 * This owner accepts only the first `this.field = value` in the constructor.
	 * Normal assignment still rejects later writes to the final field. Managed
	 * or recursive enums deliberately do not enter this path: their active
	 * payload may own nested values and needs a separately proven
	 * retain/transfer rule.
	 */
	function lowerUnmanagedEnumFieldInitializer(left:TypedExpr, right:TypedExpr):Bool {
		switch prepared.role {
			case PBRConstructor(_):
			case _:
				return false;
		}
		final fieldName = switch unwrapExpression(left).expr {
			case TField(receiver, FInstance(_, _, fieldReference)):
				switch unwrapExpression(receiver).expr {
					case TConst(TThis): fieldReference.get().name;
					case _: return false;
				}
			case _:
				return false;
		};
		if (initializedUnmanagedEnumFields.exists(fieldName))
			return false;
		final self = selfValue;
		if (self == null)
			throw new CBodyEmissionError(("constructor `" + prepared.irId + "` lost its self parameter while initializing enum field `" + fieldName + "`"));
		final owner = self.mapping.classValue();
		final field = owner == null ? null : owner.field(fieldName);
		final optional = field == null ? null : field.type.optionalValue();
		final enumValue = field == null ? null : optional == null ? field.type.enumValue() : optional.payload.enumValue();
		if (field == null || field.mutable || enumValue == null || enumValue.managedLifetime || optional != null && optional.managedLifetime)
			return false;
		final value = coerce(lowerValue(right, field.type), field.type, right.pos, 'TField($fieldName:direct-enum-initializer)');
		appendInstruction(null, IRIOStore(IRPField(IRPDereference(self.id), fieldName), value.id), sourceSpan(left.pos), "initialize-unmanaged-enum-field");
		initializedUnmanagedEnumFields.set(fieldName, true);
		return true;
	}

	/**
		Initialize one final Array field emitted by Haxe before the constructor body.

		Haxe gives Array values shared identity: assigning an existing Array to a
		field must keep that same container alive, not clone its elements. A fresh
		reference-counted literal transfers its first owner directly into the field;
		an existing reference gains a field owner through one retain. Arrays whose
		elements can reach collector-managed objects need neither operation because
		the constructed object's trace callback follows the field instead.

		This remains a construction-only rule. The first typed assignment to the
		final field establishes its lifetime; later whole-Array replacement still
		falls through to ordinary assignment lowering and fails closed.
	**/
	function lowerManagedArrayFieldInitializer(left:TypedExpr, right:TypedExpr):Bool {
		switch prepared.role {
			case PBRConstructor(_):
			case _:
				return false;
		}
		final fieldName = switch unwrapExpression(left).expr {
			case TField(receiver, FInstance(_, _, fieldReference)):
				switch unwrapExpression(receiver).expr {
					case TConst(TThis): fieldReference.get().name;
					case _: return false;
				}
			case _: return false;
		};
		if (initializedManagedArrayFields.exists(fieldName))
			return false;
		final self = selfValue;
		if (self == null)
			throw new CBodyEmissionError(("constructor `" + prepared.irId + "` lost its self parameter while initializing Array field `" + fieldName + "`"));
		final owner = self.mapping.classValue();
		final field = owner == null ? null : owner.field(fieldName);
		if (field == null || field.type.arrayValue() == null)
			return false;
		final value = coerce(lowerValue(right, field.type), field.type, right.pos, 'TField($fieldName:Array-initializer)');
		final array = field.type.arrayValue();
		if (array == null)
			throw new CBodyEmissionError('Array field `$fieldName` lost its prepared specialization');
		final source = sourceSpan(left.pos);
		final fieldPlace = IRPField(IRPDereference(self.id), fieldName);
		final transferredFreshOwner = !array.managedByCollector && freshManagedArrayValueIds.remove(value.id);
		appendInstruction(null, IRIOStore(fieldPlace, value.id), source, "initialize-array-field");
		if (!array.managedByCollector && !transferredFreshOwner) {
			appendInstruction(null, IRIORetain(fieldPlace, IRIRuntime("array")), source, "retain-array-field-owner");
			runtimeRequirements.push(new CBodyRuntimeRequirement("array", "retain",
				("ordinary Haxe Array field `" + owner.haxePath + "." + fieldName + "` retained from constructor input"), source, right.pos));
		}
		initializedManagedArrayFields.set(fieldName, true);
		return true;
	}

	/**
		Transfer Haxe's lowered `=[]` initializer into one final StringMap field.

		Haxe places field initializers at the start of the constructor body. This
		recognizer accepts only the first assignment of a freshly constructed
		StringMap to the matching prepared field. A reference-counted map transfers
		one owner; a collected map stores one pointer traced by its containing class.
		Later assignment still passes through the ordinary mutability and lifetime rules.
	**/
	function lowerManagedStringMapFieldInitializer(left:TypedExpr, right:TypedExpr):Bool {
		switch prepared.role {
			case PBRConstructor(_):
			case _:
				return false;
		}
		final fieldName = switch unwrapExpression(left).expr {
			case TField(receiver, FInstance(_, _, fieldReference)):
				switch unwrapExpression(receiver).expr {
					case TConst(TThis): fieldReference.get().name;
					case _: return false;
				}
			case _: return false;
		};
		if (initializedManagedStringMapFields.exists(fieldName))
			return false;
		final self = selfValue;
		if (self == null)
			throw new CBodyEmissionError(("constructor `"
				+ prepared.irId
				+ "` lost its self parameter while initializing StringMap field `"
				+ fieldName
				+ "`"));
		final owner = self.mapping.classValue();
		final field = owner == null ? null : owner.field(fieldName);
		if (field == null || (field.type.stringMapValue() == null && field.type.typedMapValue() == null))
			return false;
		final construction = newExpression(right);
		if (construction == null || !CBodyStringMapRecognition.isStringMap(construction.classReference))
			return false;
		final value = lowerStringMapConstruction(right, construction.arguments, field.type);
		if (field.type.typedMapValue() == null && !freshManagedStringMapValueIds.remove(value.id))
			throw new CBodyEmissionError('StringMap field `$fieldName` did not receive a fresh table owner');
		appendInstruction(null, IRIOStore(IRPField(IRPDereference(self.id), fieldName), value.id), sourceSpan(left.pos), "initialize-string-map-field");
		initializedManagedStringMapFields.set(fieldName, true);
		return true;
	}

	/**
	 * Construct one final child object directly inside its parent's C storage.
	 *
	 * A fallible child constructor propagates through the surrounding Haxe
	 * constructor. It intentionally cleans only short-lived expression owners
	 * here: the caller still owns the zero-initialized partial parent and performs
	 * one recursive cleanup of every managed field reached before the throw.
	 * Cleaning the child on both edges would release the same field twice.
	 */
	function lowerOwnedClassInitializer(left:TypedExpr, right:TypedExpr):Bool {
		switch prepared.role {
			case PBRConstructor(_):
			case _:
				return false;
		}
		final fieldName = switch unwrapExpression(left).expr {
			case TField(receiver, FInstance(_, _, fieldReference)):
				switch unwrapExpression(receiver).expr {
					case TConst(TThis): fieldReference.get().name;
					case _: return false;
				}
			case _: return false;
		};
		if (initializedOwnedClassFields.exists(fieldName))
			return false;
		final construction = newExpression(right);
		if (construction == null)
			return false;
		final self = selfValue;
		if (self == null)
			throw new CBodyEmissionError(("constructor `" + prepared.irId + "` lost its self parameter while validating `" + fieldName + "`"));
		final owner = self.mapping.classValue();
		final preparedField = owner == null ? null : owner.field(fieldName);
		final child = preparedField == null ? null : preparedField.type.ownedClassValue();
		if (child == null)
			return false;
		// Do not lower the left-hand side until the prepared layout proves that
		// this is an owned child. Lowering can emit receiver checks and address
		// temporaries, so probing an ordinary class assignment here would otherwise
		// duplicate observable compiler work before normal assignment lowering.
		final target = lowerPlace(left);
		if (target.mapping.ownedClassValue() != child)
			throw new CBodyEmissionError('owned child field `$fieldName` changed identity between class preparation and constructor lowering');
		final constructedPath = CBodyConstructor.classPath(construction.classReference);
		if (constructedPath != child.haxePath)
			return unsupported(right, ("TNew(owned-field-type-mismatch:" + constructedPath + "->" + child.haxePath + ")"));
		final signature = constructorSignatureForClass(child);
		final constructorId = signature == null ? CBodyConstructor.id(constructedPath) : signature.input.id;
		if (signature == null)
			return unsupported(right, 'TNew(owned-field-constructor-unavailable:$constructorId)');
		final argumentExpressions = completeDirectCallArguments(right, construction.arguments, signature.arguments, 0, constructorId,
			"owned-field-constructor-argument");
		final arguments:Array<String> = [];
		for (index in 0...argumentExpressions.length) {
			final argumentExpression = argumentExpressions[index];
			final expected = signature.arguments[index].mapping;
			if (expected.classValue() != null || referencesStackConstructedValue(argumentExpression))
				return unsupported(argumentExpression, 'TNew(owned-field-argument:$index:class-alias-not-admitted)');
			var argument = coerce(lowerValue(argumentExpression, expected), expected, argumentExpression.pos,
				'TNew(owned-field-argument:$index,target=$constructorId)');
			argument = stabilizeFreshManagedString(argument, argumentExpression.pos, 'owned-field-constructor-argument-$index');
			argument = stabilizeFreshManagedArray(argument, argumentExpression.pos, 'owned-field-constructor-argument-$index');
			argument = stabilizeFreshManagedBytes(argument, argumentExpression.pos, 'owned-field-constructor-argument-$index');
			argument = stabilizeFreshManagedAggregate(argument, argumentExpression.pos, 'owned-field-constructor-argument-$index');
			arguments.push(argument.id);
		}
		final virtualTable = dispatch.tableForInstance(child.instanceId);
		if (virtualTable != null) {
			appendInstruction(null, IRIOBindVirtualTable(target.place, virtualTable.input.id), sourceSpan(right.pos), "owned-class-field-bind-virtual-table");
		}
		if (!signature.input.elided) {
			final address:HxcIRResult = {
				id: nextValueId(),
				type: IRTPointer(IRTInstance(child.instanceId), false)
			};
			appendInstruction(address, IRIOAddress(target.place), sourceSpan(right.pos), "owned-class-field-address");
			registerValueTemporary(address.id, "owned-class-field-address");
			appendInstruction(null, IRIOCall({
				dispatch: IRCDDirect(constructorId),
				arguments: [address.id].concat(arguments),
				returnType: IRTVoid,
				failure: signature.input.canFail ? {
					kind: IRFException,
					target: constructionFailureTarget(),
					arguments: [],
					cleanup: normalCleanupSteps()
				} : null
			}), sourceSpan(right.pos), "owned-class-field-constructor-call");
		}
		initializedOwnedClassFields.set(fieldName, true);
		return true;
	}

	/**
	 * Lower the statement prefix of a block through one shared sequence rule.
	 *
	 * Reflaxe can represent one value-producing expression as a block whose
	 * early entries declare and fill a compiler temporary. Value blocks need the
	 * same checked temporary recognition as ordinary statement blocks; otherwise
	 * a helper call inside `&&` or `||` can look like an unsafe uninitialized
	 * source local even though every generated branch assigns it.
	 */
	function lowerStatementSequence(expressions:Array<TypedExpr>, endExclusive:Int):Void {
		statementSequenceDepth++;
		final pendingManagedCarriers:Array<Int> = [];
		var index = 0;
		while (index < endExclusive) {
			if (index + 1 < endExclusive && tryLowerSpanLoop(expressions[index], expressions[index + 1])) {
				index += 2;
				continue;
			}
			final nested = expressions[index];
			switch nested.expr {
				case TVar(variable, null) if (sequenceFlowInitializesLocal(expressions, index + 1, endExclusive, variable.id)):
					if (currentBlock.terminator != null) {
						unsupported(nested, ("unreachable " + (nodeName(nested))));
					}
					lowerVariable(variable, null, nested.pos, true);
					if (managedFlowCarriersByCompilerId.exists(variable.id))
						pendingManagedCarriers.push(variable.id);
				case TVar(variable, null) if (sequenceDefinitelyAssignsPrimitiveLocal(expressions, index + 1, endExclusive, variable, nested.pos)):
					if (currentBlock.terminator != null) {
						unsupported(nested, ("unreachable " + (nodeName(nested))));
					}
					lowerVariable(variable, null, nested.pos, false, true);
				case _:
					lowerStatement(nested);
			}
			materializeCompletedManagedFlowCarriers(nested, pendingManagedCarriers);
			index++;
		}
		if (pendingManagedCarriers.length != 0)
			throw new CBodyEmissionError(("statement sequence ended before " + pendingManagedCarriers.length + " managed flow carrier(s) acquired an owner"));
		statementSequenceDepth--;
	}

	/**
	 * Admit one authored empty primitive only after source control flow proves it.
	 *
	 * This proof deliberately runs before HxcIR construction so an unsafe source
	 * local keeps the stable unsupported-typed-node diagnostic. The HxcIR
	 * validator independently repeats the same safety property over the emitted
	 * graph before C exists.
	 */
	function sequenceDefinitelyAssignsPrimitiveLocal(expressions:Array<TypedExpr>, start:Int, endExclusive:Int, variable:TVar, position:Position):Bool {
		final mapping = localStorageValueType(variable, null, position, ("TVar(" + (variable.name) + ":definite-assignment-type)"));
		if (mapping.primitiveMapping() == null)
			return false;
		return new CBodyDefiniteAssignment(variable.id,
			(subject,
					cases) -> isExhaustiveEnumAbstractSwitch(subject, cases)
					|| isExhaustiveEnumValueSwitch(subject, cases)).proves(expressions, start, endExclusive);
	}

	/**
	 * Give a completed compiler-generated join an ordinary local owner immediately.
	 *
	 * Haxe may postpone the first source read of a joined value until after later
	 * statements. Those later statements can return early. Leaving the owner in
	 * its temporary carrier would either leak on that return or require releasing
	 * an uninitialized carrier on a branch that never assigned it. Once the exact
	 * `if` or `switch` that fills the carrier has completed, every continuing path
	 * owns a value, so moving it into a normal cleanup-managed local is safe.
	 */
	function materializeCompletedManagedFlowCarriers(expression:TypedExpr, pending:Array<Int>):Void {
		var index = 0;
		while (index < pending.length) {
			final compilerId = pending[index];
			if (!followingFlowInitializesLocal(expression, compilerId)) {
				index++;
				continue;
			}
			final binding = managedFlowCarriersByCompilerId.get(compilerId);
			if (binding == null)
				throw new CBodyEmissionError('completed managed flow carrier `$compilerId` lost its lowering binding');
			if (currentBlock.terminator == null)
				materializeManagedFlowCarrierOwner(compilerId, binding, expression.pos);
			pending.splice(index, 1);
		}
	}

	/**
	 * Lower one body whose local owners end before its surrounding join or loop.
	 *
	 * The control-flow builder already restores managed cleanup depth after this
	 * call. Recording the body nesting separately prevents a stack-constructed
	 * class from being mistaken for a function-lifetime local merely because its
	 * typed body contains no explicit `TBlock`.
	 */
	function lowerNestedControlStatement(expression:TypedExpr, admitsPathScopedClassStorage:Bool = false):Void {
		nestedControlBodyDepth++;
		if (admitsPathScopedClassStorage)
			conditionalArmBodyDepth++;
		lowerStatement(expression);
		if (admitsPathScopedClassStorage)
			conditionalArmBodyDepth--;
		nestedControlBodyDepth--;
	}

	/**
	 * Decide whether a nonescaping class has a complete automatic-storage path.
	 *
	 * Root-sequence objects live to each later function exit. An object in a
	 * statement `if` arm instead ends before that arm rejoins: the arm emits its
	 * reverse cleanup and then removes those actions before lowering its sibling.
	 * Requiring every active nested body to be such an arm keeps loops, switches,
	 * catches, and typed joins without that cleanup boundary fail-closed. The C
	 * emitter may hoist the backing declaration, but initialization remains at the
	 * source `new`.
	 */
	function canUseProvenStackStorage():Bool {
		final originalEntryCase = currentBlock.id == "entry" && blocks.length == 1;
		final outerSequenceAfterControlFlow = statementSequenceDepth == 1 && nestedControlBodyDepth == 0;
		final conditionalArmScope = nestedControlBodyDepth > 0 && conditionalArmBodyDepth == nestedControlBodyDepth;
		return originalEntryCase || outerSequenceAfterControlFlow || conditionalArmScope;
	}

	/**
		Prove a branch carrier is assigned after compiler-hoisted prerequisite locals.

		Haxe may declare its Boolean result temporary first, then evaluate one or more
		call results into initialized locals before emitting the exhaustive `if` that
		assigns the temporary. Those declarations preserve source evaluation order and
		cannot observe the carrier. Stop at every other statement shape or any early
		reference, so a genuinely uninitialized source local remains rejected.
	**/
	function sequenceFlowInitializesLocal(expressions:Array<TypedExpr>, startIndex:Int, endExclusive:Int, compilerId:Int):Bool {
		var index = startIndex;
		final nestedCarriers:Array<Int> = [];
		while (index < endExclusive) {
			final candidate = expressions[index];
			if (followingFlowInitializesLocal(candidate, compilerId))
				return true;
			if (referencesCompilerLocal(candidate, compilerId))
				return false;
			var completesNestedCarrier = false;
			var nestedIndex = 0;
			while (nestedIndex < nestedCarriers.length && !completesNestedCarrier) {
				if (followingFlowInitializesLocal(candidate, nestedCarriers[nestedIndex])) {
					nestedCarriers.splice(nestedIndex, 1);
					completesNestedCarrier = true;
				} else {
					nestedIndex++;
				}
			}
			if (completesNestedCarrier) {
				index++;
				continue;
			}
			switch candidate.expr {
				case TVar(_, initializer) if (initializer != null):
					/*
						An initialized declaration is a safe prelude even when its value
						uses an `if` or `switch`. The check above proved that it cannot
						read the still-empty carrier. Every normal path through a Haxe
						initializer continues to the next statement; a throw or return
						does not rejoin and therefore needs no carrier value.

						This matters for a nullable switch subject: Haxe first computes
						the subject with a small conditional, then emits the exhaustive
						switch that fills the result carrier. HxcIR's path-sensitive
						carrier validator independently walks both control-flow regions
						and still rejects any read before assignment.
					 */
				case TVar(nested, null) if (sequenceFlowInitializesLocal(expressions, index + 1, endExclusive, nested.id)):
					// One source lazy chain can make Haxe hoist several result carriers
					// together before their nested assigning branches. Admit the next
					// declaration only after proving that exact carrier independently;
					// recursion always advances, and neither carrier may be referenced here.
					nestedCarriers.push(nested.id);
				case _:
					return false;
			}
			index++;
		}
		return false;
	}

	/** True when one typed expression mentions the exact compiler local. */
	static function referencesCompilerLocal(expression:TypedExpr, compilerId:Int):Bool {
		var found = false;
		function visit(candidate:TypedExpr):Void {
			if (found)
				return;
			switch candidate.expr {
				case TLocal(variable) if (variable.id == compilerId):
					found = true;
				case _:
					TypedExprTools.iter(candidate, visit);
			}
		}
		visit(expression);
		return found;
	}

	function tryLowerSpanLoop(iteratorDeclaration:TypedExpr, loopExpression:TypedExpr):Bool {
		final pattern = spanLoopPattern(iteratorDeclaration, loopExpression);
		if (pattern == null) {
			return false;
		}
		lowerSpanLoop(pattern);
		return true;
	}

	/** Resolve a recognized span loop to its borrowed storage and checked element type. */
	function spanLoopPattern(iteratorDeclaration:TypedExpr, loopExpression:TypedExpr):Null<SpanLoopPattern> {
		final syntax = spanLoopSyntax(iteratorDeclaration, loopExpression);
		if (syntax == null)
			return null;
		final span = collectionBindingsByCompilerId.get(syntax.spanVariable.id);
		if (span == null)
			return null;
		switch span.kind {
			case BCKSpan(_):
			case BCKFixedArray(_):
				return null;
		}
		final spanLength = span.length;
		if (spanLength == null)
			return unsupported(loopExpression, "TFor(span-parameter-dynamic-length-loop-not-admitted)");
		if (typeKey(span.element.irType) != typeKey(collectionElement(syntax.loopVariable.t, syntax.loopVariablePosition,
			("TFor(" + syntax.loopVariable.name + ":type)")).irType))
			return null;
		return {
			iteratorCompilerId: syntax.iteratorCompilerId,
			loopVariable: syntax.loopVariable,
			span: span,
			length: spanLength,
			body: syntax.body,
			sourceExpression: syntax.sourceExpression
		};
	}

	/** Match only the exact span protocol shared by discovery and direct loop lowering. */
	function spanLoopSyntax(iteratorDeclaration:TypedExpr, loopExpression:TypedExpr):Null<SpanLoopSyntax> {
		final iterator = switch iteratorDeclaration.expr {
			case TVar(variable, initializer) if (initializer != null): {variable: variable, initializer: initializer};
			case _: return null;
		};
		final spanVariable = switch iterator.initializer.expr {
			case TCall(callee, [argument]) if (isAbstractMethod(callee, "c.Span", "iterator")
				|| isAbstractMethod(callee, "c.ConstSpan", "iterator")):
				switch unwrapExpression(argument).expr {
					case TLocal(variable): variable;
					case _: return null;
				}
			case _: return null;
		};
		final loop = switch loopExpression.expr {
			case TWhile(condition, body, true): {condition: condition, body: body};
			case _: return null;
		};
		if (!isIteratorCall(loop.condition, iterator.variable.id, "hasNext")) {
			return null;
		}
		final expressions = switch unwrapExpression(loop.body).expr {
			case TBlock(values): values;
			case _: return null;
		};
		if (expressions.length == 0) {
			return null;
		}
		final loopVariable = switch expressions[0].expr {
			case TVar(variable, initializer) if (initializer != null
				&& isIteratorCall(initializer, iterator.variable.id, "next")): variable;
			case _: return null;
		};
		return {
			iteratorCompilerId: iterator.variable.id,
			spanVariable: spanVariable,
			loopVariable: loopVariable,
			loopVariablePosition: expressions[0].pos,
			body: expressions.slice(1),
			sourceExpression: loopExpression
		};
	}

	function lowerSpanLoop(pattern:SpanLoopPattern):Void {
		final source = sourceSpan(pattern.sourceExpression.pos);
		final indexMapping = compilerSpanIndexMapping(pattern.sourceExpression.pos);
		final indexType = CBodyValueType.primitive(indexMapping);
		final zero:HxcIRResult = {id: nextValueId(), type: indexMapping.irType};
		appendInstruction(zero, IRIOConstant(IRCInt("0")), source, "span-loop-zero");
		final indexLocalId = createFlowLocal(indexType, zero.id, source, "span-loop-index");

		final conditionBlock = createGeneratedBlock("span-loop-condition", source);
		final bodyBlock = createGeneratedBlock("span-loop-body", source);
		final incrementBlock = reserveGeneratedBlock("span-loop-increment", source);
		final exitBlock = createGeneratedBlock("span-loop-exit", source);
		currentBlock.terminator = {kind: IRTJump(edge(conditionBlock.id)), source: source};

		currentBlock = conditionBlock;
		final conditionIndex = loadPlace({place: IRPLocal(indexLocalId), mapping: indexType, mutable: true}, pattern.sourceExpression.pos,
			"span-loop-condition-index");
		final length:HxcIRResult = {id: nextValueId(), type: indexMapping.irType};
		appendInstruction(length, IRIOConstant(IRCInt(Std.string(pattern.length))), source, "span-loop-length");
		final condition:HxcIRResult = {id: nextValueId(), type: IRTBool};
		final guardInstruction = appendInstruction(condition, IRIOBinary("hxc.size.less.span-index", conditionIndex.id, length.id, IRIStatic), source,
			"span-loop-condition");
		currentBlock.terminator = {kind: IRTBranch(condition.id, edge(bodyBlock.id), edge(exitBlock.id)), source: source};

		final bodyCleanupDepth = normalCleanupActionIds.length;
		final control = loopControl(exitBlock.id, incrementBlock.id, bodyCleanupDepth);
		loopControlStack.push(control);
		currentBlock = bodyBlock;
		final bodyIndex = loadPlace({place: IRPLocal(indexLocalId), mapping: indexType, mutable: true}, pattern.sourceExpression.pos, "span-loop-body-index");
		appendInstruction(null,
			IRIOBoundsCheck(IRPLocal(pattern.span.localId), bodyIndex.id, IRBPLoopGuarded(guardInstruction.id, indexLocalId, pattern.length)), source,
			"span-loop-bounds");
		final element = loadPlace({
			place: IRPIndex(IRPLocal(pattern.span.localId), bodyIndex.id),
			mapping: CBodyValueType.primitive(pattern.span.element),
			mutable: switch pattern.span.kind {
				case BCKSpan(mutable): mutable;
				case BCKFixedArray(_): false;
			}
		}, pattern.sourceExpression.pos, "span-loop-element");
		parameterValuesByCompilerId.set(pattern.loopVariable.id, element);
		for (expression in pattern.body)
			lowerNestedControlStatement(expression);
		parameterValuesByCompilerId.remove(pattern.loopVariable.id);
		loopControlStack.pop();
		final bodyEnd = currentBlock;
		final needsIncrement = bodyEnd.terminator == null || control.usedContinue;
		if (needsIncrement) {
			activateGeneratedBlock(incrementBlock);
			if (bodyEnd.terminator == null) {
				appendScopedCleanupInstructions(bodyCleanupDepth);
				bodyEnd.terminator = {kind: IRTJump(edge(incrementBlock.id)), source: source};
			}
			restoreCleanupDepth(bodyCleanupDepth);
			currentBlock = incrementBlock;
			final currentIndex = loadPlace({place: IRPLocal(indexLocalId), mapping: indexType, mutable: true}, pattern.sourceExpression.pos,
				"span-loop-increment-index");
			final one:HxcIRResult = {id: nextValueId(), type: indexMapping.irType};
			appendInstruction(one, IRIOConstant(IRCInt("1")), source, "span-loop-one");
			final next:HxcIRResult = {id: nextValueId(), type: indexMapping.irType};
			appendInstruction(next, IRIOBinary("hxc.size.add-one.span-index-proven", currentIndex.id, one.id, IRIStatic), source, "span-loop-increment");
			appendInstruction(null, IRIOStore(IRPLocal(indexLocalId), next.id), source, "span-loop-increment-store");
			currentBlock.terminator = {kind: IRTJump(edge(conditionBlock.id)), source: source};
		}
		restoreCleanupDepth(bodyCleanupDepth);
		currentBlock = exitBlock;
	}

	function isIteratorCall(expression:TypedExpr, iteratorCompilerId:Int, methodName:String):Bool {
		return switch unwrapExpression(expression).expr {
			case TCall(callee, []):
				switch unwrapExpression(callee).expr {
					case TField(receiver, access): fieldAccessName(access) == methodName && switch unwrapExpression(receiver).expr {
							case TLocal(variable): variable.id == iteratorCompilerId;
							case _: false;
						};
					case _: false;
				}
			case _: false;
		};
	}

	function lowerVariable(variable:TVar, initializer:Null<TypedExpr>, position:Position, compilerFlowCarrier:Bool = false,
			authoredDefinitelyAssignedPrimitive:Bool = false):Void {
		if (initializer != null) {
			final identity = mutableAggregateIdentity(initializer);
			if (identity != null) {
				final localMapping = localStorageValueType(variable, initializer, position, ("TVar(" + variable.name + ":mutable-record-alias-type)"));
				final identityMapping = mutableAggregateIdentityMapping(identity);
				if (typeKey(localMapping.irType) != typeKey(identityMapping.irType))
					return unsupportedAt(position, ("TVar(" + variable.name + ":mutable-record-alias-requires-exact-type)"));
				mutableAggregateIdentitiesByCompilerId.set(variable.id, identity);
				return;
			}
		}
		final ordinal = localOrdinal++;
		final localId = 'local.$ordinal';
		var stackReferenceAlias = false;
		if (initializer != null) {
			final construction = newExpression(initializer);
			if (construction != null
				&& !CBodyArrayRecognition.isCoreArray(construction.classReference)
				&& CBodyIteratorRecognition.arrayKind(construction.classReference) == null
				&& !CBodyIteratorRecognition.isMapKeyValue(construction.classReference)
				&& !CBodyIntMapRecognition.isIntMap(construction.classReference)
				&& !CBodyStringMapRecognition.isStringMap(construction.classReference)
				&& CBodyTypedMapRecognition.family(construction.classReference) == null) {
				// Constructor preparation already owns the admitted nominal class. Use
				// that plan to choose stack or collector storage instead of typing the
				// local a second time here. Re-typing would make an unsupported extern,
				// native-layout, or generic class fail at `TVar` before the established
				// `TNew` diagnostic can explain the actual constructor boundary.
				final constructionPath = CBodyConstructor.classPath(construction.classReference);
				final signature = if (construction.classReference.get().params.length == 0) {
					constructorSignaturesById.get(CBodyConstructor.id(constructionPath));
				} else {
					final constructionMapping = bodyValueType(initializer.t, initializer.pos, 'TNew(constructor-discovery:$constructionPath)');
					final constructionClass = constructionMapping.classValue();
					constructionClass == null ? null : constructorSignatureForClass(constructionClass);
				};
				final constructedClass = signature == null ? null : signature.classValue;
				if (constructedClass == null || !constructedClass.managedByCollector) {
					lowerConstructedVariable(variable, initializer, construction, position, ordinal, localId);
					return;
				}
			}
			stackReferenceAlias = isDirectStackConstructedAlias(initializer);
			if (referencesStackConstructedValue(initializer) && !stackReferenceAlias) {
				unsupported(initializer, ("TNew(stack-reference-escape:local-alias:" + variable.name + ")"));
			}
		}
		final typedMapInterfaceAlias = initializer != null
			&& CBodyTypedMapRecognition.isIMapType(variable.t) ? typedMapInitializerMapping(initializer,
				("TVar(" + variable.name + ":typed-map-interface-initializer)")) : null;
		if (typedMapInterfaceAlias != null && typedMapInterfaceAlias.typedMapValue() == null)
			return unsupportedAt(position, ("TVar(" + variable.name + ":typed-map-interface-initializer-not-admitted-map)"));
		final collectionType = bodyCollectionType(variable.t, position, ("TVar(" + variable.name + ":type)"));
		if (collectionType != null) {
			lowerCollectionVariable(variable, initializer, position, ordinal, localId, collectionType);
			return;
		}
		final localMapping = typedMapInterfaceAlias == null ? localStorageValueType(variable, initializer, position,
			("TVar(" + variable.name + ":type)")) : typedMapInterfaceAlias;
		if (localMapping.irType == IRTVoid) {
			unsupportedAt(position, ("TVar(" + variable.name + ":Void)"));
		}
		final source = sourceSpan(position);
		final managedFlowCarrierEnum = switch localMapping.enumValue() {
			case null: null;
			case value if (compilerFlowCarrier && value.managedLifetime && (!value.recursive || value.collectorNode())): value;
			case value if (compilerFlowCarrier && value.managedLifetime && value.recursive):
				return unsupportedAt(position, ("TVar(" + variable.name + ":managed-flow-carrier-fallible-retain-not-admitted)"));
			case _: null;
		};
		// An ordinary Array is a small reference-counted handle. Each branch can
		// therefore give the join one owner by moving a fresh handle or retaining
		// a borrowed one. Collector-backed Array<Class> storage uses traced roots
		// instead, so it remains outside this retain/release carrier protocol.
		final managedFlowCarrierArray = compilerFlowCarrier ? localMapping.arrayValue() : null;
		final managedArrayFlowCarrier = managedFlowCarrierArray != null && !managedFlowCarrierArray.managedByCollector;
		// Bytes is also a small reference-counted runtime handle. It uses the same
		// move-fresh/retain-borrowed join protocol as a non-collector Array; treating
		// it as a direct value would require an unsafe fabricated default owner.
		final managedBytesFlowCarrier = compilerFlowCarrier && localMapping.bytesValue() != null;
		// A managed closed record has the same join requirement as a managed
		// String or enum: copying its C struct does not create owners for the
		// managed fields inside it. The generated record lifecycle helper
		// retains those fields with rollback on failure, so each normal branch
		// can safely give the join exactly one complete record owner.
		final managedFlowCarrierAggregate = compilerFlowCarrier ? localMapping.aggregateValue() : null;
		final managedAggregateFlowCarrier = managedFlowCarrierAggregate != null && managedFlowCarrierAggregate.managedLifetime;
		// Both records and tagged enums can own traced edges without ref-counted
		// fields. Give their carrier a safe value before any branch can allocate.
		final tracedDirectFlowCarrier = compilerFlowCarrier
			&& conditionalDirectValue(localMapping)
			&& localMapping.containsCollectorManagedReference();
		final managedFlowCarrier = compilerFlowCarrier
			&& (localMapping.irType == IRTManagedString
				|| managedArrayFlowCarrier
				|| managedBytesFlowCarrier
				|| managedAggregateFlowCarrier
				|| managedFlowCarrierEnum != null);
		final directFlowCarrier = compilerFlowCarrier
			&& (conditionalDirectValue(localMapping) || localMapping.primitiveMapping() != null)
			&& !tracedDirectFlowCarrier;
		if (authoredDefinitelyAssignedPrimitive && localMapping.primitiveMapping() == null)
			throw new CBodyEmissionError(("definitely assigned local `" + variable.name + "` lost its primitive representation"));
		final uninitializedDirectLocal = directFlowCarrier || authoredDefinitelyAssignedPrimitive;
		// A switch-pattern binding views the active payload while its enum owner
		// remains live for the branch. Ref-counted Array and Bytes values therefore
		// borrow that owner instead of retaining and releasing a redundant local
		// copy. Returning the binding still fails closed because a borrowed local
		// has no cleanup owner that can be transferred across the function boundary.
		// The borrow is safe only while nothing can give the enum local a new value,
		// because that releases the payload. Otherwise the binding keeps its own
		// reference, as a String or record binding always does.
		final borrowedEnumManagedPayload = initializer != null
			&& isPayloadOfStableEnum(initializer)
			&& (localMapping.arrayValue() != null || localMapping.bytesValue() != null);
		final value:Null<LoweredValue> = switch initializer {
			case null if (managedFlowCarrier || uninitializedDirectLocal || tracedDirectFlowCarrier):
				// The HxcIR declaration below deliberately starts empty. Its
				// validator proves every normal arm initializes or acquires an
				// unmanaged carrier before the one admitted read. A traced direct value
				// is instead zero-initialized below so an intervening collection cannot
				// observe inactive enum payloads or indeterminate pointer fields.
				null;
			case null if (compilerFlowCarrier):
				// Reflaxe can expose a value-producing if/switch as a temporary followed
				// by exhaustive control flow that assigns it. The structural recognition
				// below proves every arm assigns; this defensive value prevents C
				// uninitialized storage without becoming observable on an admitted path.
				final result:HxcIRResult = {id: nextValueId(), type: localMapping.irType};
				appendInstruction(result, IRIOConstant(defaultConstantAt(localMapping.irType, position, ("TVar(" + variable.name + ":flow-carrier)"))),
					source, "flow-carrier-default");
				registerDefaultStringRequirement(localMapping, source, position);
				{id: result.id, type: result.type, mapping: localMapping};
			case null:
				unsupportedAt(position, ("TVar(" + variable.name + ":uninitialized)"));
			case expression:
				coerce(lowerValue(expression, localMapping), localMapping, expression.pos, ("TVar(" + variable.name + ":initializer)"));
		};
		final borrowedInterfaceRecordAlias = value != null
			&& borrowedReferenceValueIds.exists(value.id)
			&& localMapping.aggregateValue() != null
			&& localMapping.containsInterfaceReference();
		final borrowedClassAlias = value != null && borrowedReferenceValueIds.exists(value.id) && localMapping.classValue() != null;
		if (value != null && !stackReferenceAlias && !borrowedClassAlias && !borrowedInterfaceRecordAlias)
			rejectOwnedClassBorrow(value, position, ("TVar(" + variable.name + ":owned-class-borrow-escape)"));
		final borrowedStackAlias = value != null && stackReferenceAlias && borrowedReferenceValueIds.exists(value.id);
		if (localMapping.kind == CBVKDynamic) {
			if (value == null)
				return unsupportedAt(position, ("TVar(" + variable.name + ":Dynamic-requires-exact-initializer)"));
			requireDynamicAdapter(value, position, ("local `" + variable.name + "` initializer"));
		}
		locals.push({
			id: localId,
			type: localMapping.irType,
			storage: IRLSAutomatic,
			initialState: IRISUninitialized,
			source: source
		});
		final request = new CSymbolRequest(CSKLocal, input.declarationPath.split(".").concat([input.fieldName, variable.name]),
			CNSOrdinary(prepared.functionRequest.stableKey()), CSVInternal, null, [], [], ordinal);
		context.symbols.register(request);
		localRequests.set(localId, request);
		if (managedFlowCarrier) {
			appendInstruction(null, IRIODeclareManagedCarrier(IRPLocal(localId), managedCarrierImplementation(localMapping, managedFlowCarrierEnum, false)),
				source, "flow-carrier-managed-declare");
		} else if (tracedDirectFlowCarrier) {
			appendInstruction(null, IRIODefaultInitialize(IRPLocal(localId), IRISUninitialized, IRISInitialized), source,
				"flow-carrier-traced-default-initialize");
		} else if (uninitializedDirectLocal) {
			appendInstruction(null, IRIODeclareUninitialized(IRPLocal(localId)), source,
				authoredDefinitelyAssignedPrimitive ? "definitely-assigned-primitive-declare" : "flow-carrier-direct-declare");
		} else if (value == null) {
			throw new CBodyEmissionError(("flow carrier `" + variable.name + "` lost its initialization strategy in `" + prepared.irId + "`"));
		} else {
			appendInstruction(null, IRIOInitialize(IRPLocal(localId), value.id, IRISUninitialized, IRISInitialized), source, "initialize");
		}
		final localArray = localMapping.arrayValue();
		if (localArray != null && !localArray.managedByCollector && !borrowedEnumManagedPayload && !managedFlowCarrier) {
			final transferredFreshOwner = value != null && freshManagedArrayValueIds.remove(value.id);
			if (!transferredFreshOwner) {
				appendInstruction(null, IRIORetain(IRPLocal(localId), IRIRuntime("array")), source, "retain-array-alias");
				runtimeRequirements.push(new CBodyRuntimeRequirement("array", "retain", "ordinary Haxe Array local alias", source, position));
			}
			final cleanupId = 'array-local.$ordinal.release';
			ownLocalUntilCleanup(cleanupId, localId, IRIRuntime("array"), source, position);
			arrayCleanupActionIdsByCompilerId.set(variable.id, cleanupId);
			runtimeRequirements.push(new CBodyRuntimeRequirement("array", "cleanup-release", "ordinary Haxe Array local lifetime", source, position));
		}
		if (localMapping.stringMapValue() != null) {
			final transferredFreshOwner = value != null && freshManagedStringMapValueIds.remove(value.id);
			if (!transferredFreshOwner) {
				appendInstruction(null, IRIORetain(IRPLocal(localId), IRIRuntime("string-map")), source, "retain-string-map-alias");
				runtimeRequirements.push(new CBodyRuntimeRequirement("string-map", "retain", "ordinary Haxe StringMap local alias", source, position));
			}
			final cleanupId = 'string-map-local.$ordinal.release';
			ownLocalUntilCleanup(cleanupId, localId, IRIRuntime("string-map"), source, position);
			stringMapCleanupActionIdsByCompilerId.set(variable.id, cleanupId);
			runtimeRequirements.push(new CBodyRuntimeRequirement("string-map", "cleanup-release", "ordinary Haxe StringMap local lifetime", source, position));
		}
		if (localMapping.iteratorValue() != null) {
			final transferredFreshOwner = value != null && freshManagedIteratorValueIds.remove(value.id);
			if (!transferredFreshOwner) {
				appendInstruction(null, IRIORetain(IRPLocal(localId), IRIRuntime("iterator")), source, "retain-iterator-alias");
				runtimeRequirements.push(new CBodyRuntimeRequirement("iterator", "retain", "standard Haxe Iterator local alias", source, position));
			}
			final cleanupId = 'iterator-local.$ordinal.release';
			ownLocalUntilCleanup(cleanupId, localId, IRIRuntime("iterator"), source, position);
			iteratorCleanupActionIdsByCompilerId.set(variable.id, cleanupId);
			runtimeRequirements.push(new CBodyRuntimeRequirement("iterator", "cleanup-release", "standard Haxe Iterator local lifetime", source, position));
		}
		if (localMapping.intMapValue() != null) {
			final transferredFreshOwner = value != null && freshManagedIntMapValueIds.remove(value.id);
			if (!transferredFreshOwner) {
				appendInstruction(null, IRIORetain(IRPLocal(localId), IRIRuntime("int-map")), source, "retain-int-map-alias");
				runtimeRequirements.push(new CBodyRuntimeRequirement("int-map", "retain", "ordinary Haxe IntMap local alias", source, position));
			}
			final cleanupId = 'int-map-local.$ordinal.release';
			ownLocalUntilCleanup(cleanupId, localId, IRIRuntime("int-map"), source, position);
			intMapCleanupActionIdsByCompilerId.set(variable.id, cleanupId);
			runtimeRequirements.push(new CBodyRuntimeRequirement("int-map", "cleanup-release", "ordinary Haxe IntMap local lifetime", source, position));
		}
		if (localMapping.bytesValue() != null && !borrowedEnumManagedPayload && !managedFlowCarrier) {
			final transferredFreshOwner = value != null && freshManagedBytesValueIds.remove(value.id);
			if (!transferredFreshOwner) {
				appendInstruction(null, IRIORetain(IRPLocal(localId), IRIRuntime("bytes")), source, "retain-bytes-alias");
				runtimeRequirements.push(new CBodyRuntimeRequirement("bytes", "retain", "ordinary haxe.io.Bytes local alias", source, position));
			}
			final cleanupId = 'bytes-local.$ordinal.release';
			ownLocalUntilCleanup(cleanupId, localId, IRIRuntime("bytes"), source, position);
			bytesCleanupActionIdsByCompilerId.set(variable.id, cleanupId);
			runtimeRequirements.push(new CBodyRuntimeRequirement("bytes", "cleanup-release", "ordinary haxe.io.Bytes local lifetime", source, position));
		}
		if (localMapping.irType == IRTManagedString && !managedFlowCarrier) {
			final transferredFreshOwner = value != null && freshManagedStringValueIds.remove(value.id);
			if (!transferredFreshOwner) {
				appendInstruction(null, IRIORetain(IRPLocal(localId), IRIRuntime("string")), source, "retain-string-alias");
				runtimeRequirements.push(new CBodyRuntimeRequirement("string", "retain", "ordinary Haxe String local alias", source, position));
			}
			final cleanupId = 'string-local.$ordinal.release';
			ownLocalUntilCleanup(cleanupId, localId, IRIRuntime("string"), source, position);
			stringCleanupActionIdsByCompilerId.set(variable.id, cleanupId);
			runtimeRequirements.push(new CBodyRuntimeRequirement("string", "cleanup-release", "ordinary Haxe managed String cleanup", source, position));
		}
		final managedEnum = localMapping.enumValue();
		if (managedEnum != null && managedEnum.managedLifetime && !managedFlowCarrier) {
			final retainId = managedEnum.retainImplementationId();
			final destroyId = managedEnum.destroyImplementationId();
			if (retainId == null || destroyId == null)
				throw new CBodyEmissionError(("managed enum `" + managedEnum.instanceId + "` lost its ownership plan"));
			final transferredFreshOwner = value != null && freshManagedEnumValueIds.remove(value.id);
			if (!transferredFreshOwner)
				appendInstruction(null, IRIORetain(IRPLocal(localId), IRIProgramLocal(retainId)), source, "retain-enum-alias");
			final cleanupId = 'enum-local.$ordinal.release';
			ownLocalUntilCleanup(cleanupId, localId, IRIProgramLocal(destroyId), source, position);
			enumCleanupActionIdsByCompilerId.set(variable.id, cleanupId);
		}
		final managedAggregate = localMapping.aggregateValue();
		if (managedAggregate != null && managedAggregate.managedLifetime && !managedFlowCarrier) {
			final retainId = managedAggregate.retainImplementationId();
			final destroyId = managedAggregate.destroyImplementationId();
			if (retainId == null || destroyId == null)
				throw new CBodyEmissionError(("managed aggregate `" + managedAggregate.instanceId + "` lost its ownership plan"));
			final transferredFreshOwner = value != null && freshManagedAggregateValueIds.remove(value.id);
			if (!transferredFreshOwner)
				appendInstruction(null, IRIORetain(IRPLocal(localId), IRIProgramLocal(retainId)), source, "retain-record-alias");
			final cleanupId = 'record-local.$ordinal.release';
			ownLocalUntilCleanup(cleanupId, localId, IRIProgramLocal(destroyId), source, position);
			aggregateCleanupActionIdsByCompilerId.set(variable.id, cleanupId);
		}
		final managedOptional = localMapping.optionalValue();
		if (managedOptional != null && managedOptional.managedLifetime) {
			final retainId = managedOptional.retainImplementationId();
			final destroyId = managedOptional.destroyImplementationId();
			if (retainId == null || destroyId == null)
				throw new CBodyEmissionError(("managed optional `" + managedOptional.planId + "` lost its ownership plan"));
			final transferredFreshOwner = value != null && freshManagedOptionalValueIds.remove(value.id);
			if (!transferredFreshOwner)
				appendInstruction(null, IRIORetain(IRPLocal(localId), IRIProgramLocal(retainId)), source, "retain-optional-alias");
			final cleanupId = 'optional-local.$ordinal.release';
			ownLocalUntilCleanup(cleanupId, localId, IRIProgramLocal(destroyId), source, position);
			optionalCleanupActionIdsByCompilerId.set(variable.id, cleanupId);
		}
		localIdsByCompilerId.set(variable.id, localId);
		localTypesByCompilerId.set(variable.id, localMapping);
		if (mutableAggregateIdentityIds.exists(variable.id)) {
			if (localMapping.aggregateValue() == null)
				return unsupportedAt(position, ("TVar(" + variable.name + ":mutable-record-owner-requires-exact-record)"));
			mutableAggregateIdentitiesByCompilerId.set(variable.id, MAIBOwned(IRPLocal(localId), localMapping));
		}
		if (managedFlowCarrier)
			managedFlowCarriersByCompilerId.set(variable.id, {
				localId: localId,
				mapping: localMapping,
				managedEnum: managedFlowCarrierEnum
			});
		if (borrowedStackAlias || borrowedClassAlias || borrowedInterfaceRecordAlias) {
			// Haxe introduces locals such as `_this = parent.child` while inlining.
			// A source record that contains an interface also stores only a borrowed
			// object/table pair. These locals can be reloaded during the same function,
			// but they cannot be reassigned, returned, or passed without a matching
			// call-bounded contract.
			markBorrowedReferenceLocal(localId, localMapping);
		}
		if (stackReferenceAlias)
			stackConstructedCompilerIds.set(variable.id, true);
	}

	/** Recover the exact map plan through compiler-inlined IMap alias locals. */
	function typedMapInitializerMapping(expression:TypedExpr, node:String):CBodyValueType {
		final local = switch unwrapExpression(expression).expr {
			case TLocal(variable): localTypesByCompilerId.get(variable.id);
			case _: null;
		};
		if (local != null && local.typedMapValue() != null)
			return local;
		return bodyValueType(expression.t, expression.pos, node);
	}

	/**
		Recover explicit absence for a local after Haxe erases `Null<Bytes>`.

		The typed variable arrives as ordinary `Bytes`, but a written null initializer
		still proves that this storage needs three distinct states: absent, present
		empty, and present non-empty. Only that exact local boundary is widened; all
		other Bytes values retain their existing pointer carrier and ownership plan.
	**/
	function localStorageValueType(variable:TVar, initializer:Null<TypedExpr>, position:Position, node:String):CBodyValueType {
		final direct = bodyValueType(variable.t, position, node);
		if (direct.bytesValue() == null || initializer == null || !isNullConstantExpression(initializer))
			return direct;
		return aggregateRegistry.optionalValueType(direct, position, input.modulePath, input.sourcePath, rejectAggregateType, '$node.nullable-bytes-local');
	}

	/** Find the one reachable constructor owned by an exact closed class layout. */
	function constructorSignatureForClass(classValue:CPreparedBodyClass):Null<PreparedConstructorSignature> {
		var found:Null<PreparedConstructorSignature> = null;
		for (signature in constructorSignaturesById) {
			if (signature.classValue.instanceId != classValue.instanceId)
				continue;
			if (found != null)
				throw new CBodyEmissionError(("class `" + classValue.displayName + "` has multiple reachable constructor instances"));
			found = signature;
		}
		return found;
	}

	function lowerConstructedVariable(variable:TVar, expression:TypedExpr, construction:BodyNewExpression, position:Position, ordinal:Int,
			localId:String):Void {
		if (!canUseProvenStackStorage()) {
			unsupported(expression, "TNew(stack-construction-requires-function-lifetime-sequence)");
		}
		final classDefinition = construction.classReference.get();
		final classPath = CBodyConstructor.classPath(construction.classReference);
		if (classDefinition.isExtern || classDefinition.meta.has(":c.layout")) {
			unsupported(expression, 'TNew(unsupported-native-layout:$classPath)');
		}
		if (classDefinition.isInterface) {
			unsupported(expression, 'TNew(interface-layout:$classPath)');
		}
		final constructedMapping = bodyValueType(expression.t, expression.pos, 'TNew(constructed-type:$classPath)');
		final constructedClass = constructedMapping.classValue();
		if (constructedClass == null)
			unsupported(expression, 'TNew(constructed-type-not-concrete-class:$classPath)');
		if (constructedClass != null && constructedClass.haxePath != classPath)
			unsupported(expression, ("TNew(constructed-class-type-mismatch:" + classPath + "->" + constructedClass.haxePath + ")"));
		final signature = constructedClass == null ? null : constructorSignatureForClass(constructedClass);
		final targetId = signature == null ? CBodyConstructor.id(classPath) : signature.input.id;
		if (signature == null)
			unsupported(expression, 'TNew(unavailable-constructor:$targetId)');
		final argumentExpressions = completeDirectCallArguments(expression, construction.arguments, signature.arguments, 0, targetId, "constructor-argument");
		final localMapping = bodyValueType(variable.t, position, ("TVar(" + variable.name + ":constructed-type)"));
		if (localMapping.classValue() == null)
			unsupportedAt(position, ("TNew(non-class-local:" + variable.name + ")"));

		// Haxe evaluates constructor arguments before entering the constructor body.
		final arguments:Array<String> = [];
		for (index in 0...argumentExpressions.length) {
			final argumentExpression = argumentExpressions[index];
			if (referencesStackConstructedValue(argumentExpression) && !signature.arguments[index].borrowedReference) {
				unsupported(argumentExpression, 'TNew(stack-reference-escape:constructor-argument:$index)');
			}
			if (openOperandDepth == 0)
				openOperandsRunCode = true;
			openOperandDepth++;
			var argument = coerce(lowerValue(argumentExpression, signature.arguments[index].mapping), signature.arguments[index].mapping,
				argumentExpression.pos, 'TNew(argument:$index,target=$targetId)');
			openOperandDepth--;
			argument = stabilizeFreshManagedString(argument, argumentExpression.pos, 'constructor-argument-$index');
			argument = stabilizeFreshManagedArray(argument, argumentExpression.pos, 'constructor-argument-$index');
			argument = stabilizeFreshManagedBytes(argument, argumentExpression.pos, 'constructor-argument-$index');
			argument = stabilizeFreshManagedAggregate(argument, argumentExpression.pos, 'constructor-argument-$index');
			if (!signature.arguments[index].borrowedReference)
				rejectOwnedClassBorrow(argument, argumentExpression.pos, 'TNew(owned-class-borrow-escape:constructor-argument:$index)');
			arguments.push(argument.id);
		}

		final source = sourceSpan(position);
		final self = lowerStackConstructedObject(expression, signature, targetId, arguments, source, variable.name, constructedClass);
		final object = constructedObjects[constructedObjects.length - 1];
		final reference = coerce(self, localMapping, expression.pos, 'TNew(result:$targetId)');
		locals.push({
			id: localId,
			type: localMapping.irType,
			storage: IRLSAutomatic,
			initialState: IRISUninitialized,
			source: source
		});
		final request = new CSymbolRequest(CSKLocal, input.declarationPath.split(".").concat([input.fieldName, variable.name]),
			CNSOrdinary(prepared.functionRequest.stableKey()), CSVInternal, null, [], [], ordinal);
		context.symbols.register(request);
		localRequests.set(localId, request);
		appendInstruction(null, IRIOInitialize(IRPLocal(localId), reference.id, IRISUninitialized, IRISInitialized), source, "initialize-class-reference");
		localIdsByCompilerId.set(variable.id, localId);
		localTypesByCompilerId.set(variable.id, localMapping);
		// The object bytes live in the separate backing local created above.
		// This source-level class local stores only their address, so it is a
		// non-owning borrow for exactly the backing object's lexical lifetime.
		// Recording that fact lets validation reject escape while permitting
		// ordinary method calls and flow staging through the named local.
		markBorrowedReferenceLocal(localId, localMapping);
		stackConstructedCompilerIds.set(variable.id, true);
		stackConstructedObjectsByCompilerId.set(variable.id, object);
	}

	/**
		Build one direct Haxe class in automatic C storage and register cleanup.

		This helper owns the representation shared by a named Haxe local and an
		unnamed direct method receiver. The caller decides how the resulting
		pointer may be used; this function only preserves constructor order,
		failure cleanup, managed-field lifetime, and optional virtual-table setup.
		Keeping those rules in one path prevents the expression form from drifting
		from the already verified local form.
	**/
	function lowerStackConstructedObject(expression:TypedExpr, signature:PreparedConstructorSignature, targetId:String, arguments:Array<String>,
			source:HxcSourceSpan, storageName:String, constructedClass:CPreparedBodyClass):LoweredValue {
		final backingOrdinal = localOrdinal++;
		final backingLocalId = 'local.$backingOrdinal';
		locals.push({
			id: backingLocalId,
			type: IRTInstance(signature.classValue.instanceId),
			storage: IRLSAutomatic,
			initialState: IRISUninitialized,
			source: source
		});
		final backingRequest = new CSymbolRequest(CSKTemporary, input.declarationPath.split(".").concat([input.fieldName, storageName, "object-storage"]),
			CNSOrdinary(prepared.functionRequest.stableKey()), CSVInternal, null, [], [], backingOrdinal);
		context.symbols.register(backingRequest);
		localRequests.set(backingLocalId, backingRequest);
		appendInstruction(null,
			IRIODefaultInitialize(IRPLocal(backingLocalId), IRISUninitialized, signature.input.elided ? IRISInitialized : IRISInitializing), source,
			"class-default-initialize");
		final virtualTable = dispatch.tableForInstance(signature.classValue.instanceId);
		if (virtualTable != null) {
			appendInstruction(null, IRIOBindVirtualTable(IRPLocal(backingLocalId), virtualTable.input.id), source, "class-bind-virtual-table");
		}

		final address:HxcIRResult = {id: nextValueId(), type: signature.selfMapping.irType};
		appendInstruction(address, IRIOAddress(IRPLocal(backingLocalId)), source, "class-object-address");
		registerValueTemporary(address.id, "class-object-address");
		final self:LoweredValue = {id: address.id, type: address.type, mapping: signature.selfMapping};

		final constructionOrdinal = constructedObjects.length;
		final partialActionId = 'construction.$constructionOrdinal.partial';
		final initializedActionId = 'construction.$constructionOrdinal.initialized';
		constructionCleanupActions.push({
			id: partialActionId,
			idempotence: IRCExactlyOnce,
			kind: IRCADestroy(IRPLocal(backingLocalId), IRISInitializing, IRISDestroyed),
			source: source
		});
		constructionCleanupActions.push({
			id: initializedActionId,
			idempotence: IRCExactlyOnce,
			kind: IRCADestroy(IRPLocal(backingLocalId), IRISInitialized, IRISDestroyed),
			source: source
		});

		// Register field releases before building a fallible call edge. A failed
		// constructor may already have retained one or more fields, while fields it
		// did not reach still contain the null/zero default written above. The
		// family-specific release operations are null-safe, so one reverse-order
		// list cleans the exact initialized prefix without runtime field flags.
		final fieldCleanupActionIds:Array<String> = [];
		for (entry in managedClassFields(constructedClass, CBMCFArray)) {
			final fieldPath = entry.path.join(".");
			final cleanupId = 'construction.$constructionOrdinal.array-field.$fieldPath.release';
			constructionCleanupActions.push({
				id: cleanupId,
				idempotence: IRCExactlyOnce,
				kind: IRCARelease(managedClassFieldPlace(IRPLocal(backingLocalId), entry.path), IRIRuntime("array")),
				source: source
			});
			fieldCleanupActionIds.push(cleanupId);
			runtimeRequirements.push(new CBodyRuntimeRequirement("array", "cleanup-release",
				("ordinary Haxe Array field `" + constructedClass.haxePath + "." + fieldPath + "` lifetime"), source, expression.pos));
		}
		for (entry in managedClassFields(constructedClass, CBMCFStringMap)) {
			final fieldPath = entry.path.join(".");
			final cleanupId = 'construction.$constructionOrdinal.string-map-field.$fieldPath.release';
			constructionCleanupActions.push({
				id: cleanupId,
				idempotence: IRCExactlyOnce,
				kind: IRCARelease(managedClassFieldPlace(IRPLocal(backingLocalId), entry.path), IRIRuntime("string-map")),
				source: source
			});
			fieldCleanupActionIds.push(cleanupId);
			runtimeRequirements.push(new CBodyRuntimeRequirement("string-map", "cleanup-release",
				("ordinary Haxe StringMap field `" + constructedClass.haxePath + "." + fieldPath + "` lifetime"), source, expression.pos));
		}
		for (entry in managedClassFields(constructedClass, CBMCFString)) {
			final fieldPath = entry.path.join(".");
			final cleanupId = 'construction.$constructionOrdinal.string-field.$fieldPath.release';
			constructionCleanupActions.push({
				id: cleanupId,
				idempotence: IRCExactlyOnce,
				kind: IRCARelease(managedClassFieldPlace(IRPLocal(backingLocalId), entry.path), IRIRuntime("string")),
				source: source
			});
			fieldCleanupActionIds.push(cleanupId);
			runtimeRequirements.push(new CBodyRuntimeRequirement("string", "cleanup-release", "ordinary Haxe managed String cleanup", source, expression.pos));
		}
		for (entry in managedClassFields(constructedClass, CBMCFDirect)) {
			final implementation = managedDirectFieldRelease(entry.field.type);
			if (implementation == null)
				throw new CBodyEmissionError(("managed class field `" + constructedClass.haxePath + "." + (entry.path.join(".")) + "` lost its release plan"));
			final fieldPath = entry.path.join(".");
			final cleanupId = 'construction.$constructionOrdinal.managed-field.$fieldPath.release';
			constructionCleanupActions.push({
				id: cleanupId,
				idempotence: IRCExactlyOnce,
				kind: IRCARelease(managedClassFieldPlace(IRPLocal(backingLocalId), entry.path), implementation),
				source: source
			});
			fieldCleanupActionIds.push(cleanupId);
		}

		if (!signature.input.elided) {
			final target = functionsById.get(targetId);
			if (target == null)
				throw new CBodyEmissionError('non-elided constructor `$targetId` has no prepared function');
			final failure:Null<HxcIRFailureEdge> = signature.input.canFail ? {
				kind: IRFException,
				target: constructionFailureTarget(),
				arguments: [],
				cleanup: partialConstructionCleanup(partialActionId, fieldCleanupActionIds)
			} : null;
			appendInstruction(null, IRIOCall({
				dispatch: IRCDDirect(targetId),
				arguments: [self.id].concat(arguments),
				returnType: IRTVoid,
				failure: failure
			}), source, "constructor-call");
			appendInstruction(null, IRIOLifetime(IRPLocal(backingLocalId), IRISInitializing, IRISInitialized, "constructor completed"), source,
				"constructor-complete");
		}

		constructedObjects.push({
			backingLocalId: backingLocalId,
			partialActionId: partialActionId,
			initializedActionId: initializedActionId,
			fieldCleanupActionIds: fieldCleanupActionIds,
			source: source
		});
		normalCleanupActionIds.push(initializedActionId);
		for (cleanupId in fieldCleanupActionIds)
			normalCleanupActionIds.push(cleanupId);
		return self;
	}

	/**
		Materialize an unnamed constructed object for one proven synchronous call.

		Haxe permits both `new Reader(input).read()` and
		`validate(value, new Resolver())` without naming the fresh object. For a
		non-escaping class, C still needs an addressable object, so haxe.c creates
		one compiler-owned automatic local and marks the returned pointer as a
		borrow. The surrounding direct-call lowering may consume that borrow as a
		receiver or as a parameter whose typed callee body proves it cannot retain
		the reference. Existing return, assignment, virtual-call, and unknown-call
		checks continue to reject uses that could outlive the automatic storage.

		The surrounding call closes every temporary owner immediately after the
		call. The storage may therefore be initialized in any reachable block:
		constructor failure cleans the partial object on its explicit failure
		edge, while successful construction and use end together in the same
		block. This is narrower than a named branch-local object, whose lifetime
		could continue through later statements and still needs path-sensitive
		scope ownership.
	**/
	function lowerConstructedReceiver(expression:TypedExpr, construction:BodyNewExpression):LoweredValue {
		final sourceMapping = bodyValueType(expression.t, expression.pos, "TNew(receiver-result-type)");
		final classValue = sourceMapping.classValue();
		if (classValue == null)
			return unsupported(expression, "TNew(receiver-not-concrete-class)");
		if (classValue.managedByCollector)
			return lowerManagedConstructedValue(expression, construction, sourceMapping);

		final classDefinition = construction.classReference.get();
		final classPath = CBodyConstructor.classPath(construction.classReference);
		if (classDefinition.isExtern || classDefinition.meta.has(":c.layout"))
			return unsupported(expression, 'TNew(unsupported-native-layout:$classPath)');
		if (classDefinition.isInterface)
			return unsupported(expression, 'TNew(interface-layout:$classPath)');
		if (classPath != classValue.haxePath)
			return unsupported(expression, ("TNew(receiver-class-type-mismatch:" + classPath + "->" + classValue.haxePath + ")"));

		final signature = constructorSignatureForClass(classValue);
		final targetId = signature == null ? CBodyConstructor.id(classPath) : signature.input.id;
		if (signature == null)
			return unsupported(expression, 'TNew(unavailable-constructor:$targetId)');
		final argumentExpressions = completeDirectCallArguments(expression, construction.arguments, signature.arguments, 0, targetId, "constructor-argument");
		final arguments:Array<String> = [];
		for (index in 0...argumentExpressions.length) {
			final argumentExpression = argumentExpressions[index];
			if (referencesStackConstructedValue(argumentExpression) && !signature.arguments[index].borrowedReference)
				return unsupported(argumentExpression, 'TNew(stack-reference-escape:constructor-argument:$index)');
			if (openOperandDepth == 0)
				openOperandsRunCode = true;
			openOperandDepth++;
			var argument = coerce(lowerValue(argumentExpression, signature.arguments[index].mapping), signature.arguments[index].mapping,
				argumentExpression.pos, 'TNew(argument:$index,target=$targetId)');
			openOperandDepth--;
			argument = stabilizeFreshManagedString(argument, argumentExpression.pos, 'constructed-receiver-argument-$index');
			argument = stabilizeFreshManagedArray(argument, argumentExpression.pos, 'constructed-receiver-argument-$index');
			argument = stabilizeFreshManagedBytes(argument, argumentExpression.pos, 'constructed-receiver-argument-$index');
			argument = stabilizeFreshManagedEnum(argument, argumentExpression.pos, 'constructed-receiver-argument-$index');
			argument = stabilizeFreshManagedAggregate(argument, argumentExpression.pos, 'constructed-receiver-argument-$index');
			if (!signature.arguments[index].borrowedReference)
				rejectOwnedClassBorrow(argument, argumentExpression.pos, 'TNew(owned-class-borrow-escape:constructor-argument:$index)');
			arguments.push(argument.id);
		}

		final source = sourceSpan(expression.pos);
		final self = lowerStackConstructedObject(expression, signature, targetId, arguments, source, "constructed-receiver", classValue);
		final reference = coerce(self, sourceMapping, expression.pos, 'TNew(receiver-result:$targetId)');
		borrowedReferenceValueIds.set(reference.id, true);
		return reference;
	}

	/**
		Lower one direct-call argument after the callee has proved a bounded borrow.

		The generic expression path rejects an unmanaged `new Class(...)` because
		it cannot know who owns the resulting pointer. A direct parameter marked
		`borrowedReference` supplies that missing fact: the known callee may use the
		object only until this call returns. Reusing the unnamed-receiver
		construction path preserves constructor evaluation, partial cleanup, and
		class-to-interface conversion without making the Haxe author introduce a
		C-shaped temporary local.
	**/
	function lowerDirectCallArgument(expression:TypedExpr, parameter:PreparedParameter, role:String):LoweredValue {
		if (parameter.passing != PPValue)
			return unsupported(expression, '$role:mutable-record-borrow-requires-pointer-argument-path');
		// A direct callee borrows the array for this call. Give its pointer and
		// length the same checked initialization as an explicitly named span.
		switch [parameter.mapping.kind, expression.expr] {
			case [CBVKSpan(_, _), TParenthesis(inner) | TMeta(_, inner)]:
				return lowerDirectCallArgument(inner, parameter, role);
			case [CBVKSpan(element, mutable), TCall(callee, [array])] if (isAbstractMethod(callee, "c.CArray", mutable ? "span" : "constSpan")):
				final borrow = requireFixedArrayBorrowSource(array, mutable);
				if (typeKey(borrow.element.irType) != typeKey(element.irType))
					return unsupported(expression, '$role:span-element-type-mismatch');
				final source = sourceSpan(expression.pos);
				final local = declareFlowLocal(parameter.mapping, source, "call-span");
				appendInstruction(null, IRIOInitializeSpan(IRPLocal(local), borrow.place, IRISUninitialized, IRISInitialized), source, "span-initialize");
				final result:HxcIRResult = {id: nextValueId(), type: parameter.mapping.irType};
				appendInstruction(result, IRIOLoad(IRPLocal(local)), source, "load-span-borrow");
				return {id: result.id, type: result.type, mapping: parameter.mapping};
			case _:
		}
		final construction = newExpression(expression);
		final value = construction != null
			&& parameter.borrowedReference ? lowerConstructedReceiver(expression, construction) : lowerValue(expression, parameter.mapping);
		return coerce(value, parameter.mapping, expression.pos, role);
	}

	/** Produce or forward the exact pointer required by one mutable-record target. */
	function lowerMutableAggregateBorrowArgument(expression:TypedExpr, parameter:PreparedParameter, role:String):String {
		if (parameter.passing != PPMutableAggregateBorrow)
			return unsupported(expression, '$role:value-parameter-used-as-mutable-record-borrow');
		final identity = mutableAggregateIdentity(expression);
		if (identity == null)
			return unsupported(expression, '$role:mutable-record-borrow-requires-stable-local-or-incoming-borrow');
		final mapping = mutableAggregateIdentityMapping(identity);
		if (typeKey(mapping.irType) != typeKey(parameter.mapping.irType))
			return unsupported(expression, '$role:mutable-record-borrow-requires-exact-record-type');
		return switch identity {
			case MAIBBorrowed(pointerValueId, _):
				pointerValueId;
			case MAIBOwned(place, _):
				final result:HxcIRResult = {id: nextValueId(), type: parameter.ir.type};
				appendInstruction(result, IRIOAddress(place), sourceSpan(expression.pos), role + "-address");
				registerValueTemporary(result.id, role + "-address");
				result.id;
		};
	}

	/**
		Allocate one escaping class through the precise collector.

		`hxc_gc_allocate` returns zeroed, stable storage. The allocation instruction's
		result is an exact managed value, so the root planner publishes it before the
		following constructor call. A constructor can therefore allocate another
		managed object without losing the object that is still being initialized.
	**/
	function lowerManagedConstructedValue(expression:TypedExpr, construction:BodyNewExpression, expectedMapping:Null<CBodyValueType>):LoweredValue {
		// Select allocation from the `new ConcreteClass(...)` expression itself.
		// Its surrounding context may expect an interface value; using that fat
		// interface type as the allocation type would lose the concrete descriptor
		// and dispatch table needed below.
		final classPath = CBodyConstructor.classPath(construction.classReference);
		final allocationContext = Context.definedValue("hxc_runtime") == "none" ? 'new $classPath (unsupported constructor representation; hxc_runtime=none also forbids collector-managed storage)' : 'new $classPath (unsupported constructor representation)';
		final sourceMapping = bodyValueType(expression.t, expression.pos, allocationContext);
		final classValue = sourceMapping.classValue();
		if (classValue == null || !classValue.managedByCollector)
			return unsupported(expression, "TNew(stack-construction-requires-direct-local)");
		if (classPath != classValue.haxePath)
			return unsupported(expression, ("TNew(managed-class-type-mismatch:" + classPath + "->" + classValue.haxePath + ")"));
		final signature = constructorSignatureForClass(classValue);
		final targetId = signature == null ? CBodyConstructor.id(classPath) : signature.input.id;
		if (signature == null)
			return unsupported(expression, 'TNew(unavailable-constructor:$targetId)');
		final argumentExpressions = completeDirectCallArguments(expression, construction.arguments, signature.arguments, 0, targetId,
			"managed-constructor-argument");

		final arguments:Array<String> = [];
		for (index in 0...argumentExpressions.length) {
			final sourceArgument = argumentExpressions[index];
			if (openOperandDepth == 0)
				openOperandsRunCode = true;
			openOperandDepth++;
			var argument = coerce(lowerValue(sourceArgument, signature.arguments[index].mapping), signature.arguments[index].mapping, sourceArgument.pos,
				'TNew(managed-argument:$index,target=$targetId)');
			openOperandDepth--;
			argument = stabilizeFreshManagedString(argument, sourceArgument.pos, 'managed-constructor-argument-$index');
			argument = stabilizeFreshManagedArray(argument, sourceArgument.pos, 'managed-constructor-argument-$index');
			argument = stabilizeFreshManagedBytes(argument, sourceArgument.pos, 'managed-constructor-argument-$index');
			argument = stabilizeFreshManagedEnum(argument, sourceArgument.pos, 'managed-constructor-argument-$index');
			argument = stabilizeFreshManagedAggregate(argument, sourceArgument.pos, 'managed-constructor-argument-$index');
			if (!signature.arguments[index].borrowedReference)
				rejectOwnedClassBorrow(argument, sourceArgument.pos, 'TNew(owned-class-borrow-escape:managed-constructor-argument:$index)');
			arguments.push(argument.id);
		}

		final source = sourceSpan(expression.pos);
		final allocated:HxcIRResult = {id: nextValueId(), type: signature.selfMapping.irType};
		appendInstruction(allocated, IRIOAllocate(IRTInstance(classValue.instanceId), IRAShared, IRIRuntime("gc"), {
			kind: IRFAllocationFailure,
			target: IRFTAbort,
			arguments: [],
			cleanup: []
		}), source, "managed-class-allocate");
		runtimeRequirements.push(new CBodyRuntimeRequirement("gc", "allocation", ("escaping Haxe class `" + classValue.haxePath + "` allocation"), source,
			expression.pos));
		registerValueTemporary(allocated.id, "managed-class-result");
		// The constructor can already call an overridden method, so the object needs
		// its method table first.
		final virtualTable = dispatch.tableForInstance(classValue.instanceId);
		if (virtualTable != null)
			appendInstruction(null, IRIOBindVirtualTable(IRPDereference(allocated.id), virtualTable.input.id), source, "managed-class-bind-virtual-table");
		final self:LoweredValue = {id: allocated.id, type: allocated.type, mapping: signature.selfMapping};
		if (!signature.input.elided) {
			final target = functionsById.get(targetId);
			if (target == null)
				throw new CBodyEmissionError('non-elided managed constructor `$targetId` has no prepared function');
			final failure:Null<HxcIRFailureEdge> = signature.input.canFail ? {
				kind: IRFException,
				target: constructionFailureTarget(),
				arguments: [],
				// The new object remains rooted through this edge. A failed
				// constructor never publishes it to the destination field, so
				// popping the caller's exact-root frame makes the zero-initialized
				// partial object collectible. Its descriptor finalizer owns any
				// independently reference-counted fields initialized before the
				// throw. Existing caller-owned temporaries still run their normal
				// cleanup before the status propagates or reaches the uncaught
				// abort boundary.
				cleanup: normalCleanupSteps()
			} : null;
			appendInstruction(null, IRIOCall({
				dispatch: IRCDDirect(targetId),
				arguments: [self.id].concat(arguments),
				returnType: IRTVoid,
				failure: failure
			}), source, "managed-constructor-call");
		}
		final target = expectedMapping == null ? sourceMapping : expectedMapping;
		return coerce(self, target, expression.pos, 'TNew(managed-result:$targetId)');
	}

	function lowerSuperCall(expression:TypedExpr, callArguments:Array<TypedExpr>):Void {
		final signature = switch prepared.role {
			case PBRConstructor(value): value;
			case _: return unsupported(expression, "TCall(super:outside-constructor)");
		};
		final baseId = signature.input.baseConstructorId;
		if (baseId == null)
			unsupported(expression, ("TCall(super:constructor-without-base:" + signature.input.declarationPath + ")"));
		final target = constructorSignaturesById.get(baseId);
		if (target == null)
			unsupported(expression, 'TCall(super:unavailable-constructor:$baseId)');
		final argumentExpressions = completeDirectCallArguments(expression, callArguments, target.arguments, 0, baseId, "super-argument");
		final self = selfValue;
		if (self == null)
			throw new CBodyEmissionError(("constructor `" + prepared.irId + "` lost its self parameter"));
		final baseSelf = coerce(self, target.selfMapping, expression.pos, 'TCall(super:self,target=$baseId)');
		final arguments:Array<String> = [baseSelf.id];
		for (index in 0...argumentExpressions.length) {
			final argument = argumentExpressions[index];
			if (referencesStackConstructedValue(argument))
				unsupported(argument, 'TNew(stack-reference-escape:super-argument:$index)');
			if (openOperandDepth == 0)
				openOperandsRunCode = true;
			openOperandDepth++;
			var converted = coerce(lowerValue(argument, target.arguments[index].mapping), target.arguments[index].mapping, argument.pos,
				'TCall(super:argument:$index,target=$baseId)');
			openOperandDepth--;
			converted = stabilizeFreshManagedString(converted, argument.pos, 'super-constructor-argument-$index');
			converted = stabilizeFreshManagedArray(converted, argument.pos, 'super-constructor-argument-$index');
			converted = stabilizeFreshManagedBytes(converted, argument.pos, 'super-constructor-argument-$index');
			converted = stabilizeFreshManagedAggregate(converted, argument.pos, 'super-constructor-argument-$index');
			if (!target.arguments[index].borrowedReference)
				rejectOwnedClassBorrow(converted, argument.pos, 'TCall(owned-class-borrow-escape:super-argument:$index)');
			arguments.push(converted.id);
		}
		if (target.input.elided)
			return;
		if (!functionsById.exists(baseId))
			throw new CBodyEmissionError('non-elided base constructor `$baseId` has no prepared function');
		final failure:Null<HxcIRFailureEdge> = target.input.canFail ? {
			kind: IRFException,
			target: IRFTPropagate,
			arguments: [],
			cleanup: normalCleanupSteps()
		} : null;
		appendInstruction(null, IRIOCall({
			dispatch: IRCDDirect(baseId),
			arguments: arguments,
			returnType: IRTVoid,
			failure: failure
		}), sourceSpan(expression.pos), "super-constructor-call");
	}

	function lowerThrow(expression:TypedExpr, valueExpression:TypedExpr):Void {
		if (referencesStackConstructedValue(valueExpression))
			unsupported(valueExpression, "TNew(stack-reference-escape:throw-payload)");
		var value = lowerValue(valueExpression);
		// An uncaught payload is observed only through its evaluation before the
		// process stops, but evaluating it may create an owned value. Move every
		// admitted fresh owner into the normal cleanup list so fail-stop releases
		// it exactly once instead of leaking merely because no catch consumes it.
		value = stabilizeFreshManagedArray(value, valueExpression.pos, "throw-payload");
		value = stabilizeFreshManagedString(value, valueExpression.pos, "throw-payload");
		value = stabilizeFreshManagedBytes(value, valueExpression.pos, "throw-payload");
		value = stabilizeFreshManagedEnum(value, valueExpression.pos, "throw-payload");
		value = stabilizeFreshManagedAggregate(value, valueExpression.pos, "throw-payload");
		value = stabilizeFreshManagedOptional(value, valueExpression.pos, "throw-payload");
		rejectOwnedClassBorrow(value, valueExpression.pos, "TThrow(owned-class-borrow-escape)");
		if (runtimeExceptionRegionIds.length > 0 && value.mapping.kind != CBVKDynamic)
			unsupported(valueExpression, ("TThrow(contained-runtime-handler-requires-Dynamic-payload:" + value.mapping.cSpelling + ")"));
		if (value.mapping.kind == CBVKDynamic && exceptionRegionStack.length > 0)
			unsupported(valueExpression, "TThrow(Dynamic-payload-requires-runtime-typed-catch-matching)");
		switch value.mapping.kind {
			// A managed String literal is still a non-owning view of
			// compiler-owned bytes. It needs no payload transport because this
			// bounded uncaught-throw path terminates after evaluating it.
			case CBVKDynamic:
			case CBVKPrimitive(_) | CBVKStaticString(_) | CBVKManagedString(_) | CBVKCString:
			case CBVKAggregate(aggregate) if (!aggregate.managedLifetime):
			case CBVKEnum(enumValue) if (!enumValue.managedLifetime):
			case _:
				unsupported(valueExpression, ("TThrow(managed-payload-requires-exception-owner:" + value.mapping.cSpelling + ")"));
		}
		if (value.mapping.kind == CBVKDynamic) {
			runtimeRequirements.push(new CBodyRuntimeRequirement("exception", "general-exception-region",
				"Dynamic throw transferred to the nearest contained same-thread handler", sourceSpan(expression.pos), expression.pos));
			currentBlock.terminator = {
				kind: IRTThrow(value.id, {
					kind: IRFException,
					target: IRFTUnwind,
					arguments: [],
					cleanup: runtimeExceptionCleanupDepths.length == 0 ? normalCleanupSteps() : cleanupStepsAfterDepth(runtimeExceptionCleanupDepths[runtimeExceptionCleanupDepths.length
						- 1])
				}),
				source: sourceSpan(expression.pos)
			};
			return;
		}
		final handler = findDirectExceptionHandler(value.mapping);
		if (handler != null) {
			if (!isDirectThrownCatchType(value.mapping))
				unsupported(valueExpression, ("TThrow(caught-payload-requires-runtime-owner:" + value.mapping.cSpelling + ")"));
			final handlerLocalId = handler.handler.localId;
			if (handlerLocalId == null)
				throw new CBodyEmissionError(("direct catch `" + handler.handler.variable.name + "` in `" + prepared.irId + "` lost its payload local"));
			handler.handler.used = true;
			if (!handler.handler.block.active)
				activateGeneratedBlock(handler.handler.block);
			appendInstruction(null, IRIOStore(IRPLocal(handlerLocalId), value.id), sourceSpan(valueExpression.pos), "catch-payload-store");
			currentBlock.terminator = {
				kind: IRTThrow(value.id, {
					kind: IRFException,
					target: IRFTBlock(handler.handler.block.id),
					arguments: [],
					cleanup: cleanupStepsAfterDepth(handler.region.cleanupDepth)
				}),
				source: sourceSpan(expression.pos)
			};
			return;
		}
		final target = switch prepared.role {
			case PBRConstructor(signature) if (signature.input.canFail): IRFTPropagate;
			case _:
				// No compatible local handler remains. An ordinary function's exact
				// throw is therefore uncaught in this bounded graph and can use the
				// established fail-stop policy without changing its C return signature.
				IRFTAbort;
		};
		currentBlock.terminator = {
			kind: IRTThrow(value.id, {
				kind: IRFException,
				target: target,
				arguments: [],
				cleanup: normalCleanupSteps()
			}),
			source: sourceSpan(expression.pos)
		};
	}

	/**
	 * Lower one closed try/catch region without selecting the exception runtime.
	 *
	 * A direct throw can use ordinary C control flow when its exact HxcIR type
	 * identifies the first compatible catch. Runtime-dependent Dynamic and class
	 * hierarchy matching remain unsupported here instead of silently skipping a
	 * potentially compatible handler.
	 */
	function lowerTry(expression:TypedExpr, body:TypedExpr, catches:Array<{v:TVar, expr:TypedExpr}>):Void {
		if (catches.length == 0)
			return unsupported(expression, "TTry(no-catches)");
		final firstCatchMapping = bodyValueType(catches[0].v.t, catches[0].expr.pos, ("TTry(catch:" + (catches[0].v.name) + ":type)"));
		if (firstCatchMapping.kind == CBVKDynamic) {
			if (catches.length != 1)
				return unsupported(expression, "TTry(Dynamic-catch-must-be-the-only-handler)");
			return lowerRuntimeTry(expression, body, catches[0], firstCatchMapping);
		}
		final source = sourceSpan(expression.pos);
		final cleanupDepth = normalCleanupActionIds.length;
		final handlers:Array<BodyExceptionHandler> = [];
		for (index => item in catches) {
			final mapping = bodyValueType(item.v.t, item.expr.pos, ("TTry(catch:" + item.v.name + ":type)"));
			if (!isDirectCatchType(mapping))
				unsupported(item.expr, ("TTry(catch:" + item.v.name + ":requires-runtime-type-match:" + mapping.cSpelling + ")"));
			var localId:Null<String> = null;
			if (isDirectThrownCatchType(mapping)) {
				localId = declareFlowLocal(mapping, sourceSpan(item.expr.pos), ("catch-" + item.v.name));
				final empty:HxcIRResult = {id: nextValueId(), type: mapping.irType};
				appendInstruction(empty, IRIOConstant(defaultConstant(mapping.irType, item.expr, ("TTry(catch:" + item.v.name + ":default)"))),
					sourceSpan(item.expr.pos), "catch-payload-default");
				appendInstruction(null, IRIOInitialize(IRPLocal(localId), empty.id, IRISUninitialized, IRISInitialized), sourceSpan(item.expr.pos),
					"catch-payload-initialize");
			}
			if (localId != null) {
				localIdsByCompilerId.set(item.v.id, localId);
				localTypesByCompilerId.set(item.v.id, mapping);
			}
			handlers.push({
				variable: item.v,
				mapping: mapping,
				localId: localId,
				block: reserveGeneratedBlock('catch-$index', sourceSpan(item.expr.pos)),
				used: false
			});
		}
		final region:BodyExceptionRegion = {handlers: handlers, cleanupDepth: cleanupDepth};
		exceptionRegionStack.push(region);
		lowerNestedControlStatement(body);
		exceptionRegionStack.pop();

		final openEnds:Array<MutableBodyBlock> = [];
		if (currentBlock.terminator == null) {
			appendScopedCleanupInstructions(cleanupDepth);
			openEnds.push(currentBlock);
		}
		restoreCleanupDepth(cleanupDepth);

		for (handler in handlers) {
			if (!handler.used)
				continue;
			currentBlock = handler.block;
			lowerNestedControlStatement(catches[handlers.indexOf(handler)].expr);
			if (currentBlock.terminator == null) {
				appendScopedCleanupInstructions(cleanupDepth);
				openEnds.push(currentBlock);
			}
			restoreCleanupDepth(cleanupDepth);
		}

		if (openEnds.length == 0)
			return;
		final join = createGeneratedBlock("try-join", source);
		for (end in openEnds)
			end.terminator = {kind: IRTJump(edge(join.id)), source: source};
		currentBlock = join;
	}

	/**
		Lower one catch-all Dynamic handler through an explicit same-thread frame.

		The frame owner keeps `setjmp` in this function. The catch reads and then
		pops the payload before executing user code, so a rethrow targets the next
		outer frame instead of recursively selecting itself.
	**/
	function lowerRuntimeTry(expression:TypedExpr, body:TypedExpr, handler:{v:TVar, expr:TypedExpr}, mapping:CBodyValueType):Void {
		final source = sourceSpan(expression.pos);
		final cleanupDepth = normalCleanupActionIds.length;
		final ordinal = exceptionOrdinal++;
		final regionId = 'exception.region.$ordinal';
		final frameStorageId = 'exception.frame.$ordinal';
		final payloadValueId = nextValueId();
		registerExceptionStorage(frameStorageId, 'exception-frame-$ordinal', ordinal);
		runtimeExceptionRegions.push({
			id: regionId,
			frameStorageId: frameStorageId,
			payloadValueId: payloadValueId,
			source: source
		});
		runtimeRequirements.push(new CBodyRuntimeRequirement("exception", "general-exception-region",
			"catch-all Dynamic handler with contained same-thread transfer", source, expression.pos));

		final bodyBlock = reserveGeneratedBlock("runtime-try-body", sourceSpan(body.pos));
		final catchBlock = reserveGeneratedBlock("runtime-catch", sourceSpan(handler.expr.pos));
		appendInstruction(null, IRIOException(IREFramePush(regionId)), source, "exception-frame-push");
		final normalResult:HxcIRResult = {id: nextValueId(), type: IRTBool};
		registerValueTemporary(normalResult.id, "exception-setjmp-result");
		appendInstruction(normalResult, IRIOException(IREFrameSetJmp(regionId)), source, "exception-frame-setjmp");
		activateGeneratedBlock(bodyBlock);
		activateGeneratedBlock(catchBlock);
		currentBlock.terminator = {kind: IRTBranch(normalResult.id, edge(bodyBlock.id), edge(catchBlock.id)), source: source};

		currentBlock = bodyBlock;
		runtimeExceptionCleanupDepths.push(cleanupDepth);
		runtimeExceptionRegionIds.push(regionId);
		lowerNestedControlStatement(body);
		runtimeExceptionRegionIds.pop();
		runtimeExceptionCleanupDepths.pop();
		final openEnds:Array<MutableBodyBlock> = [];
		if (currentBlock.terminator == null) {
			appendScopedCleanupInstructions(cleanupDepth);
			appendInstruction(null, IRIOException(IREFramePop(regionId)), source, "exception-frame-pop-normal");
			openEnds.push(currentBlock);
		}
		restoreCleanupDepth(cleanupDepth);

		currentBlock = catchBlock;
		final payload:HxcIRResult = {id: payloadValueId, type: IRTDynamic};
		registerValueTemporary(payload.id, "exception-payload");
		appendInstruction(payload, IRIOException(IREFramePayload(regionId)), sourceSpan(handler.expr.pos), "exception-frame-payload");
		appendInstruction(null, IRIOException(IREFramePop(regionId)), sourceSpan(handler.expr.pos), "exception-frame-pop-catch");
		if (handler.v.name != "_") {
			final localId = declareFlowLocal(mapping, sourceSpan(handler.expr.pos), ("catch-" + handler.v.name));
			appendInstruction(null, IRIOInitialize(IRPLocal(localId), payload.id, IRISUninitialized, IRISInitialized), sourceSpan(handler.expr.pos),
				"catch-payload-initialize");
			localIdsByCompilerId.set(handler.v.id, localId);
			localTypesByCompilerId.set(handler.v.id, mapping);
		}
		lowerNestedControlStatement(handler.expr);
		if (currentBlock.terminator == null) {
			appendScopedCleanupInstructions(cleanupDepth);
			openEnds.push(currentBlock);
		}
		restoreCleanupDepth(cleanupDepth);

		if (openEnds.length == 0)
			return;
		final join = createGeneratedBlock("runtime-try-join", source);
		for (end in openEnds)
			end.terminator = {kind: IRTJump(edge(join.id)), source: source};
		currentBlock = join;
	}

	/** Reserve the names of the extra storage that `CBodyThrowStatePlan` asks for. */
	function registerThrowStateNames(ir:HxcIRFunction):Void {
		final plan = new CBodyThrowStatePlan(ir);
		for (index => localId in plan.keptLocalIds) {
			final local = localRequests.get(localId);
			final sourceName = local == null ? null : local.qualifiedName[local.qualifiedName.length - 1];
			registerExceptionStorage(CBodyThrowStatePlan.keptNameKey(localId), sourceName == null ? "kept" : "kept-" + sourceName, index);
		}
		if (plan.pinsAddresses)
			registerExceptionStorage(CBodyThrowStatePlan.PIN_NAME_KEY, "kept-address", 0);
	}

	/** Reserve one deterministic C name for compiler-owned exception storage. */
	function registerExceptionStorage(storageId:String, role:String, firstOrdinal:Int):Void {
		if (localRequests.exists(storageId))
			return;
		var ordinal = firstOrdinal;
		while (!claimGeneratedName(role, ordinal))
			ordinal++;
		final request = new CSymbolRequest(CSKTemporary, input.declarationPath.split(".").concat([input.fieldName, role]),
			CNSOrdinary(prepared.functionRequest.stableKey()), CSVInternal, null, [], [], ordinal);
		context.symbols.register(request);
		localRequests.set(storageId, request);
	}

	/**
		Release the value of one initialized local exactly once.

		The normal release runs when the scope ends. Inside a `try` with a runtime
		handler the same release is also registered with the exception runtime, so
		a throw in a called function cannot leak the value. This applies to named
		locals and to hidden locals that keep a temporary result alive.
	**/
	function ownLocalUntilCleanup(cleanupId:String, localId:String, implementation:HxcIRImplementation, source:HxcSourceSpan, position:Position):Void {
		constructionCleanupActions.push({
			id: cleanupId,
			idempotence: IRCExactlyOnce,
			kind: IRCARelease(IRPLocal(localId), implementation),
			source: source
		});
		normalCleanupActionIds.push(cleanupId);
		registerRuntimeExceptionCleanup(cleanupId, IRPLocal(localId), implementation, source, position);
	}

	/** Register one existing semantic release action for non-local unwinding. */
	function registerRuntimeExceptionCleanup(actionId:String, place:HxcIRPlace, implementation:HxcIRImplementation, source:HxcSourceSpan,
			position:Position):Void {
		if (runtimeExceptionCleanupDepths.length == 0)
			return;
		switch implementation {
			case IRIRuntime("array" | "string-map" | "iterator" | "int-map" | "bytes" | "string") | IRIProgramLocal(_):
			case IRIRuntime(featureId):
				unsupportedAt(position, 'TTry(runtime-cleanup-callback-not-admitted:$featureId)');
			case IRIStatic:
				unsupportedAt(position, "TTry(static-runtime-cleanup-callback-not-admitted)");
		}
		final ordinal = exceptionOrdinal++;
		final cleanupId = 'exception.cleanup.$ordinal';
		final storageId = 'exception.cleanup-storage.$ordinal';
		registerExceptionStorage(storageId, 'exception-cleanup-$ordinal', ordinal);
		runtimeExceptionCleanups.push({
			id: cleanupId,
			storageId: storageId,
			actionId: actionId,
			place: place,
			implementation: implementation,
			source: source
		});
		runtimeCleanupIdsByActionId.set(actionId, cleanupId);
		appendInstruction(null, IRIOException(IRECleanupPush(cleanupId)), source, "exception-cleanup-push");
	}

	/** Return the nearest first catch proven compatible with one exact value type. */
	function findDirectExceptionHandler(mapping:CBodyValueType):Null<{handler:BodyExceptionHandler, region:BodyExceptionRegion}> {
		var regionIndex = exceptionRegionStack.length;
		while (regionIndex > 0) {
			final region = exceptionRegionStack[--regionIndex];
			for (handler in region.handlers)
				if (typeKey(handler.mapping.irType) == typeKey(mapping.irType))
					return {handler: handler, region: region};
		}
		return null;
	}

	/** Types whose catch declaration can participate in exact closed matching. */
	static function isDirectCatchType(mapping:CBodyValueType):Bool
		return switch mapping.kind {
			case CBVKPrimitive(_) | CBVKStaticString(_) | CBVKManagedString(_) | CBVKCString: true;
			case CBVKAggregate(value): !value.managedLifetime;
			case CBVKEnum(value): !value.managedLifetime;
			case _: false;
		};

	/** Payloads that can cross a local exception edge without an owned box. */
	static function isDirectThrownCatchType(mapping:CBodyValueType):Bool
		return switch mapping.kind {
			case CBVKPrimitive(_): true;
			case CBVKAggregate(value): !value.managedLifetime;
			case CBVKEnum(value): !value.managedLifetime;
			case _: false;
		};

	function normalCleanupSteps(?excludedActionId:String):Array<HxcIRCleanupStep> {
		final result:Array<HxcIRCleanupStep> = [];
		var index = normalCleanupActionIds.length;
		while (index > 0) {
			final actionId = normalCleanupActionIds[--index];
			if (actionId != excludedActionId)
				result.push({regionId: "cleanup.construction", actionId: actionId});
		}
		return result;
	}

	/** Build reverse cleanup for owners created inside one lexical boundary. */
	function cleanupStepsAfterDepth(depth:Int):Array<HxcIRCleanupStep> {
		final result:Array<HxcIRCleanupStep> = [];
		var index = normalCleanupActionIds.length;
		while (index > depth) {
			final actionId = normalCleanupActionIds[--index];
			result.push({regionId: "cleanup.construction", actionId: actionId});
		}
		return result;
	}

	/**
		Emit the concrete operations that end owners introduced after `depth`.

		Control-flow builders call this before leaving a branch. Direct calls also
		use it after a fresh call-bounded object has served its one proven use.
		Release actions become runtime calls; a direct object's destroy action is
		a semantic lifetime transition because its field releases already did the
		observable work and the C bytes themselves need no destructor.
	**/
	function appendScopedCleanupInstructions(depth:Int, ?transferredActionId:String):Void {
		var index = normalCleanupActionIds.length;
		while (index > depth) {
			final actionId = normalCleanupActionIds[--index];
			var found:Null<HxcIRCleanupAction> = null;
			for (action in constructionCleanupActions)
				if (action.id == actionId)
					found = action;
			if (found == null)
				throw new CBodyEmissionError(("branch-local cleanup `" + actionId + "` in `" + prepared.irId + "` lost its typed action"));
			if (actionId == transferredActionId) {
				final runtimeCleanupId = runtimeCleanupIdsByActionId.get(actionId);
				if (runtimeCleanupId != null)
					appendInstruction(null, IRIOException(IRECleanupDiscard(runtimeCleanupId)), found.source, "exception-cleanup-discard");
				continue;
			}
			switch found.kind {
				case IRCARelease(place, implementation):
					final runtimeCleanupId = runtimeCleanupIdsByActionId.get(actionId);
					if (runtimeCleanupId != null) {
						appendInstruction(null, IRIOException(IRECleanupRun(runtimeCleanupId)), found.source, "exception-cleanup-run");
						continue;
					}
					// The surrounding boundary decides when cleanup runs, but the
					// original owner expression remains the reason it exists.
					// Runtime provenance is matched by exact source span.
					appendInstruction(null, IRIORelease(place, implementation), found.source, "release-branch-local-owner");
				case IRCADestroy(place, from, to):
					appendInstruction(null, IRIOLifetime(place, from, to, "call-bounded or branch-local owner lifetime ended"), found.source,
						"destroy-scoped-class-owner");
				case _:
					throw new CBodyEmissionError(("scoped cleanup `" + actionId + "` in `" + prepared.irId + "` is outside release/destroy ownership"));
			}
		}
	}

	/**
		End every active runtime frame before one source return leaves its try.

		Only this path leaves the `try`. A sibling path, such as the code after a
		conditional return, still owns the same values, so the list of active
		cleanups is put back once the return is complete.
	**/
	function terminateReturn(valueId:Null<String>, source:HxcSourceSpan, ?transferredActionId:String):Void {
		final siblingCleanupActionIds = normalCleanupActionIds.copy();
		leaveExceptionRegions(0, source, "exception-frame-pop-return", transferredActionId);
		currentBlock.terminator = {kind: IRTReturn(valueId, normalCleanupSteps(transferredActionId)), source: source};
		resumeSiblingCleanups(siblingCleanupActionIds);
	}

	/**
		End the innermost runtime frames until only `remaining` frames are active.

		Each frame ends after the values that its `try` owns are released, because
		the runtime accepts only that order. The list of active cleanups shrinks on
		the way; the caller puts it back for sibling paths.
	**/
	function leaveExceptionRegions(remaining:Int, source:HxcSourceSpan, role:String, ?transferredActionId:String):Void {
		var index = runtimeExceptionRegionIds.length;
		while (index > remaining) {
			index--;
			final depth = runtimeExceptionCleanupDepths[index];
			appendScopedCleanupInstructions(depth, transferredActionId);
			restoreCleanupDepth(depth);
			appendInstruction(null, IRIOException(IREFramePop(runtimeExceptionRegionIds[index])), source, role);
		}
	}

	/** Put back the cleanups that a path removed when it left for good. */
	function resumeSiblingCleanups(siblingCleanupActionIds:Array<String>):Void
		for (index in normalCleanupActionIds.length...siblingCleanupActionIds.length)
			normalCleanupActionIds.push(siblingCleanupActionIds[index]);

	/** End temporary argument owners after their synchronous call has returned. */
	function finishCallBoundedOwners(depth:Int):Void {
		appendScopedCleanupInstructions(depth);
		restoreCleanupDepth(depth);
	}

	/** Stop branch-local owners from leaking into later sibling or join cleanup. */
	function restoreCleanupDepth(depth:Int):Void
		while (normalCleanupActionIds.length > depth)
			normalCleanupActionIds.pop();

	/**
		Build the exact reverse-order cleanup for a failed stack construction.

		The object field actions are already registered after its lifetime
		actions, so they run first in reverse order. The partial lifetime action
		then closes the object itself, followed by any older argument or object
		owners already active in the caller.
	**/
	function partialConstructionCleanup(partialActionId:String, fieldActionIds:Array<String>):Array<HxcIRCleanupStep> {
		final result:Array<HxcIRCleanupStep> = [];
		var index = fieldActionIds.length;
		while (index > 0)
			result.push({regionId: "cleanup.construction", actionId: fieldActionIds[--index]});
		result.push({regionId: "cleanup.construction", actionId: partialActionId});
		return result.concat(normalCleanupSteps());
	}

	/** Clean a failed in-place reconstruction exactly once, then clean older owners. */
	function reconstructedObjectFailureCleanup(object:BodyConstructedObject):Array<HxcIRCleanupStep> {
		final result:Array<HxcIRCleanupStep> = [];
		var index = normalCleanupActionIds.length;
		while (index > 0) {
			final actionId = normalCleanupActionIds[--index];
			if (actionId == object.initializedActionId) {
				// The replacement is only partially initialized on this edge. Insert
				// its partial lifetime action where the old final action was registered
				// so all newer argument owners still run first.
				result.push({regionId: "cleanup.construction", actionId: object.partialActionId});
			} else {
				result.push({regionId: "cleanup.construction", actionId: actionId});
			}
		}
		return result;
	}

	function constructionFailureTarget():HxcIRFailureTarget {
		return switch prepared.role {
			case PBRConstructor(signature) if (signature.input.canFail): IRFTPropagate;
			case _: IRFTAbort;
		};
	}

	static function newExpression(expression:TypedExpr):Null<BodyNewExpression> {
		return switch expression.expr {
			case TNew(classReference, parameters, arguments): {classReference: classReference, parameters: parameters, arguments: arguments};
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): newExpression(inner);
			case _: null;
		};
	}

	function referencesStackConstructedValue(expression:TypedExpr):Bool {
		return switch expression.expr {
			case TLocal(variable): stackConstructedCompilerIds.exists(variable.id);
			case TConst(TThis):
				switch prepared.role {
					case PBRConstructor(_): true;
					case _: false;
				}
			case TField(receiver, _) if (isClassReferenceType(expression.t)):
				referencesStackConstructedValue(receiver);
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): referencesStackConstructedValue(inner);
			case TIf(_, whenTrue, whenFalse): referencesStackConstructedValue(whenTrue) || whenFalse != null && referencesStackConstructedValue(whenFalse);
			case TBlock(expressions): expressions.length > 0 && referencesStackConstructedValue(expressions[expressions.length - 1]);
			case TSwitch(_, cases, defaultExpression):
				var found = defaultExpression != null && referencesStackConstructedValue(defaultExpression);
				for (item in cases) {
					if (referencesStackConstructedValue(item.expr))
						found = true;
				}
				found;
			case _: false;
		};
	}

	/**
		Recognize one same-function pointer alias without losing stack provenance.

		Haxe may introduce a local `_this` while inlining an instance method. An
		ordinary authored `var alias = value` has the same lifetime: storing the
		pointer in another automatic local does not itself make the object escape.
		The caller records the alias as stack-backed, so later return, assignment,
		unknown-call, and constructor-argument checks still reject real escapes.
	**/
	function isDirectStackConstructedAlias(expression:TypedExpr):Bool {
		return switch expression.expr {
			case TLocal(variable): stackConstructedCompilerIds.exists(variable.id);
			case TField(receiver, _) if (isClassReferenceType(expression.t)): // A final owned child is embedded inside the parent object. Its address
				// may be named by another automatic local for the same bounded lifetime.
				// In an ordinary instance method, current `this` is caller-owned for
				// exactly this call. Admit that one alias shape here without broadly
				// classifying `this` as stack construction: return/storage checks then
				// retain their more precise owned-child-borrow diagnostics.
				final selfClass = selfValue == null ? null : selfValue.mapping.classValue();
				referencesStackConstructedValue(receiver)
				|| selfClass != null
				&& !selfClass.managedByCollector
				&& isThisExpression(receiver);
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): isDirectStackConstructedAlias(inner);
			case _: false;
		};
	}

	static function isThisExpression(expression:TypedExpr):Bool {
		return switch expression.expr {
			case TConst(TThis): true;
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): isThisExpression(inner);
			case _: false;
		};
	}

	static function isClassReferenceType(type:Type):Bool {
		return switch TypeTools.follow(type) {
			case TInst(reference, _): final value = reference.get(); !value.isExtern && switch value.kind {
					case KTypeParameter(_): false;
					case _: true;
				};
			case _: false;
		};
	}

	static function isSuperCall(callee:TypedExpr):Bool {
		return switch callee.expr {
			case TConst(TSuper): true;
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): isSuperCall(inner);
			case _: false;
		};
	}

	function lowerCollectionVariable(variable:TVar, initializer:Null<TypedExpr>, position:Position, ordinal:Int, localId:String,
			collectionType:BodyCollectionType):Void {
		if (initializer == null) {
			unsupportedAt(position, ("TVar(" + variable.name + ":collection-uninitialized)"));
		}
		final expression:TypedExpr = initializer;
		final source = sourceSpan(position);
		switch collectionType.kind {
			case BCKFixedArray(witnessId):
				final zeroLengthExpression = fixedArrayZeroLengthExpression(expression);
				var length:Int;
				var initializer:BodyFixedArrayInitializer;
				if (zeroLengthExpression == null) {
					final elements = requireArrayLiteral(expression, variable.name);
					if (elements.length == 0) {
						unsupported(expression, 'TArrayDecl(empty-fixed-array-not-strict-c11)');
					}
					final values:Array<String> = [];
					for (element in elements) {
						final elementType = CBodyValueType.primitive(collectionType.element);
						values.push(coerce(lowerValue(element, elementType), elementType, element.pos, ("TArrayDecl(element:" + values.length + ")")).id);
					}
					length = elements.length;
					initializer = BFAIValues(values);
				} else {
					length = requireFixedArrayZeroLength(zeroLengthExpression);
					requireFixedArrayZeroStorage(collectionType.element.irType, length, zeroLengthExpression);
					initializer = BFAIZero;
				}
				locals.push({
					id: localId,
					type: IRTFixedArray(collectionType.element.irType, length, witnessId),
					storage: IRLSAutomatic,
					initialState: IRISUninitialized,
					source: source
				});
				registerCollectionLocal(variable, ordinal, localId, false);
				switch initializer {
					case BFAIValues(values):
						appendInstruction(null, IRIOInitializeFixedArray(IRPLocal(localId), values, IRISUninitialized, IRISInitialized), source,
							"fixed-array-initialize");
					case BFAIZero:
						appendInstruction(null, IRIOZeroInitializeFixedArray(IRPLocal(localId), IRISUninitialized, IRISInitialized), source,
							"fixed-array-zero-initialize");
				}
				collectionBindingsByCompilerId.set(variable.id, {
					localId: localId,
					kind: collectionType.kind,
					element: collectionType.element,
					length: length
				});
			case BCKSpan(mutable):
				final borrowSource = requireSpanSource(expression, mutable);
				if (typeKey(borrowSource.element.irType) != typeKey(collectionType.element.irType)) {
					unsupported(expression, ("TCall(" + (mutable ? "span" : "constSpan") + ":element-type-mismatch)"));
				}
				locals.push({
					id: localId,
					type: IRTSpan(collectionType.element.irType, mutable),
					storage: IRLSAutomatic,
					initialState: IRISUninitialized,
					source: source
				});
				registerCollectionLocal(variable, ordinal, localId, true);
				appendInstruction(null, IRIOInitializeSpan(IRPLocal(localId), borrowSource.place, IRISUninitialized, IRISInitialized), source,
					"span-initialize");
				collectionBindingsByCompilerId.set(variable.id, {
					localId: localId,
					kind: collectionType.kind,
					element: collectionType.element,
					length: borrowSource.length
				});
		}
	}

	function registerCollectionLocal(variable:TVar, ordinal:Int, localId:String, span:Bool):Void {
		final request = new CSymbolRequest(CSKLocal, input.declarationPath.split(".").concat([input.fieldName, variable.name]),
			CNSOrdinary(prepared.functionRequest.stableKey()), CSVInternal, null, [], [], ordinal);
		context.symbols.register(request);
		localRequests.set(localId, request);
		if (span) {
			final lengthRequest = new CSymbolRequest(CSKTemporary, input.declarationPath.split(".").concat([input.fieldName, variable.name, "length"]),
				CNSOrdinary(prepared.functionRequest.stableKey()), CSVInternal, null, [], [], ordinal);
			context.symbols.register(lengthRequest);
			spanLengthRequests.set(localId, lengthRequest);
		}
	}

	function requireArrayLiteral(expression:TypedExpr, variableName:String):Array<TypedExpr> {
		return switch expression.expr {
			case TArrayDecl(values): values;
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): requireArrayLiteral(inner, variableName);
			case _: unsupported(expression, 'TVar($variableName:fixed-array-requires-direct-literal)');
		};
	}

	function fixedArrayZeroLengthExpression(expression:TypedExpr):Null<TypedExpr> {
		return switch expression.expr {
			case TCall(callee, arguments) if (isAbstractMethod(callee, "c.CArray", "zero")):
				if (arguments.length != 1) {
					unsupported(expression, ("TCall(c.CArray.zero:argument-count=" + arguments.length + ")"));
				}
				arguments[0];
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): fixedArrayZeroLengthExpression(inner);
			case _: null;
		};
	}

	function requireFixedArrayZeroLength(expression:TypedExpr):Int {
		final length = foldFixedArrayLength(expression, expression, []);
		if (length <= 0) {
			unsupported(expression, 'TCall(c.CArray.zero:length-must-be-positive:$length)');
		}
		return length;
	}

	function foldFixedArrayLength(expression:TypedExpr, anchor:TypedExpr, activeInlineFields:Array<String>):Int {
		return switch expression.expr {
			case TConst(TInt(value)): value;
			case TBinop(OpMult, left, right):
				final leftValue = foldFixedArrayLength(left, anchor, activeInlineFields);
				final rightValue = foldFixedArrayLength(right, anchor, activeInlineFields);
				if (leftValue <= 0 || rightValue <= 0) {
					unsupported(anchor, 'TCall(c.CArray.zero:length-must-be-positive-product:$leftValue*$rightValue)');
				}
				if (leftValue > Std.int(2147483647 / rightValue)) {
					unsupported(anchor, 'TCall(c.CArray.zero:length-product-overflow:$leftValue*$rightValue)');
				}
				leftValue * rightValue;
			case TField(_, FStatic(classReference, fieldReference)):
				final field = fieldReference.get();
				final owner = classReference.get();
				final fieldId = owner.pack.concat([owner.name, field.name]).join(".");
				switch field.kind {
					case FVar(AccInline, _):
						if (activeInlineFields.indexOf(fieldId) != -1) {
							unsupported(anchor, 'TCall(c.CArray.zero:recursive-inline-length:$fieldId)');
						}
						final value = field.expr();
						if (value == null) {
							unsupported(anchor, 'TCall(c.CArray.zero:inline-length-without-value:$fieldId)');
						}
						foldFixedArrayLength(value, anchor, activeInlineFields.concat([fieldId]));
					case _:
						unsupported(anchor, ("TCall(c.CArray.zero:length-must-be-compile-time-product:" + (nodeName(expression)) + ")"));
				}
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): foldFixedArrayLength(inner, anchor, activeInlineFields);
			case TUnop(OpNeg, _, _): unsupported(anchor, 'TCall(c.CArray.zero:length-must-be-positive)');
			case _: unsupported(anchor, ("TCall(c.CArray.zero:length-must-be-compile-time-product:" + (nodeName(expression)) + ")"));
		};
	}

	function requireFixedArrayZeroStorage(element:HxcIRTypeRef, length:Int, expression:TypedExpr):Void {
		switch HxcIRFixedArrayPolicy.zeroStorage(element, length) {
			case IRFASAutomatic(_, _):
			case IRFASInvalidLength(invalidLength):
				unsupported(expression, 'TCall(c.CArray.zero:length-must-be-positive:$invalidLength)');
			case IRFASUnsupportedElement:
				unsupported(expression, ("TCall(c.CArray.zero:element-requires-exact-storage-size:" + (typeKey(element)) + ")"));
			case IRFASSizeOverflow(elementBytes, invalidLength):
				unsupported(expression, 'TCall(c.CArray.zero:storage-size-overflow:$invalidLength*$elementBytes)');
			case IRFASOverBudget(elementBytes, totalBytes, maximumBytes):
				unsupported(expression,
					'TCall(c.CArray.zero:automatic-storage-over-budget:length=$length,element-bytes=$elementBytes,total-bytes=$totalBytes,limit-bytes=$maximumBytes)');
		}
	}

	function requireSpanSource(expression:TypedExpr, mutable:Bool):BodyFixedArrayBorrowSource {
		return switch expression.expr {
			case TCall(callee, [argument]) if (isAbstractMethod(callee, "c.CArray", mutable ? "span" : "constSpan")):
				requireFixedArrayBorrowSource(argument, mutable);
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): requireSpanSource(inner, mutable);
			case _: unsupported(expression, ("TVar(" + (mutable ? "Span" : "ConstSpan") + ":requires-fixed-array-borrow)"));
		};
	}

	function requireFixedArrayBorrowSource(expression:TypedExpr, mutable:Bool):BodyFixedArrayBorrowSource {
		return switch unwrapExpression(expression).expr {
			case TLocal(variable):
				final binding = collectionBindingsByCompilerId.get(variable.id);
				if (binding == null)
					unsupported(expression, ("TCall(" + (mutable ? "span" : "constSpan") + ":source-outside-admitted-fixed-array-place)"));
				switch binding.kind {
					case BCKFixedArray(witnessId):
						final length = binding.length;
						if (length == null)
							unsupported(expression, ("TCall(" + (mutable ? "span" : "constSpan") + ":fixed-array-length-missing)"));
						{
							place: IRPLocal(binding.localId),
							element: binding.element,
							length: length,
							witnessId: witnessId
						};
					case BCKSpan(_): unsupported(expression, ("TCall(" + (mutable ? "span" : "constSpan") + ":span-source-not-fixed-array)"));
				}
			case TField(_, FInstance(_, _, _)):
				final source = lowerPlace(expression);
				final fixed = source.mapping.fixedArrayShape();
				if (fixed == null)
					unsupported(expression, ("TCall(" + (mutable ? "span" : "constSpan") + ":field-source-not-fixed-array)"));
				{
					place: source.place,
					element: fixed.element,
					length: fixed.length,
					witnessId: fixed.witnessId
				};
			case _: unsupported(expression, ("TCall(" + (mutable ? "span" : "constSpan") + ":source=" + (nodeName(expression)) + ")"));
		};
	}

	function requireLocalVariable(expression:TypedExpr, owner:String):TVar {
		return switch expression.expr {
			case TLocal(variable): variable;
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): requireLocalVariable(inner, owner);
			case _: unsupported(expression, ("" + owner + ":source=" + (nodeName(expression))));
		};
	}

	/**
	 * Prove the next compiler-generated branch settles one empty result carrier.
	 *
	 * A branch settles the carrier when every path that can reach the later read
	 * assigns it. A path that returns, throws, breaks, or continues cannot reach
	 * that read and needs no invented default value. HxcIR later validates the
	 * emitted control-flow graph independently, so this recognition does not admit
	 * arbitrary uninitialized source locals.
	 */
	function followingFlowInitializesLocal(expression:TypedExpr, compilerId:Int):Bool {
		return switch expression.expr {
			case TIf(_, whenTrue, whenFalse): whenFalse != null && definitelyAssignsOrTerminatesLocal(whenTrue,
					compilerId) && definitelyAssignsOrTerminatesLocal(whenFalse, compilerId);
			case TSwitch(subject, cases, defaultExpression): switchArmsAssignLocal(subject, cases, defaultExpression, compilerId);
			case TParenthesis(inner) | TMeta(_, inner): followingFlowInitializesLocal(inner, compilerId);
			case _: false;
		};
	}

	/**
	 * Prove that one flow-carrier arm either publishes a value or cannot rejoin.
	 *
	 * A `throw`/`return` edge does not need to initialize the carrier because it
	 * never reaches the later read. This is stricter than merely finding an
	 * assignment somewhere in the arm: nested branches must establish the same
	 * fact for every path that can continue.
	 */
	function definitelyAssignsOrTerminatesLocal(expression:TypedExpr, compilerId:Int):Bool {
		return switch expression.expr {
			case TThrow(_) | TReturn(_): true;
			case TBreak | TContinue:
				// Haxe only types these nodes inside an enclosing loop. The active
				// lowering stack names their real break/continue target, so this arm
				// cannot reach the flow carrier's later read in the current iteration.
				loopControlStack.length > 0;
			case TBinop(OpAssign, left, _): isLocalTarget(left, compilerId);
			case TBlock(expressions): expressions.length > 0 && definitelyAssignsOrTerminatesLocal(expressions[expressions.length - 1], compilerId);
			case TIf(_, whenTrue, whenFalse): whenFalse != null && definitelyAssignsOrTerminatesLocal(whenTrue,
					compilerId) && definitelyAssignsOrTerminatesLocal(whenFalse, compilerId);
			case TSwitch(subject, cases, defaultExpression): switchArmsAssignLocal(subject, cases, defaultExpression, compilerId);
			case TParenthesis(inner) | TMeta(_, inner): definitelyAssignsOrTerminatesLocal(inner, compilerId);
			case _: false;
		};
	}

	function switchArmsAssignLocal(subject:TypedExpr, cases:Array<TypedSwitchArm>, defaultExpression:Null<TypedExpr>, compilerId:Int):Bool {
		if (defaultExpression == null) {
			if (!isExhaustiveEnumAbstractSwitch(subject, cases) && !isExhaustiveEnumValueSwitch(subject, cases)) {
				return false;
			}
		} else if (!definitelyAssignsOrTerminatesLocal(defaultExpression, compilerId)) {
			return false;
		}
		for (item in cases) {
			if (!definitelyAssignsOrTerminatesLocal(item.expr, compilerId)) {
				return false;
			}
		}
		return true;
	}

	/** Rebuild Haxe enum exhaustiveness from the prepared case table. */
	function isExhaustiveEnumValueSwitch(subject:TypedExpr, cases:Array<TypedSwitchArm>):Bool {
		final enumSubject = enumIndexSubject(subject);
		if (enumSubject == null)
			return false;
		final mapping = bodyValueType(enumSubject.t, enumSubject.pos, "TSwitch(flow-carrier-enum-subject)");
		final value = mapping.enumValue();
		return value != null && enumSwitchCoveredCaseCount(cases, value) == value.cases.length;
	}

	/**
	 * Prove that a default-free value switch covers a closed enum abstract.
	 *
	 * An enum abstract keeps the runtime representation of its underlying value,
	 * but Haxe still treats its declared `var` values as a finite set during
	 * exhaustiveness checking. The typed switch no longer carries that proof
	 * explicitly, so this compiler boundary rebuilds it from the abstract's
	 * `@:enum` fields. This is deliberately narrower than asking whether all
	 * visible literals happen to be present: ordinary integers and Strings are
	 * open-ended and must retain a real default or fall-through path.
	 */
	function isExhaustiveEnumAbstractSwitch(subject:TypedExpr, cases:Array<TypedSwitchArm>):Bool {
		final expected = enumAbstractConstantKeys(subject.t);
		if (expected == null || expected.length == 0) {
			return false;
		}
		final covered:Map<String, Bool> = [];
		for (item in cases) {
			for (value in item.values) {
				final key = typedSwitchConstantKey(value);
				if (key == null) {
					return false;
				}
				covered.set(key, true);
			}
		}
		for (key in expected) {
			if (!covered.exists(key)) {
				return false;
			}
		}
		return true;
	}

	/** Return the distinct runtime constants declared by one enum abstract. */
	function enumAbstractConstantKeys(type:Type):Null<Array<String>> {
		return switch applyCurrentSpecialization(type) {
			case TMono(reference):
				final resolved = reference.get();
				resolved == null ? null : enumAbstractConstantKeys(resolved);
			case TLazy(resolve): enumAbstractConstantKeys(resolve());
			case TType(reference, parameters):
				final definition = reference.get();
				enumAbstractConstantKeys(TypeTools.applyTypeParameters(definition.type, definition.params, parameters));
			case TAbstract(reference, _) if (reference.get().meta.has(":enum")):
				final implementation = reference.get().impl;
				if (implementation == null) {
					null;
				} else {
					final result:Array<String> = [];
					final seen:Map<String, Bool> = [];
					for (field in implementation.get().statics.get()) {
						if (!field.meta.has(":enum")) {
							continue;
						}
						final expression = field.expr();
						if (expression == null) {
							return null;
						}
						final key = typedSwitchConstantKey(expression);
						if (key == null) {
							return null;
						}
						if (!seen.exists(key)) {
							seen.set(key, true);
							result.push(key);
						}
					}
					result;
				}
			case _: null;
		};
	}

	/** Read the closed constant forms admitted for enum-abstract exhaustiveness. */
	static function typedSwitchConstantKey(expression:TypedExpr, depth:Int = 0):Null<String> {
		if (depth > 8) {
			return null;
		}
		return switch expression.expr {
			case TConst(TInt(value)): 'int:$value';
			case TConst(TBool(value)): ("bool:" + (value ? "true" : "false"));
			case TConst(TString(value)): 'string:$value';
			case TConst(TNull): "null";
			case TUnop(OpNeg, _, inner): final value = constantInt(inner); value == null || value == -2147483648 ? null : ("int:" + (-value));
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): typedSwitchConstantKey(inner, depth + 1);
			case TField(_, FStatic(_, field)):
				final value = field.get().expr();
				value == null ? null : typedSwitchConstantKey(value, depth + 1);
			case _: null;
		};
	}

	function isLocalTarget(expression:TypedExpr, compilerId:Int):Bool {
		return switch expression.expr {
			case TLocal(variable): variable.id == compilerId;
			case TParenthesis(inner) | TMeta(_, inner): isLocalTarget(inner, compilerId);
			case _: false;
		};
	}

	/**
		Return one reference-counted runtime object and give the caller its reference.

		Every call hands its caller one reference to release. A fresh value already
		has one. A returned local gives up its own: its cleanup is skipped on this
		path. Any other value still belongs to someone else, so it is retained first.
		Without this step the cleanup would release the object before the caller
		sees it.
	**/
	function returnSharedReference(expression:TypedExpr, lowered:LoweredValue, feature:String, description:String, freshValueIds:Map<String, Bool>,
			localCleanupIds:Map<Int, String>):Void {
		final source = sourceSpan(expression.pos);
		var transferredCleanupId:Null<String> = null;
		var returnedValueId = lowered.id;
		if (!freshValueIds.remove(lowered.id)) {
			final returnedLocal = directLocalCompilerId(expression);
			if (returnedLocal != null)
				transferredCleanupId = localCleanupIds.get(returnedLocal);
			if (transferredCleanupId == null) {
				final ownerLocalId = createFlowLocal(prepared.returnMapping, lowered.id, source, 'returned-$feature-owner');
				appendInstruction(null, IRIORetain(IRPLocal(ownerLocalId), IRIRuntime(feature)), source, 'retain-$feature-return');
				runtimeRequirements.push(new CBodyRuntimeRequirement(feature, "retain", '$description borrowed return', source, expression.pos));
				returnedValueId = loadPlace({place: IRPLocal(ownerLocalId), mapping: prepared.returnMapping, mutable: false}, expression.pos,
					'returned-$feature-owned-load').id;
			}
		}
		terminateReturn(returnedValueId, source, transferredCleanupId);
	}

	function lowerReturn(value:Null<TypedExpr>, position:Position):Void {
		final source = sourceSpan(position);
		if (value == null) {
			terminateReturn(null, source);
			return;
		}
		if (isTerminalThrowExpression(value)) {
			lowerValueOrThrow(value, prepared.returnMapping, "TReturn(value)");
			return;
		}
		if (prepared.borrowedSpanReturn != null) {
			final sourceBorrow = requireSpanSource(value, false);
			switch sourceBorrow.place {
				case IRPField(IRPDereference("parameter.self"), _):
				case _:
					unsupported(value, "TReturn(receiver-borrowed-span:requires-immediate-self-field)");
			}
			if (typeKey(sourceBorrow.element.irType) != typeKey(switch prepared.returnMapping.irType {
				case IRTSpan(element, false): element;
				case _: unsupported(value, "TReturn(receiver-borrowed-span:return-type-lost)");
			}))
				unsupported(value, "TReturn(receiver-borrowed-span:element-type-mismatch)");
			final result:HxcIRResult = {
				id: nextValueId(),
				type: prepared.returnMapping.irType
			};
			appendInstruction(result, IRIOBorrowSpan(sourceBorrow.place), source, "receiver-borrowed-span");
			terminateReturn(result.id, source);
			return;
		}
		if (referencesStackConstructedValue(value))
			unsupported(value, "TNew(stack-reference-escape:return)");
		if (prepared.returnMapping.irType == IRTVoid) {
			switch value.expr {
				case TCall(_, _):
					lowerIgnoredCall(value);
				case _:
					unsupported(value, "TReturn(value-for-Void)");
			}
			terminateReturn(null, source);
			return;
		}
		final returnedArray = prepared.returnMapping.arrayValue();
		final lowered = coerce(lowerValue(value, prepared.returnMapping), prepared.returnMapping, value.pos, "TReturn(value)");
		final arrayElementOwner = borrowedManagedArrayElementOwners.get(lowered.id);
		if (arrayElementOwner != null) {
			/*
				The checked Array read already created an owned element copy in a
				stable local. Returning its borrowed load copies the value bits to
				the caller; excluding the local's destructor transfers that one
				logical owner instead of retaining/copying it again.

				This path exists only for element types with an exact typed cleanup
				plan. Trivial elements never enter the owner map, while unsupported
				managed representations fail when Array specialization is prepared.
			 */
			borrowedManagedArrayElementOwners.remove(lowered.id);
			terminateReturn(lowered.id, source, arrayElementOwner.cleanupId);
			return;
		}
		if (returnedArray != null && !returnedArray.managedByCollector) {
			if (isNullConstantExpression(value)) {
				// NULL owns no container, so it crosses the return boundary without a
				// retain/release pair. This keeps the generated C as direct as the
				// source while the runtime remains null-safe for dynamic paths.
				terminateReturn(lowered.id, source);
				return;
			}
			var transferredCleanupId:Null<String> = null;
			var returnedValueId = lowered.id;
			if (!freshManagedArrayValueIds.remove(lowered.id)) {
				final returnedLocal = directLocalCompilerId(value);
				if (returnedLocal != null)
					transferredCleanupId = arrayCleanupActionIdsByCompilerId.get(returnedLocal);
				if (transferredCleanupId == null) {
					final ownerLocalId = createFlowLocal(prepared.returnMapping, lowered.id, source, "returned-array-owner");
					appendInstruction(null, IRIORetain(IRPLocal(ownerLocalId), IRIRuntime("array")), source, "retain-array-return");
					runtimeRequirements.push(new CBodyRuntimeRequirement("array", "retain", "ordinary Haxe Array borrowed return", source, value.pos));
					returnedValueId = loadPlace({place: IRPLocal(ownerLocalId), mapping: prepared.returnMapping, mutable: false}, value.pos,
						"returned-array-owned-load").id;
				}
			}
			terminateReturn(returnedValueId, source, transferredCleanupId);
			return;
		}
		if (prepared.returnMapping.stringMapValue() != null) {
			returnSharedReference(value, lowered, "string-map", "ordinary Haxe StringMap", freshManagedStringMapValueIds,
				stringMapCleanupActionIdsByCompilerId);
			return;
		}
		if (prepared.returnMapping.intMapValue() != null) {
			returnSharedReference(value, lowered, "int-map", "ordinary Haxe IntMap", freshManagedIntMapValueIds, intMapCleanupActionIdsByCompilerId);
			return;
		}
		if (prepared.returnMapping.iteratorValue() != null) {
			returnSharedReference(value, lowered, "iterator", "standard Haxe Iterator", freshManagedIteratorValueIds, iteratorCleanupActionIdsByCompilerId);
			return;
		}
		if (prepared.returnMapping.bytesValue() != null) {
			var transferredCleanupId:Null<String> = null;
			if (!freshManagedBytesValueIds.remove(lowered.id)) {
				final returnedLocal = directLocalCompilerId(value);
				if (returnedLocal == null)
					unsupported(value, "TReturn(managed-Bytes-borrowed-return-needs-retain)");
				transferredCleanupId = bytesCleanupActionIdsByCompilerId.get(returnedLocal);
				if (transferredCleanupId == null)
					unsupported(value, "TReturn(managed-Bytes-borrowed-return-needs-retain)");
			}
			terminateReturn(lowered.id, source, transferredCleanupId);
			return;
		}
		if (prepared.returnMapping.irType == IRTManagedString) {
			var transferredCleanupId:Null<String> = null;
			var returnedValueId = lowered.id;
			if (!freshManagedStringValueIds.remove(lowered.id)) {
				final returnedLocal = directLocalCompilerId(value);
				if (returnedLocal != null)
					transferredCleanupId = stringCleanupActionIdsByCompilerId.get(returnedLocal);
				if (transferredCleanupId == null) {
					final ownerLocalId = createFlowLocal(prepared.returnMapping, lowered.id, source, "returned-string-owner");
					appendInstruction(null, IRIORetain(IRPLocal(ownerLocalId), IRIRuntime("string")), source, "retain-string-return");
					runtimeRequirements.push(new CBodyRuntimeRequirement("string", "retain", "ordinary Haxe String borrowed return", source, value.pos));
					returnedValueId = loadPlace({place: IRPLocal(ownerLocalId), mapping: prepared.returnMapping, mutable: false}, value.pos,
						"returned-string-owned-load").id;
				}
			}
			terminateReturn(returnedValueId, source, transferredCleanupId);
			return;
		}
		final returnedEnum = prepared.returnMapping.enumValue();
		if (returnedEnum != null && returnedEnum.managedLifetime) {
			var transferredCleanupId:Null<String> = null;
			var returnedValueId = lowered.id;
			if (!freshManagedEnumValueIds.remove(lowered.id)) {
				final returnedLocal = directLocalCompilerId(value);
				if (returnedLocal != null)
					transferredCleanupId = enumCleanupActionIdsByCompilerId.get(returnedLocal);
				if (transferredCleanupId == null) {
					final retainId = returnedEnum.retainImplementationId();
					if (retainId == null)
						throw new CBodyEmissionError(("managed enum `" + returnedEnum.instanceId + "` lost its retain plan"));
					final ownerLocalId = createFlowLocal(prepared.returnMapping, lowered.id, source, "returned-enum-owner");
					appendInstruction(null, IRIORetain(IRPLocal(ownerLocalId), IRIProgramLocal(retainId)), source, "retain-enum-return");
					returnedValueId = loadPlace({place: IRPLocal(ownerLocalId), mapping: prepared.returnMapping, mutable: false}, value.pos,
						"returned-enum-owned-load").id;
				}
			}
			terminateReturn(returnedValueId, source, transferredCleanupId);
			return;
		}
		final returnedAggregate = prepared.returnMapping.aggregateValue();
		if (returnedAggregate != null && returnedAggregate.managedLifetime) {
			var transferredCleanupId:Null<String> = null;
			var returnedValueId = lowered.id;
			if (!freshManagedAggregateValueIds.remove(lowered.id)) {
				final returnedLocal = directLocalCompilerId(value);
				if (returnedLocal != null)
					transferredCleanupId = aggregateCleanupActionIdsByCompilerId.get(returnedLocal);
				if (transferredCleanupId == null) {
					final retainId = returnedAggregate.retainImplementationId();
					if (retainId == null)
						throw new CBodyEmissionError(("managed aggregate `" + returnedAggregate.instanceId + "` lost its retain plan"));
					final ownerLocalId = createFlowLocal(prepared.returnMapping, lowered.id, source, "returned-record-owner");
					appendInstruction(null, IRIORetain(IRPLocal(ownerLocalId), IRIProgramLocal(retainId)), source, "retain-record-return");
					returnedValueId = loadPlace({place: IRPLocal(ownerLocalId), mapping: prepared.returnMapping, mutable: false}, value.pos,
						"returned-record-owned-load").id;
				}
			}
			terminateReturn(returnedValueId, source, transferredCleanupId);
			return;
		}
		final returnedOptional = prepared.returnMapping.optionalValue();
		if (returnedOptional != null && returnedOptional.managedLifetime) {
			var transferredCleanupId:Null<String> = null;
			var returnedValueId = lowered.id;
			if (!freshManagedOptionalValueIds.remove(lowered.id)) {
				final returnedLocal = directLocalCompilerId(value);
				if (returnedLocal != null)
					transferredCleanupId = optionalCleanupActionIdsByCompilerId.get(returnedLocal);
				if (transferredCleanupId == null) {
					final retainId = returnedOptional.retainImplementationId();
					if (retainId == null)
						throw new CBodyEmissionError(("managed optional `" + returnedOptional.planId + "` lost its retain plan"));
					final ownerLocalId = createFlowLocal(prepared.returnMapping, lowered.id, source, "returned-optional-owner");
					appendInstruction(null, IRIORetain(IRPLocal(ownerLocalId), IRIProgramLocal(retainId)), source, "retain-optional-return");
					returnedValueId = loadPlace({place: IRPLocal(ownerLocalId), mapping: prepared.returnMapping, mutable: false}, value.pos,
						"returned-optional-owned-load").id;
				}
			}
			terminateReturn(returnedValueId, source, transferredCleanupId);
			return;
		}
		rejectOwnedClassBorrow(lowered, value.pos, "TReturn(owned-class-borrow-escape)");
		terminateReturn(lowered.id, source);
	}

	/** Find a named local whose existing owner can move across a return boundary. */
	static function directLocalCompilerId(expression:TypedExpr):Null<Int> {
		return switch expression.expr {
			case TLocal(variable): variable.id;
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): directLocalCompilerId(inner);
			case _: null;
		};
	}

	/** Recognize a local on the left side. It has no operand that must be kept. */
	static function isLocalPlace(expression:TypedExpr):Bool
		return switch unwrapExpression(expression).expr {
			case TLocal(_): true;
			case _: false;
		};

	function lowerValue(expression:TypedExpr, ?expectedMapping:CBodyValueType):LoweredValue {
		if (collectProfileWork)
			profileValueLoweringCalls++;
		if (expectedMapping != null) {
			final targetDynamic = expectedMapping.kind == CBVKDynamic;
			final sourceDynamic = isDynamicSourceType(expression.t);
			final operandFreeDynamicBox = switch unwrapExpression(expression).expr {
				case TConst(TNull) | TTypeExpr(_): true;
				case _: false;
			};
			if (targetDynamic && (!sourceDynamic || operandFreeDynamicBox))
				return lowerDynamicBox(expression);
			if (!targetDynamic && sourceDynamic && !(isStringCarrier(expectedMapping.irType) && isConcreteStringSelection(expression)))
				return lowerDynamicUnbox(expression, expectedMapping);
		}
		// A call or an operator keeps earlier operands while it lowers later ones. A
		// wrapper, a block, an `if` or a `switch` only passes its result on, so an
		// assignment inside one is as safe as the place where the wrapper stands.
		final keepsOperands = switch expression.expr {
			case TParenthesis(_) | TMeta(_, _) | TCast(_, _) | TBlock(_) | TIf(_, _, _) | TSwitch(_, _, _): 0;
			case _: 1;
		};
		final enclosingRunsCode = openOperandsRunCode;
		if (keepsOperands == 1 && (openOperandDepth == 0 || enclosingRunsCode && CBodyFieldReplacement.returnsOwnValue(expression)))
			openOperandsRunCode = CBodyFieldReplacement.runsOtherCode(expression);
		openOperandDepth += keepsOperands;
		final result = switch expression.expr {
			case TConst(constant): lowerConstant(expression, constant, expectedMapping);
			case TLocal(variable): keepReplaceableLocal(lowerLocal(expression, variable), expression.pos, variable);
			case TArray(collection, index):
				if (CBodyArrayRecognition.isCoreArrayType(collection.t)) {
					final collectionType = bodyValueType(collection.t, collection.pos, "TArray(collection-type)");
					lowerManagedArrayGet(expression, collection, index, collectionType);
				} else {
					loadPlace(lowerPlace(expression), expression.pos, "collection-index-load");
				}
			case TArrayDecl(elements): lowerManagedArrayLiteral(expression, elements, expectedMapping);
			case TObjectDecl(fields): lowerAggregateLiteral(expression, fields, expectedMapping);
			case TFunction(_): lowerFunctionLiteralReference(expression, expectedMapping);
			case TField(_, FEnum(enumReference, enumField)) if (isFunctionType(expression.t)):
				lowerEnumConstructorFunctionReference(expression, enumReference, enumField, expectedMapping);
			case TField(_, FEnum(enumReference, enumField)):
				final imported = aggregateRegistry.importEnumConstant(enumReference, enumField, expression.pos, input.sourcePath);
				imported == null ? lowerEnumConstructor(expression, enumReference, enumField, [],
					expectedMapping) : lowerImportConstant(expression, imported, expectedMapping);
			case TField(receiver, FDynamic(name)): lowerDynamicFieldGet(expression, receiver, name);
			case TField(receiver, FAnon(fieldReference)): lowerAggregateField(expression, receiver, fieldReference.get().name);
			case TField(receiver, FInstance(owner, _, fieldReference)) if (CBodyArrayRecognition.isCoreArray(owner)
				&& fieldReference.get().name == "length"):
				lowerManagedArrayLength(expression, receiver);
			case TField(receiver, FInstance(owner, _, fieldReference)) if (CBodyBytesRecognition.isCoreBytes(owner)
				&& fieldReference.get().name == "length"):
				lowerManagedBytesLength(expression, receiver);
			case TField(receiver, FInstance(_, _, fieldReference))
				if (fieldReference.get().name == "length"
					&& isStringCarrier(bodyValueType(receiver.t, receiver.pos, "TField(String.length:receiver-type)").irType)):
				lowerStringLength(expression, receiver);
			case TField(receiver, FInstance(_, _, fieldReference)):
				final receiverType = bodyValueType(receiver.t, receiver.pos, ("TField(" + (fieldReference.get().name) + ":receiver-type)"));
				receiverType.importedStructValue() == null ? lowerClassField(expression, receiver,
					fieldReference.get().name) : lowerImportedField(expression, receiver, fieldReference.get().name, receiverType);
			case TField(_, FStatic(classReference, fieldReference)) if (isFunctionType(expression.t)):
				lowerStaticFunctionReference(expression, classReference, fieldReference, expectedMapping);
			case TField(_, FStatic(classReference, fieldReference)):
				final imported = aggregateRegistry.importStaticConstant(classReference, fieldReference, expression.pos, input.sourcePath);
				imported == null ? lowerStaticField(expression, classReference, fieldReference) : lowerImportConstant(expression, imported, expectedMapping);
			case TParenthesis(inner): lowerValue(inner, expectedMapping);
			case TMeta(_, inner): lowerValue(inner, expectedMapping);
			case TBlock(expressions): lowerValueBlock(expression, expressions, expectedMapping);
			case TCast(inner, _)
				if (CBodyIntMapRecognition.isIMapType(expression.t)
					|| CBodyStringMapRecognition.isIMapType(expression.t)
					|| CBodyTypedMapRecognition.isIMapType(expression.t)):
				final innerMapping = bodyValueType(inner.t, inner.pos, "TCast(Map-interface-view:inner-type)");
				if (innerMapping.intMapValue() == null && innerMapping.stringMapValue() == null && innerMapping.typedMapValue() == null)
					unsupported(expression, "TCast(Map-interface-view:inner-not-admitted-map)");
				lowerValue(inner, expectedMapping == null ? innerMapping : expectedMapping);
			case TCast(inner, _):
				final typedTarget = bodyValueType(expression.t, expression.pos, "TCast(target-type)");
				// Haxe can insert an intermediate `Null<Int>` cast while typing a
				// literal for a declared `Null<UInt>` field. Keep the enclosing
				// optional expectation through that wrapper so the constant selects
				// UInt before it is injected. A non-constant incompatible optional
				// still reaches `coerce` and fails closed.
				final target = expectedMapping != null
					&& typedTarget.optionalValue() != null
					&& expectedMapping.optionalValue() != null ? expectedMapping : typedTarget;
				switch target.kind {
					case CBVKPrimitive(primitive):
						switch tryLowerUIntIntrinsic(expression, inner, primitive) {
							case UIIntrinsicLowered(value): value;
							case UIIntrinsicNotMatched: coerce(lowerValue(inner), target, expression.pos, "TCast");
						}
					case CBVKFixedArray(_, _, _):
						unsupported(expression, "TCast(fixed-array)");
					case CBVKOwnedClass(_):
						unsupported(expression, "TCast(owned-class-field)");
					case CBVKInterface(_):
						// A checked Haxe cast whose source class already proves the target
						// interface cannot fail at runtime. Reuse the same typed interface
						// construction as an implicit assignment; genuinely dynamic casts
						// still reach `coerce`'s fail-closed runtime-proof diagnostic.
						coerce(lowerValue(inner), target, expression.pos, "TCast(interface)");
					case CBVKAtomic(_):
						unsupported(expression, "TCast(c.Atomic:non-copyable-storage)");
					case CBVKDynamic | CBVKStaticString(_) | CBVKManagedString(_) | CBVKSpan(_, _) | CBVKCString | CBVKCStringRef | CBVKImport(_) |
						CBVKAggregate(_) | CBVKEnum(_) | CBVKClass(_, _) | CBVKArray(_) | CBVKIterator(_) | CBVKIntMap(_) | CBVKStringMap(_) |
						CBVKTypedMap(_) | CBVKBytes(_) | CBVKOptional(_) | CBVKFunction(_, _) | CBVKClosureCapturePointer(_) | CBVKNativeRef(_) |
						CBVKCStringBufferRef | CBVKClosureContext | CBVKStackClosure(_, _, _):
						coerce(lowerValue(inner, target), target, expression.pos, "TCast(record-alias)");
				}
			case TCall(callee, arguments) if (enumConstructor(callee) != null):
				final constructor = enumConstructor(callee);
				if (constructor == null)
					return unsupported(expression, "TCall(enum-constructor-lost)");
				lowerEnumConstructor(expression, constructor.reference, constructor.field, arguments, expectedMapping);
			case TCall(_, _):
				final result = lowerCall(expression, true);
				if (result == null) {
					unsupported(expression, "TCall(Void-used-as-value)");
				}
				result;
			case TBinop(OpAssign, left, right): lowerAssignment(expression, left, right, false);
			case TBinop(OpAssignOp(operation), left, right): lowerCompoundAssignment(expression, operation, left, right);
			case TBinop(OpBoolAnd, left, right): lowerLazyBoolean(expression, left, right, false);
			case TBinop(OpBoolOr, left, right): lowerLazyBoolean(expression, left, right, true);
			case TBinop(operation, left, right): lowerBinary(expression, operation, left, right);
			case TUnop(OpIncrement, postFix, target): lowerUpdate(expression, target, postFix, true);
			case TUnop(OpDecrement, postFix, target): lowerUpdate(expression, target, postFix, false);
			case TUnop(operation, _, operand): lowerUnary(expression, operation, operand);
			case TIf(condition, whenTrue, whenFalse): lowerConditional(expression, condition, whenTrue, whenFalse, expectedMapping);
			case TSwitch(subject, cases, defaultExpression):
				lowerValueSwitch(expression, subject, cases, defaultExpression, expectedMapping);
			case TEnumParameter(receiver, enumField, payloadIndex):
				lowerEnumParameter(expression, receiver, enumField, payloadIndex);
			case TNew(classReference, _, arguments) if (CBodyIntMapRecognition.isIntMap(classReference)):
				lowerIntMapConstruction(expression, arguments, expectedMapping);
			case TNew(classReference, _, arguments) if (CBodyStringMapRecognition.isStringMap(classReference)):
				lowerStringMapConstruction(expression, arguments, expectedMapping);
			case TNew(classReference, _, arguments) if (CBodyTypedMapRecognition.family(classReference) != null):
				lowerTypedMapConstruction(expression, arguments, expectedMapping);
			case TNew(classReference, _, arguments) if (CBodyArrayRecognition.isCoreArray(classReference)):
				if (arguments.length != 0)
					unsupported(expression, ("TNew(Array:argument-count=" + arguments.length + ")"));
				// `new Array<T>()` and `([] : Array<T>)` create the same empty,
				// mutable container. Reusing the literal path preserves the resolved
				// element specialization, allocation failure, and fresh-owner cleanup.
				lowerManagedArrayLiteral(expression, [], expectedMapping);
			case TNew(classReference, _, arguments) if (CBodyIteratorRecognition.arrayKind(classReference) != null):
				lowerArrayIteratorConstruction(expression, classReference, arguments, expectedMapping);
			case TNew(classReference, _, arguments) if (CBodyIteratorRecognition.isMapKeyValue(classReference)):
				lowerMapKeyValueIteratorConstruction(expression, arguments, expectedMapping);
			case TNew(_, _, _):
				final construction = newExpression(expression);
				if (construction == null)
					unsupported(expression, "TNew(managed-construction-shape-lost)");
				lowerManagedConstructedValue(expression, construction, expectedMapping);
			case _: unsupported(expression, nodeName(expression));
		};
		openOperandDepth -= keepsOperands;
		openOperandsRunCode = enclosingRunsCode;
		return result;
	}

	/** Box one exact typed expression without widening any ordinary typed path. */
	function lowerDynamicBox(expression:TypedExpr):LoweredValue {
		final source = sourceSpan(expression.pos);
		final dynamicMapping = CBodyValueType.dynamicValue();
		final special:Null<LoweredValue> = switch unwrapExpression(expression).expr {
			case TConst(TNull):
				final adapter = dynamicRegistry.requireNull(source);
				final operation = dynamicRegistry.requireBox(adapter, source);
				final result:HxcIRResult = {id: nextValueId(), type: IRTDynamic};
				appendInstruction(result, IRIODynamic(IRDBoxNull(operation.id)), source, "dynamic-box-null");
				registerValueTemporary(result.id, "dynamic-box-null-result");
				registerDynamicRequirement("box-null", expression);
				{
					id: result.id,
					type: result.type,
					mapping: dynamicMapping,
					dynamicTypeId: adapter.id
				};
			case TTypeExpr(moduleType):
				final adapter = dynamicRegistry.requireTypeValue(dynamicTypeValueKey(moduleType), source);
				final operation = dynamicRegistry.requireBox(adapter, source);
				final result:HxcIRResult = {id: nextValueId(), type: IRTDynamic};
				appendInstruction(result, IRIODynamic(IRDBoxTypeToken(operation.id)), source, "dynamic-box-type-token");
				registerValueTemporary(result.id, "dynamic-box-type-token-result");
				registerDynamicRequirement("box-type-token", expression);
				{
					id: result.id,
					type: result.type,
					mapping: dynamicMapping,
					dynamicTypeId: adapter.id
				};
			case _: null;
		};
		if (special != null)
			return special;
		final value = lowerValue(expression);
		final adapter = dynamicRegistry.requireType(value.mapping, source);
		if (adapter == null)
			return unsupported(expression, ("Dynamic(box-unsupported-exact-type:" + value.mapping.cSpelling + ")"));
		return boxExactValue(expression, value, adapter);
	}

	/**
		Box one already evaluated value through its exact adapter.

		Boxing can allocate a wrapper, and that can start a collection. The typed
		value is an HxcIR value of its own, so it is registered with the collector,
		or has an owner that releases it, before the wrapper exists.
	**/
	function boxExactValue(expression:TypedExpr, unboxed:LoweredValue, adapter:CPreparedBodyDynamicType):LoweredValue {
		final source = sourceSpan(expression.pos);
		var value = unboxed;
		if (adapter.storage == IRDSManagedReference)
			rejectOwnedClassBorrow(value, expression.pos, "Dynamic(box-stack-class-reference)");
		value = stabilizeFreshManagedString(value, expression.pos, "dynamic-box-source");
		value = stabilizeFreshManagedArray(value, expression.pos, "dynamic-box-source");
		value = stabilizeFreshManagedAggregate(value, expression.pos, "dynamic-box-source");
		final operation = dynamicRegistry.requireBox(adapter, source);
		final result:HxcIRResult = {id: nextValueId(), type: IRTDynamic};
		appendInstruction(result, IRIODynamic(IRDBox(value.id, operation.id)), source, "dynamic-box");
		registerValueTemporary(result.id, "dynamic-box-result");
		registerDynamicRequirement("box", expression, adapter.storage == IRDSManagedWrapper);
		return {
			id: result.id,
			type: result.type,
			mapping: CBodyValueType.dynamicValue(),
			dynamicTypeId: adapter.id
		};
	}

	/** Checked Dynamic-to-typed conversion with one exact result adapter. */
	function lowerDynamicUnbox(expression:TypedExpr, target:CBodyValueType):LoweredValue {
		final dynamicValue = lowerValue(expression);
		final adapter = dynamicRegistry.requireType(target, sourceSpan(expression.pos));
		if (adapter == null)
			return unsupported(expression, ("Dynamic(unbox-unsupported-exact-type:" + target.cSpelling + ")"));
		final operation = dynamicRegistry.requireUnbox(adapter, sourceSpan(expression.pos));
		final result:HxcIRResult = {id: nextValueId(), type: target.irType};
		appendInstruction(result, IRIODynamic(IRDUnbox(dynamicValue.id, operation.id, dynamicFailure())), sourceSpan(expression.pos), "dynamic-unbox");
		registerValueTemporary(result.id, "dynamic-unbox-result");
		registerDynamicRequirement("unbox", expression);
		return {id: result.id, type: result.type, mapping: target};
	}

	/** Read one statically named field through the receiver's exact adapter. */
	function lowerDynamicFieldGet(expression:TypedExpr, receiver:TypedExpr, name:String):LoweredValue {
		final receiverValue = requireExactDynamicValue(receiver, 'field `$name` receiver');
		final owner = requireDynamicMemberOwner(receiverValue, receiver, 'field `$name` receiver', DMField(name));
		if (owner.mapping == null)
			return unsupported(receiver, 'Dynamic(field `$name` owner-has-no-object-layout)');
		final field = dynamicField(owner.mapping, name);
		if (field == null)
			return unsupported(expression, 'Dynamic(field `$name` is-not-statically-known)');
		final valueAdapter = dynamicRegistry.requireType(field.mapping, sourceSpan(expression.pos));
		if (valueAdapter == null)
			return unsupported(expression, ("Dynamic(field `" + name + "` has-unsupported-type:" + field.mapping.cSpelling + ")"));
		final member = dynamicRegistry.requireField(owner, name, valueAdapter, field.mutable, sourceSpan(expression.pos));
		final operation = dynamicRegistry.requireGet(member, sourceSpan(expression.pos));
		final result:HxcIRResult = {id: nextValueId(), type: IRTDynamic};
		appendInstruction(result, IRIODynamic(IRDGet(receiverValue.id, operation.id, dynamicFailure())), sourceSpan(expression.pos), "dynamic-field-get");
		registerValueTemporary(result.id, "dynamic-field-get-result");
		registerDynamicRequirement("get", expression, valueAdapter.storage == IRDSManagedWrapper);
		return {
			id: result.id,
			type: result.type,
			mapping: CBodyValueType.dynamicValue(),
			dynamicTypeId: valueAdapter.id
		};
	}

	/** Write one statically named mutable field and return the assigned Dynamic value. */
	function lowerDynamicFieldSet(expression:TypedExpr, receiver:TypedExpr, name:String, assigned:TypedExpr):LoweredValue {
		final receiverValue = requireExactDynamicValue(receiver, 'field `$name` receiver');
		final owner = requireDynamicMemberOwner(receiverValue, receiver, 'field `$name` receiver', DMField(name));
		if (owner.mapping == null)
			return unsupported(receiver, 'Dynamic(field `$name` owner-has-no-object-layout)');
		final field = dynamicField(owner.mapping, name);
		if (field == null || !field.mutable)
			return unsupported(expression, 'Dynamic(field `$name` is-not-a-statically-known-mutable-field)');
		final fieldAdapter = dynamicRegistry.requireType(field.mapping, sourceSpan(expression.pos));
		if (fieldAdapter == null)
			return unsupported(expression, ("Dynamic(field `" + name + "` has-unsupported-type:" + field.mapping.cSpelling + ")"));
		final value = lowerDynamicSlotOperand(assigned, fieldAdapter, 'field `$name` assignment');
		final actual = requireDynamicAdapter(value, assigned.pos, 'field `$name` assignment');
		if (!fitsDynamicSlot(assigned, actual, fieldAdapter))
			return unsupported(assigned, ("Dynamic(field `" + name + "` assignment-type-mismatch:" + actual.id + "->" + fieldAdapter.id + ")"));
		final member = dynamicRegistry.requireField(owner, name, fieldAdapter, true, sourceSpan(expression.pos));
		final operation = dynamicRegistry.requireSet(member, sourceSpan(expression.pos));
		final result:HxcIRResult = {id: nextValueId(), type: IRTDynamic};
		appendInstruction(result, IRIODynamic(IRDSet(receiverValue.id, value.id, operation.id, dynamicFailure())), sourceSpan(expression.pos),
			"dynamic-field-set");
		registerValueTemporary(result.id, "dynamic-field-set-result");
		registerDynamicRequirement("set", expression);
		return {
			id: result.id,
			type: result.type,
			mapping: CBodyValueType.dynamicValue(),
			dynamicTypeId: fieldAdapter.id
		};
	}

	/**
		Lower an operand for a slot whose type is known, such as a field.

		The `null` literal has no type of its own. Stored as plain Dynamic null, it
		would not match a String, Array or object slot. It therefore becomes a null
		of the slot's type, like the result of a function that returns `Null<T>`.
	**/
	function lowerDynamicSlotOperand(expression:TypedExpr, slot:CPreparedBodyDynamicType, role:String):LoweredValue {
		final mapping = slot.mapping;
		if (mapping == null || !isNullForDynamicSlot(expression, slot))
			return lowerDynamicOperand(expression, role);
		// Haxe types this literal as Dynamic, so build the typed null directly.
		final typed = lowerConstant(expression, TNull, mapping);
		return boxExactValue(expression, typed, slot);
	}

	/** Convert one typed or already-Dynamic operand to an exact Dynamic value. */
	function lowerDynamicOperand(expression:TypedExpr, role:String):LoweredValue {
		return switch unwrapExpression(expression).expr {
			case TConst(TNull) | TTypeExpr(_): lowerDynamicBox(expression);
			case _ if (isDynamicSourceType(expression.t)):
				final value = lowerValue(expression);
				requireDynamicAdapter(value, expression.pos, role);
				value;
			case _: lowerDynamicBox(expression);
		};
	}

	/** Resolve exact metadata carried beside one HxcIR Dynamic value. */
	function requireDynamicAdapter(value:LoweredValue, position:Position, role:String):CPreparedBodyDynamicType {
		final id = value.dynamicTypeId;
		if (id == null)
			return unsupportedAt(position, 'Dynamic($role has-unresolved-polymorphic-identity)');
		final adapter = dynamicRegistry.typeById(id);
		return adapter == null ? unsupportedAt(position, 'Dynamic($role lost-adapter `$id`)') : adapter;
	}

	function requireExactDynamicValue(expression:TypedExpr, role:String):LoweredValue {
		final value = lowerValue(expression);
		if (value.mapping.kind != CBVKDynamic)
			return unsupported(expression, 'Dynamic($role is-not-Dynamic)');
		requireDynamicAdapter(value, expression.pos, role);
		return value;
	}

	/** Dynamic failures are checked and terminate only after normal cleanup. */
	function dynamicFailure():HxcIRFailureEdge
		return {
			kind: IRFResultError,
			target: IRFTAbort,
			arguments: [],
			cleanup: normalCleanupSteps()
		};

	function registerDynamicRequirement(operation:String, expression:TypedExpr, allocatesWrapper:Bool = false):Void {
		final source = sourceSpan(expression.pos);
		registerDynamicRequirementAt(operation, expression.pos, source, allocatesWrapper);
	}

	function registerDynamicRequirementAt(operation:String, position:Position, source:HxcSourceSpan, allocatesWrapper:Bool = false):Void {
		runtimeRequirements.push(new CBodyRuntimeRequirement("dynamic", operation, "closed-world Haxe Dynamic operation", source, position));
		if (allocatesWrapper)
			runtimeRequirements.push(new CBodyRuntimeRequirement("gc", "allocation", "exact Haxe Dynamic managed wrapper", source, position));
	}

	function lowerImportConstant(expression:TypedExpr, constant:reflaxe.c.interop.CImportRegistry.CPreparedImportConstant,
			expectedMapping:Null<CBodyValueType>):LoweredValue {
		final result:HxcIRResult = {id: nextValueId(), type: constant.type.irType};
		appendInstruction(result, IRIOConstant(IRCNativeConstant(constant.id)), sourceSpan(expression.pos), "native-constant");
		final value:LoweredValue = {id: result.id, type: result.type, mapping: constant.type};
		return expectedMapping == null ? value : coerce(value, expectedMapping, expression.pos, "native-constant-context");
	}

	function lowerImportedField(expression:TypedExpr, receiver:TypedExpr, fieldName:String, receiverType:CBodyValueType):LoweredValue {
		final imported = receiverType.importedStructValue();
		if (imported == null)
			return unsupported(expression, 'TField($fieldName:receiver-not-imported-struct)');
		final field = imported.field(fieldName);
		if (field == null)
			return unsupported(expression, 'TField($fieldName:unknown-imported-field)');
		final expressionType = bodyValueType(expression.t, expression.pos, 'TField($fieldName:imported-result-type)');
		if (typeKey(expressionType.irType) != typeKey(field.type.irType))
			return unsupported(expression, 'TField($fieldName:imported-result-mismatch)');
		final source = sourceSpan(expression.pos);
		final addressableBase = importedReadPlace(receiver);
		if (addressableBase != null) {
			final pointer:HxcIRResult = {id: nextValueId(), type: IRTPointer(field.type.irType, false)};
			appendInstruction(pointer, IRIOAddress(IRPField(addressableBase, fieldName)), source, "imported-field-address");
			registerValueTemporary(pointer.id, "imported-field-address");
			return loadPlace({place: IRPDereference(pointer.id), mapping: field.type, mutable: field.mutable}, expression.pos, "imported-field-load");
		}
		final receiverValue = coerce(lowerValue(receiver, receiverType), receiverType, receiver.pos, 'TField($fieldName:imported-receiver)');
		final result:HxcIRResult = {id: nextValueId(), type: field.type.irType};
		appendInstruction(result, IRIOProject(receiverValue.id, fieldName), source, "imported-field-project");
		registerValueTemporary(result.id, "imported-field-project");
		return {id: result.id, type: result.type, mapping: field.type};
	}

	function importedReadPlace(expression:TypedExpr):Null<HxcIRPlace> {
		return switch expression.expr {
			case TLocal(variable): final localId = localIdsByCompilerId.get(variable.id); final localType = localTypesByCompilerId.get(variable.id); localId != null && localType != null && localType.importedStructValue() != null ? IRPLocal(localId) : null;
			case TField(base, FInstance(_, _, fieldReference)):
				final basePlace = importedReadPlace(base);
				basePlace == null ? null : IRPField(basePlace, fieldReference.get().name);
			case TParenthesis(inner) | TMeta(_, inner): importedReadPlace(inner);
			case _: null;
		};
	}

	function lowerEnumConstructor(expression:TypedExpr, enumReference:Ref<EnumType>, enumField:EnumField, arguments:Array<TypedExpr>,
			expectedMapping:Null<CBodyValueType>):LoweredValue {
		final mapping = bodyValueType(expression.t, expression.pos, ("enum-constructor:" + enumField.name + ":type"));
		final value = mapping.enumValue();
		if (value == null) {
			return unsupported(expression, ("enum-constructor:" + enumField.name + ":non-enum-result"));
		}
		final owner = enumReference.get();
		if (owner.pack.concat([owner.name]).join(".") != value.haxePath) {
			return unsupported(expression, ("enum-constructor:" + enumField.name + ":owner-type-mismatch"));
		}
		final tagCase = value.tagCase(enumField.name);
		if (tagCase == null) {
			return unsupported(expression, ("enum-constructor:" + enumField.name + ":unknown-case"));
		}
		if (arguments.length != tagCase.payload.length) {
			return unsupported(expression,
				("enum-constructor:" + enumField.name + ":argument-count=" + arguments.length + ",expected=" + tagCase.payload.length));
		}
		final payloadIds:Array<String> = [];
		final stagedDirectPayloads:Array<{index:Int, value:StagedFlowValue}> = [];
		final source = sourceSpan(expression.pos);
		for (index in 0...arguments.length) {
			final payload = tagCase.payload[index];
			final argument = arguments[index];
			final lowered = coerce(lowerValue(argument, payload.valueType), payload.valueType, argument.pos,
				("enum-constructor:" + enumField.name + ":payload:" + index));
			final ownedPayload = captureManagedValue(lowered, payload.valueType, argument.pos, 'enum-payload-$index');
			final payloadSource = sourceSpan(argument.pos);
			if (payload.indirect) {
				if (laterExpressionCreatesFlow(arguments, index))
					return unsupported(argument, ("enum-constructor:" + enumField.name + ":recursive-payload-before-flow:" + index));
				final pointer:HxcIRResult = {id: nextValueId(), type: payload.storageType()};
				final nested = payload.valueType.enumValue();
				final collected = nested != null && nested.collectorNode();
				final allocationType = collected ? IRTInstance(nested.nodeInstanceId()) : payload.valueType.irType;
				appendInstruction(pointer, IRIOAllocate(allocationType, collected ? IRAShared : IRAOwned, IRIRuntime(collected ? "gc" : "alloc"), {
					kind: IRFAllocationFailure,
					target: IRFTAbort,
					arguments: [],
					cleanup: []
				}), payloadSource, "enum-recursive-payload-allocate");
				registerValueTemporary(pointer.id, "enum-recursive-payload-owner");
				final storage = enumNodeValuePointer(pointer, payload.valueType, argument.pos);
				appendInstruction(null, IRIOStore(IRPDereference(storage.id), ownedPayload.id), payloadSource, "enum-recursive-payload-initialize");
				runtimeRequirements.push(new CBodyRuntimeRequirement(collected ? "gc" : "alloc", "allocation", "recursive Haxe enum payload", payloadSource,
					argument.pos));
				payloadIds.push(pointer.id);
			} else {
				final staged = stageFlowValue(ownedPayload, argument, laterExpressionCreatesFlow(arguments, index), 'enum-payload-$index');
				payloadIds.push("");
				stagedDirectPayloads.push({index: index, value: staged});
			}
		}
		for (staged in stagedDirectPayloads)
			payloadIds[staged.index] = restoreStagedValue(staged.value, ("enum-payload-" + staged.index + "-load"));
		final result:HxcIRResult = {id: nextValueId(), type: mapping.irType};
		appendInstruction(result, IRIOConstructTag(value.instanceId, tagCase.name, payloadIds), source, "construct-enum");
		registerValueTemporary(result.id, "enum-result");
		if (value.managedLifetime)
			freshManagedEnumValueIds.set(result.id, true);
		final lowered:LoweredValue = {id: result.id, type: result.type, mapping: mapping};
		return expectedMapping == null ? lowered : coerce(lowered, expectedMapping, expression.pos, "enum-constructor:contextual-type");
	}

	function lowerEnumParameter(expression:TypedExpr, receiver:TypedExpr, enumField:EnumField, payloadIndex:Int):LoweredValue {
		final receiverValue = stabilizeFreshManagedEnum(lowerRequiredEnumValue(receiver, ("TEnumParameter(" + enumField.name + ":receiver-type)"),
			("TEnumParameter(" + enumField.name + ":receiver-not-enum)"), ("enum-parameter-" + enumField.name)),
			receiver.pos, ("enum-parameter-" + enumField.name + "-receiver"));
		final receiverMapping = receiverValue.mapping;
		final value = receiverMapping.enumValue();
		if (value == null)
			return unsupported(expression, ("TEnumParameter(" + enumField.name + ":receiver-enum-lost)"));
		final tagCase = value.tagCase(enumField.name);
		if (tagCase == null || payloadIndex < 0 || payloadIndex >= tagCase.payload.length) {
			return unsupported(expression, ("TEnumParameter(" + enumField.name + ":payload-index=" + payloadIndex + ")"));
		}
		final payload = tagCase.payload[payloadIndex];
		final expressionMapping = bodyValueType(expression.t, expression.pos, ("TEnumParameter(" + enumField.name + ":result-type)"));
		if (typeKey(expressionMapping.irType) != typeKey(payload.valueType.irType)) {
			return unsupported(expression, ("TEnumParameter(" + enumField.name + ":typed-result-mismatch)"));
		}
		final result:HxcIRResult = {id: nextValueId(), type: payload.storageType()};
		appendInstruction(result,
			IRIOProjectTag(receiverValue.id, tagCase.name, payloadIndex, IRTCPCheckedAbort(Std.string(context.profile), Std.string(context.buildMode))),
			sourceSpan(expression.pos), "enum-payload-project");
		registerValueTemporary(result.id, "enum-payload-project");
		if (payload.indirect) {
			final storage = enumNodeValuePointer(result, payload.valueType, expression.pos);
			return loadPlace({place: IRPDereference(storage.id), mapping: payload.valueType, mutable: false}, expression.pos, "enum-recursive-payload-load");
		}
		return {id: result.id, type: result.type, mapping: payload.valueType};
	}

	/**
		Borrow the enum layout behind a collector node without changing its owner.

		Both IR identities emit the exact same C struct. Only the node identity is
		a GC allocation/root; this typed pointer view is used solely for payload
		initialization and reading. The original node pointer stays rooted.
	**/
	function enumNodeValuePointer(pointer:HxcIRResult, mapping:CBodyValueType, position:Position):HxcIRResult {
		final nested = mapping.enumValue();
		if (nested == null || !nested.collectorNode())
			return pointer;
		final result:HxcIRResult = {id: nextValueId(), type: IRTPointer(mapping.irType, false)};
		appendInstruction(result, IRIOConvert(pointer.id, IRCPointer, result.type, IRIStatic, null), sourceSpan(position), "enum-node-value-view");
		registerValueTemporary(result.id, "enum-node-value-view");
		return result;
	}

	function lowerAggregateLiteral(expression:TypedExpr, fields:Array<{name:String, expr:TypedExpr}>, expectedMapping:Null<CBodyValueType>):LoweredValue {
		final contextualMapping = contextualAggregateLiteralMapping(expectedMapping);
		final mapping = contextualMapping == null ? bodyValueType(expression.t, expression.pos, "TObjectDecl(type)") : contextualMapping;
		final aggregate = mapping.aggregateValue();
		if (aggregate == null) {
			return unsupported(expression, "TObjectDecl(non-aggregate-type)");
		}
		final valuesByName:Map<String, StagedFlowValue> = [];
		var borrowsInterface = false;
		for (index => field in fields) {
			if (valuesByName.exists(field.name)) {
				return unsupported(field.expr, ("TObjectDecl(duplicate-field:" + field.name + ")"));
			}
			final expectedField = preparedAggregateField(aggregate, field.name);
			if (expectedField == null) {
				return unsupported(field.expr, ("TObjectDecl(unknown-field:" + field.name + ")"));
			}
			final value = coerce(lowerValue(field.expr, expectedField.type), expectedField.type, field.expr.pos, ("TObjectDecl(field:" + field.name + ")"));
			/*
				A record copies a class pointer, not the object behind it. A pointer
				to collector-managed storage may safely cross that boundary because
				HxcIR roots the nested field. A pointer to automatic C storage cannot:
				the record could later be returned, stored, or passed onward after
				the stack object dies. Reject that capture at construction, where the
				compiler still has the exact borrow fact.
			 */
			if (borrowedReferenceValueIds.exists(value.id) && expectedField.type.containsInterfaceReference()) {
				borrowsInterface = true;
			} else {
				rejectOwnedClassBorrow(value, field.expr.pos, ("TObjectDecl(field:" + field.name + ":stack-class-reference-capture)"));
			}
			final ownedValue = captureManagedValue(value, expectedField.type, field.expr.pos, ("record-field-" + field.name));
			valuesByName.set(field.name, stageFlowValue(ownedValue, field.expr, laterAggregateFieldCreatesFlow(fields, index), ("record-field-" + field.name)));
		}
		final namedValues:Array<HxcIRNamedValue> = [];
		for (field in aggregate.fields) {
			final value = valuesByName.get(field.name);
			if (value == null) {
				return unsupported(expression, ("TObjectDecl(missing-field:" + field.name + ")"));
			}
			namedValues.push({name: field.name, valueId: restoreStagedValue(value, ("record-field-" + field.name + "-load"))});
		}
		final result:HxcIRResult = {id: nextValueId(), type: mapping.irType};
		appendInstruction(result, IRIOConstructAggregate(aggregate.instanceId, namedValues), sourceSpan(expression.pos), "construct-record");
		registerValueTemporary(result.id, "record-result");
		if (borrowsInterface)
			borrowedReferenceValueIds.set(result.id, true);
		if (aggregate.managedLifetime)
			freshManagedAggregateValueIds.set(result.id, true);
		final lowered:LoweredValue = {id: result.id, type: result.type, mapping: mapping};
		return expectedMapping == null ? lowered : coerce(lowered, expectedMapping, expression.pos, "TObjectDecl(contextual-type)");
	}

	/**
		Choose the declared record payload that Haxe already assigned to a literal.

		A field expression may retain a wider typed-tree value after source flow
		has proved it safe. For example, `value` can still be typed
		`Null<Choice>` after an earlier null-return guard even though the literal's
		declared `ParsedChoice.value` field is `Choice`. Building a temporary
		anonymous layout from those wider field types invents a second,
		incompatible C struct. The contextual aggregate is the real destination;
		`lowerAggregateLiteral` still validates every field and `coerce` emits the
		checked unwrap or other required field conversion.
	**/
	static function contextualAggregateLiteralMapping(expected:Null<CBodyValueType>):Null<CBodyValueType> {
		if (expected == null)
			return null;
		if (expected.aggregateValue() != null)
			return expected;
		final optional = expected.optionalValue();
		return optional != null && optional.payload.aggregateValue() != null ? optional.payload : null;
	}

	/**
		Give one managed field its own owner before a record copies its C value.

		The temporary local is a transfer slot, not a second owner: after retain it
		is copied into the record, and the record-level destroy helper becomes the
		only cleanup owner. Fresh constructor/call results already carry one owner,
		so those move directly into the record without an extra retain.
	**/
	function captureManagedValue(value:LoweredValue, mapping:CBodyValueType, position:Position, role:String):LoweredValue {
		final source = sourceSpan(position);
		if (mapping.irType == IRTManagedString) {
			if (freshManagedStringValueIds.remove(value.id))
				return value;
			final ownerLocalId = createFlowLocal(mapping, value.id, source, role + "-owner");
			appendInstruction(null, IRIORetain(IRPLocal(ownerLocalId), IRIRuntime("string")), source, "retain-record-string-field");
			runtimeRequirements.push(new CBodyRuntimeRequirement("string", "retain", "managed String captured by a closed record", source, position));
			return loadPlace({place: IRPLocal(ownerLocalId), mapping: mapping, mutable: false}, position, role + "-owned-load");
		}
		if (mapping.arrayValue() != null) {
			final array = mapping.arrayValue();
			if (array != null && array.managedByCollector)
				return value;
			if (freshManagedArrayValueIds.remove(value.id))
				return value;
			final ownerLocalId = createFlowLocal(mapping, value.id, source, role + "-owner");
			appendInstruction(null, IRIORetain(IRPLocal(ownerLocalId), IRIRuntime("array")), source, "retain-record-array-field");
			runtimeRequirements.push(new CBodyRuntimeRequirement("array", "retain", "managed Array captured by a closed record", source, position));
			return loadPlace({place: IRPLocal(ownerLocalId), mapping: mapping, mutable: false}, position, role + "-owned-load");
		}
		if (mapping.bytesValue() != null) {
			if (freshManagedBytesValueIds.remove(value.id))
				return value;
			final ownerLocalId = createFlowLocal(mapping, value.id, source, role + "-owner");
			appendInstruction(null, IRIORetain(IRPLocal(ownerLocalId), IRIRuntime("bytes")), source, "retain-record-bytes-field");
			runtimeRequirements.push(new CBodyRuntimeRequirement("bytes", "retain", "managed Bytes captured by a closed record", source, position));
			return loadPlace({place: IRPLocal(ownerLocalId), mapping: mapping, mutable: false}, position, role + "-owned-load");
		}
		final managedEnum = mapping.enumValue();
		if (managedEnum != null && managedEnum.managedLifetime) {
			if (freshManagedEnumValueIds.remove(value.id))
				return value;
			final retainId = managedEnum.retainImplementationId();
			if (retainId == null)
				throw new CBodyEmissionError(("managed enum `" + managedEnum.instanceId + "` lost its retain plan"));
			final ownerLocalId = createFlowLocal(mapping, value.id, source, role + "-owner");
			appendInstruction(null, IRIORetain(IRPLocal(ownerLocalId), IRIProgramLocal(retainId)), source, "retain-record-enum-field");
			return loadPlace({place: IRPLocal(ownerLocalId), mapping: mapping, mutable: false}, position, role + "-owned-load");
		}
		final managedAggregate = mapping.aggregateValue();
		if (managedAggregate != null && managedAggregate.managedLifetime) {
			if (freshManagedAggregateValueIds.remove(value.id))
				return value;
			final retainId = managedAggregate.retainImplementationId();
			if (retainId == null)
				throw new CBodyEmissionError(("managed aggregate `" + managedAggregate.instanceId + "` lost its retain plan"));
			final ownerLocalId = createFlowLocal(mapping, value.id, source, role + "-owner");
			appendInstruction(null, IRIORetain(IRPLocal(ownerLocalId), IRIProgramLocal(retainId)), source, "retain-record-field");
			return loadPlace({place: IRPLocal(ownerLocalId), mapping: mapping, mutable: false}, position, role + "-owned-load");
		}
		final managedOptional = mapping.optionalValue();
		if (managedOptional != null && managedOptional.managedLifetime) {
			if (freshManagedOptionalValueIds.remove(value.id))
				return value;
			final retainId = managedOptional.retainImplementationId();
			if (retainId == null)
				throw new CBodyEmissionError(("managed optional `" + managedOptional.planId + "` lost its retain plan"));
			final ownerLocalId = createFlowLocal(mapping, value.id, source, role + "-owner");
			appendInstruction(null, IRIORetain(IRPLocal(ownerLocalId), IRIProgramLocal(retainId)), source, "retain-record-optional-field");
			return loadPlace({place: IRPLocal(ownerLocalId), mapping: mapping, mutable: false}, position, role + "-owned-load");
		}
		return value;
	}

	function lowerAggregateField(expression:TypedExpr, receiver:TypedExpr, fieldName:String):LoweredValue {
		final receiverType = bodyValueType(receiver.t, receiver.pos, 'TField($fieldName:receiver-type)');
		final optional = receiverType.optionalValue();
		final payloadType = optional == null ? receiverType : optional.payload;
		final aggregate = payloadType.aggregateValue();
		if (aggregate == null) {
			return unsupported(expression, 'TField($fieldName:receiver-not-closed-record)');
		}
		final field = preparedAggregateField(aggregate, fieldName);
		if (field == null) {
			return unsupported(expression, 'TField($fieldName:unknown-record-field)');
		}
		final expressionType = bodyValueType(expression.t, expression.pos, 'TField($fieldName:result-type)');
		if (typeKey(expressionType.irType) != typeKey(field.type.irType)) {
			return unsupported(expression, 'TField($fieldName:typed-result-mismatch)');
		}
		final source = sourceSpan(expression.pos);
		if (optional != null) {
			// Haxe permits a field read through `Null<Record>` and raises at runtime
			// when the value is absent. Keep that observable check in HxcIR before
			// projecting the payload; the C emitter may not silently read `.value`.
			final nullable = coerce(lowerValue(receiver, receiverType), receiverType, receiver.pos, 'TField($fieldName:optional-receiver)');
			appendInstruction(null, IRIONullCheck(nullable.id, IRNCPCheckedAbort(Std.string(context.profile), Std.string(context.buildMode))),
				sourceSpan(receiver.pos), "optional-record-field-null-check");
			final unwrappedResult:HxcIRResult = {id: nextValueId(), type: payloadType.irType};
			appendInstruction(unwrappedResult, IRIOConvert(nullable.id, IRCNullableUnwrap, payloadType.irType, IRIStatic, null), source,
				"optional-record-field-unwrap");
			registerValueTemporary(unwrappedResult.id, "optional-record-payload");
			final result:HxcIRResult = {id: nextValueId(), type: field.type.irType};
			appendInstruction(result, IRIOProject(unwrappedResult.id, fieldName), source, "optional-record-field-project");
			registerValueTemporary(result.id, "optional-record-field-project");
			if (borrowedReferenceValueIds.exists(nullable.id) && field.type.containsInterfaceReference())
				borrowedReferenceValueIds.set(result.id, true);
			return {id: result.id, type: result.type, mapping: field.type};
		}
		final addressableBase = aggregateReadPlace(receiver);
		if (addressableBase != null) {
			// A compiler-owned record local is already a stable C place. Reading its
			// field does not require manufacturing `&record.field` and then loading
			// through that pointer. Keeping the field place structural also lets the
			// value-coalescing proof emit `record.field` at one safe use.
			final loaded = loadPlace({place: IRPField(addressableBase, fieldName), mapping: field.type, mutable: false}, expression.pos, "record-field-load");
			final owner = recordOwnerLocal(receiver);
			return owner == null ? loaded : keepReplaceableLocal(loaded, expression.pos, owner);
		}
		var receiverValue = coerce(lowerValue(receiver, receiverType), receiverType, receiver.pos, 'TField($fieldName:receiver)');
		// A returned managed record owns its nested values even when this
		// expression reads only one direct field. Give that fresh receiver stable
		// automatic storage before projecting from it; otherwise the projection
		// would leave the outer owner unconsumed and a managed child could outlive
		// the bytes it borrows.
		receiverValue = stabilizeFreshManagedAggregate(receiverValue, receiver.pos, 'record-field-$fieldName-receiver');
		final result:HxcIRResult = {id: nextValueId(), type: field.type.irType};
		appendInstruction(result, IRIOProject(receiverValue.id, fieldName), source, "record-field-project");
		registerValueTemporary(result.id, "record-field-project");
		if (borrowedReferenceValueIds.exists(receiverValue.id) && field.type.containsInterfaceReference())
			borrowedReferenceValueIds.set(result.id, true);
		return {id: result.id, type: result.type, mapping: field.type};
	}

	/**
	 * Find stable storage for a closed-record field read.
	 *
	 * Most record locals already map directly to one C struct local. A record
	 * selected by `if` or `switch` is different: its first source read moves the
	 * selected branch owner out of a short-lived carrier and into an ordinary
	 * cleanup-owned local. Every later field read must use that materialized
	 * owner. Returning the carrier itself after the move would make generated C
	 * read storage whose ownership has already been transferred.
	 */
	function aggregateReadPlace(expression:TypedExpr):Null<HxcIRPlace> {
		return switch expression.expr {
			case TLocal(variable):
				final identity = mutableAggregateIdentitiesByCompilerId.get(variable.id);
				if (identity != null) {
					mutableAggregateIdentityPlace(identity);
				} else {
					final localType = localTypesByCompilerId.get(variable.id);
					if (localType == null || localType.aggregateValue() == null) {
						null;
					} else {
						final carrier = managedFlowCarriersByCompilerId.get(variable.id);
						if (carrier != null) {
							IRPLocal(materializeManagedFlowCarrierOwner(variable.id, carrier, expression.pos));
						} else {
							final localId = localIdsByCompilerId.get(variable.id);
							localId == null ? null : IRPLocal(localId);
						}
					}
				}
			case TField(base, FAnon(fieldReference)):
				final basePlace = aggregateReadPlace(base);
				basePlace == null ? null : IRPField(basePlace, fieldReference.get().name);
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): aggregateReadPlace(inner);
			case _: null;
		};
	}

	static function preparedAggregateField(aggregate:CPreparedBodyAggregate, name:String):Null<CPreparedBodyAggregateField> {
		for (field in aggregate.fields) {
			if (field.name == name) {
				return field;
			}
		}
		return null;
	}

	function lowerClassField(expression:TypedExpr, receiver:TypedExpr, fieldName:String):LoweredValue {
		final receiverType = bodyValueType(receiver.t, receiver.pos, 'TField($fieldName:receiver-class-type)');
		final classValue = receiverType.classValue();
		if (classValue == null)
			return unsupported(expression, 'TField($fieldName:receiver-not-concrete-class-reference)');
		final field = classValue.field(fieldName);
		if (field == null)
			return unsupported(expression, 'TField($fieldName:unknown-class-storage-field)');
		final expressionType = bodyValueType(expression.t, expression.pos, 'TField($fieldName:result-type)');
		final ownedChild = field.type.ownedClassValue();
		if (ownedChild == null && typeKey(expressionType.irType) != typeKey(field.type.irType))
			return unsupported(expression, 'TField($fieldName:typed-result-mismatch)');
		if (ownedChild != null && (expressionType.classValue() == null || expressionType.classValue().haxePath != ownedChild.haxePath))
			return unsupported(expression, 'TField($fieldName:owned-class-result-mismatch)');
		final receiverValue = lowerValue(receiver);
		if (receiverValue.mapping.classValue() == null)
			return unsupported(expression, 'TField($fieldName:receiver-value-not-class-reference)');
		if (isNullableClassReference(receiverValue.type)) {
			appendInstruction(null, IRIONullCheck(receiverValue.id, IRNCPCheckedAbort(Std.string(context.profile), Std.string(context.buildMode))),
				sourceSpan(receiver.pos), "class-field-null-check");
		}
		final place = IRPField(IRPDereference(receiverValue.id), fieldName);
		if (ownedChild != null) {
			final result:HxcIRResult = {id: nextValueId(), type: IRTPointer(IRTInstance(ownedChild.instanceId), false)};
			appendInstruction(result, IRIOBorrowClassField(place), sourceSpan(expression.pos), "owned-class-field-borrow");
			registerValueTemporary(result.id, "owned-class-field-address");
			borrowedReferenceValueIds.set(result.id, true);
			return {id: result.id, type: result.type, mapping: CBodyValueType.classReference(ownedChild, false)};
		}
		final loaded = loadPlace({place: place, mapping: field.type, mutable: field.mutable}, expression.pos, "class-field-load");
		return switch unwrapExpression(expression).expr {
			case TField(_, FInstance(_, _, fieldReference))
				if (openOperandDepth > 0 && openOperandsRunCode && fieldReplacement.canReplace(fieldReference.get())):
				keepFieldValue(loaded, expression.pos, fieldName);
			case _: loaded;
		};
	}

	/**
		Keep the value of a variable that can change before the expression ends.

		In `t + run(() -> t = "new")` the callback releases the old text while the
		`+` still needs it. `CBodyFieldReplacement.replacedLocals` finds such
		variables. All other reads only borrow the value.
	**/
	function keepReplaceableLocal(value:LoweredValue, position:Position, variable:TVar):LoweredValue {
		if (openOperandDepth == 0)
			return value;
		final nested = replacedLocalIds.get(variable.id);
		return nested == null || !nested && !openOperandsRunCode ? value : keepFieldValue(value, position, variable.name);
	}

	/** Find the variable that holds the record of `r.a.b`. */
	static function recordOwnerLocal(receiver:TypedExpr):Null<TVar>
		return switch receiver.expr {
			case TLocal(variable): variable;
			case TField(inner, FAnon(_)) | TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): recordOwnerLocal(inner);
			case _: null;
		};

	/**
		Give a value from a field or variable its own reference until the scope ends.

		The field can get a new value while the enclosing expression still uses the
		old one, as in `use(o.xs, o.reset())`; see `CBodyFieldReplacement`. The
		compiler rejects a replacement of a Bytes, map or iterator field, so those
		values need nothing here. The collector already protects a traced Array.
	**/
	function keepFieldValue(value:LoweredValue, position:Position, fieldName:String):LoweredValue {
		final role = 'field-$fieldName';
		final ownerLocalId = ownValueCopy(value, position, role + "-owner", "object field value kept across other code");
		return ownerLocalId == null ? value : loadPlace({place: IRPLocal(ownerLocalId), mapping: value.mapping, mutable: false}, position, role + "-borrow");
	}

	/**
		Store a value in a new variable that has its own reference.

		The scope end releases the reference. The result is `null`, and nothing is
		emitted, when the value has no reference count.
	**/
	function ownValueCopy(value:LoweredValue, position:Position, role:String, reason:String):Null<String> {
		final array = value.mapping.arrayValue();
		final managedEnum = value.mapping.enumValue();
		final record = value.mapping.aggregateValue();
		final optional = value.mapping.optionalValue();
		final feature = value.mapping.irType == IRTManagedString ? "string" : array != null && !array.managedByCollector ? "array" : null;
		final retain:Null<HxcIRImplementation> = if (feature != null) IRIRuntime(feature) else if (managedEnum != null && managedEnum.managedLifetime)
			programHelper(managedEnum.retainImplementationId()) else if (record != null
			&& record.managedLifetime) programHelper(record.retainImplementationId()) else if (optional != null && optional.managedLifetime)
			programHelper(optional.retainImplementationId()) else null;
		final release:Null<HxcIRImplementation> = if (feature != null) IRIRuntime(feature) else if (managedEnum != null && managedEnum.managedLifetime)
			programHelper(managedEnum.destroyImplementationId()) else if (record != null
			&& record.managedLifetime) programHelper(record.destroyImplementationId()) else if (optional != null && optional.managedLifetime)
			programHelper(optional.destroyImplementationId()) else null;
		if (retain == null || release == null)
			return null;
		final source = sourceSpan(position);
		final ownerLocalId = createFlowLocal(value.mapping, value.id, source, role);
		appendInstruction(null, IRIORetain(IRPLocal(ownerLocalId), retain), source, role + "-retain");
		ownLocalUntilCleanup('value-copy.$ownerLocalId.release', ownerLocalId, release, source, position);
		if (feature != null) {
			runtimeRequirements.push(new CBodyRuntimeRequirement(feature, "retain", reason, source, position));
			runtimeRequirements.push(new CBodyRuntimeRequirement(feature, "cleanup-release", reason, source, position));
		}
		return ownerLocalId;
	}

	static function programHelper(id:Null<String>):HxcIRImplementation {
		if (id == null)
			throw new CBodyEmissionError("managed field value lost its ownership plan");
		return IRIProgramLocal(id);
	}

	function lowerStatementConditional(expression:TypedExpr, condition:TypedExpr, whenTrue:TypedExpr, whenFalse:Null<TypedExpr>):Void {
		final conditionCleanupDepth = normalCleanupActionIds.length;
		final conditionValue = lowerBooleanCondition(condition, "TIf");
		// The condition's Bool is copied into an IR value before control splits.
		// Release any managed temporary used to compute it here; neither arm owns
		// storage declared by the condition expression.
		appendScopedCleanupInstructions(conditionCleanupDepth);
		restoreCleanupDepth(conditionCleanupDepth);
		final source = sourceSpan(expression.pos);
		final trueBlock = createGeneratedBlock("if-true", source);
		if (whenFalse == null) {
			final joinBlock = createGeneratedBlock("if-join", source);
			currentBlock.terminator = {kind: IRTBranch(conditionValue.id, edge(trueBlock.id), edge(joinBlock.id)), source: source};
			currentBlock = trueBlock;
			final trueCleanupDepth = normalCleanupActionIds.length;
			lowerNestedControlStatement(whenTrue, true);
			if (currentBlock.terminator == null) {
				appendScopedCleanupInstructions(trueCleanupDepth);
				currentBlock.terminator = {kind: IRTJump(edge(joinBlock.id)), source: source};
			}
			restoreCleanupDepth(trueCleanupDepth);
			currentBlock = joinBlock;
			return;
		}

		final falseExpression:TypedExpr = whenFalse;
		final falseBlock = createGeneratedBlock("if-false", source);
		final dispatchBlock = currentBlock;
		dispatchBlock.terminator = {kind: IRTBranch(conditionValue.id, edge(trueBlock.id), edge(falseBlock.id)), source: source};

		currentBlock = trueBlock;
		final trueCleanupDepth = normalCleanupActionIds.length;
		lowerNestedControlStatement(whenTrue, true);
		final trueEnd = currentBlock;
		if (trueEnd.terminator == null)
			appendScopedCleanupInstructions(trueCleanupDepth);
		restoreCleanupDepth(trueCleanupDepth);

		currentBlock = falseBlock;
		final falseCleanupDepth = normalCleanupActionIds.length;
		lowerNestedControlStatement(falseExpression, true);
		final falseEnd = currentBlock;
		if (falseEnd.terminator == null)
			appendScopedCleanupInstructions(falseCleanupDepth);
		restoreCleanupDepth(falseCleanupDepth);

		if (trueEnd.terminator == null || falseEnd.terminator == null) {
			final joinBlock = createGeneratedBlock("if-join", source);
			if (trueEnd.terminator == null) {
				trueEnd.terminator = {kind: IRTJump(edge(joinBlock.id)), source: source};
			}
			if (falseEnd.terminator == null) {
				falseEnd.terminator = {kind: IRTJump(edge(joinBlock.id)), source: source};
			}
			currentBlock = joinBlock;
		} else {
			// Retain a terminated arm as the current point so a following source
			// expression receives the stable unreachable-source diagnostic.
			currentBlock = falseEnd;
		}
	}

	function lowerLoop(expression:TypedExpr, condition:TypedExpr, body:TypedExpr, normalWhile:Bool):Void {
		if (normalWhile) {
			lowerPreTestLoop(expression, condition, body);
		} else {
			lowerPostTestLoop(expression, condition, body);
		}
	}

	function lowerPreTestLoop(expression:TypedExpr, condition:TypedExpr, body:TypedExpr):Void {
		final source = sourceSpan(expression.pos);
		final conditionBlock = createGeneratedBlock("while-condition", source);
		final bodyBlock = createGeneratedBlock("while-body", source);
		final exitBlock = createGeneratedBlock("while-exit", source);
		currentBlock.terminator = {kind: IRTJump(edge(conditionBlock.id)), source: source};

		currentBlock = conditionBlock;
		final conditionCleanupDepth = normalCleanupActionIds.length;
		final conditionValue = lowerBooleanCondition(condition, "TWhile");
		// A call in the condition can return a fresh managed value. Release that
		// iteration-local owner before either edge leaves the condition block; a
		// function-exit cleanup would name C storage outside its lexical scope.
		appendScopedCleanupInstructions(conditionCleanupDepth);
		restoreCleanupDepth(conditionCleanupDepth);
		currentBlock.terminator = {kind: IRTBranch(conditionValue.id, edge(bodyBlock.id), edge(exitBlock.id)), source: source};

		final bodyCleanupDepth = normalCleanupActionIds.length;
		final control = loopControl(exitBlock.id, conditionBlock.id, bodyCleanupDepth);
		loopControlStack.push(control);
		currentBlock = bodyBlock;
		lowerNestedControlStatement(body);
		loopControlStack.pop();
		if (currentBlock.terminator == null) {
			appendScopedCleanupInstructions(bodyCleanupDepth);
			currentBlock.terminator = {kind: IRTJump(edge(conditionBlock.id)), source: source};
		}
		restoreCleanupDepth(bodyCleanupDepth);
		currentBlock = exitBlock;
	}

	function lowerPostTestLoop(expression:TypedExpr, condition:TypedExpr, body:TypedExpr):Void {
		final source = sourceSpan(expression.pos);
		final bodyBlock = createGeneratedBlock("do-body", source);
		final conditionBlock = reserveGeneratedBlock("do-condition", source);
		final exitBlock = reserveGeneratedBlock("do-exit", source);
		currentBlock.terminator = {kind: IRTJump(edge(bodyBlock.id)), source: source};

		final bodyCleanupDepth = normalCleanupActionIds.length;
		final control = loopControl(exitBlock.id, conditionBlock.id, bodyCleanupDepth);
		loopControlStack.push(control);
		currentBlock = bodyBlock;
		lowerNestedControlStatement(body);
		loopControlStack.pop();
		final bodyEnd = currentBlock;
		final reachesCondition = bodyEnd.terminator == null || control.usedContinue;
		if (bodyEnd.terminator == null) {
			appendScopedCleanupInstructions(bodyCleanupDepth);
			bodyEnd.terminator = {kind: IRTJump(edge(conditionBlock.id)), source: source};
		}
		restoreCleanupDepth(bodyCleanupDepth);

		if (reachesCondition) {
			activateGeneratedBlock(conditionBlock);
			activateGeneratedBlock(exitBlock);
			currentBlock = conditionBlock;
			final conditionCleanupDepth = normalCleanupActionIds.length;
			final conditionValue = lowerBooleanCondition(condition, "TWhile");
			appendScopedCleanupInstructions(conditionCleanupDepth);
			restoreCleanupDepth(conditionCleanupDepth);
			currentBlock.terminator = {kind: IRTBranch(conditionValue.id, edge(bodyBlock.id), edge(exitBlock.id)), source: source};
			currentBlock = exitBlock;
		} else if (control.usedBreak) {
			activateGeneratedBlock(exitBlock);
			currentBlock = exitBlock;
		} else {
			// An unconditional return/throw from the body makes both the condition
			// and loop exit unreachable; do not emit unused C labels for them.
			currentBlock = bodyEnd;
		}
	}

	function lowerLoopJump(expression:TypedExpr, isBreak:Bool):Void {
		if (loopControlStack.length == 0) {
			unsupported(expression, isBreak ? "TBreak(outside-loop)" : "TContinue(outside-loop)");
		}
		final control = loopControlStack[loopControlStack.length - 1];
		if (isBreak) {
			control.usedBreak = true;
		} else {
			control.usedContinue = true;
		}
		final target = isBreak ? control.breakTargetBlockId : control.continueTargetBlockId;
		final source = sourceSpan(expression.pos);
		final siblingCleanupActionIds = normalCleanupActionIds.copy();
		leaveExceptionRegions(control.exceptionDepth, source, "exception-frame-pop-loop-jump");
		appendScopedCleanupInstructions(control.cleanupDepth);
		currentBlock.terminator = {
			kind: IRTJump(edge(target)),
			source: source
		};
		resumeSiblingCleanups(siblingCleanupActionIds);
	}

	function lowerStatementSwitch(expression:TypedExpr, subject:TypedExpr, cases:Array<TypedSwitchArm>, defaultExpression:Null<TypedExpr>):Void {
		final optionalSubject = bodyValueType(subject.t, subject.pos, "TSwitch(optional-subject-discovery)").optionalValue();
		if (optionalSubject != null && optionalSubject.payload.primitiveMapping() != null) {
			lowerStatementOptionalPrimitiveSwitch(expression, subject, optionalSubject, cases, defaultExpression);
			return;
		}
		final enumSubject = enumIndexSubject(subject);
		if (enumSubject != null) {
			lowerStatementEnumSwitch(expression, enumSubject, cases, defaultExpression);
			return;
		}
		final stringMapping = stringSwitchMapping(subject);
		if (stringMapping != null) {
			lowerStatementStringSwitch(expression, subject, stringMapping, cases, defaultExpression);
			return;
		}
		final subjectValue = lowerSwitchSubject(subject);
		final source = sourceSpan(expression.pos);
		final dispatchBlock = currentBlock;
		final caseBlocks:Array<MutableBodyBlock> = [];
		for (index in 0...cases.length) {
			caseBlocks.push(createGeneratedBlock('switch-case-$index', source));
		}
		final exhaustiveEnumAbstract = defaultExpression == null && isExhaustiveEnumAbstractSwitch(subject, cases);
		final defaultBlock = defaultExpression == null && !exhaustiveEnumAbstract ? null : createGeneratedBlock("switch-default", source);
		final openEnds:Array<MutableBodyBlock> = [];

		for (index in 0...cases.length) {
			currentBlock = caseBlocks[index];
			final cleanupDepth = normalCleanupActionIds.length;
			lowerNestedControlStatement(cases[index].expr);
			if (currentBlock.terminator == null) {
				appendScopedCleanupInstructions(cleanupDepth);
				openEnds.push(currentBlock);
			}
			restoreCleanupDepth(cleanupDepth);
		}
		if (defaultExpression != null && defaultBlock != null) {
			currentBlock = defaultBlock;
			final cleanupDepth = normalCleanupActionIds.length;
			lowerNestedControlStatement(defaultExpression);
			if (currentBlock.terminator == null) {
				appendScopedCleanupInstructions(cleanupDepth);
				openEnds.push(currentBlock);
			}
			restoreCleanupDepth(cleanupDepth);
		} else if (exhaustiveEnumAbstract && defaultBlock != null) {
			// The type checker proved every declared abstract value covered. Keep an
			// explicit fail-stop edge for a forged underlying value instead of
			// inventing a Haxe result or falling out of a non-Void C function.
			defaultBlock.terminator = {kind: IRTUnreachable, source: source};
		}

		final needsExit = defaultExpression == null && !exhaustiveEnumAbstract || openEnds.length > 0;
		final exitBlock = needsExit ? createGeneratedBlock("switch-exit", source) : null;
		if (exitBlock != null) {
			for (end in openEnds) {
				end.terminator = {kind: IRTJump(edge(exitBlock.id)), source: source};
			}
		}
		final irCases = switchCases(cases, caseBlocks, requirePrimitive(subjectValue.mapping, expression.pos, "TSwitch(subject)"));
		final defaultTarget = defaultBlock != null ? defaultBlock.id : requireBlock(exitBlock, "switch without default").id;
		dispatchBlock.terminator = {kind: IRTSwitch(subjectValue.id, irCases, edge(defaultTarget)), source: source};
		if (exitBlock != null) {
			currentBlock = exitBlock;
		} else if (defaultBlock != null) {
			currentBlock = defaultBlock;
		} else if (caseBlocks.length > 0) {
			currentBlock = caseBlocks[caseBlocks.length - 1];
		} else {
			throw new CBodyEmissionError(("switch in `" + prepared.irId + "` has no continuation block"));
		}
	}

	/**
		Lower a switch whose nullable scalar routes absence to the default arm.

		C cannot switch on the generated `{ has_value, value }` record. The
		presence branch prevents an inactive payload read. A first switch maps a
		present payload to a source-arm ordinal; absence keeps the preselected
		default ordinal. One second switch enters each source body exactly once.

		The ordinal step is intentional. Sending both an absent value and the first
		switch's unmatched value directly to the same default body would create a
		shared internal graph node. Structured C could represent that graph only by
		duplicating the body or adding a `goto`.
	**/
	function lowerStatementOptionalPrimitiveSwitch(expression:TypedExpr, subject:TypedExpr, optional:CPreparedBodyOptional, cases:Array<TypedSwitchArm>,
			defaultExpression:Null<TypedExpr>):Void {
		final primitive = optional.payload.primitiveMapping();
		if (primitive == null)
			return unsupported(subject, "TSwitch(optional-payload-not-primitive)");
		final subjectMapping = bodyValueType(subject.t, subject.pos, "TSwitch(optional-subject-type)");
		final subjectValue = coerce(lowerValue(subject, subjectMapping), subjectMapping, subject.pos, "TSwitch(optional-subject)");
		final source = sourceSpan(expression.pos);
		// The presence test remains in this block, while unwrapping happens in
		// the present-only child block. Save a local load (not only parameters
		// are valid across HxcIR block boundaries) so a named Haxe local or call
		// result cannot leak its block-local SSA ID into that child.
		final subjectLocalId = createFlowLocal(subjectMapping, subjectValue.id, source, "optional-switch-subject");
		final selectorMapping = CBodyValueType.primitive(primitiveMapping(Context.getType("Int"), expression.pos, "TSwitch(optional-selector-type)"));
		final defaultOrdinal:HxcIRResult = {id: nextValueId(), type: IRTInt(32, true)};
		appendInstruction(defaultOrdinal, IRIOConstant(IRCInt(Std.string(cases.length))), source, "optional-switch-default-ordinal");
		final selectorLocalId = createFlowLocal(selectorMapping, defaultOrdinal.id, source, "optional-switch-selector");
		final dispatchBlock = currentBlock;
		final presentBlock = createGeneratedBlock("optional-switch-present", source);
		final selectionJoin = createGeneratedBlock("optional-switch-selection-join", source);
		final selectionBlocks:Array<MutableBodyBlock> = [];
		final caseBlocks:Array<MutableBodyBlock> = [];
		for (index in 0...cases.length) {
			selectionBlocks.push(createGeneratedBlock('optional-switch-select-$index', source));
			caseBlocks.push(createGeneratedBlock('optional-switch-case-$index', source));
		}
		final defaultBlock = defaultExpression == null ? null : createGeneratedBlock("optional-switch-default", source);
		final openEnds:Array<MutableBodyBlock> = [];

		for (index in 0...selectionBlocks.length) {
			currentBlock = selectionBlocks[index];
			final ordinal:HxcIRResult = {id: nextValueId(), type: IRTInt(32, true)};
			appendInstruction(ordinal, IRIOConstant(IRCInt(Std.string(index))), source, "optional-switch-case-ordinal");
			appendInstruction(null, IRIOStore(IRPLocal(selectorLocalId), ordinal.id), source, "optional-switch-select-case");
			currentBlock.terminator = {kind: IRTJump(edge(selectionJoin.id)), source: source};
		}
		for (index in 0...cases.length) {
			currentBlock = caseBlocks[index];
			final cleanupDepth = normalCleanupActionIds.length;
			lowerNestedControlStatement(cases[index].expr);
			if (currentBlock.terminator == null) {
				appendScopedCleanupInstructions(cleanupDepth);
				openEnds.push(currentBlock);
			}
			restoreCleanupDepth(cleanupDepth);
		}
		if (defaultExpression != null && defaultBlock != null) {
			currentBlock = defaultBlock;
			final cleanupDepth = normalCleanupActionIds.length;
			lowerNestedControlStatement(defaultExpression);
			if (currentBlock.terminator == null) {
				appendScopedCleanupInstructions(cleanupDepth);
				openEnds.push(currentBlock);
			}
			restoreCleanupDepth(cleanupDepth);
		}
		final needsExit = defaultBlock == null || openEnds.length > 0;
		final exitBlock = needsExit ? createGeneratedBlock("optional-switch-exit", source) : null;
		if (exitBlock != null)
			for (end in openEnds)
				end.terminator = {kind: IRTJump(edge(exitBlock.id)), source: source};
		final defaultTarget = defaultBlock == null ? requireBlock(exitBlock, "optional switch without default") : defaultBlock;

		currentBlock = presentBlock;
		final presentSubject = loadPlace({place: IRPLocal(subjectLocalId), mapping: subjectMapping, mutable: false}, subject.pos,
			"optional-switch-subject-load");
		appendInstruction(null, IRIONullCheck(presentSubject.id, IRNCPCheckedAbort(Std.string(context.profile), Std.string(context.buildMode))), source,
			"optional-switch-present-proof");
		final payload:HxcIRResult = {id: nextValueId(), type: optional.payload.irType};
		appendInstruction(payload, IRIOConvert(presentSubject.id, IRCNullableUnwrap, optional.payload.irType, IRIStatic, null), source,
			"optional-switch-unwrap");
		presentBlock.terminator = {
			kind: IRTSwitch(payload.id, switchCases(cases, selectionBlocks, primitive), edge(selectionJoin.id)),
			source: source
		};

		currentBlock = selectionJoin;
		final selected = loadPlace({place: IRPLocal(selectorLocalId), mapping: selectorMapping, mutable: true}, expression.pos,
			"optional-switch-selector-load");
		final selectedCases:Array<HxcIRSwitchCase> = [];
		for (index in 0...caseBlocks.length)
			selectedCases.push({value: IRCInt(Std.string(index)), edge: edge(caseBlocks[index].id)});
		selectionJoin.terminator = {kind: IRTSwitch(selected.id, selectedCases, edge(defaultTarget.id)), source: source};

		currentBlock = dispatchBlock;
		final present:HxcIRResult = {id: nextValueId(), type: IRTBool};
		appendInstruction(present, IRIOUnary("haxe.direct-optional.is-not-null", subjectValue.id, IRIStatic), source, "optional-switch-has-value");
		dispatchBlock.terminator = {kind: IRTBranch(present.id, edge(presentBlock.id), edge(selectionJoin.id)), source: source};
		currentBlock = exitBlock == null ? defaultTarget : exitBlock;
	}

	/**
		Lower a statement switch over String values as ordered equality tests.

		C's native `switch` accepts integers, not strings. Haxe String switches
		compare text values in source order, so the semantic IR evaluates the
		subject once and branches through exact Haxe String comparisons. The later
		control-flow planner may render that graph as readable `if`/`else` C.
	**/
	function lowerStatementStringSwitch(expression:TypedExpr, subject:TypedExpr, subjectMapping:CBodyValueType, cases:Array<TypedSwitchArm>,
			defaultExpression:Null<TypedExpr>):Void {
		final subjectValue = coerce(lowerValue(subject, subjectMapping), subjectMapping, subject.pos, "TSwitch(string-subject)");
		final source = sourceSpan(expression.pos);
		final dispatchBlock = currentBlock;
		final caseBlocks:Array<MutableBodyBlock> = [];
		for (index in 0...cases.length)
			caseBlocks.push(createGeneratedBlock('string-switch-case-$index', source));
		final exhaustiveEnumAbstract = defaultExpression == null && isExhaustiveEnumAbstractSwitch(subject, cases);
		final defaultBlock = defaultExpression == null
			&& !exhaustiveEnumAbstract ? null : createGeneratedBlock("string-switch-default", source);
		final openEnds:Array<MutableBodyBlock> = [];

		for (index in 0...cases.length) {
			currentBlock = caseBlocks[index];
			final cleanupDepth = normalCleanupActionIds.length;
			lowerNestedControlStatement(cases[index].expr);
			if (currentBlock.terminator == null) {
				openEnds.push(currentBlock);
				appendScopedCleanupInstructions(cleanupDepth);
			}
			restoreCleanupDepth(cleanupDepth);
		}
		if (defaultExpression != null && defaultBlock != null) {
			currentBlock = defaultBlock;
			final cleanupDepth = normalCleanupActionIds.length;
			lowerNestedControlStatement(defaultExpression);
			if (currentBlock.terminator == null) {
				openEnds.push(currentBlock);
				appendScopedCleanupInstructions(cleanupDepth);
			}
			restoreCleanupDepth(cleanupDepth);
		} else if (exhaustiveEnumAbstract && defaultBlock != null) {
			defaultBlock.terminator = {kind: IRTUnreachable, source: source};
		}

		final needsExit = defaultExpression == null && !exhaustiveEnumAbstract || openEnds.length > 0;
		final exitBlock = needsExit ? createGeneratedBlock("string-switch-exit", source) : null;
		if (exitBlock != null)
			for (end in openEnds)
				end.terminator = {kind: IRTJump(edge(exitBlock.id)), source: source};
		final defaultTarget = defaultBlock != null ? defaultBlock.id : requireBlock(exitBlock, "string switch without default").id;
		currentBlock = dispatchBlock;
		lowerStringSwitchDispatch(subjectValue, stringSwitchCases(cases, caseBlocks), defaultTarget, source);
		if (exitBlock != null) {
			currentBlock = exitBlock;
		} else if (defaultBlock != null) {
			currentBlock = defaultBlock;
		} else if (caseBlocks.length > 0) {
			currentBlock = caseBlocks[caseBlocks.length - 1];
		} else {
			throw new CBodyEmissionError(("String switch in `" + prepared.irId + "` has no continuation block"));
		}
	}

	function lowerStatementEnumSwitch(expression:TypedExpr, subject:TypedExpr, cases:Array<TypedSwitchArm>, defaultExpression:Null<TypedExpr>):Void {
		final scopedSubject = lowerScopedEnumSwitchSubject(subject, "enum-switch-subject");
		final subjectValue = scopedSubject.value;
		final enumValue = subjectValue.mapping.enumValue();
		if (enumValue == null)
			return unsupported(subject, "TSwitch(enum-subject-lost)");
		if (defaultExpression == null && enumSwitchCoveredCaseCount(cases, enumValue) != enumValue.cases.length) {
			return unsupported(expression, "TSwitch(non-exhaustive-enum-statement-without-default)");
		}
		final exhaustive = enumSwitchCoveredCaseCount(cases, enumValue) == enumValue.cases.length;
		final source = sourceSpan(expression.pos);
		final dispatchBlock = currentBlock;
		final caseBlocks:Array<MutableBodyBlock> = [];
		for (index in 0...cases.length)
			caseBlocks.push(createGeneratedBlock('enum-switch-case-$index', source));
		// Haxe's pattern matcher can retain the source wildcard even after it has
		// expanded every closed enum tag into a case. Any per-case pattern
		// mismatch is already represented inside that case. The outer wildcard is
		// therefore unreachable and HxcIR deliberately omits its default edge.
		final defaultBlock = defaultExpression == null || exhaustive ? null : createGeneratedBlock("enum-switch-default", source);
		final openEnds:Array<MutableBodyBlock> = [];
		for (index in 0...cases.length) {
			currentBlock = caseBlocks[index];
			final cleanupDepth = normalCleanupActionIds.length;
			lowerNestedControlStatement(cases[index].expr);
			if (currentBlock.terminator == null) {
				openEnds.push(currentBlock);
				appendScopedCleanupInstructions(cleanupDepth);
			}
			restoreCleanupDepth(cleanupDepth);
		}
		if (defaultExpression != null && defaultBlock != null) {
			currentBlock = defaultBlock;
			final cleanupDepth = normalCleanupActionIds.length;
			lowerNestedControlStatement(defaultExpression);
			if (currentBlock.terminator == null) {
				openEnds.push(currentBlock);
				appendScopedCleanupInstructions(cleanupDepth);
			}
			restoreCleanupDepth(cleanupDepth);
		}
		final needsExit = openEnds.length > 0;
		final exitBlock = needsExit ? createGeneratedBlock("enum-switch-exit", source) : null;
		if (exitBlock != null)
			for (end in openEnds)
				end.terminator = {kind: IRTJump(edge(exitBlock.id)), source: source};
		dispatchBlock.terminator = {
			kind: IRTTagSwitch(subjectValue.id, enumSwitchCases(cases, caseBlocks, enumValue), defaultBlock == null ? null : edge(defaultBlock.id)),
			source: source
		};
		if (exitBlock != null) {
			currentBlock = exitBlock;
		} else if (defaultBlock != null) {
			currentBlock = defaultBlock;
		} else if (caseBlocks.length > 0) {
			currentBlock = caseBlocks[caseBlocks.length - 1];
		} else {
			throw new CBodyEmissionError(("enum switch in `" + prepared.irId + "` has no continuation block"));
		}
		if (currentBlock.terminator == null)
			appendScopedCleanupInstructions(scopedSubject.cleanupDepth);
		restoreCleanupDepth(scopedSubject.cleanupDepth);
	}

	function lowerValueSwitch(expression:TypedExpr, subject:TypedExpr, cases:Array<TypedSwitchArm>, defaultExpression:Null<TypedExpr>,
			expectedMapping:Null<CBodyValueType>):LoweredValue {
		final enumSubject = enumIndexSubject(subject);
		if (enumSubject != null) {
			return lowerValueEnumSwitch(expression, enumSubject, cases, defaultExpression, expectedMapping);
		}
		final stringMapping = stringSwitchMapping(subject);
		if (stringMapping != null) {
			return lowerValueStringSwitch(expression, subject, stringMapping, cases, defaultExpression, expectedMapping);
		}
		final exhaustiveEnumAbstract = defaultExpression == null && isExhaustiveEnumAbstractSwitch(subject, cases);
		if (defaultExpression == null && !exhaustiveEnumAbstract) {
			return unsupported(expression, "TSwitch(value-without-default)");
		}
		final subjectValue = lowerSwitchSubject(subject);
		final resultMapping = expectedMapping == null ? bodyValueType(expression.t, expression.pos, "TSwitch(result-type)") : expectedMapping;
		switch resultMapping.kind {
			case CBVKPrimitive(_) | CBVKStaticString(_) | CBVKManagedString(_) | CBVKCString | CBVKAggregate(_) | CBVKFunction(_, _):
			case _:
				return unsupported(expression, ("TSwitch(result-type:" + resultMapping.cSpelling + ")"));
		}
		if (resultMapping.irType == IRTVoid) {
			return unsupported(expression, "TSwitch(Void-as-value)");
		}
		final source = sourceSpan(expression.pos);
		final managedStringResult = resultMapping.irType == IRTManagedString;
		final functionResult = resultMapping.kind.match(CBVKFunction(_, _));
		final initialResultId:Null<String> = if (managedStringResult) {
			null;
		} else switch resultMapping.kind {
			case CBVKAggregate(_) | CBVKFunction(_, _): null;
			case _:
				final initialResult:HxcIRResult = {id: nextValueId(), type: resultMapping.irType};
				appendInstruction(initialResult, IRIOConstant(defaultConstant(resultMapping.irType, expression, "TSwitch")), source, "switch-default-result");
				registerDefaultStringRequirement(resultMapping, source, expression.pos);
				initialResult.id;
		};
		final resultLocalId = if (managedStringResult) {
			final localId = declareFlowLocal(resultMapping, source, "switch-managed-result");
			appendInstruction(null, IRIODeclareManagedCarrier(IRPLocal(localId), IRIRuntime("string")), source, "switch-managed-result-declare");
			localId;
		} else if (functionResult) {
			final localId = declareFlowLocal(resultMapping, source, "switch-function-result");
			appendInstruction(null, IRIODeclareUninitialized(IRPLocal(localId)), source, "switch-function-result-declare");
			localId;
		} else {
			createFlowLocal(resultMapping, initialResultId, source, "switch-result");
		}
		final dispatchBlock = currentBlock;
		final caseBlocks:Array<MutableBodyBlock> = [];
		for (index in 0...cases.length) {
			caseBlocks.push(createGeneratedBlock('switch-value-case-$index', source));
		}
		final defaultBlock = createGeneratedBlock("switch-value-default", source);
		final joinBlock = createGeneratedBlock("switch-value-join", source);
		var reachesJoin = false;

		for (index in 0...cases.length) {
			currentBlock = caseBlocks[index];
			final cleanupDepth = normalCleanupActionIds.length;
			final value = lowerValueOrThrow(cases[index].expr, resultMapping, "TSwitch(case-value)");
			if (value != null) {
				final coerced = coerce(value, resultMapping, cases[index].expr.pos, "TSwitch(case-value)");
				if (managedStringResult)
					appendManagedCarrierAcquire(resultLocalId, coerced, resultMapping, null, source, cases[index].expr.pos, "switch-case-acquire");
				else
					appendInstruction(null, IRIOStore(IRPLocal(resultLocalId), coerced.id), source, "switch-case-store");
				appendScopedCleanupInstructions(cleanupDepth);
				currentBlock.terminator = {kind: IRTJump(edge(joinBlock.id)), source: source};
				reachesJoin = true;
			}
			restoreCleanupDepth(cleanupDepth);
		}

		currentBlock = defaultBlock;
		if (defaultExpression == null) {
			currentBlock.terminator = {kind: IRTUnreachable, source: source};
		} else {
			final cleanupDepth = normalCleanupActionIds.length;
			final defaultValue = lowerValueOrThrow(defaultExpression, resultMapping, "TSwitch(default-value)");
			if (defaultValue != null) {
				final coerced = coerce(defaultValue, resultMapping, defaultExpression.pos, "TSwitch(default-value)");
				if (managedStringResult)
					appendManagedCarrierAcquire(resultLocalId, coerced, resultMapping, null, source, defaultExpression.pos, "switch-default-acquire");
				else
					appendInstruction(null, IRIOStore(IRPLocal(resultLocalId), coerced.id), source, "switch-default-store");
				appendScopedCleanupInstructions(cleanupDepth);
				currentBlock.terminator = {kind: IRTJump(edge(joinBlock.id)), source: source};
				reachesJoin = true;
			}
			restoreCleanupDepth(cleanupDepth);
		}

		dispatchBlock.terminator = {
			kind: IRTSwitch(subjectValue.id, switchCases(cases, caseBlocks, requirePrimitive(subjectValue.mapping, expression.pos, "TSwitch(subject)")),
				edge(defaultBlock.id)),
			source: source
		};
		if (!reachesJoin)
			return unsupported(expression, "TSwitch(value-all-arms-terminate)");
		currentBlock = joinBlock;
		if (managedStringResult)
			return moveManagedStringCarrier(resultLocalId, resultMapping, source, "switch-managed-result");
		return loadPlace({place: IRPLocal(resultLocalId), mapping: resultMapping, mutable: true}, expression.pos, "switch-result-load");
	}

	/**
		Lower a value-producing String switch without selecting C syntax early.

		Each arm stores into one result local and rejoins after an ordered String
		comparison chain. A default-free enum-abstract switch is accepted only when
		the declared String constants prove it exhaustive; forged values still
		reach an explicit unreachable edge rather than acquiring an invented value.
	**/
	function lowerValueStringSwitch(expression:TypedExpr, subject:TypedExpr, subjectMapping:CBodyValueType, cases:Array<TypedSwitchArm>,
			defaultExpression:Null<TypedExpr>, expectedMapping:Null<CBodyValueType>):LoweredValue {
		final exhaustiveEnumAbstract = defaultExpression == null && isExhaustiveEnumAbstractSwitch(subject, cases);
		if (defaultExpression == null && !exhaustiveEnumAbstract)
			return unsupported(expression, "TSwitch(string-value-without-default)");
		final subjectValue = coerce(lowerValue(subject, subjectMapping), subjectMapping, subject.pos, "TSwitch(string-subject)");
		final resultMapping = expectedMapping == null ? bodyValueType(expression.t, expression.pos, "TSwitch(string-result-type)") : expectedMapping;
		switch resultMapping.kind {
			case CBVKPrimitive(_) | CBVKStaticString(_) | CBVKManagedString(_) | CBVKCString | CBVKAggregate(_):
			case _:
				return unsupported(expression, ("TSwitch(string-result-type:" + resultMapping.cSpelling + ")"));
		}
		if (resultMapping.irType == IRTVoid)
			return unsupported(expression, "TSwitch(string-Void-as-value)");
		final source = sourceSpan(expression.pos);
		final managedStringResult = resultMapping.irType == IRTManagedString;
		final initialResultId:Null<String> = if (managedStringResult) {
			null;
		} else switch resultMapping.kind {
			case CBVKAggregate(_): null;
			case _:
				final initialResult:HxcIRResult = {id: nextValueId(), type: resultMapping.irType};
				appendInstruction(initialResult, IRIOConstant(defaultConstant(resultMapping.irType, expression, "TSwitch(string)")), source,
					"string-switch-default-result");
				registerDefaultStringRequirement(resultMapping, source, expression.pos);
				initialResult.id;
		};
		final resultLocalId = if (managedStringResult) {
			final localId = declareFlowLocal(resultMapping, source, "string-switch-managed-result");
			appendInstruction(null, IRIODeclareManagedCarrier(IRPLocal(localId), IRIRuntime("string")), source, "string-switch-managed-result-declare");
			localId;
		} else {
			createFlowLocal(resultMapping, initialResultId, source, "string-switch-result");
		}
		final dispatchBlock = currentBlock;
		final caseBlocks:Array<MutableBodyBlock> = [];
		for (index in 0...cases.length)
			caseBlocks.push(createGeneratedBlock('string-switch-value-case-$index', source));
		final defaultBlock = createGeneratedBlock("string-switch-value-default", source);
		final joinBlock = createGeneratedBlock("string-switch-value-join", source);
		var reachesJoin = false;

		for (index in 0...cases.length) {
			currentBlock = caseBlocks[index];
			final cleanupDepth = normalCleanupActionIds.length;
			final value = lowerValueOrThrow(cases[index].expr, resultMapping, "TSwitch(string-case-value)");
			if (value != null) {
				final coerced = coerce(value, resultMapping, cases[index].expr.pos, "TSwitch(string-case-value)");
				if (managedStringResult)
					appendManagedCarrierAcquire(resultLocalId, coerced, resultMapping, null, source, cases[index].expr.pos, "string-switch-case-acquire");
				else
					appendInstruction(null, IRIOStore(IRPLocal(resultLocalId), coerced.id), source, "string-switch-case-store");
				appendScopedCleanupInstructions(cleanupDepth);
				currentBlock.terminator = {kind: IRTJump(edge(joinBlock.id)), source: source};
				reachesJoin = true;
			}
			restoreCleanupDepth(cleanupDepth);
		}

		currentBlock = defaultBlock;
		if (defaultExpression == null) {
			currentBlock.terminator = {kind: IRTUnreachable, source: source};
		} else {
			final cleanupDepth = normalCleanupActionIds.length;
			final defaultValue = lowerValueOrThrow(defaultExpression, resultMapping, "TSwitch(string-default-value)");
			if (defaultValue != null) {
				final coerced = coerce(defaultValue, resultMapping, defaultExpression.pos, "TSwitch(string-default-value)");
				if (managedStringResult)
					appendManagedCarrierAcquire(resultLocalId, coerced, resultMapping, null, source, defaultExpression.pos, "string-switch-default-acquire");
				else
					appendInstruction(null, IRIOStore(IRPLocal(resultLocalId), coerced.id), source, "string-switch-default-store");
				appendScopedCleanupInstructions(cleanupDepth);
				currentBlock.terminator = {kind: IRTJump(edge(joinBlock.id)), source: source};
				reachesJoin = true;
			}
			restoreCleanupDepth(cleanupDepth);
		}

		currentBlock = dispatchBlock;
		lowerStringSwitchDispatch(subjectValue, stringSwitchCases(cases, caseBlocks), defaultBlock.id, source);
		if (!reachesJoin)
			return unsupported(expression, "TSwitch(string-value-all-arms-terminate)");
		currentBlock = joinBlock;
		if (managedStringResult)
			return moveManagedStringCarrier(resultLocalId, resultMapping, source, "string-switch-managed-result");
		return loadPlace({place: IRPLocal(resultLocalId), mapping: resultMapping, mutable: true}, expression.pos, "string-switch-result-load");
	}

	function lowerValueEnumSwitch(expression:TypedExpr, subject:TypedExpr, cases:Array<TypedSwitchArm>, defaultExpression:Null<TypedExpr>,
			expectedMapping:Null<CBodyValueType>):LoweredValue {
		final scopedSubject = lowerScopedEnumSwitchSubject(subject, "enum-value-switch-subject");
		final subjectValue = scopedSubject.value;
		final enumValue = subjectValue.mapping.enumValue();
		if (enumValue == null)
			return unsupported(subject, "TSwitch(enum-subject-lost)");
		if (defaultExpression == null && enumSwitchCoveredCaseCount(cases, enumValue) != enumValue.cases.length) {
			return unsupported(expression, "TSwitch(non-exhaustive-enum-value-without-default)");
		}
		final exhaustive = enumSwitchCoveredCaseCount(cases, enumValue) == enumValue.cases.length;
		final resultMapping = expectedMapping == null ? bodyValueType(expression.t, expression.pos, "TSwitch(enum-result-type)") : expectedMapping;
		final managedStringResult = resultMapping.irType == IRTManagedString;
		if (!managedStringResult)
			requirePrimitive(resultMapping, expression.pos, "TSwitch(enum-result-type)");
		if (resultMapping.irType == IRTVoid)
			return unsupported(expression, "TSwitch(enum-Void-as-value)");
		final source = sourceSpan(expression.pos);
		final resultLocalId = if (managedStringResult) {
			final localId = declareFlowLocal(resultMapping, source, "enum-switch-managed-result");
			appendInstruction(null, IRIODeclareManagedCarrier(IRPLocal(localId), IRIRuntime("string")), source, "enum-switch-managed-result-declare");
			localId;
		} else {
			final initialResult:HxcIRResult = {id: nextValueId(), type: resultMapping.irType};
			appendInstruction(initialResult, IRIOConstant(defaultConstant(resultMapping.irType, expression, "TSwitch(enum)")), source,
				"enum-switch-default-result");
			registerDefaultStringRequirement(resultMapping, source, expression.pos);
			createFlowLocal(resultMapping, initialResult.id, source, "enum-switch-result");
		}
		final dispatchBlock = currentBlock;
		final caseBlocks:Array<MutableBodyBlock> = [];
		for (index in 0...cases.length)
			caseBlocks.push(createGeneratedBlock('enum-switch-value-case-$index', source));
		// A wildcard left behind by Haxe's pattern expansion has no outer tag to
		// receive when the explicit cases already cover the closed enum. Nested
		// pattern failures remain in their owning case blocks.
		final defaultBlock = defaultExpression == null || exhaustive ? null : createGeneratedBlock("enum-switch-value-default", source);
		final joinBlock = createGeneratedBlock("enum-switch-value-join", source);
		var reachesJoin = false;
		for (index in 0...cases.length) {
			currentBlock = caseBlocks[index];
			final cleanupDepth = normalCleanupActionIds.length;
			final value = lowerValueOrThrow(cases[index].expr, resultMapping, "TSwitch(enum-case-value)");
			if (value != null) {
				final coerced = coerce(value, resultMapping, cases[index].expr.pos, "TSwitch(enum-case-value)");
				if (managedStringResult)
					appendManagedCarrierAcquire(resultLocalId, coerced, resultMapping, null, source, cases[index].expr.pos, "enum-switch-case-acquire");
				else
					appendInstruction(null, IRIOStore(IRPLocal(resultLocalId), coerced.id), source, "enum-switch-case-store");
				appendScopedCleanupInstructions(cleanupDepth);
				currentBlock.terminator = {kind: IRTJump(edge(joinBlock.id)), source: source};
				reachesJoin = true;
			}
			restoreCleanupDepth(cleanupDepth);
		}
		if (defaultExpression != null && defaultBlock != null) {
			currentBlock = defaultBlock;
			final cleanupDepth = normalCleanupActionIds.length;
			final defaultValue = lowerValueOrThrow(defaultExpression, resultMapping, "TSwitch(enum-default-value)");
			if (defaultValue != null) {
				final coerced = coerce(defaultValue, resultMapping, defaultExpression.pos, "TSwitch(enum-default-value)");
				if (managedStringResult)
					appendManagedCarrierAcquire(resultLocalId, coerced, resultMapping, null, source, defaultExpression.pos, "enum-switch-default-acquire");
				else
					appendInstruction(null, IRIOStore(IRPLocal(resultLocalId), coerced.id), source, "enum-switch-default-store");
				appendScopedCleanupInstructions(cleanupDepth);
				currentBlock.terminator = {kind: IRTJump(edge(joinBlock.id)), source: source};
				reachesJoin = true;
			}
			restoreCleanupDepth(cleanupDepth);
		}
		dispatchBlock.terminator = {
			kind: IRTTagSwitch(subjectValue.id, enumSwitchCases(cases, caseBlocks, enumValue), defaultBlock == null ? null : edge(defaultBlock.id)),
			source: source
		};
		if (!reachesJoin)
			return unsupported(expression, "TSwitch(enum-value-all-arms-terminate)");
		currentBlock = joinBlock;
		appendScopedCleanupInstructions(scopedSubject.cleanupDepth);
		restoreCleanupDepth(scopedSubject.cleanupDepth);
		if (managedStringResult)
			return moveManagedStringCarrier(resultLocalId, resultMapping, source, "enum-switch-managed-result");
		return loadPlace({place: IRPLocal(resultLocalId), mapping: resultMapping, mutable: true}, expression.pos, "enum-switch-result-load");
	}

	/**
	 * Give a direct fresh enum subject one owner for exactly the matching region.
	 *
	 * Haxe normally introduces a local when a pattern reads a payload, and that
	 * local already owns the value. When every payload is ignored, however, the
	 * optimizer can expose `enumIndex(makeResult())` directly. The compiler must
	 * not leak that fresh result merely because the shorter typed-tree shape has
	 * no source local. This helper records the cleanup depth before evaluating the
	 * subject and materializes an owner only when the result is fresh and managed.
	 *
	 * The caller must release the scope with `appendScopedCleanupInstructions`
	 * followed by `restoreCleanupDepth` after its final tag or payload use. An
	 * early return or throw automatically includes the still-active owner in its
	 * cleanup path.
	 */
	function lowerScopedEnumSwitchSubject(expression:TypedExpr, role:String):CBodyScopedEnumSubject {
		final cleanupDepth = normalCleanupActionIds.length;
		final value = lowerEnumSwitchSubject(expression);
		return {
			value: stabilizeFreshManagedEnum(value, expression.pos, role),
			cleanupDepth: cleanupDepth
		};
	}

	function lowerEnumSwitchSubject(expression:TypedExpr):LoweredValue {
		return lowerRequiredEnumValue(expression, "TSwitch(enum-subject-type)", "TSwitch(enum-subject-not-enum)", "optional-enum-switch");
	}

	/**
		Lower an enum use that requires a present value, including `Null<Enum>`.

		Haxe's typed tree keeps the nullable wrapper on pattern-match subjects and
		payload receivers. This helper gives both operations the same checked unwrap
		instead of letting either operation read a missing C payload.
	**/
	function lowerRequiredEnumValue(expression:TypedExpr, typeNode:String, notEnumDiagnostic:String, role:String):LoweredValue {
		final mapping = bodyValueType(expression.t, expression.pos, typeNode);
		final optional = mapping.optionalValue();
		if (optional != null && optional.payload.enumValue() != null) {
			// Haxe keeps the declared `Null<Enum>` type on the switch subject even
			// when source control flow has already excluded `null`, for example in
			// `value == null ? fallback : switch value { ... }`. Preserve safety in
			// HxcIR instead of assuming that source-level narrowing survived: check
			// the presence flag, then expose the enum payload to tag dispatch. The
			// null-check coalescer can remove a repeated check only when dominance
			// proves an earlier check covers this exact value.
			final nullable = coerce(lowerValue(expression, mapping), mapping, expression.pos, '$role:nullable-value');
			final source = sourceSpan(expression.pos);
			appendInstruction(null, IRIONullCheck(nullable.id, IRNCPCheckedAbort(Std.string(context.profile), Std.string(context.buildMode))), source,
				'$role-null-check');
			final unwrapped:HxcIRResult = {id: nextValueId(), type: optional.payload.irType};
			appendInstruction(unwrapped, IRIOConvert(nullable.id, IRCNullableUnwrap, optional.payload.irType, IRIStatic, null), source, '$role-unwrap');
			registerValueTemporary(unwrapped.id, "optional-enum-payload");
			return {id: unwrapped.id, type: unwrapped.type, mapping: optional.payload};
		}
		if (mapping.enumValue() == null)
			unsupported(expression, notEnumDiagnostic);
		return coerce(lowerValue(expression, mapping), mapping, expression.pos, '$role:value');
	}

	function enumSwitchCases(cases:Array<TypedSwitchArm>, blocks:Array<MutableBodyBlock>, value:CPreparedBodyEnumInstance):Array<HxcIRTagSwitchCase> {
		final result:Array<HxcIRTagSwitchCase> = [];
		for (index in 0...cases.length) {
			for (caseValue in cases[index].values) {
				result.push({tagName: enumSwitchCase(caseValue, value).name, edge: edge(blocks[index].id)});
			}
		}
		return result;
	}

	function enumSwitchCoveredCaseCount(cases:Array<TypedSwitchArm>, value:CPreparedBodyEnumInstance):Int {
		final names:Map<String, Bool> = [];
		for (item in cases)
			for (caseValue in item.values)
				names.set(enumSwitchCase(caseValue, value).name, true);
		return [for (_ in names.keys()) 1].length;
	}

	function enumSwitchCase(expression:TypedExpr, value:CPreparedBodyEnumInstance):CPreparedBodyEnumCase {
		final index = switch expression.expr {
			case TConst(TInt(tagValue)): tagValue;
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): return enumSwitchCase(inner, value);
			case _: return unsupported(expression, ("TSwitch(enum-case=" + (nodeName(expression)) + ":requires-compiler-tag-index)"));
		};
		for (tagCase in value.cases)
			if (tagCase.tagValue == index)
				return tagCase;
		return unsupported(expression, ("TSwitch(enum-case-index=" + index + ":outside-" + value.haxePath + ")"));
	}

	static function enumIndexSubject(expression:TypedExpr):Null<TypedExpr> {
		return switch expression.expr {
			case TEnumIndex(value): value;
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): enumIndexSubject(inner);
			case _: null;
		};
	}

	/** Return the preserved String representation when this switch needs text comparison. */
	function stringSwitchMapping(expression:TypedExpr):Null<CBodyValueType> {
		final mapping = bodyValueType(expression.t, expression.pos, "TSwitch(subject-type)");
		return (mapping.irType == IRTString || mapping.irType == IRTManagedString)
			&& mapping.staticStringIdentity() != null ? mapping : null;
	}

	/** Flatten source arms while retaining the block shared by comma-separated patterns. */
	function stringSwitchCases(cases:Array<TypedSwitchArm>, blocks:Array<MutableBodyBlock>):Array<CBodyStringSwitchDispatchCase> {
		final result:Array<CBodyStringSwitchDispatchCase> = [];
		for (index in 0...cases.length) {
			for (value in cases[index].values) {
				result.push({
					value: stringSwitchConstant(value),
					targetBlockId: blocks[index].id,
					source: sourceSpan(value.pos),
					position: value.pos
				});
			}
		}
		return result;
	}

	/**
		Build the ordered comparison chain shared by statement and value switches.

		The subject is already an HxcIR value, so it is evaluated exactly once.
		Each String literal carries the existing non-null proof used by ordinary
		String equality. A `null` pattern instead asks the nullable String carrier
		whether it is missing; neither path compares C pointers.

		Comma-separated patterns share one Haxe arm. Their comparisons first join
		through a Boolean carrier, then branch to the shared body exactly once. A
		plain chain in which every successful comparison jumps directly to that body
		would form a directed graph with a shared internal target; a structured C
		`if` tree would then have to duplicate the body or introduce a `goto`.
	**/
	function lowerStringSwitchDispatch(subject:LoweredValue, cases:Array<CBodyStringSwitchDispatchCase>, defaultTarget:String, source:HxcSourceSpan):Void {
		if (cases.length == 0) {
			currentBlock.terminator = {kind: IRTJump(edge(defaultTarget)), source: source};
			return;
		}
		// HxcIR values are block-local. Keep the once-evaluated subject in one
		// automatic local so every later comparison block performs an ordinary
		// validated load instead of reaching across a control-flow boundary.
		final subjectLocalId = createFlowLocal(subject.mapping, subject.id, source, "string-switch-subject");
		var index = 0;
		while (index < cases.length) {
			final first = cases[index];
			var end = index + 1;
			while (end < cases.length && cases[end].targetBlockId == first.targetBlockId)
				end++;
			final nextBlock = end == cases.length ? null : createGeneratedBlock('string-switch-compare-$end', source);
			final nextTarget = nextBlock == null ? defaultTarget : nextBlock.id;
			if (end == index + 1) {
				final matched = lowerStringSwitchComparison(subjectLocalId, subject, first);
				currentBlock.terminator = {kind: IRTBranch(matched.id, edge(first.targetBlockId), edge(nextTarget)), source: first.source};
			} else {
				lowerGroupedStringSwitchPatterns(subjectLocalId, subject, cases, index, end, first.targetBlockId, nextTarget, source);
			}
			if (nextBlock != null)
				currentBlock = nextBlock;
			index = end;
		}
	}

	/**
		Compare one staged String subject with one closed switch pattern.

		The result is block-local HxcIR `Bool`. Callers must consume it in the same
		block or copy it into a flow local before creating another block.
	**/
	function lowerStringSwitchComparison(subjectLocalId:String, subject:LoweredValue, item:CBodyStringSwitchDispatchCase):HxcIRResult {
		final comparisonSubject = loadPlace({
			place: IRPLocal(subjectLocalId),
			mapping: subject.mapping,
			mutable: false
		}, item.position, "string-switch-subject-load");
		final matched:HxcIRResult = {id: nextValueId(), type: IRTBool};
		switch item.value {
			case CBSSCNull:
				appendInstruction(matched, IRIOUnary("haxe.string.is-null", comparisonSubject.id, IRIStatic), item.source, "string-switch-null-match");
			case CBSSCText(text):
				final byteLength = HxcUtf8.byteLength(text);
				if (byteLength == null)
					unsupportedAt(item.position, "TSwitch(String-case-malformed-Unicode-literal)");
				final literal:HxcIRResult = {id: nextValueId(), type: subject.mapping.irType};
				appendInstruction(literal, IRIOConstant(IRCString(text, byteLength)), item.source, "string-switch-literal");
				runtimeRequirements.push(new CBodyRuntimeRequirement("string-literal", "static-value", subject.mapping.cSpelling, item.source, item.position,
					"direct-string-value"));
				appendInstruction(matched, IRIOBinary("haxe.string.equal.right-non-null", comparisonSubject.id, literal.id, IRIStatic), item.source,
					"string-switch-text-match");
		}
		registerValueTemporary(matched.id, "string-switch-match");
		return matched;
	}

	/**
		Reduce comma-separated String patterns to one structured arm decision.

		Each successful comparison owns a tiny, unique block that records `true`.
		All successes and the final miss then meet at one join, which is the only
		block allowed to branch into the shared Haxe arm. This preserves source-order
		comparisons while keeping the later C tree single-entry and single-owner.
	**/
	function lowerGroupedStringSwitchPatterns(subjectLocalId:String, subject:LoweredValue, cases:Array<CBodyStringSwitchDispatchCase>, start:Int, end:Int,
			matchedTarget:String, missedTarget:String, source:HxcSourceSpan):Void {
		final boolMapping = CBodyValueType.primitive(primitiveMapping(Context.getType("Bool"), cases[start].position, "TSwitch(String-group-result-type)"));
		final initial:HxcIRResult = {id: nextValueId(), type: IRTBool};
		appendInstruction(initial, IRIOConstant(IRCBool(false)), source, "string-switch-group-default");
		final matchedLocalId = createFlowLocal(boolMapping, initial.id, source, "string-switch-group-result");
		final joinBlock = createGeneratedBlock('string-switch-group-join-$start', source);
		var patternIndex = start;
		while (patternIndex < end) {
			final item = cases[patternIndex];
			final matched = lowerStringSwitchComparison(subjectLocalId, subject, item);
			final matchedBlock = createGeneratedBlock('string-switch-group-match-$patternIndex', item.source);
			final nextComparison = patternIndex + 1 < end ? createGeneratedBlock(("string-switch-group-compare-" + (patternIndex + 1)), source) : null;
			currentBlock.terminator = {
				kind: IRTBranch(matched.id, edge(matchedBlock.id), edge(nextComparison == null ? joinBlock.id : nextComparison.id)),
				source: item.source
			};
			currentBlock = matchedBlock;
			final yes:HxcIRResult = {id: nextValueId(), type: IRTBool};
			appendInstruction(yes, IRIOConstant(IRCBool(true)), item.source, "string-switch-group-matched");
			appendInstruction(null, IRIOStore(IRPLocal(matchedLocalId), yes.id), item.source, "string-switch-group-store");
			currentBlock.terminator = {kind: IRTJump(edge(joinBlock.id)), source: item.source};
			if (nextComparison != null)
				currentBlock = nextComparison;
			patternIndex++;
		}
		currentBlock = joinBlock;
		final matched = loadPlace({place: IRPLocal(matchedLocalId), mapping: boolMapping, mutable: true}, cases[start].position, "string-switch-group-load");
		currentBlock.terminator = {kind: IRTBranch(matched.id, edge(matchedTarget), edge(missedTarget)), source: source};
	}

	/** Read one compile-time String or null pattern without erasing nominal aliases. */
	function stringSwitchConstant(expression:TypedExpr, depth:Int = 0):CBodyStringSwitchConstant {
		if (depth > 8)
			return unsupported(expression, "TSwitch(String-case-alias-depth)");
		return switch expression.expr {
			case TConst(TString(value)): CBSSCText(value);
			case TConst(TNull): CBSSCNull;
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): stringSwitchConstant(inner, depth + 1);
			case TField(_, FStatic(_, field)):
				final value = field.get().expr();
				value == null ? unsupported(expression, "TSwitch(String-case-static-without-value)") : stringSwitchConstant(value, depth + 1);
			case _: unsupported(expression, ("TSwitch(String-case=" + (nodeName(expression)) + ":requires-typed-constant)"));
		};
	}

	function lowerSwitchSubject(expression:TypedExpr):LoweredValue {
		// `enum abstract Choice(Int)` is a closed Haxe type whose runtime value is
		// still an ordinary Int. Ask the shared body-type planner for that proven
		// representation instead of requiring the source type itself to be a core
		// primitive. This is the same abstraction-preserving rule used for locals,
		// parameters, record fields, and switch results.
		final bodyType = bodyValueType(expression.t, expression.pos, "TSwitch(subject-type)");
		final mapping = requirePrimitive(bodyType, expression.pos, "TSwitch(subject-type)");
		switch mapping.irType {
			case IRTBool | IRTInt(_, _):
			case _:
				unsupported(expression, ("TSwitch(non-integral-subject:" + mapping.cSpelling + ")"));
		}
		return coerce(lowerValue(expression, bodyType), bodyType, expression.pos, "TSwitch(subject)");
	}

	function switchCases(cases:Array<TypedSwitchArm>, blocks:Array<MutableBodyBlock>, mapping:CPrimitiveTypeMapping):Array<HxcIRSwitchCase> {
		final result:Array<HxcIRSwitchCase> = [];
		for (index in 0...cases.length) {
			for (value in cases[index].values) {
				result.push({value: switchConstant(value, mapping), edge: edge(blocks[index].id)});
			}
		}
		return result;
	}

	function switchConstant(expression:TypedExpr, mapping:CPrimitiveTypeMapping):HxcIRConstant {
		return switch expression.expr {
			case TConst(TInt(value)):
				switch mapping.irType {
					case IRTInt(_, _): IRCInt(Std.string(value));
					case _: unsupported(expression, "TSwitch(integer-case-for-non-integer-subject)");
				}
			case TConst(TBool(value)):
				mapping.irType == IRTBool ? IRCBool(value) : unsupported(expression, "TSwitch(boolean-case-for-non-Bool-subject)");
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _):
				switchConstant(inner, mapping);
			case _:
				unsupported(expression, ("TSwitch(case=" + (nodeName(expression)) + ":requires-typed-primitive-constant)"));
		};
	}

	function lowerBooleanCondition(expression:TypedExpr, owner:String):LoweredValue {
		final sourceMapping = bodyValueType(expression.t, expression.pos, '$owner(condition-type)');
		final sourceOptional = sourceMapping.optionalValue();
		final boolType = if (sourceMapping.irType == IRTBool) {
			sourceMapping;
		} else if (sourceOptional != null && sourceOptional.payload.irType == IRTBool) {
			sourceOptional.payload;
		} else {
			unsupported(expression, '$owner(non-Bool-condition)');
		};
		return coerce(lowerValue(expression, sourceMapping), boolType, expression.pos, '$owner(condition)');
	}

	function loopControl(breakTargetBlockId:String, continueTargetBlockId:String, cleanupDepth:Int):LoopControlTargets
		return {
			breakTargetBlockId: breakTargetBlockId,
			continueTargetBlockId: continueTargetBlockId,
			cleanupDepth: cleanupDepth,
			exceptionDepth: runtimeExceptionRegionIds.length,
			usedBreak: false,
			usedContinue: false
		};

	function lowerValueBlock(expression:TypedExpr, expressions:Array<TypedExpr>, expectedMapping:Null<CBodyValueType>):LoweredValue {
		if (expressions.length == 0) {
			return unsupported(expression, "TBlock(empty-as-value)");
		}
		final lastIndex = expressions.length - 1;
		lowerStatementSequence(expressions, lastIndex);
		return lowerValue(expressions[lastIndex], expectedMapping);
	}

	/**
		Lower one value-producing branch that may instead end in an uncaught throw.

		A Haxe `throw` has the bottom type: it can appear where any value was
		expected because control never reaches that value's consumer. Returning
		`null` here means the current HxcIR block already has a throw terminator;
		the enclosing `if` or `switch` must therefore omit its result store and
		join edge. This is control-flow state, not a nullable Haxe value.
	**/
	function lowerValueOrThrow(expression:TypedExpr, expectedMapping:CBodyValueType, owner:String):Null<LoweredValue> {
		if (!isTerminalThrowExpression(expression))
			return lowerValue(expression, expectedMapping);
		switch expression.expr {
			case TThrow(value):
				lowerThrow(expression, value);
				return null;
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _):
				return lowerValueOrThrow(inner, expectedMapping, owner);
			case TBlock(expressions):
				if (expressions.length == 0)
					return unsupported(expression, '$owner:empty-terminating-block');
				final lastIndex = expressions.length - 1;
				lowerStatementSequence(expressions, lastIndex);
				return lowerValueOrThrow(expressions[lastIndex], expectedMapping, owner);
			case _:
				return unsupported(expression, '$owner:terminal-throw-shape-lost');
		}
	}

	/** Recognize wrappers and value blocks whose final operation is `throw`. */
	static function isTerminalThrowExpression(expression:TypedExpr):Bool {
		return switch expression.expr {
			case TThrow(_): true;
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): isTerminalThrowExpression(inner);
			case TBlock(expressions): expressions.length > 0 && isTerminalThrowExpression(expressions[expressions.length - 1]);
			case _: false;
		};
	}

	function lowerConstant(expression:TypedExpr, constant:TConstant, expectedMapping:Null<CBodyValueType>):LoweredValue {
		if (expectedMapping != null && expectedMapping.isCString()) {
			return switch constant {
				case TString(value): lowerCStringConstant(expression, value);
				case _: unsupported(expression, ("" + (nodeName(expression)) + ":requires-static-C-string-literal"));
			};
		}
		if (constant == TThis) {
			final self = selfValue;
			if (self == null)
				return unsupported(expression, "TThis(outside-constructor)");
			return expectedMapping == null ? self : coerce(self, expectedMapping, expression.pos, "TThis(contextual-type)");
		}
		if (constant == TNull) {
			final mapping = expectedMapping == null ? bodyValueType(expression.t, expression.pos, "TConst(TNull:type)") : expectedMapping;
			// A Dynamic null is a boxed value, not a plain C null.
			if (mapping.kind == CBVKDynamic)
				return lowerDynamicBox(expression);
			if (!mapping.hasExactNullCarrier() && mapping.optionalValue() == null)
				return unsupported(expression, "TConst(TNull:requires-nullable-reference-or-direct-optional-context)");
			final result:HxcIRResult = {id: nextValueId(), type: mapping.irType};
			appendInstruction(result, IRIOConstant(IRCNull), sourceSpan(expression.pos),
				mapping.optionalValue() == null ? "null-reference" : "null-direct-optional");
			final optional = mapping.optionalValue();
			if (optional != null && optional.managedLifetime)
				freshManagedOptionalValueIds.set(result.id, true);
			return {id: result.id, type: result.type, mapping: mapping};
		}
		if (constant.match(TString(_))) {
			final mapping = expectedMapping == null ? bodyValueType(expression.t, expression.pos, "TConst(TString:type)") : expectedMapping;
			if (mapping.staticStringIdentity() == null)
				return unsupported(expression, ("TConst(TString:context-is-not-static-String-view:" + mapping.cSpelling + ")"));
			final text = switch constant {
				case TString(value): value;
				case _: throw new CBodyEmissionError("matched String constant changed before lowering");
			};
			final byteLength = HxcUtf8.byteLength(text);
			if (byteLength == null)
				return unsupported(expression, "TConst(TString:malformed-Unicode-literal)");
			final result:HxcIRResult = {id: nextValueId(), type: mapping.irType};
			final source = sourceSpan(expression.pos);
			appendInstruction(result, IRIOConstant(IRCString(text, byteLength)), source, "static-string-literal");
			runtimeRequirements.push(new CBodyRuntimeRequirement("string-literal", "static-value", mapping.cSpelling, source, expression.pos,
				"direct-string-value"));
			return {id: result.id, type: result.type, mapping: mapping};
		}
		final inferredMapping = primitiveMapping(expression.t, expression.pos, nodeName(expression));
		final expectedPrimitive = if (expectedMapping == null) {
			null;
		} else {
			final direct = expectedMapping.primitiveMapping();
			final optional = expectedMapping.optionalValue();
			direct != null ? direct : optional == null ? null : optional.payload.primitiveMapping();
		};
		final mapping = contextualConstantMapping(constant, inferredMapping, expectedPrimitive);
		final type = mapping.irType;
		final value:HxcIRConstant = switch constant {
			case TInt(value):
				requireConstantType(type, expression, "integer", valueType -> switch valueType {
					case IRTInt(_, _): true;
					case _: false;
				});
				if (!integerConstantFits(value, type))
					unsupported(expression, ("TConst(integer-out-of-range:" + value + ":" + mapping.cSpelling + ")"));
				IRCInt(Std.string(value));
			case TFloat(value):
				requireConstantType(type, expression, "floating", valueType -> switch valueType {
					case IRTFloat(64): true;
					case _: false;
				});
				IRCFloat(canonicalFloat(value, expression));
			case TBool(value):
				requireConstantType(type, expression, "boolean", valueType -> valueType == IRTBool);
				IRCBool(value);
			case TString(_) | TNull | TThis | TSuper:
				unsupported(expression, nodeName(expression));
		};
		final result:HxcIRResult = {id: nextValueId(), type: mapping.irType};
		appendInstruction(result, IRIOConstant(value), sourceSpan(expression.pos), "constant");
		return {id: result.id, type: result.type, mapping: CBodyValueType.primitive(mapping)};
	}

	static function integerConstantFits(value:Int, type:HxcIRTypeRef):Bool {
		return switch type {
			case IRTInt(width, signed):
				if (width >= 32) {
					signed
					|| value >= 0;
				} else if (signed) {
					final limit = 1 << (width - 1);
					value >= -limit && value < limit;
				} else {
					value >= 0 && value < (1 << width)
					;
				}
			case _: false;
		};
	}

	static function contextualConstantMapping(constant:TConstant, inferred:CPrimitiveTypeMapping, expected:Null<CPrimitiveTypeMapping>):CPrimitiveTypeMapping {
		if (expected == null) {
			return inferred;
		}
		return switch constant {
			case TInt(_):
				switch inferred.irType {
					case IRTInt(_, _):
						switch expected.irType {
							case IRTInt(_, _): expected;
							case _: inferred;
						}
					case _: inferred;
				}
			case _: inferred;
		};
	}

	/** Load a captured address in the current block, then expose its typed place. */
	function lowerCapturedPlace(binding:CapturedPlaceBinding, position:Position, sourceName:String):LoweredPlace {
		final pointer = loadPlace({
			place: IRPLocal(binding.pointerLocalId),
			mapping: binding.pointerMapping,
			mutable: false
		}, position, 'closure-capture-address-load:$sourceName');
		return {
			place: IRPDereference(pointer.id),
			mapping: binding.valueMapping,
			mutable: binding.mutable
		};
	}

	/** Resolve only the stable local spellings admitted by the borrow planner. */
	function mutableAggregateIdentity(expression:TypedExpr):Null<MutableAggregateIdentityBinding>
		return switch expression.expr {
			case TLocal(variable): mutableAggregateIdentitiesByCompilerId.get(variable.id);
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): mutableAggregateIdentity(inner);
			case _: null;
		};

	/** Return the authored record type carried by one identity binding. */
	static function mutableAggregateIdentityMapping(binding:MutableAggregateIdentityBinding):CBodyValueType
		return switch binding {
			case MAIBOwned(_, mapping) | MAIBBorrowed(_, mapping): mapping;
		};

	/** Return the one addressable HxcIR place for an identity binding. */
	static function mutableAggregateIdentityPlace(binding:MutableAggregateIdentityBinding):HxcIRPlace
		return switch binding {
			case MAIBOwned(place, _): place;
			case MAIBBorrowed(pointerValueId, _): IRPDereference(pointerValueId);
		};

	function lowerLocal(expression:TypedExpr, variable:TVar):LoweredValue {
		final mutableAggregate = mutableAggregateIdentitiesByCompilerId.get(variable.id);
		if (mutableAggregate != null)
			return loadPlace({
				place: mutableAggregateIdentityPlace(mutableAggregate),
				mapping: mutableAggregateIdentityMapping(mutableAggregate),
				mutable: false
			}, expression.pos, ("mutable-record-identity-load:" + variable.name));
		final shadow = parameterShadowPlaces.get(variable.id);
		if (shadow != null)
			return loadPlace(shadow, expression.pos,
				directMutableParameterIds.exists(variable.id) ? ("mutable-parameter-load:" + variable.name) : ("stack-closure-captured-parameter-load:"
					+ variable.name));
		final parameter = parameterValuesByCompilerId.get(variable.id);
		if (parameter != null) {
			return parameter;
		}
		final capture = capturedPlacesByCompilerId.get(variable.id);
		if (capture != null) {
			final place = lowerCapturedPlace(capture, expression.pos, variable.name);
			final value = loadPlace(place, expression.pos, ("closure-capture-load:" + variable.name));
			if (capture.valueMapping.classValue() != null)
				borrowedReferenceValueIds.set(value.id, true);
			return value;
		}
		final collection = collectionBindingsByCompilerId.get(variable.id);
		if (collection != null) {
			switch collection.kind {
				case BCKSpan(mutable):
					final mapping = CBodyValueType.span(collection.element, mutable);
					final result:HxcIRResult = {id: nextValueId(), type: mapping.irType};
					appendInstruction(result, IRIOLoad(IRPLocal(collection.localId)), sourceSpan(expression.pos), "load-span-borrow");
					return {id: result.id, type: result.type, mapping: mapping};
				case BCKFixedArray(_):
					return unsupported(expression, ("TLocal(" + variable.name + ":fixed-array-value-escape)"));
			}
		}
		final localId = localIdsByCompilerId.get(variable.id);
		if (localId == null) {
			return unsupported(expression, ("TLocal(" + variable.name + ":outside-admitted-body)"));
		}
		final mapping = localTypesByCompilerId.get(variable.id);
		if (mapping == null) {
			return unsupported(expression, ("TLocal(" + variable.name + ":missing-admitted-type)"));
		}
		final managedCarrier = managedFlowCarriersByCompilerId.get(variable.id);
		if (managedCarrier != null) {
			final materializedLocalId = materializedManagedFlowCarrierLocalIds.get(variable.id);
			if (materializedLocalId != null)
				return loadPlace({place: IRPLocal(materializedLocalId), mapping: managedCarrier.mapping, mutable: false}, expression.pos,
					"managed-flow-owner-load");
			if (movedManagedFlowCarrierIds.exists(variable.id))
				return unsupported(expression, ("TLocal(" + variable.name + ":managed-flow-carrier-read-after-move)"));
			return materializeManagedFlowCarrier(variable.id, managedCarrier, expression.pos);
		}
		final result:HxcIRResult = {id: nextValueId(), type: mapping.irType};
		appendInstruction(result, IRIOLoad(IRPLocal(localId)), sourceSpan(expression.pos), "load");
		registerValueTemporary(result.id, "load-result");
		if (isBorrowedReferenceLocal(localId))
			borrowedReferenceValueIds.set(result.id, true);
		final dynamicType = mapping.kind == CBVKDynamic ? dynamicAdapterForExpression(expression, "Dynamic local read") : null;
		return dynamicType == null ? {id: result.id, type: result.type, mapping: mapping} : {
			id: result.id,
			type: result.type,
			mapping: mapping,
			dynamicTypeId: dynamicType.id
		};
	}

	/**
	 * Move a joined branch value into one ordinary local owner on its first read.
	 *
	 * A Haxe compiler temporary can be read more than once after its `if` or
	 * `switch` joins—for example, first for `value != null` and then for
	 * `value.text()`. The managed carrier protocol intentionally permits exactly
	 * one move, so that move cannot itself stand in for every source read.
	 * Instead, the first read transfers the carrier's owner into this automatic
	 * local; later reads borrow the same local, and normal function cleanup
	 * releases it once. A return may transfer the registered cleanup owner through
	 * the existing local-return rule.
	 */
	function materializeManagedFlowCarrier(compilerId:Int, binding:CBodyManagedFlowCarrier, position:Position):LoweredValue {
		final localId = materializeManagedFlowCarrierOwner(compilerId, binding, position);
		return loadPlace({place: IRPLocal(localId), mapping: binding.mapping, mutable: false}, position, "managed-flow-owner-load");
	}

	/**
	 * Move one fully acquired carrier into a local whose cleanup owns the value.
	 *
	 * This is separate from reading the local because a statement boundary may
	 * need to establish cleanup before a later source expression actually reads
	 * the value.
	 */
	function materializeManagedFlowCarrierOwner(compilerId:Int, binding:CBodyManagedFlowCarrier, position:Position):String {
		final existing = materializedManagedFlowCarrierLocalIds.get(compilerId);
		if (existing != null)
			return existing;
		if (movedManagedFlowCarrierIds.exists(compilerId))
			throw new CBodyEmissionError('managed flow carrier `$compilerId` was moved before its owner local was materialized');
		movedManagedFlowCarrierIds.set(compilerId, true);
		final source = sourceSpan(position);
		final moved = moveManagedCarrier(binding, source, "managed-flow-carrier");
		final localId = createFlowLocal(binding.mapping, moved.id, source, "managed-flow-owner");
		final cleanupId = 'managed-flow-owner.$localId.release';
		final implementation = managedCarrierImplementation(binding.mapping, binding.managedEnum, false);
		ownLocalUntilCleanup(cleanupId, localId, implementation, source, position);
		if (binding.mapping.irType == IRTManagedString) {
			freshManagedStringValueIds.remove(moved.id);
			freshManagedStringValueRoles.remove(moved.id);
			stringCleanupActionIdsByCompilerId.set(compilerId, cleanupId);
			runtimeRequirements.push(new CBodyRuntimeRequirement("string", "cleanup-release",
				"managed String selected by control flow and read through a local owner", source, position));
		} else if (binding.mapping.arrayValue() != null) {
			freshManagedArrayValueIds.remove(moved.id);
			arrayCleanupActionIdsByCompilerId.set(compilerId, cleanupId);
			runtimeRequirements.push(new CBodyRuntimeRequirement("array", "cleanup-release",
				"ordinary Haxe Array selected by control flow and read through a local owner", source, position));
		} else if (binding.mapping.bytesValue() != null) {
			freshManagedBytesValueIds.remove(moved.id);
			bytesCleanupActionIdsByCompilerId.set(compilerId, cleanupId);
			runtimeRequirements.push(new CBodyRuntimeRequirement("bytes", "cleanup-release",
				"ordinary Haxe Bytes selected by control flow and read through a local owner", source, position));
		} else if (binding.mapping.aggregateValue() != null) {
			freshManagedAggregateValueIds.remove(moved.id);
			aggregateCleanupActionIdsByCompilerId.set(compilerId, cleanupId);
		} else if (binding.managedEnum != null) {
			freshManagedEnumValueIds.remove(moved.id);
			enumCleanupActionIdsByCompilerId.set(compilerId, cleanupId);
		} else {
			throw new CBodyEmissionError("materialized managed flow carrier lost its String, Array, Bytes, record, or enum lifetime plan");
		}
		materializedManagedFlowCarrierLocalIds.set(compilerId, localId);
		return localId;
	}

	function lowerStaticField(expression:TypedExpr, classReference:Ref<ClassType>, fieldReference:Ref<ClassField>):LoweredValue {
		final global = globalRegistry.require(classReference, fieldReference, expression, rejectGlobal);
		return loadPlace({place: IRPGlobal(global.ir.id), mapping: CBodyValueType.primitive(global.mapping), mutable: global.ir.mutable}, expression.pos,
			"global-load");
	}

	/** Materialize one reachable static method as an exact C function pointer. */
	function lowerStaticFunctionReference(expression:TypedExpr, classReference:Ref<ClassType>, fieldReference:Ref<ClassField>,
			expectedMapping:Null<CBodyValueType>):LoweredValue {
		final field = fieldReference.get();
		if (field.params.length != 0)
			return unsupported(expression, ("TField(function-value:generic:" + field.name + ")"));
		final owner = classReference.get();
		final targetId = CBodyLowering.functionId(owner.pack.concat([owner.name]).join("."), field.name);
		final target = functionsById.get(targetId);
		if (target == null)
			return unsupported(expression, 'TField(function-value:unreachable-target:$targetId)');
		final mapping = bodyValueType(expression.t, expression.pos, 'TField(function-value:$targetId)');
		final signature = mapping.functionValue();
		if (signature == null)
			return unsupported(expression, 'TField(function-value:signature-lost:$targetId)');
		if (signature.parameters.length != target.parameters.length)
			return unsupported(expression, 'TField(function-value:parameter-count:$targetId)');
		for (index in 0...signature.parameters.length) {
			if (target.parameters[index].passing == PPMutableAggregateBorrow)
				return unsupported(expression, 'TField(function-value:mutable-record-borrow-target-not-admitted:$targetId)');
			if (typeKey(signature.parameters[index].irType) != typeKey(target.parameters[index].mapping.irType))
				return unsupported(expression, 'TField(function-value:parameter-$index-type:$targetId)');
		}
		if (typeKey(signature.result.irType) != typeKey(target.returnMapping.irType))
			return unsupported(expression, 'TField(function-value:return-type:$targetId)');
		final closure = expectedMapping == null ? null : expectedMapping.stackClosureValue();
		if (closure != null) {
			final adapter = functionLiterals.staticAdapter(targetId, expectedMapping);
			if (adapter == null)
				return unsupported(expression, 'TField(function-value:undiscovered-synchronous-callback-adapter:$targetId)');
			return lowerStackClosureLiteral(expression, adapter, expectedMapping, closure);
		}
		final result:HxcIRResult = {id: nextValueId(), type: mapping.irType};
		appendInstruction(result, IRIOFunctionReference(targetId), sourceSpan(expression.pos), "function-reference");
		final lowered:LoweredValue = {id: result.id, type: result.type, mapping: mapping};
		return expectedMapping == null ? lowered : coerce(lowered, expectedMapping, expression.pos, "function-reference:contextual-type");
	}

	/**
		Materialize a literal as either a bare function pointer or a stack closure.

		The contextual mapping comes from the direct callee parameter whose body was
		proven not to retain callbacks. It is therefore authority to take addresses
		of outer variables and pass their environment for this one synchronous call.
	**/
	function lowerFunctionLiteralReference(expression:TypedExpr, expectedMapping:Null<CBodyValueType>):LoweredValue {
		final discoveredExpected = functionLiterals.expectedMapping(expression, prepared);
		final contextual = expectedMapping == null ? discoveredExpected : expectedMapping;
		final target = functionLiterals.require(expression, prepared, contextual);
		final closure = contextual == null ? null : contextual.stackClosureValue();
		if (closure != null)
			return lowerStackClosureLiteral(expression, target, contextual, closure);
		final mapping = bodyValueType(expression.t, expression.pos, ("TFunction(lambda:" + target.irId + ":type)"));
		if (mapping.functionValue() == null || mapping.stackClosureValue() != null)
			return unsupported(expression, ("TFunction(lambda:" + target.irId + ":signature-lost)"));
		final result:HxcIRResult = {id: nextValueId(), type: mapping.irType};
		appendInstruction(result, IRIOFunctionReference(target.irId), sourceSpan(expression.pos), "non-capturing-function-reference");
		final lowered:LoweredValue = {id: result.id, type: result.type, mapping: mapping};
		return contextual == null ? lowered : coerce(lowered, contextual, expression.pos, "function-literal:contextual-type");
	}

	/** Build the typed `{ invoke, context }` value for one synchronous call. */
	function lowerStackClosureLiteral(expression:TypedExpr, target:PreparedBodyFunction, mapping:CBodyValueType,
			closure:{carrier:CPreparedBodyAggregate, parameters:Array<CBodyValueType>, result:CBodyValueType}):LoweredValue {
		final source = sourceSpan(expression.pos);
		final contextMapping = CBodyValueType.closureContext();
		if (target.parameters.length != closure.parameters.length + 1 || target.parameters[0].mapping.kind != CBVKClosureContext)
			return unsupported(expression, ("TFunction(stack-closure-adapter-signature:" + target.irId + ")"));
		final invokeMapping = CBodyValueType.directFunction(target.parameters.map(parameter -> parameter.mapping), target.returnMapping);
		final invoke:HxcIRResult = {id: nextValueId(), type: invokeMapping.irType};
		appendInstruction(invoke, IRIOFunctionReference(target.irId), source, "stack-closure-invoke-reference");
		final contextValue:LoweredValue = if (target.closureEnvironment == null) {
			final empty:HxcIRResult = {id: nextValueId(), type: contextMapping.irType};
			appendInstruction(empty, IRIOConstant(IRCNull), source, "stack-closure-empty-context");
			{id: empty.id, type: empty.type, mapping: contextMapping};
		} else {
			final environment = target.closureEnvironment;
			final fields:Array<HxcIRNamedValue> = [];
			for (capture in environment.captures) {
				final place = closureCaptureSourcePlace(capture, expression.pos);
				final pointerMapping = CBodyValueType.closureCapturePointer(capture.mapping);
				final address:HxcIRResult = {id: nextValueId(), type: pointerMapping.irType};
				appendInstruction(address, IRIOAddress(place.place), capture.field.source, ("stack-closure-capture:" + capture.sourceName));
				registerValueTemporary(address.id, ("stack-closure-capture:" + capture.sourceName));
				fields.push({name: capture.field.name, valueId: address.id});
			}
			final environmentMapping = CBodyValueType.aggregate(environment.aggregate);
			final environmentValue:HxcIRResult = {id: nextValueId(), type: environmentMapping.irType};
			appendInstruction(environmentValue, IRIOConstructAggregate(environment.aggregate.instanceId, fields), source, "stack-closure-environment");
			final localId = createFlowLocal(environmentMapping, environmentValue.id, source, "stack-closure-environment");
			final environmentPointer = CBodyValueType.closureCapturePointer(environmentMapping);
			final address:HxcIRResult = {id: nextValueId(), type: environmentPointer.irType};
			appendInstruction(address, IRIOAddress(IRPLocal(localId)), source, "stack-closure-environment-address");
			registerValueTemporary(address.id, "stack-closure-environment-address");
			final erased:HxcIRResult = {id: nextValueId(), type: contextMapping.irType};
			appendInstruction(erased, IRIOConvert(address.id, IRCPointer, contextMapping.irType, IRIStatic, null), source, "stack-closure-context-erase");
			registerValueTemporary(erased.id, "stack-closure-context");
			{id: erased.id, type: erased.type, mapping: contextMapping};
		};
		final result:HxcIRResult = {id: nextValueId(), type: mapping.irType};
		appendInstruction(result, IRIOConstructAggregate(closure.carrier.instanceId, [
			{name: "invoke", valueId: invoke.id},
			{name: "context", valueId: contextValue.id}
		]), source, "stack-closure-value");
		registerValueTemporary(result.id, "stack-closure-value");
		return {id: result.id, type: result.type, mapping: mapping};
	}

	/** Find stable caller storage for one captured variable, reusing a mutable parameter place when present. */
	function closureCaptureSourcePlace(capture:PreparedStackClosureCapture, position:Position):LoweredPlace {
		final localId = localIdsByCompilerId.get(capture.compilerId);
		if (localId != null)
			return {place: IRPLocal(localId), mapping: capture.mapping, mutable: true};
		final existing = parameterShadowPlaces.get(capture.compilerId);
		if (existing != null)
			return existing;
		final parameter = parameterValuesByCompilerId.get(capture.compilerId);
		if (parameter == null)
			return unsupportedAt(position, ("TFunction(capture:" + capture.sourceName + ":outside-addressable-owner)"));
		final source = sourceSpan(position);
		final shadowId = createFlowLocal(capture.mapping, parameter.id, source, ("stack-closure-capture:" + capture.sourceName));
		// The callback only reads this parameter: `prepareSharedParameterPlaces`
		// made a place for each parameter that a callback assigns. Other code keeps
		// the parameter itself, because this copy can belong to an inner C block.
		return {place: IRPLocal(shadowId), mapping: capture.mapping, mutable: false};
	}

	/** Point an enum constructor value at its validated generated adapter. */
	function lowerEnumConstructorFunctionReference(expression:TypedExpr, enumReference:Ref<EnumType>, enumField:EnumField,
			expectedMapping:Null<CBodyValueType>):LoweredValue {
		final mapping = bodyValueType(expression.t, expression.pos, ("enum-constructor-function:" + enumField.name + ":type"));
		final signature = mapping.functionValue();
		if (signature == null)
			return unsupported(expression, ("enum-constructor-function:" + enumField.name + ":signature-lost-after-preparation"));
		final closure = expectedMapping == null ? null : expectedMapping.stackClosureValue();
		final adapter = enumConstructorAdapters.require(expression, enumReference, enumField, prepared, closure == null ? null : expectedMapping);
		if (closure != null)
			return lowerStackClosureLiteral(expression, adapter, expectedMapping, closure);
		if (typeKey(signature.result.irType) != typeKey(adapter.returnMapping.irType)
			|| signature.parameters.length != adapter.parameters.length)
			return unsupported(expression, ("enum-constructor-function:" + enumField.name + ":adapter-signature-drift"));
		for (index in 0...signature.parameters.length)
			if (typeKey(signature.parameters[index].irType) != typeKey(adapter.parameters[index].mapping.irType))
				return unsupported(expression, ("enum-constructor-function:" + enumField.name + ":adapter-parameter-" + index + "-drift"));
		final result:HxcIRResult = {id: nextValueId(), type: mapping.irType};
		appendInstruction(result, IRIOFunctionReference(adapter.irId), sourceSpan(expression.pos), "enum-constructor-function-reference");
		final lowered:LoweredValue = {id: result.id, type: result.type, mapping: mapping};
		return expectedMapping == null ? lowered : coerce(lowered, expectedMapping, expression.pos, "enum-constructor-function-reference:contextual-type");
	}

	/**
		Prove that one fresh class can outlive this assignment safely.

		A `new` value cannot normally be assigned after construction because the
		current direct-class representation uses caller-owned automatic storage;
		storing that address would leave a dangling pointer when the function
		returned. The one admitted retained form is different: whole-program
		planning has already placed the receiving object, destination class, and
		fresh concrete class in the precise collector graph. The fresh allocation
		is rooted while its constructor runs, and the receiving object's generated
		trace function follows the stored field afterward.

		This type-only check emits no instructions. `lowerPlace` still evaluates
		the receiver before the right side, `coerce` proves the exact assignment
		conversion, and ordinary mutability checks still apply. Locals, static
		fields, direct classes, and any unproved target keep the fail-closed stack
		construction diagnostic.
	**/
	function canRetainFreshManagedClassInField(left:TypedExpr, right:TypedExpr):Bool {
		final construction = newExpression(right);
		if (construction == null)
			return false;
		final constructed = bodyValueType(right.t, right.pos, "TNew(retained-field-constructed-type)").classValue();
		if (constructed == null || !constructed.managedByCollector)
			return false;
		return switch unwrapExpression(left).expr {
			case TField(receiver, FInstance(_, _, _)): final owner = bodyValueType(receiver.t, receiver.pos,
					"TNew(retained-field-owner-type)").classValue(); final target = bodyValueType(left.t, left.pos,
					"TNew(retained-field-target-type)").classValue(); owner != null && owner.managedByCollector && target != null && target.managedByCollector;
			case _:
				false;
		};
	}

	/**
		Lower one Haxe assignment `left = right` and return the stored value.

		`statementPosition` is true when the assignment is a whole statement and
		false when an enclosing expression uses its value. The difference matters
		for a reference-counted Array replacement, which releases the old
		container. In value position an enclosing expression can already hold a
		borrowed read of that container. For example, with Haxe's static analyzer
		off (`@:analyzer(ignore)`), `values.push((values = [2, 3]).length)` reads
		`values` for the receiver first, then the assignment would release it,
		and the push would write to freed memory. For a local, Haxe's analyzer
		normally moves such an assignment into its own statement first. For a
		field it does not, so a nested field replacement reaches this point in
		every build. haxe.c does not depend on that normalization for memory
		safety: a nested replacement of either kind fails closed through
		`unsupported` with the exact `nested-Array-replacement-not-admitted`
		node name.
	**/
	function lowerAssignment(expression:TypedExpr, left:TypedExpr, right:TypedExpr, statementPosition:Bool):LoweredValue {
		switch unwrapExpression(left).expr {
			case TField(receiver, FDynamic(name)):
				return lowerDynamicFieldSet(expression, receiver, name, right);
			case _:
		}
		final managedArrayAssignment = lowerManagedArrayAssignment(expression, left, right);
		if (managedArrayAssignment != null)
			return managedArrayAssignment;
		final managedArrayLengthAssignment = lowerManagedArrayLengthAssignment(expression, left, right);
		if (managedArrayLengthAssignment != null)
			return managedArrayLengthAssignment;
		final managedCarrier = switch unwrapExpression(left).expr {
			case TLocal(variable):
				final binding = managedFlowCarriersByCompilerId.get(variable.id);
				binding == null ? null : {compilerId: variable.id, binding: binding};
			case _:
				null;
		};
		if (managedCarrier != null) {
			if (movedManagedFlowCarrierIds.exists(managedCarrier.compilerId))
				return unsupported(left, "TBinop(OpAssign:managed-flow-carrier-already-moved)");
			final binding = managedCarrier.binding;
			final value = coerce(lowerValue(right, binding.mapping), binding.mapping, right.pos, "TBinop(OpAssign:managed-flow-carrier-right)");
			appendManagedCarrierAcquire(binding.localId, value, binding.mapping, binding.managedEnum, sourceSpan(expression.pos), expression.pos,
				"managed-flow-carrier-acquire");
			return value;
		}
		final reconstructed = lowerStackConstructedLocalReplacement(expression, left, right);
		if (reconstructed != null)
			return reconstructed;
		if (newExpression(right) != null && !canRetainFreshManagedClassInField(left, right))
			unsupported(right, "TNew(stack-construction-requires-direct-local)");
		if (referencesStackConstructedValue(right))
			unsupported(right, "TNew(stack-reference-escape:assignment)");
		final target = lowerPlace(left);
		if (!target.mutable) {
			unsupported(left, "TBinop(OpAssign:immutable-place)");
		}
		if (target.mapping.fixedArrayShape() != null)
			unsupported(expression, "TBinop(OpAssign:fixed-array-whole-value-not-admitted)");
		if (target.mapping.ownedClassValue() != null)
			unsupported(expression, "TBinop(OpAssign:owned-class-field-reassignment-not-admitted)");
		final managedArray = target.mapping.arrayValue();
		final arrayLocalCleanupId = managedArray == null ? null : admittedArrayLocalReplacement(expression, left, managedArray);
		if (managedArray != null && arrayLocalCleanupId == null && !isDirectMutableArrayField(left))
			unsupported(expression, "TBinop(OpAssign:managed-Array-reassignment-not-admitted)");
		// The traced form releases nothing, so only a reference-counted
		// replacement can free a container that an enclosing operand still reads.
		if (managedArray != null && !managedArray.managedByCollector && !statementPosition)
			unsupported(expression, "TBinop(OpAssign:nested-Array-replacement-not-admitted)");
		final sharedReference = admittedSharedReferenceReplacement(expression, left, target.mapping, statementPosition);
		final stagedTarget = stageFlowPlace(target, left.pos, expressionCreatesFlow(right), "assignment-target");
		final source = lowerValue(right, target.mapping);
		final value = coerce(source, target.mapping, right.pos, "TBinop(OpAssign:right)");
		rejectOwnedClassBorrow(value, right.pos, "TBinop(OpAssign:owned-class-borrow-escape)");
		final stableTarget = restoreStagedPlace(stagedTarget, "assignment-target");
		if (managedArray != null) {
			// An Array whose elements can reach collector-managed objects is traced
			// through the receiving field, so changing the pointer needs no separate
			// reference-count operation. The old graph becomes collectible once the
			// store removes its final traced path.
			if (managedArray.managedByCollector) {
				appendInstruction(null, IRIOStore(stableTarget.place, value.id), sourceSpan(expression.pos), "store-traced-array-field-replacement");
				return value;
			}
			// Acquire the replacement before releasing the field's prior owner.
			// Besides preserving the old value when right-side allocation fails,
			// this ordering keeps an alias to the same container alive through
			// `field = aliasOfField`.
			// An owned local uses the same order. Its scope-exit cleanup releases
			// the local's place, not the first value stored there, so every normal,
			// early-return, loop-jump, and failure exit releases the newest owner.
			final role = arrayLocalCleanupId == null ? "array-field" : "array-local";
			final replacement = captureManagedValue(value, target.mapping, right.pos, role + "-assignment-replacement");
			final sourceSpan = sourceSpan(expression.pos);
			appendInstruction(null, IRIORelease(stableTarget.place, IRIRuntime("array")), sourceSpan, "release-" + role + "-assignment-target");
			appendInstruction(null, IRIOStore(stableTarget.place, replacement.id), sourceSpan, "store-" + role + "-assignment-replacement");
			runtimeRequirements.push(new CBodyRuntimeRequirement("array", "cleanup-release",
				arrayLocalCleanupId == null ? "ordinary Haxe Array field replacement" : "ordinary Haxe Array local replacement", sourceSpan, expression.pos));
			return replacement;
		}
		if (sharedReference != null)
			return replaceSharedReferenceLocal(sharedReference, stableTarget.place, value, target.mapping, expression.pos, right.pos);
		final optional = target.mapping.optionalValue();
		if (optional != null && optional.managedLifetime) {
			final destroyId = optional.destroyImplementationId();
			if (destroyId == null)
				throw new CBodyEmissionError(("managed optional `" + optional.planId + "` lost its destroy plan"));
			final replacement = captureManagedValue(value, target.mapping, right.pos, "optional-assignment-replacement");
			final sourceSpan = sourceSpan(expression.pos);
			// Capture the replacement before destroying the prior owner. Besides
			// preserving failure behavior, this makes `value = value` safe.
			appendInstruction(null, IRIORelease(stableTarget.place, IRIProgramLocal(destroyId)), sourceSpan, "release-optional-assignment-target");
			appendInstruction(null, IRIOStore(stableTarget.place, replacement.id), sourceSpan, "store-optional-assignment-replacement");
			return replacement;
		}
		if (target.mapping.irType == IRTManagedString) {
			final replacement = captureManagedValue(value, target.mapping, right.pos, "string-assignment-replacement");
			final sourceSpan = sourceSpan(expression.pos);
			// Retain or transfer the replacement before releasing the old target.
			// This ordering makes `text = text` safe and also preserves the old
			// value if evaluating the right side produced the same owner.
			appendInstruction(null, IRIORelease(stableTarget.place, IRIRuntime("string")), sourceSpan, "release-string-assignment-target");
			appendInstruction(null, IRIOStore(stableTarget.place, replacement.id), sourceSpan, "store-string-assignment-replacement");
			runtimeRequirements.push(new CBodyRuntimeRequirement("string", "cleanup-release", "ordinary Haxe managed String cleanup", sourceSpan,
				expression.pos));
			return replacement;
		}
		final managedEnum = target.mapping.enumValue();
		if (managedEnum != null && managedEnum.managedLifetime) {
			final destroyId = managedEnum.destroyImplementationId();
			if (destroyId == null)
				throw new CBodyEmissionError(("managed enum `" + managedEnum.instanceId + "` lost its destroy plan"));
			// First, give the replacement its own payload references. Then release the
			// old value. This order keeps `selected = selected` safe when both sides
			// refer to the same active payload.
			final replacement = captureManagedValue(value, target.mapping, right.pos, "enum-assignment-replacement");
			final sourceSpan = sourceSpan(expression.pos);
			appendInstruction(null, IRIORelease(stableTarget.place, IRIProgramLocal(destroyId)), sourceSpan, "release-enum-assignment-target");
			appendInstruction(null, IRIOStore(stableTarget.place, replacement.id), sourceSpan, "store-enum-assignment-replacement");
			return replacement;
		}
		final managedAggregate = target.mapping.aggregateValue();
		if (managedAggregate != null && managedAggregate.managedLifetime) {
			final destroyId = managedAggregate.destroyImplementationId();
			if (destroyId == null)
				throw new CBodyEmissionError(("managed aggregate `" + managedAggregate.instanceId + "` lost its destroy plan"));
			// Acquire the replacement before releasing the destination. Besides
			// preserving the value when both sides alias the same nested owner,
			// this makes `field = field` safe.
			final replacement = captureManagedValue(value, target.mapping, right.pos, "record-assignment-replacement");
			final sourceSpan = sourceSpan(expression.pos);
			appendInstruction(null, IRIORelease(stableTarget.place, IRIProgramLocal(destroyId)), sourceSpan, "release-record-assignment-target");
			appendInstruction(null, IRIOStore(stableTarget.place, replacement.id), sourceSpan, "store-record-assignment-replacement");
			return replacement;
		}
		appendInstruction(null, IRIOStore(stableTarget.place, value.id), sourceSpan(expression.pos), "store");
		switch unwrapExpression(left).expr {
			case TLocal(variable) if (target.mapping.kind == CBVKDynamic):
				requireDynamicAdapter(value, right.pos, "local assignment");
			case _:
		}
		return value;
	}

	/**
		Replace one non-escaping direct class local in its existing backing storage.

		Arguments are evaluated while the old object is still alive. The old managed
		fields are then released, the same bytes are reset, and the exact same class
		constructor rebuilds them. Reusing the original function-lifetime storage
		keeps the local's pointer stable across branches and loop back edges.
	**/
	function lowerStackConstructedLocalReplacement(expression:TypedExpr, left:TypedExpr, right:TypedExpr):Null<LoweredValue> {
		final construction = newExpression(right);
		if (construction == null)
			return null;
		final variable = switch unwrapExpression(left).expr {
			case TLocal(value) if (stackConstructedCompilerIds.exists(value.id)): value;
			case _: return null;
		};
		final object = stackConstructedObjectsByCompilerId.get(variable.id);
		if (object == null)
			throw new CBodyEmissionError(("stack-constructed local `" + (variable.name) + "` lost its backing object"));
		final localMapping = localTypesByCompilerId.get(variable.id);
		if (localMapping == null)
			throw new CBodyEmissionError(("stack-constructed local `" + (variable.name) + "` lost its admitted type"));
		final constructedMapping = bodyValueType(right.t, right.pos, ("TNew(reconstructed-local:" + (variable.name) + ")"));
		final constructedClass = constructedMapping.classValue();
		final localClass = localMapping.classValue();
		if (constructedClass == null || localClass == null || constructedClass.instanceId != localClass.instanceId)
			return unsupported(right, ("TNew(stack-local-replacement-requires-exact-class:" + (variable.name) + ")"));
		if (constructedClass.managedByCollector)
			return null;
		final signature = constructorSignatureForClass(constructedClass);
		if (signature == null)
			return unsupported(right, ("TNew(unavailable-constructor:" + (CBodyConstructor.id(constructedClass.haxePath)) + ")"));
		final targetId = signature.input.id;
		final argumentExpressions = completeDirectCallArguments(right, construction.arguments, signature.arguments, 0, targetId, "constructor-argument");
		final arguments:Array<String> = [];
		for (index in 0...argumentExpressions.length) {
			final argumentExpression = argumentExpressions[index];
			if (referencesStackConstructedValue(argumentExpression))
				return unsupported(argumentExpression, 'TNew(stack-local-replacement-borrowed-argument:$index)');
			if (openOperandDepth == 0)
				openOperandsRunCode = true;
			openOperandDepth++;
			var argument = coerce(lowerValue(argumentExpression, signature.arguments[index].mapping), signature.arguments[index].mapping,
				argumentExpression.pos, 'TNew(reconstructed-argument:$index,target=$targetId)');
			openOperandDepth--;
			argument = stabilizeFreshManagedString(argument, argumentExpression.pos, 'reconstructed-constructor-argument-$index');
			argument = stabilizeFreshManagedArray(argument, argumentExpression.pos, 'reconstructed-constructor-argument-$index');
			argument = stabilizeFreshManagedBytes(argument, argumentExpression.pos, 'reconstructed-constructor-argument-$index');
			argument = stabilizeFreshManagedAggregate(argument, argumentExpression.pos, 'reconstructed-constructor-argument-$index');
			rejectOwnedClassBorrow(argument, argumentExpression.pos, 'TNew(reconstructed-owned-class-borrow-escape:$index)');
			arguments.push(argument.id);
		}

		final source = sourceSpan(expression.pos);
		var cleanupIndex = object.fieldCleanupActionIds.length;
		while (cleanupIndex > 0) {
			final actionId = object.fieldCleanupActionIds[--cleanupIndex];
			final action = cleanupAction(actionId);
			switch action.kind {
				case IRCARelease(place, implementation):
					appendInstruction(null, IRIORelease(place, implementation), source, "release-reconstructed-class-field");
					switch implementation {
						case IRIRuntime(feature):
							runtimeRequirements.push(new CBodyRuntimeRequirement(feature, "cleanup-release",
								("managed field cleanup before `" + (constructedClass.haxePath) + "` local reconstruction"), source, expression.pos));
						case _:
					}
				case _:
					throw new CBodyEmissionError('reconstructed class field cleanup `$actionId` is not a release');
			}
		}
		appendInstruction(null, IRIOLifetime(IRPLocal(object.backingLocalId), IRISInitialized, IRISDestroyed, "replaced direct class local"), source,
			"destroy-reconstructed-class-owner");
		appendInstruction(null,
			IRIODefaultInitialize(IRPLocal(object.backingLocalId), IRISDestroyed, signature.input.elided ? IRISInitialized : IRISInitializing), source,
			"class-reinitialize");
		final virtualTable = dispatch.tableForInstance(constructedClass.instanceId);
		if (virtualTable != null)
			appendInstruction(null, IRIOBindVirtualTable(IRPLocal(object.backingLocalId), virtualTable.input.id), source, "class-reinitialize-virtual-table");
		final address:HxcIRResult = {id: nextValueId(), type: signature.selfMapping.irType};
		appendInstruction(address, IRIOAddress(IRPLocal(object.backingLocalId)), source, "reconstructed-class-address");
		registerValueTemporary(address.id, "reconstructed-class-address");
		if (!signature.input.elided) {
			final target = functionsById.get(targetId);
			if (target == null)
				throw new CBodyEmissionError('non-elided constructor `$targetId` has no prepared function');
			final failure:Null<HxcIRFailureEdge> = signature.input.canFail ? {
				kind: IRFException,
				target: constructionFailureTarget(),
				arguments: [],
				cleanup: reconstructedObjectFailureCleanup(object)
			} : null;
			appendInstruction(null, IRIOCall({
				dispatch: IRCDDirect(targetId),
				arguments: [address.id].concat(arguments),
				returnType: IRTVoid,
				failure: failure
			}), source, "reconstructed-constructor-call");
			appendInstruction(null, IRIOLifetime(IRPLocal(object.backingLocalId), IRISInitializing, IRISInitialized, "replacement constructor completed"),
				source, "reconstructed-constructor-complete");
		}
		final replacement = coerce({id: address.id, type: address.type, mapping: signature.selfMapping}, localMapping, right.pos,
			'TNew(reconstructed-result:$targetId)');
		borrowedReferenceValueIds.set(replacement.id, true);
		return replacement;
	}

	/** Find one cleanup definition by its stable action id. */
	function cleanupAction(actionId:String):HxcIRCleanupAction {
		for (action in constructionCleanupActions)
			if (action.id == actionId)
				return action;
		throw new CBodyEmissionError(("cleanup action `" + (actionId) + "` is not registered in `" + (prepared.irId) + "`"));
	}

	/**
		Resize the exact Array carrier used by target-neutral fixed abstractions.

		Haxe's standard `Vector<T>` fallback creates an empty `Array<T>` and writes
		its length through a typed `untyped` field node. The front end has already
		fixed that receiver to Array; this structural seam maps the write to the
		existing checked default-resize operation without introducing a Vector
		runtime or source override.
	**/
	function lowerManagedArrayLengthAssignment(expression:TypedExpr, left:TypedExpr, right:TypedExpr):Null<LoweredValue> {
		final receiver = switch unwrapExpression(left).expr {
			case TField(value, FInstance(reference, _, field)) if (CBodyArrayRecognition.isCoreArray(reference)
				&& field.get().name == "length"):
				value;
			case _: return null;
		};
		final receiverMapping = bodyValueType(receiver.t, receiver.pos, "TField(Array.length:set-receiver-type)");
		final array = receiverMapping.arrayValue();
		if (array == null)
			return null;
		if (!arrayHasExactResizeDefault(array.element))
			return unsupported(right, ("TField(Array.length:set-element-has-no-exact-static-default:" + array.element.cSpelling + ")"));
		final lengthMapping = bodyValueType(right.t, right.pos, "TField(Array.length:set-value-type)");
		if (typeKey(lengthMapping.irType) != typeKey(IRTInt(32, true)))
			return unsupported(right, "TField(Array.length:set-value-must-be-Haxe-Int)");
		final stableReceiver = stabilizeFreshManagedArray(coerce(lowerValue(receiver, receiverMapping), receiverMapping, receiver.pos,
			"TField(Array.length:set-receiver)"), receiver.pos,
			"array-length-set-receiver");
		final length = coerce(lowerValue(right, lengthMapping), lengthMapping, right.pos, "TField(Array.length:set-value)");
		final source = sourceSpan(expression.pos);
		appendInstruction(null, IRIONullCheck(stableReceiver.id, IRNCPCheckedAbort(Std.string(context.profile), Std.string(context.buildMode))),
			sourceSpan(receiver.pos), "array-length-resize-receiver-null-check");
		appendInstruction(null, IRIOCall({
			dispatch: IRCDRuntime("array", "resize-default"),
			arguments: [stableReceiver.id, length.id],
			returnType: IRTVoid,
			failure: managedArrayFailure()
		}), source, "array-length-resize-default");
		runtimeRequirements.push(new CBodyRuntimeRequirement("array", "resize-default",
			"typed Array length initialization for a fixed target-neutral carrier", source, expression.pos));
		return {id: length.id, type: length.type, mapping: lengthMapping};
	}

	/**
		Decide whether `left = right` may replace an authored Array local.

		A `var` whose Array declaration registered an owner (a retained alias or
		a moved fresh container) holds exactly one reference, and its cleanup
		releases whatever the local holds when the scope ends. Replacing it is
		then the field protocol: acquire the replacement, release the old
		owner, store. Returns that local's cleanup id when the shape is
		admitted, null when `left` is not a local, and fails closed through
		`unsupported` for a local that cannot use the protocol:

		- an Array<Class> local is traced by the collector, and roots belong to
		  values rather than locals, so a replacement made in a loop could leave
		  the stored container unrooted;
		- a local that borrows an enum payload in a `switch` arm has no owner of
		  its own, so releasing it would free the payload that the enum still
		  holds. (Array parameters that the body assigns are rejected earlier, as
		  `mutable-parameter-type-not-admitted`.)

		The caller admits the replacement only as a whole statement that no larger
		expression encloses (see `lowerAssignment` and `openOperandDepth`).
		Nested source such as `list.push((list = next()).length)`
		still works in ordinary builds, because Haxe's static analyzer moves the
		assignment into its own statement and copies the earlier read of `list`
		into a separate local with its own owner. The nested cases in the
		array-runtime differential test check that order against Eval under the
		sanitizers. Without the analyzer, the same source fails closed.
	**/
	function admittedArrayLocalReplacement(expression:TypedExpr, left:TypedExpr, managedArray:CPreparedBodyArray):Null<String> {
		final compilerId = switch unwrapExpression(left).expr {
			case TLocal(variable): variable.id;
			case _: return null;
		};
		if (managedArray.managedByCollector)
			return unsupported(expression, "TBinop(OpAssign:traced-Array-local-reassignment-not-admitted)");
		final cleanupId = arrayCleanupActionIdsByCompilerId.get(compilerId);
		if (cleanupId == null)
			return unsupported(expression, "TBinop(OpAssign:unowned-Array-local-reassignment-not-admitted)");
		return cleanupId;
	}

	/**
		Decide whether `left = right` may replace a map, Bytes or iterator local.

		These four runtime objects are reference counted, like an Array. The rules
		are the ones of `admittedArrayLocalReplacement`: the local must own one
		reference that its cleanup releases, and the assignment must be a whole
		statement. A field, or a local that borrows an enum payload in a `switch`
		arm, has no such reference and is rejected. Returns null when the value is
		none of these four types.
	**/
	function admittedSharedReferenceReplacement(expression:TypedExpr, left:TypedExpr, mapping:CBodyValueType,
			statementPosition:Bool):Null<CBodySharedReference> {
		final shared:Null<CBodySharedReference> = if (mapping.stringMapValue() != null) {
			feature: "string-map",
			typeName: "StringMap",
			freshValueIds: freshManagedStringMapValueIds,
			cleanupIds: stringMapCleanupActionIdsByCompilerId
		} else if (mapping.intMapValue() != null) {
			feature: "int-map",
			typeName: "IntMap",
			freshValueIds: freshManagedIntMapValueIds,
			cleanupIds: intMapCleanupActionIdsByCompilerId
		} else if (mapping.iteratorValue() != null) {
			feature: "iterator",
			typeName: "Iterator",
			freshValueIds: freshManagedIteratorValueIds,
			cleanupIds: iteratorCleanupActionIdsByCompilerId
		} else if (mapping.bytesValue() != null) {
			feature: "bytes",
			typeName: "Bytes",
			freshValueIds: freshManagedBytesValueIds,
			cleanupIds: bytesCleanupActionIdsByCompilerId
		} else null;
		if (shared == null)
			return null;
		final owned = switch unwrapExpression(left).expr {
			case TLocal(variable): shared.cleanupIds.exists(variable.id);
			case _: false;
		};
		if (!owned)
			return unsupported(expression, 'TBinop(OpAssign:managed-${shared.typeName}-reassignment-not-admitted)');
		// An enclosing expression can still hold a borrowed read of the old object.
		if (!statementPosition)
			return unsupported(expression, 'TBinop(OpAssign:nested-${shared.typeName}-replacement-not-admitted)');
		return shared;
	}

	/**
		Give an owned local a new shared object: keep the new one, release the old one.

		The new reference comes first, so `value = value` never frees the object. A
		fresh result already carries a reference and needs no retain. The cleanup at
		the end of the scope releases whatever the local holds then.
	**/
	function replaceSharedReferenceLocal(shared:CBodySharedReference, place:HxcIRPlace, value:LoweredValue, mapping:CBodyValueType, position:Position,
			rightPosition:Position):LoweredValue {
		final source = sourceSpan(position);
		final implementation = IRIRuntime(shared.feature);
		final role = shared.feature + "-local-assignment";
		var replacement = value;
		if (!shared.freshValueIds.remove(value.id)) {
			final ownerLocalId = createFlowLocal(mapping, value.id, source, role + "-owner");
			appendInstruction(null, IRIORetain(IRPLocal(ownerLocalId), implementation), source, "retain-" + role + "-replacement");
			runtimeRequirements.push(new CBodyRuntimeRequirement(shared.feature, "retain", 'ordinary Haxe ${shared.typeName} local replacement', source,
				position));
			replacement = loadPlace({place: IRPLocal(ownerLocalId), mapping: mapping, mutable: false}, rightPosition, role + "-owned-load");
		}
		appendInstruction(null, IRIORelease(place, implementation), source, "release-" + role + "-target");
		appendInstruction(null, IRIOStore(place, replacement.id), source, "store-" + role + "-replacement");
		runtimeRequirements.push(new CBodyRuntimeRequirement(shared.feature, "cleanup-release", 'ordinary Haxe ${shared.typeName} local replacement', source,
			position));
		return replacement;
	}

	/**
	 * Recognize the narrow whole-Array field destination whose ownership is proven.
	 *
	 * Constructor initialization has a separate path because no previous field
	 * owner exists yet. Ordinary replacement is admitted for a mutable instance
	 * field here and for an owned local in `admittedArrayLocalReplacement`;
	 * static, indexed, and indirect whole-Array places keep their existing
	 * fail-closed diagnostic until they have an equivalent lifetime proof.
	 */
	static function isDirectMutableArrayField(expression:TypedExpr):Bool {
		return switch unwrapExpression(expression).expr {
			// `lowerPlace` has already proved this field is writable. Keep this
			// helper responsible only for the direct instance-field shape.
			case TField(_, FInstance(_, _, _)): true;
			case _:
				false;
		};
	}

	/** Lower `array[index] = value` without pretending a resizable Array is a C place. */
	function lowerManagedArrayAssignment(expression:TypedExpr, left:TypedExpr, right:TypedExpr):Null<LoweredValue> {
		final indexed = switch unwrapExpression(left).expr {
			case TArray(collection, index): {collection: collection, index: index};
			case _: return null;
		};
		// `TArray` is Haxe's shared typed shape for every indexed access,
		// including fixed `c.CArray` storage and spans. Check the nominal
		// receiver first so this specialized Array path can decline without
		// asking the general value mapper to classify an intentionally
		// non-first-class CArray value.
		if (!CBodyArrayRecognition.isCoreArrayType(indexed.collection.t))
			return null;
		final receiverMapping = bodyValueType(indexed.collection.t, indexed.collection.pos, "TArray(set:receiver-type)");
		final array = receiverMapping.arrayValue();
		if (array == null)
			return null;
		final receiver = stabilizeFreshManagedArray(coerce(lowerValue(indexed.collection, receiverMapping), receiverMapping, indexed.collection.pos,
			"TArray(set:receiver)"), indexed.collection.pos,
			"array-set-receiver");
		final receiverAcrossIndex = stageFlowValue(receiver, indexed.collection, expressionCreatesFlow(indexed.index), "array-set-receiver");
		final indexMapping = CBodyValueType.primitive(primitiveMapping(indexed.index.t, indexed.index.pos, "TArray(set:index-type)"));
		if (typeKey(indexMapping.irType) != typeKey(IRTInt(32, true)))
			return unsupported(indexed.index, "TArray(set:index-must-be-Int)");
		final index = coerce(lowerValue(indexed.index, indexMapping), indexMapping, indexed.index.pos, "TArray(set:index)");
		final restoredReceiver = restoreStagedLoweredValue(receiverAcrossIndex, "array-set-receiver-load");
		final rightCreatesFlow = expressionCreatesFlow(right);
		final receiverForSet = stageFlowValue(restoredReceiver, indexed.collection, rightCreatesFlow, "array-set-value-receiver");
		final indexForSet = stageFlowValue(index, indexed.index, rightCreatesFlow, "array-set-value-index");
		var element = coerce(lowerValue(right, array.element), array.element, right.pos, "TArray(set:value)");
		// Array set acquires a separate owner for the destination slot. Keep a
		// fresh right-hand value under compiler-owned cleanup until that acquire
		// succeeds, just as push and insert do, so failure and replacement cannot
		// leak the original temporary.
		element = stabilizeFreshManagedString(element, right.pos, "array-set-element");
		element = stabilizeFreshManagedArray(element, right.pos, "array-set-element");
		element = stabilizeFreshManagedBytes(element, right.pos, "array-set-element");
		element = stabilizeFreshManagedEnum(element, right.pos, "array-set-element");
		element = stabilizeFreshManagedAggregate(element, right.pos, "array-set-element");
		element = stabilizeFreshManagedOptional(element, right.pos, "array-set-element");
		final stableReceiver = restoreStagedLoweredValue(receiverForSet, "array-set-value-receiver-load");
		final stableIndex = restoreStagedLoweredValue(indexForSet, "array-set-value-index-load");
		final resultMapping = bodyValueType(expression.t, expression.pos, "TArray(set:result-type)");
		if (typeKey(resultMapping.irType) != typeKey(array.element.irType))
			return unsupported(expression, "TArray(set:assignment-result-mismatch)");
		final result:HxcIRResult = {id: nextValueId(), type: resultMapping.irType};
		final source = sourceSpan(expression.pos);
		final operation = arrayHasExactResizeDefault(array.element) ? "set-grow" : "set";
		appendInstruction(result, IRIOCall({
			dispatch: IRCDRuntime("array", operation),
			arguments: [stableReceiver.id, stableIndex.id, element.id],
			returnType: result.type,
			failure: managedArrayFailure()
		}), source, "array-set");
		registerValueTemporary(result.id, "array-set-result");
		runtimeRequirements.push(new CBodyRuntimeRequirement("array", operation, "ordinary Haxe Array indexed assignment", source, expression.pos));
		return {id: result.id, type: result.type, mapping: resultMapping};
	}

	/** Lower `array[index] op= value` as one checked read and one typed write. */
	function lowerManagedArrayCompoundAssignment(expression:TypedExpr, operation:Binop, left:TypedExpr, right:TypedExpr):Null<LoweredValue> {
		final indexed = switch unwrapExpression(left).expr {
			case TArray(collection, index): {collection: collection, index: index};
			case _: return null;
		};
		if (!CBodyArrayRecognition.isCoreArrayType(indexed.collection.t))
			return null;
		final receiverMapping = bodyValueType(indexed.collection.t, indexed.collection.pos, "TArray(compound:receiver-type)");
		final array = receiverMapping.arrayValue();
		if (array == null)
			return null;
		if (array.element.primitiveMapping() == null)
			return unsupported(expression, "TArray(compound:requires-primitive-element)");

		// Haxe evaluates the receiver and index before reading the old element,
		// then evaluates the right side before writing. Keep each earlier value in
		// HxcIR when a later expression introduces control flow so none is repeated.
		final receiver = stabilizeFreshManagedArray(coerce(lowerValue(indexed.collection, receiverMapping), receiverMapping, indexed.collection.pos,
			"TArray(compound:receiver)"),
			indexed.collection.pos, "array-compound-receiver");
		final stagedReceiver = stageFlowValue(receiver, indexed.collection, expressionCreatesFlow(indexed.index), "array-compound-receiver");
		final indexMapping = CBodyValueType.primitive(primitiveMapping(indexed.index.t, indexed.index.pos, "TArray(compound:index-type)"));
		if (typeKey(indexMapping.irType) != typeKey(IRTInt(32, true)))
			return unsupported(indexed.index, "TArray(compound:index-must-be-Int)");
		final index = coerce(lowerValue(indexed.index, indexMapping), indexMapping, indexed.index.pos, "TArray(compound:index)");
		final restoredReceiver = restoreStagedLoweredValue(stagedReceiver, "array-compound-receiver-load");
		final source = sourceSpan(expression.pos);
		final oldResult:HxcIRResult = {id: nextValueId(), type: array.element.irType};
		appendInstruction(oldResult, IRIOCall({
			dispatch: IRCDRuntime("array", "get-checked"),
			arguments: [restoredReceiver.id, index.id],
			returnType: array.element.irType,
			failure: managedArrayFailure()
		}), source, "array-compound-get");
		registerValueTemporary(oldResult.id, "array-compound-old-result");
		runtimeRequirements.push(new CBodyRuntimeRequirement("array", "get-checked", "ordinary Haxe Array indexed compound assignment", source,
			expression.pos));

		final oldValue:LoweredValue = {id: oldResult.id, type: oldResult.type, mapping: array.element};
		final rightCreatesFlow = expressionCreatesFlow(right);
		final receiverForSet = stageFlowValue(restoredReceiver, indexed.collection, rightCreatesFlow, "array-compound-set-receiver");
		final indexForSet = stageFlowValue(index, indexed.index, rightCreatesFlow, "array-compound-set-index");
		final oldValueLocal = rightCreatesFlow ? createFlowLocal(array.element, oldValue.id, source, "array-compound-old") : null;
		final rightValue = lowerValue(right);
		final stableOld = oldValueLocal == null ? oldValue : loadPlace({
			place: IRPLocal(oldValueLocal),
			mapping: array.element,
			mutable: false
		}, left.pos, "array-compound-old-load");
		final next = lowerBinaryValues(expression, operation, stableOld, rightValue, "array-compound", array.element);
		final stored = coerce(next, array.element, expression.pos, "TArray(compound:result)");
		final stableReceiver = restoreStagedLoweredValue(receiverForSet, "array-compound-set-receiver-load");
		final stableIndex = restoreStagedLoweredValue(indexForSet, "array-compound-set-index-load");
		final resultMapping = bodyValueType(expression.t, expression.pos, "TArray(compound:result-type)");
		if (typeKey(resultMapping.irType) != typeKey(array.element.irType))
			return unsupported(expression, "TArray(compound:assignment-result-mismatch)");
		final result:HxcIRResult = {id: nextValueId(), type: resultMapping.irType};
		appendInstruction(result, IRIOCall({
			dispatch: IRCDRuntime("array", "set"),
			arguments: [stableReceiver.id, stableIndex.id, stored.id],
			returnType: result.type,
			failure: managedArrayFailure()
		}), source, "array-compound-set");
		registerValueTemporary(result.id, "array-compound-set-result");
		runtimeRequirements.push(new CBodyRuntimeRequirement("array", "set", "ordinary Haxe Array indexed compound assignment", source, expression.pos));
		return {id: result.id, type: result.type, mapping: resultMapping};
	}

	function lowerCompoundAssignment(expression:TypedExpr, operation:Binop, left:TypedExpr, right:TypedExpr):LoweredValue {
		final managedArrayAssignment = lowerManagedArrayCompoundAssignment(expression, operation, left, right);
		if (managedArrayAssignment != null)
			return managedArrayAssignment;
		final target = lowerPlace(left);
		if (!target.mutable) {
			unsupported(left, "TBinop(OpAssignOp:immutable-place)");
		}
		final oldValue = loadPlace(target, left.pos, "compound-load");
		if (operation == OpAdd && target.mapping.irType == IRTManagedString) {
			// Preserve the original owner while evaluating the right side. That
			// expression may call user code, reassign the same place, or move
			// lowering into another basic block. The retained owner protects the
			// bytes; the staged value separately gives the eventual join block a
			// locally available HxcIR carrier for those bytes.
			final rightCreatesFlow = expressionCreatesFlow(right);
			final retainedOldValue = retainManagedStringTemporary(oldValue, left.pos, "compound-string-left");
			final stagedOldValue = stageFlowValue(retainedOldValue, left, rightCreatesFlow, "compound-string-left-flow");
			final stagedTarget = stageFlowPlace(target, left.pos, rightCreatesFlow, "compound-string-target");
			var rightValue = coerce(lowerValue(right, target.mapping), target.mapping, right.pos, "TBinop(OpAssignOp:String-right)");
			rightValue = stabilizeFreshManagedString(rightValue, right.pos, "compound-string-right");
			final stableOldValue = restoreStagedLoweredValue(stagedOldValue, "compound-string-left-flow-load");
			final nextValue = lowerManagedStringConcatValues(expression, stableOldValue, rightValue, target.mapping, "compound-string-concat");
			final stableTarget = restoreStagedPlace(stagedTarget, "compound-string-target");
			final source = sourceSpan(expression.pos);
			appendInstruction(null, IRIORelease(stableTarget.place, IRIRuntime("string")), source, "release-compound-string-target");
			appendInstruction(null, IRIOStore(stableTarget.place, nextValue.id), source, "store-compound-string-result");
			runtimeRequirements.push(new CBodyRuntimeRequirement("string", "cleanup-release", "ordinary Haxe managed String cleanup", source, expression.pos));
			// The target now owns the fresh concatenation result.
			freshManagedStringValueIds.remove(nextValue.id);
			return nextValue;
		}
		final rightCreatesFlow = expressionCreatesFlow(right);
		final stagedTarget = stageFlowPlace(target, left.pos, rightCreatesFlow, "compound-target");
		final oldValueLocal = rightCreatesFlow ? createFlowLocal(oldValue.mapping, oldValue.id, sourceSpan(left.pos), "compound-left") : null;
		final rightValue = lowerValue(right);
		final stableOldValue = oldValueLocal == null ? oldValue : loadPlace({place: IRPLocal(oldValueLocal), mapping: oldValue.mapping, mutable: true},
			left.pos, "compound-left-load");
		final nextValue = lowerBinaryValues(expression, operation, stableOldValue, rightValue, "compound", target.mapping);
		final stored = coerce(nextValue, target.mapping, expression.pos, "TBinop(OpAssignOp:result)");
		final stableTarget = restoreStagedPlace(stagedTarget, "compound-target");
		appendInstruction(null, IRIOStore(stableTarget.place, stored.id), sourceSpan(expression.pos), "compound-store");
		return stored;
	}

	/**
		Lower `String.fromCharCode` to one checked, owned UTF-8 scalar.

		The runtime turns invalid Unicode scalar values into U+FFFD. HxcIR marks
		the result as a fresh owner so a local, return, or container can move it
		without an unnecessary retain.
	**/
	function lowerStringFromCharCode(expression:TypedExpr, arguments:Array<TypedExpr>):LoweredValue {
		if (arguments.length != 1)
			return unsupported(expression, ("TCall(String.fromCharCode:argument-count=" + arguments.length + ",expected=1)"));
		final resultMapping = bodyValueType(expression.t, expression.pos, "TCall(String.fromCharCode:result-type)");
		if (resultMapping.irType != IRTManagedString)
			return unsupported(expression, "TCall(String.fromCharCode:requires-managed-String-plan)");
		final argumentMapping = bodyValueType(arguments[0].t, arguments[0].pos, "TCall(String.fromCharCode:argument-type)");
		if (typeKey(argumentMapping.irType) != typeKey(IRTInt(32, true)))
			return unsupported(arguments[0], "TCall(String.fromCharCode:argument-requires-Haxe-Int)");
		final scalar = coerce(lowerValue(arguments[0], argumentMapping), argumentMapping, arguments[0].pos, "TCall(String.fromCharCode:argument)");
		final source = sourceSpan(expression.pos);
		final result:HxcIRResult = {id: nextValueId(), type: IRTManagedString};
		appendInstruction(result, IRIOCall({
			dispatch: IRCDRuntime("string", "from-scalar"),
			arguments: [scalar.id],
			returnType: IRTManagedString,
			failure: managedArrayFailure()
		}), source, "string-from-scalar");
		registerValueTemporary(result.id, "string-from-scalar-result");
		freshManagedStringValueIds.set(result.id, true);
		freshManagedStringValueRoles.set(result.id, "String.fromCharCode");
		runtimeRequirements.push(new CBodyRuntimeRequirement("string", "from-scalar", "ordinary Haxe String.fromCharCode", source, expression.pos));
		return {id: result.id, type: result.type, mapping: resultMapping};
	}

	/** Concatenate two immutable String values into one fresh owned result. */
	function lowerManagedStringConcat(expression:TypedExpr, left:TypedExpr, right:TypedExpr, resultMapping:CBodyValueType):LoweredValue {
		final leftMapping = bodyValueType(left.t, left.pos, "TBinop(String-concat:left-type)");
		final rightMapping = bodyValueType(right.t, right.pos, "TBinop(String-concat:right-type)");
		var leftValue = lowerStringConcatOperand(left, leftMapping, resultMapping, "TBinop(String-concat:left)");
		leftValue = stabilizeFreshManagedString(leftValue, left.pos, "string-concat-left");
		final stagedLeft = stageFlowValue(leftValue, left, expressionCreatesFlow(right), "string-concat-left");
		var rightValue = lowerStringConcatOperand(right, rightMapping, resultMapping, "TBinop(String-concat:right)");
		rightValue = stabilizeFreshManagedString(rightValue, right.pos, "string-concat-right");
		final stableLeftValue = restoreStagedLoweredValue(stagedLeft, "string-concat-left-load");
		return lowerManagedStringConcatValues(expression, stableLeftValue, rightValue, resultMapping, "string-concat");
	}

	/**
		Convert one operand according to Haxe's typed String-concatenation rule.

		Haxe permits `String + value` and inserts the value's language-defined
		spelling. Keeping that conversion here preserves left-to-right evaluation
		and gives each admitted source family one explicit semantic owner.
	**/
	function lowerStringConcatOperand(expression:TypedExpr, mapping:CBodyValueType, resultMapping:CBodyValueType, role:String):LoweredValue {
		if (mapping.irType == IRTManagedString)
			return coerce(lowerValue(expression, mapping), mapping, expression.pos, role);
		return lowerStdStringValue(expression, mapping, resultMapping, role);
	}

	/** Build one owned concatenation after both immutable operands are stable borrows. */
	function lowerManagedStringConcatValues(expression:TypedExpr, leftValue:LoweredValue, rightValue:LoweredValue, resultMapping:CBodyValueType,
			role:String):LoweredValue {
		if (leftValue.type != IRTManagedString || rightValue.type != IRTManagedString)
			return unsupported(expression,
				("TBinop(String-concat:requires-managed-carriers:left="
					+ (typeKey(leftValue.type))
					+ ",right="
					+ (typeKey(rightValue.type))
					+ ")"));
		final source = sourceSpan(expression.pos);
		final result:HxcIRResult = {id: nextValueId(), type: IRTManagedString};
		appendInstruction(result, IRIOCall({
			dispatch: IRCDRuntime("string", "concat"),
			arguments: [leftValue.id, rightValue.id],
			returnType: IRTManagedString,
			failure: managedArrayFailure()
		}), source, role);
		registerValueTemporary(result.id, "string-concat-result");
		freshManagedStringValueIds.set(result.id, true);
		freshManagedStringValueRoles.set(result.id, role);
		runtimeRequirements.push(new CBodyRuntimeRequirement("string", "concat", "ordinary Haxe String concatenation", source, expression.pos));
		return {id: result.id, type: result.type, mapping: resultMapping};
	}

	function lowerBinary(expression:TypedExpr, operation:Binop, left:TypedExpr, right:TypedExpr):LoweredValue {
		if ((operation == OpEq || operation == OpNotEq) && (isDynamicSourceType(left.t) || isDynamicSourceType(right.t)))
			return lowerDynamicEquality(expression, operation, left, right);
		if (operation == OpAdd) {
			final resultMapping = bodyValueType(expression.t, expression.pos, "TBinop(String-concat:result-type)");
			if (resultMapping.irType == IRTManagedString)
				return lowerManagedStringConcat(expression, left, right, resultMapping);
		}
		if (operation == OpEq || operation == OpNotEq) {
			final enumIndexComparison = lowerEnumIndexComparison(expression, operation, left, right);
			if (enumIndexComparison != null)
				return enumIndexComparison;
			final importedEnumComparison = lowerImportedEnumEquality(expression, operation, left, right);
			if (importedEnumComparison != null)
				return importedEnumComparison;
		}
		if (operation == OpEq || operation == OpNotEq) {
			final leftMapping = isNullConstantExpression(left) ? null : nullEqualityValueMapping(left, "TBinop(class-equality:left-type)");
			final rightMapping = isNullConstantExpression(right) ? null : nullEqualityValueMapping(right, "TBinop(class-equality:right-type)");
			if (leftMapping != null && leftMapping.optionalValue() != null || rightMapping != null && rightMapping.optionalValue() != null) {
				return isNullConstantExpression(left)
					|| isNullConstantExpression(right) ? lowerOptionalNullEquality(expression, operation, left, right, leftMapping,
						rightMapping) : lowerOptionalScalarEquality(expression, operation, left, right, leftMapping, rightMapping);
			}
			if (leftMapping != null && leftMapping.classValue() != null || rightMapping != null && rightMapping.classValue() != null) {
				return lowerClassEquality(expression, operation, left, right, leftMapping, rightMapping);
			}
			if (leftMapping != null && leftMapping.arrayValue() != null || rightMapping != null && rightMapping.arrayValue() != null) {
				return lowerArrayReferenceEquality(expression, operation, left, right, leftMapping, rightMapping);
			}
			if (leftMapping != null
				&& leftMapping.stringMapValue() != null
				|| rightMapping != null
				&& rightMapping.stringMapValue() != null) {
				return lowerStringMapReferenceEquality(expression, operation, left, right, leftMapping, rightMapping);
			}
			if (leftMapping != null && leftMapping.enumValue() != null || rightMapping != null && rightMapping.enumValue() != null) {
				return lowerFieldlessEnumEquality(expression, operation, left, right, leftMapping, rightMapping);
			}
			if (leftMapping != null
				&& leftMapping.staticStringIdentity() != null
				|| rightMapping != null
				&& rightMapping.staticStringIdentity() != null) {
				return lowerStaticStringEquality(expression, operation, left, right, leftMapping, rightMapping);
			}
		}
		final leftValue = lowerValue(left);
		final leftValueLocal = expressionCreatesFlow(right) ? createFlowLocal(leftValue.mapping, leftValue.id, sourceSpan(left.pos), "binary-left") : null;
		final rightValue = lowerValue(right);
		final stableLeftValue = leftValueLocal == null ? leftValue : loadPlace({place: IRPLocal(leftValueLocal), mapping: leftValue.mapping, mutable: true},
			left.pos, "binary-left-load");
		return lowerBinaryValues(expression, operation, stableLeftValue, rightValue, "binary");
	}

	/**
		Compare two Dynamic values whose possible exact types are known.

		A local can hold one of several types after a branch or loop. The generated
		code then tests each pair of types that can be equal. Each test checks both
		exact types first, so at most one of them is true, and "not equal" on the
		partial answers joins them without a branch.

		A record is a C value, so each conversion to Dynamic copies it into a new
		wrapper and its Haxe identity is lost. The same object can also reach
		Dynamic through two different record types. A comparison could then answer
		false for one object, so the compiler rejects it.
	**/
	function lowerDynamicEquality(expression:TypedExpr, operation:Binop, left:TypedExpr, right:TypedExpr):LoweredValue {
		final leftValue = lowerDynamicOperand(left, "equality left");
		final stagedLeft = stageFlowValue(leftValue, left, expressionCreatesFlow(right), "dynamic-equality-left");
		final rightValue = lowerDynamicOperand(right, "equality right");
		final stableLeft = restoreStagedLoweredValue(stagedLeft, "dynamic-equality-left-load");
		final leftAdapter = requireDynamicAdapter(stableLeft, left.pos, "equality left");
		final rightAdapter = requireDynamicAdapter(rightValue, right.pos, "equality right");
		final leftTypes = possibleDynamicTypes(left, leftAdapter);
		if (leftTypes == null)
			return unsupported(left, "Dynamic(equality:local-can-hold-an-unknown-type)");
		final rightTypes = possibleDynamicTypes(right, rightAdapter);
		if (rightTypes == null)
			return unsupported(right, "Dynamic(equality:local-can-hold-an-unknown-type)");
		final pairs = comparableDynamicPairs(leftTypes, rightTypes);
		for (pair in pairs)
			if (pair.left.category == IRDCObject
				&& pair.right.category == IRDCObject
				&& (pair.left.storage == IRDSManagedWrapper || pair.right.storage == IRDSManagedWrapper))
				return unsupported(expression, "Dynamic(equality:record-identity-not-preserved)");
		final boolMapping = bodyValueType(expression.t, expression.pos, "Dynamic(equality-result)");
		if (boolMapping.irType != IRTBool)
			return unsupported(expression, "Dynamic(equality-result-is-not-Bool)");
		var equalId:Null<String> = null;
		for (pair in pairs) {
			final operationPlan = dynamicRegistry.requireEqual(pair.left, pair.right, sourceSpan(expression.pos));
			final equal:HxcIRResult = {id: nextValueId(), type: IRTBool};
			appendInstruction(equal, IRIODynamic(IRDEqual(stableLeft.id, rightValue.id, operationPlan.id)), sourceSpan(expression.pos), "dynamic-equality");
			final previousId = equalId;
			if (previousId == null) {
				equalId = equal.id;
			} else {
				final joined:HxcIRResult = {id: nextValueId(), type: IRTBool};
				appendInstruction(joined, IRIOBinary("haxe.bool.not-equal", previousId, equal.id, IRIStatic), sourceSpan(expression.pos),
					"dynamic-equality-join");
				equalId = joined.id;
			}
		}
		if (equalId == null)
			return unsupported(expression, "Dynamic(equality:no-type-pair)");
		registerDynamicRequirement("equal", expression);
		if (operation == OpEq)
			return {id: equalId, type: IRTBool, mapping: boolMapping};
		final result:HxcIRResult = {id: nextValueId(), type: IRTBool};
		appendInstruction(result, IRIOUnary("haxe.bool.not", equalId, IRIStatic), sourceSpan(expression.pos), "dynamic-not-equal");
		return {id: result.id, type: result.type, mapping: boolMapping};
	}

	/**
		Compare two values of the same header-owned C enum.

		Imported enums are nominal direct values, not Haxe tagged unions and not
		primitive integers. Treating them as records rejects valid `==`/`!=`, while
		erasing them to `Int` would lose the reviewed ABI type. This path preserves
		the imported instance in HxcIR, evaluates operands from left to right, and
		emits one structural C enum comparison. Struct imports and differently
		named enum types remain rejected.
	**/
	function lowerImportedEnumEquality(expression:TypedExpr, operation:Binop, left:TypedExpr, right:TypedExpr):Null<LoweredValue> {
		final leftMapping = isNullConstantExpression(left) ? null : bodyValueType(left.t, left.pos, "TBinop(c-import-enum-equality:left-type)");
		final rightMapping = isNullConstantExpression(right) ? null : bodyValueType(right.t, right.pos, "TBinop(c-import-enum-equality:right-type)");
		final leftImport = leftMapping == null ? null : leftMapping.importedValue();
		final rightImport = rightMapping == null ? null : rightMapping.importedValue();
		final hasImportedEnum = leftImport != null && leftImport.kind == CITEnum || rightImport != null && rightImport.kind == CITEnum;
		if (!hasImportedEnum)
			return null;
		if (leftMapping == null
			|| rightMapping == null
			|| leftImport == null
			|| rightImport == null
			|| leftImport.kind != CITEnum
			|| rightImport.kind != CITEnum
			|| leftImport.instanceId != rightImport.instanceId)
			return unsupported(expression, "TBinop(c-import-enum-equality-requires-matching-enums)");

		final leftValue = coerce(lowerValue(left, leftMapping), leftMapping, left.pos, "c-import-enum-equality-left");
		final stagedLeft = stageFlowValue(leftValue, left, expressionCreatesFlow(right), "c-import-enum-equality-left");
		final rightValue = coerce(lowerValue(right, rightMapping), rightMapping, right.pos, "c-import-enum-equality-right");
		final stableLeftId = restoreStagedValue(stagedLeft, "c-import-enum-equality-left");
		final boolMapping = bodyValueType(expression.t, expression.pos, "TBinop(c-import-enum-equality:result-type)");
		if (boolMapping.irType != IRTBool)
			return unsupported(expression, "TBinop(c-import-enum-equality-result-not-Bool)");
		final result:HxcIRResult = {id: nextValueId(), type: IRTBool};
		appendInstruction(result,
			IRIOBinary(operation == OpEq ? "haxe.c-import-enum.equal" : "haxe.c-import-enum.not-equal", stableLeftId, rightValue.id, IRIStatic),
			sourceSpan(expression.pos), "c-import-enum-equality");
		return {id: result.id, type: result.type, mapping: boolMapping};
	}

	/**
		Lower Haxe's internal `enumIndex value == tag` pattern as a nominal tag test.

		The Haxe optimizer rewrites a source switch with one interesting enum case
		and a wildcard into an integer-looking comparison. `TEnumIndex` is not an
		ordinary source-level Int operation: it is a compiler-only view of the
		enum's discriminant. Recover the original enum and named constructor here,
		then reuse HxcIR's checked tag-match operation. This keeps payload enums
		type-safe and lets generated C compare the readable discriminant field.

		Only equality or inequality against a compiler-provided constant tag is
		admitted. Other uses remain unsupported instead of exposing raw tag numbers
		as a general Haxe or C API.
	**/
	function lowerEnumIndexComparison(expression:TypedExpr, operation:Binop, left:TypedExpr, right:TypedExpr):Null<LoweredValue> {
		var subject = enumIndexSubject(left);
		var tagExpression = right;
		if (subject == null) {
			subject = enumIndexSubject(right);
			tagExpression = left;
		}
		if (subject == null)
			return null;
		if (enumIndexSubject(tagExpression) != null)
			return unsupported(expression, "TBinop(enum-index-comparison-requires-one-constant-tag)");

		final scopedSubject = lowerScopedEnumSwitchSubject(subject, "enum-index-subject");
		final subjectValue = scopedSubject.value;
		final enumValue = subjectValue.mapping.enumValue();
		if (enumValue == null)
			return unsupported(subject, "TBinop(enum-index-subject-lost)");
		final tagCase = enumSwitchCase(tagExpression, enumValue);
		final boolMapping = bodyValueType(expression.t, expression.pos, "TBinop(enum-index-result-type)");
		if (boolMapping.irType != IRTBool)
			return unsupported(expression, "TBinop(enum-index-result-not-Bool)");

		final source = sourceSpan(expression.pos);
		final matched:HxcIRResult = {id: nextValueId(), type: IRTBool};
		appendInstruction(matched, IRIOMatchTag(subjectValue.id, tagCase.name), source, "enum-index-match");
		appendScopedCleanupInstructions(scopedSubject.cleanupDepth);
		restoreCleanupDepth(scopedSubject.cleanupDepth);
		if (operation == OpEq)
			return {id: matched.id, type: matched.type, mapping: boolMapping};

		final negated:HxcIRResult = {id: nextValueId(), type: IRTBool};
		appendInstruction(negated, IRIOUnary("haxe.bool.not", matched.id, IRIStatic), source, "enum-index-not-match");
		return {id: negated.id, type: negated.type, mapping: boolMapping};
	}

	/**
		Preserve a nullable carrier hidden by Haxe's null-comparison casts.

		The Haxe typer wraps `Null<UInt>` in a cast when it builds `value == null`.
		That cast changes the expression's apparent type to UInt even though the
		comparison still asks whether the original optional value is absent. Prefer
		an inner tagged optional only at this equality-classification boundary; all
		ordinary casts continue through the normal checked conversion path.
	**/
	function nullEqualityValueMapping(expression:TypedExpr, node:String):CBodyValueType {
		final direct = nullEqualityDirectValueMapping(expression, node);
		if (direct.optionalValue() != null)
			return direct;
		return switch expression.expr {
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _):
				final innerMapping = nullEqualityValueMapping(inner, '$node.inner');
				innerMapping.optionalValue() == null ? direct : innerMapping;
			case _:
				direct;
		};
	}

	/**
		Find the tagged value beneath a wrapper inserted for null comparison.

		Type classification alone is not enough: lowering the outer UInt cast
		would unwrap the optional before asking whether it is null. Return the
		inner expression whose own mapping still carries the presence bit.
	**/
	function nullEqualityCarrierExpression(expression:TypedExpr, node:String):TypedExpr {
		final direct = nullEqualityDirectValueMapping(expression, node);
		if (direct.optionalValue() != null)
			return expression;
		return switch expression.expr {
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _):
				nullEqualityCarrierExpression(inner, '$node.inner');
			case _:
				expression;
		};
	}

	/** Use the representation already selected for a local when testing null. */
	function nullEqualityDirectValueMapping(expression:TypedExpr, node:String):CBodyValueType {
		return switch expression.expr {
			case TLocal(variable):
				final local = localTypesByCompilerId.get(variable.id);
				local == null ? bodyValueType(expression.t, expression.pos, node) : local;
			case _:
				bodyValueType(expression.t, expression.pos, node);
		};
	}

	/**
		Compare nullable immutable UTF-8 String views by Haxe value semantics.

		A general String comparison must distinguish Haxe `null` from every real
		String, including `""`. A direct source literal is always a real String,
		so the operation records that small proof in its closed operation name.
		The C emitter can then omit impossible null branches while preserving the
		source operand order and content comparison.
	**/
	function lowerStaticStringEquality(expression:TypedExpr, operation:Binop, left:TypedExpr, right:TypedExpr, leftMapping:Null<CBodyValueType>,
			rightMapping:Null<CBodyValueType>):LoweredValue {
		if (leftMapping == null && rightMapping == null)
			return unsupported(expression, "TBinop(String-equality-without-String-type)");
		final target = leftMapping == null ? rightMapping : leftMapping;
		if (target == null || target.staticStringIdentity() == null)
			return unsupported(expression, "TBinop(String-equality-target-not-String)");
		final leftIsNull = isNullConstantExpression(left);
		final rightIsNull = isNullConstantExpression(right);
		if (leftIsNull != rightIsNull) {
			final valueExpression = leftIsNull ? right : left;
			var value = coerce(lowerValue(valueExpression, target), target, valueExpression.pos, "TBinop(String-null-equality:value)");
			value = stabilizeFreshManagedString(value, valueExpression.pos, "string-null-equality");
			final boolMapping = bodyValueType(expression.t, expression.pos, "TBinop(String-null-equality:result-type)");
			if (boolMapping.irType != IRTBool)
				return unsupported(expression, "TBinop(String-null-equality:result-not-Bool)");
			final result:HxcIRResult = {id: nextValueId(), type: IRTBool};
			appendInstruction(result, IRIOUnary(operation == OpEq ? "haxe.string.is-null" : "haxe.string.is-not-null", value.id, IRIStatic),
				sourceSpan(expression.pos), "string-null-equality");
			final stableResult = createFlowLocal(boolMapping, result.id, sourceSpan(expression.pos), "string-null-equality-result");
			return loadPlace({place: IRPLocal(stableResult), mapping: boolMapping, mutable: false}, expression.pos, "string-null-equality-result");
		}
		if (leftMapping != null
			&& rightMapping != null
			&& (leftMapping.staticStringIdentity() == null || rightMapping.staticStringIdentity() == null))
			return unsupported(expression, "TBinop(String-equality-mixed-value-category)");
		var leftValue = coerce(lowerValue(left, target), target, left.pos, "TBinop(String-equality:left)");
		leftValue = stabilizeFreshManagedString(leftValue, left.pos, "string-equality-left");
		final stagedLeft = stageFlowValue(leftValue, left, expressionCreatesFlow(right), "string-equality-left");
		var rightValue = coerce(lowerValue(right, target), target, right.pos, "TBinop(String-equality:right)");
		rightValue = stabilizeFreshManagedString(rightValue, right.pos, "string-equality-right");
		final stableLeftId = restoreStagedValue(stagedLeft, "string-equality-left");
		final result:HxcIRResult = {id: nextValueId(), type: IRTBool};
		// A left operand that crosses right-side control flow is first saved in a
		// local. Do not claim the narrower literal proof after that structural
		// rewrite: HxcIR's verifier intentionally accepts only a direct constant.
		final leftLiteral = directStringLiteral(left) != null && !expressionCreatesFlow(right);
		final rightLiteral = directStringLiteral(right) != null;
		final proofSuffix = leftLiteral
			&& rightLiteral ? ".non-null" : leftLiteral ? ".left-non-null" : rightLiteral ? ".right-non-null" : "";
		appendInstruction(result,
			IRIOBinary(("" + (operation == OpEq ? "haxe.string.equal" : "haxe.string.not-equal") + proofSuffix), stableLeftId, rightValue.id, IRIStatic),
			sourceSpan(expression.pos), "string-equality");
		registerValueTemporary(result.id, "string-equality-result");
		final boolMapping = bodyValueType(expression.t, expression.pos, "TBinop(String-equality:result-type)");
		if (boolMapping.irType != IRTBool)
			return unsupported(expression, "TBinop(String-equality:result-not-Bool)");
		// Materialize before temporary String cleanup. A fresh runtime producer can
		// otherwise be released before an inlined comparison reaches its terminator.
		final stableResult = createFlowLocal(boolMapping, result.id, sourceSpan(expression.pos), "string-equality-result");
		return loadPlace({place: IRPLocal(stableResult), mapping: boolMapping, mutable: false}, expression.pos, "string-equality-result");
	}

	/**
	 * Compare a direct optional record with `null` through its explicit presence bit.
	 *
	 * C structs have no built-in null value, so comparing the whole generated struct
	 * would be both invalid C and the wrong semantic question. This operation names
	 * the real Haxe intent and lets the validated C layer emit `has_value` directly.
	 */
	function lowerOptionalNullEquality(expression:TypedExpr, operation:Binop, left:TypedExpr, right:TypedExpr, leftMapping:Null<CBodyValueType>,
			rightMapping:Null<CBodyValueType>):LoweredValue {
		final leftIsNull = isNullConstantExpression(left);
		final rightIsNull = isNullConstantExpression(right);
		if (leftIsNull == rightIsNull)
			return unsupported(expression, "TBinop(direct-optional-equality-requires-exactly-one-null-operand)");
		final optionalMapping = leftIsNull ? rightMapping : leftMapping;
		if (optionalMapping == null || optionalMapping.optionalValue() == null)
			return unsupported(expression, "TBinop(direct-optional-equality-mixed-value-category)");
		final valueExpression = nullEqualityCarrierExpression(leftIsNull ? right : left, "TBinop(direct-optional-null-equality:carrier)");
		var value = coerce(lowerValue(valueExpression, optionalMapping), optionalMapping, valueExpression.pos, "TBinop(direct-optional-null-equality:value)");
		value = stabilizeFreshManagedOptional(value, valueExpression.pos, "optional-null-equality");
		final boolMapping = bodyValueType(expression.t, expression.pos, "TBinop(direct-optional-null-equality:result-type)");
		if (boolMapping.irType != IRTBool)
			return unsupported(expression, "TBinop(direct-optional-null-equality:result-not-Bool)");
		final result:HxcIRResult = {id: nextValueId(), type: IRTBool};
		appendInstruction(result, IRIOUnary(operation == OpEq ? "haxe.direct-optional.is-null" : "haxe.direct-optional.is-not-null", value.id, IRIStatic),
			sourceSpan(expression.pos), "direct-optional-null-equality");
		return {id: result.id, type: result.type, mapping: boolMapping};
	}

	/**
	 * Compare one nullable direct value with one non-null value of its payload type.
	 *
	 * A tagged `Null<T>` first branches on its presence bit. When present, a
	 * primitive payload uses primitive equality and a payload-free Haxe enum uses
	 * its already validated nominal tag equality. Payload enums remain excluded:
	 * their nested values need a separate structural Haxe equality contract.
	 */
	function lowerOptionalScalarEquality(expression:TypedExpr, operation:Binop, left:TypedExpr, right:TypedExpr, leftMapping:Null<CBodyValueType>,
			rightMapping:Null<CBodyValueType>):LoweredValue {
		final optionalOnLeft = leftMapping != null && leftMapping.optionalValue() != null;
		final optionalOnRight = rightMapping != null && rightMapping.optionalValue() != null;
		if (optionalOnLeft == optionalOnRight)
			return unsupported(expression, "TBinop(direct-optional-scalar-equality-requires-one-optional)");
		final optionalMapping = optionalOnLeft ? leftMapping : rightMapping;
		if (optionalMapping == null)
			return unsupported(expression, "TBinop(direct-optional-scalar-equality-lost-optional)");
		final optional = optionalMapping.optionalValue();
		if (optional == null)
			return unsupported(expression, "TBinop(direct-optional-scalar-equality-lost-payload)");
		final payloadPrimitive = optional.payload.primitiveMapping();
		final payloadEnum = optional.payload.enumValue();
		if (payloadPrimitive == null && (payloadEnum == null || payloadEnum.representation != CBERNativeEnum))
			return unsupported(expression, "TBinop(direct-optional-scalar-equality-payload-not-primitive)");
		final optionalExpression = optionalOnLeft ? left : right;
		final scalarExpression = optionalOnLeft ? right : left;
		final optionalValue = coerce(lowerValue(optionalExpression, optionalMapping), optionalMapping, optionalExpression.pos,
			"TBinop(direct-optional-scalar-equality:optional)");
		final scalarValue = coerce(lowerValue(scalarExpression, optional.payload), optional.payload, scalarExpression.pos,
			"TBinop(direct-optional-scalar-equality:scalar)");
		final boolMapping = bodyValueType(expression.t, expression.pos, "TBinop(direct-optional-scalar-equality:result)");
		if (boolMapping.irType != IRTBool)
			return unsupported(expression, "TBinop(direct-optional-scalar-equality:result-not-Bool)");
		final source = sourceSpan(expression.pos);
		// The comparison below introduces a new control-flow block. Values defined
		// only in the predecessor do not magically exist in that block, so save
		// both evaluated operands in locals and load them after taking the
		// present-value edge. This also keeps the source's left-to-right order.
		final optionalLocal = createFlowLocal(optionalMapping, optionalValue.id, source, "optional-scalar-equality-optional");
		final scalarLocal = createFlowLocal(optional.payload, scalarValue.id, source, "optional-scalar-equality-scalar");
		final absent:HxcIRResult = {id: nextValueId(), type: IRTBool};
		appendInstruction(absent, IRIOConstant(IRCBool(operation == OpNotEq)), source, "optional-scalar-absent-result");
		final resultLocal = createFlowLocal(boolMapping, absent.id, source, "optional-scalar-equality-result");
		final present:HxcIRResult = {id: nextValueId(), type: IRTBool};
		final optionalForPresence = loadPlace({place: IRPLocal(optionalLocal), mapping: optionalMapping, mutable: false}, optionalExpression.pos,
			"optional-scalar-presence-load");
		appendInstruction(present, IRIOUnary("haxe.direct-optional.is-not-null", optionalForPresence.id, IRIStatic), source, "optional-scalar-present");
		final compareBlock = createGeneratedBlock("optional-scalar-compare", source);
		final joinBlock = createGeneratedBlock("optional-scalar-join", source);
		currentBlock.terminator = {kind: IRTBranch(present.id, edge(compareBlock.id), edge(joinBlock.id)), source: source};
		currentBlock = compareBlock;
		final optionalForCompare = loadPlace({place: IRPLocal(optionalLocal), mapping: optionalMapping, mutable: false}, optionalExpression.pos,
			"optional-scalar-compare-optional-load");
		final scalarForCompare = loadPlace({place: IRPLocal(scalarLocal), mapping: optional.payload, mutable: false}, scalarExpression.pos,
			"optional-scalar-compare-scalar-load");
		appendInstruction(null, IRIONullCheck(optionalForCompare.id, IRNCPCheckedAbort(Std.string(context.profile), Std.string(context.buildMode))), source,
			"optional-scalar-present-proof");
		final payload:HxcIRResult = {id: nextValueId(), type: optional.payload.irType};
		appendInstruction(payload, IRIOConvert(optionalForCompare.id, IRCNullableUnwrap, optional.payload.irType, IRIStatic, null), source,
			"optional-scalar-unwrap");
		final compared = if (payloadPrimitive != null) {
			lowerBinaryValues(expression, operation, {id: payload.id, type: payload.type, mapping: optional.payload}, scalarForCompare,
				"optional-scalar-compare", boolMapping);
		} else {
			/*
				`payloadEnum` can only be null when the admission check above
				returned. Both operands were coerced to the optional's exact payload
				type, so this reuses the same nominal, payload-free tag comparison as
				ordinary `EnumValue == EnumValue`.
			 */
			final result:HxcIRResult = {id: nextValueId(), type: IRTBool};
			appendInstruction(result,
				IRIOBinary(operation == OpEq ? "haxe.enum-tag.equal" : "haxe.enum-tag.not-equal", payload.id, scalarForCompare.id, IRIStatic), source,
				"optional-enum-compare");
			({id: result.id, type: result.type, mapping: boolMapping} : LoweredValue);
		};
		appendInstruction(null, IRIOStore(IRPLocal(resultLocal), compared.id), source, "optional-scalar-store");
		currentBlock.terminator = {kind: IRTJump(edge(joinBlock.id)), source: source};
		currentBlock = joinBlock;
		return loadPlace({place: IRPLocal(resultLocal), mapping: boolMapping, mutable: true}, expression.pos, "optional-scalar-result-load");
	}

	/**
	 * Compare two values of the same fieldless enum through their native C tags.
	 *
	 * Payload enums need a separate, explicit Haxe equality contract: comparing
	 * their outer C structs would be invalid C and would not define how nested
	 * values participate. The fieldless representation contains only the tag, so
	 * direct comparison is complete and preserves ordinary Haxe `==`/`!=`.
	 */
	function lowerFieldlessEnumEquality(expression:TypedExpr, operation:Binop, left:TypedExpr, right:TypedExpr, leftMapping:Null<CBodyValueType>,
			rightMapping:Null<CBodyValueType>):LoweredValue {
		if (leftMapping == null || rightMapping == null)
			return unsupported(expression, "TBinop(fieldless-enum-equality-does-not-admit-null)");
		final leftEnum = leftMapping.enumValue();
		final rightEnum = rightMapping.enumValue();
		if (leftEnum == null || rightEnum == null)
			return unsupported(expression, "TBinop(fieldless-enum-equality-mixed-value-category)");
		if (leftEnum.instanceId != rightEnum.instanceId)
			return unsupported(expression, ("TBinop(unrelated-enum-equality:" + leftEnum.haxePath + "->" + rightEnum.haxePath + ")"));
		if (leftEnum.representation != CBERNativeEnum || rightEnum.representation != CBERNativeEnum) {
			final leftCase = fieldlessEnumConstantCase(left, leftEnum);
			final rightCase = fieldlessEnumConstantCase(right, rightEnum);
			if (leftCase != null || rightCase != null)
				return lowerPayloadEnumTagEquality(expression, operation, left, right, leftEnum, leftCase, rightCase);
			return unsupported(expression, ("TBinop(payload-enum-equality-requires-structural-semantics:" + leftEnum.haxePath + ")"));
		}

		final leftValue = coerce(lowerValue(left, leftMapping), leftMapping, left.pos, "TBinop(fieldless-enum-equality:left)");
		final leftValueLocal = expressionCreatesFlow(right) ? createFlowLocal(leftMapping, leftValue.id, sourceSpan(left.pos),
			"fieldless-enum-equality-left") : null;
		final rightValue = coerce(lowerValue(right, rightMapping), rightMapping, right.pos, "TBinop(fieldless-enum-equality:right)");
		final stableLeft = leftValueLocal == null ? leftValue : loadPlace({place: IRPLocal(leftValueLocal), mapping: leftMapping, mutable: true}, left.pos,
			"fieldless-enum-equality-left-load");
		final boolMapping = bodyValueType(expression.t, expression.pos, "TBinop(fieldless-enum-equality:result-type)");
		if (boolMapping.irType != IRTBool)
			return unsupported(expression, "TBinop(fieldless-enum-equality:result-not-Bool)");
		final result:HxcIRResult = {id: nextValueId(), type: IRTBool};
		appendInstruction(result, IRIOBinary(operation == OpEq ? "haxe.enum-tag.equal" : "haxe.enum-tag.not-equal", stableLeft.id, rightValue.id, IRIStatic),
			sourceSpan(expression.pos), "fieldless-enum-equality");
		return {id: result.id, type: result.type, mapping: boolMapping};
	}

	/** Resolve a same-enum constructor constant only when it carries no payload. */
	function fieldlessEnumConstantCase(expression:TypedExpr, value:CPreparedBodyEnumInstance):Null<CPreparedBodyEnumCase> {
		final constructor = enumConstructor(expression);
		if (constructor == null)
			return null;
		final owner = constructor.reference.get();
		if (owner.pack.concat([owner.name]).join(".") != value.haxePath)
			return null;
		final tagCase = value.tagCase(constructor.field.name);
		return tagCase != null && tagCase.payload.length == 0 ? tagCase : null;
	}

	/** Compare one payload enum value with a fieldless constructor by discriminant. */
	function lowerPayloadEnumTagEquality(expression:TypedExpr, operation:Binop, left:TypedExpr, right:TypedExpr, value:CPreparedBodyEnumInstance,
			leftCase:Null<CPreparedBodyEnumCase>, rightCase:Null<CPreparedBodyEnumCase>):LoweredValue {
		final tagCase = rightCase != null ? rightCase : leftCase;
		if (tagCase == null)
			return unsupported(expression, ("TBinop(payload-enum-tag-equality-lost-constant:" + value.haxePath + ")"));
		final subject = rightCase != null ? left : right;
		final scopedSubject = lowerScopedEnumSwitchSubject(subject, "payload-enum-tag-equality-subject");
		final subjectEnum = scopedSubject.value.mapping.enumValue();
		if (subjectEnum == null || subjectEnum.instanceId != value.instanceId)
			return unsupported(subject, ("TBinop(payload-enum-tag-equality-subject-mismatch:" + value.haxePath + ")"));
		final boolMapping = bodyValueType(expression.t, expression.pos, "TBinop(payload-enum-tag-equality:result-type)");
		if (boolMapping.irType != IRTBool)
			return unsupported(expression, "TBinop(payload-enum-tag-equality:result-not-Bool)");
		final source = sourceSpan(expression.pos);
		final matched:HxcIRResult = {id: nextValueId(), type: IRTBool};
		appendInstruction(matched, IRIOMatchTag(scopedSubject.value.id, tagCase.name), source, "payload-enum-tag-match");
		appendScopedCleanupInstructions(scopedSubject.cleanupDepth);
		restoreCleanupDepth(scopedSubject.cleanupDepth);
		if (operation == OpEq)
			return {id: matched.id, type: matched.type, mapping: boolMapping};
		final negated:HxcIRResult = {id: nextValueId(), type: IRTBool};
		appendInstruction(negated, IRIOUnary("haxe.bool.not", matched.id, IRIStatic), source, "payload-enum-tag-not-match");
		return {id: negated.id, type: negated.type, mapping: boolMapping};
	}

	function lowerClassEquality(expression:TypedExpr, operation:Binop, left:TypedExpr, right:TypedExpr, leftMapping:Null<CBodyValueType>,
			rightMapping:Null<CBodyValueType>):LoweredValue {
		if (leftMapping == null && rightMapping == null)
			return unsupported(expression, "TBinop(class-reference-equality-without-nominal-type)");
		final target:CBodyValueType = if (leftMapping == null) {
			rightMapping;
		} else if (rightMapping == null) {
			leftMapping;
		} else {
			final leftClass = leftMapping.classValue();
			final rightClass = rightMapping.classValue();
			if (leftClass == null || rightClass == null)
				return unsupported(expression, "TBinop(class-reference-equality-mixed-value-category)");
			if (leftClass.isDescendantOf(rightClass)) {
				rightMapping;
			} else if (rightClass.isDescendantOf(leftClass)) {
				leftMapping;
			} else {
				return unsupported(expression, ("TBinop(unrelated-class-reference-equality:" + leftClass.haxePath + "->" + rightClass.haxePath + ")"));
			}
		};
		if (target.classValue() == null)
			return unsupported(expression, "TBinop(class-reference-equality-target-not-class)");
		final leftValue = coerce(lowerValue(left, target), target, left.pos, "TBinop(class-reference-equality:left)");
		final leftValueLocal = expressionCreatesFlow(right) ? createFlowLocal(target, leftValue.id, sourceSpan(left.pos), "class-equality-left") : null;
		final rightValue = coerce(lowerValue(right, target), target, right.pos, "TBinop(class-reference-equality:right)");
		final stableLeft = leftValueLocal == null ? leftValue : loadPlace({place: IRPLocal(leftValueLocal), mapping: target, mutable: true}, left.pos,
			"class-equality-left-load");
		final boolMapping = bodyValueType(expression.t, expression.pos, "TBinop(class-reference-equality:result-type)");
		if (boolMapping.irType != IRTBool)
			return unsupported(expression, "TBinop(class-reference-equality:result-not-Bool)");
		final result:HxcIRResult = {id: nextValueId(), type: IRTBool};
		appendInstruction(result,
			IRIOBinary(operation == OpEq ? "haxe.class-reference.equal" : "haxe.class-reference.not-equal", stableLeft.id, rightValue.id, IRIStatic),
			sourceSpan(expression.pos), "class-reference-equality");
		return {id: result.id, type: result.type, mapping: boolMapping};
	}

	/**
		Compare Haxe Array references by identity, including explicit `null`.

		An Array is already one nullable C pointer carrier. This operation compares
		those pointers directly; it does not inspect elements or add a tagged
		optional wrapper around the reference. Fresh operands get cleanup-owned
		locals before later operands run. The Boolean is materialized before those
		locals are released, so an inlined return never compares released pointers.
	**/
	function lowerArrayReferenceEquality(expression:TypedExpr, operation:Binop, left:TypedExpr, right:TypedExpr, leftMapping:Null<CBodyValueType>,
			rightMapping:Null<CBodyValueType>):LoweredValue {
		if (leftMapping == null && rightMapping == null)
			return unsupported(expression, "TBinop(array-reference-equality-without-Array-type)");
		final target = leftMapping == null ? rightMapping : leftMapping;
		if (target == null || target.arrayValue() == null)
			return unsupported(expression, "TBinop(array-reference-equality-target-not-Array)");
		if (leftMapping != null
			&& rightMapping != null
			&& (leftMapping.arrayValue() == null
				|| rightMapping.arrayValue() == null
				|| typeKey(leftMapping.irType) != typeKey(rightMapping.irType)))
			return unsupported(expression, "TBinop(array-reference-equality-requires-matching-specializations)");
		var leftValue = coerce(lowerValue(left, target), target, left.pos, "TBinop(array-reference-equality:left)");
		leftValue = stabilizeFreshManagedArray(leftValue, left.pos, "array-reference-equality-left");
		final stagedLeft = stageFlowValue(leftValue, left, expressionCreatesFlow(right), "array-reference-equality-left");
		var rightValue = coerce(lowerValue(right, target), target, right.pos, "TBinop(array-reference-equality:right)");
		rightValue = stabilizeFreshManagedArray(rightValue, right.pos, "array-reference-equality-right");
		final stableLeftId = restoreStagedValue(stagedLeft, "array-reference-equality-left");
		final boolMapping = bodyValueType(expression.t, expression.pos, "TBinop(array-reference-equality:result-type)");
		if (boolMapping.irType != IRTBool)
			return unsupported(expression, "TBinop(array-reference-equality:result-not-Bool)");
		final result:HxcIRResult = {id: nextValueId(), type: IRTBool};
		appendInstruction(result,
			IRIOBinary(operation == OpEq ? "haxe.array-reference.equal" : "haxe.array-reference.not-equal", stableLeftId, rightValue.id, IRIStatic),
			sourceSpan(expression.pos), "array-reference-equality");
		final stableResult = createFlowLocal(boolMapping, result.id, sourceSpan(expression.pos), "array-reference-equality-result");
		return loadPlace({place: IRPLocal(stableResult), mapping: boolMapping, mutable: false}, expression.pos, "array-reference-equality-result");
	}

	/**
		Compare Haxe StringMap references by identity, including explicit `null`.

		A StringMap is one shared mutable object represented by a nullable C
		pointer. Equality therefore compares the pointer carriers; it does not walk
		keys or compare entries.
	**/
	function lowerStringMapReferenceEquality(expression:TypedExpr, operation:Binop, left:TypedExpr, right:TypedExpr, leftMapping:Null<CBodyValueType>,
			rightMapping:Null<CBodyValueType>):LoweredValue {
		if (leftMapping == null && rightMapping == null)
			return unsupported(expression, "TBinop(string-map-reference-equality-without-StringMap-type)");
		final target = leftMapping == null ? rightMapping : leftMapping;
		if (target == null || target.stringMapValue() == null)
			return unsupported(expression, "TBinop(string-map-reference-equality-target-not-StringMap)");
		if (leftMapping != null
			&& rightMapping != null
			&& (leftMapping.stringMapValue() == null
				|| rightMapping.stringMapValue() == null
				|| typeKey(leftMapping.irType) != typeKey(rightMapping.irType)))
			return unsupported(expression, "TBinop(string-map-reference-equality-requires-matching-specializations)");
		final leftValue = coerce(lowerValue(left, target), target, left.pos, "TBinop(string-map-reference-equality:left)");
		final stagedLeft = stageFlowValue(leftValue, left, expressionCreatesFlow(right), "string-map-reference-equality-left");
		final rightValue = coerce(lowerValue(right, target), target, right.pos, "TBinop(string-map-reference-equality:right)");
		final stableLeftId = restoreStagedValue(stagedLeft, "string-map-reference-equality-left");
		final boolMapping = bodyValueType(expression.t, expression.pos, "TBinop(string-map-reference-equality:result-type)");
		if (boolMapping.irType != IRTBool)
			return unsupported(expression, "TBinop(string-map-reference-equality:result-not-Bool)");
		final result:HxcIRResult = {id: nextValueId(), type: IRTBool};
		appendInstruction(result,
			IRIOBinary(operation == OpEq ? "haxe.string-map-reference.equal" : "haxe.string-map-reference.not-equal", stableLeftId, rightValue.id, IRIStatic),
			sourceSpan(expression.pos), "string-map-reference-equality");
		return {id: result.id, type: result.type, mapping: boolMapping};
	}

	static function isNullConstantExpression(expression:TypedExpr):Bool {
		return switch expression.expr {
			case TConst(TNull): true;
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): isNullConstantExpression(inner);
			case _: false;
		};
	}

	function tryLowerUIntIntrinsic(expression:TypedExpr, inner:TypedExpr, target:CPrimitiveTypeMapping):UIntIntrinsicResult {
		if (target.sourceType != CPHaxeUInt || target.nullability != CPNonNullable) {
			return UIIntrinsicNotMatched;
		}
		final candidate = unwrapPatternExpression(inner);
		switch candidate.expr {
			case TBinop(operation, left, right):
				final leftUInt = extractUIntBitValue(left);
				if (leftUInt == null) {
					return UIIntrinsicNotMatched;
				}
				final rightSource = switch operation {
					case OpShl | OpShr | OpUShr: right;
					case OpAdd | OpSub | OpMult | OpAnd | OpOr | OpXor:
						extractUIntBitValue(right);
					case _:
						null;
				};
				if (rightSource == null) {
					return UIIntrinsicNotMatched;
				}
				return UIIntrinsicLowered(lowerUIntBinary(expression, operation, leftUInt, rightSource, target));
			case TCall(callee, arguments) if (isStdInt(callee) && arguments.length == 1):
				final modulo = unwrapPatternExpression(arguments[0]);
				switch modulo.expr {
					case TBinop(OpMod, left, right):
						final leftUInt = extractUIntFloatValue(left);
						final rightUInt = extractUIntFloatValue(right);
						if (leftUInt != null && rightUInt != null) {
							return UIIntrinsicLowered(lowerUIntBinary(expression, OpMod, leftUInt, rightUInt, target));
						}
					case _:
				}
			case _:
		}
		return UIIntrinsicNotMatched;
	}

	function lowerUIntBinary(expression:TypedExpr, operation:Binop, leftExpression:TypedExpr, rightExpression:TypedExpr,
			target:CPrimitiveTypeMapping):LoweredValue {
		final leftValue = lowerValue(leftExpression);
		final rightValue = lowerValue(rightExpression);
		return lowerBinaryValues(expression, operation, leftValue, rightValue, "uint-intrinsic", CBodyValueType.primitive(target));
	}

	function extractUIntBitValue(expression:TypedExpr):Null<TypedExpr> {
		final candidate = unwrapPatternExpression(expression);
		final mapping = switch CPrimitiveTypeMapper.map(applyCurrentSpecialization(candidate.t), context.profile) {
			case CTPrimitive(value): value;
			case _: return null;
		};
		return mapping.sourceType == CPHaxeUInt && mapping.nullability == CPNonNullable ? candidate : null;
	}

	/** Recognize the pinned `UInt.toFloat()` expansion without treating arbitrary blocks as intrinsics. */
	function extractUIntFloatValue(expression:TypedExpr):Null<TypedExpr> {
		final candidate = unwrapPatternExpression(expression);
		final expressions = switch candidate.expr {
			case TBlock(values) if (values.length == 2): values;
			case _: return null;
		};
		final declaration = switch expressions[0].expr {
			case TVar(variable, initializer) if (initializer != null): {variable: variable, initializer: initializer};
			case _: return null;
		};
		final source = extractUIntBitValue(declaration.initializer);
		if (source == null) {
			return null;
		}
		final branches = switch expressions[1].expr {
			case TIf(condition, whenTrue, whenFalse) if (whenFalse != null): {condition: condition, whenTrue: whenTrue, whenFalse: whenFalse};
			case _: return null;
		};
		if (!matchesNegativeLocalTest(branches.condition, declaration.variable.id)
			|| !matchesUIntFloatNegativeBranch(branches.whenTrue, declaration.variable.id)
			|| !matchesUIntFloatNonNegativeBranch(branches.whenFalse, declaration.variable.id)) {
			return null;
		}
		return source;
	}

	function matchesNegativeLocalTest(expression:TypedExpr, variableId:Int):Bool {
		final candidate = unwrapPatternExpression(expression);
		return switch candidate.expr {
			case TBinop(OpLt, left, right): isLocal(left, variableId) && isIntegerConstant(right, "0");
			case _: false;
		};
	}

	function matchesUIntFloatNegativeBranch(expression:TypedExpr, variableId:Int):Bool {
		final candidate = unwrapValueBlock(expression);
		return switch candidate.expr {
			case TBinop(OpAdd, left, right): isFloatConstant(left, "4294967296") && isLocal(right, variableId);
			case _: false;
		};
	}

	function matchesUIntFloatNonNegativeBranch(expression:TypedExpr, variableId:Int):Bool {
		final candidate = unwrapValueBlock(expression);
		return switch candidate.expr {
			case TBinop(OpAdd, left, right): isLocal(left, variableId) && isFloatConstant(right, "0");
			case _: false;
		};
	}

	function unwrapValueBlock(expression:TypedExpr):TypedExpr {
		final candidate = unwrapPatternExpression(expression);
		return switch candidate.expr {
			case TBlock(expressions) if (expressions.length == 1): unwrapValueBlock(expressions[0]);
			case _: candidate;
		};
	}

	function unwrapPatternExpression(expression:TypedExpr):TypedExpr {
		return switch expression.expr {
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): unwrapPatternExpression(inner);
			case _: expression;
		};
	}

	static function isLocal(expression:TypedExpr, variableId:Int):Bool {
		return switch expression.expr {
			case TLocal(variable): variable.id == variableId;
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): isLocal(inner, variableId);
			case _: false;
		};
	}

	static function isIntegerConstant(expression:TypedExpr, expected:String):Bool {
		return switch expression.expr {
			case TConst(TInt(value)): Std.string(value) == expected;
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): isIntegerConstant(inner, expected);
			case _: false;
		};
	}

	static function isFloatConstant(expression:TypedExpr, expectedWhole:String):Bool {
		return switch expression.expr {
			case TConst(TFloat(value)): final lower = value.toLowerCase(); lower == expectedWhole || lower == expectedWhole + ".0";
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): isFloatConstant(inner, expectedWhole);
			case _: false;
		};
	}

	function lowerBinaryValues(expression:TypedExpr, operation:Binop, leftValue:LoweredValue, rightValue:LoweredValue, role:String,
			?expectedResult:CBodyValueType):LoweredValue {
		final semanticOperation = primitiveBinaryOperator(operation, expression);
		final resultType = expectedResult == null ? bodyValueType(expression.t, expression.pos, 'TBinop($operation:result-type)') : expectedResult;
		final leftPrimitive = requirePrimitiveOperand(leftValue.mapping, expression.pos, 'TBinop($operation:left-type)');
		final rightPrimitive = requirePrimitiveOperand(rightValue.mapping, expression.pos, 'TBinop($operation:right-type)');
		final resultMapping = requirePrimitive(resultType, expression.pos, 'TBinop($operation:result-type)');
		final decision = switch CPrimitiveSemantics.binaryOperation(semanticOperation, leftPrimitive, rightPrimitive, resultMapping) {
			case CPBOperationAllowed(value): value;
			case CPBOperationRejected(reason): return unsupported(expression, 'TBinop($operation:$reason)');
		};
		switch decision.implementation {
			case IRIStatic | IRIProgramLocal(_):
			case IRIRuntime(featureId):
				return unsupported(expression, 'TBinop($operation:primitive-operation-must-not-use-runtime:$featureId)');
		}
		// Inspect the literal before operand coercion inserts an Int-to-Float conversion.
		// The validator later follows the actual divisor through that same conversion.
		var implementation = decision.implementation;
		if (decision.operationId == "haxe.f64.divide" && currentBlock.instructions.length > 0) {
			final producer = currentBlock.instructions[currentBlock.instructions.length - 1];
			if (producer.result != null && producer.result.id == rightValue.id && HxcIRValidator.isNonzeroDivisionLiteral(producer))
				implementation = IRIStatic;
		}
		final left = coerce(leftValue, CBodyValueType.primitive(decision.leftOperand), expression.pos, 'TBinop($operation:left)');
		final right = coerce(rightValue, CBodyValueType.primitive(decision.rightOperand), expression.pos, 'TBinop($operation:right)');
		final result:HxcIRResult = {id: nextValueId(), type: decision.result.irType};
		appendInstruction(result, IRIOBinary(decision.operationId, left.id, right.id, implementation), sourceSpan(expression.pos), role);
		return {id: result.id, type: result.type, mapping: CBodyValueType.primitive(decision.result)};
	}

	function lowerUnary(expression:TypedExpr, operation:Unop, operandExpression:TypedExpr):LoweredValue {
		final semanticOperation = switch operation {
			case OpNeg: CPUONegate;
			case OpNegBits: CPUOBitwiseNot;
			case OpNot: CPUOLogicalNot;
			case _: return unsupported(expression, 'TUnop($operation)');
		};
		final operandValue = lowerValue(operandExpression);
		final resultMapping = primitiveMapping(expression.t, expression.pos, 'TUnop($operation:result-type)');
		final operandMapping = requirePrimitive(operandValue.mapping, expression.pos, 'TUnop($operation:operand-type)');
		final decision = switch CPrimitiveSemantics.unaryOperation(semanticOperation, operandMapping, resultMapping) {
			case CPUOperationAllowed(value): value;
			case CPUOperationRejected(reason): return unsupported(expression, 'TUnop($operation:$reason)');
		};
		switch decision.implementation {
			case IRIStatic | IRIProgramLocal(_):
			case IRIRuntime(featureId):
				return unsupported(expression, 'TUnop($operation:primitive-operation-must-not-use-runtime:$featureId)');
		}
		final operand = coerce(operandValue, CBodyValueType.primitive(decision.operand), expression.pos, 'TUnop($operation:operand)');
		final result:HxcIRResult = {id: nextValueId(), type: decision.result.irType};
		appendInstruction(result, IRIOUnary(decision.operationId, operand.id, decision.implementation), sourceSpan(expression.pos), "unary");
		return {id: result.id, type: result.type, mapping: CBodyValueType.primitive(decision.result)};
	}

	function lowerUpdate(expression:TypedExpr, targetExpression:TypedExpr, postFix:Bool, increment:Bool):LoweredValue {
		final managedArrayUpdate = lowerManagedArrayUpdate(expression, targetExpression, postFix, increment);
		if (managedArrayUpdate != null)
			return managedArrayUpdate;
		final target = lowerPlace(targetExpression);
		if (!target.mutable) {
			unsupported(targetExpression, ("TUnop(" + (increment ? "OpIncrement" : "OpDecrement") + ":immutable-place)"));
		}
		final role = increment ? "increment" : "decrement";
		final oldValue = loadPlace(target, targetExpression.pos, role + "-load");
		final oneResult:HxcIRResult = {id: nextValueId(), type: target.mapping.irType};
		final one = switch target.mapping.irType {
			case IRTInt(_, _): IRCInt("1");
			case IRTFloat(64): IRCFloat("1.0");
			case _: return unsupported(expression, ("TUnop(" + (increment ? "OpIncrement" : "OpDecrement") + ":non-numeric)"));
		};
		appendInstruction(oneResult, IRIOConstant(one), sourceSpan(expression.pos), role + "-one");
		final oneValue:LoweredValue = {id: oneResult.id, type: oneResult.type, mapping: target.mapping};
		final nextValue = lowerBinaryValues(expression, increment ? OpAdd : OpSub, oldValue, oneValue, role, target.mapping);
		appendInstruction(null, IRIOStore(target.place, nextValue.id), sourceSpan(expression.pos), role + "-store");
		return postFix ? oldValue : nextValue;
	}

	/**
	 * Lower `array[index]++` and its prefix/decrement neighbors through hxrt.
	 *
	 * An ordinary resizable Haxe `Array` is a managed reference, not an inline C
	 * place. The fixed-array path therefore cannot store through `IRPIndex`.
	 * Evaluate the receiver and index once, perform the same checked read and
	 * checked write used by indexed compound assignment, and return either the
	 * old or new scalar according to Haxe's postfix/prefix contract.
	 */
	function lowerManagedArrayUpdate(expression:TypedExpr, targetExpression:TypedExpr, postFix:Bool, increment:Bool):Null<LoweredValue> {
		final indexed = switch unwrapExpression(targetExpression).expr {
			case TArray(collection, index): {collection: collection, index: index};
			case _: return null;
		};
		if (!CBodyArrayRecognition.isCoreArrayType(indexed.collection.t))
			return null;
		final receiverMapping = bodyValueType(indexed.collection.t, indexed.collection.pos, "TArray(update:receiver-type)");
		final array = receiverMapping.arrayValue();
		if (array == null)
			return null;
		if (typeKey(array.element.irType) != typeKey(IRTInt(32, true)))
			return unsupported(expression, ("TUnop(" + (increment ? "OpIncrement" : "OpDecrement") + ":Array-element-must-be-Int)"));

		final receiver = stabilizeFreshManagedArray(coerce(lowerValue(indexed.collection, receiverMapping), receiverMapping, indexed.collection.pos,
			"TArray(update:receiver)"),
			indexed.collection.pos, "array-update-receiver");
		final stagedReceiver = stageFlowValue(receiver, indexed.collection, expressionCreatesFlow(indexed.index), "array-update-receiver");
		final indexMapping = CBodyValueType.primitive(primitiveMapping(indexed.index.t, indexed.index.pos, "TArray(update:index-type)"));
		if (typeKey(indexMapping.irType) != typeKey(IRTInt(32, true)))
			return unsupported(indexed.index, "TArray(update:index-must-be-Int)");
		final index = coerce(lowerValue(indexed.index, indexMapping), indexMapping, indexed.index.pos, "TArray(update:index)");
		final stableReceiver = restoreStagedLoweredValue(stagedReceiver, "array-update-receiver-load");
		final source = sourceSpan(expression.pos);
		final oldResult:HxcIRResult = {id: nextValueId(), type: array.element.irType};
		appendInstruction(oldResult, IRIOCall({
			dispatch: IRCDRuntime("array", "get-checked"),
			arguments: [stableReceiver.id, index.id],
			returnType: oldResult.type,
			failure: managedArrayFailure()
		}), source, "array-update-get");
		registerValueTemporary(oldResult.id, "array-update-old-result");
		runtimeRequirements.push(new CBodyRuntimeRequirement("array", "get-checked", "ordinary Haxe Array indexed update", source, expression.pos));

		final oldValue:LoweredValue = {id: oldResult.id, type: oldResult.type, mapping: array.element};
		final role = increment ? "increment" : "decrement";
		final oneResult:HxcIRResult = {id: nextValueId(), type: array.element.irType};
		appendInstruction(oneResult, IRIOConstant(IRCInt("1")), source, "array-update-one");
		final oneValue:LoweredValue = {id: oneResult.id, type: oneResult.type, mapping: array.element};
		final nextValue = lowerBinaryValues(expression, increment ? OpAdd : OpSub, oldValue, oneValue, "array-update-" + role, array.element);
		final stored = coerce(nextValue, array.element, expression.pos, "TArray(update:result)");
		final setResult:HxcIRResult = {id: nextValueId(), type: array.element.irType};
		appendInstruction(setResult, IRIOCall({
			dispatch: IRCDRuntime("array", "set"),
			arguments: [stableReceiver.id, index.id, stored.id],
			returnType: setResult.type,
			failure: managedArrayFailure()
		}), source, "array-update-set");
		registerValueTemporary(setResult.id, "array-update-set-result");
		runtimeRequirements.push(new CBodyRuntimeRequirement("array", "set", "ordinary Haxe Array indexed update", source, expression.pos));
		return postFix ? oldValue : nextValue;
	}

	function lowerLazyBoolean(expression:TypedExpr, left:TypedExpr, right:TypedExpr, shortCircuitWhenTrue:Bool):LoweredValue {
		final boolMapping = primitiveMapping(expression.t, expression.pos, "TBinop(short-circuit:result-type)");
		if (boolMapping.irType != IRTBool) {
			unsupported(expression, "TBinop(short-circuit:non-Bool-result)");
		}
		final boolType = CBodyValueType.primitive(boolMapping);
		final leftValue = coerce(lowerValue(left), boolType, left.pos, "TBinop(short-circuit:left)");
		final source = sourceSpan(expression.pos);
		final resultLocalId = createFlowLocal(boolType, leftValue.id, source, "short-circuit-result");
		final rhsBlock = createGeneratedBlock("short-circuit-rhs", source);
		final joinBlock = createGeneratedBlock("short-circuit-join", source);
		currentBlock.terminator = {
			kind: IRTBranch(leftValue.id, edge(shortCircuitWhenTrue ? joinBlock.id : rhsBlock.id), edge(shortCircuitWhenTrue ? rhsBlock.id : joinBlock.id)),
			source: source
		};
		currentBlock = rhsBlock;
		final rhsCleanupDepth = normalCleanupActionIds.length;
		final rightValue = coerce(lowerValue(right), boolType, right.pos, "TBinop(short-circuit:right)");
		appendInstruction(null, IRIOStore(IRPLocal(resultLocalId), rightValue.id), source, "short-circuit-store");
		// The right side runs in its own C block. A call there may return a
		// managed temporary, such as `map.get(key) != null`. Copy the resulting
		// Bool into the outer flow local, then destroy every owner created in this
		// block before jumping to the join. Registering those owners for ordinary
		// function-exit cleanup would emit a C reference outside their lexical
		// scope and would skip cleanup whenever short-circuiting bypasses the block.
		appendScopedCleanupInstructions(rhsCleanupDepth);
		currentBlock.terminator = {kind: IRTJump(edge(joinBlock.id)), source: source};
		restoreCleanupDepth(rhsCleanupDepth);
		currentBlock = joinBlock;
		return loadPlace({place: IRPLocal(resultLocalId), mapping: boolType, mutable: true}, expression.pos, "short-circuit-load");
	}

	function lowerConditional(expression:TypedExpr, condition:TypedExpr, whenTrue:TypedExpr, whenFalse:Null<TypedExpr>,
			expectedMapping:Null<CBodyValueType>):LoweredValue {
		final falseExpression = whenFalse;
		if (falseExpression == null) {
			return unsupported(expression, "TIf(without-else-as-value)");
		}
		final conditionValue = lowerBooleanCondition(condition, "TIf");
		final resultMapping = expectedMapping == null ? bodyValueType(expression.t, expression.pos, "TIf(result-type)") : expectedMapping;
		final optionalResult = resultMapping.optionalValue();
		final managedEnumResult = switch resultMapping.enumValue() {
			case null: null;
			// Recursive enums deep-copy owned child links during retain. That work
			// can fail and therefore needs an explicit failure edge on carrier
			// acquisition before it can share this infallible join protocol.
			case value if (value.managedLifetime && (!value.recursive || value.collectorNode())): value;
			case _: null;
		};
		final managedStringResult = resultMapping.irType == IRTManagedString;
		final arrayResult = resultMapping.arrayValue();
		final managedArrayResult = arrayResult != null && !arrayResult.managedByCollector;
		final managedBytesResult = resultMapping.bytesValue() != null;
		final managedCarrierResult = managedStringResult || managedArrayResult || managedBytesResult || managedEnumResult != null;
		final branchInitializesResult = conditionalDirectValue(resultMapping);
		final tracedDirectResult = branchInitializesResult && resultMapping.containsCollectorManagedReference();
		if (resultMapping.primitiveMapping() == null
			&& !resultMapping.isCString()
			&& resultMapping.irType != IRTManagedString
			&& !managedArrayResult
			&& !managedBytesResult
			&& optionalResult == null
			&& managedEnumResult == null
			&& !branchInitializesResult)
			return unsupported(expression, ("TIf(result-type:" + resultMapping.cSpelling + ")"));
		if (resultMapping.irType == IRTVoid) {
			return unsupported(expression,
				("TIf(Void-as-value:"
					+ (expectedMapping == null ? "typed-expression" : "contextual")
					+ ":function-return="
					+ prepared.returnMapping.cSpelling
					+ ")"));
		}
		final source = sourceSpan(expression.pos);
		final resultLocalId = if (managedCarrierResult) {
			final destroyImplementation = managedCarrierImplementation(resultMapping, managedEnumResult, false);
			final localId = declareFlowLocal(resultMapping, source, "conditional-managed-result");
			appendInstruction(null, IRIODeclareManagedCarrier(IRPLocal(localId), destroyImplementation), source, "conditional-managed-result-declare");
			localId;
		} else if (branchInitializesResult && !tracedDirectResult) {
			final localId = declareFlowLocal(resultMapping, source, "conditional-result");
			appendInstruction(null, IRIODeclareUninitialized(IRPLocal(localId)), source, "conditional-result-declare");
			localId;
		} else if (tracedDirectResult) {
			createFlowLocal(resultMapping, null, source, "conditional-traced-result");
		} else {
			final defaultResult:HxcIRResult = {id: nextValueId(), type: resultMapping.irType};
			appendInstruction(defaultResult, IRIOConstant(defaultConstant(resultMapping.irType, expression, "TIf")), source, "conditional-default");
			registerDefaultStringRequirement(resultMapping, source, expression.pos);
			createFlowLocal(resultMapping, defaultResult.id, source, "conditional-result");
		}
		final trueBlock = createGeneratedBlock("conditional-true", source);
		final falseBlock = createGeneratedBlock("conditional-false", source);
		final joinBlock = createGeneratedBlock("conditional-join", source);
		currentBlock.terminator = {kind: IRTBranch(conditionValue.id, edge(trueBlock.id), edge(falseBlock.id)), source: source};

		currentBlock = trueBlock;
		final trueCleanupDepth = normalCleanupActionIds.length;
		var trueValue = coerce(lowerValue(whenTrue, resultMapping), resultMapping, whenTrue.pos, "TIf(true-value)");
		if (managedCarrierResult) {
			appendManagedCarrierAcquire(resultLocalId, trueValue, resultMapping, managedEnumResult, source, whenTrue.pos, "conditional-true-acquire");
		} else {
			if (optionalResult != null && optionalResult.managedLifetime)
				trueValue = captureManagedValue(trueValue, resultMapping, whenTrue.pos, "conditional-true");
			appendInstruction(null, IRIOStore(IRPLocal(resultLocalId), trueValue.id), source, "conditional-true-store");
		}
		appendScopedCleanupInstructions(trueCleanupDepth);
		currentBlock.terminator = {kind: IRTJump(edge(joinBlock.id)), source: source};
		restoreCleanupDepth(trueCleanupDepth);

		currentBlock = falseBlock;
		final falseCleanupDepth = normalCleanupActionIds.length;
		var falseValue = coerce(lowerValue(falseExpression, resultMapping), resultMapping, falseExpression.pos, "TIf(false-value)");
		if (managedCarrierResult) {
			appendManagedCarrierAcquire(resultLocalId, falseValue, resultMapping, managedEnumResult, source, falseExpression.pos, "conditional-false-acquire");
		} else {
			if (optionalResult != null && optionalResult.managedLifetime)
				falseValue = captureManagedValue(falseValue, resultMapping, falseExpression.pos, "conditional-false");
			appendInstruction(null, IRIOStore(IRPLocal(resultLocalId), falseValue.id), source, "conditional-false-store");
		}
		appendScopedCleanupInstructions(falseCleanupDepth);
		currentBlock.terminator = {kind: IRTJump(edge(joinBlock.id)), source: source};
		restoreCleanupDepth(falseCleanupDepth);

		currentBlock = joinBlock;
		final loaded:LoweredValue = if (!managedCarrierResult) {
			loadPlace({place: IRPLocal(resultLocalId), mapping: resultMapping, mutable: true}, expression.pos, "conditional-load");
		} else {
			final result:HxcIRResult = {id: nextValueId(), type: resultMapping.irType};
			appendInstruction(result, IRIOMoveManagedCarrier(IRPLocal(resultLocalId)), source, "conditional-managed-move");
			// The carrier itself already owns the `conditional-managed-result`
			// symbol. The moved value needs a distinct semantic name so C cannot
			// accidentally redeclare the carrier as `T carrier = carrier`.
			registerValueTemporary(result.id, "conditional-managed-move-result");
			({id: result.id, type: result.type, mapping: resultMapping} : LoweredValue);
		}
		if (managedEnumResult != null)
			freshManagedEnumValueIds.set(loaded.id, true);
		if (managedArrayResult)
			freshManagedArrayValueIds.set(loaded.id, true);
		if (managedBytesResult)
			freshManagedBytesValueIds.set(loaded.id, true);
		if (managedStringResult)
			freshManagedStringValueIds.set(loaded.id, true);
		if (managedStringResult)
			freshManagedStringValueRoles.set(loaded.id, "conditional-result");
		if (optionalResult != null && optionalResult.managedLifetime)
			freshManagedOptionalValueIds.set(loaded.id, true);
		return loaded;
	}

	/**
	 * Give one managed branch or switch arm to its outer join carrier.
	 *
	 * Fresh constructors and owned call results move directly. Parameters,
	 * locals, and other borrowed values are copied and retained through the
	 * matching String/Array/Bytes runtime, closed-record helper, or enum active-tag
	 * helper before branch-local cleanup runs.
	 */
	function appendManagedCarrierAcquire(localId:String, value:LoweredValue, mapping:CBodyValueType, managedEnum:Null<CPreparedBodyEnumInstance>,
			source:HxcSourceSpan, position:Position, role:String):Void {
		final fresh = if (mapping.irType == IRTManagedString) {
			freshManagedStringValueRoles.remove(value.id);
			freshManagedStringValueIds.remove(value.id);
		} else if (mapping.arrayValue() != null) {
			freshManagedArrayValueIds.remove(value.id);
		} else if (mapping.bytesValue() != null) {
			freshManagedBytesValueIds.remove(value.id);
		} else if (mapping.aggregateValue() != null) {
			freshManagedAggregateValueIds.remove(value.id);
		} else if (managedEnum != null) {
			freshManagedEnumValueIds.remove(value.id);
		} else {
			throw new CBodyEmissionError('managed carrier `$role` lost its supported lifetime type');
		};
		final acquisition = if (fresh) {
			IRMCAMoveFresh;
		} else {
			IRMCARetainBorrowed(managedCarrierImplementation(mapping, managedEnum, true));
		}
		appendInstruction(null, IRIOAcquireManagedCarrier(IRPLocal(localId), value.id, acquisition), source, role);
		if (mapping.irType == IRTManagedString && !fresh) {
			runtimeRequirements.push(new CBodyRuntimeRequirement("string", "retain", "borrowed managed String selected by control flow", source, position));
		} else if (mapping.arrayValue() != null && !fresh) {
			runtimeRequirements.push(new CBodyRuntimeRequirement("array", "retain", "borrowed ordinary Haxe Array selected by control flow", source, position));
		} else if (mapping.bytesValue() != null && !fresh) {
			runtimeRequirements.push(new CBodyRuntimeRequirement("bytes", "retain", "borrowed ordinary Haxe Bytes selected by control flow", source, position));
		}
	}

	/** Select the exact retain or destroy implementation for one managed carrier. */
	function managedCarrierImplementation(mapping:CBodyValueType, managedEnum:Null<CPreparedBodyEnumInstance>, retain:Bool):HxcIRImplementation {
		if (mapping.irType == IRTManagedString)
			return IRIRuntime("string");
		final array = mapping.arrayValue();
		if (array != null && !array.managedByCollector)
			return IRIRuntime("array");
		if (mapping.bytesValue() != null)
			return IRIRuntime("bytes");
		final aggregate = mapping.aggregateValue();
		if (aggregate != null && aggregate.managedLifetime) {
			final implementationId = retain ? aggregate.retainImplementationId() : aggregate.destroyImplementationId();
			if (implementationId == null)
				throw new CBodyEmissionError(("managed record `" + aggregate.instanceId + "` lost its " + (retain ? "retain" : "destroy") + " plan"));
			return IRIProgramLocal(implementationId);
		}
		if (managedEnum == null)
			throw new CBodyEmissionError("managed carrier lost its supported String, Array, Bytes, record, or enum lifetime plan");
		final implementationId = retain ? managedEnum.retainImplementationId() : managedEnum.destroyImplementationId();
		if (implementationId == null)
			throw new CBodyEmissionError(("managed enum `" + managedEnum.instanceId + "` lost its " + (retain ? "retain" : "destroy") + " plan"));
		return IRIProgramLocal(implementationId);
	}

	/**
	 * Move one fully acquired managed carrier out of a control-flow join.
	 *
	 * The HxcIR validator proves that every normal predecessor acquired exactly
	 * one owner and that terminating predecessors never reach this block. The
	 * returned value therefore becomes the single fresh owner seen by the
	 * surrounding local, call, or return lowering.
	 */
	function moveManagedStringCarrier(localId:String, mapping:CBodyValueType, source:HxcSourceSpan, role:String):LoweredValue
		return moveManagedCarrier({localId: localId, mapping: mapping, managedEnum: null}, source, role);

	function moveManagedCarrier(binding:CBodyManagedFlowCarrier, source:HxcSourceSpan, role:String):LoweredValue {
		final result:HxcIRResult = {id: nextValueId(), type: binding.mapping.irType};
		appendInstruction(result, IRIOMoveManagedCarrier(IRPLocal(binding.localId)), source, role + "-move");
		registerValueTemporary(result.id, role + "-move-result");
		if (binding.mapping.irType == IRTManagedString) {
			freshManagedStringValueIds.set(result.id, true);
			freshManagedStringValueRoles.set(result.id, role);
		} else if (binding.mapping.arrayValue() != null) {
			freshManagedArrayValueIds.set(result.id, true);
		} else if (binding.mapping.bytesValue() != null) {
			freshManagedBytesValueIds.set(result.id, true);
		} else if (binding.mapping.aggregateValue() != null) {
			freshManagedAggregateValueIds.set(result.id, true);
		} else if (binding.managedEnum != null) {
			freshManagedEnumValueIds.set(result.id, true);
		} else {
			throw new CBodyEmissionError('managed flow carrier `$role` lost its String, Array, Bytes, record, or enum ownership plan');
		}
		return {id: result.id, type: result.type, mapping: binding.mapping};
	}

	/**
	 * Whether both conditional branches can initialize one direct value carrier.
	 *
	 * These families copy their complete representation without ownership work.
	 * Managed records/enums are excluded because selecting one branch would also
	 * need active-branch transfer and join cleanup. An imported struct is admitted
	 * only when its authoritative C header proves by-value storage. A header-owned
	 * enum is already one nominal scalar value, so both branches can initialize the
	 * same exact imported carrier without erasing it to `Int`.
	 * A bare non-capturing function also has one complete function-pointer value.
	 * Stack closures use a separate aggregate kind and remain excluded here.
	 */
	static function conditionalDirectValue(mapping:CBodyValueType):Bool {
		return switch mapping.kind {
			case CBVKStaticString(_): true;
			case CBVKFunction(_, _): true;
			case CBVKAggregate(aggregate): !aggregate.managedLifetime;
			case CBVKEnum(value): !value.managedLifetime;
			case CBVKImport(value): value.kind == CITEnum || value.directStructTarget() != null;
			case _: false;
		};
	}

	function lowerPlace(expression:TypedExpr):LoweredPlace {
		return switch expression.expr {
			case TArray(collection, index): lowerCollectionIndexPlace(expression, collection, index);
			case TLocal(variable):
				if (mutableAggregateIdentitiesByCompilerId.exists(variable.id))
					return unsupported(expression, ("TLocal(" + variable.name + ":mutable-record-identity-reassignment-not-admitted)"));
				final shadow = parameterShadowPlaces.get(variable.id);
				if (shadow != null)
					return shadow;
				final capture = capturedPlacesByCompilerId.get(variable.id);
				if (capture != null)
					return lowerCapturedPlace(capture, expression.pos, variable.name);
				if (parameterValuesByCompilerId.exists(variable.id)) {
					unsupported(expression, ("TLocal(" + variable.name + ":parameter-assignment-not-yet-lowered)"));
				}
				final localId = localIdsByCompilerId.get(variable.id);
				if (localId == null) {
					unsupported(expression, ("TLocal(" + variable.name + ":outside-admitted-body)"));
				}
				final localType = localTypesByCompilerId.get(variable.id);
				if (localType == null) {
					return unsupported(expression, ("TLocal(" + variable.name + ":missing-place-type)"));
				}
				if (isBorrowedReferenceLocal(localId)) {
					return unsupported(expression, ("TLocal(" + variable.name + ":borrowed-reference-alias-assignment)"));
				}
				{place: IRPLocal(localId), mapping: localType, mutable: true};
			case TField(receiver, FAnon(fieldReference)):
				final fieldName = fieldReference.get().name;
				final identity = mutableAggregateIdentity(receiver);
				if (identity == null)
					return unsupported(expression, 'TField($fieldName:anonymous-field-mutation-requires-identity-preserving-alias-analysis)');
				final mapping = mutableAggregateIdentityMapping(identity);
				final aggregate = mapping.aggregateValue();
				if (aggregate == null)
					return unsupported(expression, 'TField($fieldName:mutable-record-identity-lost-exact-type)');
				final field = preparedAggregateField(aggregate, fieldName);
				if (field == null)
					return unsupported(expression, 'TField($fieldName:unknown-record-field)');
				if (field.type.containsCollectorManagedReference())
					return unsupported(expression, 'TField($fieldName:collector-managed-field-replacement-requires-root-refresh)');
				{
					place: IRPField(mutableAggregateIdentityPlace(identity), fieldName),
					mapping: field.type,
					mutable: field.mutable
				};
			case TField(receiver, FInstance(_, _, fieldReference)):
				final fieldName = fieldReference.get().name;
				final receiverType = bodyValueType(receiver.t, receiver.pos, 'TField($fieldName:receiver-class-place-type)');
				final imported = receiverType.importedStructValue();
				if (imported != null) {
					final field = imported.field(fieldName);
					if (field == null)
						return unsupported(expression, 'TField($fieldName:unknown-imported-field)');
					final base = importedReadPlace(receiver);
					if (base == null)
						return unsupported(expression, 'TField($fieldName:imported-mutation-requires-addressable-local)');
					return {place: IRPField(base, fieldName), mapping: field.type, mutable: field.mutable};
				}
				final classValue = receiverType.classValue();
				if (classValue == null)
					return unsupported(expression, 'TField($fieldName:receiver-not-concrete-class-reference)');
				final field = classValue.field(fieldName);
				if (field == null)
					return unsupported(expression, 'TField($fieldName:unknown-class-storage-field)');
				final receiverValue = lowerValue(receiver);
				if (receiverValue.mapping.classValue() == null)
					return unsupported(expression, 'TField($fieldName:receiver-place-value-not-class-reference)');
				if (isNullableClassReference(receiverValue.type)) {
					appendInstruction(null, IRIONullCheck(receiverValue.id, IRNCPCheckedAbort(Std.string(context.profile), Std.string(context.buildMode))),
						sourceSpan(receiver.pos), "class-field-null-check");
				}
				{
					place: IRPField(IRPDereference(receiverValue.id), fieldName),
					mapping: field.type,
					mutable: field.mutable
				};
			case TField(_, FStatic(classReference, fieldReference)):
				final global = globalRegistry.require(classReference, fieldReference, expression, rejectGlobal);
				{place: IRPGlobal(global.ir.id), mapping: CBodyValueType.primitive(global.mapping), mutable: global.ir.mutable};
			case TParenthesis(inner) | TMeta(_, inner): lowerPlace(inner);
			case TCast(inner, _):
				// Abstract implementations (for example haxe.atomic wrappers) cast
				// `this` to its own carrier. Only a cast that keeps the exact C
				// carrier names the same storage; a type-changing cast would let a
				// store write a value of the wrong C type.
				final place = lowerPlace(inner);
				final castMapping = bodyValueType(expression.t, expression.pos, "place(TCast:target-type)");
				typeKey(castMapping.irType) == typeKey(place.mapping.irType) ? place : unsupported(expression, "place(TCast:type-changing)");
			case _: unsupported(expression, ("place(" + (nodeName(expression)) + ")"));
		};
	}

	function lowerCollectionIndexPlace(expression:TypedExpr, collection:TypedExpr, index:TypedExpr):LoweredPlace {
		final binding = requireIndexedCollection(collection);
		final indexMapping = primitiveMapping(index.t, index.pos, "TArray(index-type)");
		switch indexMapping.irType {
			case IRTInt(32, true):
			case _:
				unsupported(index, "TArray(index-must-be-Int)");
		}
		final indexType = CBodyValueType.primitive(indexMapping);
		final indexValue = coerce(lowerValue(index, indexType), indexType, index.pos, "TArray(index)");
		final policy = boundsPolicy(binding.length, index);
		appendInstruction(null, IRIOBoundsCheck(binding.place, indexValue.id, policy), sourceSpan(expression.pos), "collection-bounds");
		final mutable = switch binding.kind {
			case BCKFixedArray(_): true;
			case BCKSpan(value): value;
		};
		return {
			place: IRPIndex(binding.place, indexValue.id),
			mapping: CBodyValueType.primitive(binding.element),
			mutable: mutable
		};
	}

	/** Resolve a local span/fixed array or a fixed array embedded in a class. */
	function requireIndexedCollection(expression:TypedExpr):BodyIndexedCollection {
		return switch unwrapExpression(expression).expr {
			case TLocal(variable):
				final binding = collectionBindingsByCompilerId.get(variable.id);
				if (binding == null)
					unsupported(expression, ("TArray(collection-local-outside-admitted-slice:" + variable.name + ")"));
				{
					place: IRPLocal(binding.localId),
					kind: binding.kind,
					element: binding.element,
					length: binding.length
				};
			case TField(_, FInstance(_, _, _)):
				final field = lowerPlace(expression);
				final fixed = field.mapping.fixedArrayShape();
				if (fixed == null)
					unsupported(expression, "TArray(class-field-not-fixed-array)");
				{
					place: field.place,
					kind: BCKFixedArray(fixed.witnessId),
					element: fixed.element,
					length: fixed.length
				};
			case _: unsupported(expression, ("TArray(collection=" + (nodeName(expression)) + ")"));
		};
	}

	function boundsPolicy(knownLength:Null<Int>, index:TypedExpr):HxcIRBoundsPolicy {
		final value = constantInt(index);
		if (value != null && knownLength != null) {
			if (value < 0 || value >= knownLength) {
				unsupported(index, 'TArray(index-statically-out-of-bounds:length=$knownLength,index=$value)');
			}
			return IRBPStaticProof(knownLength, value);
		}
		return IRBPCheckedAbort(Std.string(context.profile), Std.string(context.buildMode));
	}

	static function constantInt(expression:TypedExpr):Null<Int> {
		return switch expression.expr {
			case TConst(TInt(value)): value;
			case TUnop(OpNeg, _, inner): final value = constantInt(inner); value == null || value == -2147483648 ? null : -value;
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): constantInt(inner);
			case _: null;
		};
	}

	function loadPlace(place:LoweredPlace, position:Position, role:String):LoweredValue {
		final result:HxcIRResult = {id: nextValueId(), type: place.mapping.irType};
		appendInstruction(result, IRIOLoad(place.place), sourceSpan(position), role);
		registerValueTemporary(result.id, role + "-result");
		return {id: result.id, type: result.type, mapping: place.mapping};
	}

	function lowerCall(expression:TypedExpr, materializeResult:Bool):Null<LoweredValue> {
		final call = switch expression.expr {
			case TCall(callee, arguments): {callee: callee, arguments: arguments};
			case _: return unsupported(expression, nodeName(expression));
		};
		switch unwrapExpression(call.callee).expr {
			case TField(receiver, FDynamic(name)):
				return lowerDynamicInvoke(expression, receiver, name, call.arguments);
			case _ if (isDynamicSourceType(call.callee.t)):
				return lowerDynamicCall(expression, call.callee, call.arguments);
			case _:
		}
		if (isSysPrintln(call.callee)) {
			return lowerSysPrintln(expression, call.arguments);
		}
		if (isHaxeLogTrace(call.callee)) {
			return lowerLiteralOutput(expression, call.arguments, "trace-literal", "trace(String literal)", true);
		}
		final integerConversion = integerConversionMode(call.callee);
		if (integerConversion != null) {
			return lowerIntegerConversion(expression, call.arguments, integerConversion);
		}
		final float32Conversion = float32ConversionMode(call.callee);
		if (float32Conversion != null) {
			return lowerFloat32Conversion(expression, call.arguments, float32Conversion);
		}
		if (isAbstractMethod(call.callee, "c.StructInit", "make")) {
			return lowerImportedStructInit(expression, call.arguments);
		}
		if (isAbstractMethod(call.callee, "c.StructInit", "zero")) {
			return lowerImportedStructZero(expression, call.arguments);
		}
		final atomicMethod = atomicMethodName(call.callee);
		if (atomicMethod != null)
			return lowerAtomicCall(expression, atomicMethod, call.arguments);
		if (isAbstractMethod(call.callee, "c.Ref", "to"))
			return unsupported(expression, "TCall(c.Ref.to:requires-direct-import-argument)");
		if (isAbstractMethod(call.callee, "c.CStringBufferRef", "to"))
			return unsupported(expression, "TCall(c.CStringBufferRef.to:requires-direct-import-argument)");
		if (isAbstractMethod(call.callee, "c.CStringRef", "to"))
			return unsupported(expression, "TCall(c.CStringRef.to:requires-direct-import-argument)");
		if (isAbstractMethod(call.callee, "c.CStringArg", "to"))
			return unsupported(expression, "TCall(c.CStringArg.to:requires-direct-import-argument)");
		final bytesStaticMethod = coreBytesStaticMethod(call.callee);
		if (bytesStaticMethod != null)
			return lowerManagedBytesStaticCall(expression, bytesStaticMethod, call.arguments);
		final dateStaticMethod = coreDateStaticMethod(call.callee);
		if (dateStaticMethod != null)
			return lowerDateStaticCall(expression, dateStaticMethod, call.arguments);
		final dateHostMethod = dateHostStaticMethod(call.callee);
		if (dateHostMethod != null)
			return lowerDateTimeRuntimeCall(expression, dateHostMethod, call.arguments);
		if (isCoreTimerStamp(call.callee))
			return lowerDateTimeRuntimeCall(expression, "timerStamp", call.arguments);
		if (CBodyLowering.isStringFromCharCode(call.callee))
			return lowerStringFromCharCode(expression, call.arguments);
		if (isStdInt(call.callee)) {
			if (call.arguments.length != 1) {
				return unsupported(expression, ("TCall(Std.int:argument-count=" + call.arguments.length + ")"));
			}
			final directIntegralDivision = tryLowerPositiveConstantStdIntDivision(expression, call.arguments[0]);
			if (directIntegralDivision != null)
				return directIntegralDivision;
			final rawSource = lowerValue(call.arguments[0]);
			final sourceOptional = rawSource.mapping.optionalValue();
			final source = sourceOptional == null ? rawSource : coerce(rawSource, sourceOptional.payload, call.arguments[0].pos,
				"TCall(Std.int:checked-nullable-argument)");
			final target = primitiveMapping(expression.t, expression.pos, "TCall(Std.int:result-type)");
			final sourceMapping = requirePrimitive(source.mapping, expression.pos, "TCall(Std.int:argument-type)");
			final decision = switch CPrimitiveSemantics.conversion(sourceMapping, target, CPUStdInt) {
				case CPConversionAllowed(value): value;
				case CPConversionElided: return unsupported(expression, "TCall(Std.int:unexpected-elided-conversion)");
				case CPConversionRejected(reason): return unsupported(expression, 'TCall(Std.int:$reason)');
			};
			if (decision.failureRequired) {
				return unsupported(expression, "TCall(Std.int:unexpected-failure-edge)");
			}
			switch decision.implementation {
				case IRIStatic | IRIProgramLocal(_):
				case IRIRuntime(featureId):
					return unsupported(expression, 'TCall(Std.int:primitive-conversion-must-not-use-runtime:$featureId)');
			}
			final result:HxcIRResult = {id: nextValueId(), type: target.irType};
			appendInstruction(result, IRIOConvert(source.id, decision.irKind, target.irType, decision.implementation, null), sourceSpan(expression.pos),
				"std-int");
			return {id: result.id, type: result.type, mapping: CBodyValueType.primitive(target)};
		}
		if (isStdString(call.callee))
			return lowerStdString(expression, call.arguments);
		if (isStaticMethod(call.callee, "", "Math", "sqrt"))
			return lowerMathSquareRoot(expression, call.arguments);
		final iteratorAccess = switch call.callee.expr {
			case TField(receiver, FAnon(fieldReference)):
				{receiver: receiver, method: fieldReference.get().name};
			case _: null;
		};
		if (iteratorAccess != null) {
			final knownTypedMap = knownTypedMapExpressionMapping(iteratorAccess.receiver);
			if (knownTypedMap != null)
				return lowerTypedMapOperation(expression, iteratorAccess.receiver, iteratorAccess.method, call.arguments, materializeResult);
			final receiverMapping = bodyValueType(iteratorAccess.receiver.t, iteratorAccess.receiver.pos,
				("TCall(Iterator." + iteratorAccess.method + ":receiver-type)"));
			if (receiverMapping.iteratorValue() != null)
				return lowerIteratorCall(expression, iteratorAccess.receiver, iteratorAccess.method, call.arguments, receiverMapping);
		}
		final imported = aggregateRegistry.importFunction(call.callee, expression.pos, input.sourcePath);
		if (imported != null)
			return lowerImportCall(expression, call.arguments, imported, materializeResult);
		final instanceAccess = CBodyDispatchCatalog.instanceAccess(call.callee);
		if (instanceAccess != null) {
			final knownTypedMap = knownTypedMapExpressionMapping(instanceAccess.receiver);
			if (knownTypedMap != null)
				return lowerTypedMapOperation(expression, instanceAccess.receiver, instanceAccess.field.get().name, call.arguments, materializeResult);
			final concreteIteratorMapping = bodyValueType(instanceAccess.receiver.t, instanceAccess.receiver.pos,
				("TCall(Iterator." + (instanceAccess.field.get().name) + ":concrete-receiver-type)"));
			if (concreteIteratorMapping.iteratorValue() != null)
				return lowerIteratorCall(expression, instanceAccess.receiver, instanceAccess.field.get().name, call.arguments, concreteIteratorMapping);
			return switch CBodyIntrinsicReceiver.classify(instanceAccess) {
				case CBIRArray: lowerManagedArrayCall(expression, instanceAccess, call.arguments, materializeResult);
				case CBIRIntMap: lowerIntMapCall(expression, instanceAccess, call.arguments, materializeResult);
				case CBIRStringMap: lowerStringMapCall(expression, instanceAccess, call.arguments, materializeResult);
				case CBIRTypedMap: lowerTypedMapCall(expression, instanceAccess, call.arguments, materializeResult);
				case CBIRIterator: lowerIteratorCall(expression, instanceAccess.receiver, instanceAccess.field.get().name, call.arguments,
						concreteIteratorMapping);
				case CBIRBytes: lowerManagedBytesCall(expression, instanceAccess, call.arguments, materializeResult);
				case CBIRString: lowerStringCall(expression, instanceAccess, call.arguments);
				case CBIROrdinaryClass: lowerInstanceCall(expression, instanceAccess, call.arguments, materializeResult);
			};
		}
		if (!isDirectStaticFunctionExpression(call.callee)) {
			final callableMapping = bodyValueType(call.callee.t, call.callee.pos, "TCall(indirect-callee-type)");
			if (callableMapping.functionValue() != null)
				return lowerIndirectFunctionCall(expression, call.callee, call.arguments, callableMapping, materializeResult);
		}
		final targetId = directStaticFunctionId(call.callee, call.arguments);
		final target = functionsById.get(targetId);
		if (target == null) {
			return unsupported(expression, 'TCall(unavailable-static-target:$targetId)');
		}
		if (targetId == prepared.irId) {
			for (parameter in target.parameters) {
				if (parameter.mapping.spanElement() != null) {
					return unsupported(expression, 'TCall(recursive-borrowed-span-target-not-admitted:$targetId)');
				}
			}
		}
		final argumentExpressions = completeDirectCallArguments(expression, call.arguments, target.parameters, 0, targetId, "argument");
		final callCleanupDepth = normalCleanupActionIds.length;
		final callConstructionCount = constructedObjects.length;
		final stagedArguments:Array<StagedDirectCallArgument> = [];
		for (index in 0...argumentExpressions.length) {
			final argumentExpression = argumentExpressions[index];
			final parameter = target.parameters[index];
			if (parameter.passing == PPMutableAggregateBorrow) {
				final pointerValueId = lowerMutableAggregateBorrowArgument(argumentExpression, parameter, 'TCall(argument:$index,target=$targetId)');
				stagedArguments.push(stageMutableAggregateBorrow(pointerValueId, parameter.ir.type, argumentExpression,
					laterExpressionCreatesFlow(argumentExpressions, index), 'static-call-argument-$index'));
				continue;
			}
			if (referencesStackConstructedValue(argumentExpression) && !parameter.borrowedReference) {
				return unsupported(argumentExpression, 'TNew(stack-reference-escape:static-call-argument:$index,target=$targetId)');
			}
			var converted = lowerDirectCallArgument(argumentExpression, parameter, 'TCall(argument:$index,target=$targetId)');
			converted = stabilizeFreshManagedString(converted, argumentExpression.pos, 'static-call-argument-$index');
			converted = stabilizeFreshManagedBytes(converted, argumentExpression.pos, 'static-call-argument-$index');
			converted = stabilizeFreshManagedEnum(converted, argumentExpression.pos, 'static-call-argument-$index');
			converted = stabilizeFreshManagedAggregate(converted, argumentExpression.pos, 'static-call-argument-$index');
			converted = stabilizeFreshManagedOptional(converted, argumentExpression.pos, 'static-call-argument-$index');
			converted = stabilizeFreshManagedArray(converted, argumentExpression.pos, 'static-call-argument-$index');
			converted = stabilizeFreshManagedStringMap(converted, argumentExpression.pos, 'static-call-argument-$index');
			converted = stabilizeFreshManagedIntMap(converted, argumentExpression.pos, 'static-call-argument-$index');
			converted = stabilizeFreshManagedIterator(converted, argumentExpression.pos, 'static-call-argument-$index');
			if (freshManagedArrayValueIds.exists(converted.id))
				return unsupported(argumentExpression, 'TCall(fresh-managed-Array-argument-needs-owner:$index,target=$targetId)');
			if (freshManagedStringMapValueIds.exists(converted.id))
				return unsupported(argumentExpression, 'TCall(fresh-managed-StringMap-argument-needs-owner:$index,target=$targetId)');
			if (!parameter.borrowedReference)
				rejectOwnedClassBorrow(converted, argumentExpression.pos, 'TCall(owned-class-borrow-escape:static-call-argument:$index,target=$targetId)');
			stagedArguments.push(SDCAValue(stageFlowValue(converted, argumentExpression, laterExpressionCreatesFlow(argumentExpressions, index),
				'static-call-argument-$index')));
		}
		final arguments = restoreDirectCallArguments(stagedArguments, "static-call-argument");
		final source = sourceSpan(expression.pos);
		final returnType = target.returnMapping.irType;
		if (returnType == IRTVoid) {
			final callInstruction = instruction(null, IRIOCall({
				dispatch: IRCDDirect(targetId),
				arguments: arguments,
				returnType: returnType,
				failure: null
			}), source, "call");
			currentBlock.instructions.push(callInstruction);
			registerTailArguments(targetId, callInstruction.id, arguments.length);
			if (constructedObjects.length > callConstructionCount)
				finishCallBoundedOwners(callCleanupDepth);
			return null;
		}
		final result:HxcIRResult = {id: nextValueId(), type: returnType};
		final callInstruction = instruction(result, IRIOCall({
			dispatch: IRCDDirect(targetId),
			arguments: arguments,
			returnType: returnType,
			failure: null
		}), source, "call");
		currentBlock.instructions.push(callInstruction);
		registerTailArguments(targetId, callInstruction.id, arguments.length);
		if (constructedObjects.length > callConstructionCount)
			finishCallBoundedOwners(callCleanupDepth);
		if (materializeResult) {
			final ordinal = temporaryOrdinal++;
			final request = new CSymbolRequest(CSKTemporary, input.declarationPath.split(".").concat([input.fieldName, "call-result"]),
				CNSOrdinary(prepared.functionRequest.stableKey()), CSVInternal, null, [], [], ordinal);
			temporaryRequests.set(result.id, request);
		}
		markFreshCallResult(result.id, target.returnMapping, "direct-call-result");
		return {id: result.id, type: result.type, mapping: target.returnMapping};
	}

	/**
		Record that a call handed its caller a new reference that must be released.

		A returned String, Bytes, or other reference-counted value belongs to the
		caller. Marking it lets the code that stores, passes, or boxes the value
		give it an owner. Collector-managed values need no mark, because the root
		planner protects them.
	**/
	function markFreshCallResult(resultId:String, mapping:CBodyValueType, role:String):Void {
		if (mapping.bytesValue() != null)
			freshManagedBytesValueIds.set(resultId, true);
		if (mapping.irType == IRTManagedString)
			freshManagedStringValueIds.set(resultId, true);
		if (mapping.irType == IRTManagedString)
			freshManagedStringValueRoles.set(resultId, role);
		final returnedArray = mapping.arrayValue();
		if (returnedArray != null && !returnedArray.managedByCollector)
			freshManagedArrayValueIds.set(resultId, true);
		if (mapping.stringMapValue() != null)
			freshManagedStringMapValueIds.set(resultId, true);
		if (mapping.intMapValue() != null)
			freshManagedIntMapValueIds.set(resultId, true);
		if (mapping.iteratorValue() != null)
			freshManagedIteratorValueIds.set(resultId, true);
		final returnedEnum = mapping.enumValue();
		if (returnedEnum != null && returnedEnum.managedLifetime)
			freshManagedEnumValueIds.set(resultId, true);
		final returnedAggregate = mapping.aggregateValue();
		if (returnedAggregate != null && returnedAggregate.managedLifetime)
			freshManagedAggregateValueIds.set(resultId, true);
		final returnedOptional = mapping.optionalValue();
		if (returnedOptional != null && returnedOptional.managedLifetime)
			freshManagedOptionalValueIds.set(resultId, true);
	}

	/**
		Keep `Std.int(Int / positiveConstant)` as one exact integral operation.

		Every Haxe `Int` converts exactly to binary64. For a positive Int divisor,
		the correctly rounded quotient remains more than two million binary64
		steps from the neighboring integer unless the quotient is already exact.
		It therefore cannot cross the truncation boundary used by `Std.int`.
		C11 signed division has the same truncation direction, and a positive
		divisor excludes both division by zero and `INT32_MIN / -1` overflow.

		Zero, negative, nonconstant, nullable, UInt, Dynamic, and Float operands
		return `null` so their pre-existing general lowering owns the result,
		including its fail-closed unsupported boundaries.
	**/
	function tryLowerPositiveConstantStdIntDivision(expression:TypedExpr, argument:TypedExpr):Null<LoweredValue> {
		final division = directStdIntDivisionArgument(argument);
		if (division == null || ordinaryHaxeFloatMapping(argument.t) == null || ordinaryHaxeFloatMapping(division.expression.t) == null)
			return null;
		final divisor = directPositiveIntConstant(division.right);
		if (divisor == null)
			return null;
		final leftMapping = ordinaryHaxeIntMapping(division.left.t);
		final rightMapping = ordinaryHaxeIntMapping(division.right.t);
		final resultMapping = ordinaryHaxeIntMapping(expression.t);
		if (leftMapping == null || rightMapping == null || resultMapping == null)
			return null;
		final leftType = CBodyValueType.primitive(leftMapping);
		final rightType = CBodyValueType.primitive(rightMapping);
		final left = coerce(lowerValue(division.left, leftType), leftType, division.left.pos, "TCall(Std.int:exact-division-left)");
		final right = coerce(lowerValue(division.right, rightType), rightType, division.right.pos, "TCall(Std.int:exact-division-right)");
		final result:HxcIRResult = {id: nextValueId(), type: resultMapping.irType};
		appendInstruction(result, IRIOBinary("haxe.i32.divide.positive-constant", left.id, right.id, IRIStatic), sourceSpan(expression.pos),
			"std-int-exact-division");
		return {id: result.id, type: result.type, mapping: CBodyValueType.primitive(resultMapping)};
	}

	/** Find the exact Float division argument without removing a semantic cast. */
	function directStdIntDivisionArgument(expression:TypedExpr):Null<{expression:TypedExpr, left:TypedExpr, right:TypedExpr}> {
		return switch expression.expr {
			case TBinop(OpDiv, left, right): {expression: expression, left: left, right: right};
			case TParenthesis(inner) | TMeta(_, inner): directStdIntDivisionArgument(inner);
			case _:
				null;
		};
	}

	/**
		Read one positive literal whose normal lowering remains a direct Int constant.

		Parentheses and metadata do not add runtime work. Casts and unary arithmetic
		are not folded here because their HxcIR site is not the direct constant that
		the operation validator requires.
	**/
	function directPositiveIntConstant(expression:TypedExpr):Null<Int> {
		return switch expression.expr {
			case TConst(TInt(value)): value > 0 ? value : null;
			case TParenthesis(inner) | TMeta(_, inner): directPositiveIntConstant(inner);
			case _:
				null;
		};
	}

	/** Return the ordinary non-null Haxe Float mapping without emitting a diagnostic. */
	function ordinaryHaxeFloatMapping(type:Type):Null<CPrimitiveTypeMapping> {
		return switch CPrimitiveTypeMapper.map(applyCurrentSpecialization(type), context.profile) {
			case CTPrimitive(mapping) if (mapping.sourceType == CPHaxeFloat && mapping.nullability == CPNonNullable): mapping;
			case _:
				null;
		};
	}

	/** Return the ordinary non-null Haxe Int mapping without emitting a diagnostic. */
	function ordinaryHaxeIntMapping(type:Type):Null<CPrimitiveTypeMapping> {
		return switch CPrimitiveTypeMapper.map(applyCurrentSpecialization(type), context.profile) {
			case CTPrimitive(mapping) if (mapping.sourceType == CPHaxeInt && mapping.nullability == CPNonNullable): mapping;
			case _:
				null;
		};
	}

	/** Call one exact non-capturing function stored in Dynamic. */
	function lowerDynamicCall(expression:TypedExpr, callee:TypedExpr, arguments:Array<TypedExpr>):LoweredValue {
		final callableValue = requireExactDynamicValue(callee, "function-call receiver");
		final callable = requireDynamicMemberOwner(callableValue, callee, "function-call receiver", DMCall);
		if (callable.mapping == null)
			return unsupported(callee, "Dynamic(function-call receiver-has-no-callable-layout)");
		final signature = callable.mapping.functionValue();
		if (signature == null || arguments.length != signature.parameters.length)
			return unsupported(expression, ("Dynamic(function-call signature-mismatch:arguments=" + arguments.length + ")"));
		final shape = dynamicRegistry.requireCallShape(signature.parameters, signature.result, sourceSpan(expression.pos));
		if (shape == null)
			return unsupported(expression, "Dynamic(function-call unsupported-exact-signature)");
		final stagedCallable = stageFlowValue(callableValue, callee, laterExpressionCreatesFlow(arguments, -1), "dynamic-callable");
		final stagedArguments:Array<StagedFlowValue> = [];
		for (index in 0...arguments.length) {
			final argument = lowerDynamicSlotOperand(arguments[index], shape.parameterTypes[index], 'function argument $index');
			final actual = requireDynamicAdapter(argument, arguments[index].pos, 'function argument $index');
			if (!fitsDynamicSlot(arguments[index], actual, shape.parameterTypes[index]))
				return unsupported(arguments[index],
					("Dynamic(function argument " + index + " type-mismatch:" + actual.id + "->" + (shape.parameterTypes[index].id) + ")"));
			stagedArguments.push(stageFlowValue(argument, arguments[index], laterExpressionCreatesFlow(arguments, index), 'dynamic-call-argument-$index'));
		}
		final stableCallable = restoreStagedLoweredValue(stagedCallable, "dynamic-callable-load");
		final argumentIds = [
			for (index => argument in stagedArguments)
				restoreStagedValue(argument, 'dynamic-call-argument-$index-load')
		];
		final operation = dynamicRegistry.requireCall(callable, shape, sourceSpan(expression.pos));
		return lowerDynamicCallResult(expression, IRIODynamic(IRDCall(stableCallable.id, argumentIds, operation.id, dynamicFailure())), shape, "dynamic-call");
	}

	/** Invoke one exact class member without creating a bound method value. */
	function lowerDynamicInvoke(expression:TypedExpr, receiver:TypedExpr, name:String, arguments:Array<TypedExpr>):LoweredValue {
		final receiverValue = requireExactDynamicValue(receiver, 'method `$name` receiver');
		final owner = requireDynamicMemberOwner(receiverValue, receiver, 'method `$name` receiver', DMMethod(name));
		if (owner.mapping == null)
			return unsupported(receiver, 'Dynamic(method `$name` receiver-has-no-class-layout)');
		final method = dynamicMethod(owner.mapping, name);
		if (method == null || arguments.length != method.parameters.length)
			return unsupported(expression, 'Dynamic(method `$name` is-not-an-exact-reachable-signature)');
		final shape = dynamicRegistry.requireCallShape(method.parameters, method.result, sourceSpan(expression.pos));
		if (shape == null)
			return unsupported(expression, 'Dynamic(method `$name` has-unsupported-signature)');
		final stagedReceiver = stageFlowValue(receiverValue, receiver, laterExpressionCreatesFlow(arguments, -1), 'dynamic-method-$name-receiver');
		final stagedArguments:Array<StagedFlowValue> = [];
		for (index in 0...arguments.length) {
			final argument = lowerDynamicSlotOperand(arguments[index], shape.parameterTypes[index], 'method `$name` argument $index');
			final actual = requireDynamicAdapter(argument, arguments[index].pos, 'method `$name` argument $index');
			if (!fitsDynamicSlot(arguments[index], actual, shape.parameterTypes[index]))
				return unsupported(arguments[index],
					("Dynamic(method `"
						+ name
						+ "` argument "
						+ index
						+ " type-mismatch:"
						+ actual.id
						+ "->"
						+ (shape.parameterTypes[index].id)
						+ ")"));
			stagedArguments.push(stageFlowValue(argument, arguments[index], laterExpressionCreatesFlow(arguments, index),
				'dynamic-method-$name-argument-$index'));
		}
		final stableReceiver = restoreStagedLoweredValue(stagedReceiver, 'dynamic-method-$name-receiver-load');
		final argumentIds = [
			for (index => argument in stagedArguments)
				restoreStagedValue(argument, 'dynamic-method-$name-argument-$index-load')
		];
		final member = dynamicRegistry.requireMethod(owner, name, shape, method.targetId, sourceSpan(expression.pos));
		final operation = dynamicRegistry.requireInvoke(member, shape, sourceSpan(expression.pos));
		return lowerDynamicCallResult(expression, IRIODynamic(IRDInvoke(stableReceiver.id, argumentIds, operation.id, dynamicFailure())), shape,
			"dynamic-invoke");
	}

	/**
		Call through Dynamic, then box the result as a separate step.

		The call instruction returns the callee's exact type. Keeping it apart from
		the box matters for memory safety: the box may allocate, and a collection
		at that point must already know the result. A Void call has no result, so
		it yields the canonical Dynamic null, which allocates nothing.
	**/
	function lowerDynamicCallResult(expression:TypedExpr, instructionKind:HxcIRInstructionKind, shape:CPreparedBodyDynamicCallShape, role:String):LoweredValue {
		final resultAdapter = shape.resultType;
		final resultMapping = resultAdapter == null ? null : resultAdapter.mapping;
		if (resultAdapter != null && resultMapping == null)
			return unsupported(expression, "Dynamic(call-result-has-no-exact-type)");
		final result:HxcIRResult = {id: nextValueId(), type: resultMapping == null ? IRTDynamic : resultMapping.irType};
		appendInstruction(result, instructionKind, sourceSpan(expression.pos), role);
		registerValueTemporary(result.id, role + "-result");
		registerDynamicRequirement(role == "dynamic-call" ? "call" : "invoke", expression);
		if (resultAdapter != null && resultMapping != null) {
			markFreshCallResult(result.id, resultMapping, role + "-result");
			return boxExactValue(expression, {id: result.id, type: result.type, mapping: resultMapping}, resultAdapter);
		}
		final adapter = dynamicRegistry.requireNull(sourceSpan(expression.pos));
		return {
			id: result.id,
			type: result.type,
			mapping: CBodyValueType.dynamicValue(),
			dynamicTypeId: adapter.id
		};
	}

	/** Call an already evaluated, exact-signature non-capturing function value. */
	function lowerIndirectFunctionCall(expression:TypedExpr, calleeExpression:TypedExpr, argumentExpressions:Array<TypedExpr>, callableMapping:CBodyValueType,
			materializeResult:Bool):Null<LoweredValue> {
		// The Haxe type attached to a callback parameter remains `A -> B` even
		// after preparation chooses the richer `{ invoke, context }` carrier for a
		// synchronous closure. Lower the callee first and trust that prepared
		// value's exact representation; coercing it back to the source-level bare
		// function-pointer mapping would erase the context needed by captures.
		var callable = lowerValue(calleeExpression, callableMapping);
		final signature = callable.mapping.functionValue();
		if (signature == null)
			return unsupported(calleeExpression, "TCall(indirect-signature-lost)");
		if (argumentExpressions.length != signature.parameters.length)
			return unsupported(expression,
				("TCall(indirect-argument-count:expected=" + signature.parameters.length + ",actual=" + argumentExpressions.length + ")"));
		if (laterExpressionCreatesFlow(argumentExpressions, -1))
			callable = stageCallableAcrossArguments(callable, calleeExpression.pos);
		final stagedArguments:Array<StagedFlowValue> = [];
		for (index in 0...argumentExpressions.length) {
			final argumentExpression = argumentExpressions[index];
			final parameter = signature.parameters[index];
			if (referencesStackConstructedValue(argumentExpression))
				return unsupported(argumentExpression, 'TNew(stack-reference-escape:indirect-call-argument:$index)');
			var argument = coerce(lowerValue(argumentExpression, parameter), parameter, argumentExpression.pos, 'TCall(indirect-argument:$index)');
			argument = stabilizeFreshManagedString(argument, argumentExpression.pos, 'indirect-call-argument-$index');
			argument = stabilizeFreshManagedBytes(argument, argumentExpression.pos, 'indirect-call-argument-$index');
			argument = stabilizeFreshManagedEnum(argument, argumentExpression.pos, 'indirect-call-argument-$index');
			argument = stabilizeFreshManagedAggregate(argument, argumentExpression.pos, 'indirect-call-argument-$index');
			argument = stabilizeFreshManagedOptional(argument, argumentExpression.pos, 'indirect-call-argument-$index');
			argument = stabilizeFreshManagedArray(argument, argumentExpression.pos, 'indirect-call-argument-$index');
			argument = stabilizeFreshManagedStringMap(argument, argumentExpression.pos, 'indirect-call-argument-$index');
			argument = stabilizeFreshManagedIntMap(argument, argumentExpression.pos, 'indirect-call-argument-$index');
			argument = stabilizeFreshManagedIterator(argument, argumentExpression.pos, 'indirect-call-argument-$index');
			if (freshManagedArrayValueIds.exists(argument.id)
				|| freshManagedStringMapValueIds.exists(argument.id)
				|| freshManagedIntMapValueIds.exists(argument.id)
				|| freshManagedIteratorValueIds.exists(argument.id))
				return unsupported(argumentExpression, 'TCall(indirect-managed-argument-needs-explicit-ownership:$index)');
			rejectOwnedClassBorrow(argument, argumentExpression.pos, 'TCall(indirect-owned-class-borrow-escape:$index)');
			stagedArguments.push(stageFlowValue(argument, argumentExpression, laterExpressionCreatesFlow(argumentExpressions, index),
				'indirect-call-argument-$index'));
		}
		final arguments = restoreCallArguments(stagedArguments, "indirect-call-argument");
		final source = sourceSpan(expression.pos);
		final returnType = signature.result.irType;
		if (returnType == IRTVoid) {
			appendInstruction(null, IRIOCall({
				dispatch: IRCDClosure(callable.id),
				arguments: arguments,
				returnType: returnType,
				failure: null
			}), source, "indirect-call");
			return null;
		}
		final result:HxcIRResult = {id: nextValueId(), type: returnType};
		appendInstruction(result, IRIOCall({
			dispatch: IRCDClosure(callable.id),
			arguments: arguments,
			returnType: returnType,
			failure: null
		}), source, "indirect-call");
		if (materializeResult)
			registerValueTemporary(result.id, "indirect-call-result");
		markFreshCallResult(result.id, signature.result, "indirect-call-result");
		final returned:LoweredValue = {id: result.id, type: result.type, mapping: signature.result};
		return returned;
	}

	/** Keep a callable available when later argument lowering creates branches. */
	function stageCallableAcrossArguments(callable:LoweredValue, position:Position):LoweredValue {
		final localId = createFlowLocal(callable.mapping, callable.id, sourceSpan(position), "indirect-callee");
		return loadPlace({place: IRPLocal(localId), mapping: callable.mapping, mutable: false}, position, "indirect-callee-reload");
	}

	function lowerImportedStructInit(expression:TypedExpr, arguments:Array<TypedExpr>):LoweredValue {
		if (arguments.length != 1) {
			return unsupported(expression, ("TCall(c.StructInit.make:argument-count=" + arguments.length + ")"));
		}
		final mapping = bodyValueType(expression.t, expression.pos, "TCall(c.StructInit.make:result-type)");
		final imported = mapping.importedStructValue();
		if (imported == null) {
			return unsupported(expression, "TCall(c.StructInit.make:result-must-be-imported-struct)");
		}
		final fields = switch unwrapExpression(arguments[0]).expr {
			case TObjectDecl(value): value;
			case _: return unsupported(arguments[0], "TCall(c.StructInit.make:requires-direct-object-literal)");
		};
		final valuesByName:Map<String, StagedFlowValue> = [];
		for (index => field in fields) {
			if (valuesByName.exists(field.name)) {
				return unsupported(field.expr, ("TCall(c.StructInit.make:duplicate-field:" + field.name + ")"));
			}
			final expectedField = imported.field(field.name);
			if (expectedField == null) {
				return unsupported(field.expr, ("TCall(c.StructInit.make:unknown-field:" + field.name + ")"));
			}
			final value = coerce(lowerValue(field.expr, expectedField.type), expectedField.type, field.expr.pos,
				("TCall(c.StructInit.make:field:" + field.name + ")"));
			valuesByName.set(field.name,
				stageFlowValue(value, field.expr, laterAggregateFieldCreatesFlow(fields, index), ("imported-struct-field-" + field.name)));
		}
		final namedValues:Array<HxcIRNamedValue> = [];
		for (field in imported.fields) {
			final value = valuesByName.get(field.name);
			if (value == null) {
				return unsupported(arguments[0], ("TCall(c.StructInit.make:missing-field:" + field.name + ")"));
			}
			namedValues.push({name: field.name, valueId: restoreStagedValue(value, ("imported-struct-field-" + field.name + "-load"))});
		}
		final result:HxcIRResult = {id: nextValueId(), type: mapping.irType};
		appendInstruction(result, IRIOConstructAggregate(imported.instanceId, namedValues), sourceSpan(expression.pos), "construct-imported-struct");
		registerValueTemporary(result.id, "imported-struct-result");
		return {id: result.id, type: result.type, mapping: mapping};
	}

	/** Lower one typed header-owned struct zero initializer without raw C text. */
	function lowerImportedStructZero(expression:TypedExpr, arguments:Array<TypedExpr>):LoweredValue {
		if (arguments.length != 0)
			return unsupported(expression, ("TCall(c.StructInit.zero:argument-count=" + arguments.length + ")"));
		final mapping = bodyValueType(expression.t, expression.pos, "TCall(c.StructInit.zero:result-type)");
		final imported = mapping.importedStructValue();
		if (imported == null)
			return unsupported(expression, "TCall(c.StructInit.zero:result-must-be-imported-struct)");
		final result:HxcIRResult = {id: nextValueId(), type: mapping.irType};
		appendInstruction(result, IRIOZeroAggregate(imported.instanceId), sourceSpan(expression.pos), "zero-imported-struct");
		registerValueTemporary(result.id, "zero-imported-struct-result");
		return {id: result.id, type: result.type, mapping: mapping};
	}

	function lowerIntegerConversion(expression:TypedExpr, arguments:Array<TypedExpr>, mode:IntegerConversionMode):LoweredValue {
		final surface = switch mode {
			case ICExact: "c.IntConvert.exact";
			case ICModulo: "c.IntConvert.modulo";
		};
		if (arguments.length != 1) {
			return unsupported(expression, ("TCall(" + surface + ":argument-count=" + arguments.length + ")"));
		}
		final source = lowerValue(arguments[0]);
		final target = bodyValueType(expression.t, expression.pos, 'TCall($surface:result-type)');
		final sourcePrimitive = source.mapping.primitiveMapping();
		final targetPrimitive = target.primitiveMapping();
		if (sourcePrimitive == null || targetPrimitive == null) {
			return unsupported(expression, 'TCall($surface:requires-primitive-integer-carriers)');
		}
		switch [sourcePrimitive.irType, targetPrimitive.irType] {
			case [IRTInt(_, _), IRTInt(_, _)]:
			case _:
				return unsupported(expression, 'TCall($surface:requires-exact-width-integer-carriers)');
		}
		if (mode == ICModulo && targetPrimitive.signedness != CPSignUnsigned) {
			return unsupported(expression, 'TCall($surface:requires-unsigned-target)');
		}
		return switch CPrimitiveSemantics.conversion(sourcePrimitive, targetPrimitive, CPUWrapping) {
			case CPConversionElided:
				{id: source.id, type: target.irType, mapping: target};
			case CPConversionAllowed(decision):
				if (decision.failureRequired) {
					unsupported(expression, 'TCall($surface:requires-failure-edge)');
				}
				switch decision.implementation {
					case IRIStatic:
					case IRIProgramLocal(helperId):
						unsupported(expression, 'TCall($surface:requires-program-local-helper:$helperId)');
					case IRIRuntime(featureId):
						unsupported(expression, 'TCall($surface:must-not-use-runtime:$featureId)');
				}
				if (mode == ICExact && decision.irKind != IRCNumericExact) {
					unsupported(expression, 'TCall($surface:source-range-not-contained-by-target)');
				}
				final result:HxcIRResult = {id: nextValueId(), type: target.irType};
				appendInstruction(result, IRIOConvert(source.id, decision.irKind, target.irType, IRIStatic, null), sourceSpan(expression.pos),
					mode == ICExact ? "integer-conversion-exact" : "integer-conversion-modulo");
				{id: result.id, type: result.type, mapping: target};
			case CPConversionRejected(reason):
				unsupported(expression, 'TCall($surface:unsupported:$reason)');
		};
	}

	function lowerFloat32Conversion(expression:TypedExpr, arguments:Array<TypedExpr>, mode:Float32ConversionMode):LoweredValue {
		final surface = mode == FCNarrow ? "c.Float32.fromFloat" : "c.Float32.toFloat";
		if (arguments.length != 1) {
			return unsupported(expression, ("TCall(" + surface + ":argument-count=" + arguments.length + ")"));
		}
		// Haxe permits an Int or UInt where a declared Float parameter is
		// expected. Normally the typed call keeps that parameter boundary for us.
		// After Haxe inlines a helper, however, it substitutes the original Int
		// expression directly into this intrinsic call. Reapply the intrinsic's
		// declared input type here so `inline narrow(value:Float)` behaves exactly
		// like the same non-inline function: first perform Haxe's ordinary numeric
		// conversion, then perform the explicit binary32 conversion. `lowerValue`
		// still runs once, so a side-effecting argument is never duplicated.
		final declaredSourceType = mode == FCNarrow ? Context.getType("Float") : Context.getType("c.Float32");
		final declaredSource = bodyValueType(declaredSourceType, arguments[0].pos, 'TCall($surface:declared-input-type)');
		final source = coerce(lowerValue(arguments[0], declaredSource), declaredSource, arguments[0].pos, 'TCall($surface:declared-input)');
		final target = bodyValueType(expression.t, expression.pos, 'TCall($surface:result-type)');
		final sourcePrimitive = source.mapping.primitiveMapping();
		final targetPrimitive = target.primitiveMapping();
		if (sourcePrimitive == null || targetPrimitive == null) {
			return unsupported(expression, 'TCall($surface:requires-direct-floating-carriers)');
		}
		final use = mode == FCNarrow ? CPUFloat32Narrow : CPUFloat32Widen;
		return switch CPrimitiveSemantics.conversion(sourcePrimitive, targetPrimitive, use) {
			case CPConversionAllowed(decision):
				if (decision.failureRequired || decision.implementation != IRIStatic) {
					unsupported(expression, 'TCall($surface:must-be-direct-and-infallible)');
				}
				final result:HxcIRResult = {id: nextValueId(), type: target.irType};
				appendInstruction(result, IRIOConvert(source.id, decision.irKind, target.irType, IRIStatic, null), sourceSpan(expression.pos),
					mode == FCNarrow ? "float32-narrow" : "float32-widen");
				{id: result.id, type: result.type, mapping: target};
			case CPConversionElided:
				unsupported(expression, 'TCall($surface:unexpected-elided-conversion)');
			case CPConversionRejected(reason):
				unsupported(expression, 'TCall($surface:unsupported:$reason)');
		};
	}

	/** Lower ordinary `Math.sqrt` to the compiler-owned binary64 math boundary. */
	function lowerMathSquareRoot(expression:TypedExpr, arguments:Array<TypedExpr>):LoweredValue {
		if (arguments.length != 1)
			return unsupported(expression, ("TCall(Math.sqrt:argument-count=" + arguments.length + ")"));
		final floatType = bodyValueType(Context.getType("Float"), arguments[0].pos, "TCall(Math.sqrt:declared-input-type)");
		final source = coerce(lowerValue(arguments[0], floatType), floatType, arguments[0].pos, "TCall(Math.sqrt:declared-input)");
		final target = bodyValueType(expression.t, expression.pos, "TCall(Math.sqrt:result-type)");
		final sourcePrimitive = source.mapping.primitiveMapping();
		final targetPrimitive = target.primitiveMapping();
		if (sourcePrimitive == null
			|| targetPrimitive == null
			|| sourcePrimitive.sourceType != CPHaxeFloat
			|| targetPrimitive.sourceType != CPHaxeFloat
			|| sourcePrimitive.nullability != CPNonNullable
			|| targetPrimitive.nullability != CPNonNullable)
			return unsupported(expression, "TCall(Math.sqrt:requires-direct-Float-carriers)");
		final result:HxcIRResult = {id: nextValueId(), type: target.irType};
		appendInstruction(result, IRIOUnary("haxe.f64.sqrt", source.id, IRIProgramLocal(CPrimitiveSemantics.helperId(CPHF64SquareRoot))),
			sourceSpan(expression.pos), "math-sqrt");
		return {id: result.id, type: result.type, mapping: target};
	}

	function lowerImportCall(expression:TypedExpr, argumentExpressions:Array<TypedExpr>, target:CPreparedImportFunction,
			materializeResult:Bool):Null<LoweredValue> {
		if (argumentExpressions.length != target.parameters.length)
			return invalidAbi(expression,
				("Imported C function `" + target.haxePath + "` expects " + target.parameters.length + " argument(s), received "
					+ argumentExpressions.length + "."));
		final stagedArguments:Array<StagedFlowValue> = [];
		final prepareCStringArguments:Array<Bool> = [];
		for (index in 0...argumentExpressions.length) {
			final argument = argumentExpressions[index];
			final expected = target.parameters[index];
			final prepareCString = isCStringArgExpression(argument);
			final value = switch expected.kind {
				case CBVKNativeRef(pointee): lowerNativeRefArgument(argument, expected, pointee, target, index);
				case CBVKCStringBufferRef: lowerCStringBufferRefArgument(argument, expected, target, index);
				case CBVKCStringRef: prepareCString ? lowerCStringArgOwner(argument, target,
						index) : lowerCStringRefArgument(argument, expected, target, index);
				case _: expected.isCString() ? lowerBorrowedCString(argument, target,
						index) : coerce(lowerValue(argument, expected), expected, argument.pos, ("native-call:" + target.id + ":argument:" + index));
			};
			stagedArguments.push(stageFlowValue(value, argument, laterExpressionCreatesFlow(argumentExpressions, index), 'native-call-argument-$index'));
			prepareCStringArguments.push(prepareCString);
		}
		final arguments:Array<String> = [];
		final preparedCStringIds:Array<String> = [];
		for (index => staged in stagedArguments) {
			var value = restoreStagedLoweredValue(staged, 'native-call-argument-$index-load');
			if (prepareCStringArguments[index]) {
				value = prepareCStringArgument(value, target.parameters[index], argumentExpressions[index].pos, target, index);
				preparedCStringIds.push(value.id);
			}
			arguments.push(value.id);
		}
		final source = sourceSpan(expression.pos);
		if (target.returnType.irType == IRTVoid) {
			appendInstruction(null, IRIOCall({
				dispatch: IRCDNative(target.id),
				arguments: arguments,
				returnType: IRTVoid,
				failure: null
			}), source, "native-call");
			disposePreparedCStringArguments(preparedCStringIds, source, expression.pos);
			return null;
		}
		final result:HxcIRResult = {id: nextValueId(), type: target.returnType.irType};
		appendInstruction(result, IRIOCall({
			dispatch: IRCDNative(target.id),
			arguments: arguments,
			returnType: result.type,
			failure: null
		}), source, "native-call");
		disposePreparedCStringArguments(preparedCStringIds, source, expression.pos);
		if (materializeResult)
			registerValueTemporary(result.id, "native-call-result");
		return {id: result.id, type: result.type, mapping: target.returnType};
	}

	/** Recognize the explicit borrow-or-copy adapter before its source type is erased to the shared C ABI carrier. */
	static function isCStringArgExpression(expression:TypedExpr):Bool {
		return switch unwrapExpression(expression).expr {
			case TCall(callee, _) if (isAbstractMethod(callee, "c.CStringArg", "to")): true;
			case _: false;
		};
	}

	/** Evaluate and retain one String owner before any call-scoped allocation begins. */
	function lowerCStringArgOwner(expression:TypedExpr, target:CPreparedImportFunction, argumentIndex:Int):LoweredValue {
		final ownerExpression = switch unwrapExpression(expression).expr {
			case TCall(callee, [value]) if (isAbstractMethod(callee, "c.CStringArg", "to")): value;
			case TCall(callee, _) if (isAbstractMethod(callee, "c.CStringArg", "to")):
				return invalidAbi(expression,
					("Imported C function `"
						+ target.haxePath
						+ "` argument "
						+ argumentIndex
						+ " requires c.CStringArg.to with exactly one String owner."));
			case _:
				return invalidAbi(expression,
					("Imported C function `"
						+ target.haxePath
						+ "` argument "
						+ argumentIndex
						+ " requires an explicit c.CStringArg.to(text) call."));
		};
		final ownerMapping = bodyValueType(ownerExpression.t, ownerExpression.pos, "TCall(c.CStringArg.to:owner-type)");
		if (ownerMapping.staticStringIdentity() == null)
			return invalidAbi(ownerExpression, ("Imported C function `" + target.haxePath + "` argument " + argumentIndex + " requires a Haxe String owner."));
		var owner = coerce(lowerValue(ownerExpression, ownerMapping), ownerMapping, ownerExpression.pos, "TCall(c.CStringArg.to:owner)");
		return stabilizeFreshManagedString(owner, ownerExpression.pos, "cstring-arg-owner");
	}

	/** Prepare one already-evaluated String immediately before its native consumer. */
	function prepareCStringArgument(owner:LoweredValue, expected:CBodyValueType, position:Position, target:CPreparedImportFunction,
			argumentIndex:Int):LoweredValue {
		owner = addressableCStringOwner(owner, position, "cstring-arg");
		final source = sourceSpan(position);
		final result:HxcIRResult = {id: nextValueId(), type: expected.irType};
		appendInstruction(result, IRIOCall({
			dispatch: IRCDRuntime("string", "prepare-cstring"),
			arguments: [owner.id],
			returnType: expected.irType,
			failure: managedStringBorrowFailure()
		}), source, "string-prepare-cstring");
		registerValueTemporary(result.id, "string-prepare-cstring-result");
		runtimeRequirements.push(new CBodyRuntimeRequirement("string", "prepare-cstring",
			("call-scoped immutable C text prepared for `" + target.haxePath + "` argument " + argumentIndex), source, position));
		return {id: result.id, type: result.type, mapping: expected};
	}

	/**
		Give a constant String owner named storage before a call-scoped C text borrow.

		`prepare-cstring` and `borrow-cstring` keep a pointer to their owner String
		until the native call finishes and the borrow is disposed. A String
		constant normally prints as a C compound literal, but a compound literal
		written inside the status check `if (prepare(&(hxc_string){...}) != OK)`
		lives only for that `if` statement. The later dispose would then read a
		dead object: undefined behavior that AddressSanitizer reports as
		stack-use-after-scope.

		Copying the constant into a flow local first gives the owner the lifetime
		of the enclosing block, which contains the native call and its disposal.
		Values that already come from a named local, parameter, field, or load are
		addressable storage and pass through unchanged. The copy is a plain
		descriptor move: a static literal has no allocation to retain or release.
	**/
	function addressableCStringOwner(owner:LoweredValue, position:Position, role:String):LoweredValue {
		if (!definedByConstantInCurrentBlock(owner.id))
			return owner;
		final localId = createFlowLocal(owner.mapping, owner.id, sourceSpan(position), role + "-constant-owner");
		return loadPlace({place: IRPLocal(localId), mapping: owner.mapping, mutable: false}, position, role + "-constant-owner-borrow");
	}

	/** Report whether one value is the result of a constant instruction already appended to the current block. */
	function definedByConstantInCurrentBlock(valueId:String):Bool {
		for (instruction in currentBlock.instructions)
			if (instruction.result != null && instruction.result.id == valueId)
				return instruction.kind.match(IRIOConstant(_));
		return false;
	}

	/** Dispose optional C-string copies in reverse argument order after the native call. */
	function disposePreparedCStringArguments(valueIds:Array<String>, source:HxcSourceSpan, position:Position):Void {
		var index = valueIds.length;
		while (index > 0) {
			index--;
			appendInstruction(null, IRIOCall({
				dispatch: IRCDRuntime("string", "dispose-cstring"),
				arguments: [valueIds[index]],
				returnType: IRTVoid,
				failure: managedStringBorrowFailure()
			}), source, "string-dispose-cstring");
			runtimeRequirements.push(new CBodyRuntimeRequirement("string", "dispose-cstring",
				"release optional call-scoped C-string storage after its direct native consumer", source, position));
		}
	}

	/** Borrow one immutable Haxe String only for this direct imported-C call. */
	function lowerCStringRefArgument(expression:TypedExpr, expected:CBodyValueType, target:CPreparedImportFunction, argumentIndex:Int):LoweredValue {
		final ownerExpression = switch unwrapExpression(expression).expr {
			case TCall(callee, [value]) if (isAbstractMethod(callee, "c.CStringRef", "to")): value;
			case TCall(callee, _) if (isAbstractMethod(callee, "c.CStringRef", "to")):
				return invalidAbi(expression,
					("Imported C function `"
						+ target.haxePath
						+ "` argument "
						+ argumentIndex
						+ " requires c.CStringRef.to with exactly one String owner."));
			case _:
				return invalidAbi(expression,
					("Imported C function `"
						+ target.haxePath
						+ "` argument "
						+ argumentIndex
						+ " requires an explicit c.CStringRef.to(text) call."));
		};
		final ownerMapping = bodyValueType(ownerExpression.t, ownerExpression.pos, "TCall(c.CStringRef.to:owner-type)");
		if (ownerMapping.staticStringIdentity() == null)
			return invalidAbi(ownerExpression, ("Imported C function `" + target.haxePath + "` argument " + argumentIndex + " requires a Haxe String owner."));
		var owner = coerce(lowerValue(ownerExpression, ownerMapping), ownerMapping, ownerExpression.pos, "TCall(c.CStringRef.to:owner)");
		owner = stabilizeFreshManagedString(owner, ownerExpression.pos, "cstring-ref-owner");
		owner = addressableCStringOwner(owner, ownerExpression.pos, "cstring-ref");
		final source = sourceSpan(expression.pos);
		final result:HxcIRResult = {id: nextValueId(), type: expected.irType};
		appendInstruction(result, IRIOCall({
			dispatch: IRCDRuntime("string", "borrow-cstring"),
			arguments: [owner.id],
			returnType: expected.irType,
			failure: managedStringBorrowFailure()
		}), source, "string-borrow-cstring");
		registerValueTemporary(result.id, "string-borrow-cstring-result");
		runtimeRequirements.push(new CBodyRuntimeRequirement("string", "borrow-cstring", "call-scoped immutable C text borrowed from one Haxe String owner",
			source, expression.pos));
		return {id: result.id, type: result.type, mapping: expected};
	}

	/**
		Borrow one assignable Haxe place for a direct imported-C call.

		`c.Ref.to` is deliberately consumed here instead of lowered as an ordinary
		value. That makes the native call the only possible owner of the pointer
		use: source code cannot return it, store it, or hand it to an indirect
		function. The addressed storage remains owned by the caller and the C
		callee may mutate it only until this call returns.
	**/
	function lowerNativeRefArgument(expression:TypedExpr, expected:CBodyValueType, pointee:CBodyValueType, target:CPreparedImportFunction,
			argumentIndex:Int):LoweredValue {
		final borrowed = switch unwrapExpression(expression).expr {
			case TCall(callee, [value]) if (isAbstractMethod(callee, "c.Ref", "to")): value;
			case TCall(callee, arguments) if (isAbstractMethod(callee, "c.Ref", "to")):
				return invalidAbi(expression,
					("Imported C function `"
						+ target.haxePath
						+ "` argument "
						+ argumentIndex
						+ " requires c.Ref.to with exactly one mutable value."));
			case _:
				return invalidAbi(expression,
					("Imported C function `"
						+ target.haxePath
						+ "` argument "
						+ argumentIndex
						+ " requires an explicit c.Ref.to(addressableValue) call."));
		};
		if (!isNativeRefAddressable(borrowed))
			return invalidAbi(borrowed,
				("Imported C function `"
					+ target.haxePath
					+ "` argument "
					+ argumentIndex
					+ " can only borrow a mutable local, field, or indexed element; a temporary value has no caller-owned address."));
		final place = lowerPlace(borrowed);
		if (!place.mutable)
			return invalidAbi(borrowed, ("Imported C function `" + target.haxePath + "` argument " + argumentIndex + " cannot borrow read-only storage."));
		if (typeKey(place.mapping.irType) != typeKey(pointee.irType))
			return invalidAbi(borrowed,
				("Imported C function `" + target.haxePath + "` argument " + argumentIndex + " expects a reference to `" + pointee.cSpelling
					+ "`, received `" + place.mapping.cSpelling + "`."));
		final result:HxcIRResult = {id: nextValueId(), type: expected.irType};
		appendInstruction(result, IRIOAddress(place.place), sourceSpan(expression.pos), "native-call-ref");
		registerValueTemporary(result.id, "native-call-ref");
		return {id: result.id, type: result.type, mapping: expected};
	}

	/**
		Borrow one managed Bytes allocation as mutable C text for this native call.

		The intrinsic is consumed here, beside its one permitted use. HxcIR keeps a
		distinct temporary between the checked hxrt borrow and the direct import, so
		validation can reject storage, returns, indirect calls, or a second native
		consumer before C syntax is selected. The Bytes value remains the owner and
		its cleanup still runs after the imported call.
	**/
	function lowerCStringBufferRefArgument(expression:TypedExpr, expected:CBodyValueType, target:CPreparedImportFunction, argumentIndex:Int):LoweredValue {
		final ownerExpression = switch unwrapExpression(expression).expr {
			case TCall(callee, [value]) if (isAbstractMethod(callee, "c.CStringBufferRef", "to")): value;
			case TCall(callee, arguments) if (isAbstractMethod(callee, "c.CStringBufferRef", "to")):
				return invalidAbi(expression,
					("Imported C function `"
						+ target.haxePath
						+ "` argument "
						+ argumentIndex
						+ " requires c.CStringBufferRef.to with exactly one Bytes owner."));
			case _:
				return invalidAbi(expression,
					("Imported C function `"
						+ target.haxePath
						+ "` argument "
						+ argumentIndex
						+ " requires an explicit c.CStringBufferRef.to(bytes) call."));
		};
		if (!isNamedCStringBufferOwner(ownerExpression))
			return invalidAbi(ownerExpression,
				("Imported C function `"
					+ target.haxePath
					+ "` argument "
					+ argumentIndex
					+ " can only borrow an existing Bytes local or field; a temporary owner cannot be inspected after the C call."));
		final ownerMapping = bodyValueType(ownerExpression.t, ownerExpression.pos, "TCall(c.CStringBufferRef.to:owner-type)");
		if (ownerMapping.bytesValue() == null)
			return invalidAbi(ownerExpression,
				("Imported C function `" + target.haxePath + "` argument " + argumentIndex + " requires a haxe.io.Bytes owner."));
		final owner = coerce(lowerValue(ownerExpression, ownerMapping), ownerMapping, ownerExpression.pos, "TCall(c.CStringBufferRef.to:owner)");
		final source = sourceSpan(expression.pos);
		final result:HxcIRResult = {id: nextValueId(), type: expected.irType};
		appendInstruction(result, IRIOCall({
			dispatch: IRCDRuntime("bytes", "borrow-mutable-cstring"),
			arguments: [owner.id],
			returnType: expected.irType,
			failure: managedBytesFailure()
		}), source, "bytes-borrow-mutable-cstring");
		registerValueTemporary(result.id, "bytes-borrow-mutable-cstring-result");
		runtimeRequirements.push(new CBodyRuntimeRequirement("bytes", "borrow-mutable-cstring",
			"call-scoped mutable C text borrowed from an ordinary haxe.io.Bytes owner", source, expression.pos));
		return {id: result.id, type: result.type, mapping: expected};
	}

	/**
		Require a source name that remains useful after native mutation.

		A local or field has a durable Haxe owner whose bytes the caller can read
		after C returns. Rejecting a fresh constructor here also produces a focused
		diagnostic instead of accepting a mutation that the Haxe program immediately
		throws away.
	**/
	static function isNamedCStringBufferOwner(expression:TypedExpr):Bool {
		return switch unwrapExpression(expression).expr {
			case TLocal(_) | TField(_, _): true;
			case _: false;
		};
	}

	/**
		Recognize source expressions that can name persistent caller-owned storage.

		This small syntactic gate exists to give `c.Ref.to(true)` and similar
		temporary-value mistakes an ABI-focused diagnostic. `lowerPlace` still
		performs the authoritative semantic checks for mutability, field
		representation, collection bounds, and the exact C carrier type.
	**/
	static function isNativeRefAddressable(expression:TypedExpr):Bool {
		return switch expression.expr {
			case TLocal(_) | TField(_, _) | TArray(_, _): true;
			case TParenthesis(inner) | TMeta(_, inner): isNativeRefAddressable(inner);
			case _: false;
		};
	}

	function lowerBorrowedCString(expression:TypedExpr, target:CPreparedImportFunction, argumentIndex:Int):LoweredValue {
		final text = directStringLiteral(expression);
		if (text != null)
			return lowerCStringConstant(expression, text, target, argumentIndex);
		if (!isStaticCStringSelection(expression))
			return invalidAbi(expression,
				("Imported C function `"
					+ target.haxePath
					+ "` argument "
					+ argumentIndex
					+ " requires a proven static String-literal selection so its borrowed lifetime is static."));
		final mapping = CBodyValueType.cString();
		return coerce(lowerValue(expression, mapping), mapping, expression.pos, ("native-call:" + target.id + ":static-cstring-argument:" + argumentIndex));
	}

	function lowerCStringConstant(expression:TypedExpr, text:String, ?target:CPreparedImportFunction, ?argumentIndex:Int):LoweredValue {
		if (text.indexOf("\x00") != -1)
			return invalidAbi(expression,
				target == null ? "A static c.CString literal contains an embedded NUL byte." : ("Imported C function `" + target.haxePath + "` argument "
					+ argumentIndex + " contains an embedded NUL byte."));
		final byteLength = HxcUtf8.byteLength(text);
		if (byteLength == null)
			return invalidAbi(expression,
				target == null ? "A static c.CString literal is not valid Unicode-scalar text." : ("Imported C function `" + target.haxePath + "` argument "
					+ argumentIndex + " is not valid Unicode-scalar text."));
		final mapping = CBodyValueType.cString();
		final result:HxcIRResult = {id: nextValueId(), type: mapping.irType};
		appendInstruction(result, IRIOConstant(IRCCStringLiteral(text, byteLength)), sourceSpan(expression.pos), "cstring-literal");
		return {id: result.id, type: result.type, mapping: mapping};
	}

	/**
	 * Prove that an imported C call can only observe NUL-terminated literals
	 * with static storage. A `c.CString` value is admitted because every way to
	 * construct that program-local carrier is checked by this same lowering;
	 * ordinary `String` values are admitted only when every reachable branch is
	 * visibly a literal. This is a lifetime proof, not a general String-to-C
	 * conversion.
	 */
	function isStaticCStringSelection(expression:TypedExpr):Bool {
		switch expression.expr {
			case TParenthesis(inner) | TMeta(_, inner):
				return isStaticCStringSelection(inner);
			case TCast(inner, _) if (isCStringType(expression.t) && !isCStringType(inner.t)):
				// Haxe inserts this abstract conversion for `CString from String`.
				// The destination type alone is not a lifetime proof; inspect the
				// original String expression instead.
				return isStaticCStringSelection(inner);
			case _:
		}
		if (directStringLiteral(expression) != null)
			return true;
		return switch expression.expr {
			case TIf(_, whenTrue, whenFalse): whenFalse != null && isStaticCStringSelection(whenTrue) && isStaticCStringSelection(whenFalse);
			case TSwitch(subject, cases, defaultExpression): (defaultExpression != null
					|| isExhaustiveEnumAbstractSwitch(subject,
						cases)) && allStaticCStringCases(cases) && (defaultExpression == null || isStaticCStringSelection(defaultExpression));
			case TBlock(expressions): expressions.length > 0 && isStaticCStringSelection(expressions[expressions.length - 1]);
			case _: isCStringType(expression.t);
		};
	}

	function allStaticCStringCases(cases:Array<TypedSwitchArm>):Bool {
		for (value in cases)
			if (!isStaticCStringSelection(value.expr))
				return false;
		return true;
	}

	static function isCStringType(type:Type, depth:Int = 0):Bool {
		if (depth > 32)
			return false;
		return switch type {
			case TMono(reference): final resolved = reference.get(); resolved != null && isCStringType(resolved, depth + 1);
			case TLazy(resolve): isCStringType(resolve(), depth + 1);
			case TType(reference, parameters):
				final definition = reference.get();
				isCStringType(TypeTools.applyTypeParameters(definition.type, definition.params, parameters), depth + 1);
			case TAbstract(reference, parameters): final definition = reference.get(); final path = definition.pack.concat([definition.name])
					.join("."); path == "c.CString" || !definition.meta.has(":coreType") && isCStringType(TypeTools.applyTypeParameters(definition.type,
					definition.params, parameters), depth
					+ 1);
			case _: false;
		};
	}

	static function directStringLiteral(expression:TypedExpr):Null<String> {
		return switch expression.expr {
			case TConst(TString(value)): value;
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): directStringLiteral(inner);
			case _: null;
		};
	}

	/** Lower one ordinary Haxe Array literal into a typed managed-array operation. */
	function lowerManagedArrayLiteral(expression:TypedExpr, elements:Array<TypedExpr>, expected:Null<CBodyValueType>):LoweredValue {
		final mapping = expected == null ? bodyValueType(expression.t, expression.pos, "TArrayDecl(result-type)") : expected;
		final array = mapping.arrayValue();
		if (array == null)
			return unsupported(expression, ("TArrayDecl(non-Array-result:" + mapping.cSpelling + ")"));
		final stagedArguments:Array<StagedFlowValue> = [];
		for (index in 0...elements.length) {
			final element = elements[index];
			var loweredElement = coerce(lowerValue(element, array.element), array.element, element.pos, 'TArrayDecl(element:$index)');
			// The runtime copy callback gives the new Array slot its own owner. A
			// fresh managed value still needs a caller-owned lifetime until that
			// copy succeeds, just like the same value passed to `Array.push`.
			loweredElement = stabilizeFreshManagedString(loweredElement, element.pos, 'array-literal-element-$index');
			loweredElement = stabilizeFreshManagedArray(loweredElement, element.pos, 'array-literal-element-$index');
			loweredElement = stabilizeFreshManagedBytes(loweredElement, element.pos, 'array-literal-element-$index');
			loweredElement = stabilizeFreshManagedEnum(loweredElement, element.pos, 'array-literal-element-$index');
			loweredElement = stabilizeFreshManagedAggregate(loweredElement, element.pos, 'array-literal-element-$index');
			stagedArguments.push(stageFlowValue(loweredElement, element, laterExpressionCreatesFlow(elements, index), 'array-literal-element-$index'));
		}
		final arguments = restoreCallArguments(stagedArguments, "array-literal-element");
		final source = sourceSpan(expression.pos);
		final result:HxcIRResult = {id: nextValueId(), type: mapping.irType};
		appendInstruction(result, IRIOCall({
			dispatch: IRCDRuntime("array", "create-literal"),
			arguments: arguments,
			returnType: mapping.irType,
			failure: managedArrayFailure()
		}), source, "array-create-literal");
		registerValueTemporary(result.id, "array-create-result");
		if (!array.managedByCollector)
			freshManagedArrayValueIds.set(result.id, true);
		runtimeRequirements.push(new CBodyRuntimeRequirement("array", "create-literal", "ordinary Haxe Array literal", source, expression.pos));
		return {id: result.id, type: result.type, mapping: mapping};
	}

	/** Every admitted non-null managed field must own a real container on return. */
	function validateConstructorManagedFields(position:Position):Void {
		final owner = switch prepared.role {
			case PBRConstructor(signature): signature.selfMapping.classValue();
			case _: null;
		};
		if (owner == null)
			return;
		for (field in owner.fields)
			if (field.type.atomicElement() != null && !initializedAtomicFields.exists(field.name))
				unsupportedAt(position, ("TConstructor(uninitialized-atomic-field:" + owner.haxePath + "." + field.name + ")"));
			else if (field.type.arrayValue() != null && !initializedManagedArrayFields.exists(field.name))
				unsupportedAt(position, ("TConstructor(uninitialized-managed-Array-field:" + owner.haxePath + "." + field.name + ")"));
			else if (field.type.stringMapValue() != null && !initializedManagedStringMapFields.exists(field.name))
				unsupportedAt(position, ("TConstructor(uninitialized-managed-StringMap-field:" + owner.haxePath + "." + field.name + ")"));
			else if (field.type.irType == IRTManagedString && !initializedManagedStringFields.exists(field.name))
				unsupportedAt(position, ("TConstructor(uninitialized-managed-String-field:" + owner.haxePath + "." + field.name + ")"));
			else if (managedDirectFieldRelease(field.type) != null && !initializedManagedDirectFields.exists(field.name))
				unsupportedAt(position, ("TConstructor(uninitialized-managed-field:" + owner.haxePath + "." + field.name + ")"));
	}

	/**
	 * Find one managed-field family through inheritance and inline-owned children.
	 *
	 * The result keeps the previous base-first, source-field order within each
	 * family. Inline children contribute their actual nested path rather than a
	 * pointer-shaped approximation, because their bytes live inside the parent.
	 */
	static function managedClassFields(owner:CPreparedBodyClass, family:CBodyManagedClassFieldFamily, ?prefix:Array<String>,
			?visiting:Map<String, Bool>):Array<CBodyManagedClassFieldPath> {
		final actualPrefix = prefix == null ? [] : prefix;
		final active = visiting == null ? new Map<String, Bool>() : visiting;
		if (active.exists(owner.instanceId))
			throw new CBodyEmissionError(("inline-owned class layout recursively contains `" + owner.haxePath + "`"));
		active.set(owner.instanceId, true);
		final result:Array<CBodyManagedClassFieldPath> = owner.base == null ? [] : managedClassFields(owner.base, family, actualPrefix, active);
		for (field in owner.fields) {
			final path = actualPrefix.concat([field.name]);
			final child = field.type.ownedClassValue();
			if (child != null) {
				for (nested in managedClassFields(child, family, path, active))
					result.push(nested);
				continue;
			}
			final matches = switch family {
				case CBMCFArray: final array = field.type.arrayValue(); array != null && !array.managedByCollector;
				case CBMCFStringMap:
					field.type.stringMapValue() != null;
				case CBMCFString:
					field.type.irType == IRTManagedString;
				case CBMCFDirect:
					managedDirectFieldRelease(field.type) != null;
			};
			if (matches)
				result.push({field: field, path: path});
		}
		active.remove(owner.instanceId);
		return result;
	}

	/** Build the structural HxcIR place for one recursively discovered field. */
	static function managedClassFieldPlace(base:HxcIRPlace, path:Array<String>):HxcIRPlace {
		var result = base;
		for (fieldName in path)
			result = IRPField(result, fieldName);
		return result;
	}

	/** Resolve the one release owner for a managed by-value class field. */
	static function managedDirectFieldRelease(type:CBodyValueType):Null<HxcIRImplementation> {
		if (type.bytesValue() != null)
			return IRIRuntime("bytes");
		final enumValue = type.enumValue();
		if (enumValue != null && enumValue.managedLifetime) {
			final id = enumValue.destroyImplementationId();
			return id == null ? null : IRIProgramLocal(id);
		}
		final aggregate = type.aggregateValue();
		if (aggregate != null && aggregate.managedLifetime) {
			final id = aggregate.destroyImplementationId();
			return id == null ? null : IRIProgramLocal(id);
		}
		final optional = type.optionalValue();
		if (optional != null && optional.managedLifetime) {
			final id = optional.destroyImplementationId();
			return id == null ? null : IRIProgramLocal(id);
		}
		return null;
	}

	/** Read Array.length through the shared container rather than a class field. */
	function lowerManagedArrayLength(expression:TypedExpr, receiverExpression:TypedExpr):LoweredValue {
		final receiver = lowerManagedArrayReceiver(receiverExpression, "length");
		final mapping = bodyValueType(expression.t, expression.pos, "TField(Array.length:result-type)");
		final result:HxcIRResult = {id: nextValueId(), type: mapping.irType};
		final source = sourceSpan(expression.pos);
		appendInstruction(result, IRIOCall({
			dispatch: IRCDRuntime("array", "length"),
			arguments: [receiver.id],
			returnType: mapping.irType,
			failure: managedArrayFailure()
		}), source, "array-length");
		registerValueTemporary(result.id, "array-length-result");
		runtimeRequirements.push(new CBodyRuntimeRequirement("array", "length", "ordinary Haxe Array.length", source, expression.pos));
		return {id: result.id, type: result.type, mapping: mapping};
	}

	/** Checked Array indexing preserves Haxe's signed index and fail-stop policy. */
	function lowerManagedArrayGet(expression:TypedExpr, collection:TypedExpr, index:TypedExpr, mapping:CBodyValueType):LoweredValue {
		final array = mapping.arrayValue();
		if (array == null)
			return unsupported(expression, "TArray(managed-identity-lost)");
		final receiver = stabilizeFreshManagedArray(coerce(lowerValue(collection, mapping), mapping, collection.pos, "TArray(receiver)"), collection.pos,
			"array-index-receiver");
		final stagedReceiver = stageFlowValue(receiver, collection, expressionCreatesFlow(index), "array-index-receiver");
		final indexType = CBodyValueType.primitive(primitiveMapping(index.t, index.pos, "TArray(index-type)"));
		switch indexType.irType {
			case IRTInt(32, true):
			case _:
				return unsupported(index, ("TArray(index-must-be-Int:actual=" + indexType.cSpelling + ")"));
		}
		final indexValue = coerce(lowerValue(index, indexType), indexType, index.pos, "TArray(index)");
		final restoredReceiver = restoreStagedLoweredValue(stagedReceiver, "array-index-receiver-load");
		final result:HxcIRResult = {id: nextValueId(), type: array.element.irType};
		final source = sourceSpan(expression.pos);
		appendInstruction(result, IRIOCall({
			dispatch: IRCDRuntime("array", "get-checked"),
			arguments: [restoredReceiver.id, indexValue.id],
			returnType: array.element.irType,
			failure: managedArrayFailure()
		}), source, "array-get-checked");
		registerValueTemporary(result.id, "array-get-result");
		runtimeRequirements.push(new CBodyRuntimeRequirement("array", "get-checked", "ordinary Haxe Array indexing", source, expression.pos));
		final cleanupImplementation = array.elementCleanupImplementation();
		if (cleanupImplementation == null)
			return {id: result.id, type: result.type, mapping: array.element};
		if (!managedArrayElementOwnerHasCleanupBoundary(currentBlock))
			return unsupported(expression, "TArray(managed-element-owner-in-nested-control-flow-not-yet-admitted)");

		// `get_copy` has constructed a new owned element. Give that value a stable
		// place so every normal exit can run the same typed destroy callback that the
		// Array uses for its slots. Later expressions borrow from this owner. A
		// return can move it by omitting this exact cleanup action; other escaping
		// boundaries still need their own explicit transfer or copy contract.
		final ownerLocalId = createFlowLocal(array.element, result.id, source, "array-element-owner");
		final cleanupId = 'array-element.$ownerLocalId.release';
		ownLocalUntilCleanup(cleanupId, ownerLocalId, cleanupImplementation, source, expression.pos);
		switch cleanupImplementation {
			case IRIRuntime("string"):
				runtimeRequirements.push(new CBodyRuntimeRequirement("string", "cleanup-release",
					"owned String copy returned by ordinary Haxe Array indexing", source, expression.pos));
			case _:
		}
		final borrowed = loadPlace({place: IRPLocal(ownerLocalId), mapping: array.element, mutable: false}, expression.pos, "array-element-borrow");
		borrowedManagedArrayElementOwners.set(borrowed.id, {cleanupId: cleanupId});
		return borrowed;
	}

	/**
		Prove that an owned Array element has one structural cleanup boundary.

		An entry, `*-join`, or `*-exit` block continues in the function's ordinary
		lifetime. A join is emitted after its structured `if`/switch rather than
		inside one arm, so an owner declared there is visible to function-exit
		cleanup just like an owner declared in the entry block.
		A `while`/`do` body has a stronger iteration boundary: loop lowering emits
		every owner added in that body before the back edge, `break`, `continue`, or
		early function exit. This is exactly where pinned Haxe places the element
		copy for an ordinary `for (item in array)` loop.

		Other generated blocks remain rejected. In particular, an owner created in
		only one `if` or switch arm cannot be added to sibling-path cleanup until
		that branch has its own typed ownership scope.
	**/
	static function managedArrayElementOwnerHasCleanupBoundary(block:MutableBodyBlock):Bool {
		final role = block.generatedRole;
		return role == null
			|| StringTools.endsWith(role, "-join")
			|| StringTools.endsWith(role, "-exit")
			|| role == "while-body"
			|| role == "do-body"
			|| role == "if-true"
			|| role == "if-false"
			|| role == "conditional-true"
			|| role == "conditional-false"
			|| role == "short-circuit-rhs"
			|| StringTools.startsWith(role, "string-switch-")
			|| StringTools.startsWith(role, "enum-switch-");
	}

	/** True when all-zero storage is the exact static-target Array growth value. */
	static function arrayHasExactResizeDefault(element:CBodyValueType):Bool {
		if (element.hasExactNullCarrier())
			return true;
		return switch element.irType {
			case IRTBool | IRTInt(_, _) | IRTFloat(_): true;
			case _: false;
		};
	}

	/** Lower the first mutating Array method without entering virtual dispatch. */
	function lowerManagedArrayCall(expression:TypedExpr, access:reflaxe.c.lowering.CBodyDispatch.CBodyInstanceCallAccess, arguments:Array<TypedExpr>,
			materializeResult:Bool):Null<LoweredValue> {
		final method = access.field.get().name;
		final receiver = lowerManagedArrayReceiver(access.receiver, method);
		final array = receiver.mapping.arrayValue();
		if (array == null)
			return unsupported(expression, 'TCall(Array.$method:receiver-identity-lost)');
		final stagedReceiver = stageFlowValue(receiver, access.receiver, anyExpressionCreatesFlow(arguments), 'array-$method-receiver');
		return switch method {
			case "copy":
				if (arguments.length != 0)
					return unsupported(expression, ("TCall(Array.copy:argument-count=" + arguments.length + ")"));
				final resultMapping = bodyValueType(expression.t, expression.pos, "TCall(Array.copy:result-type)");
				final resultArray = resultMapping.arrayValue();
				if (resultArray == null || resultArray.semanticKey != array.semanticKey)
					return unsupported(expression, ("TCall(Array.copy:result-specialization-mismatch:" + resultMapping.cSpelling + ")"));
				final callReceiver = restoreStagedLoweredValue(stagedReceiver, "array-copy-receiver-load");
				final result:HxcIRResult = {id: nextValueId(), type: resultMapping.irType};
				final source = sourceSpan(expression.pos);
				appendInstruction(result, IRIOCall({
					dispatch: IRCDRuntime("array", "copy"),
					arguments: [callReceiver.id],
					returnType: result.type,
					failure: managedArrayFailure()
				}), source, "array-copy");
				registerValueTemporary(result.id, "array-copy-result");
				if (!array.managedByCollector)
					freshManagedArrayValueIds.set(result.id, true);
				runtimeRequirements.push(new CBodyRuntimeRequirement("array", "copy", "ordinary Haxe Array.copy shallow collection copy", source,
					expression.pos));
				{id: result.id, type: result.type, mapping: resultMapping};
			case "join":
				if (arguments.length != 1)
					return unsupported(expression, ("TCall(Array.join:argument-count=" + arguments.length + ")"));
				if (array.managedByCollector || array.element.irType != IRTManagedString)
					return unsupported(expression, ("TCall(Array.join:element-not-managed-String:" + array.element.cSpelling + ")"));
				final separatorMapping = bodyValueType(arguments[0].t, arguments[0].pos, "TCall(Array.join:separator-type)");
				if (!isStringCarrier(separatorMapping.irType))
					return unsupported(arguments[0], ("TCall(Array.join:separator-not-String:" + separatorMapping.cSpelling + ")"));
				var separator = coerce(lowerValue(arguments[0], separatorMapping), separatorMapping, arguments[0].pos, "TCall(Array.join:separator)");
				// `join` only borrows the separator while composing the result. A
				// call such as `values.join(makeSeparator())` therefore needs a
				// compiler-owned local to keep that fresh String alive through the
				// runtime call and release it on every function exit.
				separator = stabilizeFreshManagedString(separator, arguments[0].pos, "array-join-separator");
				appendInstruction(null, IRIONullCheck(separator.id, IRNCPCheckedAbort(Std.string(context.profile), Std.string(context.buildMode))),
					sourceSpan(arguments[0].pos), "array-join-separator-null-check");
				final callReceiver = restoreStagedLoweredValue(stagedReceiver, "array-join-receiver-load");
				final resultMapping = bodyValueType(expression.t, expression.pos, "TCall(Array.join:result-type)");
				if (resultMapping.irType != IRTManagedString)
					return unsupported(expression, ("TCall(Array.join:result-requires-managed-String:" + resultMapping.cSpelling + ")"));
				final result:HxcIRResult = {id: nextValueId(), type: IRTManagedString};
				final source = sourceSpan(expression.pos);
				appendInstruction(result, IRIOCall({
					dispatch: IRCDRuntime("array-join", "join"),
					arguments: [callReceiver.id, separator.id],
					returnType: IRTManagedString,
					failure: managedArrayFailure()
				}), source, "array-string-join");
				registerValueTemporary(result.id, "array-string-join-result");
				freshManagedStringValueIds.set(result.id, true);
				freshManagedStringValueRoles.set(result.id, "Array.join result");
				runtimeRequirements.push(new CBodyRuntimeRequirement("array-join", "join",
					"ordinary Haxe Array<String>.join with ordered managed String composition", source, expression.pos));
				{id: result.id, type: result.type, mapping: resultMapping};
			case "pop" | "shift":
				if (arguments.length != 0)
					return unsupported(expression, ("TCall(Array." + method + ":argument-count=" + arguments.length + ")"));
				final resultMapping = bodyValueType(expression.t, expression.pos, 'TCall(Array.$method:result-type)');
				final optional = resultMapping.optionalValue();
				final exactElementResult = resultMapping.hasExactNullCarrier()
					&& typeKey(resultMapping.irType) == typeKey(array.element.irType);
				final taggedElementResult = optional != null && typeKey(optional.payload.irType) == typeKey(array.element.irType);
				if (!exactElementResult && !taggedElementResult)
					return unsupported(expression,
						("TCall(Array." + method + ":result-must-be-nullable-" + array.element.cSpelling + ":" + resultMapping.cSpelling + ")"));
				final operation = method;
				final callReceiver = restoreStagedLoweredValue(stagedReceiver, 'array-$operation-receiver-load');
				final result:HxcIRResult = {id: nextValueId(), type: resultMapping.irType};
				final source = sourceSpan(expression.pos);
				appendInstruction(result, IRIOCall({
					dispatch: IRCDRuntime("array", operation),
					arguments: [callReceiver.id],
					returnType: result.type,
					failure: managedArrayFailure()
				}), source, 'array-$operation');
				registerValueTemporary(result.id, 'array-$operation-result');
				markFreshArrayRemovalResult(result.id, resultMapping, 'Array.$method result');
				runtimeRequirements.push(new CBodyRuntimeRequirement("array", operation, 'ordinary Haxe Array.$method with nullable ownership transfer',
					source, expression.pos));
				{id: result.id, type: result.type, mapping: resultMapping};
			case "splice":
				if (arguments.length != 2)
					return unsupported(expression, ("TCall(Array.splice:argument-count=" + arguments.length + ")"));
				final indexMapping = bodyValueType(arguments[0].t, arguments[0].pos, "TCall(Array.splice:index-type)");
				if (typeKey(indexMapping.irType) != typeKey(IRTInt(32, true)))
					return unsupported(arguments[0], ("TCall(Array.splice:index-must-be-Haxe-Int:" + indexMapping.cSpelling + ")"));
				final index = coerce(lowerValue(arguments[0], indexMapping), indexMapping, arguments[0].pos, "TCall(Array.splice:index)");
				final stagedIndex = stageFlowValue(index, arguments[0], expressionCreatesFlow(arguments[1]), "array-splice-index");
				final lengthMapping = bodyValueType(arguments[1].t, arguments[1].pos, "TCall(Array.splice:length-type)");
				if (typeKey(lengthMapping.irType) != typeKey(IRTInt(32, true)))
					return unsupported(arguments[1], ("TCall(Array.splice:length-must-be-Haxe-Int:" + lengthMapping.cSpelling + ")"));
				final length = coerce(lowerValue(arguments[1], lengthMapping), lengthMapping, arguments[1].pos, "TCall(Array.splice:length)");
				final callReceiver = restoreStagedLoweredValue(stagedReceiver, "array-splice-receiver-load");
				final callIndex = restoreStagedLoweredValue(stagedIndex, "array-splice-index-load");
				final oneElement = constantInt(arguments[1]) == 1;
				final source = sourceSpan(expression.pos);
				if (materializeResult) {
					final resultMapping = bodyValueType(expression.t, expression.pos, "TCall(Array.splice:result-type)");
					final resultArray = resultMapping.arrayValue();
					if (resultArray == null || resultArray.semanticKey != array.semanticKey)
						return unsupported(expression, ("TCall(Array.splice:result-specialization-mismatch:" + resultMapping.cSpelling + ")"));
					final result:HxcIRResult = {id: nextValueId(), type: resultMapping.irType};
					final operation = oneElement ? "splice-one-copy" : "splice-copy";
					appendInstruction(result, IRIOCall({
						dispatch: IRCDRuntime("array", operation),
						arguments: oneElement ? [callReceiver.id, callIndex.id] : [callReceiver.id, callIndex.id, length.id],
						returnType: result.type,
						failure: managedArrayFailure()
					}), source, 'array-$operation');
					registerValueTemporary(result.id, 'array-$operation-result');
					if (!array.managedByCollector)
						freshManagedArrayValueIds.set(result.id, true);
					runtimeRequirements.push(new CBodyRuntimeRequirement("array", operation,
						"ordinary Haxe Array.splice returned Array with failure-atomic source mutation", source, expression.pos));
					return {id: result.id, type: result.type, mapping: resultMapping};
				}
				final operation = oneElement ? "splice-one-discard" : "splice-discard";
				appendInstruction(null, IRIOCall({
					dispatch: IRCDRuntime("array", operation),
					arguments: oneElement ? [callReceiver.id, callIndex.id] : [callReceiver.id, callIndex.id, length.id],
					returnType: IRTVoid,
					failure: managedArrayFailure()
				}), source, 'array-$operation');
				runtimeRequirements.push(new CBodyRuntimeRequirement("array", operation,
					"ordinary Haxe Array.splice mutation when the removed Array result is discarded", source, expression.pos));
				null;
			case "insert":
				if (arguments.length != 2)
					return unsupported(expression, ("TCall(Array.insert:argument-count=" + arguments.length + ")"));
				final indexMapping = bodyValueType(arguments[0].t, arguments[0].pos, "TCall(Array.insert:index-type)");
				if (typeKey(indexMapping.irType) != typeKey(IRTInt(32, true)))
					return unsupported(arguments[0], ("TCall(Array.insert:index-must-be-Haxe-Int:" + indexMapping.cSpelling + ")"));
				final index = coerce(lowerValue(arguments[0], indexMapping), indexMapping, arguments[0].pos, "TCall(Array.insert:index)");
				var element = coerce(lowerValue(arguments[1], array.element), array.element, arguments[1].pos, "TCall(Array.insert:element)");
				element = stabilizeFreshManagedString(element, arguments[1].pos, "array-insert-element");
				element = stabilizeFreshManagedArray(element, arguments[1].pos, "array-insert-element");
				element = stabilizeFreshManagedBytes(element, arguments[1].pos, "array-insert-element");
				element = stabilizeFreshManagedEnum(element, arguments[1].pos, "array-insert-element");
				element = stabilizeFreshManagedAggregate(element, arguments[1].pos, "array-insert-element");
				element = stabilizeFreshManagedOptional(element, arguments[1].pos, "array-insert-element");
				final callReceiver = restoreStagedLoweredValue(stagedReceiver, "array-insert-receiver-load");
				final source = sourceSpan(expression.pos);
				appendInstruction(null, IRIOCall({
					dispatch: IRCDRuntime("array", "insert"),
					arguments: [callReceiver.id, index.id, element.id],
					returnType: IRTVoid,
					failure: managedArrayFailure()
				}), source, "array-insert");
				runtimeRequirements.push(new CBodyRuntimeRequirement("array", "insert", "ordinary Haxe Array.insert with signed index normalization", source,
					expression.pos));
				null;
			case "push":
				if (arguments.length != 1)
					return unsupported(expression, ("TCall(Array.push:argument-count=" + arguments.length + ")"));
				var element = coerce(lowerValue(arguments[0], array.element), array.element, arguments[0].pos, "TCall(Array.push:element)");
				element = stabilizeFreshManagedString(element, arguments[0].pos, "array-push-element");
				element = stabilizeFreshManagedArray(element, arguments[0].pos, "array-push-element");
				element = stabilizeFreshManagedBytes(element, arguments[0].pos, "array-push-element");
				element = stabilizeFreshManagedEnum(element, arguments[0].pos, "array-push-element");
				element = stabilizeFreshManagedAggregate(element, arguments[0].pos, "array-push-element");
				element = stabilizeFreshManagedOptional(element, arguments[0].pos, "array-push-element");
				final callReceiver = restoreStagedLoweredValue(stagedReceiver, "array-push-receiver-load");
				final resultMapping = bodyValueType(expression.t, expression.pos, "TCall(Array.push:result-type)");
				final result:HxcIRResult = {id: nextValueId(), type: resultMapping.irType};
				final source = sourceSpan(expression.pos);
				appendInstruction(result, IRIOCall({
					dispatch: IRCDRuntime("array", "push"),
					arguments: [callReceiver.id, element.id],
					returnType: result.type,
					failure: managedArrayFailure()
				}), source, "array-push");
				registerValueTemporary(result.id, "array-push-result");
				runtimeRequirements.push(new CBodyRuntimeRequirement("array", "push", "ordinary Haxe Array.push", source, expression.pos));
				{id: result.id, type: result.type, mapping: resultMapping};
			case "resize":
				if (arguments.length != 1)
					return unsupported(expression, ("TCall(Array.resize:argument-count=" + arguments.length + ")"));
				final source = sourceSpan(expression.pos);
				if (constantInt(arguments[0]) == 0) {
					final callReceiver = restoreStagedLoweredValue(stagedReceiver, "array-resize-zero-receiver-load");
					appendInstruction(null, IRIONullCheck(callReceiver.id, IRNCPCheckedAbort(Std.string(context.profile), Std.string(context.buildMode))),
						sourceSpan(access.receiver.pos), "array-resize-zero-receiver-null-check");
					appendInstruction(null, IRIOCall({
						dispatch: IRCDRuntime("array", "resize-zero"),
						arguments: [callReceiver.id],
						returnType: IRTVoid,
						failure: managedArrayFailure()
					}), source, "array-resize-zero");
					runtimeRequirements.push(new CBodyRuntimeRequirement("array", "resize-zero", "ordinary Haxe Array.resize(0) ownership-aware clear",
						source, expression.pos));
					return null;
				}
				if (!arrayHasExactResizeDefault(array.element))
					return unsupported(arguments[0], ("TCall(Array.resize:element-has-no-exact-static-default:" + array.element.cSpelling + ")"));
				final lengthMapping = bodyValueType(arguments[0].t, arguments[0].pos, "TCall(Array.resize:length-type)");
				if (typeKey(lengthMapping.irType) != typeKey(IRTInt(32, true)))
					return unsupported(arguments[0], ("TCall(Array.resize:length-must-be-Haxe-Int:" + lengthMapping.cSpelling + ")"));
				final length = coerce(lowerValue(arguments[0], lengthMapping), lengthMapping, arguments[0].pos, "TCall(Array.resize:length)");
				final callReceiver = restoreStagedLoweredValue(stagedReceiver, "array-resize-receiver-load");
				appendInstruction(null, IRIONullCheck(callReceiver.id, IRNCPCheckedAbort(Std.string(context.profile), Std.string(context.buildMode))),
					sourceSpan(access.receiver.pos), "array-resize-receiver-null-check");
				appendInstruction(null, IRIOCall({
					dispatch: IRCDRuntime("array", "resize-default"),
					arguments: [callReceiver.id, length.id],
					returnType: IRTVoid,
					failure: managedArrayFailure()
				}), source, "array-resize-default");
				runtimeRequirements.push(new CBodyRuntimeRequirement("array", "resize-default",
					"ordinary Haxe Array.resize with an exact static-target default", source, expression.pos));
				null;
			case "sort":
				if (arguments.length != 1)
					return unsupported(expression, ("TCall(Array.sort:argument-count=" + arguments.length + ")"));
				final callableMapping = bodyValueType(arguments[0].t, arguments[0].pos, "TCall(Array.sort:comparator-type)");
				final signature = callableMapping.functionValue();
				if (signature == null
					|| signature.parameters.length != 2
					|| typeKey(signature.parameters[0].irType) != typeKey(array.element.irType)
					|| typeKey(signature.parameters[1].irType) != typeKey(array.element.irType)
					|| typeKey(signature.result.irType) != typeKey(IRTInt(32, true))) {
					return unsupported(arguments[0],
						("TCall(Array.sort:comparator-must-be-" + array.element.cSpelling + "->" + array.element.cSpelling + "->Int)"));
				}
				var comparator = coerce(lowerValue(arguments[0], callableMapping), callableMapping, arguments[0].pos, "TCall(Array.sort:comparator)");
				// The runtime callback receives an erased `void *` context. Keep the
				// exact function pointer in one addressable local for this call so
				// the generated typed adapter can recover it without global state or
				// a non-portable function-pointer/object-pointer cast.
				final comparatorLocalId = createFlowLocal(callableMapping, comparator.id, sourceSpan(arguments[0].pos), "array-sort-comparator");
				comparator = loadPlace({place: IRPLocal(comparatorLocalId), mapping: callableMapping, mutable: false}, arguments[0].pos,
					"array-sort-comparator-borrow");
				final callReceiver = restoreStagedLoweredValue(stagedReceiver, "array-sort-receiver-load");
				aggregateRegistry.requireArraySort(array);
				final source = sourceSpan(expression.pos);
				appendInstruction(null, IRIOCall({
					dispatch: IRCDRuntime("array", "sort"),
					arguments: [callReceiver.id, comparator.id],
					returnType: IRTVoid,
					failure: managedArrayFailure()
				}), source, "array-sort");
				runtimeRequirements.push(new CBodyRuntimeRequirement("array", "sort", "ordinary Haxe Array.sort in-place comparator ordering", source,
					expression.pos));
				null;
			case _:
				unsupported(expression, 'TCall(Array.$method:not-yet-admitted)');
		};
	}

	/**
		Record the owner moved out of an Array edge-removal result.

		`pop` and `shift` do not copy their returned element; each transfers one
		Array slot's existing owner into a nullable result. Marking that result as
		fresh lets a local, return, or later call consume the owner without adding
		a retain. Collector-managed class references need no explicit
		retain/release marker.
	**/
	function markFreshArrayRemovalResult(resultId:String, mapping:CBodyValueType, role:String):Void {
		final optional = mapping.optionalValue();
		if (optional != null && optional.managedLifetime) {
			freshManagedOptionalValueIds.set(resultId, true);
			return;
		}
		if (mapping.irType == IRTManagedString) {
			freshManagedStringValueIds.set(resultId, true);
			freshManagedStringValueRoles.set(resultId, role);
		}
		final resultArray = mapping.arrayValue();
		if (resultArray != null && !resultArray.managedByCollector)
			freshManagedArrayValueIds.set(resultId, true);
		if (mapping.intMapValue() != null)
			freshManagedIntMapValueIds.set(resultId, true);
		if (mapping.stringMapValue() != null)
			freshManagedStringMapValueIds.set(resultId, true);
		if (mapping.bytesValue() != null)
			freshManagedBytesValueIds.set(resultId, true);
		final enumValue = mapping.enumValue();
		if (enumValue != null && enumValue.managedLifetime)
			freshManagedEnumValueIds.set(resultId, true);
		final aggregate = mapping.aggregateValue();
		if (aggregate != null && aggregate.managedLifetime)
			freshManagedAggregateValueIds.set(resultId, true);
	}

	function lowerManagedArrayReceiver(expression:TypedExpr, operation:String):LoweredValue {
		final mapping = bodyValueType(expression.t, expression.pos, 'Array.$operation:receiver-type');
		if (mapping.arrayValue() == null)
			return unsupported(expression, 'Array.$operation:receiver-not-Array');
		final receiver = coerce(lowerValue(expression, mapping), mapping, expression.pos, 'Array.$operation:receiver');
		return stabilizeFreshManagedArray(receiver, expression.pos, 'array-$operation-receiver');
	}

	static function managedArrayFailure():HxcIRFailureEdge
		return {
			kind: IRFNativeStatus,
			target: IRFTAbort,
			arguments: [],
			cleanup: []
		};

	/** Construct one empty integer-keyed Haxe Map with shared reference identity. */
	function lowerIntMapConstruction(expression:TypedExpr, arguments:Array<TypedExpr>, expected:Null<CBodyValueType>):LoweredValue {
		if (arguments.length != 0)
			return unsupported(expression, ("TNew(IntMap:argument-count=" + arguments.length + ")"));
		final mapping = expected == null ? bodyValueType(expression.t, expression.pos, "TNew(IntMap:result-type)") : expected;
		if (mapping.intMapValue() == null)
			return unsupported(expression, ("TNew(IntMap:expected-type=" + mapping.cSpelling + ")"));
		final result:HxcIRResult = {id: nextValueId(), type: mapping.irType};
		final source = sourceSpan(expression.pos);
		appendInstruction(result, IRIOCall({
			dispatch: IRCDRuntime("int-map", "create"),
			arguments: [],
			returnType: mapping.irType,
			failure: managedArrayFailure()
		}), source, "int-map-create");
		registerValueTemporary(result.id, "int-map-create-result");
		freshManagedIntMapValueIds.set(result.id, true);
		runtimeRequirements.push(new CBodyRuntimeRequirement("int-map", "create", "ordinary Haxe Map<Int, Bool> construction", source, expression.pos));
		return {id: result.id, type: result.type, mapping: mapping};
	}

	/**
		Lower the first bounded IntMap family without virtual dispatch.

		The table preserves key presence separately from the stored Bool, so both
		`exists` and nullable `get` distinguish a stored false value from absence.
		Removal uses the same shared identity, so every alias observes the mutation.
	**/
	function lowerIntMapCall(expression:TypedExpr, access:reflaxe.c.lowering.CBodyDispatch.CBodyInstanceCallAccess, arguments:Array<TypedExpr>,
			materializeResult:Bool):Null<LoweredValue> {
		final receiver = stabilizeFreshManagedIntMap(lowerValue(access.receiver), access.receiver.pos, "int-map-call-receiver");
		final map = receiver.mapping.intMapValue();
		if (map == null)
			return unsupported(access.receiver, "TCall(IntMap:receiver-identity-lost)");
		final method = access.field.get().name;
		final runtimeMethod = method == "keyValueIterator" ? "key-value-iterator" : method == "toString" ? "to-string" : method;
		final iteratorMethod = method == "iterator" || method == "keys" || method == "keyValueIterator";
		final expectedArguments = method == "clear"
			|| method == "copy"
			|| method == "toString"
			|| iteratorMethod ? 0 : method == "set" ? 2 : 1;
		if (method != "set" && method != "exists" && method != "get" && method != "remove" && method != "clear" && method != "copy" && method != "toString"
			&& !iteratorMethod)
			return unsupported(expression, 'TCall(IntMap.$method:not-yet-admitted)');
		if (arguments.length != expectedArguments)
			return unsupported(expression, ("TCall(IntMap." + method + ":argument-count=" + arguments.length + ",expected=" + expectedArguments + ")"));
		final loweredArguments:Array<String> = [receiver.id];
		if (arguments.length > 0) {
			final intMapping = bodyValueType(arguments[0].t, arguments[0].pos, 'TCall(IntMap.$method:key-type)');
			switch intMapping.irType {
				case IRTInt(32, true):
				case _:
					return unsupported(arguments[0], 'TCall(IntMap.$method:key-not-Haxe-Int)');
			}
			final key = coerce(lowerValue(arguments[0], intMapping), intMapping, arguments[0].pos, 'TCall(IntMap.$method:key)');
			loweredArguments.push(key.id);
		}
		if (method == "set")
			loweredArguments.push(coerce(lowerValue(arguments[1], map.value), map.value, arguments[1].pos, "TCall(IntMap.set:value)").id);
		final source = sourceSpan(expression.pos);
		if (iteratorMethod) {
			final resultMapping = bodyValueType(expression.t, expression.pos, 'TCall(IntMap.$method:result-type)');
			final iterator = resultMapping.iteratorValue();
			if (iterator == null)
				return unsupported(expression, 'TCall(IntMap.$method:result-not-Iterator)');
			final expectedElement = method == "iterator" ? map.value.irType : method == "keys" ? IRTInt(32, true) : iterator.element.irType;
			if (typeKey(iterator.element.irType) != typeKey(expectedElement))
				return unsupported(expression, 'TCall(IntMap.$method:element-type-mismatch)');
			final result:HxcIRResult = {id: nextValueId(), type: resultMapping.irType};
			appendInstruction(result, IRIOCall({
				dispatch: IRCDRuntime("int-map", runtimeMethod),
				arguments: loweredArguments,
				returnType: result.type,
				failure: managedArrayFailure()
			}), source, 'int-map-$method');
			registerValueTemporary(result.id, 'int-map-$method-result');
			freshManagedIteratorValueIds.set(result.id, true);
			runtimeRequirements.push(new CBodyRuntimeRequirement("int-map", runtimeMethod, 'ordinary Haxe IntMap.$method snapshot', source, expression.pos));
			return {id: result.id, type: result.type, mapping: resultMapping};
		}
		if (method == "toString") {
			final resultMapping = bodyValueType(expression.t, expression.pos, "TCall(IntMap.toString:result-type)");
			final result:HxcIRResult = {id: nextValueId(), type: resultMapping.irType};
			appendInstruction(result, IRIOCall({
				dispatch: IRCDRuntime("int-map", "to-string"),
				arguments: loweredArguments,
				returnType: result.type,
				failure: managedArrayFailure()
			}), source, "int-map-to-string");
			registerValueTemporary(result.id, "int-map-to-string-result");
			freshManagedStringValueIds.set(result.id, true);
			runtimeRequirements.push(new CBodyRuntimeRequirement("int-map", "to-string", "ordinary Haxe IntMap.toString", source, expression.pos));
			return {id: result.id, type: result.type, mapping: resultMapping};
		}
		if (method == "copy") {
			final result:HxcIRResult = {id: nextValueId(), type: receiver.type};
			appendInstruction(result, IRIOCall({
				dispatch: IRCDRuntime("int-map", "copy"),
				arguments: loweredArguments,
				returnType: result.type,
				failure: managedArrayFailure()
			}), source, "int-map-copy");
			registerValueTemporary(result.id, "int-map-copy-result");
			freshManagedIntMapValueIds.set(result.id, true);
			runtimeRequirements.push(new CBodyRuntimeRequirement("int-map", "copy", "ordinary Haxe IntMap.copy", source, expression.pos));
			return {id: result.id, type: result.type, mapping: receiver.mapping};
		}
		if (method == "set" || method == "clear") {
			appendInstruction(null, IRIOCall({
				dispatch: IRCDRuntime("int-map", method),
				arguments: loweredArguments,
				returnType: IRTVoid,
				failure: managedArrayFailure()
			}), source, 'int-map-$method');
			runtimeRequirements.push(new CBodyRuntimeRequirement("int-map", method, 'ordinary Haxe IntMap.$method', source, expression.pos));
			return null;
		}
		// Haxe erases `Null<Bool>` from this extern method in parts of the typed
		// tree. Recover it at the standard-library boundary: the runtime reports
		// presence separately, and no Bool sentinel can represent a missing key.
		final resultMapping = method == "get" ? aggregateRegistry.optionalValueType(map.value, expression.pos, input.modulePath, input.sourcePath,
			rejectAggregateType, "TCall(IntMap.get:nullable-result)") : bodyValueType(expression.t, expression.pos, 'TCall(IntMap.$method:result-type)');
		final result:HxcIRResult = {id: nextValueId(), type: resultMapping.irType};
		appendInstruction(result, IRIOCall({
			dispatch: IRCDRuntime("int-map", method),
			arguments: loweredArguments,
			returnType: result.type,
			failure: managedArrayFailure()
		}), source, 'int-map-$method');
		registerValueTemporary(result.id, 'int-map-$method-result');
		runtimeRequirements.push(new CBodyRuntimeRequirement("int-map", method, 'ordinary Haxe IntMap.$method', source, expression.pos));
		return {id: result.id, type: result.type, mapping: resultMapping};
	}

	/** Construct one empty String-keyed Haxe Map with shared reference identity. */
	function lowerStringMapConstruction(expression:TypedExpr, arguments:Array<TypedExpr>, expected:Null<CBodyValueType>):LoweredValue {
		if (arguments.length != 0)
			return unsupported(expression, ("TNew(StringMap:argument-count=" + arguments.length + ")"));
		final mapping = expected == null ? bodyValueType(expression.t, expression.pos, "TNew(StringMap:result-type)") : expected;
		if (mapping.typedMapValue() != null)
			return lowerTypedMapConstruction(expression, arguments, mapping);
		if (mapping.stringMapValue() == null)
			return unsupported(expression, ("TNew(StringMap:expected-type=" + mapping.cSpelling + ")"));
		final result:HxcIRResult = {id: nextValueId(), type: mapping.irType};
		final source = sourceSpan(expression.pos);
		appendInstruction(result, IRIOCall({
			dispatch: IRCDRuntime("string-map", "create"),
			arguments: [],
			returnType: mapping.irType,
			failure: managedArrayFailure()
		}), source, "string-map-create");
		registerValueTemporary(result.id, "string-map-create-result");
		freshManagedStringMapValueIds.set(result.id, true);
		runtimeRequirements.push(new CBodyRuntimeRequirement("string-map", "create", "ordinary Haxe Map<String, V> construction", source, expression.pos));
		return {id: result.id, type: result.type, mapping: mapping};
	}

	/**
		Lower the complete first StringMap method family without virtual dispatch.

		The prepared receiver is authoritative because Haxe 5 can omit the value
		parameter from a method-access receiver after multi-type specialization.
	**/
	function lowerStringMapCall(expression:TypedExpr, access:reflaxe.c.lowering.CBodyDispatch.CBodyInstanceCallAccess, arguments:Array<TypedExpr>,
			materializeResult:Bool):Null<LoweredValue> {
		final receiver = stabilizeFreshManagedStringMap(lowerValue(access.receiver), access.receiver.pos, "string-map-call-receiver");
		final map = receiver.mapping.stringMapValue();
		if (receiver.mapping.typedMapValue() != null)
			return lowerTypedMapOperation(expression, access.receiver, access.field.get().name, arguments, materializeResult, receiver);
		if (map == null)
			return unsupported(access.receiver, "TCall(StringMap:receiver-identity-lost)");
		final method = access.field.get().name;
		final runtimeMethod = method == "keyValueIterator" ? "key-value-iterator" : method == "toString" ? "to-string" : method;
		final iteratorMethod = method == "iterator" || method == "keys" || method == "keyValueIterator";
		final expectedArguments = method == "clear"
			|| method == "copy"
			|| method == "toString"
			|| iteratorMethod ? 0 : method == "set" ? 2 : 1;
		if (arguments.length != expectedArguments)
			return unsupported(expression, ("TCall(StringMap." + method + ":argument-count=" + arguments.length + ",expected=" + expectedArguments + ")"));
		final loweredArguments:Array<String> = [receiver.id];
		if (arguments.length > 0) {
			final keyMapping = bodyValueType(arguments[0].t, arguments[0].pos, 'TCall(StringMap.$method:key-type)');
			if (keyMapping.staticStringIdentity() == null)
				return unsupported(arguments[0], 'TCall(StringMap.$method:key-not-admitted-String)');
			var key = coerce(lowerValue(arguments[0], keyMapping), keyMapping, arguments[0].pos, 'TCall(StringMap.$method:key)');
			key = stabilizeFreshManagedString(key, arguments[0].pos, 'string-map-$method-key');
			loweredArguments.push(key.id);
		}
		if (method == "set") {
			var value = coerce(lowerValue(arguments[1], map.value), map.value, arguments[1].pos, "TCall(StringMap.set:value)");
			value = stabilizeFreshManagedString(value, arguments[1].pos, "string-map-set-value");
			value = stabilizeFreshManagedBytes(value, arguments[1].pos, "string-map-set-value");
			value = stabilizeFreshManagedEnum(value, arguments[1].pos, "string-map-set-value");
			value = stabilizeFreshManagedAggregate(value, arguments[1].pos, "string-map-set-value");
			value = stabilizeFreshManagedOptional(value, arguments[1].pos, "string-map-set-value");
			value = stabilizeFreshManagedArray(value, arguments[1].pos, "string-map-set-value");
			loweredArguments.push(value.id);
		}
		final source = sourceSpan(expression.pos);
		if (iteratorMethod) {
			final resultMapping = bodyValueType(expression.t, expression.pos, 'TCall(StringMap.$method:result-type)');
			final iterator = resultMapping.iteratorValue();
			if (iterator == null)
				return unsupported(expression, 'TCall(StringMap.$method:result-not-Iterator)');
			final elementMatches = method == "iterator" ? typeKey(iterator.element.irType) == typeKey(map.value.irType) : method == "keys" ? iterator.element.staticStringIdentity() != null : true;
			if (!elementMatches)
				return unsupported(expression, 'TCall(StringMap.$method:element-type-mismatch)');
			final result:HxcIRResult = {id: nextValueId(), type: resultMapping.irType};
			appendInstruction(result, IRIOCall({
				dispatch: IRCDRuntime("string-map", runtimeMethod),
				arguments: loweredArguments,
				returnType: result.type,
				failure: managedArrayFailure()
			}), source, 'string-map-$method');
			registerValueTemporary(result.id, 'string-map-$method-result');
			freshManagedIteratorValueIds.set(result.id, true);
			runtimeRequirements.push(new CBodyRuntimeRequirement("string-map", runtimeMethod, 'ordinary Haxe StringMap.$method snapshot', source,
				expression.pos));
			return {id: result.id, type: result.type, mapping: resultMapping};
		}
		if (method == "toString") {
			switch map.value.irType {
				case IRTBool | IRTInt(32, true):
				case _:
					return unsupported(expression, ("TCall(StringMap.toString:value-not-yet-formattable:" + map.value.cSpelling + ")"));
			}
			final resultMapping = bodyValueType(expression.t, expression.pos, "TCall(StringMap.toString:result-type)");
			final result:HxcIRResult = {id: nextValueId(), type: resultMapping.irType};
			appendInstruction(result, IRIOCall({
				dispatch: IRCDRuntime("string-map", "to-string"),
				arguments: loweredArguments,
				returnType: result.type,
				failure: managedArrayFailure()
			}), source, "string-map-to-string");
			registerValueTemporary(result.id, "string-map-to-string-result");
			freshManagedStringValueIds.set(result.id, true);
			runtimeRequirements.push(new CBodyRuntimeRequirement("string-map", "to-string", "ordinary Haxe StringMap.toString", source, expression.pos));
			return {id: result.id, type: result.type, mapping: resultMapping};
		}
		if (method == "copy") {
			final result:HxcIRResult = {id: nextValueId(), type: receiver.type};
			appendInstruction(result, IRIOCall({
				dispatch: IRCDRuntime("string-map", "copy"),
				arguments: loweredArguments,
				returnType: result.type,
				failure: managedArrayFailure()
			}), source, "string-map-copy");
			registerValueTemporary(result.id, "string-map-copy-result");
			freshManagedStringMapValueIds.set(result.id, true);
			runtimeRequirements.push(new CBodyRuntimeRequirement("string-map", "copy", "ordinary Haxe StringMap.copy", source, expression.pos));
			return {id: result.id, type: result.type, mapping: receiver.mapping};
		}
		if (method == "set" || method == "clear") {
			appendInstruction(null, IRIOCall({
				dispatch: IRCDRuntime("string-map", method),
				arguments: loweredArguments,
				returnType: IRTVoid,
				failure: managedArrayFailure()
			}), source, 'string-map-$method');
			runtimeRequirements.push(new CBodyRuntimeRequirement("string-map", method, 'ordinary Haxe StringMap.$method', source, expression.pos));
			return null;
		}
		if (method != "exists" && method != "get" && method != "remove")
			return unsupported(expression, 'TCall(StringMap.$method:not-yet-admitted)');
		final resultMapping = bodyValueType(expression.t, expression.pos, 'TCall(StringMap.$method:result-type)');
		final result:HxcIRResult = {id: nextValueId(), type: resultMapping.irType};
		appendInstruction(result, IRIOCall({
			dispatch: IRCDRuntime("string-map", method),
			arguments: loweredArguments,
			returnType: result.type,
			failure: managedArrayFailure()
		}), source, 'string-map-$method');
		registerValueTemporary(result.id, 'string-map-$method-result');
		if (method == "get") {
			final optional = resultMapping.optionalValue();
			if (optional != null && optional.managedLifetime)
				freshManagedOptionalValueIds.set(result.id, true);
			if (resultMapping.irType == IRTManagedString) {
				freshManagedStringValueIds.set(result.id, true);
				freshManagedStringValueRoles.set(result.id, "StringMap.get result");
			}
		}
		runtimeRequirements.push(new CBodyRuntimeRequirement("string-map", method, 'ordinary Haxe StringMap.$method', source, expression.pos));
		return {id: result.id, type: result.type, mapping: resultMapping};
	}

	/** Construct one collector-owned ObjectMap or EnumValueMap without boxing. */
	function lowerTypedMapConstruction(expression:TypedExpr, arguments:Array<TypedExpr>, expected:Null<CBodyValueType>):LoweredValue {
		if (arguments.length != 0)
			return unsupported(expression, ("TNew(typed-map:argument-count=" + arguments.length + ")"));
		final mapping = expected == null ? bodyValueType(expression.t, expression.pos, "TNew(typed-map:result-type)") : expected;
		final map = mapping.typedMapValue();
		if (map == null)
			return unsupported(expression, ("TNew(typed-map:expected-type=" + mapping.cSpelling + ")"));
		final result:HxcIRResult = {id: nextValueId(), type: mapping.irType};
		final source = sourceSpan(expression.pos);
		appendInstruction(result, IRIOCall({
			dispatch: IRCDRuntime(map.featureId(), "create"),
			arguments: [],
			returnType: mapping.irType,
			failure: managedArrayFailure()
		}), source, ("" + (map.featureId()) + "-create"));
		registerValueTemporary(result.id, ("" + (map.featureId()) + "-create-result"));
		runtimeRequirements.push(new CBodyRuntimeRequirement(map.featureId(), "create", ("ordinary Haxe " + (map.featureId()) + " construction"), source,
			expression.pos));
		return {id: result.id, type: result.type, mapping: mapping};
	}

	/** Lower exact ObjectMap/EnumValueMap operations through their retained key policy. */
	function lowerTypedMapCall(expression:TypedExpr, access:reflaxe.c.lowering.CBodyDispatch.CBodyInstanceCallAccess, arguments:Array<TypedExpr>,
			materializeResult:Bool):Null<LoweredValue> {
		return lowerTypedMapOperation(expression, access.receiver, access.field.get().name, arguments, materializeResult);
	}

	/** Shared lowering for nominal map methods and compiler-inlined IMap fields. */
	function lowerTypedMapOperation(expression:TypedExpr, receiverExpression:TypedExpr, method:String, arguments:Array<TypedExpr>, materializeResult:Bool,
			?loweredReceiver:LoweredValue):Null<LoweredValue> {
		final receiver = loweredReceiver == null ? lowerValue(receiverExpression) : loweredReceiver;
		final map = receiver.mapping.typedMapValue();
		if (map == null)
			return unsupported(receiverExpression, "TCall(typed-map:receiver-identity-lost)");
		final runtimeMethod = method == "keyValueIterator" ? "key-value-iterator" : method;
		final iteratorMethod = method == "iterator" || method == "keys" || method == "keyValueIterator";
		final expectedArguments = method == "clear" || method == "copy" || iteratorMethod ? 0 : method == "set" ? 2 : 1;
		if (method != "set" && method != "exists" && method != "get" && method != "remove" && method != "clear" && method != "copy" && !iteratorMethod)
			return unsupported(expression, ("TCall(" + (map.featureId()) + "." + method + ":not-yet-admitted)"));
		if (arguments.length != expectedArguments)
			return unsupported(expression,
				("TCall("
					+ (map.featureId())
					+ "."
					+ method
					+ ":argument-count="
					+ arguments.length
					+ ",expected="
					+ expectedArguments
					+ ")"));
		final loweredArguments:Array<String> = [receiver.id];
		if (arguments.length > 0) {
			final actualKey = bodyValueType(arguments[0].t, arguments[0].pos, ("TCall(" + (map.featureId()) + "." + method + ":key-type)"));
			if (typeKey(actualKey.irType) != typeKey(map.key.irType))
				return unsupported(arguments[0], ("TCall(" + (map.featureId()) + "." + method + ":key-type-mismatch)"));
			var key = coerce(lowerValue(arguments[0], map.key), map.key, arguments[0].pos, ("TCall(" + (map.featureId()) + "." + method + ":key)"));
			key = stabilizeFreshManagedString(key, arguments[0].pos, "typed-map-key");
			loweredArguments.push(key.id);
		}
		if (method == "set") {
			var value = coerce(lowerValue(arguments[1], map.value), map.value, arguments[1].pos, ("TCall(" + (map.featureId()) + ".set:value)"));
			value = stabilizeFreshManagedString(value, arguments[1].pos, "typed-map-value");
			value = stabilizeFreshManagedBytes(value, arguments[1].pos, "typed-map-value");
			value = stabilizeFreshManagedEnum(value, arguments[1].pos, "typed-map-value");
			value = stabilizeFreshManagedAggregate(value, arguments[1].pos, "typed-map-value");
			value = stabilizeFreshManagedOptional(value, arguments[1].pos, "typed-map-value");
			value = stabilizeFreshManagedArray(value, arguments[1].pos, "typed-map-value");
			loweredArguments.push(value.id);
		}
		final source = sourceSpan(expression.pos);
		if (iteratorMethod) {
			final resultMapping = bodyValueType(expression.t, expression.pos, ("TCall(" + (map.featureId()) + "." + method + ":result-type)"));
			final iterator = resultMapping.iteratorValue();
			if (iterator == null)
				return unsupported(expression, ("TCall(" + (map.featureId()) + "." + method + ":result-not-Iterator)"));
			final elementMatches = method == "iterator" ? typeKey(iterator.element.irType) == typeKey(map.value.irType) : method == "keys" ? typeKey(iterator.element.irType) == typeKey(map.key.irType) : true;
			if (!elementMatches)
				return unsupported(expression, ("TCall(" + (map.featureId()) + "." + method + ":element-type-mismatch)"));
			final result:HxcIRResult = {id: nextValueId(), type: resultMapping.irType};
			appendInstruction(result, IRIOCall({
				dispatch: IRCDRuntime(map.featureId(), runtimeMethod),
				arguments: loweredArguments,
				returnType: result.type,
				failure: managedArrayFailure()
			}), source, ("" + (map.featureId()) + "-" + method));
			registerValueTemporary(result.id, ("" + (map.featureId()) + "-" + method + "-result"));
			freshManagedIteratorValueIds.set(result.id, true);
			runtimeRequirements.push(new CBodyRuntimeRequirement(map.featureId(), runtimeMethod,
				("ordinary Haxe " + (map.featureId()) + "." + method + " snapshot"), source, expression.pos));
			return {id: result.id, type: result.type, mapping: resultMapping};
		}
		if (method == "copy") {
			final result:HxcIRResult = {id: nextValueId(), type: receiver.type};
			appendInstruction(result, IRIOCall({
				dispatch: IRCDRuntime(map.featureId(), "copy"),
				arguments: loweredArguments,
				returnType: result.type,
				failure: managedArrayFailure()
			}), source, ("" + (map.featureId()) + "-copy"));
			registerValueTemporary(result.id, ("" + (map.featureId()) + "-copy-result"));
			runtimeRequirements.push(new CBodyRuntimeRequirement(map.featureId(), "copy", ("ordinary Haxe " + (map.featureId()) + ".copy"), source,
				expression.pos));
			return {id: result.id, type: result.type, mapping: receiver.mapping};
		}
		if (method == "set" || method == "clear") {
			appendInstruction(null, IRIOCall({
				dispatch: IRCDRuntime(map.featureId(), method),
				arguments: loweredArguments,
				returnType: IRTVoid,
				failure: managedArrayFailure()
			}), source, ("" + (map.featureId()) + "-" + method));
			runtimeRequirements.push(new CBodyRuntimeRequirement(map.featureId(), method, ("ordinary Haxe " + (map.featureId()) + "." + method), source,
				expression.pos));
			return null;
		}
		final resultMapping = bodyValueType(expression.t, expression.pos, ("TCall(" + (map.featureId()) + "." + method + ":result-type)"));
		final result:HxcIRResult = {id: nextValueId(), type: resultMapping.irType};
		appendInstruction(result, IRIOCall({
			dispatch: IRCDRuntime(map.featureId(), method),
			arguments: loweredArguments,
			returnType: result.type,
			failure: managedArrayFailure()
		}), source, ("" + (map.featureId()) + "-" + method));
		registerValueTemporary(result.id, ("" + (map.featureId()) + "-" + method + "-result"));
		if (method == "get") {
			final optional = resultMapping.optionalValue();
			if (optional != null && optional.managedLifetime)
				freshManagedOptionalValueIds.set(result.id, true);
		}
		runtimeRequirements.push(new CBodyRuntimeRequirement(map.featureId(), method, ("ordinary Haxe " + (map.featureId()) + "." + method), source,
			expression.pos));
		return {id: result.id, type: result.type, mapping: resultMapping};
	}

	/** Return a prepared typed map only when one already-lowered local proves it. */
	function knownTypedMapExpressionMapping(expression:TypedExpr):Null<CBodyValueType> {
		final mapping = switch unwrapExpression(expression).expr {
			case TLocal(variable):
				final local = localTypesByCompilerId.get(variable.id);
				if (local != null) local else parameterValuesByCompilerId.get(variable.id)?.mapping;
			case _: null;
		};
		return mapping != null && mapping.typedMapValue() != null ? mapping : null;
	}

	/** Replace EnumValueMap's inlined standard cursor with one complete snapshot. */
	function lowerMapKeyValueIteratorConstruction(expression:TypedExpr, arguments:Array<TypedExpr>, expected:Null<CBodyValueType>):LoweredValue {
		if (arguments.length != 1) {
			// The scanner mistakes this iterator diagnostic prefix for a credential.
			final diagnostic = "TNew(MapKeyValueIterator:argument-count="; // gitleaks:allow
			return unsupported(expression, diagnostic + arguments.length + ",expected=1)");
		}
		final mapMapping = bodyValueType(arguments[0].t, arguments[0].pos, "TNew(MapKeyValueIterator:map-type)");
		final map = mapMapping.typedMapValue();
		if (map == null)
			return unsupported(arguments[0], "TNew(MapKeyValueIterator:map-not-admitted-typed-map)");
		final receiver = coerce(lowerValue(arguments[0], mapMapping), mapMapping, arguments[0].pos, "TNew(MapKeyValueIterator:map)");
		final resultMapping = bodyValueType(expression.t, expression.pos, "TNew(MapKeyValueIterator:result-type)");
		final iterator = resultMapping.iteratorValue();
		if (iterator == null)
			return unsupported(expression, "TNew(MapKeyValueIterator:result-not-standard-Iterator)");
		if (expected != null && typeKey(expected.irType) != typeKey(resultMapping.irType))
			return unsupported(expression, ("TNew(MapKeyValueIterator:expected-type-mismatch:" + expected.cSpelling + ")"));
		final result:HxcIRResult = {id: nextValueId(), type: resultMapping.irType};
		final source = sourceSpan(expression.pos);
		appendInstruction(result, IRIOCall({
			dispatch: IRCDRuntime(map.featureId(), "key-value-iterator"),
			arguments: [receiver.id],
			returnType: result.type,
			failure: managedArrayFailure()
		}), source, ("" + (map.featureId()) + "-key-value-iterator"));
		registerValueTemporary(result.id, ("" + (map.featureId()) + "-key-value-iterator-result"));
		freshManagedIteratorValueIds.set(result.id, true);
		runtimeRequirements.push(new CBodyRuntimeRequirement(map.featureId(), "key-value-iterator",
			("ordinary Haxe " + (map.featureId()) + ".keyValueIterator snapshot"), source, expression.pos));
		return {id: result.id, type: result.type, mapping: resultMapping};
	}

	/**
		Construct one live standard Array cursor without snapshotting its elements.

		The runtime retains the same Array container and reads its current length on
		each `hasNext` call. A later `push` is therefore visible, matching the pinned
		`ArrayIterator` classes. Key/value cursors use the exact generated pair layout
		but keep the same live Array and shared cursor ownership.
	**/
	function lowerArrayIteratorConstruction(expression:TypedExpr, classReference:Ref<ClassType>, arguments:Array<TypedExpr>,
			expected:Null<CBodyValueType>):LoweredValue {
		final kind = CBodyIteratorRecognition.arrayKind(classReference);
		if (kind == null)
			return unsupported(expression, "TNew(ArrayIterator:class-identity-lost)");
		if (arguments.length != 1)
			return unsupported(expression, ("TNew(ArrayIterator:argument-count=" + arguments.length + ",expected=1)"));
		final resultMapping = bodyValueType(expression.t, expression.pos, "TNew(ArrayIterator:result-type)");
		final iterator = resultMapping.iteratorValue();
		if (iterator == null)
			return unsupported(expression, "TNew(ArrayIterator:result-not-standard-Iterator)");
		if (expected != null && typeKey(expected.irType) != typeKey(resultMapping.irType))
			return unsupported(expression, ("TNew(ArrayIterator:expected-type-mismatch:" + expected.cSpelling + ")"));
		final arrayMapping = bodyValueType(arguments[0].t, arguments[0].pos, "TNew(ArrayIterator:Array-type)");
		final array = arrayMapping.arrayValue();
		if (array == null)
			return unsupported(arguments[0], "TNew(ArrayIterator:argument-not-Array)");
		if (array.managedByCollector)
			return unsupported(arguments[0], "TNew(ArrayIterator:collector-managed-Array-anchor-not-yet-admitted)");
		switch kind {
			case CBAIValues:
				if (typeKey(iterator.element.irType) != typeKey(array.element.irType))
					return unsupported(expression, "TNew(ArrayIterator:element-specialization-mismatch)");
			case CBAIKeyValues:
				final pair = iterator.element.aggregateValue();
				if (pair == null)
					return unsupported(expression, "TNew(ArrayKeyValueIterator:result-not-pair-record)");
				var keyField:Null<CPreparedBodyAggregateField> = null;
				var valueField:Null<CPreparedBodyAggregateField> = null;
				for (field in pair.fields) {
					if (field.name == "key")
						keyField = field;
					else if (field.name == "value")
						valueField = field;
				}
				final hasIntKey = keyField != null && typeKey(keyField.type.irType) == typeKey(IRTInt(32, true));
				final hasMatchingValue = valueField != null && typeKey(valueField.type.irType) == typeKey(array.element.irType);
				if (!hasIntKey || !hasMatchingValue)
					return unsupported(expression, "TNew(ArrayKeyValueIterator:pair-fields-mismatch)");
		}
		var receiver = coerce(lowerValue(arguments[0], arrayMapping), arrayMapping, arguments[0].pos, "TNew(ArrayIterator:Array)");
		receiver = stabilizeFreshManagedArray(receiver, arguments[0].pos, "array-iterator-anchor");
		final result:HxcIRResult = {id: nextValueId(), type: resultMapping.irType};
		final operation = kind == CBAIValues ? "create-array-values" : "create-array-key-values";
		final source = sourceSpan(expression.pos);
		appendInstruction(result, IRIOCall({
			dispatch: IRCDRuntime("iterator", operation),
			arguments: [receiver.id],
			returnType: result.type,
			failure: managedArrayFailure()
		}), source, 'iterator-$operation');
		registerValueTemporary(result.id, 'iterator-$operation-result');
		freshManagedIteratorValueIds.set(result.id, true);
		runtimeRequirements.push(new CBodyRuntimeRequirement("iterator", operation, "standard Haxe Array iterator with live shared Array identity", source,
			expression.pos));
		return {id: result.id, type: result.type, mapping: resultMapping};
	}

	/** Lower the two exact methods of a standard typed Iterator carrier. */
	function lowerIteratorCall(expression:TypedExpr, receiverExpression:TypedExpr, method:String, arguments:Array<TypedExpr>,
			receiverMapping:CBodyValueType):LoweredValue {
		if (method != "hasNext" && method != "next")
			return unsupported(expression, 'TCall(Iterator.$method:not-yet-admitted)');
		if (arguments.length != 0)
			return unsupported(expression, ("TCall(Iterator." + method + ":argument-count=" + arguments.length + ",expected=0)"));
		final iterator = receiverMapping.iteratorValue();
		if (iterator == null)
			return unsupported(receiverExpression, 'TCall(Iterator.$method:receiver-identity-lost)');
		var receiver = coerce(lowerValue(receiverExpression, receiverMapping), receiverMapping, receiverExpression.pos, 'TCall(Iterator.$method:receiver)');
		receiver = stabilizeFreshManagedIterator(receiver, receiverExpression.pos, 'iterator-$method-receiver');
		final resultMapping = method == "hasNext" ? bodyValueType(expression.t, expression.pos, "TCall(Iterator.hasNext:result-type)") : iterator.element;
		if (method == "hasNext" && resultMapping.irType != IRTBool)
			return unsupported(expression, "TCall(Iterator.hasNext:result-not-Bool)");
		final result:HxcIRResult = {id: nextValueId(), type: resultMapping.irType};
		final source = sourceSpan(expression.pos);
		appendInstruction(result, IRIOCall({
			dispatch: IRCDRuntime("iterator", method == "hasNext" ? "has-next" : "next"),
			arguments: [receiver.id],
			returnType: result.type,
			failure: managedArrayFailure()
		}), source, ("iterator-" + (method == "hasNext" ? "has-next" : "next")));
		registerValueTemporary(result.id, ("iterator-" + (method == "hasNext" ? "has-next" : "next") + "-result"));
		if (method == "next")
			markFreshArrayRemovalResult(result.id, resultMapping, "Iterator.next result");
		runtimeRequirements.push(new CBodyRuntimeRequirement("iterator", method == "hasNext" ? "has-next" : "next", 'standard Haxe Iterator.$method', source,
			expression.pos));
		return {id: result.id, type: result.type, mapping: resultMapping};
	}

	/**
		Lower the admitted ordinary Haxe String operations.

		`charAt`, `substr`, and `substring` return views into the receiver's
		immutable UTF-8 bytes instead of copying them. A view is a borrowed value:
		it is valid only while the receiver's storage stays alive. In programs with
		runtime-created Strings, `ownBorrowedStringResult` therefore retains that
		shared storage before the result can escape this call. Literal-only programs
		need no retain because compiler-owned literal bytes live for the whole process.

		The receiver and arguments are lowered from left to right, preserving Haxe
		evaluation order. Bounds remain signed Haxe `Int` values until the checked
		runtime applies the source-language rules. If evaluating the receiver
		creates a fresh managed String, a compiler local owns that value across the
		read-only runtime call and releases it on every later exit. Existing static
		or caller-owned receivers remain simple borrows and add no retain.
		`toString` is the checked identity of the same immutable receiver, so it
		adds no conversion, allocation, or ownership operation.
		`toLowerCase` instead delegates to the selected locale-independent case
		runtime and returns a fresh owner; it cannot share bytes because a mapping
		may change both their contents and their UTF-8 length.
	**/
	function lowerStringCall(expression:TypedExpr, access:reflaxe.c.lowering.CBodyDispatch.CBodyInstanceCallAccess, arguments:Array<TypedExpr>):LoweredValue {
		final method = access.field.get().name;
		if (method != "charAt" && method != "charCodeAt" && method != "indexOf" && method != "lastIndexOf" && method != "split" && method != "substr"
			&& method != "substring" && method != "toLowerCase" && method != "toString")
			return unsupported(expression, 'TCall(String.$method:not-yet-admitted)');
		final takesOptionalSecondArgument = method == "indexOf" || method == "lastIndexOf" || method == "substr" || method == "substring";
		final takesNoArguments = method == "toLowerCase" || method == "toString";
		final expectedArgumentCount = takesNoArguments ? "0" : takesOptionalSecondArgument ? "1-or-2" : "1";
		final validArgumentCount = if (takesNoArguments) arguments.length == 0 else if (takesOptionalSecondArgument) arguments.length >= 1
			&& arguments.length <= 2 else arguments.length == 1;
		if (!validArgumentCount)
			return unsupported(expression, ("TCall(String." + method + ":argument-count=" + arguments.length + ",expected=" + expectedArgumentCount + ")"));
		final receiverMapping = bodyValueType(access.receiver.t, access.receiver.pos, 'TCall(String.$method:receiver-type)');
		if (!isStringCarrier(receiverMapping.irType))
			return unsupported(access.receiver, 'TCall(String.$method:receiver-not-immutable-String-view)');
		var receiver = coerce(lowerValue(access.receiver, receiverMapping), receiverMapping, access.receiver.pos, 'TCall(String.$method:receiver)');
		receiver = stabilizeFreshManagedString(receiver, access.receiver.pos, 'string-$method-receiver');
		appendInstruction(null, IRIONullCheck(receiver.id, IRNCPCheckedAbort(Std.string(context.profile), Std.string(context.buildMode))),
			sourceSpan(access.receiver.pos), 'string-$method-receiver-null-check');
		if (method == "toString")
			return receiver;
		if (method == "toLowerCase")
			return lowerStringToLowerCase(expression, receiver);
		if (method == "indexOf" || method == "lastIndexOf")
			return lowerStringSearch(expression, receiver, arguments, method);
		if (method == "split")
			return lowerStringSplit(expression, receiver, arguments[0]);
		final loweredArguments = [receiver.id];
		for (index => argumentExpression in arguments) {
			final argumentMapping = bodyValueType(argumentExpression.t, argumentExpression.pos, 'TCall(String.$method:argument-$index-type)');
			if (typeKey(argumentMapping.irType) != typeKey(IRTInt(32, true)))
				return unsupported(argumentExpression, 'TCall(String.$method:argument-$index-requires-Haxe-Int)');
			loweredArguments.push(coerce(lowerValue(argumentExpression, argumentMapping), argumentMapping, argumentExpression.pos,
				'TCall(String.$method:argument-$index)').id);
		}
		final resultMapping = bodyValueType(expression.t, expression.pos, 'TCall(String.$method:result-type)');
		if ((method == "charAt" || method == "substr" || method == "substring")
			&& typeKey(resultMapping.irType) != typeKey(receiverMapping.irType))
			return unsupported(expression, 'TCall(String.$method:result-not-immutable-String-view)');
		final charCodeOptional = resultMapping.optionalValue();
		if (method == "charCodeAt" && (charCodeOptional == null || typeKey(charCodeOptional.payload.irType) != typeKey(IRTInt(32, true))))
			return unsupported(expression, "TCall(String.charCodeAt:result-not-Null-Int)");
		final source = sourceSpan(expression.pos);
		if (method == "substr" || method == "substring") {
			final hasEnd:HxcIRResult = {id: nextValueId(), type: IRTBool};
			appendInstruction(hasEnd, IRIOConstant(IRCBool(arguments.length == 2)), source, 'string-$method-has-second');
			loweredArguments.insert(2, hasEnd.id);
			if (arguments.length == 1) {
				final unusedEnd:HxcIRResult = {id: nextValueId(), type: IRTInt(32, true)};
				appendInstruction(unusedEnd, IRIOConstant(IRCInt("0")), source, 'string-$method-unused-second');
				loweredArguments.push(unusedEnd.id);
			}
		}
		final operation = switch method {
			case "charAt": "char-at";
			case "charCodeAt": "char-code-at";
			case "substr": "substr";
			case "substring": "substring";
			case _: throw new CBodyEmissionError('validated String method `$method` lost its runtime operation');
		};
		final result:HxcIRResult = {id: nextValueId(), type: resultMapping.irType};
		appendInstruction(result, IRIOCall({
			dispatch: IRCDRuntime("string-scalar", operation),
			arguments: loweredArguments,
			returnType: resultMapping.irType,
			failure: method == "substr" || method == "substring" ? managedArrayFailure() : null}), source, 'string-$operation');
		registerValueTemporary(result.id, 'string-$operation-result');
		runtimeRequirements.push(new CBodyRuntimeRequirement("string-scalar", operation, 'ordinary Haxe String.$method with Unicode-scalar indexing', source,
			expression.pos));
		final lowered:LoweredValue = {id: result.id, type: result.type, mapping: resultMapping};
		return method == "charAt"
			|| method == "substr"
			|| method == "substring" ? ownBorrowedStringResult(lowered, expression.pos, 'string-$operation') : lowered;
	}

	/** Convert one immutable receiver into a fresh Eval-compatible lowercase String. **/
	function lowerStringToLowerCase(expression:TypedExpr, receiver:LoweredValue):LoweredValue {
		final resultMapping = bodyValueType(expression.t, expression.pos, "TCall(String.toLowerCase:result-type)");
		if (resultMapping.irType != IRTManagedString)
			return unsupported(expression, "TCall(String.toLowerCase:requires-managed-String-plan)");
		final source = sourceSpan(expression.pos);
		final result:HxcIRResult = {id: nextValueId(), type: IRTManagedString};
		appendInstruction(result, IRIOCall({
			dispatch: IRCDRuntime("string-lower-case", "to-lower-case"),
			arguments: [receiver.id],
			returnType: IRTManagedString,
			failure: managedArrayFailure()
		}), source, "string-to-lower-case");
		registerValueTemporary(result.id, "string-to-lower-case-result");
		freshManagedStringValueIds.set(result.id, true);
		freshManagedStringValueRoles.set(result.id, "String.toLowerCase");
		runtimeRequirements.push(new CBodyRuntimeRequirement("string-lower-case", "to-lower-case",
			"ordinary Haxe String.toLowerCase with pinned Eval scalar mapping", source, expression.pos));
		return {id: result.id, type: result.type, mapping: resultMapping};
	}

	/**
		Lower forward or reverse String search without exposing UTF-8 byte offsets.

		The receiver and needle remain immutable String views. The checked runtime
		compares their canonical UTF-8 bytes only at scalar boundaries and reports
		a scalar index, so non-ASCII text and embedded NUL behave like the pinned
		Eval oracle. `indexOf` turns an omitted start into zero. `lastIndexOf`
		preserves omission with a Boolean because its default depends on both
		String lengths. A supplied start stays a signed Haxe `Int`; negative starts
		follow the pinned Eval target's observed behavior because the language API
		leaves that edge unspecified. A freshly created needle receives the same
		short-lived owner as a fresh receiver: the search borrows it, then cleanup
		releases it once. This avoids leaking nested expressions such as
		`text.indexOf(String.fromCharCode(code))`.
	**/
	function lowerStringSearch(expression:TypedExpr, receiver:LoweredValue, arguments:Array<TypedExpr>, method:String):LoweredValue {
		final operation = method == "indexOf" ? "index-of" : "last-index-of";
		final needleExpression = arguments[0];
		final needleMapping = bodyValueType(needleExpression.t, needleExpression.pos, 'TCall(String.$method:needle-type)');
		if (!isStringCarrier(needleMapping.irType))
			return unsupported(needleExpression, 'TCall(String.$method:needle-not-immutable-String-view)');
		var needle = coerce(lowerValue(needleExpression, needleMapping), needleMapping, needleExpression.pos, 'TCall(String.$method:needle)');
		needle = stabilizeFreshManagedString(needle, needleExpression.pos, 'string-$method-needle');
		appendInstruction(null, IRIONullCheck(needle.id, IRNCPCheckedAbort(Std.string(context.profile), Std.string(context.buildMode))),
			sourceSpan(needleExpression.pos), 'string-$operation-needle-null-check');
		final loweredArguments = [receiver.id, needle.id];
		if (method == "lastIndexOf") {
			final hasStart:HxcIRResult = {id: nextValueId(), type: IRTBool};
			appendInstruction(hasStart, IRIOConstant(IRCBool(arguments.length == 2)), sourceSpan(expression.pos), "string-last-index-of-has-start");
			loweredArguments.push(hasStart.id);
		}
		if (arguments.length == 2) {
			final startExpression = arguments[1];
			final startMapping = bodyValueType(startExpression.t, startExpression.pos, 'TCall(String.$method:start-type)');
			if (typeKey(startMapping.irType) != typeKey(IRTInt(32, true)))
				return unsupported(startExpression, 'TCall(String.$method:start-requires-Haxe-Int)');
			loweredArguments.push(coerce(lowerValue(startExpression, startMapping), startMapping, startExpression.pos, 'TCall(String.$method:start)').id);
		} else {
			final defaultStart:HxcIRResult = {id: nextValueId(), type: IRTInt(32, true)};
			appendInstruction(defaultStart, IRIOConstant(IRCInt("0")), sourceSpan(expression.pos), 'string-$operation-unused-or-default-start');
			loweredArguments.push(defaultStart.id);
		}
		final resultMapping = bodyValueType(expression.t, expression.pos, 'TCall(String.$method:result-type)');
		if (typeKey(resultMapping.irType) != typeKey(IRTInt(32, true)))
			return unsupported(expression, 'TCall(String.$method:result-requires-Haxe-Int)');
		final source = sourceSpan(expression.pos);
		final result:HxcIRResult = {id: nextValueId(), type: resultMapping.irType};
		appendInstruction(result, IRIOCall({
			dispatch: IRCDRuntime("string-scalar", operation),
			arguments: loweredArguments,
			returnType: resultMapping.irType,
			failure: managedArrayFailure()
		}), source, 'string-$operation');
		registerValueTemporary(result.id, 'string-$operation-result');
		runtimeRequirements.push(new CBodyRuntimeRequirement("string-scalar", operation, 'ordinary Haxe String.$method with Unicode-scalar search indices',
			source, expression.pos));
		return {id: result.id, type: result.type, mapping: resultMapping};
	}

	/**
		Build the managed `Array<String>` returned by ordinary Haxe `String.split`.

		The runtime produces borrowed slices into the receiver, while the existing
		element-specialized Array callbacks retain each slice's optional String
		owner. This keeps literals allocation-free and keeps runtime-created source
		bytes alive until the last returned part is released. The complete result
		is one fresh Array owner; a failed allocation or retain rolls back the
		partially constructed container before this call reports failure.

		A fresh delimiter is stabilized only for this call and released later;
		the returned Array elements retain the receiver whose bytes they actually
		view, not the delimiter used to find their boundaries.
	**/
	function lowerStringSplit(expression:TypedExpr, receiver:LoweredValue, delimiterExpression:TypedExpr):LoweredValue {
		final delimiterMapping = bodyValueType(delimiterExpression.t, delimiterExpression.pos, "TCall(String.split:delimiter-type)");
		if (!isStringCarrier(delimiterMapping.irType))
			return unsupported(delimiterExpression, "TCall(String.split:delimiter-not-immutable-String-view)");
		var delimiter = coerce(lowerValue(delimiterExpression, delimiterMapping), delimiterMapping, delimiterExpression.pos, "TCall(String.split:delimiter)");
		delimiter = stabilizeFreshManagedString(delimiter, delimiterExpression.pos, "string-split-delimiter");
		appendInstruction(null, IRIONullCheck(delimiter.id, IRNCPCheckedAbort(Std.string(context.profile), Std.string(context.buildMode))),
			sourceSpan(delimiterExpression.pos), "string-split-delimiter-null-check");
		final resultMapping = bodyValueType(expression.t, expression.pos, "TCall(String.split:result-type)");
		final array = resultMapping.arrayValue();
		if (array == null || array.managedByCollector || array.element.irType != IRTManagedString)
			return unsupported(expression, ("TCall(String.split:result-not-managed-Array-String:" + resultMapping.cSpelling + ")"));
		final source = sourceSpan(expression.pos);
		final result:HxcIRResult = {id: nextValueId(), type: resultMapping.irType};
		appendInstruction(result, IRIOCall({
			dispatch: IRCDRuntime("string-split", "split"),
			arguments: [receiver.id, delimiter.id],
			returnType: result.type,
			failure: managedArrayFailure()
		}), source, "string-split");
		registerValueTemporary(result.id, "string-split-result");
		freshManagedArrayValueIds.set(result.id, true);
		runtimeRequirements.push(new CBodyRuntimeRequirement("string-split", "split",
			"ordinary Haxe String.split with Unicode-scalar slices and managed Array ownership", source, expression.pos));
		return {id: result.id, type: result.type, mapping: resultMapping};
	}

	/** True for both literal-only and runtime-owned immutable String carriers. */
	static function isStringCarrier(type:HxcIRTypeRef):Bool
		return type == IRTString || type == IRTManagedString;

	/**
		Count valid UTF-8 scalars and return the checked Haxe `Int` length.

		Length only borrows its String receiver. When receiver evaluation creates a
		fresh managed value, `stabilizeFreshManagedString` gives that existing owner
		a compiler local so the runtime can read it and normal or failure cleanup can
		release it exactly once. Static and already-owned receivers add no lifetime
		work.
	**/
	function lowerStringLength(expression:TypedExpr, receiverExpression:TypedExpr):LoweredValue {
		final receiverMapping = bodyValueType(receiverExpression.t, receiverExpression.pos, "TField(String.length:receiver-type)");
		if (!isStringCarrier(receiverMapping.irType))
			return unsupported(receiverExpression, "TField(String.length:receiver-not-String)");
		var receiver = coerce(lowerValue(receiverExpression, receiverMapping), receiverMapping, receiverExpression.pos, "TField(String.length:receiver)");
		receiver = stabilizeFreshManagedString(receiver, receiverExpression.pos, "string-length-receiver");
		appendInstruction(null, IRIONullCheck(receiver.id, IRNCPCheckedAbort(Std.string(context.profile), Std.string(context.buildMode))),
			sourceSpan(receiverExpression.pos), "string-length-receiver-null-check");
		final resultMapping = bodyValueType(expression.t, expression.pos, "TField(String.length:result-type)");
		if (typeKey(resultMapping.irType) != typeKey(IRTInt(32, true)))
			return unsupported(expression, "TField(String.length:result-requires-Haxe-Int)");
		final source = sourceSpan(expression.pos);
		final result:HxcIRResult = {id: nextValueId(), type: resultMapping.irType};
		appendInstruction(result, IRIOCall({
			dispatch: IRCDRuntime("string-scalar", "length"),
			arguments: [receiver.id],
			returnType: resultMapping.irType,
			failure: managedArrayFailure()
		}), source, "string-length");
		registerValueTemporary(result.id, "string-length-result");
		runtimeRequirements.push(new CBodyRuntimeRequirement("string-scalar", "length", "ordinary Haxe String.length with Unicode-scalar indexing", source,
			expression.pos));
		return {id: result.id, type: result.type, mapping: resultMapping};
	}

	/** Read Bytes.length through the fixed-length shared binary owner. */
	function lowerManagedBytesLength(expression:TypedExpr, receiverExpression:TypedExpr):LoweredValue {
		final receiver = lowerManagedBytesReceiver(receiverExpression, "length");
		final mapping = bodyValueType(expression.t, expression.pos, "TField(Bytes.length:result-type)");
		final result:HxcIRResult = {id: nextValueId(), type: mapping.irType};
		final source = sourceSpan(expression.pos);
		appendInstruction(result, IRIOCall({
			dispatch: IRCDRuntime("bytes", "length"),
			arguments: [receiver.id],
			returnType: mapping.irType,
			failure: managedBytesFailure()
		}), source, "bytes-length");
		registerValueTemporary(result.id, "bytes-length-result");
		runtimeRequirements.push(new CBodyRuntimeRequirement("bytes", "length", "ordinary haxe.io.Bytes.length", source, expression.pos));
		return {id: result.id, type: result.type, mapping: mapping};
	}

	/**
		Construct one fresh Date from its canonical Float millisecond timestamp.

		The allocation uses the ordinary exact-root collector path. The private Haxe
		field remains outside the public API. Calendar and host-clock operations build
		on this same carrier without changing Date identity or exporting its layout.
	**/
	function lowerDateStaticCall(expression:TypedExpr, method:String, arguments:Array<TypedExpr>):LoweredValue {
		if (method != "fromTime")
			return lowerDateTimeRuntimeCall(expression, method, arguments);
		if (arguments.length != 1)
			return unsupported(expression, ("TCall(Date.fromTime:argument-count=" + arguments.length + ",expected=1)"));
		final resultMapping = bodyValueType(expression.t, expression.pos, "TCall(Date.fromTime:result-type)");
		final classValue = resultMapping.classValue();
		if (classValue == null || classValue.haxePath != "Date" || !classValue.managedByCollector)
			return unsupported(expression, "TCall(Date.fromTime:result-not-managed-Date)");
		final field = classValue.field("milliseconds");
		if (field == null)
			throw new CBodyEmissionError("compiler-owned Date layout lost its millisecond field");
		final timestamp = coerce(lowerValue(arguments[0], field.type), field.type, arguments[0].pos, "TCall(Date.fromTime:milliseconds)");
		final source = sourceSpan(expression.pos);
		final nonNullMapping = CBodyValueType.classReference(classValue, false);
		final allocated:HxcIRResult = {id: nextValueId(), type: nonNullMapping.irType};
		appendInstruction(allocated, IRIOAllocate(IRTInstance(classValue.instanceId), IRAShared, IRIRuntime("gc"), {
			kind: IRFAllocationFailure,
			target: IRFTAbort,
			arguments: [],
			cleanup: normalCleanupSteps()
		}), source, "date-allocate");
		runtimeRequirements.push(new CBodyRuntimeRequirement("gc", "allocation", "Date.fromTime fresh Date allocation", source, expression.pos));
		registerValueTemporary(allocated.id, "date-result");
		appendInstruction(null, IRIOStore(IRPField(IRPDereference(allocated.id), "milliseconds"), timestamp.id), source, "date-timestamp-store");
		return coerce({id: allocated.id, type: allocated.type, mapping: nonNullMapping}, resultMapping, expression.pos, "TCall(Date.fromTime:result)");
	}

	/** Lower four hosted clock and calendar services through one checked status/out ABI. */
	function lowerDateTimeRuntimeCall(expression:TypedExpr, method:String, arguments:Array<TypedExpr>):LoweredValue {
		final operation = switch method {
			case "timerStamp":
				if (arguments.length != 0)
					return unsupported(expression, ("TCall(haxe.Timer.stamp:argument-count=" + arguments.length + ",expected=0)"));
				"monotonic-seconds";
			case "wallMilliseconds":
				if (arguments.length != 0)
					return unsupported(expression, ("TCall(Date.wallMilliseconds:argument-count=" + arguments.length + ",expected=0)"));
				"wall-milliseconds";
			case "timezoneOffsetAt":
				if (arguments.length != 1)
					return unsupported(expression, ("TCall(Date.timezoneOffsetAt:argument-count=" + arguments.length + ",expected=1)"));
				"timezone-offset";
			case "localToMilliseconds":
				if (arguments.length != 6)
					return unsupported(expression, ("TCall(Date.localToMilliseconds:argument-count=" + arguments.length + ",expected=6)"));
				"local-to-milliseconds";
			case "fromString":
				return unsupported(expression, "TCall(Date.fromString:not-yet-admitted)");
			case _:
				return unsupported(expression, 'TCall(Date.$method:not-admitted)');
		};
		final argumentIds:Array<String> = [];
		for (index => argument in arguments) {
			final mapping = bodyValueType(argument.t, argument.pos, 'TCall(Date.$method:argument:$index)');
			final expected = operation == "timezone-offset" ? IRTFloat(64) : IRTInt(32, true);
			if (typeKey(mapping.irType) != typeKey(expected))
				return unsupported(argument, ("TCall(Date." + method + ":argument:" + index + ":type=" + mapping.cSpelling + ")"));
			argumentIds.push(coerce(lowerValue(argument, mapping), mapping, argument.pos, 'TCall(Date.$method:argument:$index)').id);
		}
		final resultMapping = bodyValueType(expression.t, expression.pos, 'TCall(Date.$method:result-type)');
		final expectedResult = operation == "timezone-offset" ? IRTInt(32, true) : IRTFloat(64);
		if (typeKey(resultMapping.irType) != typeKey(expectedResult))
			return unsupported(expression, ("TCall(Date." + method + ":result-type=" + resultMapping.cSpelling + ")"));
		final source = sourceSpan(expression.pos);
		final result:HxcIRResult = {id: nextValueId(), type: resultMapping.irType};
		appendInstruction(result, IRIOCall({
			dispatch: IRCDRuntime("date-time", operation),
			arguments: argumentIds,
			returnType: resultMapping.irType,
			failure: {
				kind: IRFNativeStatus,
				target: IRFTAbort,
				arguments: [],
				cleanup: []
			}
		}), source, 'date-time-$operation');
		registerValueTemporary(result.id, 'date-time-$operation-result');
		final requirementDescription = method == "timerStamp" ? "haxe.Timer.stamp monotonic service" : 'Date.$method hosted service';
		runtimeRequirements.push(new CBodyRuntimeRequirement("date-time", operation, requirementDescription, source, expression.pos));
		return {id: result.id, type: result.type, mapping: resultMapping};
	}

	/**
		Lower admitted `Bytes` constructors without entering class dispatch.

		`Bytes.ofString` copies a length-delimited UTF-8 view immediately; the new
		Bytes never points into or owns its source String. When evaluating that
		source creates a managed String, however, someone must still own the String
		until the fallible copy finishes. The existing String temporary protocol
		gives that one fresh owner a compiler local and releases it on every path
		that returns normally. The current native-status failure is a checked
		terminal abort, so it cannot resume with live state; a future recoverable
		policy would also need to carry this cleanup. Literal and already-borrowed
		Strings pass through without a retain or redundant owner.
	**/
	function lowerManagedBytesStaticCall(expression:TypedExpr, method:String, arguments:Array<TypedExpr>):LoweredValue {
		final mapping = bodyValueType(expression.t, expression.pos, 'TCall(Bytes.$method:result-type)');
		if (mapping.bytesValue() == null)
			return unsupported(expression, 'TCall(Bytes.$method:result-not-Bytes)');
		final loweredArguments:Array<String> = [];
		switch method {
			case "alloc":
				if (arguments.length != 1)
					return unsupported(expression, ("TCall(Bytes.alloc:argument-count=" + arguments.length + ")"));
				loweredArguments.push(lowerBytesIntArgument(arguments[0], "Bytes.alloc:length").id);
			case "ofString":
				if (arguments.length < 1 || arguments.length > 2)
					return unsupported(expression, ("TCall(Bytes.ofString:argument-count=" + arguments.length + ")"));
				if (arguments.length == 2 && !isNullExpression(arguments[1]))
					return unsupported(arguments[1], "TCall(Bytes.ofString:explicit-encoding-not-yet-admitted)");
				final sourceMapping = bodyValueType(arguments[0].t, arguments[0].pos, "TCall(Bytes.ofString:source-type)");
				if (sourceMapping.staticStringIdentity() == null)
					return unsupported(arguments[0], "TCall(Bytes.ofString:source-not-immutable-String-view)");
				var sourceValue = coerce(lowerValue(arguments[0], sourceMapping), sourceMapping, arguments[0].pos, "TCall(Bytes.ofString:source)");
				sourceValue = stabilizeFreshManagedString(sourceValue, arguments[0].pos, "bytes-of-string-source");
				appendInstruction(null, IRIONullCheck(sourceValue.id, IRNCPCheckedAbort(Std.string(context.profile), Std.string(context.buildMode))),
					sourceSpan(arguments[0].pos), "bytes-of-string-source-null-check");
				loweredArguments.push(sourceValue.id);
			case _:
				return unsupported(expression, 'TCall(Bytes.$method:not-yet-admitted)');
		}
		final operation = method == "alloc" ? "alloc" : "of-string-utf8";
		final source = sourceSpan(expression.pos);
		final result:HxcIRResult = {id: nextValueId(), type: mapping.irType};
		appendInstruction(result, IRIOCall({
			dispatch: IRCDRuntime("bytes", operation),
			arguments: loweredArguments,
			returnType: mapping.irType,
			failure: managedBytesFailure()
		}), source, 'bytes-$operation');
		registerValueTemporary(result.id, 'bytes-$operation-result');
		freshManagedBytesValueIds.set(result.id, true);
		runtimeRequirements.push(new CBodyRuntimeRequirement("bytes", operation, 'ordinary haxe.io.Bytes.$method', source, expression.pos));
		return {id: result.id, type: result.type, mapping: mapping};
	}

	/** Lower fixed-length byte operations through one typed runtime family. */
	function lowerManagedBytesCall(expression:TypedExpr, access:reflaxe.c.lowering.CBodyDispatch.CBodyInstanceCallAccess, arguments:Array<TypedExpr>,
			materializeResult:Bool):Null<LoweredValue> {
		final method = access.field.get().name;
		final receiver = lowerManagedBytesReceiver(access.receiver, method);
		if (method == "getString" || method == "toString" || method == "toHex")
			return lowerManagedBytesStringCall(expression, receiver, method, arguments);
		final loweredArguments:Array<String> = [receiver.id];
		var operation = method;
		switch method {
			case "get":
				if (arguments.length != 1)
					return unsupported(expression, ("TCall(Bytes.get:argument-count=" + arguments.length + ")"));
				loweredArguments.push(lowerBytesIntArgument(arguments[0], "Bytes.get:position").id);
			case "set":
				if (arguments.length != 2)
					return unsupported(expression, ("TCall(Bytes.set:argument-count=" + arguments.length + ")"));
				loweredArguments.push(lowerBytesIntArgument(arguments[0], "Bytes.set:position").id);
				loweredArguments.push(lowerBytesIntArgument(arguments[1], "Bytes.set:value").id);
			case "sub":
				if (arguments.length != 2)
					return unsupported(expression, ("TCall(Bytes.sub:argument-count=" + arguments.length + ")"));
				loweredArguments.push(lowerBytesIntArgument(arguments[0], "Bytes.sub:position").id);
				loweredArguments.push(lowerBytesIntArgument(arguments[1], "Bytes.sub:length").id);
			case "compare":
				if (arguments.length != 1)
					return unsupported(expression, ("TCall(Bytes.compare:argument-count=" + arguments.length + ")"));
				final otherMapping = bodyValueType(arguments[0].t, arguments[0].pos, "Bytes.compare:other-type");
				if (otherMapping.bytesValue() == null)
					return unsupported(arguments[0], "TCall(Bytes.compare:other-not-Bytes)");
				var other = coerce(lowerValue(arguments[0], otherMapping), otherMapping, arguments[0].pos, "Bytes.compare:other");
				other = stabilizeFreshManagedBytes(other, arguments[0].pos, "bytes-compare-argument");
				loweredArguments.push(other.id);
			case "blit":
				if (arguments.length != 4)
					return unsupported(expression, ("TCall(Bytes.blit:argument-count=" + arguments.length + ")"));
				loweredArguments.push(lowerBytesIntArgument(arguments[0], "Bytes.blit:destination-position").id);
				final sourceMapping = bodyValueType(arguments[1].t, arguments[1].pos, "Bytes.blit:source-type");
				if (sourceMapping.bytesValue() == null)
					return unsupported(arguments[1], "TCall(Bytes.blit:source-not-Bytes)");
				var sourceValue = coerce(lowerValue(arguments[1], sourceMapping), sourceMapping, arguments[1].pos, "Bytes.blit:source");
				sourceValue = stabilizeFreshManagedBytes(sourceValue, arguments[1].pos, "bytes-blit-source");
				loweredArguments.push(sourceValue.id);
				loweredArguments.push(lowerBytesIntArgument(arguments[2], "Bytes.blit:source-position").id);
				loweredArguments.push(lowerBytesIntArgument(arguments[3], "Bytes.blit:length").id);
			case "fill":
				if (arguments.length != 3)
					return unsupported(expression, ("TCall(Bytes.fill:argument-count=" + arguments.length + ")"));
				loweredArguments.push(lowerBytesIntArgument(arguments[0], "Bytes.fill:position").id);
				loweredArguments.push(lowerBytesIntArgument(arguments[1], "Bytes.fill:length").id);
				loweredArguments.push(lowerBytesIntArgument(arguments[2], "Bytes.fill:value").id);
			case _:
				return unsupported(expression, 'TCall(Bytes.$method:not-yet-admitted)');
		}
		final source = sourceSpan(expression.pos);
		final resultMapping = bodyValueType(expression.t, expression.pos, 'TCall(Bytes.$method:result-type)');
		if (resultMapping.irType == IRTVoid) {
			appendInstruction(null, IRIOCall({
				dispatch: IRCDRuntime("bytes", operation),
				arguments: loweredArguments,
				returnType: IRTVoid,
				failure: managedBytesFailure()
			}), source, 'bytes-$operation');
			runtimeRequirements.push(new CBodyRuntimeRequirement("bytes", operation, 'ordinary haxe.io.Bytes.$method', source, expression.pos));
			return null;
		}
		final result:HxcIRResult = {id: nextValueId(), type: resultMapping.irType};
		appendInstruction(result, IRIOCall({
			dispatch: IRCDRuntime("bytes", operation),
			arguments: loweredArguments,
			returnType: result.type,
			failure: managedBytesFailure()
		}), source, 'bytes-$operation');
		registerValueTemporary(result.id, 'bytes-$operation-result');
		if (resultMapping.bytesValue() != null)
			freshManagedBytesValueIds.set(result.id, true);
		runtimeRequirements.push(new CBodyRuntimeRequirement("bytes", operation, 'ordinary haxe.io.Bytes.$method', source, expression.pos));
		return {id: result.id, type: result.type, mapping: resultMapping};
	}

	/**
		Convert `Bytes` into a fresh immutable Haxe String.

		`Bytes` stores arbitrary mutable data, so this boundary cannot return a
		view into the original allocation. HxcIR records the receiver and exact
		byte range or hexadecimal operation. The selected `bytes-string` runtime
		validates or encodes it and publishes a separately owned String only after
		all checks succeed.
	**/
	function lowerManagedBytesStringCall(expression:TypedExpr, receiver:LoweredValue, method:String, arguments:Array<TypedExpr>):LoweredValue {
		final source = sourceSpan(expression.pos);
		final loweredArguments:Array<String> = [receiver.id];
		var operation = "get-string-utf8";
		if (method == "getString") {
			if (arguments.length < 2 || arguments.length > 3)
				return unsupported(expression, ("TCall(Bytes.getString:argument-count=" + arguments.length + ")"));
			if (arguments.length == 3 && !isNullExpression(arguments[2]) && !isUtf8Encoding(arguments[2]))
				return unsupported(arguments[2], "TCall(Bytes.getString:encoding-not-UTF8)");
			loweredArguments.push(lowerBytesIntArgument(arguments[0], "Bytes.getString:position").id);
			loweredArguments.push(lowerBytesIntArgument(arguments[1], "Bytes.getString:length").id);
		} else if (method == "toString") {
			if (arguments.length != 0)
				return unsupported(expression, ("TCall(Bytes.toString:argument-count=" + arguments.length + ")"));
			final zero:HxcIRResult = {id: nextValueId(), type: IRTInt(32, true)};
			appendInstruction(zero, IRIOConstant(IRCInt("0")), source, "bytes-to-string-position");
			final length:HxcIRResult = {id: nextValueId(), type: IRTInt(32, true)};
			appendInstruction(length, IRIOCall({
				dispatch: IRCDRuntime("bytes", "length"),
				arguments: [receiver.id],
				returnType: length.type,
				failure: managedArrayFailure()
			}), source, "bytes-to-string-length");
			registerValueTemporary(length.id, "bytes-to-string-length-result");
			runtimeRequirements.push(new CBodyRuntimeRequirement("bytes", "length", "ordinary haxe.io.Bytes.toString full byte range", source, expression.pos));
			loweredArguments.push(zero.id);
			loweredArguments.push(length.id);
		} else {
			if (arguments.length != 0)
				return unsupported(expression, 'TCall(Bytes.toHex:argument-count=${arguments.length})');
			operation = "to-hex";
		}
		final resultMapping = bodyValueType(expression.t, expression.pos, 'TCall(Bytes.$method:result-type)');
		if (resultMapping.irType != IRTManagedString)
			return unsupported(expression, ("TCall(Bytes." + method + ":result-requires-managed-String:" + resultMapping.cSpelling + ")"));
		final result:HxcIRResult = {id: nextValueId(), type: IRTManagedString};
		appendInstruction(result, IRIOCall({
			dispatch: IRCDRuntime("bytes-string", operation),
			arguments: loweredArguments,
			returnType: IRTManagedString,
			failure: managedArrayFailure()
		}), source, 'bytes-$operation');
		registerValueTemporary(result.id, 'bytes-$operation-result');
		freshManagedStringValueIds.set(result.id, true);
		freshManagedStringValueRoles.set(result.id, 'Bytes.$method result');
		final description = method == "toHex" ? "ordinary Haxe Bytes.toHex lowercase encoding" : 'ordinary Haxe Bytes.$method checked UTF-8 snapshot';
		runtimeRequirements.push(new CBodyRuntimeRequirement("bytes-string", operation, description, source, expression.pos));
		return {id: result.id, type: result.type, mapping: resultMapping};
	}

	/** True only for the exact portable UTF-8 member of `haxe.io.Encoding`. */
	static function isUtf8Encoding(expression:TypedExpr):Bool {
		return switch expression.expr {
			case TField(_, FEnum(reference, field)):
				final type = reference.get();
				type.pack.length == 2
				&& type.pack[0] == "haxe"
				&& type.pack[1] == "io"
				&& type.name == "Encoding"
				&& field.name == "UTF8";
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): isUtf8Encoding(inner);
			case _: false;
		};
	}

	function lowerManagedBytesReceiver(expression:TypedExpr, operation:String):LoweredValue {
		final mapping = bodyValueType(expression.t, expression.pos, 'Bytes.$operation:receiver-type');
		if (mapping.bytesValue() == null)
			return unsupported(expression, 'Bytes.$operation:receiver-not-Bytes');
		final receiver = coerce(lowerValue(expression, mapping), mapping, expression.pos, 'Bytes.$operation:receiver');
		return stabilizeFreshManagedBytes(receiver, expression.pos, 'bytes-$operation-receiver');
	}

	function lowerBytesIntArgument(expression:TypedExpr, role:String):LoweredValue {
		final mapping = bodyValueType(expression.t, expression.pos, role);
		switch mapping.irType {
			case IRTInt(32, true):
			case _:
				return unsupported(expression, '$role:requires-Haxe-Int');
		}
		return coerce(lowerValue(expression, mapping), mapping, expression.pos, role);
	}

	static function managedBytesFailure():HxcIRFailureEdge
		return {
			kind: IRFNativeStatus,
			target: IRFTAbort,
			arguments: [],
			cleanup: []
		};

	/** Abort before C observes text when String-to-C validation fails. */
	static function managedStringBorrowFailure():HxcIRFailureEdge
		return {
			kind: IRFNativeStatus,
			target: IRFTAbort,
			arguments: [],
			cleanup: []
		};

	function lowerInstanceCall(expression:TypedExpr, access:reflaxe.c.lowering.CBodyDispatch.CBodyInstanceCallAccess, argumentExpressions:Array<TypedExpr>,
			materializeResult:Bool):Null<LoweredValue> {
		final callCleanupDepth = normalCleanupActionIds.length;
		final callConstructionCount = constructedObjects.length;
		final declaration = CBodyDispatchCatalog.declaringClass(access.owner, access.field);
		final field = access.field.get();
		final baseTargetId = CBodyDispatchCatalog.methodIdForAccess(access.owner, access.field);
		final interfaceCall = declaration.get().isInterface;
		final closedOwnerArguments = access.ownerArguments.map(argument -> applyCurrentSpecialization(argument));
		if (!interfaceCall && declaration.get().params.length != closedOwnerArguments.length)
			return unsupported(expression,
				("TCall(instance:" + baseTargetId + ":owner-argument-count:" + closedOwnerArguments.length + "-for-" + (declaration.get()
					.params.length) + ")"));
		final ownerMapping = bodyValueType(interfaceCall ? access.receiver.t : TInst(declaration, closedOwnerArguments), access.receiver.pos,
			'TCall(instance:$baseTargetId:receiver-type)');
		if (!interfaceCall && ownerMapping.classValue() == null)
			return unsupported(expression, 'TCall(instance:$baseTargetId:receiver-not-concrete-class)');
		if (interfaceCall && ownerMapping.interfaceValue() == null)
			return unsupported(expression, 'TCall(instance:$baseTargetId:receiver-not-interface)');
		var receiver = if (CBodyDispatchCatalog.isSuperReceiver(access.receiver)) {
			final self = selfValue;
			self == null ? unsupported(access.receiver, 'TCall(super-method:outside-instance-method:$baseTargetId)') : self;
		} else {
			final construction = newExpression(access.receiver);
			construction == null ? lowerValue(access.receiver) : lowerConstructedReceiver(access.receiver, construction);
		};
		receiver = coerce(receiver, ownerMapping, access.receiver.pos, 'TCall(instance:$baseTargetId:receiver)');

		final callPlan = dispatch.graph.callFor(input.irId, sourceSpan(expression.pos));
		final plannedDirect = callPlan == null ? null : switch callPlan.kind {
			case CBDDirect(targetFunctionId, reason): {targetFunctionId: targetFunctionId, reason: reason};
			case CBDVirtual(_, _) | CBDInterface(_, _): null;
		};
		final directReason = interfaceCall ? null : plannedDirect == null ? CBodyDispatchCatalog.directReason(access.receiver, declaration,
			field) : plannedDirect.reason;
		final targetId = if (plannedDirect != null) {
			plannedDirect.targetFunctionId;
		} else if (directReason == null || declaration.get().params.length == 0 && field.params.length == 0) {
			baseTargetId;
		} else {
			final canonicalizer = new CGenericTypeCanonicalizer(context.profile);
			final ownerArguments = closedOwnerArguments.map(argument -> canonicalizer.normalize(argument, expression.pos, unsupportedAt,
				'TCall(instance-owner-specialization:$baseTargetId)'));
			final methodArguments = CGenericCallResolver.resolve(baseTargetId, field.type, field.params, access.calleeType,
				argumentExpressions.map(argument -> argument.t), input.specialization, context.profile, expression.pos, unsupportedAt)
				.arguments;
			new CResolvedGenericCall(baseTargetId, ownerArguments.concat(methodArguments)).instanceId();
		};
		final explicitMappings:Array<CBodyValueType> = [];
		final explicitBorrowedClasses:Array<Bool> = [];
		var returnMapping:CBodyValueType;
		var dispatchKind:HxcIRCallDispatch;
		var directTarget:Null<PreparedBodyFunction> = null;
		if (interfaceCall) {
			final interfaceValue = ownerMapping.interfaceValue();
			if (interfaceValue == null)
				return unsupported(expression, 'TCall(instance:$targetId:interface-identity-lost)');
			final slot = dispatch.slotForInterface(interfaceValue.instanceId, field.name);
			if (slot == null)
				return unsupported(expression, 'TCall(unavailable-interface-slot:$targetId)');
			for (mapping in slot.parameters) {
				explicitMappings.push(mapping);
				explicitBorrowedClasses.push(false);
			}
			returnMapping = slot.returnType;
			dispatchKind = IRCDInterface(interfaceValue.instanceId, slot.input.id, receiver.id);
		} else if (directReason != null) {
			directTarget = functionsById.get(targetId);
			if (directTarget == null)
				return unsupported(expression, 'TCall(unavailable-instance-target:$targetId)');
			if (directTarget.parameters.length == 0)
				throw new CBodyEmissionError('instance target `$targetId` lost its self parameter');
			for (index in 1...directTarget.parameters.length) {
				explicitMappings.push(directTarget.parameters[index].mapping);
				explicitBorrowedClasses.push(directTarget.parameters[index].borrowedReference);
			}
			returnMapping = directTarget.returnMapping;
			dispatchKind = IRCDDirect(targetId);
		} else {
			final slot = dispatch.slotForMethodId(targetId);
			if (slot == null)
				return unsupported(expression, 'TCall(unavailable-virtual-slot:$targetId)');
			final slotOwner = slot.ownerClass;
			if (slotOwner == null)
				return unsupported(expression, 'TCall(interface-slot-requires-interface-call-lowering:$targetId)');
			final slotReceiver = CBodyValueType.classReference(slotOwner, true);
			receiver = coerce(receiver, slotReceiver, access.receiver.pos, 'TCall(instance:$targetId:virtual-receiver)');
			for (mapping in slot.parameters) {
				explicitMappings.push(mapping);
				explicitBorrowedClasses.push(false);
			}
			returnMapping = slot.returnType;
			dispatchKind = IRCDVirtual(slot.input.id, receiver.id);
		}
		final checkedReceiverId = receiver.id;
		if (isNullableClassReference(receiver.type)) {
			appendInstruction(null, IRIONullCheck(receiver.id, IRNCPCheckedAbort(Std.string(context.profile), Std.string(context.buildMode))),
				sourceSpan(access.receiver.pos), "instance-call-null-check");
		}
		final effectiveArgumentExpressions = directTarget == null ? argumentExpressions : completeDirectCallArguments(expression, argumentExpressions,
			directTarget.parameters, 1, targetId, "instance-argument");
		if (effectiveArgumentExpressions.length != explicitMappings.length)
			return unsupported(expression,
				("TCall(instance-argument-count=" + effectiveArgumentExpressions.length + ",expected=" + explicitMappings.length + ",target=" + targetId +
					")"));
		final stagedReceiver = stageFlowValue(receiver, access.receiver, laterExpressionCreatesFlow(effectiveArgumentExpressions, -1),
			"instance-call-receiver");
		final stagedArguments:Array<StagedDirectCallArgument> = [];
		for (index in 0...effectiveArgumentExpressions.length) {
			final argument = effectiveArgumentExpressions[index];
			final directParameter = directTarget == null ? null : directTarget.parameters[index + 1];
			if (directParameter != null && directParameter.passing == PPMutableAggregateBorrow) {
				final pointerValueId = lowerMutableAggregateBorrowArgument(argument, directParameter, 'TCall(instance-argument:$index,target=$targetId)');
				stagedArguments.push(stageMutableAggregateBorrow(pointerValueId, directParameter.ir.type, argument,
					laterExpressionCreatesFlow(effectiveArgumentExpressions, index), 'instance-call-argument-$index'));
				continue;
			}
			if (referencesStackConstructedValue(argument) && !explicitBorrowedClasses[index])
				return unsupported(argument, 'TNew(stack-reference-escape:instance-call-argument:$index,target=$targetId)');
			var value = if (directTarget == null) {
				coerce(lowerValue(argument, explicitMappings[index]), explicitMappings[index], argument.pos,
					'TCall(instance-argument:$index,target=$targetId)');
			} else {
				lowerDirectCallArgument(argument, directTarget.parameters[index + 1], 'TCall(instance-argument:$index,target=$targetId)');
			}
			value = stabilizeFreshManagedString(value, argument.pos, 'instance-call-argument-$index');
			value = stabilizeFreshManagedBytes(value, argument.pos, 'instance-call-argument-$index');
			value = stabilizeFreshManagedEnum(value, argument.pos, 'instance-call-argument-$index');
			value = stabilizeFreshManagedAggregate(value, argument.pos, 'instance-call-argument-$index');
			value = stabilizeFreshManagedOptional(value, argument.pos, 'instance-call-argument-$index');
			value = stabilizeFreshManagedArray(value, argument.pos, 'instance-call-argument-$index');
			value = stabilizeFreshManagedStringMap(value, argument.pos, 'instance-call-argument-$index');
			value = stabilizeFreshManagedIntMap(value, argument.pos, 'instance-call-argument-$index');
			if (freshManagedArrayValueIds.exists(value.id))
				return unsupported(argument, 'TCall(fresh-managed-Array-argument-needs-owner:$index,target=$targetId)');
			if (freshManagedStringMapValueIds.exists(value.id))
				return unsupported(argument, 'TCall(fresh-managed-StringMap-argument-needs-owner:$index,target=$targetId)');
			if (!explicitBorrowedClasses[index])
				rejectOwnedClassBorrow(value, argument.pos, 'TCall(owned-class-borrow-escape:instance-call-argument:$index,target=$targetId)');
			stagedArguments.push(SDCAValue(stageFlowValue(value, argument, laterExpressionCreatesFlow(effectiveArgumentExpressions, index),
				'instance-call-argument-$index')));
		}
		receiver = restoreStagedLoweredValue(stagedReceiver, "instance-call-receiver-load");
		final explicitArguments = restoreDirectCallArguments(stagedArguments, "instance-call-argument");
		// Keep the early check above so a null receiver aborts before argument side
		// effects. If argument control flow reloads that receiver under a new HxcIR
		// identity, check the restored value too so the call has a local proof.
		if (isNullableClassReference(receiver.type) && receiver.id != checkedReceiverId) {
			appendInstruction(null, IRIONullCheck(receiver.id, IRNCPCheckedAbort(Std.string(context.profile), Std.string(context.buildMode))),
				sourceSpan(access.receiver.pos), "instance-call-restored-null-check");
		}
		dispatchKind = switch dispatchKind {
			case IRCDVirtual(slotId, _): IRCDVirtual(slotId, receiver.id);
			case IRCDInterface(interfaceTypeId, slotId, _): IRCDInterface(interfaceTypeId, slotId, receiver.id);
			case direct: direct;
		};
		final callArguments = directReason == null ? explicitArguments : [receiver.id].concat(explicitArguments);
		final borrowedSpanReturn = directTarget == null ? null : directTarget.borrowedSpanReturn;
		final source = sourceSpan(expression.pos);
		if (returnMapping.irType == IRTVoid) {
			final callInstruction = instruction(null, IRIOCall({
				dispatch: dispatchKind,
				arguments: callArguments,
				returnType: IRTVoid,
				failure: null,
				borrowedSpanReturn: null
			}), source, "instance-call");
			currentBlock.instructions.push(callInstruction);
			if (directReason != null)
				registerTailArguments(targetId, callInstruction.id, callArguments.length);
			if (constructedObjects.length > callConstructionCount)
				finishCallBoundedOwners(callCleanupDepth);
			return null;
		}
		final result:HxcIRResult = {id: nextValueId(), type: returnMapping.irType};
		final callInstruction = instruction(result, IRIOCall({
			dispatch: dispatchKind,
			arguments: callArguments,
			returnType: returnMapping.irType,
			failure: null,
			borrowedSpanReturn: borrowedSpanReturn
		}), source, "instance-call");
		currentBlock.instructions.push(callInstruction);
		if (directReason != null)
			registerTailArguments(targetId, callInstruction.id, callArguments.length);
		if (constructedObjects.length > callConstructionCount)
			finishCallBoundedOwners(callCleanupDepth);
		if (materializeResult) {
			final ordinal = temporaryOrdinal++;
			final request = new CSymbolRequest(CSKTemporary, input.declarationPath.split(".").concat([input.fieldName, "instance-call-result"]),
				CNSOrdinary(prepared.functionRequest.stableKey()), CSVInternal, null, [], [], ordinal);
			temporaryRequests.set(result.id, request);
		}
		if (borrowedSpanReturn != null) {
			final ordinal = temporaryOrdinal++;
			final lengthRequest = new CSymbolRequest(CSKTemporary,
				input.declarationPath.split(".").concat([input.fieldName, "instance-call-result", "length"]),
				CNSOrdinary(prepared.functionRequest.stableKey()), CSVInternal, null, [], [], ordinal);
			context.symbols.register(lengthRequest);
			spanLengthRequests.set(result.id, lengthRequest);
		}
		/*
		 * A stack-backed class result still borrows storage through a borrowed
		 * receiver and may not escape that receiver's scope. A collector-managed
		 * class result is different: the call result gets its own exact root, so
		 * returning `new Node(...)`, `this`, or one traced child is safe even when
		 * the method borrowed `this` for the duration of the call.
		 *
		 * Interface results remain borrowed here because their concrete storage
		 * policy is not carried by this call result yet.
		 */
		final returnedClass = returnMapping.classValue();
		if (borrowedReferenceValueIds.exists(receiver.id)
			&& ((returnedClass != null && !returnedClass.managedByCollector) || returnMapping.interfaceValue() != null))
			borrowedReferenceValueIds.set(result.id, true);
		markFreshCallResult(result.id, returnMapping, "instance-call-result");
		return {id: result.id, type: result.type, mapping: returnMapping};
	}

	/**
	 * Complete a compiler-known direct call with its declaration defaults.
	 *
	 * Haxe leaves omitted trailing arguments out of `TCall` for this target.
	 * C has fixed arity, so haxe.c appends the already typed declaration values
	 * before building HxcIR. This keeps the IR and generated C simple: every
	 * call has the full parameter list and needs no runtime "was this supplied?"
	 * test. A written `null` is already in `written`, so it is never confused
	 * with omission.
	 *
	 * Only direct calls use this helper. Virtual and interface dispatch do not
	 * yet carry the one proven declaration whose default owns the semantics.
	 */
	function completeDirectCallArguments(call:TypedExpr, written:Array<TypedExpr>, parameters:Array<PreparedParameter>, parameterOffset:Int, targetId:String,
			diagnosticRole:String):Array<TypedExpr> {
		final expected = parameters.length - parameterOffset;
		if (written.length > expected)
			return unsupported(call, ("TCall(" + diagnosticRole + "-count=" + written.length + ",expected=" + expected + ",target=" + targetId + ")"));
		final completed = written.copy();
		for (index in written.length...expected) {
			final defaultValue = parameters[index + parameterOffset].defaultValue;
			if (defaultValue == null)
				return unsupported(call, ("TCall(" + diagnosticRole + "-count=" + written.length + ",expected=" + expected + ",target=" + targetId + ")"));
			completed.push(defaultAtCallSite(defaultValue, call.pos));
		}
		return completed;
	}

	/** Preserve the typed default while attributing failures to the call that uses it. */
	static function defaultAtCallSite(value:TypedExpr, position:Position):TypedExpr
		return {expr: value.expr, t: value.t, pos: position};

	function lowerLiteralOutput(expression:TypedExpr, arguments:Array<TypedExpr>, operationId:String, surface:String, traceFormatting:Bool):Null<LoweredValue> {
		if (prepared.role != PBRFunction) {
			return unsupported(expression, 'TCall($surface:initializer-output-not-admitted)');
		}
		final expectedArguments = traceFormatting ? 2 : 1;
		if (arguments.length != expectedArguments) {
			return unsupported(expression, ("TCall(" + surface + ":argument-count=" + arguments.length + ",expected=" + expectedArguments + ")"));
		}
		final literal = stringLiteral(arguments[0]);
		if (literal == null) {
			return unsupported(arguments[0], 'TCall($surface:requires-String-literal)');
		}
		final source = sourceSpan(expression.pos);
		final output = traceFormatting ? traceOutput(literal, arguments[1], source) : literal;
		final byteLength = HxcUtf8.byteLength(output);
		if (byteLength == null) {
			return unsupported(arguments[0], 'TCall($surface:malformed-Unicode-literal)');
		}
		final literalResult:HxcIRResult = {id: nextValueId(), type: IRTString};
		appendInstruction(literalResult, IRIOConstant(IRCString(output, byteLength)), source, "string-literal");
		runtimeRequirements.push(new CBodyRuntimeRequirement("string-literal", "static-value", surface, source, expression.pos, "direct-string-value"));
		appendInstruction(null, IRIOCall({
			dispatch: IRCDRuntime("io", operationId),
			arguments: [literalResult.id],
			returnType: IRTVoid,
			failure: {
				kind: IRFNativeStatus,
				target: IRFTAbort,
				arguments: [],
				cleanup: []
			}
		}), source, "hosted-output");
		runtimeRequirements.push(new CBodyRuntimeRequirement("io", operationId, surface, source, expression.pos, "hosted-output"));
		return null;
	}

	/**
	 * Print one String, Int, Bool, or Float through the hosted output service.
	 *
	 * Literal calls keep their allocation-free HxcIR operation and byte-identical
	 * generated C. A runtime String is evaluated exactly once, then borrowed by
	 * `hxc_io_println` for the duration of that call. If the expression created a
	 * fresh String, a compiler-owned local keeps its bytes alive and releases the
	 * owner on both the successful continuation and the output-failure abort edge.
	 *
	 * Concrete scalars reuse the typed `Std.string` formatter before output.
	 * A conditional with String branches retains that concrete contract even
	 * when Haxe gives its join the callee's Dynamic parameter type. Other Dynamic
	 * expressions and unsupported formatting categories still fail before emission.
	 */
	function lowerSysPrintln(expression:TypedExpr, arguments:Array<TypedExpr>):Null<LoweredValue> {
		if (arguments.length == 1 && stringLiteral(arguments[0]) != null)
			return lowerLiteralOutput(expression, arguments, "sys-println-literal", "Sys.println(String literal)", false);
		if (prepared.role != PBRFunction)
			return unsupported(expression, "TCall(Sys.println(String):initializer-output-not-admitted)");
		if (arguments.length != 1)
			return unsupported(expression, ("TCall(Sys.println(String):argument-count=" + arguments.length + ",expected=1)"));
		final stringType = Context.getType("String");
		final argumentType = isConcreteStringSelection(arguments[0]) ? stringType : arguments[0].t;
		final mapping = bodyValueType(argumentType, arguments[0].pos, "TCall(Sys.println:argument-type)");
		switch mapping.irType {
			case IRTString | IRTManagedString | IRTBool | IRTInt(32, true) | IRTInt(64, false) | IRTFloat(64):
			case _:
				return unsupported(arguments[0], "TCall(Sys.println:format-not-yet-admitted:" + mapping.cSpelling + ")");
		}
		final cleanupDepth = normalCleanupActionIds.length;
		final resultMapping = bodyValueType(stringType, expression.pos, "TCall(Sys.println:formatted-type)");
		var value = lowerStdStringValue(arguments[0], mapping, resultMapping, "TCall(Sys.println)");
		value = stabilizeFreshManagedString(value, arguments[0].pos, "sys-println-string-argument");
		final source = sourceSpan(expression.pos);
		appendInstruction(null, IRIOCall({
			dispatch: IRCDRuntime("io", "sys-println-string"),
			arguments: [value.id],
			returnType: IRTVoid,
			failure: {
				kind: IRFNativeStatus,
				target: IRFTAbort,
				arguments: [],
				cleanup: normalCleanupSteps()
			}
		}), source, "hosted-output");
		runtimeRequirements.push(new CBodyRuntimeRequirement("io", "sys-println-string", "Sys.println(String)", source, expression.pos, "hosted-output"));
		finishCallBoundedOwners(cleanupDepth);
		return null;
	}

	/**
	 * Recover only String-valued branches from a contextually Dynamic selection.
	 * The standard Dynamic parameter can erase the join type while both branches
	 * remain typed Strings. Inspect those types without evaluating either branch;
	 * the normal conditional lowering still owns selection, order, and cleanup.
	 * Casts and actual Dynamic values provide no such proof and remain rejected.
	 */
	static function isConcreteStringSelection(expression:TypedExpr):Bool {
		if (CBodyAggregateRegistry.staticStringIdentity(expression.t) != null)
			return true;
		return switch expression.expr {
			case TParenthesis(inner) | TMeta(_, inner): isConcreteStringSelection(inner);
			case TBlock(expressions): expressions.length > 0 && isConcreteStringSelection(expressions[expressions.length - 1]);
			case TIf(_, whenTrue, whenFalse): whenFalse != null && isConcreteStringSelection(whenTrue) && isConcreteStringSelection(whenFalse);
			case _: false;
		};
	}

	function traceOutput(literal:String, infoExpression:TypedExpr, source:HxcSourceSpan):String {
		final info = unwrapExpression(infoExpression);
		return switch info.expr {
			case TConst(TNull): literal;
			case TObjectDecl(fields):
				if (!isDefaultTraceInfo(fields, source)) {
					unsupported(infoExpression, "TCall(trace(String literal):custom-position-info-not-admitted)");
				}
				("" + source.file + ":" + source.startLine + ": " + literal);
			case _:
				unsupported(infoExpression, ("TCall(trace(String literal):position-info=" + (nodeName(infoExpression)) + ")"));
		};
	}

	function isDefaultTraceInfo(fields:Array<{name:String, expr:TypedExpr}>, source:HxcSourceSpan):Bool {
		if (fields.length != 4) {
			return false;
		}
		var fileMatches = false;
		var lineMatches = false;
		var classMatches = false;
		var methodMatches = false;
		var unknownField = false;
		for (field in fields) {
			switch field.name {
				case "fileName":
					final injectedFile = stringLiteral(field.expr);
					if (injectedFile != null) {
						final normalized = StringTools.replace(injectedFile, "\\", "/");
						fileMatches = normalized == source.file || StringTools.endsWith(normalized, "/" + source.file);
					}
				case "lineNumber":
					lineMatches = switch unwrapExpression(field.expr).expr {
						case TConst(TInt(value)): value == source.startLine;
						case _: false;
					};
				case "className":
					classMatches = stringLiteral(field.expr) == input.declarationPath;
				case "methodName":
					methodMatches = stringLiteral(field.expr) == input.fieldName;
				case _:
					unknownField = true;
			}
		}
		return fileMatches && lineMatches && classMatches && methodMatches && !unknownField;
	}

	static function stringLiteral(expression:TypedExpr):Null<String> {
		return switch expression.expr {
			case TConst(TString(value)): value;
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): stringLiteral(inner);
			case _: null;
		};
	}

	static function isSysPrintln(callee:TypedExpr):Bool
		return isStaticMethod(callee, "", "Sys", "println");

	static function isEnumConstructorExpression(expression:TypedExpr):Bool {
		return switch expression.expr {
			case TField(_, FEnum(_, _)): true;
			case TCall(callee, _): enumConstructor(callee) != null;
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): isEnumConstructorExpression(inner);
			case _: false;
		};
	}

	static function enumConstructor(callee:TypedExpr):Null<EnumConstructorAccess> {
		return switch callee.expr {
			case TField(_, FEnum(reference, field)): {reference: reference, field: field};
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): enumConstructor(inner);
			case _: null;
		};
	}

	static function isFunctionType(type:Type):Bool {
		return switch TypeTools.follow(type) {
			case TFun(_, _): true;
			case _: false;
		};
	}

	static function isDirectStaticFunctionExpression(expression:TypedExpr):Bool {
		return switch expression.expr {
			case TField(_, FStatic(_, _)): true;
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): isDirectStaticFunctionExpression(inner);
			case _: false;
		};
	}

	static function isHaxeLogTrace(callee:TypedExpr):Bool
		return isStaticMethod(callee, "haxe", "Log", "trace");

	static function coreBytesStaticMethod(callee:TypedExpr):Null<String> {
		return switch unwrapExpression(callee).expr {
			case TField(_, FStatic(classReference, fieldReference)) if (CBodyBytesRecognition.isCoreBytes(classReference)):
				fieldReference.get().name;
			case _: null;
		};
	}

	/** Recover the exact static Date operation selected by Haxe typing. */
	static function coreDateStaticMethod(callee:TypedExpr):Null<String> {
		return switch unwrapExpression(callee).expr {
			case TField(_, FStatic(classReference, fieldReference)) if (CBodyDateRecognition.isCoreDate(classReference)):
				final name = fieldReference.get().name;
				switch name {
					case "fromTime" | "fromString": name;
					case _: null;
				}
			case _: null;
		};
	}

	/** Recover one exact private Date host-service operation. */
	static function dateHostStaticMethod(callee:TypedExpr):Null<String> {
		return switch unwrapExpression(callee).expr {
			case TField(_, FStatic(classReference, fieldReference)) if (CBodyDateRecognition.isDateHost(classReference)):
				final name = fieldReference.get().name;
				switch name {
					case "localToMilliseconds" | "timezoneOffsetAt" | "wallMilliseconds": name;
					case _: null;
				}
			case _: null;
		};
	}

	/** Recognize the one admitted haxe.Timer operation by exact owner identity. */
	static function isCoreTimerStamp(callee:TypedExpr):Bool {
		return switch unwrapExpression(callee).expr {
			case TField(_, FStatic(classReference, fieldReference)): CBodyDateRecognition.isCoreTimer(classReference) && fieldReference.get()
					.name == "stamp";
			case _: false;
		};
	}

	static function isNullExpression(expression:TypedExpr):Bool {
		return switch unwrapExpression(expression).expr {
			case TConst(TNull): true;
			case _: false;
		};
	}

	static function integerConversionMode(callee:TypedExpr):Null<IntegerConversionMode> {
		if (isStaticMethod(callee, "c", "IntConvert", "exact")) {
			return ICExact;
		}
		return isStaticMethod(callee, "c", "IntConvert", "modulo") ? ICModulo : null;
	}

	static function float32ConversionMode(callee:TypedExpr):Null<Float32ConversionMode> {
		if (isAbstractMethod(callee, "c.Float32", "fromFloat")) {
			return FCNarrow;
		}
		return isAbstractMethod(callee, "c.Float32", "toFloat") ? FCWiden : null;
	}

	static function isStaticMethod(callee:TypedExpr, ownerPackage:String, ownerName:String, fieldName:String):Bool {
		return switch callee.expr {
			case TField(_, FStatic(classReference, fieldReference)): final owner = classReference.get(); owner.pack.join(".") == ownerPackage && owner.name == ownerName && fieldReference.get()
					.name == fieldName;
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): isStaticMethod(inner, ownerPackage, ownerName, fieldName);
			case _: false;
		};
	}

	function isStdInt(callee:TypedExpr):Bool {
		return switch callee.expr {
			case TField(_, FStatic(classReference, fieldReference)): final owner = classReference.get(); owner.pack.length == 0 && owner.name == "Std" && fieldReference.get()
					.name == "int";
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): isStdInt(inner);
			case _: false;
		};
	}

	/**
		Lower statically known `Std.string` inputs without Dynamic boxing.

		The public Haxe signature accepts `Dynamic`, but the typed call still
		retains the concrete source type. haxe.c uses that fact to select a narrow
		typed operation: `Bool` chooses one of two immutable spellings, `Int`
		formats through the checked String runtime, `Float` uses the hosted
		round-trip formatter, and an input already typed as
		`String` is returned unchanged. The String identity case emits no HxcIR
		conversion and allocates no new text; keeping the same value ID also keeps
		its existing borrowed-or-fresh ownership fact available to the surrounding
		store, return, or consumer. Other source types keep failing here until their
		representation and conversion semantics are proven.
	**/
	function lowerStdString(expression:TypedExpr, arguments:Array<TypedExpr>):LoweredValue {
		if (arguments.length != 1)
			return unsupported(expression, ("TCall(Std.string:argument-count=" + arguments.length + ")"));
		final argumentMapping = bodyValueType(arguments[0].t, arguments[0].pos, "TCall(Std.string:argument-type)");
		final resultMapping = bodyValueType(expression.t, expression.pos, "TCall(Std.string:result-type)");
		if (resultMapping.staticStringIdentity() == null)
			return unsupported(expression, ("TCall(Std.string:result-not-String:" + resultMapping.cSpelling + ")"));
		return lowerStdStringValue(arguments[0], argumentMapping, resultMapping, "TCall(Std.string)");
	}

	/** Lower one statically known `Std.string` source without Dynamic boxing. */
	function lowerStdStringValue(expression:TypedExpr, argumentMapping:CBodyValueType, resultMapping:CBodyValueType, role:String):LoweredValue {
		final source = sourceSpan(expression.pos);
		return switch argumentMapping.irType {
			case IRTString | IRTManagedString:
				coerce(lowerValue(expression, argumentMapping), resultMapping, expression.pos, '$role:String-identity');
			case IRTBool:
				final argument = coerce(lowerValue(expression, argumentMapping), argumentMapping, expression.pos, '$role:argument');
				final result:HxcIRResult = {id: nextValueId(), type: resultMapping.irType};
				appendInstruction(result, IRIOUnary("haxe.std.string.bool", argument.id, IRIStatic), source, "std-string-bool");
				{id: result.id, type: result.type, mapping: resultMapping};
			case IRTInt(32, true):
				if (resultMapping.irType != IRTManagedString)
					unsupported(expression, 'TCall(Std.string:Int-result-requires-managed-String-plan)');
				final argument = coerce(lowerValue(expression, argumentMapping), argumentMapping, expression.pos, '$role:argument');
				final result:HxcIRResult = {id: nextValueId(), type: IRTManagedString};
				appendInstruction(result, IRIOCall({
					dispatch: IRCDRuntime("string", "from-int"),
					arguments: [argument.id],
					returnType: IRTManagedString,
					failure: managedArrayFailure()
				}), source, "std-string-int");
				registerValueTemporary(result.id, "std-string-int-result");
				freshManagedStringValueIds.set(result.id, true);
				freshManagedStringValueRoles.set(result.id, role);
				runtimeRequirements.push(new CBodyRuntimeRequirement("string", "from-int", "ordinary Haxe Std.string(Int)", source, expression.pos));
				{id: result.id, type: result.type, mapping: resultMapping};
			case IRTInt(64, false):
				if (resultMapping.irType != IRTManagedString)
					unsupported(expression, 'TCall(Std.string:UInt64-result-requires-managed-String-plan)');
				final argument = coerce(lowerValue(expression, argumentMapping), argumentMapping, expression.pos, '$role:argument');
				final result:HxcIRResult = {id: nextValueId(), type: IRTManagedString};
				appendInstruction(result, IRIOCall({
					dispatch: IRCDRuntime("string", "from-uint64"),
					arguments: [argument.id],
					returnType: IRTManagedString,
					failure: managedArrayFailure()
				}), source, "std-string-uint64");
				registerValueTemporary(result.id, "std-string-uint64-result");
				freshManagedStringValueIds.set(result.id, true);
				freshManagedStringValueRoles.set(result.id, role);
				runtimeRequirements.push(new CBodyRuntimeRequirement("string", "from-uint64", "ordinary Haxe Std.string(c.UInt64)", source, expression.pos));
				{id: result.id, type: result.type, mapping: resultMapping};
			case IRTFloat(64):
				if (resultMapping.irType != IRTManagedString)
					unsupported(expression, 'TCall(Std.string:Float-result-requires-managed-String-plan)');
				final argument = coerce(lowerValue(expression, argumentMapping), argumentMapping, expression.pos, '$role:argument');
				final result:HxcIRResult = {id: nextValueId(), type: IRTManagedString};
				appendInstruction(result, IRIOCall({
					dispatch: IRCDRuntime("string-float", "from-float"),
					arguments: [argument.id],
					returnType: IRTManagedString,
					failure: managedArrayFailure()
				}), source, "std-string-float");
				registerValueTemporary(result.id, "std-string-float-result");
				freshManagedStringValueIds.set(result.id, true);
				freshManagedStringValueRoles.set(result.id, role);
				runtimeRequirements.push(new CBodyRuntimeRequirement("string-float", "from-float", "ordinary Haxe Std.string(Float)", source, expression.pos));
				{id: result.id, type: result.type, mapping: resultMapping};
			case _:
				final enumValue = argumentMapping.enumValue();
				if (enumValue != null) lowerFieldlessEnumString(expression, argumentMapping, resultMapping, enumValue, role); else {
					final classValue = argumentMapping.classValue();
					classValue == null ? unsupported(expression,
						("TCall(Std.string:source-not-yet-admitted:" + argumentMapping.cSpelling + ")")) : lowerDefaultClassString(expression,
						argumentMapping, resultMapping, classValue, role);
				}
		};
	}

	/**
		Format one exact enum when every constructor is fieldless.

		Eval spells a fieldless enum value as its active constructor name. HxcIR
		keeps that choice nominal: one checked tag test selects one compiler-owned
		String literal. Payload enums remain unsupported until their recursive
		parentheses, separators, and payload conversions have complete evidence.
	**/
	function lowerFieldlessEnumString(expression:TypedExpr, argumentMapping:CBodyValueType, resultMapping:CBodyValueType, enumValue:CPreparedBodyEnumInstance,
			role:String):LoweredValue {
		for (tagCase in enumValue.cases)
			if (tagCase.payload.length != 0)
				return unsupported(expression, ("TCall(Std.string:enum-payload-not-yet-admitted:" + enumValue.haxePath + "." + tagCase.name + ")"));
		if (enumValue.cases.length == 0)
			return unsupported(expression, ("TCall(Std.string:enum-has-no-constructors:" + enumValue.haxePath + ")"));
		if (resultMapping.irType != IRTString && resultMapping.irType != IRTManagedString)
			return unsupported(expression, ("TCall(Std.string:enum-result-not-String:" + resultMapping.cSpelling + ")"));

		final source = sourceSpan(expression.pos);
		final argument = coerce(lowerValue(expression, argumentMapping), argumentMapping, expression.pos, '$role:enum-argument');
		final managedResult = resultMapping.irType == IRTManagedString;
		final resultLocalId = if (managedResult) {
			final localId = declareFlowLocal(resultMapping, source, "std-string-enum-managed-result");
			appendInstruction(null, IRIODeclareManagedCarrier(IRPLocal(localId), IRIRuntime("string")), source, "std-string-enum-managed-result-declare");
			localId;
		} else {
			final localId = declareFlowLocal(resultMapping, source, "std-string-enum-result");
			appendInstruction(null, IRIODeclareUninitialized(IRPLocal(localId)), source, "std-string-enum-result-declare");
			localId;
		};
		final dispatchBlock = currentBlock;
		final caseBlocks = [
			for (index in 0...enumValue.cases.length)
				createGeneratedBlock('std-string-enum-case-$index', source)
		];
		final joinBlock = createGeneratedBlock("std-string-enum-join", source);

		for (index in 0...enumValue.cases.length) {
			currentBlock = caseBlocks[index];
			final tagCase = enumValue.cases[index];
			storeDefaultClassStringResult(resultLocalId,
				compilerStringLiteral(tagCase.name, resultMapping, expression.pos, ("std-string-enum-" + tagCase.name + "-literal")), resultMapping,
				managedResult, source, expression.pos, ("std-string-enum-" + tagCase.name));
			currentBlock.terminator = {kind: IRTJump(edge(joinBlock.id)), source: source};
		}

		currentBlock = dispatchBlock;
		for (index in 0...enumValue.cases.length - 1) {
			final matched:HxcIRResult = {id: nextValueId(), type: IRTBool};
			appendInstruction(matched, IRIOMatchTag(argument.id, enumValue.cases[index].name), source, 'std-string-enum-match-$index');
			final nextBlock = createGeneratedBlock(("std-string-enum-next-" + (index + 1)), source);
			currentBlock.terminator = {kind: IRTBranch(matched.id, edge(caseBlocks[index].id), edge(nextBlock.id)), source: source};
			currentBlock = nextBlock;
		}
		currentBlock.terminator = {kind: IRTJump(edge(caseBlocks[caseBlocks.length - 1].id)), source: source};

		currentBlock = joinBlock;
		if (!managedResult)
			return loadPlace({place: IRPLocal(resultLocalId), mapping: resultMapping, mutable: true}, expression.pos, "std-string-enum-result-load");
		final result:HxcIRResult = {id: nextValueId(), type: IRTManagedString};
		appendInstruction(result, IRIOMoveManagedCarrier(IRPLocal(resultLocalId)), source, "std-string-enum-managed-result-move");
		registerValueTemporary(result.id, "std-string-enum-managed-result");
		freshManagedStringValueIds.set(result.id, true);
		freshManagedStringValueRoles.set(result.id, role);
		return {id: result.id, type: result.type, mapping: resultMapping};
	}

	/**
		Format one exact final class that keeps Haxe's default object spelling.

		Haxe prints a null reference as `null`; otherwise a class without its own
		`toString` prints its package-qualified class path. The reference is
		evaluated once, compared with null through the existing typed identity
		operation, and then each static spelling enters the normal String ownership
		join. Non-final classes and any class hierarchy that defines `toString`
		remain unsupported because their runtime value can require method dispatch.
	**/
	function lowerDefaultClassString(expression:TypedExpr, argumentMapping:CBodyValueType, resultMapping:CBodyValueType, classValue:CPreparedBodyClass,
			role:String):LoweredValue {
		final reference = exactStdStringClass(expression.t);
		if (reference == null)
			return unsupported(expression, ("TCall(Std.string:class-source-not-exact:" + argumentMapping.cSpelling + ")"));
		final definition = reference.get();
		if (!definition.isFinal)
			return unsupported(expression, ("TCall(Std.string:class-requires-final-type:" + classValue.haxePath + ")"));
		if (classHierarchyDefinesToString(reference))
			return unsupported(expression, ("TCall(Std.string:class-custom-toString-requires-dispatch:" + classValue.haxePath + ")"));
		if (resultMapping.irType != IRTString && resultMapping.irType != IRTManagedString)
			return unsupported(expression, ("TCall(Std.string:class-result-not-String:" + resultMapping.cSpelling + ")"));

		final source = sourceSpan(expression.pos);
		final argument = coerce(lowerValue(expression, argumentMapping), argumentMapping, expression.pos, '$role:class-argument');
		final nullValue:HxcIRResult = {id: nextValueId(), type: argumentMapping.irType};
		appendInstruction(nullValue, IRIOConstant(IRCNull), source, "std-string-class-null");
		final boolMapping = bodyValueType(Context.getType("Bool"), expression.pos, "TCall(Std.string:class-null-result)");
		if (boolMapping.irType != IRTBool)
			return unsupported(expression, ("TCall(Std.string:class-null-result-not-Bool:" + boolMapping.cSpelling + ")"));
		final isNull:HxcIRResult = {id: nextValueId(), type: IRTBool};
		appendInstruction(isNull, IRIOBinary("haxe.class-reference.equal", argument.id, nullValue.id, IRIStatic), source, "std-string-class-null-test");

		final managedResult = resultMapping.irType == IRTManagedString;
		final resultLocalId = if (managedResult) {
			final localId = declareFlowLocal(resultMapping, source, "std-string-class-managed-result");
			appendInstruction(null, IRIODeclareManagedCarrier(IRPLocal(localId), IRIRuntime("string")), source, "std-string-class-managed-result-declare");
			localId;
		} else {
			final localId = declareFlowLocal(resultMapping, source, "std-string-class-result");
			appendInstruction(null, IRIODeclareUninitialized(IRPLocal(localId)), source, "std-string-class-result-declare");
			localId;
		};
		final nullBlock = createGeneratedBlock("std-string-class-null", source);
		final classBlock = createGeneratedBlock("std-string-class-name", source);
		final joinBlock = createGeneratedBlock("std-string-class-join", source);
		currentBlock.terminator = {kind: IRTBranch(isNull.id, edge(nullBlock.id), edge(classBlock.id)), source: source};

		currentBlock = nullBlock;
		storeDefaultClassStringResult(resultLocalId, compilerStringLiteral("null", resultMapping, expression.pos, "std-string-class-null-literal"),
			resultMapping, managedResult, source, expression.pos, "std-string-class-null");
		currentBlock.terminator = {kind: IRTJump(edge(joinBlock.id)), source: source};

		currentBlock = classBlock;
		storeDefaultClassStringResult(resultLocalId,
			compilerStringLiteral(classValue.haxePath, resultMapping, expression.pos, "std-string-class-name-literal"), resultMapping, managedResult, source,
			expression.pos, "std-string-class-name");
		currentBlock.terminator = {kind: IRTJump(edge(joinBlock.id)), source: source};

		currentBlock = joinBlock;
		if (!managedResult)
			return loadPlace({place: IRPLocal(resultLocalId), mapping: resultMapping, mutable: true}, expression.pos, "std-string-class-result-load");
		final result:HxcIRResult = {id: nextValueId(), type: IRTManagedString};
		appendInstruction(result, IRIOMoveManagedCarrier(IRPLocal(resultLocalId)), source, "std-string-class-managed-result-move");
		registerValueTemporary(result.id, "std-string-class-managed-result");
		freshManagedStringValueIds.set(result.id, true);
		freshManagedStringValueRoles.set(result.id, role);
		return {id: result.id, type: result.type, mapping: resultMapping};
	}

	/** Store one branch spelling through the result carrier selected above. */
	function storeDefaultClassStringResult(localId:String, value:LoweredValue, mapping:CBodyValueType, managed:Bool, source:HxcSourceSpan, position:Position,
			role:String):Void {
		if (managed)
			appendManagedCarrierAcquire(localId, value, mapping, null, source, position, role);
		else
			appendInstruction(null, IRIOStore(IRPLocal(localId), value.id), source, role);
	}

	/** Emit compiler-known UTF-8 text through the same reviewed String-literal path as source text. */
	function compilerStringLiteral(text:String, mapping:CBodyValueType, position:Position, role:String):LoweredValue {
		final byteLength = HxcUtf8.byteLength(text);
		if (byteLength == null)
			return unsupportedAt(position, '$role:malformed-Unicode');
		final source = sourceSpan(position);
		final result:HxcIRResult = {id: nextValueId(), type: mapping.irType};
		appendInstruction(result, IRIOConstant(IRCString(text, byteLength)), source, role);
		runtimeRequirements.push(new CBodyRuntimeRequirement("string-literal", "static-value", mapping.cSpelling, source, position, "direct-string-value"));
		return {id: result.id, type: result.type, mapping: mapping};
	}

	/** Recover the one concrete class identity after typedef and abstract following. */
	function exactStdStringClass(type:Type):Null<Ref<ClassType>>
		return switch TypeTools.follow(applyCurrentSpecialization(type)) {
			case TInst(reference, _) if (!reference.get().isExtern && !reference.get().isInterface): reference;
			case _: null;
		};

	/** Report whether this exact class or any base class owns a `toString` member. */
	static function classHierarchyDefinesToString(reference:Ref<ClassType>):Bool {
		var current:Null<Ref<ClassType>> = reference;
		while (current != null) {
			for (field in current.get().fields.get())
				if (field.name == "toString")
					return true;
			current = current.get().superClass == null ? null : current.get().superClass.t;
		}
		return false;
	}

	function isStdString(callee:TypedExpr):Bool {
		return switch callee.expr {
			case TField(_, FStatic(classReference, fieldReference)): final owner = classReference.get(); owner.pack.length == 0 && owner.name == "Std" && fieldReference.get()
					.name == "string";
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): isStdString(inner);
			case _: false;
		};
	}

	function registerTailArguments(targetId:String, instructionId:String, argumentCount:Int):Void {
		if (targetId != prepared.irId) {
			return;
		}
		final requests:Array<CSymbolRequest> = [];
		for (index in 0...argumentCount) {
			final ordinal = temporaryOrdinal++;
			final request = new CSymbolRequest(CSKTemporary, input.declarationPath.split(".").concat([input.fieldName, "tail-argument"]),
				CNSOrdinary(prepared.functionRequest.stableKey()), CSVInternal, null, [], [], ordinal);
			context.symbols.register(request);
			requests.push(request);
		}
		tailArgumentRequests.set(instructionId, requests);
	}

	function registerValueTemporary(valueId:String, role:String):Void {
		if (temporaryRequests.exists(valueId)) {
			return;
		}
		var ordinal = temporaryOrdinal++;
		while (!claimGeneratedName(role, ordinal))
			ordinal = temporaryOrdinal++;
		final request = new CSymbolRequest(CSKTemporary, input.declarationPath.split(".").concat([input.fieldName, role]),
			CNSOrdinary(prepared.functionRequest.stableKey()), CSVInternal, null, [], [], ordinal);
		temporaryRequests.set(valueId, request);
	}

	/**
		Reserve one role and number for a generated variable of this function.

		Values and flow locals count separately, but the name registry identifies
		both by role and number. Two variables with the same pair would count as one
		symbol and get one C name. Returns `false` when the pair is taken, and the
		caller then tries its next number.
	**/
	function claimGeneratedName(role:String, ordinal:Int):Bool {
		final key = '$ordinal:$role';
		if (claimedGeneratedNames.exists(key))
			return false;
		claimedGeneratedNames.set(key, true);
		return true;
	}

	/** Stable pseudo-value key used for the hidden returned-span length parameter. */
	static inline function returnedSpanLengthId():String
		return "return.borrowed-span.length";

	/** Reject a class pointer whose storage remains owned by its caller or parent. */
	function rejectOwnedClassBorrow(value:LoweredValue, position:Position, node:String):Void {
		if (borrowedReferenceValueIds.exists(value.id))
			unsupportedAt(position, node);
	}

	/** Preserve the borrow fact across representation-only pointer conversions. */
	function carryOwnedClassBorrow(sourceId:String, resultId:String):Void {
		if (borrowedReferenceValueIds.exists(sourceId))
			borrowedReferenceValueIds.set(resultId, true);
	}

	/**
		Give a fresh reference-counted Array an owner while an operation borrows it.

		Direct Haxe calls and constructors borrow each Array argument for the call;
		they do not consume the caller's owner. If a callee stores that value, the
		destination takes a separate retain. An expression such as
		`readLength([1, 2])` has no source local to own its fresh Array, so this
		compiler local becomes that owner, lends the loaded value to the call, and
		releases it during normal or failure cleanup. Reference comparisons use
		the same owner protocol until their Boolean result is materialized. Collector-managed Arrays
		already have an exact root and therefore need no reference-count operation.
	**/
	function stabilizeFreshManagedArray(value:LoweredValue, position:Position, role:String):LoweredValue {
		final managed = value.mapping.arrayValue();
		if (managed == null || managed.managedByCollector || !freshManagedArrayValueIds.remove(value.id))
			return value;
		final source = sourceSpan(position);
		final ownerLocalId = createFlowLocal(value.mapping, value.id, source, role + "-owner");
		final cleanupId = 'array-temporary.$ownerLocalId.release';
		ownLocalUntilCleanup(cleanupId, ownerLocalId, IRIRuntime("array"), source, position);
		runtimeRequirements.push(new CBodyRuntimeRequirement("array", "cleanup-release", "fresh ordinary Haxe Array call argument lifetime", source, position));
		return loadPlace({place: IRPLocal(ownerLocalId), mapping: value.mapping, mutable: false}, position, role + "-borrow");
	}

	/** Keep a fresh StringMap owned by the caller while one call borrows it. */
	function stabilizeFreshManagedStringMap(value:LoweredValue, position:Position, role:String):LoweredValue
		return value.mapping.stringMapValue() == null
			|| !freshManagedStringMapValueIds.remove(value.id) ? value : ownFreshMap(value, position, role, "string-map", "StringMap");

	/** Keep a fresh `Map<Int, Bool>` owned by the caller while one call borrows it. */
	function stabilizeFreshManagedIntMap(value:LoweredValue, position:Position, role:String):LoweredValue
		return value.mapping.intMapValue() == null
			|| !freshManagedIntMapValueIds.remove(value.id) ? value : ownFreshMap(value, position, role, "int-map", "IntMap");

	/** Store a fresh map in a hidden local that releases it, and lend it out. */
	function ownFreshMap(value:LoweredValue, position:Position, role:String, feature:String, typeName:String):LoweredValue {
		final source = sourceSpan(position);
		final ownerLocalId = createFlowLocal(value.mapping, value.id, source, role + "-owner");
		final cleanupId = '$feature-temporary.$ownerLocalId.release';
		ownLocalUntilCleanup(cleanupId, ownerLocalId, IRIRuntime(feature), source, position);
		runtimeRequirements.push(new CBodyRuntimeRequirement(feature, "cleanup-release", 'fresh ordinary Haxe $typeName call argument lifetime', source,
			position));
		return loadPlace({place: IRPLocal(ownerLocalId), mapping: value.mapping, mutable: false}, position, role + "-borrow");
	}

	/** Keep a fresh standard Iterator owned while one operation borrows it. */
	function stabilizeFreshManagedIterator(value:LoweredValue, position:Position, role:String):LoweredValue {
		if (value.mapping.iteratorValue() == null || !freshManagedIteratorValueIds.remove(value.id))
			return value;
		final source = sourceSpan(position);
		final ownerLocalId = createFlowLocal(value.mapping, value.id, source, role + "-owner");
		final cleanupId = 'iterator-temporary.$ownerLocalId.release';
		ownLocalUntilCleanup(cleanupId, ownerLocalId, IRIRuntime("iterator"), source, position);
		runtimeRequirements.push(new CBodyRuntimeRequirement("iterator", "cleanup-release", "fresh standard Haxe Iterator call lifetime", source, position));
		return loadPlace({place: IRPLocal(ownerLocalId), mapping: value.mapping, mutable: false}, position, role + "-borrow");
	}

	/**
		Give a fresh runtime-created String a caller-owned lifetime around a call.

		Haxe passes String values as immutable borrows: the callee may read the
		bytes for the duration of the call, and it retains a separate owner only
		if it stores the value. A nested expression such as
		`consume(String.fromCharCode(code))` has no source local to own the fresh
		buffer, so this compiler local keeps it alive through the call and releases
		it afterward. Array element reads already have a scoped owner and therefore
		pass through without another retain.
	**/
	function stabilizeFreshManagedString(value:LoweredValue, position:Position, role:String):LoweredValue {
		if (value.mapping.irType != IRTManagedString || !freshManagedStringValueIds.remove(value.id))
			return value;
		final source = sourceSpan(position);
		final ownerLocalId = createFlowLocal(value.mapping, value.id, source, role + "-owner");
		final cleanupId = 'string-temporary.$ownerLocalId.release';
		ownLocalUntilCleanup(cleanupId, ownerLocalId, IRIRuntime("string"), source, position);
		runtimeRequirements.push(new CBodyRuntimeRequirement("string", "cleanup-release", "ordinary Haxe managed String cleanup", source, position));
		return loadPlace({place: IRPLocal(ownerLocalId), mapping: value.mapping, mutable: false}, position, role + "-borrow");
	}

	/**
		Turn a borrowed String view into one transferable owner when it can escape.

		`charAt` and `substring` reuse bytes from their receiver. If those bytes
		belong to a runtime-created String, returning or storing the view without a
		retain would leave it pointing at freed memory after the receiver is
		released. This helper uses the typed managed-carrier protocol to retain the
		borrow and move that owner into a new semantic value. Keeping the handoff in
		HxcIR lets a later conditional prove that this value is fresh without
		trusting lowering-only bookkeeping or guessing from emitted C.
		Literal-backed views have no runtime owner, so they stay allocation-free.
	**/
	function ownBorrowedStringResult(value:LoweredValue, position:Position, role:String):LoweredValue {
		if (value.mapping.irType != IRTManagedString)
			return value;
		final source = sourceSpan(position);
		final ownerLocalId = declareFlowLocal(value.mapping, source, role + "-owner");
		appendInstruction(null, IRIODeclareManagedCarrier(IRPLocal(ownerLocalId), IRIRuntime("string")), source, role + "-owner-declare");
		appendInstruction(null, IRIOAcquireManagedCarrier(IRPLocal(ownerLocalId), value.id, IRMCARetainBorrowed(IRIRuntime("string"))), source,
			role + "-owner-acquire");
		final result:HxcIRResult = {id: nextValueId(), type: value.mapping.irType};
		appendInstruction(result, IRIOMoveManagedCarrier(IRPLocal(ownerLocalId)), source, role + "-owner-move");
		registerValueTemporary(result.id, role + "-owned-result");
		final owned:LoweredValue = {id: result.id, type: result.type, mapping: value.mapping};
		freshManagedStringValueIds.set(result.id, true);
		freshManagedStringValueRoles.set(result.id, role + "-borrowed-view");
		runtimeRequirements.push(new CBodyRuntimeRequirement("string", "retain", "borrowed ordinary Haxe String view escaping its receiver expression",
			source, position));
		return owned;
	}

	/**
		Retain a borrowed String when later evaluation may replace its current owner.

		This differs from `stabilizeFreshManagedString`: a borrowed value does not
		arrive with an owner the current expression may consume, so the temporary
		first acquires one retain. Compound assignment uses this to preserve the
		left value across arbitrary calls on the right.
	**/
	function retainManagedStringTemporary(value:LoweredValue, position:Position, role:String):LoweredValue {
		if (value.mapping.irType != IRTManagedString)
			return value;
		final source = sourceSpan(position);
		final ownerLocalId = createFlowLocal(value.mapping, value.id, source, role + "-owner");
		appendInstruction(null, IRIORetain(IRPLocal(ownerLocalId), IRIRuntime("string")), source, role + "-retain");
		final cleanupId = 'string-retained-temporary.$ownerLocalId.release';
		ownLocalUntilCleanup(cleanupId, ownerLocalId, IRIRuntime("string"), source, position);
		runtimeRequirements.push(new CBodyRuntimeRequirement("string", "retain", "borrowed ordinary Haxe String preserved across evaluation", source,
			position));
		runtimeRequirements.push(new CBodyRuntimeRequirement("string", "cleanup-release", "ordinary Haxe managed String cleanup", source, position));
		return loadPlace({place: IRPLocal(ownerLocalId), mapping: value.mapping, mutable: false}, position, role + "-borrow");
	}

	/**
		Give a fresh Bytes value a caller-owned lifetime while another call borrows it.

		Haxe permits direct nesting such as `inspect(makeBytes())`. The inner call
		returns one owned Bytes reference, while the outer parameter is only a
		borrow and cannot consume that owner. This automatic local keeps the value
		alive through the outer call and releases it exactly once on every later
		normal or failure exit. Existing aliases already have an owner and pass
		through unchanged, so ordinary calls do not add a redundant retain.
	**/
	function stabilizeFreshManagedBytes(value:LoweredValue, position:Position, role:String):LoweredValue {
		if (value.mapping.bytesValue() == null || !freshManagedBytesValueIds.remove(value.id))
			return value;
		final source = sourceSpan(position);
		final ownerLocalId = createFlowLocal(value.mapping, value.id, source, role + "-owner");
		final cleanupId = 'bytes-temporary.$ownerLocalId.release';
		ownLocalUntilCleanup(cleanupId, ownerLocalId, IRIRuntime("bytes"), source, position);
		runtimeRequirements.push(new CBodyRuntimeRequirement("bytes", "cleanup-release", "fresh haxe.io.Bytes call argument lifetime", source, position));
		return loadPlace({place: IRPLocal(ownerLocalId), mapping: value.mapping, mutable: false}, position, role + "-borrow");
	}

	/**
		Give a temporary managed enum a stable owner before another operation borrows it.

		Calls and `Array.push` copy their arguments; they do not consume them. A
		fresh enum constructor therefore still needs one caller-owned lifetime.
		The local created here owns that lifetime until the function's normal or
		failure cleanup, while the callee or destination retains its own copy.
	**/
	function stabilizeFreshManagedEnum(value:LoweredValue, position:Position, role:String):LoweredValue {
		final managed = value.mapping.enumValue();
		if (managed == null || !managed.managedLifetime || !freshManagedEnumValueIds.remove(value.id))
			return value;
		final destroyId = managed.destroyImplementationId();
		if (destroyId == null)
			throw new CBodyEmissionError(("managed enum `" + managed.instanceId + "` lost its destroy plan"));
		final source = sourceSpan(position);
		final ownerLocalId = createFlowLocal(value.mapping, value.id, source, role + "-owner");
		final cleanupId = 'enum-temporary.$ownerLocalId.release';
		ownLocalUntilCleanup(cleanupId, ownerLocalId, IRIProgramLocal(destroyId), source, position);
		return loadPlace({place: IRPLocal(ownerLocalId), mapping: value.mapping, mutable: false}, position, role + "-borrow");
	}

	/**
		Keep a fresh managed record alive while another operation copies it.

		The automatic local owns the fresh value until normal cleanup. Calls and
		Array insertion borrow that stable C value and acquire their own owner
		through the record's typed retain plan.
	**/
	function stabilizeFreshManagedAggregate(value:LoweredValue, position:Position, role:String):LoweredValue {
		final managed = value.mapping.aggregateValue();
		if (managed == null || !managed.managedLifetime || !freshManagedAggregateValueIds.remove(value.id))
			return value;
		final destroyId = managed.destroyImplementationId();
		if (destroyId == null)
			throw new CBodyEmissionError(("managed aggregate `" + managed.instanceId + "` lost its destroy plan"));
		final source = sourceSpan(position);
		final ownerLocalId = createFlowLocal(value.mapping, value.id, source, role + "-owner");
		final cleanupId = 'record-temporary.$ownerLocalId.release';
		ownLocalUntilCleanup(cleanupId, ownerLocalId, IRIProgramLocal(destroyId), source, position);
		return loadPlace({place: IRPLocal(ownerLocalId), mapping: value.mapping, mutable: false}, position, role + "-borrow");
	}

	/** Keep a fresh managed tagged optional alive while another operation borrows it. */
	function stabilizeFreshManagedOptional(value:LoweredValue, position:Position, role:String):LoweredValue {
		final managed = value.mapping.optionalValue();
		if (managed == null || !managed.managedLifetime || !freshManagedOptionalValueIds.remove(value.id))
			return value;
		final destroyId = managed.destroyImplementationId();
		if (destroyId == null)
			throw new CBodyEmissionError(("managed optional `" + managed.planId + "` lost its destroy plan"));
		final source = sourceSpan(position);
		final ownerLocalId = createFlowLocal(value.mapping, value.id, source, role + "-owner");
		final cleanupId = 'optional-temporary.$ownerLocalId.release';
		ownLocalUntilCleanup(cleanupId, ownerLocalId, IRIProgramLocal(destroyId), source, position);
		return loadPlace({place: IRPLocal(ownerLocalId), mapping: value.mapping, mutable: false}, position, role + "-borrow");
	}

	/**
	 * Preserve one lowered value across a branch or join in automatic storage.
	 *
	 * An HxcIR temporary belongs to the basic block that computed it, so a later
	 * branch cannot safely name it from its join block. This helper creates a
	 * typed local, records its deterministic C name, and initializes it before
	 * control leaves the current block. Span values also reserve the paired
	 * length name because their C representation is a pointer plus a length.
	 */
	function createFlowLocal(mapping:CBodyValueType, initialValueId:Null<String>, source:HxcSourceSpan, role:String):String {
		final localId = declareFlowLocal(mapping, source, role);
		if (initialValueId == null) {
			switch mapping.kind {
				case CBVKAggregate(_):
					appendInstruction(null, IRIODefaultInitialize(IRPLocal(localId), IRISUninitialized, IRISInitialized), source, role
						+ "-default-initialize");
				case CBVKEnum(value) if (value.collectorPayload && !value.managedLifetime):
					appendInstruction(null, IRIODefaultInitialize(IRPLocal(localId), IRISUninitialized, IRISInitialized), source, role
						+ "-default-initialize");
				case _:
					throw new CBodyEmissionError(("flow local `" + localId + "` in `" + prepared.irId + "` omitted a required initial value"));
			}
		} else {
			appendInstruction(null, IRIOInitialize(IRPLocal(localId), initialValueId, IRISUninitialized, IRISInitialized), source, role + "-initialize");
		}
		return localId;
	}

	/**
	 * Declare an automatic flow carrier without choosing its initial value.
	 *
	 * Most callers immediately initialize the local in the current block through
	 * `createFlowLocal`. A conditional direct value instead emits the narrow
	 * uninitialized-declaration operation, then assigns it in both branches.
	 */
	function declareFlowLocal(mapping:CBodyValueType, source:HxcSourceSpan, role:String):String {
		var ordinal = localOrdinal++;
		while (!claimGeneratedName(role, ordinal))
			ordinal = localOrdinal++;
		final localId = 'local.$ordinal';
		locals.push({
			id: localId,
			type: mapping.irType,
			storage: IRLSAutomatic,
			initialState: IRISUninitialized,
			source: source
		});
		final request = new CSymbolRequest(CSKTemporary, input.declarationPath.split(".").concat([input.fieldName, role]),
			CNSOrdinary(prepared.functionRequest.stableKey()), CSVInternal, null, [], [], ordinal);
		context.symbols.register(request);
		localRequests.set(localId, request);
		switch mapping.kind {
			case CBVKSpan(_, _):
				// A C span is emitted as two values: its pointer and its length.
				// Register both names when control flow saves the span, just as we
				// do for source locals and parameters. The matching HxcIR
				// initializer carries both values across the join.
				final lengthRequest = new CSymbolRequest(CSKTemporary, input.declarationPath.split(".").concat([input.fieldName, role, "length"]),
					CNSOrdinary(prepared.functionRequest.stableKey()), CSVInternal, null, [], [], ordinal);
				context.symbols.register(lengthRequest);
				spanLengthRequests.set(localId, lengthRequest);
			case _:
		}
		return localId;
	}

	/** Save one settled ABI pointer without pretending it is a source record value. */
	function createMutableAggregateBorrowFlowLocal(type:HxcIRTypeRef, valueId:String, source:HxcSourceSpan, role:String):String {
		var ordinal = localOrdinal++;
		while (!claimGeneratedName(role, ordinal))
			ordinal = localOrdinal++;
		final localId = 'local.$ordinal';
		locallyRequireMutableAggregatePointer(type, role);
		locals.push({
			id: localId,
			type: type,
			storage: IRLSAutomatic,
			initialState: IRISUninitialized,
			source: source
		});
		final request = new CSymbolRequest(CSKTemporary, input.declarationPath.split(".").concat([input.fieldName, role]),
			CNSOrdinary(prepared.functionRequest.stableKey()), CSVInternal, null, [], [], ordinal);
		context.symbols.register(request);
		localRequests.set(localId, request);
		appendInstruction(null, IRIOInitialize(IRPLocal(localId), valueId, IRISUninitialized, IRISInitialized), source, role + "-initialize");
		mutableAggregateBorrowLocalIds.set(localId, true);
		return localId;
	}

	/** Keep internal pointer staging restricted to one exact non-null record pointer. */
	function locallyRequireMutableAggregatePointer(type:HxcIRTypeRef, role:String):Void {
		switch type {
			case IRTPointer(IRTInstance(_), false):
			case _:
				throw new CBodyEmissionError(("mutable aggregate borrow flow local `" + role + "` in `" + prepared.irId + "` has non-pointer type `"
					+ (typeKey(type)) + "`"));
		}
	}

	function createEntryBlock(source:HxcSourceSpan):MutableBodyBlock {
		final block:MutableBodyBlock = {
			id: "entry",
			source: source,
			instructions: [],
			generatedOrdinal: null,
			generatedRole: null,
			active: true,
			terminator: null
		};
		blocks.push(block);
		return block;
	}

	function reserveGeneratedBlock(role:String, source:HxcSourceSpan):MutableBodyBlock {
		final ordinal = blockOrdinal++;
		return {
			id: 'block.$ordinal.$role',
			source: source,
			instructions: [],
			generatedOrdinal: ordinal,
			generatedRole: role,
			active: false,
			terminator: null
		};
	}

	function activateGeneratedBlock(block:MutableBodyBlock):MutableBodyBlock {
		if (block.active || block.generatedOrdinal == null || block.generatedRole == null) {
			throw new CBodyEmissionError(("invalid generated block activation `" + block.id + "` in `" + prepared.irId + "`"));
		}
		block.active = true;
		blocks.push(block);
		final request = new CSymbolRequest(CSKTemporary, input.declarationPath.split(".").concat([input.fieldName, "block-label", block.generatedRole]),
			CNSLabel(prepared.functionRequest.stableKey()), CSVInternal, null, [], [], block.generatedOrdinal);
		context.symbols.register(request);
		labelRequests.set(block.id, request);
		return block;
	}

	function createGeneratedBlock(role:String, source:HxcSourceSpan):MutableBodyBlock
		return activateGeneratedBlock(reserveGeneratedBlock(role, source));

	static function requireBlock(block:Null<MutableBodyBlock>, context:String):MutableBodyBlock {
		if (block == null) {
			throw new CBodyEmissionError('$context requires a generated continuation block');
		}
		return block;
	}

	static function edge(targetBlockId:String):HxcIRBlockEdge
		return {targetBlockId: targetBlockId, arguments: [], cleanup: []};

	function appendInstruction(result:Null<HxcIRResult>, kind:HxcIRInstructionKind, source:HxcSourceSpan, role:String):HxcIRInstruction {
		final value = instruction(result, kind, source, role);
		currentBlock.instructions.push(value);
		return value;
	}

	function rejectGlobal(position:Position, node:String):Void {
		unsupportedAt(position, node);
	}

	function defaultConstant(type:HxcIRTypeRef, expression:TypedExpr, owner:String):HxcIRConstant {
		return switch type {
			case IRTBool: IRCBool(false);
			case IRTInt(_, _): IRCInt("0");
			case IRTFloat(32) | IRTFloat(64): IRCFloat("0.0");
			case IRTString: IRCString("", 0);
			case IRTManagedString: IRCString("", 0);
			case IRTCString: IRCCStringLiteral("", 0);
			case IRTPointer(IRTInstance(_), true): IRCNull;
			case IRTNullable(_, IRNTagged): IRCNull;
			case _: unsupported(expression, '$owner(result-type-without-direct-default)');
		};
	}

	function defaultConstantAt(type:HxcIRTypeRef, position:Position, owner:String):HxcIRConstant {
		return switch type {
			case IRTBool: IRCBool(false);
			case IRTInt(_, _): IRCInt("0");
			case IRTFloat(32) | IRTFloat(64): IRCFloat("0.0");
			case IRTString: IRCString("", 0);
			case IRTManagedString: IRCString("", 0);
			case IRTCString: IRCCStringLiteral("", 0);
			case IRTPointer(IRTInstance(_), true): IRCNull;
			case IRTNullable(_, IRNTagged): IRCNull;
			case _: unsupportedAt(position, '$owner(result-type-without-direct-default)');
		};
	}

	/**
		Record the runtime carrier needed by a compiler-created empty String.

		Conditionals and switches sometimes need a safe value before their branches
		assign the real result. HxcIR represents that defensive value with the same
		empty UTF-8 String constant used for source literals. The runtime analyzer
		therefore sees a `string-literal/static-value` intent even though the user did
		not write a literal at that exact span. Registering the reason here keeps the
		typed source plan and reachable HxcIR in one-to-one agreement.
	**/
	function registerDefaultStringRequirement(mapping:CBodyValueType, source:HxcSourceSpan, position:Position):Void {
		switch mapping.irType {
			case IRTString | IRTManagedString:
				runtimeRequirements.push(new CBodyRuntimeRequirement("string-literal", "static-value", mapping.cSpelling, source, position,
					"direct-string-value"));
			case _:
		}
	}

	function coerce(value:LoweredValue, target:CBodyValueType, position:Position, node:String):LoweredValue {
		if (collectProfileWork)
			profileCoercionRequests++;
		if (target.kind == CBVKDynamic && value.mapping.kind != CBVKDynamic) {
			final source = sourceSpan(position);
			final adapter = dynamicRegistry.requireType(value.mapping, source);
			if (adapter == null)
				return unsupportedAt(position, ("" + node + ":Dynamic-box-unsupported-exact-type:" + value.mapping.cSpelling));
			if (adapter.storage == IRDSManagedReference)
				rejectOwnedClassBorrow(value, position, '$node:Dynamic-box-stack-class-reference');
			final operation = dynamicRegistry.requireBox(adapter, source);
			final result:HxcIRResult = {id: nextValueId(), type: IRTDynamic};
			appendInstruction(result, IRIODynamic(IRDBox(value.id, operation.id)), source, "dynamic-box-coercion");
			registerValueTemporary(result.id, "dynamic-box-coercion-result");
			registerDynamicRequirementAt("box", position, source, adapter.storage == IRDSManagedWrapper);
			return {
				id: result.id,
				type: result.type,
				mapping: target,
				dynamicTypeId: adapter.id
			};
		}
		if (value.mapping.kind == CBVKDynamic && target.kind != CBVKDynamic) {
			final source = sourceSpan(position);
			final adapter = dynamicRegistry.requireType(target, source);
			if (adapter == null)
				return unsupportedAt(position, ("" + node + ":Dynamic-unbox-unsupported-exact-type:" + target.cSpelling));
			final operation = dynamicRegistry.requireUnbox(adapter, source);
			final result:HxcIRResult = {id: nextValueId(), type: target.irType};
			appendInstruction(result, IRIODynamic(IRDUnbox(value.id, operation.id, dynamicFailure())), source, "dynamic-unbox-coercion");
			registerValueTemporary(result.id, "dynamic-unbox-coercion-result");
			registerDynamicRequirementAt("unbox", position, source);
			return {id: result.id, type: result.type, mapping: target};
		}
		final comparisonStarted = collectProfileWork ? Sys.cpuTime() : 0.0;
		final sameType = typeKey(value.mapping.irType) == typeKey(target.irType);
		if (collectProfileWork)
			profileCoercionTypeComparisonCpuSeconds += Sys.cpuTime() - comparisonStarted;
		if (sameType) {
			// The carrier is already correct, but retain the contextual Haxe identity
			// (for example LogicalPath rather than plain String) for later diagnostics.
			return value.dynamicTypeId == null ? {id: value.id, type: value.type, mapping: target} : {
				id: value.id,
				type: value.type,
				mapping: target,
				dynamicTypeId: value.dynamicTypeId
			};
		}
		final targetOptional = target.optionalValue();
		final sourceOptional = value.mapping.optionalValue();
		if (targetOptional != null && sourceOptional == null) {
			// Haxe may type a literal through the payload's ordinary conversion
			// before it enters `Null<T>`. For example, `optionalUInt(0)` arrives
			// here as Int -> Null<UInt>. Reuse the normal payload coercion first;
			// injecting the Int bits directly would give the wrapper the wrong C
			// representation and bypass UInt's range policy.
			final convertedPayload = coerce(value, targetOptional.payload, position, '$node:optional-payload');
			final payload = targetOptional.managedLifetime ? captureManagedValue(convertedPayload, targetOptional.payload, position,
				"optional-payload") : convertedPayload;
			final injected:HxcIRResult = {id: nextValueId(), type: target.irType};
			appendInstruction(injected, IRIOConvert(payload.id, IRCNullableInject, target.irType, IRIStatic, null), sourceSpan(position),
				"direct-optional-inject");
			registerValueTemporary(injected.id, "direct-optional-value");
			if (targetOptional.managedLifetime)
				freshManagedOptionalValueIds.set(injected.id, true);
			return {id: injected.id, type: injected.type, mapping: target};
		}
		if (sourceOptional != null && targetOptional == null) {
			// A tagged optional stores a payload even while it is absent, but that
			// storage is not a usable Haxe value. Prove presence before exposing
			// the payload, then let the ordinary coercion rules handle any
			// following conversion. The null-check coalescer may remove a repeated
			// check only when control-flow dominance proves an earlier check covers
			// this exact value.
			final source = sourceSpan(position);
			appendInstruction(null, IRIONullCheck(value.id, IRNCPCheckedAbort(Std.string(context.profile), Std.string(context.buildMode))), source,
				"direct-optional-null-check");
			final unwrapped:HxcIRResult = {id: nextValueId(), type: sourceOptional.payload.irType};
			appendInstruction(unwrapped, IRIOConvert(value.id, IRCNullableUnwrap, sourceOptional.payload.irType, IRIStatic, null), source,
				"direct-optional-unwrap");
			registerValueTemporary(unwrapped.id, "direct-optional-payload");
			return coerce({id: unwrapped.id, type: unwrapped.type, mapping: sourceOptional.payload}, target, position, '$node:unwrapped-optional');
		}
		final sourceClass = value.mapping.classValue();
		final targetClass = target.classValue();
		final sourceInterface = value.mapping.interfaceValue();
		final targetInterface = target.interfaceValue();
		if (sourceInterface != null || targetInterface != null) {
			if (sourceInterface != null && targetInterface != null) {
				if (!sourceInterface.isDescendantOf(targetInterface)) {
					final reason = targetInterface.isDescendantOf(sourceInterface) ? "unsafe-interface-downcast-needs-runtime-type-proof" : "unrelated-interface-conversion";
					return unsupportedAt(position, ("" + node + ":" + reason + ":" + sourceInterface.haxePath + "->" + targetInterface.haxePath));
				}
				final tables = dispatch.interfaceUpcastTables(sourceInterface.instanceId, targetInterface.instanceId);
				if (tables.length == 0)
					return unsupportedAt(position,
						(""
							+ node
							+ ":interface-upcast-has-no-complete-reachable-table-map:"
							+ sourceInterface.haxePath
							+ "->"
							+ targetInterface.haxePath));
				final result:HxcIRResult = {id: nextValueId(), type: target.irType};
				appendInstruction(result, IRIOUpcastInterface(value.id, sourceInterface.instanceId, targetInterface.instanceId, tables), sourceSpan(position),
					"interface-upcast");
				registerValueTemporary(result.id, "interface-upcast-value");
				carryOwnedClassBorrow(value.id, result.id);
				return {id: result.id, type: result.type, mapping: target};
			}
			if (sourceClass == null || targetInterface == null)
				return unsupportedAt(position, ("" + node + ":interface-reference-category-mismatch:" + value.mapping.cSpelling + "->" + target.cSpelling));
			final table = dispatch.tableForInterface(sourceClass.instanceId, targetInterface.instanceId);
			if (table == null)
				return unsupportedAt(position,
					("" + node + ":class-does-not-have-reachable-interface-table:" + sourceClass.haxePath + "->" + targetInterface.haxePath));
			final sourceNullable = value.mapping.classNullable();
			if (sourceNullable == null)
				return unsupportedAt(position, '$node:interface-source-class-nullability-missing');
			if (sourceNullable)
				appendInstruction(null, IRIONullCheck(value.id, IRNCPCheckedAbort(Std.string(context.profile), Std.string(context.buildMode))),
					sourceSpan(position), "interface-construction-null-check");
			final result:HxcIRResult = {id: nextValueId(), type: target.irType};
			appendInstruction(result, IRIOConstructInterface(targetInterface.instanceId, value.id, table.input.id), sourceSpan(position),
				"interface-construction");
			registerValueTemporary(result.id, "interface-value");
			carryOwnedClassBorrow(value.id, result.id);
			return {id: result.id, type: result.type, mapping: target};
		}
		if (sourceClass != null || targetClass != null) {
			if (sourceClass == null || targetClass == null)
				return unsupportedAt(position, ("" + node + ":class-reference-category-mismatch:" + value.mapping.cSpelling + "->" + target.cSpelling));
			final sourceNullable = value.mapping.classNullable();
			final targetNullable = target.classNullable();
			if (sourceNullable == null || targetNullable == null)
				return unsupportedAt(position, '$node:class-reference-nullability-missing');
			if (!sourceClass.isDescendantOf(targetClass)) {
				if (targetClass.isDescendantOf(sourceClass))
					return unsupportedAt(position,
						("" + node + ":unsafe-class-downcast-needs-runtime-type-proof:" + sourceClass.haxePath + "->" + targetClass.haxePath));
				return unsupportedAt(position, ("" + node + ":unrelated-class-reference-conversion:" + sourceClass.haxePath + "->" + targetClass.haxePath));
			}
			if (sourceNullable && !targetNullable)
				return unsupportedAt(position, '$node:nullable-class-reference-requires-proof');
			var converted = value;
			if (sourceClass.instanceId != targetClass.instanceId) {
				final upcastTarget = CBodyValueType.classReference(targetClass, sourceNullable);
				final upcast:HxcIRResult = {id: nextValueId(), type: upcastTarget.irType};
				appendInstruction(upcast, IRIOConvert(converted.id, IRCRepresentation, upcastTarget.irType, IRIStatic, null), sourceSpan(position),
					"class-upcast");
				carryOwnedClassBorrow(converted.id, upcast.id);
				converted = {id: upcast.id, type: upcast.type, mapping: upcastTarget};
			}
			if (!sourceNullable && targetNullable) {
				final injected:HxcIRResult = {id: nextValueId(), type: target.irType};
				appendInstruction(injected, IRIOConvert(converted.id, IRCNullableInject, target.irType, IRIStatic, null), sourceSpan(position),
					"class-nullable-inject");
				carryOwnedClassBorrow(converted.id, injected.id);
				converted = {id: injected.id, type: injected.type, mapping: target};
			}
			return converted;
		}
		final sourcePrimitive = value.mapping.primitiveMapping();
		final targetPrimitive = target.primitiveMapping();
		if (sourcePrimitive == null || targetPrimitive == null) {
			return unsupportedAt(position, ("" + node + ":incompatible-closed-record-shapes:" + value.mapping.cSpelling + "->" + target.cSpelling));
		}
		return switch CPrimitiveSemantics.conversion(sourcePrimitive, targetPrimitive, CPUImplicit) {
			case CPConversionElided:
				value;
			case CPConversionAllowed(decision):
				if (decision.failureRequired) {
					unsupportedAt(position, '$node:implicit-conversion-requires-failure-edge');
				}
				switch decision.implementation {
					case IRIStatic:
					case IRIProgramLocal(_):
					case IRIRuntime(featureId):
						unsupportedAt(position, '$node:primitive-conversion-must-not-use-runtime:$featureId');
				}
				final result:HxcIRResult = {id: nextValueId(), type: target.irType};
				appendInstruction(result, IRIOConvert(value.id, decision.irKind, target.irType, decision.implementation, null), sourceSpan(position),
					"convert");
				{id: result.id, type: result.type, mapping: target};
			case CPConversionRejected(reason):
				unsupportedAt(position, '$node:unsupported-implicit-conversion:$reason');
		};
	}

	function requirePrimitive(type:CBodyValueType, position:Position, node:String):CPrimitiveTypeMapping {
		final mapping = type.primitiveMapping();
		return mapping == null ? unsupportedAt(position, '$node:closed-record-not-admitted-in-primitive-operation') : mapping;
	}

	/**
		Read the primitive semantics carried by a direct value or `Null<T>`.

		This helper only selects the operation's type. The later `coerce` call
		still emits a checked unwrap before the operation can read a nullable
		payload, so type planning cannot accidentally turn missing into zero.
	**/
	function requirePrimitiveOperand(type:CBodyValueType, position:Position, node:String):CPrimitiveTypeMapping {
		final optional = type.optionalValue();
		return requirePrimitive(optional == null ? type : optional.payload, position, node);
	}

	function primitiveBinaryOperator(operation:Binop, expression:TypedExpr):CPrimitiveBinaryOperator {
		return switch operation {
			case OpAdd: CPBOAdd;
			case OpSub: CPBOSubtract;
			case OpMult: CPBOMultiply;
			case OpDiv: CPBODivide;
			case OpMod: CPBOModulo;
			case OpShl: CPBOShiftLeft;
			case OpShr: CPBOShiftRight;
			case OpUShr: CPBOUnsignedShiftRight;
			case OpAnd: CPBOBitAnd;
			case OpOr: CPBOBitOr;
			case OpXor: CPBOBitXor;
			case OpEq: CPBOEqual;
			case OpNotEq: CPBONotEqual;
			case OpLt: CPBOLess;
			case OpLte: CPBOLessEqual;
			case OpGt: CPBOGreater;
			case OpGte: CPBOGreaterEqual;
			case _:
				unsupported(expression, 'TBinop($operation)');
		};
	}

	/**
	 * Report whether lowering an expression can finish in a different basic block.
	 *
	 * A conditional can be nested inside an Array index, field receiver,
	 * constructor argument, or another source expression. Callers use this fact
	 * to save values that Haxe evaluates earlier and reload them after the nested
	 * branches meet. This walk therefore follows every child that is evaluated
	 * now, but deliberately does not enter a function literal's body: creating a
	 * closure does not execute that body.
	 */
	function expressionCreatesFlow(expression:TypedExpr):Bool {
		return switch expression.expr {
			case TIf(_, _, _) | TSwitch(_, _, _): true;
			case TFor(_, _, _) | TWhile(_, _, _) | TTry(_, _): true;
			case TBreak | TContinue: true;
			case TBinop(OpBoolAnd, _, _) | TBinop(OpBoolOr, _, _): true;
			case TBinop(OpEq, left, right) | TBinop(OpNotEq, left, right): expressionCreatesFlow(left) || expressionCreatesFlow(right) || optionalScalarEqualityCreatesFlow(left,
					right);
			case TBinop(_, left, right): expressionCreatesFlow(left) || expressionCreatesFlow(right);
			case TArray(collection, index): expressionCreatesFlow(collection) || expressionCreatesFlow(index);
			case TField(receiver, _) | TEnumParameter(receiver, _, _) | TEnumIndex(receiver): expressionCreatesFlow(receiver);
			case TUnop(_, _, operand) | TParenthesis(operand) | TMeta(_, operand) | TCast(operand, _): expressionCreatesFlow(operand);
			case TBlock(expressions): anyExpressionCreatesFlow(expressions);
			case TCall(callee, arguments): stdStringValueCallCreatesFlow(callee,
					arguments) || expressionCreatesFlow(callee) || anyExpressionCreatesFlow(arguments);
			case TNew(_, _, arguments) | TArrayDecl(arguments): anyExpressionCreatesFlow(arguments);
			case TObjectDecl(fields):
				var createsFlow = false;
				for (field in fields)
					if (expressionCreatesFlow(field.expr)) {
						createsFlow = true;
						break;
					}
				createsFlow;
			case TVar(_, initializer): initializer != null && expressionCreatesFlow(initializer);
			case TReturn(value): value != null && expressionCreatesFlow(value);
			case TThrow(value): expressionCreatesFlow(value);
			case TFunction(_): false;
			case TConst(_) | TLocal(_) | TTypeExpr(_) | TIdent(_): false;
		};
	}

	/** True when bounded class or enum formatting introduces an internal join. */
	function stdStringValueCallCreatesFlow(callee:TypedExpr, arguments:Array<TypedExpr>):Bool
		return arguments.length == 1
			&& isStdString(callee)
			&& (exactStdStringClass(arguments[0].t) != null || CBodyLowering.isEnumStringPlanningType(arguments[0].t));

	/**
	 * True when equality must branch to unwrap one present optional scalar.
	 *
	 * The typed expression contains no source `if`, but lowering still creates a
	 * compare block and a join. An enclosing call, record, enum, or binary
	 * expression must therefore stage values evaluated before this expression.
	 */
	function optionalScalarEqualityCreatesFlow(left:TypedExpr, right:TypedExpr):Bool {
		if (isNullConstantExpression(left) || isNullConstantExpression(right))
			return false;
		final leftOptional = bodyValueType(left.t, left.pos, "flow-discovery:optional-equality-left").optionalValue() != null;
		final rightOptional = bodyValueType(right.t, right.pos, "flow-discovery:optional-equality-right").optionalValue() != null;
		return leftOptional != rightOptional;
	}

	/** True when an expression to the right can move lowering into another block. */
	function laterExpressionCreatesFlow(expressions:Array<TypedExpr>, index:Int):Bool {
		var candidate = index + 1;
		while (candidate < expressions.length) {
			if (expressionCreatesFlow(expressions[candidate]))
				return true;
			candidate++;
		}
		return false;
	}

	/** True when a source-ordered record field to the right can create a join. */
	function laterAggregateFieldCreatesFlow(fields:Array<{name:String, expr:TypedExpr}>, index:Int):Bool {
		var candidate = index + 1;
		while (candidate < fields.length) {
			if (expressionCreatesFlow(fields[candidate].expr))
				return true;
			candidate++;
		}
		return false;
	}

	/**
		Record which non-owning carrier an automatic local stores.

		A direct class borrow is one C pointer. An interface borrow is a small
		by-value pair containing an object pointer and a dispatch-table pointer.
		Both remain tied to someone else's object lifetime, but HxcIR records them
		separately so validation can prove the exact carrier shape.
	**/
	function markBorrowedReferenceLocal(localId:String, mapping:CBodyValueType):Void {
		if (mapping.interfaceValue() != null) {
			borrowedInterfaceLocalIds.set(localId, true);
			return;
		}
		if (mapping.classValue() != null) {
			borrowedClassLocalIds.set(localId, true);
			return;
		}
		if (mapping.aggregateValue() != null && mapping.containsInterfaceReference()) {
			borrowedAggregateLocalIds.set(localId, true);
			return;
		}
		throw new CBodyEmissionError('borrowed reference local `$localId` has neither a class-pointer nor interface-pair representation');
	}

	/** True when a local only renames a class or interface object owned elsewhere. */
	function isBorrowedReferenceLocal(localId:String):Bool
		return borrowedClassLocalIds.exists(localId)
			|| borrowedInterfaceLocalIds.exists(localId)
			|| borrowedAggregateLocalIds.exists(localId);

	/**
	 * Save a completed value before a later expression introduces control flow.
	 *
	 * Haxe evaluates calls and aggregate fields from left to right. HxcIR values belong to
	 * one basic block, so a value computed before a conditional cannot be named
	 * directly in the conditional's join block. An automatic local preserves the
	 * value and its order. The caller reloads it only after every later expression
	 * has completed.
	 */
	function stageFlowValue(value:LoweredValue, expression:TypedExpr, crossesFlow:Bool, role:String):StagedFlowValue {
		final localId = crossesFlow ? createFlowLocal(value.mapping, value.id, sourceSpan(expression.pos), role) : null;
		if (localId != null && borrowedReferenceValueIds.exists(value.id))
			markBorrowedReferenceLocal(localId, value.mapping);
		return {value: value, localId: localId, position: expression.pos};
	}

	/** Save one borrow pointer when a later argument introduces control flow. */
	function stageMutableAggregateBorrow(valueId:String, type:HxcIRTypeRef, expression:TypedExpr, crossesFlow:Bool, role:String):StagedDirectCallArgument {
		final localId = crossesFlow ? createMutableAggregateBorrowFlowLocal(type, valueId, sourceSpan(expression.pos), role) : null;
		return SDCAMutableAggregateBorrow(valueId, type, localId, expression.pos);
	}

	/**
	 * Reload one saved value while preserving a direct class borrow.
	 *
	 * A staged receiver may point at inline storage owned by its parent. The
	 * automatic local saves only that address; it does not become a new owner.
	 * Carrying the borrow marker from value to local and back to the loaded value
	 * keeps the existing escape checks effective after a control-flow join.
	 */
	function restoreStagedLoweredValue(value:StagedFlowValue, role:String):LoweredValue {
		if (value.localId == null)
			return value.value;
		final restored = loadPlace({place: IRPLocal(value.localId), mapping: value.value.mapping, mutable: true}, value.position, role);
		if (isBorrowedReferenceLocal(value.localId))
			borrowedReferenceValueIds.set(restored.id, true);
		return value.value.dynamicTypeId == null ? restored : {
			id: restored.id,
			type: restored.type,
			mapping: restored.mapping,
			dynamicTypeId: value.value.dynamicTypeId
		};
	}

	/** Reload one saved value ID in the final block, or reuse its still-local result. */
	function restoreStagedValue(value:StagedFlowValue, role:String):String
		return restoreStagedLoweredValue(value, role).id;

	/** Reload staged arguments in the final block without changing source effects. */
	function restoreCallArguments(arguments:Array<StagedFlowValue>, role:String):Array<String> {
		final restored:Array<String> = [];
		for (index => argument in arguments)
			restored.push(restoreStagedValue(argument, '$role-$index-load'));
		return restored;
	}

	/** Restore mixed source values and borrow pointers in authored argument order. */
	function restoreDirectCallArguments(arguments:Array<StagedDirectCallArgument>, role:String):Array<String> {
		final restored:Array<String> = [];
		for (index => argument in arguments)
			switch argument {
				case SDCAValue(value):
					restored.push(restoreStagedValue(value, '$role-$index-load'));
				case SDCAMutableAggregateBorrow(valueId, type, localId, position):
					if (localId == null) {
						restored.push(valueId);
					} else {
						final result:HxcIRResult = {id: nextValueId(), type: type};
						appendInstruction(result, IRIOLoad(IRPLocal(localId)), sourceSpan(position), '$role-$index-load');
						registerValueTemporary(result.id, '$role-$index-load');
						restored.push(result.id);
					}
			}
		return restored;
	}

	/**
	 * Save an assignment destination before its right side creates control flow.
	 *
	 * Haxe locates `receiver.field` or `span[index]` before evaluating the
	 * assigned value. A conditional right side moves lowering into new HxcIR
	 * blocks, where value IDs used by that place are no longer available. After
	 * its null and bounds checks have succeeded, the element address is the
	 * smallest complete representation of that already-evaluated destination.
	 * Saving that address in an automatic local avoids both re-evaluating user
	 * code and repeating a runtime check after the branches join.
	 */
	function stageFlowPlace(target:LoweredPlace, position:Position, crossesFlow:Bool, role:String):StagedFlowPlace {
		if (!crossesFlow || !placeUsesBlockValue(target.place))
			return {target: target, addressLocalId: null, position: position};
		final source = sourceSpan(position);
		final address:HxcIRResult = {
			id: nextValueId(),
			type: IRTPointer(target.mapping.irType, false)
		};
		appendInstruction(address, IRIOAddress(target.place), source, role + "-address");
		registerValueTemporary(address.id, role + "-address");
		final ordinal = localOrdinal++;
		final localId = 'local.$ordinal';
		locals.push({
			id: localId,
			type: address.type,
			storage: IRLSAutomatic,
			initialState: IRISUninitialized,
			source: source
		});
		final request = new CSymbolRequest(CSKTemporary, input.declarationPath.split(".").concat([input.fieldName, role, "address"]),
			CNSOrdinary(prepared.functionRequest.stableKey()), CSVInternal, null, [], [], ordinal);
		context.symbols.register(request);
		localRequests.set(localId, request);
		appendInstruction(null, IRIOInitialize(IRPLocal(localId), address.id, IRISUninitialized, IRISInitialized), source, role + "-initialize");
		return {target: target, addressLocalId: localId, position: position};
	}

	/**
	 * Reload a staged destination address in the current block.
	 *
	 * The dereference is valid because `stageFlowPlace` took the address only
	 * after HxcIR had validated the original place's null and bounds evidence.
	 * The pointer remains local to this function and cannot escape.
	 */
	function restoreStagedPlace(staged:StagedFlowPlace, role:String):LoweredPlace {
		if (staged.addressLocalId == null)
			return staged.target;
		final pointer:HxcIRResult = {
			id: nextValueId(),
			type: IRTPointer(staged.target.mapping.irType, false)
		};
		appendInstruction(pointer, IRIOLoad(IRPLocal(staged.addressLocalId)), sourceSpan(staged.position), role + "-address-load");
		registerValueTemporary(pointer.id, role + "-address-load");
		return {
			place: IRPDereference(pointer.id),
			mapping: staged.target.mapping,
			mutable: staged.target.mutable
		};
	}

	/** True when a place contains an HxcIR value that belongs to one basic block. */
	function placeUsesBlockValue(place:HxcIRPlace):Bool {
		return switch place {
			case IRPLocal(_) | IRPGlobal(_): false;
			case IRPDereference(pointerId): !isMutableAggregateBorrowParameter(pointerId);
			case IRPField(base, _): placeUsesBlockValue(base);
			case IRPIndex(_, _): true;
		};
	}

	/**
	 * Whether a value is one call-bounded record pointer from this function's ABI.
	 *
	 * Parameter values are available in every basic block, so a field below this
	 * pointer does not need a temporary address when the assigned value creates
	 * control flow. Instruction results still need the ordinary staging rule.
	 */
	function isMutableAggregateBorrowParameter(valueId:String):Bool {
		for (parameter in prepared.parameters)
			if (parameter.ir.id == valueId && parameter.passing == PPMutableAggregateBorrow)
				return true;
		return false;
	}

	function anyExpressionCreatesFlow(expressions:Array<TypedExpr>):Bool {
		for (expression in expressions) {
			if (expressionCreatesFlow(expression)) {
				return true;
			}
		}
		return false;
	}

	function directStaticFunctionId(callee:TypedExpr, arguments:Array<TypedExpr>):String {
		return switch callee.expr {
			case TField(_, FStatic(classReference, fieldReference)):
				final owner = classReference.get();
				final field = fieldReference.get();
				final baseFunctionId = CBodyLowering.functionId(owner.pack.concat([owner.name]).join("."), field.name);
				final declaredOwnerParameters = switch owner.kind {
					case KAbstractImpl(abstractReference): abstractReference.get().params;
					case _: owner.params;
				};
				final ownerParameters = declaredOwnerParameters.filter(parameter -> !hasTypeParameterNamed(field.params, parameter.name));
				CGenericCallResolver.resolve(baseFunctionId, field.type, ownerParameters.concat(field.params), callee.t,
					arguments.map(argument -> argument.t), input.specialization, context.profile, callee.pos, unsupportedAt)
					.instanceId();
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): directStaticFunctionId(inner, arguments);
			case _: unsupported(callee, ("TCall(callee=" + (nodeName(callee)) + ":not-direct-static)"));
		};
	}

	static function hasTypeParameterNamed(parameters:Array<TypeParameter>, name:String):Bool {
		for (parameter in parameters)
			if (parameter.name == name)
				return true;
		return false;
	}

	function primitiveMapping(type:Type, position:Position, node:String):CPrimitiveTypeMapping {
		return switch CPrimitiveTypeMapper.map(applyCurrentSpecialization(type), context.profile) {
			case CTPrimitive(mapping):
				final admitted = mapping.nullability == CPNonNullable && switch mapping.sourceType {
					case CPHaxeVoid | CPHaxeBool | CPHaxeInt | CPHaxeUInt | CPHaxeFloat: true;
					case _: false;
				};
				if (!admitted) {
					unsupportedAt(position, ("" + node + ":" + mapping.cSpelling));
				}
				mapping;
			case CTReference(identity, nullable):
				unsupportedAt(position, ("" + node + ":reference-" + identity + "-" + (nullable ? "nullable" : "non-null")));
			case CTNativePointer(identity, nullable):
				unsupportedAt(position, ("" + node + ":native-pointer-" + identity + "-" + (nullable ? "nullable" : "non-null")));
			case CTUnsupported(reason):
				unsupportedAt(position, '$node:$reason');
		};
	}

	function bodyValueType(type:Type, position:Position, node:String):CBodyValueType {
		if (collectProfileWork)
			profileBodyValueTypeRequests++;
		final specialized = applyCurrentSpecialization(type);
		final directPrimitive = aggregateRegistry.directPrimitiveValueType(specialized);
		if (directPrimitive != null) {
			if (collectProfileWork)
				profileDirectPrimitiveFastPaths++;
			return directPrimitive;
		}
		final started = collectProfileWork ? Sys.cpuTime() : 0.0;
		final classified = aggregateRegistry.valueType(specialized, position, input.modulePath, input.sourcePath, rejectAggregateType, node);
		if (collectProfileWork)
			recordProfileTypeClassification(classified, Sys.cpuTime() - started);
		return classified;
	}

	/**
		Attribute slow-path type work without changing the semantic classifier.

		The profiler groups closed value families rather than logging every call.
		This keeps the report bounded while showing whether the next optimization
		belongs to records, collections, nominal types, or callable/optional
		carriers. Timing is opt-in and never runs in an ordinary compilation.
	**/
	function recordProfileTypeClassification(value:CBodyValueType, cpuSeconds:Float):Void {
		switch value.kind {
			case CBVKStaticString(_) | CBVKManagedString(_):
				profileStringTypeClassifications++;
				profileStringTypeCpuSeconds += cpuSeconds;
			case CBVKAggregate(_):
				profileRecordTypeClassifications++;
				profileRecordTypeCpuSeconds += cpuSeconds;
			case CBVKArray(_) | CBVKIterator(_) | CBVKIntMap(_) | CBVKStringMap(_) | CBVKTypedMap(_) | CBVKBytes(_):
				profileCollectionTypeClassifications++;
				profileCollectionTypeCpuSeconds += cpuSeconds;
			case CBVKImport(_) | CBVKEnum(_) | CBVKOwnedClass(_) | CBVKClass(_, _) | CBVKInterface(_):
				profileNominalTypeClassifications++;
				profileNominalTypeCpuSeconds += cpuSeconds;
			case CBVKOptional(_) | CBVKFunction(_, _) | CBVKStackClosure(_, _, _):
				profileCallableOptionalTypeClassifications++;
				profileCallableOptionalTypeCpuSeconds += cpuSeconds;
			case CBVKAtomic(_) | CBVKDynamic | CBVKPrimitive(_) | CBVKFixedArray(_, _, _) | CBVKSpan(_, _) | CBVKCString | CBVKCStringRef |
				CBVKClosureCapturePointer(_) | CBVKNativeRef(_) | CBVKCStringBufferRef | CBVKClosureContext:
				profileOtherTypeClassifications++;
				profileOtherTypeCpuSeconds += cpuSeconds;
		}
	}

	function applyCurrentSpecialization(type:Type):Type {
		if (collectProfileWork)
			profileSpecializationRequests++;
		final started = collectProfileWork ? Sys.cpuTime() : 0.0;
		final result = input.specialization == null ? type : input.specialization.apply(type);
		if (collectProfileWork)
			profileSpecializationCpuSeconds += Sys.cpuTime() - started;
		return result;
	}

	/**
		Return the stable HxcIR range for one Haxe compiler position.

		One source expression may produce several semantic instructions. The
		function-owned resolver converts each exact Haxe position once and reuses
		that immutable range for later instructions. It does not combine different
		files or offsets, and it does not survive the current compiler request.
	**/
	function sourceSpan(position:Position):HxcSourceSpan
		return sourceSpans.resolve(position);

	/**
		Count the typed Haxe nodes owned by this function for profiler comparison.

		This extra walk runs only under the opt-in structured profiler. It gives
		later work counts a stable source-size denominator without changing normal
		compilation or retaining `TypedExpr` nodes beyond the request.
	**/
	static function countTypedExpressionNodes(root:TypedExpr):Int {
		var count = 0;
		function visit(expression:TypedExpr):Void {
			count++;
			TypedExprTools.iter(expression, visit);
		}
		visit(root);
		return count;
	}

	function rejectAggregateType(position:Position, node:String):Void
		unsupportedAt(position, node);

	function compilerSpanIndexMapping(position:Position):CPrimitiveTypeMapping {
		return switch CPrimitiveTypeMapper.map(Context.getType("c.Size"), context.profile) {
			case CTPrimitive(mapping) if (mapping.nullability == CPNonNullable):
				switch mapping.irType {
					case IRTAbiInteger(IRAKSize): mapping;
					case _: unsupportedAt(position, "span-loop-index:compiler-size-type-unavailable");
				}
			case _:
				unsupportedAt(position, "span-loop-index:compiler-size-type-unavailable");
		};
	}

	function bodyCollectionType(type:Type, position:Position, node:String):Null<BodyCollectionType> {
		return switch applyCurrentSpecialization(type) {
			case TMono(reference):
				final resolved = reference.get();
				resolved == null ? null : bodyCollectionType(resolved, position, node);
			case TLazy(resolve): bodyCollectionType(resolve(), position, node);
			case TType(reference, parameters):
				final definition = reference.get();
				bodyCollectionType(TypeTools.applyTypeParameters(definition.type, definition.params, parameters), position, node);
			case TAbstract(reference, parameters):
				final abstractType = reference.get();
				final path = abstractType.pack.concat([abstractType.name]).join(".");
				switch path {
					case "c.CArray" if (parameters.length == 2):
						{
							kind: BCKFixedArray(stableTypeIdentity(parameters[1], position, '$node:length-witness')),
							element: collectionElement(parameters[0], position, node)
						};
					case "c.Span" if (parameters.length == 1):
						{kind: BCKSpan(true), element: collectionElement(parameters[0], position, node)};
					case "c.ConstSpan" if (parameters.length == 1):
						{kind: BCKSpan(false), element: collectionElement(parameters[0], position, node)};
					case _: null;
				}
			case _: null;
		};
	}

	function collectionElement(type:Type, position:Position, node:String):CPrimitiveTypeMapping {
		return switch CPrimitiveTypeMapper.map(applyCurrentSpecialization(type), context.profile) {
			case CTPrimitive(mapping):
				final admitted = mapping.nullability == CPNonNullable && switch mapping.irType {
					case IRTBool | IRTInt(_, _) | IRTFloat(32) | IRTFloat(64): true;
					case _: false;
				};
				if (!admitted) {
					unsupportedAt(position, ("" + node + ":collection-element:" + mapping.cSpelling));
				}
				mapping;
			case CTReference(identity, nullable):
				unsupportedAt(position, ("" + node + ":collection-element:reference-" + identity + "-" + (nullable ? "nullable" : "non-null")));
			case CTNativePointer(identity, nullable):
				unsupportedAt(position, ("" + node + ":collection-element:native-pointer-" + identity + "-" + (nullable ? "nullable" : "non-null")));
			case CTUnsupported(reason):
				unsupportedAt(position, '$node:collection-element:$reason');
		};
	}

	function stableTypeIdentity(type:Type, position:Position, node:String):String {
		return switch applyCurrentSpecialization(type) {
			case TMono(reference):
				final resolved = reference.get();
				resolved == null ? unsupportedAt(position, '$node:unresolved') : stableTypeIdentity(resolved, position, node);
			case TLazy(resolve): stableTypeIdentity(resolve(), position, node);
			case TType(reference, _):
				final value = reference.get();
				value.pack.concat([value.name]).join(".");
			case TAbstract(reference, _):
				final value = reference.get();
				value.pack.concat([value.name]).join(".");
			case TInst(reference, _):
				final value = reference.get();
				value.pack.concat([value.name]).join(".");
			case TEnum(reference, _):
				final value = reference.get();
				value.pack.concat([value.name]).join(".");
			case _: unsupportedAt(position, '$node:requires-named-type');
		};
	}

	static function unwrapExpression(expression:TypedExpr):TypedExpr {
		return switch expression.expr {
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): unwrapExpression(inner);
			case _: expression;
		};
	}

	/**
		Recognize a payload read from an enum local that keeps its value.

		The local must belong to this function, as a declaration or a parameter, and
		no assignment may target it, also not in a nested function. The answer does
		not follow the order of statements: one assignment anywhere is enough to
		give each payload binding of that local its own reference.
	**/
	function isPayloadOfStableEnum(expression:TypedExpr):Bool
		return switch unwrapExpression(expression).expr {
			case TEnumParameter(owner, _, _):
				switch unwrapExpression(owner).expr {
					case TLocal(variable): stableLocals().exists(variable.id);
					case _: false;
				}
			case _: false;
		};

	/** List the parameters and declared locals that no assignment targets, once per function. */
	function stableLocals():Map<Int, Bool> {
		final known = stableLocalIds;
		if (known != null)
			return known;
		final stable:Map<Int, Bool> = [];
		final assigned:Map<Int, Bool> = [];
		for (parameter in prepared.parameters)
			stable.set(parameter.compilerId, true);
		function visit(expression:TypedExpr):Void {
			switch expression.expr {
				case TVar(variable, _):
					stable.set(variable.id, true);
				case TBinop(OpAssign | OpAssignOp(_), target, _):
					switch unwrapExpression(target).expr {
						case TLocal(variable): assigned.set(variable.id, true);
						case _:
					}
				case _:
			}
			TypedExprTools.iter(expression, visit);
		}
		visit(prepared.bodyExpression);
		for (compilerId in assigned.keys())
			stable.remove(compilerId);
		stableLocalIds = stable;
		return stable;
	}

	static function isAbstractMethod(callee:TypedExpr, ownerPath:String, methodName:String):Bool {
		return switch unwrapExpression(callee).expr {
			case TField(_, FStatic(classReference, fieldReference)) if (fieldReference.get().name == methodName):
				switch classReference.get().kind {
					case KAbstractImpl(abstractReference):
						final owner = abstractReference.get();
						owner.pack.concat([owner.name]).join(".") == ownerPath;
					case _: false;
				}
			case _: false;
		};
	}

	/** Return the exact `c.Atomic` method named by one abstract implementation call. */
	static function atomicMethodName(callee:TypedExpr):Null<String> {
		return switch unwrapExpression(callee).expr {
			case TField(_, FStatic(classReference, fieldReference)):
				switch classReference.get().kind {
					case KAbstractImpl(abstractReference): final owner = abstractReference.get(); owner.pack.length == 1 && owner.pack[0] == "c" && owner.name == "Atomic" ? fieldReference.get()
							.name : null;
					case _: null;
				}
			case _: null;
		};
	}

	/** Lower one address-based C11 atomic operation into typed semantic IR. */
	function lowerAtomicCall(expression:TypedExpr, method:String, arguments:Array<TypedExpr>):LoweredValue {
		if (method == "_hx_new")
			return unsupported(expression, "TCall(c.Atomic.new:requires-owner-field-initializer)");
		if (arguments.length == 0)
			return unsupported(expression, 'TCall(c.Atomic.$method:missing-receiver)');
		final receiver = lowerPlace(arguments[0]);
		final element = receiver.mapping.atomicElement();
		if (element == null)
			return unsupported(arguments[0], 'TCall(c.Atomic.$method:receiver-not-atomic)');
		final resultMapping = bodyValueType(expression.t, expression.pos, 'TCall(c.Atomic.$method:result-type)');
		if (typeKey(resultMapping.irType) != typeKey(element.irType))
			return unsupported(expression,
				("TCall(c.Atomic." + (method) + ":result-type=" + (resultMapping.cSpelling) + ",expected=" + (element.cSpelling) + ")"));
		final values:Array<String> = [];
		var successOrder = IRMO_SequentiallyConsistent;
		var failureOrder = IRMO_SequentiallyConsistent;
		final expectedCount = switch method {
			case "load": 2;
			case "store" | "exchange" | "fetchAdd" | "fetchSub" | "fetchAnd" | "fetchOr" | "fetchXor": 3;
			case "compareExchange": 5;
			case _: return unsupported(expression, 'TCall(c.Atomic.$method:not-admitted)');
		};
		if (arguments.length != expectedCount)
			return unsupported(expression, 'TCall(c.Atomic.$method:argument-count=${arguments.length},expected=$expectedCount)');
		if (method != "load") {
			final value = coerce(lowerValue(arguments[1], element), element, arguments[1].pos, 'TCall(c.Atomic.$method:value)');
			values.push(value.id);
		}
		if (method == "compareExchange") {
			final replacement = coerce(lowerValue(arguments[2], element), element, arguments[2].pos, "TCall(c.Atomic.compareExchange:replacement)");
			values.push(replacement.id);
			successOrder = requireAtomicMemoryOrder(arguments[3], "compareExchange-success");
			failureOrder = requireAtomicMemoryOrder(arguments[4], "compareExchange-failure");
		} else {
			successOrder = requireAtomicMemoryOrder(arguments[expectedCount - 1], method);
		}
		final result:HxcIRResult = {id: nextValueId(), type: element.irType};
		final operation:HxcIRAtomicInstruction = switch method {
			case "load": IRALoad(receiver.place, successOrder);
			case "store": IRAStore(receiver.place, values[0], successOrder);
			case "exchange": IRAExchange(receiver.place, values[0], successOrder);
			case "compareExchange": IRACompareExchange(receiver.place, values[0], values[1], successOrder, failureOrder);
			case "fetchAdd": IRAFetchAdd(receiver.place, values[0], successOrder);
			case "fetchSub": IRAFetchSub(receiver.place, values[0], successOrder);
			case "fetchAnd": IRAFetchAnd(receiver.place, values[0], successOrder);
			case "fetchOr": IRAFetchOr(receiver.place, values[0], successOrder);
			case "fetchXor": IRAFetchXor(receiver.place, values[0], successOrder);
			case _: return unsupported(expression, 'TCall(c.Atomic.$method:not-admitted)');
		};
		appendInstruction(result, IRIOAtomic(operation), sourceSpan(expression.pos), 'c11-atomic-$method');
		registerValueTemporary(result.id, 'c11-atomic-$method-result');
		return {id: result.id, type: result.type, mapping: element};
	}

	/** Parse the closed `c.MemoryOrder` value before C token selection. */
	function requireAtomicMemoryOrder(expression:TypedExpr, role:String):HxcIRMemoryOrder {
		final value = switch unwrapExpression(expression).expr {
			case TConst(TString(text)): text;
			case _: return unsupported(expression, 'TCall(c.Atomic:$role:memory-order-must-be-constant)');
		};
		return switch value {
			case "relaxed": IRMO_Relaxed;
			case "consume": IRMO_Consume;
			case "acquire": IRMO_Acquire;
			case "release": IRMO_Release;
			case "acq_rel": IRMO_AcquireRelease;
			case "seq_cst": IRMO_SequentiallyConsistent;
			case _: unsupported(expression, 'TCall(c.Atomic:$role:unknown-memory-order=$value)');
		};
	}

	static function fieldAccessName(access:FieldAccess):String {
		return switch access {
			case FInstance(_, _, field) | FStatic(_, field) | FAnon(field) | FClosure(_, field): field.get().name;
			case FDynamic(name): name;
			case FEnum(_, field): field.name;
		};
	}

	public static function typeKey(type:HxcIRTypeRef):String {
		return switch type {
			case IRTBool: "bool";
			case IRTInt(width, signed): ("" + (signed ? "i" : "u") + width);
			case IRTAbiInteger(kind): 'abi:$kind';
			case IRTFloat(width): 'f$width';
			case IRTAtomic(element): ("atomic<" + (typeKey(element)) + ">");
			case IRTString: "string-utf8";
			case IRTManagedString: "managed-string-utf8";
			case IRTCString: "cstring-borrowed-literal";
			case IRTCallScopedCString: "cstring-call-borrow";
			case IRTMutableCStringBuffer: "mutable-cstring-buffer-call-borrow";
			case IRTVoid: "void";
			case IRTInstance(instanceId): 'instance:$instanceId';
			case IRTPointer(pointee, nullable): ("pointer:" + (nullable ? "nullable" : "nonnull") + "<" + (typeKey(pointee)) + ">");
			case IRTNullable(inner, representation): ("nullable:" + representation + "<" + (typeKey(inner)) + ">");
			case IRTFunction(parameters, result): ("function(" + (parameters.map(typeKey).join(",")) + ")->" + (typeKey(result)));
			case IRTFixedArray(element, length, witnessId): ("fixed-array:" + length + ":" + witnessId + "<" + (typeKey(element)) + ">");
			case IRTSpan(element, mutable): ("span:" + (mutable ? "mutable" : "const") + "<" + (typeKey(element)) + ">");
			case IRTDynamic: "dynamic";
		};
	}

	static function isNullableClassReference(type:HxcIRTypeRef):Bool {
		return switch type {
			case IRTPointer(IRTInstance(_), true): true;
			case _: false;
		};
	}

	function requireConstantType(type:HxcIRTypeRef, expression:TypedExpr, family:String, predicate:HxcIRTypeRef->Bool):Void {
		if (!predicate(type)) {
			unsupported(expression, 'TConst($family:type-mismatch)');
		}
	}

	function instruction(result:Null<HxcIRResult>, kind:HxcIRInstructionKind, source:HxcSourceSpan, role:String):HxcIRInstruction {
		return {
			id: ("instruction." + (instructionOrdinal++) + "." + role),
			result: result,
			kind: kind,
			source: source
		};
	}

	function nextValueId():String
		return ("value." + (valueOrdinal++));

	function unsupported<T>(expression:TypedExpr, node:String):T
		return unsupportedAt(expression.pos, node);

	function unsupportedAt<T>(position:Position, node:String):T {
		final source = sourceSpan(position);
		throw new CBodyLoweringError(HxcIRDiagnostic.unsupportedTypedAstNode(Std.string(context.profile), node, functionContext, source), position);
	}

	function invalidAbi<T>(expression:TypedExpr, detail:String):T {
		final source = sourceSpan(expression.pos);
		throw new CBodyLoweringError(HxcIRDiagnostic.invalidAbiBoundary(Std.string(context.profile), functionContext, detail, source), expression.pos);
	}

	function canonicalFloat(value:String, expression:TypedExpr):String {
		var text = value;
		var sign = "";
		if (StringTools.startsWith(text, "+") || StringTools.startsWith(text, "-")) {
			sign = StringTools.startsWith(text, "-") ? "-" : "";
			text = text.substr(1);
		}
		var exponentText:Null<String> = null;
		var exponentIndex = text.indexOf("e");
		if (exponentIndex == -1) {
			exponentIndex = text.indexOf("E");
		}
		if (exponentIndex != -1) {
			if (text.indexOf("e", exponentIndex + 1) != -1 || text.indexOf("E", exponentIndex + 1) != -1) {
				unsupported(expression, 'TConst(TFloat:$value)');
			}
			exponentText = text.substr(exponentIndex + 1);
			text = text.substr(0, exponentIndex);
		}
		final dot = text.indexOf(".");
		if (dot != -1 && text.indexOf(".", dot + 1) != -1) {
			unsupported(expression, 'TConst(TFloat:$value)');
		}
		var whole = dot == -1 ? text : text.substr(0, dot);
		var fraction:Null<String> = dot == -1 ? null : text.substr(dot + 1);
		if ((whole == "" && (fraction == null || fraction == ""))
			|| !decimalDigits(whole)
			|| fraction != null
			&& !decimalDigits(fraction)) {
			unsupported(expression, 'TConst(TFloat:$value)');
		}
		whole = canonicalDigits(whole == "" ? "0" : whole);
		if (fraction != null && fraction == "") {
			fraction = "0";
		}
		var exponent = "";
		if (exponentText != null) {
			final parsed = Std.parseInt(exponentText);
			if (parsed == null) {
				unsupported(expression, 'TConst(TFloat:$value)');
			}
			exponent = 'e$parsed';
		}
		if (fraction == null && exponent == "") {
			fraction = "0";
		}
		return sign + whole + (fraction == null ? "" : "." + fraction) + exponent;
	}

	static function decimalDigits(value:String):Bool {
		for (index in 0...value.length) {
			final code = value.charCodeAt(index);
			if (code == null || code < 0x30 || code > 0x39) {
				return false;
			}
		}
		return true;
	}

	static function canonicalDigits(value:String):String {
		var index = 0;
		while (index + 1 < value.length && value.charCodeAt(index) == 0x30) {
			index++;
		}
		return value.substr(index);
	}

	public static function nodeName(expression:TypedExpr):String {
		return switch expression.expr {
			case TConst(value): ("TConst(" + (constantName(value)) + ")");
			case TLocal(variable): ("TLocal(" + variable.name + ")");
			case TArray(_, _): "TArray";
			case TBinop(operation, _, _): 'TBinop($operation)';
			case TField(_, _): "TField";
			case TTypeExpr(_): "TTypeExpr";
			case TParenthesis(_): "TParenthesis";
			case TObjectDecl(_): "TObjectDecl";
			case TArrayDecl(_): "TArrayDecl";
			case TCall(_, _): "TCall";
			case TNew(_, _, _): "TNew";
			case TUnop(operation, flag, _): 'TUnop($operation,$flag)';
			case TFunction(_): "TFunction";
			case TVar(variable, _): ("TVar(" + variable.name + ")");
			case TBlock(_): "TBlock";
			case TFor(_, _, _): "TFor";
			case TIf(_, _, _): "TIf";
			case TWhile(_, _, _): "TWhile";
			case TSwitch(_, _, _): "TSwitch";
			case TTry(_, _): "TTry";
			case TReturn(_): "TReturn";
			case TBreak: "TBreak";
			case TContinue: "TContinue";
			case TThrow(_): "TThrow";
			case TCast(_, _): "TCast";
			case TMeta(metadata, _): ("TMeta(" + metadata.name + ")");
			case TEnumParameter(_, _, _): "TEnumParameter";
			case TEnumIndex(_): "TEnumIndex";
			case TIdent(value): 'TIdent($value)';
		};
	}

	static function constantName(value:TConstant):String {
		return switch value {
			case TInt(_): "TInt";
			case TFloat(_): "TFloat";
			case TString(_): "TString";
			case TBool(_): "TBool";
			case TNull: "TNull";
			case TThis: "TThis";
			case TSuper: "TSuper";
		};
	}
}
#else
class CBodyLowering {
	public function new() {}
}
#end
