package;

typedef MutableRecord = {
	var value:Int;
}

/** Another type for the same record object. */
abstract View(MutableRecord) from MutableRecord {
	public var value(get, never):Int;

	function get_value():Int
		return this.value;
}

/** Keeps the record through its abstract type. */
class Holder {
	public var view:View;

	public function new(view:View)
		this.view = view;
}

/**
	Reject a write to a record that another owner keeps as an abstract.

	`View` changes only the type, so the holder has the same record. In Haxe the
	last read gives 5. Generated C would have a copy with the value 1.
**/
class Main {
	static function keep(holder:Holder, view:View):Void
		holder.view = view;

	static function main():Void {
		final first:MutableRecord = {value: 0};
		final holder = new Holder(first);
		final local:MutableRecord = {value: 1};
		keep(holder, local);
		local.value = 5;
		while (holder.view.value != 5) {}
	}
}
