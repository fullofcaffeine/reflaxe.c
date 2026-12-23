/**
	Turn base-typed values that hold subclass objects into interface values.

	The compiler knows only the type of the variable at the conversion. An
	overridden method must still run the body of the object, not of that type
	(haxe_c-oogu.69). The runner compares the output with Eval, builds with
	sanitizers, and checks that every allocation is freed.
**/
interface Labelled {
	function label():String;
	function weight(count:Int):Int;
}

interface Movable extends Labelled {
	function move():Int;
}

/** Declares `label`, but does not implement the interface itself. */
class Thing {
	public function new() {}

	public function label():String
		return "thing";
}

class Crate extends Thing implements Movable {
	final size:Int;

	public function new(size:Int) {
		super();
		this.size = size;
	}

	public function weight(count:Int):Int
		return size + count;

	public function move():Int
		return 1;

	override public function label():String
		return "crate";
}

class Barrel extends Crate {
	public function new(size:Int)
		super(size);

	override public function label():String
		return "barrel" + size;
}

/** Inherits `label` from `Barrel` and replaces the other methods. */
class Keg extends Barrel {
	public function new(size:Int)
		super(size);

	override public function weight(count:Int):Int
		return size * count;

	override public function move():Int
		return 2;
}

/** Shares the class table of `Thing`, but has no interface. */
class Stone extends Thing {
	public function new()
		super();

	override public function label():String
		return "stone";
}

interface Sized {
	function size():Int;
}

class Slot<T> implements Sized {
	final value:T;

	public function new(value:T)
		this.value = value;

	public function get():T
		return value;

	public function size():Int
		return 1;
}

/** Changes only `Slot<Int>`; `Slot<String>` keeps its body. */
class WideSlot extends Slot<Int> {
	public function new(value:Int)
		super(value);

	override public function size():Int
		return value;
}

class Main {
	static function show(item:Labelled):String
		return item.weight(3) + " " + item.label();

	/** The parent interface value comes from a child interface value. */
	static function push(item:Movable):String
		return item.move() + ":" + show(item);

	static function asCrate(crate:Crate):String
		return push(crate);

	static function asBarrel(barrel:Barrel):String
		return push(barrel);

	static function name(thing:Thing):String
		return thing.label();

	static function sizeOf(item:Sized):Int
		return item.size();

	static function number(slot:Slot<Int>):Int
		return sizeOf(slot) * 10 + slot.get();

	static function text(slot:Slot<String>):Int
		return sizeOf(slot) * 10 + slot.get().length;

	static function main():Void {
		final crate = new Crate(1);
		final barrel = new Barrel(2);
		final keg = new Keg(4);
		Sys.println("item " + asCrate(crate));
		Sys.println("item " + asCrate(barrel));
		Sys.println("item " + asCrate(keg));
		Sys.println("item " + asBarrel(barrel));
		Sys.println("item " + asBarrel(keg));
		final base:Crate = keg;
		final view:Labelled = base;
		Sys.println("view " + view.weight(2) + " " + view.label());
		final stone = new Stone();
		Sys.println(name(stone) + " " + name(keg));
		final plain = new Slot<Int>(4);
		final wide = new WideSlot(7);
		final word = new Slot<String>("abc");
		Sys.println("size " + number(plain) + " " + number(wide) + " " + text(word));
	}
}
