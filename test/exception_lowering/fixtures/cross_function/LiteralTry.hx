/** A function literal whose own try catches a called function's throw. */
class LiteralTry {
	static function boom(c:Bool):Int {
		if (c)
			throw 9;
		return 1;
	}

	static function apply(f:Bool->Int, c:Bool):Int {
		return f(c);
	}

	static function main():Void {
		Sys.println(apply(c -> {
			try {
				return boom(c);
			} catch (e:Int) {
				return 100;
			}
		}, true));
	}
}
