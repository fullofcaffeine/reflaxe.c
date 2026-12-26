package shop;

/** `shop.Left` and `shop.Right` each have a private class with this name. */
private class Note {
	final text:String;

	public function new(text:String) {
		this.text = text + "Left";
	}

	public function read():String {
		return text;
	}
}

/** Uses the private class of this file. */
class Left {
	public static function write(text:String):String {
		return new Note(text).read();
	}
}
