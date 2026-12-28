package reflaxe.c.lowering;

#if (macro || reflaxe_runtime)
import haxe.crypto.Sha256;
import haxe.io.Bytes;
import haxe.macro.Context;
import haxe.macro.Expr.Position;
import haxe.macro.Type;
import haxe.macro.TypeTools;
import reflaxe.c.CompilationContext;
import reflaxe.c.ast.CAST.CIdentifier;
import reflaxe.c.ir.HxcIR;
import reflaxe.c.ir.HxcSourceSpan;
import reflaxe.c.lowering.CBodyAggregate.CBodyValueKind;
import reflaxe.c.lowering.CBodyAggregate.CBodyValueType;
import reflaxe.c.lowering.CGenericSpecialization.CGenericTypeArgument;
import reflaxe.c.lowering.CGenericSpecialization.CGenericTypeCanonicalizer;
import reflaxe.c.naming.CSymbolRegistry;
import reflaxe.c.naming.CSymbolRequest;
import reflaxe.c.semantics.CDeclarationFacts;
import reflaxe.c.semantics.CPrimitiveTypeMapper;
import reflaxe.c.semantics.CPrimitiveTypes;

/** Module anchor for bounded Haxe-enum representation selection. */
class CBodyEnum {
	private function new() {}
}

enum CBodyEnumRepresentation {
	CBERNativeEnum;
	CBERTaggedUnion;
}

typedef CBodyValueResolver = (type:Type, position:Position, ownerModule:String, sourcePath:String, fail:(Position, String) -> Void,
	node:String) -> CBodyValueType;

/** One specialized constructor payload before recursive storage is selected. */
class CPreparedBodyEnumPayload {
	public final name:String;
	public final valueType:CBodyValueType;
	public final source:HxcSourceSpan;
	public final request:CSymbolRequest;
	public var indirect:Bool = false;

	public function new(name:String, valueType:CBodyValueType, source:HxcSourceSpan, request:CSymbolRequest) {
		this.name = name;
		this.valueType = valueType;
		this.source = source;
		this.request = request;
	}

	public function storageType():HxcIRTypeRef {
		final nested = valueType.enumValue();
		return indirect ? IRTPointer(nested != null && nested.collectorNode() ? IRTInstance(nested.nodeInstanceId()) : valueType.irType,
			false) : valueType.irType;
	}
}

/** One constructor in source discriminant order. */
class CPreparedBodyEnumCase {
	public final name:String;
	public final tagValue:Int;
	public final source:HxcSourceSpan;
	public final discriminantRequest:CSymbolRequest;
	public final payloadStructRequest:Null<CSymbolRequest>;
	public final unionMemberRequest:Null<CSymbolRequest>;
	public final payload:Array<CPreparedBodyEnumPayload> = [];

	public function new(name:String, tagValue:Int, source:HxcSourceSpan, discriminantRequest:CSymbolRequest, payloadStructRequest:Null<CSymbolRequest>,
			unionMemberRequest:Null<CSymbolRequest>) {
		this.name = name;
		this.tagValue = tagValue;
		this.source = source;
		this.discriminantRequest = discriminantRequest;
		this.payloadStructRequest = payloadStructRequest;
		this.unionMemberRequest = unionMemberRequest;
	}
}

/** One concrete generic enum instance, specialized before C layout. */
class CPreparedBodyEnumInstance {
	public final shapeKey:String;
	public final digest:String;
	public final declarationId:String;
	public final instanceId:String;
	public final haxePath:String;
	public final displayName:String;
	public final ownerModule:String;
	public final source:HxcSourceSpan;
	public final representation:CBodyEnumRepresentation;
	public final typeParameterNames:Array<String>;
	public final typeArguments:Array<CGenericTypeArgument>;
	public final arguments:Array<CBodyValueType>;

	/**
		Records each distinct source location that required this enum shape.

		Discovery order is deliberately not observable. A large program may find
		thousands of uses of one enum while lowering function bodies. Sorting the
		whole growing list after every insertion would repeat the same work
		quadratically. We therefore use the stable display text as both the
		deduplication key and the eventual sort key, then sort once when a report
		or another final consumer asks for canonical provenance.
	**/
	final reasonsByDisplay:Map<String, HxcSourceSpan> = [];

	/** Cached canonical view, invalidated if later lowering discovers a new use. */
	var canonicalReasonOrder:Null<Array<HxcSourceSpan>> = null;

	/** Append order lets function replay collect new ranges without copying history. */
	final reasonInsertions:Array<HxcSourceSpan> = [];

	public final valueTagRequest:CSymbolRequest;
	public final discriminantTagRequest:CSymbolRequest;
	public final payloadUnionRequest:Null<CSymbolRequest>;
	public final tagMemberRequest:Null<CSymbolRequest>;
	public final payloadMemberRequest:Null<CSymbolRequest>;
	public final cases:Array<CPreparedBodyEnumCase> = [];

	/** True after every constructor payload has a prepared ownership shape. */
	public var complete:Bool = false;

	/**
		True when the recursion, ownership, and tracing facts below are final for
		every type that this enum reaches. `CBodyEnumRegistry` owns this mark and
		explains when it is allowed.
	**/
	public var factsSettled:Bool = false;

	public var recursive:Bool = false;
	public var scopedLifetime:Bool = false;

	/**
		True when an active constructor owns any payload with managed lifetime.

		A tagged C union stores every constructor in overlapping memory. Retain and
		destroy helpers must therefore inspect the tag and visit only the active
		constructor. This explicit fact covers Arrays, Bytes, records, optionals,
		and nested enums without letting ordinary struct-copy code read an inactive
		union member.
	**/
	public var managedPayload:Bool = false;

