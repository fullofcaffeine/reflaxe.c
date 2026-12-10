/**
	A throw that leaves its function while a caller is ready to catch it.

	In Haxe, `inner(true)` returns 100: the Int thrown by `boom` reaches the
	caller's `catch (e:Int)`. haxe.c lowers an exact (non-Dynamic) throw with no
	local handler as a fail-stop, and calls carry no exception failure edge, so
	the caller's catch could never run. Until cross-function propagation exists,
	haxe.c must reject this program instead of compiling one that aborts
	(haxe_c-53k.10).
**/
class Main {
	/** Throw an Int when asked; no handler in this function can catch it. */
	static function boom(c:Bool):Int {
		if (c)
			throw 9;
		return 1;
	}

	/** Catch the Int thrown by a called function. */
	static function inner(c:Bool):Int {
		try {
			final n = boom(c);
			return n;
		} catch (e:Int) {
			return 100;
		}
	}

	/** Print the caught result so the program uses both functions. */
	static function main():Void {
		Sys.println(inner(true));
	}
}
