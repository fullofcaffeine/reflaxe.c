/** Ordinary typed inputs separate direct-reference escape from harmless reads. */
class BorrowSummarySubject {
	/** The focused macro owns verification; this entry point has no side effects. */
	public static function main():Void {}

	/** Same body, 1 reference parameters: unused arguments still need borrow verdicts. */
	public static function safe1(p0:BorrowBox):Int {
		var total = p0.value;
		for (index in 0...4) {
			total += index;
			if (total > 10)
				total -= 1;
			else
				total += 2;
		}
		return total;
	}

	/** Same body, 8 reference parameters: unused arguments still need borrow verdicts. */
	public static function safe8(p0:BorrowBox, p1:BorrowBox, p2:BorrowBox, p3:BorrowBox, p4:BorrowBox, p5:BorrowBox, p6:BorrowBox, p7:BorrowBox):Int {
		var total = p0.value;
		for (index in 0...4) {
			total += index;
			if (total > 10)
				total -= 1;
			else
				total += 2;
		}
		return total;
	}

	/** Same body, 32 reference parameters: unused arguments still need borrow verdicts. */
	public static function safe32(p0:BorrowBox, p1:BorrowBox, p2:BorrowBox, p3:BorrowBox, p4:BorrowBox, p5:BorrowBox, p6:BorrowBox, p7:BorrowBox,
			p8:BorrowBox, p9:BorrowBox, p10:BorrowBox, p11:BorrowBox, p12:BorrowBox, p13:BorrowBox, p14:BorrowBox, p15:BorrowBox, p16:BorrowBox,
			p17:BorrowBox, p18:BorrowBox, p19:BorrowBox, p20:BorrowBox, p21:BorrowBox, p22:BorrowBox, p23:BorrowBox, p24:BorrowBox, p25:BorrowBox,
			p26:BorrowBox, p27:BorrowBox, p28:BorrowBox, p29:BorrowBox, p30:BorrowBox, p31:BorrowBox):Int {
		var total = p0.value;
		for (index in 0...4) {
			total += index;
			if (total > 10)
				total -= 1;
			else
				total += 2;
		}
		return total;
	}

	/** A condition reads a; only the selected b value escapes. */
	public static function condition(a:BorrowBox, b:BorrowBox):BorrowBox
		return if (a != null) b else b;

	/** Only the last block value escapes; a's earlier value is discarded. */
	public static function blockLast(a:BorrowBox, b:BorrowBox):BorrowBox
		return {
			a;
			b;
		};

	/** Reading a to select an arm does not return a itself. */
	public static function switchValue(a:BorrowBox, b:BorrowBox):BorrowBox
		return switch (a.value) {
			case 0: b;
			default: b;
		};

	/** Both possible result references escape. */
	public static function bothArms(a:BorrowBox, b:BorrowBox, choose:Bool):BorrowBox
		return choose ? a : b;

	/** A local alias copies the exact reference. */
	public static function alias(a:BorrowBox):Int {
		final copy = a;
		return copy.value;
	}

	/** Storing a escapes it; using b as a field receiver does not escape b. */
	public static function store(a:BorrowBox, b:BorrowBox):Void {
		b.next = a;
	}

	/** Explicit constructor arguments are initially retaining, before forwarding refinement. */
	public static function construct(a:BorrowBox):Int
		return new BorrowHolder(a).value();

	/** Throwing the reference escapes it. */
	public static function thrown(a:BorrowBox):Void {
		throw a;
	}

	/** Even an immediately invoked closure captures the reference under the current rule. */
	public static function captured(a:BorrowBox):Int {
		final read = () -> a.value;
		return read();
	}

	/** Deep closure capture must not depend on a direct return-value occurrence. */
	public static function deepCapture(a:BorrowBox):Int {
		final outer = () -> {
			final inner = () -> a.value;
			return inner();
		};
		return outer();
	}

	/** Field mutation and a receiver call retain no copy of a. */
	public static function receiver(a:BorrowBox):Int {
		a.value = a.value + 1;
		return a.read();
	}

	/** Initial borrowing leaves explicit call-argument forwarding to the separate refiner. */
	public static function forward(a:BorrowBox):Int
		return receiver(a);

