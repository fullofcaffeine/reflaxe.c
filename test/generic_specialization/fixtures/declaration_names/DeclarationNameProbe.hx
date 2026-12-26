#if macro
import haxe.macro.Context;
import haxe.macro.Type;
import haxe.macro.TypedExprTools;
import reflaxe.c.lowering.CAbstractOwner;
import reflaxe.c.lowering.CBodyArray.CBodyArrayRecognition;
import reflaxe.c.lowering.CBodyBytes.CBodyBytesRecognition;
import reflaxe.c.lowering.CBodyDate.CBodyDateRecognition;
import reflaxe.c.lowering.CBodyIntMap.CBodyIntMapRecognition;
import reflaxe.c.lowering.CBodyIntrinsicReceiver;
import reflaxe.c.lowering.CBodyStringMap.CBodyStringMapRecognition;
import reflaxe.c.lowering.CBodyTypedMap.CBodyTypedMapRecognition;

/**
	Checks the rule that lets the compiler recognize a declaration by its name.

	The compiler compares `Ref.toString()` with a fixed path, because reading the
	declaration with `Ref.get()` rebuilds it on every call. This is only correct
	while the text equals package plus name for every kind of declaration. The
	probe also proves that a user type with a standard short name is not taken
	for the standard type.
**/
class DeclarationNameProbe {
	/** Names seen so far, with the module that declares each one. */
	static final modules:Map<String, String> = [];

	/** Wait until Haxe has typed the complete program. */
	public static function check():Void
		Context.onAfterTyping(inspect);

	static function inspect(types:Array<ModuleType>):Void {
		for (type in types)
			switch type {
				case TClassDecl(reference):
					final value = reference.get();
					name("class", reference.toString(), value);
					recognize(reference);
					switch value.kind {
						case KAbstractImpl(owner):
							require(value.name == owner.get().name + "_Impl_", 'hidden class ${reference.toString()} has another name');
							require(CAbstractOwner.isImplementationOf(reference, owner.toString()), '${reference.toString()} lost its abstract');
						case _:
					}
					for (field in value.statics.get().concat(value.fields.get())) {
						final body = field.expr();
						if (body != null)
							visit(body);
					}
				case TEnumDecl(reference):
					name("enum", reference.toString(), reference.get());
				case TTypeDecl(reference):
					name("typedef", reference.toString(), reference.get());
				case TAbstract(reference):
					name("abstract", reference.toString(), reference.get());
			}
		for (path in ["left._One.Hidden", "left._Two.Hidden", "left.Second", "right.Second", "id.T"])
			require(modules.exists("class " + path), 'class $path was not checked');
		for (path in ["left._One.HiddenView", "left._Two.HiddenView"])
			require(modules.exists("abstract " + path), 'abstract $path was not checked');
	}

	/** The printed name must equal package plus name and belong to one module only. */
	static function name(kind:String, printed:String, value:BaseType):Void {
		require(printed == value.pack.concat([value.name]).join("."), '$kind prints another name: $printed');
		final key = '$kind $printed';
		final known = modules.get(key);
		require(known == null || known == value.module, '$key belongs to $known and ${value.module}');
		modules.set(key, value.module);
	}

	/** Each recognizer accepts exactly one path. */
	static function recognize(reference:Ref<ClassType>):Void {
		final path = reference.toString();
		exact(path, "Array", CBodyArrayRecognition.isCoreArray(reference));
		exact(path, "String", CBodyIntrinsicReceiver.isCoreString(reference));
		exact(path, "haxe.io.Bytes", CBodyBytesRecognition.isCoreBytes(reference));
		exact(path, "Date", CBodyDateRecognition.isCoreDate(reference));
		exact(path, "haxe.Timer", CBodyDateRecognition.isCoreTimer(reference));
		exact(path, "haxe.ds.IntMap", CBodyIntMapRecognition.isIntMap(reference));
		exact(path, "haxe.ds.StringMap", CBodyStringMapRecognition.isStringMap(reference));
		exact(path, "haxe.ds.ObjectMap", CBodyTypedMapRecognition.family(reference) == CBTMObject);
		require(!CAbstractOwner.isImplementationOf(reference, "c.Atomic"), '$path was taken for c.Atomic');
	}

	static function exact(path:String, expected:String, recognized:Bool):Void
		require(recognized == (path == expected), '$path was ${recognized ? "" : "not "}taken for $expected');

	/** Check class and field names at their uses, including type parameters. */
	static function visit(expression:TypedExpr):Void {
		switch expression.t {
			case TInst(reference, _):
				final value = reference.get();
				require(reference.toString() == value.pack.concat([value.name]).join("."), 'a use prints another name: ${reference.toString()}');
				if (value.kind.match(KTypeParameter(_)))
					recognize(reference);
			case _:
		}
		switch expression.expr {
			case TField(_, FInstance(_, _, field) | FStatic(_, field) | FAnon(field) | FClosure(_, field)):
				require(field.toString() == field.get().name, 'field prints another name: ${field.toString()}');
			case _:
		}
		TypedExprTools.iter(expression, visit);
	}

	static function require(condition:Bool, problem:String):Void
		if (!condition)
			Context.fatalError(problem, Context.currentPos());
}
#end
