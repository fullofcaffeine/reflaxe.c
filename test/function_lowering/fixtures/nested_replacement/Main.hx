/**
	Reject a replacement inside a larger expression.

	The other part of the expression can still read the old object, so releasing
	it there is not safe. Haxe normally moves such an assignment into its own
	statement; `@:analyzer(ignore)` turns that step off.
**/

import haxe.io.Bytes;

class Main {
	@:analyzer(ignore)
	static function main():Void {
		var bytes = Bytes.alloc(2);
		final total = bytes.length + (bytes = Bytes.alloc(5)).length;
		Sys.println(total);
	}
}
