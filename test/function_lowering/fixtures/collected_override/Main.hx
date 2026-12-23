class Shape {
	public final startArea:Int;
	public var next:Null<Shape> = null;

	final name:String;

	public function new(name:String) {
		this.name = name;
		startArea = area();
	}

	public function area():Int
		return 1;

	public function text():String
		return name + Std.string(area());
}

class Square extends Shape {
	final side:Int;

	public function new(side:Int) {
		this.side = side;
		super("square" + Std.string(side));
	}

	override public function area():Int
		return side * side;
}

class Group extends Shape {
	final parts:Array<Shape> = [];

	public function new()
		super("group");

	public function add(shape:Shape):Void
		parts.push(shape);

	/** The base constructor calls this method before a part exists. */
	override public function area():Int {
		var total = 0;
		for (part in parts)
			total += part.area();
		return total;
	}

	override public function text():String
		return super.text() + "/" + parts.length;
}

/**
	Call overridden methods on objects that the garbage collector owns.

	Such an object needs a pointer to its method table and a type description for
	the collector (haxe_c-oogu.53). The program keeps some objects, and drops
	many others that point at each other. The collector must then run without
	touching the kept objects. The runner compares the output with Eval, builds
	with sanitizers, and checks that every allocation is freed.
**/
class Main {
	static function make(kind:Int):Shape {
		if (kind == 0)
			return new Shape("plain");
		return new Square(kind);
	}

	static function main():Void {
		final kept:Array<Shape> = [];
		final group = new Group();
		for (kind in 0...20) {
			final shape = make(kind);
			kept.push(shape);
			group.add(shape);
		}
		kept.push(group);

		var dropped = 0;
		for (round in 0...300) {
			final other = new Group();
			for (side in 0...20) {
				final square = new Square(side);
				square.next = other;
				other.add(square);
			}
			dropped += other.area();
		}
		Sys.println('collected: $dropped');

		var total = 0;
		for (shape in kept)
			total += shape.area();
		Sys.println(total);
		Sys.println(kept[0].text());
		Sys.println(kept[3].text());
		Sys.println(kept[3].startArea);
		Sys.println(group.text());

		kept[0].next = group;
		final linked = kept[0].next;
		if (linked != null)
			Sys.println(linked.area());
	}
}
