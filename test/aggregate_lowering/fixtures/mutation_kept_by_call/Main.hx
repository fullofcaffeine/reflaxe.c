package;

typedef MutableRecord = {
	var value:Int;
}

/** Holds a record that other code can read later. */
class Holder {
	public var record:MutableRecord;

	public function new()
		this.record = {value: 0};
}

/**
	Reject a write to a record that an earlier call has kept.

	`keep` does not write the record, but the holder has it after the call. In
	Haxe the last read gives 5. The holder in generated C would have a copy with 1.
	The generic call checks that a parameter of type `T` follows the same rule.
**/
class Main {
	static function keep(holder:Holder, record:MutableRecord):Void
		holder.record = record;

	static function forward<T>(value:T, action:Int, holder:Holder, record:MutableRecord):T {
		if (action > 0)
			keep(holder, record);
		return value;
	}

	static function main():Void {
		final holder = new Holder();
		final local:MutableRecord = {value: 1};
		while (forward(3, 1, holder, local) != 3) {}
		local.value = 5;
		while (holder.record.value != 5) {}
	}
}
