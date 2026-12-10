/**
	A built-in method runs a callback that lets a throw escape.

	`Array.sort` has no Haxe body here, but it calls the comparator, which calls
	`boom` outside any try of its own. Haxe returns 100; the caller's catch
	must not be skipped.
**/
class ArraySortCallback {
	static function boom(value:Int):Int {
		if (value > 1)
			throw 9;
		return value;
	}

	static function inner(values:Array<Int>):Int {
		try {
			values.sort((a, b) -> boom(a) - boom(b));
			return values[0];
		} catch (e:Int) {
			return 100;
		}
	}

	static function main():Void {
		Sys.println(inner([3, 1, 2]));
	}
}
