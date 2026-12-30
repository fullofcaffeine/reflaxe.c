package reflaxe.c;

#if (macro || reflaxe_runtime)
import haxe.macro.Compiler;
import haxe.macro.Context;
import haxe.macro.Expr.Position;
import haxe.macro.Type;
import haxe.Json;
import reflaxe.c.ast.CAST.CIdentifier;
import reflaxe.c.ast.CAST.CDecl;
import reflaxe.c.CDiagnostic.CDiagnosticId;
import reflaxe.c.CPhaseTiming.CDetailTimingId;
import reflaxe.c.CPhaseTiming.CProfileCounterId;
import reflaxe.c.CPhaseTiming.CPhaseTimingId;
import reflaxe.c.emit.CProjectEmitter;
import reflaxe.c.emit.CProjectEmitter.CProjectCompilationStatus;
import reflaxe.c.emit.CProjectEmitter.CProjectEnvironment;
import reflaxe.c.emit.CProjectEmitter.CProjectRuntimeDiagnostics;
import reflaxe.c.emit.CProjectEmitter.CProjectRuntimePolicy;
import reflaxe.c.emit.CProjectEmitter.CProjectRuntimeReportDetail;
import reflaxe.c.emit.CProjectEmitter.CProjectStandard;
import reflaxe.c.emit.CProjectEmitter.CProjectSymbolReportDetail;
import reflaxe.c.emit.CProjectLayout;
import reflaxe.c.emit.CProjectLayout.CProjectLayoutPlan;
import reflaxe.c.emit.CProjectLayout.CProjectLayoutPlanner;
import reflaxe.c.emit.CStaticFunctionProjectEmitter;
import reflaxe.c.emit.GeneratedFile;
import reflaxe.c.emit.GeneratedFile.GeneratedFileKind;
import reflaxe.c.emit.ProjectEmissionError;
import reflaxe.c.frontend.TypedAstInventory;
import reflaxe.c.frontend.IncrementalInputInventory;
import reflaxe.c.frontend.TypedProgramInput;
import reflaxe.c.frontend.TypedProgramInput.TypedAstDeclaration;
import reflaxe.c.frontend.TypedProgramInput.TypedAstEntryPoint;
import reflaxe.c.lowering.CBodyEmissionError;
import reflaxe.c.lowering.CBodyLowering;
import reflaxe.c.lowering.CBodyLowering.CBodyFunctionInput;
import reflaxe.c.lowering.CBodyLowering.CBodyGlobalInput;
import reflaxe.c.lowering.CBodyLowering.CBodyInitializerInput;
import reflaxe.c.lowering.CBodyLowering.CBodyLoweringResult;
import reflaxe.c.lowering.CBodyLowering.CBodyRuntimeRequirement;
import reflaxe.c.lowering.CBodyConstructor.CBodyConstructorInput;
import reflaxe.c.lowering.CBodyLoweringError;
import reflaxe.c.lowering.CDispatchReport.CDispatchReportBuilder;
import reflaxe.c.lowering.CDispatchReport.CDispatchReportSnapshot;
import reflaxe.c.lowering.CGenericSpecializationReport.CGenericSpecializationReportBuilder;
import reflaxe.c.lowering.CStaticFunctionGraph;
import reflaxe.c.lowering.CStaticFunctionGraph.CStaticFunctionGraphCollector;
import reflaxe.c.macros.TypedCContractMacro;
import reflaxe.c.ir.HxcIRValidationError;
import reflaxe.c.ir.HxcIRValidator.ValidatedHxcIRProgram;
import reflaxe.c.naming.CSymbolRequest;
import reflaxe.c.plan.CStaticInitializationError;
import reflaxe.c.plan.CStaticInitializationPlanner;
import reflaxe.c.runtime.RuntimeAbiContract;
import reflaxe.c.runtime.RuntimeFeatureCatalog;
import reflaxe.c.runtime.RuntimeFeatureError;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimeFeatureId;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimeFeaturePlanSnapshot;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimeNoRuntimeEvidence;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimeNoRuntimeScope;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimePlanningPurpose;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimePlanningRequest;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimeRequirementCandidate;
import reflaxe.c.runtime.RuntimeFeaturePackager;
import reflaxe.c.runtime.RuntimeFeaturePackager.PackageRuntimeArtifactSource;
import reflaxe.c.runtime.RuntimeFeaturePlanner;
import reflaxe.c.runtime.RuntimeRequirementAnalyzer;

private typedef ResolvedRuntimePolicy = {
	final value:CProjectRuntimePolicy;
	final provenance:String;
}

private typedef ResolvedRuntimeDiagnostics = {
	final value:CProjectRuntimeDiagnostics;
	final provenance:String;
}

private typedef ResolvedProjectConfiguration = {
	final environment:CProjectEnvironment;
	final cStandard:CProjectStandard;
	final projectLayout:CProjectLayout;
	final runtimePolicy:CProjectRuntimePolicy;
	final runtimePolicyProvenance:String;
	final runtimeDiagnostics:CProjectRuntimeDiagnostics;
	final runtimeDiagnosticsProvenance:String;
	final symbolReportDetail:CProjectSymbolReportDetail;
	final runtimeReportDetail:CProjectRuntimeReportDetail;
}

private typedef StaticInitializationInspection = {
	final schemaVersion:Int;
	final plan:reflaxe.c.plan.CStaticInitializationModel.CStaticInitializationSnapshot;
	final hxcir:String;
}

private typedef ConstructorInspectionRecord = {
	final id:String;
	final haxePath:String;
	final instanceId:String;
	final elided:Bool;
	final canFail:Bool;
	final cName:Null<String>;
}

private typedef ConstructorLoweringInspection = {
	final schemaVersion:Int;
	final profile:String;
	final constructors:Array<ConstructorInspectionRecord>;
	final hxcir:String;
}

private typedef VirtualDispatchInspection = {
	final schemaVersion:Int;
	final profile:String;
	final dispatch:CDispatchReportSnapshot;
	final hxcir:String;
}

