package caxecraft.app;

import caxecraft.app.ChoiceButton.TWO_CHOICE_BUTTONS_HEIGHT;

/**
 * Computes the screen regions used by the Caxecraft play interface.
 *
 * Gameplay supplies committed state, this module chooses responsive integer
 * rectangles, and the Raylib owner draws inside them. The geometry stays
 * target-neutral so Eval and native C can prove the same fit and overlap rules.
 */
/** One axis-aligned screen region measured in pixels. */
typedef HudRectangle = {
	/** Left edge measured from the window's left edge. */
	final x:Int;

	/** Top edge measured from the window's top edge. */
	final y:Int;

	/** Positive horizontal extent. */
	final width:Int;

	/** Positive vertical extent. */
	final height:Int;
}

/**
 * One area for text, with the text size that belongs to it.
 *
 * The drawing code and the fit test use the same boxes. A changed panel can
 * therefore not keep a text that no longer fits.
 */
typedef HudTextBox = {
	/** Left edge of every line. */
	final x:Int;

	/** Top edge of the first line, or of the whole area when `centered` is true. */
	final y:Int;

	/** Longest line that fits. */
	final width:Int;

	/** Room for all lines together. */
	final height:Int;

	/** Text size as `UiText` uses it. */
	final size:Int;

	/** Distance between the tops of two lines. */
	final lineHeight:Int;

	/** True when fewer lines go to the vertical middle of the area. */
	final centered:Bool;
}

/** Complete responsive geometry for one normal play frame. */
typedef HudLayout = {
	/** True when the viewport needs smaller icons and tighter spacing. */
	final compact:Bool;

	/** Current localized objective in the upper-left corner. */
	final objective:HudRectangle;

	/** Optional developer metrics below all normal top-left regions. */
	final diagnostics:HudRectangle;

	/** Three player-health glyphs in the upper-right corner. */
	final health:HudRectangle;

	/** Reserved equipped-item glyph immediately before player health. */
	final equipment:HudRectangle;

	/** Enemy danger notice in free space or below the top status row. */
	final alert:HudRectangle;

	/** One contextual action or short feedback notice above the hotbar. */
	final action:HudRectangle;

	/** Ten breath indicators above the action notice. */
	final breath:HudRectangle;

	/** Message about a problem in the level, between the crosshair and the breath row. */
	final problem:HudRectangle;

	/** Small sign below the goal that stays while the rules of the level are stopped. */
	final stoppedSign:HudRectangle;

	/** Crosshair plus its shape-based target ring at the viewport center. */
	final crosshair:HudRectangle;

	/** Bounded inventory row along the lower edge. */
	final hotbar:HudRectangle;

	/** Square picture left of the hotbar while the player runs or flies. */
	final movementMark:HudRectangle;

	/** Pixel size of one hotbar slot. */
	final slotSize:Int;

	/** Gap between adjacent hotbar slots. */
	final slotGap:Int;

	/** Pixel size of one health glyph. */
	final heartSize:Int;

	/** Horizontal gap between adjacent health glyphs. */
	final heartGap:Int;

	/** Pixel size of the reviewed crosshair glyph. */
	final crosshairSize:Int;
}

/** Responsive geometry for one replacement panel. */
typedef HudModalLayout = {
	/** Blocking conversation panel. */
	final conversation:HudRectangle;

	/** Portrait inside the conversation panel. */
	final conversationPortrait:HudRectangle;

	/** Wrapped dialogue body above the conversation help. */
	final conversationText:HudRectangle;

	/** Localized conversation controls along the panel's lower edge. */
	final conversationHelp:HudRectangle;

	/** Pause or journal panel selected by the caller's state. */
	final pause:HudRectangle;

	/** Top of the first of the two buttons on the pause panel. */
	final pauseButtonsTop:Int;

	/** Defeat and recovery panel. */
	final defeat:HudRectangle;
}

/**
 * Width and height of the running and flying mark in every window.
 *
 * The picture has 24 drawn dots in each direction. Two screen pixels for each dot keep
 * its edges sharp, and the square also fits the row of the compact hotbar.
 */
private inline final MOVEMENT_MARK_SIZE = 48;

/** One mutually exclusive full-screen HUD presentation state. */
enum HudReplacementState {
	/** Draw the ordinary play interface. */
	NormalHud;

	/** Replace ordinary play with the active conversation. */
	ConversationHud;

	/** Replace ordinary play with the pause or journal panel. */
	PausedHud;

