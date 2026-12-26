package caxecraft.app;

import caxecraft.app.ChoiceButton.TWO_CHOICE_BUTTONS_HEIGHT;
import caxecraft.app.HudLayout.HudRectangle;
import caxecraft.app.HudLayout.HudTextBox;
import caxecraft.app.HudLayout.textBox;
import caxecraft.localization.UiTypes.UiMessage;

/**
	The two buttons of Pause, and the questions that come before a loss.

	Pause offers to go on or to go to the menu. A question comes only when the next step
	would throw something away. Pause and all questions obey one rule: there are two
	buttons, the first one is always the safe one and is chosen first, and Escape means the
	safe one. So a child who presses a key too often loses nothing.

	`PauseMenu` turns the input of one frame into one answer. The application carries the
	answer out. This module knows no window, so the tests use the same rules as the game.
**/
/** What closing the game throws away. */
enum ClosingLoss {
	/** The Adventure is not saved, so it begins again. */
	LosesAdventure;

	/** Something was built, and play saves no building. */
	LosesBuilding;

	/** An untouched Creative level looks the same next time. */
	LosesNothing;
}

/** One question. Each has a safe answer and one that goes on. */
enum PlayQuestion {
	/** The player asked for the menu in the Adventure. */
	LeaveLevel;

	/** The player pressed the letter that closes the game. */
	CloseGame(loss:ClosingLoss);

	/** A new Adventure would replace the level that holds the building. */
	EraseBuilding;
}

/** What the application must do now. */
enum PauseAnswer {
	/** Nothing was decided in this frame. */
	NoAnswer;

	/** Go on with the game, or stay on the menu screen where the question appeared. */
	KeepPlaying;

	/** Show the title screen. */
	GoToMenu;

	/** End the program. */
	CloseTheGame;

	/** Go back to Creative with the building. */
	KeepBuilding;

	/** Start the chosen Adventure. */
	EraseAndStart;
}

/** The input of one frame. A press is true in one frame only, so a held button never answers. */
typedef PauseMenuInput = {
	/** Choose the other button. */
	final next:Bool;

	/** Press the chosen button. */
	final confirm:Bool;

	/** Escape, Start, or the button for back: always the safe answer. */
	final cancel:Bool;

	/** Button under the pointer, or minus one. */
	final pointer:Int;

	/** Only a moving pointer chooses, so a resting mouse takes nothing from the keyboard. */
	final pointerMoved:Bool;

	final pointerPressed:Bool;

	/** Mode of the game behind the menu. Only an Adventure loses something at the menu button. */
	final mode:GameMode;

	/** Time of this frame in seconds. */
	final elapsed:Float;
}

/** What the picture needs to know about the menu. */
typedef PauseMenuView = {
	/** The open question, or null while only the two buttons of Pause show. */
	final question:Null<PlayQuestion>;

	/** True when the second button is the chosen one. */
	final otherChosen:Bool;

	/** False while the second button still waits; it is dimmed then. */
	final otherReady:Bool;
}

/** Place of a question, its words, and its two buttons. */
typedef QuestionLayout = {
	final panel:HudRectangle;

	/** Room for the question. */
	final words:HudTextBox;

	/** Top of the first button; `ChoiceButton` places both. */
	final buttonsTop:Int;
}

/** What the two buttons say: the safe one first. */
typedef PauseButtonWords = {
	final safe:UiMessage;
	final other:UiMessage;
}

/**
	Seconds before the answer that loses something works.

	The second click of a double click on the menu button would otherwise land on it. Frame
	time and not a clock measures it, so a recorded journey always gives the same result.
**/
inline final ANSWER_WAIT_SECONDS:Float = 0.4;

/**
	Remembers which question is open and which button is chosen.

	It is a class with one owner, because the choice lives longer than one frame. It holds no
	level and no player. An answer can therefore change nothing by itself.
**/
final class PauseMenu {
	var asked:Null<PlayQuestion> = null;
	var otherChosen:Bool = false;
	var openSeconds:Float = 0.0;

	public function new() {}

	/** Forget the question, and choose the safe button again. */
	public function open():Void {
		asked = null;
		otherChosen = false;
		openSeconds = 0.0;
	}

	/** Ask one question. The safe answer is chosen first. */
	public function ask(question:PlayQuestion):Void {
		open();
		asked = question;
	}

	/** Return the open question, or null. */
	public inline function question():Null<PlayQuestion>
		return asked;

	/** Return the facts for the picture of this frame. */
	public function view():PauseMenuView
		return {question: asked, otherChosen: otherChosen, otherReady: otherIsReady()};

