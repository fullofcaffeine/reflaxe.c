/** A constructor body whose own try catches a called function's throw. */
class GuardedBox {
	public var value:Int;

	public function new(c:Bool) {
		try {
			value = ConstructorTry.boom(c);
		} catch (e:Int) {
			value = 100;
		}
	}
}

class ConstructorTry {
	public static function boom(c:Bool):Int {
		if (c)
			throw 9;
		return 1;
	}

	static function main():Void {
		Sys.println(new GuardedBox(true).value);
	}
}
