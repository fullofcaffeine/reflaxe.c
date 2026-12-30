package unnamed.alpha;

typedef Box = {holder:unnamed.zulu.Inside.Holder, k:Int};

/** Both modules use the unnamed record that `Holder` stores by value. */
class Inside {
	static var last = 0;

	static function box(n:Int):Box {
		last = n;
		return {holder: unnamed.zulu.Inside.hold(n), k: n};
	}

	public static function run(n:Int):Int {
		var pair = {left: n, below: 1};
		if (n > 3)
			pair = {left: 1, below: 5};
		final value = box(n);
		return value.holder.inner.left * 100 + value.k * 10 + pair.below;
	}
}
