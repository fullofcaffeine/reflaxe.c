/**
	Call functions for their effect and ignore the managed object they return.

	The program never reads such a result, but the root plan can still give it a
	slot, so generated C needs a variable for it. `Main` covers each kind of call:
	a static function, a method, an interface method, and a function value. Each
	loop allocates again after the call, so the result is not the last possible
	collection. `last` ends with the call, where the default build needs no
	slot and must not leave an unused variable behind.
**/
interface ItemSource {
	function make(value:Int):Array<IgnoredItem>;
}

/** A small managed object. */
final class IgnoredItem {
	public final value:Int;

	public function new(value:Int)
		this.value = value;
}

/** Counts its calls, so the test sees that an ignored call still runs. */
final class ItemMaker implements ItemSource {
	public var calls:Int = 0;

	public function new() {}

	public function make(value:Int):Array<IgnoredItem> {
		calls++;
		return [new IgnoredItem(value), new IgnoredItem(value + 1)];
	}

	public function one(value:Int):IgnoredItem {
		calls++;
		return new IgnoredItem(value);
	}
}

/** Runs every ignored call form and prints one result line. */
class IgnoredResultFixture {
	static function items(value:Int):Array<IgnoredItem>
		return [new IgnoredItem(value)];

	static function item(value:Int):IgnoredItem
		return new IgnoredItem(value);

	static function apply(make:Int->Array<IgnoredItem>, one:Int->IgnoredItem, value:Int):Void {
		make(value);
		one(value);
	}

	static function last(maker:ItemMaker):Void
		maker.one(1);

	public static function main():Void {
		final maker = new ItemMaker();
		final source:ItemSource = maker;
		var total = 0;
		CollectorObserver.beginObservation();
		for (index in 0...20000) {
			items(index);
			item(index);
			maker.make(index);
			maker.one(index);
			source.make(index);
			apply(items, item, index);
			total = (total + new IgnoredItem(index).value) & 0xffff;
		}
		final collected = CollectorObserver.pressureOccurred();
		last(maker);
		if (collected && maker.calls == 60001 && total == 39664)
			trace("ignored-results: OK");
		else
			trace("ignored-results: FAILED");
	}
}
