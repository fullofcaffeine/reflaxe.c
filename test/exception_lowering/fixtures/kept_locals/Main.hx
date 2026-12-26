/** The real Haxe exception payload type that the runtime `try` needs. */
private typedef ExceptionPayload = Dynamic;
private typedef Box = {values:Array<Int>};
private typedef Point = {x:Int, y:Int};

/** An object that can live on the C stack, with a method that changes it. */
private class Bag {
	public var values:Array<Int>;
	public var count:Int = 0;

	public function new(values:Array<Int>)
		this.values = values;

	public function put(next:Array<Int>):Void {
		values = next;
		count += 10;
	}
}

/**
	Keep the last value of a local that changes inside a `try`.

	A throw in a called function jumps back into the function with the `try`. C
	may then restore an older value of an ordinary local. For an Array that older
	value is a pointer that was already released. Each function below changes a
	local before the call that throws, and reads it in the handler and after it.

	`object` and `borrowed` change a local through its address. A copy cannot work
	there, so the compiler pins the local in memory instead.

	`skip` leaves a `try` with `continue`. The frame of that `try` must end there,
	or the throw at the end of the function would jump into a dead stack frame.

	Eval prints the same totals. The test also counts allocations and frees.
**/
class Main {
	static function step(fail:Bool, payload:ExceptionPayload):Int {
		if (fail)
			throw payload;
		return 1;
	}

	static function numbers(k:Int):Array<Int>
		return [k, 1];

	static function text(k:Int):String
		return "text" + String.fromCharCode(65 + k);

	static function scalar(k:Int, fail:Bool):Int {
		var count = 0;
		for (index in 0...3) {
			try {
				count += 10;
				step(fail && index == 1, k);
				count++;
			} catch (error:ExceptionPayload) {
				count += count;
			}
		}
		return count;
	}

	static function array(k:Int, fail:Bool):Int {
		var result = 0;
		var values = numbers(k);
		try {
			values = [k, 2, 3];
			step(fail, k);
			values = [1];
		} catch (error:ExceptionPayload) {
			result = values.length * 10;
		}
		return result + values.length;
	}

	static function record(k:Int, fail:Bool):Int {
		var box:Box = {values: numbers(k)};
		var name = text(k);
		try {
			box = {values: [1, 2, 3, 4]};
			name = "changed" + text(k);
			step(fail, k);
			box = {values: [1]};
		} catch (error:ExceptionPayload) {
			return box.values.length * 100 + name.length;
		}
		return box.values.length * 100 + name.length;
	}

	static function flags(k:Int):Map<Int, Bool> {
		final result:Map<Int, Bool> = [];
		result.set(k, true);
		return result;
	}

	/** A map and Bytes are shared objects too. The old ones are released in the body. */
	static function shared(k:Int, fail:Bool):Int {
		var map = flags(k);
		var bytes = haxe.io.Bytes.alloc(1);
		try {
			map = flags(k + 10);
			bytes = haxe.io.Bytes.alloc(4);
			step(fail, k);
			map = flags(k + 20);
			bytes = haxe.io.Bytes.alloc(2);
		} catch (error:ExceptionPayload) {
			return bytes.length * 10 + (map.exists(k + 10) ? 1 : 0);
		}
		return bytes.length * 10 + (map.exists(k + 20) ? 1 : 0);
	}

	/** The inner handler and then the outer one read values that the bodies changed. */
	static function nested(k:Int, fail:Bool):Int {
		var result = 0;
		var values = numbers(k);
		try {
			values = [k, 2, 3];
			result++;
			try {
				result += 2;
				values = [1, 2, 3, 4];
				step(fail, k);
				result += 4;
			} catch (error:ExceptionPayload) {
				result += values.length * 10;
				values = [7];
				step(k > 2, k);
			}
			result += 8;
		} catch (error:ExceptionPayload) {
			result += values[0] * 100;
		}
		return result + values.length;
	}

