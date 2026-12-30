package kinds.zulu;

typedef Frame = {shape:kinds.alpha.Enums.Shape, border:Int};

/** Stores the enum of the other module by value. */
class Enums {
	static var last = 0;

	public static function frame(shape:kinds.alpha.Enums.Shape):Frame {
		last++;
		return {shape: shape, border: 1};
	}
}
