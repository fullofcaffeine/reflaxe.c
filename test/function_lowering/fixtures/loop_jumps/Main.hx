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

	static function main():Void {
		for (k in 0...6)
			for (flag in [false, true])
				Sys.println('jumps:${guard(k, flag)}:${guardWithTail(k, flag)}:${alwaysLeaves(k, flag)}:${switchBreaks(k, flag)}:${nestedSwitch(k, flag)}');
	}
}
