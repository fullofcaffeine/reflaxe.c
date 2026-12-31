package caxecraft.app;

#if c
import caxecraft.app.EditorLayout.EditorLayout;
import caxecraft.app.EditorLayout.editorButtonText;
import caxecraft.app.EditorObjectRenderer.EditorRenderResources;
import caxecraft.app.EditorPalette.EditorColor;
import caxecraft.app.EditorPointer.EditorPointer;
import caxecraft.app.EditorPointer.pointsAt;
import caxecraft.app.EditorPointer.tappedIn;
import caxecraft.app.EditorPlate.EditorRuleAction;
import caxecraft.app.HudLayout.HudRectangle;
import caxecraft.app.HudLayout.HudTextBox;
import caxecraft.editor.EditorRuleCards.EditorRuleCard;
import caxecraft.editor.EditorRuleCards.editorRuleCardText;
import caxecraft.editor.EditorRuleCards.editorRuleNameLengths;
import caxecraft.editor.EditorRuleCards.editorRuleWordText;
import caxecraft.localization.EditorRuleMessage;
import caxecraft.localization.EditorScreenMessage;
import caxecraft.localization.RuntimeUiCatalog;
import caxecraft.localization.UiTypes.LocaleCursor;
import caxecraft.localization.UiTypes.UiMessage;
import raygui.GuiControl;
import raygui.GuiControlProperty;
import raygui.GuiResult;
import raygui.GuiTextBoxState;
import raygui.Raygui;
import raylib.Color;
import raylib.Raylib;
import raylib.Rectangle;

/**
 * Draws the wooden parts of the editor screen: buttons, tools, panels, and Ivvy's bubble.
 *
 * Why: the old screen used the grey boxes of a developer tool. A child needs large
 * buttons with a picture and one word, and a clear mark on the chosen one.
 *
 * How: these are stateless functions. `EditorLayout` says where a part is,
 * `EditorPalette` says which colors belong together, and `EditorPointer` says what
 * was pressed. Nothing here changes the world, so a drawing cannot start an action.
 */
/** Pictures of the sheet `editor-icons`, counted from the left and then from the top. */
enum abstract EditorIcon(Int) {
	var DoorIcon = 0;
	var SaveIcon = 1;
	var PencilIcon = 2;
	var PlayIcon = 3;
	var UndoIcon = 4;
	var RedoIcon = 5;
	var HandIcon = 6;
	var MoreIcon = 7;

	/** Read the place of this picture in the sheet. */
	public inline function cell():Int
		return this;
}

/** Turn a tested color into the native value that Raylib draws. */
function editorColor(value:EditorColor):Color {
	final rgb = value.rgb();
	return Color.rgbaClamped((rgb >> 16) & 255, (rgb >> 8) & 255, rgb & 255, 255);
}

/**
 * Draw one text field of a creator, with large dark letters on a light surface.
 *
 * Match the text around the field, then restore the shared native style.
 *
 * raygui turns the letters pale blue under the pointer and while a child types, and
 * that is hard to read. Only these fields change: other panels have dark surfaces and
 * keep the colors of raygui, so the old colors come back after the drawing.
 */
function drawEditorField(ui:UiText, field:GuiTextBoxState, place:HudRectangle, size:Int):GuiResult {
	final normal = Raygui.GetControlStyle(TextBox, TextColorNormal);
	final focused = Raygui.GetControlStyle(TextBox, TextColorFocused);
	final typed = Raygui.GetControlStyle(TextBox, TextColorPressed);
	final surface = Raygui.GetControlStyle(TextBox, BaseColorPressed);
	Raygui.SetControlStyle(TextBox, TextColorNormal, nativeStyleColor(Ink));
	Raygui.SetControlStyle(TextBox, TextColorFocused, nativeStyleColor(Ink));
	Raygui.SetControlStyle(TextBox, TextColorPressed, nativeStyleColor(Ink));
	Raygui.SetControlStyle(TextBox, BaseColorPressed, nativeStyleColor(Light));
	// raygui fills the field only while a child types, so it needs a surface of its own.
	Raylib.DrawRectangle(place.x, place.y, place.width, place.height, editorColor(Cream));
	ui.styleControls(size);
	final result = field.draw(Rectangle.fromFloat(place.x, place.y, place.width, place.height));
	ui.styleEditorControls();
	Raygui.SetControlStyle(TextBox, TextColorNormal, normal);
	Raygui.SetControlStyle(TextBox, TextColorFocused, focused);
	Raygui.SetControlStyle(TextBox, TextColorPressed, typed);
	Raygui.SetControlStyle(TextBox, BaseColorPressed, surface);
	return result;
}

