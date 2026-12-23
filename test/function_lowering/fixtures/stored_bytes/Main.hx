import haxe.io.Bytes;

/**
	Store `haxe.io.Bytes` in the field of a stack object.

	A `Bytes` value counts its owners, so the object must give up its share when it
	ends. The compiler added that release but not the reason for the runtime
	feature, and stopped with an internal error (haxe_c-oogu.89). The program
	covers new and shared values, a value chosen by a conditional, a base class, an
	owned child object, and the replacement of an object. The allocation balance
	shows that each value is released once.
**/
class Packet {
	public final data:Bytes;
	public final size:Int;

	public function new(data:Bytes, size:Int) {
		this.data = data;
		this.size = size;
	}
}

class NamedPacket extends Packet {
	public final name:Bytes;

	public function new(index:Int) {
		super(index > 4 ? Main.bytes(index) : Main.bytes(1), index);
		name = Bytes.ofString("name" + index);
	}
}

class Envelope {
	public final packet:Packet;

	public function new(index:Int)
		packet = new Packet(Main.bytes(index), index);
}

class Main {
	static inline final COUNT = 12;

	public static function bytes(index:Int):Bytes {
		final result = Bytes.alloc(index + 1);
		result.set(0, index);
		return result;
	}

	/** Both packets and the local own one value. A later write is visible in both. */
	static function shared(index:Int):Int {
		final data = bytes(index);
		final first = new Packet(data, 1);
		final second = new Packet(data, index > 3 ? 2 : 3);
		data.set(0, 9);
		return first.data.get(0) * 100 + second.data.get(0) * 10 + second.size;
	}

	static function replaced(index:Int):Int {
		var packet = new Packet(bytes(index), index);
		packet = new Packet(bytes(index + 1), 5);
		return packet.data.length + packet.size;
	}

	static function named(index:Int):Int {
		final packet = new NamedPacket(index);
		return packet.data.length * 100 + packet.name.length;
	}

	static function enclosed(index:Int):Int {
		final envelope = new Envelope(index);
		return envelope.packet.data.length + envelope.packet.size;
	}

	static function main():Void {
		for (index in 0...COUNT)
			Sys.println("bytes:" + shared(index) + ":" + replaced(index) + ":" + named(index) + ":" + enclosed(index));
	}
}