	/** Replace every other panel with the recovery prompt. */
	DefeatedHud;
}

/** Shape selected for one breath position without relying on color. */
enum HudBreathGlyph {
	/** A filled circle represents remaining breath. */
	FilledBreath;

	/** An outlined square represents depleted breath. */
	DepletedBreath;
}

/**
 * Fit one play interface to the current supported window.
 *
 * The application admits 800 by 450 as its minimum. The inventory supplies
 * its exact slot count so the layout cannot drift from the gameplay hotbar.
 */
function hudLayout(screenWidth:Int, screenHeight:Int, hotbarSlots:Int):HudLayout {
	final width = screenWidth < 800 ? 800 : screenWidth;
	final height = screenHeight < 450 ? 450 : screenHeight;
	final slots = hotbarSlots < 1 ? 1 : hotbarSlots;
	final compact = width < 900 || height < 600;
	final margin = compact ? 12 : 18;
	final slotSize = compact ? 48 : 64;
	final slotGap = compact ? 3 : 4;
	final hotbarWidth = slots * slotSize + (slots - 1) * slotGap;
	final hotbarX = Std.int((width - hotbarWidth) / 2);
	final hotbarY = height - slotSize - (compact ? 12 : 24);
	final actionWidth = compact ? 260 : 320;
	final actionHeight = compact ? 36 : 42;
	final actionY = hotbarY - actionHeight - (compact ? 10 : 14);
	final heartSize = compact ? 34 : 42;
	final heartGap = compact ? 5 : 8;
	final healthWidth = 3 * heartSize + 2 * heartGap;
	final health = rectangle(width - margin - healthWidth, margin, healthWidth, heartSize);
	final equipmentSize = compact ? 34 : 42;
	final equipment = rectangle(health.x - equipmentSize - 10, margin, equipmentSize, equipmentSize);
	final objectiveWidth = compact ? 300 : 390;
	final objectiveHeight = compact ? 58 : 68;
	final objective = rectangle(margin, margin, objectiveWidth, objectiveHeight);
	final alertWidth = compact ? 280 : 340;
	final alertHeight = compact ? 34 : 38;
	final freeLeft = objective.x + objective.width + 8;
	final freeRight = equipment.x - 8;
	final freeWidth = freeRight - freeLeft;
	final alertFitsTop = freeWidth >= alertWidth;
	final topStatusBottom = maximum(objective.y + objective.height, maximum(health.y + health.height, equipment.y + equipment.height));
	final alertX = alertFitsTop ? freeLeft + Std.int((freeWidth - alertWidth) / 2) : Std.int((width - alertWidth) / 2);
	final alertY = alertFitsTop ? margin : topStatusBottom + 8;
	final alert = rectangle(alertX, alertY, alertWidth, alertHeight);
	final signY = maximum(objective.y + objective.height, alert.y + alert.height) + 8;
	final signHeight = compact ? 48 : 52;
	final diagnosticsY = signY + signHeight + 8;
	final crosshairSize = compact ? 20 : 24;
	final crosshairRingSize = crosshairSize + 6;
	final breathWidth = 10 * 18 - 4;
	final breathCenterY = actionY - (compact ? 14 : 18);
	final problemWidth = compact ? 460 : 620;
	final problemHeight = compact ? 62 : 78;
	return {
		compact: compact,
		objective: objective,
		diagnostics: rectangle(margin, diagnosticsY, objectiveWidth, compact ? 54 : 60),
		health: health,
		equipment: equipment,
		alert: alert,
		action: rectangle(Std.int((width - actionWidth) / 2), actionY, actionWidth, actionHeight),
		breath: rectangle(Std.int((width - breathWidth) / 2), breathCenterY - 6, breathWidth, 12),
		problem: rectangle(Std.int((width - problemWidth) / 2), breathCenterY - 14 - problemHeight, problemWidth, problemHeight),
		stoppedSign: rectangle(margin, signY, objectiveWidth, signHeight),
		crosshair: rectangle(Std.int((width - crosshairRingSize) / 2), Std.int((height - crosshairRingSize) / 2), crosshairRingSize, crosshairRingSize),
		hotbar: rectangle(hotbarX, hotbarY, hotbarWidth, slotSize),
		movementMark: rectangle(hotbarX - 10 - MOVEMENT_MARK_SIZE, hotbarY + Std.int((slotSize - MOVEMENT_MARK_SIZE) / 2), MOVEMENT_MARK_SIZE,
			MOVEMENT_MARK_SIZE),
		slotSize: slotSize,
		slotGap: slotGap,
		heartSize: heartSize,
		heartGap: heartGap,
		crosshairSize: crosshairSize
	};
}

