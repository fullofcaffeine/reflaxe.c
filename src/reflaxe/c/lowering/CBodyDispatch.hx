package reflaxe.c.lowering;

#if (macro || reflaxe_runtime)
import haxe.crypto.Sha256;
import haxe.io.Bytes;
import haxe.macro.Expr.Position;
import haxe.macro.Type;
import haxe.macro.TypeTools;
import haxe.macro.TypedExprTools;
import reflaxe.c.CPhaseTiming;
import reflaxe.c.CProfile;
import reflaxe.c.CompilationContext;
import reflaxe.c.ast.CAST.CIdentifier;
import reflaxe.c.frontend.TypedProgramInput;
import reflaxe.c.ir.HxcIR;
import reflaxe.c.ir.HxcIRDiagnostic;
import reflaxe.c.ir.HxcSourceSpan;
import reflaxe.c.lowering.CBodyAggregate.CBodyAggregateRegistry;
import reflaxe.c.lowering.CBodyAggregate.CBodyValueType;
import reflaxe.c.lowering.CBodyClass.CPreparedBodyClass;
import reflaxe.c.lowering.CBodyInterface.CPreparedBodyInterface;
import reflaxe.c.lowering.CBodyLowering.CBodyFunctionInput;
import reflaxe.c.lowering.CGenericSpecialization.CGenericFunctionSpecialization;
import reflaxe.c.lowering.CGenericSpecialization.CGenericSpecializationReason;
import reflaxe.c.lowering.CGenericSpecialization.CGenericTypeArgument;
import reflaxe.c.lowering.CGenericSpecialization.CGenericTypeCanonicalizer;
import reflaxe.c.lowering.CGenericSpecialization.CGenericCallResolver;
import reflaxe.c.lowering.CGenericSpecializationContract;
import reflaxe.c.naming.CSymbolRegistry;
import reflaxe.c.naming.CSymbolRequest;

/** Module anchor for reachable program-local virtual dispatch. */
class CBodyDispatch {
	private function new() {}
}

/** One typed instance-method access before call arguments are lowered. */
typedef CBodyInstanceCallAccess = {
	final receiver:TypedExpr;
	final owner:Ref<ClassType>;
	final ownerArguments:Array<Type>;
	final field:Ref<ClassField>;
	final calleeType:Type;
}

/** Joins direct instance-call discovery with the shared specialization owner. */
typedef CBodyInstanceMethodSpecializer = (CBodyFunctionInput, Array<CGenericTypeArgument>, CGenericSpecializationReason) -> CBodyFunctionInput;

enum CBodyDispatchCallKind {
	CBDDirect(targetFunctionId:String, reason:String);
	CBDVirtual(slotId:String, reason:String);
	CBDInterface(slotId:String, reason:String);
}

/** Source-rooted explanation for one reachable instance call. */
class CBodyDispatchCallInput {
	public final callerFunctionId:String;
	public final methodFunctionId:String;
	public final receiverStaticClass:String;
	public final kind:CBodyDispatchCallKind;
	public final source:HxcSourceSpan;

	/** Method in the class that declares it. A direct call's target can be an override instead. */
	public final declaredMethodId:String;

	/** Exact method, receiver class and type arguments; see `CBodyDispatchCatalog.callIdentity`. */
	public final identity:String;

	public function new(callerFunctionId:String, methodFunctionId:String, receiverStaticClass:String, kind:CBodyDispatchCallKind, source:HxcSourceSpan,
			declaredMethodId:String, identity:String) {
		this.callerFunctionId = callerFunctionId;
		this.methodFunctionId = methodFunctionId;
		this.receiverStaticClass = receiverStaticClass;
		this.kind = kind;
		this.source = source;
		this.identity = identity;
		this.declaredMethodId = declaredMethodId;
	}
}

/**
	One class with the exact type arguments that some `new` expression gives it.

	`new G<Int>()` and `new G<String>()` are two entries, because their methods
	can need different C code. `reason` keeps the first `new` for each entry; a
	specialized method that only a method table reaches uses it as its origin.
**/
private typedef CBodyConstructedClassInput = {
	final key:String;
	final reference:Ref<ClassType>;
	final arguments:Array<CGenericTypeArgument>;
	final reason:CGenericSpecializationReason;
}

/**
	One call through a generic hierarchy, open until its possible bodies are known.

	`nextCandidate` counts the created classes that the catalog already compared
	with this call, so each pair is compared once. A call starts as direct. It gets
	a `slot` as soon as one possible receiver overrides the method.
**/
private typedef CBodyClosedGenericCallAdmission = {
	final callerFunctionId:String;
	final receiverPath:String;
	final methodId:String;

	/** Name that lowering uses to find the final plan; see `callIdentity`. */
	final identity:String;

	/** Exact type arguments of the class that declares the method. */
	final ownerArguments:Array<CGenericTypeArgument>;

	/** Class arguments and then method arguments, for the exact C function. */
	final targetArguments:Array<CGenericTypeArgument>;

	final reason:CGenericSpecializationReason;
	final field:Ref<ClassField>;
	final receiverKey:String;
	final declaration:Ref<ClassType>;

	/** Class that the call names; objects of unrelated classes cannot be its receiver. */
	final receiver:Ref<ClassType>;

	final position:Position;
	final sourcePath:String;
	var nextCandidate:Int;
	var found:Bool;
	var target:Null<CBodyFunctionInput>;
	var slot:Null<CBodyVirtualSlotInput>;
}

/** One class with exact type arguments; `key` names both. */
private typedef CBodyClassInstanceInput = {
	final key:String;
	final reference:Ref<ClassType>;
	final arguments:Array<Type>;
}

/**
	One source-level virtual slot before target representation validation.

	A generic class has a slot and a layout for each set of type arguments, because
	`G<Int>` and `G<String>` can need different C signatures. The argument lists are
	empty for ordinary classes and interfaces.
**/
class CBodyVirtualSlotInput {
	public final id:String;
	public final layoutId:String;
	public final rootClass:Ref<ClassType>;
	public final rootArguments:Array<Type>;
	public final owner:Ref<ClassType>;
	public final ownerArguments:Array<Type>;

	/** Path and exact arguments of the owner; a class uses this slot only when it extends that instance. */
	public final ownerKey:String;

	public final field:ClassField;
	public final sourcePath:String;
	public final implementationIds:Map<String, Bool> = [];

	public function new(id:String, layoutId:String, rootClass:Ref<ClassType>, rootArguments:Array<Type>, owner:Ref<ClassType>, ownerArguments:Array<Type>,
			ownerKey:String, field:ClassField, sourcePath:String) {
		this.id = id;
		this.layoutId = layoutId;
		this.rootClass = rootClass;
		this.rootArguments = rootArguments.copy();
		this.owner = owner;
		this.ownerArguments = ownerArguments.copy();
		this.ownerKey = ownerKey;
		this.field = field;
		this.sourcePath = sourcePath;
	}
}

typedef CBodyVirtualTableEntryInput = {
	final slotId:String;
	final implementation:Null<CBodyFunctionInput>;
	final required:Bool;

	/** Class slot that selects the body from the object itself; see `selectObjectSlots`. */
	final objectSlotId:Null<String>;
}

/** One selected dynamic class table before C names are finalized. */
class CBodyVirtualTableInput {
	public final id:String;
	public final layoutId:String;
	public final classReference:Ref<ClassType>;

	/** Exact type arguments of the constructed class; empty for an ordinary class. */
	public final classArguments:Array<Type>;

	public final rootClass:Ref<ClassType>;
	public final sourcePath:String;
	public final entries:Array<CBodyVirtualTableEntryInput>;

	public function new(id:String, layoutId:String, classReference:Ref<ClassType>, classArguments:Array<Type>, rootClass:Ref<ClassType>, sourcePath:String,
			entries:Array<CBodyVirtualTableEntryInput>) {
		this.id = id;
		this.layoutId = layoutId;
		this.classReference = classReference;
		this.classArguments = classArguments.copy();
		this.rootClass = rootClass;
		this.sourcePath = sourcePath;
		this.entries = entries.copy();
	}
}

/** Immutable reachable dispatch input consumed by typed body lowering. */
class CBodyDispatchGraph {
	public final slots:Array<CBodyVirtualSlotInput>;
	public final tables:Array<CBodyVirtualTableInput>;
	public final calls:Array<CBodyDispatchCallInput>;

	final slotsByMethodId:Map<String, CBodyVirtualSlotInput>;

	/**
		The first planned call for each exact call site, keyed by `callSiteKey`.

		Lowering asks for one call site's plan about 2,800 times in a cold
		Caxecraft build. Scanning every planned call for each question cost
		about 1.4 s of Eval time (haxe_c-wlap.4), so the graph indexes the
		calls once here. `calls` is never changed after construction, so the
		index cannot go stale.

		A position alone does not name one call: Haxe gives every call of an inlined
		body the position of the outer call. The key therefore also holds the exact
		callee. Two calls with the same key must have the same plan.
	**/
	final callsBySite:Map<String, CBodyDispatchCallInput> = [];

	/** Caller, position and method of every planned call, without type arguments. */
	final plannedMethodSites:Map<String, Bool> = [];

	public function new(slots:Array<CBodyVirtualSlotInput>, tables:Array<CBodyVirtualTableInput>, calls:Array<CBodyDispatchCallInput>,
			slotsByMethodId:Map<String, CBodyVirtualSlotInput>) {
		this.slots = slots.copy();
		this.tables = tables.copy();
		this.calls = calls.copy();
		this.slotsByMethodId = slotsByMethodId;
		for (call in this.calls) {
			plannedMethodSites.set(callSiteKey(call.callerFunctionId, call.source, call.declaredMethodId), true);
			final key = callSiteKey(call.callerFunctionId, call.source, call.identity);
			final first = callsBySite.get(key);
			if (first == null)
				callsBySite.set(key, call);
			else if (!std.Type.enumEq(first.kind, call.kind))
				throw new CBodyEmissionError("calls of `" + call.methodFunctionId + "` at one position have different plans");
		}
	}

	public function slotForMethodId(methodId:String):Null<CBodyVirtualSlotInput>
		return slotsByMethodId.get(methodId);

	/**
		Recover the authoritative call decision for one exact typed call site.

		The graph calls `identity` only when it planned a call to this method at this
		position. Other calls, such as `Array.push`, have no plan, and the exact name
		of their callee can hold a type that a class type argument does not admit.
	**/
	public function callFor(callerFunctionId:String, source:HxcSourceSpan, access:CBodyInstanceCallAccess, identity:() -> String):Null<CBodyDispatchCallInput> {
		final methodId = CBodyDispatchCatalog.declaredMethodId(access);
		return plannedMethodSites.exists(callSiteKey(callerFunctionId, source,
			methodId)) ? callsBySite.get(callSiteKey(callerFunctionId, source, identity())) : null;
	}

	/**
		An exact text key for one caller, source span and callee. Each string part is
		prefixed with its length, so no two different (caller, file, position, callee)
		combinations can produce the same key, whatever characters they hold.
	**/
	static function callSiteKey(callerFunctionId:String, source:HxcSourceSpan, identity:String):String
		return callerFunctionId.length + ":" + callerFunctionId + source.file.length + ":" + source.file + source.startLine + ":" + source.startColumn + ":"
			+ source.endLine + ":" + source.endColumn + ":" + identity;

	public static function empty():CBodyDispatchGraph
		return new CBodyDispatchGraph([], [], [], []);
}

/**
	Reachable method/table discovery. It deliberately does no C representation
	work; the lowering-side preparer validates every selected override afterward.
**/
class CBodyDispatchCatalog {
	final context:CompilationContext;
	final methodsById:Map<String, CBodyFunctionInput> = [];
	final sourcePathsByClass:Map<String, String> = [];
	final specialize:CBodyInstanceMethodSpecializer;

	/** Every constructed class, keyed by its path and exact type arguments. */
	final constructedClasses:Map<String, CBodyConstructedClassInput> = [];

	/** The same classes in discovery order, so that a generic call can resume its comparison. */
	final constructedInOrder:Array<CBodyConstructedClassInput> = [];

	/** Paths of the classes that reachable code uses as the type of a value. */
	final valueClassPaths:Map<String, Bool> = [];

	/** Classes that no `new` creates, but whose values can hold a created subclass object. */
	final uncreatedClasses:Map<String, CBodyConstructedClassInput> = [];

	/** Class slot for an interface table entry, by class key and then interface slot ID. */
	final objectSlots:Map<String, Map<String, CBodyVirtualSlotInput>> = [];

	final closedGenericCallAdmissions:Array<CBodyClosedGenericCallAdmission> = [];
	final slotsById:Map<String, CBodyVirtualSlotInput> = [];
	final slotsByMethodId:Map<String, CBodyVirtualSlotInput> = [];
	final calls:Array<CBodyDispatchCallInput> = [];

