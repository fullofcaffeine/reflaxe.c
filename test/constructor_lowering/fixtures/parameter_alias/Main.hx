/**
	Runs the natural checked-local program through an immutable local alias.

	`CheckedLocal.read` copies its nullable parameter into a local and reads it
	several times around an unrelated call. That local only renames the
	parameter, so the parameter stays call-bounded and each caller builds its
	`CheckedCell` in automatic storage (haxe_c-s0bp). `CheckedLocal.hx` and
	`CheckedCell.hx` are the unchanged natural fixtures.

	The program prints one line after both checks pass, then passes `null`,
	which must stop at the first dereference: the expected native result is
	that line followed by SIGABRT.
**/
final class Main {
	static function main():Void {
		// 19 + 23 + 19 + 3 = 64; 2 + 5 + 2 + 3 = 12.
		if (CheckedLocal.read(new CheckedCell(19, 23)) != 64)
			throw "checked local first scalar mismatch";
		if (CheckedLocal.read(new CheckedCell(2, 5)) != 12)
			throw "checked local second scalar mismatch";
		Sys.println("checked local alias ok");
		CheckedLocal.read(null);
	}
}
