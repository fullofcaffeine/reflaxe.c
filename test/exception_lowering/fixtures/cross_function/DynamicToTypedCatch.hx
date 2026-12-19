/** The real Haxe exception carrier used only by this language-semantics fixture. */
private typedef ExceptionPayload = Dynamic;

/**
	A Dynamic throw from a called function into a caller's typed catch.

	Only a Dynamic catch-all pushes the runtime frame that receives a Dynamic
	throw, so the caller's Int catch would be skipped.
**/
class DynamicToTypedCatch {
	static function raise(v:ExceptionPayload):Int {
		throw v;
	}

	static function inner():Int {
		try {
			return raise(9);
		} catch (e:Int) {
			return 100;
		}
	}

	static function main():Void {
		Sys.println(inner());
	}
}
