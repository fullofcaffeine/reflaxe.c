/**
	Negative fixture: replacing an Array parameter stays rejected.

	A parameter can borrow its caller's container without an owner of its own,
	so haxe.c does not admit an Array parameter that the body assigns. It
	reports the exact `mutable-parameter-type-not-admitted` HXC1001 before the
	assignment is lowered, and leaves no output.
**/
final class Main {
	static function main():Void {
		replace([1]);
	}

	static function replace(values:Array<Int>):Void {
		values = [2];
	}
}
