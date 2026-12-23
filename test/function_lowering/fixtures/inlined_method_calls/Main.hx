/**
	Several method calls that inlining puts at one source position.

	Haxe gives each call of an inlined body the position of the outer call. The
	compiler must still select the method of each call, not the one of the first.
**/
class Shape {
	final w:Int;
	final h:Int;

	public function new(w:Int, h:Int) {
		this.w = w;
		this.h = h;
	}

	public function width():Int
		return w;

	public function height():Int
		return h;

	public inline function area():Int
		return width() * 10 + height();
}

/** Overrides both methods, so that each call uses its own table slot. */
class Wide extends Shape {
	override public function width():Int
		return super.width() + 1;

	override public function height():Int
		return super.height() + 2;
}

/** Nothing can override these methods, so each call goes straight to its function. */
final class Pair {
	public function new() {}

	public function first():Int
		return 1;

	public function second():Int
		return 2;

	public inline function both():Int
		return first() * 10 + second();
}

/** One method, called for two types at one position. */
class Tag<T> {
	final value:T;

	public function new(value:T)
		this.value = value;

	public function get():T
		return value;
}

class Main {
	static inline function label(number:Tag<Int>, text:Tag<String>):String
		return text.get() + number.get();

	static inline function sum(left:Shape, right:Shape):Int
		return left.width() * 1000 + right.height() * 100 + left.height() * 10 + right.width();

	static function area(shape:Shape):Int
		return shape.area();

	static function total(left:Shape, right:Shape):Int
		return sum(left, right);

	static function main():Void {
		final plain = area(new Shape(2, 3));
		final wide = area(new Wide(2, 3));
		Sys.println("area " + plain + " " + wide);
		Sys.println("sum " + total(new Shape(1, 2), new Wide(3, 4)));
		final pair = new Pair();
		Sys.println("pair " + pair.both());
		final number = new Tag<Int>(7);
		final text = new Tag<String>("t");
		Sys.println(label(number, text));
	}
}
