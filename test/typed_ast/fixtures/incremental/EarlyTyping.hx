import haxe.macro.Context;

/**
	Types one fixture module as early as a Haxe 5 project can.

	The warm-server catalog's early-typed cases list
	`--macro EarlyTyping.type("StableWorker")` in front of `-lib reflaxe.c`.
	Haxe 5 refuses typing inside an initialization macro, so this registers an
	after-initialization callback instead. Haxe runs every initialization
	macro, haxe.c's included, before any such callback, so Reflaxe's build hook
	is already installed when the module is typed; the case keeps that ordering
	covered. A `--macro` line may only pass constant arguments, which is why
	this small macro class exists rather than an inline callback. `Main` never
	references it, so it adds nothing to the generated program.
**/
class EarlyTyping {
	/** Ask Haxe to type the named module right after initialization macros. */
	public static function type(name:String):Void {
		Context.onAfterInitMacros(() -> Context.getType(name));
	}
}
