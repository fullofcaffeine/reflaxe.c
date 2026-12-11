/**
 * Separates local-pointer stability from the lifetime of an owned child.
 * Ordinary nullable input remains checked at its first dereference. Later
 * reads use the same local unless a negative case explicitly replaces it.
 */
final class CheckedLocal {
	/** Keep an ordinary call between the initial check and fresh loads. */
	public static function unrelated(value:Int):Int
		return value + 2;

	/** Return three independent field reads plus the unrelated scalar result. */
	public static function read(value:Null<CheckedCell>):Int {
		var selected = value;
		final first = selected.left;
		final extra = unrelated(1);
		final second = selected.right;
		final third = selected.left;
		return first + second + third + extra;
	}

	/** Replacing the local invalidates the proof from its earlier dereference. */
	public static function replaceWithNull(value:CheckedCell):Int {
		var selected:Null<CheckedCell> = value;
		final first = selected.left;
		selected = null;
		return first + selected.right;
	}

	/** A captured mutable local cannot keep a proof across its closure call. */
	public static function clearThroughCapture(value:CheckedCell):Int {
		var selected:Null<CheckedCell> = value;
		final clear = function():Void {
			selected = null;
		};
		final first = selected.left;
		clear();
		return first + selected.right;
	}
}
