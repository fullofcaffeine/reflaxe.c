package reflaxe.c.lowering;

#if (macro || reflaxe_runtime)
import haxe.io.Bytes;
import haxe.macro.Type;
import haxe.macro.TypeTools;
import haxe.macro.TypedExprTools;
import reflaxe.c.CompilationContext;
import reflaxe.c.CPhaseTiming;
import reflaxe.c.frontend.TypedProgramInput;
import reflaxe.c.ir.HxcIRDiagnostic;
import reflaxe.c.lowering.CBodyLowering.CBodyFunctionInput;
import reflaxe.c.lowering.CBodyLowering.CBodyGlobalInput;
import reflaxe.c.lowering.CBodyLowering.CBodyInitializerInput;
import reflaxe.c.lowering.CBodyConstructor.CBodyConstructorInput;
import reflaxe.c.lowering.CBodyArray.CBodyArrayRecognition;
import reflaxe.c.lowering.CBodyBytes.CBodyBytesRecognition;
import reflaxe.c.lowering.CBodyDate.CBodyDateRecognition;
import reflaxe.c.lowering.CBodyIntMap.CBodyIntMapRecognition;
import reflaxe.c.lowering.CBodyIterator.CBodyIteratorRecognition;
import reflaxe.c.lowering.CBodyStringMap.CBodyStringMapRecognition;
import reflaxe.c.lowering.CBodyTypedMap.CBodyTypedMapRecognition;
import reflaxe.c.lowering.CBodyDispatch.CBodyDispatchCatalog;
import reflaxe.c.lowering.CBodyDispatch.CBodyDispatchGraph;
import reflaxe.c.lowering.CBodyIntrinsicReceiver.CBodyIntrinsicReceiverFamily;
import reflaxe.c.lowering.CGenericSpecialization.CGenericCallResolver;
import reflaxe.c.lowering.CGenericSpecialization.CGenericFunctionSpecialization;
import reflaxe.c.lowering.CGenericSpecialization.CGenericSpecializationReason;
import reflaxe.c.lowering.CGenericSpecialization.CGenericTypeArgument;
import reflaxe.c.lowering.CGenericSpecialization.CGenericTypeCanonicalizer;
import reflaxe.c.lowering.CGenericSpecializationContract;
import reflaxe.c.semantics.CDeclarationFacts;

/** Reachable static-function inputs plus the semantic executable entry ID. */
class CStaticFunctionGraph {
	public final entryFunctionId:String;
	public final functions:Array<CBodyFunctionInput>;
	public final globals:Array<CBodyGlobalInput>;
	public final constructors:Array<CBodyConstructorInput>;
	public final specializations:Array<CGenericFunctionSpecialization>;
	public final dispatch:CBodyDispatchGraph;

	public function new(entryFunctionId:String, functions:Array<CBodyFunctionInput>, globals:Array<CBodyGlobalInput>,
			constructors:Array<CBodyConstructorInput>, specializations:Array<CGenericFunctionSpecialization>, dispatch:CBodyDispatchGraph) {
		this.entryFunctionId = entryFunctionId;
		this.functions = functions.copy();
		this.globals = globals.copy();
		this.constructors = constructors.copy();
		this.specializations = specializations.copy();
		this.dispatch = dispatch;
	}
}

private typedef CConstructorDependency = {
	final targetId:String;
	final position:haxe.macro.Expr.Position;
}

/** Collects only direct static targets reachable from the typed Haxe entry body. */
class CStaticFunctionGraphCollector {
	public static inline final MAX_FUNCTION_SPECIALIZATIONS = CGenericSpecializationContract.MAX_FUNCTION_SPECIALIZATIONS;

	final context:CompilationContext;
	final specializationsByKey:Map<String, CGenericFunctionSpecialization> = [];
	final specializationKeysByDigest:Map<String, String> = [];

	/** The concrete constructor that each constructor reaches through `super(...)`. */
	final selectedBaseConstructors:Map<String, String> = [];

	var dispatchCatalog:Null<CBodyDispatchCatalog> = null;

	public function new(context:CompilationContext) {
		this.context = context;
	}