	/**
		True when an active payload can reach an exact tracing-GC pointer.

		This is separate from `managedPayload`: garbage-collected class references
		copy as ordinary pointers and need no retain/destroy operation, but stack
		roots and heap-container trace callbacks must still visit them.
	**/
	public var collectorPayload:Bool = false;

	/**
		True when copying this value requires typed ownership work.

		Managed payloads retain or deep-copy their owned state. Uncollected recursive
		nodes also require deep copies. Collector-owned nodes instead share immutable
		storage; only their independently owned direct payloads need lifecycle work.
	**/
	public var managedLifetime:Bool = false;

	public var retainRequest:Null<CSymbolRequest> = null;
	public var destroyRequest:Null<CSymbolRequest> = null;
	public var retainParameterRequest:Null<CSymbolRequest> = null;
	public var destroyParameterRequest:Null<CSymbolRequest> = null;
	public var retainStatusRequest:Null<CSymbolRequest> = null;

	/** Descriptor identity for collector-owned indirect storage, separate from value layout. */
	public var nodeDescriptorRequest:Null<CSymbolRequest> = null;

	/** Callback that visits only the active constructor's exact collector pointers. */
	public var nodeTraceRequest:Null<CSymbolRequest> = null;

	public function new(shapeKey:String, digest:String, haxePath:String, displayName:String, ownerModule:String, source:HxcSourceSpan,
			representation:CBodyEnumRepresentation, typeParameterNames:Array<String>, typeArguments:Array<CGenericTypeArgument>,
			arguments:Array<CBodyValueType>, valueTagRequest:CSymbolRequest, discriminantTagRequest:CSymbolRequest, payloadUnionRequest:Null<CSymbolRequest>,
			tagMemberRequest:Null<CSymbolRequest>, payloadMemberRequest:Null<CSymbolRequest>) {
		this.shapeKey = shapeKey;
		this.digest = digest;
		this.declarationId = 'type.enum.$digest';
		this.instanceId = 'instance.enum.$digest';
		this.haxePath = haxePath;
		this.displayName = displayName;
		this.ownerModule = ownerModule;
		this.source = source;
		this.representation = representation;
		this.typeParameterNames = typeParameterNames.copy();
		this.typeArguments = typeArguments.copy();
		this.arguments = arguments.copy();
		this.valueTagRequest = valueTagRequest;
		this.discriminantTagRequest = discriminantTagRequest;
		this.payloadUnionRequest = payloadUnionRequest;
		this.tagMemberRequest = tagMemberRequest;
		this.payloadMemberRequest = payloadMemberRequest;
	}

	/** Retain one distinct source range that made this specialization reachable. */
	public function addReason(reason:HxcSourceSpan):Void {
		final display = reason.display();
		if (reasonsByDisplay.exists(display))
			return;
		reasonsByDisplay.set(display, reason);
		reasonInsertions.push(reason);
		canonicalReasonOrder = null;
	}

	/** Returns how many distinct source locations required this enum shape. */
	public inline function reasonCount():Int {
		return reasonInsertions.length;
	}

	/**
		Copy only ranges added after a request-local append position.

		Duplicate ranges do not advance the position. Consumers must sort this
		discovery-order slice before exposing it in a canonical report or cache key.
	**/
	public function reasonsSince(position:Int):Array<HxcSourceSpan> {
		if (position < 0 || position > reasonInsertions.length)
			throw new CBodyEmissionError("enum provenance position is outside its request-local history");
		return reasonInsertions.slice(position);
	}

	/**
		Returns enum provenance in deterministic UTF-8 order.

		The returned copy prevents report code from mutating the cached order.
		Lowering pays for this sort only when a final consumer needs it, rather
		than once for every source expression that mentions the enum.
	**/
	public function canonicalReasons():Array<HxcSourceSpan> {
		final cached = canonicalReasonOrder;
		if (cached != null)
			return cached.copy();
		final displays = [for (display in reasonsByDisplay.keys()) display];
		displays.sort(CGenericTypeCanonicalizer.compareUtf8);
		final ordered = displays.map(display -> reasonsByDisplay.get(display));
		canonicalReasonOrder = ordered;
		return ordered.copy();
	}

	public function declaration():HxcIRTypeDeclaration {
		return {
			id: declarationId,
			displayName: displayName,
			kind: IRTKTaggedUnion(cases.map(tagCase -> {
				name: tagCase.name,
				tagValue: tagCase.tagValue,
				payload: tagCase.payload.map(payload -> {
					name: payload.name,
					type: payload.storageType(),
					source: payload.source
				}),
				source: tagCase.source
			})),
			source: source
		};
	}

	public function instance():HxcIRTypeInstance {
		return {
			id: instanceId,
			declarationId: declarationId,
			arguments: arguments.map(argument -> argument.irType),
			representation: representation == CBERNativeEnum ? IRRDirect : IRRTagged,
			source: source
		};
	}

	/** Recursive links share immutable collector nodes when their payload reaches GC. */
	public function collectorNode():Bool
		return recursive && collectorPayload;

	/** Keep node allocation identity separate from the enum's ordinary by-value identity. */
	public function nodeInstanceId():String
		return instanceId + ".node";

	/** The node has the same finite payload layout, with collector-owned storage. */
	public function nodeInstance():HxcIRTypeInstance {
		return {
			id: nodeInstanceId(),
			declarationId: declarationId,
			arguments: arguments.map(argument -> argument.irType),
			representation: IRRManaged("gc"),
			source: source
		};
	}

	public function tagCase(name:String):Null<CPreparedBodyEnumCase> {
		for (tagCase in cases) {
			if (tagCase.name == name) {
				return tagCase;
			}
		}
		return null;
	}

	public function retainImplementationId():Null<String>
		return managedLifetime ? 'enum-lifecycle:$instanceId:retain' : null;

	public function destroyImplementationId():Null<String>
		return managedLifetime ? 'enum-lifecycle:$instanceId:destroy' : null;
}

