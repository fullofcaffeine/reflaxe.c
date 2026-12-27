package reflaxe.c;

#if (macro || reflaxe_runtime)
import haxe.Json;
import haxe.macro.Context;
import haxe.macro.Type;
import reflaxe.GenericCompiler;
import reflaxe.data.ClassFuncData;
import reflaxe.data.ClassVarData;
import reflaxe.data.EnumOptionData;
import reflaxe.output.DataAndFileInfo;
import reflaxe.output.StringOrBytes;
import reflaxe.c.NativeSha256;
import reflaxe.c.CDiagnostic.CDiagnosticId;
import reflaxe.c.CPhaseTiming.CProfileCounterId;
import reflaxe.c.CPhaseTiming.CPhaseTimer;
import reflaxe.c.CPhaseTiming.CPhaseTimingId;
import reflaxe.c.emit.GeneratedFile;
import reflaxe.c.emit.GeneratedFileDigestCache;
import reflaxe.c.emit.ProjectEmissionError;
import reflaxe.c.emit.ReflaxeOutputWriter;
import reflaxe.c.frontend.TypedAstNormalizer;
import reflaxe.c.frontend.TypedProgramInput;
import reflaxe.c.frontend.NamedRecordSourceProvenance.NamedRecordSourceProvenanceError;
import reflaxe.c.lowering.CBodyControlFlowPlanCache;
import reflaxe.c.lowering.CClassHierarchyMemo;
import reflaxe.c.semantics.CDeclarationFacts;
import reflaxe.c.lowering.CBodyFunctionReplayCache;
import reflaxe.c.naming.CSymbolRegistry;

/** Reflaxe adapter. Semantic lowering remains in `CCompiler`. */
class CReflaxeCompiler extends GenericCompiler<Bool, Bool, Bool, Bool, Bool> {
	var pendingProgram:Null<TypedProgramInput> = null;
	var currentProgram:Null<TypedProgramInput> = null;
	var generatedFiles:Array<GeneratedFile> = [];
	var compilationContext:Null<CompilationContext> = null;
	var targetTimer:Null<CPhaseTimer> = null;
	var outputTimer:Null<CPhaseTimer> = null;

	public function new() {
		super();
	}

	override public function filterTypes(moduleTypes:Array<ModuleType>):Array<ModuleType> {
		// The first compiler hook of a request: source files are hashed during
		// capture, so the native SHA-256 helper's request starts here. The
		// wrappers here and in onCompileEnd and generateFilesManually close the
		// helper on a thrown error and rethrow the same value; Eval then reports
		// the uncaught exception at that `throw`, not at its original site.
		NativeSha256.beginRequest(Context.defined(NativeSha256.DISABLE_DEFINE));
		try {
			return captureTypes(moduleTypes);
		} catch (error:haxe.Exception) {
			NativeSha256.endRequest();
			CDeclarationFacts.endRequest();
			throw error;
		}
	}

	function captureTypes(moduleTypes:Array<ModuleType>):Array<ModuleType> {
		// This runs before Reflaxe filters callbacks, so typedefs and externs are
		// retained even when no individual callback would compile them. Capture
		// expressions now as well: the framework may replace field expressions
		// during later callback preprocessing.
		CPhaseTiming.beginRequest();
		CSingleRequestMode.beginRequest();
		final capturedModules = moduleTypes.copy();
		if (Context.defined("reflaxe_c_test_reverse_typed_modules")) {
			capturedModules.reverse();
		}
		final captureTimer = CPhaseTiming.start(CPTypedInputCapture);
		try {
			pendingProgram = TypedAstNormalizer.normalize(capturedModules, getMainModule(), getMainExpr());
		} catch (error:NamedRecordSourceProvenanceError) {
			CDiagnostic.fatal(CDiagnosticId.InternalCompilerError, error.detail, error.position);
		}
		final captured = pendingProgram;
		if (captured != null) {
			CPhaseTiming.setCounter(CPCounterTypedModules, captured.modules.length);
			CPhaseTiming.setCounter(CPCounterTypedDeclarations, captured.declarations.length);
			CPhaseTiming.setCounter(CPCounterTypedExpressionRoots, captured.expressionRoots.length);
		}
		CPhaseTiming.stop(captureTimer);
		return moduleTypes;
	}

	override public function onCompileStart():Void {
		// Every compilation gets fresh mutable state. Never cache a context across
		// compiler-server requests.
		targetTimer = CPhaseTiming.start(CPTargetPipeline);
		final profile = ProfileResolver.resolve();
		final buildMode = BuildModeResolver.resolve(profile);
		CPhaseTiming.describeRequest(Std.string(profile), Std.string(buildMode));
		// These caches only help a later request of the same process.
		final keepsEvidence = !CSingleRequestMode.isActive();
		GeneratedFileDigestCache.beginRequest(keepsEvidence && !Context.defined(GeneratedFileDigestCache.DISABLE_DEFINE));
		CBodyControlFlowPlanCache.beginRequest(keepsEvidence && !Context.defined(CBodyControlFlowPlanCache.DISABLE_DEFINE));
		CBodyFunctionReplayCache.beginRequest(keepsEvidence && !Context.defined(CBodyFunctionReplayCache.DISABLE_DEFINE));
		CSymbolRegistry.beginCacheRequest(keepsEvidence && !Context.defined(CSymbolRegistry.DISABLE_CACHE_DEFINE));
		CClassHierarchyMemo.beginRequest(!Context.defined(CClassHierarchyMemo.DISABLE_DEFINE));
		CDeclarationFacts.beginRequest(!Context.defined(CDeclarationFacts.DISABLE_DEFINE));
		compilationContext = new CompilationContext(profile, buildMode);
		generatedFiles = [];
		currentProgram = pendingProgram;
		pendingProgram = null;
	}

