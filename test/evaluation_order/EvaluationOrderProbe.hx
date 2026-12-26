#if macro
import haxe.Json;
import haxe.macro.Context;
import haxe.macro.Type;
import reflaxe.c.CProfile;
import reflaxe.c.CompilationContext;
import reflaxe.c.ast.CAST;
import reflaxe.c.ast.CASTPrinter;
import reflaxe.c.emit.CStaticFunctionProjectEmitter;
import reflaxe.c.ir.HxcIR;
import reflaxe.c.ir.HxcIRDumper;
import reflaxe.c.ir.HxcSourceSpan;
import reflaxe.c.lowering.CBodyLowering;
import reflaxe.c.lowering.CBodyLowering.CBodyFunctionInput;
import reflaxe.c.lowering.CBodyLowering.CBodyGlobalInput;
import reflaxe.c.lowering.CBodyControlFlow.CBodyBranchProof;
import reflaxe.c.lowering.CBodyControlFlow.CBodyControlFlowCompletion;
import reflaxe.c.lowering.CBodyControlFlow.CBodyControlFlowNode;
import reflaxe.c.lowering.CBodyControlFlow.CBodyControlFlowPlan;
import reflaxe.c.lowering.CBodyControlFlow.CBodyControlFlowPlanner;
import reflaxe.c.lowering.CBodyControlFlow.CBodyControlFlowPlanningResult;
import reflaxe.c.lowering.CBodyControlFlow.CBodyControlFlowRegion;
import reflaxe.c.lowering.CBodyControlFlow.CBodyControlFlowPlanVerifier;
import reflaxe.c.lowering.CBodyControlFlow.CBodyControlFlowWorkReport;
import reflaxe.c.lowering.CBodyControlFlow.CBodyControlFlowSwitchArm;
import reflaxe.c.lowering.CBodyControlFlow.CBodyDeferredBreakReason;
import reflaxe.c.lowering.CBodyControlFlow.CBodySwitchLabel;
import reflaxe.c.lowering.CBodyControlFlow.CBodySwitchProof;
import reflaxe.c.lowering.CBodyControlFlowPlanCache.CBodyControlFlowPlanResolution;
import reflaxe.c.lowering.CBodyEmitter;
import reflaxe.c.lowering.CBodyEmissionError;
import reflaxe.c.lowering.CBodyValueCoalescing.CBodyValueCoalescingPlanner;
import reflaxe.c.lowering.CBodyValueCoalescing.CBodyValueDisposition;
import reflaxe.c.lowering.CBodyValueCoalescing.CBodyValueMaterializationReason;
import reflaxe.c.naming.CSymbolRequest;
import reflaxe.c.plan.CDeclarationPlanner;

typedef EvaluationFunctionRecord = {
	final field:String;
	final cName:String;
	final blocks:Array<String>;
	final temporaryValues:Array<String>;
	final temporaries:Array<String>;
	final labels:Array<String>;
}

typedef EvaluationGlobalRecord = {
	final id:String;
	final cName:String;
	final mutable:Bool;
}

typedef EvaluationSourceRecord = {
	final path:String;
	final content:String;
}

enum abstract EvaluationGotoCategory(String) to String {
	var EGCIrreducibleCfg = "irreducible-cfg";
}

typedef EvaluationGotoProvenance = {
	final category:EvaluationGotoCategory;
	final path:String;
	final functionId:String;
	final cFunctionName:String;
	final ownerBlockId:String;
	final targetBlockId:String;
	final targetLabel:String;
	final occurrence:Int;
}

/**
	The early-return ladder layouts used by the control-flow work checks.

	A closed enum, not a Boolean flag, because each layout reaches a different
	planner path: whole-function proofs, proofs inside one loop's region, or
	switch arms instead of if arms.
**/
enum EvaluationLadderShape {
	/** Each check is an `if` that returns or goes on, at the top of the function. */
	ELSTopLevel;

	/** The same checks form a `while` body, so proofs use the loop's region and escape targets. */
	ELSWhileLoop;

	/** Each check is a one-case `switch` whose case returns and whose default goes on. */
	ELSSwitch;
}

typedef EvaluationControlFlowProof = {
	final summary:String;
	final emissionC:String;
	final gotoProvenance:Array<EvaluationGotoProvenance>;
}

typedef EvaluationControlFlowEmission = {
	final source:String;
	final gotoProvenance:Array<EvaluationGotoProvenance>;
}

typedef EvaluationOrderReport = {
	final schemaVersion:Int;
	final status:String;
	final profile:String;
	final hxcir:String;
	final header:String;
	final sources:Array<EvaluationSourceRecord>;
	final functions:Array<EvaluationFunctionRecord>;
	final globals:Array<EvaluationGlobalRecord>;
	final symbols:reflaxe.c.naming.CSymbolRegistry.CSymbolTableSnapshot;
	final runtimeFeatures:Array<String>;
	final temporaryElisionProof:String;
	final valueCoalescingProof:String;
	final controlFlowPlanProof:String;
	final controlFlowEmissionC:String;
	final controlFlowGotoProvenance:Array<EvaluationGotoProvenance>;
}
#end

class EvaluationOrderProbe {
	#if macro
	public static inline final REPORT_PREFIX = "HXC_EVALUATION_ORDER=";
	static inline final CONTROL_FLOW_ARTIFACT_PATH = "synthetic-control-flow.c";

	public static function install():Void {
		Context.onAfterInitMacros(run);
	}

	static function run():Void {
		verifyArmScopes();
		verifyValueTypeLookup();
		verifySpanLengthLookup();
		final fixture = switch Context.getType("EvaluationFixture") {
			case TInst(reference, _): reference.get();
			case _: fatal("EvaluationFixture must remain a class", Context.currentPos());
		};
		final inputs:Array<CBodyFunctionInput> = [];
		final globals:Array<CBodyGlobalInput> = [];
		for (sourceOrder => field in fixture.statics.get()) {
			switch field.kind {
				case FMethod(_):
					final expression = switch field.expr() {
						case null: fatal('evaluation-order function `${field.name}` has no typed expression', field.pos);
						case value: value;
					};
					inputs.push({
						modulePath: fixture.module,
						declarationPath: fixture.pack.concat([fixture.name]).join("."),
						sourcePath: "test/evaluation_order/fixtures/EvaluationFixture.hx",
						fieldName: field.name,
						sourceOrder: sourceOrder,
						fieldType: field.type,
						expression: expression
					});
				case FVar(_, write):
					globals.push({
						modulePath: fixture.module,
						declarationPath: fixture.pack.concat([fixture.name]).join("."),
						sourcePath: "test/evaluation_order/fixtures/EvaluationFixture.hx",
						fieldName: field.name,
						sourceOrder: sourceOrder,
						fieldType: field.type,
						mutable: write != AccNever,
						position: field.pos,
						expression: field.expr()
					});
			}
		}
		if (Context.defined("evaluation_order_reverse_input")) {
			inputs.reverse();
			globals.reverse();
		}
		final profile = Context.definedValue("evaluation_order_profile") == "metal" ? CProfile.Metal : CProfile.Portable;
		final context = new CompilationContext(profile);
		final entryId = CBodyLowering.functionId("EvaluationFixture", "main");
		final entryRequest = new CSymbolRequest(CSKStaticInitializer, ["compiler", "executable-entry-point", entryId], CNSOrdinary("translation-unit"),
			CSVInternal, "main");
		final guardRequest = new CSymbolRequest(CSKModule, ["compiler", "program-header", "guard"], CNSPreprocessor, CSVInternal,
			CDeclarationPlanner.headerGuardFor(CStaticFunctionProjectEmitter.HEADER_PATH));
		context.symbols.register(entryRequest);
		context.symbols.register(guardRequest);
		final lowered = new CBodyLowering(context).lower(inputs, globals);
		final project = new CStaticFunctionProjectEmitter().plan(lowered, entryId, context.symbols.identifierFor(entryRequest),
			context.symbols.identifierFor(guardRequest));
		final functions:Array<EvaluationFunctionRecord> = [];
		for (fn in lowered.functions) {
			final temporaryValues = [for (valueId in fn.temporaryNames.keys()) valueId];
			temporaryValues.sort(compareStrings);
			final temporaries = [for (name in fn.temporaryNames) name.value];
			temporaries.sort(compareStrings);
			final labels = [for (name in fn.labelNames) name.value];
			labels.sort(compareStrings);
			functions.push({
				field: fn.fieldName,
				cName: fn.cName.value,
				blocks: fn.ir.blocks.map(block -> block.id),
				temporaryValues: temporaryValues,
				temporaries: temporaries,
				labels: labels
			});
		}
		functions.sort((left, right) -> compareStrings(left.field, right.field));
		final globals:Array<EvaluationGlobalRecord> = lowered.globals.map(global -> {
			id: global.ir.id,
			cName: global.cName.value,
			mutable: global.ir.mutable
		});
		globals.sort((left, right) -> compareStrings(left.id, right.id));
		final printer = new CASTPrinter();
		final controlFlowProof = proveControlFlowPlans();
		final sources:Array<EvaluationSourceRecord> = project.sources.map(source -> {
			path: source.path,
			content: printer.printTranslationUnit(source.unit)
		});
		final report:EvaluationOrderReport = {
			schemaVersion: 3,
			status: "typed-evaluation-order-runtime-free",
			profile: Std.string(profile),
			hxcir: new HxcIRDumper().dump(lowered.program),
			header: printer.printHeader(project.header),
			sources: sources,
			functions: functions,
			globals: globals,
			symbols: lowered.symbolTable,
			runtimeFeatures: [],
			temporaryElisionProof: "constants, parameters, proven-total pure conversions/operators, single-use compiler-owned aggregate values, barrier-free single-use private-local loads, and checked addresses consumed by an adjacent flow-local initializer may remain inline; calls and observable/cross-block/barrier loads stay materialized",
			valueCoalescingProof: proveValueCoalescing(),
			controlFlowPlanProof: controlFlowProof.summary,
			controlFlowEmissionC: controlFlowProof.emissionC,
			controlFlowGotoProvenance: controlFlowProof.gotoProvenance
		};
		Sys.println(REPORT_PREFIX + Json.stringify(report));
	}

