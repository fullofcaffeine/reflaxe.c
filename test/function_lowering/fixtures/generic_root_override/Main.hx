/**
	Calls through a generic class whose subclasses override its methods.

	`Slot<Int>` and `Slot<String>` need different C signatures, so each one has its
	own method table. A call must run the override of the real object, also when
	the call is made inside the generic class or in a constructor.
**/
class Slot<T> {
	public var value:T;
	public var trace:String = "";

	public function new(value:T) {
		this.value = value;
		start();
	}

	public function start():Void
		trace += "slot";

	public function get():T
		return value;

	public function put(next:T):Void
		value = next;

	public function rank():Int
		return 1;

	/** Calls an overridable method on `this`. */
	public function report():Int
		return rank() * 10;
}

/** Overrides methods that use the type argument and methods that do not. */
class CountSlot extends Slot<Int> {
	public function new()
		super(7);

	override public function start():Void {
		super.start();
		trace += "+count";
	}

	override public function get():Int
		return super.get() + 1;

	override public function rank():Int
		return 2;
}

/** Uses the table of the other type argument. */
class NameSlot extends Slot<String> {
	public function new()
		super("name");

	override public function put(next:String):Void
		super.put(next + "?");

	override public function rank():Int
		return 3;
}

/** Gives its superclass a different argument from its own, and adds a method. */
class ListSlot<T> extends Slot<Array<T>> {
	final first:T;

	public function new(first:T) {
		super([first]);
		this.first = first;
	}

	override public function get():Array<T>
		return [first, first, first];

	public function own():Int
		return 100;

	public function total():Int
		return own() + rank();
}

/** Overrides one method of each generic class above it. */
class IntListSlot extends ListSlot<Int> {
	public function new()
		super(5);

	override public function own():Int
		return super.own() + 1;

	override public function rank():Int
		return super.rank() + 4;
}

/** A generic class without a body for one method. */
abstract class Shape<T> {
	public final size:T;

	public function new(size:T)
		this.size = size;

	public abstract function draw():String;

	public function twice():String
		return draw() + draw();
}

class Dot extends Shape<Int> {
	public function draw():String
		return "." + size;
}

class Line extends Shape<Int> {
	public function draw():String
		return "-" + size;
}

class Main {
	static function ints(slot:Slot<Int>):String
		return slot.trace + " " + slot.get() + " " + slot.rank() + " " + slot.report();

	static function texts(slot:Slot<String>):String {
		slot.put("next");
		return slot.trace + " " + slot.get() + " " + slot.rank() + " " + slot.report();
	}

	/** Works on any type argument; each one uses its own table. */
	static function replace<T>(slot:Slot<T>, next:T):T {
		slot.put(next);
		return slot.get();
	}

	static function lists(slot:Slot<Array<Int>>):Int {
		var sum = slot.rank() * 1000;
		for (item in slot.get())
			sum += item;
		return sum;
	}

	static function owned(slot:ListSlot<Int>):Int
		return slot.own() * 1000 + slot.total();

	static function drawn(shape:Shape<Int>):String
		return shape.draw() + shape.twice();

	static function main():Void {
		Sys.println(ints(new Slot<Int>(3)));
		Sys.println(ints(new CountSlot()));
		Sys.println(texts(new Slot<String>("first")));
		Sys.println(texts(new NameSlot()));
		final count:Slot<Int> = new CountSlot();
		final name:Slot<String> = new NameSlot();
		Sys.println(Std.string(replace(count, 40)));
		Sys.println(replace(name, "new"));
		Sys.println(Std.string(lists(new Slot<Array<Int>>([1, 2]))));
		Sys.println(Std.string(lists(new ListSlot<Int>(6))));
		Sys.println(Std.string(lists(new IntListSlot())));
		Sys.println(Std.string(owned(new ListSlot<Int>(6))));
		Sys.println(Std.string(owned(new IntListSlot())));
		Sys.println(drawn(new Dot(1)) + drawn(new Line(2)));
	}
}
