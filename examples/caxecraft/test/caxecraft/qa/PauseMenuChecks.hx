package caxecraft.qa;

import caxecraft.app.AppScreen;
import caxecraft.app.AppScreen.advancePlayScreenFrame;
import caxecraft.app.ChoiceButton.TWO_CHOICE_BUTTONS_HEIGHT;
import caxecraft.app.ChoiceButton.choiceButton;
import caxecraft.app.ChoiceButton.choiceButtonAt;
import caxecraft.app.GameMode;
import caxecraft.app.HudLayout.hudModalLayout;
import caxecraft.app.HudLayout.PAUSE_CONTROLS_HEIGHT;
import caxecraft.app.HudLayout.hudFlightControlsText;
import caxecraft.app.HudLayout.hudPauseHelpText;
import caxecraft.app.HudLayout.hudReplacementState;
import caxecraft.app.PauseMenu;
import caxecraft.app.PauseMenu.PauseAnswer;
import caxecraft.app.PauseMenu.PauseMenuInput;
import caxecraft.app.PauseMenu.UnsavedBuilding;
import caxecraft.app.PauseMenu.closingQuestion;
import caxecraft.app.PauseMenu.questionLayout;

/**
	Protects the promise of Pause: no press by accident throws anything away.

	The checks use the same small rules as the game, on Eval and as native C. The numbers
	of the failures start at 60, after those of `AppScreenProbe`, which calls them.
**/
private inline final NEXT:Int = 1;

private inline final CONFIRM:Int = 2;
private inline final CANCEL:Int = 3;

/** Check buttons, questions, the short wait, and what counts as a loss. */
function checkPauseMenu():Int {
	final menu = new PauseMenu();
	// Pause: the safe button is first, and only the other one leaves Creative at once.
	if (press(menu, CONFIRM) != KeepPlaying || press(menu, CANCEL) != KeepPlaying)
		return 60;
	if (press(menu, NEXT) != NoAnswer || !menu.view().otherChosen || press(menu, CONFIRM) != GoToMenu || menu.view().otherChosen)
		return 61;
	// The Adventure asks first, and a fast second press does not answer.
	press(menu, NEXT, GameMode.Adventure);
	if (press(menu, CONFIRM, GameMode.Adventure) != NoAnswer || !isLeaveQuestion(menu) || menu.view().otherChosen)
		return 62;
	press(menu, NEXT, GameMode.Adventure);
	if (press(menu, CONFIRM, GameMode.Adventure) != NoAnswer || menu.view().otherReady || !isLeaveQuestion(menu))
		return 63;
	for (_ in 0...7)
		press(menu, 0, GameMode.Adventure);
	if (!menu.view().otherReady || press(menu, CONFIRM, GameMode.Adventure) != GoToMenu || menu.question() != null)
		return 64;
	if (!answersAreSafe(menu, LeaveLevel, KeepPlaying, GoToMenu)
		|| !answersAreSafe(menu, CloseGame(LosesAdventure), KeepPlaying, CloseTheGame)
		|| !answersAreSafe(menu, CloseGame(LosesBuilding), KeepPlaying, CloseTheGame)
		|| !answersAreSafe(menu, CloseGame(LosesNothing), KeepPlaying, CloseTheGame)
		|| !answersAreSafe(menu, EraseBuilding, KeepBuilding, EraseAndStart))
		return 65;
	// A double click on the menu button must not answer the question that it opened.
	menu.open();
	if (click(menu, 1) != NoAnswer || !isLeaveQuestion(menu) || click(menu, 1) != NoAnswer || !isLeaveQuestion(menu))
		return 67;
	// A resting mouse chooses nothing, and a click beside the buttons does nothing.
	menu.open();
	menu.advance(input(NEXT, GameMode.Creative));
	menu.advance(pointer(0, false));
	if (!menu.view().otherChosen || click(menu, -1) != NoAnswer)
		return 68;
	menu.advance(pointer(0, false, true));
	if (menu.view().otherChosen || click(menu, 0) != KeepPlaying)
		return 69;
	final loss = checkLoss();
	if (loss != 0)
		return loss;
	final screens = checkScreens();
	if (screens != 0)
		return screens;
	final small = checkPlaces(800, 450);
	return small != 0 ? small : checkPlaces(1280, 720);
}

/** The first press, Escape, and the button for back give the safe answer; the other one needs a choice and a wait. */
private function answersAreSafe(menu:PauseMenu, question:PlayQuestion, safe:PauseAnswer, other:PauseAnswer):Bool {
	menu.ask(question);
	if (press(menu, CONFIRM) != safe || menu.question() != null)
		return false;
	menu.ask(question);
	press(menu, NEXT);
	if (press(menu, CANCEL) != safe || menu.question() != null)
		return false;
	menu.ask(question);
	for (_ in 0...8)
		press(menu, 0);
	press(menu, NEXT);
	return press(menu, CONFIRM) == other && menu.question() == null;
}

