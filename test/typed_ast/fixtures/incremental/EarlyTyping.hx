import haxe.macro.Context;

/**
	Types one fixture module as early as a Haxe 5 project can.

	The warm-server catalog's early-typed cases list
	`--macro EarlyTyping.type("StableWorker")` in front of `-lib reflaxe.c`.
	Haxe 5 refuses typing inside an initialization macro, so this registers an
	after-initialization callback instead; because it is registered before
	haxe.c starts, it runs before haxe.c's own callbacks. A `--macro` line may
	only pass constant arguments, which is why this small macro class exists
	rather than an inline callback. `Main` never references it, so it adds
	nothing to the generated program.
**/
class EarlyTyping {
	/** Ask Haxe to type the named module right after initialization macros. */
	public static function type(name:String):Void {
		Context.onAfterInitMacros(() -> Context.getType(name));
	}
}
