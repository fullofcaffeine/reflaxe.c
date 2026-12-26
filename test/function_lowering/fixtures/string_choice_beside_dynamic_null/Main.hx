/** One alias for the only untyped boundary that this fixture needs. */
private typedef NullableDynamic = Dynamic;

/**
	Use a String that a conditional chooses beside one real Dynamic value, a null.

	The null needs the Dynamic runtime, but not the garbage collector. The compiler
	also prepares a type for the String choice, although it creates no Dynamic value
	from it. That type would need a collector header that this program does not have
	(haxe_c-oogu.95). So the compiler must drop each unused type, also when another
	Dynamic type stays.

	`answer` must not read its parameter. A null test reads every Dynamic type, and
	a Dynamic String or object needs the collector. Each of them hides the error.
**/
class Main {
	static function answer(ignored:NullableDynamic):Int
		return 42;

	static function main():Void {
		for (index in 0...4)
			Sys.println(index > 1 ? "late" + index : "early");
		Sys.println(answer(null) == 42 ? "answered" : "wrong");
	}
}
