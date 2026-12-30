package named.zulu;

typedef Wide = {small:named.alpha.Maker.Small, z:Int};

/** Owns the middle record of the circle. */
class Maker {
	public static function wide(n:Int):Wide
		return {small: named.alpha.Maker.small(n), z: n};

	public static function run(n:Int):Int
		return wide(n).z;
}
