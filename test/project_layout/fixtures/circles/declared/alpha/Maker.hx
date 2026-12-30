package declared.alpha;

typedef Key = {key:Int, bonus:Int};

/** Only a function declaration needs the other module here, and not a stored field. */
class Maker {
	static var last = 0;

	static function find(n:Int):Null<declared.zulu.Maker.Entry> {
		last = n;
		return n > 3 ? {key: {key: n, bonus: 1}, amount: 2} : null;
	}

	public static function run(n:Int):Int {
		final value = find(n);
		return value == null ? 0 : value.key.key * 100 + value.key.bonus * 10 + declared.zulu.Maker.amount(value);
	}
}
