/**
	An interface call that runs a method inherited from another parent.

	`InheritedChild` gets `go` from `InheritedBase` and the interface from
	`InheritedThrower`, so a call on an `InheritedThrower` runs
	`InheritedBase.go`, which throws.
**/
interface InheritedThrower {
	function go(c:Bool):Int;
}

class InheritedBase {
	public function new() {}

	public function go(c:Bool):Int {
		if (c)
			throw 9;
		return 1;
	}
}

class InheritedChild extends InheritedBase implements InheritedThrower {}

class InheritedInterfaceMethod {
	static function inner(thrower:InheritedThrower, c:Bool):Int {
		try {
			return thrower.go(c);
		} catch (e:Int) {
			return 100;
		}
	}

	static function main():Void {
		Sys.println(inner(new InheritedChild(), true));
	}
}
