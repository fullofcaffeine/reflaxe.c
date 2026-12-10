/**
	An instance call is matched only against related classes.

	`CollisionStack.push` throws, but `values.push(4)` calls `Array.push`, which
	is unrelated, so the catch around it must not be rejected.
**/
class CollisionStack {
	final items:Array<Int> = [];

	public function new() {}

	public function push(v:Int):Int {
		if (items.length > 3)
			throw 1;
		items.push(v);
		return items.length;
	}
}

class UnrelatedMethodName {
	static function fill(values:Array<Int>):Int {
		try {
			values.push(4);
		} catch (e:String) {
			return -1;
		}
		return values.length;
	}

	static function main():Void {
		final stack = new CollisionStack();
		Sys.println(stack.push(1));
		Sys.println(fill([1, 2]));
	}
}
