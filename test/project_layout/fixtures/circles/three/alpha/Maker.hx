package three.alpha;

typedef One = {one:Int, extra:Int};
typedef Four = {three:three.zulu.Maker.Three, four:Int};

/** The circle leads through three modules: alpha, zulu, middle, alpha. */
class Maker {
	static var last = 0;

	public static function one(n:Int):One {
		last = n;
		return {one: n, extra: 0};
	}

	static function four(n:Int):Four
		return {three: three.zulu.Maker.make(n), four: 4};

	public static function run(n:Int):Int {
		final value = four(n);
		return value.three.two.one.one * 1000 + value.three.two.two * 100 + value.three.three * 10 + value.four;
	}
}
