import haxe.io.Bytes;

/** The real Haxe exception payload type that the runtime `try` needs. */
private typedef ExceptionPayload = Dynamic;

private typedef Named = {name:String};

private enum Label {
	Empty;
	Text(value:String);
}

/**
	Release every reference-counted value when a called function throws.

	Each `try` first creates a value, then calls `step`, which throws on every
	second turn. The value must be released once on both paths. `named` keeps it
	in a local. `temporary` passes the new value straight to a call, so only a
	hidden local of the compiler owns it while the second argument throws. The
	other functions leave the `try` through a `return`, a loop, or one `switch`
	arm, so each path must release only the values that it created.

	The test counts allocations and frees and runs with sanitizers. Eval prints
	the same totals.
**/
class Main {
	static function step(fail:Bool, payload:ExceptionPayload):Int {
		if (fail)
			throw payload;
		return 1;
	}

	static function text(k:Int):String
		return "text" + String.fromCharCode(65 + k);

	static function numbers(k:Int):Array<Int>
		return [k, 1];

	static function flags(k:Int):Map<Int, Bool> {
		final result:Map<Int, Bool> = [];
		result.set(k, true);
		return result;
	}

	static function names(k:Int):Map<String, Int> {
		final result:Map<String, Int> = [];
		result.set("key", k);
		return result;
	}

	static function bytes(k:Int):Bytes
		return Bytes.alloc(k + 1);

	static function keys(k:Int):Iterator<Int>
		return flags(k).keys();

	static function record(k:Int):Named
		return {name: text(k)};

	static function label(k:Int):Label
		return Text(text(k));

	static function optional(k:Int):Null<Named>
		return k > 9 ? null : record(k);

	static function useText(value:String, step:Int):Int
		return value.length > 0 ? step : 0;

	static function useNumbers(value:Array<Int>, step:Int):Int
		return value[1] * step;

	static function useFlags(value:Map<Int, Bool>, k:Int, step:Int):Int
		return value.exists(k) ? step : 0;

	static function useNames(value:Map<String, Int>, step:Int):Int
		return value.exists("key") ? step : 0;

	static function useBytes(value:Bytes, step:Int):Int
		return value.length > 0 ? step : 0;

	static function useKeys(value:Iterator<Int>, step:Int):Int
		return value.hasNext() ? step : 0;

	static function useRecord(value:Named, step:Int):Int
		return value.name.length > 0 ? step : 0;

	static function useLabel(value:Label, step:Int):Int
		return switch value {
			case Empty: 0;
			case Text(content): content.length > 0 ? step : 0;
		};

	static function useOptional(value:Null<Named>, step:Int):Int
		return value == null ? 0 : step;

	static function temporary(k:Int, fail:Bool):Int {
		var used = 0;
		var caught = 0;
		try {
			used += useText(text(k), step(fail, k));
		} catch (error:ExceptionPayload) {
			caught++;
		}
		try {
			used += useNumbers(numbers(k), step(fail, k));
		} catch (error:ExceptionPayload) {
			caught++;
		}
		try {
			used += useFlags(flags(k), k, step(fail, k));
		} catch (error:ExceptionPayload) {
			caught++;
		}
		try {
			used += useNames(names(k), step(fail, k));
		} catch (error:ExceptionPayload) {
			caught++;
		}
		try {
			used += useBytes(bytes(k), step(fail, k));
		} catch (error:ExceptionPayload) {
			caught++;
		}
		try {
			used += useKeys(keys(k), step(fail, k));
		} catch (error:ExceptionPayload) {
			caught++;
		}
		try {
			used += useRecord(record(k), step(fail, k));
		} catch (error:ExceptionPayload) {
			caught++;
		}
		try {
			used += useLabel(label(k), step(fail, k));
		} catch (error:ExceptionPayload) {
			caught++;
		}
		try {
			used += useOptional(optional(k), step(fail, k));
		} catch (error:ExceptionPayload) {
			caught++;
		}
		return used * 100 + caught;
	}

	static function named(k:Int, fail:Bool):Int {
		var used = 0;
		var caught = 0;
		try {
			final value = names(k);
			step(fail, k);
			used += useNames(value, 1);
		} catch (error:ExceptionPayload) {
			caught++;
		}
		try {
			final value = flags(k);
			step(fail, k);
			used += useFlags(value, k, 1);
		} catch (error:ExceptionPayload) {
			caught++;
		}
		try {
			final value = bytes(k);
			step(fail, k);
			used += useBytes(value, 1);
		} catch (error:ExceptionPayload) {
			caught++;
		}
		try {
			final value = keys(k);
			step(fail, k);
			used += useKeys(value, 1);
		} catch (error:ExceptionPayload) {
			caught++;
		}
		try {
			final value = record(k);
			step(fail, k);
			used += useRecord(value, 1);
		} catch (error:ExceptionPayload) {
			caught++;
		}
		try {
			final value = label(k);
			step(fail, k);
			used += useLabel(value, 1);
		} catch (error:ExceptionPayload) {
			caught++;
		}
		return used * 100 + caught;
	}

	/** Return from the middle of a `try`, or continue with the same owner active. */
	static function returnEarly(k:Int, fail:Bool):Int {
		try {
			final used = useText(text(k), step(fail, k));
			if (k > 2)
				return used;
		} catch (error:ExceptionPayload) {
			return 9;
		}
		return 5;
	}

	/** Leave a loop and two frames with owned records, or finish the loop. */
	static function returnFromLoop(k:Int, fail:Bool):String {
		final outer = record(k);
		try {
			final kept = record(k + 1);
			for (index in 0...3) {
				try {
					final inner = label(index);
					if (index + k > 4)
						return kept.name;
					step(fail && index == 1, k);
					useLabel(inner, 1);
				} catch (error:ExceptionPayload) {
					if (k == 1)
						return outer.name;
				}
			}
		} catch (error:ExceptionPayload) {
			return "outer";
		}
		return "end";
	}

	/** Give each `switch` arm its own owners. */
	static function choose(k:Int, fail:Bool):Int {
		var result = 0;
		try {
			switch (k) {
				case 0:
					result = useText(text(k), 1);
				case 1, 2:
					final value = record(k);
					result = useRecord(value, step(fail, k));
				case 3:
					return useText(text(k), step(fail, k));
				case _:
					result = useNumbers(numbers(k), step(fail, k)) + 6;
			}
			return result;
		} catch (error:ExceptionPayload) {
			return 20;
		}
	}

	static function main():Void {
		var temporaries = 0;
		var locals = 0;
		var early = 0;
		var chosen = 0;
		var texts = "";
		for (k in 0...6) {
			temporaries += temporary(k, k % 2 == 1);
			locals += named(k, k % 2 == 1);
			early = early * 10 + returnEarly(k, k % 2 == 1);
			chosen = chosen * 3 + choose(k, k % 2 == 1);
			texts += returnFromLoop(k, k % 2 == 1);
		}
		Sys.println('temporaries:$temporaries locals:$locals early:$early chosen:$chosen texts:$texts');
	}
}
