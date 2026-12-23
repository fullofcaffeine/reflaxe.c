/**
	Use a conditional as a later argument of a constructor call.

	`new Pair(first, ready ? 4 : 5)` computes `first` before the conditional
	chooses its value. The compiler must save `first` until the call, because the
	conditional starts new blocks of code (haxe_c-oogu.87). Each kind of
	construction evaluates its arguments in the same way: a collected object, a
	stack object, an owned child object, a replacement of a stack object, and the
	base constructor. `litter` starts many collections while an argument runs, so
	a saved object that loses its root is replaced and the output changes.
**/
class Node {
	public var next:Null<Node> = null;
	public final id:Int;

	public function new(id:Int)
		this.id = id;
}

/** The collector manages this class, because it refers to other objects. */
class Pair {
	public final first:Node;
	public final label:String;
	public final amount:Int;
	public final second:Null<Node>;

	public function new(first:Node, label:String, amount:Int, second:Null<Node>) {
		this.first = first;
		this.label = label;
		this.amount = amount;
		this.second = second;
	}

	public function describe():String {
		final other = second;
		return label + ":" + first.id + ":" + amount + ":" + (other == null ? -1 : other.id);
	}
}

enum Choice {
	Listed(values:Array<Int>);
	Named(name:String);
	Nothing;
}

/** A new enum value is an argument here. The caller must release its array or text. */
class Chosen {
	public final total:Int;
	public final amount:Int;

	public function new(choice:Choice, amount:Int) {
		total = switch choice {
			case Listed(values): values[0] + values.length;
			case Named(name): name.length;
			case Nothing: 0;
		};
		this.amount = amount;
	}
}

enum Chain {
	End;
	Link(value:Int, next:Chain);
}

/** The field keeps the recursive value after the caller releases its own. */
class Linked {
	final chain:Chain;
	final amount:Int;

	public function new(chain:Chain, amount:Int) {
		this.chain = chain;
		this.amount = amount;
	}

	public function total():Int
		return sum(chain) + amount;

	static function sum(chain:Chain):Int
		return switch chain {
			case End: 0;
			case Link(value, next): value + sum(next);
		};
}

class TaggedPair extends Pair {
	public function new(index:Int)
		super(new Node(index), "tagged" + index, index > 5 ? Main.litter() : 3, index % 2 == 0 ? new Node(-index) : null);
}

/** This class owns text and refers to no collected object, so it lives on the stack. */
class Note {
	public final text:String;
	public final size:Int;

	public function new(text:String, size:Int) {
		this.text = text;
		this.size = size;
	}
}

class Folder {
	public final note:Note;
	public final node:Node;

	public function new(index:Int) {
		note = new Note("folder" + index, index > 5 ? 1 : index);
		node = new Node(index);
	}
}

class Main {
	static inline final COUNT = 12;

	public static function litter():Int {
		var total = 0;
		for (_ in 0...3000) {
			final first = new Node(-1);
			first.next = new Node(-2);
			total += first.id;
		}
		return total;
	}

	/** A loop that Haxe does not work out itself, so the choices stay in the program. */
	static function remainder(limit:Int):Int {
		var total = 0;
		for (index in 0...limit)
			total += index % 3;
		return total % 2;
	}

	static function notes():String {
		final odd = remainder(50);
		var note = new Note("first" + odd, odd > 0 ? 6 : 7);
		final before = note.text + note.size;
		note = new Note("second" + note.size, odd == 0 ? 8 : note.size);
		return before + ":" + note.text + note.size;
	}

	/** Pass new enum values, first without a conditional and then before one. */
	static function choices(index:Int):String {
		final listed = new Chosen(Listed([index, 7]), 3);
		final named = new Chosen(Named("name" + index), index > 5 ? litter() : 4);
		final nothing = new Chosen(Nothing, index > 3 ? 1 : 2);
		final linked = new Linked(Link(index, Link(5, End)), index > 3 ? 1 : 2);
		return (listed.total
			+ listed.amount)
			+ ":"
			+ (named.total + named.amount)
			+ ":"
			+ (nothing.total + nothing.amount)
			+ ":"
			+ linked.total();
	}

	static function main():Void {
		for (index in 0...COUNT) {
			final pair = new Pair(new Node(index), "pair" + index, index > 5 ? litter() : 5, index > 3 ? new Node(1) : null);
			litter();
			Sys.println(pair.describe());
			final tagged = new TaggedPair(index);
			litter();
			Sys.println(tagged.describe());
			final folder = new Folder(index);
			litter();
			Sys.println(folder.note.text + folder.note.size + ":" + folder.node.id);
			Sys.println(choices(index));
		}
		Sys.println(notes());
	}
}
