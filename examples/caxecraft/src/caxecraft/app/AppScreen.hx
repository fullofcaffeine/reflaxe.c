package caxecraft.app;

/**
 * The current top-level screen of the small playable application.
 *
 * This closed enum replaces loosely related Boolean values for title, pause,
 * editor, and pointer capture. Each variant describes one complete valid state:
 * the title, campaign-selection, pause, and editor screens stop simulation,
 * while playing advances simulation and captures the pointer. Editor releases
 * the gameplay pointer; its Build workspace can temporarily capture a separate
 * first-person editing pointer and releases it before a screen transition.
 * Keeping the top-level rules here makes impossible simulation combinations
 * unrepresentable and keeps gameplay pointer effects at the application edge.
 *
 * Loading is a real one-frame boundary between an authored campaign exit and
 * the checked level publication on the next outer frame. It pauses simulation
 * and releases the pointer without pretending that synchronous loading has a
 * measurable progress value. Settings and exit variants still belong here only
 * when their screens exist.
 *
 * MyWorlds lists the worlds that this player made. It is the only door to the
 * editor, so every editor session begins with a world that the player owns.
 */
enum AppScreen {
	Title;
	CampaignSelect;
	Playing;
	Paused;
	Loading;
	MyWorlds;
	Editor;
	EditorTestPlay;
}

/** Cursor effect requested by a device-neutral screen transition. */
enum AppPointerDirective {
	PreservePointer;
	CapturePointer;
	ReleasePointer;
}

/** Inputs that can pause or recapture ordinary play during one frame. */
typedef PlayScreenFrameInput = {
	final screen:AppScreen;
	final focused:Bool;
	final playerDefeated:Bool;
	final pausePressed:Bool;

	/** The player chose to go on, or a recorded journey asked for it. */
	final resumeRequested:Bool;

	/** A question opened during play, so the world must stop as after a lost focus. */
	final questionOpened:Bool;
}

/** Screen and lifecycle effects produced by one ordinary-play input sample. */
typedef PlayScreenFrameOutcome = {
	final screen:AppScreen;
	final pointer:AppPointerDirective;
	final resetSimulationClock:Bool;
	final resetMotion:Bool;
	final clearQueuedJump:Bool;
	final recapturedThisFrame:Bool;
}

/** Choose the first valid screen without depending on a windowing library. */
function initialScreen(showTitle:Bool):AppScreen {
	if (showTitle)
		return Title;
	return Playing;
}

/** Report whether presentation should draw the title instead of the world. */
function showsTitle(screen:AppScreen):Bool {
	return switch screen {
		case Title: true;
		case CampaignSelect: false;
		case Playing: false;
		case Paused: false;
		case Loading: false;
		case MyWorlds: false;
		case Editor: false;
		case EditorTestPlay: false;
	};
}

/** Report whether Adventure is presenting its runtime-loaded campaign. */
function showsCampaignSelection(screen:AppScreen):Bool {
	return switch screen {
		case CampaignSelect: true;
		case Title | Playing | Paused | Loading | MyWorlds | Editor | EditorTestPlay: false;
	};
}

/** Report whether a real campaign handoff owns this presentation frame. */
function showsLoading(screen:AppScreen):Bool {
	return switch screen {
		case Loading: true;
		case Title | CampaignSelect | Playing | Paused | MyWorlds | Editor | EditorTestPlay: false;
	};
}

/** Report whether the visual editor, rather than the game world, owns the frame. */
function showsEditor(screen:AppScreen):Bool {
	return switch screen {
		case Title: false;
		case CampaignSelect: false;
		case Playing: false;
		case Paused: false;
		case Loading: false;
		case MyWorlds: false;
		case Editor: true;
		case EditorTestPlay: false;
	};
}

/**
	Decide if the sound key turns sound on or off in this frame.

	The editor accepts typed text, so M is a letter there. My Worlds is a plain list,
	so M works there.
**/
function togglesSound(screen:AppScreen, focused:Bool, keyPressed:Bool):Bool
	return focused && keyPressed && !showsEditor(screen);

