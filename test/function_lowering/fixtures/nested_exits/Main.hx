import haxe.io.Bytes;

/** The answer of one step: go on with a number, or stop with a code. */
enum Step {
	Next(value:Int);
	Stop(code:Int);
}

/** An object that lives over several levels, so it must be released exactly once. */
class Box {
	public final label:String;
	public final size:Int;

	public function new(label:String, size:Int) {
		this.label = label;
		this.size = size;
	}
}

/**
	Leave a function from the innermost of several nested branches.

	The compiler turns jumps between blocks back into nested C. When only one arm
	of a branch continues, the code after a deeper branch can look like code after
	the outer one. If the compiler prints it there, it uses values whose C block has
	already ended. Each function below keeps a value from an outer level alive until
	the innermost level reads it.

	Eval prints the same lines.
**/
class Main {
	static function step(value:Int):Step
		return value > 5 ? Stop(value) : Next(value + 1);

	static function word(value:Int):String
		return value > 5 ? "stop" : (value > 2 ? "near" + value : "far");

	static function box(label:String, size:Int):Box
		return new Box(label, size);

	static function two(start:Int):Int {
		switch step(start) {
			case Stop(_):
			case Next(first):
				switch step(first) {
					case Next(second):
						return first * 10 + second;
					case Stop(_):
						return -1;
				}
		}
		return 0;
	}

	/** The reported program: the empty case is first at each level. */
	static function three(start:Int):Int {
		switch step(start) {
			case Stop(_):
			case Next(first):
				switch step(first) {
					case Stop(_):
					case Next(second):
						switch step(second) {
							case Next(third):
								return first * 100 + second * 10 + third;
							case Stop(_):
								return -1;
						}
				}
		}
		return 0;
	}

	/** The empty case is last, and each level still reads the values above it. */
	static function four(start:Int):Int {
		switch step(start) {
			case Next(first):
				switch step(first) {
					case Next(second):
						switch step(second) {
							case Next(third):
								switch step(third) {
									case Next(fourth):
										return first + second + third + fourth;
									case Stop(code):
										return -code - first;
								}
							case Stop(_):
						}
					case Stop(_):
				}
			case Stop(_):
		}
		return 0;
	}

	/** `if` in place of a switch. */
	static function branches(start:Int):Int {
		final first = start + 1;
		if (first < 6) {
			final second = first * 2;
			if (second < 9) {
				final third = second + first;
				if (third > 5)
					return third * 10 + second;
				else
					return third - second;
			}
		}
		return 0;
	}

	/** The arms select on text, and the text belongs to the level that reads it. */
	static function words(start:Int):String {
		final outer = word(start);
		switch outer {
			case "stop":
			case "far":
				final middle = word(start + 2);
				switch middle {
					case "stop":
					case "near3" | "near4":
						final inner = word(start + 3) + middle;
						switch inner {
							case "near4near3":
								return outer + ">" + middle + ">" + inner;
							default:
								return inner + "<" + middle;
						}
					default:
				}
			default:
		}
		return "none";
	}

	/** A String, an array, bytes, and an object all stay alive until the last level. */
	static function owners(start:Int):String {
		switch step(start) {
			case Stop(_):
			case Next(first):
				final text = "t" + first;
				final list = [first, first + 1];
				switch step(first) {
					case Stop(_):
					case Next(second):
						final data = Bytes.alloc(second);
						data.set(0, second);
						final held = box(text + "!", second);
						switch step(second) {
							case Next(third):
								return text + ":" + list.length + ":" + (list[1] + third) + ":" + data.get(0) + ":" + held.label + held.size;
							case Stop(code):
								return held.label + code + ":" + data.length;
						}
				}
		}
		return "empty";
	}

	/** The innermost arm throws, and the handler is in the same function. */
	static function thrown(start:Int):String {
		try {
			switch step(start) {
				case Stop(_):
				case Next(first):
					final text = "e" + first;
					switch step(first) {
						case Stop(_):
						case Next(second):
							switch step(second) {
								case Next(third):
									if (text.length + third > 6)
										throw text.length + third;
									return text + third;
								case Stop(code):
									return text + code;
							}
					}
			}
		} catch (error:Int) {
			return "caught " + error;
		}
		return "quiet";
	}

	/** The innermost arms leave the loop, start its next turn, or leave the function. */
	static function loops(limit:Int):Int {
		var sum = 0;
		var turn = 0;
		while (turn < 8) {
			turn++;
			switch step(turn) {
				case Stop(_):
				case Next(first):
					switch step(first) {
						case Stop(_):
						case Next(second):
							final weight = first * second;
							switch step(second) {
								case Next(third):
									if (weight > limit)
										break;
									sum += weight + third;
									continue;
								case Stop(code):
									if (code == limit)
										return -sum;
									break;
							}
					}
			}
			sum += 100;
		}
		return sum;
	}

	/**
		All arms of two outer branches end at one common return.

		One arm also returns from a deeper switch. That deeper switch must not be
		taken as the place where the outer arms meet.
	**/
	static function commonReturn(start:Int):Int {
		var total = start;
		switch step(start) {
			case Stop(code):
				total += code;
			case Next(first):
				switch step(first) {
					case Stop(_):
					case Next(second):
						if (second % 2 == 0) {
							switch step(second) {
								case Next(third):
									return third;
								case Stop(_):
									return 4;
							}
						}
						return second + 7;
				}
				total += first * 3;
		}
		return total;
	}

	static function main():Void {
		for (start in 0...8) {
			Sys.println("nested: " + start + " " + two(start) + " " + three(start) + " " + four(start) + " " + branches(start));
			Sys.println(words(start) + " " + owners(start) + " " + thrown(start));
			Sys.println(loops(start * 3) + " " + commonReturn(start));
		}
	}
}