	static function proveValueCoalescing():String {
		final source = new HxcSourceSpan("test/evaluation_order/synthetic-value-coalescing.hx", 1, 1, 1, 2);
		final i32 = IRTInt(32, true);
		final recordType = IRTInstance("synthetic.Record");
		final pointerType = IRTPointer(i32, false);
		final localValue = syntheticLocal("local.value", i32, source);
		final localOther = syntheticLocal("local.other", i32, source);
		final localRecord = syntheticLocal("local.record", recordType, source);
		final localArray = syntheticLocal("local.items", IRTFixedArray(i32, 4, "synthetic.items.4"), source);
		final localPointer = syntheticLocal("local.pointer", pointerType, source);
		final candidate:HxcIRParameter = {id: "candidate", type: i32, source: source};
		final index:HxcIRParameter = {id: "index", type: i32, source: source};
		final pointer:HxcIRParameter = {id: "pointer", type: pointerType, source: source};
		final planner = new CBodyValueCoalescingPlanner();

		final singleLoadPlan = planner.plan(syntheticValueFunction("synthetic.coalesce.local", i32, [], [localValue], [
			syntheticBlock("entry", IRTReturn("value.local", []), source, [
				valueInstruction("load-local", "value.local", i32, IRIOLoad(IRPLocal("local.value")), source)
			])
		], source));
		requireValueDisposition("single-use private local", singleLoadPlan.disposition("value.local"), "inline-sequenced-load");
		if (singleLoadPlan.requiresStableTemporary("value.local"))
			throw new haxe.Exception("single-use private local unexpectedly reserved a stable temporary");
		requireValueDisposition("single-use private field", planner.plan(syntheticValueFunction("synthetic.coalesce.field", i32, [], [localRecord], [
			syntheticBlock("entry", IRTReturn("value.field", []), source, [
				valueInstruction("load-field", "value.field", i32, IRIOLoad(IRPField(IRPLocal("local.record"), "x")), source)
			])
		], source)).disposition("value.field"), "inline-sequenced-load");

		requireValueDisposition("intervening read", planner.plan(syntheticValueFunction("synthetic.coalesce.read-barrier", i32, [], [localValue, localOther], [
			syntheticBlock("entry", IRTReturn("value.first", []), source, [
				valueInstruction("load-first", "value.first", i32, IRIOLoad(IRPLocal("local.value")), source),
				valueInstruction("load-other", "value.other", i32, IRIOLoad(IRPLocal("local.other")), source)
			])
		], source)).disposition("value.first"), "materialize:effect-or-read:load-other");
		requireValueDisposition("intervening foreign call", planner.plan(syntheticValueFunction("synthetic.coalesce.call-barrier", i32, [], [localValue], [
			syntheticBlock("entry", IRTReturn("value.before-call", []), source, [
				valueInstruction("load-before-call", "value.before-call", i32, IRIOLoad(IRPLocal("local.value")), source),
				effectInstruction("foreign-call", IRIOCall({
					dispatch: IRCDNative("synthetic_observe"),
					arguments: [],
					returnType: IRTVoid,
					failure: null
				}), source)
			])
		],
			source)).disposition("value.before-call"), "materialize:effect-or-read:foreign-call");
		requireValueDisposition("intervening lifetime change",
			planner.plan(syntheticValueFunction("synthetic.coalesce.lifetime-barrier", i32, [], [localValue], [
				syntheticBlock("entry", IRTReturn("value.before-lifetime", []), source, [
					valueInstruction("load-before-lifetime", "value.before-lifetime", i32, IRIOLoad(IRPLocal("local.value")), source),
					effectInstruction("end-lifetime", IRIOLifetime(IRPLocal("local.value"), IRISInitialized, IRISMoved, "synthetic move"), source)
				])
			],
				source)).disposition("value.before-lifetime"), "materialize:failure-or-lifetime");
		requireValueDisposition("return-edge cleanup", planner.plan(syntheticValueFunction("synthetic.coalesce.return-cleanup", i32, [], [localValue], [
			syntheticBlock("entry", IRTReturn("value.before-cleanup", [
				{
					regionId: "cleanup.local",
					actionId: "destroy-local"
				}
			]), source, [
				valueInstruction("load-before-cleanup", "value.before-cleanup", i32, IRIOLoad(IRPLocal("local.value")), source)
			])
		], source, [
			{
				id: "cleanup.local",
				parentId: null,
				actions: [
					{
						id: "destroy-local",
						idempotence: IRCExactlyOnce,
						kind: IRCADestroy(IRPLocal("local.value"), IRISInitialized, IRISDestroyed),
						source: source
					}
				],
				source: source
			}
		])).disposition("value.before-cleanup"), "materialize:failure-or-lifetime");
		requireValueDisposition("intervening checked failure",
			planner.plan(syntheticValueFunction("synthetic.coalesce.failure-barrier", i32, [candidate], [localValue], [
				syntheticBlock("entry", IRTReturn("value.before-failure", []), source, [
					valueInstruction("load-before-failure", "value.before-failure", i32, IRIOLoad(IRPLocal("local.value")), source),
					valueInstruction("checked-convert", "value.checked", i32, IRIOConvert("candidate", IRCNumericChecked, i32, IRIStatic, {
						kind: IRFResultError,
						target: IRFTAbort,
						arguments: [],
						cleanup: []
					}), source)
				])
			],
				source)).disposition("value.before-failure"), "materialize:failure-or-lifetime");

		requireValueDisposition("global read", planner.plan(syntheticValueFunction("synthetic.coalesce.global", i32, [], [], [
			syntheticBlock("entry", IRTReturn("value.global", []), source, [
				valueInstruction("load-global", "value.global", i32, IRIOLoad(IRPGlobal("global.value")), source)
			])
		], source)).disposition("value.global"), "materialize:mutable-or-foreign-place");
		requireValueDisposition("foreign or volatile pointer read", planner.plan(syntheticValueFunction("synthetic.coalesce.pointer", i32, [pointer], [], [
			syntheticBlock("entry", IRTReturn("value.pointer", []), source, [
				valueInstruction("load-pointer", "value.pointer", i32, IRIOLoad(IRPDereference("pointer")), source)
			])
		], source)).disposition("value.pointer"), "materialize:mutable-or-foreign-place");
		requireValueDisposition("indexed read", planner.plan(syntheticValueFunction("synthetic.coalesce.index", i32, [index], [localArray], [
			syntheticBlock("entry", IRTReturn("value.indexed", []), source, [
				valueInstruction("load-indexed", "value.indexed", i32, IRIOLoad(IRPIndex(IRPLocal("local.items"), "index")), source)
			])
		], source)).disposition("value.indexed"), "materialize:mutable-or-foreign-place");
		requireValueDisposition("checked address into adjacent flow local",
			planner.plan(syntheticValueFunction("synthetic.coalesce.address-initialize", i32, [candidate], [localValue, localPointer], [
				syntheticBlock("entry", IRTReturn("candidate", []), source, [
					valueInstruction("address-local", "value.address", pointerType, IRIOAddress(IRPLocal("local.value")), source),
					effectInstruction("initialize-address", IRIOInitialize(IRPLocal("local.pointer"), "value.address", IRISUninitialized, IRISInitialized),
						source)
				])
			], source)).disposition("value.address"), "inline-sequenced-address");

		final multipleUsePlan = planner.plan(syntheticValueFunction("synthetic.coalesce.multiple-use", i32, [], [localValue], [
			syntheticBlock("entry", IRTReturn("value.sum", []), source, [
				valueInstruction("load-twice", "value.twice", i32, IRIOLoad(IRPLocal("local.value")), source),
				valueInstruction("add-twice", "value.sum", i32, IRIOBinary("haxe.i32.add", "value.twice", "value.twice", IRIStatic), source)
			])
		], source));
		requireValueDisposition("multiple reads of one value", multipleUsePlan.disposition("value.twice"), "materialize:multiple-uses:2");
		if (!multipleUsePlan.requiresStableTemporary("value.twice"))
			throw new haxe.Exception("multiply-used private local omitted its required stable temporary");
		requireValueDisposition("expression fanout", planner.plan(syntheticValueFunction("synthetic.coalesce.fanout", i32, [candidate], [localValue], [
			syntheticBlock("entry", IRTReturn("value.negative", []), source, [
				valueInstruction("load-for-fanout", "value.fanout-load", i32, IRIOLoad(IRPLocal("local.value")), source),
				valueInstruction("sum-for-fanout", "value.fanout-sum", i32, IRIOBinary("haxe.i32.add", "value.fanout-load", "candidate", IRIStatic), source),
				valueInstruction("negate-first", "value.negative", i32, IRIOUnary("haxe.i32.negate", "value.fanout-sum", IRIStatic), source),
				valueInstruction("negate-second", "value.negative-unused", i32, IRIOUnary("haxe.i32.negate", "value.fanout-sum", IRIStatic), source)
			])
		], source)).disposition("value.fanout-load"), "materialize:expression-fanout");

		requireValueDisposition("single-use compiler record",
			planner.plan(syntheticValueFunction("synthetic.coalesce.aggregate", recordType, [candidate], [], [
				syntheticBlock("entry", IRTReturn("value.record", []), source, [
					valueInstruction("construct-record", "value.record", recordType, IRIOConstructAggregate("synthetic.Record", [
						{
							name: "x",
							valueId: "candidate"
						}
					]), source)
				])
			], source)).disposition("value.record"), "inline-pure");
		requireValueDisposition("multiply-used compiler record",
			planner.plan(syntheticValueFunction("synthetic.coalesce.aggregate-multiple", i32, [candidate], [], [
				syntheticBlock("entry", IRTReturn("value.first-field", []), source, [
					valueInstruction("construct-shared-record", "value.shared-record", recordType, IRIOConstructAggregate("synthetic.Record",
						[
							{
								name: "x",
								valueId: "candidate"
							}
						]),
						source),
					valueInstruction("project-first", "value.first-field", i32, IRIOProject("value.shared-record", "x"), source),
					valueInstruction("project-second", "value.second-field", i32, IRIOProject("value.shared-record", "x"), source)
				])
			], source)).disposition("value.shared-record"), "materialize:multiple-uses:2");
		requireValueDisposition("cross-block compiler record",
			planner.plan(syntheticValueFunction("synthetic.coalesce.aggregate-cross-block", i32, [candidate], [], [
				syntheticBlock("entry", IRTJump(plainEdge("consumer")), source, [
					valueInstruction("construct-cross-record", "value.cross-record", recordType, IRIOConstructAggregate("synthetic.Record", [
						{
							name: "x",
							valueId: "candidate"
						}
					]), source)
				]),
				syntheticBlock("consumer", IRTReturn("value.cross-field", []), source, [
					valueInstruction("project-cross-record", "value.cross-field", i32, IRIOProject("value.cross-record", "x"), source)
				])
			], source)).disposition("value.cross-record"), "materialize:cross-block");
		requireValueDisposition("consumed call result", planner.plan(syntheticValueFunction("synthetic.coalesce.call-result", i32, [], [], [
			syntheticBlock("entry", IRTReturn("value.call", []), source, [
				valueInstruction("call-result", "value.call", i32, IRIOCall({
					dispatch: IRCDNative("synthetic_value"),
					arguments: [],
					returnType: i32,
					failure: null
				}), source)
			])
		], source)).disposition("value.call"), "materialize:unsupported-producer");
		// Reuse the same planner once more. This is a regression check that the
		// previous functions' maps cannot influence a fresh function.
		requireValueDisposition("planner reuse", planner.plan(syntheticValueFunction("synthetic.coalesce.reuse", i32, [], [localPointer], [
			syntheticBlock("entry", IRTReturn("value.reused-int", []), source, [
				valueInstruction("load-reused", "value.reused", pointerType, IRIOLoad(IRPLocal("local.pointer")), source),
				valueInstruction("pointer-to-int", "value.reused-int", i32, IRIOConvert("value.reused", IRCPointer, i32, IRIStatic, null), source)
			])
		], source)).disposition("value.reused"), "inline-sequenced-load");

		return "value-coalescing:single-use-private-local-and-field-pure-record-and-adjacent-checked-address-inline;"
			+ "read-call-lifetime-cleanup-failure-global-pointer-index-multiuse-fanout-cross-block-and-call-result-materialized;planner-reuse-isolated";
	}

	static function requireValueDisposition(label:String, actual:CBodyValueDisposition, expected:String):Void {
		final rendered = valueDispositionName(actual);
		if (rendered != expected)
			throw new haxe.Exception('value-coalescing proof `$label` expected `$expected` but received `$rendered`');
	}

	static function valueDispositionName(disposition:CBodyValueDisposition):String
		return switch disposition {
			case CBVDInlinePure: "inline-pure";
			case CBVDInlineSequencedLoad: "inline-sequenced-load";
			case CBVDInlineSequencedAddress: "inline-sequenced-address";
			case CBVDMaterialize(reason):
				switch reason {
					case CBVMRMultipleUses(count): 'materialize:multiple-uses:$count';
					case CBVMRCrossBlock: "materialize:cross-block";
					case CBVMRMutableOrForeignPlace: "materialize:mutable-or-foreign-place";
					case CBVMREffectOrReadBarrier(instructionId): 'materialize:effect-or-read:$instructionId';
					case CBVMRExpressionFanout: "materialize:expression-fanout";
					case CBVMRFailureOrLifetimeBoundary: "materialize:failure-or-lifetime";
					case CBVMRUnsupportedProducer: "materialize:unsupported-producer";
				};
		};

