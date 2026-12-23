/**
	Turn a value into an interface value when no code creates its declared class.

	`Shape` is abstract and `Plain` is ordinary, but the program creates only
	their subclasses. The object must still supply the method
	(haxe_c-oogu.72). The runner compares the output with Eval, builds with
	sanitizers, and checks that every allocation is freed.
**/
interface Measured {
	function measure(scale:Int):Int;
	function tag():String;
}

/** A child interface, so that one value also passes through a parent interface. */
interface Drawn extends Measured {
	function draw():Int;
}

abstract class Shape implements Drawn {
	public function new() {}

	public abstract function measure(scale:Int):Int;

	public function tag():String
		return "shape";

	/** Pass `this`, whose declared class is never created. */
	public function draw():Int
		return Main.measured(this) + measure(1);
}

class Square extends Shape {
	final side:Int;

	public function new(side:Int) {
		super();
		this.side = side;
	}

	public function measure(scale:Int):Int
		return side * side * scale;
}

class Line extends Shape {
	public function new()
		super();

	public function measure(scale:Int):Int
		return scale;

	override public function tag():String
		return "line";
}

/** Not abstract, but the program creates only `Special`. */
class Plain implements Measured {
	public function new() {}

	public function measure(scale:Int):Int
		return 3;

	public function tag():String
		return "plain";
}

class Special extends Plain {
	public function new()
		super();

	override public function measure(scale:Int):Int
		return 4;
}

interface Counted {
	function count():Int;
}

/** Each exact type argument needs its own interface table. */
abstract class Holder<T> implements Counted {
	final value:T;

	public function new(value:T)
		this.value = value;

	public function get():T
		return value;

	public abstract function count():Int;
}

class Number extends Holder<Int> {
	public function new(value:Int)
		super(value);

	public function count():Int
		return value;
}

class Negative extends Holder<Int> {
	public function new(value:Int)
		super(value);

	public function count():Int
		return -value;
}

class Word extends Holder<String> {
	public function new(value:String)
		super(value);

	public function count():Int
		return value.length;
}

/** Never created, and `Label` replaces its method, so no code runs this body. */
class Tagged<K> implements Counted {
	public final key:K;

	public function new(key:K)
		this.key = key;

	public function count():Int
		return 7;
}

class Label extends Tagged<String> {
	public function new()
		super("label");

	override public function count():Int
		return 100 + key.length;
}

class Base {
	public final code:Int;

	public function new(code:Int)
		this.code = code;
}

class Extended extends Base {
	public function new(code:Int)
		super(code);
}

interface Maker {
	function make():Extended;
}

class Factory {
	public function new() {}

	public function make():Base
		return new Base(1);
}

/**
	Only `super()` names this class, so it needs no interface table.

	A table entry would need the slot of `Factory.make`, which returns another
	type, and the compiler would stop.
**/
abstract class Workshop extends Factory implements Maker {
	public function new()
		super();

	override public function make():Extended
		return new Extended(2);
}

class North extends Workshop {
	public function new()
		super();

	override public function make():Extended
		return new Extended(3);
}

class South extends Workshop {
	public function new()
		super();

	override public function make():Extended
		return new Extended(4);
}

/** Keeps the interface value after the conversion. */
class Frame {
	final content:Measured;

	public function new(content:Measured)
		this.content = content;

	public function run():String
		return content.tag() + content.measure(2);
}

class Main {
	public static function measured(value:Measured):Int
		return value.measure(10);

	static function drawn(value:Drawn):String
		return value.draw() + value.tag();

	static function shape(value:Shape):String
		return drawn(value) + ":" + measured(value);

	static function plain(value:Plain):String
		return value.tag() + measured(value);

	static function counted(value:Counted):Int
		return value.count();

	static function number(value:Holder<Int>):Int
		return counted(value) * 10 + value.get();

	static function word(value:Holder<String>):Int
		return counted(value) * 10 + value.get().length;

	static function frame(value:Shape):Frame
		return new Frame(value);

	static function made(value:Maker):Int {
		final result = value.make();
		return result.code;
	}

	static function main():Void {
		final square = new Square(2);
		final line = new Line();
		Sys.println(shape(square) + " " + shape(line));
		final special = new Special();
		Sys.println(plain(special));
		final four = new Number(4);
		final minus = new Negative(5);
		final text = new Word("abc");
		Sys.println(number(four) + " " + number(minus) + " " + word(text));
		final label = new Label();
		final north = new North();
		final south = new South();
		Sys.println(counted(label) + " " + made(north) + " " + made(south));
		final shapes:Array<Shape> = [new Square(3), new Line()];
		for (value in shapes)
			Sys.println("frame " + frame(value).run());
	}
}