	public function collect(entry:CBodyFunctionInput, program:TypedProgramInput, ?initializers:Array<CBodyInitializerInput>):CStaticFunctionGraph {
		CPhaseTiming.startProgressDetail("dispatch catalog analysis");
		final dispatchCatalogTimer = CPhaseTiming.startDetail(CDTAnalysisDispatchCatalog);
		dispatchCatalog = new CBodyDispatchCatalog(context, program,
			(base, arguments, reason) -> specializedInput(base, requireSpecialization(base, arguments, reason)));
		CPhaseTiming.stopDetail(dispatchCatalogTimer);
		CPhaseTiming.stopProgressDetail("dispatch catalog analysis");
		CPhaseTiming.startProgressDetail("reachable input indexing");
		final inputIndexingTimer = CPhaseTiming.startDetail(CDTAnalysisInputIndexing);
		final available = staticFunctionInputs(program);
		final availableConstructors = constructorInputs(program);
		CPhaseTiming.stopDetail(inputIndexingTimer);
		CPhaseTiming.stopProgressDetail("reachable input indexing");
		final byId:Map<String, CBodyFunctionInput> = [];
		final pending:Array<CBodyFunctionInput> = [];
		final constructorsById:Map<String, CBodyConstructorInput> = [];
		final pendingConstructors:Array<CBodyConstructorInput> = [];
		final constructorDependencies:Map<String, Array<CConstructorDependency>> = [];
		if (typeParameters(entry).length != 0) {
			unsupportedAt(entry.expression.pos, entry.sourcePath, "entry-point-generic-parameters:" + typeParameters(entry).length);
		}
		add(entry, byId, pending);
		available.set(CBodyLowering.functionId(entry.declarationPath, entry.fieldName), entry);
		var functionIndex = 0;
		var constructorIndex = 0;
		CPhaseTiming.startProgressDetail("reachable graph traversal");
		final graphTraversalTimer = CPhaseTiming.startDetail(CDTAnalysisGraphTraversal);
		drainPending(available, availableConstructors, byId, pending, constructorsById, pendingConstructors, constructorDependencies, functionIndex,
			constructorIndex);
		functionIndex = pending.length;
		constructorIndex = pendingConstructors.length;
		if (initializers != null) {
			for (initializer in initializers) {
				final initializerCaller:CBodyFunctionInput = {
					modulePath: initializer.modulePath,
					declarationPath: initializer.declarationPath,
					readableDeclarationPath: initializer.readableDeclarationPath,
					sourcePath: initializer.sourcePath,
					fieldName: initializer.displayName,
					sourceOrder: initializer.sourceOrder,
					fieldType: initializer.expression.t,
					expression: initializer.expression,
					typeParameters: [],
					specialization: null
				};
				CPhaseTiming.recordBodyWalk();
				collectExpression(initializer.expression, initializerCaller, null, available, availableConstructors, byId, pending, constructorsById,
					pendingConstructors, constructorDependencies);
				while (functionIndex < pending.length || constructorIndex < pendingConstructors.length) {
					if (functionIndex < pending.length) {
						final caller = pending[functionIndex++];
						CPhaseTiming.recordBodyWalk();
						collectExpression(caller.expression, caller, null, available, availableConstructors, byId, pending, constructorsById,
							pendingConstructors, constructorDependencies);
					}
					if (constructorIndex < pendingConstructors.length) {
						final constructor = pendingConstructors[constructorIndex++];
						CPhaseTiming.recordBodyWalk();
						collectExpression(constructor.expression, constructorCaller(constructor), constructor, available, availableConstructors, byId,
							pending, constructorsById, pendingConstructors, constructorDependencies);
					}
				}
			}
		}
		CPhaseTiming.stopDetail(graphTraversalTimer);
		CPhaseTiming.stopProgressDetail("reachable graph traversal");
		CPhaseTiming.startProgressDetail("reachable graph finalization");
		final graphFinalizationTimer = CPhaseTiming.startDetail(CDTAnalysisGraphFinalization);
		final functions = [for (fn in byId) fn];
		functions.sort(compareInputs);
		final constructors = finalizeConstructors(constructorsById, constructorDependencies);
		// An empty constructor gets no C function, so its copies are not generated code.
		final elided = [for (constructor in constructors) if (constructor.elided) constructor.id => true];
		final specializations = [
			for (specialization in specializationsByKey)
				if (!elided.exists(specialization.instanceId)) specialization
		];
		specializations.sort((left, right) -> CGenericTypeCanonicalizer.compareUtf8(left.key, right.key));
		final result = new CStaticFunctionGraph(CBodyLowering.functionInputId(entry), functions, staticGlobalInputs(program), constructors, specializations,
			requireDispatchCatalog().finish());
		CPhaseTiming.stopDetail(graphFinalizationTimer);
		CPhaseTiming.stopProgressDetail("reachable graph finalization");
		return result;
	}