	/**
		Changes whenever `selectedImplementations` could return a different answer.

		That selection reads only `constructedClasses`, `slotsById`, and
		`methodsById`, and each of them only ever gains new keys. Every new key
		bumps this version, so an unchanged version means the previous selection is
		still exactly right. Lowering asks for the selection after every
		constructor and virtual call; recomputing it each time re-checked every
		constructed class against every slot.
	**/
	var dispatchInputVersion = 0;

	var selectedVersion = -1;
	var selectedResult:Array<CBodyFunctionInput> = [];

	/**
		Remember each class/slot answer as discovery adds other classes and slots.
		The normalized input already supplies typed hierarchy and field facts, and
		`methodsById` is populated only during this catalog's construction. Those
		facts keep each answer fixed for this catalog; they do not imply that any
		arbitrary Haxe type reference is safe to cache. Presence distinguishes an
		absent implementation from an unchecked pair. Failed checks are not stored.
	**/
	final implementationsByClassAndSlot:Map<String, Map<String, Null<CBodyFunctionInput>>> = [];

	public function new(context:CompilationContext, program:TypedProgramInput, specialize:CBodyInstanceMethodSpecializer) {
		this.context = context;
		this.specialize = specialize;
		indexProgram(program);
		recordPrivateOverrides(program);
	}

	public function markConstructed(reference:Ref<ClassType>, parameters:Array<Type>, callerFunctionId:String,
			callerSpecialization:Null<CGenericFunctionSpecialization>, position:Position, callerSourcePath:String):Array<CBodyFunctionInput> {
		final path = reference.toString();
		if (reference.get().params.length != parameters.length)
			unsupportedAt(position, callerSourcePath,
				"TNew(constructed-class-argument-count:"
				+ parameters.length
				+ "-for-"
				+ reference.get().params.length
				+ ":"
				+ path
				+ ")");
		final canonicalizer = new CGenericTypeCanonicalizer(context.profile);
		final arguments = parameters.map(parameter -> canonicalizer.normalize(callerSpecialization == null ? parameter : callerSpecialization.apply(parameter),
			position,
			(failurePosition, node) -> unsupportedAt(failurePosition, callerSourcePath, node), 'TNew(constructed-class:$path)'));
		final key = CGenericSpecializationContract.classInstanceKey(path, arguments.map(argument -> argument.key));
		if (!constructedClasses.exists(key)) {
			final instance:CBodyConstructedClassInput = {
				key: key,
				reference: reference,
				arguments: arguments,
				reason: new CGenericSpecializationReason(callerFunctionId, HaxeSourceSpan.fromPosition(position, callerSourcePath), position)
			};
			constructedClasses.set(key, instance);
			constructedInOrder.push(instance);
			dispatchInputVersion++;
		}
		return selectedImplementations();
	}

	/**
		Remember that reachable code uses a value of this class.

		Such a value can become an interface value. If the program creates only
		subclasses of the class, the class still needs an interface table. A value
		that only receives method calls or field reads is not reported here.
	**/
	public function markValueClass(reference:Ref<ClassType>):Array<CBodyFunctionInput> {
		final path = reference.toString();
		if (valueClassPaths.exists(path))
			return [];
		valueClassPaths.set(path, true);
		dispatchInputVersion++;
		return selectedImplementations();
	}

	public function collectCall(expression:TypedExpr, callerFunctionId:String, callerSourcePath:String,
			callerSpecialization:Null<CGenericFunctionSpecialization>):Array<CBodyFunctionInput> {
		final call = switch expression.expr {
			case TCall(callee, arguments):
				final access = instanceAccess(callee);
				access == null ? null : {access: access, arguments: arguments};
			case _: null;
		};
		if (call == null)
			return [];
		final access = call.access;
		final declaration = declaringClass(access.owner, access.field);
		final field = access.field.get();
		final methodId = CBodyLowering.methodId(declaration.toString(), field.name);
		final staticReceiver = receiverClass(access.receiver);
		final receiverPath = staticReceiver == null ? declaration.toString() : staticReceiver.toString();
		final source = HaxeSourceSpan.fromPosition(expression.pos, callerSourcePath);
		final closed = closeCallArguments(access, call.arguments, declaration.get(), methodId, callerSpecialization, context.profile, expression.pos,
			(position, node) -> unsupportedAt(position, callerSourcePath, node));
		final identity = identityOf(access, methodId, closed.owner.concat(closed.method));
		final directReason = directReason(access.receiver, declaration, field);
		if (directReason == null && belongsToGenericHierarchy(declaration, access.field)) {
			if (declaration.get().isInterface)
				unsupportedAt(expression.pos, callerSourcePath, 'TCall(generic-interface-dispatch-not-admitted:$methodId)');
			closedGenericCallAdmissions.push({
				callerFunctionId: callerFunctionId,
				receiverPath: receiverPath,
				methodId: methodId,
				identity: identity,
				ownerArguments: closed.owner,
				targetArguments: closed.owner.concat(closed.method),
				reason: new CGenericSpecializationReason(callerFunctionId, source, expression.pos),
				field: access.field,
				receiverKey: CGenericSpecializationContract.classInstanceKey(declaration.toString(), closed.owner.map(argument -> argument.key)),
				declaration: declaration,
				receiver: staticReceiver == null ? declaration : staticReceiver,
				position: expression.pos,
				sourcePath: callerSourcePath,
				nextCandidate: 0,
				found: false,
				target: null,
				slot: null
			});
			return selectedImplementations();
		}
		if (directReason != null) {
			var target = methodsById.get(methodId);
			if (target == null)
				unsupportedAt(field.pos, sourcePath(declaration), 'TCall(unavailable-instance-target:$methodId)');
			if (target != null && (declaration.get().params.length != 0 || field.params.length != 0)) {
				target = specialize(target, closed.owner.concat(closed.method), new CGenericSpecializationReason(callerFunctionId, source, expression.pos));
			}
			final targetId = target == null ? methodId : CBodyLowering.functionInputId(target);
			calls.push(new CBodyDispatchCallInput(callerFunctionId, targetId, receiverPath, CBDDirect(targetId, directReason), source, methodId, identity));
			return target == null ? [] : [target];
		}
		if (declaration.get().params.length != 0 || field.params.length != 0)
			unsupportedAt(field.pos, sourcePath(declaration), 'virtual-slot-generic-requires-specialization:$methodId');
		switch field.kind {
			case FMethod(MethDynamic):
				unsupportedAt(field.pos, sourcePath(declaration), 'TCall(dynamic-instance-method-requires-E3.T08:$methodId)');
			case FMethod(MethMacro):
				unsupportedAt(field.pos, sourcePath(declaration), 'TCall(macro-instance-method-has-no-runtime-target:$methodId)');
			case FMethod(MethNormal) | FMethod(MethInline):
			case FVar(_, _):
				unsupportedAt(field.pos, sourcePath(declaration), 'TCall(instance-field-not-method:$methodId)');
		}
		if (declaration.get().isInterface) {
			final receiverInterface = staticReceiver != null && staticReceiver.get().isInterface ? staticReceiver : declaration;
			final slot = requireInterfaceSlot(receiverInterface, field);
			slotsByMethodId.set(methodId, slot);
			calls.push(new CBodyDispatchCallInput(callerFunctionId, methodId, receiverPath, CBDInterface(slot.id, "ordinary-interface-method"), source,
				methodId, identity));
			return selectedImplementations();
		}
		final slot = requireSlot(declaration, [], access.field, expression.pos, callerSourcePath);
		slotsByMethodId.set(methodId, slot);
		calls.push(new CBodyDispatchCallInput(callerFunctionId, methodId, receiverPath, CBDVirtual(slot.id, "ordinary-overridable-instance-method"), source,
			methodId, identity));
		return selectedImplementations();
	}

	/**
		Tell whether the method table for this call depends on exact type arguments.

		A table belongs to the topmost class of a hierarchy, and a slot to the class
		that declares the method first. When one of them is generic, `G<Int>` and
		`G<String>` need separate tables. Such a call also waits for all created
		classes: it stays a direct call when only one body can run.
	**/
	function belongsToGenericHierarchy(declaration:Ref<ClassType>, field:Ref<ClassField>):Bool {
		if (declaration.get().params.length != 0)
			return true;
		return !declaration.get().isInterface
			&& (hierarchyRoot(declaration).get().params.length != 0 || slotRoot(declaration, field.get()).owner.get().params.length != 0);
	}

	/** Find the exact type arguments that one call gives its class and its method. */
	static function closeCallArguments(access:CBodyInstanceCallAccess, arguments:Array<TypedExpr>, definition:ClassType, methodId:String,
			callerSpecialization:Null<CGenericFunctionSpecialization>, profile:CProfile, position:Position, fail:(Position, String) -> Void):{
		owner:Array<CGenericTypeArgument>,
		method:Array<CGenericTypeArgument>
	} {
		final field = access.field.get();
		var owner:Array<CGenericTypeArgument> = [];
		var fieldType = field.type;
		if (definition.params.length != 0) {
			if (definition.params.length != access.ownerArguments.length)
				fail(position,
					"TCall(instance-owner-argument-count:"
					+ access.ownerArguments.length
					+ "-for-"
					+ definition.params.length
					+ ":"
					+ methodId
					+ ")");
			final canonicalizer = new CGenericTypeCanonicalizer(profile);
			owner = access.ownerArguments.map(argument ->
				canonicalizer.normalize(callerSpecialization == null ? argument : callerSpecialization.apply(argument), position, fail,
				'TCall(instance-owner-specialization:$methodId)'));
			fieldType = TypeTools.applyTypeParameters(fieldType, definition.params, owner.map(argument -> argument.type));
		}
		return {
			owner: owner,
			method: field.params.length == 0 ? [] : CGenericCallResolver.resolve(methodId, fieldType, field.params, access.calleeType,
				arguments.map(argument -> argument.t), callerSpecialization, profile, position, fail)
				.arguments};
	}

	/**
		Select the one implementation owned by a source-proven Dynamic class.

		This is graph discovery only: it makes the exact callable available to HxcIR
		lowering. It does not create a virtual slot, runtime member-name table, or
		fallback search, so an unresolved receiver remains unsupported.
	**/
	public function exactDynamicMethod(reference:Ref<ClassType>, name:String):Null<CBodyFunctionInput> {
		var current:Null<Ref<ClassType>> = reference;
		while (current != null) {
			final definition = current.get();
			for (field in definition.fields.get()) {
				if (field.name != name)
					continue;
				return switch field.kind {
					case FMethod(MethNormal) | FMethod(MethInline): methodsById.get(CBodyLowering.methodId(classPath(definition), field.name));
					case FMethod(MethDynamic) | FMethod(MethMacro) | FVar(_, _): null;
				};
			}
			current = definition.superClass == null ? null : definition.superClass.t;
		}
		return null;
	}

