package left;

class One {
	public static function use():Array<String>
		return [
			Std.string((null : Hidden)),
			Std.string((null : HiddenEnum)),
			Std.string((null : HiddenRecord)),
			Std.string((null : HiddenView))
		];
}

private class Hidden {}

private enum HiddenEnum {
	Only;
}

private typedef HiddenRecord = {value:Int};

private abstract HiddenView(Int) {
	public function twice():Int
		return this * 2;
}

/** A secondary type with the same name as the main type of `right.Second`. */
class Second {}
