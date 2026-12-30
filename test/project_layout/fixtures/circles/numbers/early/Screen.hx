package numbers.early;

typedef View = {pair:numbers.late.Runtime.Pair, extra:Int};

/**
	Uses `Null<Int>` first, so this module owns its C struct.

	The struct stores nothing of this module, but `Runtime` returns it and then
	needs the header of `Screen`. `Screen` needs the header of `Runtime` for `Pair`.
	The packages `early` and `late` keep their names in every run: with another
	order `Runtime` would own the struct and no circle would exist.
**/
class Screen {
	static var calls = 0;

	public static function choose(selected:Null<Int>):Int {
		calls++;
		return selected == null ? -1 : selected + calls;
	}

	/** The parameter keeps `View` a C struct; Haxe can split a local record into variables. */
	static function total(view:View):Int {
		calls++;
		return view.pair.left * 10 + view.pair.right + view.extra;
	}

	public static function run(n:Int):Int
		return choose(numbers.late.Runtime.integer(n)) * 1000 + total({pair: numbers.late.Runtime.pair(n), extra: 100});
}
