/**
	Negative fixture: replacing an Array<Class> local stays rejected.

	The collector traces this Array instead of counting references. Its roots
	belong to compiler values, not to locals, so a replacement made inside a
	loop could leave the stored container without a root. haxe.c rejects the
	assignment with an exact HXC1001 until traced locals have that proof.
**/
final class Main {
	static function main():Void {
		var nodes = [new Node(1)];
		nodes = [new Node(2)];
		nodes[0].value++;
	}
}

/** Small collector-managed class used as the Array element. */
final class Node {
	/** Payload that the fixture mutates so the Array stays observable. */
	public var value:Int;

	/** Store the payload. */
	public function new(value:Int)
		this.value = value;
}