	static function object(k:Int, fail:Bool):Int {
		final bag = new Bag(numbers(k));
		try {
			bag.put([k, 2, 3]);
			bag.count += 5;
			step(fail, k);
			bag.put([1]);
		} catch (error:ExceptionPayload) {
			return bag.values.length * 100 + bag.count;
		}
		return bag.values.length * 100 + bag.count;
	}

	static function bump(point:Point, by:Int):Void
		point.y += by;

	static function borrowed(k:Int, fail:Bool):Int {
		final point:Point = {x: k, y: 1};
		try {
			bump(point, 5);
			point.x = 9;
			step(fail, k);
			point.x = 0;
		} catch (error:ExceptionPayload) {
			return point.x * 100 + point.y;
		}
		return point.x * 100 + point.y;
	}

	/** Leave one or two active frames with `continue`, then throw to the caller. */
	static function skip(k:Int, fail:Bool):Int {
		var turns = 0;
		while (turns < 3) {
			turns++;
			try {
				final outer = text(turns);
				try {
					final inner = numbers(turns);
					if (inner[0] + k > 2)
						continue;
					step(false, k);
				} catch (error:ExceptionPayload) {
					return -1;
				}
				step(false, outer.length);
			} catch (error:ExceptionPayload) {
				return -2;
			}
		}
		return step(fail, k) + turns;
	}

	/** Leave one or two active frames with `break`, then throw to the caller. */
	static function stop(k:Int, fail:Bool):Int {
		var turns = 0;
		var sum = 0;
		while (turns < 5) {
			turns++;
			try {
				final label = text(turns);
				if (turns == 3)
					break;
				sum += step(false, k) + label.length;
			} catch (error:ExceptionPayload) {
				sum += 100;
			}
		}
		while (true) {
			turns++;
			try {
				final outer = text(turns);
				if (turns > 6)
					break;
				try {
					final inner = numbers(turns);
					if (inner[0] + k > 7)
						break;
					step(false, k);
				} catch (error:ExceptionPayload) {
					return -1;
				}
				step(false, outer.length);
			} catch (error:ExceptionPayload) {
				return -2;
			}
		}
		return step(fail, k) + turns + sum;
	}

	static inline function clamp(value:Int, high:Int):Int
		return value > high ? high : value;

	/**
		Read locals that are set once before the `try`.

		Their values cannot be lost. GCC still warns about such locals when they
		stay in registers, and the test builds with warnings as errors.
	**/
	static function settled(k:Int, fail:Bool):Int {
		final double = k * 2;
		final chosen = k > 1 ? double : k + 9;
		final limited = clamp(chosen * 3, 20);
		final point:Point = {x: k, y: chosen};
		final list = k > 1 ? [k, 2] : [4];
		var steps = 0;
		while (steps < k)
			steps++;
		final reached = steps;
		try {
			step(fail, k);
		} catch (error:ExceptionPayload) {
			return double + chosen * 10 + limited + point.y + list.length * 100 + list[0] + reached * 7 + steps;
		}
		return double + chosen + limited + point.x + list.length + reached;
	}

	static function main():Void {
		var total = 0;
		var caught = 0;
		for (k in 0...6) {
			final fail = k % 2 == 1;
			total = (total * 3) % 100003 + scalar(k, fail);
			total = (total * 3) % 100003 + array(k, fail);
			total = (total * 3) % 100003 + record(k, fail);
			total = (total * 3) % 100003 + nested(k, fail);
			total = (total * 3) % 100003 + shared(k, fail);
			total = (total * 3) % 100003 + object(k, fail);
			total = (total * 3) % 100003 + borrowed(k, fail);
			total = (total * 3) % 100003 + settled(k, fail);
			try {
				total += skip(k, fail);
			} catch (error:ExceptionPayload) {
				caught++;
			}
			try {
				total += stop(k, fail);
			} catch (error:ExceptionPayload) {
				caught++;
			}
		}
		Sys.println('total:$total caught:$caught');
	}
}
