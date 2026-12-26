package;

typedef MutableRecord = {
	var value:Int;
}

/**
	Reject one record that a call receives by address and by value.

	In Haxe, both parameters are one object, so the result is 5. In generated C,
	the read-only parameter would be a copy with the value 1.
**/
class Main {
	static function change(target:MutableRecord, other:MutableRecord):Int {
		target.value = 5;
		return other.value;
	}

	static function main():Void {
		final local:MutableRecord = {value: 1};
		while (change(local, local) != 5) {}
	}
}
