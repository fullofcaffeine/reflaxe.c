package caxecraft.qa;

import caxecraft.content.ContentJson;
import caxecraft.localization.RuntimeUiCatalog;
import caxecraft.tools.UiCatalogUse;
import caxecraft.tools.UiCatalogUse.UiCatalogIds;
import caxecraft.tools.UiCatalogUse.uiCatalogIds;
import caxecraft.tools.UiCatalogUse.uiCatalogUse;
import caxecraft.tools.UiTextUse.findUiTextUse;
import caxecraft.tools.UiTextUse.readUiMessageKeys;
import haxe.io.Bytes;
import sys.io.File;

/**
 * Proves the counts and the unused-text report with small written inputs.
 *
 * The real catalog changes with every feature. These inputs stay the same, so a
 * failure here means that a rule changed, not a text.
 */
final class UiTextUseProbe {
	/** Run all cases in the interpreter. */
	public static function main():Void {
		countsNameEachLimit();
		warningStartsAtNinetyPercent();
		usesAreFoundInEveryForm();
		commentsAreNoUse();
		showRealCatalog();
		Sys.println("ui-text-use: counts, the 90 percent warning, refused catalogs, unused, built, commented, data-named, and missing texts passed");
	}

	/** A file above the limit still has an exact count. */
	static function countsNameEachLimit():Void {
		final small = counts(2, 3);
		// Root, five short fields and lists with one locale, then 5 values for each text.
		require(small[0].used == 2 && small[1].used == 3 && small[2].used == 8 + 5 * 5, "the small catalog has wrong counts: " + small[2].used);
		final large = counts(RuntimeUiCatalog.MAXIMUM_MESSAGES + 1, ContentJson.MAXIMUM_COLLECTION_ENTRIES + 7);
		require(large[0].used == RuntimeUiCatalog.MAXIMUM_MESSAGES + 1
			&& large[0].isNearLimit(), "the message count is wrong: " + large[0].text());
		require(large[1].used == ContentJson.MAXIMUM_COLLECTION_ENTRIES + 7 && large[1].isNearLimit(), "a refused list lost its count");
		require(uiCatalogUse(Bytes.ofString("{")) == null, "a broken file got a count");
	}

	/** The warning needs exactly 90 percent, also when 90 percent is not a whole number. */
	static function warningStartsAtNinetyPercent():Void {
		require(!new UiCatalogUse("x", 172, 192).isNearLimit()
			&& new UiCatalogUse("x", 173, 192).isNearLimit(), "192 has the wrong warning point");
		require(new UiCatalogUse("x", 172,
			192).warning() == null && new UiCatalogUse("x", 173, 192).warning() == "x 173 of 192 (90 percent); the game refuses more than 192",
			"the warning lost its count or its limit");
		require(!new UiCatalogUse("x", 89, 100).isNearLimit()
			&& new UiCatalogUse("x", 90, 100).isNearLimit(), "100 has the wrong warning point");
	}

	/** Each way to name a text counts as a use; only a text without any is reported. */
	static function usesAreFoundInEveryForm():Void {
		final keys = readUiMessageKeys('enum abstract Other(String) {\n\tvar Wrong = "wrong";\n}\n\nenum abstract UiMessage(String) {\n'
			+
			'\tvar Shown = "shown";\n\tvar Forgotten = "forgotten";\n\tvar NoText = "no_text";\n}\n\nenum abstract Later(String) {\n\tvar Wrong2 = "wrong2";\n}\n');
		require(keys.length == 3 && keys[0].name == "Shown" && keys[2].id == "no_text", "the keys of UiMessage were not read exactly");
		final source = 'final accents = "áéí"; catalog.text(locale, UiMessage.Shown); draw(NoText);\n'
			+ 'final help = new MessageId("fixed.help");\n'
			+ 'new MessageId(\'card.$$syntax.label\'); final syntax = "open-door"; final title = 1;\n'
			+ 'new MessageId("asset." + id.split(":").join(".") + ".name");\n';
		final ids:UiCatalogIds = {
			messages: ["shown", "forgotten", "named_by_data", "no_key"],
			templates: [
				"fixed.help",
				"card.open-door.label",
				"card.gone-door.label",
				"card.open-door.title",
				"asset.base.stone.name",
				"asset.base.gone.name",
				"told.by-map",
				"nobody"
			]
		};
		final found = findUiTextUse(ids, keys, [source], ['{"id":"base:stone","text":"named_by_data"}', "say told.by-map"]);
		require(found.unused.join(" ") == "forgotten no_key card.gone-door.label card.open-door.title asset.base.gone.name nobody",
			"wrong report: " + found.unused.join(" "));
		require(found.built == 2, "wrong number of built IDs: " + found.built);
		require(found.missing.length == 1 && found.missing[0].name == "NoText", "a name without a text was not certain");
	}

