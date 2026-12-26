/** A constructor that calls a throwing function, constructed inside a typed catch. */
class CallingBox {
	public final value:Int;

	public function new(c:Bool) {
		value = ConstructorCall.boom(c);
	}
}

class ConstructorCall {
	public static function boom(c:Bool):Int {
		if (c)
			throw 9;
		return 1;
	}

	static function inner(c:Bool):Int {
		try {
			return new CallingBox(c).value;
		} catch (e:Int) {
			return 100;
		}
	}

	static function main():Void {
		Sys.println(inner(true));
	}
}
