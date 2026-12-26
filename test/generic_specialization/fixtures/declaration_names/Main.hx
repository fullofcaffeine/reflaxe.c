/** Uses one example of each kind of declaration, so that the probe can read its name. */
class Main {
	static function id<T>(value:T):T
		return value;

	static function shadow<Array>(value:Array):Array
		return value;

	static function main():Void {
		final real:id.T = null;
		final closure = "text".charAt;
		final bytes = haxe.io.Bytes.alloc(1);
		final numbers = [1, 2];
		id(real);
		shadow(1);
		closure(0);
		bytes.get(numbers.length);
		trace((null : right.Lookalikes.Date));
		left.One.use();
		left.Two.use();
		trace((null : left.Atomic_Impl_));
		new haxe.ds.IntMap<Int>().set(1, 1);
		new haxe.ds.StringMap<Int>().set("a", 1);
		haxe.Timer.stamp();
		Date.now();
		trace((null : left.One.Second), (null : right.Second));
	}
}
