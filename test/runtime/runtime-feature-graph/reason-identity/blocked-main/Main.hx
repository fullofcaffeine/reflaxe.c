/** A stored field needs the runtime, but Haxe has no position to print for it. */
typedef Note = {
	final text:String;
}

/** Fails without a runtime. The message must name the line of the text `"x"`. */
class Main {
	static function main():Void {
		show({text: "x"});
	}

	static function show(note:Note):Void {
		Sys.println(note.text);
	}
}
