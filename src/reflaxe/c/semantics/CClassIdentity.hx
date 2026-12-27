package reflaxe.c.semantics;

#if (macro || reflaxe_runtime)
import haxe.macro.Type;

/**
	Tells a declared class or interface from other types that print the same name.

	What: gives the full name of a class that the program declares, and `null`
	for a type parameter or a constant type argument.

	Why: Haxe represents all of these as `TInst`, and `Ref.toString()` can print
	one text for two of them. The type parameter `T` of a method `f<T>` prints
	`f.T`, like a class `T` in a package `f`. The constant in `Fixed<3>` prints
	`I3`, like a class `I3` without a package. Code that compares only the text
	can take one for the other and then call the wrong method.

	How: most names settle the question alone. Haxe starts a package name with a
	lower-case letter and a type name with an upper-case one. A parameter prints
	after its method, or after the type that owns it, and a constant starts with
	an upper-case letter. So a name such as `game.world.Block`, with a package of
	two or more parts, can only be a declared class. Other names need one read of
	the declaration, which is expensive in Eval, Haxe's macro interpreter.
**/
class CClassIdentity {
	/** Return the full name of a declared class or interface, or `null` for another kind of type. */
	public static function declaredPath(reference:Ref<ClassType>):Null<String> {
		final path = reference.toString();
		return namesDeclaredClass(path) || isDeclaration(reference.get().kind) ? path : null;
	}

	/**
		Tell whether the text alone excludes parameters and constants.

		`CDeclarationFacts` uses the same rule to decide which class names it can remember.
	**/
	public static function namesDeclaredClass(path:String):Bool {
		final last = path.lastIndexOf(".");
		if (last == path.indexOf("."))
			return false;
		return startsLikePackage(path, 0) && startsLikePackage(path, path.lastIndexOf(".", last - 1) + 1);
	}

	/** A package part can start with underscores; the first letter decides. */
	static function startsLikePackage(path:String, start:Int):Bool {
		var index = start;
		while (path.charCodeAt(index) == "_".code)
			index++;
		final code = path.charCodeAt(index);
		return code != null && code >= "a".code && code <= "z".code;
	}

	static function isDeclaration(kind:ClassKind):Bool
		return switch kind {
			case KTypeParameter(_) | KExpr(_): false;
			case _: true;
		};
}
#end
