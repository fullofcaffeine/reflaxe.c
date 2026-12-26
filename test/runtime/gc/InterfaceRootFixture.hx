/**
	Keep objects alive that the program reaches only through an interface value.

	An interface value is an object pointer plus a method table. The collector
	must find that pointer in a local, a parameter, a record field, and a fixed
	array element, and also inside an enum that a heap object, a growable Array, or
	a recursive enum stores. Each check creates an object, allocates enough garbage to make
	the collector run, and then calls the object through its interface. If the
	object was not rooted, AddressSanitizer reports a read of freed memory.

	`StackScore` stays on the C stack. It shares the interface with the managed
	`BoxedScore`, so generated C must register only the managed one: the collector
	rejects a stack address.
**/
interface Scored {
	function score():Int;
}

/** A small managed object. It is also the garbage that fills the heap. */
final class ScoreCell {
	public final value:Int;

	public function new(value:Int)
		this.value = value;
}

/** Managed, because it holds another managed object. */
final class BoxedScore implements Scored {
	final cell:ScoreCell;

	public function new(cell:ScoreCell)
		this.cell = cell;

	public function score():Int
		return cell.value;
}

/** Holds one number and never leaves the function that creates it. */
final class StackScore implements Scored {
	final value:Int;

	public function new(value:Int)
		this.value = value;

	public function score():Int
		return value;
}

/** An interface value stored inside a direct record. */
typedef ScoredEntry = {
	final scored:Scored;
	final bonus:Int;
}

/** An interface value inside an enum payload. */
enum ScoreEvent {
	Quiet;
	Happened(entry:ScoredEntry);
}

/** A heap object that stores such an enum. */
final class EventBox {
	public final event:ScoreEvent;

	public function new(event:ScoreEvent)
		this.event = event;
}

/** A list whose nodes live in the collector's heap. */
enum ScoreChain {
	End;
	Link(entry:ScoredEntry, next:ScoreChain);
}

/** Entry point; prints one line only when every object kept its value. */
class InterfaceRootFixture {
	/** Far more small allocations than one collection needs. Reaching it means that none happened. */
	static inline final GARBAGE_LIMIT = 2000000;

	/** Ask for the collection count only after this many allocations. */
	static inline final GARBAGE_STEP = 1000;

	public static function main():Void {
		final local = boxed(1);
		makeGarbage();
		var total = local.score();

		total += scoreAfterGarbage(boxed(2));
		final onStack = new StackScore(4);
		total += scoreAfterGarbage(onStack);

		final entry = entryOf(8);
		makeGarbage();
		total += entry.scored.score() + entry.bonus;

		final several = [boxed(16), boxed(32)];
		makeGarbage();
		total += several[0].score() + several[1].score();

		// Helpers build these three, so when the check runs only the container
		// still leads to each object. A root of the building function would
		// otherwise hide a missing trace.
		final box = boxedEvent(64);
		final events = eventList(128);
		final chain = chainOf(3);
		makeGarbage();
		total += eventScore(box.event);
		for (event in events)
			total += eventScore(event);
		total += chainScore(chain);

		if (total == 361)
			trace("interface-roots: OK");
	}

	static function cell(value:Int):ScoreCell
		return new ScoreCell(value);

	static function boxed(value:Int):Scored
		return new BoxedScore(cell(value));

	static function entryOf(value:Int):ScoredEntry
		return {scored: boxed(value), bonus: 100};

	static function boxedEvent(value:Int):EventBox
		return new EventBox(Happened({scored: boxed(value), bonus: 0}));

	static function eventList(value:Int):Array<ScoreEvent> {
		final events:Array<ScoreEvent> = [];
		events.push(Quiet);
		events.push(Happened({scored: boxed(value), bonus: 0}));
		return events;
	}

	static function chainOf(length:Int):ScoreChain
		return length == 0 ? End : Link({scored: boxed(length), bonus: 0}, chainOf(length - 1));

	static function eventScore(event:ScoreEvent):Int
		return switch event {
			case Quiet: 0;
			case Happened(entry): entry.scored.score() + entry.bonus;
		};

	static function chainScore(chain:ScoreChain):Int
		return switch chain {
			case End: 0;
			case Link(entry, next): entry.scored.score() + chainScore(next);
		};

	/** The parameter can carry either the managed or the stack-stored class. */
	static function scoreAfterGarbage(scored:Scored):Int {
		makeGarbage();
		return scored.score();
	}

	/**
		Allocate until the collector has run.

		A fixed number of allocations could end just before a collection, and the
		caller's check would then prove nothing.
	**/
	static function makeGarbage():Void {
		CollectorObserver.beginObservation();
		var made = 0;
		var kept = 0;
		while (!CollectorObserver.pressureOccurred() && made < GARBAGE_LIMIT) {
			for (index in 0...GARBAGE_STEP)
				kept += cell(index).value & 1;
			made += GARBAGE_STEP;
		}
		if (kept * 2 != made)
			trace("interface-roots: wrong garbage count");
		if (made == GARBAGE_LIMIT)
			trace("interface-roots: no collection");
	}
}