/** Whole-program adapter into the primitive static-function executable slice. */
class CCompiler {
	public static inline final INSPECTION_REPORTS_DEFINE = "hxc_inspection_reports";
	public static inline final STATIC_INITIALIZATION_REPORT_DEFINE = "reflaxe_c_static_initialization_report";
	public static inline final STATIC_INITIALIZATION_REPORT_PREFIX = "HXC_STATIC_INITIALIZATION=";
	public static inline final CONSTRUCTOR_LOWERING_REPORT_DEFINE = "reflaxe_c_constructor_lowering_report";
	public static inline final CONSTRUCTOR_LOWERING_REPORT_PREFIX = "HXC_CONSTRUCTOR_LOWERING=";
	public static inline final VIRTUAL_DISPATCH_REPORT_DEFINE = "reflaxe_c_virtual_dispatch_report";
	public static inline final VIRTUAL_DISPATCH_REPORT_PREFIX = "HXC_VIRTUAL_DISPATCH=";

	final context:CompilationContext;

	public function new(context:CompilationContext) {
		this.context = context;
	}

	public function compileModules(program:TypedProgramInput):Array<GeneratedFile> {
		if (context.typedProgram != program) {
			CDiagnostic.fatal(CDiagnosticId.InternalCompilerError, "whole-program compiler received an input outside its per-build CompilationContext",
				compilationPosition(), context.profile);
		}
		final typedInventory = Context.defined(TypedAstInventory.REPORT_DEFINE)
			|| Context.defined(INSPECTION_REPORTS_DEFINE) ? TypedAstInventory.snapshot(program) : null;
		if (Context.defined(TypedAstInventory.REPORT_DEFINE)) {
			Sys.println(TypedAstInventory.REPORT_PREFIX + Json.stringify(typedInventory));
		}
		if (Context.defined(IncrementalInputInventory.REPORT_DEFINE)) {
			Sys.println(IncrementalInputInventory.REPORT_PREFIX + Json.stringify(IncrementalInputInventory.snapshot(program)));
		}
		final input:CBodyFunctionInput = switch mainBodyInput(program) {
			case null:
				CDiagnostic.fatal(CDiagnosticId.LoweringNotImplemented,
					"reflaxe.c could not identify a typed static main body for the admitted body-lowering slice; no C was emitted.", compilationPosition(),
					context.profile);
			case value:
				value;
		};
		try {
			final configurationTimer = CPhaseTiming.start(CPConfigurationAndContracts);
			final configuration = resolveProjectConfiguration(context.profile);
			final typedCContract = TypedCContractMacro.collect(program.rawModules);
			if (configuration.environment != CProjectEnvironment.Hosted) {
				CDiagnostic.fatal(CDiagnosticId.LoweringNotImplemented,
					"direct executable entry emission currently requires the hosted environment; `" + configuration.environment + "` remains fail-closed.",
					input.expression.pos, context.profile);
			}
			CPhaseTiming.stop(configurationTimer);
			final analysisTimer = CPhaseTiming.start(CPWholeProgramAnalysis);
			final entryFunctionId = CBodyLowering.functionId(input.declarationPath, input.fieldName);
			CPhaseTiming.startProgressDetail("static initialization analysis");
			final staticInitializationTimer = CPhaseTiming.startDetail(CDTAnalysisStaticInitialization);
			final staticInitialization = new CStaticInitializationPlanner().plan(program, entryFunctionId);
			CPhaseTiming.stopDetail(staticInitializationTimer);
			CPhaseTiming.stopProgressDetail("static initialization analysis");
			context.setStaticInitialization(staticInitialization.snapshot);
			CPhaseTiming.startProgressDetail("reachable function graph analysis");
			final graph = new CStaticFunctionGraphCollector(context).collect(input, program, staticInitialization.initializerInputs);
			CPhaseTiming.stopProgressDetail("reachable function graph analysis");
			final entryRequest = new CSymbolRequest(CSKStaticInitializer, ["compiler", "executable-entry-point", graph.entryFunctionId],
				CNSOrdinary("translation-unit"), CSVInternal, "main");
			final initializationRequest:Null<CSymbolRequest> = staticInitialization.executionFunctionIds.length == 0 ? null : new CSymbolRequest(CSKStaticInitializer,
				["compiler", "static-initialization", "hosted-executable", graph.entryFunctionId], CNSOrdinary("translation-unit"),
				CSVInternal, null, [], [], null, input.readableDeclarationPath == null ? null : [input.readableDeclarationPath, "static-initialization"]);
			final layoutPlanner = new CProjectLayoutPlanner();
			CPhaseTiming.startProgressDetail("header guard layout analysis");
			final guardLayout = layoutPlanner.plan(configuration.projectLayout,
				projectModulePaths(program, graph.functions, graph.globals, graph.constructors, staticInitialization.initializerInputs));
			final headerGuardRequests:Map<String, CSymbolRequest> = [];
			for (headerPath in guardLayout.headerPaths) {
				final request = guardLayout.guardRequest(headerPath);
				headerGuardRequests.set(headerPath, request);
				context.symbols.register(request);
			}
			context.symbols.register(entryRequest);
			if (initializationRequest != null) {
				context.symbols.register(initializationRequest);
			}
			CPhaseTiming.stopProgressDetail("header guard layout analysis");
			CPhaseTiming.stop(analysisTimer);
			final loweringTimer = CPhaseTiming.start(CPSemanticLowering);
			final captureHxcIRDump = Context.defined(STATIC_INITIALIZATION_REPORT_DEFINE)
				|| Context.defined(CONSTRUCTOR_LOWERING_REPORT_DEFINE)
				|| Context.defined(VIRTUAL_DISPATCH_REPORT_DEFINE)
				|| Context.defined(INSPECTION_REPORTS_DEFINE);
			final lowered = new CBodyLowering(context).lower(graph.functions, graph.globals, staticInitialization.initializerInputs, graph.constructors,
				graph.dispatch, program, typedCContract, captureHxcIRDump, resolveKeepAllRootFrames(context.profile));
			CPhaseTiming.stop(loweringTimer);
			final projectLayout = layoutPlanner.plan(configuration.projectLayout, loweredProjectModulePaths(lowered));
			final dispatchReport = new CDispatchReportBuilder().build(graph.dispatch, lowered.dispatch);
			final reportTimer = CPhaseTiming.start(CPOptionalReports);
			if (Context.defined(STATIC_INITIALIZATION_REPORT_DEFINE)) {
				final inspection:StaticInitializationInspection = {
					schemaVersion: 1,
					plan: staticInitialization.snapshot,
					hxcir: requireHxcIRDump(lowered)
				};
				Sys.println(STATIC_INITIALIZATION_REPORT_PREFIX + Json.stringify(inspection));
			}
			if (Context.defined(CONSTRUCTOR_LOWERING_REPORT_DEFINE)) {
				final inspection:ConstructorLoweringInspection = {
					schemaVersion: 1,
					profile: Std.string(context.profile),
					constructors: lowered.constructors.map(value -> {
						id: value.id,
						haxePath: value.haxePath,
						instanceId: value.instanceId,
						elided: value.elided,
						canFail: value.canFail,
						cName: value.cName == null ? null : value.cName.value
					}),
					hxcir: requireHxcIRDump(lowered)
				};
				Sys.println(CONSTRUCTOR_LOWERING_REPORT_PREFIX + Json.stringify(inspection));
			}
			if (Context.defined(VIRTUAL_DISPATCH_REPORT_DEFINE) && dispatchReport != null) {
				final inspection:VirtualDispatchInspection = {
					schemaVersion: 1,
					profile: Std.string(context.profile),
					dispatch: dispatchReport,
					hxcir: requireHxcIRDump(lowered)
				};
				Sys.println(VIRTUAL_DISPATCH_REPORT_PREFIX + Json.stringify(inspection));
			}
			CPhaseTiming.stop(reportTimer);
			final runtimeTimer = CPhaseTiming.start(CPRuntimePlanning);
			final helperIds = lowered.helpers.map(helper -> helper.helperId);
			final directInstanceCallCount = dispatchReport == null ? 0 : dispatchReport.summary.directCalls;
			final indirectInstanceCallCount = dispatchReport == null ? 0 : dispatchReport.summary.indirectCalls;
			var virtualInstanceCallCount = 0;
			var interfaceInstanceCallCount = 0;
			if (dispatchReport != null)
				for (call in dispatchReport.calls)
					switch call.dispatch {
						case "virtual":
							virtualInstanceCallCount++;
						case "interface":
							interfaceInstanceCallCount++;
						case _:
					}
			final interfaceTypeCount = lowered.dispatch.layouts.filter(layout -> layout.prepared.isInterface()).length;
			final genericFunctionCount = graph.specializations.length;
			final genericTypeCount = lowered.enums.filter(value -> value.prepared.typeParameterNames.length > 0).length;
			final runtimeCatalogTimer = CPhaseTiming.startDetail(CDTRuntimeCatalogConstruction);
			final registry = RuntimeFeatureCatalog.registry();
			CPhaseTiming.stopDetail(runtimeCatalogTimer);
			// A struct created from its fields uses the header even without a native
			// call. Keep the runtime evidence and the emitted project in agreement.
			final importCount = lowered.imports.types.length + lowered.imports.functions.length + lowered.imports.constants.length;
			final runtimePlan = try {
				directRuntimePlan(configuration, helperIds, staticInitialization.snapshot, lowered.program, lowered.runtimeRequirements,
					lowered.aggregates.length, lowered.enums.length, lowered.classes.length, lowered.constructors.length, genericFunctionCount,
					genericTypeCount, virtualInstanceCallCount, interfaceInstanceCallCount, importCount, registry);
			} catch (error:RuntimeFeatureError) {
				CDiagnostic.fatal(error.diagnosticId, error.message, runtimeErrorPosition(error, lowered.runtimeRequirements, input.expression.pos),
					context.profile);
			};
			context.setRuntimePlan(runtimePlan);
			emitRuntimeDiagnostics(configuration.runtimeDiagnostics, runtimePlan, lowered.runtimeRequirements, input.expression.pos);
			CPhaseTiming.stop(runtimeTimer);
			final projectPlanTimer = CPhaseTiming.start(CPCASTProjectPlanning);
			final initializationName = initializationRequest == null ? null : context.symbols.identifierFor(initializationRequest);
			final runtimeAbiMajor = runtimePlan.features.length == 0 ? null : RuntimeAbiContract.MAJOR;
			final staticProjectEmitter = new CStaticFunctionProjectEmitter();
			final headerGuards:Map<String, CIdentifier> = [];
			for (headerPath in projectLayout.headerPaths) {
				final request = headerGuardRequests.get(headerPath);
				if (request == null)
					throw new ProjectEmissionError('project layout lost header guard request for `$headerPath`');
				headerGuards.set(headerPath, context.symbols.identifierFor(request));
			}
			final staticProject = staticProjectEmitter.planWithLayout(lowered, graph.entryFunctionId, context.symbols.identifierFor(entryRequest),
				projectLayout, headerGuards, staticInitialization.executionFunctionIds, initializationName, runtimeAbiMajor);
			CPhaseTiming.stop(projectPlanTimer);
			final printingTimer = CPhaseTiming.start(CPCPrinting);
			final units = staticProjectEmitter.emitPlan(staticProject);
			CPhaseTiming.stop(printingTimer);
			final artifactPlanTimer = CPhaseTiming.start(CPArtifactPlanning);
			CPhaseTiming.startProgressDetail(CDetailTimingId.CDTArtifactRuntimePackaging);
			final runtimePackagingTimer = CPhaseTiming.startDetail(CDTArtifactRuntimePackaging);
			for (runtimeFile in new RuntimeFeaturePackager(registry).packageFiles(runtimePlan, new PackageRuntimeArtifactSource())) {
				units.push(runtimeFile);
			}
			CPhaseTiming.stopDetail(runtimePackagingTimer);
			CPhaseTiming.stopProgressDetail(CDetailTimingId.CDTArtifactRuntimePackaging);
			CPhaseTiming.startProgressDetail(CDetailTimingId.CDTArtifactSpecializationReport);
			final specializationReportTimer = CPhaseTiming.startDetail(CDTArtifactSpecializationReport);
			final specializationReport = new CGenericSpecializationReportBuilder(context).build(graph, lowered, staticProject.functionDefinitions, units,
				input.expression.pos, input.sourcePath);
			CPhaseTiming.stopDetail(specializationReportTimer);
			CPhaseTiming.stopProgressDetail(CDetailTimingId.CDTArtifactSpecializationReport);
			CPhaseTiming.startProgressDetail(CDetailTimingId.CDTArtifactProjectEmission);
			final projectEmissionTimer = CPhaseTiming.startDetail(CDTArtifactProjectEmission);
			final inspectionFiles:Array<GeneratedFile> = [];
			if (Context.defined(INSPECTION_REPORTS_DEFINE)) {
				inspectionFiles.push(new GeneratedFile("hxc.typed-inventory.json", Json.stringify(typedInventory, null, "  ") + "\n",
					GeneratedFileKind.TypedInventory));
				inspectionFiles.push(new GeneratedFile("hxc.hxcir.json", Json.stringify({
					schemaVersion: 1,
					format: "hxcir-text-v1",
					producerPasses: [
						"typed-ast-normalization",
						"typed-c-contract-collection",
						"static-function-graph",
						"semantic-lowering"
					],
					text: requireHxcIRDump(lowered)
				}, null, "  ") + "\n", GeneratedFileKind.HxcIR));
				inspectionFiles.push(new GeneratedFile("hxc.c-ast.json", Json.stringify({
					schemaVersion: 1,
					format: "structural-c-ast-summary-v1",
					producerPasses: ["runtime-feature-planning", "c-ast-project-planning"],
					headers: staticProject.headers.map(header -> {
						path: header.path,
						includeCount: header.unit.translationUnit.includes.length,
						declarationCount: header.unit.translationUnit.declarations.length,
						declarations: header.unit.translationUnit.declarations.map(cAstDeclarationKind)
					}),
					sources: staticProject.sources.map(source -> {
						path: source.path,
						includeCount: source.unit.includes.length,
						declarationCount: source.unit.declarations.length,
						declarations: source.unit.declarations.map(cAstDeclarationKind)
					})
				}, null, "  ") + "\n", GeneratedFileKind.CAst));
				inspectionFiles.push(new GeneratedFile("hxc.declarations.json", Json.stringify(typedCContract, null, "  ") + "\n",
					GeneratedFileKind.DeclarationReport));
			}
			final generatedFiles = new CProjectEmitter().emit({
				schemaVersion: CProjectEmitter.SCHEMA_VERSION,
				projectName: input.readableDeclarationPath == null ? input.declarationPath : input.readableDeclarationPath,
				compilationStatus: lowered.aggregates.length == 0
				&& lowered.enums.length == 0
				&& lowered.classes.length == 0
				&& importCount == 0
				&& genericFunctionCount == 0 ? CProjectCompilationStatus.PrimitiveExecutable : CProjectCompilationStatus.DirectValueExecutable,
				profile: context.profile,
				environment: configuration.environment,
				cStandard: configuration.cStandard,
				projectLayout: configuration.projectLayout,
				runtimePolicy: configuration.runtimePolicy,
				runtimeDiagnostics: configuration.runtimeDiagnostics,
				runtimePolicyProvenance: configuration.runtimePolicyProvenance,
				runtimeDiagnosticsProvenance: configuration.runtimeDiagnosticsProvenance,
				symbolReportDetail: configuration.symbolReportDetail,
				runtimeReportDetail: configuration.runtimeReportDetail,
				units: units,
				buildFacts: lowered.buildFacts,
				primitiveHelperIds: helperIds,
				directAggregateCount: lowered.aggregates.length,
				directEnumCount: lowered.enums.length,
				directClassCount: lowered.classes.length,
				directInterfaceCount: interfaceTypeCount,
				directConstructorCount: lowered.constructors.length,
				directGenericFunctionCount: genericFunctionCount,
				directGenericTypeCount: genericTypeCount,
				directImportCount: importCount,
				directImportTypeCount: lowered.imports.types.length,
				directInstanceCallCount: directInstanceCallCount,
				indirectInstanceCallCount: indirectInstanceCallCount,
				dispatchReport: dispatchReport,
				specializationReport: specializationReport,
				stdlibModules: stdlibModules(lowered.runtimeRequirements),
				stdlibCapabilities: stdlibCapabilities(lowered.runtimeRequirements),
				staticInitialization: staticInitialization.snapshot,
				runtimePlan: runtimePlan,
				inspectionFiles: inspectionFiles,
				symbolTable: lowered.symbolTable
			});
			CPhaseTiming.stopDetail(projectEmissionTimer);
			CPhaseTiming.stopProgressDetail(CDetailTimingId.CDTArtifactProjectEmission);
			var generatedBytes = 0.0;
			for (file in generatedFiles)
				generatedBytes += file.contentByteLength;
			CPhaseTiming.setCounter(CPCounterGeneratedFiles, generatedFiles.length);
			CPhaseTiming.setCounterFloat(CPCounterGeneratedBytes, generatedBytes);
			CPhaseTiming.stop(artifactPlanTimer);
			return generatedFiles;
		} catch (error:CStaticInitializationError) {
			CDiagnostic.fatal(error.diagnosticId, error.detail, error.position, context.profile);
		} catch (error:CBodyLoweringError) {
			CDiagnostic.fatal(error.diagnosticId, error.detail, error.position, context.profile);
		} catch (error:reflaxe.c.frontend.NamedRecordSourceProvenance.NamedRecordSourceProvenanceError) {
			CDiagnostic.fatal(CDiagnosticId.InternalCompilerError, error.detail, error.position, context.profile);
		} catch (error:HxcIRValidationError) {
			final diagnostic = error.diagnostics[0];
			// Keep the exact IR location even when the original macro Position is no
			// longer available. Without it, a whole-function internal-compiler-error
			// diagnostic leaves the author guessing which generated instruction violated
			// the compiler invariant.
			CDiagnostic.fatal(diagnostic.id, diagnostic.compilerDetail(), input.expression.pos, context.profile);
		} catch (error:CBodyEmissionError) {
			CDiagnostic.fatal(error.diagnosticId, error.detail, error.position == null ? input.expression.pos : error.position, context.profile);
		} catch (error:RuntimeFeatureError) {
			CDiagnostic.fatal(error.diagnosticId, error.message, input.expression.pos, context.profile);
		} catch (error:ProjectEmissionError) {
			CDiagnostic.fatal(error.diagnosticId, error.detail, input.expression.pos, context.profile);
		}
		return [];
	}

