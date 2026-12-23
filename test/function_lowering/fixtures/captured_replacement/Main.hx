typedef Reading = {
	final list:Array<Int>;
	final name:String;
}

enum Shape {
	Items(list:Array<Int>);
	Named(name:String);
}

/**
	Change a variable while the same expression still uses its old value.

	An expression borrows the values that it reads. A callback, or an assignment
	inside the expression, can then replace the variable and release the borrowed
	value. The compiler gives such a value its own reference (haxe_c-oogu.59 and
	haxe_c-53k.12). A parameter that a callback assigns also needs its own
	reference, because the caller still owns the value (haxe_c-oogu.60).

	The runner compares the output with Eval, builds with sanitizers, and checks
	that every allocation is freed.
**/
class Main {
	static function call(action:Void->Int):Int
		return action();

	static function size(list:Array<Int>, extra:Int):Int
		return list.length * 100 + list[0] + extra;

	static function measure(shape:Shape, extra:Int):Int
		return switch shape {
			case Items(list): list.length * 10 + extra;
			case Named(name): name.length + extra;
		};

	static function present(reading:Null<Reading>, extra:Int):Int
		return reading == null ? extra : reading.list.length * 10 + extra;

	/** A callback can use a captured Array directly (haxe_c-oogu.52). */
	static function useArray():Int {
		final list = [1, 2];
		call(() -> list.push(3));
		call(() -> list[0] += 5);
		return list.length * 10 + list[0];
	}

	static function replaceInCallback():Void {
		var text = "a" + Std.string(1);
		Sys.println(text + call(() -> {
			text = "new" + Std.string(2);
			return 1;
		}) + text);

		var reading:Reading = {list: [1], name: "r" + Std.string(1)};
		Sys.println(size(reading.list, call(() -> {
			reading = {list: [3, 4], name: "r" + Std.string(2)};
			return 1;
		})));
		Sys.println(reading.name);

		var shape = Items([1, 2, 3]);
		Sys.println(measure(shape, call(() -> {
			shape = Named("q" + Std.string(1));
			return 5;
		})));
		Sys.println(measure(shape, 0));

		var maybe:Null<Reading> = {list: [1, 2], name: "m"};
		Sys.println(present(maybe, call(() -> {
			maybe = null;
			return 5;
		})));
		Sys.println(maybe == null);
	}

	/** Haxe usually moves these assignments out of the expression; the metadata keeps them. */
	@:analyzer(ignore) static function replaceInExpression():Void {
		var text = "a" + Std.string(1);
		Sys.println(text + (text = "b" + Std.string(2)));

		var reading:Reading = {list: [1, 2], name: "x"};
		Sys.println(size(reading.list, {
			reading = {list: [1], name: "y"};
			5;
		}));

		var shape = Items([1, 2, 3]);
		Sys.println(measure(shape, {
			shape = Named("q" + Std.string(1));
			5;
		}));

		var maybe:Null<Reading> = {list: [1, 2], name: "m"};
		Sys.println(present(maybe, {
			maybe = null;
			5;
		}));
	}

	static function grow(text:String, times:Int):String {
		var index = 0;
		var result = "";
		while (index < times)
			result = result + text + call(() -> {
				text = text + "z";
				index++;
				return index;
			});
		return result + text;
	}

	static function add(number:Int, first:Bool):Int {
		if (first)
			call(() -> number += 2);
		return number;
	}

	static function other(reading:Reading):Int {
		if (reading.list.length > 0)
			call(() -> {
				reading = {list: [7, 8], name: "other"};
				return 1;
			});
		return reading.list.length;
	}

	static function rename(shape:Shape):Int {
		call(() -> {
			shape = Named("renamed");
			return 1;
		});
		return measure(shape, 0);
	}

	/** A callback that only reads a parameter can also stand in an inner block. */
	static function readOnly(text:String, first:Bool):String {
		var total = 0;
		if (first)
			total += call(() -> text.length);
		for (index in 0...2)
			total += call(() -> text.length + index);
		return text + total;
	}

	static function same(number:Int):Int
		return number;

	/** The search for replaced variables must not need more compiler stack in deep code. */
	static function deep(n:Int):Int
		return same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(same(1
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n)
			+ n);

	static function main():Void {
		Sys.println('captured: ${useArray()}');
		replaceInCallback();
		replaceInExpression();

		final text = "t" + Std.string(1);
		Sys.println(grow(text, 3));
		Sys.println(text);
		Sys.println(add(1, true));
		Sys.println(add(1, false));
		Sys.println(other({list: [1], name: "one"}));
		final shape = Items([1, 2]);
		Sys.println(rename(shape));
		Sys.println(measure(shape, 0));
		Sys.println(readOnly(text, true));
		Sys.println(readOnly("c", false));
		Sys.println(deep(2));
	}
}
