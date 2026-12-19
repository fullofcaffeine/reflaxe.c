/**
	A generic function with an instance already in the program.

	The generic-edit case changes this body; haxe.c must rebuild the existing
	`tagged<Int>` instance rather than replay it.
**/
class GenericTag {
	/** Returns a fixed tag for any value; `T` gives haxe.c one instance per type. */
	public static function tagged<T>(value:T):Int {
		return 1;
	}
}
