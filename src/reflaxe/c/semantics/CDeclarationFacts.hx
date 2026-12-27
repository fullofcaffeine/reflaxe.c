package reflaxe.c.semantics;

#if (macro || reflaxe_runtime)
import haxe.macro.Type;

/**
	Remembers a few small facts about each Haxe declaration for one compilation.

	What: names and yes/no answers, such as "is this class an interface?" or
	"what is the full name of this enum?".

	Why: the compiler runs in Eval, Haxe's macro interpreter. There, every
	`Ref.get()` copies the whole declaration: all fields, metadata, and
	documentation. An enum with many constructors costs several hundred
	kilobytes, even when the caller compares only its name. Lowering asks the
	same question about the same declaration thousands of times.

	How: the first question about a declaration still calls `Ref.get()`, because
	that call can finish building a type or report its error. This module then
	keeps the facts under the declaration path that the cheap `Ref.toString()`
	prints. `beginRequest` and `endRequest` bound the memory to one compilation,
	so a compiler server never sees an answer from an earlier program. With no
	active request, every question reads the declaration.

	The facts hold only text, numbers, and Booleans. They hold no compiler
	object: a kept type would make two anonymous-record references equal that are
	distinct when read separately, and that would change what callers observe.
	A caller that needs fields, types, or a position reads the declaration itself.

	Classes, enums, abstracts, and typedefs have separate maps, so one kind can
	never answer for another. Classes need one more rule, because Haxe also
	represents type parameters and constant type arguments as classes, and both
	can print the name of a real class. `CClassIdentity` knows which names exclude
	that, such as `game.world.Block`. Only those classes are remembered.

	`CClassHierarchyMemo` has the same lifetime but stays separate. It remembers
	answers that walk several classes and it also records method overrides; this
	module describes one declaration of any kind and is used outside body
	lowering too.
**/
class CDeclarationFacts {
	/** Define that disables the memory so a build can compare both costs and outputs. */
	public static inline final DISABLE_DEFINE = "reflaxe_c_test_disable_declaration_facts";

	static var classes:Null<Map<String, CClassFacts>> = null;
	static var enums:Null<Map<String, CEnumFacts>> = null;
	static var abstracts:Null<Map<String, CAbstractFacts>> = null;
	static var typedefs:Null<Map<String, String>> = null;

	/** Start one compilation with empty maps, or with none when not `enabled`. */
	public static function beginRequest(enabled:Bool):Void {
		classes = enabled ? [] : null;
		enums = enabled ? [] : null;
		abstracts = enabled ? [] : null;
		typedefs = enabled ? [] : null;
	}

	/** Drop every fact. Later questions read the declaration. */
	public static function endRequest():Void
		beginRequest(false);

	/** Describe one class, interface, or type parameter. */
	public static function ofClass(reference:Ref<ClassType>):CClassFacts {
		final memory = classes;
		final known = memory == null ? null : memory.get(reference.toString());
		if (known != null)
			return known;
		final definition = reference.get();
		final path = pathOf(definition);
		final facts:CClassFacts = {
			path: path,
			isTypeParameter: definition.kind.match(KTypeParameter(_)),
			isExtern: definition.isExtern,
			isInterface: definition.isInterface,
			hasCLayout: definition.meta.has(":c.layout")
		};
		if (memory != null && CClassIdentity.namesDeclaredClass(path))
			memory.set(path, facts);
		return facts;
	}

	/** Describe one enum. */
	public static function ofEnum(reference:Ref<EnumType>):CEnumFacts {
		final memory = enums;
		final known = memory == null ? null : memory.get(reference.toString());
		if (known != null)
			return known;
		final definition = reference.get();
		final facts:CEnumFacts = {
			path: pathOf(definition),
			name: definition.name,
			modulePath: definition.module,
			isExtern: definition.isExtern,
			parameterCount: definition.params.length
		};
		if (memory != null)
			memory.set(facts.path, facts);
		return facts;
	}

	/** Describe one abstract. */
	public static function ofAbstract(reference:Ref<AbstractType>):CAbstractFacts {
		final memory = abstracts;
		final known = memory == null ? null : memory.get(reference.toString());
		if (known != null)
			return known;
		final definition = reference.get();
		final facts:CAbstractFacts = {path: pathOf(definition), isCoreType: definition.meta.has(":coreType")};
		if (memory != null)
			memory.set(facts.path, facts);
		return facts;
	}

	/** Return the full name of one typedef. */
	public static function typedefPath(reference:Ref<DefType>):String {
		final memory = typedefs;
		final known = memory == null ? null : memory.get(reference.toString());
		if (known != null)
			return known;
		final path = pathOf(reference.get());
		if (memory != null)
			memory.set(path, path);
		return path;
	}

	static function pathOf(definition:BaseType):String
		return definition.pack.concat([definition.name]).join(".");
}

/** Facts about one class. A plain record: they have no identity and never change. */
typedef CClassFacts = {
	/** Package and name joined with dots, as `Ref.toString()` prints them. */
	final path:String;

	/** Whether this is a type parameter, which Haxe also represents as a class. */
	final isTypeParameter:Bool;

	final isExtern:Bool;
	final isInterface:Bool;

	/** Whether the class declares its C layout with `@:c.layout`. */
	final hasCLayout:Bool;
}

/** Facts about one enum. */
typedef CEnumFacts = {
	/** Package and name joined with dots. */
	final path:String;

	/** Name without the package. */
	final name:String;

	/** Path of the Haxe module that declares the enum. */
	final modulePath:String;

	final isExtern:Bool;
	final parameterCount:Int;
}

/** Facts about one abstract. */
typedef CAbstractFacts = {
	/** Package and name joined with dots. */
	final path:String;

	/** Whether `@:coreType` makes it a type without another carrier type. */
	final isCoreType:Bool;
}
#end