	static function proveControlFlowPlans():EvaluationControlFlowProof {
		final source = new HxcSourceSpan("test/evaluation_order/synthetic-control-flow.hx", 1, 1, 1, 2);
		final condition:HxcIRParameter = {
			id: "condition",
			type: IRTBool,
			source: source
		};
		final exceptionPayload:HxcIRParameter = {
			id: "exception-payload",
			type: IRTInt(32, true),
			source: source
		};
		final diamond = syntheticFunction("synthetic.reducible-diamond", [condition], "entry", [
			syntheticBlock("entry", IRTBranch("condition", plainEdge("when-true"), plainEdge("when-false")), source),
			syntheticBlock("when-true", IRTJump(plainEdge("join")), source),
			syntheticBlock("when-false", IRTJump(plainEdge("join")), source),
			syntheticBlock("join", IRTReturn(null, []), source)
		], source);
		final planner = new CBodyControlFlowPlanner();
		final verifier = new CBodyControlFlowPlanVerifier();
		final diamondResult = planner.planWithWorkReport(diamond);
		final diamondPlan = diamondResult.plan;
		switch diamondPlan {
			case CCFStructured(_, _):
				verifier.requireValid(diamond, diamondPlan);
			case CCFLegacyIrreducible(_) | CCFExceptionContinuations(_):
				throw new haxe.Exception("reducible diamond selected the irreducible fallback");
		}
		final directException = syntheticFunction("synthetic.direct-exception", [exceptionPayload], "entry", [
			syntheticBlock("entry", IRTThrow("exception-payload", {
				kind: IRFException,
				target: IRFTBlock("catch"),
				arguments: [],
				cleanup: []
			}), source),
			syntheticBlock("catch", IRTReturn(null, []), source)
		], source);
		final directExceptionPlan = planner.plan(directException);
		switch directExceptionPlan {
			case CCFExceptionContinuations(targets):
				if (targets.join(",") != "catch")
					throw new haxe.Exception('direct exception target proof drifted: ${targets.join(",")}');
				verifier.requireValid(directException, directExceptionPlan);
			case CCFStructured(_, _) | CCFLegacyIrreducible(_):
				throw new haxe.Exception("direct exception did not report its explicit continuation strategy");
		}
		if (diamondResult.work.immediatePostDominatorQueries < 2)
			throw new haxe.Exception("reducible diamond must ask for its immediate post-dominator while planning and again while validating");
		final normalJoinBranch = syntheticFunction("synthetic.normal-join-branch", [condition], "entry", [
			syntheticBlock("entry", IRTBranch("condition", plainEdge("nested"), plainEdge("common-tail")), source),
			syntheticBlock("nested", IRTBranch("condition", plainEdge("early-return"), plainEdge("common-tail")), source),
			syntheticBlock("early-return", IRTReturn(null, []), source),
			syntheticBlock("common-tail", IRTReturn(null, []), source)
		], source);
		requireStructured("branch with an abrupt arm and common normal tail", normalJoinBranch, planner.plan(normalJoinBranch), verifier);
		final earlyReturnLadderBlocks:Array<HxcIRBlock> = [];
		for (index in 0...30) {
			final next = index == 29 ? "common-tail" : 'check-${index + 1}';
			earlyReturnLadderBlocks.push(syntheticBlock('check-$index', IRTBranch("condition", plainEdge('early-return-$index'), plainEdge(next)), source));
		}
		for (index in 0...30)
			earlyReturnLadderBlocks.push(syntheticBlock('early-return-$index', IRTReturn(null, []), source));
		earlyReturnLadderBlocks.push(syntheticBlock("common-tail", IRTReturn(null, []), source));
		final earlyReturnLadder = syntheticFunction("synthetic.early-return-ladder", [condition], "check-0", earlyReturnLadderBlocks, source);
		final ladderResult = planner.planWithWorkReport(earlyReturnLadder);
		requireStructured("thirty-step early-return ladder", earlyReturnLadder, ladderResult.plan, verifier);
		if (ladderResult.work.normalJoinSearches < 30)
			throw new haxe.Exception('early-return ladder exercised only ${ladderResult.work.normalJoinSearches} normal-join searches');
		if (ladderResult.work.normalJoinCandidateProofs > ladderResult.work.normalJoinSearches)
			throw new haxe.Exception('early-return ladder used ${ladderResult.work.normalJoinCandidateProofs} candidate proofs for '
				+ '${ladderResult.work.normalJoinSearches} searches; the same-analysis validator must reuse each successful build proof');
		// A completion search counts rules only for its local region, the blocks
		// its arms reach before the candidate. Here each region is one early
		// return, so all searches together stay within one visit per block.
		final maximumCompletionWork = ladderResult.work.completionSetSearches * earlyReturnLadder.blocks.length;
		if (ladderResult.work.completionSetInitialBlockScans > ladderResult.work.completionRegionBlockVisits)
			throw new haxe.Exception('early-return ladder initialized ${ladderResult.work.completionSetInitialBlockScans} completion rules for '
				+ '${ladderResult.work.completionRegionBlockVisits} region blocks; a search may count a rule only for a block in its region');
		if (ladderResult.work.completionRegionBlockVisits > earlyReturnLadder.blocks.length)
			throw new haxe.Exception('early-return ladder placed ${ladderResult.work.completionRegionBlockVisits} blocks in completion regions; '
				+ 'each search must look only at its own arms (at most ${earlyReturnLadder.blocks.length} in all)');
		if (ladderResult.work.completionSetWorklistDequeues > maximumCompletionWork)
			throw new haxe.Exception('early-return ladder dequeued ${ladderResult.work.completionSetWorklistDequeues} completion blocks; '
				+ 'the reverse worklist may resolve each block at most once per search');
		final maximumAbruptCompletionWork = ladderResult.work.abruptCompletionSetSearches * earlyReturnLadder.blocks.length;
		if (ladderResult.work.abruptCompletionSetInitialBlockScans != maximumAbruptCompletionWork)
			throw new haxe.Exception('early-return ladder scanned ${ladderResult.work.abruptCompletionSetInitialBlockScans} abrupt-completion blocks; '
				+ 'one seed scan for each of ${ladderResult.work.abruptCompletionSetSearches} searches over ${earlyReturnLadder.blocks.length} blocks '
				+ 'requires exactly $maximumAbruptCompletionWork');
		if (ladderResult.work.abruptCompletionSetWorklistDequeues > maximumAbruptCompletionWork)
			throw new haxe.Exception('early-return ladder dequeued ${ladderResult.work.abruptCompletionSetWorklistDequeues} abrupt-completion blocks; '
				+ 'the reverse worklist may resolve each block at most once per search');
		// Every branch of an early-return ladder asks for a normal join, and
		// before the last check the best candidate is the next check. Ranking
		// candidates once walked the whole rest of the function for each branch
		// and sorted every block, so a 2,001-block ladder made about one million
		// distance visits (haxe_c-wlap.6). The lazy ranking stops once the next
		// check is certain, so its visits must grow in a straight line with the
		// ladder.
		final longLadderSteps = 300;
		final longLadder = syntheticEarlyReturnLadder("synthetic.long-early-return-ladder", condition, longLadderSteps, ELSTopLevel, source);
		final longLadderBlocks = longLadder.blocks;
		final longLadderResult = planner.planWithWorkReport(longLadder);
		requireStructured('${longLadderBlocks.length}-block early-return ladder', longLadder, longLadderResult.plan, verifier);
		final longLadderWork = longLadderResult.work;
		if (longLadderWork.normalJoinSearches < longLadderSteps)
			throw new haxe.Exception('long early-return ladder ran only ${longLadderWork.normalJoinSearches} normal-join searches');
		if (longLadderWork.normalJoinDistanceBlockVisits > longLadderBlocks.length)
			throw new haxe.Exception('long early-return ladder made ${longLadderWork.normalJoinDistanceBlockVisits} normal-join distance visits; '
				+ 'the lazy ranking must stay within one visit per block (${longLadderBlocks.length})');
		// Each proof also asks which blocks lie in the candidate's
		// continuation: the candidate and everything it reaches. Every proof
		// once walked that whole continuation, the rest of the ladder, so this
		// ladder made about 90,000 forward visits. The proofs now share one
		// component index for the function, which answers the ladder's
		// questions without a walk, and each completion search looks only at
		// the blocks its own arms reach (haxe_c-wlap.6).
		if (longLadderWork.forwardReachabilityBlockVisits > 2 * longLadderBlocks.length)
			throw new haxe.Exception('long early-return ladder made ${longLadderWork.forwardReachabilityBlockVisits} forward-reachability visits; '
				+ 'the continuation index must stay within two visits per block (${2 * longLadderBlocks.length})');
		if (longLadderWork.completionRegionBlockVisits > longLadderBlocks.length)
			throw new haxe.Exception('long early-return ladder placed ${longLadderWork.completionRegionBlockVisits} blocks in completion regions; '
				+ 'each search must look only at its own arms (at most ${longLadderBlocks.length} in all)');
		if (longLadderWork.continuationQueries > longLadderWork.normalJoinCandidateProofs * 2)
			throw new haxe.Exception('long early-return ladder asked ${longLadderWork.continuationQueries} continuation questions for '
				+ '${longLadderWork.normalJoinCandidateProofs} proofs; each proof has one other arm to ask about');
		// The work count would also stay small if the ranking stopped too early
		// and picked a worse join, so check the chosen joins: each check before
		// the last must rejoin at the next check, the arm that keeps going. The
		// last check's arms both return, so neither arm keeps going there.
		switch longLadderResult.plan {
			case CCFStructured(root, _):
				if (root.nodes.length < longLadderSteps)
					throw new haxe.Exception('long early-return ladder plan has only ${root.nodes.length} top-level nodes');
				for (index in 0...longLadderSteps - 1) {
					final expected = 'check-${index + 1}';
					switch root.nodes[index] {
						case CFNIf(blockId, _, _, _, CBPNormalJoin(join)):
							if (blockId != 'check-$index' || join != expected)
								throw new haxe.Exception('ladder step $index joined `$blockId` at `$join`; expected `check-$index` at `$expected`');
						case _:
							throw new haxe.Exception('ladder step $index was not planned as an if with a normal-join proof');
					}
				}
			case CCFLegacyIrreducible(_) | CCFExceptionContinuations(_):
				throw new haxe.Exception("long early-return ladder selected an unstructured plan");
		}
		requireLinearLadderWork(planner, verifier, condition, source);
		requireRegionAbruptMemo(planner, verifier, condition, source);
		// A long straight-line function once overflowed the interpreter stack:
		// the strongly-connected-component walk recursed once per block on
		// the longest path (haxe_c-wlap.42). 5,000 blocks is well past the
		// depth that failed.
		final longChainBlocks:Array<HxcIRBlock> = [];
		for (index in 0...4999)
			longChainBlocks.push(syntheticBlock('step-$index', IRTJump(plainEdge('step-${index + 1}')), source));
		longChainBlocks.push(syntheticBlock("step-4999", IRTReturn(null, []), source));
		final longChain = syntheticFunction("synthetic.long-straight-chain", [condition], "step-0", longChainBlocks, source);
		requireStructured("5,000-block straight-line function", longChain, planner.plan(longChain), verifier);
		// A chain of if/else diamonds asks for many immediate post-dominators.
		// Each answer once scanned every block against every candidate, so a
		// 1,999-block chain made 1.56 million post-dominance tests. Every answer
		// is now one read from the block graph's post-dominator table.
		final diamondChainBlocks:Array<HxcIRBlock> = [];
		for (index in 0...200) {
			final next = index == 199 ? "chain-tail" : 'chain-branch-${index + 1}';
			diamondChainBlocks.push(syntheticBlock('chain-branch-$index', IRTBranch("condition", plainEdge('chain-yes-$index'), plainEdge('chain-no-$index')),
				source));
			diamondChainBlocks.push(syntheticBlock('chain-yes-$index', IRTJump(plainEdge(next)), source));
			diamondChainBlocks.push(syntheticBlock('chain-no-$index', IRTJump(plainEdge(next)), source));
		}
		diamondChainBlocks.push(syntheticBlock("chain-tail", IRTReturn(null, []), source));
		final diamondChain = syntheticFunction("synthetic.diamond-chain", [condition], "chain-branch-0", diamondChainBlocks, source);
		final diamondChainResult = planner.planWithWorkReport(diamondChain);
		requireStructured("200-diamond if/else chain", diamondChain, diamondChainResult.plan, verifier);
		final diamondChainWork = diamondChainResult.work;
		if (diamondChainWork.immediatePostDominatorQueries < 200)
			throw new haxe.Exception('diamond chain asked for only ${diamondChainWork.immediatePostDominatorQueries} immediate post-dominators');
		// The counters alone would also pass if the table were always empty and the
		// planner fell back to a normal-join search, so check every answer:
		// each diamond's join must be proven by its immediate post-dominator,
		// the next branch (or the tail after the last one).
		switch diamondChainResult.plan {
			case CCFStructured(root, _):
				if (root.nodes.length != 201)
					throw new haxe.Exception('diamond chain plan has ${root.nodes.length} top-level nodes; expected 201');
				for (index in 0...200)
					switch root.nodes[index] {
						case CFNIf(blockId, _, _, _, CBPPostDominator(join)):
							final expected = index == 199 ? "chain-tail" : 'chain-branch-${index + 1}';
							if (blockId != 'chain-branch-$index' || join != expected)
								throw new haxe.Exception('diamond $index joined `$blockId` at `$join`; expected `chain-branch-$index` at `$expected`');
						case _:
							throw new haxe.Exception('diamond $index was not planned as an if proven by its immediate post-dominator');
					}
			case CCFLegacyIrreducible(_) | CCFExceptionContinuations(_):
				throw new haxe.Exception("diamond chain selected an unstructured plan");
		}
		if (diamondChainWork.normalJoinSearches != 0)
			throw new haxe.Exception('diamond chain ran ${diamondChainWork.normalJoinSearches} normal-join searches; every join has a post-dominator proof');
		final sharedTargetBranch = syntheticFunction("synthetic.shared-target-branch", [condition], "entry", [
			syntheticBlock("entry", IRTBranch("condition", plainEdge("nested"), plainEdge("join")), source),
			syntheticBlock("nested", IRTBranch("condition", plainEdge("shared-arm"), plainEdge("shared-arm")), source),
			syntheticBlock("shared-arm", IRTJump(plainEdge("join")), source),
			syntheticBlock("join", IRTReturn(null, []), source)
		], source);
		requireStructured("nested branch with a shared target", sharedTargetBranch, planner.plan(sharedTargetBranch), verifier);
		final loopWithBreak = syntheticFunction("synthetic.loop-with-break", [condition], "loop-header", [
			syntheticBlock("loop-header", IRTBranch("condition", plainEdge("loop-body"), plainEdge("exit")), source),
			syntheticBlock("loop-body", IRTBranch("condition", plainEdge("break-arm"), plainEdge("advance")), source),
			syntheticBlock("advance", IRTJump(plainEdge("loop-header")), source),
			syntheticBlock("break-arm", IRTJump(plainEdge("exit")), source),
			syntheticBlock("exit", IRTReturn(null, []), source)
		], source);
		final loopPlan = planner.plan(loopWithBreak);
		switch loopPlan {
			case CCFStructured(_, _):
				verifier.requireValid(loopWithBreak, loopPlan);
			case CCFLegacyIrreducible(_) | CCFExceptionContinuations(_):
				throw new haxe.Exception("reducible loop with an early break selected the irreducible fallback");
		}
		final loopWithReturn = syntheticFunction("synthetic.loop-with-return", [condition], "loop-header", [
			syntheticBlock("loop-header", IRTBranch("condition", plainEdge("loop-body"), plainEdge("exit")), source),
			syntheticBlock("loop-body", IRTBranch("condition", plainEdge("early-return"), plainEdge("advance")), source),
			syntheticBlock("advance", IRTJump(plainEdge("loop-header")), source),
			syntheticBlock("early-return", IRTReturn(null, []), source),
			syntheticBlock("exit", IRTReturn(null, []), source)
		], source);
		final loopReturnPlan = planner.plan(loopWithReturn);
		switch loopReturnPlan {
			case CCFStructured(_, _):
				verifier.requireValid(loopWithReturn, loopReturnPlan);
			case CCFLegacyIrreducible(_) | CCFExceptionContinuations(_):
				throw new haxe.Exception("reducible loop with an early return selected the irreducible fallback");
		}
		final loopWithBranchedReturnValue = syntheticFunction("synthetic.loop-with-branched-return-value", [condition], "loop-header", [
			syntheticBlock("loop-header", IRTBranch("condition", plainEdge("loop-body"), plainEdge("exit")), source),
			syntheticBlock("loop-body", IRTBranch("condition", plainEdge("return-value-choice"), plainEdge("advance")), source),
			syntheticBlock("return-value-choice", IRTBranch("condition", plainEdge("first-return"), plainEdge("second-return")), source),
			syntheticBlock("first-return", IRTReturn(null, []), source),
			syntheticBlock("second-return", IRTReturn(null, []), source),
			syntheticBlock("advance", IRTJump(plainEdge("loop-header")), source),
			syntheticBlock("exit", IRTReturn(null, []), source)
		], source);
		requireStructured("loop with a branched early-return value region", loopWithBranchedReturnValue, planner.plan(loopWithBranchedReturnValue), verifier);
		final nestedLoopSharedTail = syntheticFunction("synthetic.nested-loop-shared-tail", [condition], "outer-header", [
			syntheticBlock("outer-header", IRTBranch("condition", plainEdge("outer-choice"), plainEdge("exit")), source),
			syntheticBlock("outer-choice", IRTBranch("condition", plainEdge("nested-setup"), plainEdge("shared-tail")), source),
			syntheticBlock("nested-setup", IRTBranch("condition", plainEdge("early-return"), plainEdge("nested-header")), source),
			syntheticBlock("nested-header", IRTBranch("condition", plainEdge("nested-body"), plainEdge("nested-exit")), source),
			syntheticBlock("nested-body", IRTBranch("condition", plainEdge("early-return"), plainEdge("nested-advance")), source),
			syntheticBlock("nested-advance", IRTJump(plainEdge("nested-header")), source),
			syntheticBlock("nested-exit", IRTJump(plainEdge("shared-tail")), source),
			syntheticBlock("shared-tail", IRTJump(plainEdge("outer-header")), source),
			syntheticBlock("early-return", IRTReturn(null, []), source),
			syntheticBlock("exit", IRTReturn(null, []), source)
		], source);
		requireStructured("nested loop with one outer shared cleanup tail", nestedLoopSharedTail, planner.plan(nestedLoopSharedTail), verifier);
		final directBreakNormalJoin = syntheticFunction("synthetic.direct-break-normal-join", [condition], "loop-header", [
			syntheticBlock("loop-header", IRTBranch("condition", plainEdge("body-choice"), plainEdge("exit")), source),
			syntheticBlock("body-choice", IRTBranch("condition", plainEdge("exit"), plainEdge("normal-arm")), source),
			syntheticBlock("normal-arm", IRTBranch("condition", plainEdge("early-return"), plainEdge("advance")), source),
			syntheticBlock("advance", IRTJump(plainEdge("loop-header")), source),
			syntheticBlock("early-return", IRTReturn(null, []), source),
			syntheticBlock("exit", IRTReturn(null, []), source)
		], source);
		requireStructured("direct loop break beside a normal join arm", directBreakNormalJoin, planner.plan(directBreakNormalJoin), verifier);
		final directContinueNormalJoin = syntheticFunction("synthetic.direct-continue-normal-join", [condition], "loop-header", [
			syntheticBlock("loop-header", IRTBranch("condition", plainEdge("body-choice"), plainEdge("exit")), source),
			syntheticBlock("body-choice", IRTBranch("condition", plainEdge("loop-header"), plainEdge("normal-arm")), source),
			syntheticBlock("normal-arm", IRTBranch("condition", plainEdge("early-return"), plainEdge("advance")), source),
			syntheticBlock("advance", IRTJump(plainEdge("loop-header")), source),
			syntheticBlock("early-return", IRTReturn(null, []), source),
			syntheticBlock("exit", IRTReturn(null, []), source)
		], source);
		requireStructured("direct loop continue beside a normal join arm", directContinueNormalJoin, planner.plan(directContinueNormalJoin), verifier);
		final convergingBreakBlocks = [
			syntheticBlock("loop-header", IRTBranch("condition", plainEdge("first-choice"), plainEdge("exit")), source),
			syntheticBlock("first-choice", IRTBranch("condition", plainEdge("short-break"), plainEdge("second-choice")), source),
			syntheticBlock("second-choice", IRTBranch("condition", plainEdge("long-break"), plainEdge("advance")), source),
			syntheticBlock("advance", IRTJump(plainEdge("loop-header")), source),
			syntheticBlock("short-break", IRTJump(plainEdge("shared-break")), source),
			syntheticBlock("long-break", IRTJump(plainEdge("break-detour")), source),
			syntheticBlock("break-detour", IRTJump(plainEdge("shared-break")), source),
			syntheticBlock("shared-break", IRTJump(plainEdge("exit")), source),
			syntheticBlock("exit", IRTReturn(null, []), source)
		];
		final convergingBreak = syntheticFunction("synthetic.converging-break-chains", [condition], "loop-header", convergingBreakBlocks, source);
		requireStructured("converging loop-break chains", convergingBreak, planner.plan(convergingBreak), verifier);
		final reorderedConvergingBreak = syntheticFunction("synthetic.converging-break-chains-reordered", [condition], "loop-header", [
			convergingBreakBlocks[0],
			convergingBreakBlocks[1],
			convergingBreakBlocks[2],
			convergingBreakBlocks[3],
			convergingBreakBlocks[5],
			convergingBreakBlocks[6],
			convergingBreakBlocks[4],
			convergingBreakBlocks[7],
			convergingBreakBlocks[8]
		], source);
		requireStructured("reordered converging loop-break chains", reorderedConvergingBreak, planner.plan(reorderedConvergingBreak), verifier);
		final invertedPreTest = syntheticFunction("synthetic.inverted-pre-test", [condition], "loop-header", [
			syntheticBlock("loop-header", IRTBranch("condition", plainEdge("exit"), plainEdge("loop-body")), source),
			syntheticBlock("loop-body", IRTJump(plainEdge("loop-header")), source),
			syntheticBlock("exit", IRTReturn(null, []), source)
		], source);
		requireInvertedLoop("pre-test", invertedPreTest, planner.plan(invertedPreTest), false, verifier);
		final invertedPostTest = syntheticFunction("synthetic.inverted-post-test", [condition], "loop-body", [
			syntheticBlock("loop-body", IRTJump(plainEdge("loop-decision")), source),
			syntheticBlock("loop-decision", IRTBranch("condition", plainEdge("exit"), plainEdge("loop-body")), source),
			syntheticBlock("exit", IRTReturn(null, []), source)
		], source);
		requireInvertedLoop("post-test", invertedPostTest, planner.plan(invertedPostTest), true, verifier);
		final selector:HxcIRParameter = {
			id: "selector",
			type: IRTInt(32, true),
			source: source
		};
		final normalJoinSwitch = syntheticFunction("synthetic.normal-join-switch", [selector], "entry", [
			syntheticBlock("entry", IRTSwitch("selector", [
				{value: IRCInt("1"), edge: plainEdge("early-return")},
				{value: IRCInt("2"), edge: plainEdge("first-arm")}
			],
				plainEdge("second-arm")),
				source),
			syntheticBlock("early-return", IRTReturn(null, []), source),
			syntheticBlock("first-arm", IRTJump(plainEdge("common-tail")), source),
			syntheticBlock("second-arm", IRTJump(plainEdge("common-tail")), source),
			syntheticBlock("common-tail", IRTReturn(null, []), source)
		], source);
		requireStructured("switch with an abrupt arm and common normal tail", normalJoinSwitch, planner.plan(normalJoinSwitch), verifier);
		final loopSwitchAbruptTail = syntheticFunction("synthetic.loop-switch-abrupt-tail", [condition, selector], "loop-header", [
			syntheticBlock("loop-header", IRTBranch("condition", plainEdge("dispatch"), plainEdge("exit")), source),
			syntheticBlock("dispatch", IRTSwitch("selector", [
				{
					value: IRCInt("1"),
					edge: plainEdge("exit")
				}
			],
				plainEdge("advance")), source),
			syntheticBlock("advance", IRTJump(plainEdge("loop-header")), source),
			syntheticBlock("exit", IRTReturn(null, []), source)
		], source);
		final loopSwitchAbruptPlan = planner.plan(loopSwitchAbruptTail);
		switch loopSwitchAbruptPlan {
			case CCFStructured(root, deferredBreakTargets):
				verifier.requireValid(loopSwitchAbruptTail, loopSwitchAbruptPlan);
				if (deferredBreakTargets.length != 0 || countDeferredSwitchBreaks(root) != 0)
					throw new haxe.Exception("loop switch return tail retained a needless structural goto");
			case CCFLegacyIrreducible(_) | CCFExceptionContinuations(_):
				throw new haxe.Exception("reducible loop switch return selected the irreducible fallback");
		}
		final loopSwitchBreak = syntheticFunction("synthetic.loop-switch-break", [condition, selector], "loop-header", [
			syntheticBlock("loop-header", IRTBranch("condition", plainEdge("dispatch"), plainEdge("exit")), source),
			syntheticBlock("dispatch", IRTSwitch("selector", [
				{
					value: IRCInt("1"),
					edge: plainEdge("exit")
				}
			],
				plainEdge("advance")),
				source),
			syntheticBlock("advance", IRTJump(plainEdge("loop-header")), source),
			syntheticBlock("exit", IRTJump(plainEdge("function-return")), source),
			syntheticBlock("function-return", IRTReturn(null, []), source)
		], source);
		final loopSwitchPlan = planner.plan(loopSwitchBreak);
		switch loopSwitchPlan {
			case CCFStructured(root, deferredBreakTargets):
				verifier.requireValid(loopSwitchBreak, loopSwitchPlan);
				if (deferredBreakTargets.join(",") != "exit" || countDeferredSwitchBreaks(root) != 1)
					throw new haxe.Exception("loop switch break did not retain its single bounded structural escape");
			case CCFLegacyIrreducible(_) | CCFExceptionContinuations(_):
				throw new haxe.Exception("reducible loop switch break selected the irreducible fallback");
		}
		final loopSwitchBreakWithSharedContinue = syntheticFunction("synthetic.loop-switch-break-with-shared-continue", [condition, selector], "loop-header", [
			syntheticBlock("loop-header", IRTBranch("condition", plainEdge("dispatch"), plainEdge("exit")), source),
			syntheticBlock("dispatch", IRTSwitch("selector", [
				{
					value: IRCInt("1"),
					edge: plainEdge("break-arm")
				},
				{value: IRCInt("2"), edge: plainEdge("first-continuing-arm")},
				{value: IRCInt("3"), edge: plainEdge("second-continuing-arm")}
			],
				plainEdge("shared-continue")),
				source),
			syntheticBlock("break-arm", IRTJump(plainEdge("exit")), source),
			syntheticBlock("first-continuing-arm", IRTJump(plainEdge("shared-continue")), source),
			syntheticBlock("second-continuing-arm", IRTJump(plainEdge("shared-continue")), source),
			syntheticBlock("shared-continue", IRTJump(plainEdge("loop-header")), source),
			syntheticBlock("exit", IRTJump(plainEdge("function-return")), source),
			syntheticBlock("function-return", IRTReturn(null, []), source)
		], source);
		final loopSwitchSharedContinuePlan = planner.plan(loopSwitchBreakWithSharedContinue);
		switch loopSwitchSharedContinuePlan {
			case CCFStructured(root, deferredBreakTargets):
				verifier.requireValid(loopSwitchBreakWithSharedContinue, loopSwitchSharedContinuePlan);
				if (deferredBreakTargets.join(",") != "exit" || countDeferredSwitchBreaks(root) != 1)
					throw new haxe.Exception("loop switch with a shared continuing tail lost its one bounded break");
			case CCFLegacyIrreducible(_) | CCFExceptionContinuations(_):
				throw new haxe.Exception("reducible loop switch with a shared continuing tail selected the irreducible fallback");
		}
		final loopSwitchWithAbruptDefault = syntheticFunction("synthetic.loop-switch-with-abrupt-default", [condition, selector], "loop-header", [
			syntheticBlock("loop-header", IRTBranch("condition", plainEdge("dispatch"), plainEdge("exit")), source),
			syntheticBlock("dispatch", IRTSwitch("selector", [
				{
					value: IRCInt("1"),
					edge: plainEdge("first-arm")
				},
				{value: IRCInt("2"), edge: plainEdge("second-arm")}
			],
				plainEdge("error-choice")),
				source),
			syntheticBlock("first-arm", IRTJump(plainEdge("shared-continue-prefix")), source),
			syntheticBlock("second-arm", IRTJump(plainEdge("shared-continue-prefix")), source),
			syntheticBlock("shared-continue-prefix", IRTJump(plainEdge("loop-header")), source),
			syntheticBlock("error-choice", IRTBranch("condition", plainEdge("first-return"), plainEdge("second-return")), source),
			syntheticBlock("first-return", IRTReturn(null, []), source),
			syntheticBlock("second-return", IRTReturn(null, []), source),
			syntheticBlock("exit", IRTReturn(null, []), source)
		], source);
		requireStructured("loop switch with a shared continuation and an abrupt default", loopSwitchWithAbruptDefault,
			planner.plan(loopSwitchWithAbruptDefault), verifier);
		final loopSwitchWithDistinctContinuePrefixes = syntheticFunction("synthetic.loop-switch-with-distinct-continue-prefixes", [condition, selector],
			"loop-header", [
				syntheticBlock("loop-header", IRTBranch("condition", plainEdge("dispatch"), plainEdge("exit")), source),
				syntheticBlock("dispatch", IRTSwitch("selector", [
					{
						value: IRCInt("1"),
						edge: plainEdge("first-work")
					}
				],
					plainEdge("second-work")),
					source),
				syntheticBlock("first-work", IRTJump(plainEdge("loop-header")), source),
				syntheticBlock("second-work", IRTJump(plainEdge("loop-header")), source),
				syntheticBlock("exit", IRTReturn(null, []), source)
			], source);
		requireStructured("loop switch keeps distinct continue prefixes in their own arms", loopSwitchWithDistinctContinuePrefixes,
			planner.plan(loopSwitchWithDistinctContinuePrefixes), verifier);

		final irreducible = syntheticFunction("synthetic.irreducible", [condition], "entry", [
			syntheticBlock("entry", IRTBranch("condition", plainEdge("left-entry"), plainEdge("right-entry")), source),
			syntheticBlock("left-entry", IRTJump(plainEdge("right-entry")), source),
			syntheticBlock("right-entry", IRTBranch("condition", plainEdge("left-entry"), plainEdge("exit")), source),
			syntheticBlock("exit", IRTReturn(null, []), source)
		], source);
		final irreduciblePlan = planner.plan(irreducible);
		switch irreduciblePlan {
			case CCFLegacyIrreducible(entries):
				if (entries.join(",") != "left-entry,right-entry")
					throw new haxe.Exception('irreducible entry proof drifted: ${entries.join(",")}');
				verifier.requireValid(irreducible, irreduciblePlan);
			case CCFStructured(_, _) | CCFExceptionContinuations(_):
				throw new haxe.Exception("irreducible graph was incorrectly structuralized");
		}
		final nestedIrreducible = syntheticFunction("synthetic.nested-irreducible", [condition, selector], "entry", [
			syntheticBlock("entry", IRTSwitch("selector", [
				{
					value: IRCInt("1"),
					edge: plainEdge("left-entry")
				},
				{value: IRCInt("2"), edge: plainEdge("right-entry")}
			],
				plainEdge("exit")),
				source),
			syntheticBlock("left-entry", IRTJump(plainEdge("right-entry")), source),
			syntheticBlock("right-entry", IRTBranch("condition", plainEdge("left-entry"), plainEdge("entry")), source),
			syntheticBlock("exit", IRTReturn(null, []), source)
		], source);
		final nestedIrreduciblePlan = planner.plan(nestedIrreducible);
		switch nestedIrreduciblePlan {
			case CCFLegacyIrreducible(entries):
				if (entries.join(",") != "left-entry,right-entry")
					throw new haxe.Exception('nested irreducible entry proof drifted: ${entries.join(",")}');
				verifier.requireValid(nestedIrreducible, nestedIrreduciblePlan);
			case CCFStructured(_, _) | CCFExceptionContinuations(_):
				throw new haxe.Exception("nested irreducible graph was incorrectly structuralized");
		}
		final sharedAbruptPrefixes = syntheticFunction("synthetic.shared-abrupt-prefixes", [condition, selector], "entry", [
			syntheticBlock("entry", IRTSwitch("selector", [
				{
					value: IRCInt("1"),
					edge: plainEdge("first-arm")
				},
				{value: IRCInt("2"), edge: plainEdge("second-arm")}
			],
				plainEdge("default-arm")),
				source),
			syntheticBlock("first-arm", IRTJump(plainEdge("split")), source),
			syntheticBlock("split", IRTBranch("condition", plainEdge("first-return"), plainEdge("second-return")), source),
			syntheticBlock("second-arm", IRTJump(plainEdge("first-return")), source),
			syntheticBlock("default-arm", IRTJump(plainEdge("second-return")), source),
			syntheticBlock("first-return", IRTReturn(null, []), source),
			syntheticBlock("second-return", IRTReturn(null, []), source)
		], source);
		requireStructured("overlapping prefixes that end only in shared abrupt tails", sharedAbruptPrefixes, planner.plan(sharedAbruptPrefixes), verifier);

		requirePlanFailure("unreachable-block", () -> planner.plan(syntheticFunction("synthetic.unreachable", [], "entry", [
			syntheticBlock("entry", IRTReturn(null, []), source),
			syntheticBlock("orphan", IRTReturn(null, []), source)
		], source)));
		requirePlanFailure("edge-cleanup", () -> planner.plan(syntheticFunction("synthetic.edge-cleanup", [], "entry", [
			syntheticBlock("entry", IRTJump({
				targetBlockId: "exit",
				arguments: [],
				cleanup: [{regionId: "region", actionId: "action"}]
			}), source),
			syntheticBlock("exit", IRTReturn(null, []), source)
		], source)));
		requirePlanFailure("instruction-failure-block", () -> planner.plan(syntheticFunction("synthetic.instruction-failure-block", [], "entry", [
			syntheticBlock("entry", IRTJump(plainEdge("failure")), source, [
				{
					id: "failing-call",
					result: null,
					kind: IRIOCall({
						dispatch: IRCDNative("synthetic_status"),
						arguments: [],
						returnType: IRTVoid,
						failure: {
							kind: IRFNativeStatus,
							target: IRFTBlock("failure"),
							arguments: [],
							cleanup: []
						}
					}),
					source: source
				}
			]),
			syntheticBlock("failure", IRTReturn(null, []), source)
		], source)));
		requirePlanFailure("malformed-region", () -> verifier.requireValid(diamond, CCFStructured(new CBodyControlFlowRegion([], CFCClosed), [])));
		requirePlanFailure("exception-plan-without-exception", () -> verifier.requireValid(diamond, CCFExceptionContinuations([])));
		requirePlanFailure("wrong-exception-target", () -> verifier.requireValid(directException, CCFExceptionContinuations(["entry"])));
		requirePlanFailure("swapped-branch-edges", () -> verifier.requireValid(diamond, CCFStructured(new CBodyControlFlowRegion([
			CFNIf("entry", "condition", new CBodyControlFlowRegion([CFNBlock("when-false")], CFCFallthrough),
				new CBodyControlFlowRegion([CFNBlock("when-true")], CFCFallthrough), CBPPostDominator("join")),
			CFNBlock("join")
		], CFCReturn("join")), [])));
		final sequence = syntheticFunction("synthetic.sequence", [], "entry", [
			syntheticBlock("entry", IRTJump(plainEdge("middle")), source),
			syntheticBlock("middle", IRTJump(plainEdge("exit")), source),
			syntheticBlock("exit", IRTReturn(null, []), source)
		], source);
		requirePlanFailure("reordered-sequence",
			() -> verifier.requireValid(sequence,
				CCFStructured(new CBodyControlFlowRegion([CFNBlock("middle"), CFNBlock("entry"), CFNBlock("exit")], CFCReturn("exit")), [])));

		final emission = syntheticControlFlowEmission(loopSwitchBreak, loopSwitchPlan, nestedIrreducible, nestedIrreduciblePlan);
		return {
			summary: "typed-region-plan:direct-exception-continuation-reported;reducible-diamond-normal-joins-loop-break-return-converging-abrupt-escapes-inverted-pre-post-and-bounded-switch-escape-structured;maximal-and-nested-irreducible-fallback;malformed-unreachable-cleanup-and-instruction-failure-region-edge-mapping-and-sequence-order-rejected",
			emissionC: emission.source,
			gotoProvenance: emission.gotoProvenance
		};
	}

