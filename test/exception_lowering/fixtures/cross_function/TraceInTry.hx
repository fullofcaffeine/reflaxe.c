/**
	`trace` inside a try stays accepted.

	`check` lets an Int escape, uncaught. `trace` is lowered by the compiler and
	runs no Haxe body, so the catch around it never needs that exception.
**/
class TraceInTry {
	static function check(c:Bool):Int {
		if (c)
			throw 3;
		return 1;
	}

	static function guarded():Int {
		try {
			trace("guarded");
			return 2;
		} catch (e:Int) {
			return -1;
		}
	}

	static function main():Void {
		Sys.println(guarded() + check(false));
	}
}
