package reflaxe.c.lowering;

#if (macro || reflaxe_runtime)
import haxe.crypto.Sha256;
import haxe.io.Bytes;
import haxe.macro.Context;
import haxe.macro.Expr.Position;
import haxe.macro.Type;
import haxe.macro.TypeTools;
import haxe.macro.TypedExprTools;
import reflaxe.c.CPhaseTiming;
import reflaxe.c.CompilationContext;
import reflaxe.c.ast.CAST.CIdentifier;
import reflaxe.c.ir.HxcIR;
import reflaxe.c.ir.HxcSourceSpan;
import reflaxe.c.lowering.CBodyAggregate.CBodyValueType;
import reflaxe.c.lowering.CBodyInterface.CPreparedBodyInterface;
import reflaxe.c.lowering.CGenericSpecialization.CGenericTypeArgument;
import reflaxe.c.lowering.CGenericSpecialization.CGenericTypeCanonicalizer;
import reflaxe.c.lowering.CGenericSpecializationContract;
import reflaxe.c.naming.CSymbolRegistry;
import reflaxe.c.naming.CSymbolRequest;

/** Module anchor for concrete private Haxe-class instance layouts. */
class CBodyClass {
	private function new() {}
}

typedef CBodyClassValueResolver = (type:Type, position:Position, ownerModule:String, sourcePath:String, fail:(Position, String) -> Void,
	node:String) -> CBodyValueType;

/**
	One reachable concrete class that can inhabit one interface value.

	The dispatch planner already proves this pair when it builds the interface
	table. Reusing that proof lets the lifetime planner make the concrete object
	collector-owned without rediscovering Haxe's implementation hierarchy or
	guessing from matching method names.
**/
class CBodyInterfaceImplementation {
	/** The interface value whose table preserves the exact dispatch contract. */
	public final interfaceValue:CPreparedBodyInterface;

	/** The concrete class whose object pointer can be stored beside that table. */
	public final classValue:CPreparedBodyClass;

	/** Records one dispatch-proven pair without deciding its storage lifetime. */
	public function new(interfaceValue:CPreparedBodyInterface, classValue:CPreparedBodyClass) {
		this.interfaceValue = interfaceValue;
		this.classValue = classValue;
	}
}

/**
 * One source-order storage field owned by a single class declaration.
 *
 * `mutable` describes the physical value after Haxe has approved an access; it
 * does not repeat Haxe's public getter/setter policy. For example,
 * `value(default, null)` has no public setter, but its declaring class may
 * still change the stored value. A `final` field is the distinct case whose
 * completed value cannot change.
 */
class CPreparedBodyClassField {
	public final name:String;

	/**
	 * The finalized storage representation for this Haxe field.
	 *
	 * Preparation may first select an inline owned child for `final child = new
	 * Child()`. Whole-program escape discovery can later prove that `Child` is
	 * retained through another object, at which point this field becomes a typed
	 * managed pointer before HxcIR declarations are built. No emitted declaration
	 * observes the provisional form.
	 */
	public var type:CBodyValueType;

	public final mutable:Bool;
	public final source:HxcSourceSpan;
	public final request:CSymbolRequest;

	public function new(name:String, type:CBodyValueType, mutable:Bool, source:HxcSourceSpan, request:CSymbolRequest) {
		this.name = name;
		this.type = type;
		this.mutable = mutable;
		this.source = source;
		this.request = request;
	}
}

/** One closed nominal class after recursive layout discovery. */
class CPreparedBodyClass {
	public final semanticKey:String;
	public final digest:String;
	public final declarationId:String;
	public final instanceId:String;
	public final haxePath:String;
	public final displayName:String;
	public final typeArguments:Array<CGenericTypeArgument>;
	public final ownerModule:String;
	public final source:HxcSourceSpan;
	public final typeRequest:CSymbolRequest;
	public final fields:Array<CPreparedBodyClassField> = [];

	/**
		Every instance member that this class declares itself, methods included.

		`fields` lists only stored values, and a method that nothing calls has no
		prepared function. A Dynamic receiver needs to know that such a member
		exists, so that the compiler does not treat it as missing.
	**/
	public final declaredMembers:Array<String> = [];

	public var base:Null<CPreparedBodyClass> = null;
	public var baseMemberRequest:Null<CSymbolRequest> = null;
	public var dispatchLayoutId:Null<String> = null;
	public var dispatchHeaderRequest:Null<CSymbolRequest> = null;
	public var emptyAnchorRequest:Null<CSymbolRequest> = null;

	/** True only when a reachable escaping graph requires stable GC storage. */
	public var managedByCollector:Bool = false;

	public var descriptorRequest:Null<CSymbolRequest> = null;
	public var traceRequest:Null<CSymbolRequest> = null;
	public var finalizerRequest:Null<CSymbolRequest> = null;

