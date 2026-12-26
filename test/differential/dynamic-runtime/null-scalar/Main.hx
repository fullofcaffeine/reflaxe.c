/** One alias for the only untyped boundary that this fixture needs. */
private typedef ReferenceDynamic = Dynamic;

/**
	Read the null literal from `Dynamic` as a type that has no null value.

	The generated program must stop at the read and must not print `after`. Eval
	differs on purpose: it stores null in the Bool and continues.
**/
class Main {
	static function main():Void {
		final missing:ReferenceDynamic = null;
		Sys.println("before");
		final value:Bool = missing;
		Sys.println('after:$value');
	}
}