	function collectExpression(expression:TypedExpr, caller:CBodyFunctionInput, currentConstructor:Null<CBodyConstructorInput>,
			available:Map<String, CBodyFunctionInput>, availableConstructors:Map<String, CBodyConstructorInput>, byId:Map<String, CBodyFunctionInput>,
			pending:Array<CBodyFunctionInput>, constructorsById:Map<String, CBodyConstructorInput>, pendingConstructors:Array<CBodyConstructorInput>,
			constructorDependencies:Map<String, Array<CConstructorDependency>>, ?dynamicClasses:Map<Int, Ref<ClassType>>, receiverOnly:Bool = false):Void {
		CPhaseTiming.recordNodeVisit();
		final exactDynamicClasses:Map<Int, Ref<ClassType>> = dynamicClasses == null ? [] : dynamicClasses;
		// `super(...)` has the type of the base class, but it is not a value.
		final isSuper = switch expression.expr {
			case TConst(TSuper): true;
			case _: false;
		};
		if (!receiverOnly && !isSuper)
			switch TypeTools.follow(expression.t) {
				case TInst(classReference, _):
					final declaration = CDeclarationFacts.ofClass(classReference);
					if (!declaration.isInterface && !declaration.isExtern)
						for (method in requireDispatchCatalog().markValueClass(classReference))
							add(method, byId, pending);
				case _:
			}
		switch expression.expr {
			case TVar(variable, initializer) if (isDynamicType(variable.t)):
				if (initializer != null)
					setExactDynamicClass(exactDynamicClasses, variable.id, exactDynamicClass(initializer, exactDynamicClasses));
			case TBinop(OpAssign, left, right):
				switch unwrapExpression(left).expr {
					case TLocal(variable) if (isDynamicType(left.t)):
						setExactDynamicClass(exactDynamicClasses, variable.id, exactDynamicClass(right, exactDynamicClasses));
					case _:
				}
			case TField(_, FStatic(classReference, fieldReference)) if (isFunctionType(expression.t)):
				final field = fieldReference.get();
				// A non-capturing function value still makes its declaration reachable
				// even though no direct `TCall` node names it. Generic function values
				// need a separate specialization contract and remain fail-closed.
				if (field.params.length == 0) {
					final targetId = CBodyLowering.functionId(classReference.toString(), field.name);
					final target = available.get(targetId);
					if (target != null)
						add(target, byId, pending);
				}
			case TNew(classReference, _, _)
				if (CBodyArrayRecognition.isCoreArray(classReference)
					|| CBodyIntMapRecognition.isIntMap(classReference)
					|| CBodyIteratorRecognition.arrayKind(classReference) != null
					|| CBodyIteratorRecognition.isMapKeyValue(classReference)
					|| CBodyStringMapRecognition.isStringMap(classReference)
					|| CBodyTypedMapRecognition.family(classReference) != null):
				// These standard containers have compiler-owned shared representations.
				// Their target-source classes exist for natural Haxe typing, not ordinary
				// construction, method reachability, or virtual-table discovery.
			case TNew(classReference, parameters, _):
				final target = constructorForGraph(classReference, parameters, caller, expression.pos, availableConstructors);
				if (target != null) {
					addConstructor(target, constructorsById, pendingConstructors);
				}
				if (currentConstructor != null && target != null) {
					addConstructorDependency(currentConstructor.id, target.id, expression.pos, constructorDependencies);
				}
				final callerId = currentConstructor == null ? CBodyLowering.functionInputId(caller) : currentConstructor.id;
				for (method in requireDispatchCatalog().markConstructed(classReference, parameters, callerId, caller.specialization, expression.pos,
					caller.sourcePath))
					add(method, byId, pending);
			case TCall(callee, _) if (currentConstructor != null && isSuperCall(callee)):
				final baseId = currentConstructor.baseConstructorId;
				if (baseId == null) {
					unsupportedAt(expression.pos, caller.sourcePath, "TCall(super:constructor-without-base:" + currentConstructor.declarationPath + ")");
				}
				final superClass = currentConstructor.classReference.get().superClass;
				final target = superClass == null ? null : constructorForGraph(superClass.t, superClass.params, caller, expression.pos, availableConstructors);
				if (target != null) {
					selectedBaseConstructors.set(currentConstructor.id, target.id);
					addConstructor(target, constructorsById, pendingConstructors);
					addConstructorDependency(currentConstructor.id, target.id, expression.pos, constructorDependencies);
				}
			case TCall(callee, _) if (isOrdinaryInstanceCall(callee)):
				final callerId = currentConstructor == null ? CBodyLowering.functionInputId(caller) : currentConstructor.id;
				for (method in requireDispatchCatalog().collectCall(expression, callerId, caller.sourcePath, caller.specialization))
					add(method, byId, pending);
			case TCall(callee, arguments)
				if (!isCompilerIntrinsicCall(callee)
					&& !isAtomicIntrinsicCall(callee)
					&& !isStructInitIntrinsicCall(callee)
					&& !isBytesIntrinsicCall(callee)
					&& !isDateIntrinsicCall(callee)
					&& !isDateHostIntrinsicCall(callee)
					&& !isTimerStampIntrinsicCall(callee)
					&& !CBodyFixedArray.isZeroCall(callee, arguments.length)):
				switch unwrapExpression(callee).expr {
					case TField(receiver, FDynamic(name)):
						final exactClass = exactDynamicClass(receiver, exactDynamicClasses);
						if (exactClass != null) {
							final method = requireDispatchCatalog().exactDynamicMethod(exactClass, name);
							if (method != null)
								add(method, byId, pending);
						}
					case _:
				}
				final baseTargetId = directStaticFunctionId(callee);
				final target = baseTargetId == null ? null : available.get(baseTargetId);
				if (target != null && baseTargetId != null) {
					final parameters = typeParameters(target);
					if (parameters.length == 0) {
						add(target, byId, pending);
					} else {
						final resolved = CGenericCallResolver.resolve(baseTargetId, target.fieldType, parameters, callee.t,
							arguments.map(argument -> argument.t), caller.specialization, context.profile, expression.pos,
							(position, node) -> unsupportedAt(position, caller.sourcePath, node));
						final reason = new CGenericSpecializationReason(CBodyLowering.functionInputId(caller),
							HaxeSourceSpan.fromPosition(expression.pos, caller.sourcePath), expression.pos);
						final specialization = requireSpecialization(target, resolved.arguments, reason);
						add(specializedInput(target, specialization), byId, pending);
					}
				}
			case _:
		}
		switch expression.expr {
			case TCall(callee, arguments) if (isCompilerIntrinsicCall(callee)):
				// Haxe rewrites `trace(value)` to `haxe.Log.trace(value, info)` and
				// synthesizes the second argument from source-position metadata. Custom
				// trace parameters also live inside that object. It is not an ordinary
				// user Array expression and must not discover functions or managed
				// representations before the trace lowerer validates the bounded trace
				// contract. The first argument is ordinary evaluated Haxe, so keep
				// walking it for reachable calls and function values.
				if (arguments.length > 0)
					collectExpression(arguments[0], caller, currentConstructor, available, availableConstructors, byId, pending, constructorsById,
						pendingConstructors, constructorDependencies, exactDynamicClasses);
			case TCall(callee, arguments):
				// A direct static callee is owned by the TCall case above. Visiting its
				// field node again would misclassify every ordinary direct call as a
				// first-class function value and could make intrinsic implementation
				// helpers reachable. Arguments remain ordinary value contexts, so a
				// function passed as an argument is still discovered.
				if (directStaticFunctionId(callee) == null)
					collectExpression(callee, caller, currentConstructor, available, availableConstructors, byId, pending, constructorsById,
						pendingConstructors, constructorDependencies, exactDynamicClasses);
				for (argument in arguments)
					collectExpression(argument, caller, currentConstructor, available, availableConstructors, byId, pending, constructorsById,
						pendingConstructors, constructorDependencies, exactDynamicClasses);
			case TField(receiver, _):
				// Reading a member does not turn the receiver into another type.
				collectExpression(receiver, caller, currentConstructor, available, availableConstructors, byId, pending, constructorsById,
					pendingConstructors, constructorDependencies, exactDynamicClasses, true);
			case _:
				TypedExprTools.iter(expression,
					child -> collectExpression(child, caller, currentConstructor, available, availableConstructors, byId, pending, constructorsById,
						pendingConstructors, constructorDependencies, exactDynamicClasses));
		}
	}

