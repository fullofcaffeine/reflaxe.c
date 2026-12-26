package m;

/** Makes its own objects. The class comes before the expression that needs them. */
class Tree {
	final next:Null<Tree>;

	function new(next:Null<Tree>) {
		this.next = next;
	}

	/** The message without a runtime must name the line of an allocation. */
	public static function grow():Tree {
		return new Tree(new Tree(null));
	}
}
