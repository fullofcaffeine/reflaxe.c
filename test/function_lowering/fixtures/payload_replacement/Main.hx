/**
	Replace an enum local while a `case` still uses its payload.

	A new value for the local releases the old payload. The variable of the
	`case` must therefore keep its own reference, or the program reads freed
	memory. The runner compares the output with Eval, builds with sanitizers, and
	checks that every allocation is freed (haxe_c-oogu.46).
**/

import haxe.io.Bytes;

/** A state with a different reference-counted payload in each case. */
enum State {
	Data(bytes:Bytes);
	List(values:Array<Int>);
	Text(text:String);
	Empty;
}

class Main {
	static function bytes():String {
		var state = Data(Bytes.ofString("abc"));
		switch state {
			case Data(old):
				state = Data(Bytes.ofString("new"));
				return old.toString() + read(state);
			case _:
				return "";
		}
	}

	static function read(state:State):String
		return switch state {
			case Data(bytes): bytes.toString();
			case List(values): Std.string(values.length);
			case Text(text): text;
			case Empty: "empty";
		};

	static function text(digit:Int):String {
		var state = Text("text" + digit);
		switch state {
			case Text(old):
				state = Empty;
				return old + read(state);
			case _:
				return "";
		}
	}

	/** Leave the `case` in a different way on each pass. */
	static function loop(count:Int):Int {
		var state = List([1]);
		var total = 0;
		for (index in 0...count) {
			switch state {
				case List(old):
					if (index == 2)
						continue;
					state = index == 1 ? Empty : List([index, index, index]);
					total += old.length * 10;
				case _:
					state = List([7, 7]);
			}
		}
		return total;
	}

	/** Return the old payload itself, or a copy made after two replacements. */
	static function early(stop:Bool):Array<Int> {
		var state = List([1, 2]);
		switch state {
			case List(old):
				state = Empty;
				if (stop)
					return old;
				state = List([5]);
				return old.concat([1]);
			case _:
				return [];
		}
	}

	/** Two payloads of the same local are in use at the same time. */
	static function nested():Int {
		var state = List([1, 2]);
		switch state {
			case List(outer):
				state = List([1, 2, 3]);
				switch state {
					case List(inner):
						state = Empty;
						return outer.length * 10 + inner.length;
					case _:
				}
			case _:
		}
		return -1;
	}

	static function main():Void {
		Sys.println('payload: ${bytes()}');
		Sys.println(text(4));
		Sys.println(loop(5));
		Sys.println(early(true).length + early(false).length);
		Sys.println(nested());
	}
}