	public function new(semanticKey:String, digest:String, haxePath:String, displayName:String, typeArguments:Array<CGenericTypeArgument>, ownerModule:String,
			source:HxcSourceSpan, typeRequest:CSymbolRequest) {
		this.semanticKey = semanticKey;
		this.digest = digest;
		this.declarationId = 'type.class.$digest';
		this.instanceId = 'instance.class.$digest';
		this.haxePath = haxePath;
		this.displayName = displayName;
		this.typeArguments = typeArguments.copy();
		this.ownerModule = ownerModule;
		this.source = source;
		this.typeRequest = typeRequest;
	}

	public function declaration():HxcIRTypeDeclaration {
		return {
			id: declarationId,
			displayName: displayName,
			kind: IRTKClass({
				baseInstanceId: base == null ? null : base.instanceId,
				fields: fields.map(field -> {
					name: field.name,
					type: field.type.irType,
					mutable: field.mutable,
					source: field.source
				}),
				header: switch [managedByCollector, dispatchLayoutId] {
					case [true, null]: IRCHRuntime("gc");
					case [true, layoutId]: IRCHRuntimeVirtual("gc", layoutId);
					case [false, null]: IRCHNone;
					case [false, layoutId]: IRCHVirtual(layoutId);
				}
			}),
			source: source
		};
	}

	public function instance():HxcIRTypeInstance {
		return {
			id: instanceId,
			declarationId: declarationId,
			arguments: [],
			representation: managedByCollector ? IRRManaged("gc") : IRRDirect,
			source: source
		};
	}

	public function field(name:String):Null<CPreparedBodyClassField> {
		for (field in fields) {
			if (field.name == name)
				return field;
		}
		return base == null ? null : base.field(name);
	}

	/** Tell whether this class or a base class declares any member with this name. */
	public function hasMember(name:String):Bool
		return declaredMembers.contains(name) || base != null && base.hasMember(name);

	public function ownsField(name:String):Bool {
		for (field in fields) {
			if (field.name == name)
				return true;
		}
		return false;
	}

	public function isDescendantOf(target:CPreparedBodyClass):Bool {
		var current:Null<CPreparedBodyClass> = this;
		while (current != null) {
			if (current.instanceId == target.instanceId)
				return true;
			current = current.base;
		}
		return false;
	}
}

class CLoweredBodyClassField {
	public final prepared:CPreparedBodyClassField;
	public final cName:CIdentifier;

	public function new(prepared:CPreparedBodyClassField, cName:CIdentifier) {
		this.prepared = prepared;
		this.cName = cName;
	}
}

/** Finalized private C names for one concrete class layout. */
class CLoweredBodyClass {
	public final prepared:CPreparedBodyClass;
	public final cTag:CIdentifier;
	public final baseMember:Null<CIdentifier>;
	public final dispatchHeader:Null<CIdentifier>;
	public final emptyAnchor:Null<CIdentifier>;
	public final fields:Array<CLoweredBodyClassField>;
	public final descriptorName:Null<CIdentifier>;
	public final traceName:Null<CIdentifier>;
	public final finalizerName:Null<CIdentifier>;

	public function new(prepared:CPreparedBodyClass, cTag:CIdentifier, baseMember:Null<CIdentifier>, dispatchHeader:Null<CIdentifier>,
			emptyAnchor:Null<CIdentifier>, fields:Array<CLoweredBodyClassField>, descriptorName:Null<CIdentifier>, traceName:Null<CIdentifier>,
			finalizerName:Null<CIdentifier>) {
		this.prepared = prepared;
		this.cTag = cTag;
		this.baseMember = baseMember;
		this.dispatchHeader = dispatchHeader;
		this.emptyAnchor = emptyAnchor;
		this.fields = fields.copy();
		this.descriptorName = descriptorName;
		this.traceName = traceName;
		this.finalizerName = finalizerName;
	}
}

/** Request-local closed nominal discovery with base-first deterministic layout order. */
class CBodyClassRegistry {
	final context:CompilationContext;
	final resolveValue:CBodyClassValueResolver;
	final bySemanticKey:Map<String, CPreparedBodyClass> = [];
	final semanticKeysByDigest:Map<String, String> = [];
	final preparing:Map<String, Bool> = [];

	public function new(context:CompilationContext, resolveValue:CBodyClassValueResolver) {
		this.context = context;
		this.resolveValue = resolveValue;
	}

	/** Count class representations prepared so far without finalizing layout order. */
	@:noCompletion
	public function preparedCount():Int
		return countValues(bySemanticKey);

	public function valueType(reference:Ref<ClassType>, parameters:Array<Type>, position:Position, ownerModule:String, ownerSourcePath:String,
			fail:(Position, String) -> Void, node:String):CBodyValueType {
		return CBodyValueType.classReference(require(reference, parameters, position, ownerModule, ownerSourcePath, fail, node));
	}