/** Fit conversation, pause, journal, and defeat panels to one supported window. */
function hudModalLayout(screenWidth:Int, screenHeight:Int, hasJournal:Bool):HudModalLayout {
	final width = screenWidth < 800 ? 800 : screenWidth;
	final height = screenHeight < 450 ? 450 : screenHeight;
	final compact = width < 900 || height < 600;
	final conversationMargin = compact ? 18 : 48;
	final conversationHeight = compact ? 210 : 184;
	final conversation = rectangle(conversationMargin, height - conversationHeight - 34, width - conversationMargin * 2, conversationHeight);
	final portraitSize = conversation.height - 34;
	final portrait = rectangle(conversation.x + 16, conversation.y + 16, portraitSize, portraitSize);
	final help = rectangle(portrait.x
		+ portrait.width
		+ 20, conversation.y
		+ conversation.height
		- 36,
		conversation.x
		+ conversation.width
		- 16
		- (portrait.x + portrait.width + 20), 18);
	final textX = portrait.x + portrait.width + 20;
	final textRight = conversation.x + conversation.width - 92;
	final textY = conversation.y + 52;
	final text = rectangle(textX, textY, textRight - textX, help.y - 8 - textY);
	final pauseDesiredWidth = hasJournal ? 660 : 440;
	final pauseWidth = pauseDesiredWidth < width - 24 ? pauseDesiredWidth : width - 24;
	final pauseButtonsOffset = hasJournal ? 180 : 78;
	final pauseHeight = pauseButtonsOffset + TWO_CHOICE_BUTTONS_HEIGHT + 48;
	// A small window moves the panel up, so that the control help below it stays free.
	final pauseLowest = height - PAUSE_CONTROLS_HEIGHT - 6 - pauseHeight;
	final pauseCentered = Std.int((height - pauseHeight) / 2);
	final pause = rectangle(Std.int((width - pauseWidth) / 2), pauseCentered < pauseLowest ? pauseCentered : pauseLowest, pauseWidth, pauseHeight);
	final defeatWidth = width - 24 < 500 ? width - 24 : 500;
	return {
		conversation: conversation,
		conversationPortrait: portrait,
		conversationText: text,
		conversationHelp: help,
		pause: pause,
		pauseButtonsTop: pause.y + pauseButtonsOffset,
		defeat: rectangle(Std.int((width - defeatWidth) / 2), Std.int((height - 148) / 2), defeatWidth, 148)
	};
}

/**
 * Choose the only replacement state that may draw for one frame.
 *
 * Pause has priority because it stops the game and shows the button that goes on. A
 * hidden button would leave the player unable to continue. A defeat then covers the
 * conversation and the normal play interface.
 */
function hudReplacementState(defeated:Bool, paused:Bool, conversationVisible:Bool):HudReplacementState {
	if (paused)
		return PausedHud;
	if (defeated)
		return DefeatedHud;
	if (conversationVisible)
		return ConversationHud;
	return NormalHud;
}

/** Select one breath shape from the bounded count computed by gameplay. */
function hudBreathGlyph(index:Int, filledCount:Int):HudBreathGlyph
	return index >= 0 && index < filledCount ? FilledBreath : DepletedBreath;

/** Return how many lines one box can show. */
function hudTextLineLimit(box:HudTextBox):Int
	return Std.int(box.height / box.lineHeight);

/** Place the level name on the goal panel, beside the marker. */
function hudLevelTitleText(layout:HudLayout):HudTextBox
	return textLine(layout.objective.x + 56, layout.objective.y + 8, layout.objective.width - 64, layout.compact ? 12 : 14);

/** Place the two lines of the goal below the level name. */
function hudObjectiveText(layout:HudLayout):HudTextBox {
	final panel = layout.objective;
	return textBox(panel.x + 56, panel.y + 27, panel.width - 64, panel.height - 28, layout.compact ? 13 : 14, layout.compact ? 15 : 17, false);
}

/** Place a message in the middle of its panel. */
function hudNoticeText(panel:HudRectangle, size:Int):HudTextBox
	return textBox(panel.x + 12, panel.y + 2, panel.width - 24, panel.height - 4, size, size + 2, true);

/** Place the title of the found note on the pause panel. */
function hudJournalTitleText(panel:HudRectangle):HudTextBox
	return textLine(panel.x + 30, panel.y + 68, panel.width - 60, 18);

