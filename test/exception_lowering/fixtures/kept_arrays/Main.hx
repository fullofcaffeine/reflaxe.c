import c.CArray;
import c.Span;

/** The real Haxe exception payload type that the runtime `try` needs. */
private typedef ExceptionPayload = Dynamic;

/**
	Keep the last elements of a stack array that changes inside a `try`.

	C cannot copy an array with one assignment, and a span changes it through its
	address. The compiler therefore pins the array in memory. Eval has no `CArray`,
	so the test gives the expected line.
**/
class Main {
	static function step(fail:Bool, payload:ExceptionPayload):Int {
		if (fail)
			throw payload;
		return 1;
	}

	static function direct(k:Int, fail:Bool):Int {
		var items:CArray<Int, Length4> = CArray.zero(4);
		try {
			items[0] = 10;
			items[1] = k;
			step(fail, k);
			items[0] = 100;
		} catch (error:ExceptionPayload) {
			return items[0] * 2 + items[1];
		}
		return items[0];
	}

	static function throughSpan(k:Int, fail:Bool):Int {
		var items:CArray<Int, Length4> = CArray.zero(4);
		var view:Span<Int> = items.span();
		try {
			view[0] = k * 10;
			step(fail, k);
			view[0] = 1;
		} catch (error:ExceptionPayload) {
			return view[0] * 2;
		}
		return view[0];
	}

	static function main():Void {
		Sys.println('arrays:${direct(2, true)}:${direct(2, false)}:${throughSpan(2, true)}:${throughSpan(2, false)}');
	}
}
