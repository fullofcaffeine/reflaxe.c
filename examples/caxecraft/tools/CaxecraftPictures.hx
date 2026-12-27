package;

import haxe.crypto.Adler32;
import haxe.crypto.Crc32;
import haxe.io.Bytes;
import haxe.io.BytesOutput;
import sys.FileSystem;
import sys.io.File;

/**
 * Draws Caxecraft's small hand-made pictures and writes them as PNG files.
 *
 * Each picture is a grid of letters in this file. A letter names one color, and a
 * dot leaves the place empty. A contributor can therefore read, review, and change a
 * picture without a paint program. The checked-in PNG is the game asset; this source
 * can always make the same bytes again.
 *
 * The larger atlases are painted pictures and have no source here. A picture belongs
 * here when it is so simple that its letters show it.
 */
class CaxecraftPictures {
	/**
	 * Width and height of one drawn dot in the file.
	 *
	 * The game shows each dot of a picture as two, three, or four pixels. Four file
	 * pixels for each dot keep the edges sharp at these sizes.
	 */
	static inline final DOT = 4;

	/**
	 * A boot that leaves three lines of wind behind it.
	 *
	 * The dark edge goes around every part, because the mark stands directly in front
	 * of the world: snow, grass, and night-blue water must all leave it readable.
	 */
	static final RUNNING_BOOT = [
		"........................", "........................", "..........KKKKKKKKK.....", ".........KCCCCCCCWWK....", ".........KcCCCCCCCCK....",
		".........KKcccccccKK....", "..KKKKK...KBBBBbbdK.....", ".KOOOOOK..KBBBbbbdK.....", ".KoooooK..KBBBbbbdK.....", "..KKKKK...KBBBbGGGK.....",
		"..........KBBBbbbdK.....", ".KKKKKK...KBBBbGGGK.....", "KOOOOOOK..KBBBbbbdKK....", "KooooooK.KBBBBbbbbbbKK..", ".KKKKKK..KBBBBBbbbbbbbK.",
		".........KBBBBBBBbbbbbdK", "..KKKKK..KbBBBBBBBBbbbdK", ".KOOOOOK.KbbbbbbbbbbbddK", ".KoooooK.KKKKKKKKKKKKKKK", "..KKKKK..KSSSSSSSSSSSSsK",
		".........KSSsKKKKSSSSssK", ".........KKKK....KKKKKK.", "........................", "........................"
	];

	/**
	 * A wing on a copper clasp, with four feathers.
	 *
	 * It takes the place of the boot while the player flies, so it has the same size, dark
	 * edge, and colors. Its shape alone tells the two marks apart, without their colors.
	 */
	static final FLYING_WING = [
		"............KKKKKKKKK...", "..........KKWWWWWWWWWK..", "........KKWWWWWWWWWWWWK.", ".......KWWWWWWWWWWWWWWCK", "......KWWWWWWWWWWCCCCCCK",
		"...KKKWWWWWWWCCCCCCCCCK.", "..KOOoKWWWWCCCCCCKKKKK..", ".KOOOooKWCCCCKKKKCCK....", ".KOOOooKCCCKKCCCCCCCK...", ".KOOOooKCKKcccccccCCCK..",
		".KOOOooKKccccccccccccK..", ".KOOOooKccKKKKKKKKcccK..", ".KOOOooKKKCCCCCCK.KKK...", ".KOOOooKccccCCCCCK......", ".KOOOooKccccccCCCCK.....",
		".KoOOooKKKKKccccccK.....", ".KoooooKCCCCKKccccK.....", "..KoooKcccCCCKKKKK......", "...KKKKKcccCCCK.........", "........KKccccK.........",
		"..........KcccK.........", "...........KKK..........", "........................", "........................"
	];

	/** An open way out through a door: back to the list of worlds. */
	static final DOOR = [
		"KKKKKKKK....", "KBBBBBBK....", "KBBBBBBK....", "KBBBBBBK..K.", "KBBBBBBK..KK", "KBBBBGBKKKKK",
		"KBBBBGBKKKKK", "KBBBBBBK..KK", "KBBBBBBK..K.", "KBBBBBBK....", "KBBBBBBK....", "KKKKKKKK...."
	];

