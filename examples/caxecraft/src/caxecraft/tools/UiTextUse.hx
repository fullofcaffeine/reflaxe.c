package caxecraft.tools;

import caxecraft.tools.UiCatalogUse.UiCatalogIds;
import haxe.io.Bytes;

/**
 * Finds UI texts that nothing uses and message names that have no text.
 *
 * Every fact comes from the files themselves: the keys from `UiTypes.hx`, the texts
 * from `ui.json`, and the uses from the Haxe sources and the content files. There is
 * no second list to keep up to date.
 *
 * The game also builds template IDs, for example `"companion." + type + "." + text`,
 * and content files can name a message. A search cannot follow such code. So a text
 * is only *reported* as unused. One finding is certain: a name in `UiTypes.hx` without
 * a text, because the game then draws an empty line.
 */
/** One name in `UiTypes.hx` and the catalog ID behind it. */
typedef UiMessageKey = {
	final name:String;
	final id:String;
}

/** Findings of one comparison, each list in file order. */
typedef UiTextFindings = {
	/** Certain mistakes: names whose text does not exist. */
	final missing:Array<UiMessageKey>;

	/** Texts without any visible use. A person must decide. */
	final unused:Array<String>;

	/** Number of templates whose ID the game builds from parts that all exist. */
	final built:Int;
}

/** The fixed parts around the variable middle of a text ID that code builds. */
private typedef BuiltIdPattern = {
	final start:String;
	final end:String;
}

/** Read the keys of `UiMessage` from the source of `UiTypes.hx`. */
function readUiMessageKeys(uiTypes:String):Array<UiMessageKey> {
	final uiTypesSource = withoutComments(uiTypes);
	final keys:Array<UiMessageKey> = [];
	final start = uiTypesSource.indexOf("enum abstract UiMessage(String)");
	if (start < 0)
		return keys;
	final body = uiTypesSource.substring(start, endOfBlock(uiTypesSource, start));
	eachMatch(~/var\s+(\w+)\s*=\s*"([^"]+)"/, body, found -> keys.push({name: found.matched(1), id: found.matched(2)}));
	return keys;
}

/**
 * Compare the catalog with its uses.
 *
 * `sources` holds the Haxe files without `UiTypes.hx`; `data` holds content files
 * without the catalog itself. Order does not change the result. A comment in a
 * source is not a use.
 */
function findUiTextUse(ids:UiCatalogIds, keys:Array<UiMessageKey>, sources:Array<String>, data:Array<String>):UiTextFindings {
	final words = new Map<String, Bool>();
	final literals = new Map<String, Bool>();
	final patterns:Array<BuiltIdPattern> = [];
	for (file in sources) {
		final source = withoutComments(file);
		collectWords(source, words);
		collectLiterals(source, literals, patterns);
	}
	for (text in data) {
		collectWords(text, words);
		// A map names an ID without quotes, and JSON names it with quotes.
		eachMatch(~/[A-Za-z0-9_][A-Za-z0-9_.-]*/, text, found -> literals.set(found.matched(0), true));
	}

	final unused:Array<String> = [];
	for (id in ids.messages) {
		var used = literals.exists(id);
		for (key in keys)
			if (key.id == id && words.exists(key.name))
				used = true;
		if (!used)
			unused.push(id);
	}
	var built = 0;
	for (id in ids.templates)
		if (!literals.exists(id)) {
			if (isBuilt(id, patterns, words))
				built++;
			else
				unused.push(id);
		}
	return {missing: keys.filter(key -> ids.messages.indexOf(key.id) < 0), unused: unused, built: built};
}

/** True when one pattern fits and each part of the variable middle exists somewhere. */
private function isBuilt(id:String, patterns:Array<BuiltIdPattern>, words:Map<String, Bool>):Bool {
	for (pattern in patterns) {
		if (id.length <= pattern.start.length + pattern.end.length
			|| !StringTools.startsWith(id, pattern.start)
			|| !StringTools.endsWith(id, pattern.end))
			continue;
		var complete = true;
		for (part in id.substring(pattern.start.length, id.length - pattern.end.length).split("."))
			if (!words.exists(part))
				complete = false;
		if (complete)
			return true;
	}
	return false;
}

/** Remember every name-like word; `-` belongs to content names. */
private function collectWords(text:String, words:Map<String, Bool>):Void
	eachMatch(~/[A-Za-z0-9_][A-Za-z0-9_-]*/, text, found -> words.set(found.matched(0), true));

