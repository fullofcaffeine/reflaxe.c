package kinds.zulu;

typedef Badge = {label:kinds.alpha.Interfaces.Label, color:Int};

/** Stores the record with the interface value by value. */
class Interfaces {
	public static function read(badge:Badge):Int
		return badge.label.counter.count(badge) * 1000 + badge.label.label * 100;
}
