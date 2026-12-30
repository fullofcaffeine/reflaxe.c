package unnamed.zulu;

typedef Holder = {inner:{left:Int, below:Int}, h:Int};

/** Owns the named record that stores an unnamed record. */
class Inside {
	static var last = 0;

	public static function hold(n:Int):Holder {
		last = n;
		return {inner: {left: n, below: 2}, h: n};
	}
}
