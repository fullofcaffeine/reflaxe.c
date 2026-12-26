/**
	A `dynamic` method called inside a typed catch.

	The method's declared body is its initial value, and haxe.c calls that body
	directly, so its throw reaches the caller's catch in Haxe.
**/
class DynamicStaticMethod {
	static dynamic function boom(c:Bool):Int {
		if (c)
			throw 9;
		return 1;
	}

	static function inner(c:Bool):Int {
		try {
			return boom(c);
		} catch (e:Int) {
			return 100;
		}
	}

	static function main():Void {
		Sys.println(inner(true));
	}
}
