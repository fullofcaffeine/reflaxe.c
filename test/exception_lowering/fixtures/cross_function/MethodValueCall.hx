/** A method passed as a function value, then called inside a typed catch. */
class MethodValueCall {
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
		Sys.println(inner(boom, true));
	}
}
