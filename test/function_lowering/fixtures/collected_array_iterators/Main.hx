/**
	Iterate over an Array that the garbage collector owns.

	`a.iterator()` and `for (index => value in a)` create an iterator that can
	outlive every other reference to its Array. The collector counts no references,
	so the iterator registers the Array as a root (haxe_c-oogu.80). `returned` and
	`returnedPairs` keep only the iterator while `pressure` allocates enough to
	start collections. Without the root, the sanitized build reads freed memory.
**/
class Node {
	public final id:Int;
	public var next:Null<Node> = null;

	public function new(id:Int)
		this.id = id;
}

enum Shape {
	Named(name:String);
	Linked(node:Null<Node>);
	Empty;
}

class Main {
	static function pressure():Int {
		var total = 0;
		for (index in 0...9000) {
			final node = new Node(index);
			node.next = new Node(1);
			final next = node.next;
			if (next != null)
				total += next.id;
		}
		return total;
	}

	static function values(start:Int):Iterator<Node> {
		final nodes = [new Node(start), new Node(start + 1)];
		nodes[0].next = new Node(70);
		return nodes.iterator();
	}

	static function pairs(start:Int)
		return [new Node(start), new Node(start + 1)].keyValueIterator();

	static function returned(start:Int):Int {
		final iterator = values(start);
		var total = 0;
		while (iterator.hasNext()) {
			pressure();
			final node = iterator.next();
			final next = node.next;
			total += node.id + (next == null ? 0 : next.id);
		}
		return total;
	}

	static function returnedPairs(start:Int):Int {
		final iterator = pairs(start);
		pressure();
		final first = iterator.next();
		pressure();
		final second = iterator.next();
		return first.key + first.value.id * 10 + second.key * 100 + second.value.id * 1000;
	}

	// The cursor reads the live Array, so it also visits the added elements.
	static function growing(start:Int):String {
		final nodes = [new Node(start)];
		final iterator = nodes.iterator();
		var total = 0;
		while (iterator.hasNext()) {
			final node = iterator.next();
			if (nodes.length < 4)
				nodes.push(new Node(node.id + 1));
			total = total * 10 + node.id;
		}
		return total + "/" + nodes.length;
	}

	// The removed element stays alive while the caller uses it.
	static function removed(start:Int):Int {
		final nodes = [new Node(start), new Node(start + 1)];
		final iterator = nodes.iterator();
		final alias = iterator;
		final first = alias.next();
		nodes.shift();
		pressure();
		return first.id * 10 + (iterator.hasNext() ? 1 : 0);
	}

	static function find(nodes:Array<Node>, wanted:Int):Int {
		for (index => node in nodes)
			if (node.id == wanted)
				return index;
		return -1;
	}

	static function weight(shape:Shape):Int
		return switch shape {
			case Named(_): 1;
			case Linked(node): node == null ? 2 : node.id;
			case Empty: 0;
		}

	static function shapes(start:Int):Int {
		final list = [Named("n" + start), Empty, Linked(new Node(start)), Linked(null), Named("x")];
		var total = 0;
		for (index => shape in list)
			total += (index + 1) * weight(shape);
		final iterator = list.iterator();
		while (iterator.hasNext())
			total = total * 3 + weight(iterator.next());
		return total;
	}

	static function main() {
		for (start in 3...5) {
			Sys.println("returned " + returned(start));
			Sys.println("pairs " + returnedPairs(start));
			Sys.println("growing " + growing(start));
			Sys.println("removed " + removed(start));
			Sys.println("found " + find([new Node(1), new Node(start)], start));
			Sys.println("shapes " + shapes(start));
		}
	}
}
