private class Rope {
	public final length:Int = 77;

	public function new() {}
}

/**
	Rejects a read of `length` when the value can also be a String.

	Generated C cannot read `length` of a String through Dynamic yet. It must not
	treat the String as a type without that field, because the program would then
	compile and stop on a path that is valid in Haxe.
**/
class Main {
	static function read(text:Bool):Int {
		final rope = new Rope();
		var item:Dynamic = rope;
		if (text)
			item = "hello";
		return item.length;
	}

	static function main():Void
		Sys.println(read(false) + read(true));
}
