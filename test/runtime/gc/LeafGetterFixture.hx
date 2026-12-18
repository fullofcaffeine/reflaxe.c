import c.CArray;
import c.ConstSpan;

/** Keep the array length in the type while the receiver owns its four cells. */
private final class FourCells {}

/**
	Hold a scalar and inline storage behind a collector-managed receiver.

	The factory return forces this object to escape automatic storage. Its two
	getters exercise the frame-free operations; construction still needs a frame.
**/
private final class LeafGetterOwner {
	final cells:CArray<Int, FourCells> = CArray.zero(4);
	final number:Int;

	/** Initialize distinct scalar and borrowed-storage observations. */
	public function new(number:Int) {
		this.number = number;
		cells[0] = number;
	}

	/** Read one scalar without a call or allocation. */
	public function value():Int {
		return number;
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

	/** Keep the real receiver rooted while the immediate consumer allocates. */
	static function main():Void {
		final owner = makeOwner(73);
		if (owner.value() == 73 && consumeAfterPressure(owner.view()) == 73)
			trace("leaf-getter: OK");
		else
			trace("leaf-getter: FAIL");
	}
}
