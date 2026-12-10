/**
	A module that the warm-server catalog adds, drops, and adds back.

	While `Main` calls it, haxe.c generates its own C translation unit and
	header. When the call is removed, a warm build must delete those generated
	files, as a fresh build would never write them; when the call returns, the
	next warm build must write them again (haxe_c-wlap.34).
**/
class ExtraWorker {
	/** Returns a fixed number so the generated program keeps this module. */
	public static function value():Int {
		return 5;
	}
}
