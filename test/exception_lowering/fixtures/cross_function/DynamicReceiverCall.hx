/** The real Haxe Dynamic receiver used only by this language-semantics fixture. */
private typedef DynamicValue = Dynamic;

/** Owns the method that the Dynamic call below reaches. */
class DynamicReceiverTarget {
	public function new() {}

	public function go(c:Bool):Int {
		if (c)
			throw 9;
		return 1;
	}
}

/**
	A method called by name on a Dynamic value whose class is known.

	haxe.c resolves `d.go(c)` to a direct call of `DynamicReceiverTarget.go`,
	which throws; Haxe returns 100 from the caller's catch.
**/
class DynamicReceiverCall {
	static function inner(c:Bool):Int {
		final d:DynamicValue = new DynamicReceiverTarget();
		try {
			final r:Int = d.go(c);
			return r;
		} catch (e:Int) {
			return 100;
		}
	}

	static function main():Void {
		Sys.println(inner(true));
	}
}
