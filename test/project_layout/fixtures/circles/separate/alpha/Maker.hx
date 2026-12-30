package separate.alpha;

/** Creates the three records. */
class Maker {
	static var last = 0;

	static function small(n:Int):Small {
		last = n;
		return {v: n, first: 2};
	}

	static function big(n:Int):Big
		return {wide: {small: small(n), third: n + 1}, second: 3};

	public static function run(n:Int):Int {
		final value = big(n);
		return value.wide.small.v * 100 + value.wide.third * 10 + value.second;
	}
}
