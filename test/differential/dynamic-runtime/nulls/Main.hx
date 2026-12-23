/** One alias for the only untyped boundary that this fixture needs. */
private typedef ReferenceDynamic = Dynamic;

/** A managed object, so a null of this type has no wrapper around it. */
private final class Item {
	public var value:Int;
	public var next:Null<Item> = null;
	public var name:Null<String> = "name";
	public var list:Null<Array<Int>> = [1];

	public function new(value:Int)
		this.value = value;

	public function count(name:Null<String>, next:Null<Item>):Int
		return (name == null ? 1 : 0) + (next == null ? 10 : 0);

	/** Only method calls use this Dynamic parameter. */
	public function size(?data:ReferenceDynamic):Int {
		final text:Null<String> = data;
		return text == null ? -1 : text.length;
	}
}

/** An object that no Dynamic value ever holds. Only a null of this type does. */
private final class Leaf {
	public final value:Int;

	public function new(value:Int)
		this.value = value;
}

/** A record with a field that has a null value. */
private typedef Label = {var text:Null<String>;}

/**
	Keep null meaning null after a typed value is stored in `Dynamic`.

	A null String, Array, or object still carries its own type inside a Dynamic
	value. Comparison must look at the value, not only at that type. Each line
	prints the answers for one type; Eval prints the same lines.
**/
class Main {
	static function text(found:Bool):Null<String>
		return found ? "x" : null;

	static function numbers(found:Bool):Null<Array<Int>>
		return found ? [1] : null;

	static function item(found:Bool):Null<Item>
		return found ? new Item(4) : null;

	static function missing(name:Null<String>, list:Null<Array<Int>>):Int
		return (name == null ? 1 : 0) + (list == null ? 10 : 0);

	static function leafValue(leaf:Null<Leaf>):Int
		return leaf == null ? 7 : leaf.value;

	/** Only a stored function uses this parameter. */
	static function total(data:ReferenceDynamic):Int {
		final list:Null<Array<Int>> = data;
		return list == null ? -1 : list.length;
	}

	/** The one call leaves the argument out. */
	static function omitted(?data:ReferenceDynamic):Bool {
		final item:Null<Item> = data;
		return item == null;
	}

	/** Pass a value to a Dynamic parameter in each way that Haxe allows. */
	static function parameters():Void {
		final item = new Item(1);
		final stored = total;
		final pair = [1, 2];
		Sys.println('parameter:${item.size()}:${item.size(null)}:${item.size("four")}:${stored(null)}:${stored(pair)}:${omitted()}');
		final wrapped:Null<ReferenceDynamic> = null;
		final text:Null<String> = wrapped;
		final converted:Null<String> = cast(null : ReferenceDynamic);
		Sys.println('nullable:${text == null}:${wrapped == null}:${converted == null}');
	}

	/** Write the `null` literal to fields and pass it to calls. */
	static function literals():Void {
		final owner = new Item(1);
		final fields:ReferenceDynamic = owner;
		for (index in 0...2) {
			owner.next = new Item(index);
			owner.name = 'name$index';
			owner.list = [index];
			fields.next = null;
			fields.name = null;
			fields.list = null;
			Sys.println('write:${owner.next == null}:${owner.name == null}:${owner.list == null}');
		}
		// The literal has no other owner, so its Dynamic wrapper is the one record.
		final record:ReferenceDynamic = ({text: "text"} : Label);
		final sameRecord:ReferenceDynamic = record;
		sameRecord.text = null;
		final text:Null<String> = record.text;
		final typed = owner.count(null, owner);
		final method:Int = fields.count(null, null);
		final lookup:ReferenceDynamic = missing;
		final call:Int = lookup(null, null);
		final leaf = new Leaf(3);
		final direct = leafValue(leaf);
		final read:ReferenceDynamic = leafValue;
		final noLeaf:Int = read(null);
		Sys.println('argument:${text == null}:$typed:$method:$call:$direct:$noLeaf');
	}

	static function main():Void {
		final noText:ReferenceDynamic = text(false);
		final someText:ReferenceDynamic = text(true);
		final emptyText:ReferenceDynamic = "";
		Sys.println('text:${noText == null}:${null == noText}:${noText != null}:${someText == null}:${noText == emptyText}:${noText == someText}');
		final otherText:ReferenceDynamic = text(false);
		final otherNumbers:ReferenceDynamic = numbers(false);
		final otherItem:ReferenceDynamic = item(false);

		final noNumbers:ReferenceDynamic = numbers(false);
		final someNumbers:ReferenceDynamic = numbers(true);
		Sys.println('array:${noNumbers == null}:${null != noNumbers}:${someNumbers == null}:${noNumbers == someNumbers}');

		final noItem:ReferenceDynamic = item(false);
		final someItem:ReferenceDynamic = item(true);
		Sys.println('object:${noItem == null}:${null != noItem}:${someItem == null}:${noItem == someItem}:${noItem == noText}:${someItem == someText}');

		Sys.println('same:${noText == otherText}:${noNumbers == otherNumbers}:${noItem == otherItem}');

		final backText:Null<String> = noText;
		final backNumbers:Null<Array<Int>> = noNumbers;
		final backItem:Null<Item> = noItem;
		Sys.println('typed:${backText == null}:${backNumbers == null}:${backItem == null}');

		final lookup:ReferenceDynamic = item;
		final missing:ReferenceDynamic = lookup(false);
		final present:ReferenceDynamic = lookup(true);
		Sys.println('call:${missing == null}:${present == null}');

		final owner = new Item(1);
		owner.next = new Item(2);
		final record:ReferenceDynamic = owner;
		final before:Null<Item> = record.next;
		record.next = item(false);
		final after:Null<Item> = record.next;
		Sys.println('field:${before == null}:${after == null}:${owner.next == null}');

		final number:ReferenceDynamic = 0;
		Sys.println('scalar:${number == null}:${null == number}');

		final literal:ReferenceDynamic = null;
		final literalText:Null<String> = literal;
		final literalNumbers:Null<Array<Int>> = literal;
		final literalItem:Null<Item> = literal;
		Sys.println('literal:${literalText == null}:${literalNumbers == null}:${literalItem == null}:${number == literal}');

		final first = new Item(1);
		first.next = new Item(2);
		final chain:ReferenceDynamic = first;
		final second:ReferenceDynamic = chain.next;
		final third:ReferenceDynamic = second.next;
		final secondValue:Int = chain.next.value;
		Sys.println('read:${second != null}:${third == null}:$secondValue');

		literals();
		parameters();
	}
}