	public function finish():CBodyDispatchGraph {
		selectedImplementations();
		finishClosedGenericCalls();
		final slots = [for (slot in slotsById) slot];
		slots.sort((left, right) -> compareUtf8(left.id, right.id));
		final tables:Array<CBodyVirtualTableInput> = [];
		final constructed = [for (value in constructedClasses) value];
		for (key => value in uncreatedClasses)
			if (!constructedClasses.exists(key))
				constructed.push(value);
		constructed.sort((left, right) -> {
			final byPath = compareUtf8(left.reference.toString(), right.reference.toString());
			return byPath != 0 ? byPath : compareUtf8(left.key, right.key);
		});
		for (instance in constructed) {
			final classReference = instance.reference;
			final classArguments = instance.arguments.map(argument -> argument.type);
			final suffix = instanceSuffix(instance);
			final root = hierarchyRoot(classReference);
			final layoutId = layoutIdFor(rootInstance(classReference, classArguments, instance.reason.position, instance.reason.source.file));
			final layoutSlots = slots.filter(slot -> !slot.owner.get().isInterface && slot.layoutId == layoutId);
			final created = constructedClasses.exists(instance.key);
			if (created && layoutSlots.length > 0) {
				final entries:Array<CBodyVirtualTableEntryInput> = [];
				for (slot in layoutSlots) {
					final required = usesSlot(instance, slot);
					final implementation = implementationFor(instance, slot);
					if (implementation != null) {
						slot.implementationIds.set(CBodyLowering.functionInputId(implementation), true);
						slotsByMethodId.set(CBodyLowering.functionInputId(implementation), slot);
					}
					entries.push({
						slotId: slot.id,
						implementation: implementation,
						required: required,
						objectSlotId: null
					});
				}
				tables.push(new CBodyVirtualTableInput(tableId(classReference) + suffix, layoutId, classReference, classArguments, root,
					sourcePath(classReference), entries));
			}
			final interfaceLayouts:Map<String, Array<CBodyVirtualSlotInput>> = [];
			for (slot in slots) {
				if (!slot.owner.get().isInterface || !implementsInterface(classReference, slot.owner))
					continue;
				var interfaceSlots = interfaceLayouts.get(slot.layoutId);
				if (interfaceSlots == null) {
					interfaceSlots = [];
					interfaceLayouts.set(slot.layoutId, interfaceSlots);
				}
				interfaceSlots.push(slot);
			}
			final interfaceLayoutIds = [for (interfaceLayoutId in interfaceLayouts.keys()) interfaceLayoutId];
			interfaceLayoutIds.sort(compareUtf8);
			for (interfaceLayoutId in interfaceLayoutIds) {
				final interfaceSlots = interfaceLayouts.get(interfaceLayoutId);
				if (interfaceSlots == null || interfaceSlots.length == 0)
					continue;
				final interfaceReference = interfaceSlots[0].rootClass;
				final interfaceEntries:Array<CBodyVirtualTableEntryInput> = [];
				for (slot in interfaceSlots) {
					final objectSlot = objectSlotFor(instance, slot);
					// No object has this exact class, so its own body is not a target here.
					final implementation = !created && objectSlot != null ? null : implementationFor(instance, slot);
					if (implementation != null) {
						slot.implementationIds.set(CBodyLowering.functionInputId(implementation), true);
						slotsByMethodId.set(CBodyLowering.functionInputId(implementation), slot);
					}
					interfaceEntries.push({
						slotId: slot.id,
						implementation: implementation,
						required: true,
						objectSlotId: objectSlot == null ? null : objectSlot.id
					});
				}
				tables.push(new CBodyVirtualTableInput(interfaceTableId(classReference, interfaceReference) + suffix, interfaceLayoutId, classReference,
					classArguments, interfaceReference, sourcePath(classReference), interfaceEntries));
			}
		}
		tables.sort((left, right) -> compareUtf8(left.id, right.id));
		calls.sort(compareCalls);
		return new CBodyDispatchGraph(slots, tables, calls, slotsByMethodId);
	}

	/**
		Compare each generic call with the classes that discovery found since last time.

		A created object counts only when it can be the receiver: its class is, or
		extends, the class that the call names, and its generic superclass has the
		same type arguments. `class B extends G<Int>` therefore does not affect a
		call on `G<String>`.

		An object that inherits the method makes the declared body reachable. An
		object whose class overrides it makes the call use a table. Both facts can
		only be added, so the order of discovery does not change the final choice.
	**/
	function resolveClosedGenericCalls():Void {
		for (admission in closedGenericCallAdmissions) {
			while (admission.nextCandidate < constructedInOrder.length) {
				final candidate = constructedInOrder[admission.nextCandidate++];
				if (!isDescendant(candidate.reference, admission.receiver))
					continue;
				final inherited = inheritedInstance(candidate, admission);
				if (inherited == null || inherited.key != admission.receiverKey)
					continue;
				admission.found = true;
				if (inherited.overridden) {
					if (admission.slot == null)
						admission.slot = requireGenericSlot(admission);
				} else if (admission.target == null) {
					final declared = methodsById.get(admission.methodId);
					if (declared == null)
						unsupportedAt(admission.field.get().pos, sourcePath(admission.declaration),
							"TCall(unavailable-instance-target:" + admission.methodId + ")");
					admission.target = admission.targetArguments.length == 0 ? declared : specialize(declared, admission.targetArguments, admission.reason);
					dispatchInputVersion++;
				}
			}
		}
	}

	/** Create the exact slot for a call that can run more than one body. */
	function requireGenericSlot(admission:CBodyClosedGenericCallAdmission):CBodyVirtualSlotInput {
		if (admission.field.get().params.length != 0)
			unsupportedAt(admission.position, admission.sourcePath, "TCall(overridden-generic-method-has-no-table-slot:" + admission.methodId + ")");
		return requireSlot(admission.declaration, admission.ownerArguments.map(argument -> argument.type), admission.field, admission.position,
			admission.sourcePath);
	}

	/** Record the final direct or table choice for each generic call. */
	function finishClosedGenericCalls():Void {
		for (admission in closedGenericCallAdmissions) {
			if (!admission.found)
				unsupportedAt(admission.position, admission.sourcePath, "TCall(generic-owner-has-no-reachable-construction:" + admission.methodId + ")");
			final slot = admission.slot;
			final target = admission.target;
			if (slot != null) {
				calls.push(new CBodyDispatchCallInput(admission.callerFunctionId, admission.methodId, admission.receiverPath,
					CBDVirtual(slot.id, "ordinary-overridable-instance-method"), admission.reason.source, admission.methodId, admission.identity));
			} else if (target != null) {
				final targetId = CBodyLowering.functionInputId(target);
				calls.push(new CBodyDispatchCallInput(admission.callerFunctionId, targetId, admission.receiverPath,
					CBDDirect(targetId, "closed-generic-one-effective-target"), admission.reason.source, admission.methodId, admission.identity));
			} else {
				throw new CBodyEmissionError("generic call `" + admission.methodId + "` has a receiver but no body");
			}
		}
	}

	/** Find the exact generic superclass of one created object, and whether a class below it replaces the method. */
	function inheritedInstance(candidate:CBodyConstructedClassInput, admission:CBodyClosedGenericCallAdmission):Null<{key:String, overridden:Bool}> {
		var current:Null<Ref<ClassType>> = candidate.reference;
		var parameters = candidate.arguments.map(argument -> argument.type);
		var overridden = false;
		while (current != null) {
			final definition = current.get();
			if (sameClass(current, admission.declaration)) {
				final canonicalizer = new CGenericTypeCanonicalizer(context.profile);
				final arguments = parameters.map(parameter -> canonicalizer.normalize(parameter, admission.position,
					(position, node) -> unsupportedAt(position, admission.sourcePath, node),
					"TCall(inherited-owner-specialization:" + admission.methodId + ")"));
				return {
					key: CGenericSpecializationContract.classInstanceKey(classPath(definition), arguments.map(argument -> argument.key)),
					overridden: overridden
				};
			}
			if (Lambda.exists(definition.fields.get(), field -> field.name == admission.field.get().name))
				overridden = true;
			final parent = definition.superClass;
			current = parent == null ? null : parent.t;
			if (parent != null)
				parameters = superclassArguments(definition, parent.params, parameters);
		}
		return null;
	}

	/** Apply the exact arguments of a class to the arguments that it gives its superclass. */
	static function superclassArguments(definition:ClassType, parentParameters:Array<Type>, parameters:Array<Type>):Array<Type>
		return parentParameters.map(parameter -> TypeTools.applyTypeParameters(parameter, definition.params, parameters));

	function indexProgram(program:TypedProgramInput):Void {
		for (declaration in program.declarations) {
			final classReference = switch declaration.raw {
				case TClassDecl(reference): reference;
				case _: continue;
			};
			sourcePathsByClass.set(declaration.path, declaration.sourcePath);
			for (field in declaration.fields) {
				if (field.role != "member" || field.expression == null || field.rawClassField == null)
					continue;
				switch field.rawClassField.kind {
					case FMethod(MethNormal) | FMethod(MethInline):
						final input:CBodyFunctionInput = {
							modulePath: declaration.ownerModulePath,
							declarationPath: declaration.path,
							sourcePath: declaration.sourcePath,
							fieldName: field.name,
							sourceOrder: field.sourceOrder,
							fieldType: field.rawClassField.type,
							expression: field.expression,
							declarationPosition: field.rawClassField.pos,
							sourcePositionOverrides: field.sourcePositionOverrides,
							functionSourcePlan: field.functionSourcePlan,
							typeParameters: field.rawClassField.params,
							ownerTypeParameters: classReference.get().params,
							specialization: null,
							instanceOwner: classReference
						};
						final id = CBodyLowering.methodId(declaration.path, field.name);
						if (methodsById.exists(id))
							throw new CBodyEmissionError('instance-method discovery received duplicate typed input `$id`');
						methodsById.set(id, input);
						dispatchInputVersion++;
					case FMethod(MethDynamic) | FMethod(MethMacro) | FVar(_, _):
				}
			}
		}
	}

	/**
		Record the private methods that a created object really overrides.

		A class that no code creates cannot supply an object, so its overrides do
		not count; without this limit, an unused subclass would turn direct calls
		into table calls. The search for `new` reads each typed body of the program
		once, reachable or not. It runs only when a private override exists at all.
	**/
	static function recordPrivateOverrides(program:TypedProgramInput):Void {
		var found = false;
		for (declaration in program.declarations)
			switch declaration.raw {
				case TClassDecl(reference):
					if (Lambda.exists(reference.get().overrides, field -> replacesPrivateMethod(reference, field.get().name))) {
						found = true;
						break;
					}
				case _:
			}
		if (!found)
			return;
		final visited:Map<String, Bool> = [];
		function visit(expression:TypedExpr):Void {
			CPhaseTiming.recordNodeVisit();
			switch expression.expr {
				case TNew(reference, _, _):
					final path = reference.toString();
					if (!visited.exists(path)) {
						visited.set(path, true);
						recordOverridesOf(reference);
					}
				case _:
			}
			TypedExprTools.iter(expression, visit);
		}
		for (declaration in program.declarations)
			for (field in declaration.fields)
				if (field.expression != null) {
					CPhaseTiming.recordBodyWalk();
					visit(field.expression);
				}
	}

	static function replacesPrivateMethod(classReference:Ref<ClassType>, name:String):Bool {
		var current = classReference.get().superClass;
		while (current != null) {
			final ancestor = current.t.get();
			if (Lambda.exists(ancestor.fields.get(), field -> field.name == name && !field.isPublic))
				return true;
			current = ancestor.superClass;
		}
		return false;
	}

	/** Mark what this class and each class above it replace, at every higher level. */
	static function recordOverridesOf(classReference:Ref<ClassType>):Void {
		var owner:Null<Ref<ClassType>> = classReference;
		while (owner != null) {
			final definition = owner.get();
			for (field in definition.overrides) {
				final name = field.get().name;
				var current = definition.superClass;
				while (current != null) {
					final ancestor = current.t.get();
					CClassHierarchyMemo.recordOverride(classPath(ancestor), name);
					current = ancestor.superClass;
				}
			}
			owner = definition.superClass == null ? null : definition.superClass.t;
		}
	}

	/**
		Find or create the slot of one method for exact arguments of its class.

		The slot belongs to the class that declares the method first, and its layout
		to the topmost class. Each gets its own arguments from the `extends` clauses
		between them, so `class B<T> extends G<Array<T>>` maps `B<Int>` to
		`G<Array<Int>>`.
	**/
	function requireSlot(declaration:Ref<ClassType>, arguments:Array<Type>, fieldReference:Ref<ClassField>, position:Position,
			callerSourcePath:String):CBodyVirtualSlotInput
		return requireRootSlot(declaration, arguments, slotRoot(declaration, fieldReference.get()), position, callerSourcePath);

	/** Find or create the slot of a method whose first declaration is already known. */
	function requireRootSlot(declaration:Ref<ClassType>, arguments:Array<Type>, rootMethod:{owner:Ref<ClassType>, field:ClassField}, position:Position,
			callerSourcePath:String):CBodyVirtualSlotInput {
		final owner = ancestorInstance(declaration, arguments, rootMethod.owner, position, callerSourcePath);
		if (owner == null)
			throw new CBodyEmissionError("slot owner `" + rootMethod.owner.toString() + "` is not a superclass of `" + declaration.toString() + "`");
		final id = slotId(rootMethod.owner, rootMethod.field.name) + argumentSuffix(owner.key, owner.arguments.length);
		var slot = slotsById.get(id);
		if (slot == null) {
			final root = rootInstance(owner.reference, owner.arguments, position, callerSourcePath);
			slot = new CBodyVirtualSlotInput(id, layoutIdFor(root), root.reference, root.arguments, owner.reference, owner.arguments, owner.key,
				rootMethod.field, sourcePath(rootMethod.owner));
			slotsById.set(id, slot);
			dispatchInputVersion++;
		}
		// A generic method has a slot for each class instance, so its open ID names none.
		if (owner.arguments.length == 0)
			slotsByMethodId.set(CBodyLowering.methodId(owner.reference.toString(), rootMethod.field.name), slot);
		return slot;
	}

