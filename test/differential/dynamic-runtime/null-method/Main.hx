/** One alias for the only untyped boundary that this fixture needs. */
private typedef ReferenceDynamic = Dynamic;

/** A managed object whose method the program tries to call through null. */
private final class Item {
	public var value:Int;

	public function new(value:Int)
		this.value = value;

	public function add(more:Int):Int
		return value += more;
}

/**
	Call a method through a null object in `Dynamic`.

	Haxe finds the method before it evaluates the argument. The first call prints
	`argument`. The second one must stop before it prints anything.
**/
class Main {
	static function item(found:Bool):Null<Item>
		return found ? new Item(4) : null;

	static function noisy(value:Int):Int {
		Sys.println("argument");
		return value;
	}

	static function main():Void {
		final present:ReferenceDynamic = new Item(4);
		final sum:Int = present.add(noisy(1));
		if (sum == 5)
			Sys.println("before");
		final missing:ReferenceDynamic = item(false);
		missing.add(noisy(2));
		Sys.println("after");
	}
}
