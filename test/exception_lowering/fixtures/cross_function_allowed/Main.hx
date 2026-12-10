/**
	Programs the cross-function exception check must keep accepting.

	`check` lets an Int throw escape, but nothing catches it, so stopping the
	program is the correct Haxe behavior. `guarded` wraps a call to `safe`,
	which cannot throw, in a `try`. Neither needs an exception to travel to a
	caller's catch, so haxe.c compiles this program (haxe_c-53k.10).
**/
class Main {
	/** Throw when asked; called outside every try, so the throw is uncaught. */
	static function check(c:Bool):Int {
		if (c)
			throw 3;
		return 1;
	}

	/** Never throws. */
	static function safe(x:Int):Int {
		return x + 1;
	}

	/** Catch around a call that cannot throw. */
	static function guarded(x:Int):Int {
		try {
			return safe(x);
		} catch (e:Int) {
			return -1;
		}
	}

	/** Use both functions. */
	static function main():Void {
		Sys.println(guarded(1) + check(false));
	}
}
