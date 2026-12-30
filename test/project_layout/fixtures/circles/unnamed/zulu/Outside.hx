package unnamed.zulu;

typedef Shell = {core:unnamed.alpha.Outside.Core, layer:Int};

/** Owns the named record that the unnamed record stores. */
class Outside {
	public static function shell(n:Int):Shell
		return {core: unnamed.alpha.Outside.core(n), layer: n};
}
