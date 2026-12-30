package caxecraft.app;

import caxecraft.app.HudLayout.HudRectangle;
import caxecraft.app.HudLayout.HudTextBox;
import caxecraft.app.HudLayout.textBox;
import caxecraft.app.EditorLayout.area;
import caxecraft.localization.UiTypes.UiMessage;
#if c
import caxecraft.app.EditorObjectRenderer.EditorRenderResources;
import caxecraft.app.EditorPointer.EditorPointer;
import caxecraft.app.EditorWidgets.dialogButton;
import caxecraft.app.EditorWidgets.drawEditorDialog;
import caxecraft.app.EditorWidgets.drawEditorPlate;
import caxecraft.app.EditorWidgets.editorColor;
import caxecraft.localization.RuntimeUiCatalog;
import caxecraft.localization.UiTypes.LocaleCursor;
import caxecraft.input.NavigationInput.NavigationCommand;
import raylib.Raylib;
import raylib.KeyboardKey;
#end

/**
	The editor guide owns only a reading position. The editor chooses a topic
	from the visible tool or question and keeps the draft and all panels intact.
	The font probe measures the same text boxes that draw the guide.
**/
typedef GuideSection = {
	final heading:UiMessage;
	final body:UiMessage;
}

/** Order the index in pairs, from placing blocks through testing a world. */
function guideSections():Array<GuideSection>
	return [
		{heading: UiMessage.GuideBuild, body: UiMessage.HintBuild},
		{heading: UiMessage.GuideLayers, body: UiMessage.HintLayers},
		{heading: UiMessage.GuideThings, body: UiMessage.HintThings},
		{heading: UiMessage.GuideChange, body: UiMessage.HintChange},
		{heading: UiMessage.GuideArea, body: UiMessage.HintArea},
		{heading: UiMessage.GuideRules, body: UiMessage.HintRules},
		{heading: UiMessage.GuideWhen, body: UiMessage.HintWhen},
		{heading: UiMessage.GuideThen, body: UiMessage.HintThen},
		{heading: UiMessage.GuideTarget, body: UiMessage.HintTarget},
		{heading: UiMessage.GuideSay, body: UiMessage.HintSay},
		{heading: UiMessage.GuidePlay, body: UiMessage.HintPlay},
		{heading: UiMessage.GuideSave, body: UiMessage.HintSave},
		{heading: UiMessage.GuideSky, body: UiMessage.HintSky},
		{heading: UiMessage.GuideAdvanced, body: UiMessage.HintAdvanced}
	];

/** Open on the current activity, also when its topic is in the second column. */
function guideIndex(heading:UiMessage):Int {
	final entries = guideSections();
	for (i in 0...entries.length)
		if (entries[i].heading == heading)
			return i;
	return 0;
}

/** Leave room for two columns of topics and one short example. */
function guidePanel(width:Int, height:Int):HudRectangle {
	final w = width < 1000 ? width - 36 : 960;
	final h = height < 560 ? height - 36 : 520;
	return area(Std.int((width - w) / 2), Std.int((height - h) / 2), w, h);
}

/** The paired buttons follow the same row order as keyboard navigation. */
function guideButton(panel:HudRectangle, index:Int):HudRectangle {
	final stride = Std.int((panel.height - 74) / 7);
	final span = Std.int((panel.width - 42) / 4);
	return area(panel.x + 20 + index % 2 * span, panel.y + 58 + Std.int(index / 2) * stride, span - 8, stride - 7);
}

/** The selected topic has enough height for Spanish at the minimum window size. */
function guideBody(panel:HudRectangle):HudTextBox {
	final small = panel.width < 860 || panel.height < 480;
	return textBox(panel.x + Std.int(panel.width / 2) + 22, panel.y + 122, Std.int(panel.width / 2) - 65, panel.height - 166, small ? 18 : 20,
		small ? 23 : 27, false);
}

/** A short explanation stays beside the layer controls even before opening help. */
function layerHintBox(panel:HudRectangle, compact:Bool):HudTextBox
	return textBox(panel.x + (compact ? 100 : 148), panel.y + 4, panel.width - (compact ? 305 : 394), compact ? 42 : 56, compact ? 14 : 16, compact ? 17 : 20,
		true);

#if c
/** Consume input before underlying controls see it. Return -1 to dismiss. */
function readGuide(ui:UiText, resources:EditorRenderResources, catalog:RuntimeUiCatalog, locale:LocaleCursor, pointer:EditorPointer, page:Int,
		navigation:NavigationCommand):Int {
	final sections = guideSections();
	final width = Raylib.GetScreenWidth();
	final height = Raylib.GetScreenHeight();
	final panel = guidePanel(width, height);
	if (navigation == Cancel
		|| navigation == Confirm
		|| Raylib.IsKeyPressed(KeyboardKey.Escape)
		|| Raylib.IsKeyPressed(KeyboardKey.Enter))
		return -1;
	var at = page;
	if (navigation == Left || Raylib.IsKeyPressed(KeyboardKey.Left))
		at--;
	if (navigation == Right || Raylib.IsKeyPressed(KeyboardKey.Right))
		at++;
	if (navigation == Up || Raylib.IsKeyPressed(KeyboardKey.Up))
		at -= 2;
	if (navigation == Down || Raylib.IsKeyPressed(KeyboardKey.Down))
		at += 2;
	if (at < 0 || at >= sections.length)
		at = page;
	drawEditorDialog(ui, resources, width, height, panel, catalog.text(locale, UiMessage.EditorGuideTitle) + "   F1");
	if (dialogButton(ui, pointer, area(panel.x + panel.width - 136, panel.y + 5, 116, 32), catalog.text(locale, EditorEnvironmentDone), Leaf))
		return -1;
	for (index in 0...sections.length)
		if (dialogButton(ui, pointer, guideButton(panel, index), catalog.text(locale, sections[index].heading), at == index ? Sun : Cream))
			at = index;
	final body = guideBody(panel);
	drawEditorPlate(area(body.x - 19, panel.y + 58, body.width + 38, panel.height - 82), Cream, Copper);
	ui.draw(catalog.text(locale, sections[at].heading), body.x, panel.y + 79, 24, editorColor(DarkBark));
	Raylib.DrawRectangle(body.x, panel.y + 110, body.width, 3, editorColor(Copper));
	ui.drawIn(catalog.text(locale, sections[at].body), body, editorColor(Ink));
	return at;
}
#end
