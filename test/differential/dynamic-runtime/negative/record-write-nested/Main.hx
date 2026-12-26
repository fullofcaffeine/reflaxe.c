/** One alias for the only untyped boundary that this fixture needs. */
private typedef ReferenceDynamic = Dynamic;
private typedef Counter = {n:Int};

/**
	Reject a write through `Dynamic` to a record that another record holds.

	Eval prints true. Reading the field in generated C would copy the inner record,
	so the outer record would keep the old number.
**/
class Main {
	static function main():Void {
		final outer:ReferenceDynamic = {inner: {n: 1}};
		final inner:ReferenceDynamic = outer.inner;
		inner.n = 7;
		Sys.println(outer.inner.n == 7);
	}
}
