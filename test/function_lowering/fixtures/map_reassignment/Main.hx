/**
	Reject giving a map local a new value.

	A map is reference counted. Replacing one must keep the new value and
	release the old one. The compiler does not do that yet, and a plain pointer
	copy would leave the local with freed memory, so it stops instead
	(haxe_c-oogu.24).
**/
class Main {
	static function flags(k:Int):Map<Int, Bool> {
		final result:Map<Int, Bool> = [];
		result.set(k, true);
		return result;
	}

	static function main():Void {
		final first = flags(1);
		final second = flags(2);
		var chosen = first;
		if (second.exists(2))
			chosen = second;
		Sys.println(chosen.exists(2) ? "second" : "first");
	}
}
