package;

typedef MutableRecord = {
	var value:Int;
}

/** Gives a new record from one method and its stored record from another. */
class Source {
	public final stored:MutableRecord;

	public function new()
		stored = {value: 1};

	public function fresh():MutableRecord
		return {value: 2};

	public function held():MutableRecord
		return stored;

	/** After inlining, both calls have the position of the outer call. */
	public inline function change():Void {
		final copy = fresh();
		final shared = held();
		shared.value = copy.value + 5;
	}
}

/**
	Reject a write to a stored record that an inlined body reads.

	The write must change `source.stored`. The check must use the result of `held`
	here, and not the new record of `fresh` at the same source position.
**/
class Main {
	static function update(source:Source):Void
		source.change();

	static function main():Void {
		final source = new Source();
		update(source);
		while (source.stored.value != 7) {}
	}
}
