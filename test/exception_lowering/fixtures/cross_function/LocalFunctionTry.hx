/** A local function whose own try catches a called function's throw. */
class LocalFunctionTry {
	static function boom(c:Bool):Int {
		if (c)
			throw 9;
		return 1;
	}

	static function main():Void {
		function guarded(c:Bool):Int {
			try {
				return boom(c);
			} catch (e:Int) {
				return 100;
			}
		}
		Sys.println(guarded(true));
	}
}
