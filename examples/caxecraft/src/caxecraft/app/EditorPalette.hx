package caxecraft.app;

/**
 * Names the few colors of the editor screen and measures their contrast.
 *
 * Why: a child cannot read pale letters on a pale button. The colors are plain
 * numbers here, not Raylib values, so a test without a window can calculate the
 * contrast of every pair of text and surface that the screen uses.
 *
 * How: each value is `0xRRGGBB`. `EditorWidgets` turns it into a native color
 * when it draws. `editorTextPairs` lists what is really written on what.
 */
enum abstract EditorColor(Int) {
	/** Letters and icons on every light surface. */
	var Ink = 0x111b24;

	/** Face of an ordinary button and of Ivvy's sentence. */
	var Cream = 0xfff3d0;

	/** Bright upper edge of a button. */
	var Light = 0xfffcee;

	/** Lower edge of a button. */
	var Copper = 0xb87a42;

	/** Face of the chosen tool. */
	var Sun = 0xffd65a;

	/** Face of Play and of the answer that saves. */
	var Leaf = 0x5fd68a;

	/** Lower edge of a green button. */
	var DarkLeaf = 0x1f7a4d;

	/** Plaque behind the name of the world, and every dark panel. */
	var Bark = 0x4a2d1d;

	/** Edge of the workbench and of a dark panel. */
	var DarkBark = 0x24140c;

	/** Row of blocks above the workbench. */
	var Slate = 0x17323f;

	/** A rule card that can only be read completely as text. */
	var Stone = 0xc8c6bc;

	/** Words that report a mistake on a cream surface. */
	var Alarm = 0xa03010;

	/** Syntax colors keep their meanings on the dark source editor. */
	var LineNumber = 0x648f97;

	var RuleWord = 0xd269e6;
	var ConditionWord = 0x54bfcd;
	var ActionWord = 0x6fae5b;

	/** Read this color as one plain number, `0xRRGGBB`. */
	public inline function rgb():Int
		return this;
}

/** One color of letters together with the surface below them. */
typedef EditorTextPair = {
	final text:EditorColor;
	final surface:EditorColor;
}

/** Return every combination of text and surface that the editor screen draws. */
function editorTextPairs():Array<EditorTextPair>
	return [
		{text: Ink, surface: Cream},
		{text: Ink, surface: Light},
		{text: Ink, surface: Sun},
		{text: Ink, surface: Leaf},
		{text: Ink, surface: Stone},
		{text: Alarm, surface: Cream},
		{text: Cream, surface: Bark},
		{text: Cream, surface: Slate},
		{text: Sun, surface: Slate},
		{text: Leaf, surface: Slate},
		{text: Stone, surface: Slate},
		{text: Stone, surface: Bark},
		{text: Sun, surface: Bark},
		{text: Cream, surface: Ink},
		{text: LineNumber, surface: Ink},
		{text: RuleWord, surface: Ink},
		{text: ConditionWord, surface: Ink},
		{text: ActionWord, surface: Ink}
	];

/**
 * Return the contrast between two colors, from 1 (equal) to 21 (black on white).
 *
 * This is the formula of the Web Content Accessibility Guidelines. They ask for
 * at least 4.5 for ordinary text.
 */
function editorContrast(first:EditorColor, second:EditorColor):Float {
	final one = brightness(first.rgb());
	final other = brightness(second.rgb());
	return one > other ? (one + 0.05) / (other + 0.05) : (other + 0.05) / (one + 0.05);
}

/** Weigh the three color parts as the eye does. */
private function brightness(rgb:Int):Float
	return 0.2126 * linear((rgb >> 16) & 255) + 0.7152 * linear((rgb >> 8) & 255) + 0.0722 * linear(rgb & 255);

/** Change one stored color part (0 to 255) into its amount of light. */
private function linear(part:Int):Float {
	final value = part / 255.0;
	return value <= 0.03928 ? value / 12.92 : Math.pow((value + 0.055) / 1.055, 2.4);
}