/** Write a color as raygui stores it: red, green, blue, and full opacity in one number. */
private function nativeStyleColor(value:EditorColor):Int
	return (value.rgb() << 8) | 255;

/** Draw one raised plate with a dark outline, a bright upper edge, and a shadow. */
function drawEditorPlate(area:HudRectangle, face:EditorColor, edge:EditorColor):Void {
	Raylib.DrawRectangle(area.x + 3, area.y + 3, area.width, area.height, Color.rgba(0, 0, 0, 110));
	Raylib.DrawRectangle(area.x, area.y, area.width, area.height, editorColor(edge));
	Raylib.DrawRectangle(area.x + 3, area.y + 3, area.width - 6, area.height - 7, editorColor(face));
	Raylib.DrawRectangle(area.x + 3, area.y + 3, area.width - 6, 2, Color.rgba(255, 255, 255, 120));
}

/** Mark the control that Enter presses: black, white, black, so that it shows on every color. */
function drawEditorFocus(area:HudRectangle):Void {
	for (ring in 1...6) {
		final color = ring == 1 || ring == 5 ? Color.rgba(10, 14, 20) : Color.rgba(255, 255, 255);
		Raylib.DrawRectangleLines(area.x - ring, area.y - ring, area.width + ring * 2, area.height + ring * 2, color);
	}
}

/** Draw one picture of the sheet, or nothing when the sheet is missing. The word still names the control. */
function drawEditorIcon(resources:EditorRenderResources, icon:EditorIcon, x:Int, y:Int, size:Int):Void {
	resources.runtimeTextures.drawCell("editor-icons", icon.cell(), x, y, size, size);
}

/** Draw a button with a picture before its word. */
function drawEditorButton(ui:UiText, resources:EditorRenderResources, area:HudRectangle, icon:EditorIcon, text:String, size:Int, face:EditorColor,
		focused:Bool):Void {
	drawEditorPlate(area, face, face == EditorColor.Leaf ? EditorColor.DarkLeaf : EditorColor.Copper);
	final room = editorButtonText(area, size, true);
	final iconSize = room.x - area.x - 16;
	final shown = shortEditorText(ui, text, size, room.width);
	final left = area.x + Std.int((area.width - iconSize - 8 - ui.width(shown, size)) / 2);
	drawEditorIcon(resources, icon, left, area.y + Std.int((area.height - iconSize) / 2) - 1, iconSize);
	ui.draw(shown, left + iconSize + 8, room.y, size, editorColor(EditorColor.Ink));
	if (focused)
		drawEditorFocus(area);
}

/** Draw a button that has only a word. */
function drawEditorTextButton(ui:UiText, area:HudRectangle, text:String, size:Int, chosen:Bool, focused:Bool):Void {
	drawEditorPlate(area, chosen ? EditorColor.Sun : EditorColor.Cream, EditorColor.Copper);
	final room = editorButtonText(area, size, false);
	ui.drawCentered(shortEditorText(ui, text, size, room.width), area.x + Std.int(area.width / 2), room.y, size, editorColor(EditorColor.Ink));
	if (focused)
		drawEditorFocus(area);
}

/**
 * Draw one large tool without its picture, and return the place for the picture.
 *
 * The chosen tool is yellow, higher, and has a thick line below its word. A child
 * who cannot tell the colors apart still sees which one is chosen.
 */
function drawEditorTool(ui:UiText, area:HudRectangle, number:String, text:String, size:Int, chosen:Bool, focused:Bool):HudRectangle {
	final rise = chosen ? 6 : 0;
	final plate:HudRectangle = {
		x: area.x,
		y: area.y - rise,
		width: area.width,
		height: area.height + rise
	};
	drawEditorPlate(plate, chosen ? EditorColor.Sun : EditorColor.Cream, EditorColor.Copper);
	final ink = editorColor(EditorColor.Ink);
	final textTop = area.y + area.height - size - 10;
	ui.drawCentered(text, area.x + Std.int(area.width / 2), textTop, size, ink);
	if (number.length > 0)
		ui.draw(number, area.x + 9, plate.y + 6, 16, ink);
	if (chosen)
		Raylib.DrawRectangle(area.x + 8, area.y + area.height - 8, area.width - 16, 3, ink);
	if (focused)
		drawEditorFocus(plate);
	final side = textTop - plate.y - 8;
	return {
		x: area.x + Std.int((area.width - side) / 2),
		y: plate.y + 6,
		width: side,
		height: side
	};
}

/**
 * Cover one area with dark oak planks. Without the picture, a plain brown stays.
 *
 * The planks stretch a little, so that whole tiles fill the area exactly and nothing
 * has to be cut off at the edge.
 */
