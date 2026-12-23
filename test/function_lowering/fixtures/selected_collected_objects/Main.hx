/**
	Choose one collected object with a conditional or `switch` expression.

	The collector manages a class that refers to other objects. An expression such
	as `ready ? new Holder(1) : current` gives such an object to its reader without
	a local in the source (haxe_c-oogu.82). The compiler keeps the chosen reference
	in a local of its own. `litter` starts many collections in an arm and after the
	choice, so an object that loses its root is replaced and the output changes.
**/
typedef DynamicValue = Dynamic;

class Node {
	public var next:Null<Node> = null;
	public final id:Int;

	public function new(id:Int)
		this.id = id;
}

interface Weighed {
	function weight():Int;
}

class Holder implements Weighed {
	public final size:Int;

	final node:Null<Node>;

	public function new(size:Int) {
		this.size = size;
		node = new Node(size);
	}

	public function weight():Int {
		final current = node;
		return current == null ? -1000 : size + current.id;
	}
}

class DoubleHolder extends Holder {
	override public function weight():Int
		return super.weight() * 2;
}

enum Request {
	Fresh;
	Use(holder:Holder);
	Named(name:String);
}

class Main {
	static inline final COUNT = 12;

	static function litter():Int {
		var total = 0;
		for (_ in 0...3000) {
			final first = new Node(-1);
			first.next = new Node(-2);
			total += first.id;
		}
		return total;
	}

	/** The second argument runs after the choice, so the choice must stay alive. */
	static function weigh(holder:Null<Holder>, extra:Int):Int {
		litter();
		return holder == null ? extra : holder.weight() + extra;
	}

	static function weighAny(value:Weighed, extra:Int):Int {
		litter();
		return value.weight() + extra;
	}

	static function describe(value:DynamicValue, extra:Int):Int {
		litter();
		return value == null ? -1 : extra;
	}

	static function total(holders:Array<Holder>, extra:Int):Int {
		litter();
		var sum = extra;
		for (holder in holders)
			sum += holder.weight();
		return sum;
	}

	static function chosen(kept:Holder, index:Int):Int
		return weigh(index % 3 == 0 ? kept : index % 3 == 1 ? null : new DoubleHolder(index), litter());

	static function switched(request:Request, name:String, index:Int):Int {
		final byNumber = weigh(switch index % 3 {
			case 0: new Holder(index);
			case 1:
				litter();
				new DoubleHolder(index);
			case _: new Holder(-index);
		}, litter());
		final byName = weigh(switch name {
			case "first": new Holder(1);
			case "second": new DoubleHolder(2);
			case _: null;
		}, litter());
		final byTag = weigh(switch request {
			case Fresh: new Holder(index);
			case Use(holder): holder;
			case Named(text): new DoubleHolder(text.length);
		}, litter());
		return byNumber + byName * 3 + byTag * 5;
	}

	static function viaInterface(index:Int):Int {
		final selected:Weighed = switch index % 2 {
			case 0: new Holder(index);
			case _: new DoubleHolder(index);
		};
		return weighAny(selected, 1) + weighAny(index > 5 ? (new Holder(index) : Weighed) : new DoubleHolder(index), litter());
	}

	static function viaDynamic(index:Int):Int {
		final selected:DynamicValue = switch index % 3 {
			case 0: null;
			case 1: new Holder(index);
			case _: "text" + index;
		};
		// The arms have exact types here, and each one is boxed in its own arm.
		final number:DynamicValue = index % 2 == 0 ? 1 : 2;
		final object:DynamicValue = index % 2 == 0 ? new Holder(index) : null;
		final either:DynamicValue = index % 3 == 0 ? new Holder(index) : new DoubleHolder(index);
		litter();
		final exact:Int = number;
		final base:Holder = either;
		final typed = describe(object, exact) + base.weight() + describe(index % 2 == 0 ? "even" : null, 3);
		return typed + describe(selected, 7) + describe(index > 5 ? (new Holder(index) : DynamicValue) : null, index);
	}

	/** Each round reads the object of the round before, so all of them must survive. */
	static function chained(index:Int):Int {
		var current = index > 5 ? new Holder(index) : new DoubleHolder(3);
		for (step in 0...4)
			current = step % 2 == 0 ? new Holder(current.weight() + step) : current;
		return weigh(current, 0);
	}

	static function main():Void {
		final kept = new Holder(50);
		final requests = [Fresh, Use(new Holder(3)), Named("hello")];
		final names = ["first", "second", "third"];
		for (index in 0...COUNT) {
			Sys.println("chosen:" + chosen(kept, index));
			Sys.println("switched:" + switched(requests[index % 3], names[index % 3], index));
			Sys.println("array:" + total(index > 5 ? [new Holder(index), new DoubleHolder(1)] : [kept], litter()));
			Sys.println("interface:" + viaInterface(index));
			Sys.println("dynamic:" + viaDynamic(index));
			Sys.println("chained:" + chained(index));
		}
	}
}