	/** An arrow into a box: keep the world. */
	static final SAVE = [
		".....KK.....", ".....KK.....", ".....KK.....", "...KKKKKK...", "....KKKK....", ".....KK.....",
		"KK........KK", "KK........KK", "KKK......KKK", "KKKKKKKKKKKK", "KKKKKKKKKKKK", "............"
	];

	/** A pencil: change the name. */
	static final PENCIL = [
		"........KKK.", ".......KGGOK", "......KGGOOK", ".....KGGOOK.", "....KGGOOK..", "...KGGOOK...",
		"..KGGOOK....", ".KGGOOK.....", ".KWOOK......", ".KWWK.......", ".KKK........", "............"
	];

	/** A triangle: play the world. */
	static final PLAY = [
		"..KK........", "..KKKK......", "..KKKKKK....", "..KKKKKKKK..", "..KKKKKKKKK.", "..KKKKKKKKKK",
		"..KKKKKKKKKK", "..KKKKKKKKK.", "..KKKKKKKK..", "..KKKKKK....", "..KKKK......", "..KK........"
	];

	/** An arrow that turns back: take the last step back. */
	static final UNDO = [
		"............", "...K........", "..KK........", ".KKKKKKKK...", "KKKKKKKKKK..", ".KKKKKKKKKK.",
		"..KK....KKK.", "...K.....KK.", ".........KK.", "...KKKKKKKK.", "...KKKKKKK..", "............"
	];

	/** The same arrow the other way: do the step again. */
	static final REDO = [
		"............", "........K...", "........KK..", "...KKKKKKKK.", "..KKKKKKKKKK", ".KKKKKKKKKK.",
		".KKK....KK..", ".KK.....K...", ".KK.........", ".KKKKKKKK...", "..KKKKKKK...", "............"
	];

	/** A hand that points up: choose things. */
	static final HAND = [
		"....KK......", "...KWWK.....", "...KWWK.....", "...KWWKK....", "...KWWKWKK..", "...KWWKWKWK.",
		".KKKWWWWWWWK", "KWWKWWWWWWWK", ".KWWWWWWWWWK", "..KWWWWWWWK.", "...KWWWWWWK.", "....KKKKKKK."
	];

	/** Three dots: more buttons. */
	static final MORE = [
		"............", "............", "............", "............", "KKK.KKK.KKK.", "KKK.KKK.KKK.",
		"KKK.KKK.KKK.", "............", "............", "............", "............", "............"
	];

	/**
	 * Join small pictures of equal size into one sheet, row by row.
	 *
	 * One sheet needs one file and one load. The game picks a picture by its number,
	 * counted from the left and then from the top.
	 */
	static function sheet(pictures:Array<Array<String>>, columns:Int):Array<String> {
		final result:Array<String> = [];
		var first = 0;
		while (first < pictures.length) {
			for (row in 0...pictures[first].length)
				result.push([for (index in first...first + columns) pictures[index][row]].join(""));
			first += columns;
		}
		return result;
	}

	/** Write every picture, or compare the checked-in files with this source. */
	static function main():Void {
		final arguments = Sys.args();
		final checkOnly = arguments.length == 2 && arguments[1] == "--check";
		if (arguments.length != 1 && !checkOnly) {
			Sys.println("usage: haxe --run CaxecraftPictures <atlas-directory> [--check]");
			Sys.exit(2);
		}
		writeOrCheck(arguments[0] + "/running-boot.png", encode(RUNNING_BOOT), checkOnly);
		Sys.println("running-boot.png: " + RUNNING_BOOT[0].length + "x" + RUNNING_BOOT.length + " dots");
		writeOrCheck(arguments[0] + "/flying-wing.png", encode(FLYING_WING), checkOnly);
		Sys.println("flying-wing.png: " + FLYING_WING[0].length + "x" + FLYING_WING.length + " dots");
		final icons = sheet([DOOR, SAVE, PENCIL, PLAY, UNDO, REDO, HAND, MORE], 4);
		writeOrCheck(arguments[0] + "/editor-icons.png", encode(icons), checkOnly);
		Sys.println("editor-icons.png: " + icons[0].length + "x" + icons.length + " dots");
	}

