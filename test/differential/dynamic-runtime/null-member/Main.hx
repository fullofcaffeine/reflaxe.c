/** One alias for the only untyped boundary that this fixture needs. */
private typedef ReferenceDynamic = Dynamic;

/** A managed object whose field the program tries to read through null. */
private final class Item {
	public var value:Int;

	public function new(value:Int)
		this.value = value;
}

/**
	Read a field through a null object in `Dynamic`.

	The generated program must stop at the read. It must not print `after`, and it
	must not read memory at address zero, which AddressSanitizer would report.
	Eval differs on purpose: it returns null for this read and continues.
**/
class Main {
	static function item(found:Bool):Null<Item>
		return found ? new Item(4) : null;

	static function main():Void {
		final missing:ReferenceDynamic = item(false);
		Sys.println("before");
		final value:Int = missing.value;
		Sys.println('after:$value');
	}
}
