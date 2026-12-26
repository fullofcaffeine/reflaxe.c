/** One alias for the only untyped boundary that this fixture needs. */
private typedef ReferenceDynamic = Dynamic;

/**
	Read null from `Dynamic` as a function and call it.

	A typed function value in generated C is never null, so a call does not test
	for it. The generated program must therefore stop at the typed read. It must
	not call address zero, which would crash.
**/
class Main {
	static function increment(value:Int):Int
		return value + 1;

	static function apply(source:ReferenceDynamic):Int {
		final callback:Int->Int = source;
		return callback(1);
	}

	static function main():Void {
		Sys.println(apply(Main.increment) == 2 ? "before" : "wrong");
		Sys.println(apply(null));
	}
}