/** Place the found note between its title and the pause help. */
function hudJournalBodyText(panel:HudRectangle):HudTextBox
	return textBox(panel.x + 30, panel.y + 104, panel.width - 60, 66, 16, 22, false);

/** Place the line that says if sound is on below the pause title. */
function hudSoundText(panel:HudRectangle):HudTextBox
	return textLine(panel.x + 30, panel.y + 46, panel.width - 60, 16);

/** Height of the strip along the lower edge that shows the control help in Pause. */
inline final PAUSE_CONTROLS_HEIGHT:Int = 80;

/** Place the line that says how to fly above the other controls of that strip. */
function hudFlightControlsText(width:Int, height:Int):HudTextBox
	return textBox(18, height - 75, width - 36, 16, 13, 16, true);

/** Place the help for the buttons on the lower edge of the pause panel. */
function hudPauseHelpText(panel:HudRectangle):HudTextBox
	return textLine(panel.x + 30, panel.y + panel.height - 34, panel.width - 60, 16);

/** Place the first line of the defeat panel. */
function hudDefeatTitleText(panel:HudRectangle):HudTextBox
	return textLine(panel.x + 28, panel.y + 32, panel.width - 56, 24);

/** Place the way back on the defeat panel. */
function hudDefeatHelpText(panel:HudRectangle):HudTextBox
	return textLine(panel.x + 28, panel.y + 84, panel.width - 56, 18);

/** Place the name of the speaker above the spoken text. */
function hudSpeakerText(layout:HudModalLayout):HudTextBox
	return textLine(layout.conversationText.x, layout.conversation.y + 18, layout.conversationText.width, 20);

/** Place the spoken text. A long line of dialogue uses the smaller letters. */
function hudDialogueText(layout:HudModalLayout, small:Bool):HudTextBox {
	final area = layout.conversationText;
	return textBox(area.x, area.y, area.width, area.height, small ? 16 : 18, small ? 22 : 25, false);
}

/** Place the control help of a conversation. */
function hudConversationHelpText(layout:HudModalLayout):HudTextBox
	return textLine(layout.conversationHelp.x, layout.conversationHelp.y, layout.conversationHelp.width, 14);

/**
 * Estimate from the number of letters if a text fits.
 *
 * Eval has no font, so this is only an early check for a text that is much too
 * long. `UiTextFitProbe` measures the same texts with the real font.
 */
function hudWrappedTextFits(value:String, maximumCharacters:Int, maximumLines:Int):Bool {
	if (maximumCharacters < 1 || maximumLines < 1)
		return value.length == 0;
	var lineLength = 0;
	var lineCount = 0;
	var wordLength = 0;
	var index = 0;
	while (index <= value.length) {
		if (index < value.length && value.charCodeAt(index) != 32) {
			wordLength++;
		} else if (wordLength > 0) {
			if (wordLength > maximumCharacters)
				return false;
			final candidateLength = lineLength == 0 ? wordLength : lineLength + 1 + wordLength;
			if (lineLength > 0 && candidateLength > maximumCharacters) {
				lineCount++;
				if (lineCount >= maximumLines)
					return false;
				lineLength = wordLength;
			} else {
				lineLength = candidateLength;
			}
			wordLength = 0;
		}
		index++;
	}
	return true;
}

/** True when two positive rectangles cover any common pixel area. */
function hudRectanglesOverlap(left:HudRectangle, right:HudRectangle):Bool
	return left.x < right.x + right.width && right.x < left.x + left.width && left.y < right.y + right.height && right.y < left.y + left.height;

/** Return the larger of two integer pixel positions. */
private inline function maximum(left:Int, right:Int):Int
	return left > right ? left : right;

/** Build the box of one line. */
private function textLine(x:Int, y:Int, width:Int, size:Int):HudTextBox
	return textBox(x, y, width, size + 2, size, size + 2, false);

/** Build one text box. */
function textBox(x:Int, y:Int, width:Int, height:Int, size:Int, lineHeight:Int, centered:Bool):HudTextBox
	return {
		x: x,
		y: y,
		width: width,
		height: height,
		size: size,
		lineHeight: lineHeight,
		centered: centered
	};

/** Construct one immutable pixel rectangle after its dimensions are known. */
private inline function rectangle(x:Int, y:Int, width:Int, height:Int):HudRectangle
	return {
		x: x,
		y: y,
		width: width,
		height: height
	};
