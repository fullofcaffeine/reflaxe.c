/**
	Reject giving a new value to a local that only borrows its object.

	Inside the `case`, `content` is the payload that the enum still owns. The
	local has no reference of its own, so releasing it would free the payload.
**/

import haxe.io.Bytes;

enum Box {
	Full(content:Bytes);
	Empty;
}

class Main {
	static function size(box:Box):Int {
		return switch box {
			case Full(content):
				content = Bytes.ofString("other");
				content.length;
			case Empty: 0;
		};
	}

	static function main():Void {
		Sys.println(size(Full(Bytes.ofString("ab"))));
	}
}