class CLoweredBodyEnumPayload {
	public final prepared:CPreparedBodyEnumPayload;
	public final cName:CIdentifier;

	public function new(prepared:CPreparedBodyEnumPayload, cName:CIdentifier) {
		this.prepared = prepared;
		this.cName = cName;
	}
}

class CLoweredBodyEnumCase {
	public final prepared:CPreparedBodyEnumCase;
	public final discriminant:CIdentifier;
	public final payloadStructTag:Null<CIdentifier>;
	public final unionMember:Null<CIdentifier>;
	public final payload:Array<CLoweredBodyEnumPayload>;

	public function new(prepared:CPreparedBodyEnumCase, discriminant:CIdentifier, payloadStructTag:Null<CIdentifier>, unionMember:Null<CIdentifier>,
			payload:Array<CLoweredBodyEnumPayload>) {
		this.prepared = prepared;
		this.discriminant = discriminant;
		this.payloadStructTag = payloadStructTag;
		this.unionMember = unionMember;
		this.payload = payload.copy();
	}
}

/** Finalized private C names for one concrete Haxe enum instance. */
class CLoweredBodyEnum {
	public final prepared:CPreparedBodyEnumInstance;
	public final valueTag:CIdentifier;
	public final discriminantTag:CIdentifier;
	public final payloadUnionTag:Null<CIdentifier>;
	public final tagMember:Null<CIdentifier>;
	public final payloadMember:Null<CIdentifier>;
	public final cases:Array<CLoweredBodyEnumCase>;
	public final retainName:Null<CIdentifier>;
	public final destroyName:Null<CIdentifier>;
	public final retainParameterName:Null<CIdentifier>;
	public final destroyParameterName:Null<CIdentifier>;
	public final retainStatusName:Null<CIdentifier>;

	/** Finalized descriptor used for recursive node allocation and exact tracing. */
	public final nodeDescriptorName:Null<CIdentifier>;

	/** Finalized trace callback; independent payload cleanup reuses the enum destructor. */
	public final nodeTraceName:Null<CIdentifier>;

	public function new(prepared:CPreparedBodyEnumInstance, valueTag:CIdentifier, discriminantTag:CIdentifier, payloadUnionTag:Null<CIdentifier>,
			tagMember:Null<CIdentifier>, payloadMember:Null<CIdentifier>, cases:Array<CLoweredBodyEnumCase>, retainName:Null<CIdentifier>,
			destroyName:Null<CIdentifier>, retainParameterName:Null<CIdentifier>, destroyParameterName:Null<CIdentifier>, retainStatusName:Null<CIdentifier>,
			?nodeDescriptorName:CIdentifier, ?nodeTraceName:CIdentifier) {
		this.prepared = prepared;
		this.valueTag = valueTag;
		this.discriminantTag = discriminantTag;
		this.payloadUnionTag = payloadUnionTag;
		this.tagMember = tagMember;
		this.payloadMember = payloadMember;
		this.cases = cases.copy();
		this.retainName = retainName;
		this.destroyName = destroyName;
		this.retainParameterName = retainParameterName;
		this.destroyParameterName = destroyParameterName;
		this.retainStatusName = retainStatusName;
		this.nodeDescriptorName = nodeDescriptorName;
		this.nodeTraceName = nodeTraceName;
	}

	public function tagCase(name:String):Null<CLoweredBodyEnumCase> {
		for (tagCase in cases) {
			if (tagCase.prepared.name == name) {
				return tagCase;
			}
		}
		return null;
	}
}

/**
	Request-local concrete-enum discovery, specialization, and recursion planning.

	Each enum has facts such as "does it contain itself?" and "must a copy retain
	something?". They depend only on the types that the enum reaches. The registry
	therefore computes them once, when the enum and everything it reaches are
	complete, and then marks the enum as settled. A later run computes only the
	enums without that mark. Computing all enums again after each new one made
	the cost grow with the square of the number of enums.

	Two rules keep a settled fact correct:

	- An enum is marked only while no enum is being prepared. A finished inner enum
	  can point back to an outer enum whose constructors are not all known yet.
	- Three stored settings can still change after an enum is found: whether a
	  record or an optional owns something, and whether an array belongs to the
	  collector. Only `CBodyAggregateRegistry.completeManagedRepresentations`
	  changes them, and it calls `recomputePreparedFacts`, which computes every enum.

	`CHECK_DEFINE` tests both rules: each short run is compared with a complete one.
**/
class CBodyEnumRegistry {
	/** Test define: compare the facts after each short run with a complete computation. */
	public static inline final CHECK_DEFINE = "reflaxe_c_test_check_settled_enum_facts";

	public static inline final MAX_GENERIC_ENUM_SPECIALIZATIONS = CGenericSpecializationContract.MAX_TYPE_SPECIALIZATIONS;

	final context:CompilationContext;
	final resolveValue:CBodyValueResolver;
	final byShape:Map<String, CPreparedBodyEnumInstance> = [];

	/** Non-generic instances need only their existing enum path as request-local identity. */
	final byNonGenericPath:Map<String, CPreparedBodyEnumInstance> = [];

	final shapeKeysByDigest:Map<String, String> = [];
	var preparationDepth = 0;
	var genericSpecializationCount = 0;
	final checkSettledFacts:Bool;

	public function new(context:CompilationContext, resolveValue:CBodyValueResolver) {
		checkSettledFacts = Context.defined(CHECK_DEFINE);
		this.context = context;
		this.resolveValue = resolveValue;
	}

	/** Count enum specializations prepared so far without recomputing recursion. */
	@:noCompletion
	public function preparedCount():Int
		return countValues(byShape);