	/** Walk from one exact class to a superclass, and close that superclass's arguments. */
	function ancestorInstance(reference:Ref<ClassType>, arguments:Array<Type>, target:Ref<ClassType>, position:Position,
			callerSourcePath:String):Null<CBodyClassInstanceInput> {
		var current:Null<Ref<ClassType>> = reference;
		var parameters = arguments;
		while (current != null) {
			final definition = current.get();
			if (sameClass(current, target)) {
				final path = classPath(definition);
				final canonicalizer = new CGenericTypeCanonicalizer(context.profile);
				final closed = parameters.map(parameter -> canonicalizer.normalize(parameter, position,
					(failurePosition, node) -> unsupportedAt(failurePosition, callerSourcePath, node), 'superclass-specialization:$path'));
				return {
					key: CGenericSpecializationContract.classInstanceKey(path, closed.map(argument -> argument.key)),
					reference: current,
					arguments: closed.map(argument -> argument.type)
				};
			}
			final parent = definition.superClass;
			current = parent == null ? null : parent.t;
			if (parent != null)
				parameters = superclassArguments(definition, parent.params, parameters);
		}
		return null;
	}

	/** Find the topmost class, with its exact arguments, that owns the method table layout. */
	function rootInstance(reference:Ref<ClassType>, arguments:Array<Type>, position:Position, callerSourcePath:String):CBodyClassInstanceInput {
		final root = ancestorInstance(reference, arguments, hierarchyRoot(reference), position, callerSourcePath);
		if (root == null)
			throw new CBodyEmissionError("class `" + reference.toString() + "` lost its topmost superclass");
		return root;
	}

	static function layoutIdFor(root:CBodyClassInstanceInput):String
		return layoutId(root.reference) + argumentSuffix(root.key, root.arguments.length);

	/** Tell whether objects of this created class can be the receiver of a slot. */
	function usesSlot(instance:CBodyConstructedClassInput, slot:CBodyVirtualSlotInput):Bool {
		if (slot.owner.get().isInterface)
			return implementsInterface(instance.reference, slot.owner);
		if (!isDescendant(instance.reference, slot.owner))
			return false;
		if (slot.ownerArguments.length == 0)
			return true;
		final owner = ancestorInstance(instance.reference, instance.arguments.map(argument -> argument.type), slot.owner, instance.reason.position,
			instance.reason.source.file);
		return owner != null && owner.key == slot.ownerKey;
	}

	/**
		Create a slot for the receiver's interface, including an inherited method.

		A child interface has its own fat-value type and table shape. Repeating an
		inherited method in that shape keeps the receiver identity exact instead of
		pretending that a child-interface value is a parent-interface value.
	**/
	function requireInterfaceSlot(interfaceReference:Ref<ClassType>, field:ClassField):CBodyVirtualSlotInput {
		final interfacePath = interfaceReference.toString();
		final id = interfaceSlotId(interfaceReference, field.name);
		var slot = slotsById.get(id);
		if (slot == null) {
			slot = new CBodyVirtualSlotInput(id, interfaceLayoutId(interfaceReference), interfaceReference, [], interfaceReference, [],
				CGenericSpecializationContract.classInstanceKey(interfacePath, []), field, sourcePath(interfaceReference));
			slotsById.set(id, slot);
			dispatchInputVersion++;
		}
		slotsByMethodId.set(CBodyLowering.methodId(interfacePath, field.name), slot);
		return slot;
	}

	function selectedImplementations():Array<CBodyFunctionInput> {
		resolveClosedGenericCalls();
		// Same inputs give the same selection and the same idempotent slot updates.
		if (selectedVersion == dispatchInputVersion)
			return selectedResult.copy();
		selectObjectSlots();
		final result:Map<String, CBodyFunctionInput> = [];
		for (instance in constructedClasses)
			for (slot in slotsById) {
				final implementation = implementationFor(instance, slot);
				if (implementation == null)
					continue;
				final id = CBodyLowering.functionInputId(implementation);
				slot.implementationIds.set(id, true);
				slotsByMethodId.set(id, slot);
				result.set(id, implementation);
			}
		for (admission in closedGenericCallAdmissions) {
			final target = admission.target;
			if (target != null)
				result.set(CBodyLowering.functionInputId(target), target);
		}
		final values = [for (value in result) value];
		values.sort((left, right) -> compareUtf8(CBodyLowering.functionInputId(left), CBodyLowering.functionInputId(right)));
		selectedVersion = dispatchInputVersion;
		selectedResult = values;
		return values.copy();
	}

	/**
		Find the interface table entries that must ask the object which body to run.

		A variable of class `X` can hold an object of a subclass `Y`. When that value
		becomes an interface value, the compiler knows only `X`, so it takes the
		interface table of `X`. If `Y` overrides a method, a fixed entry in that table
		would run the body of `X`. The entry then calls through the class table that
		the object carries. An entry stays fixed when no created subclass has another
		body, so such a class needs no table pointer in its objects.
	**/
	function selectObjectSlots():Void {
		final interfaceSlots = [for (slot in slotsById) if (slot.owner.get().isInterface) slot];
		if (interfaceSlots.length == 0)
			return;
		for (instance in constructedInOrder.copy())
			for (ancestor in tableAncestors(instance))
				for (slot in interfaceSlots) {
					if (!usesSlot(ancestor, slot))
						continue;
					final own = bodyOwner(instance, slot);
					if (own == null || bodyOwner(ancestor, slot) == own)
						continue;
					var selected = objectSlots.get(ancestor.key);
					if (selected == null) {
						selected = [];
						objectSlots.set(ancestor.key, selected);
					}
					if (!selected.exists(slot.id))
						selected.set(slot.id, requireObjectSlot(ancestor, slot.field.name));
				}
	}

	/**
		Name the class whose body one class runs for an interface method.

		Do not ask `implementationFor` here. For a generic class it also requests the
		body for the exact type arguments, but no object runs the body of a class
		that is never created. The type arguments of an ancestor always match its
		subclass, so the same declaring class means the same body.
	**/
	function bodyOwner(instance:CBodyConstructedClassInput, slot:CBodyVirtualSlotInput):Null<String> {
		var current:Null<Ref<ClassType>> = instance.reference;
		while (current != null) {
			final definition = current.get();
			for (field in definition.fields.get())
				if (field.name == slot.field.name) {
					final path = classPath(definition);
					return methodsById.exists(CBodyLowering.methodId(path, field.name)) ? path : null;
				}
			current = definition.superClass == null ? null : definition.superClass.t;
		}
		return null;
	}

	function objectSlotFor(instance:CBodyConstructedClassInput, slot:CBodyVirtualSlotInput):Null<CBodyVirtualSlotInput> {
		final selected = objectSlots.get(instance.key);
		return selected == null ? null : selected.get(slot.id);
	}

	/**
		List the classes above one created class whose interface table can receive its objects.

		These are the created classes and the classes that reachable code uses for
		values, each with the type arguments that belong to this object.
	**/
	function tableAncestors(instance:CBodyConstructedClassInput):Array<CBodyConstructedClassInput> {
		final result:Array<CBodyConstructedClassInput> = [];
		final arguments = instance.arguments.map(argument -> argument.type);
		var parent = instance.reference.get().superClass;
		while (parent != null) {
			final ancestor = ancestorInstance(instance.reference, arguments, parent.t, instance.reason.position, instance.reason.source.file);
			if (ancestor != null) {
				final constructed = constructedClasses.get(ancestor.key);
				if (constructed != null)
					result.push(constructed);
				else if (valueClassPaths.exists(ancestor.reference.toString()))
					result.push(uncreatedClass(ancestor, instance.reason));
			}
			parent = parent.t.get().superClass;
		}
		return result;
	}

	function uncreatedClass(ancestor:CBodyClassInstanceInput, reason:CGenericSpecializationReason):CBodyConstructedClassInput {
		final existing = uncreatedClasses.get(ancestor.key);
		if (existing != null)
			return existing;
		final canonicalizer = new CGenericTypeCanonicalizer(context.profile);
		final result:CBodyConstructedClassInput = {
			key: ancestor.key,
			reference: ancestor.reference,
			arguments: ancestor.arguments.map(argument -> canonicalizer.normalize(argument, reason.position,
				(position, node) -> unsupportedAt(position, reason.source.file, node), "uncreated-class:" + ancestor.key)),
			reason: reason
		};
		uncreatedClasses.set(ancestor.key, result);
		return result;
	}

	/** Find or create the class slot of the method that one class declares or inherits. */
	function requireObjectSlot(instance:CBodyConstructedClassInput, name:String):CBodyVirtualSlotInput {
		var current:Null<Ref<ClassType>> = instance.reference;
		while (current != null) {
			final definition = current.get();
			for (field in definition.fields.get())
				if (field.name == name)
					return requireRootSlot(instance.reference, instance.arguments.map(argument -> argument.type), slotRoot(current, field),
						instance.reason.position, instance.reason.source.file);
			current = definition.superClass == null ? null : definition.superClass.t;
		}
		throw new CBodyEmissionError("class `" + instance.key + "` lost the interface method `" + name + "`");
	}

	/** Find the method body that this constructed class runs for one slot, or null. */
	function implementationFor(instance:CBodyConstructedClassInput, slot:CBodyVirtualSlotInput):Null<CBodyFunctionInput> {
		var bySlot = implementationsByClassAndSlot.get(instance.key);
		if (bySlot == null) {
			bySlot = [];
			implementationsByClassAndSlot.set(instance.key, bySlot);
		}
		if (bySlot.exists(slot.id))
			return bySlot.get(slot.id);
		final implementation = usesSlot(instance, slot) ? effectiveMethod(instance, slot) : null;
		bySlot.set(slot.id, implementation);
		return implementation;
	}

	/**
		Walk from the constructed class to its superclasses and take the first body.

		A generic class on the way needs a body for the exact type arguments. Each
		step applies them to the arguments of the next superclass, so `class
		B extends G<Int>` gets the `Int` body of `G`. Without this step the table
		would name the open body of `G`, which has no C function.
	**/
	function effectiveMethod(instance:CBodyConstructedClassInput, slot:CBodyVirtualSlotInput):Null<CBodyFunctionInput> {
		var current:Null<Ref<ClassType>> = instance.reference;
		var parameters = instance.arguments.map(argument -> argument.type);
		while (current != null) {
			final definition = current.get();
			for (field in definition.fields.get()) {
				if (field.name != slot.field.name)
					continue;
				switch field.kind {
					case FMethod(MethNormal) | FMethod(MethInline):
						final id = CBodyLowering.methodId(classPath(definition), field.name);
						final input = methodsById.get(id);
						return input == null || definition.params.length == 0 ? input : closedMethod(input, parameters, instance.reason);
					case FMethod(MethDynamic):
						unsupportedAt(field.pos, sourcePath(current), "virtual-implementation-dynamic-requires-E3.T08:" + field.name);
					case FMethod(MethMacro) | FVar(_, _):
						unsupportedAt(field.pos, sourcePath(current), "virtual-implementation-not-normal-method:" + field.name);
				}
			}
			if (!slot.owner.get().isInterface && sameClass(current, slot.owner))
				break;
			final parent = definition.superClass;
			current = parent == null ? null : parent.t;
			if (parent != null)
				parameters = superclassArguments(definition, parent.params, parameters);
		}
		return null;
	}

	/** Select the body of a generic class method for its exact class arguments. */
	function closedMethod(input:CBodyFunctionInput, parameters:Array<Type>, reason:CGenericSpecializationReason):CBodyFunctionInput {
		final canonicalizer = new CGenericTypeCanonicalizer(context.profile);
		final node = "virtual-implementation-owner:" + CBodyLowering.functionInputId(input);
		return specialize(input,
			parameters.map(parameter -> canonicalizer.normalize(parameter, reason.position,
				(position, failure) -> unsupportedAt(position, reason.source.file, failure), node)),
			reason);
	}

	/** Tell tables of `G<Int>` and `G<String>` apart; an ordinary class keeps its short ID. */
	static function instanceSuffix(instance:CBodyConstructedClassInput):String
		return argumentSuffix(instance.key, instance.arguments.length);

	/** Add a digest of the exact class only when it has type arguments. */
	static function argumentSuffix(key:String, argumentCount:Int):String
		return argumentCount == 0 ? "" : "." + Sha256.encode(key);

	/**
		Find the declaration that owns the slot of one method.

		This is normally the topmost declaration. An override can also return a
		subclass of the inherited result, as `X.make():Sub` does below
		`R.make():Base`. A call through `X` then expects `Sub`, which the slot of `R`
		cannot promise. Such an override starts a slot of its own, and its adapter in
		the slot of `R` returns the same object as a `Base`.
	**/
	function slotRoot(owner:Ref<ClassType>, field:ClassField):{owner:Ref<ClassType>, field:ClassField} {
		var currentOwner = owner;
		var currentField = field;
		while (isOverride(currentOwner, currentField.name)) {
			final inherited = inheritedMethod(currentOwner, currentField.name);
			if (inherited == null || returnsOtherClass(currentField.type, inherited.type))
				break;
			currentOwner = inherited.owner;
			currentField = inherited.field;
		}
		return {owner: currentOwner, field: currentField};
	}

