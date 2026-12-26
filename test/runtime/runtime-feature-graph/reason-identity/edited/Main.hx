import aaa.First;
import shop.Basket;
import shop.Left;
import shop.Made;
import shop.Owners;
import shop.Right;

/**
	The `base` program after unrelated edits.

	A module that sorts first is new, a comment moved the declarations of
	`Basket`, and `Basket.add` repeats one operation that it already used.
**/
class Main {
	static function main():Void {
		First.greet("new");
		Sys.println(First.label("f"));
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
