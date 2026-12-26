/** An instance method that throws, called inside a typed catch. */
class InstanceThrower {
	public function new() {}

	public function boom(c:Bool):Int {
		if (c)
			throw 9;
		return 1;
	}
}

class InstanceCall {
	static function inner(thrower:InstanceThrower, c:Bool):Int {
		try {
			return thrower.boom(c);
		} catch (e:Int) {
			return 100;
		}
	}

	static function main():Void {
		Sys.println(inner(new InstanceThrower(), true));
	}
}
