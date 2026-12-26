package caxecraft.tools;

import caxecraft.tools.UiCatalogUse.uiCatalogIds;
import caxecraft.tools.UiTextUse.findUiTextUse;
import caxecraft.tools.UiTextUse.readUiMessageKeys;
import sys.FileSystem;
import sys.io.File;

/**
 * Prints UI texts that nothing uses, and stops when a named text is missing.
 *
 * Run it in `examples/caxecraft`. It only reads files. `UiTextUse` owns the rules;
 * this class owns the paths, the output, and the exit status.
 */
final class UiTextUseMain {
	static inline final CATALOG = "locales/ui.json";
	static inline final KEYS = "src/caxecraft/localization/UiTypes.hx";

	/** Return 0, or 1 for a certain mistake, or 2 when a file cannot be used. */
	public static function main():Void {
		final status = check();
		if (status != 0)
			Sys.exit(status);
	}

	/** Compare the real files once. */
	static function check():Int {
		final ids = uiCatalogIds(File.getBytes(CATALOG));
		final keys = readUiMessageKeys(File.getContent(KEYS));
		if (ids == null || keys.length == 0) {
			Sys.stderr().writeString('ui-texts: cannot read ${ids == null ? CATALOG : KEYS}\n');
			return 2;
		}
		final sources:Array<String> = [];
		readTree("src", [".hx"], KEYS, sources);
		final data:Array<String> = [];
		for (folder in ["campaigns", "packs", "scenarios", "pilots"])
			readTree(folder, [".json", ".caxemap", ".piloscript"], CATALOG, data);
		final findings = findUiTextUse(ids, keys, sources, data);
		Sys.println('ui-texts: ${ids.messages.length} messages and ${ids.templates.length} templates; the game builds ${findings.built} template IDs from parts');
		for (id in findings.unused)
			Sys.println('ui-texts: no use found for "$id"; check it, then remove it from $CATALOG');
		for (key in findings.missing)
			Sys.stderr().writeString('ui-texts: UiMessage.${key.name} has no text "${key.id}" in $CATALOG\n');
		return findings.missing.length == 0 ? 0 : 1;
	}

	/** Add the text of every matching file below one folder, except one path. */
	static function readTree(path:String, endings:Array<String>, except:String, into:Array<String>):Void {
		if (FileSystem.isDirectory(path)) {
			final names = FileSystem.readDirectory(path);
			names.sort((left, right) -> left < right ? -1 : left > right ? 1 : 0);
			for (name in names)
				readTree('$path/$name', endings, except, into);
		} else if (path != except)
			for (ending in endings)
				if (StringTools.endsWith(path, ending))
					into.push(File.getContent(path));
	}
}
