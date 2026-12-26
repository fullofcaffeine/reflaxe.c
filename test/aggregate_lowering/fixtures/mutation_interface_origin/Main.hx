package;

typedef MutableRecord = {
	var value:Int;
}

interface Source {
	function next():MutableRecord;
}

final class NewSource implements Source {
	public function new() {}

	public function next():MutableRecord
		return {value: 1};
}

final class StoredSource implements Source {
	public final record:MutableRecord = {value: 1};

	public function new() {}

	public function next():MutableRecord
		return record;
}

/**
	Reject a write to the result of an interface call that can return a stored record.

	One implementation returns a new record, but the other returns its own field. In
	Haxe the last read gives 5. Generated C would change only a copy.
**/
class Main {
	static function change(source:Source):Void {
		final local = source.next();
		local.value = 5;
	}

	static function main():Void {
		final fresh = new NewSource();
		final stored = new StoredSource();
		change(fresh);
		change(stored);
		while (stored.record.value != 5) {}
	}
}
