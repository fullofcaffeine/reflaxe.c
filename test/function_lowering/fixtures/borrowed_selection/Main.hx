/**
	Reject a conditional that could keep an object longer than its storage.

	`Plain` refers to nothing, so the compiler puts it on the stack. `Linked` is
	managed by the collector. The result of the conditional can be stored anywhere,
	so a stack object must not become that result (haxe_c-oogu.82).

	The loop is too long for Haxe to unroll. With a short loop, Haxe decides every
	choice itself and no conditional is left for the compiler to check.
**/
interface Weighed {
	function weight():Int;
}

class Plain implements Weighed {
	public function new() {}

	public function weight():Int
		return 1;
}

class Linked implements Weighed {
	public var next:Null<Linked> = null;

	public function new() {}

	public function weight():Int
		return next == null ? 2 : 3;
}

class Main {
	static function weigh(value:Weighed):Int
		return value.weight();

	static function main():Void {
		final plain = new Plain();
		for (index in 0...40)
			Sys.println(weigh(index > 1 ? (plain : Weighed) : new Linked()));
	}
}
