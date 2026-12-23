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

/**
	Reject a write to a local that was copied from another owner.

	In Haxe, `local` and `holder.record` are one object, so the last read gives 5.
	Generated C would write to a copy, and the holder would keep 1.
**/
class Main {
	static function main():Void {
		final holder = new Holder({value: 1});
		final local = holder.record;
		local.value = 5;
		while (holder.record.value != 5) {}
	}
}