	/** Remember one exact class for a Dynamic local, or invalidate an ambiguous flow. */
	static function setExactDynamicClass(classes:Map<Int, Ref<ClassType>>, compilerId:Int, value:Null<Ref<ClassType>>):Void {
		if (value == null)
			classes.remove(compilerId);
		else
			classes.set(compilerId, value);
	}

	/** Recover only source-proven class identity; no name or hierarchy search widens it. */
	static function exactDynamicClass(expression:TypedExpr, classes:Map<Int, Ref<ClassType>>):Null<Ref<ClassType>> {
		return switch expression.expr {
			case TNew(reference, _, _): reference;
			case TLocal(variable) if (isDynamicType(expression.t)): classes.get(variable.id);
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): exactDynamicClass(inner, classes);
			case _: null;
		};
	}

	/** Recognize Dynamic through aliases without turning other broad types into it. */
	static function isDynamicType(type:Type, depth:Int = 0):Bool {
		if (depth > 32)
			return false;
		return switch type {
			case TDynamic(_): true;
			case TMono(reference): final resolved = reference.get(); resolved != null && isDynamicType(resolved, depth + 1);
			case TLazy(resolve): isDynamicType(resolve(), depth + 1);
			case TType(reference, parameters):
				final definition = reference.get();
				isDynamicType(TypeTools.applyTypeParameters(definition.type, definition.params, parameters), depth + 1);
			case _: false;
		};
	}

	/** Remove syntax wrappers while preserving the typed expression's exact origin. */
	static function unwrapExpression(expression:TypedExpr):TypedExpr {
		return switch expression.expr {
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): unwrapExpression(inner);
			case _: expression;
		};
	}

	static function isFunctionType(type:Type):Bool {
		return switch TypeTools.follow(type) {
			case TFun(_, _): true;
			case _: false;
		};
	}

	/**
	 * True only when the shared receiver classifier assigns ordinary dispatch.
	 *
	 * Compiler-owned standard-library families remain visible to body lowering,
	 * but their upstream implementation methods never enter the reachable virtual
	 * method graph.
	 */
	static function isOrdinaryInstanceCall(callee:TypedExpr):Bool {
		final access = CBodyDispatchCatalog.instanceAccess(callee);
		return access != null && CBodyIntrinsicReceiver.classify(access) == CBIROrdinaryClass;
	}

	/**
	 * Keep the standard Bytes implementation out of the reachable function graph.
	 *
	 * The ordinary Haxe call remains visible to body lowering, which validates the
	 * admitted method and turns it into a typed Bytes runtime operation. Emitting
	 * the standard library method as well would duplicate the representation and
	 * expose its target-neutral `BytesData` implementation details.
	 */
	static function isBytesIntrinsicCall(callee:TypedExpr):Bool
		return switch callee.expr {
			case TField(_, FStatic(classReference, _)): CBodyBytesRecognition.isCoreBytes(classReference);
			case TField(_, FInstance(classReference, _, _)): CBodyBytesRecognition.isCoreBytes(classReference);
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): isBytesIntrinsicCall(inner);
			case _: false;
		};

	/** Keep the compiler-owned Date surface out of ordinary function reachability. */
	static function isDateIntrinsicCall(callee:TypedExpr):Bool
		return switch callee.expr {
			case TField(_, FStatic(classReference, fieldReference)) if (CBodyDateRecognition.isCoreDate(classReference)):
				switch fieldReference.toString() {
					case "fromTime" | "fromString": true;
					case _: false;
				}
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): isDateIntrinsicCall(inner);
			case _: false;
		};

	/** Keep the private Date host-service declarations out of extern reachability. */
	static function isDateHostIntrinsicCall(callee:TypedExpr):Bool
		return switch callee.expr {
			case TField(_, FStatic(classReference, fieldReference)) if (CBodyDateRecognition.isDateHost(classReference)):
				switch fieldReference.toString() {
					case "localToMilliseconds" | "timezoneOffsetAt" | "wallMilliseconds": true;
					case _: false;
				}
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): isDateHostIntrinsicCall(inner);
			case _: false;
		};

	/** Keep the exact monotonic Timer.stamp service out of extern reachability. */
	static function isTimerStampIntrinsicCall(callee:TypedExpr):Bool
		return switch callee.expr {
			case TField(_, FStatic(classReference, fieldReference)): CBodyDateRecognition.isCoreTimer(classReference) && fieldReference.toString() == "stamp";
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): isTimerStampIntrinsicCall(inner);
			case _: false;
		};

	/**
	 * Keep typed imported-struct initializers out of generic reachability.
	 *
	 * `c.StructInit.make` and `zero` are compiler intrinsics: body lowering
	 * validates their imported result layout and emits structural HxcIR. Their
	 * extern abstract implementation is not an ordinary generic Haxe function.
	 * The caller still walks every argument below the call, so nested user calls
	 * remain reachable without specializing the intrinsic implementation.
	 */
	static function isStructInitIntrinsicCall(callee:TypedExpr):Bool
		return switch callee.expr {
			case TField(_, FStatic(classReference, fieldReference)): final method = fieldReference.toString(); (method == "make" || method == "zero") && (classReference.toString() == "c._StructInit.StructInit_Impl_"
					|| CAbstractOwner.isImplementationOf(classReference, "c.StructInit"));
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): isStructInitIntrinsicCall(inner);
			case _: false;
		};

	function requireDispatchCatalog():CBodyDispatchCatalog {
		final value = dispatchCatalog;
		if (value == null)
			throw new CBodyEmissionError("reachable graph lost its request-local dispatch catalog");
		return value;
	}

	function drainPending(available:Map<String, CBodyFunctionInput>, availableConstructors:Map<String, CBodyConstructorInput>,
			byId:Map<String, CBodyFunctionInput>, pending:Array<CBodyFunctionInput>, constructorsById:Map<String, CBodyConstructorInput>,
			pendingConstructors:Array<CBodyConstructorInput>, constructorDependencies:Map<String, Array<CConstructorDependency>>, functionStart:Int,
			constructorStart:Int):Void {
		var functionIndex = functionStart;
		var constructorIndex = constructorStart;
		while (functionIndex < pending.length || constructorIndex < pendingConstructors.length) {
			if (functionIndex < pending.length) {
				final caller = pending[functionIndex++];
				CPhaseTiming.recordBodyWalk();
				collectExpression(caller.expression, caller, null, available, availableConstructors, byId, pending, constructorsById, pendingConstructors,
					constructorDependencies);
			}
			if (constructorIndex < pendingConstructors.length) {
				final constructor = pendingConstructors[constructorIndex++];
				CPhaseTiming.recordBodyWalk();
				collectExpression(constructor.expression, constructorCaller(constructor), constructor, available, availableConstructors, byId, pending,
					constructorsById, pendingConstructors, constructorDependencies);
			}
		}
	}

	function constructorForGraph(reference:Ref<ClassType>, parameters:Array<Type>, caller:CBodyFunctionInput, position:haxe.macro.Expr.Position,
			available:Map<String, CBodyConstructorInput>):Null<CBodyConstructorInput> {
		final definition = reference.get();
		if (definition.isExtern || definition.meta.has(":c.layout") || definition.isInterface)
			return null;
		final base = available.get(CBodyConstructor.id(CBodyConstructor.classPath(reference)));
		if (base == null || definition.params.length == 0)
			return base;
		if (definition.params.length != parameters.length)
			unsupportedAt(position, caller.sourcePath,
				"TNew(constructor-owner-argument-count:"
				+ parameters.length
				+ "-for-"
				+ definition.params.length
				+ ":"
				+ base.id
				+ ")");
		final canonicalizer = new CGenericTypeCanonicalizer(context.profile);
		final arguments = parameters.map(parameter ->
			canonicalizer.normalize(caller.specialization == null ? parameter : caller.specialization.apply(parameter), position,
			(failurePosition, node) -> unsupportedAt(failurePosition, caller.sourcePath, node), "TNew(constructor-specialization:"
			+ base.id
			+ ")"));
		final reason = new CGenericSpecializationReason(CBodyLowering.functionInputId(caller), HaxeSourceSpan.fromPosition(position, caller.sourcePath),
			position);
		final specialization = requireSpecializationParts(base.id, "new", definition.params, [], arguments, reason, "constructor.specialization");
		return {
			id: specialization.instanceId,
			modulePath: base.modulePath,
			declarationPath: base.declarationPath,
			sourcePath: base.sourcePath,
			sourceOrder: base.sourceOrder,
			fieldType: base.fieldType,
			expression: base.expression,
			classReference: base.classReference,
			classParameters: specialization.ownerArguments.map(argument -> argument.type),
			specialization: specialization,
			baseConstructorId: base.baseConstructorId,
			elided: false,
			canFail: false
		};
	}

	static function addConstructor(input:CBodyConstructorInput, byId:Map<String, CBodyConstructorInput>, pending:Array<CBodyConstructorInput>):Void {
		if (!byId.exists(input.id)) {
			byId.set(input.id, input);
			pending.push(input);
		}
	}

	static function addConstructorDependency(ownerId:String, targetId:String, position:haxe.macro.Expr.Position,
			dependencies:Map<String, Array<CConstructorDependency>>):Void {
		var values = dependencies.get(ownerId);
		if (values == null) {
			values = [];
			dependencies.set(ownerId, values);
		}
		for (value in values) {
			if (value.targetId == targetId)
				return;
		}
		values.push({targetId: targetId, position: position});
		values.sort((left, right) -> compareUtf8(left.targetId, right.targetId));
	}

	static function constructorCaller(input:CBodyConstructorInput):CBodyFunctionInput
		return {
			modulePath: input.modulePath,
			declarationPath: input.declarationPath,
			sourcePath: input.sourcePath,
			fieldName: "new",
			sourceOrder: input.sourceOrder,
			fieldType: input.fieldType,
			expression: input.expression,
			declarationPosition: input.declarationPosition,
			sourcePositionOverrides: input.sourcePositionOverrides,
			typeParameters: [],
			ownerTypeParameters: input.classReference.get().params,
			specialization: input.specialization,
			instanceOwner: input.classReference
		};

	static function isSuperCall(callee:TypedExpr):Bool {
		return switch callee.expr {
			case TConst(TSuper): true;
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): isSuperCall(inner);
			case _: false;
		};
	}

	function requireSpecialization(base:CBodyFunctionInput, arguments:Array<CGenericTypeArgument>,
			reason:CGenericSpecializationReason):CGenericFunctionSpecialization {
		final baseId = CBodyLowering.functionInputId(base);
		return requireSpecializationParts(baseId, base.fieldName, ownerTypeParameters(base), methodTypeParameters(base), arguments, reason);
	}

	function requireSpecializationParts(baseId:String, fieldName:String, ownerParameters:Array<TypeParameter>, methodParameters:Array<TypeParameter>,
			arguments:Array<CGenericTypeArgument>, reason:CGenericSpecializationReason,
			instancePrefix:String = "function.specialization"):CGenericFunctionSpecialization {
		final key = CGenericTypeCanonicalizer.functionKey(baseId, arguments);
		final existing = specializationsByKey.get(key);
		if (existing != null) {
			existing.addReason(reason);
			return existing;
		}
		if ([for (_ in specializationsByKey.keys()) 1].length >= MAX_FUNCTION_SPECIALIZATIONS) {
			throw new CBodyLoweringError(HxcIRDiagnostic.unsupportedTypedAstNode(Std.string(context.profile),
				'TCall(generic-specialization-budget:$MAX_FUNCTION_SPECIALIZATIONS:expanding-or-excessive:$baseId)', "generic specialization discovery",
				reason.source),
				reason.position);
		}
		final specialization = new CGenericFunctionSpecialization(baseId, fieldName, ownerParameters, arguments.slice(0, ownerParameters.length),
			methodParameters, arguments.slice(ownerParameters.length), reason, instancePrefix);
		final priorKey = specializationKeysByDigest.get(specialization.digest);
		if (priorKey != null && priorKey != specialization.key) {
			throw new CBodyEmissionError("generic specialization digest collision `" + specialization.digest + "` between `" + priorKey + "` and `"
				+ specialization.key + "`");
		}
		specializationKeysByDigest.set(specialization.digest, specialization.key);
		specializationsByKey.set(specialization.key, specialization);
		return specialization;
	}

	static function specializedInput(base:CBodyFunctionInput, specialization:CGenericFunctionSpecialization):CBodyFunctionInput
		return {
			modulePath: base.modulePath,
			declarationPath: base.declarationPath,
			readableDeclarationPath: base.readableDeclarationPath,
			sourcePath: base.sourcePath,
			fieldName: base.fieldName,
			sourceOrder: base.sourceOrder,
			fieldType: base.fieldType,
			expression: base.expression,
			declarationPosition: base.declarationPosition,
			sourcePositionOverrides: base.sourcePositionOverrides,
			functionSourcePlan: base.functionSourcePlan,
			typeParameters: methodTypeParameters(base),
			ownerTypeParameters: ownerTypeParameters(base),
			specialization: specialization,
			instanceOwner: base.instanceOwner
		};

	static function methodTypeParameters(input:CBodyFunctionInput):Array<TypeParameter>
		return input.typeParameters == null ? [] : input.typeParameters;

	static function ownerTypeParameters(input:CBodyFunctionInput):Array<TypeParameter>
		return input.ownerTypeParameters == null ? [] : input.ownerTypeParameters;

	static function typeParameters(input:CBodyFunctionInput):Array<TypeParameter>
		return ownerTypeParameters(input).concat(methodTypeParameters(input));

	/**
		Whether `callee` is a call the compiler lowers itself instead of calling a
		Haxe body: today only `haxe.Log.trace`. The pinned standard library
		declares `trace` as a `dynamic` method, but haxe.c lowers the call
		directly, so no Haxe body runs. A program that assigns a replacement to
		`haxe.Log.trace` does not compile today (the standard trace support it
		pulls in uses `PosInfos.customParams`, an unsupported `Array<Dynamic>`).
		If replacing `trace` becomes supported, this rule must treat the call as
		a call through a function value. The call graph and the cross-function
		exception check (`CBodyEscapingThrowAnalysis`) share this one rule.
	**/
	public static function isCompilerIntrinsicCall(callee:TypedExpr):Bool {
		return switch callee.expr {
			case TField(_, FStatic(classReference, fieldReference)): classReference.toString() == "haxe.Log" && fieldReference.toString() == "trace";
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): isCompilerIntrinsicCall(inner);
			case _: false;
		};
	}

	/** Keep `c.Atomic` operations in semantic lowering instead of the call graph. */
	static function isAtomicIntrinsicCall(callee:TypedExpr):Bool {
		return switch callee.expr {
			case TField(_, FStatic(classReference, _)): CAbstractOwner.isImplementationOf(classReference, "c.Atomic");
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _):
				isAtomicIntrinsicCall(inner);
			case _:
				false;
		};
	}

	static function directStaticFunctionId(callee:TypedExpr):Null<String> {
		return switch callee.expr {
			case TField(_, FStatic(classReference, fieldReference)): CBodyLowering.functionId(classReference.toString(), fieldReference.toString());
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): directStaticFunctionId(inner);
			case _: null;
		};
	}

	static function staticFunctionInputs(program:TypedProgramInput):Map<String, CBodyFunctionInput> {
		final result:Map<String, CBodyFunctionInput> = [];
		for (declaration in program.declarations) {
			final declarationTypeParameters = switch declaration.raw {
				case TClassDecl(reference):
					switch reference.get().kind {
						case KAbstractImpl(abstractReference): abstractReference.get().params;
						case _: reference.get().params;
					}
				case _: [];
			};
			for (field in declaration.fields) {
				if (declaration.isExtern || field.role != "static" || field.isExtern || field.expression == null || field.rawClassField == null) {
					continue;
				}
				switch field.rawClassField.kind {
					case FMethod(_):
						final input:CBodyFunctionInput = {
							modulePath: declaration.ownerModulePath,
							declarationPath: declaration.path,
							readableDeclarationPath: readableDeclarationPath(declaration),
							sourcePath: declaration.sourcePath,
							fieldName: field.name,
							sourceOrder: field.sourceOrder,
							fieldType: field.rawClassField.type,
							expression: field.expression,
							declarationPosition: field.rawClassField.pos,
							sourcePositionOverrides: field.sourcePositionOverrides,
							functionSourcePlan: field.functionSourcePlan,
							typeParameters: field.rawClassField.params,
							ownerTypeParameters: declarationTypeParameters.filter(parameter -> !hasNamedParameter(field.rawClassField.params, parameter.name)),
							specialization: null
						};
						result.set(CBodyLowering.functionId(input.declarationPath, input.fieldName), input);
					case FVar(_, _):
				}
			}
		}
		return result;
	}

	static function constructorInputs(program:TypedProgramInput):Map<String, CBodyConstructorInput> {
		final result:Map<String, CBodyConstructorInput> = [];
		for (declaration in program.declarations) {
			final classReference = switch declaration.raw {
				case TClassDecl(reference): reference;
				case _: continue;
			};
			for (field in declaration.fields) {
				if (field.role != "constructor" || field.expression == null || field.rawClassField == null)
					continue;
				final id = CBodyConstructor.id(declaration.path);
				if (result.exists(id))
					throw new CBodyEmissionError('constructor discovery received duplicate typed input `$id`');
				final definition = classReference.get();
				final baseConstructorId = if (definition.superClass == null) {
					null;
				} else {
					final base = definition.superClass.t.get();
					base.constructor == null ? null : CBodyConstructor.id(base.pack.concat([base.name]).join("."));
				};
				result.set(id, {
					id: id,
					modulePath: declaration.ownerModulePath,
					declarationPath: declaration.path,
					sourcePath: declaration.sourcePath,
					sourceOrder: field.sourceOrder,
					fieldType: field.rawClassField.type,
					expression: field.expression,
					declarationPosition: field.rawClassField.pos,
					sourcePositionOverrides: field.sourcePositionOverrides,
					classReference: classReference,
					classParameters: [],
					specialization: null,
					baseConstructorId: baseConstructorId,
					elided: false,
					canFail: false
				});
			}
		}
		return result;
	}

	function finalizeConstructors(selected:Map<String, CBodyConstructorInput>,
			dependencies:Map<String, Array<CConstructorDependency>>):Array<CBodyConstructorInput> {
		final state:Map<String, Int> = [];
		final ids = [for (id in selected.keys()) id];
		ids.sort(compareUtf8);
		for (id in ids)
			validateConstructorAcyclic(id, selected, dependencies, state, []);

		final trivial:Map<String, Bool> = [];
		final failing:Map<String, Bool> = [];
		final result:Array<CBodyConstructorInput> = [];
		for (id in ids) {
			final input = selected.get(id);
			if (input == null)
				throw new CBodyEmissionError('constructor analysis lost selected input `$id`');
			result.push({
				id: input.id,
				modulePath: input.modulePath,
				declarationPath: input.declarationPath,
				sourcePath: input.sourcePath,
				sourceOrder: input.sourceOrder,
				fieldType: input.fieldType,
				expression: input.expression,
				classReference: input.classReference,
				classParameters: input.classParameters,
				specialization: input.specialization,
				baseConstructorId: baseConstructorOf(input),
				elided: constructorIsTrivial(id, selected, trivial),
				canFail: constructorCanFail(id, selected, dependencies, failing)
			});
		}
		return result;
	}

	function validateConstructorAcyclic(id:String, selected:Map<String, CBodyConstructorInput>, dependencies:Map<String, Array<CConstructorDependency>>,
			state:Map<String, Int>, stack:Array<String>):Void {
		final existing = state.get(id);
		if (existing == 2)
			return;
		state.set(id, 1);
		final nextStack = stack.concat([id]);
		final edges = dependencies.get(id);
		if (edges != null) {
			for (edge in edges) {
				if (!selected.exists(edge.targetId))
					continue;
				if (state.get(edge.targetId) == 1) {
					final cycleStart = nextStack.indexOf(edge.targetId);
					final cycle = (cycleStart == -1 ? nextStack : nextStack.slice(cycleStart)).concat([edge.targetId]);
					final owner = selected.get(id);
					if (owner == null)
						throw new CBodyEmissionError('constructor cycle analysis lost `$id`');
					unsupportedAt(edge.position, owner.sourcePath, "TNew(constructor-cycle:" + cycle.map(constructorPath).join(" -> ") + ")");
				}
				validateConstructorAcyclic(edge.targetId, selected, dependencies, state, nextStack);
			}
		}
		state.set(id, 2);
	}

	/**
		Name the constructor that `super(...)` runs in this constructor.

		For `class B extends G<Int>` this is the copy of the `G` constructor for
		`Int`. The declaration alone names only the generic `G`.
	**/
	function baseConstructorOf(input:CBodyConstructorInput):Null<String> {
		final selected = selectedBaseConstructors.get(input.id);
		return selected == null ? input.baseConstructorId : selected;
	}

	function constructorIsTrivial(id:String, selected:Map<String, CBodyConstructorInput>, memo:Map<String, Bool>):Bool {
		if (memo.exists(id))
			return memo.get(id) == true;
		final input = selected.get(id);
		if (input == null)
			return false;
		// Reserve before following a base edge; cycle validation has already run.
		memo.set(id, false);
		final value = trivialConstructorExpression(input.expression, input, selected, memo);
		memo.set(id, value);
		return value;
	}

	function trivialConstructorExpression(expression:TypedExpr, owner:CBodyConstructorInput, selected:Map<String, CBodyConstructorInput>,
			memo:Map<String, Bool>):Bool {
		return switch expression.expr {
			case TFunction(value): trivialConstructorExpression(value.expr, owner, selected, memo);
			case TBlock(expressions): expressions.length == 0 || expressions.length == 1 && trivialConstructorExpression(expressions[0], owner, selected, memo);
			case TCall(callee, arguments) if (isSuperCall(callee) && arguments.length == 0): final baseId = baseConstructorOf(owner); baseId != null && constructorIsTrivial(baseId,
					selected, memo);
			case TReturn(null): true;
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): trivialConstructorExpression(inner, owner, selected, memo);
			case _: false;
		};
	}

	function constructorCanFail(id:String, selected:Map<String, CBodyConstructorInput>, dependencies:Map<String, Array<CConstructorDependency>>,
			memo:Map<String, Bool>):Bool {
		if (memo.exists(id))
			return memo.get(id) == true;
		final input = selected.get(id);
		if (input == null)
			return false;
		memo.set(id, false);
		CPhaseTiming.recordBodyWalk();
		var value = expressionContainsThrow(input.expression);
		final edges = dependencies.get(id);
		if (!value && edges != null) {
			for (edge in edges) {
				if (constructorCanFail(edge.targetId, selected, dependencies, memo)) {
					value = true;
					break;
				}
			}
		}
		memo.set(id, value);
		return value;
	}

	static function expressionContainsThrow(expression:TypedExpr):Bool {
		CPhaseTiming.recordNodeVisit();
		switch expression.expr {
			case TThrow(_):
				return true;
			case _:
		}
		var found = false;
		TypedExprTools.iter(expression, child -> {
			if (!found && expressionContainsThrow(child))
				found = true;
		});
		return found;
	}

	static function constructorPath(id:String):String
		return StringTools.startsWith(id, "constructor.") ? id.substr("constructor.".length) : id;

	static function staticGlobalInputs(program:TypedProgramInput):Array<CBodyGlobalInput> {
		final result:Array<CBodyGlobalInput> = [];
		for (declaration in program.declarations) {
			for (field in declaration.fields) {
				if (declaration.isExtern || field.role != "static" || field.isExtern || field.rawClassField == null) {
					continue;
				}
				switch field.rawClassField.kind {
					case FVar(AccInline, _):
					case FVar(_, write):
						result.push({
							modulePath: declaration.ownerModulePath,
							declarationPath: declaration.path,
							readableDeclarationPath: readableDeclarationPath(declaration),
							sourcePath: declaration.sourcePath,
							fieldName: field.name,
							sourceOrder: field.sourceOrder,
							fieldType: field.rawClassField.type,
							mutable: write != AccNever,
							position: field.rawClassField.pos,
							expression: field.expression
						});
					case FMethod(_):
				}
			}
		}
		result.sort((left, right) -> {
			final identity = compareUtf8("" + left.declarationPath + "\u0000" + left.fieldName, "" + right.declarationPath + "\u0000" + right.fieldName);
			return identity != 0 ? identity : left.sourceOrder - right.sourceOrder;
		});
		return result;
	}

	/**
		Haxe stores module-level fields in a hidden static class. Keep that hidden
		path as semantic identity, but spell generated C with the module the user
		actually wrote so implementation details such as `Module_Fields_` do not leak.
	**/
	static function readableDeclarationPath(declaration:TypedAstDeclaration):Null<String>
		return declaration.classKind == "module-fields" ? declaration.ownerModulePath : null;

	/** A static method parameter with the same name shadows the abstract owner. */
	static function hasNamedParameter(parameters:Array<TypeParameter>, name:String):Bool {
		for (parameter in parameters)
			if (parameter.name == name)
				return true;
		return false;
	}

	static function add(input:CBodyFunctionInput, byId:Map<String, CBodyFunctionInput>, pending:Array<CBodyFunctionInput>):Void {
		final id = CBodyLowering.functionInputId(input);
		if (!byId.exists(id)) {
			byId.set(id, input);
			pending.push(input);
		}
	}

	static function compareInputs(left:CBodyFunctionInput, right:CBodyFunctionInput):Int {
		final identity = compareUtf8(CBodyLowering.functionInputId(left), CBodyLowering.functionInputId(right));
		return identity != 0 ? identity : left.sourceOrder - right.sourceOrder;
	}

	function unsupportedAt<T>(position:haxe.macro.Expr.Position, sourcePath:String, node:String):T {
		final source = HaxeSourceSpan.fromPosition(position, sourcePath);
		throw new CBodyLoweringError(HxcIRDiagnostic.unsupportedTypedAstNode(Std.string(context.profile), node,
			"reachable function and constructor graph discovery", source), position);
	}

	static function compareUtf8(left:String, right:String):Int {
		return reflaxe.c.CUtf8Order.compare(left, right);
	}
}
#else
class CStaticFunctionGraphCollector {
	public function new() {}
}
#end