	/** Name one top-level structural C AST node without serializing target-language text as its model. */
	static function cAstDeclarationKind(declaration:CDecl):String {
		return switch declaration {
			case DComment(_): "comment";
			case DLineDirective(_): "line-directive";
			case DStaticAssert(_, _): "static-assert";
			case DForwardStruct(_, _): "forward-struct";
			case DForwardUnion(_, _): "forward-union";
			case DStruct(_, _, _): "struct";
			case DUnion(_, _, _): "union";
			case DEnum(_, _, _): "enum";
			case DTypedef(_, _, _): "typedef";
			case DVariable(_): "variable";
			case DFunction(_): "function";
			case DPrototype(_, _, _, _, _): "prototype";
		};
	}

	/**
		Return the complete semantic dump captured during the one lowering walk.

		Report defines ask `CBodyLowering` to retain this text before emission.
		Reaching a report without it means the compiler's own phase contract was
		broken, so failing here is safer than silently rendering HxcIR a second
		time and hiding the ownership mistake.
	**/
	static function requireHxcIRDump(lowered:CBodyLoweringResult):String {
		final value = lowered.hxcirDump;
		if (value == null)
			throw new CBodyEmissionError("an enabled semantic report reached artifact planning without its captured HxcIR dump");
		return value;
	}