/** A question about a building comes only when a building is really lost. */
private function checkLoss():Int {
	if (closingQuestion(false, GameMode.Creative, false) != null)
		return 70; // an untouched level asked
	if (!asksClosing(true, GameMode.Creative, false, LosesNothing) || !asksClosing(true, GameMode.Adventure, true, LosesAdventure))
		return 71;
	if (!asksClosing(false, GameMode.Creative, true, LosesBuilding) || !asksClosing(true, GameMode.Creative, true, LosesBuilding))
		return 72;
	final building = new UnsavedBuilding();
	if (building.wouldBeLost(false) || !building.wouldBeLost(true))
		return 73;
	// The Adventure already said that the level starts again, so one question is enough.
	building.acceptLoss();
	if (building.wouldBeLost(true))
		return 74;
	// Creative goes on in the same level, so the blocks count again.
	building.playBegan();
	return building.wouldBeLost(true) ? 0 : 75;
}

/** A question stops the world like a lost focus, and going on works after a defeat too. */
private function checkScreens():Int {
	final asked = playFrame(Playing, false, false, true, true);
	if (asked.screen != Paused || !asked.clearQueuedJump || asked.pointer != AppPointerDirective.ReleasePointer)
		return 76;
	// Escape or Start in the frame of Q must not let the game run behind the question.
	if (playFrame(Playing, true, false, true, false).screen != Paused)
		return 83;
	if (hudReplacementState(true, asked.screen == Paused, false) != PausedHud)
		return 81; // the defeat covered the buttons that go on
	final resumed = playFrame(Paused, false, true, false, true);
	if (resumed.screen != Playing || resumed.pointer != AppPointerDirective.CapturePointer)
		return 77;
	// The player is still defeated, so the panel that offers the return is there again.
	return hudReplacementState(true, resumed.screen == Paused, false) == DefeatedHud ? 0 : 82;
}

/** Both buttons fit, can be hit, and cover neither the note nor the help. */
private function checkPlaces(width:Int, height:Int):Int {
	for (hasJournal in [false, true]) {
		final modal = hudModalLayout(width, height, hasJournal);
		final help = hudPauseHelpText(modal.pause);
		if (modal.pauseButtonsTop + TWO_CHOICE_BUTTONS_HEIGHT > help.y
			|| help.y + help.height > modal.pause.y + modal.pause.height
			|| modal.pause.y < 0
			|| modal.pause.y + modal.pause.height > height - PAUSE_CONTROLS_HEIGHT
			|| hudFlightControlsText(width, height).y < height - PAUSE_CONTROLS_HEIGHT)
			return 78;
	}
	final layout = questionLayout(width, height);
	if (layout.panel.y < 0
		|| layout.words.y + layout.words.height > layout.buttonsTop
		|| layout.buttonsTop + TWO_CHOICE_BUTTONS_HEIGHT > layout.panel.y + layout.panel.height)
		return 79;
	for (index in 0...2) {
		final button = choiceButton(width, layout.buttonsTop, index);
		if (choiceButtonAt(width, layout.buttonsTop, 2, button.x + 1, button.y + 1) != index
			|| choiceButtonAt(width, layout.buttonsTop, 2, button.x + 1, button.y + button.height + 2) != -1)
			return 80;
	}
	return 0;
}

private function playFrame(screen:AppScreen, pause:Bool, resume:Bool, question:Bool, defeated:Bool):PlayScreenFrameOutcome
	return advancePlayScreenFrame({
		screen: screen,
		focused: true,
		playerDefeated: defeated,
		pausePressed: pause,
		resumeRequested: resume,
		questionOpened: question
	});

private function isLeaveQuestion(menu:PauseMenu):Bool {
	final question = menu.question();
	return question != null && question.match(LeaveLevel);
}

private function asksClosing(playing:Bool, mode:GameMode, losesBuilding:Bool, expected:ClosingLoss):Bool {
	final question = closingQuestion(playing, mode, losesBuilding);
	if (question == null)
		return false;
	return switch question {
		case CloseGame(loss): loss == expected;
		case LeaveLevel | EraseBuilding: false;
	};
}

/** Send one key for one frame of a twentieth of a second. */
private function press(menu:PauseMenu, key:Int, mode:GameMode = GameMode.Creative):PauseAnswer
	return menu.advance(input(key, mode));

private function click(menu:PauseMenu, button:Int):PauseAnswer
	return menu.advance(pointer(button, true));

private function input(key:Int, mode:GameMode):PauseMenuInput
	return {
		next: key == NEXT,
		confirm: key == CONFIRM,
		cancel: key == CANCEL,
		pointer: -1,
		pointerMoved: false,
		pointerPressed: false,
		mode: mode,
		elapsed: 0.05
	};

private function pointer(button:Int, pressed:Bool, moved:Bool = false):PauseMenuInput
	return {
		next: false,
		confirm: false,
		cancel: false,
		pointer: button,
		pointerMoved: moved,
		pointerPressed: pressed,
		mode: GameMode.Adventure,
		elapsed: 0.05
	};