	/**
		Build an early-return ladder: each check either returns or goes on to the next.

		`ELSWhileLoop` makes the checks a `while` body whose last step jumps
		back to the loop header, so the proofs use the loop's own region and its
		break and continue targets instead of the whole function. `ELSSwitch`
		branches on an integer selector instead of the Boolean condition.
	**/
	static function syntheticEarlyReturnLadder(id:String, condition:HxcIRParameter, steps:Int, shape:EvaluationLadderShape,
			source:HxcSourceSpan):HxcIRFunction {
		final selector:HxcIRParameter = {
			id: "selector",
			type: IRTInt(32, true),
			source: source
		};
		final insideLoop = shape == ELSWhileLoop;
		final blocks:Array<HxcIRBlock> = [];
		final tail = insideLoop ? "loop-latch" : "common-tail";
		if (insideLoop)
			blocks.push(syntheticBlock("loop-header", IRTBranch("condition", plainEdge("check-0"), plainEdge("loop-exit")), source));
		for (index in 0...steps) {
			final next = index == steps - 1 ? tail : 'check-${index + 1}';
			final terminator = switch shape {
				case ELSSwitch: IRTSwitch("selector", [{value: IRCInt("1"), edge: plainEdge('early-return-$index')}], plainEdge(next));
				case ELSTopLevel | ELSWhileLoop: IRTBranch("condition", plainEdge('early-return-$index'), plainEdge(next));
			};
			blocks.push(syntheticBlock('check-$index', terminator, source));
		}
		for (index in 0...steps)
			blocks.push(syntheticBlock('early-return-$index', IRTReturn(null, []), source));
		if (insideLoop) {
			blocks.push(syntheticBlock("loop-latch", IRTJump(plainEdge("loop-header")), source));
			blocks.push(syntheticBlock("loop-exit", IRTReturn(null, []), source));
		} else {
			blocks.push(syntheticBlock("common-tail", IRTReturn(null, []), source));
		}
		return syntheticFunction(id, [shape == ELSSwitch ? selector : condition], insideLoop ? "loop-header" : "check-0", blocks, source);
	}