/** Remember complete quoted texts, and the fixed parts of IDs that code builds. */
private function collectLiterals(source:String, literals:Map<String, Bool>, patterns:Array<BuiltIdPattern>):Void {
	eachMatch(~/"([a-z][a-z0-9_.-]*)"/, source, found -> {
		final value = found.matched(1);
		literals.set(value, true);
		// `"companion." + name` leaves the end open.
		if (StringTools.endsWith(value, "."))
			patterns.push({start: value, end: ""});
	});
	// `'editor.action.$syntax.label'` and the form with braces.
	eachMatch(~/'([a-z][a-z0-9_-]*\.[a-z0-9_.-]*)\$(\w+|\{[^}']*\})([a-z0-9_.-]*)'/, source, found -> {
		patterns.push({start: found.matched(1), end: found.matched(3)});
	});
}

/** Return the same Haxe source with spaces instead of comments. */
private function withoutComments(source:String):String
	return new CommentRemover(source).run();

/**
 * Replaces the comments of one Haxe source with spaces.
 *
 * It must know quoted texts and patterns, because `"https://x"` starts no comment
 * and `"` in a comment starts no text. It works on bytes: all marks are ASCII, and
 * a byte position is cheap and exact also after an accent.
 */
private final class CommentRemover {
	final bytes:Bytes;
	var at:Int = 0;

	/** Take one complete source file. */
	public function new(source:String)
		bytes = Bytes.ofString(source);

	/** Read the file once and return the result. */
	public function run():String {
		while (at < bytes.length) {
			readCode();
			// Only a stray brace stops the code early; continue behind it.
			at++;
		}
		return bytes.toString();
	}

	/** Read code up to the brace that closes the current `${...}`, or to the end of the file. */
	function readCode():Void {
		var depth = 0;
		while (at < bytes.length) {
			if (sees("//"))
				blankUntil("\n");
			else if (sees("/*"))
				blankUntil("*/");
			else if (sees("~/")) {
				at += 2;
				readQuoted("/".code);
			} else {
				final mark = bytes.get(at);
				if (mark == "}".code && depth == 0)
					return;
				at++;
				if (mark == "{".code)
					depth++;
				else if (mark == "}".code)
					depth--;
				else if (mark == "\"".code || mark == "'".code)
					readQuoted(mark);
			}
		}
	}

	/** Pass over a quoted text or a pattern up to its end mark. */
	function readQuoted(end:Int):Void {
		while (at < bytes.length) {
			if (end == "'".code && sees("$$"))
				at += 2;
			else if (end == "'".code && sees("${")) {
				at += 2;
				readCode();
				at++;
			} else {
				final mark = bytes.get(at);
				at += mark == "\\".code ? 2 : 1;
				if (mark == end)
					return;
			}
		}
	}

	/** Replace a comment with spaces, but keep its line ends. */
	function blankUntil(end:String):Void {
		final keepsEnd = end == "\n";
		// The first two bytes open the comment, so `/*/` does not close it.
		var remaining = 2;
		while (at < bytes.length) {
			final closes = remaining <= 0 && sees(end);
			if (closes && keepsEnd)
				return;
			final count = closes ? end.length : 1;
			for (_ in 0...count) {
				if (bytes.get(at) != "\n".code)
					bytes.set(at, " ".code);
				at++;
			}
			if (closes)
				return;
			remaining--;
		}
	}

	/** True when these ASCII characters start at the current position. */
	function sees(mark:String):Bool {
		if (at + mark.length > bytes.length)
			return false;
		for (index in 0...mark.length)
			if (bytes.get(at + index) != StringTools.fastCodeAt(mark, index))
				return false;
		return true;
	}
}

/** Return the position after the block that opens behind `start`. */
private function endOfBlock(source:String, start:Int):Int {
	final end = source.indexOf("\n}", start);
	return end < 0 ? source.length : end;
}

/**
 * Call `use` for every match from left to right.
 *
 * The loop continues with the text after each match, line by line. It does not use
 * `EReg.matchSub` with a position: the Haxe 5 preview interpreter mixes byte and
 * character positions there, and a line with an accent then never ends.
 */
private function eachMatch(pattern:EReg, text:String, use:EReg->Void):Void
	for (line in text.split("\n")) {
		var rest = line;
		while (pattern.match(rest)) {
			use(pattern);
			rest = pattern.matchedRight();
		}
	}
