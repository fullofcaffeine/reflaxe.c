private class First {
	public final value:Int = 1;

	public function new() {}
}

private class Second {
	public final value:Int = 2;

	public function new() {}
}

/**
	Rejects a field read when two classes with that field can reach it.

	Generated C selects one exact class for each read. Choosing either class here
	would stop the program on the other path, so the compiler must report it.
**/
class Main {
	static function read(second:Bool):Int {
		final one = new First();
		final two = new Second();
		var item:Dynamic = one;
		if (second)
			item = two;
		return item.value;
	}

	static function main():Void
		Sys.println(read(false) + read(true));
}