function drawEditorWood(resources:EditorRenderResources, area:HudRectangle):Void {
	Raylib.DrawRectangle(area.x, area.y, area.width, area.height, editorColor(EditorColor.Bark));
	if (!resources.terrainTextureReady)
		return;
	final tile = 64;
	final columns = Std.int((area.width + tile / 2) / tile);
	final rows = Std.int((area.height + tile / 2) / tile);
	for (row in 0...rows) {
		final top = Std.int(area.height * row / rows);
		final height = Std.int(area.height * (row + 1) / rows) - top;
		for (column in 0...columns) {
			final left = Std.int(area.width * column / columns);
			final width = Std.int(area.width * (column + 1) / columns) - left;
			CaxecraftTextures.drawAtlasCell(resources.terrainTexture, 1, 2, 4, 4, area.x + left, area.y + top, width, height, Color.rgba(150, 128, 112));
		}
	}
}

/** Draw the workbench below the world with its copper edge. */
function drawEditorBench(resources:EditorRenderResources, layout:EditorLayout):Void {
	drawEditorWood(resources, layout.bench);
	Raylib.DrawRectangle(layout.bench.x, layout.bench.y, layout.bench.width, 6, editorColor(EditorColor.DarkBark));
	Raylib.DrawRectangle(layout.bench.x, layout.bench.y + 2, layout.bench.width, 2, editorColor(EditorColor.Copper));
}

/** Darken the screen and draw a wooden panel with gold corners. */
function drawEditorPanel(resources:EditorRenderResources, screenWidth:Int, screenHeight:Int, area:HudRectangle):Void {
	Raylib.DrawRectangle(0, 0, screenWidth, screenHeight, Color.rgba(4, 10, 14, 150));
	Raylib.DrawRectangle(area.x - 5, area.y - 5, area.width + 10, area.height + 10, editorColor(EditorColor.DarkBark));
	Raylib.DrawRectangle(area.x - 2, area.y - 2, area.width + 4, area.height + 4, editorColor(EditorColor.Copper));
	drawEditorWood(resources, area);
	for (corner in 0...4) {
		final x = corner % 2 == 0 ? area.x - 6 : area.x + area.width - 4;
		final y = corner < 2 ? area.y - 6 : area.y + area.height - 4;
		Raylib.DrawRectangle(x, y, 10, 10, editorColor(EditorColor.DarkBark));
		Raylib.DrawRectangle(x + 2, y + 2, 6, 6, editorColor(EditorColor.Sun));
	}
}

/**
 * Frame a dialog like the workbench. The solid inset keeps small labels legible
 * even on the brightest planks. Leave the right end of the header for an action.
 */
function drawEditorDialog(ui:UiText, resources:EditorRenderResources, width:Int, height:Int, panel:HudRectangle, title:String):Void {
	drawEditorPanel(resources, width, height, panel);
	drawEditorDarkPlate({
		x: panel.x + 8,
		y: panel.y + 42,
		width: panel.width - 16,
		height: panel.height - 50
	}, Slate);
	final size = dialogTextSize(ui, title, 24, panel.width - 172);
	ui.draw(title, panel.x + 20, panel.y + Std.int((42 - size) / 2), size, editorColor(Cream));
}

/** Prefer workbench lettering. Step down only for a long translation in a narrow space. */
function dialogTextSize(ui:UiText, text:String, preferred:Int, width:Int):Int {
	var size = preferred;
	while (size > 14 && ui.width(text, size) > width)
		size -= 2;
	return size;
}

/**
 * Draw the same raised buttons as More. Use the editor's finished tap so a drag
 * across the dialog cannot press a different control on release.
 */
function dialogButton(ui:UiText, pointer:EditorPointer, area:HudRectangle, text:String, face:EditorColor = Cream):Bool {
	final hover = pointsAt(pointer, area) && !pointer.ignored;
	drawEditorPlate(area, hover && face == Cream ? Light : face, face == Leaf ? DarkLeaf : Copper);
	final size = dialogTextSize(ui, text, area.height >= 36 ? 20 : area.height >= 28 ? 18 : 16, area.width - 10);
	final room = editorButtonText(area, size, false);
	ui.drawCentered(shortEditorText(ui, text, size, room.width), area.x + Std.int(area.width / 2), room.y, size, editorColor(Ink));
	if (face == Sun || hover)
		Raylib.DrawRectangle(area.x + 6, area.y + area.height - 7, area.width - 12, 2, editorColor(hover ? DarkLeaf : Ink));
	return tappedIn(pointer, area);
}

