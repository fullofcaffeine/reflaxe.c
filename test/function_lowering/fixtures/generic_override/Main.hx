/**
	Calls overridden methods on objects of generic classes.

	Each concrete type, such as `Many<Int>`, needs its own method table, because
	its methods can use the type argument. The first line of the output is the
	marker that the test runner looks for.
**/
interface Counted {
	function count():Int;
	function label(text:String):String;
}

class Shape {
	public function new() {}

	public function size(scale:Int):Int
		return scale;

	/** Private, so the call in `describe` must also ask the object. */
	function name():String
		return "shape";

	public function describe():String
		return '${name()} ${size(2)}';
}

/** Overrides both methods and uses its type argument in one of them. */
class Many<T> extends Shape {
	final items:Array<T>;

	public function new(first:T) {
		super();
		items = [first, first, first];
	}

	override public function size(scale:Int):Int
		return items.length * scale;

	override function name():String
		return "many";
}

/** Overrides only one method and inherits the other one. */
class Single<T> extends Shape {
	public final value:T;

	public function new(value:T) {
		super();
		this.value = value;
	}

	override function name():String
		return "single";
}

/** Reaches its methods through an interface table. */
class Pair<T> implements Counted {
	final items:Array<T>;

	public function new(item:T)
		items = [item, item];

	public function count():Int
		return items.length;

	public function label(text:String):String
		return text + items.length;
}

class Main {
	static function show(shape:Shape):Void
		Sys.println(shape.describe());

	static function report(value:Counted):Void
		Sys.println(value.label("n") + value.count());

	static function main():Void {
		Sys.println("generic-override:");
		final plain = new Shape();
		show(plain);
		final numbers = new Many<Int>(4);
		show(numbers);
		Sys.println(numbers.describe());
		final words = new Many<String>("word");
		show(words);
		final flag = new Single<Bool>(true);
		show(flag);
		final pair = new Pair<Int>(1);
		report(pair);
		final names = new Pair<String>("a");
		report(names);
	}
}