	/** Cast and metadata wrappers do not hide an escaping value. */
	public static function wrapped(a:BorrowBox):BorrowBox
		return (@:borrowSummaryWrapper (cast a : BorrowBox));

	/** An alias of an alias still names only the caller's object. */
	public static function aliasChain(a:BorrowBox):Int {
		final b = a;
		final c = (b);
		return c.value;
	}

	/** Returning an alias returns the parameter. */
	public static function aliasReturned(a:BorrowBox):BorrowBox {
		final b = a;
		return b;
	}

	/** Storing an alias into another object retains the parameter. */
	public static function aliasStored(a:BorrowBox, b:BorrowBox):Void {
		final copy = a;
		b.next = copy;
	}

	/** Throwing an alias throws the parameter. */
	public static function aliasThrown(a:BorrowBox):Int {
		final copy = a;
		throw copy;
	}

	/** Constructing with an alias hands the parameter to a constructor. */
	public static function aliasConstructed(a:BorrowBox):Int {
		final copy = a;
		return new BorrowHolder(copy).value();
	}

	/** A closure that reads the alias may run after this call returns. */
	public static function aliasCaptured(a:BorrowBox):Int {
		final copy = a;
		final read = () -> copy.value;
		return read();
	}

	/** Replacing the alias slot is not an immutable alias. */
	public static function aliasReplaced(a:BorrowBox, b:BorrowBox):Int {
		var copy = a;
		copy = b;
		return copy.value;
	}

	/** A later null store also replaces the alias slot. */
	public static function aliasCleared(a:BorrowBox):Int {
		var copy:Null<BorrowBox> = a;
		final first = copy.value;
		copy = null;
		return first;
	}

	/** Changing the object's field through the alias keeps the slot unchanged. */
	public static function aliasFieldWrite(a:BorrowBox):Int {
		final copy = a;
		copy.value = copy.value + 1;
		return copy.read();
	}

	/** An alias forwarded to a call is left to the forwarding refiner. */
	public static function aliasForward(a:BorrowBox):Int {
		final copy = a;
		return receiver(copy);
	}

	/** Two parameters keep distinct alias origins. */
	public static function aliasPair(a:BorrowBox, b:BorrowBox):Int {
		final x = a;
		final y = b;
		return x.value + y.value;
	}

	/** A conditional initializer joins two origins and stays conservative. */
	public static function aliasMixed(flag:Bool, a:BorrowBox, b:BorrowBox):Int {
		final x = flag ? a : b;
		return x.value;
	}

	/** A cast initializer is not a plain rename and stays conservative. */
	public static function aliasCast(a:BorrowBox):Int {
		final x = (cast a : BorrowBox);
		return x.value;
	}

	/** An interface-typed alias is not admitted: today's lowering keeps only class aliases borrowed. */
	public static function aliasInterface(a:BorrowReader):Int {
		final copy = a;
		return copy.read();
	}

	/** Copying a class parameter into an interface-typed local is not a plain rename. */
	public static function aliasUpcast(a:BorrowBox):Int {
		final reader:BorrowReader = a;
		return reader.read();
	}

	/** `Null<T>` and `T` name the same class pointer, so this is an alias. */
	public static function aliasNullable(a:BorrowBox):Int {
		final copy:Null<BorrowBox> = a;
		return copy.value;
	}

	/** Reassigning the middle of a chain revokes the shared origin. */
	public static function aliasChainReplaced(a:BorrowBox, b:BorrowBox):Int {
		var middle = a;
		final last = middle;
		middle = b;
		return last.value + middle.value;
	}
}

/** An interface view of a borrow subject, for alias type contracts. */
interface BorrowReader {
	function read():Int;
}

/** A concrete source reference; no target-specific or reflective test access. */
class BorrowBox implements BorrowReader {
	public var value:Int;
	public var next:Null<BorrowBox>;

	public function new(value:Int) {
		this.value = value;
		next = null;
	}

	public function read():Int
		return value;
}

/** A constructor capture keeps its ordinary authored class semantics. */
class BorrowHolder {
	final box:BorrowBox;

	public function new(box:BorrowBox)
		this.box = box;

	public function value():Int
		return box.value;
}