	/** Count source ranges retained as provenance across all enum instances. */
	public function totalReasonCount():Int {
		var count = 0;
		for (value in byShape)
			count += value.reasonCount();
		return count;
	}

	/** Remember append positions without copying or sorting existing source ranges. */
	public function reasonCheckpoint():Map<String, Int> {
		final result:Map<String, Int> = [];
		for (value in byShape)
			result.set(value.instanceId, value.reasonCount());
		return result;
	}

	/** Collect new ranges, including all ranges of enum instances discovered later. */
	public function reasonsSince(checkpoint:Map<String, Int>):Map<String, Array<HxcSourceSpan>> {
		final result:Map<String, Array<HxcSourceSpan>> = [];
		for (value in byShape) {
			final position = checkpoint.get(value.instanceId);
			final added = value.reasonsSince(position == null ? 0 : position);
			if (added.length > 0)
				result.set(value.instanceId, added);
		}
		return result;
	}

	/** Restore one source range discovered by a replayed function body. */
	public function addReason(instanceId:String, reason:HxcSourceSpan):Void {
		for (value in byShape)
			if (value.instanceId == instanceId) {
				value.addReason(reason);
				return;
			}
		throw new CBodyEmissionError('enum provenance replay named unknown instance `$instanceId`');
	}

	public function valueType(reference:Ref<EnumType>, parameters:Array<Type>, position:Position, ownerModule:String, ownerSourcePath:String,
			fail:(Position, String) -> Void, node:String):CBodyValueType {
		return CBodyValueType.enumeration(require(reference, parameters, position, ownerModule, ownerSourcePath, fail, node));
	}

	static function countValues<T>(values:Map<String, T>):Int {
		var count = 0;
		for (_ in values)
			count++;
		return count;
	}