	/**
		Require planning work to grow in a straight line with an early-return ladder.

		One size can pass a fixed limit while the work still grows with the
		square of the function's length; haxe_c-wlap.6 removed such growth from
		three separate searches. So this plans each ladder shape at about 300
		and 1,200 blocks and allows the work per block to grow by at most 15
		percent. A square-shaped search would make it grow about four times.
		The check uses counters only, never elapsed time, so a busy machine
		cannot make it fail.

		The ratio is computed in floating point: quadratic work multiplied by a
		block count and a scale factor passes 2^31, where a 32-bit `Int`
		product would wrap around and let the regression through. Each plan
		must also be structured, so a fallback that skips the searches cannot
		pass by doing less work.
	**/
	static function requireLinearLadderWork(planner:CBodyControlFlowPlanner, verifier:CBodyControlFlowPlanVerifier, condition:HxcIRParameter,
			source:HxcSourceSpan):Void {
		for (shape in [ELSTopLevel, ELSWhileLoop, ELSSwitch]) {
			final label = switch shape {
				case ELSTopLevel: "top-level";
				case ELSWhileLoop: "while-loop";
				case ELSSwitch: "switch";
			};
			final small = syntheticEarlyReturnLadder('synthetic.$label-ladder-small', condition, 150, shape, source);
			final large = syntheticEarlyReturnLadder('synthetic.$label-ladder-large', condition, 600, shape, source);
			final smallResult = planner.planWithWorkReport(small);
			final largeResult = planner.planWithWorkReport(large);
			requireStructured('${small.blocks.length}-block $label early-return ladder', small, smallResult.plan, verifier);
			requireStructured('${large.blocks.length}-block $label early-return ladder', large, largeResult.plan, verifier);
			final smallWork = totalControlFlowWork(smallResult.work);
			final largeWork = totalControlFlowWork(largeResult.work);
			final smallWorkPerBlock = smallWork / small.blocks.length;
			final largeWorkPerBlock = largeWork / large.blocks.length;
			if (largeWorkPerBlock > 1.15 * smallWorkPerBlock)
				throw new haxe.Exception('$label early-return ladder work grew from $smallWork at ${small.blocks.length} blocks to $largeWork at '
					+ '${large.blocks.length} blocks; planning work per block may grow at most 15 percent');
			// Inside a loop every proof uses the loop's region. Its continuation
			// index must be built once for each escape set, at most four, not once
			// per proof: a miss in the region memo would rebuild it every time.
			if (shape == ELSWhileLoop) {
				final work = largeResult.work;
				if (work.forwardReachabilitySearches > 4)
					throw new haxe.Exception('while-loop early-return ladder started ${work.forwardReachabilitySearches} forward walks for '
						+ '${work.normalJoinCandidateProofs} proofs; the loop region must share its continuation index');
			}
		}
	}

