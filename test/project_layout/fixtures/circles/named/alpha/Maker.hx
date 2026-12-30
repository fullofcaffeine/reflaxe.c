package named.alpha;

typedef Small = {v:Int, w:Int};
typedef Big = {wide:named.zulu.Maker.Wide, right:Int};

/** Two modules hold only named records of each other: Small, then Wide, then Big. */
class Maker {
	static var last = 0;

	public static function small(n:Int):Small {
		last = n;
		return {v: n, w: 2};
	}

	static function big(n:Int):Big
		return {wide: named.zulu.Maker.wide(n), right: 1};

	public static function run(n:Int):Int {
		final value = big(n);
		return value.wide.small.v * 100 + value.wide.z * 10 + value.right;
	}
}