	public function require(reference:Ref<EnumType>, parameters:Array<Type>, position:Position, ownerModule:String, ownerSourcePath:String,
			fail:(Position, String) -> Void, node:String):CPreparedBodyEnumInstance {
		final declaration = CDeclarationFacts.ofEnum(reference);
		final path = declaration.path;
		if (declaration.isExtern) {
			return rejected(fail, position, '$node:extern-enum:$path');
		}
		if (declaration.parameterCount != parameters.length) {
			return rejected(fail, position, ""
				+ node
				+ ":enum-argument-count:"
				+ path
				+ ":"
				+ parameters.length
				+ "-for-"
				+ declaration.parameterCount);
		}
		// Keep validation above the lookup and retain every use site's source range.
		// Generic arguments still use full canonicalization before instance reuse.
		final nonGenericPath = parameters.length == 0 ? path : null;
		if (nonGenericPath != null) {
			final known = byNonGenericPath.get(nonGenericPath);
			if (known != null) {
				known.addReason(HaxeSourceSpan.fromPosition(position, ownerSourcePath));
				return known;
			}
		}
		final canonicalizer = new CGenericTypeCanonicalizer(context.profile);
		final typeArguments = parameters.map(parameter -> canonicalizer.normalize(parameter, position, fail, '$node.type-argument'));
		final argumentKeys = typeArguments.map(argument -> argument.key);
		final shapeKey = CGenericSpecializationContract.enumInstanceKey(path, argumentKeys);
		final reason = HaxeSourceSpan.fromPosition(position, ownerSourcePath);
		final existing = byShape.get(shapeKey);
		if (existing != null) {
			existing.addReason(reason);
			return existing;
		}
		if (declaration.parameterCount > 0 && genericSpecializationCount >= MAX_GENERIC_ENUM_SPECIALIZATIONS) {
			return rejected(fail, position, '$node:generic-enum-specialization-budget:$MAX_GENERIC_ENUM_SPECIALIZATIONS:expanding-or-excessive:$path');
		}
		// Only a new instance needs the constructors, so only it copies the declaration.
		final definition = reference.get();
		preparationDepth++;
		final digest = Sha256.encode(shapeKey);
		final priorShape = shapeKeysByDigest.get(digest);
		if (priorShape != null && priorShape != shapeKey) {
			throw new CBodyEmissionError('generic enum specialization digest collision `$digest` between `$priorShape` and `$shapeKey`');
		}
		shapeKeysByDigest.set(digest, shapeKey);
		final sourcePath = definition.module == ownerModule ? ownerSourcePath : moduleSourcePath(definition.module);
		final source = HaxeSourceSpan.fromPosition(definition.pos, sourcePath);
		final arguments = parameters.map(parameter -> {
			final value = resolveValue(parameter, position, definition.module, sourcePath, fail, '$node.type-argument');
			if (value.spanElement() != null)
				return rejected(fail, position, '$node.type-argument:borrowed-span-escape');
			if (value.irType == IRTVoid) {
				return rejected(fail, position, "" + node + ":unsupported-enum-type-argument:" + value.cSpelling);
			}
			value;
		});
		final hasPayload = enumHasPayload(definition, parameters, position, fail, node);
		final representation = hasPayload ? CBERTaggedUnion : CBERNativeEnum;
		final symbolRoot = ["compiler", "haxe-enum", digest];
		final readableRoot = path.split(".");
		final valueTagRequest = new CSymbolRequest(CSKType, symbolRoot.concat(["value"]), CNSTag("translation-unit"), CSVInternal, null, [], argumentKeys,
			null, readableRoot);
		final discriminantTagRequest = representation == CBERNativeEnum ? valueTagRequest : new CSymbolRequest(CSKType, symbolRoot.concat(["tag"]),
			CNSTag("translation-unit"), CSVInternal, null, [], argumentKeys, null, readableRoot.concat(["tag"]));
		final payloadUnionRequest = representation == CBERNativeEnum ? null : new CSymbolRequest(CSKType, symbolRoot.concat(["payload"]),
			CNSTag("translation-unit"), CSVInternal, null, [], argumentKeys, null, readableRoot.concat(["payload"]));
		final tagMemberRequest = representation == CBERNativeEnum ? null : new CSymbolRequest(CSKField, symbolRoot.concat(["tag"]),
			CNSMember('type.enum.$digest'), CSVInternal, null, [], argumentKeys, 0, ["tag"]);
		final payloadMemberRequest = representation == CBERNativeEnum ? null : new CSymbolRequest(CSKField, symbolRoot.concat(["payload"]),
			CNSMember('type.enum.$digest'), CSVInternal, null, [], argumentKeys, 1, ["payload"]);
		context.symbols.register(valueTagRequest);
		context.symbols.register(discriminantTagRequest);
		if (payloadUnionRequest != null)
			context.symbols.register(payloadUnionRequest);
		if (tagMemberRequest != null)
			context.symbols.register(tagMemberRequest);
		if (payloadMemberRequest != null)
			context.symbols.register(payloadMemberRequest);
		final prepared = new CPreparedBodyEnumInstance(shapeKey, digest, path, displayName(definition, argumentKeys), definition.module, source,
			representation, definition.params.map(parameter -> parameter.name), typeArguments, arguments, valueTagRequest, discriminantTagRequest,
			payloadUnionRequest, tagMemberRequest, payloadMemberRequest);
		prepared.addReason(reason);
		byShape.set(shapeKey, prepared);
		// Publish both identities before payload traversal can revisit this enum.
		if (nonGenericPath != null)
			byNonGenericPath.set(nonGenericPath, prepared);
		if (definition.params.length > 0)
			genericSpecializationCount++;

		for (caseName in definition.names) {
			final field = definition.constructs.get(caseName);
			if (field == null) {
				return rejected(fail, position, '$node:enum-constructor-missing:$path.$caseName');
			}
			if (field.params.length != 0) {
				return rejected(fail, field.pos, '$node:constructor-generic-parameters:$path.$caseName');
			}
			final constructor = constructorSignature(definition, parameters, field, fail, node);
			final caseSource = HaxeSourceSpan.fromPosition(field.pos, sourcePath);
			final discriminantRequest = new CSymbolRequest(CSKField, symbolRoot.concat(["case", caseName]), CNSOrdinary("translation-unit"), CSVInternal,
				null, [], argumentKeys, field.index, readableRoot.concat([caseName]));
			final payloadStructRequest = constructor.arguments.length == 0 ? null : new CSymbolRequest(CSKType,
				symbolRoot.concat(["case", caseName, "payload"]), CNSTag("translation-unit"), CSVInternal, null, [], argumentKeys, field.index,
				readableRoot.concat([caseName, "payload"]));
			final unionMemberRequest = constructor.arguments.length == 0 ? null : new CSymbolRequest(CSKField, symbolRoot.concat(["case", caseName]),
				CNSMember('union.enum.$digest'), CSVInternal, null, [], argumentKeys, field.index, [caseName]);
			context.symbols.register(discriminantRequest);
			if (payloadStructRequest != null)
				context.symbols.register(payloadStructRequest);
			if (unionMemberRequest != null)
				context.symbols.register(unionMemberRequest);
			final tagCase = new CPreparedBodyEnumCase(caseName, field.index, caseSource, discriminantRequest, payloadStructRequest, unionMemberRequest);
			for (index in 0...constructor.arguments.length) {
				final argument = constructor.arguments[index];
				final valueType = resolveValue(argument.type, field.pos, definition.module, sourcePath, fail, ""
					+ node
					+ "."
					+ caseName
					+ "."
					+ argument.name);
				// A payload enum becomes a C tag plus shared union storage. Before a
				// reference enters that storage, its prepared value category must tell
				// generated copy and destroy helpers exactly how to keep the active
				// payload alive. Being represented as a C pointer is not enough.
				validateReferencePayloadPolicy(valueType, argument.type, field.pos, fail, "" + node + "." + caseName + "." + argument.name);
				if (valueType.spanElement() != null)
					return rejected(fail, field.pos, "" + node + "." + caseName + "." + argument.name + ":borrowed-span-payload-escape");
				if (valueType.irType == IRTVoid) {
					return rejected(fail, field.pos,
						""
						+ node
						+ ":unsupported-payload:"
						+ path
						+ "."
						+ caseName
						+ "."
						+ argument.name
						+ ":"
						+ valueType.cSpelling);
				}
				final request = new CSymbolRequest(CSKField, symbolRoot.concat(["case", caseName, "payload", argument.name]),
					CNSMember('case.enum.$digest.$caseName'), CSVInternal, null, [], argumentKeys, index, [argument.name]);
				context.symbols.register(request);
				tagCase.payload.push(new CPreparedBodyEnumPayload(argument.name, valueType, caseSource, request));
			}
			prepared.cases.push(tagCase);
		}
		prepared.complete = true;
		/*
		 * A complete inner enum can immediately tell an enclosing record that it
		 * owns a direct managed payload. Waiting for the outermost enum to finish
		 * made this fact depend on discovery order: `Outer(Record<Inner<String>>)`
		 * briefly described the record as unmanaged, so `Null<Record<...>>` was
		 * rejected before the final recursion pass could correct it.
		 *
		 * Recursive reachability still settles below after the outermost enum is
		 * complete. This eager step covers only already-prepared direct payloads.
		 */
		prepared.managedPayload = requiresManagedPayloadLifecycle(prepared, []);
		if (prepared.managedPayload) {
			prepared.managedLifetime = true;
			registerManagedLifecycle(prepared);
		}
		preparationDepth--;
		if (preparationDepth == 0) {
			computeUnsettledFacts();
		}
		return prepared;
	}

