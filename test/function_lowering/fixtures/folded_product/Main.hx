/**
	An inline product can fold to a whole number while the caller still
	expects a Float. Use a fraction after the call to check the result type.
**/
class Main {
	static inline function scale(value:Float, factor:Float):Float
		return value * factor;

	static function show(value:Float):Void
		Sys.println("scaled " + Std.int(value * 0.5));

	static function main():Void {
		show(scale(-1, 10));
		show(scale(1, 10));
	}
}
