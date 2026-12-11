/**
	A local alias read inside a closure keeps its parameter owning.

	`each` runs the closure synchronously, so this particular program would be
	safe, but the alias rule does not yet prove that a closure's environment
	cannot outlive the call. The closure's read of `selected` therefore keeps
	`value` owning, and the caller's direct `new` argument fails closed instead
	of compiling (haxe_c-s0bp; haxe_c-oogu.10 owns captured aliases).
**/
final class CapturedCell {
	public final left:Int;

	public function new(left:Int) {
		this.left = left;
	}
}

final class Main {
	static function each(count:Int, read:Int->Int):Int {
		var total = 0;
		for (index in 0...count)
			total += read(index);
		return total;
	}

	static function readLater(value:CapturedCell):Int {
		final selected = value;
		return each(3, index -> selected.left + index);
	}

	static function main():Void {
		Sys.println(readLater(new CapturedCell(7)));
	}
}