	/** Use the input of one frame while Pause or a question is on the screen. */
	public function advance(input:PauseMenuInput):PauseAnswer {
		openSeconds += input.elapsed;
		if (input.next)
			otherChosen = !otherChosen;
		if (input.pointer >= 0 && (input.pointerMoved || input.pointerPressed))
			otherChosen = input.pointer == 1;
		final pressed = input.confirm || (input.pointerPressed && input.pointer >= 0);
		if (!input.cancel && !pressed)
			return NoAnswer;
		final safe = input.cancel || !otherChosen;
		if (!safe && !otherIsReady())
			return NoAnswer;
		final question = asked;
		open();
		if (question == null) {
			if (safe)
				return KeepPlaying;
			if (input.mode != GameMode.Adventure)
				return GoToMenu;
			ask(LeaveLevel);
			return NoAnswer;
		}
		return switch question {
			case LeaveLevel: safe ? KeepPlaying : GoToMenu;
			case CloseGame(_): safe ? KeepPlaying : CloseTheGame;
			case EraseBuilding: safe ? KeepBuilding : EraseAndStart;
		};
	}

	/** The buttons of Pause lose nothing by themselves; the answers of a question wait. */
	inline function otherIsReady():Bool
		return asked == null || openSeconds >= ANSWER_WAIT_SECONDS;
}

/**
	Decides if the changed blocks of the level would be lost without a warning.

	`GameSession.playerChangedBlocks` says if the player changed any. This owner adds only
	what the player already knows: after the Adventure said that its level starts again, the
	menu asks nothing more, until the player goes back into that level in Creative.
**/
final class UnsavedBuilding {
	var lossAccepted:Bool = false;

	public function new() {}

	/** The player was told that this level starts again, and went on. */
	public function acceptLoss():Void
		lossAccepted = true;

	/** The player is in a level again, a new one or the same, so its blocks count. */
	public function playBegan():Void
		lossAccepted = false;

	/** True when a new start needs a question first. */
	public inline function wouldBeLost(blocksChanged:Bool):Bool
		return blocksChanged && !lossAccepted;
}

/**
	Return the question that comes before the game closes, or null to close at once.

	During play the letter always asks, because a child can hit it by accident. On a menu
	screen it asks only if a building would be lost.
**/
function closingQuestion(playing:Bool, mode:GameMode, losesBuilding:Bool):Null<PlayQuestion> {
	if (playing && mode == GameMode.Adventure)
		return CloseGame(LosesAdventure);
	if (losesBuilding)
		return CloseGame(LosesBuilding);
	return playing ? CloseGame(LosesNothing) : null;
}

/** Return the words of the question. */
function questionMessage(question:PlayQuestion):UiMessage
	return switch question {
		case LeaveLevel: UiMessage.QuestionLeaveLevel;
		case CloseGame(loss):
			switch loss {
				case LosesAdventure: UiMessage.QuestionCloseAdventure;
				case LosesBuilding: UiMessage.QuestionCloseBuilding;
				case LosesNothing: UiMessage.QuestionClose;
			};
		case EraseBuilding: UiMessage.QuestionEraseBuilding;
	};

/** Return the words of both buttons. Each says what it does, also for a child who skips the question. */
function pauseButtonWords(question:Null<PlayQuestion>):PauseButtonWords {
	if (question == null)
		return {safe: UiMessage.AnswerKeepPlaying, other: UiMessage.AnswerGoToMenu};
	return switch question {
		case LeaveLevel: {safe: UiMessage.AnswerKeepPlaying, other: UiMessage.AnswerGoToMenu};
		case CloseGame(loss): {
				safe: loss.match(LosesBuilding) ? UiMessage.AnswerKeepBuilding : UiMessage.AnswerKeepPlaying,
				other: UiMessage.AnswerCloseGame
			};
		case EraseBuilding: {safe: UiMessage.AnswerKeepBuilding, other: UiMessage.AnswerEraseAndStart};
	};
}

/** Stable name of the open question for recordings and live agents. */
function questionName(question:Null<PlayQuestion>):String {
	if (question == null)
		return "none";
	return switch question {
		case LeaveLevel: "leave-level";
		case CloseGame(_): "close-game";
		case EraseBuilding: "erase-building";
	};
}

/** Place one question in the middle of the window. */
function questionLayout(screenWidth:Int, screenHeight:Int):QuestionLayout {
	final width = 520;
	final wordsHeight = 78;
	final height = 24 + wordsHeight + 16 + TWO_CHOICE_BUTTONS_HEIGHT + 24;
	final left = Std.int((screenWidth - width) / 2);
	final top = Std.int((screenHeight - height) / 2);
	return {
		panel: {
			x: left,
			y: top,
			width: width,
			height: height
		},
		words: textBox(left + 30, top + 24, width - 60, wordsHeight, 20, 26, true),
		buttonsTop: top + 24 + wordsHeight + 16
	};
}
