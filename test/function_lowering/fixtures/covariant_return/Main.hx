/**
	Override methods with a result that is a subclass of the inherited result.

	A call through the base type must get the same object as a base value. A call
	through the subclass must keep the exact result type (haxe_c-oogu.71). The
	runner compares the output with Eval, builds with sanitizers, and checks that
	every allocation is freed.
**/
class Part {
	public final code:Int;

	public function new(code:Int)
		this.code = code;

	public function name():String
		return "part" + code;
}

class Gear extends Part {
	public final teeth:Int;

	public function new(code:Int) {
		super(code);
		teeth = code * 10;
	}

	override public function name():String
		return "gear" + teeth;
}

class Cog extends Gear {
	public function new(code:Int)
		super(code);

	override public function name():String
		return "cog" + code;
}

class Shop {
	public function new() {}

	public function make():Part
		return new Part(1);

	/** Calls the method of the object, not the one of this class. */
	public function pair():String
		return make().name() + make().name();
}

/** Declares the exact result; `Shop` does not implement this interface. */
interface GearMaker {
	function make():Gear;
}

/** Declares only the base result of the same method. */
interface PartMaker {
	function make():Part;
}

class GearShop extends Shop implements GearMaker implements PartMaker {
	public function new()
		super();

	override public function make():Gear
		return new Gear(2);

	public function teeth():Int
		return make().teeth;
}

class CogShop extends GearShop {
	public function new()
		super();

	override public function make():Cog
		return new Cog(3);
}

/** Returns an object that lives longer than the call. */
class Shelf extends CogShop {
	final kept:Cog;

	public function new() {
		super();
		kept = new Cog(4);
	}

	override public function make():Cog
		return kept;

	/** A `super` call names one body and keeps its exact result. */
	public function fresh():Int
		return super.make().code;
}

/** The type argument decides what `get` returns. */
class Source<T> {
	final value:T;

	public function new(value:T)
		this.value = value;

	public function get():T
		return value;
}

class GearSource extends Source<Part> {
	public function new()
		super(new Part(5));

	override public function get():Gear
		return new Gear(6);
}

class Main {
	static function shop(value:Shop):String {
		final part = value.make();
		return part.name() + ":" + value.pair();
	}

	static function gearShop(value:GearShop):Int {
		final gear = value.make();
		return gear.teeth + value.teeth();
	}

	static function gears(value:GearMaker):Int {
		final gear = value.make();
		return gear.teeth;
	}

	static function parts(value:PartMaker):String {
		final part = value.make();
		return part.name();
	}

	/** The compiler knows only `GearShop` at both conversions. */
	static function views(value:GearShop):String
		return gears(value) + parts(value);

	static function source(value:Source<Part>):String {
		final part = value.get();
		return part.name();
	}

	static function main():Void {
		final plain = new Shop();
		final gear = new GearShop();
		final cog = new CogShop();
		final shelf = new Shelf();
		Sys.println("shop " + shop(plain) + " " + shop(gear) + " " + shop(cog) + " " + shop(shelf));
		Sys.println(gearShop(gear) + " " + gearShop(cog) + " " + gearShop(shelf));
		Sys.println(views(gear) + " " + views(cog) + " " + views(shelf));
		final parts = new Source<Part>(new Part(7));
		final derived = new GearSource();
		Sys.println(source(parts) + " " + source(derived) + " " + derived.get().teeth + " " + shelf.fresh());
	}
}
