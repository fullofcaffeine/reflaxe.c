/**
	Give map, Bytes and iterator locals a new value.

	These objects are reference counted. A replacement must keep the new object
	and release the old one, or the program reads freed memory or leaks. The
	runner compares the output with Eval, builds with sanitizers, and checks that
	every allocation is freed (haxe_c-oogu.24).
**/

import haxe.io.Bytes;

class Main {
	static function flags(k:Int):Map<Int, Bool> {
		final result:Map<Int, Bool> = [];
		result.set(k, true);
		return result;
	}

	static function names(k:String):Map<String, Int> {
		final result:Map<String, Int> = [];
		result.set(k, k.length);
		return result;
	}

	/** Replace in one branch only. The caller gets the object that is current. */
	static function branch(second:Bool):Map<Int, Bool> {
		final a = flags(1);
		final b = flags(2);
		var chosen = a;
		if (second)
			chosen = b;
		chosen.set(9, true);
		return chosen;
	}

	/** An alias of the same object must keep it alive through the replacement. */
	static function alias():Int {
		var map = names("one");
		final same = map;
		map = same;
		map.set("two", 5);
		return same.get("two");
	}

	/** Replace all four kinds with fresh results on every pass. */
	static function loop(count:Int):String {
		var map = names("start");
		var keys = map.keys();
		var bytes = Bytes.ofString("b");
		var out = "";
		for (i in 0...count) {
			map = names("k" + i);
			keys = map.keys();
			bytes = Bytes.ofString("bytes" + i);
			if (i == 1)
				continue;
			out += keys.next() + bytes.toString() + ";";
		}
		return out + bytes.length;
	}

	/** An iterator keeps its own map alive, so the loop still ends normally. */
	static function duringLoop():Int {
		var map = names("a");
		map.set("b", 7);
		var seen = 0;
		for (key in map.keys()) {
			map = names("other");
			seen += key.length;
		}
		for (key => value in map) {
			map = names("last");
			seen += value * 10 + key.length;
		}
		return map.exists("last") ? seen : -1;
	}

	/** Return after the first or the second replacement. */
	static function early(stop:Bool):Bytes {
		var bytes = Bytes.alloc(3);
		bytes = Bytes.ofString("early");
		if (stop)
			return bytes;
		bytes = Bytes.ofString("late!!");
		return bytes;
	}

	/** Take the new value from another branch. */
	static function picked(yes:Bool):String {
		var bytes = Bytes.alloc(1);
		bytes = yes ? Bytes.ofString("yes") : Bytes.ofString("no!");
		return bytes.toString();
	}

	/** Haxe moves both assignments into their own statements. */
	static function chained():Int {
		var first = Bytes.alloc(2);
		var second = Bytes.alloc(1);
		second = first = Bytes.alloc(5);
		second.set(0, 7);
		return first.get(0) + second.length;
	}

	static function main():Void {
		Sys.println('replaced: ${branch(true).exists(2)} ${branch(false).exists(1)}');
		Sys.println(alias());
		Sys.println(loop(3));
		Sys.println(duringLoop());
		Sys.println(early(true).toString() + early(false).toString());
		Sys.println(picked(true) + picked(false));
		Sys.println(chained());
	}
}
