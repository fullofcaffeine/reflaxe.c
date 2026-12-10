/** The real Haxe `Any` payload type used only by this language-semantics fixture. */
private typedef AnyPayload = Any;

/** The Dynamic value the payload starts from, as admitted Dynamic boxing requires. */
private typedef DynamicValue = Dynamic;

/**
	A throw of an `Any` value into a caller's Dynamic catch-all stays accepted.

	`Any` is an abstract over `Dynamic`, so the lowering throws it as a Dynamic
	value, and the caller's Dynamic catch-all frame receives it.
**/
class AnyThrowToDynamicCatch {
	static function raise(c:Bool):Int {
		if (c) {
			// Box through Dynamic first: assigning 9 straight to Any reaches a
			// separate internal error (haxe_c-53k.15).
			final value:DynamicValue = 9;
			final payload:AnyPayload = value;
			throw payload;
		}
		return 1;
	}

	static function inner(c:Bool):Int {
		try {
			return raise(c);
		} catch (e:DynamicValue) {
			// Read the payload: an unread Dynamic catch variable currently
			// trips the strict C warning baseline (haxe_c-53k.17).
			final code:Int = e;
			return code + 91;
		}
	}

	static function main():Void {
		Sys.println(inner(true));
		Sys.println(inner(false));
	}
}
