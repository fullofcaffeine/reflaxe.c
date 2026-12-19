/**
	Negative fixture: an Array local replacement inside a larger expression.

	`@:analyzer(ignore)` keeps the assignment nested, as Haxe wrote it. The
	receiver of `push` reads `values` first. The assignment would then release
	that container, and the push would write to freed memory. haxe.c admits a
	reference-counted replacement only as a whole statement, so this source
	fails with an exact HXC1001 before any C is written.
**/
final class Main {
	static function main():Void {
		Sys.println(push());
	}

	@:analyzer(ignore)
	static function push():Int {
		var values = [1];
		values.push((values = [2, 3]).length);
		return values.length;
	}
}
