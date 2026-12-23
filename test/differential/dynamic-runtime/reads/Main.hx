/** One alias for the only untyped boundary that this fixture needs. */
private typedef ReadDynamic = Dynamic;

private class Base {
	public var value:Int;

	public function new(value:Int)
		this.value = value;
}

private class Derived extends Base {}

private class Other {
	public var value:Int;

	public function new(value:Int)
		this.value = value;
}

private enum Side {
	Left;
	Right;
}

private class Link {
	public final value:Int;
	public var next:Null<Link>;

	public function new(value:Int, next:Null<Link>) {
		this.value = value;
		this.next = next;
	}
}

/**
	Use a Dynamic local on paths where a later source line assigns another type.

	The last assignment in the source is not always the one that ran. Each
	function reads or writes the local with the type that it has on that path.
	Eval prints the same lines.
**/
class Main {
	static function show(label:String, value:Int):Void
		Sys.println('$label:$value');

	/** Each branch has its own type, and the paths meet again with one type. */
	static function branch(i:Int):Void {
		final base = new Base(1);
		final other = new Other(2);
		var item:ReadDynamic = base;
		if (i == 1)
			item = other;
		else
			show("branch-base", item.value);
		if (i == 1) {
			item = other;
			item.value = 20;
		} else
			item = other;
		show("branch-other", item.value);
	}

	/** The early return leaves one type for the code after it. */
	static function early(i:Int):Void {
		final base = new Base(3);
		final other = new Other(4);
		var item:ReadDynamic = base;
		if (i == 1) {
			item = other;
			show("early-other", item.value);
			return;
		}
		show("early-base", item.value);
	}

	static function select(i:Int):Void {
		final base = new Base(5);
		final other = new Other(6);
		var item:ReadDynamic = base;
		switch i {
			case 0:
				item = other;
				show("switch-other", item.value);
			case 1:
				show("switch-base", item.value);
				item = other;
			case _:
				item = other;
		}
		show("switch-after", item.value);
	}

	/** Every pass changes the type and changes it back before the next pass. */
	static function loop(i:Int):Void {
		final base = new Base(7);
		final other = new Other(8);
		var item:ReadDynamic = base;
		var turn = 0;
		while (turn <= i) {
			show("loop-base", item.value);
			item = other;
			show("loop-other", item.value);
			item = base;
			turn++;
		}
	}

	/** The next value depends on the previous one, but the type stays the same. */
	static function follow(i:Int):Void {
		final last = new Link(9, null);
		final first = new Link(10, last);
		var link:ReadDynamic = first;
		var turn = 0;
		while (turn < i && turn < 1) {
			link = link.next;
			turn++;
		}
		show("follow", link.value);
	}

	static function twice(value:Float):Float
		return value * 2;

	/** Haxe converts an Int when a Float is expected. */
	static function numbers(i:Int):Void {
		var number:ReadDynamic = 1.5;
		if (i == 1)
			number = 3;
		final exact:Float = number;
		Sys.println('number:${exact + 0.5}:${twice(number)}');
	}

	/** A typed read accepts the class itself, a subclass, and null. */
	static function classes(i:Int):Void {
		final base = new Base(11);
		final derived = new Derived(12);
		var item:ReadDynamic = base;
		if (i == 1)
			item = derived;
		else if (i == 2)
			item = null;
		final typed:Null<Base> = item;
		Sys.println('class:${typed == null ? -1 : typed.value}');
	}

	/** Two dependent assignments in one loop still have one class. */
	static function steps(i:Int):Void {
		final last = new Link(23, null);
		final middle = new Link(22, last);
		final first = new Link(21, middle);
		last.next = first;
		var link:ReadDynamic = first;
		var turn = 0;
		while (turn < i) {
			link = link.next;
			link = link.next;
			turn++;
		}
		show("steps", link.value);
	}

	/** The cases cover the whole enum, so the first value never reaches the read. */
	static function covered(i:Int):Void {
		final first = new Base(31);
		final second = new Other(32);
		final choice = i == 0 ? Left : Right;
		var item:ReadDynamic = first;
		switch choice {
			case Left:
				item = second;
			case Right:
				item = second;
		}
		show("covered", item.value);
	}

	static function derivedFrom(value:Int):Derived
		return new Derived(value);

	static inline function widened(value:Int):Float
		return count(value);

	static function count(value:Int):Int
		return value + 1;

	/** A cast decides the stored type: a Float from an Int, a base from a subclass. */
	static function casts(i:Int):Void {
		final explicit:ReadDynamic = (count(i) : Float);
		final inlined:ReadDynamic = widened(i);
		Sys.println('cast-number:${explicit == 2.0}:${inlined == 2.0}');
		final upcast:ReadDynamic = (derivedFrom(40 + i) : Base);
		show("cast-class", upcast.value);
		final base = new Base(50);
		final other = new Other(60);
		var item:ReadDynamic = base;
		if (i == 1)
			item = other;
		if (i != 1) {
			final checked:ReadDynamic = (item : Base);
			show("cast-checked", checked.value);
		}
	}

	static function main():Void {
		for (i in 0...3) {
			branch(i);
			early(i);
			select(i);
			loop(i);
			follow(i);
			steps(i);
			covered(i);
			casts(i);
			numbers(i);
			classes(i);
		}
	}
}