	static function countValues<T>(values:Map<String, T>):Int {
		var count = 0;
		for (_ in values)
			count++;
		return count;
	}

	public function require(reference:Ref<ClassType>, parameters:Array<Type>, position:Position, ownerModule:String, ownerSourcePath:String,
			fail:(Position, String) -> Void, node:String):CPreparedBodyClass {
		final definition = reference.get();
		final path = classPath(definition);
		if (definition.isExtern)
			return rejected(fail, position, '$node:extern-class:$path');
		if (definition.isInterface)
			return rejected(fail, position, '$node:interface-reference-requires-E3.T07:$path');
		switch definition.kind {
			case KNormal:
			case KTypeParameter(_):
				return rejected(fail, position, '$node:open-class-type-parameter:$path');
			case KExpr(_):
				return rejected(fail, position, '$node:constant-type-argument-as-value:$path');
			case _:
				return rejected(fail, position, "" + node + ":unsupported-class-kind:" + Std.string(definition.kind) + ":" + path);
		}
		if (definition.params.length != parameters.length)
			return rejected(fail, position, ""
				+ node
				+ ":class-type-argument-count:"
				+ parameters.length
				+ "-for-"
				+ definition.params.length
				+ ":"
				+ path);
		final canonicalizer = new CGenericTypeCanonicalizer(context.profile);
		final arguments:Array<CGenericTypeArgument> = [];
		for (index in 0...parameters.length)
			arguments.push(canonicalizer.normalize(parameters[index], position, fail, "" + node + ":class-type-argument:" + definition.params[index].name));
		final semanticKey = CGenericSpecializationContract.classInstanceKey(path, arguments.map(argument -> argument.key));
		final existing = bySemanticKey.get(semanticKey);
		if (existing != null)
			return existing;

		final digest = Sha256.encode(semanticKey);
		final priorKey = semanticKeysByDigest.get(digest);
		if (priorKey != null && priorKey != semanticKey) {
			throw new CBodyEmissionError('class-layout digest collision `$digest` between `$priorKey` and `$semanticKey`');
		}
		semanticKeysByDigest.set(digest, semanticKey);
		final sourcePath = definition.module == ownerModule ? ownerSourcePath : moduleSourcePath(definition.module);
		final source = HaxeSourceSpan.fromPosition(definition.pos, sourcePath);
		final argumentKeys = arguments.map(argument -> argument.key);
		final displayName = arguments.length == 0 ? path : path + "<" + arguments.map(argument -> argument.displayName).join(", ") + ">";
		final typeRequest = new CSymbolRequest(CSKType, ["compiler", "haxe-class", path], CNSTag("translation-unit"), CSVInternal, null, [], argumentKeys,
			null, path.split("."));
		context.symbols.register(typeRequest);
		final prepared = new CPreparedBodyClass(semanticKey, digest, path, displayName, arguments, definition.module, source, typeRequest);
		bySemanticKey.set(semanticKey, prepared);
		preparing.set(semanticKey, true);

		if (definition.superClass != null) {
			final superClass = definition.superClass;
			final closedBaseParameters = superClass.params.map(parameter -> TypeTools.applyTypeParameters(parameter, definition.params,
				arguments.map(argument -> argument.type)));
			final base = require(superClass.t, closedBaseParameters, definition.pos, definition.module, sourcePath, fail, '$node.base');
			if (preparing.exists(base.semanticKey))
				return rejected(fail, definition.pos, "" + node + ":cyclic-class-inheritance:" + path + "->" + base.haxePath);
			prepared.base = base;
			prepared.baseMemberRequest = new CSymbolRequest(CSKField, ["compiler", "haxe-class", path, "base"], CNSMember(prepared.declarationId),
				CSVInternal, null, [], [], 0, ["base"]);
			context.symbols.register(prepared.baseMemberRequest);
		}

		var storageOrdinal = prepared.base == null ? 0 : 1;
		for (field in definition.fields.get()) {
			prepared.declaredMembers.push(field.name);
			switch field.kind {
				case FMethod(MethDynamic):
					return rejected(fail, field.pos, "" + node + ":dynamic-instance-method-requires-E3.T08:" + field.name);
				case FMethod(_):
					continue;
				case FVar(read, write):
					if (!hasDirectStorage(read, write))
						continue;
			}
			if (field.isExtern || field.isAbstract || field.params.length != 0)
				return rejected(fail, field.pos, "" + node + ":unsupported-instance-field:" + field.name);
			if (prepared.base != null && prepared.base.field(field.name) != null)
				return rejected(fail, field.pos, "" + node + ":inherited-storage-field-shadowing:" + field.name);
			/*
				Haxe has already rejected writes made from the wrong source context.
				The C representation therefore records whether the storage can ever
				change, not whether arbitrary callers have public setter access.

				In particular, the `null` write accessor in
				`var position(default, null)` means "only this class may write." It
				does not make `position` a final value. `ClassField.isFinal` is the
				authoritative distinction and remains false for that property.
			 */
			final mutable = !field.isFinal;
			final closedFieldType = TypeTools.applyTypeParameters(field.type, definition.params, arguments.map(argument -> argument.type));
			final fixedArray = CBodyFixedArray.shape(closedFieldType, context.profile, field.pos, fail, "" + node + ".field:" + field.name);
			final fieldType = if (fixedArray == null) {
				final resolved = resolveValue(closedFieldType, field.pos, definition.module, sourcePath, fail, "" + node + ".field:" + field.name);
				final child = resolved.classValue();
				final initializer = child == null ? null : fieldInitializer(definition, field, fail, "" + node + ".field:" + field.name, field.isFinal);
				if (child != null && initializer != null && initializedClassPath(initializer) == child.haxePath) {
					if (mutable)
						return rejected(fail, field.pos, "" + node + ".field:" + field.name + ":owned-class-field-must-be-final");
					if (preparing.exists(child.semanticKey))
						return rejected(fail, field.pos, "" + node + ".field:" + field.name + ":cyclic-owned-class-layout:" + path + "->" + child.haxePath);
					CBodyValueType.ownedClass(child);
				} else {
					resolved;
				}
			} else {
				final initializer = fieldInitializer(definition, field, fail, "" + node + ".field:" + field.name);
				if (initializer == null)
					return rejected(fail, field.pos, "" + node + ".field:" + field.name + ":fixed-array-requires-initializer");
				final length = CBodyFixedArray.zeroLength(initializer, fixedArray.element.irType, fail, "" + node + ".field:" + field.name + ":CArray.zero");
				CBodyValueType.fixedArray(fixedArray.element, length, fixedArray.witnessId);
			};
			if (fieldType.spanElement() != null)
				return rejected(fail, field.pos, "" + node + ".field:" + field.name + ":borrowed-span-field-escape");
			if (fieldType.irType == IRTVoid)
				return rejected(fail, field.pos, "" + node + ".field:" + field.name + ":Void-not-an-object-field");
			final request = new CSymbolRequest(CSKField, ["compiler", "haxe-class", path, "field", field.name], CNSMember(prepared.declarationId),
				CSVInternal, null, [], argumentKeys, storageOrdinal++, [field.name]);
			context.symbols.register(request);
			prepared.fields.push(new CPreparedBodyClassField(field.name, fieldType, mutable, HaxeSourceSpan.fromPosition(field.pos, sourcePath), request));
		}
		preparing.remove(semanticKey);
		return prepared;
	}

