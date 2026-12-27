package reflaxe.c.lowering;

#if (macro || reflaxe_runtime)
import haxe.crypto.Sha256;
import haxe.macro.Expr.Position;
import reflaxe.c.CompilationContext;
import reflaxe.c.ast.CAST.CIdentifier;
import reflaxe.c.ir.HxcIR;
import reflaxe.c.ir.HxcSourceSpan;
import reflaxe.c.lowering.CBodyAggregate.CBodyValueKind;
import reflaxe.c.lowering.CBodyAggregate.CBodyValueType;
import reflaxe.c.naming.CSymbolRegistry;
import reflaxe.c.naming.CSymbolRequest;

/** Module anchor for direct tagged optional-value representation planning. */
class CBodyOptional {
	private function new() {}
}

/**
	One nullable direct value before its private C names are finalized.

	Haxe permits `null` for values whose selected C carrier is a value, including
	a closed record, a closed enum, or the immutable String view. Those C carriers
	have no shared null spelling, so the compiler records the distinction explicitly
	as a presence flag plus the payload. This plan is not a heap object and adds no
	allocation.
**/
class CPreparedBodyOptional {
	public final semanticKey:String;
	public final digest:String;
	public final planId:String;
	public final payload:CBodyValueType;
	public final ownerModule:String;
	public final source:HxcSourceSpan;
	public final position:Position;
	public final typeRequest:CSymbolRequest;
	public final presenceRequest:CSymbolRequest;
	public final payloadRequest:CSymbolRequest;

	/**
		Whether copying or dropping the present payload needs retain/destroy work.

		This starts from the payload's lifetime when the optional is first prepared,
		but whole-program representation planning can later decide that a record or
		enum payload is traced by the collector instead of reference-counted.
		`CBodyOptionalRegistry.recomputeManagedLifetimes` re-settles it in the same
		fixed point as records and enums, before any function body is built.
	**/
	public var managedLifetime:Bool;

	public var retainRequest:Null<CSymbolRequest> = null;
	public var destroyRequest:Null<CSymbolRequest> = null;
	public var retainParameterRequest:Null<CSymbolRequest> = null;
	public var destroyParameterRequest:Null<CSymbolRequest> = null;
	public var retainStatusRequest:Null<CSymbolRequest> = null;

	public function new(semanticKey:String, digest:String, payload:CBodyValueType, ownerModule:String, source:HxcSourceSpan, position:Position,
			typeRequest:CSymbolRequest, presenceRequest:CSymbolRequest, payloadRequest:CSymbolRequest, managedLifetime:Bool) {
		this.semanticKey = semanticKey;
		this.digest = digest;
		this.planId = 'optional.$digest';
		this.payload = payload;
		this.ownerModule = ownerModule;
		this.source = source;
		this.position = position;
		this.typeRequest = typeRequest;
		this.presenceRequest = presenceRequest;
		this.payloadRequest = payloadRequest;
		this.managedLifetime = managedLifetime;
	}

	/** Semantic HxcIR retains both the payload type and tagged representation. */
	public inline function irType():HxcIRTypeRef
		return IRTNullable(payload.irType, IRNTagged);

	public function retainImplementationId():Null<String>
		return managedLifetime ? ("" + lifecycleImplementationPrefix() + ":retain") : null;

	public function destroyImplementationId():Null<String>
		return managedLifetime ? ("" + lifecycleImplementationPrefix() + ":destroy") : null;

	/** Keep the managed Bytes family independently visible to HxcIR validation. */
	private function lifecycleImplementationPrefix():String
		return payload.bytesValue() == null ? 'optional-lifecycle:$planId' : 'optional-lifecycle:bytes:$planId';
}

/** Final strict-C names for one direct optional value. */
class CLoweredBodyOptional {
	public final prepared:CPreparedBodyOptional;
	public final cTag:CIdentifier;
	public final presenceName:CIdentifier;
	public final payloadName:CIdentifier;
	public final retainName:Null<CIdentifier>;
	public final destroyName:Null<CIdentifier>;
	public final retainParameterName:Null<CIdentifier>;
	public final destroyParameterName:Null<CIdentifier>;
	public final retainStatusName:Null<CIdentifier>;

	public function new(prepared:CPreparedBodyOptional, cTag:CIdentifier, presenceName:CIdentifier, payloadName:CIdentifier, retainName:Null<CIdentifier>,
			destroyName:Null<CIdentifier>, retainParameterName:Null<CIdentifier>, destroyParameterName:Null<CIdentifier>, retainStatusName:Null<CIdentifier>) {
		this.prepared = prepared;
		this.cTag = cTag;
		this.presenceName = presenceName;
		this.payloadName = payloadName;
		this.retainName = retainName;
		this.destroyName = destroyName;
		this.retainParameterName = retainParameterName;
		this.destroyParameterName = destroyParameterName;
		this.retainStatusName = retainStatusName;
	}
}

