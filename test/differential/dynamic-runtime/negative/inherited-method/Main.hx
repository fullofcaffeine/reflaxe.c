private class Base {
	public function new() {}

	public final function score():Int
		return 5;
}

private class Derived extends Base {}

/**
	Rejects an inherited method instead of calling a static function.

	Generated C cannot call a method of a base class through Dynamic yet. The
	static function below has the same name and takes the same class, so the
	compiler once called it and printed 500. Haxe prints 5.
**/
class Main {
	static function score(item:Derived):Int
		return 500;

	static function main():Void {
		final typed = new Derived();
		final item:Dynamic = typed;
		final result:Int = item.score();
		Sys.println(score(typed) + result);
	}
}
