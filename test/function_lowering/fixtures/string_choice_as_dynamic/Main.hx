/** One alias for the only untyped boundary that this fixture needs. */
private typedef ChoiceDynamic = Dynamic;

class Label {
	public final text:String;

	public function new(text:String)
		this.text = text;
}

class SizedLabel extends Label {
	public function new(index:Int)
		super((index > 2 ? "large" : "small" : ChoiceDynamic));
}

/**
	Use a String that a conditional chooses where Haxe gives the choice the type Dynamic.

	The parameter of `Sys.println` is Dynamic, so a conditional argument has that
	type. An annotation or an inline function can cause the same. The compiler
	selects a String and creates no Dynamic value. It once kept the prepared type
	descriptors anyway, and generated C without the header that declares them
	(haxe_c-oogu.95). This program must create no real Dynamic value, because one
	adds the header and hides the error.
**/
class Main {
	static inline final COUNT = 6;

	static function show(name:Null<String>):Void
		Sys.println(name == null ? "none" : name);

	static inline function answer(yes:Bool):ChoiceDynamic
		return yes ? "yes" : "no";

	static function twice(text:String):String
		return text + text;

	static function labels(index:Int):String {
		final label = new Label(answer(index > 3));
		final sized = new SizedLabel(index);
		return label.text + sized.text;
	}

	static function main():Void {
		for (index in 0...COUNT) {
			final name = "name" + index;
			show(index % 2 == 0 ? null : name);
			Sys.println(index > 3 ? name + "!" : (index > 1 ? "middle" : name));

			final local:String = (index > 1 ? "late" : "early" : ChoiceDynamic);
			final list:Array<String> = [(index > 2 ? name : "first" : ChoiceDynamic)];
			Sys.println(labels(index) + local + list[0] + twice((index > 4 ? "a" : "b" : ChoiceDynamic)));
		}
	}
}
