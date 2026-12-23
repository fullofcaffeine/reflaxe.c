/**
	Use outer variables in callbacks with zero, one and two parameters.

	The compiler generates a value and a local for each captured variable. Their
	numbers come from two counters, and with no parameters both counters were
	equal, so two C variables got one name and the C build stopped
	(haxe_c-oogu.50). The runner compares the output with Eval, builds with
	sanitizers, and checks that every allocation is freed.
**/
class Main {
	static function run(action:Void->Void):Void {
		action();
	}

	static function give(action:Int->Void):Void {
		action(5);
	}

	static function giveTwo(action:(Int, Int) -> Void):Void {
		action(2, 3);
	}

	static function read(action:Void->Int):Int
		return action();

	/** One, two and three captured variables without a parameter. */
	static function none():Int {
		var count = 1;
		run(() -> count = 2);
		var other = 10;
		run(() -> {
			count++;
			other += count;
		});
		var last = 100;
		run(() -> last += count * other);
		return last;
	}

	static function some():Int {
		var total = 0;
		var calls = 0;
		give(value -> total += value);
		give(value -> {
			total += value;
			calls++;
		});
		giveTwo((left, right) -> {
			total += left * right;
			calls++;
		});
		return total * 10 + calls;
	}

	/** The variable holds a String that the program builds at run time. */
	static function text(digit:Int):String {
		var name = "name" + digit;
		run(() -> name = name + "!");
		return name + read(() -> name.length);
	}

	static inline function add(first:Int):Int {
		var sum = first;
		run(() -> sum += first);
		return sum;
	}

	/**
		Haxe unrolls this loop and inlines both calls of `add`.

		The copies of each callback have one source position but other constants
		and variables, so each copy needs its own generated function.
	**/
	static function copies():Int {
		var total = 1;
		for (index in 0...3)
			run(() -> total = total * 10 + index);
		return total + add(3) * 10000 + add(70);
	}

	/** Each concrete type needs its own callback, because `last` can have another type. */
	static function latest<T>(first:T, second:T):T {
		var last = first;
		run(() -> last = second);
		return last;
	}

	static function main():Void {
		Sys.println('callback: ${none()}');
		Sys.println(copies());
		Sys.println(latest(1, 2));
		Sys.println(latest("one", "two"));
		Sys.println(some());
		Sys.println(text(4));
	}
}
