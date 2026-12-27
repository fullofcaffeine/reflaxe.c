package caxecraft.app;

#if c
import caxecraft.app.ChoiceButton.CHOICE_BUTTON_TEXT_SIZE;
import caxecraft.app.ChoiceButton.choiceButton;
import caxecraft.app.PauseMenu.PauseMenuView;
import caxecraft.app.PauseMenu.pauseButtonWords;
import caxecraft.app.PauseMenu.questionLayout;
import caxecraft.app.PauseMenu.questionMessage;
import caxecraft.localization.RuntimeUiCatalog;
import caxecraft.localization.UiTypes.LocaleCursor;
import raylib.Color;
import raylib.Raylib;

/**
	Draws the large buttons and the questions.

	`ChoiceButton` decides the places and `PauseMenu` decides the answers, both without a
	window. This module only shows them, so the title, Pause, and every question look alike.
**/
/** Draw one large button. The chosen one has a golden border; a dimmed one does not answer yet. */
function drawChoiceButton(ui:UiText, screenWidth:Int, top:Int, index:Int, words:String, chosen:Bool, ready:Bool):Void {
	final button = choiceButton(screenWidth, top, index);
	Raylib.DrawRectangle(button.x, button.y, button.width, button.height, chosen ? Color.rgba(16, 88, 102, 232) : Color.rgba(6, 26, 36, 218));
	Raylib.DrawRectangleLines(button.x, button.y, button.width, button.height, chosen ? Color.rgba(255, 190, 55) : Color.rgba(92, 194, 188));
	ui.draw(words, button.x + 28, button.y + 16, CHOICE_BUTTON_TEXT_SIZE, Color.rgba(242, 249, 245, ready ? 255 : 110));
}

/** Draw the safe button and the other one below it. */
function drawPauseButtons(ui:UiText, catalog:RuntimeUiCatalog, locale:LocaleCursor, view:PauseMenuView, screenWidth:Int, top:Int):Void {
	final words = pauseButtonWords(view.question);
	drawChoiceButton(ui, screenWidth, top, 0, catalog.text(locale, words.safe), !view.otherChosen, true);
	drawChoiceButton(ui, screenWidth, top, 1, catalog.text(locale, words.other), view.otherChosen, view.otherReady);
}

/** Draw the open question over everything else, or nothing. */
function drawQuestion(ui:UiText, catalog:RuntimeUiCatalog, locale:LocaleCursor, view:PauseMenuView, screenWidth:Int, screenHeight:Int):Void {
	final question = view.question;
	if (question == null)
		return;
	final layout = questionLayout(screenWidth, screenHeight);
	Raylib.DrawRectangle(0, 0, screenWidth, screenHeight, Color.rgba(4, 14, 23, 166));
	Raylib.DrawRectangle(layout.panel.x, layout.panel.y, layout.panel.width, layout.panel.height, Color.rgba(6, 26, 36, 250));
	Raylib.DrawRectangleLines(layout.panel.x, layout.panel.y, layout.panel.width, layout.panel.height, CaxecraftPalette.selection());
	ui.drawIn(catalog.text(locale, questionMessage(question)), layout.words, CaxecraftPalette.hudText());
	drawPauseButtons(ui, catalog, locale, view, screenWidth, layout.buttonsTop);
}
#end
