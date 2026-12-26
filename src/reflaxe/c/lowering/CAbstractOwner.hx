package reflaxe.c.lowering;

#if (macro || reflaxe_runtime)
import haxe.macro.Type;

/**
	Recognizes calls to methods of one abstract, such as `c.Atomic`.

	Haxe compiles the methods of `abstract Atomic` into a hidden class named
	`Atomic_Impl_`. Reading that class with `Ref.get()` rebuilds its complete
	description, but most calls belong to other classes. The name therefore
	rejects them first, and only a class with the fitting name is read. The read
	still decides: a user class may also be called `Atomic_Impl_`.
**/
class CAbstractOwner {
	/** True when `reference` is the implementation class of the abstract at `abstractPath`. */
	public static function isImplementationOf(reference:Ref<ClassType>, abstractPath:String):Bool {
		final abstractName = abstractPath.substr(abstractPath.lastIndexOf(".") + 1);
		if (!StringTools.endsWith(reference.toString(), abstractName + "_Impl_"))
			return false;
		return switch reference.get().kind {
			case KAbstractImpl(owner): owner.toString() == abstractPath;
			case _: false;
		};
	}
}
#else
class CAbstractOwner {
	private function new() {}
}
#end
