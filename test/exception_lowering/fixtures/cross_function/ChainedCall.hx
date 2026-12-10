/** The throw escapes through an intermediate function that has no try. */
class ChainedCall {
	static function boom(c:Bool):Int {
		if (c)
			throw 9;
		return 1;
	}

	/** Calls `boom` outside any try, so `boom`'s throw escapes from here too. */
	static function middle(c:Bool):Int {
		return boom(c) + 1;
	}

	static function inner(c:Bool):Int {
		try {
			return middle(c);
		} catch (e:Int) {
			return 100;
		}
	}

	static function main():Void {
		Sys.println(inner(true));
	}
}