	function directRuntimePlan(configuration:ResolvedProjectConfiguration, helperIds:Array<String>,
			staticInitialization:reflaxe.c.plan.CStaticInitializationModel.CStaticInitializationSnapshot, program:ValidatedHxcIRProgram,
			runtimeRequirements:Array<CBodyRuntimeRequirement>, aggregateCount:Int, enumCount:Int, classCount:Int, constructorCount:Int,
			genericFunctionCount:Int, genericTypeCount:Int, virtualInstanceCallCount:Int, interfaceInstanceCallCount:Int, importCount:Int,
			registry:reflaxe.c.runtime.RuntimeFeatureRegistry):RuntimeFeaturePlanSnapshot {
		final directEvidenceTimer = CPhaseTiming.startDetail(CDTRuntimeDirectEvidenceProjection);
		final directDecisions = [
			"primitive-values",
			"ub-safe-primitive-operations",
			"primitive-static-storage",
			"static-functions",
			"direct-calls",
			"explicit-evaluation-order",
			"executable-entry-point"
		];
		if (helperIds.length > 0) {
			directDecisions.push("selected-program-local-helpers");
		}
		if (aggregateCount > 0) {
			directDecisions.push("closed-anonymous-value-records");
		}
		if (enumCount > 0) {
			directDecisions.push("bounded-haxe-enum-values");
		}
		if (classCount > 0) {
			directDecisions.push("concrete-class-reference-layouts");
		}
		if (constructorCount > 0) {
			directDecisions.push("bounded-stack-construction");
		}
		if (genericFunctionCount + genericTypeCount > 0) {
			directDecisions.push("closed-generic-specializations");
		}
		if (virtualInstanceCallCount > 0) {
			directDecisions.push("reachable-program-local-virtual-dispatch");
		}
		if (interfaceInstanceCallCount > 0)
			directDecisions.push("reachable-program-local-interface-dispatch");
		if (importCount > 0) {
			directDecisions.push("typed-header-owned-c-imports");
		}
		if (staticInitialization.executionOrder.length > 0) {
			directDecisions.push("compiler-planned-eager-static-initialization");
		}
		// This decision describes compiler-owned static UTF-8 bytes, not every
		// runtime value that happens to use the hxc_string carrier. Bytes decoding
		// can create a fully managed String in a program with no String literal at
		// all, so deriving this from the exact literal feature keeps the compiler
		// plan aligned with the independently validated dependency closure.
		if (hasRuntimeFeature(runtimeRequirements, "string-literal")) {
			directDecisions.push("direct-utf8-string-literals");
		}
		if (hasRuntimeFeature(runtimeRequirements, "array")
			|| hasRuntimeFeature(runtimeRequirements, "string-split")
			|| hasRuntimeFeature(runtimeRequirements, "array-join"))
			directDecisions.push("managed-haxe-arrays");
		if (hasRuntimeFeature(runtimeRequirements, "iterator"))
			directDecisions.push("managed-haxe-iterators");
		if (hasRuntimeFeature(runtimeRequirements, "string-map") || hasRuntimeFeature(runtimeRequirements, "gc-string-map"))
			directDecisions.push("managed-haxe-string-maps");
		if (hasRuntimeFeature(runtimeRequirements, "int-map"))
			directDecisions.push("managed-haxe-int-maps");
		if (hasRuntimeFeature(runtimeRequirements, "object-map"))
			directDecisions.push("managed-haxe-object-maps");
		if (hasRuntimeFeature(runtimeRequirements, "enum-value-map"))
			directDecisions.push("managed-haxe-enum-value-maps");
		if (hasRuntimeFeature(runtimeRequirements, "bytes"))
			directDecisions.push("managed-haxe-bytes");
		// These root features all select `string-scalar` through the catalog's
		// dependency graph. Keep the direct evidence projection in sync with that
		// closure until runtime planning owns this derivation in one place.
		if (hasRuntimeFeature(runtimeRequirements, "string-scalar")
			|| hasRuntimeFeature(runtimeRequirements, "string")
			|| hasRuntimeFeature(runtimeRequirements, "string-lower-case")
			|| hasRuntimeFeature(runtimeRequirements, "string-split")
			|| hasRuntimeFeature(runtimeRequirements, "array-join")
			|| hasRuntimeFeature(runtimeRequirements, "bytes-string"))
			directDecisions.push("allocation-free-unicode-scalar-strings");
		if (hasRuntimeFeature(runtimeRequirements, "gc"))
			directDecisions.push("exact-traced-haxe-object-graph");
		var proof = "reachable validated HxcIR contains only direct primitive storage, operations, functions, conversions, sequenced control flow, and calls";
		if (helperIds.length > 0) {
			proof = "reachable validated HxcIR contains only direct primitive storage, operations, request-local helpers, functions, conversions, sequenced control flow, and calls";
		}
		if (aggregateCount > 0) {
			proof += ", plus shape-deduplicated closed anonymous records with direct value storage and no runtime intent";
		}
		if (enumCount > 0) {
			proof += ", plus specialized native/tagged Haxe enum values with checked payload projection and finite recursive pointer layouts";
		}
		if (classCount > 0) {
			proof += ", plus nullable concrete class references with base-prefix subobjects, explicit null checks, and private direct field storage";
		}
		if (constructorCount > 0) {
			proof += ", with compiler-proven stack construction, explicit partial/initialized cleanup order, and no escaping object lifetime";
		}
		if (genericFunctionCount + genericTypeCount > 0) {
			proof += ", with closed generic instances shared by collision-checked semantic keys and bounded code-size planning";
		}
		if (virtualInstanceCallCount > 0) {
			proof += ", with root-only program-local vtable pointers, reachable slots, concrete tables, and representation-checked override adapters selecting no runtime feature";
		}
		if (interfaceInstanceCallCount > 0)
			proof += ", with compact program-local interface values, reachable itables, and typed object-pointer adapters selecting no runtime feature";
		if (importCount > 0) {
			proof += ", plus exact non-variadic header-owned C calls and nominal by-value imports with no wrapper allocation";
		}
		if (staticInitialization.executionOrder.length > 0) {
			proof += ", with eager static initialization planned and emitted entirely by the compiler";
		}
		if (hasRuntimeFeature(runtimeRequirements, "bytes"))
			proof += ", plus fixed-length shared haxe.io.Bytes storage with explicit ownership and checked binary operations";
		CPhaseTiming.stopDetail(directEvidenceTimer);
		final reconciliationTimer = CPhaseTiming.startDetail(CDTRuntimeRequirementReconciliation);
		final candidates:Array<RuntimeRequirementCandidate> = [];
		for (requirement in runtimeRequirements) {
			final owner = requirement.owner;
			if (owner == null)
				throw new RuntimeFeatureError(CDiagnosticId.InternalCompilerError,
					"runtime requirement `" + requirement.surface + "` has no owning Haxe declaration", [requirement.featureId]);
			candidates.push(new RuntimeRequirementCandidate(owner, RuntimeFeatureId.parse(requirement.featureId), requirement.operationId, requirement.kind,
				requirement.surface, requirement.source));
		}
		final analysis = new RuntimeRequirementAnalyzer().analyze(program, candidates);
		final noRuntimeEvidence = analysis.reasons.length == 0 ? new RuntimeNoRuntimeEvidence(RuntimeNoRuntimeScope.ReachableWholeProgram, proof,
			analysis.reachability, helperIds) : null;
		CPhaseTiming.stopDetail(reconciliationTimer);
		final featureClosureTimer = CPhaseTiming.startDetail(CDTRuntimeFeatureClosure);
		final result = new RuntimeFeaturePlanner(registry).plan(new RuntimePlanningRequest(RuntimePlanningPurpose.CompilerProgram, context.profile,
			configuration.environment, configuration.runtimePolicy, configuration.runtimePolicyProvenance, configuration.runtimeDiagnostics,
			configuration.runtimeDiagnosticsProvenance, analysis.reasons, [], directDecisions, noRuntimeEvidence));
		CPhaseTiming.stopDetail(featureClosureTimer);
		return result;
	}

