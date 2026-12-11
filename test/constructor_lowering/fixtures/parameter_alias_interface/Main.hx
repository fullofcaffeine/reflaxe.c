/**
	An interface parameter copied into a local keeps compiling.

	Only concrete-class locals are immutable aliases today (haxe_c-s0bp). An
	interface parameter copied into a local therefore keeps the conservative
	rule and stays owning, exactly as before alias support, so this program
	compiles and prints 7. `Keeper` retains another `Impl`, which makes the
	implementation collector-managed.
**/
interface Reader {
	function get():Int;
}

final class Impl implements Reader {
	final value:Int;

	public function new(value:Int)
		this.value = value;

	public function get():Int
		return value;
}

final class Keeper {
	final source:Reader;

	public function new(source:Reader)
		this.source = source;

	public function read():Int
		return source.get();
}

final class Main {
	static function inspect(reader:Reader):Int {
		final copy = reader;
		return copy.get() + 1;
	}

	static function main():Void {
		final keeper = new Keeper(new Impl(1));
		Sys.println(inspect(new Impl(5)) + keeper.read());
	}
}
