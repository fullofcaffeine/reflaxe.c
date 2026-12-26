/** Throws leave functions without a `try`, which must still release what they own. */
private typedef ExceptionPayload = Dynamic;

/** A collected object, so its functions keep a collector root frame. */
class Node {
	public var next:Null<Node> = null;
	public final id:Int;

	public function new(id:Int)
		this.id = id;
}

/** Owns two fields when its constructor throws. */
class Parcel {
	final marks:Array<Int>;
	final label:String;

	public function new(step:Int) {
		marks = [step];
		label = "parcel" + step;
		Main.stopAt(step);
		marks.push(step);
	}

	public function size():Int
		return marks.length + label.length;
}

/** Throws by itself, after it stored one field. */
class Crate {
	final marks:Array<Int>;
	final inner:Parcel;

	public function new(step:Int) {
		marks = [step, step];
		inner = new Parcel(0);
		final payload:ExceptionPayload = step;
		if (step % 3 == 2)
			throw payload;
	}

	public function size():Int
		return marks.length + inner.size();
}

/** Handles a typed throw itself, and then lets a runtime throw leave. */
class Tag {
	final text:String;
	var handled:Int = 0;

	public function new(step:Int) {
		text = "tag" + step;
		try {
			if (step == 1)
				throw step;
			handled = 0;
		} catch (error:Int) {
			handled = error;
		}
		Main.stopAt(step);
	}

	public function size():Int
		return text.length + handled;
}

class Main {
	public static function stopAt(step:Int):Void {
		final payload:ExceptionPayload = step;
		if (step % 3 == 2)
			throw payload;
	}

	/** The function that throws also owns text. */
	static function direct(step:Int):String {
		final text = "direct" + step;
		final payload:ExceptionPayload = text;
		if (step % 3 == 2)
			throw payload;
		return text;
	}

	/** Returns one owned value, and leaves a loop early. */
	static function early(step:Int):String {
		final first = "early" + step;
		for (index in 0...4) {
			final second = first + index;
			if (index == step)
				return second;
			stopAt(step + index);
		}
		return first;
	}

	static function linked(step:Int):Int {
		final nodes:Array<Node> = [];
		for (index in 0...5) {
			final node = new Node(index);
			if (index > 0)
				node.next = nodes[index - 1];
			nodes.push(node);
		}
		stopAt(step);
		var total = 0;
		var node:Null<Node> = nodes[4];
		while (node != null) {
			total += node.id;
			node = node.next;
		}
		return total;
	}

	static function parcel(step:Int):Int {
		final before = "before" + step;
		final made = new Parcel(step);
		stopAt(step + 1);
		return made.size() + before.length;
	}

	/** Each call owns text while the next one throws. */
	static function deep(step:Int, left:Int):String {
		final text = "d" + left;
		if (left == 0) {
			stopAt(step);
			return text;
		}
		return text + deep(step, left - 1);
	}

	/** One throw is handled here, and one passes on. */
	static function partly(step:Int):Int {
		final outer = "outer" + step;
		var result = 0;
		try {
			final inner = "inner" + step;
			stopAt(step);
			result = inner.length;
		} catch (error:ExceptionPayload) {
			if (step == 5)
				throw error;
			result = 100;
		}
		stopAt(step + 1);
		return result + outer.length;
	}

	/** A typed throw that this function catches must release what the runtime also knows. */
	static function typed(step:Int):Int {
		var result = 0;
		for (index in 0...3)
			try {
				final text = "typed" + index;
				if (index == 0)
					continue;
				if (index == step)
					throw step;
				result += text.length;
			} catch (error:Int) {
				result += error * 100;
			}
		stopAt(step);
		return result;
	}

	static function crate(step:Int):Int {
		final before = "before" + step;
		return new Crate(step).size() + new Tag(step + 1).size() + before.length;
	}

	static function step(kind:Int, step:Int):String
		return switch kind {
			case 0: direct(step);
			case 1: early(step);
			case 2: "" + linked(step);
			case 3: "" + parcel(step);
			case 4: deep(step, 4);
			case 5: "" + partly(step);
			case 6: "" + typed(step);
			case _: "" + crate(step);
		};

	static function main():Void {
		for (kind in 0...8) {
			var caught = 0;
			for (index in 0...6)
				try {
					Sys.println(step(kind, index));
				} catch (error:ExceptionPayload) {
					caught++;
				}
			Sys.println("caught " + caught);
		}
		// Collect often after the throws, while skipped root frames would be stale.
		var total = 0;
		for (index in 0...200) {
			try {
				total += linked(index);
			} catch (error:ExceptionPayload) {
				total++;
			}
			total += linked(0);
		}
		Sys.println("total " + total);
	}
}