	/**
		Recover one typed field-initializer assignment from the constructor.

		After dead-code elimination, Haxe moves instance field initializers into the
		constructor and clears `ClassField.expr()`. The initializer's source range is
		still inside the field declaration, which distinguishes it from an ordinary
		assignment written in the constructor body.

		A final class field may instead be assigned explicitly by its constructor.
		Haxe has already proved that constructor-only write legal and records the
		declaration as `ClassField.isFinal`. When the caller opts into that exact
		case, one direct `this.field = value` is also the field's initializer.
		Multiple assignment sites remain ambiguous and fail closed.
	**/
	static function fieldInitializer(definition:ClassType, field:ClassField, fail:(Position, String) -> Void, node:String,
			allowConstructorAssignment:Bool = false):Null<TypedExpr> {
		if (definition.constructor == null)
			return null;
		final constructorExpression = definition.constructor.get().expr();
		if (constructorExpression == null)
			return null;
		final body = switch constructorExpression.expr {
			case TFunction(fn): fn.expr;
			case _: constructorExpression;
		};
		final matches:Array<TypedExpr> = [];
		CPhaseTiming.recordBodyWalk();
		collectFieldInitializers(body, field, allowConstructorAssignment, matches);
		if (matches.length > 1)
			return rejected(fail, field.pos, "" + node + ":ambiguous-lowered-initializer:" + matches.length);
		return matches.length == 1 ? matches[0] : null;
	}

	static function collectFieldInitializers(expression:TypedExpr, field:ClassField, allowConstructorAssignment:Bool, matches:Array<TypedExpr>):Void {
		CPhaseTiming.recordNodeVisit();
		switch expression.expr {
			case TBinop(OpAssign, left, right):
				switch left.expr {
					case TField({expr: TConst(TThis)}, FInstance(_, _, fieldReference))
						if (fieldReference.get().name == field.name
							&& (positionInside(right.pos, field.pos) || allowConstructorAssignment)):
						matches.push(right);
					case _:
				}
			case TFunction(_):
				return;
			case _:
		}
		TypedExprTools.iter(expression, child -> collectFieldInitializers(child, field, allowConstructorAssignment, matches));
	}