	static function hasRuntimeFeature(requirements:Array<CBodyRuntimeRequirement>, featureId:String):Bool {
		for (requirement in requirements)
			if (requirement.featureId == featureId)
				return true;
		return false;
	}

	/**
		Find the source line for a runtime failure.

		The error lists its places in source order. A field of a stored type is such
		a place, but it has no compiler position, so the first place that has one is
		used. The entry function is only the last choice.
	**/
	static function runtimeErrorPosition(error:RuntimeFeatureError, requirements:Array<CBodyRuntimeRequirement>, fallback:Position):Position {
		final positions:Map<String, Position> = [];
		for (requirement in requirements)
			if (requirement.position != null)
				positions.set(requirement.source.display(), requirement.position);
		for (source in error.sources) {
			final position = positions.get(source.display());
			if (position != null)
				return position;
		}
		return fallback;
	}

	static function emitRuntimeDiagnostics(mode:CProjectRuntimeDiagnostics, plan:RuntimeFeaturePlanSnapshot, requirements:Array<CBodyRuntimeRequirement>,
			summaryPosition:Position):Void {
		if (requirements.length == 0 || mode == CProjectRuntimeDiagnostics.Off) {
			return;
		}
		if (mode == CProjectRuntimeDiagnostics.Summary) {
			CDiagnostic.info(CDiagnosticId.RuntimeFeatureSelected,
				"hxrt selected "
				+ plan.features.length
				+ " dependency-closed feature(s) for "
				+ requirements.length
				+ " typed runtime root(s): "
				+ plan.features.join(", ")
				+ ".",
				summaryPosition, Std.string(plan.profile));
			return;
		}
		for (requirement in requirements) {
			CDiagnostic.warning(CDiagnosticId.RuntimeFeatureSelected,
				"Runtime feature `"
				+ requirement.featureId
				+ "` was selected for `"
				+ requirement.surface
				+ "`; transitive dependencies are recorded only in hxc.runtime-plan.json.",
				requirement.position == null ? summaryPosition : requirement.position, Std.string(plan.profile));
		}
	}

