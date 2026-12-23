/** The collector owns each of these objects, and therefore each inner array. */
class Item {
	public final value:Int;

	public function new(value:Int)
		this.value = value;
}

/**
	Store arrays of collected objects inside another array.

	The callbacks that copy, assign and destroy an inner array only move a pointer.
	They must compile without unused variables or parameters.
**/
class Main {
	static function main():Void {
		final rows:Array<Array<Item>> = [[new Item(1)], [new Item(2), new Item(3)]];
		rows.push([new Item(4)]);
		final copy = rows.copy();
		rows[0] = [];
		var sum = 0;
		for (row in copy)
			for (item in row)
				sum += item.value;
		Sys.println("rows " + sum + " " + rows[0].length);
	}
}
