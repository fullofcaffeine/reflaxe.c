import pack.deep.Shape;

/** Passes a class as a type argument. An interface is rejected there. */
class Main {
	static function id<T>(value:T):T
		return value;

	static function main():Void {
		final shape:Null<Shape> = null;
		if (id(shape) != null)
			Sys.println("unexpected");
	}
}
