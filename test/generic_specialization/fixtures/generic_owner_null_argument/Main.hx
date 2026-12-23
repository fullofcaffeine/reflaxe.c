class Box<T> {
	public final value:T;

	public function new(value:T)
		this.value = value;

	public function kind():Int
		return 1;
}

class OptionalBox extends Box<Null<String>> {
	public function new()
		super("text");

	override public function kind():Int
		return 2;
}

/**
	Reject a `Box<Null<String>>` where code expects a `Box<String>`.

	Haxe allows this assignment, but haxe.c treats the two as unrelated classes.
	The direct call in `kindOf` depends on that: it ignores the override in
	`OptionalBox`. If this program ever compiles, it must print 2, not 1.
**/
class Main {
	static function kindOf(box:Box<String>):Int
		return box.kind();

	static function main():Void {
		Sys.println(kindOf(new Box<String>("a")));
		final optional = new OptionalBox();
		Sys.println(kindOf(optional));
	}
}
