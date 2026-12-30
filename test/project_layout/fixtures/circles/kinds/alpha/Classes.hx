package kinds.alpha;

/** A C struct of a subclass begins with the complete struct of its base class. */
class Base {
	public var base:Int;

	public function new(base:Int)
		this.base = base;
}

/** Its base class is in the other module, and the base of that class is here again. */
class Leaf extends kinds.zulu.Classes.Middle {
	public var leaf:Int;

	public function new(n:Int) {
		super(n);
		leaf = 3;
	}
}

/** Runs the class circle. */
class Classes {
	public static function run(n:Int):Int {
		final value = new Leaf(n);
		return value.base * 100 + value.middle * 10 + value.leaf;
	}
}