	/**
	 * Decide whether a reference-like value can be stored safely in a C enum.
	 *
	 * A Haxe enum payload becomes a member of shared C union storage. Only the
	 * member selected by the enum's tag is alive, so generated copy and destroy
	 * helpers need an exact lifetime rule for that member. Literal-backed
	 * `String` values copy directly, `Array` and `Bytes` values use typed
	 * retain/release operations, and class references use garbage-collector
	 * roots and tracing. Those are admitted because their rules are implemented.
	 *
	 * `StringMap`, interface references, and borrowed C strings are rejected
	 * here because their enum-specific lifetime rules are not implemented. The
	 * compiler reports an unsupported-value error instead of emitting C that
	 * could leak memory, free a still-used value, or access the wrong union
	 * member. Non-reference categories keep the older source-type check as a
	 * second guard against an incorrect value classification.
	 *
	 * The switch is exhaustive: adding a new `CBodyValueKind` stops this compiler
	 * from building until enum payload ownership is chosen deliberately.
	 */
	function validateReferencePayloadPolicy(valueType:CBodyValueType, sourceType:Type, position:Position, fail:(Position, String) -> Void, node:String):Void {
		switch valueType.kind {
			case CBVKStaticString(_) | CBVKManagedString(_) | CBVKArray(_) | CBVKBytes(_) | CBVKOwnedClass(_) | CBVKClass(_, _):
				return;
			case CBVKIterator(_) | CBVKIntMap(_) | CBVKStringMap(_) | CBVKTypedMap(_):
				rejected(fail, position, "" + node + ":reference-policy-not-admitted:" + valueType.cSpelling);
			case CBVKInterface(_):
				rejected(fail, position, "" + node + ":reference-policy-not-admitted:" + valueType.cSpelling);
			case CBVKCString:
				rejected(fail, position, '$node:borrowed-c-string-payload-escape');
			case CBVKCStringRef:
				rejected(fail, position, '$node:call-scoped-immutable-c-string-escape');
			case CBVKCStringBufferRef:
				rejected(fail, position, '$node:call-scoped-mutable-c-string-buffer-escape');
			case CBVKAtomic(_):
				rejected(fail, position, '$node:atomic-storage-is-not-copyable-enum-payload');
			case CBVKDynamic | CBVKPrimitive(_) | CBVKFixedArray(_, _, _) | CBVKSpan(_, _) | CBVKImport(_) | CBVKAggregate(_) | CBVKEnum(_) |
				CBVKOptional(_) | CBVKFunction(_, _) | CBVKClosureCapturePointer(_) | CBVKNativeRef(_) | CBVKClosureContext | CBVKStackClosure(_, _, _):
				rejectDirectReference(sourceType, position, fail, node);
		}
	}

	/**
	 * Reject source references that reached enum storage without a typed policy.
	 *
	 * Primitive and unsupported non-reference shapes are handled by their
	 * prepared value checks. This second boundary exists to stop an unplanned
	 * Haxe object or native pointer from being copied through a C union.
	 */
	function rejectDirectReference(type:Type, position:Position, fail:(Position, String) -> Void, node:String):Void {
		switch CPrimitiveTypeMapper.map(type, context.profile) {
			case CTReference(identity, nullable):
				rejected(fail, position, "" + node + ":reference-" + identity + "-" + (nullable ? "nullable" : "non-null"));
			case CTNativePointer(identity, nullable):
				rejected(fail, position, "" + node + ":native-pointer-" + identity + "-" + (nullable ? "nullable" : "non-null"));
			case CTPrimitive(_) | CTUnsupported(_):
		}
	}

	public function canonicalEnums():Array<CPreparedBodyEnumInstance> {
		computeUnsettledFacts();
		final values = [for (value in byShape) value];
		values.sort((left, right) -> compareUtf8(left.digest, right.digest));
		final result:Array<CPreparedBodyEnumInstance> = [];
		final emitted:Map<String, Bool> = [];
		for (value in values)
			appendDependencies(value, result, emitted);
		return result;
	}

	public function finalize(symbols:CSymbolRegistry):Array<CLoweredBodyEnum> {
		return canonicalEnums().map(prepared -> {
			final cases = prepared.cases.map(tagCase -> new CLoweredBodyEnumCase(tagCase, symbols.identifierFor(tagCase.discriminantRequest),
				identifierOrNull(symbols, tagCase.payloadStructRequest), identifierOrNull(symbols, tagCase.unionMemberRequest),
				tagCase.payload.map(payload -> new CLoweredBodyEnumPayload(payload, symbols.identifierFor(payload.request)))));
			return new CLoweredBodyEnum(prepared, symbols.identifierFor(prepared.valueTagRequest), symbols.identifierFor(prepared.discriminantTagRequest),
				identifierOrNull(symbols, prepared.payloadUnionRequest), identifierOrNull(symbols, prepared.tagMemberRequest),
				identifierOrNull(symbols, prepared.payloadMemberRequest), cases, identifierOrNull(symbols, prepared.retainRequest),
				identifierOrNull(symbols, prepared.destroyRequest), identifierOrNull(symbols, prepared.retainParameterRequest),
				identifierOrNull(symbols, prepared.destroyParameterRequest), identifierOrNull(symbols, prepared.retainStatusRequest),
				identifierOrNull(symbols, prepared.nodeDescriptorRequest), identifierOrNull(symbols, prepared.nodeTraceRequest));
		});
	}

	/**
		Recompute the facts of every enum after type promotion, settled or not.

		Returns whether a fact changed, so the caller can repeat its passes until
		records, enums, and optionals agree.
	**/
	public function recomputePreparedFacts():Bool {
		final changed = computeFacts([for (value in byShape) value]);
		settleFacts();
		return changed;
	}

	/** Compute only the enums that no earlier run could finish. */
	function computeUnsettledFacts():Void {
		computeFacts([for (value in byShape) if (!value.factsSettled) value]);
		if (checkSettledFacts)
			requireCompleteFacts();
		settleFacts();
	}

