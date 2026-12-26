package;

typedef MutableRecord = {
	var value:Int;
}

/** Holds a record that other code can read later. */
class Holder {
	public final record:MutableRecord;

	public function new(record:MutableRecord)
		this.record = record;
}

/** Gives the record to a base constructor that keeps it. */
class NamedHolder extends Holder {
	public function new(record:MutableRecord)
		super(record);
}

/**
	Reject a write to a record that a constructor call has already copied.

	The kept copy is made in the base constructor, so the check must follow `super`.
	In Haxe, the holder keeps the same object, so the last read gives 5. Generated
	C would give the holder its own copy with the value 1.
**/
class Main {
	static function main():Void {
		final local:MutableRecord = {value: 1};
		final holder = new NamedHolder(local);
		local.value = 5;
		while (holder.record.value != 5) {}
	}
}