	/**
		Require each allowed region to compute its abrupt-completion set once.

		Inside a loop, a candidate that leads straight to the next iteration can
		need the set of blocks whose every path returns. The search asks for it when
		another arm is a guard such as `if (done) break;`. In this ladder, every
		second early exit breaks the loop and the others share one return, so the
		search asks several times. The set depends only on the region, and the
		function has two regions (the whole function and the loop), so it may
		be computed at most twice; later proofs must reuse it.
	**/
	static function requireRegionAbruptMemo(planner:CBodyControlFlowPlanner, verifier:CBodyControlFlowPlanVerifier, condition:HxcIRParameter,
			source:HxcSourceSpan):Void {
		final steps = 8;
		final blocks:Array<HxcIRBlock> = [];
		blocks.push(syntheticBlock("loop-header", IRTBranch("condition", plainEdge("check-0"), plainEdge("loop-exit")), source));
		for (index in 0...steps) {
			final next = index == steps - 1 ? "loop-latch" : 'check-${index + 1}';
			blocks.push(syntheticBlock('check-$index', IRTBranch("condition", plainEdge('early-exit-$index'), plainEdge(next)), source));
		}
		for (index in 0...steps)
			blocks.push(syntheticBlock('early-exit-$index', IRTJump(plainEdge(index % 2 == 0 ? "loop-exit" : "shared-return")), source));
		blocks.push(syntheticBlock("shared-return", IRTReturn(null, []), source));
		blocks.push(syntheticBlock("loop-latch", IRTJump(plainEdge("loop-header")), source));
		blocks.push(syntheticBlock("loop-exit", IRTReturn(null, []), source));
		final fn = syntheticFunction("synthetic.loop-shared-return-ladder", [condition], "loop-header", blocks, source);
		final result = planner.planWithWorkReport(fn);
		requireStructured("loop ladder with a shared return", fn, result.plan, verifier);
		final work = result.work;
		if (work.abruptCompletionSetSearches > 2)
			throw new haxe.Exception('loop ladder with a shared return computed ${work.abruptCompletionSetSearches} abrupt-completion sets; '
				+ 'each of its two regions may compute the set at most once');
		if (work.abruptCompletionSetReuses == 0)
			throw new haxe.Exception('loop ladder with a shared return never reused its abrupt-completion set; the region memo did not run');
	}

	/**
		Add every counted unit of control-flow search work into one total.

		`forwardReachabilityBlockVisits` already includes the bounded
		continuation walks, so `continuationSearchBlockVisits` is left out
		rather than counted twice.
	**/
	static function totalControlFlowWork(work:CBodyControlFlowWorkReport):Int
		return work.normalJoinCandidateProofs + work.normalJoinDistanceBlockVisits + work.completionRegionBlockVisits + work.completionSetInitialBlockScans
			+ work.completionSetWorklistDequeues + work.abruptCompletionSetInitialBlockScans + work.abruptCompletionSetWorklistDequeues
			+ work.forwardReachabilityBlockVisits + work.continuationQueries + work.prefixDisjointBlockVisits;

	static function requireStructured(label:String, fn:HxcIRFunction, plan:CBodyControlFlowPlan, verifier:CBodyControlFlowPlanVerifier):Void {
		switch plan {
			case CCFStructured(_, _):
				verifier.requireValid(fn, plan);
			case CCFLegacyIrreducible(_) | CCFExceptionContinuations(_):
				throw new haxe.Exception('reducible $label selected the irreducible fallback');
		}
	}

	static function syntheticControlFlowEmission(bounded:HxcIRFunction, boundedPlan:CBodyControlFlowPlan, irreducible:HxcIRFunction,
			irreduciblePlan:CBodyControlFlowPlan):EvaluationControlFlowEmission {
		final unit = new CTranslationUnit();
		unit.includes.push({path: "stdbool.h", kind: System});
		unit.includes.push({path: "stdint.h", kind: System});
		final emitter = new CBodyEmitter();
		final boundedName = new CIdentifier("hxc_bounded_control_flow");
		final irreducibleName = new CIdentifier("hxc_legacy_control_flow");
		final gotoProvenance:Array<EvaluationGotoProvenance> = [];
		addSyntheticControlFlowFunction(unit, emitter, bounded, boundedPlan, boundedName, "hxc_bounded_label", gotoProvenance);
		addSyntheticControlFlowFunction(unit, emitter, irreducible, irreduciblePlan, irreducibleName, "hxc_legacy_label", gotoProvenance);
		var irreducibleGotoCount = 0;
		for (item in gotoProvenance)
			if (item.category == EGCIrreducibleCfg)
				irreducibleGotoCount++;
		if (irreducibleGotoCount != 6)
			throw new haxe.Exception('synthetic goto provenance expected 6 irreducible gotos, received $irreducibleGotoCount');
		unit.declarations.push(DFunction({
			storage: [],
			functionSpecifiers: [],
			returnType: new CType(TNativeInt(IRInt, true)),
			declarator: DFunction(DName(new CIdentifier("main")), FPPrototype([], false)),
			body: SBlock([
				SExpr(ECall(EIdentifier(boundedName), [EBool(false), EInt(CIntegerLiteral.decimal("0"))])),
				SExpr(ECall(EIdentifier(boundedName), [EBool(true), EInt(CIntegerLiteral.decimal("1"))])),
				SExpr(ECall(EIdentifier(irreducibleName), [EBool(false), EInt(CIntegerLiteral.decimal("0"))])),
				SReturn(EInt(CIntegerLiteral.decimal("0")))
			]),
			attributes: []
		}));
		return {
			source: new CASTPrinter().printTranslationUnit(unit),
			gotoProvenance: gotoProvenance
		};
	}

	static function addSyntheticControlFlowFunction(unit:CTranslationUnit, emitter:CBodyEmitter, fn:HxcIRFunction, plan:CBodyControlFlowPlan,
			cName:CIdentifier, labelPrefix:String, gotoProvenance:Array<EvaluationGotoProvenance>):Void {
		final parameterNames:Map<String, CIdentifier> = [];
		for (parameter in fn.parameters)
			parameterNames.set(parameter.id, new CIdentifier(parameter.id));
		final labelNames:Map<String, CIdentifier> = [];
		for (index => block in fn.blocks)
			labelNames.set(block.id, new CIdentifier('${labelPrefix}_$index'));
		new CBodyControlFlowPlanVerifier().requireValid(fn, plan);
		appendPlanGotoProvenance(gotoProvenance, fn, plan, cName, labelNames);
		final localNames:Map<String, CIdentifier> = [];
		final temporaryNames:Map<String, CIdentifier> = [];
		final functionNames:Map<String, CIdentifier> = [];
		final globalNames:Map<String, CIdentifier> = [];
		final helperNames:Map<String, CIdentifier> = [];
		final tailArgumentNames:Map<String, Array<CIdentifier>> = [];
		unit.declarations.push(DFunction({
			storage: [SStatic],
			functionSpecifiers: [],
			returnType: emitter.cType(fn.returnType),
			declarator: DFunction(DName(cName), FPPrototype(emitter.parameters(fn, parameterNames), false)),
			body: emitter.emitBody(fn, parameterNames, localNames, temporaryNames, functionNames, globalNames, helperNames, false, tailArgumentNames,
				labelNames),
			attributes: []
		}));
	}

	static function appendPlanGotoProvenance(result:Array<EvaluationGotoProvenance>, fn:HxcIRFunction, plan:CBodyControlFlowPlan, cName:CIdentifier,
			labelNames:Map<String, CIdentifier>):Void {
		switch plan {
			case CCFStructured(_, _):
			case CCFLegacyIrreducible(_):
				for (block in fn.blocks) {
					final terminator = switch block.terminator {
						case null: throw new haxe.Exception('synthetic irreducible function `${fn.id}` lost terminator `${block.id}`');
						case value: value;
					};
					final targets:Array<String> = switch terminator.kind {
						case IRTJump(edge): [edge.targetBlockId];
						case IRTBranch(_, whenTrue, whenFalse): [whenTrue.targetBlockId, whenFalse.targetBlockId];
						case IRTSwitch(_, cases, defaultEdge): cases.map(item -> item.edge.targetBlockId).concat([defaultEdge.targetBlockId]);
						case IRTTagSwitch(_, cases, defaultEdge):
							final values = cases.map(item -> item.edge.targetBlockId);
							if (defaultEdge != null)
								values.push(defaultEdge.targetBlockId);
							values;
						case IRTReturn(_, _) | IRTThrow(_, _): [];
						case IRTUnreachable:
							throw new haxe.Exception('synthetic irreducible function `${fn.id}` cannot emit unreachable block `${block.id}`');
					};
					for (targetBlockId in targets)
						appendGotoProvenance(result, EGCIrreducibleCfg, fn, cName, block.id, targetBlockId, labelNames);
				}
			case CCFExceptionContinuations(_):
				throw new haxe.Exception('synthetic exception graph `${fn.id}` needs dedicated exception-goto provenance');
		}
	}

	static function appendGotoProvenance(result:Array<EvaluationGotoProvenance>, category:EvaluationGotoCategory, fn:HxcIRFunction, cName:CIdentifier,
			ownerBlockId:String, targetBlockId:String, labelNames:Map<String, CIdentifier>):Void {
		final targetLabel = labelNames.get(targetBlockId);
		if (targetLabel == null)
			throw new haxe.Exception('synthetic goto provenance for `${fn.id}` cannot resolve target block `$targetBlockId`');
		var occurrence = 1;
		for (item in result)
			if (item.path == CONTROL_FLOW_ARTIFACT_PATH && item.cFunctionName == cName.value && item.targetLabel == targetLabel.value)
				occurrence++;
		result.push({
			category: category,
			path: CONTROL_FLOW_ARTIFACT_PATH,
			functionId: fn.id,
			cFunctionName: cName.value,
			ownerBlockId: ownerBlockId,
			targetBlockId: targetBlockId,
			targetLabel: targetLabel.value,
			occurrence: occurrence
		});
	}

	static function requireInvertedLoop(label:String, fn:HxcIRFunction, plan:CBodyControlFlowPlan, postTest:Bool, verifier:CBodyControlFlowPlanVerifier):Void {
		switch plan {
			case CCFStructured(root, _):
				verifier.requireValid(fn, plan);
				if (countLoopPolarity(root, postTest, false) != 1)
					throw new haxe.Exception('inverted $label loop lost its continue-on-false polarity');
			case CCFLegacyIrreducible(_) | CCFExceptionContinuations(_):
				throw new haxe.Exception('reducible inverted $label loop selected the irreducible fallback');
		}
	}

