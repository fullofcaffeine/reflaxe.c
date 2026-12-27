/**
	Calls through a type parameter that is limited to a generic class.

	`T` in `ask<T:Sign<Int>>` is not a class. The object can have any class that
	extends `Sign<Int>`, so a call must run the override of the real object. Haxe
	prints this parameter as `ask.T`, like the class `T` in the package `ask`.
**/
class Sign<V> {
	final value:V;

	public function new(value:V)
		this.value = value;

	public function who():Int
		return 1;

	public function read():V
		return value;
}

/** Overrides both methods. */
class Wide extends Sign<Int> {
	public function new()
		super(20);

	override public function who():Int
		return 2;

	override public function read():Int
		return super.read() + 1;
}

/** A final class that is a type argument, too. */
final class Last extends Sign<Int> {
	public function new()
		super(30);

	override public function who():Int
		return 3;
}

/** Uses the other type argument, so it must not change the calls on `Sign<Int>`. */
class Name extends Sign<String> {
	public function new()
		super("name");

	override public function who():Int
		return 5;
}

/** No class overrides this method, so every call can go straight to it. */
class Quiet<V> {
	public function new() {}

	public function level():Int
		return 6;
}

class Hush extends Quiet<Int> {}

/** The parameter of a class needs the same treatment. */
class Desk<T:Sign<Int>> {
	final sign:T;

	public function new(sign:T)
		this.sign = sign;

	public function who():Int
		return sign.who();
}

class Main {
	static function ask<T:Sign<Int>>(own:T):String
		return own.who() + ":" + own.read();

	static function name<T:Sign<String>>(own:T):String
		return own.who() + ":" + own.read();

	static function level<T:Quiet<Int>>(own:T):Int
		return own.level();

	static function main():Void {
		Sys.println("ask " + ask(new Wide()) + " " + ask(new Last()) + " " + ask(new ask.T()) + " " + ask(new Sign<Int>(9)));
		Sys.println("name " + name(new Name()) + " " + name(new Sign<String>("plain")));
		Sys.println("level " + level(new Hush()));
		Sys.println("desk " + new Desk(new Wide()).who() + " " + new Desk(new ask.T()).who());
	}
}
