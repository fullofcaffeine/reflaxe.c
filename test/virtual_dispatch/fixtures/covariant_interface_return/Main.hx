interface ReturnView {
	function base():Int;
}

interface ReturnDetail extends ReturnView {
	function detail():Int;
}

class ReturnValue implements ReturnDetail {
	public function new() {}

	public function base():Int
		return 1;

	public function detail():Int
		return 2;
}

class ReturnBase {
	public function new() {}

	public function view():ReturnView
		return new ReturnValue();
}

class ReturnLeaf extends ReturnBase {
	public function new() {
		super();
	}

	/** A child-interface value has another C layout, so the base slot cannot return it. */
	public override function view():ReturnDetail
		return new ReturnValue();
}

class Main {
	static function main():Void {
		final plain = new ReturnBase();
		final leaf:ReturnBase = new ReturnLeaf();
		while (plain.view().base() + leaf.view().base() != 2) {}
	}
}
