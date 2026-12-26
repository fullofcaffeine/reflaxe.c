/** Lets the same method be called through an interface value. */
private interface Producer {
	function flags(k:Int):Map<Int, Bool>;
	function numbers(k:Int):Array<Int>;
}

/** Returns new values from methods. */
private final class Maker implements Producer {
	public function new() {}

	public function flags(k:Int):Map<Int, Bool> {
		final result:Map<Int, Bool> = [];
		result.set(k, true);
		return result;
	}

	public function numbers(k:Int):Array<Int>
		return [k, k + 1];

	public function count(map:Map<Int, Bool>, k:Int):Int
		return map.exists(k) ? 1 : 0;
}

/**
	Return reference-counted values from every kind of call.

	Each call hands its caller one reference. The caller must release it exactly
	once, whether it stores the result, ignores it, passes it on, or uses it as a
	receiver. The test counts allocations and frees, so a lost reference fails it,
	and AddressSanitizer reports a reference that is released too early.

	The program prints one total per value kind. Eval prints the same totals.
**/
class Main {
	static function flags(k:Int):Map<Int, Bool> {
		final result:Map<Int, Bool> = [];
		result.set(k, true);
		return result;
	}

	static function names(k:Int):Map<String, Int> {
		final result:Map<String, Int> = [];
		result.set("key", k);
		return result;
	}

	static function numbers(k:Int):Array<Int>
		return [k, k + 1];

	static function has(map:Map<Int, Bool>, k:Int):Int
		return map.exists(k) ? 1 : 0;

	/** The argument still belongs to the caller, so returning it adds a reference. */
	static function same(map:Map<Int, Bool>):Map<Int, Bool>
		return map;

	static function again(k:Int):Map<Int, Bool>
		return flags(k);

	/** One path returns a local; the other must release it. */
	static function either(k:Int):Map<Int, Bool> {
		final first = flags(k);
		if (k > 2)
			return first;
		return flags(k + 1);
	}

	static function callFlags(make:Int->Map<Int, Bool>, k:Int):Int {
		make(k);
		final kept = make(k);
		return has(kept, k);
	}

	static function callNames(make:Int->Map<String, Int>, k:Int):Int {
		make(k);
		final kept = make(k);
		return kept.exists("key") ? 1 : 0;
	}

	static function callNumbers(make:Int->Array<Int>, k:Int):Int {
		make(k);
		final kept = make(k);
		return kept[0] + make(k).length;
	}

	/** Pass call results straight to a function value. */
	static function applyFlags(use:(Map<Int, Bool>, Int) -> Int, map:Map<Int, Bool>, k:Int):Int
		return use(same(map), k) + use(flags(k), k);

	static function first(values:Array<Int>):Int
		return values[0];

	/** The called function returns its argument, so the result must keep it alive. */
	static function throughValue(pass:Array<Int>->Array<Int>, k:Int):Array<Int>
		return pass([k, k + 1]);

	static function sameNumbers(values:Array<Int>):Array<Int>
		return values;

	static function applyNumbers(use:Array<Int>->Int, make:Int->Array<Int>, k:Int):Int
		return use(make(k)) + use([k, 1]);

	/** The iterator owns a snapshot, so it outlives the map it came from. */
	static function keysOf(k:Int):Iterator<Int>
		return flags(k).keys();

	static function callKeys(make:Int->Iterator<Int>, k:Int):Int {
		make(k);
		var sum = 0;
		for (key in make(k))
			sum += key;
		return sum;
	}

	/** Leave a loop while a call result is the receiver of its condition. */
	static function search(limit:Int):Int {
		var k = 0;
		while (flags(k).exists(k)) {
			k++;
			if (flags(k).exists(3))
				continue;
			if (flags(k).exists(limit))
				break;
			if (names(k).exists("missing"))
				return -1;
		}
		return k;
	}

	/** Each turn takes one arm, so only the values of that arm are released. */
	static function chooseArm(limit:Int):Int {
		var total = 0;
		var k = 0;
		while (k < limit) {
			switch (k) {
				case 0:
					final small = numbers(k);
					total += small[1];
				case 2:
					final large = numbers(k);
					total += large[0] * 10;
				case 3:
					total += numbers(k).length;
				case _:
					total += 100;
			}
			k++;
		}
		return total;
	}

	static function forward(make:Int->Array<Int>, k:Int):Array<Int>
		return make(k);

	static function main():Void {
		final maker = new Maker();
		final producer:Producer = maker;
		var maps = 0;
		var texts = 0;
		var keys = 0;
		var arrays = 0;
		for (k in 0...5) {
			flags(k);
			final kept = flags(k);
			final shared = same(kept);
			maps += has(shared, k) + has(same(shared), k) + has(flags(k), k) + has(again(k), k);
			final chosen = either(k);
			maps += has(chosen, k) + has(chosen, k + 1);
			if (flags(k).exists(k))
				maps++;
			maps += callFlags(flags, k);
			maker.flags(k);
			producer.flags(k);
			final made = maker.flags(k);
			final produced = producer.flags(k);
			maps += has(made, k) + has(produced, k);

			maps += applyFlags(has, kept, k) + maker.count(flags(k), k);
			maps += has(flags(k).copy(), k);
			keys += callKeys(keysOf, k) + search(k + 4);

			names(k);
			if (names(k).exists("key"))
				texts++;
			texts += callNames(names, k);

			maker.numbers(k);
			producer.numbers(k);
			arrays += applyNumbers(first, numbers, k) + throughValue(sameNumbers, k)[1];
			arrays += callNumbers(numbers, k) + forward(numbers, k)[1] + producer.numbers(k).length;
		}
		arrays += chooseArm(maker.numbers(4)[1]);
		Sys.println('maps:$maps texts:$texts keys:$keys arrays:$arrays');
	}
}
