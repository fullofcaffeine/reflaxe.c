/** A generic local function is not supported, also beside a class with that name. */
class Main {
	static function number(value:pick.T):Int
		return value.number;

	static function main():Void {
		// The class comes first. The parameter must not take its C type.
		final known = new pick.T(7);
		Sys.println("number " + number(known));
		function pick<T>(value:T):T
			return value;
		Sys.println("picked " + number(pick(known)));
	}
}