	/** Tell whether two forms of one method return references to different classes. */
	static function returnsOtherClass(left:Type, right:Type):Bool {
		final leftClass = returnedClass(left);
		final rightClass = returnedClass(right);
		return leftClass != null && rightClass != null && leftClass != rightClass;
	}

	static function returnedClass(method:Type):Null<String> {
		return switch TypeTools.follow(method) {
			case TFun(_, result):
				switch TypeTools.follow(result) {
					case TInst(reference, _): final definition = reference.get(); final typeParameter = switch definition.kind {
							case KTypeParameter(_): true;
							case _: false;
						}; definition.isInterface || definition.isExtern || typeParameter ? null : classPath(definition);
					case _: null;
				}
			case _: null;
		}
	}

	/** Find the next declaration above one class; `type` uses the type parameters of `owner`. */
	function inheritedMethod(owner:Ref<ClassType>, name:String):Null<{owner:Ref<ClassType>, field:ClassField, type:Type}> {
		var definition = owner.get();
		var parameters = definition.params.map(parameter -> parameter.t);
		while (definition.superClass != null) {
			final parent = definition.superClass;
			parameters = superclassArguments(definition, parent.params, parameters);
			definition = parent.t.get();
			for (field in definition.fields.get()) {
				if (field.name == name) {
					return {owner: parent.t, field: field, type: TypeTools.applyTypeParameters(field.type, definition.params, parameters)};
				}
			}
		}
		return null;
	}

	static function isOverride(owner:Ref<ClassType>, name:String):Bool {
		for (field in owner.get().overrides) {
			if (field.toString() == name)
				return true;
		}
		return false;
	}

	public static function declaringClass(owner:Ref<ClassType>, fieldReference:Ref<ClassField>):Ref<ClassType> {
		final target = fieldReference.get();
		// The receiver class, field name, and declaration position identify one
		// field, including overload variants, so the answer is stable for the
		// whole request; see `CClassHierarchyMemo`.
		final key = owner.toString() + "\x00" + target.name + "\x00" + Std.string(target.pos);
		return CClassHierarchyMemo.declaringClass(key, () -> findDeclaringClass(owner, target));
	}

	static function findDeclaringClass(owner:Ref<ClassType>, target:ClassField):Ref<ClassType> {
		final interfaceOwner = declaringInterface(owner, target, []);
		if (interfaceOwner != null)
			return interfaceOwner;
		var current:Null<Ref<ClassType>> = owner;
		while (current != null) {
			for (field in current.get().fields.get()) {
				if (field == target)
					return current;
			}
			current = current.get().superClass == null ? null : current.get().superClass.t;
		}
		return owner;
	}

	static function declaringInterface(owner:Ref<ClassType>, target:ClassField, visited:Map<String, Bool>):Null<Ref<ClassType>> {
		final path = owner.toString();
		if (visited.exists(path))
			return null;
		visited.set(path, true);
		if (owner.get().isInterface)
			for (field in owner.get().fields.get())
				if (field == target)
					return owner;
		for (implemented in owner.get().interfaces) {
			final found = declaringInterface(implemented.t, target, visited);
			if (found != null)
				return found;
		}
		return owner.get().superClass == null ? null : declaringInterface(owner.get().superClass.t, target, visited);
	}

	public static function methodIdForAccess(owner:Ref<ClassType>, fieldReference:Ref<ClassField>):String {
		final declaration = declaringClass(owner, fieldReference);
		return CBodyLowering.methodId(declaration.toString(), fieldReference.toString());
	}

	public static function instanceAccess(callee:TypedExpr):Null<CBodyInstanceCallAccess> {
		return switch callee.expr {
			case TField(receiver, FInstance(owner, ownerArguments, field)): {
					receiver: receiver,
					owner: owner,
					ownerArguments: ownerArguments,
					field: field,
					calleeType: callee.t
				};
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): instanceAccess(inner);
			case _: null;
		};
	}

	/**
		Name the exact callee of one instance call: method, receiver class and type arguments.

		Discovery stores this name with each planned call, and lowering asks for the
		plan with the same name. An inlined body such as `width() * 10 + height()`
		puts both calls at one position, so the position cannot tell them apart. The
		receiver class matters too, because a final class can make a call direct.
	**/
	public static function callIdentity(access:CBodyInstanceCallAccess, arguments:Array<TypedExpr>, callerSpecialization:Null<CGenericFunctionSpecialization>,
			profile:CProfile, position:Position, fail:(Position, String) -> Void):String {
		final declaration = declaringClass(access.owner, access.field);
		final definition = declaration.get();
		final methodId = declaredMethodId(access);
		final closed = closeCallArguments(access, arguments, definition, methodId, callerSpecialization, profile, position, fail);
		return identityOf(access, methodId, closed.owner.concat(closed.method));
	}

	/** Name the method in the class that declares it, without type arguments. */
	public static function declaredMethodId(access:CBodyInstanceCallAccess):String
		return CBodyLowering.methodId(declaringClass(access.owner, access.field).toString(), access.field.toString());

	static function identityOf(access:CBodyInstanceCallAccess, methodId:String, arguments:Array<CGenericTypeArgument>):String {
		final receiver = receiverClass(access.receiver);
		final parts = [
			methodId,
			isSuperReceiver(access.receiver) ? "super" : receiver == null ? "" : receiverIdentity(receiver)
		];
		return CGenericSpecializationContract.canonicalArray(parts.concat(arguments.map(argument -> argument.key)));
	}

	/**
		Name a receiver type so that a type parameter never equals a class.

		Haxe prints the `T` of a method or local function `f<T>` as `f.T`, exactly
		like a class `T` in a package `f`. A call through the class can go straight
		to one function while a call through the parameter needs the method table.
		Only a name with one dot can be such a parameter, so only that name needs a
		read of the declaration. The type parameter of a class prints the name of
		the class first, and a package name never starts like a class name.
	**/
	static function receiverIdentity(receiver:Ref<ClassType>):String {
		final path = receiver.toString();
		final dot = path.indexOf(".");
		if (dot == -1 || dot != path.lastIndexOf("."))
			return path;
		return receiver.get().kind.match(KTypeParameter(_)) ? 'type-parameter:$path' : path;
	}

	public static function isSuperReceiver(receiver:TypedExpr):Bool {
		return switch receiver.expr {
			case TConst(TSuper): true;
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): isSuperReceiver(inner);
			case _: false;
		};
	}

	/**
		Name the reason why a call can go straight to one function, or return `null`.

		A private Haxe method is visible to subclasses, and they can override it. A
		private method is therefore a direct target only when no class that the
		program creates overrides it. A base class method that calls such a method on
		`this` must otherwise ask the object, as for a public method.
	**/
	public static function directReason(receiver:TypedExpr, owner:Ref<ClassType>, field:ClassField):Null<String> {
		if (isSuperReceiver(receiver))
			return "super-call";
		if (!field.isPublic && !CClassHierarchyMemo.isOverridden(owner.toString(), field.name))
			return "private-method";
		if (field.isFinal)
			return "final-method";
		if (field.meta.has(":nonVirtual"))
			return "non-virtual-metadata";
		switch field.kind {
			case FMethod(MethInline):
				return "inline-method";
			case _:
		}
		final staticClass = receiverClass(receiver);
		if (staticClass != null && staticClass.get().isFinal)
			return "final-receiver-class";
		return owner.get().isFinal ? "final-declaring-class" : null;
	}

	static function receiverClass(expression:TypedExpr):Null<Ref<ClassType>> {
		return switch TypeTools.follow(expression.t) {
			case TInst(reference, _): reference;
			case _: null;
		};
	}

	static function hierarchyRoot(reference:Ref<ClassType>):Ref<ClassType> {
		var current = reference;
		while (current.get().superClass != null)
			current = current.get().superClass.t;
		return current;
	}

	static function isDescendant(candidate:Ref<ClassType>, ancestor:Ref<ClassType>):Bool {
		var current:Null<Ref<ClassType>> = candidate;
		while (current != null) {
			if (sameClass(current, ancestor))
				return true;
			current = current.get().superClass == null ? null : current.get().superClass.t;
		}
		return false;
	}

	static function implementsInterface(candidate:Ref<ClassType>, target:Ref<ClassType>):Bool {
		final targetPath = target.toString();
		return CClassHierarchyMemo.implementsInterface(candidate.toString() + "\x00" + targetPath, () -> implementsInterfacePath(candidate, targetPath, []));
	}

	static function implementsInterfacePath(candidate:Ref<ClassType>, targetPath:String, visited:Map<String, Bool>):Bool {
		final candidatePath = candidate.toString();
		if (visited.exists(candidatePath))
			return false;
		visited.set(candidatePath, true);
		if (candidatePath == targetPath)
			return true;
		for (implemented in candidate.get().interfaces)
			if (implementsInterfacePath(implemented.t, targetPath, visited))
				return true;
		return candidate.get().superClass != null && implementsInterfacePath(candidate.get().superClass.t, targetPath, visited);
	}

	static function sameClass(left:Ref<ClassType>, right:Ref<ClassType>):Bool
		return left.toString() == right.toString();

	static function classPath(value:ClassType):String
		return value.pack.concat([value.name]).join(".");

	function sourcePath(reference:Ref<ClassType>):String {
		final path = reference.toString();
		final source = sourcePathsByClass.get(path);
		return source == null ? reference.get().module.split(".").join("/") + ".hx" : source;
	}

	public static function slotId(owner:Ref<ClassType>, name:String):String
		return "slot." + owner.toString() + "." + name;

	public static function layoutId(root:Ref<ClassType>):String
		return "vtable.layout." + root.toString();

	public static function tableId(classReference:Ref<ClassType>):String
		return "vtable." + classReference.toString();

	public static function interfaceSlotId(interfaceReference:Ref<ClassType>, name:String):String
		return "interface-slot." + interfaceReference.toString() + "." + name;

	public static function interfaceLayoutId(interfaceReference:Ref<ClassType>):String
		return "itable.layout." + interfaceReference.toString();

	public static function interfaceTableId(classReference:Ref<ClassType>, interfaceReference:Ref<ClassType>):String
		return "itable." + classReference.toString() + "." + interfaceReference.toString();

	function unsupportedAt<T>(position:Position, sourcePath:String, node:String):T {
		final source = HaxeSourceSpan.fromPosition(position, sourcePath);
		throw new CBodyLoweringError(HxcIRDiagnostic.unsupportedTypedAstNode(Std.string(context.profile), node, "reachable virtual-dispatch graph discovery",
			source), position);
	}

	static function compareCalls(left:CBodyDispatchCallInput, right:CBodyDispatchCallInput):Int {
		final file = compareUtf8(left.source.file, right.source.file);
		if (file != 0)
			return file;
		if (left.source.startLine != right.source.startLine)
			return left.source.startLine - right.source.startLine;
		if (left.source.startColumn != right.source.startColumn)
			return left.source.startColumn - right.source.startColumn;
		if (left.source.endLine != right.source.endLine)
			return left.source.endLine - right.source.endLine;
		if (left.source.endColumn != right.source.endColumn)
			return left.source.endColumn - right.source.endColumn;
		final caller = compareUtf8(left.callerFunctionId, right.callerFunctionId);
		return caller != 0 ? caller : compareUtf8(left.methodFunctionId, right.methodFunctionId);
	}

	public static function compareUtf8(left:String, right:String):Int {
		return reflaxe.c.CUtf8Order.compare(left, right);
	}
}

/** One representation-checked virtual slot before C names are finalized. */
class CPreparedVirtualSlot {
	public final input:CBodyVirtualSlotInput;
	public final ownerClass:Null<CPreparedBodyClass>;
	public final ownerInterface:Null<CPreparedBodyInterface>;
	public final parameters:Array<CBodyValueType>;
	public final returnType:CBodyValueType;
	public final memberRequest:CSymbolRequest;

	public function new(input:CBodyVirtualSlotInput, ownerClass:Null<CPreparedBodyClass>, ownerInterface:Null<CPreparedBodyInterface>,
			parameters:Array<CBodyValueType>, returnType:CBodyValueType, memberRequest:CSymbolRequest) {
		this.input = input;
		this.ownerClass = ownerClass;
		this.ownerInterface = ownerInterface;
		this.parameters = parameters.copy();
		this.returnType = returnType;
		this.memberRequest = memberRequest;
	}

	public function ownerInstanceId():String {
		if (ownerClass != null)
			return ownerClass.instanceId;
		if (ownerInterface != null)
			return ownerInterface.instanceId;
		throw new CBodyEmissionError("dispatch slot `" + input.id + "` lost its owner");
	}