/** Report whether the player's own world list owns the frame. */
function showsMyWorlds(screen:AppScreen):Bool
	return screen == MyWorlds;

/**
 * Report whether the quit letter asks to close the game on this screen.
 *
 * A child types names in the editor, and Test Play returns to unsaved work.
 * The letter Q must not end the game there; the window button asks first. It also
 * does nothing for the moment in which the next level opens.
 */
function quitKeyCloses(screen:AppScreen):Bool {
	return switch screen {
		case Title | CampaignSelect | Playing | Paused: true;
		case Loading | MyWorlds | Editor | EditorTestPlay: false;
	};
}

/** Report whether player input may control the simulated world. */
function isPlaying(screen:AppScreen):Bool {
	return switch screen {
		case Title: false;
		case CampaignSelect: false;
		case Playing: true;
		case Paused: false;
		case Loading: false;
		case MyWorlds: false;
		case Editor: false;
		case EditorTestPlay: true;
	};
}

/** Report whether the operating-system pointer belongs to camera control. */
function capturesPointer(screen:AppScreen):Bool {
	return switch screen {
		case Title: false;
		case CampaignSelect: false;
		case Playing: true;
		case Paused: false;
		case Loading: false;
		case MyWorlds: false;
		case Editor: false;
		case EditorTestPlay: true;
	};
}

/** Report whether fixed gameplay ticks must stop while frames may still draw. */
function pausesSimulation(screen:AppScreen):Bool {
	return switch screen {
		case Title: true;
		case CampaignSelect: true;
		case Playing: false;
		case Paused: true;
		case Loading: true;
		case MyWorlds: true;
		case Editor: true;
		case EditorTestPlay: false;
	};
}

/** Admit authored campaign exits only from the normal playing owner. */
function acceptsCampaignExit(screen:AppScreen):Bool
	return screen == Playing;

/** Stop native editor Test Play before effects after Escape or focus loss. */
function stopsEditorTestPlay(screen:AppScreen, focused:Bool, pausePressed:Bool):Bool
	return screen == EditorTestPlay && (!focused || pausePressed);

/**
 * Tell whether an impossible level state may close the game.
 *
 * The engine cannot go on with a level whose own facts disagree. Outside the
 * editor the game closes, and the progress and buildings of this run are lost,
 * because no save of a run exists yet. In the editor an open world would be
 * lost: Test Play stops instead and returns to the draft, and the level that
 * waits behind the editor does not matter there.
 */
function levelFaultClosesGame(screen:AppScreen):Bool {
	return switch screen {
		case Title | CampaignSelect | Playing | Paused | Loading: true;
		case MyWorlds | Editor | EditorTestPlay: false;
	};
}

/** Start play from the title; repeated or misplaced requests change nothing. */
function startPlaying(screen:AppScreen):AppScreen {
	return switch screen {
		case Title: Playing;
		case CampaignSelect: CampaignSelect;
		case Playing: Playing;
		case Paused: Paused;
		case Loading: Loading;
		case MyWorlds: MyWorlds;
		case Editor: Editor;
		case EditorTestPlay: EditorTestPlay;
	};
}

/** Open the campaign picker only from the title's Adventure choice. */
function openCampaignSelection(screen:AppScreen):AppScreen {
	return switch screen {
		case Title: CampaignSelect;
		case CampaignSelect: CampaignSelect;
		case Playing: Playing;
		case Paused: Paused;
		case Loading: Loading;
		case MyWorlds: MyWorlds;
		case Editor: Editor;
		case EditorTestPlay: EditorTestPlay;
	};
}

/** Launch the selected runtime campaign; other screens ignore the request. */
function startSelectedCampaign(screen:AppScreen):AppScreen {
	return switch screen {
		case CampaignSelect: Playing;
		case Title: Title;
		case Playing: Playing;
		case Paused: Paused;
		case Loading: Loading;
		case MyWorlds: MyWorlds;
		case Editor: Editor;
		case EditorTestPlay: EditorTestPlay;
	};
}

