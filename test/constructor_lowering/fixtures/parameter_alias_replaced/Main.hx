/**
	A local alias that is later replaced keeps its parameter owning.

	Replacing `selected` with `null` is safe for the caller's object, but
	today's lowering cannot keep a replaced local tied to caller-owned storage.
	The parameter therefore stays owning, and the direct `new` argument fails
	closed instead of compiling (haxe_c-s0bp; haxe_c-oogu.10 owns replaced
	aliases).
**/
final class ReplacedCell {
	public final left:Int;
	public final right:Int;

	public function new(left:Int, right:Int) {
		this.left = left;
		this.right = right;
	}
}

final class Main {
	static function replaceWithNull(value:ReplacedCell):Int {
		var selected:Null<ReplacedCell> = value;
		final first = selected.left;
		selected = null;
		return first + selected.right;
	}

	static function main():Void {
		replaceWithNull(new ReplacedCell(19, 23));
	}
}
