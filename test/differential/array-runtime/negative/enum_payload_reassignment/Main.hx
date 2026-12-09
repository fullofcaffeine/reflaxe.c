/**
	Negative fixture: replacing an Array that a `switch` arm borrows from an enum.

	The pattern variable `values` views the payload that `plan` still owns; it
	has no owner of its own. Releasing it during a replacement would free the
	payload under the enum, so haxe.c rejects the assignment with an exact
	HXC1001.
**/
enum Plan {
	Planned(values:Array<Int>);
}

final class Main {
	static function main():Void {
		final plan = Planned([1]);
		switch plan {
			case Planned(values):
				values = [2, 3];
				values.push(4);
		}
	}
}