	static function countLoopPolarity(region:CBodyControlFlowRegion, postTest:Bool, continuesWhenTrue:Bool):Int {
		var count = 0;
		for (node in region.nodes) {
			switch node {
				case CFNBlock(_):
				case CFNIf(_, _, whenTrue, whenFalse, _):
					count += countLoopPolarity(whenTrue, postTest, continuesWhenTrue);
					count += countLoopPolarity(whenFalse, postTest, continuesWhenTrue);
				case CFNWhile(_, _, _, actualPolarity, condition, body, _):
					if (!postTest && actualPolarity == continuesWhenTrue)
						count++;
					count += countLoopPolarity(condition, postTest, continuesWhenTrue);
					count += countLoopPolarity(body, postTest, continuesWhenTrue);
				case CFNDoWhile(_, _, _, actualPolarity, body, condition, _):
					if (postTest && actualPolarity == continuesWhenTrue)
						count++;
					count += countLoopPolarity(body, postTest, continuesWhenTrue);
					count += countLoopPolarity(condition, postTest, continuesWhenTrue);
				case CFNSwitch(_, _, arms, _) | CFNTagSwitch(_, _, arms, _):
					for (arm in arms)
						count += countLoopPolarity(arm.body, postTest, continuesWhenTrue);
			}
		}
		return count;
	}

	static function countDeferredSwitchBreaks(region:CBodyControlFlowRegion):Int {
		var count = switch region.completion {
			case CFCDeferredBreak(_, _, CDBRLoopBreakThroughSwitch): 1;
			case _: 0;
		};
		for (node in region.nodes) {
			switch node {
				case CFNBlock(_):
				case CFNIf(_, _, whenTrue, whenFalse, _):
					count += countDeferredSwitchBreaks(whenTrue);
					count += countDeferredSwitchBreaks(whenFalse);
				case CFNWhile(_, _, _, _, condition, body, _):
					count += countDeferredSwitchBreaks(condition);
					count += countDeferredSwitchBreaks(body);
				case CFNDoWhile(_, _, _, _, body, condition, _):
					count += countDeferredSwitchBreaks(body);
					count += countDeferredSwitchBreaks(condition);
				case CFNSwitch(_, _, arms, _) | CFNTagSwitch(_, _, arms, _):
					for (arm in arms)
						count += countDeferredSwitchBreaks(arm.body);
			}
		}
		return count;
	}

	/**
		Keep the code of a nested case in its case (haxe_c-oogu.114).

		Only one arm of the outer switch continues, and only one arm of the switch
		inside it. The planner once took the innermost block as the place where the
		outer arms meet, so C read `middle` after the block that declares it. The
		first check pins the smallest correct C. The next ones hand the old plan to
		the verifier and to the emitter, and each must refuse it by itself.
	**/
	static function verifyArmScopes():Void {
		final source = new HxcSourceSpan("test/evaluation_order/arm-scopes.hx", 1, 1, 1, 2);
		final localSource = new HxcSourceSpan("test/evaluation_order/arm-scopes.hx", 7, 3, 7, 9);
		final i32:HxcIRTypeRef = IRTInt(32, true);
		function equal(label:String, actual:String, expected:String):Void {
			if (actual != expected)
				throw new haxe.Exception(label + " mismatch\nactual=" + haxe.Json.stringify(actual) + "\nexpected=" + haxe.Json.stringify(expected));
		}
		function choose(caseTarget:String):HxcIRTerminatorKind
			return IRTSwitch("selector", [{value: IRCInt("1"), edge: plainEdge(caseTarget)}], plainEdge("tail"));
		function consume(id:String, valueId:String):HxcIRInstruction
			return effectInstruction(id, IRIOCall({
				dispatch: IRCDDirect("consume"),
				arguments: [valueId],
				returnType: IRTVoid,
				failure: null
			}), source);
		final fn = syntheticValueFunction("synthetic.nested-case-scope", IRTVoid, [{id: "selector", type: i32, source: source}],
			[syntheticLocal("middle", i32, localSource)], [
				syntheticBlock("entry", choose("outer-case"), source),
				syntheticBlock("outer-case", choose("inner-case"), source, [
					effectInstruction("declare-middle", IRIOInitialize(IRPLocal("middle"), "selector", IRISUninitialized, IRISInitialized), source)
				]),
				syntheticBlock("inner-case", IRTSwitch("selector", [
					{
						value: IRCInt("1"),
						edge: plainEdge("first-return")
					}
				], plainEdge("second-return")), source,
					[
						valueInstruction("read-middle", "read", i32, IRIOLoad(IRPLocal("middle")), source),
						consume("use-middle", "read")
					]),
				syntheticBlock("first-return", IRTReturn(null, []), source),
				syntheticBlock("second-return", IRTReturn(null, []), source, [consume("use-second", "selector")]),
				syntheticBlock("tail", IRTReturn(null, []), source, [consume("use-tail", "selector")])
			], source);
		function emit(plan:Null<CBodyControlFlowPlan>):String {
			final labels:Map<String, CIdentifier> = [];
			for (index => block in fn.blocks)
				labels.set(block.id, new CIdentifier('label_$index'));
			final resolution = plan == null ? null : new CBodyControlFlowPlanResolution(new CBodyControlFlowPlanningResult(plan,
				CBodyControlFlowWorkReport.zero()), false);
			return new CASTPrinter().printStmt(new CBodyEmitter().emitBody(fn, ["selector" => new CIdentifier("selector")],
				["middle" => new CIdentifier("middle")], ["read" => new CIdentifier("read")], ["consume" => new CIdentifier("consume")], [], [], false, [],
				labels, null, [], new CIdentifier("abort"), resolution));
		}
		equal("nested case", emit(null),
			"{\n  switch (selector) {\n    case 1:\n      {\n        int32_t middle = selector;\n        switch (selector) {\n"
			+ "          case 1:\n            {\n              consume(middle);\n              switch (selector) {\n"
			+ "                case 1:\n                  {\n                    break;\n                  }\n"
			+ "                default:\n                  {\n                    consume(selector);\n                    return;\n"
			+ "                  }\n              }\n              return;\n            }\n"
			+ "          default:\n            {\n              break;\n            }\n        }\n        break;\n      }\n"
			+ "    default:\n      {\n        break;\n      }\n  }\n  consume(selector);\n  return;\n}");

		function arm(target:String, label:CBodySwitchLabel, body:CBodyControlFlowRegion):CBodyControlFlowSwitchArm
			return new CBodyControlFlowSwitchArm(target, [label], body);
		function leave(owner:String, target:String, label:CBodySwitchLabel):CBodyControlFlowSwitchArm
			return arm(target, label, new CBodyControlFlowRegion([], CFCSharedAbrupt(owner, target)));
		final moved = CCFStructured(new CBodyControlFlowRegion([
			CFNSwitch("entry", "selector", [
				arm("outer-case", CSLValue(IRCInt("1")), new CBodyControlFlowRegion([
					CFNSwitch("outer-case", "selector", [
						arm("inner-case", CSLValue(IRCInt("1")), CBodyControlFlowRegion.empty()),
						leave("outer-case", "tail", CSLDefault)
					],
						CSPNormalJoin("inner-case"))
				], CFCFallthrough)),
				leave("entry", "tail", CSLDefault)
			], CSPNormalJoin("inner-case")),
			CFNSwitch("inner-case", "selector", [
				leave("inner-case", "first-return", CSLValue(IRCInt("1"))),
				leave("inner-case", "second-return", CSLDefault)
			], CSPClosed)
		], CFCClosed), []);
		requirePlanFailure("code moved out of its case", () -> new CBodyControlFlowPlanVerifier().requireValid(fn, moved));
		var refusal = "no error";
		try {
			emit(moved);
		} catch (error:CBodyEmissionError) {
			refusal = error.message;
		}
		equal("moved code", refusal,
			"HXC9000: generated C for `synthetic.nested-case-scope` uses local `middle` outside the block that declares it; " +
			"the Haxe source of the local is test/evaluation_order/arm-scopes.hx:7:3-7:9");

		// The innermost case here reads nothing from its arms, so only the common
		// `tail` of three arms shows that the outer switch must not meet in it.
		final commonTail = syntheticFunction("synthetic.common-tail", [{id: "selector", type: i32, source: source}], "entry", [
			syntheticBlock("entry", choose("outer-case"), source),
			syntheticBlock("outer-case", IRTSwitch("selector", [
				{value: IRCInt("1"), edge: plainEdge("inner-case")},
				{value: IRCInt("2"), edge: plainEdge("second-exit")}
			],
				plainEdge("exit")),
				source),
			syntheticBlock("inner-case", IRTSwitch("selector", [{value: IRCInt("1"), edge: plainEdge("first-return")}], plainEdge("second-return")), source),
			syntheticBlock("first-return", IRTReturn(null, []), source),
			syntheticBlock("second-return", IRTReturn(null, []), source),
			syntheticBlock("second-exit", IRTJump(plainEdge("exit")), source),
			syntheticBlock("exit", IRTJump(plainEdge("tail")), source),
			syntheticBlock("tail", IRTReturn(null, []), source)
		], source);
		final commonPlan = new CBodyControlFlowPlanner().plan(commonTail);
		new CBodyControlFlowPlanVerifier().requireValid(commonTail, commonPlan);
		switch commonPlan {
			case CCFStructured(root, _):
				switch root.nodes[0] {
					case CFNSwitch("entry", _, _, CSPNormalJoin("tail")):
					case _: throw new haxe.Exception("the outer switch does not meet at the common tail of its arms");
				}
			case CCFLegacyIrreducible(_) | CCFExceptionContinuations(_):
				throw new haxe.Exception("the common-tail function selected the graph fallback");
		}
	}

	/**
		Keep value lookup precedence and emission reuse observable in printed C.

		The duplicate-ID cases are deliberate raw-IR probes, not valid native input.
		They protect the existing first-match rule; the owning native runner
		covers valid authored programs and their generated C.
	**/
	static function verifyValueTypeLookup():Void {
		final source = new HxcSourceSpan("test/evaluation_order/value-type-lookup.hx", 1, 1, 1, 2);
		final i32:HxcIRTypeRef = IRTInt(32, true);
		function equal(label:String, actual:String, expected:String):Void {
			if (actual != expected)
				throw new haxe.Exception(label + " mismatch\nactual=" + haxe.Json.stringify(actual) + "\nexpected=" + haxe.Json.stringify(expected));
		}
		function emit(emitter:CBodyEmitter, fn:HxcIRFunction):String {
			final names:Map<String, CIdentifier> = [];
			for (p in fn.parameters)
				names.set(p.id, new CIdentifier(p.id));
			final temps:Map<String, CIdentifier> = [];
			final labels:Map<String, CIdentifier> = [];
			for (b in fn.blocks) {
				labels.set(b.id, new CIdentifier(b.id));
				for (i in b.instructions)
					if (i.result != null)
						temps.set(i.result.id, new CIdentifier(i.result.id));
			}
			return new CASTPrinter().printStmt(emitter.emitBody(fn, names, [], temps, ['consume' => new CIdentifier('consume')], [], [], false, [], labels,
				null, [], new CIdentifier('abort')));
		}
		function param(id:String, type:HxcIRTypeRef):HxcIRParameter
			return {id: id, type: type, source: source};
		function value(id:String, type:HxcIRTypeRef, kind:HxcIRInstructionKind):HxcIRInstruction
			return valueInstruction('define_' + id, id, type, kind, source);
		function effect(id:String, kind:HxcIRInstructionKind):HxcIRInstruction
			return effectInstruction(id, kind, source);
		function call(id:String, valueId:String):HxcIRInstruction
			return effect(id, IRIOCall({
				dispatch: IRCDDirect('consume'),
				arguments: [valueId],
				returnType: IRTVoid,
				failure: null
			}));
		function block(id:String, parameters:Array<HxcIRParameter>, instructions:Array<HxcIRInstruction>, kind:HxcIRTerminatorKind):HxcIRBlock
			return {
				id: id,
				parameters: parameters,
				instructions: instructions,
				terminator: {kind: kind, source: source},
				source: source
			};
		function fn(id:String, parameters:Array<HxcIRParameter>, blocks:Array<HxcIRBlock>):HxcIRFunction
			return syntheticFunction(id, parameters, 'entry', blocks, source);

		final emitter = new CBodyEmitter();
		for (n in [4, 64]) {
			final instructions:Array<HxcIRInstruction> = [];
			for (i in 0...n) {
				instructions.push(value('v$i', i32, IRIOConstant(IRCInt(Std.string(i)))));
				instructions.push(call('call$i', 'v$i'));
			}
			final fn = fn('sequence$n', [param('p0', i32), param('p1', i32), param('p2', i32)], [block('entry', [], instructions, IRTReturn(null, []))]);
			final text = emit(emitter, fn);
			var expected = "{\n  (void)p0;\n  (void)p1;\n  (void)p2;\n";
			for (i in 0...n)
				expected += '  consume($i);\n';
			expected += "  return;\n}";
			equal('sequence$n', text, expected);
		}
		final parameters = fn('parameter-order', [param('p0', i32), param('p1', i32), param('p2', i32)], [
			block('entry', [], [call('first', 'p0'), call('last', 'p2'), call('repeat', 'p0')], IRTReturn(null, []))
		]);
		equal('parameters', emit(emitter, parameters), "{\n  (void)p1;\n  consume(p0);\n  consume(p2);\n  consume(p0);\n  return;\n}");
		final check = effect('check', IRIONullCheck('same', IRNCPCheckedAbort('hosted', 'debug')));
		final firstParameter = fn('parameter-before-result', [param('same', IRTString)], [
			block('entry', [], [value('same', i32, IRIOConstant(IRCInt('7'))), check], IRTReturn(null, []))
		]);
		equal('parameter-before-result', emit(emitter, firstParameter), "{\n  if (7.data == NULL)\n  {\n    abort();\n  }\n  return;\n}");
		final firstResult = fn('first-result', [], [
			block('entry', [], [
				value('same', i32, IRIOConstant(IRCInt('7'))),
				value('same', IRTString, IRIOConstant(IRCInt('8'))),
				check
			], IRTReturn(null, []))
		]);
		equal('first-result', emit(emitter, firstResult), "{\n  if (8 == NULL)\n  {\n    abort();\n  }\n  return;\n}");
		final blockParameter = fn('block-parameter', [], [
			block('entry', [param('same', IRTString)], [value('same', i32, IRIOConstant(IRCInt('7'))), check], IRTReturn(null, []))
		]);
		var blockError = '';
		try {
			emit(emitter, blockParameter);
		} catch (e:CBodyEmissionError) {
			blockError = e.detail;
		}
		equal('block-parameter-rejected-before-lookup', blockError, 'control-flow planning for `block-parameter` does not admit block parameters at `entry`');
		// A missing type is observed before the existing missing-expression diagnostic.
		final missing = fn('missing', [], [
			block('entry', [], [effect('check', IRIONullCheck('absent', IRNCPCheckedAbort('hosted', 'debug')))], IRTReturn(null, []))
		]);
		var error = '';
		try {
			emit(emitter, missing);
		} catch (e:CBodyEmissionError) {
			error = e.detail;
		}
		equal('missing', error, 'C lowering in `missing` cannot resolve HxcIR value `absent`');
		// Reuse one emitter and one mutable raw function; production validated graphs stay read-only.
		final mutable = fn('reused', [param('same', IRTPointer(i32, true))], [
			block('entry', [], [effect('check', IRIONullCheck('same', IRNCPCheckedAbort('hosted', 'debug')))], IRTReturn(null, []))
		]);
		equal('pointer', emit(emitter, mutable), "{\n  if (same == NULL)\n  {\n    abort();\n  }\n  return;\n}");
		final unused = fn('reused', [param('same', IRTString)], [block('entry', [], [], IRTReturn(null, []))]);
		equal('zero-query', emit(emitter, unused), "{\n  (void)same;\n  return;\n}");
		mutable.parameters[0] = param('same', IRTString);
		equal('string', emit(emitter, mutable), "{\n  if (same.data == NULL)\n  {\n    abort();\n  }\n  return;\n}");
	}

