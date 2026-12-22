/** One alias for the only untyped boundary that this fixture needs. */
private typedef ReferenceDynamic = Dynamic;

/** A small collector-managed object that a freed result would lose. */
private final class Item {
	public final value:Int;

	public function new(value:Int)
		this.value = value;
}

/** Its method returns a fresh Array, so nothing but the caller can keep the result alive. */
private final class Maker {
	final offset:Int;

	public function new(offset:Int)
		this.offset = offset;

	public function items(value:Int):Array<Item>
		return [new Item(value + offset), new Item(value)];
}

/**
	Keep the result of a Dynamic call alive while it is boxed.

	Generated C boxes such a result by allocating a wrapper, and that allocation
	can collect. The result must be registered with the collector before then.

	A collection starts when enough bytes have been allocated. Each turn first
	creates a different amount of garbage, so over many turns some collections
	start exactly at a wrapper allocation. Every result is read afterwards.
**/
class Main {
	static function makeItems(value:Int):Array<Item>
		return [new Item(value), new Item(value + 1)];

	static function main():Void {
		final maker:ReferenceDynamic = new Maker(3);
		final callable:ReferenceDynamic = makeItems;
		var wrong = 0;
		for (index in 0...60000) {
			for (extra in 0...index % 13)
				new Item(extra);
			final invoked:ReferenceDynamic = maker.items(index);
			final called:ReferenceDynamic = callable(index);
			final fromMethod:Array<Item> = invoked;
			final fromFunction:Array<Item> = called;
			if (fromMethod[0].value != index + 3 || fromMethod[1].value != index)
				wrong++;
			if (fromFunction[0].value != index || fromFunction[1].value != index + 1)
				wrong++;
		}
		Sys.println('wrong results: $wrong');
	}
}
