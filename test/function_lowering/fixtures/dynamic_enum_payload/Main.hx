/**
	Build enum values that hold a `Dynamic` payload.

	The compiler must plan the conversion of each payload before it lowers a
	function (haxe_c-53k.18). The runner compares the output with Eval, builds
	with sanitizers, and checks that every allocation is freed.
**/
typedef DynamicValue = Dynamic;

enum Message {
	Data(payload:DynamicValue, size:Int);
	Empty;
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
	}
}
