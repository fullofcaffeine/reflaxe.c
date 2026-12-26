/** A throw from inside a catch body escapes its function. */
class CatchBodyThrow {
	/** The catch body throws again; no enclosing catch in this function takes it. */
	static function relay(c:Bool):Int {
		try {
			if (c)
				throw 1;
			return 1;
		} catch (e:Int) {
			throw e + 8;
		}
	}

	static function inner(c:Bool):Int {
		try {
			return relay(c);
		} catch (e:Int) {
			return 100;
		}
	}

	static function main():Void {
		Sys.println(inner(true));
	}
}
