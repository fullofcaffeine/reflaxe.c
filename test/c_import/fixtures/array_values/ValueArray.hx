/** A point from a native header travels with its Haxe ordering key. */
private typedef Sample = {
	final point:FloatPoint;
	final key:Int;
}

/**
	Prove that sorting moves each point with its key, and that the stored value
	is independent of later writes to the original C struct.
**/
class ValueArray {
	static function order(a:Sample, b:Sample):Int
		return a.key - b.key;

	static function main():Void {
		final samples:Array<Sample> = [];
		var point:FloatPoint = c.StructInit.make({x: c.Float32.fromFloat(7.0), y: c.Float32.fromFloat(2.0)});
		samples.push({point: point, key: 1});
		point.x = c.Float32.fromFloat(3.0);
		samples.push({point: point, key: 0});
		samples.sort(order);
		Sys.println(samples[0].point.x.toFloat());
		Sys.println(samples[1].point.x.toFloat());
		samples.resize(0);
		Sys.println(samples.length);
	}
}
