/** Only the native header knows what the point contains. */
private typedef Sample = {
	final point:HiddenPoint;
	final key:Int;
}

/** An Array cannot assume that hidden fields are safe to copy. */
class Main {
	static function main():Void {
		final samples:Array<Sample> = [];
		samples.push({point: PointLib.makeHiddenPoint(PointLib.five, PointLib.seven), key: 1});
		Sys.println(samples.length);
	}
}
