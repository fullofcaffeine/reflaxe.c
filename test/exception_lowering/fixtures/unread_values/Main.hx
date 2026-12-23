/**
	Write variables that nothing reads.

	Haxe allows this, but strict C compilers reject a variable that is only
	written. The runner builds with warnings as errors and compares with Eval.
**/
private typedef ExceptionPayload = Dynamic;

enum Shape {
	Dot;
	Named(name:String);
}

class Main {
	static function stopAt(step:Int):Void {
		final payload:ExceptionPayload = step;
		if (step > 2)
			throw payload;
	}

	/** Two typed handlers that ignore their variable, inside a loop. */
	static function typed(step:Int):Int {
		while (true) {
			try {
				if (step == 1)
					throw 5;
				if (step == 2)
					throw true;
				if (step > 3)
					return step;
				step++;
				continue;
			} catch (error:Int) {
				return 10;
			} catch (flag:Bool) {
				break;
			}
		}
		return 20;
	}

	/** A runtime handler that ignores its variable. */
	static function runtime(step:Int):Int {
		var stage = 0;
		try {
			stage = 1;
			stopAt(step);
			stage = 2;
		} catch (error:ExceptionPayload) {
			return 30;
		}
		return 40;
	}

	/** Each value is replaced, but never read. */
	static function replaced(step:Int):Int {
		var text = "first" + step;
		text = "second" + step;
		var list = [step];
		list = [step, step];
		var shape = Dot;
		shape = Named("shape" + step);
		var maybe:Null<Int> = null;
		maybe = step;
		for (index in 0...3) {
			var last = index;
			if (index == step) {
				last = 7;
				return index;
			}
			last = 8;
		}
		return -1;
	}

	static function main():Void {
		for (step in 0...5)
			Sys.println("unread " + typed(step) + " " + runtime(step) + " " + replaced(step));
	}
}
