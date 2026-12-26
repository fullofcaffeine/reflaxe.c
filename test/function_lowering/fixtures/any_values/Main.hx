/**
	Keep values of type `Any`, and read them back with their exact type.

	`Any` is `Dynamic` without field access, so generated C stores both the same
	way. The compiler must plan the same conversions for both
	(haxe_c-53k.15). The runner compares the output with Eval, builds with
	sanitizers, and checks that every allocation is freed.
**/
typedef AnyValue = Any;
typedef DynamicValue = Dynamic;

class Point {
	public final x:Int;

	public function new(x:Int)
		this.x = x;
}

typedef Holder = {
	final item:AnyValue;
}

class Main {
	static function same(value:AnyValue):AnyValue
		return value;

	static function next(value:AnyValue):Int
		return (value : Int) + 1;

	static function wrap(point:Point):AnyValue
		return point;

	static function apply(run:AnyValue->Int, value:AnyValue):Int
		return run(value);

	/** Throw a value that a local of type `Any` holds. */
	static function stopAt(step:Int):Void {
		final payload:AnyValue = step;
		if (step > 0)
			throw payload;
	}

	static function attempt(step:Int):String {
		try {
			stopAt(step);
		} catch (error:AnyValue) {
			return "caught";
		}
		return "finished";
	}

	static function main():Void {
		final number:Int = same(4);
		final half:Float = same(2.5);
		final flag:Bool = same(true);
		final text:String = same("ab");
		Sys.println("values " + number + " " + half + " " + flag + " " + text);
		final point:Point = wrap(new Point(3));
		final nothing:AnyValue = null;
		final open:DynamicValue = 5;
		final closed:AnyValue = open;
		Sys.println(point.x + " " + (nothing == null) + " " + next(closed));
		final holder:Holder = {item: 6};
		final item:Int = holder.item;
		final list:Array<AnyValue> = [1, "x"];
		final first:Int = list[0];
		final second:String = list[1];
		Sys.println(item + " " + first + second);
		final kept:AnyValue = 3;
		Sys.println(apply(value -> next(value) + next(kept), 20));
		Sys.println(attempt(1) + " " + attempt(0));
	}
}
