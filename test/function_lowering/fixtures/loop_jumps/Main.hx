/**
	Leave a loop from inside the last branch of its body.

	The compiler turns jumps between blocks back into C `if`, `switch`, and loops.
	To do that it must find the place where the arms of a branch meet again. In
	each function below, one arm uses `break` or `continue`, and the branch is the
	last work of an outer branch or of the loop. A wrong meeting place makes the
	compiler emit one block twice, so it stops with an internal error.

	Eval prints the same lines.
**/
class Main {
	/** The smallest case: a guard in one arm, and nothing after the outer `if`. */
	static function guard(k:Int, flag:Bool):Int {
		var sum = 0;
		var turn = 0;
		while (turn < 5) {
			turn++;
			if (flag) {
				if (turn == 2)
					break;
				sum += k;
			} else {
				sum += 100;
			}
		}
		return sum;
	}

	static function guardWithTail(k:Int, flag:Bool):Int {
		var sum = 0;
		var turn = 0;
		do {
			turn++;
			if (flag) {
				sum += 100;
			} else {
				if (turn == k)
					break;
				if (turn == 2)
					continue;
				sum += k;
			}
			sum += 3;
		} while (turn < 5);
		return sum;
	}

	/** One arm always leaves the loop, but needs its own `if` to do it. */
	static function alwaysLeaves(k:Int, flag:Bool):Int {
		var sum = 0;
		var turn = 0;
		while (turn < 6) {
			turn++;
			if (turn > k) {
				if (turn == 3) {
					if (flag) {
						sum += 10;
						break;
					} else {
						sum += 20;
						break;
					}
				} else {
					sum += 1;
				}
			} else {
				sum += 2;
			}
			sum *= 2;
		}
		return sum;
	}

	/** Two arms of a switch break the loop, and one continues after the switch. */
	static function switchBreaks(k:Int, flag:Bool):Int {
		var sum = k;
		var turn = 0;
		while (true) {
			turn++;
			if (turn > 5)
				break;
			if (flag) {
				switch (sum % 4) {
					case 0:
						break;
					case 1:
						sum += 50;
						break;
					case _:
						sum += 2;
				}
				sum++;
			} else {
				if (sum % 5 == 1)
					break;
				sum += 3;
			}
		}
		return sum;
	}

	/** A switch is the last work of another switch. */
	static function nestedSwitch(k:Int, flag:Bool):Int {
		var sum = k;
		var turn = 0;
		while (turn < 6) {
			turn++;
			switch (sum % 3) {
				case 0:
					if (flag)
						break;
					else
						continue;
				case 1:
					switch (turn % 3) {
						case 0:
							continue;
						case 1:
							break;
						case _:
							sum += 4;
					}
				case _:
					sum += flag ? 5 : 7;
			}
			sum++;
		}
		return sum;
	}

	/** The condition of `do ... while` comes last, so a guard must stay in front of it. */
	static function trailingCondition(k:Int, flag:Bool):Int {
		var sum = k;
		var turn = 0;
		do {
			turn++;
			if (turn > k)
				break;
			sum += turn;
		} while (turn < 5);
		do {
			turn++;
			if (sum % 7 == 3)
				break;
			sum += turn;
		} while ((flag || turn < 6) && turn < 9);
		return sum;
	}

	/** Both arms can leave the loop, and both can also reach the condition. */
	static function twoExits(k:Int, flag:Bool):Int {
		var sum = k;
		var turn = 0;
		do {
			turn++;
			if (flag) {
				if (sum % 4 == 1) {
					sum += 40;
					break;
				}
				sum += 3;
			} else {
				if (sum % 5 == 2) {
					sum += 50;
					break;
				}
				sum += 2;
			}
		} while (turn < 5);
		return sum;
	}

	/** A complete inner loop runs before the outer loop ends. */
	static function innerLoopBeforeBreak(k:Int, flag:Bool):Int {
		var sum = k;
		var turn = 0;
		while (turn < 6) {
			turn++;
			if (flag) {
				if (sum % 3 == 0) {
					var step = 0;
					while (step < 4) {
						step++;
						if (step == k)
							break;
						sum += step;
					}
					sum++;
					break;
				}
				sum += 2;
			} else if (sum % 2 == 0) {
				sum += 5;
				continue;
			} else {
				var step = 0;
				do {
					step++;
					sum += step;
				} while (step < 3);
				break;
			}
		}
		return sum;
	}

	/** The body always ends with `break`, so the loop runs once. */
	static function runsOnce(k:Int):Int {
		var sum = k;
		while (true) {
			sum++;
			if (sum > 4)
				break;
			sum += 10;
			break;
		}
		return sum;
	}

	/** Only `return` leaves this loop, so nothing runs after it. */
	static function endless(k:Int):Int {
		while (true) {
			k++;
			if (k % 5 == 0)
				return k;
		}
	}

	/** The loop also owns an array, which each `return` must release. */
	static function endlessOwner(k:Int):String {
		final items:Array<Int> = [k];
		while (true) {
			items.push(items.length);
			final text = "n" + items.length;
			if (items.length > 4)
				return text;
		}
	}

	/** The inner loop has a `break`; the outer loops do not. */
	static function endlessNested(k:Int, flag:Bool):Int {
		if (flag) {
			while (true) {
				k++;
				while (true) {
					k += 2;
					if (k > 9)
						break;
					if (k == 6)
						return -k;
				}
				if (k > 20)
					return k;
			}
		} else {
			do {
				k++;
				if (k % 4 == 0)
					return k;
			} while (true);
		}
	}

	/** Haxe changes a loop body that always returns to `while (true)`. */
	static function returnsAtOnce(k:Int):Int {
		var sum = k;
		do {
			sum += 2;
			return sum;
		} while (sum < 50);
		sum += 1000;
		return sum;
	}

	static function main():Void {
		for (k in 0...6)
			for (flag in [false, true])
				Sys.println('jumps:${guard(k, flag)}:${guardWithTail(k, flag)}:${alwaysLeaves(k, flag)}:${switchBreaks(k, flag)}:${nestedSwitch(k, flag)}');
		for (k in 0...6)
			for (flag in [false, true])
				Sys.println('ends:${trailingCondition(k, flag)}:${twoExits(k, flag)}:${innerLoopBeforeBreak(k, flag)}:${runsOnce(k)}');
		for (k in 0...4) {
			Sys.println("endless:" + endless(k) + ":" + endlessOwner(k) + ":" + endlessNested(k,
				true) + ":" + endlessNested(k, false) + ":" + returnsAtOnce(k));
		}
	}
}
