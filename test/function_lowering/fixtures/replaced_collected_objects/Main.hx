/**
	Store a new collected object directly in a local or a `Dynamic` place.

	The collector manages a class that refers to other objects. A local of such a
	class holds a pointer, so a new object can replace the old one in a branch or
	loop (haxe_c-oogu.79). A `Dynamic` field or local accepts a new object in the
	same way (haxe_c-53k.28). `litter` starts many collections, so an object that
	loses its root is replaced and the output changes.
**/
typedef DynamicValue = Dynamic;

class Node {
	public var next:Null<Node> = null;
	public final id:Int;

	public function new(id:Int)
		this.id = id;
}

interface Weighed {
	function weight():Int;
}

class Holder implements Weighed {
	public final size:Int;
	public var value:DynamicValue = null;

	final node:Null<Node>;

	public function new(size:Int) {
		this.size = size;
		node = new Node(size);
	}

	public function weight():Int {
		final current = node;
		return current == null ? -1000 : size + current.id;
	}
}

class DoubleHolder extends Holder {
	override public function weight():Int
		return super.weight() * 2;
}

class Main {
	static inline final COUNT = 12;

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

	/** The new object reads the one that it replaces. The first object stays alive. */
	static function chained(index:Int):Holder {
		var current = new Holder(1);
		final first = current;
		for (step in 0...index) {
			current = new Holder(current.size + step);
			litter();
		}
		current.value = new Node(first.weight());
		return current;
	}

	static function branches(index:Int):Int {
		var own = new Holder(1);
		var base = new Holder(2);
		var face:Weighed = new Holder(3);
		var loose:DynamicValue = new Node(4);
		if (index % 2 == 0) {
			own = new Holder(index);
			base = new DoubleHolder(index);
			face = new DoubleHolder(index + 1);
			loose = new Node(index);
		}
		litter();
		return own.weight() + base.weight() + face.weight() + idOf(loose);
	}

	static function main():Void {
		var text = "replaced";
		for (index in 0...COUNT) {
			final last = chained(index % 4);
			litter();
			text += " " + last.weight() + ":" + idOf(last.value) + ":" + branches(index);
		}
		Sys.println(text);
	}
}