/** Draw a large plus or minus with even strokes at any size, including the narrowest number row. */
function dialogStep(pointer:EditorPointer, area:HudRectangle, increase:Bool):Bool {
	final hover = pointsAt(pointer, area) && !pointer.ignored;
	drawEditorPlate(area, hover ? Light : Cream, Copper);
	final x = area.x + Std.int(area.width / 2);
	final y = area.y + Std.int(area.height / 2) - 1;
	final reach = area.width < 40 ? 7 : 9;
	Raylib.DrawRectangle(x - reach, y - 1, reach * 2 + 1, 3, editorColor(Ink));
	if (increase)
		Raylib.DrawRectangle(x - 1, y - reach, 3, reach * 2 + 1, editorColor(Ink));
	return tappedIn(pointer, area);
}

/** Draw a plain dark plate for light letters. */
function drawEditorDarkPlate(area:HudRectangle, face:EditorColor):Void {
	Raylib.DrawRectangle(area.x, area.y, area.width, area.height, editorColor(EditorColor.DarkBark));
	Raylib.DrawRectangle(area.x + 3, area.y + 3, area.width - 6, area.height - 6, editorColor(face));
}

/**
 * Draw Ivvy and her sentence, and return the place of the bubble.
 *
 * The bubble is only as large as the words need. The screen keeps its place, so that
 * a click on the words does not work on a block behind them.
 */
function drawEditorSentence(ui:UiText, resources:EditorRenderResources, layout:EditorLayout, text:String, alarm:Bool):HudRectangle {
	// She waves with good news and help, and sits still when something needs care.
	resources.runtimeTextures.drawCell("ivvy", alarm ? 0 : 15, layout.ivvy.x, layout.ivvy.y, layout.ivvy.width, layout.ivvy.height);
	final room = layout.sentence;
	final lines = ui.wrap(text, room.size, room.width);
	var widest = 0;
	for (line in lines) {
		final width = ui.width(line, room.size);
		if (width > widest)
			widest = width;
	}
	final bubble:HudRectangle = {
		x: room.x - 10,
		y: room.y - 7,
		width: (widest < room.width ? widest : room.width) + 20,
		height: lines.length * room.lineHeight + 10
	};
	final ink = editorColor(EditorColor.Ink);
	Raylib.DrawRectangle(bubble.x - 6, bubble.y + 12, 8, 8, ink);
	Raylib.DrawRectangle(bubble.x, bubble.y, bubble.width, bubble.height, ink);
	Raylib.DrawRectangle(bubble.x - 4, bubble.y + 14, 8, 4, editorColor(EditorColor.Cream));
	Raylib.DrawRectangle(bubble.x + 2, bubble.y + 2, bubble.width - 4, bubble.height - 4, editorColor(EditorColor.Cream));
	ui.drawIn(text, room, editorColor(alarm ? EditorColor.Alarm : EditorColor.Ink));
	return bubble;
}

/**
 * Shorten a text to one line of a given width.
 *
 * Only names that a player wrote may need this. The fit test proves that every
 * fixed word of the screen has enough room.
 */
function shortEditorText(ui:UiText, text:String, size:Int, width:Int):String {
	if (ui.width(text, size) <= width)
		return text;
	var length = text.length - 1;
	while (length > 0 && ui.width(text.substr(0, length) + "…", size) > width)
		length--;
	return text.substr(0, length) + "…";
}

/**
 * Write one rule card in lines that fit its box, together with its word.
 *
 * Names of the level are cut only as far as needed. The first line starts with the word
 * and one space, so the screen can draw a colored tag behind the word.
 */
function editorRuleCardLines(ui:UiText, catalog:RuntimeUiCatalog, locale:LocaleCursor, card:EditorRuleCard, box:HudTextBox):Array<String> {
	final word = editorRuleWordText(card.word, catalog, locale);
	var lines:Array<String> = [];
	for (longest in editorRuleNameLengths()) {
		final text = word + " " + editorRuleCardText(card, catalog, locale, longest);
		lines = ui.wrap(text, box.size, box.width);
		if (ui.fits(text, box))
			break;
	}
	return lines;
}

/** Return the word or the arrow on one button for the marked card. */
function editorRuleActionText(catalog:RuntimeUiCatalog, locale:LocaleCursor, action:EditorRuleAction):String
	return switch action {
		case ChangeCard: catalog.format(locale, EditorScreenMessage.CardChangeMessage.messageId(), []);
		case ChooseTarget: catalog.format(locale, EditorRuleMessage.ChooseMessage.messageId(), []);
		case ChangeWords | WriteNewWords: catalog.format(locale, EditorRuleMessage.ChangeWordsMessage.messageId(), []);
		case OpenRuleText: catalog.text(locale, UiMessage.EditorText);
		case MoveCardUp: "^";
		case MoveCardDown: "v";
		case RemoveCard | RemoveWholeRule: catalog.format(locale, EditorScreenMessage.WordsRemoveMessage.messageId(), []);
	};
#end
