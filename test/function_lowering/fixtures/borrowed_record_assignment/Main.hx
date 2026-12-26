/**
	Reject a record variable that would keep a reference to a dead object.

	The compiler puts each `Plain` object on the stack of `make`. A record only
	borrows that object through its interface field. The Array in the record makes
	the variable an owner, but this owner cannot keep the stack object alive after
	`make` returns. The program would then read old stack memory, and the address
	sanitizer does not report it. Each branch assigns the variable here, so the
	value takes another path than `first ? a : b` does (haxe_c-oogu.107).
**/
interface Weighed {
	function weight():Int;
}

class Plain implements Weighed {
	final value:Int;

	public function new(value:Int)
		this.value = value;

	public function weight():Int
		return value;
}

typedef Load = {
	final items:Array<Int>;
	final weighed:Weighed;
}

class Main {
	static function make(first:Bool, value:Int):Load {
		final near = new Plain(value);
		final far = new Plain(value + 1);
		final a:Load = {items: [1], weighed: near};
		final b:Load = {items: [2], weighed: far};
		var chosen:Load;
		if (first)
			chosen = a;
		else
			chosen = b;
		return chosen;
	}

	static function main():Void
		Sys.println(make(true, 7).weighed.weight());
}