	override public function onCompileEnd():Void {
		try {
			compileRequest();
		} catch (error:haxe.Exception) {
			NativeSha256.endRequest();
			CDeclarationFacts.endRequest();
			throw error;
		}
	}

	function compileRequest():Void {
		final context = requireContext();
		final program = currentProgram;
		currentProgram = null;
		if (program == null) {
			CDiagnostic.fatal(CDiagnosticId.InternalCompilerError, "typed-program capture was missing at compile end", Context.currentPos(), context.profile);
			return;
		}
		context.setTypedProgram(program);
		generatedFiles = new CCompiler(context).compileModules(program);
		// Hierarchy answers and declaration facts are valid only for this request's typed program.
		CClassHierarchyMemo.endRequest();
		CDeclarationFacts.endRequest();
		CPhaseTiming.stop(targetTimer);
		targetTimer = null;
	}

	override public function generateFilesManually():Void {
		try {
			writeGeneratedFiles();
		} catch (error:haxe.Exception) {
			NativeSha256.endRequest();
			CDeclarationFacts.endRequest();
			throw error;
		}
	}

	function writeGeneratedFiles():Void {
		if (output == null) {
			GeneratedFileDigestCache.abortRequest();
			NativeSha256.endRequest();
			CBodyControlFlowPlanCache.abortRequest();
			CBodyFunctionReplayCache.abortRequest();
			CSymbolRegistry.abortCacheRequest();
			CClassHierarchyMemo.endRequest();
			CDiagnostic.fatal(CDiagnosticId.InternalCompilerError, "Reflaxe output manager is not initialized", Context.currentPos());
			return;
		}

		outputTimer = CPhaseTiming.start(CPOutputOwnership);
		try {
			new ReflaxeOutputWriter().write(output, generatedFiles);
		} catch (error:ProjectEmissionError) {
			CPhaseTiming.stop(outputTimer);
			outputTimer = null;
			GeneratedFileDigestCache.abortRequest();
			NativeSha256.endRequest();
			CBodyControlFlowPlanCache.abortRequest();
			CBodyFunctionReplayCache.abortRequest();
			CSymbolRegistry.abortCacheRequest();
			CClassHierarchyMemo.endRequest();
			CDiagnostic.fatal(error.diagnosticId, error.detail, Context.currentPos());
		}
	}

	/**
		Commit warm digest evidence only after Reflaxe finishes output ownership.

		`generateFilesManually` writes the planned artifacts, but Reflaxe still
		has to apply its stale-file policy and write ownership metadata afterward.
		`onOutputComplete` is the first hook after that whole
		transaction. A failure before this hook therefore leaves the previous
		successful cache generation untouched.
	**/
	override public function onOutputComplete():Void {
		CPhaseTiming.stop(outputTimer);
		outputTimer = null;
		final functionReplayStats = CBodyFunctionReplayCache.completeRequest();
		final controlFlowStats = CBodyControlFlowPlanCache.completeRequest();
		GeneratedFileDigestCache.completeRequest(generatedFiles);
		final digests = NativeSha256.requestCounts();
		CPhaseTiming.setCounter(CPCounterDigestNativeCalls, digests.nativeCalls);
		CPhaseTiming.setCounterFloat(CPCounterDigestNativeBytes, digests.nativeBytes);
		CPhaseTiming.setCounter(CPCounterDigestEvalCalls, digests.evalCalls);
		CPhaseTiming.setCounterFloat(CPCounterDigestEvalBytes, digests.evalBytes);
		CPhaseTiming.setCounter(CPCounterDigestNativeHelpers, digests.helpersStarted);
		NativeSha256.endRequest();
		CSymbolRegistry.completeCacheRequest();
		if (Context.defined(CBodyFunctionReplayCache.REPORT_DEFINE))
			Sys.println(CBodyFunctionReplayCache.REPORT_PREFIX + Json.stringify(functionReplayStats));
		if (Context.defined(CBodyControlFlowPlanCache.REPORT_DEFINE))
			Sys.println(CBodyControlFlowPlanCache.REPORT_PREFIX + Json.stringify(controlFlowStats));
		CPhaseTiming.finishRequest();
	}

	public function generateOutputIterator():Iterator<DataAndFileInfo<StringOrBytes>> {
		final empty:Array<DataAndFileInfo<StringOrBytes>> = [];
		return empty.iterator();
	}

	/**
		Skip callback field preparation after the complete typed program is captured.

		This adapter emits through onCompileEnd. Its class callback consumes none
		of Reflaxe's prepared fields; reachability, inheritance, and validation belong
		to the whole-program compiler and still use the captured declarations.
	**/
	override public function shouldGenerateClass(classType:ClassType):Bool
		return false;

	/** Enum declarations are likewise emitted from the captured whole program. */
	override public function shouldGenerateEnum(enumType:EnumType):Bool
		return false;

	public function compileClassImpl(classType:ClassType, varFields:Array<ClassVarData>, funcFields:Array<ClassFuncData>):Null<Bool> {
		// Selection is intentionally deferred to the whole-program compiler so it
		// can reason about layout, initialization order, runtime slices, and ABI.
		return null;
	}

	public function compileEnumImpl(enumType:EnumType, options:Array<EnumOptionData>):Null<Bool> {
		return null;
	}

	public function compileExpressionImpl(expr:TypedExpr, topLevel:Bool):Null<Bool> {
		return null;
	}

	function requireContext():CompilationContext {
		return switch compilationContext {
			case null:
				CDiagnostic.fatal(CDiagnosticId.InternalCompilerError, "missing per-build CompilationContext", Context.currentPos());
			case context:
				context;
		};
	}
}
#else
class CReflaxeCompiler {
	public function new() {}
}
#end
