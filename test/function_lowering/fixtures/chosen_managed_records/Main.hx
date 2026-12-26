/**
	Choose between two records that own managed fields.

	What: `condition ? first : second`, or a `switch` value, selects a record that holds an Array, a
	String, a nested record or a collected object.

	Why: a record is a small C struct. Copying the struct copies only references,
	so the chosen record needs its own claim on every managed field. Without it,
	the field is released twice; with too many, it leaks.

	How: each function below uses the choice in another place. The runner compares
	the output with Eval, builds with memory checks, and requires that every
	allocation is released.
**/
typedef Bag = {
	final items:Array<Int>;
}

/** Holds the chosen record as a field, as a game result holds its inventory. **/
typedef Outcome = {
	final bag:Bag;
}

/** Holds a second record and a String, so that ownership has two levels. **/
typedef Label = {
	final bag:Bag;
	final name:String;
}

/** An object that the garbage collector manages. **/
class Node {
	public final value:Int;
	public var next:Null<Node> = null;

	public function new(value:Int) {
		this.value = value;
	}
}

/** Mixes a counted Array with a collected object. **/
typedef Mixed = {
	final items:Array<Int>;
	final node:Node;
}

class Main {
	static function bag(count:Int):Bag
		return {items: [for (index in 0...count) index]};

	static function label(count:Int):Label
		return {bag: bag(count), name: "bag" + count};

	/** Both choices are borrowed parameters, and the result is a record field. **/
	static function asField(first:Bool, a:Bag, b:Bag):Outcome
		return {bag: first ? a : b};

	/** One choice is a fresh local and the other is borrowed. **/
	static function freshOrBorrowed(first:Bool, a:Bag):Outcome {
		final next = bag(3);
		return {bag: first ? next : a};
	}

	static function asReturn(first:Bool, a:Label, b:Label):Label
		return first ? a : b;

	/** The chosen record shares its Array with the original, so both see the push. **/
	static function asLocal(first:Bool, a:Bag, b:Bag):String {
		final chosen = first ? a : b;
		chosen.items.push(9);
		return a.items.length + ":" + b.items.length;
	}

	static function size(value:Bag):Int
		return value.items.length;

	static function asArgument(first:Bool, a:Bag, b:Bag):Int
		return size(first ? a : b) * 10 + size(first ? bag(4) : b);

	static function nested(step:Int, a:Bag, b:Bag):Outcome
		return {bag: step == 0 ? a : step == 1 ? bag(5) : b};

	/** A `switch` that gives a value uses the same ownership rule. **/
	static function bySwitch(step:Int, a:Bag, b:Bag):Outcome
		return {
			bag: switch step {
				case 0: a;
				case 1: bag(6);
				default: b;
			}
		};

	static function fromStorage(first:Bool, all:Array<Bag>, outcome:Outcome):Bag
		return first ? all[0] : outcome.bag;

	/** Each round releases the record that the choice replaces. **/
	static function inLoop():Int {
		var current = bag(1);
		var total = 0;
		for (index in 0...20) {
			current = index % 3 == 0 ? bag(index) : current;
			total += current.items.length;
		}
		return total;
	}

	static function mixed(count:Int):Mixed
		return {items: [for (index in 0...count) index], node: new Node(count)};

	/** Enough objects for collections to run while a chosen record is in use. **/
	static function withCollectedObjects():Int {
		var total = 0;
		for (index in 0...300) {
			final original = mixed(index % 5 + 1);
			final chosen = index % 2 == 0 ? mixed(4) : original;
			final cycle = new Node(index);
			cycle.next = cycle;
			total += chosen.node.value + chosen.items.length + original.node.value;
		}
		return total;
	}

	static function main():Void {
		final outcome:Outcome = {bag: bag(1)};
		for (first in [true, false]) {
			Sys.println("chosen " + asField(first, bag(1), bag(2)).bag.items.length);
			Sys.println(freshOrBorrowed(first, bag(1)).bag.items.length);
			final chosen = asReturn(first, label(1), label(2));
			Sys.println(chosen.name + ":" + chosen.bag.items.length);
			Sys.println(asLocal(first, bag(1), bag(2)));
			Sys.println(asArgument(first, bag(1), bag(2)));
			Sys.println(fromStorage(first, [bag(7)], outcome).items.length);
		}
		for (step in 0...3) {
			Sys.println(nested(step, bag(1), bag(2)).bag.items.length);
			Sys.println(bySwitch(step, bag(1), bag(2)).bag.items.length);
		}
		Sys.println(inLoop());
		Sys.println(withCollectedObjects());
	}
}
