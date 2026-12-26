package caxecraft.tools;

import caxecraft.content.ContentJson;
import caxecraft.content.ContentJson.ContentJsonField;
import caxecraft.content.ContentJson.ContentJsonNode;
import caxecraft.content.ContentJson.ContentJsonReadResult;
import caxecraft.content.ContentJson.ContentJsonValue;
import caxecraft.localization.RuntimeUiCatalog;
import haxe.io.Bytes;

/**
 * Counts how much of its limits the UI text catalog uses.
 *
 * Two branches can each stay below a limit and pass it together, without a merge
 * conflict. The content commands print these counts, so the author sees the limit
 * before the game refuses the catalog. Counting reads the raw JSON values and not
 * the decoded catalog, because a refused file needs its count most of all.
 */
/** One limit of the catalog and how much of it is used. */
final class UiCatalogUse {
	/** What is counted, for example `messages`. */
	public final name:String;

	/** Current count. */
	public final used:Int;

	/** Largest count that the game accepts. */
	public final limit:Int;

	/** Keep one finished count. */
	public function new(name:String, used:Int, limit:Int) {
		this.name = name;
		this.used = used;
		this.limit = limit;
	}

	/** True from 90 percent on; then the limit needs a decision soon. */
	public inline function isNearLimit():Bool
		return used * 10 >= limit * 9;

	/** One line for a terminal, with the percentage rounded down. */
	public function text():String
		return '$name $used of $limit (${Std.int(used * 100 / limit)} percent)';

	/** The warning for a count near its limit, or null while there is room. */
	public function warning():Null<String>
		return isNearLimit() ? '${text()}; the game refuses more than $limit' : null;
}

/** IDs of both text lists in file order. */
typedef UiCatalogIds = {
	final messages:Array<String>;
	final templates:Array<String>;
}

/** Eight times the limits of the game: enough to count every plausible mistake. */
private inline final COUNTING_FACTOR = 8;

/** Count messages, templates, JSON values, and bytes; null means that the file is not JSON. */
function uiCatalogUse(bytes:Bytes):Null<Array<UiCatalogUse>> {
	final root = readForCounting(bytes);
	if (root == null)
		return null;
	return [
		new UiCatalogUse("messages", listAt(root, "messages").length, RuntimeUiCatalog.MAXIMUM_MESSAGES),
		new UiCatalogUse("templates", listAt(root, "templates").length, RuntimeUiCatalog.MAXIMUM_TEMPLATES),
		new UiCatalogUse("values", countValues(root), ContentJson.MAXIMUM_NODES),
		new UiCatalogUse("bytes", bytes.length, ContentJson.MAXIMUM_BYTES)
	];
}

/** Read the IDs of both lists; null means that the file is not JSON. */
function uiCatalogIds(bytes:Bytes):Null<UiCatalogIds> {
	final root = readForCounting(bytes);
	return root == null ? null : {messages: idsAt(root, "messages"), templates: idsAt(root, "templates")};
}

/** Parse with wide bounds, so that a file above the limits still has a count. */
private function readForCounting(bytes:Bytes):Null<ContentJsonNode>
	return switch ContentJson.readWithin(bytes, ContentJson.MAXIMUM_BYTES * COUNTING_FACTOR, ContentJson.MAXIMUM_NODES * COUNTING_FACTOR,
		ContentJson.MAXIMUM_COLLECTION_ENTRIES * COUNTING_FACTOR) {
		case ContentJsonReady(root): root;
		case ContentJsonRejected(_): null;
	};

/** Count one value and everything inside it, as the parser of the game does. */
private function countValues(node:ContentJsonNode):Int {
	var count = 1;
	switch node.value {
		case JsonArray(values):
			for (value in values)
				count += countValues(value);
		case JsonObject(fields):
			for (field in fields)
				count += countValues(field.value);
		case _:
	}
	return count;
}

/** Return one named list of the root object, or an empty list when it is absent. */
private function listAt(root:ContentJsonNode, name:String):Array<ContentJsonNode> {
	switch root.value {
		case JsonObject(fields):
			for (field in fields)
				if (field.name == name)
					return switch field.value.value {
						case JsonArray(values): values;
						case _: [];
					};
		case _:
	}
	return [];
}

/** Collect the ID of every entry that has one; the game's own reader checks the rest. */
private function idsAt(root:ContentJsonNode, name:String):Array<String> {
	final ids:Array<String> = [];
	for (entry in listAt(root, name))
		switch entry.value {
			case JsonObject(fields):
				for (field in fields)
					switch [field.name, field.value.value] {
						case ["id", JsonString(id)]: ids.push(id);
						case _:
					}
			case _:
		}
	return ids;
}