/** Cancel campaign selection without starting or mutating gameplay. */
function closeCampaignSelection(screen:AppScreen):AppScreen {
	return switch screen {
		case CampaignSelect: Title;
		case Title: Title;
		case Playing: Playing;
		case Paused: Paused;
		case Loading: Loading;
		case MyWorlds: MyWorlds;
		case Editor: Editor;
		case EditorTestPlay: EditorTestPlay;
	};
}

/** Pause active play after focus leaves the game window. */
function loseFocus(screen:AppScreen):AppScreen {
	return switch screen {
		case Title: Title;
		case CampaignSelect: CampaignSelect;
		case Playing: Paused;
		case Paused: Paused;
		case Loading: Loading;
		case MyWorlds: MyWorlds;
		case Editor: Editor;
		case EditorTestPlay: EditorTestPlay;
	};
}

/** Toggle between active play and pause without bypassing the title. */
function togglePause(screen:AppScreen):AppScreen {
	return switch screen {
		case Title: Title;
		case CampaignSelect: CampaignSelect;
		case Playing: Paused;
		case Paused: Playing;
		case Loading: Loading;
		case MyWorlds: MyWorlds;
		case Editor: Editor;
		case EditorTestPlay: EditorTestPlay;
	};
}

/**
 * Go from pause to the title.
 *
 * The level stays loaded, so Creative goes on with it. An Adventure starts again from
 * the menu; `PauseMenu` asks the player before the caller uses this step.
 */
function leavePausedLevel(screen:AppScreen):AppScreen {
	return switch screen {
		case Paused: Title;
		case Title: Title;
		case CampaignSelect: CampaignSelect;
		case Playing: Playing;
		case Loading: Loading;
		case MyWorlds: MyWorlds;
		case Editor: Editor;
		case EditorTestPlay: EditorTestPlay;
	};
}

/** Resume a paused game when the player explicitly recaptures the pointer. */
function recapture(screen:AppScreen):AppScreen {
	return switch screen {
		case Title: Title;
		case CampaignSelect: CampaignSelect;
		case Playing: Playing;
		case Paused: Playing;
		case Loading: Loading;
		case MyWorlds: MyWorlds;
		case Editor: Editor;
		case EditorTestPlay: EditorTestPlay;
	};
}

/**
 * Apply focus loss, pause, and recapture in their observable frame order.
 *
 * Editor Test Play has a separate stop barrier and is intentionally excluded.
 * The returned directives let the native application perform cursor and timing
 * effects without duplicating semantic screen branches in its main loop.
 */
function advancePlayScreenFrame(input:PlayScreenFrameInput):PlayScreenFrameOutcome {
	var screen = input.screen;
	var pointer = AppPointerDirective.PreservePointer;
	var resetClock = false;
	var resetMotion = false;
	var clearJump = false;
	var recapturedThisFrame = false;
	if ((!input.focused || input.questionOpened) && screen == AppScreen.Playing) {
		screen = loseFocus(screen);
		clearJump = true;
		resetClock = true;
		resetMotion = true;
		pointer = AppPointerDirective.ReleasePointer;
	}
	final ordinaryPlayScreen = screen == AppScreen.Playing || screen == AppScreen.Paused;
	// A question that opens in this frame wins, or Escape would go on behind it at once.
	if (ordinaryPlayScreen && input.focused && !input.playerDefeated && input.pausePressed && !input.questionOpened) {
		screen = togglePause(screen);
		resetClock = true;
		resetMotion = true;
		if (pausesSimulation(screen))
			clearJump = true;
		pointer = capturesPointer(screen) ? AppPointerDirective.CapturePointer : AppPointerDirective.ReleasePointer;
	}
	if ((screen == AppScreen.Playing || screen == AppScreen.Paused)
		&& input.focused
		&& pausesSimulation(screen)
		&& input.resumeRequested) {
		screen = recapture(screen);
		recapturedThisFrame = true;
		resetClock = true;
		resetMotion = true;
		pointer = AppPointerDirective.CapturePointer;
	}
	return {
		screen: screen,
		pointer: pointer,
		resetSimulationClock: resetClock,
		resetMotion: resetMotion,
		clearQueuedJump: clearJump,
		recapturedThisFrame: recapturedThisFrame
	};
}