	/** Mark all facts as final, unless an enum that others can reach is still open. */
	function settleFacts():Void {
		if (preparationDepth == 0)
			for (value in byShape)
				value.factsSettled = true;
	}

	/** Stop the build if a complete computation disagrees with the current facts. */
	function requireCompleteFacts():Void {
		final values = [for (value in byShape) value];
		final before = values.map(describeFacts);
		computeFacts(values);
		for (index in 0...values.length) {
			final after = describeFacts(values[index]);
			if (after != before[index])
				throw new CBodyEmissionError("settled enum facts are stale for "
					+ values[index].displayName + ": kept " + before[index] + ", computed " + after);
		}
	}

	/** Print every computed fact of one enum, including the storage of each payload. */
	static function describeFacts(value:CPreparedBodyEnumInstance):String {
		final storage = value.cases.map(tagCase -> tagCase.payload.map(payload -> payload.indirect ? "i" : "d").join("")).join("/");
		return "recursive=" + value.recursive + " scoped=" + value.scopedLifetime + " managedPayload=" + value.managedPayload + " collectorPayload="
			+ value.collectorPayload + " managedLifetime=" + value.managedLifetime + " storage=" + storage;
	}

	/**
		Compute the facts of `values` and report whether one changed.

		The three loops stay separate because a later question reads the answers of
		an earlier loop from other enums.
	**/
	function computeFacts(values:Array<CPreparedBodyEnumInstance>):Bool {
		var changed = false;
		for (value in values) {
			final previousRecursive = value.recursive;
			value.recursive = hasRecursiveEdge(value);
			if (value.recursive != previousRecursive)
				changed = true;
			for (tagCase in value.cases) {
				for (payload in tagCase.payload) {
					payload.indirect = switch payload.valueType.enumValue() {
						case null: false;
						case dependency: dependency == value || reaches(dependency, value, []);
					};
				}
			}
		}
		for (value in values)
			value.scopedLifetime = requiresScopedLifetime(value, []);
		for (value in values) {
			final previousManagedPayload = value.managedPayload;
			final previousCollectorPayload = value.collectorPayload;
			final previousManagedLifetime = value.managedLifetime;
			value.managedPayload = requiresManagedPayloadLifecycle(value, []);
			value.collectorPayload = requiresCollectorPayload(value, []);
			value.managedLifetime = value.managedPayload || (value.recursive && !value.collectorPayload);
			if (value.collectorNode())
				registerCollectorNode(value);
			if (value.managedPayload != previousManagedPayload
				|| value.collectorPayload != previousCollectorPayload
				|| value.managedLifetime != previousManagedLifetime)
				changed = true;
			if (value.managedLifetime)
				registerManagedLifecycle(value);
		}
		return changed;
	}

	/** Follow the finite type graph, including recursive edges, to find collector references. */
	function requiresCollectorPayload(value:CPreparedBodyEnumInstance, visited:Map<String, Bool>):Bool {
		if (visited.exists(value.instanceId))
			return false;
		visited.set(value.instanceId, true);
		for (tagCase in value.cases)
			for (payload in tagCase.payload) {
				if (valueTypeContainsCollectorReference(payload.valueType, visited))
					return true;
			}
		return false;
	}

	function valueTypeContainsCollectorReference(type:CBodyValueType, visited:Map<String, Bool>):Bool {
		// The object behind an interface value is as much a graph edge as a class
		// reference: a heap owner of this enum must trace it.
		if (type.classValue() != null || type.interfaceValue() != null || type.kind == CBVKDynamic)
			return true;
		final array = type.arrayValue();
		if (array != null && array.managedByCollector)
			return true;
		final aggregate = type.aggregateValue();
		if (aggregate != null) {
			for (field in aggregate.fields)
				if (valueTypeContainsCollectorReference(field.type, visited))
					return true;
			return false;
		}
		final optional = type.optionalValue();
		if (optional != null)
			return valueTypeContainsCollectorReference(optional.payload, visited);
		final nested = type.enumValue();
		return nested != null && requiresCollectorPayload(nested, visited);
	}

	function requiresManagedPayloadLifecycle(value:CPreparedBodyEnumInstance, visited:Map<String, Bool>):Bool {
		if (visited.exists(value.instanceId))
			return false;
		visited.set(value.instanceId, true);
		for (tagCase in value.cases) {
			for (payload in tagCase.payload) {
				final array = payload.valueType.arrayValue();
				if (array != null && !array.managedByCollector || payload.valueType.bytesValue() != null)
					return true;
				if (payload.valueType.kind.match(CBVKManagedString(_)))
					return true;
				final aggregate = payload.valueType.aggregateValue();
				if (aggregate != null && aggregate.managedLifetime)
					return true;
				final optional = payload.valueType.optionalValue();
				if (optional != null && optional.managedLifetime)
					return true;
				final nested = payload.valueType.enumValue();
				if (nested != null && !payload.indirect && requiresManagedPayloadLifecycle(nested, visited))
					return true;
			}
		}
		return false;
	}

	/** Register descriptor names before symbol finalization; no new runtime ABI is needed. */
	function registerCollectorNode(value:CPreparedBodyEnumInstance):Void {
		if (value.nodeDescriptorRequest != null)
			return;
		final root = ["compiler", "haxe-enum", value.digest, "node"];
		value.nodeDescriptorRequest = new CSymbolRequest(CSKTypeDescriptor, root.concat(["descriptor"]), CNSOrdinary("translation-unit"), CSVInternal, null,
			[], [], 0, ["enum", value.digest.substr(0, 8), "node_descriptor"]);
		value.nodeTraceRequest = new CSymbolRequest(CSKMethod, root.concat(["trace"]), CNSOrdinary("translation-unit"), CSVInternal, null, [], [], 1,
			["enum", value.digest.substr(0, 8), "node_trace"]);
		context.symbols.register(value.nodeDescriptorRequest);
		context.symbols.register(value.nodeTraceRequest);
	}

