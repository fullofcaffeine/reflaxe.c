package shop;

/** A small list with an accessor, an inline helper, and a generic copy. */
class Basket {
	public var size(get, never):Int;

	final names:Array<String> = [];

	/**
		These lines move every later declaration.
		No runtime reason may change its name because of them.
	**/
	public function new() {}

	public function add(name:String):Void {
		names.push(name + "!");
		names.push(name + "?");
		names.push(name + ".");
	}

	function get_size():Int {
		final copy = names.copy();
		return copy.length;
	}

	public static function copyOf<T>(values:Array<T>):Array<T> {
		final result:Array<T> = [];
		for (value in values)
			result.push(value);
		return result;
	}

	public static function twice(text:String):String {
		return joined(text) + joined(text);
	}

	static inline function joined(text:String):String {
		return text + "-";
	}
}
