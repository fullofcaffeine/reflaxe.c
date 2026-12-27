package pack;

/** One example of each declaration kind, with the facts that lowering asks for. */
class Shapes<T> {
	public var value:Null<T> = null;

	public function new() {}
}

interface Drawable {}
extern class Native {}
@:c.layout extern class Laid {}

enum Pair<A, B> {
	Both(left:A, right:B);
}

abstract Meters(Float) {}
@:coreType abstract Raw {}
typedef Alias = Shapes<Int>;
