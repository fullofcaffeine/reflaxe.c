/** A constant has no C type, so a value cannot have it. */
class Fixed<@:const N> {
	public final length:Int;

	var mark:N;

	public function new(length:Int) {
		this.length = length;
		this.mark = null;
	}
}

class Main {
	static function side(value:I3):Int
		return value.side;

	static function main():Void {
		// The class comes first. The constant must not take its C type.
		Sys.println("side " + side(new I3(7)));
		final fixed = new Fixed<3>(5);
		Sys.println("length " + fixed.length);
	}
}
