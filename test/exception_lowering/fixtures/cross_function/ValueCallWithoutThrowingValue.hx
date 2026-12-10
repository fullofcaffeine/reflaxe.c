/**
	A call through a function value stays accepted when no body it can reach throws.

	`check` lets an Int escape, uncaught, but no body uses it as a value. The
	only body reachable through a function value is the literal passed to
	`apply`, which cannot throw.
**/
class ValueCallWithoutThrowingValue {
	static function check(c:Bool):Int {
		if (c)
			throw 3;
		return 1;
	}

	static function apply(f:Bool->Int, c:Bool):Int {
		try {
			return f(c);
		} catch (e:Int) {
			return -1;
		}
	}

	static function main():Void {
		Sys.println(apply(c -> c ? 2 : 0, true) + check(false));
	}
}
