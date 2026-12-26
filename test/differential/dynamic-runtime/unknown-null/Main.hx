/** One alias for the only untyped boundary that this fixture needs. */
private typedef UnknownDynamic = Dynamic;

private class Item {
	public var value:UnknownDynamic = null;

	public function new() {}
}

private class SpecialItem extends Item {}

/** `plain` has no initial value, so it is null until the first write. */
private class Unassigned {
	public var plain:UnknownDynamic;
	public var early:Bool;

	public function new(assign:Bool) {
		early = plain == null;
		if (assign)
			plain = 5;
	}
}

private enum Message {
	Data(payload:UnknownDynamic);
	Empty;
}

/**
	Compare a Dynamic value of unknown exact type with null.

	A parameter, an enum payload and a stored field do not tell the compiler
	which type they hold. Generated C must find a plain null, a null object, and a
	null String or Array inside its wrapper. The runner compares with Eval.
**/
class Main {
	static function test(value:UnknownDynamic):String
		return (value == null ? "null" : "some") + (null != value ? "+" : "-");

	static function text(value:Null<String>):UnknownDynamic
		return value;

	static function list(value:Null<Array<Int>>):UnknownDynamic
		return value;

	static function item(value:Null<Item>):UnknownDynamic
		return value;

	static function special(value:Null<SpecialItem>):UnknownDynamic
		return value;

	static function payload(message:Message):String
		return switch message {
			case Data(null): "null";
			case Data(value): test(value);
			case Empty: "empty";
		};

	/** The local holds a known type, an unknown one and null in turn. */
	static function changing(unknown:UnknownDynamic):Int {
		var current:UnknownDynamic = 1;
		var steps = 0;
		while (current != null) {
			if (steps == 0)
				current = unknown;
			else
				current = null;
			steps++;
		}
		return steps;
	}

	static function main():Void {
		Sys.println("plain:" + test(null) + test(0) + test(false) + test(1.5) + test(""));
		Sys.println("text:" + test(text(null)) + test(text("x")));
		Sys.println("list:" + test(list(null)) + test(list([])));
		Sys.println("item:" + test(item(null)) + test(item(new Item())));
		Sys.println("special:" + test(special(null)) + test(special(new SpecialItem())));
		final record:UnknownDynamic = {value: 1};
		Sys.println("record:" + test(record));
		Sys.println("payload:"
			+ payload(Data(null))
			+ payload(Data(text(null)))
			+ payload(Data(item(null)))
			+ payload(Data(3))
			+ payload(Empty));
		final holder = new Item();
		Sys.println("field:" + (holder.value == null));
		holder.value = 3;
		Sys.println("field:" + (holder.value == null));
		final unassigned = new Unassigned(false);
		final assigned = new Unassigned(true);
		Sys.println("unassigned:" + test(unassigned.plain) + unassigned.early + payload(Data(unassigned.plain)));
		Sys.println("assigned:" + test(assigned.plain) + assigned.early);
		Sys.println("changing:" + changing(null) + changing("x"));
	}
}
