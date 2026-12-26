package caxecraft.app;

#if c
import caxecraft.localization.RuntimeUiCatalog;
import caxecraft.localization.UiTypes.LocaleCursor;
import caxecraft.localization.UiTypes.UiMessage;
import caxecraft.input.ControlPrompts.ControlPromptDevice;
import caxecraft.input.ControlPrompts.controlsMessage;
import caxecraft.input.ControlPrompts.menuInstructionsMessage;
import raylib.Color;
import raylib.Raylib;
import raylib.Texture2D;

/** Draws and hit-tests the first Caxecraft title screen. */
final class TitleMenu {
	static inline final BUTTON_WIDTH:Int = 360;
	static inline final BUTTON_HEIGHT:Int = 54;
	static inline final BUTTON_GAP:Int = 14;

	public static function selectionAt(mouseX:Float, mouseY:Float, width:Int, height:Int):Int {
		final left = Std.int(width / 2) - Std.int(BUTTON_WIDTH / 2);
		final firstTop = buttonTop(height);
		if (mouseX >= left && mouseX < left + BUTTON_WIDTH) {
			if (mouseY >= firstTop && mouseY < firstTop + BUTTON_HEIGHT)
				return 0;
			final secondTop = firstTop + BUTTON_HEIGHT + BUTTON_GAP;
			if (mouseY >= secondTop && mouseY < secondTop + BUTTON_HEIGHT)
				return 1;
			final thirdTop = secondTop + BUTTON_HEIGHT + BUTTON_GAP;
			if (mouseY >= thirdTop && mouseY < thirdTop + BUTTON_HEIGHT)
				return 2;
		}
		return -1;
	}

	/** Draw the title controls and the runtime-selected Adventure summary. */
	public static inline function draw(title:Texture2D, titleReady:Bool, wordmark:Texture2D, wordmarkReady:Bool, selected:GameMode, myWorldsHighlighted:Bool,
			locale:LocaleCursor, catalog:RuntimeUiCatalog, adventureTagline:String, promptDevice:ControlPromptDevice):Void {
		final width = Raylib.GetScreenWidth();
		final height = Raylib.GetScreenHeight();
		if (titleReady)
			CaxecraftTextures.drawCover(title, width, height, Color.rgba(255, 255, 255));
		else
			Raylib.ClearBackground(CaxecraftPalette.sky());

		// The dark veil preserves the panorama while giving both languages a
		// stable contrast ratio on bright sky, snow, or water regions.
		Raylib.DrawRectangle(0, 0, width, height, Color.rgba(4, 14, 23, 132));
		if (wordmarkReady)
			CaxecraftTextures.drawContained(wordmark, Std.int(width / 2), 28, 560, 132, Color.rgba(255, 255, 255));
		else
			drawUiText(catalog, locale, UiMessage.TitleFallback, Std.int(width / 2) - 92, 52, 34, Color.rgba(242, 249, 245));

		final firstTop = buttonTop(height);
		drawButton(firstTop, !myWorldsHighlighted && selected == GameMode.Creative, UiMessage.MenuCreative, locale, width, catalog);
		drawButton(firstTop + BUTTON_HEIGHT + BUTTON_GAP, !myWorldsHighlighted && selected == GameMode.Adventure, UiMessage.MenuAdventure, locale, width,
			catalog);
		drawButton(firstTop + (BUTTON_HEIGHT + BUTTON_GAP) * 2, myWorldsHighlighted, UiMessage.MenuEditor, locale, width, catalog);
		drawUiText(catalog, locale, menuInstructionsMessage(promptDevice), Std.int(width / 2) - 330, height - 58, 16, Color.rgba(229, 241, 235));
		drawUiText(catalog, locale, controlsMessage(promptDevice), 18, height - 30, 13, Color.rgba(142, 210, 205));
		if (!myWorldsHighlighted && selected == GameMode.Adventure && adventureTagline.length > 0)
			Raylib.DrawTextString(adventureTagline, Std.int(width / 2) - 230, firstTop - 36, 17, Color.rgba(255, 205, 91));
	}

	static inline function drawButton(top:Int, active:Bool, message:UiMessage, locale:LocaleCursor, width:Int, catalog:RuntimeUiCatalog):Void {
		final left = Std.int(width / 2) - Std.int(BUTTON_WIDTH / 2);
		if (active) {
			Raylib.DrawRectangle(left, top, BUTTON_WIDTH, BUTTON_HEIGHT, Color.rgba(16, 88, 102, 232));
			Raylib.DrawRectangleLines(left, top, BUTTON_WIDTH, BUTTON_HEIGHT, Color.rgba(255, 190, 55));
		} else {
			Raylib.DrawRectangle(left, top, BUTTON_WIDTH, BUTTON_HEIGHT, Color.rgba(6, 26, 36, 218));
			Raylib.DrawRectangleLines(left, top, BUTTON_WIDTH, BUTTON_HEIGHT, Color.rgba(92, 194, 188));
		}
		drawUiText(catalog, locale, message, left + 28, top + 16, 21, Color.rgba(242, 249, 245));
	}

	/** Keep native drawing separate from reusable locale and message lookup. */
	static inline function drawUiText(catalog:RuntimeUiCatalog, locale:LocaleCursor, message:UiMessage, x:Int, y:Int, fontSize:Int, color:Color):Void
		Raylib.DrawTextString(catalog.text(locale, message), x, y, fontSize, color);

	static inline function buttonTop(height:Int):Int
		return height - 293;
}
#end
