package three.zulu;

typedef Three = {two:three.middle.Maker.Two, three:Int};

/** Needs `middle`. */
class Maker {
	public static function make(n:Int):Three
		return {two: three.middle.Maker.make(n), three: 3};
}
