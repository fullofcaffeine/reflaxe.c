package right;

/** User types whose short names equal standard or compiler-owned types. */
class Array {}

class Bytes {}
class Date {}
class IntMap {}
class Log {}
class ObjectMap {}
class String {}
class StringMap {}
class Timer {}

/** Its hidden class ends with the right name, but its owner is `right.Atomic`. */
abstract Atomic(Int) {
	public function value():Int
		return this;
}
