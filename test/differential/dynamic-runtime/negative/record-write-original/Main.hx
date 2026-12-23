/** One alias for the only untyped boundary that this fixture needs. */
private typedef ReferenceDynamic = Dynamic;
private typedef Counter = {n:Int};

/**
	Reject a write through `Dynamic` to a record that a typed variable also holds.

	Eval prints 7, because both names mean one object. Generated C would write to
	a copy and print 1.
**/
class Main {
	static function main():Void {
		final counter:Counter = {n: 1};
		final view:ReferenceDynamic = counter;
		view.n = 7;
		Sys.println(counter.n);
	}
}
