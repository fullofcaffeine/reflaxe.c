/**
	Use a field value while other code gives the field a new value.

	An expression reads an object field and then calls code that replaces it. The
	replacement releases the old value, so the expression must keep its own
	reference, or it reads freed memory. The runner compares the output with Eval,
	builds with sanitizers, and checks that every allocation is freed
	(haxe_c-oogu.47).
**/
typedef Row = {
	list:Array<Int>,
	size:Int
};

enum Choice {
	Some(list:Array<Int>);
	None;
}

/** One replaceable field for each kind of reference-counted value. */
class Box {
	public var list:Array<Int> = [1, 2, 3];
	public var text:String;
	public var row:Row;
	public var choice:Choice;
	public var maybe:Null<Row>;

	/** No code replaces this field, so a read needs no reference of its own. */
	public final fixed:Array<Int> = [1, 2];

	public function new() {
		text = "text" + Std.string(three());
		row = {list: [1, 2], size: 4};
		choice = Some([1, 2, 3, 4]);
		maybe = {list: [7], size: 1};
	}

	function three():Int
		return 3;

	/** Replace every field and return a number for the calling expression. */
	public function reset():Int {
		list = [9];
		text = "new" + Std.string(three());
		row = {list: [1], size: 0};
		choice = None;
		maybe = null;
		return 5;
	}

	/** The caller passes a field of this same object. */
	public function count(values:Array<Int>):Int {
		reset();
		return values.length;
	}
}

class Main {
	static function sum(values:Array<Int>, extra:Int):Int
		return extra + values.length * 100;

	static function join(text:String, extra:Int):String
		return text + extra;

	static function rowSize(row:Row, extra:Int):Int
		return extra + row.list.length * 100 + row.size;

	static function choiceSize(choice:Choice, extra:Int):Int
		return switch choice {
			case Some(list): extra + list.length;
			case None: extra;
		};

	static function maybeSize(row:Null<Row>, extra:Int):Int
		return row == null ? extra : extra + row.list.length * 100;

	static function during(text:String, box:Box):String {
		box.reset();
		return text;
	}

	/** Replace on every pass, and leave some passes early. */
	static function loop():String {
		final box = new Box();
		var out = "";
		var index = 0;
		while (index < 4 && (box.text + box.reset()).length > 1) {
			index++;
			if (index == 2)
				continue;
			out += box.text + box.reset() + index + ";";
		}
		return out;
	}

	static function main():Void {
		final plain = new Box();
		Sys.println('field: ${sum(plain.fixed, plain.reset())}');
		final first = new Box();
		Sys.println(sum(first.list, first.reset()));
		final second = new Box();
		Sys.println(join(second.text, second.reset()));
		final third = new Box();
		Sys.println(rowSize(third.row, third.reset()));
		final fourth = new Box();
		Sys.println(sum(fourth.row.list, fourth.reset()));
		final fifth = new Box();
		Sys.println(choiceSize(fifth.choice, fifth.reset()));
		final sixth = new Box();
		Sys.println(maybeSize(sixth.maybe, sixth.reset()));
		final seventh = new Box();
		Sys.println(seventh.count(seventh.list));
		final eighth = new Box();
		Sys.println(during(eighth.text, eighth));
		final ninth = new Box();
		Sys.println(ninth.list.push(ninth.reset()));
		final tenth = new Box();
		Sys.println(tenth.list[tenth.reset() - 4]);
		final last = new Box();
		Sys.println(last.text == "text" + last.reset());
		Sys.println(loop());
	}
}
