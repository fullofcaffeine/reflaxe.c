/** One alias for the only untyped boundary that this fixture needs. */
private typedef FlowDynamic = Dynamic;

private class Base {
	public var value:Int;

	public function new(value:Int)
		this.value = value;
}

private class Derived extends Base {}

private class Slots {
	public var left:Int = 0;
	public var right:Int = 0;
	public var text:String = "";
	public var copy:String = "";

	public function new() {}
}

private class Other {
	public var value:Int = 1;

	public function new() {}
}

/**
	Compare a Dynamic local that holds different types on different paths.

	The last assignment in the source is not always the one that ran. Each
	function changes a local in a branch, a loop, or a `try`, and then compares it.
	The answer must follow the value that the local has at run time. Eval prints
	the same lines.
**/
class Main {
	static function step(fail:Bool, payload:FlowDynamic):Int {
		if (fail)
			throw payload;
		return 1;
	}

	static function branch(i:Int):Void {
		var value:FlowDynamic = null;
		if (i == 1)
			value = "x";
		else if (i == 2)
			value = 5;
		Sys.println('branch:${value == null}:${null != value}:${value == 5}:${value == "x"}');
	}

	static function select(i:Int):Void {
		var value:FlowDynamic = 1;
		switch i {
			case 0:
				value = null;
			case 1:
				value = "x";
			case 2:
				value = 1.0;
			case _:
		}
		Sys.println('switch:${value == null}:${value == 1}:${value != 1.0}');
	}

	/** The second assignment is after the comparison in the source, but runs before it. */
	static function loop():Void {
		var value:FlowDynamic = null;
		var turn = 0;
		while (turn < 3) {
			Sys.println('loop:${value == null}:${value == turn}');
			if (turn == 1)
				value = "x";
			else
				value = turn + 1;
			turn++;
		}
	}

	/** Both sides can hold several types, and a copy has the types of its source. */
	static function both(i:Int):Void {
		var left:FlowDynamic = null;
		var right:FlowDynamic = 1;
		if (i > 1)
			left = 1.0;
		if (i % 2 == 1)
			right = null;
		final copy:FlowDynamic = left;
		Sys.println('both:${left == right}:${copy == right}:${copy == null}');
	}

	static function handler(i:Int):Void {
		var value:FlowDynamic = null;
		try {
			value = "x";
			step(i % 2 == 1, i);
			value = 5;
		} catch (error:FlowDynamic) {
			Sys.println('catch:${value == null}:${value == "x"}');
		}
		Sys.println('after:${value == null}:${value == 5}');
	}

	/** One object keeps its identity when it is also stored as its base class. */
	static function object(i:Int):Void {
		final item = new Derived(i);
		final base:Base = item;
		final second = new Derived(i);
		final other = new Other();
		final first:FlowDynamic = item;
		final distinct:FlowDynamic = second;
		var value:FlowDynamic = base;
		if (i == 1)
			value = other;
		else if (i == 2)
			value = null;
		Sys.println('object:${first == value}:${distinct == value}:${value == null}');
	}

	static inline function keep(value:FlowDynamic):FlowDynamic
		return value;

	static inline function same(left:FlowDynamic, right:FlowDynamic):Bool
		return left == right;

	/** Haxe adds casts to Dynamic when it inlines these calls. */
	static function inlined(i:Int):Void {
		var value:FlowDynamic = 1;
		if (i == 1)
			value = keep("x");
		else if (i == 2)
			value = keep(null);
		Sys.println('inline:${value == null}:${same(value, "x")}:${same(keep(1), value)}');
	}

	/** An assignment is also a value, so one line can store it several times. */
	static function chained():Void {
		final slots:FlowDynamic = new Slots();
		final other:FlowDynamic = new Slots();
		slots.left = slots.right = 5;
		slots.text = slots.copy = other.text = "t" + Std.string(1);
		final left:Int = slots.left;
		final right:Int = slots.right;
		final text:String = slots.text;
		final copy:String = slots.copy;
		final distant:String = other.text;
		Sys.println("chain:" + left + ":" + right + ":" + text + copy + distant);
	}

	static function main():Void {
		for (i in 0...4) {
			branch(i);
			select(i);
			both(i);
			handler(i);
			object(i);
			inlined(i);
		}
		loop();
		chained();
	}
}