	public function isInterface():Bool
		return ownerInterface != null;

	public function ir():HxcIRVirtualSlot
		return {
			id: input.id,
			ownerInstanceId: ownerInstanceId(),
			parameterTypes: parameters.map(value -> value.irType),
			returnType: returnType.irType,
			source: HaxeSourceSpan.fromPosition(input.field.pos, input.sourcePath)
		};
}

/** One hierarchy-wide table shape before tag finalization. */
class CPreparedVirtualLayout {
	public final id:String;
	public final rootClass:Null<CPreparedBodyClass>;
	public final rootInterface:Null<CPreparedBodyInterface>;
	public final source:HxcSourceSpan;
	public final tagRequest:CSymbolRequest;
	public final valueTagRequest:Null<CSymbolRequest>;
	public final objectMemberRequest:Null<CSymbolRequest>;
	public final tableMemberRequest:Null<CSymbolRequest>;
	public final slots:Array<CPreparedVirtualSlot>;

	public function new(id:String, rootClass:Null<CPreparedBodyClass>, rootInterface:Null<CPreparedBodyInterface>, source:HxcSourceSpan,
			tagRequest:CSymbolRequest, valueTagRequest:Null<CSymbolRequest>, objectMemberRequest:Null<CSymbolRequest>,
			tableMemberRequest:Null<CSymbolRequest>, slots:Array<CPreparedVirtualSlot>) {
		this.id = id;
		this.rootClass = rootClass;
		this.rootInterface = rootInterface;
		this.source = source;
		this.tagRequest = tagRequest;
		this.valueTagRequest = valueTagRequest;
		this.objectMemberRequest = objectMemberRequest;
		this.tableMemberRequest = tableMemberRequest;
		this.slots = slots.copy();
	}

	public function rootInstanceId():String {
		if (rootClass != null)
			return rootClass.instanceId;
		if (rootInterface != null)
			return rootInterface.instanceId;
		throw new CBodyEmissionError('dispatch layout `$id` lost its root');
	}

	public function isInterface():Bool
		return rootInterface != null;

	public function ir():HxcIRVirtualTableLayout
		return {
			id: id,
			rootInstanceId: rootInstanceId(),
			slotIds: slots.map(slot -> slot.input.id),
			source: source
		};
}

/** Adapter from one slot receiver type to one exact overriding implementation. */
class CPreparedVirtualThunk {
	public final id:String;
	public final slot:CPreparedVirtualSlot;

	/** Fixed body, or `null` when only the object can name one. */
	public final implementationFunctionId:Null<String>;

	public final implementationOwner:CPreparedBodyClass;

	/** Class slot that this adapter reads from the object; `null` for one fixed body. */
	public final objectSlot:Null<CPreparedVirtualSlot>;

	/** The selected method returns a subclass of the slot result, so the adapter casts the pointer. */
	public final returnsSubclass:Bool;

	public final functionRequest:CSymbolRequest;
	public final receiverRequest:CSymbolRequest;
	public final argumentRequests:Array<CSymbolRequest>;

	public function new(id:String, slot:CPreparedVirtualSlot, implementationFunctionId:Null<String>, implementationOwner:CPreparedBodyClass,
			objectSlot:Null<CPreparedVirtualSlot>, returnsSubclass:Bool, functionRequest:CSymbolRequest, receiverRequest:CSymbolRequest,
			argumentRequests:Array<CSymbolRequest>) {
		this.id = id;
		this.slot = slot;
		this.implementationFunctionId = implementationFunctionId;
		this.implementationOwner = implementationOwner;
		this.objectSlot = objectSlot;
		this.returnsSubclass = returnsSubclass;
		this.functionRequest = functionRequest;
		this.receiverRequest = receiverRequest;
		this.argumentRequests = argumentRequests.copy();
	}
}

class CPreparedVirtualTableEntry {
	public final slot:CPreparedVirtualSlot;
	public final implementationFunctionId:Null<String>;
	public final implementationOwner:Null<CPreparedBodyClass>;
	public final thunk:Null<CPreparedVirtualThunk>;

	public function new(slot:CPreparedVirtualSlot, implementationFunctionId:Null<String>, implementationOwner:Null<CPreparedBodyClass>,
			thunk:Null<CPreparedVirtualThunk>) {
		this.slot = slot;
		this.implementationFunctionId = implementationFunctionId;
		this.implementationOwner = implementationOwner;
		this.thunk = thunk;
	}

	/** Name the class slot that the entry reads from the object, if it does. */
	public function objectSlotId():Null<String> {
		final selected = thunk == null ? null : thunk.objectSlot;
		return selected == null ? null : selected.input.id;
	}

	public function ir():HxcIRVirtualTableEntry
		return {slotId: slot.input.id, implementationFunctionId: implementationFunctionId, objectSlotId: objectSlotId()};
}

class CPreparedVirtualTable {
	public final input:CBodyVirtualTableInput;
	public final layout:CPreparedVirtualLayout;
	public final classValue:CPreparedBodyClass;
	public final source:HxcSourceSpan;
	public final tableRequest:CSymbolRequest;
	public final entries:Array<CPreparedVirtualTableEntry>;

	public function new(input:CBodyVirtualTableInput, layout:CPreparedVirtualLayout, classValue:CPreparedBodyClass, source:HxcSourceSpan,
			tableRequest:CSymbolRequest, entries:Array<CPreparedVirtualTableEntry>) {
		this.input = input;
		this.layout = layout;
		this.classValue = classValue;
		this.source = source;
		this.tableRequest = tableRequest;
		this.entries = entries.copy();
	}

	public function ir():HxcIRVirtualTable
		return {
			id: input.id,
			layoutId: layout.id,
			classInstanceId: classValue.instanceId,
			entries: entries.map(entry -> entry.ir()),
			source: source
		};
}

/** Complete typed dispatch plan before global symbol finalization. */
class CPreparedBodyDispatch {
	public final graph:CBodyDispatchGraph;
	public final layouts:Array<CPreparedVirtualLayout>;
	public final slots:Array<CPreparedVirtualSlot>;
	public final tables:Array<CPreparedVirtualTable>;
	public final thunks:Array<CPreparedVirtualThunk>;

	final slotsByMethodId:Map<String, CPreparedVirtualSlot>;
	final tablesByInstanceAndLayout:Map<String, CPreparedVirtualTable>;

	public function new(graph:CBodyDispatchGraph, layouts:Array<CPreparedVirtualLayout>, slots:Array<CPreparedVirtualSlot>,
			tables:Array<CPreparedVirtualTable>, thunks:Array<CPreparedVirtualThunk>, slotsByMethodId:Map<String, CPreparedVirtualSlot>,
			tablesByInstanceAndLayout:Map<String, CPreparedVirtualTable>) {
		this.graph = graph;
		this.layouts = layouts.copy();
		this.slots = slots.copy();
		this.tables = tables.copy();
		this.thunks = thunks.copy();
		this.slotsByMethodId = slotsByMethodId;
		this.tablesByInstanceAndLayout = tablesByInstanceAndLayout;
	}

	public function slotForMethodId(methodId:String):Null<CPreparedVirtualSlot>
		return slotsByMethodId.get(methodId);

	/** Find the slot that the call plan selected for one exact call. */
	public function slotById(id:String):Null<CPreparedVirtualSlot> {
		for (slot in slots)
			if (slot.input.id == id)
				return slot;
		return null;
	}

	public function slotForInterface(interfaceInstanceId:String, fieldName:String):Null<CPreparedVirtualSlot> {
		for (slot in slots)
			if (slot.ownerInstanceId() == interfaceInstanceId && slot.input.field.name == fieldName)
				return slot;
		return null;
	}

	public function tableForInstance(instanceId:String):Null<CPreparedVirtualTable>
		return tablesByInstanceAndLayout.get(tableLookupKey(instanceId, null));

	public function tableForInterface(classInstanceId:String, interfaceInstanceId:String):Null<CPreparedVirtualTable>
		return tablesByInstanceAndLayout.get(tableLookupKey(classInstanceId, interfaceInstanceId));

	/**
		Give every direct interface value a concrete object/table pair layout.

		A class can remain reachable only as another field's declared type. Its own
		interface-valued field still needs a complete C value type even when no
		constructor, implementation, method call, or dispatch table is reachable.
		Such a value-only layout has no slots and emits only the pair definition plus
		an incomplete table declaration; a real interface dispatch layout continues
		to own all callable slots and concrete tables.
	**/
	public function completeInterfaceValueLayouts(interfaces:Array<CPreparedBodyInterface>, context:CompilationContext):Void {
		final represented:Map<String, Bool> = [];
		for (layout in layouts)
			if (layout.rootInterface != null)
				represented.set(layout.rootInterface.instanceId, true);
		for (value in interfaces) {
			if (represented.exists(value.instanceId))
				continue;
			final id = "interface.value-layout." + value.digest;
			final tagRequest = new CSymbolRequest(CSKType, ["compiler", "interface-dispatch", value.haxePath, "table-layout"], CNSTag("translation-unit"),
				CSVInternal);
			final valueTagRequest = new CSymbolRequest(CSKType, ["compiler", "interface-dispatch", value.haxePath, "value"], CNSTag("translation-unit"),
				CSVInternal);
			final objectMemberRequest = new CSymbolRequest(CSKField, ["compiler", "interface-dispatch", value.haxePath, "value", "object"],
				CNSMember('interface-value:$id'), CSVInternal, "object", [], [], 0);
			final tableMemberRequest = new CSymbolRequest(CSKField, ["compiler", "interface-dispatch", value.haxePath, "value", "table"],
				CNSMember('interface-value:$id'), CSVInternal, "table", [], [], 1);
			context.symbols.register(tagRequest);
			context.symbols.register(valueTagRequest);
			context.symbols.register(objectMemberRequest);
			context.symbols.register(tableMemberRequest);
			layouts.push(new CPreparedVirtualLayout(id, null, value, value.source, tagRequest, valueTagRequest, objectMemberRequest, tableMemberRequest, []));
		}
		layouts.sort((left, right) -> CBodyDispatchCatalog.compareUtf8(left.id, right.id));
	}

	/**
		Pair every reachable child-interface table with the same class's parent table.

		An interface value stores only `{ object, table }`; it does not erase the
		concrete class into a universal runtime descriptor. A parent upcast
		therefore maps each reachable child table to the corresponding parent table
		for that same concrete class. The returned list is complete and stable, or
		empty when the dispatch graph cannot prove the conversion.
	**/
	public function interfaceUpcastTables(sourceInterfaceId:String, targetInterfaceId:String):Array<HxcIRInterfaceUpcastTable> {
		final pairs:Array<HxcIRInterfaceUpcastTable> = [];
		for (source in tables) {
			final sourceRoot = source.layout.rootInterface;
			if (sourceRoot == null || sourceRoot.instanceId != sourceInterfaceId)
				continue;
			final target = tableForInterface(source.classValue.instanceId, targetInterfaceId);
			if (target == null)
				return [];
			pairs.push({
				sourceTableId: source.input.id,
				targetTableId: target.input.id
			});
		}
		pairs.sort((left, right) -> CBodyDispatchCatalog.compareUtf8(left.sourceTableId, right.sourceTableId));
		return pairs;
	}

	static function tableLookupKey(classInstanceId:String, interfaceInstanceId:Null<String>):String
		return interfaceInstanceId == null ? 'class:$classInstanceId' : 'interface:$classInstanceId:$interfaceInstanceId';

	public function ir():HxcIRDispatchPlan
		return {
			layouts: layouts.map(layout -> layout.ir()),
			slots: slots.map(slot -> slot.ir()),
			tables: tables.map(table -> table.ir())
		};

