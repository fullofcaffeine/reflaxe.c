/**
	Negative fixture: an Array field replacement inside a larger expression.

	This is the field form of `nested_local_replacement`, in an ordinary build.
	Haxe's static analyzer moves a nested local assignment into its own
	statement, but it leaves a nested field assignment in place. The receiver
	of `push` reads `owner.values` first, and the nested assignment would
	release that container before the push uses it. haxe.c therefore rejects
	the nested field replacement in every build.
**/
final class Main {
	static function main():Void {
		final owner = new Owner();
		Sys.println(push(owner));
	}

	static function push(owner:Owner):Int {
		owner.values.push((owner.values = [2, 3]).length);
		return owner.values.length;
	}
}

/** A class with one mutable Array field. */
final class Owner {
	public var values:Array<Int>;

	public function new() {
		values = [1];
	}
}