	/** A text that only a comment names has no use; comment marks inside a text start no comment. */
	static function commentsAreNoUse():Void {
		final ids:UiCatalogIds = {
			messages: [],
			templates: [
				"in.line",
				"in.block",
				"after.link",
				"after.single",
				"after.inner",
				"after.pattern",
				"after.escape",
				"a.b"
			]
		};
		// One source for each case, so that one wrong reading cannot repair the next one.
		final sources = [
			'// new MessageId("in.line")\n/** "in.block"\n * "in.block" */\n',
			'final link = "https://x"; draw("after.link");\n',
			"final single = 'https://x'; draw(\"after.single\");\n",
			"final inner = '${path('//x')}'; draw(\"after.inner\");\n",
			'final pattern = ~/\\/*"/; draw("after.pattern");\n',
			'final escape = "\\"//"; draw("after.escape");\n',
			'final half = a / b; /* "x */ draw("a.b");\n'
		];
		final found = findUiTextUse(ids, [], sources, []);
		require(found.unused.join(" ") == "in.line in.block", "comments were read wrongly: " + found.unused.join(" "));
		final keys = readUiMessageKeys('enum abstract UiMessage(String) {\n\t// var Old = "old";\n\tvar New = "new";\n}\n');
		require(keys.length == 1 && keys[0].name == "New", "a key in a comment counted");
	}

	/** Print the counts of the real catalog, so every run of this test shows how full it is. */
	static function showRealCatalog():Void {
		final path = "locales/ui.json";
		final uses = uiCatalogUse(File.getBytes(path));
		if (uses == null)
			throw new haxe.Exception('$path is not JSON');
		Sys.println('ui-text-use: $path: ${[for (use in uses) use.text()].join(", ")}');
		for (use in uses) {
			final warning = use.warning();
			if (warning != null)
				Sys.stderr().writeString('ui-text-use: warning: $path: $warning\n');
		}
	}

	/** Count one written catalog with the given number of texts. */
	static function counts(messages:Int, templates:Int):Array<UiCatalogUse> {
		final bytes = Bytes.ofString('{"schemaVersion":1,"catalogId":"caxecraft.ui","defaultLocale":"en","locales":["en"],"messages":['
			+ entries("m", messages)
			+ '],"templates":['
			+ entries("t", templates)
			+ "]}");
		final ids = uiCatalogIds(bytes);
		require(ids != null && ids.messages.length == messages && ids.templates.length == templates, "the catalog IDs were not read");
		final result = uiCatalogUse(bytes);
		if (result == null)
			throw new haxe.Exception("a complete catalog has no counts");
		return result;
	}

	/** Write entries with two texts each. */
	static function entries(prefix:String, count:Int):String
		return [for (index in 0...count) '{"id":"$prefix$index","text":{"en":"X","es-MX":"Y"}}'].join(",");

	/** Stop with one focused assertion message. */
	static function require(condition:Bool, message:String):Void {
		if (!condition)
			throw new haxe.Exception(message);
	}
}
