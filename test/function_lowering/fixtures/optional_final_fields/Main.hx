/**
	Set `final` fields of optional types in a constructor.

	Haxe lets a constructor give a `final` field its value once. An optional value
	such as `Null<Int>` is a flag beside its payload, so C stores it like a number
	(haxe_c-oogu.88). An optional enum that owns text also needs an owner while it
	is a constructor argument. The classes cover collected and stack objects, a
	base class, and a field with an initial value.
**/
class Node {
	public final id:Int;

	public function new(id:Int)
		this.id = id;
}

enum Color {
	Red;
	Blue;
}

enum Message {
	Text(value:String);
	Link(node:Node);
}

/** This class refers to no other object, so it lives on the stack. */
class Range {
	public final from:Null<Int>;
	public final step:Null<Int> = 4;

	public function new(from:Null<Int>)
		this.from = from;
}

class LimitedRange extends Range {
	public final limit:Null<Int>;

	public function new(index:Int) {
		super(index > 20 ? null : index);
		limit = index > 10 ? null : index;
	}
}

/** The collector manages this class, because it refers to other objects. */
class Entry {
	public final node:Node;
	public final count:Null<Int>;
	public final ready:Null<Bool>;
	public final ratio:Null<Float>;
	public final color:Null<Color>;
	public final message:Null<Message>;

	public function new(index:Int, count:Null<Int>, message:Null<Message>) {
		node = new Node(index);
		this.count = count;
		this.message = message;
		ready = index % 2 == 0 ? null : index > 4;
		ratio = index > 3 ? 1.5 : null;
		color = index % 3 == 0 ? null : index > 6 ? Red : Blue;
	}
}

class Main {
	static inline final COUNT = 12;

	static function litter():Int {
		var total = 0;
		for (_ in 0...3000)
			total += new Node(-1).id;
		return total;
	}

	static function shown(value:Null<Int>):Int
		return value == null ? -1 : value;

	static function read(message:Null<Message>):String
		return if (message == null) "none" else switch message {
			case Text(value): value;
			case Link(node): "node" + node.id;
		}

	/** A loop that Haxe does not work out itself, so the fields stay in the program. */
	static function total(limit:Int):Int {
		var sum = 0;
		for (index in 0...limit)
			sum += index % 3;
		return sum;
	}

	static function main():Void {
		final range = new Range(total(50));
		final limited = new LimitedRange(total(8));
		Sys.println("range:" + shown(range.from) + ":" + shown(range.step) + ":" + shown(limited.from) + ":" + shown(limited.limit));
		for (index in 0...COUNT) {
			final message = index % 3 == 0 ? null : index % 3 == 1 ? Text("text" + index) : Link(new Node(index));
			final entry = new Entry(index, index % 4 == 0 ? null : index, message);
			final direct = new Entry(index, index, Text("direct" + index));
			litter();
			final ratio = entry.ratio;
			final value:Float = ratio == null ? 0.5 : ratio;
			Sys.println("entry:" + entry.node.id + ":" + shown(entry.count) + ":" + read(entry.message) + ":" + read(direct.message));
			Sys.println(value);
			Sys.println(entry.ready == null);
			Sys.println(entry.color == null);
		}
	}
}
