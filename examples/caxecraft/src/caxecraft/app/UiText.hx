package caxecraft.app;

#if c
import caxecraft.app.HudLayout.HudTextBox;
import caxecraft.app.HudLayout.hudTextLineLimit;
import caxecraft.app.UiFontFile.MAXIMUM_FONT_BYTES;
import caxecraft.app.UiFontFile.uiFontCharacters;
import caxecraft.app.UiFontFile.verifiedUiFont;
import haxe.io.Bytes;
import raygui.GuiDefaultProperty;
import raygui.Raygui;
import raylib.Color;
import raylib.Raylib;
import raylib.Vector2;
import raylib.raw.Font;
import raylib.raw.Raylib as RawRaylib;

/**
 * Owns the game font: the one place that draws and measures text.
 *
 * Callers give a text, a place, and a size in pixels. The size is the design
 * size of the font (one "em"): capital letters are about two thirds as high.
 * `y` is the top of the text line, a little above the capital letters.
 *
 * Raylib turns a font file into one picture of all letters at one height. A
 * scaled picture has soft or uneven letters. This owner therefore makes one
 * picture for each size that the game uses, on first use, and draws it pixel
 * for pixel. A later screen scale (for example on a phone) belongs in
 * `rasterHeight`, the one place that turns a design size into pixels.
 *
 * It is a class because the loaded fonts have a lifetime. The application
 * creates it before the window, draws only while the window is open, and calls
 * `unload` once before `Raylib.CloseWindow`. A global would hide that order.
 */
final class UiText {
	/** Line height of Atkinson Hyperlegible: 1240 units for each 1000-unit em. */
	static inline final LINE_HEIGHT_PER_EM = 1.24;

	/**
	 * Part of the em above the text line that callers do not see.
	 *
	 * The font keeps room for accents above its capital letters. Without this
	 * shift, all text would sit lower in its box than the box was made for.
	 */
	static inline final HIDDEN_TOP_PER_EM = 0.15;

	/** Font for the small raygui controls of the editor. */
	static inline final EDITOR_CONTROL_SIZE = 12;

	/** Room for the character list. A write past it stops the program. */
	static inline final CHARACTER_CAPACITY = 256;

	/**
	 * The checked bytes of the font file, or no bytes without a usable file.
	 *
	 * Every size comes from these bytes and never from the file again. A change of
	 * the file during play therefore cannot reach Raylib.
	 */
	final content:Bytes;

	/** True while new sizes come from `content`; false for the built-in font. */
	var usesContent:Bool;

	/** One loaded font picture for each size used until now. */
	final faces:Array<UiTextFace>;

	/** True after `unload`; nothing may be drawn or loaded then. */
	var released:Bool;

	/** Keep the checked bytes. No picture loads before the first use of a size. */
	private function new(content:Bytes) {
		this.content = content;
		usesContent = content.length > 0;
		faces = [];
		released = false;
	}

	/**
	 * Check the staged font file and return its owner.
	 *
	 * This never fails. With a missing or damaged file, the log gets one line
	 * and all text uses Raylib's built-in font at the same places.
	 */
	public static function open(receiptPath:String):UiText {
		return switch verifiedUiFont(receiptPath) {
			case UiFontReady(content): new UiText(content);
			case UiFontUnavailable(reason):
				reportBuiltInFont(reason);
				new UiText(Bytes.alloc(0));
		};
	}

	/** Draw one line of text. */
	public function draw(text:String, x:Int, y:Int, size:Int, color:Color):Void {
		if (released || text.length == 0)
			return;
		final face = faceFor(size);
		Raylib.DrawTextExString(face.font, text, Vector2.fromFloat(x, y - face.hiddenTop), face.height, face.spacing, color);
	}

	/** Draw one line with its middle at `centerX`. */
	public function drawCentered(text:String, centerX:Int, y:Int, size:Int, color:Color):Void
		draw(text, centerX - Std.int(width(text, size) / 2), y, size, color);

	/** Return the width in pixels that `draw` needs for the same text and size. */
	public function width(text:String, size:Int):Int {
		if (released || text.length == 0)
			return 0;
		final face = faceFor(size);
		return Std.int(Raylib.MeasureTextExString(face.font, text, face.height, face.spacing).x.toFloat() + 0.5);
	}

	/**
	 * Split a text between words, so that each line fits a width in pixels.
	 *
	 * One word that is wider than the box keeps its own line; this function does
	 * not cut words. The number of lines tells a caller if the text fits.
	 */
	public function wrap(text:String, size:Int, maximumWidth:Int):Array<String> {
		final lines:Array<String> = [];
		var line = "";
		for (word in text.split(" ")) {
			final candidate = line.length == 0 ? word : line + " " + word;
			if (line.length > 0 && width(candidate, size) > maximumWidth) {
				lines.push(line);
				line = word;
			} else {
				line = candidate;
			}
		}
		if (line.length > 0)
			lines.push(line);
		return lines;
	}

	/** Say if a text fits its box, with all words and without a cut word. */
	public function fits(text:String, box:HudTextBox):Bool {
		final lines = wrap(text, box.size, box.width);
		for (line in lines)
			if (width(line, box.size) > box.width)
				return false;
		return lines.length <= hudTextLineLimit(box);
	}

	/** Draw a text in its box. Lines without room are not drawn. */
	public function drawIn(text:String, box:HudTextBox, color:Color):Void {
		final lines = wrap(text, box.size, box.width);
		final limit = hudTextLineLimit(box);
		final count = lines.length < limit ? lines.length : limit;
		final top = box.centered ? box.y + Std.int((box.height - count * box.lineHeight) / 2) : box.y;
		for (index in 0...count)
			draw(lines[index], box.x, top + index * box.lineHeight, box.size, color);
	}

