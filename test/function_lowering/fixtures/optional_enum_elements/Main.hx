class Node {
	public var next:Null<Node> = null;
	public final id:Int;

	public function new(id:Int)
		this.id = id;
}

/** `Linked` owns text and refers to an object that the collector manages. */
enum Entry {
	Linked(name:String, node:Node);
	Listed(values:Array<Int>);
	Empty;
}

/**
	Read an array whose elements are optional enum values that own data.

	Reading an element makes a copy, which must release its text or array later.
	The compiler named that release after a plain enum, although the element is an
	optional value, and stopped with an internal error (haxe_c-oogu.78).
	The literal and push both construct Listed. Its array shares storage with
	Linked's fields, so publishing Linked's node for it would read the inactive
	member of a C union (haxe_c-oogu.81). `litter`
	starts many collections, so an object that loses its root is replaced and the
	output changes. The allocation balance shows that each value is released once.
**/
class Main {
	static inline final COUNT = 12;

	static function litter():Int {
		var total = 0;
		for (_ in 0...3000) {
			final node = new Node(-1);
			node.next = new Node(-2);
			final other = node.next;
			if (other != null)
				total += other.id;
		}
		return total;
	}

	static function show(entry:Null<Entry>):String
		return if (entry == null) "none" else switch entry {
			case Linked(name, node): name + node.id;
			case Listed(values): "list" + values.length;
			case Empty: "empty";
		};

	static function pick(entries:Array<Null<Entry>>, index:Int):Null<Entry>
		return entries[index];

	static function main():Void {
		for (index in 0...COUNT) {
			final entries:Array<Null<Entry>> = [Linked("literal" + index, new Node(index)), null, Listed([index, 2])];
			entries.push(Linked("pushed" + index, new Node(index + 1)));
			entries.push(Empty);
			entries.push(Listed([index]));
			litter();
			final read = pick(entries, index % entries.length);
			final copy = entries.copy();
			entries[0] = null;
			litter();
			Sys.println("read:" + show(read));
			for (entry in entries)
				Sys.println(show(entry));
			for (entry in copy) {
				if (index % 4 == 0)
					break;
				Sys.println(show(entry));
			}
		}
	}
}
