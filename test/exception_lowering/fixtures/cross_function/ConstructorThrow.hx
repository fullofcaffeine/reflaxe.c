/** A constructor that throws, constructed inside a typed catch. */
class ThrowingBox {
	public final value:Int;

	public function new(c:Bool) {
		if (c)
			throw 9;
		value = 1;
	}
}

class ConstructorThrow {
	static function inner(c:Bool):Int {
		try {
			return new ThrowingBox(c).value;
		} catch (e:Int) {
			return 100;
		}
	}

	static function main():Void {
		Sys.println(inner(true));
	}
}
