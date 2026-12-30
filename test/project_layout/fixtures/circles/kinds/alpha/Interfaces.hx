package kinds.alpha;

/** The method takes a record of the circle by value. */
interface Counter {
	function count(badge:kinds.zulu.Interfaces.Badge):Int;
}

/** One implementation. */
class Doubler implements Counter {
	final factor:Int;

	public function new(factor:Int)
		this.factor = factor;

	public function count(badge:kinds.zulu.Interfaces.Badge):Int
		return badge.color * factor;
}

typedef Label = {counter:Counter, label:Int};
typedef Wall = {badge:kinds.zulu.Interfaces.Badge, size:Int};

/** `Label` stores an interface value: a pair of pointers that is itself a C struct. */
class Interfaces {
	public static function run(n:Int):Int {
		final counter = new Doubler(2);
		final value:Wall = {badge: {label: {counter: counter, label: 1}, color: 3}, size: n};
		return kinds.zulu.Interfaces.read(value.badge) + value.size;
	}
}
