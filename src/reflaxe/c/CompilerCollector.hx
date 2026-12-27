package reflaxe.c;

/**
	Tunes the memory cleanup of the Haxe process that runs this compiler.

	What: Haxe is an OCaml program, and `reflaxe.c` runs inside it. OCaml puts new
	objects into a small area and cleans that area each time it is full. This
	module makes the area larger and lets the cleanup of older objects wait longer.

	Why: the compiler allocates tens of gigabytes of short-lived objects. With
	OCaml's own area of 2 MB, almost a quarter of a cold build went into cleanup.

	How: `CompilerBootstrap` calls `configure` for C builds before Haxe loads the
	rest of the compiler. The values change speed and memory use, never results.
	They have nothing to do with the garbage collector of generated C programs.
**/
class CompilerCollector {
	#if macro
	/** Size of the area for new objects in 8-byte words: 4 Mi words are 32 MB. */
	public static inline final NEW_OBJECT_WORDS = 4 * 1024 * 1024;

	/** Waste that OCaml may leave among old objects, in percent of the live ones. OCaml starts with 120. */
	public static inline final OLD_OBJECT_WASTE_PERCENT = 200;

	/**
		Raise the two values to the compiler's own, unless the user chose values.

		OCaml reads its settings from `OCAMLRUNPARAM` or `CAMLRUNPARAM` when the
		process starts. If one of them is set, the user is in control and nothing
		changes, even when it names neither of these two values. Values that are
		already as high also stay, so a repeated request does no work.

		A compile server keeps the raised values until it stops, also for builds
		of other targets. In a small test (see `docs/test-performance.md`) their
		output was equal and they needed fewer instructions, but the server held
		more memory. A server with more live data can hold more than in that test.
		Restoring the values would need an own path for every way in which a
		request can fail, and would only make the next build slower.
	**/
	public static function configure():Void {
		if (isSet("OCAMLRUNPARAM") || isSet("CAMLRUNPARAM"))
			return;
		final settings = eval.vm.Gc.get();
		if (settings.minor_heap_size >= NEW_OBJECT_WORDS && settings.space_overhead >= OLD_OBJECT_WASTE_PERCENT)
			return;
		if (settings.minor_heap_size < NEW_OBJECT_WORDS)
			settings.minor_heap_size = NEW_OBJECT_WORDS;
		if (settings.space_overhead < OLD_OBJECT_WASTE_PERCENT)
			settings.space_overhead = OLD_OBJECT_WASTE_PERCENT;
		eval.vm.Gc.set(settings);
	}

	static function isSet(name:String):Bool {
		final value = Sys.getEnv(name);
		return value != null && value != "";
	}
	#end
}
