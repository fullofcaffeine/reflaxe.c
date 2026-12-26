package caxecraft.app;

#if c
import caxecraft.app.ChoiceButton.choiceButtonAt;
import caxecraft.app.ChoiceButtons.drawChoiceButton;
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
		return choiceButtonAt(width, buttonTop(height), 3, mouseX, mouseY);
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

		drawButton(ui, height, 0, !myWorldsHighlighted && selected == GameMode.Creative, UiMessage.MenuCreative, locale, width, catalog);
		drawButton(ui, height, 1, !myWorldsHighlighted && selected == GameMode.Adventure, UiMessage.MenuAdventure, locale, width, catalog);
		drawButton(ui, height, 2, myWorldsHighlighted, UiMessage.MenuEditor, locale, width, catalog);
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

	static inline function drawButton(ui:UiText, height:Int, index:Int, active:Bool, message:UiMessage, locale:LocaleCursor, width:Int,
			catalog:RuntimeUiCatalog):Void
		drawChoiceButton(ui, width, buttonTop(height), index, catalog.text(locale, message), active, true);

	/** Keep native drawing separate from reusable locale and message lookup. */
	static inline function drawUiText(ui:UiText, catalog:RuntimeUiCatalog, locale:LocaleCursor, message:UiMessage, x:Int, y:Int, fontSize:Int, color:Color):Void
		ui.draw(catalog.text(locale, message), x, y, fontSize, color);

	static inline function buttonTop(height:Int):Int
		return height - 293;
}
#end
