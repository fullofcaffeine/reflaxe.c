/**
	A generic method that a subclass overrides has no table slot.

	A slot has one C signature, but `pick` needs one for each type that a call
	gives it. The call can run two bodies here, so the compiler must stop instead
	of selecting one of them.
**/
class Box<T> {
	final value:T;

	public function new(value:T) {
		this.value = value;
	}

	public function pick<U>(other:U):U {
		return other;
	}
}

/** A second body for `Box<Int>.pick`. */
class ChildBox extends Box<Int> {
	public function new(value:Int) {
		super(value);
	}

	override public function pick<U>(other:U):U {
		return other;
	}
}

/** Creates both classes and calls through the superclass type. */
class Main {
	static function through(box:Box<Int>):Int
		return box.pick(3);

	static function main():Void {
		if (through(new Box<Int>(1)) + through(new ChildBox(2)) != 6)
			throw "unreachable";
	}
}