/** Request-local registry that deduplicates optional values by payload type. */
class CBodyOptionalRegistry {
	final context:CompilationContext;
	final bySemanticKey:Map<String, CPreparedBodyOptional> = [];

	public function new(context:CompilationContext) {
		this.context = context;
	}

	/** Count optional representations prepared so far without finalizing names. */
	@:noCompletion
	public function preparedCount():Int
		return countValues(bySemanticKey);

	/**
		Prepare the optional wrapper for one already-admitted direct value.

		The payload check is recursive. Unmanaged values need no lifecycle work. A
		managed closed record or enum is admitted only after it has one complete
		typed retain/destroy plan. Managed Bytes uses its exact runtime retain/release
		pair. In either case, the presence flag guards every ownership operation.
	**/
	public function require(payload:CBodyValueType, ownerModule:String, sourcePath:String, position:Position, fail:(Position, String) -> Void,
			node:String):CPreparedBodyOptional {
		final payloadAggregate = payload.aggregateValue();
		final payloadEnum = payload.enumValue();
		final payloadBytes = payload.bytesValue();
		final managedLifetime = (payloadAggregate != null && payloadAggregate.managedLifetime)
			|| (payloadEnum != null && payloadEnum.managedLifetime)
			|| payloadBytes != null;
		if (!isDirectUnmanaged(payload) && !managedLifetime) {
			fail(position, "" + node + ":payload-requires-direct-unmanaged-value:" + payload.cSpelling);
			throw new CBodyEmissionError("direct optional rejection callback returned unexpectedly");
		}
		final semanticKey = "direct-optional-v1(" + payload.cSpelling + ")";
		final existing = bySemanticKey.get(semanticKey);
		if (existing != null)
			return existing;
		final digest = Sha256.encode(semanticKey);
		final typeRequest = new CSymbolRequest(CSKType, ["compiler", "optional", digest], CNSTag("translation-unit"), CSVInternal, null, [], [], null,
			["optional", readablePayload(payload)]);
		context.symbols.register(typeRequest);
		final presenceRequest = memberRequest(typeRequest, "has-value", 0, ["has", "value"]);
		final payloadRequest = memberRequest(typeRequest, "value", 1, ["value"]);
		context.symbols.register(presenceRequest);
		context.symbols.register(payloadRequest);
		// The wrapper is part of the payload's representation, not of whichever
		// function happened to mention `Null<T>` first. Owning it beside T keeps
		// split/package headers deterministic and prevents accidental module cycles.
		final representationOwner = if (payloadAggregate != null) payloadAggregate.ownerModule else if (payloadEnum != null) payloadEnum.ownerModule else
			if (payloadBytes != null) payloadBytes.ownerModule else staticStringOwner(payload, ownerModule);
		final prepared = new CPreparedBodyOptional(semanticKey, digest, payload, representationOwner, HaxeSourceSpan.fromPosition(position, sourcePath),
			position, typeRequest, presenceRequest, payloadRequest, managedLifetime);
		if (managedLifetime)
			registerLifecycle(prepared);
		bySemanticKey.set(semanticKey, prepared);
		return prepared;
	}

	static function countValues<T>(values:Map<String, T>):Int {
		var count = 0;
		for (_ in values)
			count++;
		return count;
	}

	/**
		Re-settle every optional's lifetime from its payload's current lifetime.

		Returns whether any optional changed, so the representation fixed point can
		run another round: a record field of optional type depends on this answer.
		An optional that becomes managed gets its lifecycle names here. One that
		stops being managed keeps any names it already reserved, but the emitter
		writes lifecycle code only for managed optionals.
	**/
	public function recomputeManagedLifetimes():Bool {
		var changed = false;
		for (value in canonicalOptionals()) {
			final managed = payloadHasManagedLifetime(value.payload);
			if (value.managedLifetime != managed) {
				value.managedLifetime = managed;
				changed = true;
			}
			if (managed && value.retainRequest == null)
				registerLifecycle(value);
		}
		return changed;
	}

	static function payloadHasManagedLifetime(payload:CBodyValueType):Bool {
		final payloadAggregate = payload.aggregateValue();
		final payloadEnum = payload.enumValue();
		return (payloadAggregate != null && payloadAggregate.managedLifetime)
			|| (payloadEnum != null && payloadEnum.managedLifetime)
			|| payload.bytesValue() != null;
	}

	public function canonicalOptionals():Array<CPreparedBodyOptional> {
		final values = [for (value in bySemanticKey) value];
		values.sort((left, right) -> compareUtf8(left.semanticKey, right.semanticKey));
		return values;
	}

