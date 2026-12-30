package kinds.alpha;

/** An enum with values is a C struct and can be part of a circle. */
enum Shape {
	Empty;
	Round(radius:Int);
}

typedef Drawing = {frame:kinds.zulu.Enums.Frame, scale:Int};

/** Runs the enum circle. */
class Enums {
	static var last = 0;

	static function drawing(n:Int):Drawing {
		last = n;
		return {frame: kinds.zulu.Enums.frame(n > 3 ? Round(n) : Empty), scale: 2};
	}

	public static function run(n:Int):Int {
		final value = drawing(n);
		return switch value.frame.shape {
			case Empty: 0;
			case Round(radius): radius * 100 + value.frame.border * 10 + value.scale;
		};
	}
}