	function registerManagedLifecycle(value:CPreparedBodyEnumInstance):Void {
		if (value.retainRequest != null)
			return;
		final root = ["compiler", "haxe-enum", value.digest, "lifecycle"];
		value.retainRequest = new CSymbolRequest(CSKMethod, root.concat(["retain"]), CNSOrdinary("translation-unit"), CSVInternal, null, [], [], 0,
			["enum", value.digest.substr(0, 8), "retain"]);
		value.destroyRequest = new CSymbolRequest(CSKMethod, root.concat(["destroy"]), CNSOrdinary("translation-unit"), CSVInternal, null, [], [], 1,
			["enum", value.digest.substr(0, 8), "destroy"]);
		context.symbols.register(value.retainRequest);
		context.symbols.register(value.destroyRequest);
		value.retainParameterRequest = lifecycleLocal(value.retainRequest, "value", 0);
		value.destroyParameterRequest = lifecycleLocal(value.destroyRequest, "value", 0);
		// Avoid shadowing the public `hxc_status` typedef in C's ordinary
		// identifier namespace. GCC diagnoses that ambiguity in the strict lane.
		value.retainStatusRequest = lifecycleLocal(value.retainRequest, "operation_status", 1);
	}

	function lifecycleLocal(owner:CSymbolRequest, role:String, ordinal:Int):CSymbolRequest {
		final request = new CSymbolRequest(CSKLocal, owner.qualifiedName.concat([role]), CNSOrdinary(owner.stableKey()), CSVInternal, null, [], [], ordinal,
			[role]);
		context.symbols.register(request);
		return request;
	}

	function requiresScopedLifetime(value:CPreparedBodyEnumInstance, visited:Map<String, Bool>):Bool {
		if (visited.exists(value.instanceId))
			return false;
		visited.set(value.instanceId, true);
		for (tagCase in value.cases) {
			for (payload in tagCase.payload) {
				if (payload.indirect)
					return true;
				final dependency = payload.valueType.enumValue();
				if (dependency != null && requiresScopedLifetime(dependency, visited))
					return true;
			}
		}
		return false;
	}

	function hasRecursiveEdge(value:CPreparedBodyEnumInstance):Bool {
		for (tagCase in value.cases) {
			for (payload in tagCase.payload) {
				final dependency = payload.valueType.enumValue();
				if (dependency != null && (dependency == value || reaches(dependency, value, [])))
					return true;
			}
		}
		return false;
	}

	function reaches(current:CPreparedBodyEnumInstance, target:CPreparedBodyEnumInstance, visited:Map<String, Bool>):Bool {
		if (visited.exists(current.instanceId))
			return false;
		visited.set(current.instanceId, true);
		for (tagCase in current.cases) {
			for (payload in tagCase.payload) {
				final dependency = payload.valueType.enumValue();
				if (dependency != null && (dependency == target || reaches(dependency, target, visited)))
					return true;
			}
		}
		return false;
	}

	function appendDependencies(value:CPreparedBodyEnumInstance, result:Array<CPreparedBodyEnumInstance>, emitted:Map<String, Bool>):Void {
		if (emitted.exists(value.instanceId))
			return;
		for (tagCase in value.cases) {
			for (payload in tagCase.payload) {
				final dependency = payload.valueType.enumValue();
				if (dependency != null && !payload.indirect)
					appendDependencies(dependency, result, emitted);
			}
		}
		emitted.set(value.instanceId, true);
		result.push(value);
	}

	static function enumHasPayload(definition:EnumType, parameters:Array<Type>, position:Position, fail:(Position, String) -> Void, node:String):Bool {
		for (name in definition.names) {
			final field = definition.constructs.get(name);
			if (field == null)
				return rejected(fail, position, "" + node + ":enum-constructor-missing:" + enumPath(definition) + "." + name);
			if (constructorSignature(definition, parameters, field, fail, node).arguments.length > 0)
				return true;
		}
		return false;
	}

	static function constructorSignature(definition:EnumType, parameters:Array<Type>, field:EnumField, fail:(Position, String) -> Void,
			node:String):{arguments:Array<{name:String, type:Type}>, result:Type} {
		final applied = TypeTools.applyTypeParameters(field.type, definition.params, parameters);
		return switch applied {
			case TFun(arguments, result): {
					arguments: arguments.map(argument -> {name: argument.name, type: argument.t}),
					result: result
				};
			case TEnum(_, _): {arguments: [], result: applied};
			case _: rejected(fail, field.pos, "" + node + ":invalid-enum-constructor-type:" + enumPath(definition) + "." + field.name);
		};
	}

	static function displayName(definition:EnumType, argumentKeys:Array<String>):String
		return argumentKeys.length == 0 ? enumPath(definition) : enumPath(definition) + "<" + argumentKeys.join(",") + ">";

	static function enumPath(definition:EnumType):String
		return definition.pack.concat([definition.name]).join(".");

	static function moduleSourcePath(modulePath:String):String
		return modulePath.split(".").join("/") + ".hx";

	static function identifierOrNull(symbols:CSymbolRegistry, request:Null<CSymbolRequest>):Null<CIdentifier>
		return request == null ? null : symbols.identifierFor(request);

	static function compareUtf8(left:String, right:String):Int {
		return reflaxe.c.CUtf8Order.compare(left, right);
	}

	static function rejected<T>(fail:(Position, String) -> Void, position:Position, node:String):T {
		fail(position, node);
		throw new CBodyEmissionError("enum rejection callback returned unexpectedly");
	}
}
#else
class CBodyEnum {
	public function new() {}
}
#end
