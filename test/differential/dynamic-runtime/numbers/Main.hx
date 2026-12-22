/** One alias for the only untyped boundary that this fixture needs. */
private typedef ReferenceDynamic = Dynamic;

/**
	Compare numbers that are stored in `Dynamic`.

	Haxe compares an Int with a Float by value, although each keeps its own type
	inside the Dynamic value. A number never equals a Bool or a String. Each line
	prints the answers for one group; Eval prints the same lines.
**/
class Main {
	static function main():Void {
		final one:ReferenceDynamic = 1;
		final oneFloat:ReferenceDynamic = 1.0;
		final half:ReferenceDynamic = 1.5;
		Sys.println('equal:${one == oneFloat}:${oneFloat == one}:${one != oneFloat}:${oneFloat != one}');
		Sys.println('different:${one == half}:${half == one}:${one != half}:${half != one}');

		final zero = 0.0;
		final notANumber:ReferenceDynamic = zero / zero;
		Sys.println('nan:${notANumber == one}:${one == notANumber}:${notANumber == notANumber}:${notANumber != notANumber}');

		final largest:ReferenceDynamic = 2147483647;
		final largestFloat:ReferenceDynamic = 2147483647.0;
		final smallest:ReferenceDynamic = -2147483647 - 1;
		final smallestFloat:ReferenceDynamic = -2147483648.0;
		Sys.println('limits:${largest == largestFloat}:${smallestFloat == smallest}:${largest == smallestFloat}');

		final noInt:ReferenceDynamic = 0;
		final minusZero:ReferenceDynamic = -zero;
		final no:ReferenceDynamic = false;
		final text:ReferenceDynamic = "1";
		Sys.println('kinds:${noInt == minusZero}:${noInt == no}:${one == text}:${text == oneFloat}');
	}
}