	/**
		Lower every optional to final C names.

		Lifecycle names are exposed only for optionals that are still managed after
		representation planning. An optional that stopped needing retain/destroy may
		have reserved names earlier; leaving them null here makes "no lifecycle code"
		structural instead of relying on every emitter check.
	**/
	public function finalize(symbols:CSymbolRegistry):Array<CLoweredBodyOptional>
		return canonicalOptionals().map(value -> {
			final managed = value.managedLifetime;
			new CLoweredBodyOptional(value, symbols.identifierFor(value.typeRequest), symbols.identifierFor(value.presenceRequest),
				symbols.identifierFor(value.payloadRequest), !managed
				|| value.retainRequest == null ? null : symbols.identifierFor(value.retainRequest), !managed || value.destroyRequest == null ? null : symbols.identifierFor(value.destroyRequest),
				!managed
				|| value.retainParameterRequest == null ? null : symbols.identifierFor(value.retainParameterRequest), !managed || value.destroyParameterRequest == null ? null : symbols.identifierFor(value.destroyParameterRequest),
				!managed
				|| value.retainStatusRequest == null ? null : symbols.identifierFor(value.retainStatusRequest));
		});

	function registerLifecycle(value:CPreparedBodyOptional):Void {
		final root = ["compiler", "optional", value.digest, "lifecycle"];
		value.retainRequest = new CSymbolRequest(CSKMethod, root.concat(["retain"]), CNSOrdinary("translation-unit"), CSVInternal, null, [], [], 0,
			["optional", value.digest.substr(0, 8), "retain"]);
		value.destroyRequest = new CSymbolRequest(CSKMethod, root.concat(["destroy"]), CNSOrdinary("translation-unit"), CSVInternal, null, [], [], 1,
			["optional", value.digest.substr(0, 8), "destroy"]);
		context.symbols.register(value.retainRequest);
		context.symbols.register(value.destroyRequest);
		value.retainParameterRequest = lifecycleLocal(value.retainRequest, "value", 0);
		value.destroyParameterRequest = lifecycleLocal(value.destroyRequest, "value", 0);
		value.retainStatusRequest = lifecycleLocal(value.retainRequest, "operation_status", 1);
	}

	function lifecycleLocal(owner:CSymbolRequest, role:String, ordinal:Int):CSymbolRequest {
		final request = new CSymbolRequest(CSKLocal, owner.qualifiedName.concat([role]), CNSOrdinary(owner.stableKey()), CSVInternal, null, [], [], ordinal,
			[role]);
		context.symbols.register(request);
		return request;
	}

	static function isDirectUnmanaged(value:CBodyValueType):Bool {
		return switch value.kind {
			case CBVKPrimitive(mapping): mapping.irType != IRTVoid && mapping.irType != IRTString && mapping.irType != IRTManagedString;
			case CBVKStaticString(_): true;
			case CBVKManagedString(_): false;
			case CBVKEnum(enumValue): !enumValue.managedLifetime;
			case CBVKAggregate(aggregate):
				var direct = aggregate.fields.length > 0;
				for (field in aggregate.fields)
					if (!isDirectRecordField(field.type))
						direct = false;
				direct;
			case CBVKOptional(optional): !optional.managedLifetime;
			case _:
				false;
		};
	}

	/**
		Whether one record field keeps the record copyable without retain/destroy.

		Besides direct unmanaged values, a field may hold a collector-traced Array
		or class: copying the record copies the pointer, and the collector (through
		the record's exact roots and trace) keeps the object alive. Accepting these
		here keeps admission independent of when the optional is first required,
		before or after whole-program planning hands such Arrays to the collector.
	**/
	static function isDirectRecordField(value:CBodyValueType):Bool {
		return switch value.kind {
			case CBVKArray(array): array.managedByCollector;
			case CBVKClass(classValue, _): classValue.managedByCollector;
			case _: isDirectUnmanaged(value);
		};
	}

	static function readablePayload(payload:CBodyValueType):String {
		final aggregate = payload.aggregateValue();
		if (aggregate != null)
			return aggregate.displayName == null ? "record" : aggregate.displayName;
		final enumValue = payload.enumValue();
		if (enumValue != null)
			return enumValue.displayName;
		final stringIdentity = payload.staticStringIdentity();
		return stringIdentity == null ? "value" : stringIdentity;
	}

	/** Own an abstract String wrapper beside its declaration when possible. */
	static function staticStringOwner(payload:CBodyValueType, fallback:String):String {
		final identity = payload.staticStringIdentity();
		return identity != null && identity.indexOf(".") != -1 ? identity : fallback;
	}

	static function memberRequest(owner:CSymbolRequest, role:String, ordinal:Int, readable:Array<String>):CSymbolRequest
		return new CSymbolRequest(CSKField, owner.qualifiedName.concat([role]), CNSMember(owner.stableKey()), CSVInternal, null, [], [], ordinal, readable);

	static function compareUtf8(left:String, right:String):Int {
		return reflaxe.c.CUtf8Order.compare(left, right);
	}
}
#else
class CBodyOptional {
	public function new() {}
}
#end