	static function stdlibModules(requirements:Array<CBodyRuntimeRequirement>):Array<String> {
		final modules:Array<String> = [];
		for (requirement in requirements) {
			final module = switch requirement.featureId {
				case "array": "Array";
				case "bytes" | "bytes-string": "haxe.io.Bytes";
				case "string-lower-case" | "string-literal" | "string-scalar" | "string-split": "String";
				case "io" if (requirement.operationId == "trace-literal"): "haxe.Log";
				case "io": "Sys";
				case "date-time" if (requirement.operationId == "monotonic-seconds"): "haxe.Timer";
				case "date-time": "Date";
				case _: requirement.featureId;
			};
			if (modules.indexOf(module) == -1) {
				modules.push(module);
			}
		}
		modules.sort(CBodyLowering.compareUtf8);
		return modules;
	}

	static function stdlibCapabilities(requirements:Array<CBodyRuntimeRequirement>):Array<String> {
		final capabilities:Array<String> = [];
		for (requirement in requirements) {
			if (capabilities.indexOf(requirement.operationId) == -1) {
				capabilities.push(requirement.operationId);
			}
		}
		capabilities.sort(CBodyLowering.compareUtf8);
		return capabilities;
	}

	static function projectModulePaths(program:TypedProgramInput, functions:Array<CBodyFunctionInput>, globals:Array<CBodyGlobalInput>,
			constructors:Array<CBodyConstructorInput>, initializers:Array<CBodyInitializerInput>):Array<String> {
		final paths:Array<String> = [];
		// Header guards must be finalized with every normalized typed module that
		// can later own a reached value type. The exact emitted subset is selected
		// from validated HxcIR after lowering; unused candidate guards never become
		// files.
		for (module in program.modules)
			addProjectModulePath(paths, module.path);
		for (fn in functions)
			addProjectModulePath(paths, fn.modulePath);
		for (global in globals)
			addProjectModulePath(paths, global.modulePath);
		for (constructor in constructors)
			addProjectModulePath(paths, constructor.modulePath);
		for (initializer in initializers)
			addProjectModulePath(paths, initializer.modulePath);
		paths.sort(CBodyLowering.compareUtf8);
		return paths;
	}