	public function finalize(symbols:CSymbolRegistry):CLoweredBodyDispatch {
		final loweredSlots:Map<String, CLoweredVirtualSlot> = [];
		final slotValues:Array<CLoweredVirtualSlot> = [];
		for (slot in slots) {
			final value = new CLoweredVirtualSlot(slot, symbols.identifierFor(slot.memberRequest));
			loweredSlots.set(slot.input.id, value);
			slotValues.push(value);
		}
		final loweredLayouts:Map<String, CLoweredVirtualLayout> = [];
		final layoutValues:Array<CLoweredVirtualLayout> = [];
		for (layout in layouts) {
			final value = new CLoweredVirtualLayout(layout, symbols.identifierFor(layout.tagRequest),
				layout.valueTagRequest == null ? null : symbols.identifierFor(layout.valueTagRequest),
				layout.objectMemberRequest == null ? null : symbols.identifierFor(layout.objectMemberRequest),
				layout.tableMemberRequest == null ? null : symbols.identifierFor(layout.tableMemberRequest),
				layout.slots.map(slot -> requireLoweredSlot(loweredSlots, slot.input.id)));
			loweredLayouts.set(layout.id, value);
			layoutValues.push(value);
		}
		final loweredThunks:Map<String, CLoweredVirtualThunk> = [];
		final thunkValues:Array<CLoweredVirtualThunk> = [];
		for (thunk in thunks) {
			final value = new CLoweredVirtualThunk(thunk, symbols.identifierFor(thunk.functionRequest), symbols.identifierFor(thunk.receiverRequest),
				thunk.argumentRequests.map(request -> symbols.identifierFor(request)));
			loweredThunks.set(thunk.id, value);
			thunkValues.push(value);
		}
		final tableValues:Array<CLoweredVirtualTable> = [];
		for (table in tables) {
			final layout = loweredLayouts.get(table.layout.id);
			if (layout == null)
				throw new CBodyEmissionError("dispatch finalization lost layout `" + table.layout.id + "`");
			tableValues.push(new CLoweredVirtualTable(table, layout, symbols.identifierFor(table.tableRequest), table.entries.map(entry -> {
				slot: requireLoweredSlot(loweredSlots, entry.slot.input.id),
				implementationFunctionId: entry.implementationFunctionId,
				implementationOwner: entry.implementationOwner,
				thunk: entry.thunk == null ? null : loweredThunks.get(entry.thunk.id)
			})));
		}
		return new CLoweredBodyDispatch(this, layoutValues, slotValues, tableValues, thunkValues);
	}

	static function requireLoweredSlot(values:Map<String, CLoweredVirtualSlot>, id:String):CLoweredVirtualSlot {
		final value = values.get(id);
		if (value == null)
			throw new CBodyEmissionError('dispatch finalization lost slot `$id`');
		return value;
	}
}

class CLoweredVirtualSlot {
	public final prepared:CPreparedVirtualSlot;
	public final cMember:CIdentifier;

	public function new(prepared:CPreparedVirtualSlot, cMember:CIdentifier) {
		this.prepared = prepared;
		this.cMember = cMember;
	}
}

class CLoweredVirtualLayout {
	public final prepared:CPreparedVirtualLayout;
	public final cTag:CIdentifier;
	public final cValueTag:Null<CIdentifier>;
	public final cObjectMember:Null<CIdentifier>;
	public final cTableMember:Null<CIdentifier>;
	public final slots:Array<CLoweredVirtualSlot>;

	public function new(prepared:CPreparedVirtualLayout, cTag:CIdentifier, cValueTag:Null<CIdentifier>, cObjectMember:Null<CIdentifier>,
			cTableMember:Null<CIdentifier>, slots:Array<CLoweredVirtualSlot>) {
		this.prepared = prepared;
		this.cTag = cTag;
		this.cValueTag = cValueTag;
		this.cObjectMember = cObjectMember;
		this.cTableMember = cTableMember;
		this.slots = slots.copy();
	}
}

class CLoweredVirtualThunk {
	public final prepared:CPreparedVirtualThunk;
	public final cName:CIdentifier;
	public final receiverName:CIdentifier;
	public final argumentNames:Array<CIdentifier>;

	public function new(prepared:CPreparedVirtualThunk, cName:CIdentifier, receiverName:CIdentifier, argumentNames:Array<CIdentifier>) {
		this.prepared = prepared;
		this.cName = cName;
		this.receiverName = receiverName;
		this.argumentNames = argumentNames.copy();
	}
}

typedef CLoweredVirtualTableEntry = {
	final slot:CLoweredVirtualSlot;
	final implementationFunctionId:Null<String>;
	final implementationOwner:Null<CPreparedBodyClass>;
	final thunk:Null<CLoweredVirtualThunk>;
}

class CLoweredVirtualTable {
	public final prepared:CPreparedVirtualTable;
	public final layout:CLoweredVirtualLayout;
	public final cName:CIdentifier;
	public final entries:Array<CLoweredVirtualTableEntry>;

	public function new(prepared:CPreparedVirtualTable, layout:CLoweredVirtualLayout, cName:CIdentifier, entries:Array<CLoweredVirtualTableEntry>) {
		this.prepared = prepared;
		this.layout = layout;
		this.cName = cName;
		this.entries = entries.copy();
	}
}

/** Finalized identifiers plus exact semantic dispatch facts for C emission/reporting. */
class CLoweredBodyDispatch {
	public final prepared:CPreparedBodyDispatch;
	public final layouts:Array<CLoweredVirtualLayout>;
	public final slots:Array<CLoweredVirtualSlot>;
	public final tables:Array<CLoweredVirtualTable>;
	public final thunks:Array<CLoweredVirtualThunk>;

	public function new(prepared:CPreparedBodyDispatch, layouts:Array<CLoweredVirtualLayout>, slots:Array<CLoweredVirtualSlot>,
			tables:Array<CLoweredVirtualTable>, thunks:Array<CLoweredVirtualThunk>) {
		this.prepared = prepared;
		this.layouts = layouts.copy();
		this.slots = slots.copy();
		this.tables = tables.copy();
		this.thunks = thunks.copy();
	}
}

/** Maps selected source signatures into exact HxcIR/C representations. */
class CBodyDispatchPreparer {
	final context:CompilationContext;
	final graph:CBodyDispatchGraph;
	final aggregates:CBodyAggregateRegistry;

	public function new(context:CompilationContext, graph:CBodyDispatchGraph, aggregates:CBodyAggregateRegistry) {
		this.context = context;
		this.graph = graph;
		this.aggregates = aggregates;
	}

	public function prepare():CPreparedBodyDispatch {
		final slots:Array<CPreparedVirtualSlot> = [];
		final slotsById:Map<String, CPreparedVirtualSlot> = [];
		final slotsByMethodId:Map<String, CPreparedVirtualSlot> = [];
		final layoutInputs:Map<String, Array<CPreparedVirtualSlot>> = [];
		for (input in graph.slots) {
			if (input.field.params.length != 0)
				unsupportedAt(input.field.pos, input.sourcePath, "virtual-slot-generic-requires-specialization:" + input.id);
			if (input.field.overloads.get().length != 0)
				unsupportedAt(input.field.pos, input.sourcePath, "virtual-slot-overloads-not-admitted:" + input.id);
			final signature = functionSignature(TypeTools.applyTypeParameters(input.field.type, input.owner.get().params, input.ownerArguments),
				input.field.pos, input.sourcePath, "virtual-slot:" + input.id);
			final ownerClass = input.owner.get()
				.isInterface ? null : requireClass(input.owner, input.ownerArguments, input.field.pos, input.sourcePath, "virtual-slot:"
					+ input.id
					+ ":owner");
			final ownerInterface = input.owner.get()
				.isInterface ? requireInterface(input.owner, input.field.pos, input.sourcePath, "interface-slot:" + input.id + ":owner") : null;
			final parameterTypes:Array<CBodyValueType> = [];
			for (index => argument in signature.arguments) {
				if (argument.opt)
					unsupportedAt(input.field.pos, input.sourcePath, "virtual-slot:" + input.id + ":optional-argument:" + index);
				final mapping = valueType(argument.t, input.owner, input.field.pos, input.sourcePath, "virtual-slot:" + input.id + ":argument:" + index);
				if (mapping.irType == IRTVoid)
					unsupportedAt(input.field.pos, input.sourcePath, "virtual-slot:" + input.id + ":Void-argument:" + index);
				if (mapping.spanElement() != null)
					unsupportedAt(input.field.pos, input.sourcePath, "virtual-slot:" + input.id + ":borrowed-span-argument:" + index);
				parameterTypes.push(mapping);
			}
			final returnType = valueType(signature.result, input.owner, input.field.pos, input.sourcePath, "virtual-slot:" + input.id + ":return");
			if (returnType.spanElement() != null)
				unsupportedAt(input.field.pos, input.sourcePath, "virtual-slot:" + input.id + ":borrowed-span-return");
			var layoutSlots = layoutInputs.get(input.layoutId);
			if (layoutSlots == null) {
				layoutSlots = [];
				layoutInputs.set(input.layoutId, layoutSlots);
			}
			final memberRequest = new CSymbolRequest(CSKField, ["compiler", "virtual-dispatch", input.layoutId, input.id], CNSMember(input.layoutId),
				CSVInternal, null, [], [], layoutSlots.length);
			context.symbols.register(memberRequest);
			final slot = new CPreparedVirtualSlot(input, ownerClass, ownerInterface, parameterTypes, returnType, memberRequest);
			layoutSlots.push(slot);
			slots.push(slot);
			slotsById.set(input.id, slot);
			final ownerMethodId = CBodyLowering.methodId(input.owner.get().pack.concat([input.owner.get().name]).join("."), input.field.name);
			if (input.ownerArguments.length == 0)
				slotsByMethodId.set(ownerMethodId, slot);
			for (implementationId in input.implementationIds.keys())
				slotsByMethodId.set(implementationId, slot);
		}
		final layouts:Array<CPreparedVirtualLayout> = [];
		final layoutsById:Map<String, CPreparedVirtualLayout> = [];
		final layoutIds = [for (id in layoutInputs.keys()) id];
		layoutIds.sort(CBodyDispatchCatalog.compareUtf8);
		for (id in layoutIds) {
			final rawSlot = firstRawSlot(id);
			final rootClass = rawSlot.rootClass.get()
				.isInterface ? null : requireClass(rawSlot.rootClass, rawSlot.rootArguments, rawSlot.rootClass.get().pos, rawSlot.sourcePath,
					'virtual-layout:$id:root');
			final rootInterface = rawSlot.rootClass.get()
				.isInterface ? requireInterface(rawSlot.rootClass, rawSlot.rootClass.get().pos, rawSlot.sourcePath, 'interface-layout:$id:root') : null;
			final source = HaxeSourceSpan.fromPosition(rawSlot.rootClass.get().pos, rawSlot.sourcePath);
			final rootPath = rootClass == null ?rootInterface == null ? throw new CBodyEmissionError('dispatch layout `$id` lost its root'):rootInterface.haxePath : rootClass.haxePath;
			final tagPath = [
				"compiler",
				rootInterface == null ? "virtual-dispatch" : "interface-dispatch",
				rootPath,
				"table-layout"
			];
			if (rootClass != null && rootClass.typeArguments.length != 0)
				tagPath.push(rootClass.instanceId);
			final tagRequest = new CSymbolRequest(CSKType, tagPath, CNSTag("translation-unit"), CSVInternal);
			context.symbols.register(tagRequest);
			var valueTagRequest:Null<CSymbolRequest> = null;
			var objectMemberRequest:Null<CSymbolRequest> = null;
			var tableMemberRequest:Null<CSymbolRequest> = null;
			if (rootInterface != null) {
				valueTagRequest = new CSymbolRequest(CSKType, ["compiler", "interface-dispatch", rootPath, "value"], CNSTag("translation-unit"), CSVInternal);
				objectMemberRequest = new CSymbolRequest(CSKField, ["compiler", "interface-dispatch", rootPath, "value", "object"],
					CNSMember('interface-value:$id'), CSVInternal, "object", [], [], 0);
				tableMemberRequest = new CSymbolRequest(CSKField, ["compiler", "interface-dispatch", rootPath, "value", "table"],
					CNSMember('interface-value:$id'), CSVInternal, "table", [], [], 1);
				context.symbols.register(valueTagRequest);
				context.symbols.register(objectMemberRequest);
				context.symbols.register(tableMemberRequest);
			}
			final layoutSlots = layoutInputs.get(id);
			if (layoutSlots == null)
				throw new CBodyEmissionError('dispatch preparation lost slots for layout `$id`');
			final layout = new CPreparedVirtualLayout(id, rootClass, rootInterface, source, tagRequest, valueTagRequest, objectMemberRequest,
				tableMemberRequest, layoutSlots);
			if (rootClass != null)
				aggregates.requireVirtualHeader(rootClass, id);
			layouts.push(layout);
			layoutsById.set(id, layout);
		}

		final thunks:Array<CPreparedVirtualThunk> = [];
		final thunksById:Map<String, CPreparedVirtualThunk> = [];
		function requireThunk(slot:CPreparedVirtualSlot, implementationId:Null<String>, owner:CPreparedBodyClass, objectSlot:Null<CPreparedVirtualSlot>,
				bodyReturnsSubclass:Bool):CPreparedVirtualThunk {
			final targetName = objectSlot == null ? implementationId : objectSlot.input.id;
			if (targetName == null)
				throw new CBodyEmissionError("adapter for `" + slot.input.id + "` has neither a body nor a class slot");
			final id = "thunk." + slot.input.id + "." + targetName;
			final existing = thunksById.get(id);
			if (existing != null)
				return existing;
			final created = prepareThunk(id, slot, targetName, implementationId, owner, objectSlot,
				objectSlot == null ? bodyReturnsSubclass : typeKey(objectSlot.returnType.irType) != typeKey(slot.returnType.irType));
			thunksById.set(id, created);
			thunks.push(created);
			return created;
		}
		final tables:Array<CPreparedVirtualTable> = [];
		final tablesByInstanceAndLayout:Map<String, CPreparedVirtualTable> = [];
		for (input in graph.tables) {
			final layout = layoutsById.get(input.layoutId);
			if (layout == null)
				throw new CBodyEmissionError("dispatch table `" + input.id + "` refers to unknown layout `" + input.layoutId + "`");
			final classValue = requireClass(input.classReference, input.classArguments, input.classReference.get().pos, input.sourcePath,
				"virtual-table:" + input.id + ":class");
			final tablePath = layout.isInterface() ? ["compiler", "interface-dispatch", classValue.haxePath, layout.id] : ["compiler", "virtual-dispatch", classValue.haxePath];
			if (input.classArguments.length != 0)
				tablePath.push(classValue.instanceId);
			final tableRequest = new CSymbolRequest(layout.isInterface() ? CSKInterfaceTable : CSKVTable, tablePath, CNSOrdinary("translation-unit"),
				CSVInternal);
			context.symbols.register(tableRequest);
			final entries:Array<CPreparedVirtualTableEntry> = [];
			for (entryInput in input.entries) {
				final slot = slotsById.get(entryInput.slotId);
				if (slot == null)
					throw new CBodyEmissionError("dispatch table `" + input.id + "` refers to unknown slot `" + entryInput.slotId + "`");
				final objectSlotId = entryInput.objectSlotId;
				final objectSlot = objectSlotId == null ? null : slotsById.get(objectSlotId);
				if (objectSlotId != null && objectSlot == null)
					throw new CBodyEmissionError("dispatch table `" + input.id + "` lost the class slot `" + objectSlotId + "`");
				if (entryInput.implementation == null) {
					if (objectSlot != null) {
						final objectOwner = objectSlot.ownerClass;
						if (objectOwner == null)
							throw new CBodyEmissionError("dispatch table `" + input.id + "` reads its object through an interface slot");
						entries.push(new CPreparedVirtualTableEntry(slot, null, null, requireThunk(slot, null, objectOwner, objectSlot, false)));
						continue;
					}
					if (entryInput.required)
						unsupportedAt(input.classReference.get().pos, input.sourcePath,
							"virtual-implementation-without-body:slot="
							+ entryInput.slotId
							+ ":class="
							+ input.classReference.get().pack.concat([input.classReference.get().name]).join("."));
					entries.push(new CPreparedVirtualTableEntry(slot, null, null, null));
					continue;
				}
				final implementation = entryInput.implementation;
				final implementationOwnerReference = implementation.instanceOwner;
				if (implementationOwnerReference == null)
					throw new CBodyEmissionError("virtual implementation `" + CBodyLowering.functionInputId(implementation) + "` lost its instance owner");
				final specialization = implementation.specialization;
				final ownerArguments = specialization == null ? [] : specialization.ownerArguments.map(argument -> argument.type);
				final implementationOwner = requireClass(implementationOwnerReference, ownerArguments, implementation.expression.pos,
					implementation.sourcePath, "virtual-implementation:" + CBodyLowering.functionInputId(implementation) + ":owner");
				final bodyReturnsSubclass = validateImplementation(slot, implementation, implementationOwnerReference);
				final implementationId = CBodyLowering.functionInputId(implementation);
				var thunk:Null<CPreparedVirtualThunk> = null;
				if (slot.isInterface() || slot.ownerClass == null || implementationOwner.instanceId != slot.ownerClass.instanceId) {
					thunk = requireThunk(slot, implementationId, implementationOwner, objectSlot, bodyReturnsSubclass);
				}
				entries.push(new CPreparedVirtualTableEntry(slot, implementationId, implementationOwner, thunk));
			}
			final table = new CPreparedVirtualTable(input, layout, classValue, HaxeSourceSpan.fromPosition(input.classReference.get().pos, input.sourcePath),
				tableRequest, entries);
			tables.push(table);
			final lookupKey = layout.isInterface() ? ("interface:" + classValue.instanceId + ":" + layout.rootInstanceId()) : "class:" + classValue.instanceId;
			tablesByInstanceAndLayout.set(lookupKey, table);
		}
		thunks.sort((left, right) -> CBodyDispatchCatalog.compareUtf8(left.id, right.id));
		return new CPreparedBodyDispatch(graph, layouts, slots, tables, thunks, slotsByMethodId, tablesByInstanceAndLayout);
	}

