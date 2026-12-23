/** One alias for the only untyped boundary that this fixture needs. */
private typedef MemberDynamic = Dynamic;

private enum Message {
	Note(string:String, value:MemberDynamic, other:String);
}

private typedef Row = {
	string:String,
	label:String
}

private class Item {
	public var string:String;
	public var label:String;
	public var value:MemberDynamic = null;
	public var more:MemberDynamic = 3;

	public function new(string:String) {
		this.string = string;
		label = string + "!";
	}
}

private class Reader {
	public function new() {}

	public function value(string:String, value:MemberDynamic):MemberDynamic
		return string.length > 3 ? value : 100;

	public function string(value:MemberDynamic):String
		return "reader";
}

private class TextReader extends Reader {
	override public function value(string:String, value:MemberDynamic):MemberDynamic
		return string;

	override public function string(value:MemberDynamic):String
		return "text";
}

/**
	Give members the names `value` and `string`, like the runtime types that hold
	them.

	The generated members are `hxc_value` and `hxc_string`. C keeps them apart from
	the types `hxc_value` and `hxc_string`, but in C++ a member hides the type name.
	g++ rejected the public header of such a program (haxe_c-oogu.90). A class, a
	record, an enum payload, and the wrapper of a method that is held as Dynamic
	have these members here. Each also uses the hidden type for another member.
**/
class Main {
	static inline final COUNT = 6;

	static function show(value:MemberDynamic, string:String):Void {
		final number:Int = value;
		Sys.println(string + ":" + number);
	}

	/** The parameter keeps the record as one C struct instead of separate locals. */
	static function showRow(row:Row):Void
		Sys.println(row.string + row.label);

	static function main():Void {
		for (index in 0...COUNT) {
			final item = new Item("item" + index);
			item.value = index;
			show(item.value, item.string);
			show(item.more, item.label);

			final row:Row = {string: "row" + index, label: "label"};
			showRow(row);

			switch Note("note" + index, index, "end") {
				case Note(string, value, other):
					show(value, string + other);
			}

			read(new Reader(), index);
			read(new TextReader(), index);
		}
	}

	static function read(reader:Reader, index:Int):Void {
		Sys.println(reader.string(index));
		final result = reader.value("text", index);
		Sys.println(result == null);
	}
}