	static function loweredProjectModulePaths(lowered:CBodyLoweringResult):Array<String> {
		final paths:Array<String> = [];
		for (module in lowered.program.modules)
			addProjectModulePath(paths, module.id);
		paths.sort(CBodyLowering.compareUtf8);
		return paths;
	}

	static function addProjectModulePath(paths:Array<String>, modulePath:String):Void {
		if (paths.indexOf(modulePath) == -1)
			paths.push(modulePath);
	}

	static function resolveProjectConfiguration(profile:CProfile):ResolvedProjectConfiguration {
		final runtime = resolveRuntimePolicy(profile);
		final diagnostics = resolveRuntimeDiagnostics(profile);
		return {
			environment: resolveEnvironment(),
			cStandard: resolveCStandard(),
			projectLayout: resolveProjectLayout(profile),
			runtimePolicy: runtime.value,
			runtimePolicyProvenance: runtime.provenance,
			runtimeDiagnostics: diagnostics.value,
			runtimeDiagnosticsProvenance: diagnostics.provenance,
			symbolReportDetail: resolveSymbolReportDetail(profile),
			runtimeReportDetail: resolveRuntimeReportDetail(profile)
		};
	}

	static function resolveSymbolReportDetail(profile:CProfile):CProjectSymbolReportDetail {
		return switch Context.definedValue("hxc_symbol_report") {
			case null | "" | "full": CProjectSymbolReportDetail.Full;
			case "summary": CProjectSymbolReportDetail.Summary;
			case invalid:
				CDiagnostic.fatal(CDiagnosticId.InvalidConfiguration, 'invalid hxc_symbol_report `$invalid`; expected full or summary.',
					compilationPosition(), profile);
		};
	}

	static function resolveRuntimeReportDetail(profile:CProfile):CProjectRuntimeReportDetail {
		return switch Context.definedValue("hxc_runtime_report") {
			case null | "" | "full": CProjectRuntimeReportDetail.Full;
			case "summary": CProjectRuntimeReportDetail.Summary;
			case invalid:
				CDiagnostic.fatal(CDiagnosticId.InvalidConfiguration, 'invalid hxc_runtime_report `$invalid`; expected full or summary.',
					compilationPosition(), profile);
		};
	}

	/** Whether `hxc_gc_root_frames=all` asks every managed function to keep its collector root frame. */
	static function resolveKeepAllRootFrames(profile:CProfile):Bool {
		return switch Context.definedValue("hxc_gc_root_frames") {
			case null | "" | "auto": false;
			case "all": true;
			case invalid:
				CDiagnostic.fatal(CDiagnosticId.InvalidConfiguration, 'invalid hxc_gc_root_frames `$invalid`; expected auto or all.', compilationPosition(),
					profile);
		};
	}

	static function resolveProjectLayout(profile:CProfile):CProjectLayout {
		return switch Context.definedValue("hxc_project_layout") {
			case null | "" | "split": CProjectLayout.Split;
			case "package": CProjectLayout.Package;
			case "unity": CProjectLayout.Unity;
			case invalid:
				CDiagnostic.fatal(CDiagnosticId.InvalidConfiguration, 'invalid hxc_project_layout `$invalid`; expected split, package, or unity.',
					compilationPosition(), profile);
		};
	}