	/** Return the red, green, blue, and alpha bytes that one letter stands for. */
	static function color(letter:String):Int
		return switch letter {
			case ".": 0x00000000;
			case "K": 0x1a1d22ff;
			case "B": 0xb06a35ff;
			case "b": 0x8c4f27ff;
			case "d": 0x6a3a1eff;
			case "C": 0xe9d9b0ff;
			case "c": 0xc4ae80ff;
			case "W": 0xfff6daff;
			case "G": 0xf0a93cff;
			case "O": 0xff9a4aff;
			case "o": 0xf06a1eff;
			case "S": 0x8d959dff;
			case "s": 0x646c75ff;
			case other: throw "no color for the letter " + other;
		};

	/**
	 * Encode one letter grid with the small PNG form that the asset check demands.
	 *
	 * The pixel rows are stored without packing. A packed form would be smaller, but its
	 * bytes could change with the Haxe version, and then `--check` would prove nothing.
	 */
	static function encode(rows:Array<String>):Bytes {
		final width = rows[0].length * DOT;
		final height = rows.length * DOT;
		final pixels = new BytesOutput();
		pixels.bigEndian = true;
		for (row in rows) {
			if (row.length != rows[0].length)
				throw "a picture row has another length: " + row;
			for (_ in 0...DOT) {
				pixels.writeByte(0); // This row uses no PNG filter.
				for (x in 0...width)
					pixels.writeInt32(color(row.charAt(Std.int(x / DOT))));
			}
		}

		final output = new BytesOutput();
		output.write(Bytes.ofHex("89504e470d0a1a0a"));
		writeChunk(output, "IHDR", Bytes.ofHex(hex(width) + hex(height) + "0806000000"));
		writeChunk(output, "sRGB", Bytes.ofHex("00"));
		writeChunk(output, "eXIf",
			Bytes.ofHex("4d4d002a00000008000187690004000000010000001a000000000003a00100030000000100010000"
				+ "a002000400000001"
				+ hex(width)
				+ "a003000400000001"
				+ hex(height)
				+ "00000000"));
		writeChunk(output, "IDAT", stored(pixels.getBytes()));
		writeChunk(output, "IEND", Bytes.alloc(0));
		return output.getBytes();
	}

	/** Wrap bytes in a zlib stream whose blocks are stored, not packed. */
	static function stored(content:Bytes):Bytes {
		final output = new BytesOutput();
		output.write(Bytes.ofHex("7801"));
		var offset = 0;
		while (offset < content.length) {
			final remaining = content.length - offset;
			final length = remaining < 0xffff ? remaining : 0xffff;
			output.writeByte(length == remaining ? 1 : 0);
			output.writeUInt16(length);
			output.writeUInt16(length ^ 0xffff);
			output.writeBytes(content, offset, length);
			offset += length;
		}
		output.bigEndian = true;
		output.writeInt32(Adler32.make(content));
		return output.getBytes();
	}

	/** Write one PNG chunk with its length and checksum. */
	static function writeChunk(output:BytesOutput, id:String, content:Bytes):Void {
		final body = new BytesOutput();
		body.writeString(id);
		body.write(content);
		final bytes = body.getBytes();
		output.write(Bytes.ofHex(hex(content.length)));
		output.write(bytes);
		output.write(Bytes.ofHex(hex(Crc32.make(bytes))));
	}

	/** Spell one number as the eight hexadecimal digits of a PNG field. */
	static inline function hex(value:Int):String
		return StringTools.hex(value, 8);

	/** Write one picture, or prove that its checked-in bytes match this source. */
	static function writeOrCheck(path:String, expected:Bytes, checkOnly:Bool):Void {
		if (!checkOnly) {
			File.saveBytes(path, expected);
			return;
		}
		if (!FileSystem.exists(path) || File.getBytes(path).compare(expected) != 0) {
			Sys.println('missing or stale picture: $path');
			Sys.exit(1);
		}
	}
}
