/** A class initializer whose try catches a called function's throw. */
class InitializerTry {
	static function boom(c:Bool):Int {
		if (c)
			throw 9;
		return 1;
	}

	static function __init__():Void {
		try {
			boom(true);
		} catch (e:Int) {
			Sys.println("caught");
		}
	}

	static function main():Void {
		Sys.println("main");
	}
}