	/**
	 * Give the editor's native text fields the same font as its drawn buttons.
	 *
	 * raygui keeps only a borrowed handle. Call this after the window opens, and again
	 * after each use of `styleControls`.
	 */
	public function styleEditorControls():Void
		styleControls(EDITOR_CONTROL_SIZE);

	/**
	 * Give raygui another text size, for example for one field that a child types in.
	 *
	 * The size belongs to all of raygui. So the caller goes back with
	 * `styleEditorControls` after the drawing.
	 */
	public function styleControls(size:Int):Void {
		if (released)
			return;
		final face = faceFor(size);
		Raygui.SetFont(face.font);
		Raygui.SetDefaultStyle(GuiDefaultProperty.TextSize, face.height);
		Raygui.SetDefaultStyle(GuiDefaultProperty.TextSpacing, face.spacing);
	}

	/** Release every loaded picture. Call this once, before the window closes. */
	public function unload():Void {
		if (released)
			return;
		released = true;
		// Raylib ignores its own built-in font here, so a fallback face is safe.
		for (face in faces)
			RawRaylib.UnloadFont(face.font);
	}

	/** Return the picture for one size and make it on first use. */
	function faceFor(size:Int):UiTextFace {
		for (face in faces)
			if (face.size == size)
				return face;
		final created = loadFace(size);
		faces.push(created);
		return created;
	}

	/** Make one size from the checked bytes, or use the built-in font. */
	function loadFace(size:Int):UiTextFace {
		if (usesContent) {
			final height = rasterHeight(size);
			final font = loadFont(content, height);
			if (hasEveryCharacter(font))
				return new UiTextFace(size, font, height, 1, Std.int(size * HIDDEN_TOP_PER_EM + 0.5));
			// Raylib ignores this call for its built-in font, the usual answer here.
			RawRaylib.UnloadFont(font);
			// The same bytes would fail again, so do not try them for each new size.
			usesContent = false;
			reportBuiltInFont("Raylib cannot make size " + size + " from the checked font");
		}
		// Raylib's own DrawText uses the same rule: at least 10 pixels high, and
		// one pixel between letters for every ten pixels of height.
		final height = size < 10 ? 10 : size;
		return new UiTextFace(size, RawRaylib.GetFontDefault(), height, Std.int(height / 10), 0);
	}

	/**
	 * Let Raylib turn the font bytes into letter pictures of one height.
	 *
	 * haxe.c cannot lend a Haxe `Bytes` value to C yet (haxe_c-oogu.121). This
	 * function therefore copies the bytes into a C array for the time of the call.
	 * Raylib keeps no pointer to it. The copy happens once for each size.
	 */
	static function loadFont(checked:Bytes, height:Int):Font {
		var data:c.CArray<c.UInt8, UiTextFontBytes> = c.CArray.zero(MAXIMUM_FONT_BYTES);
		for (index in 0...checked.length)
			data[index] = c.IntConvert.modulo(checked.get(index));
		final characters = uiFontCharacters();
		var codes:c.CArray<c.Int32, UiTextCharacterCodes> = c.CArray.zero(CHARACTER_CAPACITY);
		for (index in 0...characters.length)
			codes[index] = c.IntConvert.exact(characters[index]);
		return RawRaylib.LoadFontFromMemory(".ttf", c.Ref.to(data[0]), c.IntConvert.exact(checked.length), c.IntConvert.exact(height), c.Ref.to(codes[0]),
			c.IntConvert.exact(characters.length));
	}

	/**
	 * Say if Raylib loaded our whole list of characters.
	 *
	 * For bytes that it cannot read, Raylib returns its built-in font and calls it
	 * valid. That font does not have the last character of our list. Raylib then
	 * answers with the place of "?", which is never the last place in our list.
	 */
	static function hasEveryCharacter(font:Font):Bool {
		final characters = uiFontCharacters();
		final last = characters.length - 1;
		final found:Int = c.IntConvert.exact(RawRaylib.GetGlyphIndex(font, c.IntConvert.exact(characters[last])));
		return RawRaylib.IsFontValid(font) && found == last;
	}

	/** Write the one log line that explains why letters look different. */
	static function reportBuiltInFont(reason:String):Void
		Sys.println("caxecraft: built-in font in use: " + reason);

	/** Turn a design size into the pixel height of a line, accents included. */
	static inline function rasterHeight(size:Int):Int
		return Std.int(size * LINE_HEIGHT_PER_EM + 0.5);
}

/** Length marker for the call-scoped copy of the font bytes. */
private final class UiTextFontBytes {}

/** Length marker for the call-scoped character list. */
private final class UiTextCharacterCodes {}

/** One font picture and how to place its letters. */
private final class UiTextFace {
	/** Size that callers ask for. */
	public final size:Int;

	/** Native font. `UiText` owns it, or Raylib owns it when it is the built-in font. */
	public final font:Font;

	/** Pixel height of one line in the picture. */
	public final height:Int;

	/** Extra pixels between two letters. */
	public final spacing:Int;

	/** Pixels above the caller's line that hold only accents. */
	public final hiddenTop:Int;

	/** Keep one loaded picture together with its measures. */
	public function new(size:Int, font:Font, height:Int, spacing:Int, hiddenTop:Int) {
		this.size = size;
		this.font = font;
		this.height = height;
		this.spacing = spacing;
		this.hiddenTop = hiddenTop;
	}
}
#end
