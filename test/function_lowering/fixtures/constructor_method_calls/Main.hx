/**
	Call methods from constructors, through `super` and on the new object.

	The object exists there, so generated C must not compare the address of its
	embedded base object with `NULL`; strict C compilers reject that
	(haxe_c-oogu.73). The runner compares the output with Eval, builds with
	sanitizers, and checks that every allocation is freed.
**/
class Seed {
	public final value:Int;

	public function new(value:Int)
		this.value = value;
}

class Plant {
	public var height:Int;
	public var log:String = "";

	public function new() {
		height = 3;
		log = log + name();
	}

	public function name():String
		return "plant ";

	public function grow(days:Int):Int
		return height + days;

	public function seed():Seed
		return new Seed(height);
}

class Tree extends Plant {
	public var rings:Int;

	final kept:Seed;

	public function new(tall:Bool) {
		super();
		kept = new Seed(super.seed().value + 1);
		// The argument chooses a path before the call continues.
		rings = super.grow(tall ? 1 : 2) + grow(tall ? 10 : 20) + scale(2);
		if (tall)
			rings += super.grow(rings);
		for (day in 0...3)
			rings += super.grow(day);
		log = log + name();
	}

	public function scale(factor:Int):Int
		return factor * 1000;

	override public function name():String
		return "tree ";

	override public function grow(days:Int):Int
		return height * days;

	override public function seed():Seed
		return kept;
}

class Oak extends Tree {
	public function new() {
		super(true);
		rings += grow(5);
	}

	override public function grow(days:Int):Int
		return super.grow(days) + 7;
}

class Box<T> {
	final content:T;

	public function new(content:T)
		this.content = content;

	public function get():T
		return content;
}

class Label extends Box<String> {
	public final text:String;

	public function new() {
		super("label");
		text = super.get() + get();
	}
}

/** Holds one object inside itself, so a call on that field needs no null check. */
class Shelf {
	final label:Label = new Label();

	public function new() {}

	public inline function read():String
		return label.get();
}

/** Reaches an object inside an object, also from a branch. */
class Room {
	final shelf:Shelf = new Shelf();

	public function new() {}

	public function describe(times:Int):String {
		var text = "room";
		while (times > 0) {
			if (times != 2)
				text += " " + shelf.read();
			times--;
		}
		return text;
	}
}

class Main {
	static function main():Void {
		final tree = new Tree(false);
		final oak = new Oak();
		final label = new Label();
		Sys.println("rings " + tree.rings + " " + oak.rings);
		Sys.println(tree.log + oak.log + tree.seed().value + " " + label.text);
		Sys.println(new Room().describe(3));
	}
}
