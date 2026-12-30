package kinds.alpha;

typedef Point = {px:Int, py:Int};
typedef Path = {step:kinds.zulu.Optionals.Step, length:Int};

/** `Null<Point>` is a C struct that stores a flag and the complete record. */
class Optionals {
	static var last = 0;

	static function point(n:Int):Null<Point> {
		last = n;
		return n > 3 ? {px: n, py: 1} : null;
	}

	static function path(n:Int):Path
		return {step: kinds.zulu.Optionals.step(point(n)), length: 2};

	public static function run(n:Int):Int {
		final value = path(n);
		final target = value.step.target;
		return target == null ? 0 : target.px * 100 + value.step.cost * 10 + value.length;
	}
}
