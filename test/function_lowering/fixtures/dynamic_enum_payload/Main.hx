/**
	Build enum values that hold a `Dynamic` payload.

	The compiler must plan the conversion of each payload before it lowers a
	function (haxe_c-53k.18). An enum can also own text or an array beside such a
	payload: a copy must keep the owned part alive and leave the `Dynamic` part to
	the collector (haxe_c-53k.22). The runner compares the output with Eval, builds
	with sanitizers, and checks that every allocation is freed.
**/
typedef DynamicValue = Dynamic;

enum Message {
	Data(payload:DynamicValue, size:Int);
	Empty;
}

/** Owns text or numbers beside a `Dynamic` payload, also in another variant. */
enum Note {
	Tagged(name:String, payload:DynamicValue);
	Listed(numbers:Array<Int>, payload:DynamicValue);
	Named(name:String);
	Blank;
}

class Block {
	final values:Array<Int>;

	public function new(first:Int)
		values = [first, first + 1];
}

class Main {
	static function size(message:Message):Int
		return switch message {
			case Data(_, size): size;
			case Empty: -1;
		};

	static function number(value:Int):Message
		return value > 1 ? Data(value, value) : Empty;

	static function note(index:Int):Note
		return switch index % 4 {
			case 0: Tagged("tag" + index, new Block(index));
			case 1: Listed([index, index], "text" + index);
			case 2: Named("name" + index);
			case _: Blank;
		};

	static function weight(note:Note):Int
		return switch note {
			case Tagged(name, _): name.length;
			case Listed(numbers, _): numbers.length;
			case Named(name): name.length;
			case Blank: 0;
		};

	/** Copy, replace and store values that own a part of their payload. */
	static function notes():Int {
		final kept:Array<Note> = [];
		var total = 0;
		for (index in 0...100) {
			var current = note(index);
			final copy = current;
			current = note(index + 1);
			kept.push(copy);
			total += weight(current) + weight(copy);
		}
		for (value in kept)
			total += weight(value);
		return total;
	}

	static function main():Void {
		Sys.println("sizes " + size(number(1)) + " " + size(number(5)) + " " + size(Data(null, 3)));
		// Only the enum values keep the text and the objects.
		final kept:Array<Message> = [];
		var total = 0;
		for (index in 0...200) {
			total += size(Data("text " + index, index));
			kept.push(Data(new Block(index), index));
		}
		for (message in kept)
			total -= size(message);
		Sys.println(kept.length + " " + total);
		Sys.println("notes " + notes());
	}
}
