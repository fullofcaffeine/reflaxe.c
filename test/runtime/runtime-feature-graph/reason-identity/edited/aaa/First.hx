package aaa;

/** Has the same fields as `shop.Owners.Ticket`, and the compiler sees it first. */
typedef Label = {
	final code:String;
	final text:String;
}

/** Sorts before every module of the `base` program and has reasons of its own. */
class First {
	public static function greet(name:String):Void {
		final parts = [name, "hello"];
		Sys.println(parts[1] + " " + parts[0]);
	}

	public static function label(code:String):String {
		return labelText({code: code + "1", text: code + "2"});
	}

	static function labelText(label:Label):String {
		return label.text + label.code;
	}
}
