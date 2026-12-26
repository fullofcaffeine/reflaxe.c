class Base {
	public function new() {}

	public function score():Int
		return 1;

	public function report():Int
		return score() * 10;
}

class Box<T> extends Base {
	public var value:T;

	final all:Array<T>;

	public function new(value:T) {
		super();
		this.value = value;
		all = [value, value];
	}

	public function put(next:T):Void {
		value = next;
		all.push(next);
	}

	public function count():Int
		return all.length;

	override public function score():Int
		return 20 + all.length;
}

/** Give the superclass one concrete type. */
class IntBox extends Box<Int> {
	public function new()
		super(4);

	override public function score():Int
		return super.score() * 2 + value;
}

/** Give the superclass another concrete type, and inherit its method. */
class TextBox extends Box<String> {
	public function new(text:String)
		super(text + Std.string(1));
}

/** Pass one of two type parameters to the superclass. */
class PairBox<K, V> extends Box<V> {
	public final keys:Array<K>;

	public function new(key:K, value:V) {
		super(value);
		keys = [key, key, key];
	}

	override public function score():Int
		return super.score() + keys.length;
}

/** Add a second generic level with a mix of an own type and a fixed type. */
class NamedBox<K> extends PairBox<K, Int> {
	public function new(key:K)
		super(key, 7);
}

/** The topmost class can be generic too, and its constructor can be empty. */
class Maker<T> {
	public function new() {}

	public function list(value:T):Array<T>
		return [value];

	public function label():String
		return "maker";
}

class TextMaker extends Maker<String> {
	override public function label():String
		return super.label() + "-text";
}

class IntMaker extends Maker<Int> {
	public function doubled(value:Int):Int
		return list(value)[0] * 2;
}

/**
	Extend a generic class with concrete types.

	`super(...)` and inherited methods must use the copy of the generic class for
	the types in the `extends` clause (haxe_c-oogu.58). The runner compares the
	output with Eval, builds with sanitizers, and checks that every allocation is
	freed.
**/
class Main {
	static function main():Void {
		final numbers = new IntBox();
		numbers.put(9);
		Sys.println('superclass: ${numbers.report()}');
		Sys.println(numbers.score());
		Sys.println(numbers.count());
		Sys.println(numbers.value);

		final text = new TextBox("t");
		text.put("u" + Std.string(2));
		Sys.println(text.report());
		Sys.println(text.value);

		final pair = new PairBox<String, Bool>("k", true);
		Sys.println(pair.report());
		final named = new NamedBox<String>("n");
		Sys.println(named.report());
		Sys.println(named.keys[2]);

		final maker = new TextMaker();
		Sys.println(maker.label());
		Sys.println(maker.list("m")[0]);
		final doubler = new IntMaker();
		Sys.println(doubler.doubled(21));
	}
}
