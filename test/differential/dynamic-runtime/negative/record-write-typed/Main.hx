/** One alias for the only untyped boundary that this fixture needs. */
private typedef ReferenceDynamic = Dynamic;
private typedef Counter = {n:Int};

/**
	Reject a typed read of a record that is written through `Dynamic`.

	Eval prints 7. The typed variable in generated C would keep an older copy.
**/
class Main {
	static function main():Void {
		final view:ReferenceDynamic = {n: 1};
		final counter:Counter = view;
		view.n = 7;
		Sys.println(counter.n);
	}
}
