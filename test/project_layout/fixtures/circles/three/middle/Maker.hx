package three.middle;

typedef Two = {one:three.alpha.Maker.One, two:Int};

/** Needs `alpha`. */
class Maker {
	public static function make(n:Int):Two
		return {one: three.alpha.Maker.one(n), two: 2};
}
