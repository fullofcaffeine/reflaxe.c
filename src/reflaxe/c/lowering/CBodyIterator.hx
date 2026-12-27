package reflaxe.c.lowering;

#if (macro || reflaxe_runtime)
import haxe.crypto.Sha256;
import haxe.io.Bytes;
import haxe.macro.Expr.Position;
import haxe.macro.Type;
import haxe.macro.TypeTools;
import reflaxe.c.ir.HxcIR;
import reflaxe.c.ir.HxcSourceSpan;
import reflaxe.c.lowering.CBodyAggregate.CBodyValueType;
import reflaxe.c.lowering.CBodyEmissionError;
import reflaxe.c.semantics.CDeclarationFacts;

/**
	Owns the exact standard `Iterator<T>` representation used by collection APIs.

	Haxe defines Iterator as a structural typedef, but map-produced iterators need
	one shared cursor that can cross ordinary calls and returns. This registry
	recognizes the standard typedef before anonymous-record lowering can mistake
	its two methods for stored fields. Each element specialization remains visible
	in HxcIR while all specializations share one opaque runtime reference carrier.
**/
class CBodyIterator {
	private function new() {}
}

/** The two standard concrete Array cursor classes admitted by haxe.c. */
enum CBodyArrayIteratorKind {
	CBAIValues;
	CBAIKeyValues;
}

/**
	Recognizes only Haxe's pinned Array iterator classes.

	These classes are generic implementation details of the standard library, not
	permission to specialize arbitrary generic classes. Their C carrier can share
	the existing managed Iterator reference because both APIs expose one aliased
	cursor; construction selects live Array behavior instead of a map snapshot.
**/
class CBodyIteratorRecognition {
	public static function arrayKind(reference:Ref<ClassType>):Null<CBodyArrayIteratorKind> {
		return arrayKindPath(reference.toString());
	}

	/** Classify an already-read declaration using the same exact standard-library identity. */
	public static function arrayKindClass(definition:ClassType):Null<CBodyArrayIteratorKind> {
		return arrayKindPath(definition.pack.concat([definition.name]).join("."));
	}

	static function arrayKindPath(path:String):Null<CBodyArrayIteratorKind> {
		return switch path {
			case "haxe.iterators.ArrayIterator": CBAIValues;
			case "haxe.iterators.ArrayKeyValueIterator": CBAIKeyValues;
			case _: null;
		};
	}

	/** Recognize the pinned generic map key/value cursor implementation. */
	public static function isMapKeyValue(reference:Ref<ClassType>):Bool {
		return reference.toString() == "haxe.iterators.MapKeyValueIterator";
	}
}

/** Maps one iterator element through the normal typed body-value boundary. */
typedef CBodyIteratorElementResolver = (Type, Position, String, String, (Position, String) -> Void, String) -> CBodyValueType;

/** One exact standard `Iterator<T>` specialization before C syntax is selected. */
class CPreparedBodyIterator {
	public final semanticKey:String;
	public final digest:String;
	public final declarationId:String;
	public final instanceId:String;
	public final element:CBodyValueType;
	public final ownerModule:String;
	public final source:HxcSourceSpan;
	public final position:Position;

	/** Create the immutable typed carrier plan after validating its element. */
	public function new(semanticKey:String, digest:String, element:CBodyValueType, ownerModule:String, source:HxcSourceSpan, position:Position) {
		this.semanticKey = semanticKey;
		this.digest = digest;
		this.declarationId = 'type.haxe-iterator.$digest';
		this.instanceId = 'instance.haxe-iterator.$digest';
		this.element = element;
		this.ownerModule = ownerModule;
		this.source = source;
		this.position = position;
	}

	/** Describe the shared-cursor reference without choosing its C pointer type. */
	public function declaration():HxcIRTypeDeclaration
		return {
			id: declarationId,
			displayName: "Iterator<" + element.cSpelling + ">",
			kind: IRTKReference,
			source: source
		};

	/** Preserve the unboxed element type and managed iterator runtime intent. */
	public function instance():HxcIRTypeInstance
		return {
			id: instanceId,
			declarationId: declarationId,
			arguments: [element.irType],
			representation: IRRManaged("iterator"),
			source: source
		};
}

/** Request-local registry for exact standard Iterator specializations. */
class CBodyIteratorRegistry {
	final resolveElement:CBodyIteratorElementResolver;
	final bySemanticKey:Map<String, CPreparedBodyIterator> = [];

