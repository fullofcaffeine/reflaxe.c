/**
	Call a method that a subclass replaces, from the base class.

	A private Haxe method is visible to subclasses, so they can override it. The
	base class must then reach the method of the real object. The compiler once
	called the base version directly and printed wrong numbers (haxe_c-oogu.51).
**/
class Shape {
	public var drawn:Int;

	/** The constructor already uses the method of the real object. */
	public function new()
		drawn = sides();

	function sides():Int
		return 1;

	function name():String
		return "shape";

	/** One call without and one with `this`. */
	public function describe():String
		return name() + sides() * 10 + this.sides();
}

/** This level adds nothing, so its objects use the base methods. */
class Outline extends Shape {
	public function new()
		super();
}

class Square extends Outline {
	var calls:Int = 0;

	public function new()
		super();

	override function sides():Int
		return 4;

	/** Also call the replaced version, and change the object. */
	override function name():String {
		calls++;
		return super.name() + calls;
	}
}

/** The base class declares this method without a body. */
abstract class Task {
	public function new() {}

	abstract function cost():Int;

	public function total():Int
		return cost() + 1;
}

class Build extends Task {
	public function new()
		super();

	function cost():Int
		return 6;
}

/** A call through a method table cannot fill in an optional argument yet. */
class Parser {
	public function new() {}

	function step(value:Int, by:Int = 3):Int
		return value + by;

	public function run():Int
		return step(4);
}

/** The program never creates this class, so the call below stays direct. */
class Unused extends Parser {
	public function new()
		super();

	override function step(value:Int, by:Int = 3):Int
		return 0;
}

class Main {
	static function show(shape:Shape):Void
		Sys.println(shape.describe() + ":" + shape.drawn);

	static function main():Void {
		final square = new Square();
		Sys.println('override: ${square.describe()}');
		show(square);
		show(new Outline());
		show(new Shape());
		final build = new Build();
		Sys.println(build.total());
		final parser = new Parser();
		Sys.println(parser.run());
	}
}
