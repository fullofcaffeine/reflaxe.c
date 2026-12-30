package kinds.zulu;

typedef Step = {target:Null<kinds.alpha.Optionals.Point>, cost:Int};

/** Stores the optional record of the other module by value. */
class Optionals {
	static var last = 0;

	public static function step(target:Null<kinds.alpha.Optionals.Point>):Step {
		last++;
		return {target: target, cost: 1};
	}
}
