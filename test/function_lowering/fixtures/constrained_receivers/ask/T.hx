package ask;

import Main.Sign;

/** Has the printed name of the type parameter of `Main.ask` and does not override `who`. */
class T extends Sign<Int> {
	public function new()
		super(4);
}
