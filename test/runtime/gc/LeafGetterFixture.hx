import c.CArray;
import c.ConstSpan;

/** Keep the array length in the type while the receiver owns its four cells. */
private final class FourCells {}

/**
	Hold a scalar and inline storage behind a collector-managed receiver.

	The factory return forces this object to escape automatic storage. Its
	getters, `add`, and `addTwice` never allocate and call nothing that does, so
	they need no frame. The factory needs none either: it returns its only object
	right after the allocation, and its caller then protects that object.
**/
private final class LeafGetterOwner {
	final cells:CArray<Int, FourCells> = CArray.zero(4);
	final number:Int;
	var total:Int = 0;

	/** Initialize distinct scalar and borrowed-storage observations. */
	public function new(number:Int) {
		this.number = number;
		cells[0] = number;
	}

	/** Read one scalar without a call or allocation. */
	public function value():Int {
		return number;
	}

	/** Change the receiver in a branch, without allocating. */
	public function add(amount:Int):Void {
		if (amount > 0)
			total += amount;
	}

	/** Call another method that needs no frame, then read the receiver again. */
	public function addTwice(amount:Int):Int {
		add(amount);
		add(amount);
		return total;
	}

	/** Lend the receiver's fixed storage for the immediate consuming call. */
	public function view():ConstSpan<Int> {
		return cells.constSpan();
	}
}

/** Observe real collector pressure through a narrow native test boundary. */
@:c.include("leaf_getter_observer.h", c.IncludeKind.Local)
private extern class LeafGetterObserver {
	/** Record the collection count before the consuming call allocates. */
	@:c.name("leaf_getter_begin_observation")
	static function beginObservation():Void;

	/** Require at least one pressure-triggered collection since that observation. */
	@:c.name("leaf_getter_pressure_occurred")
	static function pressureOccurred():Bool;
}

/**
	Prove that omitting a getter frame preserves its caller's ownership duty.

	The consumer receives only a borrowed interior pointer. It allocates enough
	objects to trigger collection, then reads the original owner's storage.
	The caller's exact roots must keep that owner alive throughout the call.
**/
class LeafGetterFixture {
	/** Force managed representation through an escaping factory result. */
	static function makeOwner(number:Int):LeafGetterOwner {
		return new LeafGetterOwner(number);
	}

	/** Collect while the returned span remains live, then observe its first cell. */
	static function consumeAfterPressure(view:ConstSpan<Int>):Int {
		LeafGetterObserver.beginObservation();
		for (index in 0...100000) {
			final temporary = makeOwner(index);
			if (temporary.value() != index)
				return -1;
		}
		if (!LeafGetterObserver.pressureOccurred())
			return -2;
		return view[0];
	}

	/**
		Pass an object through a method that has no frame, then collect.

		`addTwice` registers nothing with the collector, so only this function's
		own frame can protect `owner` during the later allocations.
	**/
	static function changeAroundPressure(owner:LeafGetterOwner):Int {
		final before = owner.addTwice(5);
		if (consumeAfterPressure(owner.view()) != owner.value())
			return -1;
		return before + owner.addTwice(5);
	}

	/**
		Keep the first object of a loop while later turns collect.

		Inside the loop body nothing allocates after `made`. The next turn does,
		so `made` still needs a slot in the frame.
	**/
	static function keepFirst(count:Int):LeafGetterOwner {
		var kept:LeafGetterOwner = null;
		var index = 0;
		while (index < count) {
			final made = makeOwner(index + 41);
			if (index == 0)
				kept = made;
			index++;
		}
		return kept;
	}

	/** Keep the real receiver rooted while the immediate consumer allocates. */
	static function main():Void {
		final owner = makeOwner(73);
		LeafGetterObserver.beginObservation();
		final keptOverTurns = keepFirst(100000).value() == 41 && LeafGetterObserver.pressureOccurred();
		if (keptOverTurns && owner.value() == 73 && consumeAfterPressure(owner.view()) == 73 && changeAroundPressure(owner) == 30)
			trace("leaf-getter: OK");
		else
			trace("leaf-getter: FAIL");
	}
}
