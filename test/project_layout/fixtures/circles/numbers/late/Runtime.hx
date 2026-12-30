package numbers.late;

typedef Pair = {left:Int, right:Int};

/** Returns an optional number, whose C struct belongs to the module `Screen`. */
class Runtime {
	static var reads = 0;

	public static function integer(value:Int):Null<Int> {
		reads++;
		return value > 3 ? value : null;
	}

	public static function pair(value:Int):Pair {
		reads++;
		return {left: value, right: reads};
	}
}
