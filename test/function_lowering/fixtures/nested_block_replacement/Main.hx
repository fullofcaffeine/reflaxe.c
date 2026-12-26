/**
	Reject a replacement in a block that is part of a larger expression.

	The assignment is a statement of its own block, but the call around that
	block has already read the old list and still needs it. The compiler once
	released the list there, and `total` read freed memory. Without
	`@:analyzer(ignore)` Haxe moves the block out first, and the program is valid.
**/
class Main {
	static function total(list:Array<Int>, extra:Int):Int
		return list.length + extra;

	@:analyzer(ignore)
	static function main():Void {
		var list = [1, 2, 3];
		Sys.println(total(list, if (list.length > 2) {
			list = [4];
			5;
		} else 6));
	}
}
