import shop.Basket;
import shop.Left;
import shop.Made;
import shop.Owners;
import shop.Right;

/**
	Uses every kind of declaration that can own a runtime reason.

	The `edited` fixture runs the same program after unrelated edits. The suite
	compares the two runtime plans.
**/
class Main {
	static function main():Void {
		final basket = new Basket();
		basket.add("apple");
		basket.add("pear");
		final numbers = Basket.copyOf([1, 2]);
		final words = Basket.copyOf(["a", "b"]);
		Sys.println(basket.size + numbers.length + words.length);
		Sys.println(Made.joined("x", "y"));
		Sys.println(Basket.twice("t"));
		Sys.println(Owners.ticket("c"));
		Sys.println(Owners.localFunction("l"));
		Sys.println(Owners.callback("k"));
		Sys.println(Owners.enumConstructor("e"));
		Sys.println(Owners.chain());
		Sys.println(Left.write("n") + Right.write("n"));
	}
}
