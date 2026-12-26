package reflaxe.c.lowering;

#if (macro || reflaxe_runtime)
import haxe.macro.Type;
import haxe.macro.TypeTools;

/**
	Recognizes the exact root `Date` type owned by the Haxe standard library.

	Date is nominal and stores its canonical timestamp in the target-owned Haxe
	class. The compiler keeps ordinary object identity and intervenes only for
	fresh factory allocation and hosted services. Central recognition prevents a
	user class named Date in another package from receiving those privileges.
**/
class CBodyDateRecognition {
	private function new() {}

	/** Return true only for the root standard-library Date declaration. */
	public static function isCoreDate(reference:Ref<ClassType>):Bool {
		return reference.toString() == "Date";
	}

	/** Recognize a declaration already read by a caller without repeating the compiler bridge. */
	public static function isCoreDateClass(value:ClassType):Bool {
		return value.pack.length == 0 && value.name == "Date";
	}

	/**
		Return true only when a type resolves to the root Date without parameters.

		Parameterless Eval values need no macro-bridge conversion. Parameterized
		and wrapped types keep Haxe's nested-type evaluation and failure behavior.
	**/
	public static function isCoreDateType(type:Type):Bool {
		#if eval
		switch type {
			case TInst(reference, parameters) if (parameters.length == 0):
				return isCoreDate(reference);
			case TAbstract(_, parameters) if (parameters.length == 0):
				return false;
			case _:
		}
		#end
		return switch TypeTools.follow(type) {
			case TInst(reference, parameters): parameters.length == 0 && isCoreDate(reference);
			case _: false;
		};
	}

	/** Recognize only the standard `haxe.Timer` declaration. */
	public static function isCoreTimer(reference:Ref<ClassType>):Bool {
		return reference.toString() == "haxe.Timer";
	}

	/** Recognize only the C target's private hosted Date service owner. */
	public static function isDateHost(reference:Ref<ClassType>):Bool {
		return reference.toString() == "c.internal.DateHost" || CAbstractOwner.isImplementationOf(reference, "c.internal.DateHost");
	}
}
#else
class CBodyDateRecognition {
	private function new() {}
}
#end