	static function resolveRuntimePolicy(profile:CProfile):ResolvedRuntimePolicy {
		final raw = Context.definedValue("hxc_runtime");
		return switch raw {
			case null | "":
				profile == CProfile.Portable ? {value: CProjectRuntimePolicy.Auto, provenance: "profile-preset:portable"} : {
					value: CProjectRuntimePolicy.Minimal,
					provenance: "profile-preset:metal"
				};
			case "auto": {value: CProjectRuntimePolicy.Auto, provenance: "direct-define:hxc_runtime"};
			case "minimal": {value: CProjectRuntimePolicy.Minimal, provenance: "direct-define:hxc_runtime"};
			case "none": {value: CProjectRuntimePolicy.None, provenance: "direct-define:hxc_runtime"};
			case invalid:
				CDiagnostic.fatal(CDiagnosticId.InvalidConfiguration, 'invalid hxc_runtime `$invalid`; expected auto, minimal, or none.',
					compilationPosition(), profile);
		};
	}

	static function resolveRuntimeDiagnostics(profile:CProfile):ResolvedRuntimeDiagnostics {
		final raw = Context.definedValue("hxc_runtime_diagnostics");
		return switch raw {
			case null | "":
				profile == CProfile.Portable ? {value: CProjectRuntimeDiagnostics.Summary, provenance: "profile-preset:portable"} : {
					value: CProjectRuntimeDiagnostics.Warn,
					provenance: "profile-preset:metal"
				};
			case "off": {value: CProjectRuntimeDiagnostics.Off, provenance: "direct-define:hxc_runtime_diagnostics"};
			case "summary": {value: CProjectRuntimeDiagnostics.Summary, provenance: "direct-define:hxc_runtime_diagnostics"};
			case "warn": {value: CProjectRuntimeDiagnostics.Warn, provenance: "direct-define:hxc_runtime_diagnostics"};
			case invalid:
				CDiagnostic.fatal(CDiagnosticId.InvalidConfiguration, 'invalid hxc_runtime_diagnostics `$invalid`; expected off, summary, or warn.',
					compilationPosition(), profile);
		};
	}

	static function resolveEnvironment():CProjectEnvironment {
		return switch Context.definedValue(TargetPlatform.ENVIRONMENT_DEFINE) {
			case "hosted": CProjectEnvironment.Hosted;
			case "freestanding": CProjectEnvironment.Freestanding;
			case "wasi": CProjectEnvironment.Wasi;
			case "emscripten": CProjectEnvironment.Emscripten;
			case value:
				CDiagnostic.fatal(CDiagnosticId.InvalidConfiguration, "C platform has unresolved environment `" + (value == null ? "null" : value) + "`.",
					compilationPosition(), "unresolved");
		};
	}

	static function resolveCStandard():CProjectStandard {
		return switch Context.definedValue("hxc_c_standard") {
			case null | "" | "c11": CProjectStandard.C11;
			case "c17": CProjectStandard.C17;
			case "c23": CProjectStandard.C23Experimental;
			case invalid:
				CDiagnostic.fatal(CDiagnosticId.InvalidConfiguration, 'invalid hxc_c_standard `$invalid`; expected c11, c17, or c23.', compilationPosition());
		};
	}

	static function mainBodyInput(program:TypedProgramInput):Null<CBodyFunctionInput> {
		final entryPoint = program.entryPoint;
		if (entryPoint == null || entryPoint.declarationPath == null) {
			return null;
		}
		final declarationPath = entryPoint.declarationPath;
		for (declaration in program.declarations) {
			if (declaration.path != declarationPath) {
				continue;
			}
			final input = staticMainInput(declaration);
			if (input != null) {
				return input;
			}
		}
		return entryPointMainInput(entryPoint);
	}

	/**
		Haxe may retain the typed entry-point call while omitting an otherwise
		unreferenced main class from the module array. The call is only an
		ownership locator here; the reachable graph collector owns subsequent calls.
	**/
	static function entryPointMainInput(entryPoint:TypedAstEntryPoint):Null<CBodyFunctionInput> {
		final target = entryPoint.target;
		if (target == null || target.fieldName != "main") {
			return null;
		}
		return {
			modulePath: target.modulePath,
			declarationPath: target.declarationPath,
			readableDeclarationPath: target.readableDeclarationPath,
			sourcePath: target.sourcePath,
			fieldName: target.fieldName,
			sourceOrder: target.sourceOrder,
			fieldType: target.fieldType,
			expression: target.expression,
			declarationPosition: target.declarationPosition,
			sourcePositionOverrides: target.sourcePositionOverrides,
			functionSourcePlan: target.functionSourcePlan,
			typeParameters: [],
			specialization: null
		};
	}

	static function staticMainInput(declaration:TypedAstDeclaration):Null<CBodyFunctionInput> {
		for (field in declaration.fields) {
			if (field.role != "static" || field.name != "main" || field.expression == null) {
				continue;
			}
			return {
				modulePath: declaration.ownerModulePath,
				declarationPath: declaration.path,
				readableDeclarationPath: declaration.classKind == "module-fields" ? declaration.ownerModulePath : null,
				sourcePath: declaration.sourcePath,
				fieldName: field.name,
				sourceOrder: field.sourceOrder,
				fieldType: switch field.rawClassField {
					case null: throw "normalized static main field lost its typed ClassField";
					case raw: raw.type;
				},
				expression: field.expression,
				declarationPosition: field.rawClassField.pos,
				sourcePositionOverrides: field.sourcePositionOverrides,
				functionSourcePlan: field.functionSourcePlan,
				typeParameters: switch field.rawClassField {
					case null: throw "normalized static main field lost its typed ClassField";
					case raw: raw.params;
				},
				specialization: null
			};
		}
		return null;
	}

	static function compilationPosition():Position {
		final configuration = Compiler.getConfiguration();
		if (configuration != null && configuration.mainClass != null) {
			final mainClass = configuration.mainClass;
			final relativePath = mainClass.pack.concat([mainClass.name]).join("/") + ".hx";
			try {
				final file = Context.resolvePath(relativePath);
				return Context.makePosition({file: file, min: 0, max: 0});
			} catch (_:haxe.Exception) {}
		}
		return Context.currentPos();
	}
}
#else
class CCompiler {
	public function new(context:CompilationContext) {}
}
#end
