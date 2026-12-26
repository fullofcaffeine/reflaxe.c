/**
	Keep objects alive through `Dynamic` values only.

	A `Dynamic` value can refer to a collected object. The collector must follow it
	from an object field, an enum payload and an array element, or it frees an
	object that is still in use (haxe_c-53k.26). A payload read back from an enum
	must also keep its value (haxe_c-53k.25). `litter` allocates enough to start
	many collections, so a lost object is replaced and the output changes.
**/
typedef DynamicValue = Dynamic;

class Node {
	public var next:Null<Node> = null;
	public final id:Int;

	public function new(id:Int)
		this.id = id;
}

enum Message {
	Plain(payload:DynamicValue);
	Tagged(name:String, payload:DynamicValue);
	Group(items:Array<Message>);
	Empty;
}

/** The base class owns the `Dynamic` field, so the subclass trace must reach it. */
class Holder {
	public var value:DynamicValue = null;

	public function new() {}
}

class NamedHolder extends Holder {
	public final name:String;
	public var message:Message = Empty;

	public function new(name:String) {
		super();
		this.name = name;
	}
}

class Main {
	static inline final COUNT = 24;

	static function litter():Int {
		var total = 0;
		for (_ in 0...3000) {
			final first = new Node(-1);
			first.next = new Node(-2);
			total += first.id;
		}
		return total;
	}

	static function idOf(value:DynamicValue):Int {
		final node:Node = value;
		return node.id;
	}

	static function message(index:Int):Message
		return switch index % 4 {
			case 0: Tagged("tag" + index, new Node(index));
			case 1: Plain(new Node(index));
			case 2: Group([Plain(new Node(index)), Tagged("in", new Node(index + 1)), Empty]);
			case _: Empty;
		};

	static function weight(message:Message):Int
		return switch message {
			case Plain(payload):
				final node:Node = payload;
				node.id;
			case Tagged(name, payload): name.length * 100 + idOf(payload);
			case Group(items):
				var total = 0;
				for (item in items)
					total += weight(item);
				total;
			case Empty: 0;
		};

	static function holders():String {
		final kept:Array<NamedHolder> = [];
		for (index in 0...COUNT) {
			final holder = new NamedHolder("h" + index);
			final node = new Node(index);
			holder.value = node;
			holder.message = message(index);
			kept.push(holder);
			litter();
		}
		var text = "holders";
		for (holder in kept)
			text += " " + (idOf(holder.value) + weight(holder.message) + holder.name.length);
		return text;
	}

	static function messages():String {
		final kept:Array<Message> = [];
		var current = Empty;
		var text = "messages";
		for (index in 0...COUNT) {
			current = message(index);
			kept.push(message(index + 1));
			litter();
			text += " " + weight(current);
		}
		for (value in kept)
			text += " " + weight(value);
		return text;
	}

	static function main():Void {
		Sys.println(holders());
		Sys.println(messages());
	}
}