	/** Compare one method with its slot; tell whether it returns a subclass of the slot result. */
	function validateImplementation(slot:CPreparedVirtualSlot, input:CBodyFunctionInput, owner:Ref<ClassType>):Bool {
		final specialization = input.specialization;
		final methodType = specialization == null ? input.fieldType : specialization.apply(input.fieldType);
		final signature = functionSignature(methodType, input.expression.pos, input.sourcePath,
			"virtual-implementation:" + CBodyLowering.functionInputId(input));
		if (signature.arguments.length != slot.parameters.length) {
			unsupportedAt(input.expression.pos, input.sourcePath,
				"virtual-override-representation-mismatch:slot="
				+ slot.input.id
				+ ":implementation="
				+ CBodyLowering.functionInputId(input)
				+ ":argument-count="
				+ signature.arguments.length
				+ ":expected="
				+ slot.parameters.length);
		}
		for (index in 0...signature.arguments.length) {
			final argument = signature.arguments[index];
			if (argument.opt)
				unsupportedAt(input.expression.pos, input.sourcePath,
					"virtual-override-representation-mismatch:slot="
					+ slot.input.id
					+ ":implementation="
					+ CBodyLowering.functionInputId(input)
					+ ":optional-argument:"
					+ index);
			final actual = valueType(argument.t, owner, input.expression.pos, input.sourcePath,
				"virtual-implementation:"
				+ CBodyLowering.functionInputId(input)
				+ ":argument:"
				+ index);
			final expected = slot.parameters[index];
			if (typeKey(actual.irType) != typeKey(expected.irType)) {
				unsupportedAt(input.expression.pos, input.sourcePath,
					"virtual-override-representation-mismatch:slot="
					+ slot.input.id
					+ ":implementation="
					+ CBodyLowering.functionInputId(input)
					+ ":argument="
					+ index
					+ ":expected="
					+ typeKey(expected.irType)
					+ ":actual="
					+ typeKey(actual.irType));
			}
		}
		final actualReturn = valueType(signature.result, owner, input.expression.pos, input.sourcePath,
			"virtual-implementation:" + CBodyLowering.functionInputId(input) + ":return");
		if (typeKey(actualReturn.irType) == typeKey(slot.returnType.irType))
			return false;
		if (!returnsSubclass(actualReturn.classValue(), slot.returnType.classValue())) {
			unsupportedAt(input.expression.pos, input.sourcePath,
				"virtual-override-representation-mismatch:slot="
				+ slot.input.id
				+ ":implementation="
				+ CBodyLowering.functionInputId(input)
				+ ":return:expected="
				+ typeKey(slot.returnType.irType)
				+ ":actual="
				+ typeKey(actualReturn.irType));
		}
		return true;
	}

	/** Tell whether an adapter can return this object as the class of the slot. */
	static function returnsSubclass(actual:Null<CPreparedBodyClass>, expected:Null<CPreparedBodyClass>):Bool {
		var current = actual;
		while (current != null && expected != null) {
			if (current.instanceId == expected.instanceId)
				return true;
			current = current.base;
		}
		return false;
	}

	function prepareThunk(id:String, slot:CPreparedVirtualSlot, targetName:String, implementationId:Null<String>, implementationOwner:CPreparedBodyClass,
			objectSlot:Null<CPreparedVirtualSlot>, returnsSubclass:Bool):CPreparedVirtualThunk {
		final signature = [
			slot.isInterface() ? ("interface-object:" + slot.ownerInstanceId()) : typeKey(IRTPointer(IRTInstance(slot.ownerInstanceId()), true))
		].concat(slot.parameters.map(value -> typeKey(value.irType)));
		final functionRequest = new CSymbolRequest(CSKMethod, ["compiler", "virtual-dispatch", "thunk", slot.input.id, targetName],
			CNSOrdinary("translation-unit"), CSVInternal, null, signature);
		context.symbols.register(functionRequest);
		final receiverRequest = new CSymbolRequest(CSKLocal, ["compiler", "virtual-dispatch", "thunk", slot.input.id, targetName, "receiver"],
			CNSOrdinary(functionRequest.stableKey()), CSVInternal, null, [], [], 0);
		context.symbols.register(receiverRequest);
		final argumentRequests:Array<CSymbolRequest> = [];
		for (index in 0...slot.parameters.length) {
			final request = new CSymbolRequest(CSKLocal, [
				"compiler",
				"virtual-dispatch",
				"thunk",
				slot.input.id,
				targetName,
				'argument-$index'
			], CNSOrdinary(functionRequest.stableKey()), CSVInternal, null, [], [], index + 1);
			context.symbols.register(request);
			argumentRequests.push(request);
		}
		return new CPreparedVirtualThunk(id, slot, implementationId, implementationOwner, objectSlot, returnsSubclass, functionRequest, receiverRequest,
			argumentRequests);
	}

	function firstRawSlot(layoutId:String):CBodyVirtualSlotInput {
		for (slot in graph.slots) {
			if (slot.layoutId == layoutId)
				return slot;
		}
		throw new CBodyEmissionError('dispatch preparation lost raw layout `$layoutId`');
	}

	function requireClass(reference:Ref<ClassType>, arguments:Array<Type>, position:Position, sourcePath:String, node:String):CPreparedBodyClass {
		final mapping = valueType(TInst(reference, arguments), reference, position, sourcePath, node);
		final value = mapping.classValue();
		if (value == null)
			return unsupportedAt(position, sourcePath, '$node:not-concrete-class');
		return value;
	}

	function requireInterface(reference:Ref<ClassType>, position:Position, sourcePath:String, node:String):CPreparedBodyInterface
		return aggregates.requireInterface(reference, [], position, sourcePath,
			(failurePosition, failureNode) -> unsupportedAt(failurePosition, sourcePath, failureNode), node);

	function valueType(type:Type, owner:Ref<ClassType>, position:Position, sourcePath:String, node:String):CBodyValueType
		return aggregates.valueType(type, position, owner.get().module, sourcePath,
			(failurePosition, failureNode) -> unsupportedAt(failurePosition, sourcePath, failureNode), node);

	function functionSignature(type:Type, position:Position, sourcePath:String, node:String):{arguments:Array<{name:String, opt:Bool, t:Type}>, result:Type} {
		return switch TypeTools.follow(type) {
			case TFun(arguments, result): {arguments: arguments, result: result};
			case _: unsupportedAt(position, sourcePath, '$node:not-function-type');
		};
	}

	function unsupportedAt<T>(position:Position, sourcePath:String, node:String):T {
		final source = HaxeSourceSpan.fromPosition(position, sourcePath);
		throw new CBodyLoweringError(HxcIRDiagnostic.unsupportedTypedAstNode(Std.string(context.profile), node, "virtual slot representation validation",
			source), position);
	}

	public static function typeKey(type:HxcIRTypeRef):String {
		return switch type {
			case IRTBool: "bool";
			case IRTInt(width, signed): "" + (signed ? "i" : "u") + width;
			case IRTAbiInteger(kind): "abi:" + Std.string(kind);
			case IRTFloat(width): 'f$width';
			case IRTAtomic(element): "atomic<" + typeKey(element) + ">";
			case IRTString: "string";
			case IRTManagedString: "managed-string";
			case IRTCString: "cstring-borrowed-literal";
			case IRTCallScopedCString: "cstring-call-borrow";
			case IRTMutableCStringBuffer: "mutable-cstring-buffer-call-borrow";
			case IRTVoid: "void";
			case IRTInstance(instanceId): 'instance:$instanceId';
			case IRTPointer(pointee, nullable): "pointer:" + (nullable ? "nullable" : "nonnull") + ":" + typeKey(pointee);
			case IRTNullable(value, representation): "nullable:" + Std.string(representation) + ":" + typeKey(value);
			case IRTFunction(parameters, result): "function:(" + parameters.map(typeKey).join(",") + ")->" + typeKey(result);
			case IRTFixedArray(element, length, witnessId): "fixed-array:" + length + ":" + witnessId + ":" + typeKey(element);
			case IRTSpan(element, mutable): "span:" + (mutable ? "mutable" : "const") + ":" + typeKey(element);
			case IRTDynamic: "dynamic";
		};
	}
}
#else
class CBodyDispatch {
	public function new() {}
}
#end
