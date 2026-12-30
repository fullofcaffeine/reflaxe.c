package declared.zulu;

typedef Entry = {key:declared.alpha.Maker.Key, amount:Int};

/** Stores the record of the other module by value. */
class Maker {
	public static function amount(entry:Entry):Int
		return entry.amount;
}
