/**
	Reject giving a iterator local a new value.

	A iterator is reference counted. Replacing one must keep the new value and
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
		var chosen = first.keys();
		final other = second.keys();
		if (second.exists(2))
			chosen = other;
		Sys.println(chosen.hasNext() ? "more" : "done");
	}
}
