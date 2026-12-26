/**
 * Exercises whole-value replacement of authored Array locals.
 *
 * A `var` that holds an ordinary Array owns one shared container reference,
 * and its scope-exit cleanup releases whatever container the local holds
 * last. Replacing the local must acquire the incoming container before it
 * releases the previous one, so aliases, `local = alias`, and loop-carried
 * replacement stay valid. Each function returns a small value that `Main`
 * compares with the expected Haxe result; Eval runs the same program as the
 * independent oracle.
 *
 * The compiler admits this for a reference-counted Array local that it
 * declared with an owner. Array parameters that the body assigns, locals that
 * borrow an enum payload, and Array<Class> locals keep exact `HXC1001`
 * rejections under `negative/`.
 */
final class ArrayLocalReplacement {
	/** Replace a local with a fresh literal; 4 is the only element left. */
	public static function freshReplacement():Int {
		var values = [1, 2, 3];
		values = [4];
		return values.length * 10 + values[0];
	}

	/**
	 * Replace a local with a caller-owned Array and return it.
	 *
	 * The push goes through the shared container, so the caller sees 9 at the
	 * end of its own Array. The returned value is another alias to `source`.
	 */
	public static function borrowedReplacement(source:Array<Int>):Array<Int> {
		var values = [0];
		values = source;
		values.push(9);
		return values;
	}

	/** Replace a local through an alias to its own container; the container stays alive. */
	public static function aliasReplacement():Int {
		var labels = ["keep"];
		final same = labels;
		labels = same;
		labels.push("more");
		return same.length * 10 + labels[0].length;
	}

	/** Grow a list by replacing the local with a fresh copy on every iteration. */
	public static function loopReplacement(count:Int):Array<Int> {
		var list:Array<Int> = [];
		for (index in 0...count)
			list = appended(list, index * index);
		return list;
	}

	/** Copy `source` and add one value; the caller receives a fresh owner. */
	static function appended(source:Array<Int>, value:Int):Array<Int> {
		final copy = source.copy();
		copy.push(value);
		return copy;
	}

	/** Replace the local in one branch only, then read it after the join. */
	public static function branchReplacement(replace:Bool):Int {
		var values = [5, 6];
		if (replace)
			values = [7];
		return values[values.length - 1];
	}

	/** Return early after a replacement; the caller owns the newest container. */
	public static function earlyReturn(stop:Bool):Array<String> {
		var names = ["first"];
		names = ["second", "third"];
		if (stop)
			return names;
		names = [];
		return names;
	}

	/** Replace the local with a value that control flow selects. */
	public static function conditionalReplacement(useFresh:Bool, borrowed:Array<Int>):Array<Int> {
		var values = [0];
		values = useFresh ? [73] : borrowed;
		return values;
	}

	/**
	 * Replace the local while a `for` loop walks it.
	 *
	 * Haxe's `for` over an Array local reads the local again on every pass; it
	 * does not copy it. After the first pass the local holds [100], whose
	 * length 1 ends the loop, so the result is 1 * 1000 + 100. Eval gives the
	 * same value, and the loop never reads the released first container.
	 */
	public static function replaceWhileIterating():Int {
		var values = [1, 2, 3];
		var sum = 0;
		for (value in values) {
			sum += value;
			values = [100];
		}
		return sum * 1000 + values[0];
	}

	/**
	 * Replace a String Array local inside a `while` loop with `continue` and `break`.
	 *
	 * Each pass drops the previous container and its String elements. The
	 * loop stops after the third replacement, so the result is "c3".
	 */
	public static function loopJumpReplacement():String {
		var parts = ["start"];
		var round = 0;
		while (true) {
			round++;
			parts = ["c" + round];
			if (round < 3)
				continue;
			break;
		}
		return parts[0];
	}

	/**
	 * Replace a local inside larger expressions, after an earlier operand read it.
	 *
	 * Haxe's static analyzer moves each assignment into its own statement before
	 * haxe.c sees it, so these shapes compile; without the analyzer they fail
	 * closed (see `negative/nested_local_replacement`). Haxe evaluates operands
	 * left to right: `push` goes to the old container,
	 * `pair` receives the old and the new container, and the literal holds the
	 * old and the new String Array. The result packs the observed values:
	 * old length 2 with 2 appended, pair 225, and "ac".
	 */
	public static function nestedReplacement():String {
		var values = [1];
		final old = values;
		values.push((values = [2, 3]).length);
		var numbers = [1, 2];
		final total = pair(numbers, numbers = [5]);
		var labels = ["a"];
		final nested = [labels, (labels = ["b", "c"])];
		return old.length
			+ ":"
			+ old[1]
			+ ":"
			+ values.length
			+ ":"
			+ total
			+ ":"
			+ numbers.length
			+ ":"
			+ nested[0][0] + nested[1][1] + ":" + labels.length;
	}

	/** Combine the first Array's length and second element with the second Array's first element. */
	static function pair(first:Array<Int>, second:Array<Int>):Int
		return first.length * 100 + first[1] * 10 + second[0];
}
