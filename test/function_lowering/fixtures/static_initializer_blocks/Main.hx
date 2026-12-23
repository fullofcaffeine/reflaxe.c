/**
	Compute static fields with blocks and with methods of generic objects.

	Haxe labels the block of a static initializer `Dynamic`, but its value keeps
	the type of the last expression (haxe_c-oogu.74, haxe_c-53k.11). Method
	calls there use the same dispatch plans as calls in a function
	(haxe_c-oogu.70). The runner compares the output with Eval, builds with
	sanitizers, and checks that every allocation is freed.
**/
class Cell<T> {
	final value:T;

	public function new(value:T)
		this.value = value;

	public function get():T
		return value;

	public function weight():Int
		return 1;
}

/** Overrides the methods, so a call through `Cell<Int>` depends on the object. */
class HeavyCell extends Cell<Int> {
	public function new(value:Int)
		super(value);

	override public function get():Int
		return value * 100;

	override public function weight():Int
		return 2;
}

final class Pass {
	public function new() {}

	public function same<T>(value:T):T
		return value;
}

class Main {
	static final sum:Int = {
		final first = three();
		first + 1;
	};

	static final ready:Bool = {
		var index = 0;
		while (index < 5)
			index++;
		index == 5;
	};

	static final nested:Int = {
		final outer = {
			final inner = three();
			inner * 2;
		};
		if (outer > 5)
			outer
		else
			-outer;
	};

	static final half:Float = {
		final whole = 3.0;
		whole / 2;
	};

	static final count:Int = {
		final values = [1];
		values.push(2);
		values.length;
	};

	static final caught:Int = {
		var result = 0;
		try {
			throw 9;
		} catch (error:Int) {
			result = 100 + error;
		}
		result;
	};

	static final direct:Int = new Cell<Int>(6).get();

	static final cells:Int = {
		final number = new Cell<Int>(4);
		final text = new Cell<String>("abc");
		final pass = new Pass();
		number.get() + text.get().length + pass.same(10) + pass.same("four").length;
	};

	static final chosen:Int = {
		final list:Array<Cell<Int>> = [new HeavyCell(3), new Cell<Int>(6)];
		var total = 0;
		for (cell in list)
			total += cell.get() + cell.weight();
		total;
	};

	static final called:Int = {
		final cell = new Cell<Int>(5);
		twice(factor -> cell.get() * factor);
	};

	static function three():Int
		return 3;

	static function twice(run:Int->Int):Int
		return run(2) + run(3);

	static function main():Void {
		Sys.println("blocks " + sum + " " + ready + " " + nested + " " + half + " " + count + " " + caught);
		Sys.println("cells " + direct + " " + cells + " " + chosen + " " + called);
	}
}
