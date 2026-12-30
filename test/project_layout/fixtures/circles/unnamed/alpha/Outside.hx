package unnamed.alpha;

typedef Core = {core:Int, spare:Int};

/** A record without a name stores a named record of the other module by value. */
class Outside {
	static var last = 0;

	public static function core(n:Int):Core {
		last = n;
		return {core: n, spare: 2};
	}

	public static function run(n:Int):Int {
		var pair = {shell: unnamed.zulu.Outside.shell(n), right: 1};
		if (n > 3)
			pair = {shell: unnamed.zulu.Outside.shell(2), right: 5};
		return pair.shell.core.core * 10 + pair.right;
	}
}
