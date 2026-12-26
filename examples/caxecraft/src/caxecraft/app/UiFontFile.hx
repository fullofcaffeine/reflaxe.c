package caxecraft.app;

import caxecraft.app.RuntimeAssetReceipt.readRuntimeAssetReceipt;
import caxecraft.content.ContentPackageModel.ContentPackageOpenResult;
import caxecraft.content.ContentPackageModel.ContentPackageReadResult;
import caxecraft.content.ContentPackageStore;
import caxecraft.content.RuntimeContentDigest.runtimeSha256Hex;
import haxe.io.Bytes;

/**
 * Decides which characters the game font has and whether its file is safe to use.
 *
 * Raylib trusts a font file: damaged tables can make it read outside its memory.
 * So the game reads the staged file once and compares these bytes with the
 * digest of the reviewed file. It then passes on the checked bytes and not the
 * file name: a second read could find another file.
 *
 * This module has no Raylib code. Eval and native C can both test its rules;
 * `UiText` owns the loaded font.
 */
/** The font bytes to load, or the reason why the game must use its built-in font. */
enum UiFontFile {
	/** Exactly the reviewed bytes, and at least one. Nobody may change them after this check. */
	UiFontReady(content:Bytes);

	/** No usable font file. The reason is technical text for the log. */
	UiFontUnavailable(reason:String);
}

/**
 * Largest font file that the game accepts. The reviewed file has 54 kB.
 *
 * `UiText` lends the bytes to Raylib in a fixed C array, and haxe.c allows
 * 64 KiB for one such array.
 */
inline final MAXIMUM_FONT_BYTES:Int = 64 * 1024;

/** Find the one font in the staged asset receipt and check its exact bytes. */
function verifiedUiFont(receiptPath:String):UiFontFile {
	final records = readRuntimeAssetReceipt(receiptPath);
	if (records == null)
		return UiFontUnavailable("the asset receipt is missing or damaged");
	for (record in records)
		if (record.kind == "font") {
			final path = "assets/" + record.path;
			final store = switch ContentPackageStore.open(".", "ui-font", MAXIMUM_FONT_BYTES) {
				case PackageStoreOpened(value): value;
				case PackageStoreRejected(_): return UiFontUnavailable("cannot open the game folder");
			};
			return switch store.read(path) {
				case PackageBytesRejected(_): UiFontUnavailable("cannot read " + path);
				case PackageBytesRead(content) if (content.bytes.length == 0): UiFontUnavailable("no bytes in " + path);
				case PackageBytesRead(content):
					runtimeSha256Hex(content.bytes) == record.sha256 ? UiFontReady(content.bytes) : UiFontUnavailable("wrong bytes in " + path);
			};
		}
	return UiFontUnavailable("the asset receipt names no font");
}

/**
 * List every character (as a Unicode number) that `UiText` loads.
 *
 * The list holds whole ranges for western European languages, not the letters
 * of the present texts. A creator can therefore type a new word without a new
 * build. `check_assets.py` reads this list. It fails when a shipped text uses
 * another character, or when the font file has no picture for a listed one.
 * ASCII comes first because Raylib searches the loaded characters from the
 * start. The last character must not be in Raylib's built-in font: `UiText`
 * looks for it to prove that Raylib loaded this list.
 */
function uiFontCharacters():Array<Int> {
	final characters:Array<Int> = [];
	addRange(characters, 0x20, 0x7E); // ASCII
	addRange(characters, 0xA1, 0xAC); // ¡ and signs; 0xA0 and 0xAD have no picture
	addRange(characters, 0xAE, 0xFF); // ¿ · × and accented letters
	addRange(characters, 0x2013, 0x2014); // dashes
	addRange(characters, 0x2018, 0x201A); // single quotation marks
	addRange(characters, 0x201C, 0x201E); // double quotation marks
	addRange(characters, 0x2020, 0x2022); // daggers and bullet
	addRange(characters, 0x2026, 0x2026); // ellipsis
	return characters;
}

/** Add one inclusive range of characters. */
private function addRange(characters:Array<Int>, first:Int, last:Int):Void
	for (character in first...last + 1)
		characters.push(character);
