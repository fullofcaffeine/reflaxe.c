private typedef Counter = {n:Int, label:String};

/** Holds a finished record. */
private class Holder {
	public final counter:Counter;

	public function new(counter:Counter)
		this.counter = counter;
}

/** Makes records through a method that a subclass overrides. */
private class Maker {
	public function new() {}

	public function make(n:Int):Counter
		return {n: n, label: "base"};
}

private class LoudMaker extends Maker {
	override public function make(n:Int):Counter {
		final counter:Counter = {n: n * 2, label: "loud"};
		counter.label += "!";
		return counter;
	}
}

/**
	Write to records that the program has just made.

	Generated C keeps a record in the variable that owns it. A write is correct only
	when no other owner has the same record. The record must be new: an object
	literal, or the result of a function that only returns new records. The program
	may give the record to another owner after its last write.
	The negative cases in `aggregate_lowering` cover shared records.
**/
class Main {
	/** Every call makes a new record. */
	static function make(n:Int, label:String):Counter
		return {n: n, label: label + "!"};

	/** Both returns are new, one of them through another function. */
	static function pick(first:Bool):Counter {
		if (first)
			return make(4, "first");
		return {n: 7, label: "second"};
	}

	/** Change the caller's record through a direct call. */
	static function change(counter:Counter):Void {
		counter.n += 10;
		counter.label += "?";
	}

	/** Write to a record that another function chose. */
	static function branch(size:Int):Void {
		final counter = pick(size > 1);
		counter.n *= 2;
		change(counter);
		Sys.println('new-record:${counter.n}:${counter.label}');
	}

	/** Return a local that this function has already written. */
	static function build(count:Int):Counter {
		final counter:Counter = {n: 0, label: "built"};
		for (index in 0...count)
			counter.n += index;
		return counter;
	}

	/** Finish each record first, then give it to an array or an object. */
	static function finish():Void {
		final all:Array<Counter> = [];
		for (index in 2...5) {
			final counter = build(index);
			counter.label += '$index';
			all.push(counter);
		}
		final last = build(3);
		last.n *= 10;
		final holder = new Holder(last);
		Sys.println('new-record:${all[0].n}${all[0].label}:${all[2].n}${all[2].label}:${holder.counter.n}');
	}

	/** Write the result of a call that chooses its method while the program runs. */
	static function virtualResult(maker:Maker):Void {
		final counter = maker.make(4);
		counter.n++;
		Sys.println('new-record:${counter.n}:${counter.label}');
	}

	static function main():Void {
		for (index in 0...3) {
			final counter = make(index, 'item$index');
			counter.n++;
			counter.label = '${counter.label}${counter.n}';
			change(counter);
			Sys.println('new-record:${counter.n}:${counter.label}');
			branch(index);
		}
		final first = pick(true);
		final second = pick(false);
		first.n = second.n;
		final same = second;
		same.n = 1;
		Sys.println('new-record:${first.n}:${first.label}:${second.n}:${second.label}');
		finish();
		virtualResult(new Maker());
		virtualResult(new LoudMaker());
	}
}