	/**
		Protect span-length discovery through exact C from the existing emission seam.

		Raw duplicate and missing locals check precedence and diagnostic order only;
		they are not valid native programs. No helper counter or private access is
		added: these checks observe semantics, not the cost of building the index.
	**/
	static function verifySpanLengthLookup():Void {
		final source = new HxcSourceSpan("test/evaluation_order/span-length-lookup.hx", 1, 1, 1, 2);
		final i32:HxcIRTypeRef = IRTInt(32, true);
		final emitter = new CBodyEmitter();
		function equal(label:String, actual:String, expected:String):Void {
			if (actual != expected)
				throw new haxe.Exception(label + " mismatch\nactual=" + haxe.Json.stringify(actual) + "\nexpected=" + haxe.Json.stringify(expected));
		}
		function emit(fn:HxcIRFunction):String {
			final parameters:Map<String, CIdentifier> = [];
			final locals:Map<String, CIdentifier> = [];
			final lengths:Map<String, CIdentifier> = [];
			for (parameter in fn.parameters) {
				parameters.set(parameter.id, new CIdentifier(parameter.id));
				lengths.set(parameter.id, new CIdentifier(parameter.id + "_length"));
			}
			for (local in fn.locals) {
				locals.set(local.id, new CIdentifier(local.id));
				lengths.set(local.id, new CIdentifier(local.id + "_length"));
			}
			return new CASTPrinter().printStmt(emitter.emitBody(fn, parameters, locals, [], [], [], [], false, [], ["entry" => new CIdentifier("entry")],
				null, lengths, new CIdentifier("abort")));
		}
		function fn(id:String, parameters:Array<HxcIRParameter>, locals:Array<HxcIRLocal>, instructions:Array<HxcIRInstruction>):HxcIRFunction
			return syntheticValueFunction(id, IRTVoid, parameters, locals, [syntheticBlock("entry", IRTReturn(null, []), source, instructions)], source);
		function load(id:String, localId:String, type:HxcIRTypeRef):HxcIRInstruction
			return valueInstruction(id, id + "_value", type, IRIOLoad(IRPLocal(localId)), source);
		function error(fn:HxcIRFunction):String {
			try {
				emit(fn);
			} catch (failure:CBodyEmissionError) {
				return failure.detail;
			}
			return "no error";
		}

		// Each finite family uses every scalar local once, then repeats the first.
		// Scalars still pass through span discovery; unused loads need no C temporary.
		for (count in [4, 8, 32]) {
			final locals:Array<HxcIRLocal> = [];
			final instructions:Array<HxcIRInstruction> = [];
			var expected = "{\n";
			for (i in 0...count) {
				locals.push(syntheticLocal('local$i', i32, source));
				instructions.push(load('load$i', 'local$i', i32));
				expected += '  (void)local$i;\n';
			}
			instructions.push(load("repeat", "local0", i32));
			equal('scalar$count', emit(fn('scalar$count', [], locals, instructions)), expected + "  (void)local0;\n  return;\n}");
		}
		for (mutable in [false, true]) {
			final span:HxcIRTypeRef = IRTSpan(i32, mutable);
			final local:HxcIRLocal = {
				id: "view",
				type: span,
				storage: IRLSAutomatic,
				initialState: IRISUninitialized,
				source: source
			};
			final parameters:Array<HxcIRParameter> = [{id: "input", type: span, source: source}];
			final initialize = effectInstruction("initialize", IRIOInitialize(IRPLocal("view"), "input", IRISUninitialized, IRISInitialized), source);
			final prefix = "{\n  " + (mutable ? "" : "const ") + "int32_t *view = input;\n  size_t view_length = input_length;\n";
			equal("unused-span", emit(fn("unused-span", parameters, [local], [initialize])), prefix + "  (void)view;\n  (void)view_length;\n  return;\n}");
			final loads = [initialize, load("first", "view", span), load("again", "view", span)];
			final used = prefix + "  (void)view;\n  (void)view_length;\n  (void)view;\n  (void)view_length;\n  return;\n}";
			equal("repeated-span", emit(fn("repeated-span", parameters, [local], loads)), used);
			// A later scalar duplicate must not hide the first span's used length.
			equal("first-span-wins", emit(fn("first-span-wins", parameters, [local, syntheticLocal("view", i32, source)], loads)), used);
			equal("first-scalar-wins", error(fn("first-scalar-wins", parameters, [syntheticLocal("view", i32, source), local], loads)),
				"function `first-scalar-wins` requested a length for non-collection local `view`");
			final zero = valueInstruction("zero", "zero_value", i32, IRIOConstant(IRCInt("0")), source);
			final indexed = valueInstruction("indexed", "indexed_value", i32, IRIOLoad(IRPIndex(IRPLocal("view"), "zero_value")), source);
			equal("nested-index-does-not-use-length", emit(fn("nested", parameters, [local], [initialize, zero, indexed])),
				prefix + "  (void)view_length;\n  (void)view[(size_t)0];\n  return;\n}");
			final proven = effectInstruction("proven", IRIOBoundsCheck(IRPLocal("view"), "zero_value", IRBPStaticProof(4, 0)), source);
			equal("static-bounds-do-not-use-length", emit(fn("proven", parameters, [local], [initialize, zero, proven])),
				prefix + "  (void)view_length;\n  return;\n}");
			final bounds = effectInstruction("bounds", IRIOBoundsCheck(IRPLocal("view"), "zero_value", IRBPCheckedAbort("portable", "debug")), source);
			equal("checked-bounds-use-length", emit(fn("bounds", parameters, [local], [initialize, zero, bounds])),
				prefix + "  if (0 < 0 || (size_t)0 >= view_length)\n  {\n    abort();\n  }\n  return;\n}");
		}
		final present = syntheticLocal("present", i32, source);
		for (boundsFirst in [false, true]) {
			final first = boundsFirst ? effectInstruction("missing-check",
				IRIOBoundsCheck(IRPLocal("missing_first"), "absent_index", IRBPCheckedAbort("portable", "debug")),
				source) : load("missing-load", "missing_first", i32);
			equal("first-missing-query",
				error(fn("missing", [], [present], [load("present-load", "present", i32), first, load("later", "missing_later", i32)])),
				"function `missing` cannot resolve HxcIR local `missing_first`");
		}
		// Reuse the emitter after failed queries. Unqueried duplicates remain inert.
		equal("no-query", emit(fn("no-query", [], [present, syntheticLocal("present", IRTSpan(i32, false), source)], [])), "{\n  return;\n}");
	}

	static function syntheticFunction(id:String, parameters:Array<HxcIRParameter>, entryBlockId:String, blocks:Array<HxcIRBlock>,
			source:HxcSourceSpan):HxcIRFunction
		return {
			id: id,
			displayName: id,
			parameters: parameters,
			borrowedClassParameterIds: [],
			borrowedClassLocalIds: [],
			managedRoots: [],
			locals: [],
			returnType: IRTVoid,
			failureConvention: IRFCInfallible,
			entryBlockId: entryBlockId,
			blocks: blocks,
			cleanupRegions: [],
			source: source
		};

	static function syntheticValueFunction(id:String, returnType:HxcIRTypeRef, parameters:Array<HxcIRParameter>, locals:Array<HxcIRLocal>,
			blocks:Array<HxcIRBlock>, source:HxcSourceSpan, ?cleanupRegions:Array<HxcIRCleanupRegion>):HxcIRFunction
		return {
			id: id,
			displayName: id,
			parameters: parameters,
			borrowedClassParameterIds: [],
			borrowedClassLocalIds: [],
			managedRoots: [],
			locals: locals,
			returnType: returnType,
			failureConvention: IRFCInfallible,
			entryBlockId: "entry",
			blocks: blocks,
			cleanupRegions: cleanupRegions == null ? [] : cleanupRegions,
			source: source
		};

	static function syntheticLocal(id:String, type:HxcIRTypeRef, source:HxcSourceSpan):HxcIRLocal
		return {
			id: id,
			type: type,
			storage: IRLSAutomatic,
			initialState: IRISInitialized,
			source: source
		};

	static function valueInstruction(id:String, valueId:String, type:HxcIRTypeRef, kind:HxcIRInstructionKind, source:HxcSourceSpan):HxcIRInstruction
		return {
			id: id,
			result: {id: valueId, type: type},
			kind: kind,
			source: source
		};

	static function effectInstruction(id:String, kind:HxcIRInstructionKind, source:HxcSourceSpan):HxcIRInstruction
		return {
			id: id,
			result: null,
			kind: kind,
			source: source
		};

	static function syntheticBlock(id:String, kind:HxcIRTerminatorKind, source:HxcSourceSpan, ?instructions:Array<HxcIRInstruction>):HxcIRBlock
		return {
			id: id,
			parameters: [],
			instructions: instructions == null ? [] : instructions,
			terminator: {kind: kind, source: source},
			source: source
		};

	static function plainEdge(targetBlockId:String):HxcIRBlockEdge
		return {
			targetBlockId: targetBlockId,
			arguments: [],
			cleanup: []
		};

	static function requirePlanFailure(label:String, action:Void->Void):Void {
		var rejected = false;
		try {
			action();
		} catch (_:CBodyEmissionError) {
			rejected = true;
		}
		if (!rejected)
			throw new haxe.Exception('control-flow planner accepted malformed `$label` input');
	}

	static function compareStrings(left:String, right:String):Int
		return left < right ? -1 : (left > right ? 1 : 0);

	static function fatal<T>(message:String, position:haxe.macro.Expr.Position):T {
		Context.fatalError(message, position);
		throw new haxe.Exception("Context.fatalError returned after an evaluation-order fixture diagnostic");
	}
	#else
	public static function install():Void {}
	#end
}
