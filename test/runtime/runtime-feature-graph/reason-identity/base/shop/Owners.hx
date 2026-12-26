package shop;

/** Becomes a function value in `Owners.enumConstructor`. */
enum Order {
	Named(text:String);
	Empty;
}

/** Has the same fields as `aaa.First.Label`, so both are one C struct. */
typedef Ticket = {
	final code:String;
	final text:String;
}

/** Belongs to the collector, because `Owners.grow` returns a new one. */
class Node {
	public final size:Int;
	public final next:Null<Node>;

	public function new(size:Int, next:Null<Node>) {
		this.size = size;
		this.next = next;
	}
}

/** Uses the kinds of code for which the compiler makes a function or a type. */
class Owners {
	/** The record is a parameter, so its type stays in the C program. */
	public static function ticket(code:String):String {
		return ticketText({code: code + "1", text: code + "2"});
	}

	static function ticketText(ticket:Ticket):String {
		return ticket.code + ticket.text;
	}

	public static function localFunction(text:String):String {
		function mark(value:String):String {
			return value + "!";
		}
		return mark(text);
	}

	/** One closure and one plain function go through the same callback parameter. */
	public static function callback(text:String):String {
		return apply(value -> value + text, "a") + apply(shout, "b");
	}

	public static function enumConstructor(text:String):String {
		return switch make(Named, text + ".") {
			case Named(value): value;
			case Empty: "";
		}
	}

	/** The adapter for `grow` keeps its node alive while `grow` allocates. */
	public static function chain():Int {
		final step = change(grow, new Node(3, null)).size;
		final last = change(node -> new Node(node.size + step, node), change(grow, new Node(1, null)));
		return last.size;
	}

	static function change(make:Node->Node, node:Node):Node {
		return make(node);
	}

	static function grow(node:Node):Node {
		return new Node(node.size + 1, node);
	}

	static function apply(change:String->String, value:String):String {
		return change(value);
	}

	static function shout(value:String):String {
		return value + "#";
	}

	static function make(create:String->Order, text:String):Order {
		return create(text);
	}
}