/** Start a campaign handoff only from active play. */
function beginLoading(screen:AppScreen):AppScreen {
	return switch screen {
		case Playing: Loading;
		case Title: Title;
		case CampaignSelect: CampaignSelect;
		case Paused: Paused;
		case Loading: Loading;
		case MyWorlds: MyWorlds;
		case Editor: Editor;
		case EditorTestPlay: EditorTestPlay;
	};
}

/** Resume active play after either a successful or rejected handoff. */
function finishLoading(screen:AppScreen):AppScreen {
	return switch screen {
		case Loading: Playing;
		case Title: Title;
		case CampaignSelect: CampaignSelect;
		case Playing: Playing;
		case Paused: Paused;
		case MyWorlds: MyWorlds;
		case Editor: Editor;
		case EditorTestPlay: EditorTestPlay;
	};
}

/** Open the player's worlds from the title's third choice. */
function openMyWorlds(screen:AppScreen):AppScreen {
	return switch screen {
		case Title: MyWorlds;
		case CampaignSelect: CampaignSelect;
		case Playing: Playing;
		case Paused: Paused;
		case Loading: Loading;
		case MyWorlds: MyWorlds;
		case Editor: Editor;
		case EditorTestPlay: EditorTestPlay;
	};
}

/** Go back from the world list to the title. */
function closeMyWorlds(screen:AppScreen):AppScreen {
	return switch screen {
		case Title: Title;
		case CampaignSelect: CampaignSelect;
		case Playing: Playing;
		case Paused: Paused;
		case Loading: Loading;
		case MyWorlds: Title;
		case Editor: Editor;
		case EditorTestPlay: EditorTestPlay;
	};
}

/** Enter the editor only from the world list, after one world is open. */
function openEditor(screen:AppScreen):AppScreen {
	return switch screen {
		case Title: Title;
		case CampaignSelect: CampaignSelect;
		case Playing: Playing;
		case Paused: Paused;
		case Loading: Loading;
		case MyWorlds: Editor;
		case Editor: Editor;
		case EditorTestPlay: EditorTestPlay;
	};
}

/** Return from the editor to the list where the saved world appears. */
function closeEditor(screen:AppScreen):AppScreen {
	return switch screen {
		case Title: Title;
		case CampaignSelect: CampaignSelect;
		case Playing: Playing;
		case Paused: Paused;
		case Loading: Loading;
		case MyWorlds: MyWorlds;
		case Editor: MyWorlds;
		case EditorTestPlay: EditorTestPlay;
	};
}

/** Start real-engine Test Play only from the editor workspace. */
function beginEditorTestPlay(screen:AppScreen):AppScreen {
	return switch screen {
		case Editor: EditorTestPlay;
		case Title: Title;
		case CampaignSelect: CampaignSelect;
		case Playing: Playing;
		case Paused: Paused;
		case Loading: Loading;
		case MyWorlds: MyWorlds;
		case EditorTestPlay: EditorTestPlay;
	};
}

/** Stop Test Play and restore the editor workspace that started it. */
function finishEditorTestPlay(screen:AppScreen):AppScreen {
	return switch screen {
		case EditorTestPlay: Editor;
		case Title: Title;
		case CampaignSelect: CampaignSelect;
		case Playing: Playing;
		case Paused: Paused;
		case Loading: Loading;
		case MyWorlds: MyWorlds;
		case Editor: Editor;
	};
}
