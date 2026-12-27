package reflaxe.c.ir;

import haxe.io.Bytes;
import reflaxe.c.ir.HxcIR;
import reflaxe.c.ir.HxcIRControlFlowAnalysis.HxcIRControlFlowFacts;
import reflaxe.c.ir.HxcIRFixedArrayPolicy.HxcIRFixedArrayStorageDecision;

private typedef HxcIRInstructionSite = {
	final instruction:HxcIRInstruction;
	final block:HxcIRBlock;
}

/**
	Expected paths for one rooted value during one function validation.

	Membership answers admission queries; the ordered keys retain duplicates so
	malformed layouts still produce every missing-path diagnostic.
**/
private typedef HxcIRExpectedManagedRootPaths = {
	final ordered:Array<String>;
	final membership:Map<String, Bool>;
}

/** Deterministic work counts for validation paths whose growth must stay bounded. */
typedef HxcIRValidationWorkReport = {
	/** Functions whose call-scoped C-string uses required one complete scan. */
	final callScopedFunctions:Int;

	/** Call-scoped immutable or mutable C-string values checked by those scans. */
	final callScopedValues:Int;

	/** Instructions visited while indexing all call-scoped uses once per function. */
	final callScopedInstructionVisits:Int;

	/** Terminators visited while indexing all call-scoped uses once per function. */
	final callScopedTerminatorVisits:Int;
}

/** Mutable evidence accumulated for one call-scoped value during one function scan. */
private typedef HxcIRCallScopedCStringEvidence = {
	final label:String;
	final valuePath:String;
	final origin:HxcIRInstructionSite;
	final preparedOrigin:Null<Bool>;
	var nativeUses:Int;
	var disposeUses:Int;
	var nativeInstructionIndex:Int;
	var disposeInstructionIndex:Int;
}

/** One path state used to prove an empty direct local before each reachable read. */
private typedef HxcIRCarrierFlowState = {
	final blockId:String;
	final assigned:Bool;
	final instructionIndex:Int;
}

private enum HxcIRManagedCarrierPhase {
	IRMCEmpty;
	IRMCOwned;
	IRMCMoved;
}

/** One path state used to prove exactly one managed owner crosses a join. */
private typedef HxcIRManagedCarrierFlowState = {
	final blockId:String;
	final phase:HxcIRManagedCarrierPhase;
	final instructionIndex:Int;
}

/** Safety checks that are guaranteed to run before another basic block. */
private typedef HxcIRDominanceProofs = {
	final controlFlow:HxcIRControlFlowFacts;
	final proofsByBlock:Map<String, Map<String, Bool>>;
	final nullProofsByBlock:Map<String, Map<String, Bool>>;
	final ownedChildren:HxcIROwnedChildFlow;
	final savedPredicates:HxcIRSavedPredicateFlow;

	/** Reloads of an unchanged local proven non-null by an earlier check in the same block. */
	final checkedLocals:HxcIRCheckedLocalProofs;
}

/** Whether one dispatch layout is embedded in a class or carried by an interface value. */
private enum HxcIRDispatchLayoutKind {
	IRDLVirtual(root:HxcIRTypeInstance);
	IRDLInterface(interfaceType:HxcIRTypeInstance);
}

/**
	Owns one HxcIR program after every semantic invariant has passed validation.

	Builders may mutate the raw program while they assemble roots and simplify
	checks. Validation is the freeze boundary: downstream code receives this
	nominal owner instead of the raw typedef and must treat every returned array
	as a borrowed read-only view. The wrapper does not copy the complete graph;
	the lowering pipeline relinquishes mutation when this value is created.

	The private constructor is module-owned so `HxcIRValidator` is the only
	production path that can create the proof. Malformed fixtures can still build
	raw `HxcIRProgram` values and pass them to `validate`.
**/
class ValidatedHxcIRProgram {
	final value:HxcIRProgram;
	final functionsById:Map<String, HxcIRFunction>;

	@:allow(reflaxe.c.ir.HxcIRValidator)
	private function new(value:HxcIRProgram) {
		this.value = value;
		this.functionsById = [];
		for (module in value.modules)
			for (fn in module.functions)
				functionsById.set(fn.id, fn);
	}

	/** The validated schema version. */
	public var schemaVersion(get, never):Int;

	inline function get_schemaVersion():Int
		return value.schemaVersion;

	/** The validated closed-world Dynamic plan; callers must not mutate it. */
	public var dynamicPlan(get, never):HxcIRDynamicPlan;

	inline function get_dynamicPlan():HxcIRDynamicPlan
		return value.dynamicPlan;

	/** The validated dispatch plan; callers must not mutate it. */
	public var dispatch(get, never):HxcIRDispatchPlan;

	inline function get_dispatch():HxcIRDispatchPlan
		return value.dispatch;

	/** Source-ordered validated modules; callers must not mutate this array. */
	public var modules(get, never):Array<HxcIRModule>;

	inline function get_modules():Array<HxcIRModule>
		return value.modules;

	/**
		Require one raw function to belong to this validated program by identity.

		Downstream emitters can retain compact raw function records, but they must
		present this program proof before those records reach C construction. A
		matching ID from another graph is not sufficient.
	**/
	public function requireOwnedFunction(fn:HxcIRFunction):Void {
		final candidate = functionsById.get(fn.id);
		if (candidate == null)
			throw("validated HxcIR program does not contain function `" + fn.id + "`");
		if (candidate != fn)
			throw("validated HxcIR function `" + fn.id + "` does not belong to this program");
	}
}

/** Validates the semantic invariants required before any HxcIR reaches C AST lowering. */
class HxcIRValidator {
	/**
		Tell whether a throw in a called function can pass through these instructions.

		Lowering uses the same rule, so it asks for the runtime strategy exactly when
		this validator accepts it.
	**/
	public static function canPassThrow(instructions:Array<HxcIRInstruction>):Bool
		return Lambda.exists(instructions, instruction -> instruction.kind.match(IRIOCall(_) | IRIODynamic(_)));

	public static inline final SCHEMA_VERSION = 28;

	/**
		Every SSA value one instruction consumes, including call receivers and
		failure arguments. Delegates to the canonical enumerator in
		`HxcIRUseDef`, so validation and optimizers see the same operand set.
	**/
	public static function instructionValueUses(kind:HxcIRInstructionKind):Array<String>
		return HxcIRUseDef.instructionValueUses(kind);

	/**
		Recognize the one primitive comparison that can preserve a borrowed local.

		Signed Int less-than reads two scalar values and produces a Bool without a
		helper, mutation or failure edge. Check the exact operation and types before
		optimization, then check them again during ordinary validation. The node
		stays in the program, so identity, dominance and source diagnostics remain
		independently validated. Other binary operations grant no proof here.
	**/
	public static function isStaticI32Less(instruction:HxcIRInstruction, available:Map<String, HxcIRTypeRef>):Bool {
		final result = instruction.result;
		if (result == null)
			return false;
		if (result.type != IRTBool
			|| !isStableId(result.id)
			|| !isStableId(instruction.id)
			|| !HxcSourceSpan.isNormalizedFile(instruction.source.file)
			|| !hasOneBasedCoordinates(instruction.source)
			|| !hasOrderedCoordinates(instruction.source))
			return false;
		return switch instruction.kind {
			case IRIOBinary("haxe.i32.less", left, right, IRIStatic): isStableId(left) && isStableId(right) && switch [available.get(left), available.get(right)] {
					case [IRTInt(32, true), IRTInt(32, true)]: true;
					case _: false;
				};
			case _: false;
		};
	}

	var latestWork:HxcIRValidationWorkReport;

	public function new() {
		latestWork = emptyWorkReport();
	}

	public function validate(program:HxcIRProgram, profile:String):Array<HxcIRDiagnostic> {
		final state = new HxcIRValidationState(program, profile);
		final diagnostics = state.validate();
		latestWork = state.workReport();
		return diagnostics;
	}

	/** Return scalar evidence from the most recent complete validation request. */
	public function workReport():HxcIRValidationWorkReport
		return {
			callScopedFunctions: latestWork.callScopedFunctions,
			callScopedValues: latestWork.callScopedValues,
			callScopedInstructionVisits: latestWork.callScopedInstructionVisits,
			callScopedTerminatorVisits: latestWork.callScopedTerminatorVisits
		};

	/** Validate and freeze one complete program for downstream analysis and emission. */
	public function requireValid(program:HxcIRProgram, profile:String):ValidatedHxcIRProgram {
		final diagnostics = validate(program, profile);
		if (diagnostics.length > 0) {
			throw new HxcIRValidationError(diagnostics);
		}
		return new ValidatedHxcIRProgram(program);
	}

	/** Same identifier grammar used by validation and pre-validation check removal. */
	public static function isStableId(value:String):Bool
		return value != "" && StringTools.trim(value) == value && !hasControlCharacters(value);

	/** Preserve one-based source diagnostics when a check could be discarded. */
	public static function hasOneBasedCoordinates(span:HxcSourceSpan):Bool
		return span.startLine >= 1 && span.startColumn >= 1 && span.endLine >= 1 && span.endColumn >= 1;

	/** Preserve source-range ordering diagnostics before optimization. */
	public static function hasOrderedCoordinates(span:HxcSourceSpan):Bool
		return span.endLine > span.startLine || span.endLine == span.startLine && span.endColumn >= span.startColumn;

	/**
		A literal can bypass the zero check when its binary64 value stays nonzero.
		A 32-bit integer converts exactly. For floating literals, leave subnormal
		values with the helper because target arithmetic can flush them to zero.
		The constant validator separately checks spelling, type and integer range.
	**/
	public static function isNonzeroDivisionLiteral(instruction:HxcIRInstruction):Bool {
		if (instruction.result == null)
			return false;
		return switch [instruction.result.type, instruction.kind] {
			case [IRTInt(32, _), IRIOConstant(IRCInt(text))]: text != "0" && text != "-0";
			case [IRTFloat(64), IRIOConstant(IRCFloat(text))]: final value = Std.parseFloat(text); Math.isFinite(value) && Math.abs(value) >= 2.2250738585072014e-308;
			case _: false;
		}
	}

	/** Check only metadata that would disappear with a removed null-check node. */
	public static function canDiscardNullCheckEnvelope(instruction:HxcIRInstruction, uniqueId:Bool):Bool
		return instruction.result == null
			&& uniqueId
			&& isStableId(instruction.id)
			&& HxcSourceSpan.isNormalizedFile(instruction.source.file)
			&& hasOneBasedCoordinates(instruction.source)
			&& hasOrderedCoordinates(instruction.source);

	/**
		Whether `value` contains a C0 control character (U+0000 to U+001F) or
		DEL (U+007F).

		Validation asks this about every stable identifier, about 414,000 times
		in a cold Caxecraft build (haxe_c-wlap.4). When the compiler runs in
		Eval, one native match on a regular expression built once costs about
		0.35 microseconds, while a character loop costs about 0.07 microseconds
		per character. Both forms agree on every Unicode scalar value. The
		static regular expression exists only in Eval: in the build that the
		all-sources gate compiles through haxe.c, a static `EReg` would move the
		gate's pinned boundary, so that build keeps the loop
		(docs/test-performance.md, Eval cost rule 5).
	**/
	public static function hasControlCharacters(value:String):Bool {
		#if (macro || eval)
		return CONTROL_CHARACTER.match(value);
		#else
		for (index in 0...value.length) {
			final code = StringTools.fastCodeAt(value, index);
			if (code < 0x20 || code == 0x7F)
				return true;
		}
		return false;
		#end
	}

	#if (macro || eval)
	/** C0 controls (U+0000 to U+001F) and DEL (U+007F); `match` keeps no state later calls read. */
	static final CONTROL_CHARACTER = ~/[\x00-\x1F\x7F]/;
	#end

	static function emptyWorkReport():HxcIRValidationWorkReport
		return {
			callScopedFunctions: 0,
			callScopedValues: 0,
			callScopedInstructionVisits: 0,
			callScopedTerminatorVisits: 0
		};
}

private class HxcIRValidationState {
	final program:HxcIRProgram;
	final profile:String;
	final diagnostics:Array<HxcIRDiagnostic> = [];
	final typeDeclarations:Map<String, HxcIRTypeDeclaration> = [];
	final typeInstances:Map<String, HxcIRTypeInstance> = [];
	final globals:Map<String, HxcIRGlobal> = [];
	final functions:Map<String, HxcIRFunction> = [];
	final virtualLayouts:Map<String, HxcIRVirtualTableLayout> = [];
	final virtualSlots:Map<String, HxcIRVirtualSlot> = [];
	final virtualTables:Map<String, HxcIRVirtualTable> = [];
	final dynamicTypes:Map<String, HxcIRDynamicType> = [];
	final dynamicMembers:Map<String, HxcIRDynamicMember> = [];
	final dynamicCallShapes:Map<String, HxcIRDynamicCallShape> = [];
	final dynamicOperations:Map<String, HxcIRDynamicOperation> = [];
	final managedRootPaths:HxcIRManagedRootPaths;
	final collectionEffects:HxcIRCollectionEffects;

	/**
		Count each local's declarations once when its function first needs them.

		Most functions contain no managed carriers. Keeping this map lazy avoids
		an extra instruction scan for those functions; each new function resets it.
	**/
	var managedCarrierDeclarationCounts:Null<Map<String, Int>> = null;

	var callScopedFunctions:Int = 0;
	var callScopedValues:Int = 0;
	var callScopedInstructionVisits:Int = 0;
	var callScopedTerminatorVisits:Int = 0;

	public function new(program:HxcIRProgram, profile:String) {
		this.program = program;
		this.profile = profile;
		this.managedRootPaths = new HxcIRManagedRootPaths(program);
		this.collectionEffects = new HxcIRCollectionEffects(this.managedRootPaths);
	}

	public function validate():Array<HxcIRDiagnostic> {
		if (program.schemaVersion != HxcIRValidator.SCHEMA_VERSION) {
			add("program", ("schema version " + program.schemaVersion + " is unsupported; expected " + HxcIRValidator.SCHEMA_VERSION), programSource());
		}
		indexProgram();
		validateDynamicPlan();
		validateProgramContents();
		validateDispatchPlan();
		validateRetainedInterfaceGraphs();
		validateFiniteDirectLayouts();
		diagnostics.sort(compareDiagnostics);
		return diagnostics;
	}

	/** Publish immutable work evidence after validation has completed. */
	public function workReport():HxcIRValidationWorkReport
		return {
			callScopedFunctions: callScopedFunctions,
			callScopedValues: callScopedValues,
			callScopedInstructionVisits: callScopedInstructionVisits,
			callScopedTerminatorVisits: callScopedTerminatorVisits
		};

	function programSource():HxcSourceSpan {
		if (program.modules.length > 0) {
			return program.modules[0].source;
		}
		return new HxcSourceSpan("hxcir/program", 1, 1, 1, 1);
	}

	function indexProgram():Void {
		final moduleIds:Map<String, Bool> = [];
		for (module in sorted(program.modules, item -> item.id)) {
			final path = ("module:" + module.id);
			validateStableId(module.id, ("" + path + ".id"), module.source);
			validateSpan(module.source, ("" + path + ".source"));
			if (moduleIds.exists(module.id)) {
				add(path, ("duplicate module ID `" + module.id + "`"), module.source);
			} else {
				moduleIds.set(module.id, true);
			}

			for (declaration in sorted(module.types, item -> item.id)) {
				indexUnique(typeDeclarations, declaration.id, declaration, ("" + path + ".type:" + declaration.id), declaration.source, "type declaration");
			}
			for (instance in sorted(module.typeInstances, item -> item.id)) {
				indexUnique(typeInstances, instance.id, instance, ("" + path + ".instance:" + instance.id), instance.source, "type instance");
			}
			for (global in sorted(module.globals, item -> item.id)) {
				indexUnique(globals, global.id, global, ("" + path + ".global:" + global.id), global.source, "global");
			}
			for (fn in sorted(module.functions, item -> item.id)) {
				indexUnique(functions, fn.id, fn, ("" + path + ".function:" + fn.id), fn.source, "function");
			}
		}
		for (layout in sorted(program.dispatch.layouts, item -> item.id)) {
			indexUnique(virtualLayouts, layout.id, layout, ("dispatch.layout:" + layout.id), layout.source, "virtual-table layout");
		}
		for (slot in sorted(program.dispatch.slots, item -> item.id)) {
			indexUnique(virtualSlots, slot.id, slot, ("dispatch.slot:" + slot.id), slot.source, "virtual slot");
		}
		for (table in sorted(program.dispatch.tables, item -> item.id)) {
			indexUnique(virtualTables, table.id, table, ("dispatch.table:" + table.id), table.source, "virtual table");
		}
		for (type in sorted(program.dynamicPlan.types, item -> item.id))
			indexUnique(dynamicTypes, type.id, type, ("dynamic.type:" + type.id), type.source, "Dynamic type");
		for (member in sorted(program.dynamicPlan.members, item -> item.id))
			indexUnique(dynamicMembers, member.id, member, ("dynamic.member:" + member.id), member.source, "Dynamic member");
		for (shape in sorted(program.dynamicPlan.callShapes, item -> item.id))
			indexUnique(dynamicCallShapes, shape.id, shape, ("dynamic.callShape:" + shape.id), shape.source, "Dynamic call shape");
		for (operation in sorted(program.dynamicPlan.operations, item -> item.id))
			indexUnique(dynamicOperations, operation.id, operation, ("dynamic.operation:" + operation.id), operation.source, "Dynamic operation");
	}

	function indexUnique<T>(index:Map<String, T>, id:String, value:T, path:String, source:HxcSourceSpan, label:String):Void {
		validateStableId(id, '$path.id', source);
		if (index.exists(id)) {
			add(path, 'duplicate $label ID `$id`', source);
		} else {
			index.set(id, value);
		}
	}

	/** Prove that the closed Dynamic adapter plan is finite, exact, and ordered. */
	function validateDynamicPlan():Void {
		final source = programSource();
		validateOrderedIds(program.dynamicPlan.types.map(value -> value.id), "dynamic.types", source);
		validateOrderedIds(program.dynamicPlan.members.map(value -> value.id), "dynamic.members", source);
		validateOrderedIds(program.dynamicPlan.callShapes.map(value -> value.id), "dynamic.callShapes", source);
		validateOrderedIds(program.dynamicPlan.operations.map(value -> value.id), "dynamic.operations", source);

		final numericTypeIds:Map<Int, String> = [];
		for (type in program.dynamicPlan.types) {
			final path = ("dynamic.type:" + type.id);
			validateSpan(type.source, '$path.source');
			if (type.typeId < 0)
				add(path, "Dynamic numeric type ID must be non-negative", type.source);
			final prior = numericTypeIds.get(type.typeId);
			if (prior != null)
				add(path, ("Dynamic numeric type ID " + type.typeId + " is shared with `" + prior + "`"), type.source);
			else
				numericTypeIds.set(type.typeId, type.id);
			if (type.sourceType != null) {
				validateTypeRef(type.sourceType, '$path.sourceType', type.source, false);
				switch type.sourceType {
					case IRTDynamic | IRTVoid:
						add(path, "a Dynamic adapter must name one exact non-Dynamic source type", type.source);
					case _:
				}
			}
			validateDynamicTypeShape(type, path);
		}

		final memberTokens:Map<String, String> = [];
		for (member in program.dynamicPlan.members) {
			final path = ("dynamic.member:" + member.id);
			validateSpan(member.source, '$path.source');
			validateText(member.sourceName, '$path.sourceName', member.source);
			final owner = requireDynamicType(member.ownerTypeId, '$path.ownerTypeId', member.source);
			if (owner != null && owner.category != IRDCObject)
				add(path, "Dynamic members require an object adapter owner", member.source);
			if (member.token < 0)
				add(path, "Dynamic member token must be non-negative", member.source);
			final tokenKey = member.ownerTypeId + ":" + member.token;
			final prior = memberTokens.get(tokenKey);
			if (prior != null)
				add(path, ("Dynamic member token " + member.token + " is shared with `" + prior + "` on owner `" + member.ownerTypeId + "`"), member.source);
			else
				memberTokens.set(tokenKey, member.id);
			switch member.kind {
				case IRDMField(valueTypeId, _):
					requireDynamicType(valueTypeId, '$path.valueTypeId', member.source);
				case IRDMMethod(callShapeIds):
					validateOrderedIds(callShapeIds, '$path.callShapeIds', member.source);
					for (shapeId in callShapeIds)
						requireDynamicCallShape(shapeId, '$path.callShapeId:$shapeId', member.source);
			}
		}

		for (shape in program.dynamicPlan.callShapes) {
			final path = ("dynamic.callShape:" + shape.id);
			validateSpan(shape.source, '$path.source');
			for (index => typeId in shape.parameterTypeIds)
				requireDynamicType(typeId, '$path.parameterTypeId:$index', shape.source);
			if (shape.resultTypeId != null)
				requireDynamicType(shape.resultTypeId, '$path.resultTypeId', shape.source);
		}

		for (operation in program.dynamicPlan.operations)
			validateDynamicOperation(operation);
	}

	function validateDynamicTypeShape(type:HxcIRDynamicType, path:String):Void {
		final sourceType = type.sourceType;
		final valid = switch type.category {
			case IRDCNull: sourceType == null && type.storage == IRDSInlineNull;
			case IRDCBool: sourceType == IRTBool && type.storage == IRDSInlineBool;
			case IRDCInt: type.storage == IRDSInlineInt32 && switch sourceType {
					case IRTInt(32, true): true;
					case _: false;
				};
			case IRDCFloat: type.storage == IRDSInlineFloat64 && switch sourceType {
					case IRTFloat(64): true;
					case _: false;
				};
			case IRDCString: (sourceType == IRTString || sourceType == IRTManagedString) && type.storage == IRDSManagedWrapper;
			case IRDCArray: sourceType != null && isManagedArrayReference(sourceType) && type.storage == IRDSManagedWrapper;
			case IRDCObject: sourceType != null && (type.storage == IRDSManagedReference
					&& isCollectorManagedClassReference(sourceType)
					|| type.storage == IRDSManagedWrapper
					&& switch sourceType {
						case IRTInstance(instanceId): isDirectAggregateInstance(instanceId);
						case _: false;
					});
			case IRDCEnum: sourceType != null && isPayloadFreeDirectEnum(sourceType) && type.storage == IRDSManagedWrapper;
			case IRDCFunction: type.storage == IRDSManagedWrapper && switch sourceType {
					case IRTFunction(_, _): true;
					case _: false;
				};
			case IRDCTypeValue: sourceType == null && type.storage == IRDSStaticToken;
		};
		if (!valid)
			add(path, "Dynamic category, source type, and storage strategy are incompatible", type.source);
	}

	function validateDynamicOperation(operation:HxcIRDynamicOperation):Void {
		final path = ("dynamic.operation:" + operation.id);
		validateSpan(operation.source, '$path.source');
		switch operation.kind {
			case IRDOKBox(typeId):
				requireDynamicType(typeId, '$path.typeId', operation.source);
			case IRDOKUnbox(typeId):
				final adapter = requireDynamicType(typeId, '$path.typeId', operation.source);
				if (adapter != null && adapter.sourceType == null)
					add(path, "the canonical Dynamic null adapter cannot be an unbox target", operation.source);
			case IRDOKGet(memberId):
				final member = requireDynamicMember(memberId, '$path.memberId', operation.source);
				if (member != null)
					switch member.kind {
						case IRDMField(_, _):
						case IRDMMethod(_): add(path, "bound Dynamic method extraction is not supported", operation.source);
					}
			case IRDOKSet(memberId):
				final member = requireDynamicMember(memberId, '$path.memberId', operation.source);
				if (member != null)
					switch member.kind {
						case IRDMField(_, true):
						case IRDMField(_, false): add(path, "Dynamic assignment requires a mutable field", operation.source);
						case IRDMMethod(_): add(path, "Dynamic assignment cannot target a method", operation.source);
					}
			case IRDOKCall(callableTypeId, callShapeId):
				final callable = requireDynamicType(callableTypeId, '$path.callableTypeId', operation.source);
				final shape = requireDynamicCallShape(callShapeId, '$path.callShapeId', operation.source);
				if (callable != null && callable.category != IRDCFunction)
					add(path, "Dynamic call requires a function adapter", operation.source);
				if (callable != null && shape != null)
					validateDynamicFunctionShape(callable, shape, path, operation.source);
			case IRDOKInvoke(memberId, callShapeId):
				final member = requireDynamicMember(memberId, '$path.memberId', operation.source);
				final shape = requireDynamicCallShape(callShapeId, '$path.callShapeId', operation.source);
				if (member != null)
					switch member.kind {
						case IRDMMethod(callShapeIds):
							if (shape != null && callShapeIds.indexOf(shape.id) == -1) add(path,
								("Dynamic method `" + member.id + "` does not admit call shape `" + shape.id + "`"), operation.source);
						case IRDMField(_, _): add(path, "Dynamic member invocation requires a method", operation.source);
					}
			case IRDOKEqual(leftTypeId, rightTypeId):
				requireDynamicType(leftTypeId, '$path.leftTypeId', operation.source);
				requireDynamicType(rightTypeId, '$path.rightTypeId', operation.source);
		}
	}

	function validateDynamicFunctionShape(callable:HxcIRDynamicType, shape:HxcIRDynamicCallShape, path:String, source:HxcSourceSpan):Void {
		switch callable.sourceType {
			case IRTFunction(parameters, result):
				if (parameters.length != shape.parameterTypeIds.length) {
					add(path, "Dynamic call shape parameter count does not match its function adapter", source);
				} else {
					for (index in 0...parameters.length) {
						final adapter = dynamicTypes.get(shape.parameterTypeIds[index]);
						if (adapter != null && (adapter.sourceType == null || typeKey(adapter.sourceType) != typeKey(parameters[index])))
							add(path, 'Dynamic call shape parameter $index does not match its function adapter', source);
					}
				}
				if (result == IRTVoid) {
					if (shape.resultTypeId != null)
						add(path, "a Void Dynamic call shape must not declare a result adapter", source);
				} else if (shape.resultTypeId == null) {
					add(path, "a value-returning Dynamic call shape requires a result adapter", source);
				} else {
					final adapter = dynamicTypes.get(shape.resultTypeId);
					if (adapter != null && (adapter.sourceType == null || typeKey(adapter.sourceType) != typeKey(result)))
						add(path, "Dynamic call shape result does not match its function adapter", source);
				}
			case _:
		}
	}

	function requireDynamicType(id:String, path:String, source:HxcSourceSpan):Null<HxcIRDynamicType> {
		validateStableId(id, path, source);
		final type = dynamicTypes.get(id);
		if (type == null)
			add(path, 'unknown Dynamic type adapter `$id`', source);
		return type;
	}

	function requireDynamicMember(id:String, path:String, source:HxcSourceSpan):Null<HxcIRDynamicMember> {
		validateStableId(id, path, source);
		final member = dynamicMembers.get(id);
		if (member == null)
			add(path, 'unknown Dynamic member `$id`', source);
		return member;
	}

	function requireDynamicCallShape(id:String, path:String, source:HxcSourceSpan):Null<HxcIRDynamicCallShape> {
		validateStableId(id, path, source);
		final shape = dynamicCallShapes.get(id);
		if (shape == null)
			add(path, 'unknown Dynamic call shape `$id`', source);
		return shape;
	}

	function validateProgramContents():Void {
		for (module in sorted(program.modules, item -> item.id)) {
			final path = ("module:" + module.id);
			for (declaration in sorted(module.types, item -> item.id)) {
				validateTypeDeclaration(declaration, ("" + path + ".type:" + declaration.id));
			}
			for (instance in sorted(module.typeInstances, item -> item.id)) {
				validateTypeInstance(instance, ("" + path + ".instance:" + instance.id));
			}
			for (global in sorted(module.globals, item -> item.id)) {
				validateGlobal(global, ("" + path + ".global:" + global.id));
			}
			for (fn in sorted(module.functions, item -> item.id)) {
				validateFunction(fn, ("" + path + ".function:" + fn.id));
			}
		}
	}

	function validateDispatchPlan():Void {
		validateOrderedIds(program.dispatch.layouts.map(value -> value.id), "dispatch.layouts", programSource());
		validateOrderedIds(program.dispatch.slots.map(value -> value.id), "dispatch.slots", programSource());
		validateOrderedIds(program.dispatch.tables.map(value -> value.id), "dispatch.tables", programSource());
		final headersByLayout:Map<String, String> = [];
		final layoutsBySlot:Map<String, String> = [];
		final layoutKinds:Map<String, HxcIRDispatchLayoutKind> = [];
		for (declaration in typeDeclarations) {
			switch declaration.kind {
				case IRTKClass({header: IRCHVirtual(layoutId) | IRCHRuntimeVirtual(_, layoutId)}):
					final instance = instanceForDeclaration(declaration.id);
					if (instance != null) {
						if (headersByLayout.exists(layoutId)) {
							add('dispatch.layout:$layoutId', 'virtual layout `$layoutId` is installed on more than one class root', declaration.source);
						} else {
							headersByLayout.set(layoutId, instance.id);
						}
					}
				case _:
			}
		}
		for (layout in program.dispatch.layouts) {
			final path = ("dispatch.layout:" + layout.id);
			validateSpan(layout.source, '$path.source');
			final layoutKind = requireDispatchLayoutRoot(layout.rootInstanceId, '$path.rootInstanceId', layout.source);
			if (layoutKind != null)
				layoutKinds.set(layout.id, layoutKind);
			switch layoutKind {
				case IRDLVirtual(_):
					if (headersByLayout.get(layout.id) != layout.rootInstanceId)
						add(path, ("virtual layout `" + layout.id + "` is not selected by root `" + layout.rootInstanceId + "`"), layout.source);
				case IRDLInterface(_):
				case null:
			}
			validateOrderedIds(layout.slotIds, '$path.slotIds', layout.source);
			for (slotId in layout.slotIds) {
				final priorLayout = layoutsBySlot.get(slotId);
				if (priorLayout != null) {
					add(path, ("dispatch slot `" + slotId + "` belongs to both `" + priorLayout + "` and `" + layout.id + "`"), layout.source);
				} else {
					layoutsBySlot.set(slotId, layout.id);
				}
				final slot = virtualSlots.get(slotId);
				if (slot == null) {
					add(path, ("dispatch layout `" + layout.id + "` refers to unknown slot `" + slotId + "`"), layout.source);
				} else {
					switch layoutKind {
						case IRDLVirtual(root) if (!isClassDescendant(slot.ownerInstanceId, root.id)):
							add(path, ("virtual slot `" + slotId + "` owner `" + slot.ownerInstanceId + "` is outside root `" + root.id + "`"), slot.source);
						case IRDLInterface(interfaceType) if (slot.ownerInstanceId != interfaceType.id):
							add(path, ("interface slot `" + slotId + "` owner `" + slot.ownerInstanceId + "` does not match `" + interfaceType.id + "`"),
								slot.source);
						case _:
					}
				}
			}
		}
		for (layoutId => instanceId in headersByLayout) {
			if (!virtualLayouts.exists(layoutId)) {
				final instance = typeInstances.get(instanceId);
				add('dispatch.layout:$layoutId', 'class root `$instanceId` selects unknown virtual layout `$layoutId`',
					instance == null ? programSource() : instance.source);
			}
		}
		for (slot in program.dispatch.slots) {
			final path = ("dispatch.slot:" + slot.id);
			validateSpan(slot.source, '$path.source');
			if (!layoutsBySlot.exists(slot.id)) {
				add(path, ("dispatch slot `" + slot.id + "` does not belong to a table layout"), slot.source);
			}
			final layoutId = layoutsBySlot.get(slot.id);
			final layoutKind = layoutId == null ? null : layoutKinds.get(layoutId);
			switch layoutKind {
				case IRDLVirtual(_):
					requireTableClassInstance(slot.ownerInstanceId, '$path.ownerInstanceId', slot.source);
				case IRDLInterface(_):
					requireDirectReferenceInstance(slot.ownerInstanceId, '$path.ownerInstanceId', slot.source);
				case null:
			}
			for (index => parameter in slot.parameterTypes) {
				validateTypeRef(parameter, '$path.parameter:$index', slot.source, false);
				if (parameter == IRTVoid)
					add(path, ("dispatch slot `" + slot.id + "` parameter " + index + " is Void"), slot.source);
			}
			validateTypeRef(slot.returnType, '$path.returnType', slot.source, true);
		}
		for (table in program.dispatch.tables) {
			final path = ("dispatch.table:" + table.id);
			validateSpan(table.source, '$path.source');
			final layout = virtualLayouts.get(table.layoutId);
			final layoutKind = layoutKinds.get(table.layoutId);
			final tableClass = requireTableClassInstance(table.classInstanceId, '$path.classInstanceId', table.source);
			if (layout == null) {
				add(path, ("dispatch table `" + table.id + "` refers to unknown layout `" + table.layoutId + "`"), table.source);
				continue;
			}
			final family = dispatchFamily(layoutKind);
			switch layoutKind {
				case IRDLVirtual(_) if (tableClass != null && !isClassDescendant(tableClass.id, layout.rootInstanceId)):
					add(path, ("virtual table class `" + table.classInstanceId + "` is outside layout root `" + layout.rootInstanceId + "`"), table.source);
				case IRDLInterface(_):
				case _:
			}
			if (table.entries.length != layout.slotIds.length) {
				add(path, (""
					+ family
					+ " table `"
					+ table.id
					+ "` has "
					+ table.entries.length
					+ " entries for "
					+ layout.slotIds.length
					+ " layout slots"),
					table.source);
			}
			for (index => entry in table.entries) {
				final entryPath = ("" + path + ".entry:" + index + ":" + entry.slotId);
				if (index >= layout.slotIds.length || entry.slotId != layout.slotIds[index]) {
					add(entryPath, ("" + family + " table entry order does not match layout `" + layout.id + "`"), table.source);
				}
				final slot = virtualSlots.get(entry.slotId);
				if (slot == null)
					continue;
				final applicable = switch layoutKind {
					case IRDLInterface(_): tableClass != null;
					case IRDLVirtual(_): tableClass != null && isClassDescendant(tableClass.id, slot.ownerInstanceId);
					case null: false;
				};
				if (entry.implementationFunctionId == null) {
					// A class that no code creates has no body of its own for this entry.
					if (entry.objectSlotId != null)
						validateObjectSlot(slot, table, entry, layoutKind, layoutsBySlot, layoutKinds, entryPath);
					else if (applicable)
						add(entryPath, ("applicable " + family + " slot `" + slot.id + "` has no implementation"), table.source);
					continue;
				}
				if (!applicable) {
					add(entryPath, ("inapplicable " + family + " slot `" + slot.id + "` unexpectedly has an implementation"), table.source);
					continue;
				}
				final implementation = functions.get(entry.implementationFunctionId);
				if (implementation == null) {
					add(entryPath, ("" + family + " table refers to unknown implementation `" + entry.implementationFunctionId + "`"), table.source);
					continue;
				}
				switch layoutKind {
					case IRDLInterface(_):
						validateInterfaceImplementation(slot, table, implementation, entryPath);
					case IRDLVirtual(_):
						validateVirtualImplementation(slot, table, implementation, entryPath);
					case null:
				}
				validateObjectSlot(slot, table, entry, layoutKind, layoutsBySlot, layoutKinds, entryPath);
			}
		}
	}

	/**
		Require an interface table to stay correct for an object of a subclass.

		A class value can become an interface value while the compiler knows only a
		base class, so the table of `X` can receive an object of its subclass `Y`. When
		their bodies differ, the entry must read the body from the object through a
		class slot. A fixed entry would silently run the body of `X`.
	**/
	function validateObjectSlot(slot:HxcIRVirtualSlot, table:HxcIRVirtualTable, entry:HxcIRVirtualTableEntry, layoutKind:Null<HxcIRDispatchLayoutKind>,
			layoutsBySlot:Map<String, String>, layoutKinds:Map<String, HxcIRDispatchLayoutKind>, path:String):Void {
		final interfaceTable = switch layoutKind {
			case IRDLInterface(_): true;
			case _: false;
		};
		final objectSlotId = entry.objectSlotId;
		if (objectSlotId != null) {
			final objectSlot = virtualSlots.get(objectSlotId);
			final objectLayoutId = layoutsBySlot.get(objectSlotId);
			final classSlot = switch objectLayoutId == null ? null : layoutKinds.get(objectLayoutId) {
				case IRDLVirtual(_): true;
				case _: false;
			};
			if (!interfaceTable || objectSlot == null || !classSlot) {
				add(path, "only an interface table entry can read a class slot, but `" + entry.slotId + "` names `" + objectSlotId + "`", table.source);
				return;
			}
			if (!isClassDescendant(table.classInstanceId, objectSlot.ownerInstanceId))
				add(path, "class slot `" + objectSlotId + "` does not belong to table class `" + table.classInstanceId + "`", table.source);
			if (objectSlot.parameterTypes.map(typeKey).join(",") != slot.parameterTypes.map(typeKey).join(",")
				|| !canReturnAs(objectSlot.returnType, slot.returnType))
				add(path, "class slot `" + objectSlotId + "` does not preserve the representation of interface slot `" + slot.id + "`", table.source);
			return;
		}
		if (!interfaceTable)
			return;
		for (other in program.dispatch.tables)
			if (other.layoutId == table.layoutId
				&& other.id != table.id
				&& isClassDescendant(other.classInstanceId, table.classInstanceId)
				&& Lambda.exists(other.entries,
					candidate -> candidate.slotId == entry.slotId && candidate.implementationFunctionId != entry.implementationFunctionId))
				add(path, "interface table entry `"
					+ entry.slotId
					+ "` runs a fixed body, but subclass `"
					+ other.classInstanceId
					+ "` overrides it",
					table.source);
	}

	/**
		Validate the collector graph implied by an interface-valued class field.

		An interface field that can be populated contains an object pointer that
		survives its constructor call. HxcIR therefore requires both the field owner
		and every concrete class named by that interface's reachable tables to use
		the exact `managed(gc)` representation. An interface with no reachable table
		is only a declared field type; no runtime object can inhabit it, so it needs
		no collector graph. CAST lowering may emit trace edges only from the proven
		populated case without guessing lifetime from C syntax.
	**/
	function validateRetainedInterfaceGraphs():Void {
		final dispatchRoots:Map<String, Bool> = [];
		for (layout in program.dispatch.layouts)
			dispatchRoots.set(layout.rootInstanceId, true);
		final interfaceInstances:Map<String, Bool> = [];
		for (instance in typeInstances) {
			final declaration = typeDeclarations.get(instance.declarationId);
			if (declaration != null)
				switch declaration.kind {
					// Arrays, maps, and Bytes are reference-shaped too. Only a
					// reference instance that owns a dispatch layout is a Haxe
					// interface whose `{ object, table }` field needs this graph
					// proof.
					case IRTKReference if (dispatchRoots.exists(instance.id)):
						interfaceInstances.set(instance.id, true);
					case _:
				}
		}
		for (owner in typeInstances) {
			final declaration = typeDeclarations.get(owner.declarationId);
			if (declaration == null)
				continue;
			final fields = switch declaration.kind {
				case IRTKClass(layout): layout.fields;
				case _: continue;
			};
			for (field in fields) {
				final interfaceInstanceId = switch field.type {
					case IRTInstance(instanceId) if (interfaceInstances.exists(instanceId)): instanceId;
					case _: continue;
				};
				final matchingTables:Array<HxcIRVirtualTable> = [];
				for (table in program.dispatch.tables) {
					final layout = virtualLayouts.get(table.layoutId);
					if (layout == null || layout.rootInstanceId != interfaceInstanceId)
						continue;
					matchingTables.push(table);
				}
				if (matchingTables.length == 0)
					continue;
				if (!isGcManaged(owner.representation))
					add(("retained-interface:" + owner.id + "." + field.name),
						("class `" + owner.id + "` retains interface `" + interfaceInstanceId + "` without managed(gc) ownership"), field.source);
				for (table in matchingTables) {
					final implementation = typeInstances.get(table.classInstanceId);
					if (implementation == null || !isGcManaged(implementation.representation))
						add(("retained-interface:" + owner.id + "." + field.name),
							("interface `" + interfaceInstanceId + "` table `" + table.id + "` has non-managed concrete object `" + table.classInstanceId +
								"`"),
							table.source);
				}
			}
		}
	}

	/** Matches the collector representation without relying on unsafe enum equality. */
	function isGcManaged(representation:HxcIRRepresentation):Bool
		return switch representation {
			case IRRManaged("gc"): true;
			case _: false;
		};

	/** Names the dispatch mechanism in diagnostics without conflating interface tables with class virtual tables. */
	function dispatchFamily(kind:Null<HxcIRDispatchLayoutKind>):String {
		return switch kind {
			case IRDLVirtual(_): "virtual";
			case IRDLInterface(_): "interface";
			case null: "dispatch";
		};
	}

	/**
		Accept the same result type, or an object of a subclass of the slot result.

		An adapter can return such an object without a conversion at run time, because
		the base class is the first member of the subclass.
	**/
	function canReturnAs(actual:HxcIRTypeRef, expected:HxcIRTypeRef):Bool {
		if (typeKey(actual) == typeKey(expected))
			return true;
		return switch [actual, expected] {
			case [
				IRTPointer(IRTInstance(actualClass), actualNullable),
				IRTPointer(IRTInstance(expectedClass), expectedNullable)
			]:
				actualNullable == expectedNullable
				&& isClassInstance(actualClass)
				&& isClassInstance(expectedClass)
				&& isClassDescendant(actualClass, expectedClass);
			case _: false;
		};
	}

	function validateInterfaceImplementation(slot:HxcIRVirtualSlot, table:HxcIRVirtualTable, implementation:HxcIRFunction, path:String):Void {
		if (implementation.parameters.length != slot.parameterTypes.length + 1) {
			add(path,
				("interface implementation `" + implementation.id + "` has " + implementation.parameters.length + " parameters for slot `" + slot.id
					+ "` expected " + (slot.parameterTypes.length + 1)),
				implementation.source);
			return;
		}
		final implementationOwner = switch implementation.parameters[0].type {
			case IRTPointer(IRTInstance(instanceId), true): instanceId;
			case other:
				add(path, ("interface implementation `" + implementation.id + "` has invalid receiver `" + (typeKey(other)) + "`"), implementation.source);
				return;
		};
		if (!isClassDescendant(table.classInstanceId, implementationOwner))
			add(path, ("interface table class `"
				+ table.classInstanceId
				+ "` does not descend from implementation receiver `"
				+ implementationOwner
				+ "`"),
				implementation.source);
		for (index in 0...slot.parameterTypes.length)
			if (typeKey(implementation.parameters[index + 1].type) != typeKey(slot.parameterTypes[index]))
				add(path,
					("interface implementation `"
						+ implementation.id
						+ "` parameter "
						+ index
						+ " does not preserve slot `"
						+ slot.id
						+ "` representation"),
					implementation.source);
		if (!canReturnAs(implementation.returnType, slot.returnType))
			add(path, ("interface implementation `"
				+ implementation.id
				+ "` return type does not preserve slot `"
				+ slot.id
				+ "` representation"),
				implementation.source);
		switch implementation.failureConvention {
			case IRFCInfallible:
			case IRFCStatus(_):
				add(path, ("interface implementation `" + implementation.id + "` must be infallible in the admitted dispatch slice"), implementation.source);
		}
	}

	function validateVirtualImplementation(slot:HxcIRVirtualSlot, table:HxcIRVirtualTable, implementation:HxcIRFunction, path:String):Void {
		if (implementation.parameters.length != slot.parameterTypes.length + 1) {
			add(path,
				("virtual implementation `" + implementation.id + "` has " + implementation.parameters.length + " parameters for slot `" + slot.id
					+ "` expected " + (slot.parameterTypes.length + 1)),
				implementation.source);
			return;
		}
		final implementationOwner = switch implementation.parameters[0].type {
			case IRTPointer(IRTInstance(instanceId), true): instanceId;
			case other:
				add(path, ("virtual implementation `" + implementation.id + "` has invalid receiver `" + (typeKey(other)) + "`"), implementation.source);
				return;
		};
		if (!isClassDescendant(implementationOwner, slot.ownerInstanceId)) {
			add(path, ("virtual implementation receiver `"
				+ implementationOwner
				+ "` does not descend from slot owner `"
				+ slot.ownerInstanceId
				+ "`"),
				implementation.source);
		}
		if (!isClassDescendant(table.classInstanceId, implementationOwner)) {
			add(path, ("virtual table class `"
				+ table.classInstanceId
				+ "` does not descend from implementation receiver `"
				+ implementationOwner
				+ "`"),
				implementation.source);
		}
		for (index in 0...slot.parameterTypes.length) {
			if (typeKey(implementation.parameters[index + 1].type) != typeKey(slot.parameterTypes[index])) {
				add(path,
					("virtual implementation `"
						+ implementation.id
						+ "` parameter "
						+ index
						+ " does not preserve slot `"
						+ slot.id
						+ "` representation"),
					implementation.source);
			}
		}
		if (!canReturnAs(implementation.returnType, slot.returnType)) {
			add(path, ("virtual implementation `" + implementation.id + "` return type does not preserve slot `" + slot.id + "` representation"),
				implementation.source);
		}
		switch implementation.failureConvention {
			case IRFCInfallible:
			case IRFCStatus(_):
				add(path, ("virtual implementation `" + implementation.id + "` must be infallible in the admitted dispatch slice"), implementation.source);
		}
	}

	/**
		Accept the concrete object behind a class or interface table.

		An object that lives for one call can be a direct stack class. An object
		that something keeps is a `managed(gc)` class whose exact descriptor keeps
		it alive. Both use the same tables and implementation thunks, so the choice
		of storage does not change the dispatch proof.
	**/
	function requireTableClassInstance(instanceId:String, path:String, source:HxcSourceSpan):Null<HxcIRTypeInstance> {
		final instance = typeInstances.get(instanceId);
		final declaration = instance == null ? null : typeDeclarations.get(instance.declarationId);
		final validRepresentation = instance != null && switch instance.representation {
			case IRRDirect | IRRManaged("gc"): true;
			case _: false;
		};
		if (!validRepresentation || instance == null || declaration == null) {
			add(path, 'dispatch refers to unknown direct-or-managed class instance `$instanceId`', source);
			return null;
		}
		return switch declaration.kind {
			case IRTKClass(_): instance;
			case _:
				add(path, 'dispatch instance `$instanceId` is not a class', source);
				null;
		};
	}

	function requireDirectReferenceInstance(instanceId:String, path:String, source:HxcSourceSpan):Null<HxcIRTypeInstance> {
		final instance = typeInstances.get(instanceId);
		final declaration = instance == null ? null : typeDeclarations.get(instance.declarationId);
		if (instance == null || instance.representation != IRRDirect || declaration == null) {
			add(path, 'dispatch refers to unknown direct interface instance `$instanceId`', source);
			return null;
		}
		return switch declaration.kind {
			case IRTKReference: instance;
			case _:
				add(path, 'dispatch instance `$instanceId` is not an interface reference', source);
				null;
		};
	}

	/** Require a direct record that contains at least one interface-value field. */
	function requireBorrowedAggregateInstance(instanceId:String, path:String, source:HxcSourceSpan):Null<HxcIRTypeInstance> {
		final instance = typeInstances.get(instanceId);
		final declaration = instance == null ? null : typeDeclarations.get(instance.declarationId);
		if (instance == null || instance.representation != IRRDirect || declaration == null) {
			add(path, 'borrowed interface record refers to unknown direct instance `$instanceId`', source);
			return null;
		}
		return switch declaration.kind {
			case IRTKAggregate(fields) if (Lambda.exists(fields, field -> typeContainsInterfaceReference(field.type))): instance;
			case _:
				add(path, 'borrowed interface record `$instanceId` has no interface field', source);
				null;
		};
	}

	/** Follow direct record fields to find the nominal interface pair they borrow. */
	function typeContainsInterfaceReference(type:HxcIRTypeRef, ?visited:Map<String, Bool>):Bool {
		return switch type {
			case IRTInstance(instanceId) if (isDirectInterfaceReference(instanceId)): true;
			case IRTInstance(instanceId):
				final seen = visited == null ? new Map<String, Bool>() : visited;
				if (seen.exists(instanceId)) {
					false;
				} else {
					seen.set(instanceId, true);
					final instance = typeInstances.get(instanceId);
					final declaration = instance == null ? null : typeDeclarations.get(instance.declarationId);
					switch declaration == null ? null : declaration.kind {
						case IRTKAggregate(fields): Lambda.exists(fields, field -> typeContainsInterfaceReference(field.type, seen));
						case _: false;
					}
				}
			case IRTNullable(payload, _): typeContainsInterfaceReference(payload, visited);
			case _: false;
		};
	}

	function requireDispatchLayoutRoot(instanceId:String, path:String, source:HxcSourceSpan):Null<HxcIRDispatchLayoutKind> {
		final instance = typeInstances.get(instanceId);
		final declaration = instance == null ? null : typeDeclarations.get(instance.declarationId);
		if (instance == null || declaration == null) {
			add(path, 'dispatch refers to unknown layout root `$instanceId`', source);
			return null;
		}
		return switch [declaration.kind, instance.representation] {
			case [IRTKClass(_), IRRDirect | IRRManaged("gc")]: IRDLVirtual(instance);
			case [IRTKReference, IRRDirect]: IRDLInterface(instance);
			case _:
				add(path, 'dispatch layout root `$instanceId` is neither a class nor an interface reference', source);
				null;
		};
	}

	function instanceForDeclaration(declarationId:String):Null<HxcIRTypeInstance> {
		for (instance in typeInstances) {
			if (instance.declarationId == declarationId)
				return instance;
		}
		return null;
	}

	function isClassDescendant(candidateInstanceId:String, ancestorInstanceId:String):Bool {
		var current:Null<String> = candidateInstanceId;
		final seen:Map<String, Bool> = [];
		while (current != null && !seen.exists(current)) {
			if (current == ancestorInstanceId)
				return true;
			seen.set(current, true);
			final instance = typeInstances.get(current);
			final declaration = instance == null ? null : typeDeclarations.get(instance.declarationId);
			current = if (declaration == null) {
				null;
			} else {
				switch declaration.kind {
					case IRTKClass(layout): layout.baseInstanceId;
					case _: null;
				}
			};
		}
		return false;
	}

	function validateOrderedIds(ids:Array<String>, path:String, source:HxcSourceSpan):Void {
		final seen:Map<String, Bool> = [];
		var previous:Null<String> = null;
		for (index => id in ids) {
			validateStableId(id, '$path:$index', source);
			if (seen.exists(id))
				add(path, 'ordered ID list repeats `$id`', source);
			seen.set(id, true);
			if (previous != null && compareUtf8(previous, id) >= 0)
				add(path, 'ID list is not strictly UTF-8 ordered at `$id`', source);
			previous = id;
		}
	}

	function validateTypeDeclaration(declaration:HxcIRTypeDeclaration, path:String):Void {
		validateSpan(declaration.source, '$path.source');
		validateText(declaration.displayName, '$path.displayName', declaration.source);
		switch declaration.kind {
			case IRTKPrimitive | IRTKReference | IRTKFunction | IRTKExtern:
			case IRTKAggregate(fields):
				final names:Map<String, Bool> = [];
				for (index => field in fields) {
					final fieldPath = ("" + path + ".field:" + index + ":" + field.name);
					validateStableId(field.name, '$fieldPath.name', field.source);
					validateSpan(field.source, '$fieldPath.source');
					validateTypeRef(field.type, '$fieldPath.type', field.source, false);
					rejectStoredSpanType(field.type, '$fieldPath.type', field.source, "aggregate field");
					rejectStoredCallScopedCStringType(field.type, '$fieldPath.type', field.source, "aggregate field");
					if (names.exists(field.name)) {
						add(fieldPath, ("duplicate aggregate field `" + field.name + "`"), field.source);
					} else {
						names.set(field.name, true);
					}
				}
			case IRTKTaggedUnion(cases):
				final names:Map<String, Bool> = [];
				final values:Map<Int, Bool> = [];
				for (index => tag in cases) {
					final tagPath = ("" + path + ".case:" + index + ":" + tag.name);
					validateStableId(tag.name, '$tagPath.name', tag.source);
					validateSpan(tag.source, '$tagPath.source');
					if (names.exists(tag.name)) {
						add(tagPath, ("duplicate tagged-union case `" + tag.name + "`"), tag.source);
					} else {
						names.set(tag.name, true);
					}
					if (tag.tagValue < 0 || values.exists(tag.tagValue)) {
						add(tagPath, ("tagged-union case `" + tag.name + "` has invalid or duplicate discriminant `" + tag.tagValue + "`"), tag.source);
					} else {
						values.set(tag.tagValue, true);
					}
					if (tag.tagValue != index) {
						add(tagPath, ("tagged-union case `" + tag.name + "` must retain source discriminant " + index + ", found " + tag.tagValue), tag.source);
					}
					final payloadNames:Map<String, Bool> = [];
					for (payloadIndex => payload in tag.payload) {
						final payloadPath = ("" + tagPath + ".payload:" + payloadIndex + ":" + payload.name);
						validateStableId(payload.name, '$payloadPath.name', payload.source);
						validateSpan(payload.source, '$payloadPath.source');
						validateTypeRef(payload.type, '$payloadPath.type', payload.source, false);
						rejectStoredSpanType(payload.type, '$payloadPath.type', payload.source, "tagged-union payload");
						rejectStoredCallScopedCStringType(payload.type, '$payloadPath.type', payload.source, "tagged-union payload");
						if (payloadNames.exists(payload.name)) {
							add(payloadPath, ("duplicate payload name `" + payload.name + "` in tagged-union case `" + tag.name + "`"), payload.source);
						} else {
							payloadNames.set(payload.name, true);
						}
					}
				}
			case IRTKClass(layout):
				if (layout.baseInstanceId != null) {
					validateStableId(layout.baseInstanceId, '$path.baseInstanceId', declaration.source);
					final base = typeInstances.get(layout.baseInstanceId);
					final baseDeclaration = base == null ? null : typeDeclarations.get(base.declarationId);
					if (base == null || baseDeclaration == null) {
						add(path, ("class base `" + layout.baseInstanceId + "` is not a known type instance"), declaration.source);
					} else {
						switch baseDeclaration.kind {
							case IRTKClass(_):
							case _: add(path, ("class base `" + layout.baseInstanceId + "` is not a class instance"), declaration.source);
						}
					}
				}
				switch layout.header {
					case IRCHNone:
					case IRCHVirtual(layoutId): validateStableId(layoutId, '$path.header.virtualLayout', declaration.source);
					case IRCHRuntime(featureId): validateStableId(featureId, '$path.header.runtimeFeature', declaration.source);
					case IRCHRuntimeVirtual(featureId, layoutId):
						validateStableId(featureId, '$path.header.runtimeFeature', declaration.source);
						validateStableId(layoutId, '$path.header.virtualLayout', declaration.source);
				}
				final names:Map<String, Bool> = [];
				for (index => field in layout.fields) {
					final fieldPath = ("" + path + ".field:" + index + ":" + field.name);
					validateStableId(field.name, '$fieldPath.name', field.source);
					validateSpan(field.source, '$fieldPath.source');
					validateTypeRef(field.type, '$fieldPath.type', field.source, false);
					rejectStoredSpanType(field.type, '$fieldPath.type', field.source, "class field");
					rejectStoredCallScopedCStringType(field.type, '$fieldPath.type', field.source, "class field");
					if (names.exists(field.name)) {
						add(fieldPath, ("duplicate class storage field `" + field.name + "`"), field.source);
					} else {
						names.set(field.name, true);
					}
				}
		}
	}

	function validateTypeInstance(instance:HxcIRTypeInstance, path:String):Void {
		validateSpan(instance.source, '$path.source');
		final declaration = typeDeclarations.get(instance.declarationId);
		if (declaration == null) {
			add(path, ("type instance `" + instance.id + "` refers to unknown declaration `" + instance.declarationId + "`"), instance.source);
		} else {
			switch declaration.kind {
				case IRTKTaggedUnion(cases) if (instance.representation == IRRDirect):
					for (tagCase in cases) {
						if (tagCase.payload.length > 0) {
							add(path, ("direct native-enum instance `" + instance.id + "` cannot contain payload case `" + tagCase.name + "`"),
								instance.source);
							break;
						}
					}
				case IRTKClass(layout):
					final validRepresentation = switch [instance.representation, layout.header] {
						case [IRRDirect, IRCHNone | IRCHVirtual(_)]: true;
						case [IRRManaged("gc"), IRCHRuntime("gc") | IRCHRuntimeVirtual("gc", _)]: true;
						case _: false;
					};
					if (!validRepresentation)
						add(path,
							("class instance `"
								+ instance.id
								+ "` must pair direct storage with a direct/virtual header or managed(gc) storage with a runtime(gc) header"),
							instance.source);
					if (layout.baseInstanceId != null) {
						final base = typeInstances.get(layout.baseInstanceId);
						if (base != null) {
							/*
								A derived C struct embeds its base struct as its first
								subobject. Both therefore need the same lifetime model:
								either both are direct values, or both are stable objects
								owned by the precise collector. Mixing the two would make
								upcasts disagree about whether a value or a GC pointer is
								being passed.
							 */
							final compatibleInheritanceStorage = switch [instance.representation, base.representation] {
								case [IRRDirect, IRRDirect] | [IRRManaged("gc"), IRRManaged("gc")]: true;
								case _: false;
							};
							if (!compatibleInheritanceStorage)
								add(path,
									("class instance `" + instance.id + "` and base `" + layout.baseInstanceId
										+ "` must use the same direct or managed(gc) storage model"),
									instance.source);
						}
					}
				case IRTKAggregate(fields):
					switch instance.representation {
						case IRRStackClosure(parameters, result):
							validateStackClosureCarrier(instance, fields, parameters, result, path);
						case _:
					}
				case _:
			}
		}
		if (declaration != null) {
			switch declaration.kind {
				case IRTKClass(_) if (instance.arguments.length != 0):
					add(path, ("class instance `" + instance.id + "` must be specialized before layout emission"), instance.source);
				case _:
			}
		}
		for (index => argument in instance.arguments) {
			validateTypeRef(argument, '$path.argument:$index', instance.source, false);
		}
		switch instance.representation {
			case IRRManaged(runtimeFeature):
				validateStableId(runtimeFeature, '$path.runtimeFeature', instance.source);
				if (runtimeFeature == "string-map")
					validateStringMapTypeInstance(instance, declaration, path);
				if (runtimeFeature == "iterator")
					validateIteratorTypeInstance(instance, declaration, path);
			case IRRStackClosure(parameters, result):
				for (index => parameter in parameters)
					validateTypeRef(parameter, '$path.closureParameter:$index', instance.source, false);
				validateTypeRef(result, '$path.closureResult', instance.source, true);
			case IRRDirect | IRRTagged | IRROpaqueHandle:
		}
	}

	/** Require one exact element argument on a reference-shaped Iterator. */
	function validateIteratorTypeInstance(instance:HxcIRTypeInstance, declaration:Null<HxcIRTypeDeclaration>, path:String):Void {
		final isReference = declaration != null && switch declaration.kind {
			case IRTKReference: true;
			case _: false;
		};
		if (!isReference || instance.arguments.length != 1)
			add(path, ("managed Iterator instance `" + instance.id + "` requires a reference declaration and one exact element argument"), instance.source);
	}

	/** Reject a malformed managed StringMap declaration before any operation uses it. */
	function validateStringMapTypeInstance(instance:HxcIRTypeInstance, declaration:Null<HxcIRTypeDeclaration>, path:String):Void {
		final isReference = declaration != null && switch declaration.kind {
			case IRTKReference: true;
			case _: false;
		};
		if (!isReference || instance.arguments.length != 2 || instance.arguments[0] != IRTString)
			add(path, ("managed StringMap instance `" + instance.id + "` requires a reference declaration and exact [String, value] arguments"),
				instance.source);
	}

	/** Prove the structural `{ invoke, context }` carrier matches its semantic call signature. */
	function validateStackClosureCarrier(instance:HxcIRTypeInstance, fields:Array<HxcIRTypeField>, parameters:Array<HxcIRTypeRef>, result:HxcIRTypeRef,
			path:String):Void {
		if (instance.arguments.length != 0)
			add(path, ("stack closure `" + instance.id + "` must have a fully specialized carrier"), instance.source);
		final invoke = findAggregateField(fields, "invoke");
		final context = findAggregateField(fields, "context");
		if (fields.length != 2 || invoke == null || context == null) {
			add(path, ("stack closure `" + instance.id + "` requires exactly `invoke` and `context` fields"), instance.source);
			return;
		}
		final contextType = IRTPointer(IRTVoid, true);
		final expectedInvoke = IRTFunction([contextType].concat(parameters), result);
		if (typeKey(invoke.type) != typeKey(expectedInvoke))
			add(path, ("stack closure `" + instance.id + "` invoke field does not preserve its typed context-first signature"), invoke.source);
		if (typeKey(context.type) != typeKey(contextType))
			add(path, ("stack closure `" + instance.id + "` context field must be a nullable opaque pointer"), context.source);
		if (invoke.mutable || context.mutable)
			add(path, ("stack closure `" + instance.id + "` carrier fields must be immutable"), instance.source);
	}

	function validateGlobal(global:HxcIRGlobal, path:String):Void {
		validateSpan(global.source, '$path.source');
		validateTypeRef(global.type, '$path.type', global.source, false);
		rejectStoredSpanType(global.type, '$path.type', global.source, "global");
		rejectStoredCallScopedCStringType(global.type, '$path.type', global.source, "global");
		if (global.type == IRTDynamic && managedRootPaths.collect(global.type).length > 0)
			add(path, "managed Dynamic globals require a general global-root plan and are not supported", global.source);
		switch global.initialization {
			case IRGIUninitialized:
			case IRGIConstant(value):
				validateConstant(value, '$path.initialization', global.source);
				validateFixedWidthIntegerConstant(value, global.type, '$path.initialization', global.source);
			case IRGIDeferred(initializerFunctionId):
				final initializer = functions.get(initializerFunctionId);
				if (initializer == null) {
					add(path, ("global `" + global.id + "` refers to unknown initializer function `" + initializerFunctionId + "`"), global.source);
				} else {
					if (initializer.parameters.length != 0 || initializer.returnType != IRTVoid) {
						add(path, ("global `" + global.id + "` initializer `" + initializerFunctionId + "` must have signature `():Void`"), global.source);
					}
					var initializeCount = 0;
					for (block in initializer.blocks) {
						for (instruction in block.instructions) {
							switch instruction.kind {
								case IRIOInitialize(IRPGlobal(globalId), _, IRISUninitialized, IRISInitialized) if (globalId == global.id):
									initializeCount++;
								case _:
							}
						}
					}
					if (initializeCount != 1) {
						add(path,
							("global `" + global.id + "` initializer `" + initializerFunctionId + "` must initialize it exactly once; found " +
								initializeCount),
							global.source);
					}
				}
		}
	}

	/**
		Keep borrowed views out of storage whose lifetime is independent of the owner.

		Function parameters and automatic locals may carry a span only inside their
		checked call scope. Aggregate, enum, class, and global storage would retain
		the pointer without retaining its fixed-array owner, so those declarations
		fail before an instruction or C declarator can use them.
	**/
	function rejectStoredSpanType(type:HxcIRTypeRef, path:String, source:HxcSourceSpan, owner:String):Void {
		switch type {
			case IRTSpan(_, _):
				add(path, "$owner storage cannot own a borrowed span", source);
			case _:
		}
	}

	/** Keep either one-call native text borrow out of independently owned slots. */
	function rejectStoredCallScopedCStringType(type:HxcIRTypeRef, path:String, source:HxcSourceSpan, owner:String):Void {
		if (type == IRTCallScopedCString)
			add(path, '$owner storage cannot own a call-scoped immutable C string', source);
		if (type == IRTMutableCStringBuffer)
			add(path, '$owner storage cannot own a call-scoped mutable C-string buffer', source);
	}

	function validateFunction(fn:HxcIRFunction, path:String):Void {
		managedCarrierDeclarationCounts = null;
		validateSpan(fn.source, '$path.source');
		validateText(fn.displayName, '$path.displayName', fn.source);
		validateTypeRef(fn.returnType, '$path.returnType', fn.source, true);
		if (fn.returnType == IRTCallScopedCString)
			add('$path.returnType', "a function cannot return a call-scoped immutable C string", fn.source);
		if (fn.returnType == IRTMutableCStringBuffer)
			add('$path.returnType', "a function cannot return a call-scoped mutable C-string buffer", fn.source);
		switch fn.failureConvention {
			case IRFCInfallible:
			case IRFCStatus(_):
				if (fn.returnType != IRTVoid) {
					add(path, "the admitted status convention requires a Void semantic result", fn.source);
				}
		}
		validateStableId(fn.entryBlockId, '$path.entryBlockId', fn.source);

		final locals:Map<String, HxcIRLocal> = [];
		final values:Map<String, HxcIRTypeRef> = [];
		final parametersById:Map<String, HxcIRParameter> = [];
		for (index => parameter in fn.parameters) {
			final parameterPath = ("" + path + ".parameter:" + index + ":" + parameter.id);
			validateParameter(parameter, parameterPath);
			if (parameter.type == IRTCallScopedCString)
				add('$parameterPath.type', "a function parameter cannot receive a call-scoped immutable C string", parameter.source);
			if (parameter.type == IRTMutableCStringBuffer)
				add('$parameterPath.type', "a function parameter cannot receive a call-scoped mutable C-string buffer", parameter.source);
			indexValue(values, parameter.id, parameter.type, parameterPath, parameter.source);
			parametersById.set(parameter.id, parameter);
		}
		final borrowedIds:Map<String, Bool> = [];
		for (index => parameterId in fn.borrowedClassParameterIds) {
			final borrowPath = '$path.borrowedClassParameter:$index';
			validateStableId(parameterId, borrowPath, fn.source);
			if (borrowedIds.exists(parameterId)) {
				add(borrowPath, 'duplicate borrowed class parameter `$parameterId`', fn.source);
				continue;
			}
			borrowedIds.set(parameterId, true);
			final parameter = parametersById.get(parameterId);
			if (parameter == null) {
				add(borrowPath, 'borrowed class parameter `$parameterId` is not a function parameter', fn.source);
			} else {
				switch parameter.type {
					case IRTPointer(IRTInstance(_), _):
					case _:
						add(borrowPath, 'borrowed parameter `$parameterId` must be a concrete class reference', parameter.source);
				}
			}
		}
		final borrowedInterfaceParameterIds = fn.borrowedInterfaceParameterIds == null ? [] : fn.borrowedInterfaceParameterIds;
		for (index => parameterId in borrowedInterfaceParameterIds) {
			final borrowPath = '$path.borrowedInterfaceParameter:$index';
			validateStableId(parameterId, borrowPath, fn.source);
			if (borrowedIds.exists(parameterId)) {
				add(borrowPath, 'duplicate borrowed reference parameter `$parameterId`', fn.source);
				continue;
			}
			borrowedIds.set(parameterId, true);
			final parameter = parametersById.get(parameterId);
			if (parameter == null) {
				add(borrowPath, 'borrowed interface parameter `$parameterId` is not a function parameter', fn.source);
			} else {
				switch parameter.type {
					case IRTInstance(instanceId):
						requireDirectReferenceInstance(instanceId, '$borrowPath.type', parameter.source);
					case _:
						add(borrowPath, 'borrowed interface parameter `$parameterId` must be a direct interface value', parameter.source);
				}
			}
		}
		final borrowedAggregateParameterIds = fn.borrowedAggregateParameterIds == null ? [] : fn.borrowedAggregateParameterIds;
		for (index => parameterId in borrowedAggregateParameterIds) {
			final borrowPath = '$path.borrowedAggregateParameter:$index';
			validateStableId(parameterId, borrowPath, fn.source);
			if (borrowedIds.exists(parameterId)) {
				add(borrowPath, 'duplicate borrowed reference parameter `$parameterId`', fn.source);
				continue;
			}
			borrowedIds.set(parameterId, true);
			final parameter = parametersById.get(parameterId);
			if (parameter == null) {
				add(borrowPath, 'borrowed interface-record parameter `$parameterId` is not a function parameter', fn.source);
			} else
				switch parameter.type {
					case IRTInstance(instanceId):
						requireBorrowedAggregateInstance(instanceId, '$borrowPath.type', parameter.source);
					case _:
						add(borrowPath, 'borrowed interface-record parameter `$parameterId` must be a direct record', parameter.source);
				}
		}
		final mutableAggregateBorrowParameterIds = fn.mutableAggregateBorrowParameterIds == null ? [] : fn.mutableAggregateBorrowParameterIds;
		for (index => parameterId in mutableAggregateBorrowParameterIds) {
			final borrowPath = '$path.mutableAggregateBorrowParameter:$index';
			validateStableId(parameterId, borrowPath, fn.source);
			if (borrowedIds.exists(parameterId)) {
				add(borrowPath, 'duplicate borrowed reference parameter `$parameterId`', fn.source);
				continue;
			}
			borrowedIds.set(parameterId, true);
			final parameter = parametersById.get(parameterId);
			if (parameter == null) {
				add(borrowPath, 'mutable aggregate borrow `$parameterId` is not a function parameter', fn.source);
			} else
				switch parameter.type {
					case IRTPointer(IRTInstance(instanceId), false):
						if (!isDirectAggregateInstance(instanceId))
							add(borrowPath, 'mutable aggregate borrow `$parameterId` must point to one exact direct record', parameter.source);
					case _:
						add(borrowPath, 'mutable aggregate borrow `$parameterId` must be a non-null direct-record pointer', parameter.source);
				}
		}
		for (local in sorted(fn.locals, item -> item.id)) {
			final localPath = ("" + path + ".local:" + local.id);
			validateStableId(local.id, '$localPath.id', local.source);
			validateSpan(local.source, '$localPath.source');
			validateTypeRef(local.type, '$localPath.type', local.source, false);
			rejectStoredCallScopedCStringType(local.type, '$localPath.type', local.source, "local");
			if (locals.exists(local.id)) {
				add(localPath, ("duplicate local place ID `" + local.id + "`"), local.source);
			} else {
				locals.set(local.id, local);
			}
			switch local.initialState {
				case IRISUninitialized | IRISInitialized:
				case IRISInitializing | IRISMoved | IRISDestroyed:
					add(localPath, ("local `" + local.id + "` begins in invalid state " + (stateName(local.initialState))), local.source);
			}
			switch local.storage {
				case IRLSRegion(regionId):
					validateStableId(regionId, '$localPath.storage.region', local.source);
				case IRLSAutomatic | IRLSStatic | IRLSFrame:
			}
		}
		final borrowedLocalIds:Map<String, Bool> = [];
		for (index => localId in fn.borrowedClassLocalIds) {
			final borrowPath = '$path.borrowedClassLocal:$index';
			validateStableId(localId, borrowPath, fn.source);
			if (borrowedLocalIds.exists(localId)) {
				add(borrowPath, 'duplicate borrowed class local `$localId`', fn.source);
				continue;
			}
			borrowedLocalIds.set(localId, true);
			final local = locals.get(localId);
			if (local == null) {
				add(borrowPath, 'borrowed class local `$localId` is not a function local', fn.source);
				continue;
			}
			if (!isConcreteClassReference(local.type))
				add(borrowPath, 'borrowed local `$localId` must be a concrete class reference', local.source);
			switch local.storage {
				case IRLSAutomatic:
				case IRLSStatic | IRLSFrame | IRLSRegion(_):
					add(borrowPath, 'borrowed class local `$localId` must use automatic function storage', local.source);
			}
			if (local.initialState != IRISUninitialized)
				add(borrowPath, 'borrowed class local `$localId` must begin uninitialized', local.source);
		}
		final borrowedInterfaceLocalIds = fn.borrowedInterfaceLocalIds == null ? [] : fn.borrowedInterfaceLocalIds;
		for (index => localId in borrowedInterfaceLocalIds) {
			final borrowPath = '$path.borrowedInterfaceLocal:$index';
			validateStableId(localId, borrowPath, fn.source);
			if (borrowedLocalIds.exists(localId)) {
				add(borrowPath, 'duplicate borrowed reference local `$localId`', fn.source);
				continue;
			}
			borrowedLocalIds.set(localId, true);
			final local = locals.get(localId);
			if (local == null) {
				add(borrowPath, 'borrowed interface local `$localId` is not a function local', fn.source);
				continue;
			}
			switch local.type {
				case IRTInstance(instanceId):
					requireDirectReferenceInstance(instanceId, '$borrowPath.type', local.source);
				case _:
					add(borrowPath, 'borrowed interface local `$localId` must be a direct interface value', local.source);
			}
			switch local.storage {
				case IRLSAutomatic:
				case IRLSStatic | IRLSFrame | IRLSRegion(_):
					add(borrowPath, 'borrowed interface local `$localId` must use automatic function storage', local.source);
			}
			if (local.initialState != IRISUninitialized)
				add(borrowPath, 'borrowed interface local `$localId` must begin uninitialized', local.source);
		}
		final borrowedAggregateLocalIds = fn.borrowedAggregateLocalIds == null ? [] : fn.borrowedAggregateLocalIds;
		for (index => localId in borrowedAggregateLocalIds) {
			final borrowPath = '$path.borrowedAggregateLocal:$index';
			validateStableId(localId, borrowPath, fn.source);
			if (borrowedLocalIds.exists(localId)) {
				add(borrowPath, 'duplicate borrowed reference local `$localId`', fn.source);
				continue;
			}
			borrowedLocalIds.set(localId, true);
			final local = locals.get(localId);
			if (local == null) {
				add(borrowPath, 'borrowed interface-record local `$localId` is not a function local', fn.source);
				continue;
			}
			switch local.type {
				case IRTInstance(instanceId):
					requireBorrowedAggregateInstance(instanceId, '$borrowPath.type', local.source);
				case _:
					add(borrowPath, 'borrowed interface-record local `$localId` must be a direct record', local.source);
			}
			switch local.storage {
				case IRLSAutomatic:
				case IRLSStatic | IRLSFrame | IRLSRegion(_):
					add(borrowPath, 'borrowed interface-record local `$localId` must use automatic function storage', local.source);
			}
			if (local.initialState != IRISUninitialized)
				add(borrowPath, 'borrowed interface-record local `$localId` must begin uninitialized', local.source);
		}
		final mutableAggregateBorrowLocalIds = fn.mutableAggregateBorrowLocalIds == null ? [] : fn.mutableAggregateBorrowLocalIds;
		for (index => localId in mutableAggregateBorrowLocalIds) {
			final borrowPath = '$path.mutableAggregateBorrowLocal:$index';
			validateStableId(localId, borrowPath, fn.source);
			if (borrowedLocalIds.exists(localId)) {
				add(borrowPath, 'duplicate borrowed reference local `$localId`', fn.source);
				continue;
			}
			borrowedLocalIds.set(localId, true);
			final local = locals.get(localId);
			if (local == null) {
				add(borrowPath, 'mutable aggregate borrow local `$localId` is not a function local', fn.source);
				continue;
			}
			switch local.type {
				case IRTPointer(IRTInstance(instanceId), false):
					if (!isDirectAggregateInstance(instanceId))
						add(borrowPath, 'mutable aggregate borrow local `$localId` must point to one exact direct record', local.source);
				case _:
					add(borrowPath, 'mutable aggregate borrow local `$localId` must be a non-null direct-record pointer', local.source);
			}
			switch local.storage {
				case IRLSAutomatic:
				case IRLSStatic | IRLSFrame | IRLSRegion(_):
					add(borrowPath, 'mutable aggregate borrow local `$localId` must use automatic function storage', local.source);
			}
			if (local.initialState != IRISUninitialized)
				add(borrowPath, 'mutable aggregate borrow local `$localId` must begin uninitialized', local.source);
		}

		final blocks:Map<String, HxcIRBlock> = [];
		final instructionIds:Map<String, Bool> = [];
		final instructionSites:Map<String, HxcIRInstructionSite> = [];
		final valueSites:Map<String, HxcIRInstructionSite> = [];
		final blockParameterIds:Map<String, Bool> = [];
		for (block in sorted(fn.blocks, item -> item.id)) {
			final blockPath = ("" + path + ".block:" + block.id);
			validateStableId(block.id, '$blockPath.id', block.source);
			validateSpan(block.source, '$blockPath.source');
			if (blocks.exists(block.id)) {
				add(blockPath, ("duplicate basic block ID `" + block.id + "`"), block.source);
			} else {
				blocks.set(block.id, block);
			}
			for (index => parameter in block.parameters) {
				final parameterPath = ("" + blockPath + ".parameter:" + index + ":" + parameter.id);
				validateParameter(parameter, parameterPath);
				indexValue(values, parameter.id, parameter.type, parameterPath, parameter.source);
				blockParameterIds.set(parameter.id, true);
			}
			for (index => instruction in block.instructions) {
				final instructionPath = ("" + blockPath + ".instruction:" + index + ":" + instruction.id);
				validateStableId(instruction.id, '$instructionPath.id', instruction.source);
				validateSpan(instruction.source, '$instructionPath.source');
				if (instructionIds.exists(instruction.id)) {
					add(instructionPath, ("duplicate instruction ID `" + instruction.id + "`"), instruction.source);
				} else {
					instructionIds.set(instruction.id, true);
					instructionSites.set(instruction.id, {instruction: instruction, block: block});
				}
				if (instruction.result != null) {
					validateStableId(instruction.result.id, '$instructionPath.result.id', instruction.source);
					validateTypeRef(instruction.result.type, '$instructionPath.result.type', instruction.source, false);
					indexValue(values, instruction.result.id, instruction.result.type, '$instructionPath.result', instruction.source);
					if (!valueSites.exists(instruction.result.id)) {
						valueSites.set(instruction.result.id, {instruction: instruction, block: block});
					}
				}
			}
		}

		validateBorrowedSpanReturn(fn, path, parametersById, valueSites);
		validateManagedRoots(fn, path, values, parametersById, valueSites, blockParameterIds);
		validateCollectionFree(fn, path);
		validateCallScopedCStringBuffers(fn, path, values, valueSites, blockParameterIds);

		if (!blocks.exists(fn.entryBlockId)) {
			add(path, ("function `" + fn.id + "` entry block `" + fn.entryBlockId + "` does not exist"), fn.source);
		}

		final regions:Map<String, HxcIRCleanupRegion> = [];
		for (region in sorted(fn.cleanupRegions, item -> item.id)) {
			final regionPath = ("" + path + ".cleanup:" + region.id);
			validateStableId(region.id, '$regionPath.id', region.source);
			validateSpan(region.source, '$regionPath.source');
			if (regions.exists(region.id)) {
				add(regionPath, ("duplicate cleanup region ID `" + region.id + "`"), region.source);
			} else {
				regions.set(region.id, region);
			}
		}
		validateCleanupRegions(fn, path, locals, blocks, regions);
		final exceptionRegions = validateExceptionRegions(fn, path);
		final exceptionCleanups = validateExceptionCleanups(fn, path, locals, regions);
		for (local in fn.locals) {
			switch local.storage {
				case IRLSRegion(regionId) if (!regions.exists(regionId)):
					add(("" + path + ".local:" + local.id), ("local `" + local.id + "` refers to unknown storage region `" + regionId + "`"), local.source);
				case _:
			}
		}

		final dominanceProofs = buildDominanceProofs(fn);
		validateLateRoots(fn, path, dominanceProofs.controlFlow.graph);
		for (block in sorted(fn.blocks, item -> item.id)) {
			validateBlock(fn, block, ("" + path + ".block:" + block.id), locals, borrowedLocalIds, blocks, regions, exceptionRegions, exceptionCleanups,
				instructionSites, valueSites, dominanceProofs);
		}
		validateExceptionProtocol(fn, path, exceptionRegions, exceptionCleanups);
	}

	/**
		Validate the function-wide exception strategy and index its runtime frames.

		Closed result lowering needs no hidden frame storage. Contained runtime
		lowering, by contrast, must name every frame explicitly so later validation
		and C emission agree about which `setjmp` owns each payload.
	**/
	function validateExceptionRegions(fn:HxcIRFunction, path:String):Map<String, HxcIRExceptionRegion> {
		final result:Map<String, HxcIRExceptionRegion> = [];
		final storageIds:Map<String, Bool> = [];
		final regions = fn.exceptionRegions == null ? [] : fn.exceptionRegions;
		final cleanups = fn.exceptionCleanups == null ? [] : fn.exceptionCleanups;
		switch fn.exceptionStrategy {
			case null:
				if (regions.length > 0 || cleanups.length > 0)
					add('$path.exceptionStrategy', "exception metadata requires an explicit function strategy", fn.source);
			case IRESClosedResult:
				if (regions.length > 0 || cleanups.length > 0)
					add('$path.exceptionStrategy', "closed result lowering cannot carry contained-runtime frame or cleanup metadata", fn.source);
			case IRESContainedRuntime:
				if (regions.length == 0
					&& cleanups.length == 0
					&& !functionHasRuntimeUnwind(fn)
					&& !Lambda.exists(fn.blocks, block -> HxcIRValidator.canPassThrow(block.instructions)))
					add('$path.exceptionStrategy', "contained runtime lowering requires an explicit region or unwind terminator, or a call", fn.source);
		}
		for (index => region in regions) {
			final regionPath = ("" + path + ".exceptionRegion:" + index + ":" + region.id);
			validateStableId(region.id, '$regionPath.id', region.source);
			validateStableId(region.frameStorageId, '$regionPath.frameStorageId', region.source);
			validateStableId(region.payloadValueId, '$regionPath.payloadValueId', region.source);
			validateSpan(region.source, '$regionPath.source');
			if (result.exists(region.id))
				add(regionPath, ("duplicate exception region ID `" + region.id + "`"), region.source);
			else
				result.set(region.id, region);
			if (storageIds.exists(region.frameStorageId))
				add(regionPath, ("duplicate exception frame storage ID `" + region.frameStorageId + "`"), region.source);
			else
				storageIds.set(region.frameStorageId, true);
		}
		return result;
	}

	static function functionHasRuntimeUnwind(fn:HxcIRFunction):Bool {
		for (block in fn.blocks)
			if (block.terminator != null)
				switch block.terminator.kind {
					case IRTThrow(_, {target: IRFTUnwind}):
						return true;
					case _:
				}
		return false;
	}

	/** Pair each runtime cleanup record with one existing semantic release action. */
	function validateExceptionCleanups(fn:HxcIRFunction, path:String, locals:Map<String, HxcIRLocal>,
			regions:Map<String, HxcIRCleanupRegion>):Map<String, HxcIRExceptionCleanup> {
		final result:Map<String, HxcIRExceptionCleanup> = [];
		final storageIds:Map<String, Bool> = [];
		final exceptionRegions = fn.exceptionRegions == null ? [] : fn.exceptionRegions;
		for (region in exceptionRegions)
			storageIds.set(region.frameStorageId, true);
		final cleanups = fn.exceptionCleanups == null ? [] : fn.exceptionCleanups;
		for (index => cleanup in cleanups) {
			final cleanupPath = ("" + path + ".exceptionCleanup:" + index + ":" + cleanup.id);
			validateStableId(cleanup.id, '$cleanupPath.id', cleanup.source);
			validateStableId(cleanup.storageId, '$cleanupPath.storageId', cleanup.source);
			validateStableId(cleanup.actionId, '$cleanupPath.actionId', cleanup.source);
			validateSpan(cleanup.source, '$cleanupPath.source');
			validateStableCleanupPlace(cleanup.place, cleanupPath, cleanup.source, locals);
			validateImplementation(cleanup.implementation, '$cleanupPath.implementation', cleanup.source);
			if (result.exists(cleanup.id))
				add(cleanupPath, ("duplicate exception cleanup ID `" + cleanup.id + "`"), cleanup.source);
			else
				result.set(cleanup.id, cleanup);
			if (storageIds.exists(cleanup.storageId))
				add(cleanupPath, ("duplicate exception frame or cleanup storage ID `" + cleanup.storageId + "`"), cleanup.source);
			else
				storageIds.set(cleanup.storageId, true);

			var matched = false;
			for (region in regions)
				for (action in region.actions)
					if (action.id == cleanup.actionId)
						switch action.kind {
							case IRCARelease(place, implementation)
								if (placeKey(place) == placeKey(cleanup.place)
									&& implementationKey(implementation) == implementationKey(cleanup.implementation)):
								matched = true;
							case _:
						}
			if (!matched)
				add(cleanupPath, ("exception cleanup `" + cleanup.id + "` has no matching semantic release action `" + cleanup.actionId + "`"), cleanup.source);
		}
		return result;
	}

	/** Make every declared runtime frame and cleanup observable in semantic IR. */
	function validateExceptionProtocol(fn:HxcIRFunction, path:String, regions:Map<String, HxcIRExceptionRegion>,
			cleanups:Map<String, HxcIRExceptionCleanup>):Void {
		final framePushes:Map<String, Int> = [];
		final frameSetjmps:Map<String, Int> = [];
		final framePayloads:Map<String, Int> = [];
		final framePops:Map<String, Int> = [];
		final cleanupPushes:Map<String, Int> = [];
		final cleanupCompletions:Map<String, Int> = [];
		final thrownActions:Map<String, Bool> = [];
		var operationCount = 0;
		function increment(counts:Map<String, Int>, id:String):Void {
			final count = counts.get(id);
			counts.set(id, count == null ? 1 : count + 1);
		}
		for (block in fn.blocks)
			for (instruction in block.instructions)
				switch instruction.kind {
					case IRIOException(operation):
						operationCount++;
						switch operation {
							case IREFramePush(id): increment(framePushes, id);
							case IREFrameSetJmp(id): increment(frameSetjmps, id);
							case IREFramePayload(id): increment(framePayloads, id);
							case IREFramePop(id): increment(framePops, id);
							case IRECleanupPush(id): increment(cleanupPushes, id);
							case IRECleanupRun(id) | IRECleanupDiscard(id): increment(cleanupCompletions, id);
						}
					case _:
				}
		for (block in fn.blocks)
			if (block.terminator != null)
				switch block.terminator.kind {
					case IRTThrow(_, {cleanup: steps}):
						for (step in steps)
							thrownActions.set(step.actionId, true);
					case _:
				}
		if (operationCount > 0 && fn.exceptionStrategy != IRESContainedRuntime)
			add('$path.exceptionStrategy', "exception operations require the contained-runtime strategy", fn.source);
		for (id => region in regions) {
			if (framePushes.get(id) != 1)
				add('$path.exceptionRegion:$id', 'exception region `$id` requires exactly one frame push', region.source);
			if (frameSetjmps.get(id) != 1)
				add('$path.exceptionRegion:$id', 'exception region `$id` requires exactly one setjmp', region.source);
			if (framePayloads.get(id) != 1)
				add('$path.exceptionRegion:$id', 'exception region `$id` requires exactly one payload take', region.source);
			final popCount = framePops.get(id);
			if (popCount == null || popCount == 0)
				add('$path.exceptionRegion:$id', 'exception region `$id` requires at least one frame pop', region.source);
		}
		for (id => cleanup in cleanups) {
			if (cleanupPushes.get(id) != 1)
				add('$path.exceptionCleanup:$id', 'exception cleanup `$id` requires exactly one push', cleanup.source);
			final completionCount = cleanupCompletions.get(id);
			if ((completionCount == null || completionCount == 0) && !thrownActions.exists(cleanup.actionId))
				add('$path.exceptionCleanup:$id', 'exception cleanup `$id` requires a normal run or ownership-transfer discard', cleanup.source);
		}
	}

	/**
		Prove that a cross-function span is a read-only view of its receiver.

		The declaration alone is not trusted. The one return must name an
		`IRIOBorrowSpan` result whose fixed-array place is an immediate field of
		the declared receiver. This rejects local-array returns and fabricated
		call annotations before the C ABI grows a pointer and length parameter.
	**/
	function validateBorrowedSpanReturn(fn:HxcIRFunction, path:String, parameters:Map<String, HxcIRParameter>,
			valueSites:Map<String, HxcIRInstructionSite>):Void {
		final contract = fn.borrowedSpanReturn;
		if (contract == null) {
			switch fn.returnType {
				case IRTSpan(_, _):
					add('$path.borrowedSpanReturn', "a span return requires an explicit validated receiver-field contract", fn.source);
				case _:
			}
			return;
		}
		final receiverId = switch contract {
			case IRBSRReceiverField(parameterId): parameterId;
		};
		final receiver = parameters.get(receiverId);
		if (receiver == null) {
			add('$path.borrowedSpanReturn', 'receiver-field span contract names unknown parameter `$receiverId`', fn.source);
		} else {
			if (!ownsBorrowedSpanReceiver(fn, receiverId))
				add('$path.borrowedSpanReturn', 'receiver-field span contract requires caller-borrowed or directly rooted class parameter `$receiverId`',
					receiver.source);
			if (!isConcreteClassReference(receiver.type))
				add('$path.borrowedSpanReturn', 'receiver-field span contract parameter `$receiverId` is not a concrete class reference', receiver.source);
		}
		switch fn.returnType {
			case IRTSpan(_, false):
			case IRTSpan(_, true):
				add('$path.borrowedSpanReturn', "receiver-field span returns must be read-only", fn.source);
			case _:
				add('$path.borrowedSpanReturn', "receiver-field span contract requires a ConstSpan return", fn.source);
		}
		switch fn.failureConvention {
			case IRFCInfallible:
			case IRFCStatus(_):
				add('$path.borrowedSpanReturn', "receiver-field span returns must be infallible", fn.source);
		}

		var returnCount = 0;
		for (block in fn.blocks) {
			if (block.terminator == null)
				continue;
			switch block.terminator.kind {
				case IRTReturn(valueId, _):
					returnCount++;
					if (valueId == null) {
						add(("" + path + ".block:" + block.id + ".terminator"), "receiver-field span return omits its value", block.terminator.source);
						continue;
					}
					final site = valueSites.get(valueId);
					if (site == null) {
						add(("" + path + ".block:" + block.id + ".terminator"), "receiver-field span return is not produced by a checked borrow instruction",
							block.terminator.source);
						continue;
					}
					switch site.instruction.kind {
						case IRIOBorrowSpan(sourceArray):
							if (!isImmediateReceiverField(sourceArray,
								receiverId)) add(("" + path + ".block:" + block.id + ".terminator"),
									'receiver-field span return must borrow an immediate fixed-array field of `$receiverId`', site.instruction.source);
						case _:
							add(("" + path + ".block:" + block.id + ".terminator"),
								"receiver-field span return is not produced by the checked fixed-array borrow operation", site.instruction.source);
					}
				case _:
			}
		}
		if (returnCount != 1)
			add('$path.borrowedSpanReturn', 'receiver-field span function must have exactly one return; found $returnCount', fn.source);
	}

	/**
	 * Prove the receiver storage outlives its returned call-bounded view.
	 *
	 * A stack-owned class arrives through the explicit borrowed-parameter list.
	 * A collector-managed class instead has an exact empty-projection root for
	 * its pointer. Both keep the same immediate receiver field alive while the
	 * caller consumes the read-only span; neither permits the span to escape.
	 */
	static function ownsBorrowedSpanReceiver(fn:HxcIRFunction, receiverId:String):Bool {
		if (fn.borrowedClassParameterIds.indexOf(receiverId) != -1)
			return true;
		final roots = fn.managedRoots;
		if (roots == null)
			return false;
		for (root in roots)
			if (root.valueId == receiverId && root.projections.length == 0)
				return true;
		return false;
	}

	static function isImmediateReceiverField(place:HxcIRPlace, receiverId:String):Bool {
		return switch place {
			case IRPField(IRPDereference(pointerValueId), _): pointerValueId == receiverId;
			case _: false;
		};
	}

	/**
		Prove that every function root names one exact collector-managed value.

		Block parameters are deliberately rejected in schema 28. Their value changes
		on incoming edges, so they need an edge-owned root update rather than the
		simpler "store immediately after definition" rule used for parameters and
		instruction results.
	**/
	function validateManagedRoots(fn:HxcIRFunction, path:String, values:Map<String, HxcIRTypeRef>, parameters:Map<String, HxcIRParameter>,
			valueSites:Map<String, HxcIRInstructionSite>, blockParameterIds:Map<String, Bool>):Void {
		if (fn.managedRoots == null) {
			add('$path.managedRoots', "function has no explicit managed-root plan for schema 28", fn.source);
			return;
		}
		final rootIds:Map<String, Bool> = [];
		final rootedPaths:Map<String, Bool> = [];
		// Only rooted values need retained keys. Other values keep their single
		// completeness traversal below without allocating a membership index.
		final expectedByValue:Map<String, HxcIRExpectedManagedRootPaths> = [];
		function expectedPaths(valueId:String, type:HxcIRTypeRef):HxcIRExpectedManagedRootPaths {
			var expected = expectedByValue.get(valueId);
			if (expected == null) {
				final ordered = managedRootPaths.collect(type).map(HxcIRManagedRootPaths.key);
				final membership:Map<String, Bool> = [];
				for (key in ordered)
					membership.set(key, true);
				expected = {ordered: ordered, membership: membership};
				expectedByValue.set(valueId, expected);
			}
			return expected;
		}
		for (index => root in fn.managedRoots) {
			final rootPath = ("" + path + ".managedRoot:" + index + ":" + root.id);
			validateStableId(root.id, '$rootPath.id', root.source);
			validateStableId(root.valueId, '$rootPath.valueId', root.source);
			validateSpan(root.source, '$rootPath.source');
			if (rootIds.exists(root.id))
				add(rootPath, ("duplicate managed root ID `" + root.id + "`"), root.source);
			else
				rootIds.set(root.id, true);
			final type = values.get(root.valueId);
			if (type == null) {
				add(rootPath, ("managed root `" + root.id + "` names unknown value `" + root.valueId + "`"), root.source);
				continue;
			}
			if (blockParameterIds.exists(root.valueId)) {
				add(rootPath, ("managed block parameter `" + root.valueId + "` requires edge-owned root updates"), root.source);
				continue;
			}
			if (!parameters.exists(root.valueId) && !valueSites.exists(root.valueId)) {
				add(rootPath, ("managed root `" + root.id + "` must name a function parameter or instruction result"), root.source);
			}
			final projectionKey = HxcIRManagedRootPaths.key(root.projections);
			final completeKey = root.valueId + "|" + projectionKey;
			if (rootedPaths.exists(completeKey))
				add(rootPath, ("managed value `" + root.valueId + "` repeats root path `" + projectionKey + "`"), root.source);
			else
				rootedPaths.set(completeKey, true);
			if (!expectedPaths(root.valueId, type).membership.exists(projectionKey))
				add(rootPath, ("managed root `" + root.id + "` has invalid path `" + projectionKey + "` for `" + (typeKey(type)) + "`"), root.source);
		}
		for (valueId => type in values) {
			if (blockParameterIds.exists(valueId)) {
				if (managedRootPaths.collect(type).length > 0)
					add('$path.managedRoots', 'managed block parameter `$valueId` requires edge-owned root updates', fn.source);
				continue;
			}
			final known = expectedByValue.get(valueId);
			if (known != null) {
				for (projectionKey in known.ordered)
					if (!rootedPaths.exists(valueId + "|" + projectionKey))
						add('$path.managedRoots', 'managed value `$valueId` is missing exact root path `$projectionKey`', fn.source);
				continue;
			}
			for (expected in managedRootPaths.collect(type)) {
				final projectionKey = HxcIRManagedRootPaths.key(expected);
				if (!rootedPaths.exists(valueId + "|" + projectionKey))
					add('$path.managedRoots', 'managed value `$valueId` is missing exact root path `$projectionKey`', fn.source);
			}
		}
	}

	/**
		Check a recorded `collectionFree` answer instead of trusting it.

		A wrong `true` would remove the root frame of a function that allocates,
		and the collector could then free an object still in use. Every operation
		is classified again, and a direct call needs a marked target.
	**/
	function validateCollectionFree(fn:HxcIRFunction, path:String):Void {
		if (fn.collectionFree != true)
			return;
		final obstacle = collectionEffects.obstacle(fn, id -> {
			final target = functions.get(id);
			return target != null && target.collectionFree == true;
		});
		if (obstacle != null)
			add('$path.collectionFree', "function is marked collection-free, but " + obstacle.reason, obstacle.source);
	}

	/**
		Check every `afterLastCollection` mark instead of trusting it.

		A wrong mark would leave a reference out of the C root frame while a
		collection can still free its object. The answer is computed again from the
		operations and block edges of this function, with the same proof for direct
		calls as `validateCollectionFree`. `graph` must describe `fn` as it is now.
	**/
	function validateLateRoots(fn:HxcIRFunction, path:String, graph:HxcIRBlockGraph):Void {
		final roots = fn.managedRoots;
		if (roots == null || !Lambda.exists(roots, root -> root.afterLastCollection == true))
			return;
		final late = collectionEffects.resultsAfterLastCollection(fn, graph, id -> {
			final target = functions.get(id);
			return target != null && target.collectionFree == true;
		});
		for (index => root in roots)
			if (root.afterLastCollection == true && !late.exists(root.valueId))
				add(""
					+ path
					+ ".managedRoot:"
					+ index
					+ ":"
					+ root.id,
					"managed root `"
					+ root.id
					+ "` is marked as defined after the last possible collection, but a collection can still follow `"
					+ root.valueId
					+ "`",
					root.source);
	}

	/**
		Prove that each mutable C-string pointer exists for exactly one native call.

		The runtime operation exposes storage owned by a managed `Bytes` value; it
		does not create a new owner. Therefore the result may not enter a local,
		control-flow edge, return, indirect call, or second native call. This
		whole-function check is independent of source syntax, so a malformed or
		hand-built HxcIR program cannot bypass the call-scoped lifetime.
	**/
	function validateCallScopedCStringBuffers(fn:HxcIRFunction, path:String, values:Map<String, HxcIRTypeRef>, valueSites:Map<String, HxcIRInstructionSite>,
			blockParameterIds:Map<String, Bool>):Void {
		final evidenceByValue:Map<String, HxcIRCallScopedCStringEvidence> = [];
		for (valueId => type in values) {
			if (type != IRTCallScopedCString && type != IRTMutableCStringBuffer)
				continue;
			final mutable = type == IRTMutableCStringBuffer;
			final label = mutable ? "mutable C-string buffer" : "immutable C-string";
			final valuePath = mutable ? '$path.mutableCStringBuffer:$valueId' : '$path.callScopedCString:$valueId';
			if (blockParameterIds.exists(valueId))
				add(valuePath, 'a call-scoped $label cannot cross a block edge', fn.source);
			final origin = valueSites.get(valueId);
			if (origin == null) {
				add(valuePath, 'a call-scoped $label has no checked borrow producer', fn.source);
				continue;
			}
			final preparedOrigin:Null<Bool> = switch origin.instruction.kind {
				case IRIOCall({
					dispatch: IRCDRuntime("bytes", "borrow-mutable-cstring"),
					arguments: [_],
					returnType: IRTMutableCStringBuffer
				}): false;
				case IRIOCall({
					dispatch: IRCDRuntime("string", "borrow-cstring"),
					arguments: [_],
					returnType: IRTCallScopedCString
				}): false;
				case IRIOCall({
					dispatch: IRCDRuntime("string", "prepare-cstring"),
					arguments: [_],
					returnType: IRTCallScopedCString
				}): true;
				case _: null;
			};
			if (preparedOrigin == null)
				add(valuePath, 'a call-scoped $label must originate at its checked borrow operation', origin.instruction.source);
			evidenceByValue.set(valueId, {
				label: label,
				valuePath: valuePath,
				origin: origin,
				preparedOrigin: preparedOrigin,
				nativeUses: 0,
				disposeUses: 0,
				nativeInstructionIndex: -1,
				disposeInstructionIndex: -1
			});
		}
		if (!evidenceByValue.keys().hasNext())
			return;
		callScopedFunctions++;
		for (_ in evidenceByValue)
			callScopedValues++;
		for (block in fn.blocks) {
			for (instructionIndex => instruction in block.instructions) {
				callScopedInstructionVisits++;
				switch instruction.kind {
					case IRIOCall(call):
						for (index => argument in call.arguments) {
							final evidence = evidenceByValue.get(argument);
							if (evidence == null)
								continue;
							switch call.dispatch {
								case IRCDNative(_):
									evidence.nativeUses++;
									evidence.nativeInstructionIndex = instructionIndex;
									if (block.id != evidence.origin.block.id) add(evidence.valuePath,
										"the native consumer must remain in the borrow producer's basic block", instruction.source);
								case IRCDRuntime("string", "dispose-cstring") if (evidence.preparedOrigin == true):
									evidence.disposeUses++;
									evidence.disposeInstructionIndex = instructionIndex;
									if (block.id != evidence.origin.block.id) add(evidence.valuePath,
										"the temporary disposer must remain in the prepare producer's basic block", instruction.source);
								case _:
									add(evidence.valuePath, "call-scoped " + evidence.label + " escapes through a non-native call argument " + index,
										instruction.source);
							}
						}
						for (dispatchUse in HxcIRUseDef.dispatchValueUses(call.dispatch)) {
							final evidence = evidenceByValue.get(dispatchUse);
							if (evidence != null)
								add(evidence.valuePath, "call-scoped " + evidence.label + " cannot be a dispatch receiver or callable", instruction.source);
						}
						if (call.failure != null)
							for (argument in call.failure.arguments) {
								final evidence = evidenceByValue.get(argument);
								if (evidence != null)
									add(evidence.valuePath, "call-scoped " + evidence.label + " cannot enter a failure edge", instruction.source);
							}
					case other:
						for (use in HxcIRUseDef.nonCallInstructionValueUses(other)) {
							final evidence = evidenceByValue.get(use);
							if (evidence != null)
								add(evidence.valuePath, "call-scoped " + evidence.label + " escapes through another HxcIR operation", instruction.source);
						}
				}
			}
			if (block.terminator != null) {
				callScopedTerminatorVisits++;
				for (use in HxcIRUseDef.terminatorValueUses(block.terminator.kind)) {
					final evidence = evidenceByValue.get(use);
					if (evidence != null)
						add(evidence.valuePath, "call-scoped " + evidence.label + " escapes through control flow or return", block.terminator.source);
				}
			}
		}
		for (evidence in evidenceByValue) {
			final source = evidence.origin.instruction.source;
			if (evidence.nativeUses != 1)
				add(evidence.valuePath, "call-scoped " + evidence.label + " requires exactly one direct native consumer; found " + evidence.nativeUses, source);
			if (evidence.preparedOrigin == true) {
				if (evidence.disposeUses != 1)
					add(evidence.valuePath, "a prepared call-scoped "
						+ evidence.label
						+ " requires exactly one disposer; found "
						+ evidence.disposeUses,
						source);
				if (evidence.nativeInstructionIndex < 0 || evidence.disposeInstructionIndex <= evidence.nativeInstructionIndex)
					add(evidence.valuePath, "a prepared call-scoped immutable C string must be disposed after its native consumer", source);
			} else if (evidence.disposeUses != 0) {
				add(evidence.valuePath, "a zero-copy borrowed C string must not use the temporary disposer", source);
			}
		}
	}

	static function atomicInstructionOperandValueUses(operation:HxcIRAtomicInstruction):Array<String>
		return switch operation {
			case IRALoad(_, _): [];
			case IRAInitialize(_, valueId) | IRAStore(_, valueId, _) | IRAExchange(_, valueId, _) | IRAFetchAdd(_, valueId, _) | IRAFetchSub(_, valueId, _) |
				IRAFetchAnd(_, valueId, _) | IRAFetchOr(_, valueId, _) | IRAFetchXor(_, valueId, _): [valueId];
			case IRACompareExchange(_, expectedValueId, replacementValueId, _, _): [expectedValueId, replacementValueId];
		};

	static function atomicInstructionPlace(operation:HxcIRAtomicInstruction):HxcIRPlace
		return switch operation {
			case IRAInitialize(place, _) | IRALoad(place, _) | IRAStore(place, _, _) | IRAExchange(place, _, _) | IRACompareExchange(place, _, _, _, _) |
				IRAFetchAdd(place, _, _) | IRAFetchSub(place, _, _) | IRAFetchAnd(place, _, _) | IRAFetchOr(place, _, _) | IRAFetchXor(place, _, _): place;
		};

	/**
		Tell whether a conversion only makes a known object reference nullable.

		A constructor receives a non-null `self`, but a method call wants the nullable
		reference type. The result still names the object. A check after it would
		compare the address of an embedded base object with `NULL`, which C compilers
		report.
	**/
	static function keepsKnownObject(kind:HxcIRConversionKind, targetType:HxcIRTypeRef):Bool
		return kind == IRCNullableInject && targetType.match(IRTPointer(IRTInstance(_), true));

	/**
		Find bounds and null checks that dominate later control-flow blocks.

		A check in a predecessor remains valid because HxcIR values are immutable;
		whole fixed-array/span assignment is also forbidden. Checks in a block with
		an instruction-level failure jump are kept local: that jump could leave before
		a later check, so block-level dominance alone would not be a sufficient proof.
	**/
	function buildDominanceProofs(fn:HxcIRFunction):HxcIRDominanceProofs {
		final controlFlow = new HxcIRControlFlowAnalysis().analyze(fn);
		final proofsByBlock:Map<String, Map<String, Bool>> = [];
		final nullProofsByBlock:Map<String, Map<String, Bool>> = [];
		for (block in fn.blocks) {
			final proofs:Map<String, Bool> = [];
			final nullProofs:Map<String, Bool> = [];
			if (!controlFlow.hasInstructionFailureJump(block.id)) {
				for (instruction in block.instructions) {
					switch instruction.kind {
						case IRIOBoundsCheck(collection, indexValueId, _):
							final key = collectionProofKey(collection, indexValueId);
							if (key != null)
								proofs.set(key, true);
						case IRIONullCheck(valueId, _):
							nullProofs.set(valueId, true);
						case IRIOConvert(_, kind, targetType, _, _):
							if (instruction.result != null && keepsKnownObject(kind, targetType))
								nullProofs.set(knownObjectProofKey(instruction.result.id), true);
						case IRIOInitialize(IRPLocal(localId), valueId, _, _) | IRIOStore(IRPLocal(localId), valueId):
							final key = nonNullLocalProofKey(localId);
							if (nullProofs.exists(valueId))
								nullProofs.set(key, true);
							else
								nullProofs.remove(key);
						case IRIODefaultInitialize(IRPLocal(localId), _, _):
							nullProofs.remove(nonNullLocalProofKey(localId));
						case _:
					}
				}
			}
			proofsByBlock.set(block.id, proofs);
			nullProofsByBlock.set(block.id, nullProofs);
		}
		// One shared exposure and identity scan serves all three analyses.
		final exposure = new HxcIRLocalExposure(fn, controlFlow.graph);
		return {
			controlFlow: controlFlow,
			proofsByBlock: proofsByBlock,
			nullProofsByBlock: nullProofsByBlock,
			ownedChildren: new HxcIROwnedChildFlow(controlFlow, exposure),
			savedPredicates: new HxcIRSavedPredicateFlow(controlFlow, exposure),
			checkedLocals: new HxcIRCheckedLocalProofs(exposure)
		};
	}

	function validateParameter(parameter:HxcIRParameter, path:String):Void {
		validateStableId(parameter.id, '$path.id', parameter.source);
		validateSpan(parameter.source, '$path.source');
		validateTypeRef(parameter.type, '$path.type', parameter.source, false);
	}

	function indexValue(index:Map<String, HxcIRTypeRef>, id:String, type:HxcIRTypeRef, path:String, source:HxcSourceSpan):Void {
		if (index.exists(id)) {
			add(path, 'duplicate immutable value ID `$id`', source);
		} else {
			index.set(id, type);
		}
	}

	function validateCleanupRegions(fn:HxcIRFunction, functionPath:String, locals:Map<String, HxcIRLocal>, blocks:Map<String, HxcIRBlock>,
			regions:Map<String, HxcIRCleanupRegion>):Void {
		final noValues:Map<String, HxcIRTypeRef> = [];
		for (region in sorted(fn.cleanupRegions, item -> item.id)) {
			final path = ("" + functionPath + ".cleanup:" + region.id);
			if (region.parentId != null && !regions.exists(region.parentId)) {
				add(path, ("cleanup region `" + region.id + "` has unknown parent `" + region.parentId + "`"), region.source);
			}
			final actionIds:Map<String, Bool> = [];
			for (index => action in region.actions) {
				final actionPath = ("" + path + ".action:" + index + ":" + action.id);
				validateStableId(action.id, '$actionPath.id', action.source);
				validateSpan(action.source, '$actionPath.source');
				if (actionIds.exists(action.id)) {
					add(actionPath, ("duplicate cleanup action ID `" + action.id + "` in region `" + region.id + "`"), action.source);
				} else {
					actionIds.set(action.id, true);
				}
				switch action.kind {
					case IRCADestroy(place, from, to):
						validateStableCleanupPlace(place, actionPath, action.source, locals);
						validateTransition(from, to, '$actionPath.transition', action.source);
						if (to != IRISDestroyed) {
							add(actionPath, "destroy cleanup must end in destroyed state", action.source);
						}
					case IRCARelease(place, implementation):
						validateStableCleanupPlace(place, actionPath, action.source, locals);
						validateImplementation(implementation, '$actionPath.implementation', action.source);
						if (isArrayRuntimeImplementation(implementation)
							&& managedArrayElement(knownPlaceType(place, noValues, locals)) == null)
							add(actionPath, "array release cleanup requires a managed Array place", action.source);
						if (isStringMapRuntimeImplementation(implementation)
							&& managedStringMapValue(knownPlaceType(place, noValues, locals)) == null)
							add(actionPath, "StringMap release cleanup requires a managed Map<String, V> place", action.source);
						if (isIteratorRuntimeImplementation(implementation)
							&& managedIteratorElement(knownPlaceType(place, noValues, locals)) == null)
							add(actionPath, "Iterator release cleanup requires a managed Iterator<E> place", action.source);
						if (isIntMapRuntimeImplementation(implementation) && !isManagedIntBoolMap(knownPlaceType(place, noValues, locals)))
							add(actionPath, "IntMap release cleanup requires a managed Map<Int, Bool> place", action.source);
						if (isBytesRuntimeImplementation(implementation) && !isManagedBytes(knownPlaceType(place, noValues, locals)))
							add(actionPath, "bytes release cleanup requires a managed Bytes place", action.source);
						if (isStringRuntimeImplementation(implementation) && knownPlaceType(place, noValues, locals) != IRTManagedString)
							add(actionPath, "String release cleanup requires a managed String place", action.source);
						switch implementation {
							case IRIProgramLocal(helperId):
								if (StringTools.startsWith(helperId, "array-element-lifecycle:")) {
									final expectedInstanceId = arrayElementDestroyInstanceId(helperId);
									if (expectedInstanceId == null) {
										add(actionPath, "Array element release cleanup has a malformed typed destroy plan", action.source);
									} else
										switch knownPlaceType(place, noValues, locals) {
											case IRTInstance(instanceId) if (instanceId == expectedInstanceId):
											case _:
												add(actionPath, "Array element destroy plan and cleanup place type differ", action.source);
										}
								} else if (StringTools.startsWith(helperId, "enum-lifecycle:")) {
									final expectedInstanceId = enumArrayLifecycleInstanceId(helperId, "destroy");
									if (expectedInstanceId == null) {
										add(actionPath, "managed enum release cleanup has a malformed typed destroy plan", action.source);
									} else
										switch knownPlaceType(place, noValues, locals) {
											case IRTInstance(instanceId) if (instanceId == expectedInstanceId):
											case _:
												add(actionPath, "managed enum destroy plan and cleanup place type differ", action.source);
										}
								} else if (StringTools.startsWith(helperId, "aggregate-lifecycle:")) {
									final expectedInstanceId = aggregateLifecycleInstanceId(helperId, "destroy");
									if (expectedInstanceId == null) {
										add(actionPath, "managed record release cleanup has a malformed typed destroy plan", action.source);
									} else
										switch knownPlaceType(place, noValues, locals) {
											case IRTInstance(instanceId) if (instanceId == expectedInstanceId):
											case _:
												add(actionPath, "managed record destroy plan and cleanup place type differ", action.source);
										}
								} else if (StringTools.startsWith(helperId, "optional-lifecycle:")) {
									final placeType = knownPlaceType(place, noValues, locals);
									if (optionalLifecyclePlanId(helperId, "destroy") == null) {
										add(actionPath, "managed optional release cleanup has a malformed typed destroy plan", action.source);
									} else if (!isTaggedOptionalType(placeType)) {
										add(actionPath, "managed optional destroy plan requires a tagged optional place", action.source);
									} else {
										final mismatch = optionalLifecyclePayloadMismatch(helperId, "destroy", placeType);
										if (mismatch != null)
											add(actionPath, mismatch, action.source);
									}
								}
							case _:
						}
					case IRCADeallocate(place, implementation):
						validateStableCleanupPlace(place, actionPath, action.source, locals);
						validateImplementation(implementation, '$actionPath.implementation', action.source);
					case IRCAFinally(blockId):
						if (!blocks.exists(blockId)) {
							add(actionPath, 'finally cleanup refers to unknown block `$blockId`', action.source);
						}
				}
			}
		}

		for (region in sorted(fn.cleanupRegions, item -> item.id)) {
			final seen:Map<String, Bool> = [];
			var current:Null<HxcIRCleanupRegion> = region;
			while (current != null) {
				if (seen.exists(current.id)) {
					add(("" + functionPath + ".cleanup:" + region.id), ("cleanup parent cycle reaches `" + current.id + "`"), region.source);
					break;
				}
				seen.set(current.id, true);
				current = current.parentId == null ? null : regions.get(current.parentId);
			}
		}
	}

	/** Extract the exact element instance named by a program-local destroy plan. */
	static function arrayElementDestroyInstanceId(helperId:String):Null<String> {
		final prefix = "array-element-lifecycle:";
		final suffix = ":destroy";
		if (!StringTools.startsWith(helperId, prefix) || !StringTools.endsWith(helperId, suffix))
			return null;
		final result = helperId.substring(prefix.length, helperId.length - suffix.length);
		return result == "" ? null : result;
	}

	/** Extract the enum instance named by a typed managed-Array lifecycle plan. */
	static function enumArrayLifecycleInstanceId(helperId:String, operation:String):Null<String> {
		final prefix = "enum-lifecycle:";
		final suffix = ':$operation';
		if (!StringTools.startsWith(helperId, prefix) || !StringTools.endsWith(helperId, suffix))
			return null;
		final result = helperId.substring(prefix.length, helperId.length - suffix.length);
		return result == "" ? null : result;
	}

	/** Require one private tagged enum; lifecycle helpers make its managed policy explicit. */
	function requireManagedTaggedEnum(type:HxcIRTypeRef, path:String, source:HxcSourceSpan):Null<String> {
		final instanceId = switch type {
			case IRTInstance(value): value;
			case _:
				add(path, "managed carrier requires one tagged enum instance", source);
				return null;
		};
		final instance = typeInstances.get(instanceId);
		final declaration = instance == null ? null : typeDeclarations.get(instance.declarationId);
		if (instance == null || declaration == null || instance.representation != IRRTagged) {
			add(path, "managed carrier requires one tagged enum instance", source);
			return null;
		}
		return switch declaration.kind {
			case IRTKTaggedUnion(_): instanceId;
			case _:
				add(path, "managed carrier requires one tagged enum instance", source);
				null;
		};
	}

	/** Match a managed carrier's retain/destroy helper to its exact enum instance. */
	function requireManagedEnumLifecycle(type:HxcIRTypeRef, selected:HxcIRImplementation, operation:String, path:String, source:HxcSourceSpan):Null<String> {
		final instanceId = requireManagedTaggedEnum(type, path, source);
		final plannedId = switch selected {
			case IRIProgramLocal(helperId): enumArrayLifecycleInstanceId(helperId, operation);
			case _:
				add(path, 'managed carrier $operation requires one program-local enum lifecycle plan', source);
				null;
		};
		if (plannedId == null)
			add(path, 'managed carrier has a malformed enum $operation plan', source);
		else if (instanceId != null && plannedId != instanceId)
			add(path, 'managed carrier enum and $operation plan differ', source);
		return instanceId == null || plannedId != instanceId ? null : instanceId;
	}

	/** Require one closed record whose generated helper owns its managed fields. */
	function requireManagedAggregate(type:HxcIRTypeRef, path:String, source:HxcSourceSpan):Null<String> {
		final instanceId = switch type {
			case IRTInstance(value): value;
			case _:
				add(path, "managed carrier requires one closed-record instance", source);
				return null;
		};
		final instance = typeInstances.get(instanceId);
		final declaration = instance == null ? null : typeDeclarations.get(instance.declarationId);
		if (instance == null || declaration == null || instance.representation != IRRDirect) {
			add(path, "managed carrier requires one direct closed-record instance", source);
			return null;
		}
		return switch declaration.kind {
			case IRTKAggregate(_): instanceId;
			case _:
				add(path, "managed carrier requires one closed-record instance", source);
				null;
		};
	}

	/** Match a managed carrier's retain/destroy helper to its exact record. */
	function requireManagedAggregateLifecycle(type:HxcIRTypeRef, selected:HxcIRImplementation, operation:String, path:String,
			source:HxcSourceSpan):Null<String> {
		final instanceId = requireManagedAggregate(type, path, source);
		final plannedId = switch selected {
			case IRIProgramLocal(helperId): aggregateLifecycleInstanceId(helperId, operation);
			case _:
				add(path, 'managed record carrier $operation requires one program-local record lifecycle plan', source);
				null;
		};
		if (plannedId == null)
			add(path, 'managed record carrier has a malformed $operation plan', source);
		else if (instanceId != null && plannedId != instanceId)
			add(path, 'managed record carrier and $operation plan differ', source);
		return instanceId == null || plannedId != instanceId ? null : instanceId;
	}

	/**
	 * Match a join carrier with the lifecycle implementation for its exact type.
	 *
	 * Managed Strings, ordinary Haxe Arrays, and Bytes use their matching runtime
	 * retain/release operations. Closed records and tagged enums instead use
	 * generated, type-specific lifecycle helpers because their managed fields or
	 * active payload decide what must be retained or destroyed. Keeping this
	 * check at the HxcIR boundary prevents a generic-looking carrier from
	 * pairing a value with the wrong ownership protocol.
	 */
	function requireManagedCarrierLifecycle(type:HxcIRTypeRef, selected:HxcIRImplementation, operation:String, path:String, source:HxcSourceSpan):Bool {
		if (type == IRTManagedString) {
			if (!isStringRuntimeImplementation(selected)) {
				add(path, 'managed String carrier $operation requires the string runtime lifecycle', source);
				return false;
			}
			return true;
		}
		if (isReferenceCountedArray(type)) {
			if (!isArrayRuntimeImplementation(selected)) {
				add(path, 'managed Array carrier $operation requires the array runtime lifecycle', source);
				return false;
			}
			return true;
		}
		if (isManagedArrayReference(type)) {
			add(path, 'collector-backed Array cannot use the retain/release managed-carrier lifecycle', source);
			return false;
		}
		if (isManagedBytes(type)) {
			if (!isBytesRuntimeImplementation(selected)) {
				add(path, 'managed Bytes carrier $operation requires the bytes runtime lifecycle', source);
				return false;
			}
			return true;
		}
		if (managedIteratorElement(type) != null) {
			if (!isIteratorRuntimeImplementation(selected)) {
				add(path, 'managed Iterator carrier $operation requires the iterator runtime lifecycle', source);
				return false;
			}
			return true;
		}
		final aggregateId = switch selected {
			case IRIProgramLocal(helperId): aggregateLifecycleInstanceId(helperId, operation);
			case _: null;
		};
		if (aggregateId != null)
			return requireManagedAggregateLifecycle(type, selected, operation, path, source) != null;
		return requireManagedEnumLifecycle(type, selected, operation, path, source) != null;
	}

	/** Require a type that the managed join-carrier protocol currently owns. */
	function requireManagedCarrierType(type:HxcIRTypeRef, path:String, source:HxcSourceSpan):Bool {
		if (type == IRTManagedString)
			return true;
		if (isReferenceCountedArray(type))
			return true;
		if (isManagedArrayReference(type)) {
			add(path, "collector-backed Array cannot use the retain/release managed-carrier lifecycle", source);
			return false;
		}
		if (isManagedBytes(type))
			return true;
		if (managedIteratorElement(type) != null)
			return true;
		final instanceId = switch type {
			case IRTInstance(value): value;
			case _: null;
		};
		if (instanceId != null) {
			final instance = typeInstances.get(instanceId);
			final declaration = instance == null ? null : typeDeclarations.get(instance.declarationId);
			if (instance != null && declaration != null && instance.representation == IRRDirect)
				switch declaration.kind {
					case IRTKAggregate(_):
						return true;
					case _:
				}
		}
		return requireManagedTaggedEnum(type, path, source) != null;
	}

	/** Extract the closed-record instance named by a typed ownership plan. */
	static function aggregateLifecycleInstanceId(helperId:String, operation:String):Null<String> {
		final prefix = "aggregate-lifecycle:";
		final suffix = ':$operation';
		if (!StringTools.startsWith(helperId, prefix) || !StringTools.endsWith(helperId, suffix))
			return null;
		final result = helperId.substring(prefix.length, helperId.length - suffix.length);
		return result == "" ? null : result;
	}

	/** Extract the representation plan named by one tagged-optional helper. */
	static function optionalLifecyclePlanId(helperId:String, operation:String):Null<String> {
		final prefix = "optional-lifecycle:";
		final suffix = ':$operation';
		if (!StringTools.startsWith(helperId, prefix) || !StringTools.endsWith(helperId, suffix))
			return null;
		final body = helperId.substring(prefix.length, helperId.length - suffix.length);
		final plan = if (StringTools.startsWith(body, "optional.")) body else {
			final separator = body.indexOf(":");
			separator < 1 ? null : body.substring(separator + 1);
		};
		return plan != null && StringTools.startsWith(plan, "optional.") && plan.length > "optional.".length ? plan : null;
	}

	/** Return an explicit managed payload family, or null for legacy direct plans. */
	static function optionalLifecycleFamily(helperId:String, operation:String):Null<String> {
		final prefix = "optional-lifecycle:";
		final suffix = ':$operation';
		if (!StringTools.startsWith(helperId, prefix) || !StringTools.endsWith(helperId, suffix))
			return null;
		final body = helperId.substring(prefix.length, helperId.length - suffix.length);
		if (StringTools.startsWith(body, "optional."))
			return null;
		final separator = body.indexOf(":");
		return separator < 1 ? null : body.substring(0, separator);
	}

	/** Reject a tagged optional paired with another payload family's helper. */
	function optionalLifecyclePayloadMismatch(helperId:String, operation:String, type:Null<HxcIRTypeRef>):Null<String> {
		final family = optionalLifecycleFamily(helperId, operation);
		final bytesPayload = switch type {
			case IRTNullable(inner, IRNTagged): isManagedBytes(inner);
			case _: false;
		};
		if (bytesPayload && family != "bytes")
			return 'managed Bytes optional $operation requires the bytes lifecycle plan';
		if (!bytesPayload && family != null)
			return 'managed optional $operation lifecycle family and payload differ';
		return null;
	}

	function validateBlock(fn:HxcIRFunction, block:HxcIRBlock, path:String, locals:Map<String, HxcIRLocal>, borrowedReferenceLocals:Map<String, Bool>,
			blocks:Map<String, HxcIRBlock>, regions:Map<String, HxcIRCleanupRegion>, exceptionRegions:Map<String, HxcIRExceptionRegion>,
			exceptionCleanups:Map<String, HxcIRExceptionCleanup>, instructionSites:Map<String, HxcIRInstructionSite>,
			valueSites:Map<String, HxcIRInstructionSite>, dominanceProofs:HxcIRDominanceProofs):Void {
		final available:Map<String, HxcIRTypeRef> = [];
		final borrowedReferenceValues:Map<String, Bool> = [];
		final returnedSpanValues:Map<String, Bool> = [];
		for (parameter in fn.parameters) {
			available.set(parameter.id, parameter.type);
		}
		for (parameterId in fn.borrowedClassParameterIds)
			borrowedReferenceValues.set(parameterId, true);
		final borrowedInterfaceParameterIds = fn.borrowedInterfaceParameterIds == null ? [] : fn.borrowedInterfaceParameterIds;
		for (parameterId in borrowedInterfaceParameterIds)
			borrowedReferenceValues.set(parameterId, true);
		final borrowedAggregateParameterIds = fn.borrowedAggregateParameterIds == null ? [] : fn.borrowedAggregateParameterIds;
		for (parameterId in borrowedAggregateParameterIds)
			borrowedReferenceValues.set(parameterId, true);
		final mutableAggregateBorrowParameterIds = fn.mutableAggregateBorrowParameterIds == null ? [] : fn.mutableAggregateBorrowParameterIds;
		for (parameterId in mutableAggregateBorrowParameterIds)
			borrowedReferenceValues.set(parameterId, true);
		for (parameter in block.parameters) {
			available.set(parameter.id, parameter.type);
		}
		final mutableAggregateBorrowValueUses:Map<String, Bool> = [];
		final mutableAggregateBorrowLocalIds = fn.mutableAggregateBorrowLocalIds == null ? [] : fn.mutableAggregateBorrowLocalIds;
		for (instruction in block.instructions)
			switch instruction.kind {
				case IRIOInitialize(IRPLocal(localId), valueId, _, _) if (mutableAggregateBorrowLocalIds.indexOf(localId) != -1):
					mutableAggregateBorrowValueUses.set(valueId, true);
				case IRIOCall({dispatch: IRCDDirect(functionId), arguments: arguments}):
					for (index => valueId in arguments)
						if (directTargetMutablyBorrowsArgument(functionId, index))
							mutableAggregateBorrowValueUses.set(valueId, true);
				case _:
			}

		final ownedChildProofs = dominanceProofs.ownedChildren.forBlock(block.id);
		final boundsProofs:Map<String, Bool> = [];
		final nullProofs:Map<String, Bool> = [];
		for (dominator in dominanceProofs.controlFlow.strictDominatorsView(block.id)) {
			final proofs = dominanceProofs.nullProofsByBlock.get(dominator);
			if (proofs != null)
				for (valueId in proofs.keys())
					nullProofs.set(valueId, true);
		}
		final checkedLocalReloads = dominanceProofs.checkedLocals.active ? dominanceProofs.checkedLocals.forBlock() : null;
		for (index => instruction in block.instructions) {
			final instructionPath = ("" + path + ".instruction:" + index + ":" + instruction.id);
			final childNullProofs = ownedChildProofs == null ? nullProofs : ownedChildProofs.forUse(instruction, nullProofs);
			final predicateNullProofs = dominanceProofs.savedPredicates.forUse(instruction, childNullProofs);
			final instructionNullProofs = checkedLocalReloads == null ? predicateNullProofs : checkedLocalReloads.forUse(instruction, predicateNullProofs);
			validateInstruction(instruction, instructionPath, block, available, locals, blocks, regions, exceptionRegions, exceptionCleanups,
				instructionSites, valueSites, boundsProofs, instructionNullProofs, dominanceProofs);
			if (checkedLocalReloads != null)
				checkedLocalReloads.observe(instruction);
			validateBorrowedReferenceInstruction(instruction, instructionPath, available, locals, borrowedReferenceValues, borrowedReferenceLocals);
			validateBorrowedSpanInstruction(instruction, instructionPath, available, locals, returnedSpanValues);
			if (ownedChildProofs != null)
				ownedChildProofs.observe(instruction, available);
			if (instruction.result != null) {
				available.set(instruction.result.id, instruction.result.type);
				if (instructionResultBorrowsReference(instruction, borrowedReferenceValues, borrowedReferenceLocals, mutableAggregateBorrowValueUses))
					borrowedReferenceValues.set(instruction.result.id, true);
				switch instruction.kind {
					case IRIOConvert(_, kind, targetType, _, _) if (keepsKnownObject(kind, targetType)):
						// Set here, because one instruction can see a temporary copy of the proofs.
						nullProofs.set(knownObjectProofKey(instruction.result.id), true);
					case IRIOBorrowSpan(_):
						returnedSpanValues.set(instruction.result.id, true);
					case IRIOCall(call) if (call.borrowedSpanReturn != null):
						returnedSpanValues.set(instruction.result.id, true);
					case _:
				}
			}
		}

		if (block.terminator == null) {
			add(path, ("basic block `" + block.id + "` has no terminator"), block.source);
			return;
		}
		validateSpan(block.terminator.source, '$path.terminator.source');
		validateBorrowedReferenceTerminator(block.terminator.kind, '$path.terminator', block.terminator.source, borrowedReferenceValues);
		validateBorrowedSpanTerminator(fn, block.terminator.kind, '$path.terminator', block.terminator.source, available);
		validateTerminator(fn, block.terminator.kind, '$path.terminator', block.terminator.source, available, blocks, regions);
	}

	/**
		Keep every borrowed span inside a checked direct-call lifetime.

		A span local may rename the pointer and length inside one function. It may
		not enter owned storage, an aggregate, a tag, or an indirect/native call.
		The narrower receiver-return value may not even initialize a span local:
		its owner relationship exists only for the immediate checked call.
		This check is intentionally based on HxcIR types, so a hand-built program
		cannot bypass the source lowerer's narrower syntax checks.
	**/
	function validateBorrowedSpanInstruction(instruction:HxcIRInstruction, path:String, available:Map<String, HxcIRTypeRef>, locals:Map<String, HxcIRLocal>,
			returnedSpanValues:Map<String, Bool>):Void {
		function isSpan(valueId:String):Bool
			return switch available.get(valueId) {
				case IRTSpan(_, _): true;
				case _: false;
			};
		function reject(valueId:String, role:String):Void {
			if (isSpan(valueId))
				add(path, 'borrowed span value `$valueId` escapes through $role', instruction.source);
		}
		switch instruction.kind {
			case IRIOStore(_, valueId):
				reject(valueId, "a store");
			case IRIOInitialize(IRPLocal(localId), valueId, _, _):
				final local = locals.get(localId);
				switch local == null ? null : local.type {
					case IRTSpan(_, _):
						if (returnedSpanValues.exists(valueId)) add(path, 'receiver-owned returned span `$valueId` cannot be retained in local `$localId`',
							instruction.source);
					case _:
						reject(valueId, "an owned initializer");
				}
			case IRIOInitialize(_, valueId, _, _):
				reject(valueId, "an initializer");
			case IRIOInitializeFixedArray(_, values, _, _):
				for (valueId in values)
					reject(valueId, "a fixed-array initializer");
			case IRIOConstructAggregate(_, fields):
				for (field in fields)
					reject(field.valueId, ("aggregate field `" + field.name + "`"));
			case IRIOZeroAggregate(_):
			case IRIOConstructInterface(_, objectValueId, _):
				reject(objectValueId, "an interface value");
			case IRIOUpcastInterface(valueId, _, _, _):
				reject(valueId, "an interface upcast");
			case IRIOConstructTag(_, tagName, payload):
				for (valueId in payload)
					reject(valueId, 'tag `$tagName` payload');
			case IRIOCall(call):
				for (index => valueId in call.arguments) {
					if (!isSpan(valueId))
						continue;
					final admitted = switch call.dispatch {
						case IRCDDirect(functionId): final target = functions.get(functionId); target != null && index < target.parameters.length && switch target.parameters[index].type {
								case IRTSpan(_, _): true;
								case _: false;
							};
						case _:
							false;
					};
					if (!admitted)
						add(path, 'borrowed span argument `$valueId` has no checked direct parameter at argument $index', instruction.source);
				}
			case IRIODynamic(operation):
				switch operation {
					case IRDBox(valueId, _): reject(valueId, "Dynamic boxing");
					case IRDBoxNull(_) | IRDBoxTypeToken(_):
					case IRDUnbox(_, _, failure) | IRDGet(_, _, failure) | IRDSet(_, _, _, failure) | IRDCall(_, _, _, failure) | IRDInvoke(_, _, _, failure):
						for (valueId in failure.arguments)
							reject(valueId, "a Dynamic failure edge");
					case IRDEqual(_, _, _) | IRDIsNull(_):
				}
			case IRIOAtomic(operation):
				for (valueId in atomicInstructionOperandValueUses(operation))
					reject(valueId, "an atomic operation");
			case IRIOException(_):
			case IRIOSequence(_) | IRIOConstant(_) | IRIOFunctionReference(_) | IRIOLoad(_) | IRIOAddress(_) | IRIOBorrowClassField(_) | IRIOBorrowSpan(_) |
				IRIOUnary(_, _, _) | IRIOBinary(_, _, _, _) | IRIOConvert(_, _, _, _, _) | IRIOProject(_, _) | IRIOMatchTag(_, _) |
				IRIOProjectTag(_, _, _, _) | IRIOAllocate(_, _, _, _) | IRIODeallocate(_, _) | IRIORetain(_, _) | IRIORelease(_, _) | IRIOTrace(_, _) |
				IRIODeclareUninitialized(_) | IRIODeclareManagedCarrier(_, _) | IRIOAcquireManagedCarrier(_, _, _) | IRIOMoveManagedCarrier(_) |
				IRIODefaultInitialize(_, _, _) | IRIOZeroInitializeFixedArray(_, _, _) | IRIOInitializeSpan(_, _, _, _) | IRIOBindVirtualTable(_, _) |
				IRIOBoundsCheck(_, _, _) | IRIONullCheck(_, _) | IRIOLifetime(_, _, _, _):
		}
	}

	/** Reject span flow across control-flow or function boundaries without the one contract. */
	function validateBorrowedSpanTerminator(fn:HxcIRFunction, kind:HxcIRTerminatorKind, path:String, source:HxcSourceSpan,
			available:Map<String, HxcIRTypeRef>):Void {
		function isSpan(valueId:String):Bool
			return switch available.get(valueId) {
				case IRTSpan(_, _): true;
				case _: false;
			};
		function rejectEdge(edge:HxcIRBlockEdge, role:String):Void {
			for (index => valueId in edge.arguments)
				if (isSpan(valueId))
					add(path, 'borrowed span value `$valueId` escapes through $role argument $index', source);
		}
		switch kind {
			case IRTJump(edge):
				rejectEdge(edge, "a jump");
			case IRTBranch(_, whenTrue, whenFalse):
				rejectEdge(whenTrue, "a branch");
				rejectEdge(whenFalse, "a branch");
			case IRTSwitch(_, cases, defaultEdge):
				for (item in cases)
					rejectEdge(item.edge, "a switch edge");
				rejectEdge(defaultEdge, "a switch edge");
			case IRTTagSwitch(_, cases, defaultEdge):
				for (item in cases)
					rejectEdge(item.edge, "a tag-switch edge");
				if (defaultEdge != null)
					rejectEdge(defaultEdge, "a tag-switch edge");
			case IRTReturn(valueId, _):
				if (valueId != null && isSpan(valueId) && fn.borrowedSpanReturn == null)
					add(path, 'borrowed span value `$valueId` escapes through an uncontracted return', source);
			case IRTThrow(valueId, edge):
				if (isSpan(valueId))
					add(path, 'borrowed span value `$valueId` escapes through a throw', source);
				for (index => argument in edge.arguments)
					if (isSpan(argument))
						add(path, 'borrowed span value `$argument` escapes through failure-edge argument $index', source);
			case IRTUnreachable:
		}
	}

	/**
		Enforce caller-owned reference contracts before C.

		A borrowed class pointer, interface pair, or mutable-record pointer refers
		to storage that this function may use during the call but may not keep.
		Scalar field mutation and interface dispatch are therefore fine. Copying
		the reference into another owner, returning it, or handing it to a callee
		without the same checked contract is not.
	**/
	function validateBorrowedReferenceInstruction(instruction:HxcIRInstruction, path:String, available:Map<String, HxcIRTypeRef>,
			locals:Map<String, HxcIRLocal>, borrowed:Map<String, Bool>, borrowedLocals:Map<String, Bool>):Void {
		function rejectValue(valueId:String, role:String):Void {
			if (borrowed.exists(valueId))
				add(path, 'borrowed reference value `$valueId` escapes through $role', instruction.source);
		}
		function rejectValues(valueIds:Array<String>, role:String):Void {
			for (index => valueId in valueIds)
				if (borrowed.exists(valueId))
					add(path, 'borrowed reference value `$valueId` escapes through $role $index', instruction.source);
		}

		switch instruction.kind {
			case IRIOStore(IRPLocal(localId), _) if (borrowedLocals.exists(localId)):
				add(path, 'borrowed reference local `$localId` cannot be reassigned', instruction.source);
			case IRIOStore(place, valueId):
				if (placeUsesMutableAggregateBorrow(place, borrowed, available)) {
					final terminalField = terminalPlaceField(place, available, locals);
					if (terminalField != null && !terminalField.mutable)
						add(path, ("store cannot change immutable field `" + terminalField.name + "` through a mutable-record borrow"), instruction.source);
				}
				rejectValue(valueId, "a store");
			case IRIOInitialize(IRPLocal(localId), valueId, _, _) if (borrowedLocals.exists(localId)):
				if (!borrowed.exists(valueId))
					add(path, 'borrowed reference local `$localId` must be initialized from a borrowed reference value', instruction.source);
			case IRIOInitialize(_, valueId, _, _):
				rejectValue(valueId, "an initializer");
			case IRIOAcquireManagedCarrier(_, valueId, _):
				// The carrier owns the counted fields of a record, but it cannot
				// keep an object alive that the record only borrows.
				rejectValue(valueId, "a managed carrier");
			case IRIOInitializeFixedArray(_, values, _, _):
				rejectValues(values, "fixed-array initializer value");
			case IRIOConstructAggregate(instanceId, fields):
				for (field in fields)
					if (borrowed.exists(field.valueId)) {
						final instance = typeInstances.get(instanceId);
						final declaration = instance == null ? null : typeDeclarations.get(instance.declarationId);
						final fieldType = switch declaration == null ? null : declaration.kind {
							case IRTKAggregate(declared):
								final match = Lambda.find(declared, candidate -> candidate.name == field.name);
								match == null ? null : match.type;
							case _: null;
						};
						if (fieldType == null || !typeContainsInterfaceReference(fieldType))
							rejectValue(field.valueId, ("aggregate field `" + field.name + "`"));
					}
			case IRIOZeroAggregate(_):
			case IRIOConstructInterface(_, _, _) | IRIOUpcastInterface(_, _, _, _):
				// The wrapper retains the same borrow. A later store, return, or
				// unowned argument is rejected through result-borrow propagation.
			case IRIOConstructTag(_, tagName, payload):
				rejectValues(payload, 'tag `$tagName` payload');
			case IRIOCall(call):
				validateBorrowedReferenceCall(call, path, instruction.source, borrowed);
				if (call.failure != null)
					rejectValues(call.failure.arguments, "failure-edge argument");
			case IRIODynamic(operation):
				switch operation {
					case IRDBox(valueId, _): rejectValue(valueId, "Dynamic boxing");
					case IRDBoxNull(_) | IRDBoxTypeToken(_):
					case IRDUnbox(_, _, failure) | IRDGet(_, _, failure) | IRDSet(_, _, _, failure) | IRDCall(_, _, _, failure) | IRDInvoke(_, _, _, failure):
						rejectValues(failure.arguments, "a Dynamic failure-edge argument");
					case IRDEqual(_, _, _) | IRDIsNull(_):
				}
			case IRIOAtomic(operation):
				for (valueId in atomicInstructionOperandValueUses(operation))
					rejectValue(valueId, "an atomic operation");
			case IRIOException(_):
			case IRIODeallocate(place, _) | IRIORetain(place, _) | IRIORelease(place, _) | IRIOTrace(place, _):
				if (placeUsesBorrowedReference(place, borrowed) && !placeOwnsFieldBelowBorrowedReference(place, borrowed))
					add(path, "borrowed reference storage cannot be deallocated, retained, or traced as owned storage", instruction.source);
			case IRIOLifetime(place, _, _, _):
				if (placeUsesBorrowedReference(place, borrowed) && !placeOwnsFieldBelowBorrowedReference(place, borrowed))
					add(path, "borrowed reference storage cannot acquire a local ownership lifetime", instruction.source);
			case IRIOSequence(_) | IRIOConstant(_) | IRIOFunctionReference(_) | IRIOLoad(_) | IRIOAddress(_) | IRIOBorrowClassField(_) | IRIOUnary(_, _, _) |
				IRIOBinary(_, _, _) | IRIOConvert(_, _, _, _, _) | IRIOProject(_, _) | IRIOMatchTag(_, _) | IRIOProjectTag(_, _, _, _) |
				IRIOAllocate(_, _, _, _) | IRIODeclareUninitialized(_) | IRIODeclareManagedCarrier(_, _) | IRIOMoveManagedCarrier(_) |
				IRIODefaultInitialize(_, _, _) | IRIOZeroInitializeFixedArray(_, _, _) | IRIOInitializeSpan(_, _, _, _) | IRIOBorrowSpan(_) |
				IRIOBindVirtualTable(_, _) | IRIOBoundsCheck(_, _, _) | IRIONullCheck(_, _):
		}
	}

	/** Permit a borrow only at a direct target parameter that declares it. */
	function validateBorrowedReferenceCall(call:HxcIRCall, path:String, source:HxcSourceSpan, borrowed:Map<String, Bool>):Void {
		for (index => valueId in call.arguments) {
			if (!borrowed.exists(valueId))
				continue;
			final admitted = switch call.dispatch {
				case IRCDDirect(functionId): directTargetBorrowsArgument(functionId, index);
				case IRCDVirtual(_, _) | IRCDInterface(_, _, _) | IRCDClosure(_) | IRCDNative(_) | IRCDRuntime(_, _) | IRCDIntrinsic(_):
					false;
			};
			if (!admitted)
				add(path, 'borrowed reference argument `$valueId` has no checked borrow contract at argument $index', source);
		}
		for (receiverId in borrowedDispatchReceivers(call.dispatch))
			if (borrowed.exists(receiverId))
				switch call.dispatch {
					case IRCDVirtual(_, _) | IRCDInterface(_, _, _):
						// A virtual or interface receiver is used only for this dispatch. Its explicit
						// arguments remain rejected above until slots carry borrow contracts.
					case _:
						add(path, 'borrowed reference receiver `$receiverId` has no checked dispatch contract', source);
				}
	}

	/** Check one direct-call parameter against every admitted borrow carrier. */
	function directTargetBorrowsArgument(functionId:String, argumentIndex:Int):Bool {
		// A constructor's first argument is the address of storage allocated and
		// owned by its caller. The constructor initializes through that pointer
		// for this call; it does not acquire ownership of the pointer itself.
		if (argumentIndex == 0 && StringTools.startsWith(functionId, "constructor."))
			return true;
		final target = functions.get(functionId);
		if (target == null || argumentIndex >= target.parameters.length)
			return false;
		final parameterId = target.parameters[argumentIndex].id;
		final borrowedInterfaces = target.borrowedInterfaceParameterIds == null ? [] : target.borrowedInterfaceParameterIds;
		final borrowedAggregates = target.borrowedAggregateParameterIds == null ? [] : target.borrowedAggregateParameterIds;
		final mutableAggregates = target.mutableAggregateBorrowParameterIds == null ? [] : target.mutableAggregateBorrowParameterIds;
		return target.borrowedClassParameterIds.indexOf(parameterId) != -1
			|| borrowedInterfaces.indexOf(parameterId) != -1
			|| borrowedAggregates.indexOf(parameterId) != -1
			|| mutableAggregates.indexOf(parameterId) != -1;
	}

	/** Whether one direct argument is the exact mutable-record pointer contract. */
	function directTargetMutablyBorrowsArgument(functionId:String, argumentIndex:Int):Bool {
		final target = functions.get(functionId);
		if (target == null || argumentIndex >= target.parameters.length)
			return false;
		final borrowed = target.mutableAggregateBorrowParameterIds;
		return borrowed != null && borrowed.indexOf(target.parameters[argumentIndex].id) != -1;
	}

	function borrowedDispatchReceivers(dispatch:HxcIRCallDispatch):Array<String> {
		return switch dispatch {
			case IRCDVirtual(_, receiverValueId) | IRCDInterface(_, _, receiverValueId): [receiverValueId];
			case IRCDClosure(callableValueId): [callableValueId];
			case IRCDDirect(_) | IRCDNative(_) | IRCDRuntime(_, _) | IRCDIntrinsic(_): [];
		};
	}

	/** Track typed reference carriers whose lifetime remains tied to borrowed storage. */
	function instructionResultBorrowsReference(instruction:HxcIRInstruction, borrowed:Map<String, Bool>, borrowedLocals:Map<String, Bool>,
			mutableAggregateBorrowValueUses:Map<String, Bool>):Bool {
		final result = instruction.result;
		if (result == null)
			return false;
		return switch instruction.kind {
			case IRIOLoad(place): isBorrowedReferenceCarrier(result.type) && (switch place {
					case IRPLocal(localId): borrowedLocals.exists(localId);
					case _: placeUsesBorrowedReference(place, borrowed);
				});
			case IRIOBorrowClassField(_):
				isConcreteClassReference(result.type);
			case IRIOAddress(place): // A concrete-class pointer produced by taking an address refers to
				// direct storage owned by a local, field, or caller. The pointer is
				// therefore a borrow even when the storage place is itself owned.
				// Collector-managed references are already pointer values and use a
				// load rather than taking the address of their pointer slot.
				isConcreteClassReference(result.type) || (isMutableAggregateBorrowPointer(result.type)
					&& (mutableAggregateBorrowValueUses.exists(result.id) || placeUsesBorrowedReference(place, borrowed)));
			case IRIOConvert(valueId, _, _, _, _): isBorrowedReferenceCarrier(result.type) && borrowed.exists(valueId);
			case IRIOConstructInterface(_, objectValueId, _):
				borrowed.exists(objectValueId);
			case IRIOUpcastInterface(valueId, _, _, _):
				borrowed.exists(valueId);
			case IRIOConstructAggregate(_, fields): isBorrowedReferenceCarrier(result.type) && Lambda.exists(fields, field -> borrowed.exists(field.valueId));
			case IRIOProject(valueId, _): isBorrowedReferenceCarrier(result.type) && borrowed.exists(valueId);
			case IRIOCall(call): isBorrowedReferenceCarrier(result.type) && !isCollectorManagedClassReference(result.type) && switch call.dispatch {
					case IRCDDirect(functionId): StringTools.startsWith(functionId,
							"method.") && call.arguments.length > 0 && borrowed.exists(call.arguments[0]);
					case IRCDVirtual(_, receiverValueId):
						borrowed.exists(receiverValueId);
					case IRCDInterface(_, _, receiverValueId) | IRCDClosure(receiverValueId):
						borrowed.exists(receiverValueId);
					case IRCDNative(_) | IRCDRuntime(_, _) | IRCDIntrinsic(_):
						false;
				};
			case _:
				false;
		};
	}

	function validateBorrowedReferenceTerminator(kind:HxcIRTerminatorKind, path:String, source:HxcSourceSpan, borrowed:Map<String, Bool>):Void {
		function rejectValue(valueId:String, role:String):Void {
			if (borrowed.exists(valueId))
				add(path, 'borrowed reference value `$valueId` escapes through $role', source);
		}
		function rejectEdge(edge:HxcIRBlockEdge, role:String):Void {
			for (index => valueId in edge.arguments)
				if (borrowed.exists(valueId))
					add(path, 'borrowed reference value `$valueId` escapes through $role argument $index', source);
		}
		switch kind {
			case IRTJump(edge):
				rejectEdge(edge, "a jump");
			case IRTBranch(_, whenTrue, whenFalse):
				rejectEdge(whenTrue, "a branch");
				rejectEdge(whenFalse, "a branch");
			case IRTSwitch(_, cases, defaultEdge):
				for (item in cases)
					rejectEdge(item.edge, "a switch edge");
				rejectEdge(defaultEdge, "a switch edge");
			case IRTTagSwitch(_, cases, defaultEdge):
				for (item in cases)
					rejectEdge(item.edge, "a tag-switch edge");
				if (defaultEdge != null)
					rejectEdge(defaultEdge, "a tag-switch edge");
			case IRTReturn(valueId, _):
				if (valueId != null)
					rejectValue(valueId, "a return");
			case IRTThrow(valueId, edge):
				rejectValue(valueId, "a throw");
				for (index => argument in edge.arguments)
					if (borrowed.exists(argument))
						add(path, 'borrowed reference value `$argument` escapes through failure-edge argument $index', source);
			case IRTUnreachable:
		}
	}

	function placeUsesBorrowedReference(place:HxcIRPlace, borrowed:Map<String, Bool>):Bool {
		return switch place {
			case IRPDereference(pointerValueId): borrowed.exists(pointerValueId);
			case IRPField(base, _) | IRPIndex(base, _): placeUsesBorrowedReference(base, borrowed);
			case IRPLocal(_) | IRPGlobal(_): false;
		};
	}

	/** Whether a place is rooted in one exact call-bounded record pointer. */
	function placeUsesMutableAggregateBorrow(place:HxcIRPlace, borrowed:Map<String, Bool>, available:Map<String, HxcIRTypeRef>):Bool {
		return switch place {
			case IRPDereference(pointerValueId):
				if (!borrowed.exists(pointerValueId)) false; else switch available.get(pointerValueId) {
					case null: false;
					case type: isMutableAggregateBorrowPointer(type);
				};
			case IRPField(base, _) | IRPIndex(base, _): placeUsesMutableAggregateBorrow(base, borrowed, available);
			case IRPLocal(_) | IRPGlobal(_): false;
		};
	}

	/**
	 * Distinguish a borrowed object address from storage owned by that object.
	 *
	 * An instance method borrows its `this` pointer: it may not retain, release,
	 * or deallocate the object itself. The object's fields still have the
	 * lifetimes declared by the class, however. Replacing a managed field must
	 * therefore retain the new field value and release the old field value
	 * through that borrowed address. At least one structural field step is
	 * required; merely dereferencing the borrowed pointer remains rejected.
	 */
	function placeOwnsFieldBelowBorrowedReference(place:HxcIRPlace, borrowed:Map<String, Bool>, crossedField:Bool = false):Bool {
		return switch place {
			case IRPDereference(pointerValueId): crossedField && borrowed.exists(pointerValueId);
			case IRPField(base, _): placeOwnsFieldBelowBorrowedReference(base, borrowed, true);
			case IRPIndex(base, _): placeOwnsFieldBelowBorrowedReference(base, borrowed, crossedField);
			case IRPLocal(_) | IRPGlobal(_): false;
		};
	}

	function isConcreteClassReference(type:HxcIRTypeRef):Bool {
		return switch type {
			case IRTPointer(IRTInstance(instanceId), _): isClassInstance(instanceId);
			case _: false;
		};
	}

	/**
	 * Recognize a class pointer whose result can acquire its own exact GC root.
	 *
	 * A method may borrow `this` while still returning `this`, a newly allocated
	 * object, or one traced child. For a collector-managed class, the call result
	 * root keeps that object alive independently after the receiver borrow ends.
	 * Direct stack-backed classes have no such owner and remain borrowed.
	 */
	function isCollectorManagedClassReference(type:HxcIRTypeRef):Bool {
		return switch type {
			case IRTPointer(IRTInstance(instanceId), _): final instance = typeInstances.get(instanceId); instance != null && isClassInstance(instanceId) && isGcManaged(instance.representation);
			case _:
				false;
		};
	}

	/** True for either admitted non-owning reference carrier in function-local storage. */
	function isBorrowedReferenceCarrier(type:HxcIRTypeRef):Bool {
		return switch type {
			case IRTPointer(IRTInstance(instanceId), _): isClassInstance(instanceId) || isDirectAggregateInstance(instanceId);
			case IRTInstance(instanceId): isDirectInterfaceReference(instanceId) || typeContainsInterfaceReference(type);
			case _:
				false;
		};
	}

	/** Recognize the one non-null pointer carrier used for mutable record borrows. */
	function isMutableAggregateBorrowPointer(type:HxcIRTypeRef):Bool
		return switch type {
			case IRTPointer(IRTInstance(instanceId), false): isDirectAggregateInstance(instanceId);
			case _: false;
		};

	/** Recognize the by-value object-pointer/table-pointer pair used for one interface. */
	function isDirectInterfaceReference(instanceId:String):Bool {
		final instance = typeInstances.get(instanceId);
		final declaration = instance == null ? null : typeDeclarations.get(instance.declarationId);
		if (instance == null || instance.representation != IRRDirect || declaration == null)
			return false;
		return switch declaration.kind {
			case IRTKReference: true;
			case _: false;
		};
	}

	function validateInstruction(instruction:HxcIRInstruction, path:String, block:HxcIRBlock, available:Map<String, HxcIRTypeRef>,
			locals:Map<String, HxcIRLocal>, blocks:Map<String, HxcIRBlock>, regions:Map<String, HxcIRCleanupRegion>,
			exceptionRegions:Map<String, HxcIRExceptionRegion>, exceptionCleanups:Map<String, HxcIRExceptionCleanup>,
			instructionSites:Map<String, HxcIRInstructionSite>, valueSites:Map<String, HxcIRInstructionSite>, boundsProofs:Map<String, Bool>,
			nullProofs:Map<String, Bool>, dominanceProofs:HxcIRDominanceProofs):Void {
		final resultExpected = instructionProducesValue(instruction.kind);
		if (resultExpected && instruction.result == null) {
			add(path, "value-producing instruction has no result", instruction.source);
		} else if (!resultExpected && instruction.result != null) {
			add(path, ("side-effect-only instruction unexpectedly defines `" + instruction.result.id + "`"), instruction.source);
		}

		switch instruction.kind {
			case IRIOSequence(label):
				validateText(label, '$path.label', instruction.source);
			case IRIOConstant(value):
				validateConstant(value, '$path.constant', instruction.source);
				if (instruction.result != null)
					validateFixedWidthIntegerConstant(value, instruction.result.type, '$path.constant', instruction.source);
				if (instruction.result != null && !constantMatchesType(value, instruction.result.type)) {
					add(path, "constant result type does not match its literal family", instruction.source);
				}
			case IRIOFunctionReference(functionId):
				validateStableId(functionId, '$path.function', instruction.source);
				final target = functions.get(functionId);
				if (target == null) {
					add(path, 'function reference names unknown target `$functionId`', instruction.source);
				} else if (instruction.result != null) {
					switch instruction.result.type {
						case IRTFunction(parameters, result):
							if (target.failureConvention != IRFCInfallible)
								add(path, 'function reference target `$functionId` is not infallible', instruction.source);
							if (parameters.length != target.parameters.length)
								add(path, 'function reference target `$functionId` has a different parameter count', instruction.source);
							else
								for (index in 0...parameters.length)
									if (typeKey(parameters[index]) != typeKey(target.parameters[index].type))
										add(path, 'function reference target `$functionId` parameter $index has a different type', instruction.source);
							if (typeKey(result) != typeKey(target.returnType)) add(path,
								'function reference target `$functionId` has a different return type', instruction.source);
						case _:
							add(path, "function reference result must have a function type", instruction.source);
					}
				}
			case IRIOLoad(place):
				validatePlace(place, '$path.place', instruction.source, available, locals, nullProofs);
				validateCollectionAccessProof(place, boundsProofs, path, instruction.source, available, locals, block.id, dominanceProofs);
				final loadedType = knownPlaceType(place, available, locals);
				switch loadedType {
					case IRTAtomic(_): add(path, "atomic storage is non-copyable; use a typed atomic operation", instruction.source);
					case _:
				}
				if (instruction.result != null && loadedType != null && typeKey(instruction.result.type) != typeKey(loadedType)) {
					add(path, "load result type does not match its place type", instruction.source);
				}
				switch place {
					case IRPLocal(localId) if (instruction.result != null && nullProofs.exists(nonNullLocalProofKey(localId))):
						nullProofs.set(instruction.result.id, true);
					case _:
				}
			case IRIOAddress(place):
				validatePlace(place, '$path.place', instruction.source, available, locals, nullProofs);
				validateCollectionAccessProof(place, boundsProofs, path, instruction.source, available, locals, block.id, dominanceProofs);
				final addressedType = knownPlaceType(place, available, locals);
				if (isRootPlace(place) && addressedType != null && isCollectionType(addressedType)) {
					add(path, "taking the address of fixed-array/span storage is outside the admitted bounds-proof model", instruction.source);
				}
				if (instruction.result != null && addressedType != null) {
					switch instruction.result.type {
						case IRTPointer(pointee, false) if (typeKey(pointee) == typeKey(addressedType)):
						case _:
							add(path, "address result must be a non-null pointer to its place type", instruction.source);
					}
				}
			case IRIOBorrowClassField(place):
				validatePlace(place, '$path.place', instruction.source, available, locals, nullProofs);
				final borrowedType = knownPlaceType(place, available, locals);
				switch place {
					case IRPField(_, _):
					case _:
						add(path, "borrowed class field operation requires an embedded field place", instruction.source);
				}
				if (instruction.result != null && borrowedType != null) {
					switch instruction.result.type {
						case IRTPointer(pointee, false) if (typeKey(pointee) == typeKey(borrowedType)
							&& isConcreteClassReference(instruction.result.type)):
						case _:
							add(path, "borrowed class field result must be a non-null pointer to a concrete embedded class", instruction.source);
					}
				}
			case IRIOStore(place, valueId):
				validatePlace(place, '$path.place', instruction.source, available, locals, nullProofs);
				validateCollectionAccessProof(place, boundsProofs, path, instruction.source, available, locals, block.id, dominanceProofs);
				final storedType = requireValue(valueId, '$path.value', instruction.source, available);
				final storePlaceType = knownPlaceType(place, available, locals);
				switch storePlaceType {
					case IRTAtomic(_): add(path, "atomic storage is non-copyable; use a typed atomic operation", instruction.source);
					case _:
				}
				if (isRootPlace(place) && storePlaceType != null && isCollectionType(storePlaceType)) {
					add(path, "whole fixed-array/span assignment is outside the admitted bounds-proof model", instruction.source);
				}
				if (storedType != null && storePlaceType != null && typeKey(storedType) != typeKey(storePlaceType)) {
					add(path, "stored value type does not match its place type", instruction.source);
				}
				switch place {
					case IRPLocal(localId):
						final key = nonNullLocalProofKey(localId);
						if (nullProofs.exists(valueId)) nullProofs.set(key, true); else nullProofs.remove(key);
					case _:
				}
			case IRIOUnary(operationId, valueId, implementation):
				validateStableId(operationId, '$path.operation', instruction.source);
				final operandType = requireValue(valueId, '$path.value', instruction.source, available);
				validateImplementation(implementation, '$path.implementation', instruction.source);
				if (operationId == "haxe.direct-optional.is-null" || operationId == "haxe.direct-optional.is-not-null") {
					final validOperand = operandType != null && isTaggedOptionalType(operandType);
					final validResult = instruction.result != null && instruction.result.type == IRTBool;
					if (!validOperand || implementation != IRIStatic || !validResult)
						add(path, "direct-optional null testing requires a tagged scalar, record, or enum operand and a static Bool result",
							instruction.source);
				} else if (operationId == "haxe.string.is-null" || operationId == "haxe.string.is-not-null") {
					final validResult = instruction.result != null && instruction.result.type == IRTBool;
					if ((operandType != IRTString && operandType != IRTManagedString) || implementation != IRIStatic || !validResult)
						add(path, "String null testing requires one String carrier and a static Bool result", instruction.source);
				} else if (operationId == "haxe.std.string.bool") {
					final validResult = instruction.result != null
						&& (instruction.result.type == IRTString || instruction.result.type == IRTManagedString);
					if (operandType != IRTBool || implementation != IRIStatic || !validResult)
						add(path, "Std.string(Bool) requires one Bool operand and a static String result", instruction.source);
				}
			case IRIOBinary(operationId, leftValueId, rightValueId, implementation):
				validateStableId(operationId, '$path.operation', instruction.source);
				final leftType = requireValue(leftValueId, '$path.left', instruction.source, available);
				final rightType = requireValue(rightValueId, '$path.right', instruction.source, available);
				validateImplementation(implementation, '$path.implementation', instruction.source);
				if (operationId == "haxe.i32.less") {
					if (!HxcIRValidator.isStaticI32Less(instruction, available))
						add(path, "signed Int less-than requires two signed i32 operands, a static Bool result, and valid instruction metadata",
							instruction.source);
				} else if (operationId == "haxe.f64.divide" && implementation == IRIStatic) {
					if (leftType == null
						|| rightType == null
						|| !leftType.match(IRTFloat(64))
						|| !rightType.match(IRTFloat(64))
						|| instruction.result == null
						|| !instruction.result.type.match(IRTFloat(64))
						|| !isNonzeroF64Divisor(rightValueId, valueSites))
						add(path, "direct Float division requires binary64 operands and result and a proven nonzero literal divisor", instruction.source);
				} else if (operationId == "haxe.i32.divide.positive-constant") {
					final validTypes = isSignedI32(leftType)
						&& isSignedI32(rightType)
						&& isSignedI32(instruction.result == null ? null : instruction.result.type);
					if (!validTypes || implementation != IRIStatic || !isPositiveI32Constant(valueSites.get(rightValueId))) {
						add(path,
							"proven integral Std.int division requires two Int operands, a direct positive constant divisor, a static implementation, and an Int result",
							instruction.source);
					}
				} else if (operationId == "haxe.class-reference.equal" || operationId == "haxe.class-reference.not-equal") {
					if (leftType == null
						|| rightType == null
						|| typeKey(leftType) != typeKey(rightType)
						|| !isNullableClassPointer(leftType)) {
						add(path, "class-reference equality requires matching nullable concrete-class pointer operands", instruction.source);
					}
					final binaryResult = instruction.result;
					final hasBoolResult = switch binaryResult {
						case null: false;
						case result: result.type == IRTBool;
					};
					if (implementation != IRIStatic || !hasBoolResult) {
						add(path, "class-reference equality requires a static Bool result", instruction.source);
					}
				} else if (operationId == "haxe.array-reference.equal" || operationId == "haxe.array-reference.not-equal") {
					if (leftType == null
						|| rightType == null
						|| typeKey(leftType) != typeKey(rightType)
						|| !isManagedArrayReference(leftType)) {
						add(path, "Array-reference equality requires matching managed Array pointer operands", instruction.source);
					}
					final binaryResult = instruction.result;
					final hasBoolResult = switch binaryResult {
						case null: false;
						case result: result.type == IRTBool;
					};
					if (implementation != IRIStatic || !hasBoolResult)
						add(path, "Array-reference equality requires a static Bool result", instruction.source);
				} else if (operationId == "haxe.string-map-reference.equal" || operationId == "haxe.string-map-reference.not-equal") {
					if (leftType == null
						|| rightType == null
						|| typeKey(leftType) != typeKey(rightType)
						|| !isManagedStringMapReference(leftType)) {
						add(path, "StringMap-reference equality requires matching managed Map<String, V> pointer operands", instruction.source);
					}
					final binaryResult = instruction.result;
					final hasBoolResult = switch binaryResult {
						case null: false;
						case result: result.type == IRTBool;
					};
					if (implementation != IRIStatic || !hasBoolResult)
						add(path, "StringMap-reference equality requires a static Bool result", instruction.source);
				} else if (operationId == "haxe.enum-tag.equal" || operationId == "haxe.enum-tag.not-equal") {
					if (leftType == null
						|| rightType == null
						|| typeKey(leftType) != typeKey(rightType)
						|| !isPayloadFreeDirectEnum(leftType)) {
						add(path, "enum-tag equality requires matching payload-free direct-enum operands", instruction.source);
					}
					final binaryResult = instruction.result;
					final hasBoolResult = switch binaryResult {
						case null: false;
						case result: result.type == IRTBool;
					};
					if (implementation != IRIStatic || !hasBoolResult) {
						add(path, "enum-tag equality requires a static Bool result", instruction.source);
					}
				} else if (operationId == "haxe.c-import-enum.equal" || operationId == "haxe.c-import-enum.not-equal") {
					if (leftType == null
						|| rightType == null
						|| typeKey(leftType) != typeKey(rightType)
						|| !isDirectExternalScalar(leftType)) {
						add(path, "C-import enum equality requires matching direct external scalar operands", instruction.source);
					}
					final binaryResult = instruction.result;
					final hasBoolResult = binaryResult != null && binaryResult.type == IRTBool;
					if (implementation != IRIStatic || !hasBoolResult)
						add(path, "C-import enum equality requires a static Bool result", instruction.source);
				} else if (StringTools.startsWith(operationId, "haxe.c-integer.")) {
					final matchingIntegers = leftType != null
						&& rightType != null
						&& typeKey(leftType) == typeKey(rightType)
						&& isFixedInteger(leftType);
					final comparison = operationId == "haxe.c-integer.equal"
						|| operationId == "haxe.c-integer.not-equal"
						|| operationId == "haxe.c-integer.less"
						|| operationId == "haxe.c-integer.less-equal"
						|| operationId == "haxe.c-integer.greater"
						|| operationId == "haxe.c-integer.greater-equal";
					final bitwise = operationId == "haxe.c-integer.bit-and"
						|| operationId == "haxe.c-integer.bit-or"
						|| operationId == "haxe.c-integer.bit-xor";
					final binaryResult = instruction.result;
					final validResult = binaryResult != null
						&& (comparison
							&& binaryResult.type == IRTBool
							|| bitwise
							&& leftType != null
							&& typeKey(binaryResult.type) == typeKey(leftType));
					if (!matchingIntegers || (!comparison && !bitwise) || implementation != IRIStatic || !validResult)
						add(path, "exact C integer operation requires matching fixed-width operands, a known direct operator, and its exact result",
							instruction.source);
				} else if (isStringEqualityOperation(operationId)) {
					final binaryResult = instruction.result;
					final hasBoolResult = binaryResult != null && binaryResult.type == IRTBool;
					final matchingStrings = leftType != null
						&& rightType != null
						&& typeKey(leftType) == typeKey(rightType)
						&& (leftType == IRTString || leftType == IRTManagedString);
					if (!matchingStrings || implementation != IRIStatic || !hasBoolResult)
						add(path, "String equality requires two immutable String views and a static Bool result", instruction.source);
					if (stringEqualityRequiresLeftNonNull(operationId) && !isStringConstantValue(leftValueId, valueSites))
						add(path, "String equality's left-non-null proof requires a directly defined String constant", instruction.source);
					if (stringEqualityRequiresRightNonNull(operationId) && !isStringConstantValue(rightValueId, valueSites))
						add(path, "String equality's right-non-null proof requires a directly defined String constant", instruction.source);
				}
			case IRIOConvert(valueId, kind, targetType, implementation, failure):
				final sourceType = requireValue(valueId, '$path.value', instruction.source, available);
				validateTypeRef(targetType, '$path.targetType', instruction.source, false);
				validateImplementation(implementation, '$path.implementation', instruction.source);
				if (sourceType != null) {
					validateConversion(kind, sourceType, targetType, implementation, failure, nullProofs.exists(valueId), path, instruction.source);
				}
				if (failure != null) {
					validateFailureEdge(failure, '$path.failure', instruction.source, available, blocks, regions);
				}
				if (instruction.result != null && typeKey(instruction.result.type) != typeKey(targetType)) {
					add(path, "conversion result type does not match its target type", instruction.source);
				}
			case IRIODynamic(operation):
				validateDynamicInstruction(instruction, operation, path, available, blocks, regions);
			case IRIOAtomic(operation):
				validateAtomicInstruction(instruction, operation, path, available, locals, nullProofs);
			case IRIOException(operation):
				validateExceptionInstruction(instruction, operation, path, exceptionRegions, exceptionCleanups);
			case IRIOCall(call):
				validateCall(call, path, instruction.source, available, blocks, regions, nullProofs);
				if (instruction.result != null && typeKey(instruction.result.type) != typeKey(call.returnType)) {
					add(path, "call result type does not match the call return type", instruction.source);
				}
			case IRIOConstructAggregate(instanceId, fields):
				requireInstance(instanceId, path, instruction.source);
				final expectedFields = directAggregateFields(instanceId, path, instruction.source);
				if (instruction.result != null) {
					switch instruction.result.type {
						case IRTInstance(resultInstanceId) if (resultInstanceId == instanceId):
						case _:
							add(path, "aggregate construction result must use the constructed instance type", instruction.source);
					}
				}
				final names:Map<String, Bool> = [];
				for (index => field in fields) {
					validateStableId(field.name, '$path.field:$index.name', instruction.source);
					final valueType = requireValue(field.valueId, '$path.field:$index.value', instruction.source, available);
					if (names.exists(field.name)) {
						add(path, ("aggregate construction repeats field `" + field.name + "`"), instruction.source);
					} else {
						names.set(field.name, true);
					}
					if (expectedFields != null) {
						final expected = findAggregateField(expectedFields, field.name);
						if (expected == null) {
							add(path, ("aggregate construction names unknown field `" + field.name + "`"), instruction.source);
						} else if (valueType != null && typeKey(valueType) != typeKey(expected.type)) {
							add(path, ("aggregate field `" + field.name + "` value type does not match its declaration"), instruction.source);
						}
					}
				}
				if (expectedFields != null) {
					for (field in expectedFields) {
						if (!names.exists(field.name)) {
							add(path, ("aggregate construction omits required field `" + field.name + "`"), instruction.source);
						}
					}
					if (fields.length == expectedFields.length) {
						for (index in 0...fields.length) {
							if (fields[index].name != expectedFields[index].name) {
								add(path, "aggregate construction fields must follow declaration order", instruction.source);
								break;
							}
						}
					}
				}
			case IRIOZeroAggregate(instanceId):
				requireInstance(instanceId, path, instruction.source);
				final expectedFields = directAggregateFields(instanceId, path, instruction.source);
				switch instruction.result {
					case null:
						add(path, "zero aggregate construction requires a result", instruction.source);
					case result:
						switch result.type {
							case IRTInstance(resultInstanceId) if (resultInstanceId == instanceId):
							case _:
								add(path, "zero aggregate construction result must use the constructed instance type", instruction.source);
						}
				}
				if (expectedFields != null && !allTypeFieldsUnmanaged(expectedFields, new Map<String, Bool>()))
					add(path, "zero aggregate construction requires a wholly unmanaged direct layout", instruction.source);
			case IRIOConstructInterface(interfaceInstanceId, objectValueId, tableId):
				final interfaceType = requireDirectReferenceInstance(interfaceInstanceId, '$path.interfaceInstanceId', instruction.source);
				final objectType = requireValue(objectValueId, '$path.object', instruction.source, available);
				validateStableId(tableId, '$path.tableId', instruction.source);
				if (instruction.result != null && typeKey(instruction.result.type) != typeKey(IRTInstance(interfaceInstanceId)))
					add(path, "interface construction result does not match its interface type", instruction.source);
				final objectInstanceId = switch objectType {
					case IRTPointer(IRTInstance(instanceId), _) if (isClassInstance(instanceId)): instanceId;
					case _:
						add(path, "interface construction requires a concrete class reference", instruction.source);
						null;
				};
				final table = virtualTables.get(tableId);
				if (table == null) {
					add(path, 'interface construction refers to unknown table `$tableId`', instruction.source);
				} else {
					final layout = virtualLayouts.get(table.layoutId);
					if (layout == null || interfaceType == null)
						add(path, 'interface table `$tableId` does not implement `$interfaceInstanceId`', instruction.source);
					else if (layout.rootInstanceId != interfaceType.id)
						add(path, 'interface table `$tableId` does not implement `$interfaceInstanceId`', instruction.source);
					if (objectInstanceId != null && !isClassDescendant(table.classInstanceId, objectInstanceId))
						add(path, 'interface table `$tableId` is incompatible with object class `$objectInstanceId`', instruction.source);
				}
			case IRIOUpcastInterface(valueId, sourceInterfaceInstanceId, targetInterfaceInstanceId, tables):
				validateInterfaceUpcast(instruction, path, valueId, sourceInterfaceInstanceId, targetInterfaceInstanceId, tables, available);
			case IRIOProject(valueId, fieldName):
				final valueType = requireValue(valueId, '$path.value', instruction.source, available);
				validateStableId(fieldName, '$path.field', instruction.source);
				if (valueType != null) {
					switch valueType {
						case IRTInstance(instanceId):
							final fields = directAggregateFields(instanceId, path, instruction.source);
							if (fields != null) {
								final field = findAggregateField(fields, fieldName);
								if (field == null) {
									add(path, 'aggregate projection names unknown field `$fieldName`', instruction.source);
								} else if (instruction.result != null && typeKey(instruction.result.type) != typeKey(field.type)) {
									add(path, 'aggregate projection result type does not match field `$fieldName`', instruction.source);
								}
							}
						case _:
							add(path, "aggregate projection requires a direct aggregate instance value", instruction.source);
					}
				}
			case IRIOConstructTag(instanceId, tagName, payload):
				final tagCase = requireTagCase(instanceId, tagName, path, instruction.source);
				if (instruction.result != null) {
					switch instruction.result.type {
						case IRTInstance(resultInstanceId) if (resultInstanceId == instanceId):
						case _:
							add(path, "tag construction result must use the constructed instance type", instruction.source);
					}
				}
				if (tagCase != null && payload.length != tagCase.payload.length) {
					add(path, ("tag construction provides " + payload.length + " payload value(s) for " + tagCase.payload.length + " field(s)"),
						instruction.source);
				}
				for (index => valueId in payload) {
					final payloadType = requireValue(valueId, '$path.payload:$index', instruction.source, available);
					if (payloadType != null
						&& tagCase != null
						&& index < tagCase.payload.length
						&& typeKey(payloadType) != typeKey(tagCase.payload[index].type)) {
						add(path, ("tag payload value " + index + " does not match `" + (tagCase.payload[index].name) + "`"), instruction.source);
					}
				}
			case IRIOMatchTag(valueId, tagName):
				final valueType = requireValue(valueId, '$path.value', instruction.source, available);
				if (valueType != null) {
					requireTagCaseForType(valueType, tagName, path, instruction.source);
				}
				if (instruction.result != null && typeKey(instruction.result.type) != "bool") {
					add(path, "tag match result must have Bool type", instruction.source);
				}
			case IRIOProjectTag(valueId, tagName, payloadIndex, check):
				final valueType = requireValue(valueId, '$path.value', instruction.source, available);
				final tagCase = valueType == null ? null : requireTagCaseForType(valueType, tagName, path, instruction.source);
				if (payloadIndex < 0 || tagCase != null && payloadIndex >= tagCase.payload.length) {
					add(path, 'tag payload index $payloadIndex is outside case `$tagName`', instruction.source);
				} else if (tagCase != null
					&& instruction.result != null
					&& typeKey(instruction.result.type) != typeKey(tagCase.payload[payloadIndex].type)) {
					add(path, ("tag payload projection result does not match `" + (tagCase.payload[payloadIndex].name) + "`"), instruction.source);
				}
				validateTagCheck(check, '$path.check', instruction.source);
			case IRIOAllocate(type, intent, implementation, failure):
				validateTypeRef(type, '$path.type', instruction.source, false);
				validateImplementation(implementation, '$path.implementation', instruction.source);
				if (instruction.result == null || typeKey(instruction.result.type) != typeKey(IRTPointer(type, false)))
					add(path, "allocation result must be a non-null pointer to the allocated type", instruction.source);
				if (failure != null) {
					validateFailureEdge(failure, '$path.failure', instruction.source, available, blocks, regions);
					if (failure.kind != IRFAllocationFailure) {
						add(path, "allocation failure edge must use allocation-failure kind", instruction.source);
					}
				}
				switch implementation {
					case IRIRuntime("gc"):
						if (intent != IRAShared)
							add(path, "collector allocation requires shared lifetime intent", instruction.source);
						final managed = switch type {
							case IRTInstance(instanceId): final instance = typeInstances.get(instanceId); instance != null && switch instance.representation {
									case IRRManaged("gc"): true;
									case _: false;
								};
							case _: false;
						};
						if (!managed)
							add(path, "collector allocation requires one managed(gc) instance payload", instruction.source);
						if (failure == null || failure.target != IRFTAbort) add(path,
							"collector allocation currently requires an explicit abort failure edge", instruction.source);
					case _:
				}
			case IRIODeallocate(place, implementation) | IRIOTrace(place, implementation):
				validatePlace(place, '$path.place', instruction.source, available, locals, nullProofs);
				validateImplementation(implementation, '$path.implementation', instruction.source);
			case IRIORetain(place, implementation):
				validatePlace(place, '$path.place', instruction.source, available, locals, nullProofs);
				validateImplementation(implementation, '$path.implementation', instruction.source);
				if (isArrayRuntimeImplementation(implementation) && managedArrayElement(knownPlaceType(place, available, locals)) == null)
					add(path, "array retain requires a managed Array place", instruction.source);
				if (isStringMapRuntimeImplementation(implementation)
					&& managedStringMapValue(knownPlaceType(place, available, locals)) == null)
					add(path, "StringMap retain requires a managed Map<String, V> place", instruction.source);
				if (isIteratorRuntimeImplementation(implementation)
					&& managedIteratorElement(knownPlaceType(place, available, locals)) == null)
					add(path, "Iterator retain requires a managed Iterator<E> place", instruction.source);
				if (isIntMapRuntimeImplementation(implementation) && !isManagedIntBoolMap(knownPlaceType(place, available, locals)))
					add(path, "IntMap retain requires a managed Map<Int, Bool> place", instruction.source);
				if (isBytesRuntimeImplementation(implementation) && !isManagedBytes(knownPlaceType(place, available, locals)))
					add(path, "bytes retain requires a managed Bytes place", instruction.source);
				if (isStringRuntimeImplementation(implementation) && knownPlaceType(place, available, locals) != IRTManagedString)
					add(path, "String retain requires a managed String place", instruction.source);
				switch implementation {
					case IRIProgramLocal(helperId) if (StringTools.startsWith(helperId, "enum-lifecycle:")):
						final expectedInstanceId = enumArrayLifecycleInstanceId(helperId, "retain");
						if (expectedInstanceId == null) {
							add(path, "managed enum retain has a malformed typed plan", instruction.source);
						} else switch knownPlaceType(place, available, locals) {
							case IRTInstance(instanceId) if (instanceId == expectedInstanceId):
							case _:
								add(path, "managed enum retain plan and place type differ", instruction.source);
						}
					case IRIProgramLocal(helperId) if (StringTools.startsWith(helperId, "aggregate-lifecycle:")):
						final expectedInstanceId = aggregateLifecycleInstanceId(helperId, "retain");
						if (expectedInstanceId == null) {
							add(path, "managed record retain has a malformed typed plan", instruction.source);
						} else switch knownPlaceType(place, available, locals) {
							case IRTInstance(instanceId) if (instanceId == expectedInstanceId):
							case _:
								add(path, "managed record retain plan and place type differ", instruction.source);
						}
					case IRIProgramLocal(helperId) if (StringTools.startsWith(helperId, "optional-lifecycle:")):
						final placeType = knownPlaceType(place, available, locals);
						if (optionalLifecyclePlanId(helperId, "retain") == null) {
							add(path, "managed optional retain has a malformed typed plan", instruction.source);
						} else if (!isTaggedOptionalType(placeType)) {
							add(path, "managed optional retain plan requires a tagged optional place", instruction.source);
						} else {
							final mismatch = optionalLifecyclePayloadMismatch(helperId, "retain", placeType);
							if (mismatch != null)
								add(path, mismatch, instruction.source);
						}
					case _:
				}
			case IRIORelease(place, implementation):
				validatePlace(place, '$path.place', instruction.source, available, locals, nullProofs);
				validateImplementation(implementation, '$path.implementation', instruction.source);
				if (isArrayRuntimeImplementation(implementation) && managedArrayElement(knownPlaceType(place, available, locals)) == null)
					add(path, "array release requires a managed Array place", instruction.source);
				if (isStringMapRuntimeImplementation(implementation)
					&& managedStringMapValue(knownPlaceType(place, available, locals)) == null)
					add(path, "StringMap release requires a managed Map<String, V> place", instruction.source);
				if (isIteratorRuntimeImplementation(implementation)
					&& managedIteratorElement(knownPlaceType(place, available, locals)) == null)
					add(path, "Iterator release requires a managed Iterator<E> place", instruction.source);
				if (isIntMapRuntimeImplementation(implementation) && !isManagedIntBoolMap(knownPlaceType(place, available, locals)))
					add(path, "IntMap release requires a managed Map<Int, Bool> place", instruction.source);
				if (isBytesRuntimeImplementation(implementation) && !isManagedBytes(knownPlaceType(place, available, locals)))
					add(path, "bytes release requires a managed Bytes place", instruction.source);
				if (isStringRuntimeImplementation(implementation) && knownPlaceType(place, available, locals) != IRTManagedString)
					add(path, "String release requires a managed String place", instruction.source);
				switch implementation {
					case IRIProgramLocal(helperId) if (StringTools.startsWith(helperId, "enum-lifecycle:")):
						final expectedInstanceId = enumArrayLifecycleInstanceId(helperId, "destroy");
						if (expectedInstanceId == null) add(path, "managed enum release has a malformed typed plan",
							instruction.source); else switch knownPlaceType(place, available, locals) {
							case IRTInstance(instanceId) if (instanceId == expectedInstanceId):
							case _: add(path, "managed enum destroy plan and release place type differ", instruction.source);
						}
					case IRIProgramLocal(helperId) if (StringTools.startsWith(helperId, "aggregate-lifecycle:")):
						final expectedInstanceId = aggregateLifecycleInstanceId(helperId, "destroy");
						if (expectedInstanceId == null) add(path, "managed record release has a malformed typed plan",
							instruction.source); else switch knownPlaceType(place, available, locals) {
							case IRTInstance(instanceId) if (instanceId == expectedInstanceId):
							case _: add(path, "managed record destroy plan and release place type differ", instruction.source);
						}
					case IRIProgramLocal(helperId) if (StringTools.startsWith(helperId, "optional-lifecycle:")):
						final placeType = knownPlaceType(place, available, locals);
						if (optionalLifecyclePlanId(helperId, "destroy") == null) {
							add(path, "managed optional release has a malformed typed plan", instruction.source);
						} else if (!isTaggedOptionalType(placeType)) {
							add(path, "managed optional destroy plan requires a tagged optional place", instruction.source);
						} else {
							final mismatch = optionalLifecyclePayloadMismatch(helperId, "destroy", placeType);
							if (mismatch != null)
								add(path, mismatch, instruction.source);
						}
					case _:
				}
			case IRIODeclareUninitialized(place):
				validatePlace(place, '$path.place', instruction.source, available, locals, nullProofs);
				switch place {
					case IRPLocal(localId):
						final local = locals.get(localId);
						if (local != null && local.initialState != IRISUninitialized)
							add(path, "uninitialized declaration requires an initially uninitialized local", instruction.source);
						if (local != null && !isUnmanagedDirectCarrier(local.type))
							add(path, "uninitialized declaration requires an unmanaged direct-value local", instruction.source);
						if (uninitializedCarrierDeclarationCount(localId, blocks) != 1)
							add(path, "uninitialized direct storage must have exactly one declaration", instruction.source);
						validateUninitializedCarrierFlow(localId, block, blocks, path, instruction.source);
					case _:
						add(path, "uninitialized declaration requires an automatic local place", instruction.source);
				}
			case IRIODeclareManagedCarrier(place, destroyImplementation):
				validatePlace(place, '$path.place', instruction.source, available, locals, nullProofs);
				validateImplementation(destroyImplementation, '$path.destroyImplementation', instruction.source);
				switch place {
					case IRPLocal(localId):
						final local = locals.get(localId);
						if (local != null && local.initialState != IRISUninitialized)
							add(path, "managed carrier declaration requires an initially uninitialized local", instruction.source);
						if (local != null && isUnmanagedDirectCarrier(local.type))
							add(path, "managed carrier declaration requires a value with managed lifetime", instruction.source);
						if (local != null)
							requireManagedCarrierLifecycle(local.type, destroyImplementation, "destroy", path, instruction.source);
						if (managedCarrierDeclarationCount(localId, blocks) != 1)
							add(path, "managed carrier storage must have exactly one declaration", instruction.source);
						validateManagedCarrierFlow(localId, block, blocks, path, instruction.source);
					case _:
						add(path, "managed carrier declaration requires an automatic local place", instruction.source);
				}
			case IRIOAcquireManagedCarrier(place, valueId, acquisition):
				validatePlace(place, '$path.place', instruction.source, available, locals, nullProofs);
				switch place {
					case IRPLocal(localId):
						if (managedCarrierDeclarationCount(localId,
							blocks) != 1) add(path, "managed carrier acquisition requires exactly one matching declaration", instruction.source);
					case _:
						add(path, "managed carrier acquisition requires an automatic local place", instruction.source);
				}
				final placeType = knownPlaceType(place, available, locals);
				final valueType = requireValue(valueId, '$path.value', instruction.source, available);
				if (placeType != null && valueType != null && typeKey(placeType) != typeKey(valueType))
					add(path, "managed carrier acquisition value does not match its carrier type", instruction.source);
				if (placeType != null)
					switch acquisition {
						case IRMCAMoveFresh:
							requireManagedCarrierType(placeType, path, instruction.source);
							final freshOwner = isFreshManagedCarrierValue(valueId, valueSites);
							if (!freshOwner) add(path,
								"move-fresh acquisition requires a newly constructed managed value, an owned call result, or another managed-carrier move",
								instruction.source);
						case IRMCARetainBorrowed(retainImplementation):
							validateImplementation(retainImplementation, '$path.acquisition.implementation', instruction.source);
							requireManagedCarrierLifecycle(placeType, retainImplementation, "retain", path, instruction.source);
					}
			case IRIOMoveManagedCarrier(place):
				validatePlace(place, '$path.place', instruction.source, available, locals, nullProofs);
				switch place {
					case IRPLocal(localId):
						if (managedCarrierDeclarationCount(localId,
							blocks) != 1) add(path, "managed carrier move requires exactly one matching declaration", instruction.source);
					case _:
						add(path, "managed carrier move requires an automatic local place", instruction.source);
				}
				final placeType = knownPlaceType(place, available, locals);
				if (placeType != null) {
					requireManagedCarrierType(placeType, path, instruction.source);
					if (instruction.result != null && typeKey(instruction.result.type) != typeKey(placeType))
						add(path, "managed carrier move result does not match its carrier type", instruction.source);
				}
			case IRIODefaultInitialize(place, from, to):
				validatePlace(place, '$path.place', instruction.source, available, locals, nullProofs);
				final initializedType = knownPlaceType(place, available, locals);
				switch initializedType {
					case IRTInstance(instanceId)
						if (isClassInstance(instanceId)
							|| isDirectAggregateInstance(instanceId)
							|| isTaggedEnumInstance(instanceId)
							|| isDirectInterfaceReference(instanceId)):
					case IRTDynamic:
					case _:
						add(path, "default initialization requires a direct record, tagged enum, interface reference, Dynamic, or concrete-class place",
							instruction.source);
				}
				if (from == IRISDestroyed)
					switch initializedType {
						case IRTInstance(instanceId) if (isClassInstance(instanceId)):
						case _:
							add(path, "destroyed storage can only be reset for a concrete class", instruction.source);
					}
				validateTransition(from, to, '$path.transition', instruction.source);
				if (from != IRISUninitialized && from != IRISDestroyed || to != IRISInitializing && to != IRISInitialized) {
					add(path, "default object initialization must begin uninitialized or destroyed and end initializing or initialized", instruction.source);
				}
			case IRIOInitialize(place, valueId, from, to):
				validatePlace(place, '$path.place', instruction.source, available, locals, nullProofs);
				final initializedType = requireValue(valueId, '$path.value', instruction.source, available);
				final initializePlaceType = knownPlaceType(place, available, locals);
				switch initializePlaceType {
					case IRTAtomic(_): add(path, "atomic storage must be initialized through its typed constructor operation", instruction.source);
					case _:
				}
				if (initializedType != null && initializePlaceType != null && typeKey(initializedType) != typeKey(initializePlaceType)) {
					add(path, "initializer value type does not match its place type", instruction.source);
				}
				validateTransition(from, to, '$path.transition', instruction.source);
				if (to != IRISInitialized) {
					add(path, "initialize instruction must end in initialized state", instruction.source);
				}
				switch place {
					case IRPLocal(localId):
						final key = nonNullLocalProofKey(localId);
						if (nullProofs.exists(valueId)) nullProofs.set(key, true); else nullProofs.remove(key);
					case _:
				}
			case IRIOInitializeFixedArray(place, values, from, to):
				validatePlace(place, '$path.place', instruction.source, available, locals, nullProofs);
				final arrayType = knownPlaceType(place, available, locals);
				switch arrayType {
					case IRTFixedArray(element, length, _):
						if (values.length != length) {
							add(path, ("fixed-array initializer provides " + values.length + " values for length " + length), instruction.source);
						}
						for (index => valueId in values) {
							final valueType = requireValue(valueId, '$path.value:$index', instruction.source, available);
							if (valueType != null && typeKey(valueType) != typeKey(element)) {
								add(path, 'fixed-array initializer value $index does not match the element type', instruction.source);
							}
						}
					case _:
						add(path, "fixed-array initialization requires a fixed-array place", instruction.source);
				}
				validateInitializeTransition(from, to, path, instruction.source);
			case IRIOZeroInitializeFixedArray(place, from, to):
				validatePlace(place, '$path.place', instruction.source, available, locals, nullProofs);
				switch place {
					case IRPLocal(localId):
						final local = locals.get(localId);
						if (local != null) {
							switch local.storage {
								case IRLSAutomatic:
								case _:
									add(path, "zero-initialized fixed-array storage must be an automatic local", instruction.source);
							}
						}
					case _:
						add(path, "zero-initialized fixed-array storage must be an automatic local", instruction.source);
				}
				switch knownPlaceType(place, available, locals) {
					case IRTFixedArray(element, length, _):
						switch HxcIRFixedArrayPolicy.zeroStorage(element, length) {
							case IRFASAutomatic(_, _):
							case IRFASInvalidLength(_):
								add(path, "zero-initialized fixed-array length must be positive", instruction.source);
							case IRFASUnsupportedElement:
								add(path, "zero-initialized fixed arrays require an exact-size integer, binary32, or binary64 element", instruction.source);
							case IRFASSizeOverflow(elementBytes, invalidLength):
								add(path, 'zero-initialized fixed-array size overflows the compiler policy: $invalidLength * $elementBytes bytes',
									instruction.source);
							case IRFASOverBudget(_, totalBytes, maximumBytes):
								add(path, 'zero-initialized fixed-array storage $totalBytes bytes exceeds the $maximumBytes-byte automatic limit',
									instruction.source);
						}
					case _:
						add(path, "zero-initialization requires a fixed-array place", instruction.source);
				}
				validateInitializeTransition(from, to, path, instruction.source);
			case IRIOInitializeSpan(place, sourceArray, from, to):
				validatePlace(place, '$path.place', instruction.source, available, locals, nullProofs);
				validatePlace(sourceArray, '$path.sourceArray', instruction.source, available, locals, nullProofs);
				final spanType = knownPlaceType(place, available, locals);
				final sourceType = knownPlaceType(sourceArray, available, locals);
				switch [spanType, sourceType] {
					case [IRTSpan(spanElement, _), IRTFixedArray(arrayElement, _, _)] if (typeKey(spanElement) == typeKey(arrayElement)):
					case [IRTSpan(_, _), IRTFixedArray(_, _, _)]:
						add(path, "span element type does not match its fixed-array source", instruction.source);
					case _:
						add(path, "span initialization requires a span place and fixed-array source", instruction.source);
				}
				validateInitializeTransition(from, to, path, instruction.source);
			case IRIOBorrowSpan(sourceArray):
				validatePlace(sourceArray, '$path.sourceArray', instruction.source, available, locals, nullProofs);
				final sourceType = knownPlaceType(sourceArray, available, locals);
				switch [instruction.result == null ? null : instruction.result.type, sourceType] {
					case [IRTSpan(spanElement, false), IRTFixedArray(arrayElement, _, _)] if (typeKey(spanElement) == typeKey(arrayElement)):
					case [IRTSpan(_, _), IRTFixedArray(_, _, _)]:
						add(path, "borrowed span result must be read-only and match its fixed-array element", instruction.source);
					case _:
						add(path, "borrowed span operation requires a span result and fixed-array source", instruction.source);
				}
			case IRIOBindVirtualTable(place, tableId):
				validatePlace(place, '$path.place', instruction.source, available, locals, nullProofs);
				validateStableId(tableId, '$path.tableId', instruction.source);
				final table = virtualTables.get(tableId);
				if (table == null) {
					add(path, 'virtual-table bind refers to unknown table `$tableId`', instruction.source);
				} else {
					final placeType = knownPlaceType(place, available, locals);
					if (placeType == null || typeKey(placeType) != typeKey(IRTInstance(table.classInstanceId))) {
						add(path, 'virtual-table bind `$tableId` does not match its concrete object place', instruction.source);
					}
				}
			case IRIOBoundsCheck(collection, indexValueId, policy):
				validatePlace(collection, '$path.collection', instruction.source, available, locals, nullProofs);
				switch knownPlaceType(collection, available, locals) {
					case IRTFixedArray(_, _, _) | IRTSpan(_, _):
					case _:
						add(path, "bounds check requires a fixed array or span", instruction.source);
				}
				final indexType = requireValue(indexValueId, '$path.index', instruction.source, available);
				final expectedIndexType = switch policy {
					case IRBPLoopGuarded(_, _, _): "abi:size";
					case IRBPCheckedAbort(_, _) | IRBPStaticProof(_, _): "i32";
				};
				if (indexType != null && typeKey(indexType) != expectedIndexType) {
					add(path,
						expectedIndexType == "abi:size" ? "compiler span-loop index must have size_t representation" : "safe source index must have Haxe Int representation",
						instruction.source);
				}
				validateBoundsPolicy(policy, '$path.policy', instruction.source, collection, indexValueId, instruction.id, block, available, locals,
					instructionSites, valueSites);
				final proofKey = collectionProofKey(collection, indexValueId);
				if (proofKey != null) {
					boundsProofs.set(proofKey, true);
				}
			case IRIONullCheck(valueId, policy):
				final checkedType = requireValue(valueId, '$path.value', instruction.source, available);
				if (checkedType != null) {
					switch checkedType {
						case IRTPointer(IRTInstance(instanceId), true) if (isClassInstance(instanceId)):
							nullProofs.set(valueId, true);
						case IRTPointer(_, true):
							nullProofs.set(valueId, true);
						case IRTString | IRTManagedString:
							nullProofs.set(valueId, true);
						case value if (isManagedArrayReference(value)):
							nullProofs.set(valueId, true);
						case value if (isTaggedOptionalType(value)):
							nullProofs.set(valueId, true);
						case _:
							add(path,
								"null check requires a nullable pointer, String, concrete-class reference, managed Array reference, or tagged scalar, record, or enum",
								instruction.source);
					}
				}
				validateNullCheckPolicy(policy, '$path.policy', instruction.source);
			case IRIOLifetime(place, from, to, reason):
				validatePlace(place, '$path.place', instruction.source, available, locals, nullProofs);
				validateTransition(from, to, '$path.transition', instruction.source);
				validateText(reason, '$path.reason', instruction.source);
		}
	}

	/** Reconstruct the divisor from its SSA definition, including one exact Int-to-Float promotion. */
	static function isNonzeroF64Divisor(valueId:String, sites:Map<String, HxcIRInstructionSite>):Bool {
		final site = sites.get(valueId);
		if (site == null)
			return false;
		return switch site.instruction.kind {
			case IRIOConvert(source, IRCNumericExact, IRTFloat(64), IRIStatic, null):
				final origin = sites.get(source);
				origin != null
				&& origin.instruction.result != null
				&& origin.instruction.result.type.match(IRTInt(32, _))
				&& HxcIRValidator.isNonzeroDivisionLiteral(origin.instruction);
			case _:
				HxcIRValidator.isNonzeroDivisionLiteral(site.instruction);
		}
	}

	/** True only for one directly materialized positive Haxe Int constant. */
	static function isPositiveI32Constant(site:Null<HxcIRInstructionSite>):Bool {
		if (site == null)
			return false;
		final result = site.instruction.result;
		if (result == null || !isSignedI32(result.type))
			return false;
		return switch site.instruction.kind {
			case IRIOConstant(IRCInt(value)):
				isCanonicalPositiveI32(value);
			case _:
				false;
		};
	}

	/** Match the exact fixed signed-32 carrier without a string projection. */
	static function isSignedI32(type:Null<HxcIRTypeRef>):Bool {
		return switch type {
			case IRTInt(32, true): true;
			case _: false;
		};
	}

	/** Recognize decimal 1 through INT32_MAX without host-Int overflow. */
	static function isCanonicalPositiveI32(value:String):Bool {
		if (!~/^[1-9][0-9]*$/.match(value))
			return false;
		final maximum = "2147483647";
		return value.length < maximum.length || value.length == maximum.length && value <= maximum;
	}

	function validateDynamicInstruction(instruction:HxcIRInstruction, operation:HxcIRDynamicInstruction, path:String, available:Map<String, HxcIRTypeRef>,
			blocks:Map<String, HxcIRBlock>, regions:Map<String, HxcIRCleanupRegion>):Void {
		function requireDynamicValue(valueId:String, role:String):Void {
			final type = requireValue(valueId, '$path.$role', instruction.source, available);
			if (type != null && type != IRTDynamic)
				add(path, 'Dynamic $role must have Dynamic type', instruction.source);
		}
		function requireDynamicResult():Void {
			if (instruction.result != null && instruction.result.type != IRTDynamic)
				add(path, "Dynamic operation result must have Dynamic type", instruction.source);
		}
		// The call returns the callee's exact value. Boxing it is a separate
		// instruction, so the value has its own root before a wrapper is allocated.
		function requireDynamicCallResult(shape:HxcIRDynamicCallShape):Void {
			final adapter = shape.resultTypeId == null ? null : dynamicTypes.get(shape.resultTypeId);
			final sourceType = adapter == null ? null : adapter.sourceType;
			if (sourceType == null)
				requireDynamicResult();
			else if (instruction.result != null && typeKey(instruction.result.type) != typeKey(sourceType))
				add(path, "Dynamic call result does not match the exact result type of its call shape", instruction.source);
		}
		function validateDynamicFailure(failure:HxcIRFailureEdge):Void {
			validateFailureEdge(failure, '$path.failure', instruction.source, available, blocks, regions);
			if (failure.kind != IRFResultError)
				add(path, "failing Dynamic operation requires a result-error edge", instruction.source);
		}
		switch operation {
			case IRDBox(valueId, operationId):
				final valueType = requireValue(valueId, '$path.value', instruction.source, available);
				final planned = requireDynamicOperation(operationId, '$path.operationId', instruction.source);
				if (planned != null)
					switch planned.kind {
						case IRDOKBox(typeId):
							final adapter = dynamicTypes.get(typeId);
							if (adapter != null
								&& valueType != null
								&& (adapter.sourceType == null
									|| typeKey(adapter.sourceType) != typeKey(valueType))) add(path,
									"Dynamic box operand does not match its exact adapter type", instruction.source);
						case _:
							add(path, ("Dynamic instruction requires a box operation, not `" + planned.id + "`"), instruction.source);
					}
				requireDynamicResult();
			case IRDBoxNull(operationId):
				final planned = requireDynamicOperation(operationId, '$path.operationId', instruction.source);
				if (planned != null)
					switch planned.kind {
						case IRDOKBox(typeId):
							final adapter = dynamicTypes.get(typeId);
							if (adapter != null
								&& (adapter.sourceType != null || adapter.category != IRDCNull || adapter.storage != IRDSInlineNull)) add(path,
									"Dynamic null box requires the canonical operand-free null adapter", instruction.source);
						case _:
							add(path, ("Dynamic instruction requires a box operation, not `" + planned.id + "`"), instruction.source);
					}
				requireDynamicResult();
			case IRDBoxTypeToken(operationId):
				final planned = requireDynamicOperation(operationId, '$path.operationId', instruction.source);
				if (planned != null)
					switch planned.kind {
						case IRDOKBox(typeId):
							final adapter = dynamicTypes.get(typeId);
							if (adapter != null
								&& (adapter.sourceType != null || adapter.category != IRDCTypeValue || adapter.storage != IRDSStaticToken)) add(path,
									"Dynamic type-token box requires an operand-free static-token adapter", instruction.source);
						case _:
							add(path, ("Dynamic instruction requires a box operation, not `" + planned.id + "`"), instruction.source);
					}
				requireDynamicResult();
			case IRDUnbox(valueId, operationId, failure):
				requireDynamicValue(valueId, "value");
				final planned = requireDynamicOperation(operationId, '$path.operationId', instruction.source);
				if (planned != null)
					switch planned.kind {
						case IRDOKUnbox(typeId):
							final adapter = dynamicTypes.get(typeId);
							if (adapter != null
								&& adapter.sourceType != null
								&& instruction.result != null
								&& typeKey(adapter.sourceType) != typeKey(instruction.result.type)) add(path,
									"Dynamic unbox result does not match its exact adapter type", instruction.source);
						case _:
							add(path, ("Dynamic instruction requires an unbox operation, not `" + planned.id + "`"), instruction.source);
					}
				validateDynamicFailure(failure);
			case IRDGet(receiverValueId, operationId, failure):
				requireDynamicValue(receiverValueId, "receiver");
				requireDynamicOperationKind(operationId, "get", path, instruction.source);
				requireDynamicResult();
				validateDynamicFailure(failure);
			case IRDSet(receiverValueId, valueId, operationId, failure):
				requireDynamicValue(receiverValueId, "receiver");
				requireDynamicValue(valueId, "value");
				requireDynamicOperationKind(operationId, "set", path, instruction.source);
				requireDynamicResult();
				validateDynamicFailure(failure);
			case IRDCall(callableValueId, arguments, operationId, failure):
				requireDynamicValue(callableValueId, "callable");
				for (index => argument in arguments)
					requireDynamicValue(argument, 'argument:$index');
				final planned = requireDynamicOperationKind(operationId, "call", path, instruction.source);
				if (planned != null)
					switch planned.kind {
						case IRDOKCall(_, callShapeId):
							final shape = dynamicCallShapes.get(callShapeId);
							if (shape != null && arguments.length != shape.parameterTypeIds.length)
								add(path,
									("Dynamic call provides " + arguments.length + " argument(s) for " + shape.parameterTypeIds.length + " parameter(s)"),
									instruction.source);
							if (shape != null) requireDynamicCallResult(shape);
						case _:
					}
				validateDynamicFailure(failure);
			case IRDInvoke(receiverValueId, arguments, operationId, failure):
				requireDynamicValue(receiverValueId, "receiver");
				for (index => argument in arguments)
					requireDynamicValue(argument, 'argument:$index');
				final planned = requireDynamicOperationKind(operationId, "invoke", path, instruction.source);
				if (planned != null)
					switch planned.kind {
						case IRDOKInvoke(_, callShapeId):
							final shape = dynamicCallShapes.get(callShapeId);
							if (shape != null && arguments.length != shape.parameterTypeIds.length)
								add(path,
									("Dynamic member call provides " + arguments.length + " argument(s) for " + shape.parameterTypeIds.length +
										" parameter(s)"),
									instruction.source);
							if (shape != null) requireDynamicCallResult(shape);
						case _:
					}
				validateDynamicFailure(failure);
			case IRDEqual(leftValueId, rightValueId, operationId):
				requireDynamicValue(leftValueId, "left");
				requireDynamicValue(rightValueId, "right");
				requireDynamicOperationKind(operationId, "equal", path, instruction.source);
				if (instruction.result != null && instruction.result.type != IRTBool)
					add(path, "Dynamic equality result must have Bool type", instruction.source);
			case IRDIsNull(valueId):
				requireDynamicValue(valueId, "null test");
				if (instruction.result != null && instruction.result.type != IRTBool)
					add(path, "Dynamic null test result must have Bool type", instruction.source);
		}
	}

	function requireDynamicOperation(id:String, path:String, source:HxcSourceSpan):Null<HxcIRDynamicOperation> {
		validateStableId(id, path, source);
		final operation = dynamicOperations.get(id);
		if (operation == null)
			add(path, 'unknown Dynamic operation `$id`', source);
		return operation;
	}

	function requireDynamicOperationKind(id:String, expected:String, path:String, source:HxcSourceSpan):Null<HxcIRDynamicOperation> {
		final operation = requireDynamicOperation(id, '$path.operationId', source);
		if (operation == null)
			return null;
		final actual = switch operation.kind {
			case IRDOKBox(_): "box";
			case IRDOKUnbox(_): "unbox";
			case IRDOKGet(_): "get";
			case IRDOKSet(_): "set";
			case IRDOKCall(_, _): "call";
			case IRDOKInvoke(_, _): "invoke";
			case IRDOKEqual(_, _): "equal";
		};
		if (actual != expected)
			add(path, ("Dynamic instruction requires a " + expected + " operation, not `" + operation.id + "`"), source);
		return operation;
	}

	function instructionProducesValue(kind:HxcIRInstructionKind):Bool {
		return switch kind {
			case IRIOConstant(_) | IRIOFunctionReference(_) | IRIOLoad(_) | IRIOAddress(_) | IRIOBorrowClassField(_) | IRIOBorrowSpan(_) |
				IRIOUnary(_, _, _) | IRIOBinary(_, _, _) | IRIOConvert(_, _, _, _, _) | IRIOConstructAggregate(_, _) | IRIOZeroAggregate(_) |
				IRIOConstructInterface(_, _, _) | IRIOUpcastInterface(_, _, _, _) | IRIOProject(_, _) | IRIOConstructTag(_, _, _) | IRIOMatchTag(_, _) |
				IRIOProjectTag(_, _, _, _) | IRIOAllocate(_, _, _, _) | IRIOMoveManagedCarrier(_) | IRIODynamic(_):
				true;
			case IRIOException(IREFrameSetJmp(_) | IREFramePayload(_)):
				true;
			case IRIOCall(call):
				call.returnType != IRTVoid;
			case IRIOAtomic(IRAInitialize(_, _)):
				false;
			case IRIOAtomic(_):
				true;
			case IRIOSequence(_) | IRIOStore(_, _) | IRIODeallocate(_, _) | IRIORetain(_, _) | IRIORelease(_, _) | IRIOTrace(_, _) |
				IRIODeclareUninitialized(_) | IRIODeclareManagedCarrier(_, _) | IRIOAcquireManagedCarrier(_, _, _) | IRIODefaultInitialize(_, _, _) |
				IRIOInitialize(_, _, _, _) | IRIOInitializeFixedArray(_, _, _, _) | IRIOZeroInitializeFixedArray(_, _, _) | IRIOInitializeSpan(_, _, _, _) |
				IRIOBindVirtualTable(_, _) | IRIOBoundsCheck(_, _, _) | IRIONullCheck(_, _) | IRIOLifetime(_, _, _, _) |
				IRIOException(IREFramePush(_) | IREFramePop(_) | IRECleanupPush(_) | IRECleanupRun(_) | IRECleanupDiscard(_)):
				false;
		}
	}

	/** Validate C11's atomic type, operand, result, and memory-order contracts. */
	function validateAtomicInstruction(instruction:HxcIRInstruction, operation:HxcIRAtomicInstruction, path:String, available:Map<String, HxcIRTypeRef>,
			locals:Map<String, HxcIRLocal>, nullProofs:Map<String, Bool>):Void {
		final place = atomicInstructionPlace(operation);
		validatePlace(place, '$path.place', instruction.source, available, locals, nullProofs);
		final element = switch knownPlaceType(place, available, locals) {
			case IRTAtomic(value): value;
			case _:
				add(path, "atomic operation requires an addressable atomic place", instruction.source);
				null;
		};

		function requireElement(valueId:String, role:String):Void {
			final actual = requireValue(valueId, '$path.$role', instruction.source, available);
			if (actual != null && element != null && typeKey(actual) != typeKey(element))
				add(path, 'atomic $role type does not match the storage element type', instruction.source);
		}
		function requireResult():Void
			if (instruction.result != null && element != null && typeKey(instruction.result.type) != typeKey(element))
				add(path, "atomic result type does not match the storage element type", instruction.source);
		function rejectLoadOrder(order:HxcIRMemoryOrder):Void
			switch order {
				case IRMO_Release | IRMO_AcquireRelease:
					add(path, "atomic load cannot use release or acquire-release ordering", instruction.source);
				case _:
			}
		function rejectStoreOrder(order:HxcIRMemoryOrder):Void
			switch order {
				case IRMO_Consume | IRMO_Acquire | IRMO_AcquireRelease:
					add(path, "atomic store cannot use consume, acquire, or acquire-release ordering", instruction.source);
				case _:
			}
		function validFailureOrder(success:HxcIRMemoryOrder, failure:HxcIRMemoryOrder):Bool
			return switch success {
				case IRMO_Relaxed: failure == IRMO_Relaxed;
				case IRMO_Consume: failure == IRMO_Relaxed || failure == IRMO_Consume;
				case IRMO_Acquire: failure == IRMO_Relaxed || failure == IRMO_Consume || failure == IRMO_Acquire;
				case IRMO_Release: failure == IRMO_Relaxed;
				case IRMO_AcquireRelease: failure == IRMO_Relaxed || failure == IRMO_Consume || failure == IRMO_Acquire;
				case IRMO_SequentiallyConsistent: failure == IRMO_Relaxed || failure == IRMO_Consume || failure == IRMO_Acquire || failure == IRMO_SequentiallyConsistent;
			};
		function requireIntegerFetch():Void
			if (element != null && typeKey(element) != typeKey(IRTInt(32, true)))
				add(path, "atomic fetch arithmetic and bitwise operations require an Int storage element", instruction.source);

		switch operation {
			case IRAInitialize(_, valueId):
				requireElement(valueId, "initializer");
			case IRALoad(_, order):
				rejectLoadOrder(order);
				requireResult();
			case IRAStore(_, valueId, order):
				requireElement(valueId, "storedValue");
				rejectStoreOrder(order);
				requireResult();
			case IRAExchange(_, valueId, _):
				requireElement(valueId, "replacement");
				requireResult();
			case IRACompareExchange(_, expectedValueId, replacementValueId, success, failure):
				requireElement(expectedValueId, "expected");
				requireElement(replacementValueId, "replacement");
				if (!validFailureOrder(success, failure))
					add(path, "atomic compare-exchange failure ordering is invalid or stronger than its success ordering", instruction.source);
				requireResult();
			case IRAFetchAdd(_, valueId, _) | IRAFetchSub(_, valueId, _) | IRAFetchAnd(_, valueId, _) | IRAFetchOr(_, valueId, _) | IRAFetchXor(_, valueId, _):
				requireElement(valueId, "operand");
				requireIntegerFetch();
				requireResult();
		}
	}

	/** Validate one contained-runtime operation without inferring C storage. */
	function validateExceptionInstruction(instruction:HxcIRInstruction, operation:HxcIRExceptionInstruction, path:String,
			exceptionRegions:Map<String, HxcIRExceptionRegion>, exceptionCleanups:Map<String, HxcIRExceptionCleanup>):Void {
		switch operation {
			case IREFramePush(regionId) | IREFramePop(regionId):
				if (!exceptionRegions.exists(regionId))
					add(path, 'exception operation names unknown region `$regionId`', instruction.source);
			case IREFrameSetJmp(regionId):
				if (!exceptionRegions.exists(regionId))
					add(path, 'exception setjmp names unknown region `$regionId`', instruction.source);
				if (instruction.result != null && instruction.result.type != IRTBool)
					add(path, "exception setjmp result must have Bool type", instruction.source);
			case IREFramePayload(regionId):
				final region = exceptionRegions.get(regionId);
				if (region == null)
					add(path, 'exception payload names unknown region `$regionId`', instruction.source);
				else if (instruction.result != null && instruction.result.id != region.payloadValueId)
					add(path, ("exception payload result must be `" + region.payloadValueId + "`"), instruction.source);
				if (instruction.result != null && instruction.result.type != IRTDynamic)
					add(path, "exception payload result must have Dynamic type", instruction.source);
			case IRECleanupPush(cleanupId) | IRECleanupRun(cleanupId) | IRECleanupDiscard(cleanupId):
				if (!exceptionCleanups.exists(cleanupId))
					add(path, 'exception cleanup operation names unknown cleanup `$cleanupId`', instruction.source);
		}
	}

	/**
		Prove that an interface upcast covers every reachable source table.

		The Haxe typer proves the nominal parent relationship before HxcIR exists.
		This independent check owns the representation rule: each source table must
		map exactly once to the target-interface table for the same concrete class.
		That prevents a malformed program from silently changing the object behind
		an interface value or guessing a table during C emission.
	**/
	function validateInterfaceUpcast(instruction:HxcIRInstruction, path:String, valueId:String, sourceInterfaceInstanceId:String,
			targetInterfaceInstanceId:String, tables:Array<HxcIRInterfaceUpcastTable>, available:Map<String, HxcIRTypeRef>):Void {
		final sourceInterface = requireDirectReferenceInstance(sourceInterfaceInstanceId, '$path.sourceInterfaceInstanceId', instruction.source);
		final targetInterface = requireDirectReferenceInstance(targetInterfaceInstanceId, '$path.targetInterfaceInstanceId', instruction.source);
		final valueType = requireValue(valueId, '$path.value', instruction.source, available);
		if (valueType != null && typeKey(valueType) != typeKey(IRTInstance(sourceInterfaceInstanceId)))
			add(path, "interface upcast source value does not match its declared source interface", instruction.source);
		if (instruction.result != null && typeKey(instruction.result.type) != typeKey(IRTInstance(targetInterfaceInstanceId)))
			add(path, "interface upcast result does not match its declared target interface", instruction.source);
		if (sourceInterfaceInstanceId == targetInterfaceInstanceId)
			add(path, "interface upcast must change to a distinct parent interface", instruction.source);

		final expectedSources:Array<HxcIRVirtualTable> = [];
		for (table in virtualTables) {
			final layout = virtualLayouts.get(table.layoutId);
			if (layout != null && layout.rootInstanceId == sourceInterfaceInstanceId)
				expectedSources.push(table);
		}
		expectedSources.sort((left, right) -> compareUtf8(left.id, right.id));
		if (tables.length == 0)
			add(path, "interface upcast requires at least one reachable source-table mapping", instruction.source);
		if (tables.length != expectedSources.length)
			add(path,
				("interface upcast has " + tables.length + " table mapping(s), but source interface `" + sourceInterfaceInstanceId + "` has "
					+ expectedSources.length + " reachable table(s)"),
				instruction.source);

		final mappedSources:Map<String, Bool> = [];
		var previousSourceId:Null<String> = null;
		for (index => pair in tables) {
			final pairPath = '$path.table:$index';
			validateStableId(pair.sourceTableId, '$pairPath.sourceTableId', instruction.source);
			validateStableId(pair.targetTableId, '$pairPath.targetTableId', instruction.source);
			if (mappedSources.exists(pair.sourceTableId)) {
				add(pairPath, ("interface upcast repeats source table `" + pair.sourceTableId + "`"), instruction.source);
			} else {
				mappedSources.set(pair.sourceTableId, true);
			}
			if (previousSourceId != null && compareUtf8(previousSourceId, pair.sourceTableId) >= 0)
				add(pairPath, "interface upcast table mappings must be strictly UTF-8 ordered by source table ID", instruction.source);
			previousSourceId = pair.sourceTableId;

			final sourceTable = virtualTables.get(pair.sourceTableId);
			final targetTable = virtualTables.get(pair.targetTableId);
			final sourceLayout = sourceTable == null ? null : virtualLayouts.get(sourceTable.layoutId);
			final targetLayout = targetTable == null ? null : virtualLayouts.get(targetTable.layoutId);
			if (sourceTable == null) {
				add(pairPath, ("interface upcast refers to unknown source table `" + pair.sourceTableId + "`"), instruction.source);
			} else if (sourceLayout == null || sourceInterface == null || sourceLayout.rootInstanceId != sourceInterfaceInstanceId) {
				add(pairPath, ("source table `" + pair.sourceTableId + "` does not implement `" + sourceInterfaceInstanceId + "`"), instruction.source);
			}
			if (targetTable == null) {
				add(pairPath, ("interface upcast refers to unknown target table `" + pair.targetTableId + "`"), instruction.source);
			} else if (targetLayout == null || targetInterface == null || targetLayout.rootInstanceId != targetInterfaceInstanceId) {
				add(pairPath, ("target table `" + pair.targetTableId + "` does not implement `" + targetInterfaceInstanceId + "`"), instruction.source);
			}
			if (sourceTable != null && targetTable != null && sourceTable.classInstanceId != targetTable.classInstanceId)
				add(pairPath, "interface upcast source and target tables must belong to the same concrete class", instruction.source);
		}
		for (expected in expectedSources)
			if (!mappedSources.exists(expected.id))
				add(path, ("interface upcast omits reachable source table `" + expected.id + "`"), instruction.source);
	}

	function validateCall(call:HxcIRCall, path:String, source:HxcSourceSpan, available:Map<String, HxcIRTypeRef>, blocks:Map<String, HxcIRBlock>,
			regions:Map<String, HxcIRCleanupRegion>, nullProofs:Map<String, Bool>):Void {
		validateTypeRef(call.returnType, '$path.returnType', source, true);
		validateBorrowedSpanCallContract(call, path, source, available);
		final argumentTypes:Array<Null<HxcIRTypeRef>> = [];
		for (index => argument in call.arguments) {
			argumentTypes.push(requireValue(argument, '$path.argument:$index', source, available));
		}
		switch call.dispatch {
			case IRCDDirect(functionId):
				final target = functions.get(functionId);
				if (target == null) {
					add(path, 'direct call refers to unknown function `$functionId`', source);
				} else {
					validateKnownCallSignature(call, argumentTypes, target.parameters, target.returnType, path, source);
					switch target.failureConvention {
						case IRFCInfallible:
						case IRFCStatus(kind):
							if (call.failure == null) {
								add(path, 'status-returning direct call `$functionId` requires an explicit failure edge', source);
							} else if (call.failure.kind != kind) {
								add(path, 'status-returning direct call `$functionId` failure kind does not match its target convention', source);
							}
					}
					if (StringTools.startsWith(functionId, "method.")
						&& call.arguments.length > 0
						&& !provesObject(nullProofs, call.arguments[0])) {
						add(path, 'direct instance call `$functionId` requires a preceding dominating receiver null check', source);
					}
				}
			case IRCDVirtual(slotId, receiverValueId):
				validateStableId(slotId, '$path.virtualSlot', source);
				final receiverType = requireValue(receiverValueId, '$path.receiver', source, available);
				final slot = virtualSlots.get(slotId);
				if (slot == null) {
					add(path, 'virtual call refers to unknown slot `$slotId`', source);
				} else {
					final expectedReceiver = IRTPointer(IRTInstance(slot.ownerInstanceId), true);
					if (receiverType != null && typeKey(receiverType) != typeKey(expectedReceiver)) {
						add(path, ("virtual call receiver does not match slot `" + slotId + "` owner `" + slot.ownerInstanceId + "`"), source);
					}
					final parameters:Array<HxcIRParameter> = [];
					for (index => parameterType in slot.parameterTypes)
						parameters.push({id: 'virtual.argument.$index', type: parameterType, source: slot.source});
					validateKnownCallSignature(call, argumentTypes, parameters, slot.returnType, path, source);
				}
				if (!provesObject(nullProofs, receiverValueId))
					add(path, 'virtual call receiver `$receiverValueId` requires a preceding dominating null check', source);
				if (call.failure != null)
					add(path, "virtual calls are infallible in the admitted dispatch slice", source);
			case IRCDInterface(interfaceTypeId, slotId, receiverValueId):
				requireDirectReferenceInstance(interfaceTypeId, '$path.interfaceType', source);
				validateStableId(slotId, '$path.interfaceSlot', source);
				final receiverType = requireValue(receiverValueId, '$path.receiver', source, available);
				if (receiverType != null && typeKey(receiverType) != typeKey(IRTInstance(interfaceTypeId)))
					add(path, 'interface call receiver does not have interface value type `$interfaceTypeId`', source);
				final slot = virtualSlots.get(slotId);
				if (slot == null) {
					add(path, 'interface call refers to unknown slot `$slotId`', source);
				} else {
					if (slot.ownerInstanceId != interfaceTypeId)
						add(path, ("interface call slot `" + slotId + "` belongs to `" + slot.ownerInstanceId + "`, not `" + interfaceTypeId + "`"), source);
					final parameters:Array<HxcIRParameter> = [];
					for (index => parameterType in slot.parameterTypes)
						parameters.push({id: 'interface.argument.$index', type: parameterType, source: slot.source});
					validateKnownCallSignature(call, argumentTypes, parameters, slot.returnType, path, source);
				}
				if (call.failure != null)
					add(path, "interface calls are infallible in the admitted dispatch slice", source);
			case IRCDClosure(callableValueId):
				final callableType = requireValue(callableValueId, '$path.callable', source, available);
				if (callableType != null) {
					final signature = callableSignature(callableType);
					if (signature == null) {
						add(path, 'closure call value `$callableValueId` does not have a callable representation', source);
					} else {
						final signatureParameters:Array<HxcIRParameter> = [];
						for (index => parameter in signature.parameters)
							signatureParameters.push({id: 'closure.argument.$index', type: parameter, source: source});
						validateKnownCallSignature(call, argumentTypes, signatureParameters, signature.result, path, source);
					}
				}
			case IRCDNative(symbol):
				validateStableId(symbol, '$path.nativeSymbol', source);
			case IRCDRuntime(featureId, operationId):
				validateStableId(featureId, '$path.runtimeFeature', source);
				validateStableId(operationId, '$path.runtimeOperation', source);
				if (featureId == "io") {
					validateHostedOutputCall(call, argumentTypes, path, source);
				} else if (featureId == "array") {
					validateManagedArrayCall(call, argumentTypes, path, source, nullProofs);
				} else if (featureId == "string-map" || featureId == "gc-string-map") {
					validateStringMapCall(call, argumentTypes, path, source);
				} else if (featureId == "iterator" || featureId == "gc-iterator") {
					validateIteratorCall(call, argumentTypes, path, source);
				} else if (featureId == "int-map") {
					validateIntMapCall(call, argumentTypes, path, source);
				} else if (featureId == "bytes") {
					validateManagedBytesCall(call, argumentTypes, path, source);
					if (operationId == "of-string-utf8" && call.arguments.length > 0 && !nullProofs.exists(call.arguments[0]))
						add(path, "Bytes.ofString requires a preceding dominating String null check", source);
				} else if (featureId == "bytes-string") {
					validateBytesStringCall(call, argumentTypes, path, source);
				} else if (featureId == "string") {
					validateManagedStringCall(call, argumentTypes, path, source);
				} else if (featureId == "string-lower-case") {
					validateManagedStringCaseCall(call, argumentTypes, path, source);
					if (call.arguments.length > 0 && !nullProofs.exists(call.arguments[0]))
						add(path, "String.toLowerCase requires a preceding dominating receiver null check", source);
				} else if (featureId == "string-float") {
					validateManagedStringFloatCall(call, argumentTypes, path, source);
				} else if (featureId == "string-scalar") {
					validateStringScalarCall(call, argumentTypes, path, source);
					final requiresReceiverProof = switch operationId {
						case "char-at" | "char-code-at" | "index-of" | "last-index-of" | "length" | "substr" | "substring": true;
						case _: false;
					};
					if (requiresReceiverProof && call.arguments.length > 0 && !nullProofs.exists(call.arguments[0]))
						add(path, 'String.$operationId requires a preceding dominating receiver null check', source);
					if ((operationId == "index-of" || operationId == "last-index-of")
						&& call.arguments.length > 1
						&& !nullProofs.exists(call.arguments[1]))
						add(path, 'String.$operationId requires a preceding dominating needle null check', source);
				} else if (featureId == "string-split") {
					validateStringSplitCall(call, argumentTypes, path, source);
					if (call.arguments.length > 0 && !nullProofs.exists(call.arguments[0]))
						add(path, "String.split requires a preceding dominating receiver null check", source);
					if (call.arguments.length > 1 && !nullProofs.exists(call.arguments[1]))
						add(path, "String.split requires a preceding dominating delimiter null check", source);
				} else if (featureId == "array-join") {
					validateArrayJoinCall(call, argumentTypes, path, source);
					if (call.arguments.length > 1 && !nullProofs.exists(call.arguments[1]))
						add(path, "Array.join requires a preceding dominating separator null check", source);
				} else if (featureId == "date-time") {
					validateDateTimeCall(call, argumentTypes, path, source);
				}
			case IRCDIntrinsic(intrinsicId):
				validateStableId(intrinsicId, '$path.intrinsic', source);
		}
		if (call.failure != null) {
			validateFailureEdge(call.failure, '$path.failure', source, available, blocks, regions);
		}
	}

	/** Require a span-return call to echo the exact contract of its direct target. */
	function validateBorrowedSpanCallContract(call:HxcIRCall, path:String, source:HxcSourceSpan, available:Map<String, HxcIRTypeRef>):Void {
		final targetContract = switch call.dispatch {
			case IRCDDirect(functionId):
				final target = functions.get(functionId);
				target == null ? null : target.borrowedSpanReturn;
			case _:
				null;
		};
		switch [call.borrowedSpanReturn, targetContract] {
			case [null, null]:
			case [IRBSRReceiverField(actual), IRBSRReceiverField(expected)] if (actual == expected):
			case [null, IRBSRReceiverField(expected)]:
				add('$path.borrowedSpanReturn', 'direct span-return call omitted target receiver contract `$expected`', source);
			case [IRBSRReceiverField(actual), null]:
				add('$path.borrowedSpanReturn', 'call fabricates receiver span contract `$actual` without a matching direct target', source);
			case [IRBSRReceiverField(actual), IRBSRReceiverField(expected)]:
				add('$path.borrowedSpanReturn', 'call receiver span contract `$actual` does not match target contract `$expected`', source);
		}
		if (call.borrowedSpanReturn != null)
			switch call.returnType {
				case IRTSpan(_, false):
				case _:
					add('$path.borrowedSpanReturn', "receiver span call contract requires a read-only span result", source);
			}
		switch [call.dispatch, call.borrowedSpanReturn] {
			case [IRCDDirect(functionId), IRBSRReceiverField(receiverParameterId)]:
				final target = functions.get(functionId);
				if (target != null) {
					var receiverIndex = -1;
					for (index => parameter in target.parameters)
						if (parameter.id == receiverParameterId)
							receiverIndex = index;
					if (receiverIndex < 0 || receiverIndex >= call.arguments.length) {
						add('$path.borrowedSpanReturn', 'receiver span contract cannot resolve caller argument for `$receiverParameterId`', source);
					} else {
						final ownerId = call.arguments[receiverIndex];
						final ownerType = available.get(ownerId);
						if (ownerType == null || !isConcreteClassReference(ownerType))
							add('$path.borrowedSpanReturn', 'receiver span result owner `$ownerId` is not a live concrete class reference', source);
					}
				}
			case _:
		}
	}

	function validateManagedArrayCall(call:HxcIRCall, argumentTypes:Array<Null<HxcIRTypeRef>>, path:String, source:HxcSourceSpan,
			nullProofs:Map<String, Bool>):Void {
		final operationId = switch call.dispatch {
			case IRCDRuntime("array", value): value;
			case _: return;
		};
		final firstArgumentType = argumentTypes.length == 0 ? null : argumentTypes[0];
		final receiverElement = firstArgumentType == null ? null : managedArrayElement(firstArgumentType);
		final secondArgumentType = argumentTypes.length < 2 ? null : argumentTypes[1];
		final thirdArgumentType = argumentTypes.length < 3 ? null : argumentTypes[2];
		final returnsReceiverSpecialization = switch firstArgumentType {
			case null: false;
			case receiverType: typeKey(call.returnType) == typeKey(receiverType);
		};
		switch operationId {
			case "create-literal":
				final resultElement = managedArrayElement(call.returnType);
				if (resultElement == null) {
					add(path, "Array literal creation must return a managed Array instance", source);
				} else {
					for (index => argumentType in argumentTypes)
						if (argumentType != null && typeKey(argumentType) != typeKey(resultElement))
							add(path, 'Array literal element $index does not match its managed element type', source);
				}
			case "copy":
				if (argumentTypes.length != 1 || receiverElement == null) {
					add(path, "Array.copy requires one managed Array and returns the same exact Array specialization", source);
				} else {
					switch argumentTypes[0] {
						case null:
							add(path, "Array.copy requires one managed Array and returns the same exact Array specialization", source);
						case sourceType:
							if (typeKey(call.returnType) != typeKey(sourceType)) add(path,
								"Array.copy requires one managed Array and returns the same exact Array specialization", source);
					}
				}
			case "length":
				if (argumentTypes.length != 1 || receiverElement == null || typeKey(call.returnType) != typeKey(IRTInt(32, true)))
					add(path, "Array.length requires one managed Array argument and returns Haxe Int", source);
			case "pop" | "shift":
				final taggedPayload = switch call.returnType {
					case IRTNullable(payload, IRNTagged): payload;
					case _: null;
				};
				final returnsTaggedElement = receiverElement != null
					&& taggedPayload != null
					&& typeKey(taggedPayload) == typeKey(receiverElement);
				final returnsExactNullableElement = receiverElement != null
					&& typeKey(call.returnType) == typeKey(receiverElement)
					&& hasExactNullCarrier(receiverElement);
				if (argumentTypes.length != 1 || receiverElement == null || (!returnsTaggedElement && !returnsExactNullableElement)) {
					add(path,
						'Array.$operationId requires one managed Array and returns either a tagged optional element or the same element carrier when that carrier represents null exactly',
						source);
				}
			case "splice-one-discard":
				if (argumentTypes.length != 2
					|| receiverElement == null
					|| secondArgumentType == null
					|| typeKey(secondArgumentType) != typeKey(IRTInt(32, true))
					|| call.returnType != IRTVoid) {
					add(path, "discarded Array.splice(pos, 1) requires one managed Array plus a Haxe Int position and returns Void", source);
				}
			case "splice-one-copy":
				if (argumentTypes.length != 2
					|| receiverElement == null
					|| secondArgumentType == null
					|| typeKey(secondArgumentType) != typeKey(IRTInt(32, true))
					|| !returnsReceiverSpecialization) {
					add(path, "returned Array.splice(pos, 1) requires one managed Array plus a Haxe Int position and returns the same specialization", source);
				}
			case "splice-discard":
				if (argumentTypes.length != 3
					|| receiverElement == null
					|| secondArgumentType == null
					|| thirdArgumentType == null
					|| typeKey(secondArgumentType) != typeKey(IRTInt(32, true))
					|| typeKey(thirdArgumentType) != typeKey(IRTInt(32, true))
					|| call.returnType != IRTVoid) {
					add(path, "discarded Array.splice(pos, len) requires one managed Array plus two Haxe Int values and returns Void", source);
				}
			case "splice-copy":
				if (argumentTypes.length != 3
					|| receiverElement == null
					|| secondArgumentType == null
					|| thirdArgumentType == null
					|| typeKey(secondArgumentType) != typeKey(IRTInt(32, true))
					|| typeKey(thirdArgumentType) != typeKey(IRTInt(32, true))
					|| !returnsReceiverSpecialization) {
					add(path, "returned Array.splice(pos, len) requires one managed Array plus two Haxe Int values and returns the same specialization",
						source);
				}
			case "insert":
				if (argumentTypes.length != 3
					|| receiverElement == null
					|| secondArgumentType == null
					|| thirdArgumentType == null
					|| typeKey(secondArgumentType) != typeKey(IRTInt(32, true))
					|| typeKey(thirdArgumentType) != typeKey(receiverElement)
					|| call.returnType != IRTVoid) {
					add(path, "Array.insert requires managed Array + Haxe Int + matching element and returns Void", source);
				}
			case "get-checked":
				if (argumentTypes.length != 2 || receiverElement == null || secondArgumentType == null) {
					add(path, "checked Array indexing requires managed Array + Haxe Int and returns its element type", source);
				} else if (typeKey(secondArgumentType) != typeKey(IRTInt(32, true))
					|| typeKey(call.returnType) != typeKey(receiverElement)) {
					add(path, "checked Array indexing requires managed Array + Haxe Int and returns its element type", source);
				}
			case "push":
				if (argumentTypes.length != 2 || receiverElement == null || secondArgumentType == null) {
					add(path, "Array.push requires managed Array + matching element and returns the new Haxe Int length", source);
				} else if (typeKey(secondArgumentType) != typeKey(receiverElement)
					|| typeKey(call.returnType) != typeKey(IRTInt(32, true))) {
					add(path, "Array.push requires managed Array + matching element and returns the new Haxe Int length", source);
				}
			case "resize-zero":
				if (argumentTypes.length != 1 || receiverElement == null || call.returnType != IRTVoid)
					add(path, "Array.resize(0) requires one managed Array and returns Void", source);
				if (call.arguments.length > 0 && !nullProofs.exists(call.arguments[0]))
					add(path, "Array.resize(0) requires a preceding dominating receiver null check", source);
			case "resize-default":
				final hasDefault = receiverElement != null && (hasExactNullCarrier(receiverElement) || switch receiverElement {
					case IRTBool | IRTInt(_, _) | IRTFloat(_): true;
					case _: false;
				});
				if (argumentTypes.length != 2
					|| receiverElement == null
					|| secondArgumentType == null
					|| typeKey(secondArgumentType) != typeKey(IRTInt(32, true))
					|| call.returnType != IRTVoid
					|| !hasDefault)
					add(path, "Array.resize requires one managed Array with an exact static default plus a Haxe Int length and returns Void", source);
				if (call.arguments.length > 0 && !nullProofs.exists(call.arguments[0]))
					add(path, "Array.resize requires a preceding dominating receiver null check", source);
			case "set":
				if (argumentTypes.length != 3 || receiverElement == null || secondArgumentType == null || thirdArgumentType == null) {
					add(path, "Array indexed assignment requires managed Array + Haxe Int + matching element", source);
				} else if (typeKey(secondArgumentType) != typeKey(IRTInt(32, true))
					|| typeKey(thirdArgumentType) != typeKey(receiverElement)
					|| typeKey(call.returnType) != typeKey(receiverElement)) {
					add(path, "Array indexed assignment requires managed Array + Haxe Int + matching element", source);
				}
			case "set-grow":
				final hasDefault = receiverElement != null && (hasExactNullCarrier(receiverElement) || switch receiverElement {
					case IRTBool | IRTInt(_, _) | IRTFloat(_): true;
					case _: false;
				});
				if (argumentTypes.length != 3
					|| receiverElement == null
					|| secondArgumentType == null
					|| thirdArgumentType == null
					|| typeKey(secondArgumentType) != typeKey(IRTInt(32, true))
					|| typeKey(thirdArgumentType) != typeKey(receiverElement)
					|| typeKey(call.returnType) != typeKey(receiverElement)
					|| !hasDefault) {
					add(path, "sparse Array indexed assignment requires managed Array + Haxe Int + matching element with an exact static default", source);
				}
			case "sort":
				if (argumentTypes.length != 2 || receiverElement == null || secondArgumentType == null || call.returnType != IRTVoid) {
					add(path, "Array.sort requires one managed Array plus an exact element comparator and returns Void", source);
				} else {
					switch secondArgumentType {
						case IRTFunction(parameters, IRTInt(32, true))
							if (parameters.length == 2
								&& typeKey(parameters[0]) == typeKey(receiverElement)
								&& typeKey(parameters[1]) == typeKey(receiverElement)):
						case _:
							add(path, "Array.sort comparator must accept two exact element values and return Haxe Int", source);
					}
				}
			case _:
				add(path, 'array runtime call names unsupported operation `$operationId`', source);
		}
		validateCleanupFreeStatusAbort(call.failure, path, source, "managed Array operation");
	}

	function validateStringSplitCall(call:HxcIRCall, argumentTypes:Array<Null<HxcIRTypeRef>>, path:String, source:HxcSourceSpan):Void {
		final operationId = switch call.dispatch {
			case IRCDRuntime("string-split", value): value;
			case _: return;
		};
		final resultElement = managedArrayElement(call.returnType);
		if (operationId != "split"
			|| argumentTypes.length != 2
			|| (argumentTypes[0] != IRTString && argumentTypes[0] != IRTManagedString)
			|| (argumentTypes[1] != IRTString && argumentTypes[1] != IRTManagedString)
			|| resultElement != IRTManagedString) {
			add(path, "String.split requires receiver + delimiter Strings and returns managed Array<String>", source);
		}
		validateCleanupFreeStatusAbort(call.failure, path, source, "String.split operation");
	}

	function validateArrayJoinCall(call:HxcIRCall, argumentTypes:Array<Null<HxcIRTypeRef>>, path:String, source:HxcSourceSpan):Void {
		final operationId = switch call.dispatch {
			case IRCDRuntime("array-join", value): value;
			case _: return;
		};
		final receiverElement = argumentTypes.length == 0 ? null : managedArrayElement(argumentTypes[0]);
		if (operationId != "join"
			|| argumentTypes.length != 2
			|| receiverElement != IRTManagedString
			|| (argumentTypes[1] != IRTString && argumentTypes[1] != IRTManagedString)
			|| call.returnType != IRTManagedString) {
			add(path, "Array.join requires managed Array<String> + separator String and returns managed String", source);
		}
		validateCleanupFreeStatusAbort(call.failure, path, source, "Array.join operation");
	}

	function managedArrayElement(type:Null<HxcIRTypeRef>):Null<HxcIRTypeRef> {
		final instanceId = switch type {
			case IRTInstance(value): value;
			case _: return null;
		};
		final instance = typeInstances.get(instanceId);
		if (instance == null || instance.arguments.length != 1)
			return null;
		return switch instance.representation {
			case IRRManaged("array") | IRRManaged("gc"): instance.arguments[0];
			case _: null;
		};
	}

	/** Whether this validated IR carrier can represent Haxe null without a tag. */
	function hasExactNullCarrier(type:HxcIRTypeRef):Bool {
		return switch type {
			case IRTString | IRTManagedString | IRTPointer(_, true): true;
			case IRTInstance(instanceId): final instance = typeInstances.get(instanceId); instance != null && switch instance.representation {
					case IRRManaged(_): true;
					case _: false;
				};
			case _:
				false;
		};
	}

	/** True when an HxcIR instance is the managed pointer carrier for Array<T>. */
	function isManagedArrayReference(type:HxcIRTypeRef):Bool
		return managedArrayElement(type) != null;

	/**
	 * Whether an Array uses explicit retain/release rather than collector roots.
	 *
	 * Both representations are managed pointers, but only `managed("array")`
	 * can cross a join through the runtime Array lifecycle. A
	 * `managed("gc")` Array must remain visible to the precise collector instead.
	 */
	function isReferenceCountedArray(type:HxcIRTypeRef):Bool {
		final instanceId = switch type {
			case IRTInstance(value): value;
			case _: return false;
		};
		final instance = typeInstances.get(instanceId);
		if (instance == null || instance.arguments.length != 1)
			return false;
		return switch instance.representation {
			case IRRManaged("array"): true;
			case _: false;
		};
	}

	static function isArrayRuntimeImplementation(implementation:HxcIRImplementation):Bool
		return switch implementation {
			case IRIRuntime("array"): true;
			case _: false;
		};

	/** Validate the closed first Map<String, V> runtime operation family. */
	function validateStringMapCall(call:HxcIRCall, argumentTypes:Array<Null<HxcIRTypeRef>>, path:String, source:HxcSourceSpan):Void {
		final collector = switch call.dispatch {
			case IRCDRuntime("gc-string-map", _): true;
			case _: false;
		};
		final operationId = switch call.dispatch {
			case IRCDRuntime("string-map", value) | IRCDRuntime("gc-string-map", value): value;
			case _: return;
		};
		final receiverType = argumentTypes.length == 0 ? null : argumentTypes[0];
		final receiverValue = managedStringMapValue(receiverType, collector);
		// A map key may be a compile-time-backed String view (`IRTString`) or
		// a runtime-owned String (`IRTManagedString`). Both carry the same
		// immutable Haxe String value; ownership changes how long its bytes
		// live, not whether StringMap may hash and compare it.
		final hasStringKey = argumentTypes.length > 1 && (argumentTypes[1] == IRTString || argumentTypes[1] == IRTManagedString);
		final returnsBool = call.returnType == IRTBool;
		switch operationId {
			case "create":
				if (argumentTypes.length != 0 || managedStringMapValue(call.returnType, collector) == null)
					add(path, "StringMap creation takes no arguments and returns one exact Map<String, V> specialization", source);
			case "set":
				final storedType = argumentTypes.length > 2 ? argumentTypes[2] : null;
				if (argumentTypes.length != 3
					|| receiverValue == null
					|| !hasStringKey
					|| storedType == null
					|| typeKey(storedType) != typeKey(receiverValue)
					|| call.returnType != IRTVoid)
					add(path, "StringMap.set requires map + String + exact value and returns Void", source);
			case "clear":
				if (argumentTypes.length != 1 || receiverValue == null || call.returnType != IRTVoid)
					add(path, "StringMap.clear requires one map and returns Void", source);
			case "copy":
				final expectedReturnKey = receiverType == null ? null : typeKey(receiverType);
				if (argumentTypes.length != 1
					|| receiverValue == null
					|| expectedReturnKey == null
					|| typeKey(call.returnType) != expectedReturnKey)
					add(path, "StringMap.copy requires one map and returns the same exact Map<String, V> specialization", source);
			case "iterator":
				final resultElement = managedIteratorElement(call.returnType);
				final resultElementKey = resultElement == null ? null : typeKey(resultElement);
				final receiverValueKey = receiverValue == null ? null : typeKey(receiverValue);
				if (argumentTypes.length != 1 || receiverValueKey == null || resultElementKey == null || resultElementKey != receiverValueKey)
					add(path, "StringMap.iterator requires one map and returns Iterator<V> for the exact stored V", source);
			case "keys":
				final element = managedIteratorElement(call.returnType);
				if (argumentTypes.length != 1 || receiverValue == null || (element != IRTString && element != IRTManagedString))
					add(path, "StringMap.keys requires one map and returns Iterator<String>", source);
			case "key-value-iterator":
				if (argumentTypes.length != 1 || receiverValue == null || managedIteratorElement(call.returnType) == null)
					add(path, "StringMap.keyValueIterator requires one map and returns one exact pair Iterator", source);
			case "to-string":
				if (argumentTypes.length != 1 || receiverValue == null || call.returnType != IRTManagedString)
					add(path, "StringMap.toString requires one primitive map and returns managed String", source);
			case "exists" | "remove":
				if (argumentTypes.length != 2 || receiverValue == null || !hasStringKey || !returnsBool)
					add(path, 'StringMap.$operationId requires map + String and returns Bool', source);
			case "get":
				final expectedReturnKey = receiverValue == null ? null : typeKey(switch receiverValue {
					case IRTString | IRTManagedString: receiverValue;
					case _: IRTNullable(receiverValue, IRNTagged);
				});
				if (argumentTypes.length != 2
					|| receiverValue == null
					|| !hasStringKey
					|| expectedReturnKey == null
					|| typeKey(call.returnType) != expectedReturnKey)
					add(path, "StringMap.get requires map + String and returns the value family's nullable carrier", source);
			case _:
				add(path, 'string-map runtime call names unsupported operation `$operationId`', source);
		}
		validateCleanupFreeStatusAbort(call.failure, path, source, "managed StringMap operation");
	}

	/**
		Return V only for the exact managed `Map<String, V>` HxcIR shape.

		The String key remains explicit even though hxrt specializes its table for
		String keys; this prevents a later pass from accepting another map family
		merely because its runtime feature name happens to match.
	**/
	function managedStringMapValue(type:Null<HxcIRTypeRef>, collector:Bool = false):Null<HxcIRTypeRef> {
		final instanceId = switch type {
			case IRTInstance(value): value;
			case _: return null;
		};
		final instance = typeInstances.get(instanceId);
		if (instance == null || instance.arguments.length != 2)
			return null;
		if (instance.arguments[0] != IRTString && (!collector || instance.arguments[0] != IRTManagedString))
			return null;
		return switch instance.representation {
			case IRRManaged("string-map") if (!collector): instance.arguments[1];
			case IRRManaged("gc") if (collector
				&& StringTools.startsWith(instance.id, "instance.haxe-gc-string-map.")): instance.arguments[1];
			case _: null;
		};
	}

	/** Return E only for the exact managed standard Iterator<E> shape. */
	function managedIteratorElement(type:Null<HxcIRTypeRef>):Null<HxcIRTypeRef> {
		final instanceId = switch type {
			case IRTInstance(value): value;
			case _: return null;
		};
		final instance = typeInstances.get(instanceId);
		if (instance == null || instance.arguments.length != 1)
			return null;
		return switch instance.representation {
			case IRRManaged("iterator"): instance.arguments[0];
			case _: null;
		};
	}

	/** Validate shared-cursor hasNext and typed ownership-moving next calls. */
	function validateIteratorCall(call:HxcIRCall, argumentTypes:Array<Null<HxcIRTypeRef>>, path:String, source:HxcSourceSpan):Void {
		final operationId = switch call.dispatch {
			case IRCDRuntime("iterator", value): value;
			case IRCDRuntime("gc-iterator", value):
				// Only the creation differs; both cursors share `hasNext` and `next`.
				if (value != "create-array-values" && value != "create-array-key-values")
					add(path, 'gc-iterator runtime call names unsupported operation `$value`', source);
				value;
			case _: return;
		};
		final element = argumentTypes.length == 0 ? null : managedIteratorElement(argumentTypes[0]);
		final elementKey = element == null ? null : typeKey(element);
		switch operationId {
			case "create-array-values":
				final arrayElement = argumentTypes.length == 1 ? managedArrayElement(argumentTypes[0]) : null;
				final resultElement = managedIteratorElement(call.returnType);
				final hasMatchingElement = arrayElement != null
					&& resultElement != null
					&& typeKey(arrayElement) == typeKey(resultElement);
				if (!hasMatchingElement)
					add(path, "ArrayIterator creation requires one Array<E> and returns Iterator<E>", source);
			case "create-array-key-values":
				final arrayElement = argumentTypes.length == 1 ? managedArrayElement(argumentTypes[0]) : null;
				final resultElement = managedIteratorElement(call.returnType);
				final keyType = resultElement == null ? null : aggregateFieldType(resultElement, "key");
				final valueType = resultElement == null ? null : aggregateFieldType(resultElement, "value");
				final hasIntKey = keyType != null && typeKey(keyType) == typeKey(IRTInt(32, true));
				final hasMatchingValue = arrayElement != null && valueType != null && typeKey(arrayElement) == typeKey(valueType);
				if (resultElement == null || !hasIntKey || !hasMatchingValue)
					add(path, "ArrayKeyValueIterator creation requires one Array<E> and returns Iterator<{key:Int,value:E}>", source);
			case "has-next":
				if (argumentTypes.length != 1 || element == null || call.returnType != IRTBool)
					add(path, "Iterator.hasNext requires one Iterator<E> and returns Bool", source);
			case "next":
				if (argumentTypes.length != 1 || elementKey == null || typeKey(call.returnType) != elementKey)
					add(path, "Iterator.next requires one Iterator<E> and returns the exact E", source);
			case _:
				add(path, 'iterator runtime call names unsupported operation `$operationId`', source);
		}
		validateCleanupFreeStatusAbort(call.failure, path, source, "managed Iterator operation");
	}

	static function isIteratorRuntimeImplementation(implementation:HxcIRImplementation):Bool
		return switch implementation {
			case IRIRuntime("iterator"): true;
			case _: false;
		};

	/** True only for an exact validated managed `Map<String, V>` carrier. */
	function isManagedStringMapReference(type:HxcIRTypeRef):Bool
		return managedStringMapValue(type) != null;

	static function isStringMapRuntimeImplementation(implementation:HxcIRImplementation):Bool
		return switch implementation {
			case IRIRuntime("string-map"): true;
			case _: false;
		};

	/** Validate the bounded `Map<Int, Bool>` runtime family. */
	function validateIntMapCall(call:HxcIRCall, argumentTypes:Array<Null<HxcIRTypeRef>>, path:String, source:HxcSourceSpan):Void {
		final operationId = switch call.dispatch {
			case IRCDRuntime("int-map", value): value;
			case _: return;
		};
		final receiver = argumentTypes.length == 0 ? null : argumentTypes[0];
		final hasReceiver = isManagedIntBoolMap(receiver);
		final receiverTypeKey = receiver == null ? null : typeKey(receiver);
		final keyType = argumentTypes.length > 1 ? argumentTypes[1] : null;
		final hasIntKey = keyType != null && typeKey(keyType) == typeKey(IRTInt(32, true));
		switch operationId {
			case "create":
				if (argumentTypes.length != 0 || !isManagedIntBoolMap(call.returnType))
					add(path, "IntMap creation takes no arguments and returns Map<Int, Bool>", source);
			case "set":
				if (argumentTypes.length != 3 || !hasReceiver || !hasIntKey || argumentTypes[2] != IRTBool || call.returnType != IRTVoid)
					add(path, "IntMap.set requires Map<Int, Bool> + Int + Bool and returns Void", source);
			case "exists":
				if (argumentTypes.length != 2 || !hasReceiver || !hasIntKey || call.returnType != IRTBool)
					add(path, "IntMap.exists requires Map<Int, Bool> + Int and returns Bool", source);
			case "get":
				if (argumentTypes.length != 2
					|| !hasReceiver
					|| !hasIntKey
					|| typeKey(call.returnType) != typeKey(IRTNullable(IRTBool, IRNTagged)))
					add(path, "IntMap.get requires Map<Int, Bool> + Int and returns Null<Bool>", source);
			case "remove":
				if (argumentTypes.length != 2 || !hasReceiver || !hasIntKey || call.returnType != IRTBool)
					add(path, "IntMap.remove requires Map<Int, Bool> + Int and returns Bool", source);
			case "clear":
				if (argumentTypes.length != 1 || !hasReceiver || call.returnType != IRTVoid)
					add(path, "IntMap.clear requires Map<Int, Bool> and returns Void", source);
			case "copy":
				if (argumentTypes.length != 1 || !hasReceiver || receiverTypeKey == null || typeKey(call.returnType) != receiverTypeKey)
					add(path, "IntMap.copy requires Map<Int, Bool> and returns the same specialization", source);
			case "iterator":
				if (argumentTypes.length != 1 || !hasReceiver || managedIteratorElement(call.returnType) != IRTBool)
					add(path, "IntMap.iterator requires Map<Int, Bool> and returns Iterator<Bool>", source);
			case "keys":
				final element = managedIteratorElement(call.returnType);
				final elementKey = element == null ? null : typeKey(element);
				if (argumentTypes.length != 1 || !hasReceiver || elementKey == null || elementKey != typeKey(IRTInt(32, true)))
					add(path, "IntMap.keys requires Map<Int, Bool> and returns Iterator<Int>", source);
			case "key-value-iterator":
				if (argumentTypes.length != 1 || !hasReceiver || managedIteratorElement(call.returnType) == null)
					add(path, "IntMap.keyValueIterator requires Map<Int, Bool> and returns one exact pair Iterator", source);
			case "to-string":
				if (argumentTypes.length != 1 || !hasReceiver || call.returnType != IRTManagedString)
					add(path, "IntMap.toString requires Map<Int, Bool> and returns managed String", source);
			case _:
				add(path, 'int-map runtime call names unsupported operation `$operationId`', source);
		}
		validateCleanupFreeStatusAbort(call.failure, path, source, "managed IntMap operation");
	}

	/** True only for the exact managed Int/Bool specialization admitted here. */
	function isManagedIntBoolMap(type:Null<HxcIRTypeRef>):Bool {
		final instanceId = switch type {
			case IRTInstance(value): value;
			case _: return false;
		};
		final instance = typeInstances.get(instanceId);
		if (instance == null || instance.arguments.length != 2 || instance.arguments[1] != IRTBool)
			return false;
		switch instance.representation {
			case IRRManaged("int-map"):
			case _:
				return false;
		}
		return switch instance.arguments[0] {
			case IRTInt(32, true): true;
			case _: false;
		};
	}

	static function isIntMapRuntimeImplementation(implementation:HxcIRImplementation):Bool
		return switch implementation {
			case IRIRuntime("int-map"): true;
			case _: false;
		};

	function validateManagedBytesCall(call:HxcIRCall, argumentTypes:Array<Null<HxcIRTypeRef>>, path:String, source:HxcSourceSpan):Void {
		final operationId = switch call.dispatch {
			case IRCDRuntime("bytes", value): value;
			case _: return;
		};
		final intType = typeKey(IRTInt(32, true));
		final isInt = (index:Int) -> {
			if (index >= argumentTypes.length)
				return false;
			final type = argumentTypes[index];
			return type != null && typeKey(type) == intType;
		};
		final isBytes = (index:Int) -> index < argumentTypes.length && isManagedBytes(argumentTypes[index]);
		final returnsBytes = isManagedBytes(call.returnType);
		final returnsInt = typeKey(call.returnType) == intType;
		switch operationId {
			case "alloc":
				if (argumentTypes.length != 1 || !isInt(0) || !returnsBytes)
					add(path, "Bytes.alloc requires one Haxe Int and returns managed Bytes", source);
			case "of-string-utf8":
				if (argumentTypes.length != 1 || (argumentTypes[0] != IRTString && argumentTypes[0] != IRTManagedString) || !returnsBytes)
					add(path, "Bytes.ofString requires one validated UTF-8 String view and returns managed Bytes", source);
			case "length":
				if (argumentTypes.length != 1 || !isBytes(0) || !returnsInt)
					add(path, "Bytes.length requires one managed Bytes value and returns Haxe Int", source);
			case "get":
				if (argumentTypes.length != 2 || !isBytes(0) || !isInt(1) || !returnsInt)
					add(path, "Bytes.get requires managed Bytes plus a Haxe Int position and returns Haxe Int", source);
			case "set":
				if (argumentTypes.length != 3 || !isBytes(0) || !isInt(1) || !isInt(2) || call.returnType != IRTVoid)
					add(path, "Bytes.set requires managed Bytes, position, and value and returns Void", source);
			case "sub":
				if (argumentTypes.length != 3 || !isBytes(0) || !isInt(1) || !isInt(2) || !returnsBytes)
					add(path, "Bytes.sub requires managed Bytes, position, and length and returns managed Bytes", source);
			case "compare":
				if (argumentTypes.length != 2 || !isBytes(0) || !isBytes(1) || !returnsInt)
					add(path, "Bytes.compare requires two managed Bytes values and returns Haxe Int", source);
			case "blit":
				if (argumentTypes.length != 5 || !isBytes(0) || !isInt(1) || !isBytes(2) || !isInt(3) || !isInt(4) || call.returnType != IRTVoid)
					add(path, "Bytes.blit requires destination, position, source, source position, and length and returns Void", source);
			case "fill":
				if (argumentTypes.length != 4 || !isBytes(0) || !isInt(1) || !isInt(2) || !isInt(3) || call.returnType != IRTVoid)
					add(path, "Bytes.fill requires managed Bytes, position, length, and value and returns Void", source);
			case "borrow-mutable-cstring":
				if (argumentTypes.length != 1 || !isBytes(0) || call.returnType != IRTMutableCStringBuffer)
					add(path, "mutable C-string borrowing requires one managed Bytes owner and returns one call-scoped mutable buffer", source);
			case _:
				add(path, 'bytes runtime call names unsupported operation `$operationId`', source);
		}
		validateCleanupFreeStatusAbort(call.failure, path, source, "managed Bytes operation");
	}

	/** Validate each Bytes/String composition before C symbol selection. */
	function validateBytesStringCall(call:HxcIRCall, argumentTypes:Array<Null<HxcIRTypeRef>>, path:String, source:HxcSourceSpan):Void {
		final operationId = switch call.dispatch {
			case IRCDRuntime("bytes-string", value): value;
			case _: return;
		};
		final intType = typeKey(IRTInt(32, true));
		final isInt = (index:Int) -> {
			if (index >= argumentTypes.length)
				return false;
			final type = argumentTypes[index];
			return type != null && typeKey(type) == intType;
		};
		final valid = switch operationId {
			case "get-string-utf8":
				argumentTypes.length == 3
				&& isManagedBytes(argumentTypes[0])
				&& isInt(1)
				&& isInt(2)
				&& call.returnType == IRTManagedString;
			case "to-hex": argumentTypes.length == 1 && isManagedBytes(argumentTypes[0]) && call.returnType == IRTManagedString;
			case _: false;
		};
		if (!valid)
			add(path, "Bytes text conversion requires the operation's exact managed Bytes arguments and returns one managed String", source);
		validateCleanupFreeStatusAbort(call.failure, path, source, "Bytes text conversion");
	}

	/** Validate allocation-backed String calls before C symbol selection. */
	function validateManagedStringCall(call:HxcIRCall, argumentTypes:Array<Null<HxcIRTypeRef>>, path:String, source:HxcSourceSpan):Void {
		final operationId = switch call.dispatch {
			case IRCDRuntime("string", value): value;
			case _: return;
		};
		switch operationId {
			case "from-scalar":
				final argument = argumentTypes.length == 1 ? argumentTypes[0] : null;
				if (argument == null || typeKey(argument) != typeKey(IRTInt(32, true)) || call.returnType != IRTManagedString)
					add(path, "String.fromCharCode requires one Haxe Int and returns a managed String", source);
			case "from-int":
				final argument = argumentTypes.length == 1 ? argumentTypes[0] : null;
				if (argument == null || typeKey(argument) != typeKey(IRTInt(32, true)) || call.returnType != IRTManagedString)
					add(path, "Std.string(Int) requires one Haxe Int and returns a managed String", source);
			case "from-uint64":
				final argument = argumentTypes.length == 1 ? argumentTypes[0] : null;
				if (argument == null || typeKey(argument) != typeKey(IRTInt(64, false)) || call.returnType != IRTManagedString)
					add(path, "Std.string(c.UInt64) requires one unsigned 64-bit integer and returns a managed String", source);
			case "concat":
				if (argumentTypes.length != 2
					|| argumentTypes[0] != IRTManagedString
					|| argumentTypes[1] != IRTManagedString
					|| call.returnType != IRTManagedString) {
					final actualArguments = argumentTypes.map(value -> value == null ? "missing" : typeKey(value)).join(", ");
					add(path,
						("String concatenation requires two managed String carriers and returns a managed String; actual arguments=["
							+ actualArguments
							+ "], return="
							+ (typeKey(call.returnType))),
						source);
				}
			case "borrow-cstring":
				final sourceType = argumentTypes.length == 1 ? argumentTypes[0] : null;
				if ((sourceType != IRTString && sourceType != IRTManagedString) || call.returnType != IRTCallScopedCString)
					add(path, "C-string borrowing requires one Haxe String owner and returns one call-scoped immutable C string", source);
			case "prepare-cstring":
				final sourceType = argumentTypes.length == 1 ? argumentTypes[0] : null;
				if ((sourceType != IRTString && sourceType != IRTManagedString) || call.returnType != IRTCallScopedCString)
					add(path, "C-string preparation requires one Haxe String owner and returns one call-scoped immutable C string", source);
			case "dispose-cstring":
				final sourceType = argumentTypes.length == 1 ? argumentTypes[0] : null;
				if (sourceType != IRTCallScopedCString || call.returnType != IRTVoid)
					add(path, "C-string disposal requires one prepared call-scoped immutable C string and returns Void", source);
			case _:
				add(path, 'string runtime call names unsupported operation `$operationId`', source);
		}
		validateCleanupFreeStatusAbort(call.failure, path, source, "managed String operation");
	}

	/** Validate locale-independent lowercase conversion before C symbol selection. **/
	function validateManagedStringCaseCall(call:HxcIRCall, argumentTypes:Array<Null<HxcIRTypeRef>>, path:String, source:HxcSourceSpan):Void {
		final operationId = switch call.dispatch {
			case IRCDRuntime("string-lower-case", value): value;
			case _: return;
		};
		final receiver = argumentTypes.length == 1 ? argumentTypes[0] : null;
		if (operationId != "to-lower-case")
			add(path, 'string-lower-case runtime call names unsupported operation `$operationId`', source);
		if ((receiver != IRTString && receiver != IRTManagedString) || call.returnType != IRTManagedString)
			add(path, "String.toLowerCase requires one String receiver and returns one fresh managed String", source);
		validateCleanupFreeStatusAbort(call.failure, path, source, "String lowercase operation");
	}

	/** Validate the hosted Float-to-String operation before C symbol selection. */
	function validateManagedStringFloatCall(call:HxcIRCall, argumentTypes:Array<Null<HxcIRTypeRef>>, path:String, source:HxcSourceSpan):Void {
		final operationId = switch call.dispatch {
			case IRCDRuntime("string-float", value): value;
			case _: return;
		};
		final argument = argumentTypes.length == 1 ? argumentTypes[0] : null;
		if (operationId != "from-float")
			add(path, 'string-float runtime call names unsupported operation `$operationId`', source);
		if (argument == null || typeKey(argument) != typeKey(IRTFloat(64)) || call.returnType != IRTManagedString)
			add(path, "Std.string(Float) requires one Haxe Float and returns a managed String", source);
		validateCleanupFreeStatusAbort(call.failure, path, source, "hosted Float String operation");
	}

	/**
		Validate the allocation-free String operation before C chooses a symbol.

		The receiver and result are immutable UTF-8 views, while the index remains
		Haxe's signed 32-bit `Int`. `charAt` is total for valid String values, so a
		failure edge would incorrectly turn normal out-of-range access into abort.
	**/
	function validateStringScalarCall(call:HxcIRCall, argumentTypes:Array<Null<HxcIRTypeRef>>, path:String, source:HxcSourceSpan):Void {
		final operationId = switch call.dispatch {
			case IRCDRuntime("string-scalar", value): value;
			case _: return;
		};
		switch operationId {
			case "char-at":
				final matchingStringCarrier = argumentTypes.length == 0 ? false : switch argumentTypes[0] {
					case IRTString: call.returnType == IRTString;
					case IRTManagedString: call.returnType == IRTManagedString;
					case _: false;
				};
				final hasIntIndex = argumentTypes.length < 2 ? false : switch argumentTypes[1] {
					case IRTInt(32, true): true;
					case _: false;
				};
				if (argumentTypes.length != 2 || !matchingStringCarrier || !hasIntIndex)
					add(path, "String.charAt requires String plus Haxe Int and returns String", source);
				if (call.failure != null)
					add(path, "String.charAt is total for valid String values and must not carry a failure edge", source);
			case "char-code-at":
				final optionalPayload = switch call.returnType {
					case IRTNullable(payload, IRNTagged): payload;
					case _: null;
				};
				final returnsOptionalInt = switch optionalPayload {
					case null: false;
					case payload: typeKey(payload) == typeKey(IRTInt(32, true));
				};
				if (argumentTypes.length != 2
					|| (argumentTypes[0] != IRTString && argumentTypes[0] != IRTManagedString)
					|| typeKey(argumentTypes[1]) != typeKey(IRTInt(32, true))
					|| !returnsOptionalInt)
					add(path, "String.charCodeAt requires String plus Haxe Int and returns Null<Int>", source);
				if (call.failure != null)
					add(path, "String.charCodeAt is total for valid String values and must not carry a failure edge", source);
			case "length":
				if (argumentTypes.length != 1
					|| (argumentTypes[0] != IRTString && argumentTypes[0] != IRTManagedString)
					|| typeKey(call.returnType) != typeKey(IRTInt(32, true)))
					add(path, "String.length requires one String and returns Haxe Int", source);
				validateCleanupFreeStatusAbort(call.failure, path, source, "String.length");
			case "index-of":
				if (argumentTypes.length != 3
					|| (argumentTypes[0] != IRTString && argumentTypes[0] != IRTManagedString)
					|| (argumentTypes[1] != IRTString && argumentTypes[1] != IRTManagedString)
					|| typeKey(argumentTypes[2]) != typeKey(IRTInt(32, true))
					|| typeKey(call.returnType) != typeKey(IRTInt(32, true)))
					add(path, "String.indexOf requires source String, needle String, and start Int, then returns Haxe Int", source);
				validateCleanupFreeStatusAbort(call.failure, path, source, "String.indexOf");
			case "last-index-of":
				if (argumentTypes.length != 4
					|| (argumentTypes[0] != IRTString && argumentTypes[0] != IRTManagedString)
					|| (argumentTypes[1] != IRTString && argumentTypes[1] != IRTManagedString)
					|| argumentTypes[2] != IRTBool
					|| typeKey(argumentTypes[3]) != typeKey(IRTInt(32, true))
					|| typeKey(call.returnType) != typeKey(IRTInt(32, true)))
					add(path, "String.lastIndexOf requires source String, needle String, start-presence Bool, and start Int, then returns Haxe Int", source);
				validateCleanupFreeStatusAbort(call.failure, path, source, "String.lastIndexOf");
			case "substr" | "substring":
				final secondArgument = operationId == "substr" ? "length-presence Bool, and length Int" : "end-presence Bool, and end Int";
				final matchingStringCarrier = argumentTypes.length == 0 ? false : switch argumentTypes[0] {
					case IRTString: call.returnType == IRTString;
					case IRTManagedString: call.returnType == IRTManagedString;
					case _: false;
				};
				final hasIntStart = argumentTypes.length < 2 ? false : switch argumentTypes[1] {
					case IRTInt(32, true): true;
					case _: false;
				};
				final hasIntEnd = argumentTypes.length < 4 ? false : switch argumentTypes[3] {
					case IRTInt(32, true): true;
					case _: false;
				};
				if (argumentTypes.length != 4 || !matchingStringCarrier || !hasIntStart || argumentTypes[2] != IRTBool || !hasIntEnd)
					add(path, 'String.$operationId requires String, start Int, $secondArgument, then returns the same String carrier', source);
				validateCleanupFreeStatusAbort(call.failure, path, source, 'String.$operationId');
			case _:
				add(path, 'string-scalar runtime call names unsupported operation `$operationId`', source);
		}
	}

	function isManagedBytes(type:Null<HxcIRTypeRef>):Bool {
		final instanceId = switch type {
			case IRTInstance(value): value;
			case _: return false;
		};
		final instance = typeInstances.get(instanceId);
		if (instance == null || instance.arguments.length != 0)
			return false;
		return switch instance.representation {
			case IRRManaged("bytes"): true;
			case _: false;
		};
	}

	static function isBytesRuntimeImplementation(implementation:HxcIRImplementation):Bool
		return switch implementation {
			case IRIRuntime("bytes"): true;
			case _: false;
		};

	static function isStringRuntimeImplementation(implementation:HxcIRImplementation):Bool
		return switch implementation {
			case IRIRuntime("string"): true;
			case _: false;
		};

	function validateCleanupFreeStatusAbort(failure:Null<HxcIRFailureEdge>, path:String, source:HxcSourceSpan, owner:String):Void {
		if (failure == null) {
			add(path, '$owner requires an explicit native-status failure edge', source);
			return;
		}
		if (failure.kind != IRFNativeStatus
			|| failure.target != IRFTAbort
			|| failure.arguments.length != 0
			|| failure.cleanup.length != 0)
			add(path, '$owner requires a cleanup-free native-status abort edge', source);
	}

	function validateHostedOutputCall(call:HxcIRCall, argumentTypes:Array<Null<HxcIRTypeRef>>, path:String, source:HxcSourceSpan):Void {
		final operationId = switch call.dispatch {
			case IRCDRuntime("io", value): value;
			case _: return;
		};
		switch operationId {
			case "sys-println-literal" | "trace-literal":
				if (call.returnType != IRTVoid || argumentTypes.length != 1 || argumentTypes[0] != IRTString)
					add(path, "literal hosted output requires exactly one immutable UTF-8 String argument and a Void semantic result", source);
				validateCleanupFreeStatusAbort(call.failure, path, source, "literal hosted output");
			case "sys-println-string":
				if (call.returnType != IRTVoid
					|| argumentTypes.length != 1
					|| (argumentTypes[0] != IRTString && argumentTypes[0] != IRTManagedString))
					add(path, "runtime String output requires exactly one statically typed UTF-8 String argument and a Void semantic result", source);
				if (call.failure == null
					|| call.failure.kind != IRFNativeStatus
					|| call.failure.target != IRFTAbort
					|| call.failure.arguments.length != 0)
					add(path, "runtime String output requires a native-status abort edge with no transported arguments", source);
			case _:
				add(path, 'io runtime call names unsupported operation `$operationId`', source);
		}
	}

	/** Validate hosted Date services before their status/out C ABI is selected. */
	function validateDateTimeCall(call:HxcIRCall, argumentTypes:Array<Null<HxcIRTypeRef>>, path:String, source:HxcSourceSpan):Void {
		final operationId = switch call.dispatch {
			case IRCDRuntime("date-time", value): value;
			case _: return;
		};
		final float64 = IRTFloat(64);
		final int32 = IRTInt(32, true);
		switch operationId {
			case "wall-milliseconds" | "monotonic-seconds":
				if (argumentTypes.length != 0 || typeKey(call.returnType) != typeKey(float64))
					add(path, '$operationId requires no arguments and returns a Haxe Float clock value in operation-defined units', source);
			case "timezone-offset":
				if (argumentTypes.length != 1
					|| argumentTypes[0] == null
					|| typeKey(argumentTypes[0]) != typeKey(float64)
					|| typeKey(call.returnType) != typeKey(int32))
					add(path, "timezone-offset requires Float milliseconds and returns Haxe Int minutes", source);
			case "local-to-milliseconds":
				var valid = argumentTypes.length == 6 && typeKey(call.returnType) == typeKey(float64);
				for (argument in argumentTypes)
					if (argument == null || typeKey(argument) != typeKey(int32))
						valid = false;
				if (!valid)
					add(path, "local-to-milliseconds requires six Haxe Int fields and returns Haxe Float milliseconds", source);
			case _:
				add(path, 'date-time runtime call names unsupported operation `$operationId`', source);
		}
		validateCleanupFreeStatusAbort(call.failure, path, source, "date-time operation");
	}

	function validateKnownCallSignature(call:HxcIRCall, argumentTypes:Array<Null<HxcIRTypeRef>>, parameters:Array<HxcIRParameter>, returnType:HxcIRTypeRef,
			path:String, source:HxcSourceSpan):Void {
		if (argumentTypes.length != parameters.length) {
			add(path, ("call provides " + argumentTypes.length + " arguments for " + parameters.length + " parameters"), source);
		}
		for (index => argumentType in argumentTypes) {
			if (argumentType != null && index < parameters.length && typeKey(argumentType) != typeKey(parameters[index].type)) {
				add(path, ("call argument " + index + " type does not match parameter `" + (parameters[index].id) + "`"), source);
			}
		}
		if (typeKey(call.returnType) != typeKey(returnType)) {
			add(path, "call return type does not match its known target signature", source);
		}
	}

	function validateTerminator(fn:HxcIRFunction, kind:HxcIRTerminatorKind, path:String, source:HxcSourceSpan, available:Map<String, HxcIRTypeRef>,
			blocks:Map<String, HxcIRBlock>, regions:Map<String, HxcIRCleanupRegion>):Void {
		switch kind {
			case IRTJump(edge):
				validateBlockEdge(edge, path, source, available, blocks, regions);
			case IRTBranch(conditionValueId, whenTrue, whenFalse):
				final conditionType = requireValue(conditionValueId, '$path.condition', source, available);
				if (conditionType != null && typeKey(conditionType) != "bool") {
					add(path, "branch condition must have Bool type", source);
				}
				validateBlockEdge(whenTrue, '$path.true', source, available, blocks, regions);
				validateBlockEdge(whenFalse, '$path.false', source, available, blocks, regions);
			case IRTSwitch(valueId, cases, defaultEdge):
				final switchType = requireValue(valueId, '$path.value', source, available);
				final values:Map<String, Bool> = [];
				for (index => item in cases) {
					validateConstant(item.value, '$path.case:$index.value', source);
					if (switchType != null)
						validateFixedWidthIntegerConstant(item.value, switchType, '$path.case:$index.value', source);
					if (switchType != null && !constantMatchesType(item.value, switchType)) {
						add(path, 'switch case $index literal family does not match its subject type', source);
					}
					final key = constantKey(item.value);
					if (values.exists(key)) {
						add(path, 'switch repeats case value `$key`', source);
					} else {
						values.set(key, true);
					}
					validateBlockEdge(item.edge, '$path.case:$index.edge', source, available, blocks, regions);
				}
				validateBlockEdge(defaultEdge, '$path.default', source, available, blocks, regions);
			case IRTTagSwitch(valueId, cases, defaultEdge):
				final switchType = requireValue(valueId, '$path.value', source, available);
				final expectedCases = switchType == null ? null : taggedUnionCasesForType(switchType, path, source);
				final names:Map<String, Bool> = [];
				for (index => item in cases) {
					validateStableId(item.tagName, '$path.case:$index.tag', source);
					if (names.exists(item.tagName)) {
						add(path, ("tag switch repeats case `" + item.tagName + "`"), source);
					} else {
						names.set(item.tagName, true);
					}
					if (expectedCases != null && findTagCase(expectedCases, item.tagName) == null) {
						add(path, ("tag switch names unknown case `" + item.tagName + "`"), source);
					}
					validateBlockEdge(item.edge, '$path.case:$index.edge', source, available, blocks, regions);
				}
				var exhaustive = expectedCases != null;
				if (expectedCases != null) {
					for (tagCase in expectedCases) {
						if (!names.exists(tagCase.name)) {
							exhaustive = false;
							if (defaultEdge == null) {
								add(path, ("tag switch without a default omits `" + tagCase.name + "`"), source);
							}
						}
					}
				}
				if (defaultEdge != null) {
					if (exhaustive) {
						add(path, "exhaustive tag switch must not carry a default edge", source);
					}
					validateBlockEdge(defaultEdge, '$path.default', source, available, blocks, regions);
				}
			case IRTReturn(valueId, cleanup):
				if (fn.returnType == IRTVoid) {
					if (valueId != null) {
						add(path, "void function return carries a value", source);
					}
				} else if (valueId == null) {
					add(path, "non-void function return omits its value", source);
				} else {
					final valueType = requireValue(valueId, '$path.value', source, available);
					if (valueType != null && typeKey(valueType) != typeKey(fn.returnType)) {
						add(path, "return value type does not match the function return type", source);
					}
				}
				validateCleanupPath(cleanup, '$path.cleanup', source, regions);
			case IRTThrow(valueId, edge):
				final thrownType = requireValue(valueId, '$path.value', source, available);
				validateFailureEdge(edge, '$path.failure', source, available, blocks, regions);
				if (edge.kind != IRFException) {
					add(path, "throw terminator must use an exception failure edge", source);
				}
				switch edge.target {
					case IRFTPropagate:
						switch fn.failureConvention {
							case IRFCStatus(kind) if (kind == edge.kind):
							case _:
								add(path, "throw propagation requires a matching function status convention", source);
						}
					case IRFTUnwind:
						if (thrownType != IRTDynamic)
							add(path, "contained runtime unwind requires a Dynamic payload", source);
						if (fn.exceptionStrategy != IRESContainedRuntime)
							add(path, "contained runtime unwind requires the contained-runtime function strategy", source);
						if (edge.arguments.length > 0)
							add(path, "contained runtime unwind cannot carry block arguments", source);
						final exceptionCleanups = fn.exceptionCleanups == null ? [] : fn.exceptionCleanups;
						for (step in edge.cleanup)
							if (!Lambda.exists(exceptionCleanups, cleanup -> cleanup.actionId == step.actionId))
								add(path, ("unwind cleanup action `" + step.actionId + "` has no runtime cleanup registration"), source);
					case IRFTBlock(_) | IRFTAbort:
				}
			case IRTUnreachable:
		}
	}

	function validateBlockEdge(edge:HxcIRBlockEdge, path:String, source:HxcSourceSpan, available:Map<String, HxcIRTypeRef>, blocks:Map<String, HxcIRBlock>,
			regions:Map<String, HxcIRCleanupRegion>):Void {
		final target = blocks.get(edge.targetBlockId);
		if (target == null) {
			add(path, ("control edge targets unknown block `" + edge.targetBlockId + "`"), source);
		} else {
			validateEdgeArguments(edge.arguments, target.parameters, path, source, available);
		}
		validateCleanupPath(edge.cleanup, '$path.cleanup', source, regions);
	}

	function validateFailureEdge(edge:HxcIRFailureEdge, path:String, source:HxcSourceSpan, available:Map<String, HxcIRTypeRef>,
			blocks:Map<String, HxcIRBlock>, regions:Map<String, HxcIRCleanupRegion>):Void {
		switch edge.target {
			case IRFTBlock(blockId):
				final target = blocks.get(blockId);
				if (target == null) {
					add(path, 'failure edge targets unknown block `$blockId`', source);
				} else {
					validateEdgeArguments(edge.arguments, target.parameters, path, source, available);
				}
			case IRFTPropagate | IRFTUnwind | IRFTAbort:
				if (edge.arguments.length > 0) {
					add(path, "propagate/abort failure edge cannot carry block arguments", source);
				}
		}
		validateCleanupPath(edge.cleanup, '$path.cleanup', source, regions);
	}

	function validateEdgeArguments(arguments:Array<String>, parameters:Array<HxcIRParameter>, path:String, source:HxcSourceSpan,
			available:Map<String, HxcIRTypeRef>):Void {
		if (arguments.length != parameters.length) {
			add(path, ("edge provides " + arguments.length + " arguments for " + parameters.length + " block parameters"), source);
		}
		for (index => argument in arguments) {
			final argumentType = requireValue(argument, '$path.argument:$index', source, available);
			if (argumentType != null && index < parameters.length && typeKey(argumentType) != typeKey(parameters[index].type)) {
				add(path, ("edge argument " + index + " type does not match block parameter `" + (parameters[index].id) + "`"), source);
			}
		}
	}

	function validateCleanupPath(steps:Array<HxcIRCleanupStep>, path:String, source:HxcSourceSpan, regions:Map<String, HxcIRCleanupRegion>):Void {
		final seen:Map<String, Bool> = [];
		var previousRegion:Null<HxcIRCleanupRegion> = null;
		var previousActionIndex = -1;
		for (index => step in steps) {
			final stepPath = '$path:$index';
			final region = regions.get(step.regionId);
			if (region == null) {
				add(stepPath, ("cleanup step refers to unknown region `" + step.regionId + "`"), source);
				continue;
			}
			var actionIndex = -1;
			for (candidateIndex => action in region.actions) {
				if (action.id == step.actionId) {
					actionIndex = candidateIndex;
					break;
				}
			}
			if (actionIndex == -1) {
				add(stepPath, ("cleanup step refers to unknown action `" + step.actionId + "` in region `" + step.regionId + "`"), source);
				continue;
			}
			final key = ("" + step.regionId + ":" + step.actionId);
			if (seen.exists(key)) {
				add(stepPath, 'cleanup action `$key` appears more than once on one edge', source);
			} else {
				seen.set(key, true);
			}

			if (previousRegion != null) {
				if (previousRegion.id == region.id) {
					if (actionIndex >= previousActionIndex) {
						add(stepPath, ("cleanup actions in region `" + region.id + "` must execute in reverse registration order"), source);
					}
				} else if (previousRegion.parentId != region.id) {
					add(stepPath, ("cleanup path must move from inner region `" + previousRegion.id + "` to its parent, not `" + region.id + "`"), source);
				}
			}
			previousRegion = region;
			previousActionIndex = actionIndex;
		}
	}

	function validatePlace(place:HxcIRPlace, path:String, source:HxcSourceSpan, available:Map<String, HxcIRTypeRef>, locals:Map<String, HxcIRLocal>,
			nullProofs:Map<String, Bool>):Void {
		switch place {
			case IRPLocal(localId):
				if (!locals.exists(localId)) {
					add(path, 'place refers to unknown local `$localId`', source);
				}
			case IRPGlobal(globalId):
				if (!globals.exists(globalId)) {
					add(path, 'place refers to unknown global `$globalId`', source);
				}
			case IRPDereference(pointerValueId):
				final pointerType = requireValue(pointerValueId, '$path.pointer', source, available);
				switch pointerType {
					case IRTPointer(_, true):
						if (!provesObject(nullProofs,
							pointerValueId)) add(path, 'nullable pointer `$pointerValueId` requires a preceding dominating null check', source);
					case IRTPointer(_, false):
					case null:
					case _:
						add(path, ("dereference requires a pointer value, found `" + (typeKey(pointerType)) + "`"), source);
				}
			case IRPField(base, fieldName):
				validatePlace(base, '$path.base', source, available, locals, nullProofs);
				validateStableId(fieldName, '$path.field', source);
				final baseType = knownPlaceType(base, available, locals);
				if (baseType != null) {
					switch baseType {
						case IRTInstance(instanceId):
							if (aggregateFieldType(baseType,
								fieldName) == null) add(path, 'direct aggregate/class instance `$instanceId` has no storage field `$fieldName`', source);
						case _:
							add(path, "field place requires a direct aggregate or class instance base", source);
					}
				}
			case IRPIndex(base, indexValueId):
				validatePlace(base, '$path.base', source, available, locals, nullProofs);
				final indexType = requireValue(indexValueId, '$path.index', source, available);
				if (indexType != null && !isInteger(indexType)) {
					add(path, "index place requires an integer value", source);
				}
		}
	}

	function knownPlaceType(place:HxcIRPlace, available:Map<String, HxcIRTypeRef>, locals:Map<String, HxcIRLocal>):Null<HxcIRTypeRef> {
		return switch place {
			case IRPLocal(localId):
				final local = locals.get(localId);
				local == null ? null : local.type;
			case IRPGlobal(globalId):
				final global = globals.get(globalId);
				global == null ? null : global.type;
			case IRPDereference(pointerValueId):
				switch available.get(pointerValueId) {
					case IRTPointer(pointee, _): pointee;
					case _: null;
				}
			case IRPField(base, fieldName):
				final baseType = knownPlaceType(base, available, locals);
				baseType == null ? null : aggregateFieldType(baseType, fieldName);
			case IRPIndex(base, _):
				switch knownPlaceType(base, available, locals) {
					case IRTFixedArray(element, _, _) | IRTSpan(element, _): element;
					case _: null;
				}
		};
	}

	function validateStableCleanupPlace(place:HxcIRPlace, path:String, source:HxcSourceSpan, locals:Map<String, HxcIRLocal>):Void {
		switch place {
			case IRPLocal(localId):
				if (!locals.exists(localId)) {
					add(path, 'cleanup place refers to unknown local `$localId`', source);
				}
			case IRPGlobal(globalId):
				if (!globals.exists(globalId)) {
					add(path, 'cleanup place refers to unknown global `$globalId`', source);
				}
			case IRPField(base, fieldName):
				validateStableCleanupPlace(base, '$path.base', source, locals);
				validateStableId(fieldName, '$path.field', source);
			case IRPDereference(_) | IRPIndex(_, _):
				add(path, "cleanup actions require a stable local/global place; materialize dereference/index storage in a local first", source);
		}
	}

	function requireValue(id:String, path:String, source:HxcSourceSpan, available:Map<String, HxcIRTypeRef>):Null<HxcIRTypeRef> {
		if (!available.exists(id)) {
			add(path, 'value `$id` is not available at this instruction; preserve order or pass it through a block parameter', source);
			return null;
		}
		return available.get(id);
	}

	function requireInstance(id:String, path:String, source:HxcSourceSpan):Void {
		if (!typeInstances.exists(id)) {
			add(path, 'operation refers to unknown type instance `$id`', source);
		}
	}

	function requireTagCase(instanceId:String, tagName:String, path:String, source:HxcSourceSpan):Null<HxcIRTagCase> {
		validateStableId(tagName, '$path.tag', source);
		final cases = taggedUnionCases(instanceId, path, source);
		if (cases == null) {
			return null;
		}
		final tagCase = findTagCase(cases, tagName);
		if (tagCase == null) {
			add(path, 'tag operation names unknown case `$tagName` for instance `$instanceId`', source);
		}
		return tagCase;
	}

	function requireTagCaseForType(type:HxcIRTypeRef, tagName:String, path:String, source:HxcSourceSpan):Null<HxcIRTagCase> {
		return switch type {
			case IRTInstance(instanceId): requireTagCase(instanceId, tagName, path, source);
			case _:
				add(path, "tag operation requires a tagged-union instance value", source);
				null;
		};
	}

	function taggedUnionCasesForType(type:HxcIRTypeRef, path:String, source:HxcSourceSpan):Null<Array<HxcIRTagCase>> {
		return switch type {
			case IRTInstance(instanceId): taggedUnionCases(instanceId, path, source);
			case _:
				add(path, "tag switch requires a tagged-union instance value", source);
				null;
		};
	}

	function taggedUnionCases(instanceId:String, path:String, source:HxcSourceSpan):Null<Array<HxcIRTagCase>> {
		final instance = typeInstances.get(instanceId);
		if (instance == null) {
			add(path, 'tag operation refers to unknown instance `$instanceId`', source);
			return null;
		}
		switch instance.representation {
			case IRRDirect | IRRTagged:
			case IRROpaqueHandle | IRRManaged(_) | IRRStackClosure(_, _):
				add(path, 'tag operation requires direct or tagged representation for instance `$instanceId`', source);
				return null;
		}
		final declaration = typeDeclarations.get(instance.declarationId);
		if (declaration == null) {
			return null;
		}
		return switch declaration.kind {
			case IRTKTaggedUnion(cases):
				cases;
			case _:
				add(path, 'tag operation requires a tagged-union declaration for instance `$instanceId`', source);
				null;
		};
	}

	static function findTagCase(cases:Array<HxcIRTagCase>, tagName:String):Null<HxcIRTagCase> {
		for (tagCase in cases) {
			if (tagCase.name == tagName) {
				return tagCase;
			}
		}
		return null;
	}

	function validateTagCheck(check:HxcIRTagCheckPolicy, path:String, source:HxcSourceSpan):Void {
		switch check {
			case IRTCPCheckedAbort(policyProfile, buildMode):
				if (policyProfile != "portable" && policyProfile != "metal") {
					add(path, 'tag-check policy has unknown profile `$policyProfile`', source);
				} else if (policyProfile != profile) {
					add(path, 'tag-check policy profile `$policyProfile` does not match validator profile `$profile`', source);
				}
				if (buildMode != "debug" && buildMode != "release" && buildMode != "minsizerel") {
					add(path, 'tag-check policy has unknown build mode `$buildMode`', source);
				}
		}
	}

	function validateNullCheckPolicy(policy:HxcIRNullCheckPolicy, path:String, source:HxcSourceSpan):Void {
		switch policy {
			case IRNCPCheckedAbort(policyProfile, buildMode):
				if (policyProfile != "portable" && policyProfile != "metal") {
					add(path, 'null-check policy has unknown profile `$policyProfile`', source);
				} else if (policyProfile != profile) {
					add(path, 'null-check policy profile `$policyProfile` does not match validator profile `$profile`', source);
				}
				if (buildMode != "debug" && buildMode != "release" && buildMode != "minsizerel") {
					add(path, 'null-check policy has unknown build mode `$buildMode`', source);
				}
		}
	}

	function directAggregateFields(instanceId:String, path:String, source:HxcSourceSpan):Null<Array<HxcIRTypeField>> {
		final instance = typeInstances.get(instanceId);
		if (instance == null) {
			return null;
		}
		final structural = switch instance.representation {
			case IRRDirect | IRRStackClosure(_, _): true;
			case _: false;
		};
		if (!structural) {
			add(path, 'aggregate operation requires direct or stack-closure representation for instance `$instanceId`', source);
			return null;
		}
		if (instance.arguments.length != 0) {
			add(path, 'direct aggregate instance `$instanceId` must be specialized before aggregate operations', source);
			return null;
		}
		final declaration = typeDeclarations.get(instance.declarationId);
		if (declaration == null) {
			return null;
		}
		return switch declaration.kind {
			case IRTKAggregate(fields): fields;
			case _:
				add(path, 'aggregate operation requires an aggregate declaration for instance `$instanceId`', source);
				null;
		};
	}

	/** Resolve either a bare function pointer or a typed stack-closure carrier. */
	function callableSignature(type:HxcIRTypeRef):Null<{parameters:Array<HxcIRTypeRef>, result:HxcIRTypeRef}> {
		return switch type {
			case IRTFunction(parameters, result):
				{parameters: parameters, result: result};
			case IRTInstance(instanceId):
				final instance = typeInstances.get(instanceId);
				if (instance == null) {
					null;
				} else {
					switch instance.representation {
						case IRRStackClosure(parameters, result): {parameters: parameters, result: result};
						case _: null;
					}
				}
			case _:
				null;
		};
	}

	function aggregateFieldType(type:HxcIRTypeRef, fieldName:String):Null<HxcIRTypeRef> {
		final field = aggregateField(type, fieldName);
		return field == null ? null : field.type;
	}

	/** Return the declaration metadata for one structural aggregate or class field. */
	function aggregateField(type:HxcIRTypeRef, fieldName:String):Null<HxcIRTypeField> {
		return switch type {
			case IRTInstance(instanceId):
				final instance = typeInstances.get(instanceId);
				final declaration = instance == null ? null : typeDeclarations.get(instance.declarationId);
				if (instance == null || instance.arguments.length != 0 || declaration == null) {
					null;
				} else {
					switch declaration.kind {
						case IRTKAggregate(fields):
							final structural = switch instance.representation {
								case IRRDirect | IRRStackClosure(_, _): true;
								case _: false;
							};
							if (!structural) {
								null;
							} else {
								final field = findAggregateField(fields, fieldName);
								field;
							}
						case IRTKClass(layout):
							final fieldBearing = switch instance.representation {
								case IRRDirect | IRRManaged("gc"): true;
								case _: false;
							};
							if (!fieldBearing) {
								null;
							} else {
								final field = findAggregateField(layout.fields, fieldName);
								if (field != null) {
									field;
								} else if (layout.baseInstanceId != null) {
									aggregateField(IRTInstance(layout.baseInstanceId), fieldName);
								} else {
									null;
								}
							}
						case _: null;
					}
				}
			case _: null;
		};
	}

	/** Return metadata only when the final place step names a declared field. */
	function terminalPlaceField(place:HxcIRPlace, available:Map<String, HxcIRTypeRef>, locals:Map<String, HxcIRLocal>):Null<HxcIRTypeField>
		return switch place {
			case IRPField(base, fieldName):
				final baseType = knownPlaceType(base, available, locals);
				baseType == null ? null : aggregateField(baseType, fieldName);
			case IRPLocal(_) | IRPGlobal(_) | IRPDereference(_) | IRPIndex(_, _): null;
		};

	function isClassInstance(instanceId:String):Bool {
		final instance = typeInstances.get(instanceId);
		final declaration = instance == null ? null : typeDeclarations.get(instance.declarationId);
		return declaration != null && switch declaration.kind {
			case IRTKClass(_): true;
			case _: false;
		};
	}

	function isDirectAggregateInstance(instanceId:String):Bool {
		final instance = typeInstances.get(instanceId);
		final declaration = instance == null ? null : typeDeclarations.get(instance.declarationId);
		return instance != null && instance.representation == IRRDirect && declaration != null && switch declaration.kind {
			case IRTKAggregate(_): true;
			case _: false;
		};
	}

	function isTaggedEnumInstance(instanceId:String):Bool {
		final instance = typeInstances.get(instanceId);
		final declaration = instance == null ? null : typeDeclarations.get(instance.declarationId);
		return instance != null && instance.representation == IRRTagged && declaration != null && switch declaration.kind {
			case IRTKTaggedUnion(_): true;
			case _: false;
		};
	}

	/**
	 * Whether a value has a complete by-value representation and no cleanup.
	 *
	 * This recursive check is deliberately conservative. A managed, opaque,
	 * reference, class, or recursive representation cannot use an uninitialized
	 * branch carrier because choosing a branch may require ownership work. An
	 * exact bare function type is one unmanaged C function pointer; closure
	 * carriers remain nominal instances and do not enter through that case.
	 */
	function isUnmanagedDirectCarrier(type:HxcIRTypeRef):Bool
		return isUnmanagedDirectCarrierInner(type, []);

	function isUnmanagedDirectCarrierInner(type:HxcIRTypeRef, visiting:Map<String, Bool>):Bool {
		return switch type {
			case IRTBool | IRTInt(_, _) | IRTAbiInteger(_) | IRTFloat(_) | IRTString | IRTCString | IRTFunction(_, _): true;
			case IRTCallScopedCString: false;
			case IRTInstance(instanceId):
				if (visiting.exists(instanceId)) {
					false;
				} else {
					final instance = typeInstances.get(instanceId);
					final declaration = instance == null ? null : typeDeclarations.get(instance.declarationId);
					if (instance == null || declaration == null) {
						false;
					} else {
						final direct = switch instance.representation {
							case IRRDirect | IRRTagged: true;
							case IRROpaqueHandle | IRRManaged(_) | IRRStackClosure(_, _): false;
						};
						if (!direct) {
							false;
						} else {
							visiting.set(instanceId, true);
							final unmanaged = switch declaration.kind {
								case IRTKAggregate(fields):
									allTypeFieldsUnmanaged(fields, visiting);
								case IRTKTaggedUnion(cases):
									var result = true;
									for (tagCase in cases)
										for (payload in tagCase.payload)
											if (!isUnmanagedDirectCarrierInner(payload.type, visiting))
												result = false;
									result;
								case IRTKExtern | IRTKPrimitive: true;
								case IRTKClass(_) | IRTKReference | IRTKFunction: false;
							};
							visiting.remove(instanceId);
							unmanaged;
						}
					}
				}
			case IRTAtomic(_) | IRTManagedString | IRTMutableCStringBuffer | IRTVoid | IRTPointer(_, _) | IRTNullable(_, _) | IRTFixedArray(_, _, _) |
				IRTSpan(_, _) | IRTDynamic:
				false;
		};
	}

	function allTypeFieldsUnmanaged(fields:Array<HxcIRTypeField>, visiting:Map<String, Bool>):Bool {
		for (field in fields)
			if (!isUnmanagedDirectCarrierInner(field.type, visiting))
				return false;
		return true;
	}

	/**
	 * Prove that every reachable read follows an assignment on that path.
	 *
	 * Validation starts immediately after the declaration and walks
	 * `(block, instruction, assigned)` states through straight-line code,
	 * branches, loops, switches, and joins. Re-entering the declaration block
	 * starts a fresh dynamic loop iteration; another static declaration remains
	 * invalid.
	 */
	function validateUninitializedCarrierFlow(localId:String, declarationBlock:HxcIRBlock, blocks:Map<String, HxcIRBlock>, path:String,
			source:HxcSourceSpan):Void {
		var declarationIndex = -1;
		for (index in 0...declarationBlock.instructions.length)
			switch declarationBlock.instructions[index].kind {
				case IRIODeclareUninitialized(IRPLocal(declaredId)) if (declaredId == localId):
					declarationIndex = index;
				case _:
			}
		if (declarationIndex < 0) {
			add(path, "uninitialized direct flow has no matching declaration", source);
			return;
		}
		final pending:Array<HxcIRCarrierFlowState> = [
			{blockId: declarationBlock.id, assigned: false, instructionIndex: declarationIndex + 1}
		];
		final visited:Map<String, Bool> = [];
		var sawStore = false;
		var sawLoad = false;
		var unsafeRead = false;
		while (pending.length > 0) {
			final state = pending.pop();
			if (state == null)
				continue;
			final stateKey = state.blockId + ":" + state.instructionIndex + (state.assigned ? ":assigned" : ":unassigned");
			if (visited.exists(stateKey))
				continue;
			visited.set(stateKey, true);
			final current = blocks.get(state.blockId);
			if (current == null)
				continue;
			var assigned = state.assigned;
			var instructionIndex = state.instructionIndex;
			// A back edge enters a fresh dynamic declaration scope. Reset before
			// scanning any instructions that precede the declaration so a forged
			// load there cannot inherit the prior iteration's assignment state.
			if (current.id == declarationBlock.id && instructionIndex == 0)
				assigned = false;
			while (instructionIndex < current.instructions.length) {
				final instruction = current.instructions[instructionIndex++];
				switch instruction.kind {
					case IRIODeclareUninitialized(IRPLocal(targetId)) if (targetId == localId):
						// A compiler carrier declared inside a loop is one static
						// HxcIR local but fresh automatic storage on each dynamic
						// iteration. `continue` may reach this declaration without
						// assigning the prior iteration; a normal path may reach it
						// after reading the prior value. Both cases start the new
						// iteration unassigned. A declaration in any other block
						// would be a second storage owner and remains invalid.
						if (current.id != declarationBlock.id)
							unsafeRead = true;
						assigned = false;
					case IRIOStore(IRPLocal(targetId), _) if (targetId == localId):
						assigned = true;
						sawStore = true;
					case IRIOLoad(IRPLocal(targetId)) if (targetId == localId):
						sawLoad = true;
						if (!assigned)
							unsafeRead = true;
					case IRIOLoad(place) | IRIOAddress(place) | IRIOBorrowClassField(place) if (placeContainsLocal(place, localId)):
						sawLoad = true;
						if (!assigned)
							unsafeRead = true;
					case IRIOStore(place, _) if (placeContainsLocal(place, localId)):
						if (!assigned)
							unsafeRead = true;
					case _:
						if (!assigned && instructionTouchesLocalPlace(instruction.kind, localId))
							unsafeRead = true;
				}
			}
			if (current.terminator != null) {
				final successors:Array<String> = switch current.terminator.kind {
					case IRTJump(edge): [edge.targetBlockId];
					case IRTBranch(_, whenTrue, whenFalse): [whenTrue.targetBlockId, whenFalse.targetBlockId];
					case IRTSwitch(_, cases, defaultEdge): cases.map(item -> item.edge.targetBlockId).concat([defaultEdge.targetBlockId]);
					case IRTTagSwitch(_, cases, defaultEdge):
						final result = cases.map(item -> item.edge.targetBlockId);
						if (defaultEdge != null)
							result.push(defaultEdge.targetBlockId);
						result;
					case IRTReturn(_, _) | IRTThrow(_, _) | IRTUnreachable: [];
				};
				for (successor in successors)
					pending.push({blockId: successor, assigned: assigned, instructionIndex: 0});
			}
		}
		if (!sawStore || !sawLoad || unsafeRead)
			add(path, "uninitialized direct local must be assigned on every path before each read", source);
	}

	/** Count the one static declaration that owns an empty direct local. */
	static function uninitializedCarrierDeclarationCount(localId:String, blocks:Map<String, HxcIRBlock>):Int {
		var count = 0;
		for (block in blocks)
			for (instruction in block.instructions)
				switch instruction.kind {
					case IRIODeclareUninitialized(IRPLocal(declaredId)) if (declaredId == localId):
						count++;
					case _:
				}
		return count;
	}

	/**
	 * Prove that a managed carrier acquires and moves exactly one owner.
	 *
	 * A carrier normally joins branch values, but the same protocol also makes a
	 * straight-line borrowed-value retain visible to later semantic consumers.
	 * Validation begins immediately after the declaration, follows every control
	 * flow edge, and permits only `empty -> owned -> moved`. A path may terminate
	 * while empty, such as a throwing branch, but it may never abandon an owner.
	 */
	function validateManagedCarrierFlow(localId:String, declarationBlock:HxcIRBlock, blocks:Map<String, HxcIRBlock>, path:String, source:HxcSourceSpan):Void {
		var declarationIndex = -1;
		for (index in 0...declarationBlock.instructions.length)
			switch declarationBlock.instructions[index].kind {
				case IRIODeclareManagedCarrier(IRPLocal(declaredId), _) if (declaredId == localId):
					declarationIndex = index;
				case _:
			}
		if (declarationIndex < 0) {
			add(path, "managed carrier flow has no matching declaration", source);
			return;
		}
		final pending:Array<HxcIRManagedCarrierFlowState> = [
			{blockId: declarationBlock.id, phase: IRMCEmpty, instructionIndex: declarationIndex + 1}
		];
		final visited:Map<String, Bool> = [];
		var sawAcquire = false;
		var sawMove = false;
		var invalidFlow = false;
		while (pending.length > 0) {
			final state = pending.pop();
			if (state == null)
				continue;
			final stateKey = state.blockId + ":" + state.instructionIndex + ":" + managedCarrierPhaseKey(state.phase);
			if (visited.exists(stateKey))
				continue;
			visited.set(stateKey, true);
			final current = blocks.get(state.blockId);
			if (current == null)
				continue;
			var phase = state.phase;
			for (instructionIndex in state.instructionIndex...current.instructions.length) {
				final instruction = current.instructions[instructionIndex];
				switch instruction.kind {
					case IRIODeclareManagedCarrier(IRPLocal(targetId), _) if (targetId == localId):
						// A carrier declared inside a loop is the same static IR
						// local on every visit, but each dynamic iteration starts
						// a new ownership protocol. Re-entry is safe after the prior
						// iteration moved its owner, and it is also safe when a
						// `continue` arm acquired nothing. Re-entering while owned
						// would abandon that owner and remains invalid.
						if (current.id != declarationBlock.id || phase == IRMCOwned)
							invalidFlow = true;
						phase = IRMCEmpty;
					case IRIOAcquireManagedCarrier(IRPLocal(targetId), _, _) if (targetId == localId):
						if (phase != IRMCEmpty)
							invalidFlow = true;
						phase = IRMCOwned;
						sawAcquire = true;
					case IRIOMoveManagedCarrier(IRPLocal(targetId)) if (targetId == localId):
						if (phase != IRMCOwned)
							invalidFlow = true;
						phase = IRMCMoved;
						sawMove = true;
					case _:
						if (instructionTouchesLocalPlace(instruction.kind, localId))
							invalidFlow = true;
				}
			}
			final successors:Array<String> = if (current.terminator == null) {
				[];
			} else switch current.terminator.kind {
				case IRTJump(edge): [edge.targetBlockId];
				case IRTBranch(_, whenTrue, whenFalse): [whenTrue.targetBlockId, whenFalse.targetBlockId];
				case IRTSwitch(_, cases, defaultEdge): cases.map(item -> item.edge.targetBlockId).concat([defaultEdge.targetBlockId]);
				case IRTTagSwitch(_, cases, defaultEdge):
					final result = cases.map(item -> item.edge.targetBlockId);
					if (defaultEdge != null)
						result.push(defaultEdge.targetBlockId);
					result;
				case IRTReturn(_, _) | IRTThrow(_, _) | IRTUnreachable: [];
			};
			if (successors.length == 0 && phase == IRMCOwned)
				invalidFlow = true;
			for (successor in successors)
				pending.push({blockId: successor, phase: phase, instructionIndex: 0});
		}
		if (!sawAcquire || !sawMove || invalidFlow)
			add(path, "managed carrier must acquire exactly one owner on every normal path before moving it once", source);
	}

	static function managedCarrierPhaseKey(phase:HxcIRManagedCarrierPhase):String
		return switch phase {
			case IRMCEmpty: "empty";
			case IRMCOwned: "owned";
			case IRMCMoved: "moved";
		};

	/**
		Count declarations without rescanning the function for every operation.

		The completed block map owns duplicate-block retention. Scan its instruction
		arrays directly so duplicate instruction IDs still count as occurrences.
	**/
	function managedCarrierDeclarationCount(localId:String, blocks:Map<String, HxcIRBlock>):Int {
		var counts = managedCarrierDeclarationCounts;
		if (counts == null) {
			counts = [];
			for (block in blocks)
				for (instruction in block.instructions)
					switch instruction.kind {
						case IRIODeclareManagedCarrier(IRPLocal(declaredId), _):
							final prior = counts.get(declaredId);
							counts.set(declaredId, prior == null ? 1 : prior + 1);
						case _:
					}
			managedCarrierDeclarationCounts = counts;
		}
		final count = counts.get(localId);
		return count == null ? 0 : count;
	}

	/**
	 * Check the ownership source claimed by `move-fresh`.
	 *
	 * A move is safe only when the value-producing instruction gives its caller
	 * the one owner. Managed record/enum construction, an owned call result
	 * (including a managed String), and a nested carrier move have that contract.
	 * A load does not: it borrows the owner still held by a local or parameter
	 * and must use retain-borrowed.
	 */
	static function isFreshManagedCarrierValue(valueId:String, valueSites:Map<String, HxcIRInstructionSite>):Bool {
		final site = valueSites.get(valueId);
		if (site == null)
			return false;
		return switch site.instruction.kind {
			case IRIOConstructAggregate(_, _) | IRIOZeroAggregate(_) | IRIOConstructTag(_, _, _) | IRIOCall(_) | IRIOMoveManagedCarrier(_): true;
			case _:
				false;
		};
	}

	/** Finds every instruction whose typed place payload can observe or alter one local's storage. */
	static function instructionTouchesLocalPlace(kind:HxcIRInstructionKind, localId:String):Bool
		return switch kind {
			case IRIOLoad(place) | IRIOStore(place, _) | IRIOAddress(place) | IRIOBorrowClassField(place) | IRIODeallocate(place, _) | IRIORetain(place, _) |
				IRIORelease(place, _) | IRIOTrace(place, _) | IRIODeclareUninitialized(place) | IRIODeclareManagedCarrier(place, _) |
				IRIOAcquireManagedCarrier(place, _, _) | IRIOMoveManagedCarrier(place) | IRIODefaultInitialize(place, _, _) | IRIOInitialize(place, _, _, _) |
				IRIOInitializeFixedArray(place, _, _, _) | IRIOZeroInitializeFixedArray(place, _, _) | IRIOBindVirtualTable(place, _) |
				IRIOBoundsCheck(place, _, _) | IRIOLifetime(place, _, _, _):
				placeContainsLocal(place, localId);
			case IRIOInitializeSpan(place, sourceArray, _, _): placeContainsLocal(place, localId) || placeContainsLocal(sourceArray, localId);
			case IRIOBorrowSpan(sourceArray): placeContainsLocal(sourceArray, localId);
			case IRIOAtomic(operation): placeContainsLocal(atomicInstructionPlace(operation), localId);
			case IRIOSequence(_) | IRIOConstant(_) | IRIOFunctionReference(_) | IRIOUnary(_, _, _) | IRIOBinary(_, _, _, _) | IRIOConvert(_, _, _, _, _) |
				IRIODynamic(_) | IRIOException(_) | IRIOCall(_) | IRIOConstructAggregate(_, _) | IRIOZeroAggregate(_) | IRIOConstructInterface(_, _, _) |
				IRIOUpcastInterface(_, _, _, _) | IRIOProject(_, _) | IRIOConstructTag(_, _, _) | IRIOMatchTag(_, _) | IRIOProjectTag(_, _, _, _) |
				IRIOAllocate(_, _, _, _) | IRIONullCheck(_, _):
				false;
		};

	static function placeContainsLocal(place:HxcIRPlace, localId:String):Bool
		return switch place {
			case IRPLocal(value): value == localId;
			case IRPField(base, _) | IRPIndex(base, _): placeContainsLocal(base, localId);
			case IRPGlobal(_) | IRPDereference(_): false;
		};

	/** Stable structural keys used only to pair exception records with cleanup actions. */
	static function placeKey(place:HxcIRPlace):String
		return switch place {
			case IRPLocal(id): 'local:$id';
			case IRPGlobal(id): 'global:$id';
			case IRPDereference(id): 'deref:$id';
			case IRPField(base, field): ("field:" + (placeKey(base)) + ":" + field);
			case IRPIndex(base, index): ("index:" + (placeKey(base)) + ":" + index);
		};

	static function implementationKey(implementation:HxcIRImplementation):String
		return switch implementation {
			case IRIStatic: "static";
			case IRIProgramLocal(id): 'program:$id';
			case IRIRuntime(id): 'runtime:$id';
		};

	/** True when an instance can live directly inside `{ has_value, value }`. */
	function isTaggedOptionalPayloadInstance(instanceId:String):Bool {
		final instance = typeInstances.get(instanceId);
		final declaration = instance == null ? null : typeDeclarations.get(instance.declarationId);
		if (instance == null || declaration == null)
			return false;
		return switch declaration.kind {
			case IRTKAggregate(_): instance.representation == IRRDirect;
			case IRTKTaggedUnion(_): instance.representation == IRRDirect || instance.representation == IRRTagged;
			case IRTKReference:
				switch instance.representation {
					case IRRManaged(featureId): featureId == "bytes";
					case _:
						false;
				}
			case _:
				false;
		};
	}

	/** True for every scalar, direct value, or managed Bytes optional payload. */
	function isTaggedOptionalType(type:Null<HxcIRTypeRef>):Bool
		return switch type {
			case IRTNullable(IRTBool | IRTInt(_, _) | IRTAbiInteger(_) | IRTFloat(_), IRNTagged): true;
			case IRTNullable(IRTInstance(instanceId), IRNTagged): isTaggedOptionalPayloadInstance(instanceId);
			case _: false;
		};

	/** True only for a direct C-enum instance whose constructors carry no data. */
	function isPayloadFreeDirectEnum(type:HxcIRTypeRef):Bool {
		return switch type {
			case IRTInstance(instanceId): final instance = typeInstances.get(instanceId); final declaration = instance == null ? null : typeDeclarations.get(instance.declarationId); instance != null && instance.representation == IRRDirect && declaration != null && switch declaration.kind {
					case IRTKTaggedUnion(cases):
						var payloadFree = true;
						for (tagCase in cases) {
							if (tagCase.payload.length != 0)
								payloadFree = false;
						}
						payloadFree;
					case _: false;
				};
			case _: false;
		};
	}

	/**
		Recognize the HxcIR carrier shared by imported enums and scalar typedefs.

		The typed import registry decides that the source declaration is an enum.
		The independent IR validator can still prove the operation never compares a
		struct: only a direct instance whose declaration is header-owned external
		storage passes this check.
	**/
	function isDirectExternalScalar(type:HxcIRTypeRef):Bool {
		return switch type {
			case IRTInstance(instanceId): final instance = typeInstances.get(instanceId); final declaration = instance == null ? null : typeDeclarations.get(instance.declarationId); instance != null && instance.representation == IRRDirect && declaration != null && declaration.kind == IRTKExtern;
			case _:
				false;
		};
	}

	function isNullableClassPointer(type:HxcIRTypeRef):Bool {
		return switch type {
			case IRTPointer(IRTInstance(instanceId), true): isClassInstance(instanceId);
			case _: false;
		};
	}

	function isSafeClassUpcast(source:HxcIRTypeRef, target:HxcIRTypeRef):Bool {
		return switch [source, target] {
			case [
				IRTPointer(IRTInstance(sourceId), sourceNullable),
				IRTPointer(IRTInstance(targetId), targetNullable)
			]: sourceNullable == targetNullable && sourceId != targetId && isClassAncestor(sourceId, targetId);
			case _:
				false;
		};
	}

	function isClassAncestor(sourceInstanceId:String, targetInstanceId:String):Bool {
		var current:Null<String> = sourceInstanceId;
		final seen:Map<String, Bool> = [];
		while (current != null && !seen.exists(current)) {
			seen.set(current, true);
			final instance = typeInstances.get(current);
			final declaration = instance == null ? null : typeDeclarations.get(instance.declarationId);
			if (declaration == null)
				return false;
			current = switch declaration.kind {
				case IRTKClass(layout): layout.baseInstanceId;
				case _: return false;
			};
			if (current == targetInstanceId)
				return true;
		}
		return false;
	}

	static function findAggregateField(fields:Array<HxcIRTypeField>, fieldName:String):Null<HxcIRTypeField> {
		for (field in fields) {
			if (field.name == fieldName) {
				return field;
			}
		}
		return null;
	}

	function validateFiniteDirectLayouts():Void {
		final state:Map<String, Int> = [];
		for (instance in sortedMapValues(typeInstances, item -> item.id)) {
			validateFiniteDirectLayout(instance, state, []);
		}
	}

	function validateFiniteDirectLayout(instance:HxcIRTypeInstance, state:Map<String, Int>, stack:Array<String>):Void {
		final existing = state.get(instance.id);
		if (existing == 2) {
			return;
		}
		if (existing == 1) {
			final cycle = stack.concat([instance.id]);
			add(("type-layout:" + instance.id),
				("direct by-value type layout is recursive: " + (cycle.join(" -> ")) + "; insert an explicit pointer or managed boundary"), instance.source);
			return;
		}
		state.set(instance.id, 1);
		final nextStack = stack.concat([instance.id]);
		for (dependencyId in directLayoutDependencies(instance)) {
			final dependency = typeInstances.get(dependencyId);
			if (dependency != null) {
				validateFiniteDirectLayout(dependency, state, nextStack);
			}
		}
		state.set(instance.id, 2);
	}

	function directLayoutDependencies(instance:HxcIRTypeInstance):Array<String> {
		final result:Array<String> = [];
		switch instance.representation {
			case IRRDirect | IRRTagged | IRRStackClosure(_, _):
				final declaration = typeDeclarations.get(instance.declarationId);
				if (declaration != null) {
					switch declaration.kind {
						case IRTKAggregate(fields):
							for (field in fields) {
								collectDirectLayoutDependencies(field.type, result);
							}
						case IRTKTaggedUnion(cases):
							for (tagCase in cases) {
								for (payload in tagCase.payload) {
									collectDirectLayoutDependencies(payload.type, result);
								}
							}
						case IRTKClass(layout):
							if (layout.baseInstanceId != null && result.indexOf(layout.baseInstanceId) == -1)
								result.push(layout.baseInstanceId);
							for (field in layout.fields)
								collectDirectLayoutDependencies(field.type, result);
						case IRTKPrimitive | IRTKReference | IRTKFunction | IRTKExtern:
					}
				}
			case IRROpaqueHandle | IRRManaged(_):
		}
		result.sort(compareUtf8);
		return result;
	}

	function collectDirectLayoutDependencies(type:HxcIRTypeRef, result:Array<String>):Void {
		switch type {
			case IRTInstance(instanceId):
				if (result.indexOf(instanceId) == -1) {
					result.push(instanceId);
				}
			case IRTAtomic(inner) | IRTNullable(inner, IRNTagged) | IRTFixedArray(inner, _, _):
				collectDirectLayoutDependencies(inner, result);
			case IRTBool | IRTInt(_, _) | IRTAbiInteger(_) | IRTFloat(_) | IRTString | IRTManagedString | IRTCString | IRTVoid | IRTPointer(_, _) |
				IRTCallScopedCString | IRTMutableCStringBuffer | IRTNullable(_, IRNPointer) | IRTFunction(_, _) | IRTSpan(_, _) | IRTDynamic:
		}
	}

	function validateImplementation(implementation:HxcIRImplementation, path:String, source:HxcSourceSpan):Void {
		switch implementation {
			case IRIStatic:
			case IRIProgramLocal(helperId):
				validateStableId(helperId, '$path.helper', source);
			case IRIRuntime(featureId):
				validateStableId(featureId, '$path.runtimeFeature', source);
		}
	}

	/**
		Admit a borrowed view of a collector node's exact tagged-value layout.

		The storage and value instances must name the same specialized declaration
		and arguments. This does not admit a reverse conversion: an ordinary value
		pointer is not proof of a collector allocation.
	**/
	function isCollectorEnumNodeView(sourceType:HxcIRTypeRef, targetType:HxcIRTypeRef):Bool {
		final sourceId = switch sourceType {
			case IRTInstance(id): id;
			case _: return false;
		};
		final targetId = switch targetType {
			case IRTInstance(id): id;
			case _: return false;
		};
		final source = typeInstances.get(sourceId);
		final target = typeInstances.get(targetId);
		if (source == null || target == null)
			return false;
		if (source.declarationId != target.declarationId
			|| !source.representation.match(IRRManaged("gc"))
			|| target.representation != IRRTagged
			|| source.arguments.length != target.arguments.length)
			return false;
		for (index in 0...source.arguments.length)
			if (typeKey(source.arguments[index]) != typeKey(target.arguments[index]))
				return false;
		final declaration = typeDeclarations.get(source.declarationId);
		return declaration != null && switch declaration.kind {
			case IRTKTaggedUnion(_): true;
			case _: false;
		};
	}

	function validateConversion(kind:HxcIRConversionKind, sourceType:HxcIRTypeRef, targetType:HxcIRTypeRef, implementation:HxcIRImplementation,
			failure:Null<HxcIRFailureEdge>, hasNullProof:Bool, path:String, source:HxcSourceSpan):Void {
		final requiresFailure = kind == IRCNumericChecked || kind == IRCNullableUnwrap && !hasNullProof;
		if (requiresFailure && failure == null) {
			add(path, "checked or nullable-unwrapping conversion requires an explicit failure edge", source);
		} else if (kind == IRCNullableUnwrap && hasNullProof && failure != null) {
			add(path, "a nullable unwrap with a dominating null check must not repeat a failure edge", source);
		} else if (!requiresFailure && failure != null && isPrimitiveConversion(kind)) {
			add(path, "non-failing primitive conversion must not carry a failure edge", source);
		}

		if (isPrimitiveConversion(kind)) {
			switch implementation {
				case IRIRuntime(featureId):
					add(path, 'primitive conversion `$kind` must use direct C or a program-local helper, not runtime feature `$featureId`', source);
				case IRIStatic | IRIProgramLocal(_):
			}
		}

		switch kind {
			case IRCNumericExact:
				if (!isNumeric(sourceType) || !isNumeric(targetType)) {
					add(path, "numeric-exact conversion requires numeric source and target types", source);
				}
			case IRCNumericRoundBinary32:
				if (!isFloatWidth(sourceType, 64) || !isFloatWidth(targetType, 32) || implementation != IRIStatic) {
					add(path, "binary32 rounding requires a direct f64 source to f32 target conversion", source);
				}
			case IRCNumericWidenBinary64:
				if (!isFloatWidth(sourceType, 32) || !isFloatWidth(targetType, 64) || implementation != IRIStatic) {
					add(path, "binary64 widening requires a direct f32 source to f64 target conversion", source);
				}
			case IRCNumericWrapping:
				if (!isInteger(sourceType) || !isInteger(targetType)) {
					add(path, "numeric-wrapping conversion requires integer source and target types", source);
				}
			case IRCNumericSaturating:
				if (!isFloat(sourceType) || !isInteger(targetType)) {
					add(path, "numeric-saturating conversion requires a floating source and integer target", source);
				}
			case IRCNumericChecked:
				if (!isNumeric(sourceType) || !isInteger(targetType)) {
					add(path, "numeric-checked conversion requires a numeric source and integer target", source);
				}
			case IRCNullableInject:
				if (!isNullablePair(sourceType, targetType)) {
					add(path, "nullable injection target must be the nullable representation of its source type", source);
				}
			case IRCNullableUnwrap:
				if (!isNullablePair(targetType, sourceType)) {
					add(path, "nullable unwrap target must match the nullable payload type", source);
				}
			case IRCRepresentation:
				if (!isSafeClassUpcast(sourceType, targetType) || implementation != IRIStatic || failure != null) {
					add(path, "direct representation conversion requires a null-preserving concrete-class upcast", source);
				}
			case IRCPointer:
				switch [sourceType, targetType] {
					case [
						IRTPointer(sourcePointee, sourceNullable),
						IRTPointer(targetPointee, targetNullable)
					]:
						if (sourceNullable && !targetNullable && !hasNullProof)
							add(path, "nullable-to-non-null pointer conversion requires a dominating null check", source);
						if (typeKey(sourcePointee) != typeKey(targetPointee)
							&& sourcePointee != IRTVoid
							&& targetPointee != IRTVoid
							&& !isCollectorEnumNodeView(sourcePointee, targetPointee))
							add(path, "pointer conversion may only preserve its pointee type or erase/restore it through void", source);
						if (implementation != IRIStatic || failure != null) add(path, "pointer conversion must use direct C with no independent failure edge",
							source);
					case _:
						add(path, "pointer conversion requires pointer source and target types", source);
				}
			case IRCBox | IRCUnbox:
				add(path, "Dynamic boxing and unboxing require dedicated plan-owned instructions", source);
		}
	}

	static function isPrimitiveConversion(kind:HxcIRConversionKind):Bool {
		return switch kind {
			case IRCNumericExact | IRCNumericRoundBinary32 | IRCNumericWidenBinary64 | IRCNumericWrapping | IRCNumericSaturating | IRCNumericChecked |
				IRCNullableInject | IRCNullableUnwrap:
				true;
			case IRCPointer | IRCBox | IRCUnbox | IRCRepresentation:
				false;
		}
	}

	static function isFloatWidth(type:HxcIRTypeRef, width:Int):Bool {
		return switch type {
			case IRTFloat(actual): actual == width;
			case _: false;
		}
	}

	static function isNumeric(type:HxcIRTypeRef):Bool
		return isInteger(type) || isFloat(type);

	/**
		Recognize the closed String-equality family, including non-null proofs.

		The proof-bearing variants do not change Haxe semantics. They state that
		one or both operands came from a direct String literal, which lets CAST
		omit a null branch that cannot be taken. Listing every spelling here keeps
		unknown operation names fail-closed.
	**/
	static function isStringEqualityOperation(operationId:String):Bool {
		return switch operationId {
			case "haxe.string.equal" | "haxe.string.equal.left-non-null" | "haxe.string.equal.right-non-null" | "haxe.string.equal.non-null" |
				"haxe.string.not-equal" | "haxe.string.not-equal.left-non-null" | "haxe.string.not-equal.right-non-null" | "haxe.string.not-equal.non-null":
				true;
			case _:
				false;
		};
	}

	/** Whether this closed operation spelling claims a non-null left operand. */
	static function stringEqualityRequiresLeftNonNull(operationId:String):Bool {
		return switch operationId {
			case "haxe.string.equal.left-non-null" | "haxe.string.equal.non-null" | "haxe.string.not-equal.left-non-null" | "haxe.string.not-equal.non-null":
				true;
			case _:
				false;
		};
	}

	/** Whether this closed operation spelling claims a non-null right operand. */
	static function stringEqualityRequiresRightNonNull(operationId:String):Bool {
		return switch operationId {
			case "haxe.string.equal.right-non-null" | "haxe.string.equal.non-null" | "haxe.string.not-equal.right-non-null" | "haxe.string.not-equal.non-null":
				true;
			case _:
				false;
		};
	}

	/**
		Prove that one SSA value is a real String rather than Haxe `null`.

		`IRCString` always owns compiler-emitted bytes, including a non-null byte
		address for `""`. Looking through loads or calls would require a separate
		data-flow proof, so this focused optimization deliberately accepts only a
		direct constant definition.
	**/
	static function isStringConstantValue(valueId:String, valueSites:Map<String, HxcIRInstructionSite>):Bool {
		final site = valueSites.get(valueId);
		if (site == null)
			return false;
		return switch site.instruction.kind {
			case IRIOConstant(IRCString(_, _)): true;
			case _:
				false;
		};
	}

	static function isInteger(type:HxcIRTypeRef):Bool {
		return switch type {
			case IRTInt(_, _) | IRTAbiInteger(_): true;
			case _: false;
		}
	}

	/** Return whether one integer has a compiler-known C width and signedness. */
	static function isFixedInteger(type:HxcIRTypeRef):Bool {
		return switch type {
			case IRTInt(_, _) | IRTAbiInteger(_): true;
			case _: false;
		};
	}

	static function isFloat(type:HxcIRTypeRef):Bool {
		return switch type {
			case IRTFloat(_): true;
			case _: false;
		}
	}

	static function isNullablePair(value:HxcIRTypeRef, nullable:HxcIRTypeRef):Bool {
		return switch nullable {
			case IRTNullable(inner, _): typeKey(value) == typeKey(inner);
			case IRTPointer(pointee, true):
				switch value {
					case IRTPointer(valuePointee, false): typeKey(valuePointee) == typeKey(pointee);
					case _: false;
				}
			case _: false;
		}
	}

	function validateTransition(from:HxcIRInitializationState, to:HxcIRInitializationState, path:String, source:HxcSourceSpan):Void {
		final valid = switch [from, to] {
			case [IRISUninitialized, IRISInitializing] | [IRISUninitialized, IRISInitialized] | [IRISInitializing, IRISInitialized] |
				[IRISInitializing, IRISDestroyed] | [IRISInitialized, IRISMoved] | [IRISInitialized, IRISDestroyed] | [IRISMoved, IRISInitialized] |
				[IRISMoved, IRISDestroyed] | [IRISDestroyed, IRISInitializing] | [IRISDestroyed, IRISInitialized]:
				true;
			case _:
				false;
		}
		if (!valid) {
			add(path, ("invalid lifetime transition " + (stateName(from)) + " -> " + (stateName(to))), source);
		}
	}

	function validateInitializeTransition(from:HxcIRInitializationState, to:HxcIRInitializationState, path:String, source:HxcSourceSpan):Void {
		validateTransition(from, to, '$path.transition', source);
		if (to != IRISInitialized) {
			add(path, "initialize instruction must end in initialized state", source);
		}
	}

	function validateCollectionAccessProof(place:HxcIRPlace, boundsProofs:Map<String, Bool>, path:String, source:HxcSourceSpan,
			available:Map<String, HxcIRTypeRef>, locals:Map<String, HxcIRLocal>, blockId:String, dominanceProofs:HxcIRDominanceProofs):Void {
		switch place {
			case IRPIndex(base, indexValueId):
				switch knownPlaceType(base, available, locals) {
					case IRTFixedArray(_, _, _) | IRTSpan(_, _):
						final key = collectionProofKey(base, indexValueId);
						if (key == null || !boundsProofs.exists(key) && !hasDominatingBoundsProof(key, blockId, dominanceProofs)) {
							add(path, "fixed-array/span access requires a preceding bounds policy for the same collection and index", source);
						}
					case _:
				}
				validateCollectionAccessProof(base, boundsProofs, path, source, available, locals, blockId, dominanceProofs);
			case IRPField(base, _):
				validateCollectionAccessProof(base, boundsProofs, path, source, available, locals, blockId, dominanceProofs);
			case IRPLocal(_) | IRPGlobal(_) | IRPDereference(_):
		}
	}

	/** Accept a proof only when its complete block precedes every path here. */
	static function hasDominatingBoundsProof(key:String, blockId:String, facts:HxcIRDominanceProofs):Bool {
		for (dominator in facts.controlFlow.strictDominatorsView(blockId)) {
			final proofs = facts.proofsByBlock.get(dominator);
			if (proofs != null && proofs.exists(key))
				return true;
		}
		return false;
	}

	static function collectionProofKey(collection:HxcIRPlace, indexValueId:String):Null<String> {
		final place = collectionPlaceProofKey(collection);
		return place == null ? null : '$place\x00$indexValueId';
	}

	/**
	 * Name the proof that one local currently contains a checked non-null value.
	 *
	 * HxcIR value IDs exist only in the block that computes them. A compiler
	 * staging local can carry that immutable pointer through argument-created
	 * branches, but the load in the join block receives a fresh value ID. This
	 * separate key lets dominance analysis transfer the earlier null check
	 * through the local without emitting a redundant second runtime check.
	 * Any later store replaces or removes the proof according to the stored
	 * value, so mutable locals cannot keep a stale non-null claim.
	 */
	static inline function nonNullLocalProofKey(localId:String):String
		return 'checked-local\x00$localId';

	/**
		Name the proof that a conversion only made a known object nullable.

		The proof belongs to this one value. It has its own key, so storing the value
		does not make the local non-null: a later write, also through an alias, can
		put null there.
	**/
	static inline function knownObjectProofKey(valueId:String):String
		return 'known-object\x00$valueId';

	/** Tell whether a value was checked, or comes from an object that always exists. */
	static function provesObject(nullProofs:Map<String, Bool>, valueId:String):Bool
		return nullProofs.exists(valueId) || nullProofs.exists(knownObjectProofKey(valueId));

	/**
		Give one stable in-block collection place an exact proof identity.

		Owned fixed-array fields are addressed through the receiver value and field
		path. Value IDs are block-local, so these keys cannot accidentally carry a
		pointer proof across blocks; ordinary local/global keys retain dominance.
	**/
	static function collectionPlaceProofKey(place:HxcIRPlace):Null<String> {
		return switch place {
			case IRPLocal(localId): ("local:" + localId.length + ":" + localId);
			case IRPGlobal(globalId): ("global:" + globalId.length + ":" + globalId);
			case IRPDereference(valueId): ("deref:" + valueId.length + ":" + valueId);
			case IRPField(base, fieldName):
				final baseKey = collectionPlaceProofKey(base);
				baseKey == null ? null : ("field:" + baseKey.length + ":" + baseKey + ":" + fieldName.length + ":" + fieldName);
			case IRPIndex(_, _): null;
		};
	}

	function validateBoundsPolicy(policy:HxcIRBoundsPolicy, path:String, source:HxcSourceSpan, collection:HxcIRPlace, indexValueId:String,
			boundsInstructionId:String, currentBlock:HxcIRBlock, available:Map<String, HxcIRTypeRef>, locals:Map<String, HxcIRLocal>,
			instructionSites:Map<String, HxcIRInstructionSite>, valueSites:Map<String, HxcIRInstructionSite>):Void {
		final knownLength = knownCollectionLength(collection, available, locals, instructionSites);
		switch policy {
			case IRBPCheckedAbort(policyProfile, buildMode):
				if (policyProfile != "portable" && policyProfile != "metal") {
					add(path, 'bounds policy has unknown profile `$policyProfile`', source);
				} else if (policyProfile != profile) {
					add(path, 'bounds policy profile `$policyProfile` does not match validator profile `$profile`', source);
				}
				if (buildMode != "debug" && buildMode != "release" && buildMode != "minsizerel") {
					add(path, 'bounds policy has unknown build mode `$buildMode`', source);
				}
			case IRBPStaticProof(length, index):
				if (length <= 0 || index < 0 || index >= length) {
					add(path, 'invalid static bounds proof for index $index and length $length', source);
				}
				if (knownLength == null) {
					add(path, "static bounds proof cannot establish the collection's compiler-owned length", source);
				} else if (knownLength != length) {
					add(path, 'static bounds proof length $length does not match collection length $knownLength', source);
				}
				if (!isIntegerConstant(valueSites.get(indexValueId), index, currentBlock.id, "i32")) {
					add(path, "static bounds proof index must be the exact in-block Haxe Int constant it claims", source);
				}
			case IRBPLoopGuarded(guardInstructionId, indexLocalId, length):
				validateStableId(guardInstructionId, '$path.guardInstruction', source);
				validateStableId(indexLocalId, '$path.indexLocal', source);
				if (length <= 0) {
					add(path, "loop-guarded bounds proof requires a positive length", source);
				}
				if (knownLength == null) {
					add(path, "loop bounds proof cannot establish the collection's compiler-owned length", source);
				} else if (knownLength != length) {
					add(path, 'loop bounds length $length does not match collection length $knownLength', source);
				}
				final indexLocal = locals.get(indexLocalId);
				if (indexLocal == null || typeKey(indexLocal.type) != "abi:size") {
					add(path, "loop bounds proof index local must have size_t representation", source);
				}
				final guardSite = instructionSites.get(guardInstructionId);
				if (guardSite == null) {
					add(path, 'loop bounds proof refers to unknown guard instruction `$guardInstructionId`', source);
				} else {
					final guardResult = guardSite.instruction.result;
					final shapeValid = switch guardSite.instruction.kind {
						case IRIOBinary("hxc.size.less.span-index", leftValueId, rightValueId, IRIStatic): isLocalLoad(valueSites.get(leftValueId),
								indexLocalId, guardSite.block.id,
								"abi:size") && isIntegerConstant(valueSites.get(rightValueId), length, guardSite.block.id, "abi:size");
						case _: false;
					};
					if (guardResult == null || typeKey(guardResult.type) != "bool" || !shapeValid) {
						add(path, "loop bounds proof guard must be the exact static size_t index-local < length comparison", source);
					} else {
						final branchValid = guardSite.block.terminator != null && switch guardSite.block.terminator.kind {
							case IRTBranch(conditionValueId, whenTrue, _): conditionValueId == guardResult.id && whenTrue.targetBlockId == currentBlock.id;
							case _: false;
						};
						if (!branchValid) {
							add(path, "loop bounds proof guard must branch directly to the checked body on true", source);
						}
					}
				}
				final indexSite = valueSites.get(indexValueId);
				if (!isLocalLoad(indexSite, indexLocalId, currentBlock.id, "abi:size")
					|| !immediatelyPrecedes(indexSite, boundsInstructionId, currentBlock)) {
					add(path, "loop bounds proof index must immediately reload the guarded size_t local in the checked body", source);
				}
		}
	}

	function knownCollectionLength(collection:HxcIRPlace, available:Map<String, HxcIRTypeRef>, locals:Map<String, HxcIRLocal>,
			instructionSites:Map<String, HxcIRInstructionSite>):Null<Int> {
		final placeType = knownPlaceType(collection, available, locals);
		switch placeType {
			case IRTFixedArray(_, length, _):
				return length;
			case _:
		}
		return switch collection {
			case IRPLocal(localId):
				final local = locals.get(localId);
				if (local == null) {
					null;
				} else {
					switch local.type {
						case IRTFixedArray(_, length, _): length;
						case IRTSpan(_, _):
							var sourceLength:Null<Int> = null;
							var initializerCount = 0;
							for (site in instructionSites) {
								switch site.instruction.kind {
									case IRIOInitializeSpan(IRPLocal(targetId), source, _, _) if (targetId == localId):
										initializerCount++;
										sourceLength = switch knownPlaceType(source, available, locals) {
											case IRTFixedArray(_, length, _): length;
											case _: null;
										};
									case _:
								}
							}
							initializerCount == 1 ? sourceLength : null;
						case _: null;
					}
				}
			case IRPGlobal(_) | IRPField(_, _) | IRPIndex(_, _) | IRPDereference(_): null;
		};
	}

	static function immediatelyPrecedes(site:Null<HxcIRInstructionSite>, instructionId:String, block:HxcIRBlock):Bool {
		if (site == null || site.block.id != block.id) {
			return false;
		}
		for (index in 1...block.instructions.length) {
			if (block.instructions[index - 1].id == site.instruction.id && block.instructions[index].id == instructionId) {
				return true;
			}
		}
		return false;
	}

	static function isLocalLoad(site:Null<HxcIRInstructionSite>, localId:String, blockId:String, expectedType:String):Bool {
		return site != null && site.block.id == blockId && switch site.instruction.kind {
			case IRIOLoad(IRPLocal(loadedLocalId)): site.instruction.result != null && loadedLocalId == localId && typeKey(site.instruction.result.type) == expectedType;
			case _: false;
		};
	}

	static function isIntegerConstant(site:Null<HxcIRInstructionSite>, expected:Int, blockId:String, expectedType:String):Bool {
		return site != null && site.block.id == blockId && switch site.instruction.kind {
			case IRIOConstant(IRCInt(value)): site.instruction.result != null && typeKey(site.instruction.result.type) == expectedType && Std.parseInt(value) == expected;
			case _: false;
		};
	}

	static function isRootPlace(place:HxcIRPlace):Bool {
		return switch place {
			case IRPLocal(_) | IRPGlobal(_): true;
			case IRPField(_, _) | IRPIndex(_, _) | IRPDereference(_): false;
		};
	}

	static function isCollectionType(type:HxcIRTypeRef):Bool {
		return switch type {
			case IRTFixedArray(_, _, _) | IRTSpan(_, _): true;
			case _: false;
		};
	}

	function validateTypeRef(type:HxcIRTypeRef, path:String, source:HxcSourceSpan, allowVoid:Bool):Void {
		switch type {
			case IRTBool | IRTString | IRTManagedString | IRTCString | IRTCallScopedCString | IRTMutableCStringBuffer | IRTDynamic:
			case IRTInt(width, _):
				if (width != 8 && width != 16 && width != 32 && width != 64) {
					add(path, 'integer width $width is unsupported; expected 8, 16, 32, or 64', source);
				}
			case IRTAbiInteger(_):
			case IRTFloat(width):
				if (width != 32 && width != 64) {
					add(path, 'floating width $width is unsupported; expected 32 or 64', source);
				}
			case IRTAtomic(element):
				validateTypeRef(element, '$path.element', source, false);
				switch element {
					case IRTBool | IRTInt(32, true) | IRTPointer(_, _):
					case _:
						add(path, "atomic storage requires Bool, Int, or a typed managed reference; found `" + typeKey(element) + "`", source);
				}
			case IRTVoid:
				if (!allowVoid) {
					add(path, "Void is not a storable value type", source);
				}
			case IRTInstance(instanceId):
				if (!typeInstances.exists(instanceId)) {
					add(path, 'type refers to unknown instance `$instanceId`', source);
				}
			case IRTPointer(pointee, _):
				validateTypeRef(pointee, '$path.pointee', source, true);
			case IRTNullable(inner, representation):
				validateTypeRef(inner, '$path.value', source, false);
				switch inner {
					case IRTNullable(_, _):
						add(path, "nested nullable values must be canonicalized to one nullable layer", source);
					case IRTVoid | IRTFunction(_, _) | IRTString | IRTManagedString | IRTCString | IRTCallScopedCString | IRTMutableCStringBuffer | IRTDynamic:
						add(path, "Void, string views, function, and Dynamic types cannot use a primitive nullable representation", source);
					case _:
				}
				switch representation {
					case IRNTagged:
						switch inner {
							case IRTBool | IRTInt(_, _) | IRTAbiInteger(_) | IRTFloat(_):
							case IRTInstance(instanceId) if (isTaggedOptionalPayloadInstance(instanceId)):
							case _:
								add(path, "tagged nullability requires a direct scalar, closed-record, closed-enum, or managed Bytes payload", source);
						}
					case IRNPointer:
						switch inner {
							case IRTInstance(_):
							case _:
								add(path,
									"pointer nullable wrappers require a reference instance; native pointers encode nullability directly on their pointer type",
									source);
						}
				}
			case IRTFunction(parameters, result):
				for (index => parameter in parameters) {
					validateTypeRef(parameter, '$path.parameter:$index', source, false);
				}
				validateTypeRef(result, '$path.result', source, true);
			case IRTFixedArray(element, length, witnessId):
				validateTypeRef(element, '$path.element', source, false);
				if (length <= 0) {
					add(path, "fixed-array length must be positive for strict C11", source);
				}
				validateStableId(witnessId, '$path.witness', source);
				switch element {
					case IRTBool | IRTInt(_, _) | IRTAbiInteger(_) | IRTFloat(_):
					case _:
						add(path, "the admitted fixed-array slice requires a direct scalar element", source);
				}
			case IRTSpan(element, _):
				validateTypeRef(element, '$path.element', source, false);
				switch element {
					case IRTBool | IRTInt(_, _) | IRTAbiInteger(_) | IRTFloat(_):
					case _:
						add(path, "the admitted span slice requires a direct scalar element", source);
				}
		}
	}

	function validateConstant(value:HxcIRConstant, path:String, source:HxcSourceSpan):Void {
		switch value {
			case IRCInt(text):
				if (!~/^-?(0|[1-9][0-9]*)$/.match(text)) {
					add(path, 'integer constant `$text` is not canonical decimal', source);
				}
			case IRCFloat(text):
				if (!~/^-?(0|[1-9][0-9]*)(\.[0-9]+)?([eE][+-]?[0-9]+)?$/.match(text)) {
					add(path, 'floating constant `$text` is not canonical decimal', source);
				}
			case IRCBool(_) | IRCNull:
			case IRCString(text, byteLength):
				final actual = HxcUtf8.byteLength(text);
				if (actual == null) {
					add(path, "string constant is not a valid Unicode-scalar sequence", source);
				} else if (byteLength != actual) {
					add(path, 'string constant records UTF-8 byte length $byteLength but encodes to $actual byte(s)', source);
				}
			case IRCCStringLiteral(text, byteLength):
				final actual = HxcUtf8.byteLength(text);
				if (actual == null) {
					add(path, "C string literal is not a valid Unicode-scalar sequence", source);
				} else if (text.indexOf("\x00") != -1) {
					add(path, "C string literal contains an embedded NUL byte", source);
				} else if (byteLength != actual) {
					add(path, 'C string literal records UTF-8 byte length $byteLength but encodes to $actual byte(s)', source);
				}
			case IRCNativeConstant(constantId):
				validateStableId(constantId, '$path.nativeConstant', source);
		}
	}

	/** Reject an integer literal that its declared fixed-width carrier cannot hold. */
	function validateFixedWidthIntegerConstant(value:HxcIRConstant, type:HxcIRTypeRef, path:String, source:HxcSourceSpan):Void {
		switch value {
			case IRCInt(text):
				switch type {
					case IRTInt(width, signed) if (!fixedWidthIntegerConstantFits(text, width, signed)):
						add(path, ("integer constant `" + text + "` is outside the " + (signed ? "signed" : "unsigned") + " " + width + "-bit range"), source);
					case _:
				}
			case _:
		}
	}

	/** Compare canonical decimal text with one fixed-width range without a host integer parser. */
	static function fixedWidthIntegerConstantFits(text:String, width:Int, signed:Bool):Bool {
		if (!~/^-?(0|[1-9][0-9]*)$/.match(text))
			return true;
		final negative = text.charAt(0) == "-";
		if (!signed && negative)
			return false;
		final magnitude = negative ? text.substr(1) : text;
		final maximum = switch [width, signed, negative] {
			case [8, true, true]: "128";
			case [8, true, false]: "127";
			case [8, false, _]: "255";
			case [16, true, true]: "32768";
			case [16, true, false]: "32767";
			case [16, false, _]: "65535";
			case [32, true, true]: "2147483648";
			case [32, true, false]: "2147483647";
			case [32, false, _]: "4294967295";
			case [64, true, true]: "9223372036854775808";
			case [64, true, false]: "9223372036854775807";
			case [64, false, _]: "18446744073709551615";
			case _: return true;
		};
		return magnitude.length < maximum.length || magnitude.length == maximum.length && magnitude <= maximum;
	}

	function constantMatchesType(value:HxcIRConstant, type:HxcIRTypeRef):Bool {
		return switch value {
			case IRCInt(_):
				switch type {
					case IRTInt(_, _) | IRTAbiInteger(_): true;
					case _: false;
				}
			case IRCFloat(_):
				switch type {
					case IRTFloat(_): true;
					case _: false;
				}
			case IRCBool(_): type == IRTBool;
			case IRCString(_, _): type == IRTString || type == IRTManagedString;
			case IRCCStringLiteral(_, _): type == IRTCString;
			case IRCNativeConstant(_): switch type {
					case IRTBool | IRTInt(_, _) | IRTAbiInteger(_) | IRTFloat(_): true;
					case IRTInstance(instanceId): final instance = typeInstances.get(instanceId); final declaration = instance == null ? null : typeDeclarations.get(instance.declarationId); instance != null && instance.representation == IRRDirect && declaration != null && switch declaration.kind {
							case IRTKExtern | IRTKAggregate(_): true;
							case _: false;
						};
					case _: false;
				};
			case IRCNull:
				switch type {
					case IRTString | IRTManagedString | IRTPointer(_, true) | IRTNullable(_, _): true;
					case IRTInstance(_): isManagedArrayReference(type) || isManagedIntBoolMap(type) || isManagedStringMapReference(type);
					case _: false;
				}
		};
	}

	function validateSpan(span:HxcSourceSpan, path:String):Void {
		if (!HxcSourceSpan.isNormalizedFile(span.file)) {
			final stableSource = span.stableForDiagnostic();
			add(path, "source path must be normalized, repository-relative UTF-8 with `/` separators; the unstable spelling was redacted", stableSource);
		}
		if (!HxcIRValidator.hasOneBasedCoordinates(span)) {
			add(path, "source line and column values must be one-based", span);
		} else if (!HxcIRValidator.hasOrderedCoordinates(span)) {
			add(path, "source span end precedes its start", span);
		}
	}

	function validateStableId(value:String, path:String, source:HxcSourceSpan):Void {
		if (!HxcIRValidator.isStableId(value)) {
			add(path, ("stable identifier `" + (escaped(value)) + "` is empty, padded, or contains control characters"), source);
		}
	}

	function validateText(value:String, path:String, source:HxcSourceSpan):Void {
		if (value == "" || hasControl(value)) {
			add(path, "text must be non-empty and contain no control characters", source);
		}
	}

	function hasControl(value:String):Bool
		return HxcIRValidator.hasControlCharacters(value);

	function add(path:String, message:String, source:HxcSourceSpan):Void
		diagnostics.push(HxcIRDiagnostic.invalidIR(profile, path, message, source));

	static function stateName(state:HxcIRInitializationState):String {
		return switch state {
			case IRISUninitialized: "uninitialized";
			case IRISInitializing: "initializing";
			case IRISInitialized: "initialized";
			case IRISMoved: "moved";
			case IRISDestroyed: "destroyed";
		}
	}

	static function typeKey(type:HxcIRTypeRef):String {
		return switch type {
			case IRTBool: "bool";
			case IRTInt(width, signed): ("" + (signed ? "i" : "u") + width);
			case IRTAbiInteger(kind): ("abi:" + (abiIntegerKey(kind)));
			case IRTFloat(width): 'f$width';
			case IRTAtomic(element): "atomic<" + typeKey(element) + ">";
			case IRTString: "string-utf8";
			case IRTManagedString: "managed-string-utf8";
			case IRTCString: "cstring-borrowed-literal";
			case IRTCallScopedCString: "cstring-call-borrow";
			case IRTMutableCStringBuffer: "mutable-cstring-buffer-call-borrow";
			case IRTVoid: "void";
			case IRTInstance(instanceId): 'instance:$instanceId';
			case IRTPointer(pointee, nullable): ("pointer:" + (nullable ? "nullable" : "nonnull") + "<" + (typeKey(pointee)) + ">");
			case IRTNullable(inner, representation): ("nullable:" + (nullableRepresentationKey(representation)) + "<" + (typeKey(inner)) + ">");
			case IRTFunction(parameters, result): ("function(" + (parameters.map(typeKey).join(",")) + ")->" + (typeKey(result)));
			case IRTFixedArray(element, length, witnessId): ("fixed-array:" + length + ":" + witnessId + "<" + (typeKey(element)) + ">");
			case IRTSpan(element, mutable): ("span:" + (mutable ? "mutable" : "const") + "<" + (typeKey(element)) + ">");
			case IRTDynamic: "dynamic";
		}
	}

	static function abiIntegerKey(kind:HxcIRAbiIntegerKind):String {
		return switch kind {
			case IRAKSize: "size";
			case IRAKPtrDiff: "ptrdiff";
			case IRAKIntPtr: "intptr";
			case IRAKUIntPtr: "uintptr";
		}
	}

	static function nullableRepresentationKey(representation:HxcIRNullableRepresentation):String {
		return switch representation {
			case IRNTagged: "tagged";
			case IRNPointer: "pointer";
		}
	}

	static function constantKey(value:HxcIRConstant):String {
		return switch value {
			case IRCInt(text): 'int:$text';
			case IRCFloat(text): 'float:$text';
			case IRCBool(flag): 'bool:$flag';
			case IRCString(text, byteLength): ("string-utf8:" + byteLength + ":" + (escaped(text)));
			case IRCCStringLiteral(text, byteLength): ("cstring-literal:" + byteLength + ":" + (escaped(text)));
			case IRCNativeConstant(constantId): ("native-constant:" + (escaped(constantId)));
			case IRCNull: "null";
		}
	}

	static function escaped(value:String):String
		return HxcJsonString.quote(value);

	static function sorted<T>(values:Array<T>, key:T->String):Array<T> {
		final copy = values.copy();
		copy.sort((left, right) -> compareUtf8(key(left), key(right)));
		return copy;
	}

	static function sortedMapValues<T>(values:Map<String, T>, key:T->String):Array<T> {
		final copy = [for (value in values) value];
		copy.sort((left, right) -> compareUtf8(key(left), key(right)));
		return copy;
	}

	static function compareDiagnostics(left:HxcIRDiagnostic, right:HxcIRDiagnostic):Int {
		var result = compareUtf8(left.source.file, right.source.file);
		if (result != 0)
			return result;
		result = left.source.startLine - right.source.startLine;
		if (result != 0)
			return result;
		result = left.source.startColumn - right.source.startColumn;
		if (result != 0)
			return result;
		result = compareUtf8(left.id, right.id);
		if (result != 0)
			return result;
		result = compareUtf8(left.irPath, right.irPath);
		return result != 0 ? result : compareUtf8(left.message, right.message);
	}

	static function compareUtf8(left:String, right:String):Int {
		return reflaxe.c.CUtf8Order.compare(left, right);
	}
}
