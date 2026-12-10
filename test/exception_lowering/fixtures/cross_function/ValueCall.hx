/** A call through a function value whose target lets a throw escape. */
class ValueCall {
	static function boom(c:Bool):Int {
		if (c)
			throw 9;
		return 1;
	}

	static function inner(f:Bool->Int, c:Bool):Int {
		try {
			return f(c);
		} catch (e:Int) {
			return 100;
		}
	}

	static function main():Void {
		Sys.println(inner(c -> boom(c), true));
	}
}