	static function initializedClassPath(expression:TypedExpr):Null<String> {
		return switch expression.expr {
			case TNew(reference, _, _):
				final value = reference.get();
				value.pack.concat([value.name]).join(".");
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): initializedClassPath(inner);
			case _: null;
		};
	}

	static function positionInside(inner:Position, outer:Position):Bool {
		final innerInfo = Context.getPosInfos(inner);
		final outerInfo = Context.getPosInfos(outer);
		return innerInfo.file == outerInfo.file && innerInfo.min >= outerInfo.min && innerInfo.max <= outerInfo.max;
	}

	/** Select one program-local vtable pointer on the hierarchy root only. */
	public function requireVirtualHeader(root:CPreparedBodyClass, layoutId:String):Void {
		if (root.base != null)
			throw new CBodyEmissionError("virtual layout `" + layoutId + "` selected non-root class `" + root.haxePath + "`");
		if (root.dispatchLayoutId != null && root.dispatchLayoutId != layoutId) {
			throw new CBodyEmissionError("class `" + root.haxePath + "` received conflicting virtual layouts `" + root.dispatchLayoutId + "` and `"
				+ layoutId + "`");
		}
		root.dispatchLayoutId = layoutId;
		if (root.dispatchHeaderRequest == null) {
			root.dispatchHeaderRequest = new CSymbolRequest(CSKField, ["compiler", "haxe-class", root.haxePath, "virtual-table"],
				CNSMember(root.declarationId), CSVInternal, null, [], [], 0, ["vtable"]);
			context.symbols.register(root.dispatchHeaderRequest);
		}
	}

	/** Register strict-C empty anchors only after selective headers are known. */
	public function completeLayouts():Void {
		for (prepared in canonicalClasses()) {
			if (prepared.base == null
				&& prepared.fields.length == 0
				&& prepared.dispatchHeaderRequest == null
				&& prepared.emptyAnchorRequest == null) {
				prepared.emptyAnchorRequest = new CSymbolRequest(CSKField, ["compiler", "haxe-class", prepared.haxePath, "empty-anchor"],
					CNSMember(prepared.declarationId), CSVInternal, null, [], [], 0, ["storage"]);
				context.symbols.register(prepared.emptyAnchorRequest);
			}
		}
	}

	/**
		Close the collector representation after every reachable type is known.

		An `Array<Class>`, enum case carrying a class, retained interface, or
		concrete class-reference field is an escaping graph: its pointer must remain
		stable and may point back through another managed field. Marking is a fixed
		point because a managed class can expose a second class through one of its
		fields or inheritance prefix.

		A `final child = new Child()` field starts as an inline candidate. If the
		same child class later enters a retained-reference graph, the fixed point
		replaces that candidate with a non-null managed pointer before HxcIR is
		built. This conservative baseline preserves ordinary Haxe identity and
		lifetime semantics. A later escape analysis may recover inline storage when
		it proves every retained reference stays inside the same parent lifetime.
	**/
	public function completeManagedRepresentations(arrays:Array<reflaxe.c.lowering.CBodyArray.CPreparedBodyArray>,
			enums:Array<reflaxe.c.lowering.CBodyEnum.CPreparedBodyEnumInstance>, interfaceImplementations:Array<CBodyInterfaceImplementation>):Void {
		var changed = true;
		while (changed) {
			changed = false;
			for (array in arrays)
				if (markCollectorClasses(array.element, []))
					changed = true;
			for (enumValue in enums)
				for (tagCase in enumValue.cases)
					for (payload in tagCase.payload)
						if (markCollectorClasses(payload.valueType, []))
							changed = true;
			for (value in canonicalClasses()) {
				if (value.base != null && value.base.managedByCollector && !value.managedByCollector) {
					value.managedByCollector = true;
					changed = true;
				}
				for (field in value.fields) {
					final ownedChild = field.type.ownedClassValue();
					if (ownedChild != null && ownedChild.managedByCollector) {
						// Ordinary Haxe class references remain nullable even when
						// this initializer supplies a non-null `new` value. Preserve
						// that source-visible field type while changing only storage
						// ownership from inline bytes to a traced pointer.
						field.type = CBodyValueType.classReference(ownedChild, true);
						changed = true;
					}
				}
			}
			for (value in canonicalClasses())
				for (field in value.fields) {
					// `classValue()` intentionally exposes both pointer-backed and
					// inline-owned class identities to general type consumers. This
					// loop is specifically about a retained pointer, so exclude the
					// owned form before deciding that the graph escapes.
					final retainedClass = field.type.ownedClassValue() == null ? field.type.classValue() : null;
					if (retainedClass != null) {
						// A pointer stored in an object field outlives the constructor
						// call that supplied it. Give both ends exact collector
						// lifetimes; the owner's generated trace function follows the
						// field after the constructor's temporary roots disappear.
						if (!value.managedByCollector) {
							value.managedByCollector = true;
							changed = true;
						}
						if (!retainedClass.managedByCollector) {
							retainedClass.managedByCollector = true;
							changed = true;
						}
						continue;
					}
					// A collector-managed Array or another traced value cannot remain
					// reachable only through automatic C storage. The collector does not
					// scan the native stack conservatively, so give the containing Haxe
					// object an exact descriptor and root. This is deliberately
					// conservative: a later escape analysis may recover stack storage by
					// publishing each traced field as an exact root for the full object
					// lifetime.
					if (field.type.interfaceValue() == null && containsManagedReference(field.type, [])) {
						if (!value.managedByCollector) {
							value.managedByCollector = true;
							changed = true;
						}
						continue;
					}
					final interfaceValue = field.type.interfaceValue();
					if (interfaceValue == null)
						continue;

					// An interface C value contains a pointer to its concrete object
					// plus the exact dispatch table. A field declaration alone does not
					// prove that this graph can exist: whole-program discovery can retain
					// a class only as another field's type without reaching its constructor
					// or any concrete interface implementation. Mark the owner only when a
					// reachable table proves that an object can inhabit this field.
					var matched = false;
					for (implementation in interfaceImplementations)
						if (implementation.interfaceValue.instanceId == interfaceValue.instanceId) {
							matched = true;
							if (!implementation.classValue.managedByCollector) {
								implementation.classValue.managedByCollector = true;
								changed = true;
							}
						}
					if (matched && !value.managedByCollector) {
						value.managedByCollector = true;
						changed = true;
					}
				}
			for (value in canonicalClasses()) {
				if (!value.managedByCollector)
					continue;
				if (value.base != null && !value.base.managedByCollector) {
					value.base.managedByCollector = true;
					changed = true;
				}
				for (field in value.fields) {
					// A final child with the parent's exact lifetime remains a
					// by-value C subobject. It is not a second collector allocation,
					// but references reachable through its fields still belong to
					// the parent's object graph and must participate in this fixed
					// point.
					final ownedChild = field.type.ownedClassValue();
					if (ownedChild != null) {
						if (markCollectorClassesInOwnedLayout(ownedChild, [], []))
							changed = true;
						continue;
					}
					final target = field.type.classValue();
					if (target != null && !target.managedByCollector) {
						target.managedByCollector = true;
						changed = true;
					}
				}
			}
		}
		for (value in canonicalClasses())
			for (field in value.fields) {
				final interfaceValue = field.type.interfaceValue();
				if (interfaceValue == null)
					continue;
				var matched = false;
				for (implementation in interfaceImplementations)
					if (implementation.interfaceValue.instanceId == interfaceValue.instanceId) {
						matched = true;
						if (!implementation.classValue.managedByCollector)
							throw new CBodyEmissionError("retained interface `" + interfaceValue.haxePath + "` left `" + implementation.classValue.haxePath
								+ "` outside collector ownership");
					}
				// No match means no reachable constructor can populate this field.
				// Such a declaration needs neither collector ownership nor a table.
			}
		for (value in canonicalClasses())
			if (value.managedByCollector)
				registerManagedNames(value);
	}

	/**
	 * Give every class reference crossing a function return stable storage.
	 *
	 * A caller may keep a returned object after the callee has finished. The C
	 * implementation therefore cannot return a pointer to automatic storage in
	 * the callee, even when the `new` expression first appears in a local after a
	 * validation guard. This output-inert planning step marks the concrete class,
	 * plus class references nested in admitted direct records or optionals, for
	 * collector storage before any function body chooses stack versus heap
	 * construction.
	 *
	 * The method changes only representation planning. HxcIR construction still
	 * proves allocation, constructor order, exact roots, and return behavior.
	 */
	public function requireEscapingReturnClasses(type:CBodyValueType):Void
		markCollectorClasses(type, []);

	/** Mark every class reference reachable through one finite direct value. */
	function markCollectorClasses(type:CBodyValueType, visitedEnums:Map<String, Bool>, ?visitedOwnedClasses:Map<String, Bool>):Bool {
		final ownedClasses = visitedOwnedClasses == null ? new Map<String, Bool>() : visitedOwnedClasses;
		final atomicElement = type.atomicElement();
		if (atomicElement != null)
			return markCollectorClasses(atomicElement, visitedEnums, ownedClasses);
		final ownedChild = type.ownedClassValue();
		if (ownedChild != null)
			return markCollectorClassesInOwnedLayout(ownedChild, visitedEnums, ownedClasses);
		final classValue = type.classValue();
		if (classValue != null) {
			if (classValue.managedByCollector)
				return false;
			classValue.managedByCollector = true;
			return true;
		}
		var changed = false;
		final array = type.arrayValue();
		if (array != null)
			return markCollectorClasses(array.element, visitedEnums);
		final aggregate = type.aggregateValue();
		if (aggregate != null) {
			for (field in aggregate.fields)
				if (markCollectorClasses(field.type, visitedEnums, ownedClasses))
					changed = true;
			return changed;
		}
		final optional = type.optionalValue();
		if (optional != null)
			return markCollectorClasses(optional.payload, visitedEnums, ownedClasses);
		final enumValue = type.enumValue();
		if (enumValue == null || visitedEnums.exists(enumValue.instanceId))
			return false;
		visitedEnums.set(enumValue.instanceId, true);
		for (tagCase in enumValue.cases)
			for (payload in tagCase.payload)
				if (markCollectorClasses(payload.valueType, visitedEnums, ownedClasses))
					changed = true;
		return changed;
	}

	/**
		Follow one inline-owned class without turning the child into a GC pointer.

		The parent allocation physically contains this child, so the child's own
		fields are the next part of the same finite C layout. The visited set is a
		fail-safe against a malformed by-value cycle; normal class preparation has
		already rejected layouts whose size would be recursive.
	**/
	function markCollectorClassesInOwnedLayout(value:CPreparedBodyClass, visitedEnums:Map<String, Bool>, visitedOwnedClasses:Map<String, Bool>):Bool {
		if (visitedOwnedClasses.exists(value.instanceId))
			return false;
		visitedOwnedClasses.set(value.instanceId, true);
		var changed = false;
		if (value.base != null && markCollectorClassesInOwnedLayout(value.base, visitedEnums, visitedOwnedClasses))
			changed = true;
		for (field in value.fields)
			if (markCollectorClasses(field.type, visitedEnums, visitedOwnedClasses))
				changed = true;
		return changed;
	}

	function registerManagedNames(value:CPreparedBodyClass):Void {
		if (value.descriptorRequest != null)
			return;
		final argumentKeys = value.typeArguments.map(argument -> argument.key);
		value.descriptorRequest = new CSymbolRequest(CSKTypeDescriptor, ["compiler", "gc", "class", value.haxePath, "descriptor"],
			CNSOrdinary("translation-unit"), CSVInternal, null, [], argumentKeys, 0, [value.haxePath, "descriptor"]);
		context.symbols.register(value.descriptorRequest);
		if (classNeedsTrace(value)) {
			value.traceRequest = new CSymbolRequest(CSKMethod, ["compiler", "gc", "class", value.haxePath, "trace"], CNSOrdinary("translation-unit"),
				CSVInternal, null, [], argumentKeys, 1, [value.haxePath, "trace"]);
			context.symbols.register(value.traceRequest);
		}
		if (classNeedsFinalizer(value)) {
			value.finalizerRequest = new CSymbolRequest(CSKMethod, ["compiler", "gc", "class", value.haxePath, "finalize"], CNSOrdinary("translation-unit"),
				CSVInternal, null, [], argumentKeys, 2, [value.haxePath, "finalize"]);
			context.symbols.register(value.finalizerRequest);
		}
	}

	static function classNeedsTrace(value:CPreparedBodyClass, ?visited:Map<String, Bool>):Bool {
		final seen = visited == null ? new Map<String, Bool>() : visited;
		if (seen.exists(value.instanceId))
			return false;
		seen.set(value.instanceId, true);
		if (value.base != null && classNeedsTrace(value.base, seen))
			return true;
		for (field in value.fields) {
			final ownedChild = field.type.ownedClassValue();
			if (ownedChild != null ? classNeedsTrace(ownedChild, seen) : containsManagedReference(field.type, []))
				return true;
		}
		return false;
	}

	static function classNeedsFinalizer(value:CPreparedBodyClass, ?visited:Map<String, Bool>):Bool {
		final seen = visited == null ? new Map<String, Bool>() : visited;
		if (seen.exists(value.instanceId))
			return false;
		seen.set(value.instanceId, true);
		if (value.base != null && classNeedsFinalizer(value.base, seen))
			return true;
		for (field in value.fields) {
			final ownedChild = field.type.ownedClassValue();
			if (ownedChild != null) {
				if (classNeedsFinalizer(ownedChild, seen))
					return true;
				continue;
			}
			final array = field.type.arrayValue();
			if (array != null && !array.managedByCollector)
				return true;
			if (field.type.stringMapValue() != null)
				return true;
			// A collector owns the class allocation, but the String field owns a
			// separate reference-counted UTF-8 allocation. The class finalizer must
			// release that child when the object becomes unreachable.
			if (field.type.irType == IRTManagedString)
				return true;
			if (field.type.bytesValue() != null)
				return true;
			final aggregate = field.type.aggregateValue();
			if (aggregate != null && aggregate.managedLifetime)
				return true;
			final enumeration = field.type.enumValue();
			if (enumeration != null && enumeration.managedLifetime)
				return true;
			final optional = field.type.optionalValue();
			if (optional != null && optional.managedLifetime)
				return true;
		}
		return false;
	}

	static function containsManagedReference(value:CBodyValueType, visitedEnums:Map<String, Bool>):Bool {
		// A collected map is an exact graph edge even when its keys are Strings.
		// The containing class must trace it after constructor-local roots end.
		if (value.typedMapValue() != null)
			return true;
		// A Dynamic value can refer to any collected object.
		if (value.kind == CBVKDynamic)
			return true;
		final atomicElement = value.atomicElement();
		if (atomicElement != null)
			return containsManagedReference(atomicElement, visitedEnums);
		final classValue = value.classValue();
		if (classValue != null)
			return classValue.managedByCollector;
		if (value.interfaceValue() != null)
			return true;
		final arrayValue = value.arrayValue();
		if (arrayValue != null)
			return arrayValue.managedByCollector;
		final aggregate = value.aggregateValue();
		if (aggregate != null) {
			for (field in aggregate.fields)
				if (containsManagedReference(field.type, visitedEnums))
					return true;
			return false;
		}
		final optional = value.optionalValue();
		if (optional != null)
			return containsManagedReference(optional.payload, visitedEnums);
		final enumValue = value.enumValue();
		if (enumValue == null || visitedEnums.exists(enumValue.instanceId))
			return false;
		visitedEnums.set(enumValue.instanceId, true);
		return enumValue.collectorPayload;
	}

	public function canonicalClasses():Array<CPreparedBodyClass> {
		final values = [for (value in bySemanticKey) value];
		values.sort((left, right) -> compareUtf8(left.semanticKey, right.semanticKey));
		final result:Array<CPreparedBodyClass> = [];
		final emitted:Map<String, Bool> = [];
		for (value in values)
			appendLayoutDependenciesFirst(value, result, emitted);
		return result;
	}

	public function finalize(symbols:CSymbolRegistry):Array<CLoweredBodyClass> {
		return canonicalClasses().map(prepared -> new CLoweredBodyClass(prepared, symbols.identifierFor(prepared.typeRequest),
			identifierOrNull(symbols, prepared.baseMemberRequest), identifierOrNull(symbols, prepared.dispatchHeaderRequest),
			identifierOrNull(symbols, prepared.emptyAnchorRequest),
			prepared.fields.map(field -> new CLoweredBodyClassField(field, symbols.identifierFor(field.request))),
			identifierOrNull(symbols, prepared.descriptorRequest), identifierOrNull(symbols, prepared.traceRequest),
			identifierOrNull(symbols, prepared.finalizerRequest)));
	}

	/** Order every by-value class dependency before the layout that contains it. */
	function appendLayoutDependenciesFirst(value:CPreparedBodyClass, result:Array<CPreparedBodyClass>, emitted:Map<String, Bool>):Void {
		if (emitted.exists(value.instanceId))
			return;
		if (value.base != null)
			appendLayoutDependenciesFirst(value.base, result, emitted);
		for (field in value.fields) {
			final child = field.type.ownedClassValue();
			if (child != null)
				appendLayoutDependenciesFirst(child, result, emitted);
		}
		emitted.set(value.instanceId, true);
		result.push(value);
	}

	static function hasDirectStorage(read:VarAccess, write:VarAccess):Bool
		return isDirectAccess(read) || isDirectAccess(write);

	static function isDirectAccess(access:VarAccess):Bool {
		return switch access {
			case AccNormal | AccNo | AccNever | AccCtor: true;
			case AccResolve | AccCall | AccPrivateCall | AccInline | AccRequire(_, _): false;
		};
	}

	static function classPath(definition:ClassType):String
		return definition.pack.concat([definition.name]).join(".");

	static function moduleSourcePath(modulePath:String):String
		return modulePath.split(".").join("/") + ".hx";

	static function canonicalPart(value:String):String
		return "" + Bytes.ofString(value).length + ":" + value;

	static function compareUtf8(left:String, right:String):Int {
		return reflaxe.c.CUtf8Order.compare(left, right);
	}

	static function identifierOrNull(symbols:CSymbolRegistry, request:Null<CSymbolRequest>):Null<CIdentifier>
		return request == null ? null : symbols.identifierFor(request);

	static function rejected<T>(fail:(Position, String) -> Void, position:Position, node:String):T {
		fail(position, node);
		throw new CBodyEmissionError("class-layout rejection callback returned unexpectedly");
	}
}
#else
class CBodyClass {
	public function new() {}
}
#end
