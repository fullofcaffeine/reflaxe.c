/** A static call inside a typed catch, to a function that throws an Int. */
class StaticCall {
	/** Throw an Int when asked; no handler here can catch it. */
	static function boom(c:Bool):Int {
		if (c)
			throw 9;
		return 1;
	}

	/** Haxe returns 100 here: the caller's catch takes the callee's Int. */
	static function inner(c:Bool):Int {
		try {
			final n = boom(c);
			return n;
		} catch (e:Int) {
			return 100;
		}
	}

	static function main():Void {
		Sys.println(inner(true));
	}
}
