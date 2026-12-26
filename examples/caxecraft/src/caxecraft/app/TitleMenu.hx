package caxecraft.app;

#if c
import caxecraft.app.HudLayout.HudTextBox;
import caxecraft.app.HudLayout.textBox;
import caxecraft.localization.RuntimeUiCatalog;
import caxecraft.localization.UiTypes.LocaleCursor;
import caxecraft.localization.UiTypes.UiMessage;
import caxecraft.input.ControlPrompts.ControlPromptDevice;
import caxecraft.input.ControlPrompts.controlsMessage;
import caxecraft.input.ControlPrompts.flightControlsMessage;
import caxecraft.input.ControlPrompts.waterControlsMessage;
import caxecraft.input.ControlPrompts.menuInstructionsMessage;
import raylib.Color;
import raylib.Raylib;
import raylib.Texture2D;

/** Draws and hit-tests the first Caxecraft title screen. */
final class TitleMenu {
	static inline final BUTTON_WIDTH:Int = 360;
	static inline final BUTTON_HEIGHT:Int = 54;
	static inline final BUTTON_GAP:Int = 14;

	/** Room for the words of one button. The fit test uses these text facts too. */
	public static inline final BUTTON_TEXT_WIDTH:Int = BUTTON_WIDTH - 56;

	/** Letters of the three menu buttons. */
	public static inline final BUTTON_TEXT_SIZE:Int = 21;

	/** Letters of the line that explains how to choose. */
	public static inline final HELP_TEXT_SIZE:Int = 16;

	/** Letters of the line that introduces the adventure. */
	public static inline final TAGLINE_TEXT_SIZE:Int = 16;

	/** Distance from the first button up to the sentence below the logo. */
	static inline final TAGLINE_ABOVE_BUTTON:Int = 36;

	/** Top of the logo. */
	public static inline final WORDMARK_TOP:Int = 28;

	/** Free space at the left and right of a line that uses the whole window. */
	public static inline final SIDE_MARGIN:Int = 18;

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

	/** Place the controls on dry ground above the water line. A narrow window needs two lines. */
	public static function controlsText(width:Int, height:Int):HudTextBox
		return textBox(SIDE_MARGIN, height - 54, width - SIDE_MARGIN * 2, 34, 13, 16, true);

	/** Place the controls that change in water on the lower edge. */
	public static function waterControlsText(width:Int, height:Int):HudTextBox
		return textBox(SIDE_MARGIN, height - 20, width - SIDE_MARGIN * 2, 16, 13, 16, false);

	/** Return the top of the sentence below the logo. */
	public static function taglineTop(height:Int):Int
		return buttonTop(height) - TAGLINE_ABOVE_BUTTON;

	/**
	 * Return the largest height of the logo.
	 *
	 * In a small window the buttons start higher. The logo becomes smaller there, so
	 * that it does not cover the sentence below it.
	 */
	public static function wordmarkHeight(height:Int):Int {
		final room = taglineTop(height) - 5 - WORDMARK_TOP;
		return room < 132 ? room : 132;
	}

	/** Draw the title controls and the runtime-selected Adventure summary. */
	public static inline function draw(ui:UiText, title:Texture2D, titleReady:Bool, wordmark:Texture2D, wordmarkReady:Bool, selected:GameMode,
			myWorldsHighlighted:Bool, locale:LocaleCursor, catalog:RuntimeUiCatalog, adventureTagline:String, promptDevice:ControlPromptDevice):Void {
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
			CaxecraftTextures.drawContained(wordmark, Std.int(width / 2), WORDMARK_TOP, 560, wordmarkHeight(height), Color.rgba(255, 255, 255));
		else
			drawUiText(ui, catalog, locale, UiMessage.TitleFallback, Std.int(width / 2) - 92, 52, 34, Color.rgba(242, 249, 245));

		final firstTop = buttonTop(height);
		drawButton(ui, firstTop, !myWorldsHighlighted && selected == GameMode.Creative, UiMessage.MenuCreative, locale, width, catalog);
		drawButton(ui, firstTop + BUTTON_HEIGHT + BUTTON_GAP, !myWorldsHighlighted && selected == GameMode.Adventure, UiMessage.MenuAdventure, locale, width,
			catalog);
		drawButton(ui, firstTop + (BUTTON_HEIGHT + BUTTON_GAP) * 2, myWorldsHighlighted, UiMessage.MenuEditor, locale, width, catalog);
		ui.drawCentered(catalog.text(locale, menuInstructionsMessage(promptDevice)), Std.int(width / 2), height - 76, HELP_TEXT_SIZE,
			Color.rgba(229, 241, 235));
		ui.drawIn(catalog.text(locale, controlsMessage(promptDevice)), controlsText(width, height), Color.rgba(142, 210, 205));
		ui.drawIn(catalog.text(locale, waterControlsMessage(promptDevice)), waterControlsText(width, height), Color.rgba(142, 210, 205));
		if (!myWorldsHighlighted && selected == GameMode.Adventure && adventureTagline.length > 0)
			ui.drawCentered(adventureTagline, Std.int(width / 2), taglineTop(height), TAGLINE_TEXT_SIZE, Color.rgba(255, 205, 91));
		// The Adventure has no flight, so only Creative explains it, in the same place.
		if (!myWorldsHighlighted && selected == GameMode.Creative)
			ui.drawCentered(catalog.text(locale, flightControlsMessage(promptDevice)), Std.int(width / 2), taglineTop(height), TAGLINE_TEXT_SIZE,
				Color.rgba(255, 205, 91));
	}

	static inline function drawButton(ui:UiText, top:Int, active:Bool, message:UiMessage, locale:LocaleCursor, width:Int, catalog:RuntimeUiCatalog):Void {
		final left = Std.int(width / 2) - Std.int(BUTTON_WIDTH / 2);
		if (active) {
			Raylib.DrawRectangle(left, top, BUTTON_WIDTH, BUTTON_HEIGHT, Color.rgba(16, 88, 102, 232));
			Raylib.DrawRectangleLines(left, top, BUTTON_WIDTH, BUTTON_HEIGHT, Color.rgba(255, 190, 55));
		} else {
			Raylib.DrawRectangle(left, top, BUTTON_WIDTH, BUTTON_HEIGHT, Color.rgba(6, 26, 36, 218));
			Raylib.DrawRectangleLines(left, top, BUTTON_WIDTH, BUTTON_HEIGHT, Color.rgba(92, 194, 188));
		}
		drawUiText(ui, catalog, locale, message, left + 28, top + 16, BUTTON_TEXT_SIZE, Color.rgba(242, 249, 245));
	}

	/** Keep native drawing separate from reusable locale and message lookup. */
	static inline function drawUiText(ui:UiText, catalog:RuntimeUiCatalog, locale:LocaleCursor, message:UiMessage, x:Int, y:Int, fontSize:Int, color:Color):Void
		ui.draw(catalog.text(locale, message), x, y, fontSize, color);

	static inline function buttonTop(height:Int):Int
		return height - 293;
}
#end