	/** Create isolated iterator specialization storage for one compile request. */
	public function new(resolveElement:CBodyIteratorElementResolver) {
		this.resolveElement = resolveElement;
	}

	/** Count prepared Iterator specializations without exposing compiler objects. */
	@:noCompletion
	public function preparedCount():Int {
		var count = 0;
		for (_ in bySemanticKey)
			count++;
		return count;
	}

	/**
		Return null for unrelated types and map only the standard Iterator typedef.

		Arbitrary structures that happen to provide `hasNext` and `next` remain
		outside this runtime carrier. Their methods may own different state and must
		not silently acquire map-snapshot semantics.
	**/
	public function valueType(type:Type, position:Position, ownerModule:String, sourcePath:String, fail:(Position, String) -> Void,
			node:String):Null<CPreparedBodyIterator> {
		final elementType = iteratorElementType(type);
		if (elementType == null)
			return null;
		final element = resolveElement(elementType, position, ownerModule, sourcePath, fail, '$node.Iterator-element');
		final semanticKey = "haxe-iterator-v1(" + canonicalPart(element.cSpelling) + ")";
		final existing = bySemanticKey.get(semanticKey);
		if (existing != null)
			return existing;
		final digest = Sha256.encode(semanticKey);
		final prepared = new CPreparedBodyIterator(semanticKey, digest, element, ownerModule, HaxeSourceSpan.fromPosition(position, sourcePath), position);
		bySemanticKey.set(semanticKey, prepared);
		return prepared;
	}

	/** Return iterator plans in deterministic semantic-key order. */
	public function canonicalIterators():Array<CPreparedBodyIterator> {
		final values = [for (value in bySemanticKey) value];
		values.sort((left, right) -> reflaxe.c.CUtf8Order.compare(left.semanticKey, right.semanticKey));
		return values;
	}

	/** Return the value produced by one structural or concrete standard iterator. */
	static function iteratorElementType(type:Type):Null<Type>
		return switch type {
			case TType(reference, parameters) if (CDeclarationFacts.typedefPath(reference) == "Iterator"):
				parameters.length == 1 ? parameters[0] : null;
			case TType(reference, parameters) if (CDeclarationFacts.typedefPath(reference) == "KeyValueIterator"):
				final definition = reference.get();
				iteratorElementType(TypeTools.applyTypeParameters(definition.type, definition.params, parameters));
			case TInst(reference, parameters) if (CBodyIteratorRecognition.arrayKind(reference) != null):
				final definition = reference.get();
				if (parameters.length != 1) {
					null;
				} else {
					switch CBodyIteratorRecognition.arrayKind(reference) {
						case CBAIValues: parameters[0];
						case CBAIKeyValues: arrayKeyValueElement(definition, parameters);
						case null: null;
					};
				}
			case TInst(reference, parameters) if (CBodyIteratorRecognition.isMapKeyValue(reference)):
				parameters.length == 2 ? mapKeyValueElement(reference.get(), parameters) : null;
			case TMono(reference):
				final resolved = reference.get();
				resolved == null ? null : iteratorElementType(resolved);
			case TLazy(resolve): iteratorElementType(resolve());
			case _: null;
		};

	/** Read the pinned map cursor's applied `next()` pair result. */
	static function mapKeyValueElement(definition:ClassType, parameters:Array<Type>):Null<Type> {
		for (field in definition.fields.get()) {
			if (field.name != "next")
				continue;
			final applied = TypeTools.applyTypeParameters(field.type, definition.params, parameters);
			return switch applied {
				case TFun(_, result): result;
				case _: null;
			};
		}
		return null;
	}

	/** Read the pinned key/value iterator's applied `next()` result type. */
	static function arrayKeyValueElement(definition:ClassType, parameters:Array<Type>):Null<Type> {
		for (field in definition.fields.get()) {
			if (field.name != "next")
				continue;
			final applied = TypeTools.applyTypeParameters(field.type, definition.params, parameters);
			return switch applied {
				case TFun(_, result): result;
				case _: null;
			};
		}
		return null;
	}

	static function canonicalPart(value:String):String {
		final bytes = Bytes.ofString(value);
		return "" + bytes.length + ":" + value;
	}

	static function rejected<T>(fail:(Position, String) -> Void, position:Position, node:String):T {
		fail(position, node);
		throw new CBodyEmissionError("Iterator rejection callback returned unexpectedly");
	}
}
#else
class CBodyIterator {
	private function new() {}
}
#end
