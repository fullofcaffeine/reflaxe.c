package caxecraft.qa;

import caxecraft.app.AppScreen;
import caxecraft.qa.PauseMenuChecks.checkPauseMenu;
import caxecraft.app.AppScreen.acceptsCampaignExit;
import caxecraft.app.AppScreen.beginLoading;
import caxecraft.app.AppScreen.beginEditorTestPlay;
import caxecraft.app.AppScreen.capturesPointer;
import caxecraft.app.AppScreen.finishLoading;
import caxecraft.app.AppScreen.finishEditorTestPlay;
import caxecraft.app.AppScreen.initialScreen;
import caxecraft.app.AppScreen.isPlaying;
import caxecraft.app.AppScreen.leavePausedLevel;
import caxecraft.app.AppScreen.loseFocus;
import caxecraft.app.AppScreen.closeCampaignSelection;
import caxecraft.app.AppScreen.openCampaignSelection;
import caxecraft.app.AppScreen.closeMyWorlds;
import caxecraft.app.AppScreen.openEditor;
import caxecraft.app.AppScreen.openMyWorlds;
import caxecraft.app.AppScreen.quitKeyCloses;
import caxecraft.app.AppScreen.levelFaultClosesGame;
import caxecraft.app.AppScreen.showsMyWorlds;
import caxecraft.app.AppScreen.showsCampaignSelection;
import caxecraft.app.AppScreen.startSelectedCampaign;
import caxecraft.app.AppScreen.stopsEditorTestPlay;
import caxecraft.app.AppScreen.pausesSimulation;
import caxecraft.app.AppScreen.recapture;
import caxecraft.app.AppScreen.closeEditor;
import caxecraft.app.AppScreen.showsEditor;
import caxecraft.app.AppScreen.showsLoading;
import caxecraft.app.AppScreen.showsTitle;
import caxecraft.app.AppScreen.startPlaying;
import caxecraft.app.AppScreen.togglesSound;
import caxecraft.app.AppScreen.togglePause;
import caxecraft.app.AppScreen.AppPointerDirective;
import caxecraft.app.AppScreen.advancePlayScreenFrame;
import caxecraft.app.GameMode;
import caxecraft.app.CampaignMenu.CampaignMenuHit;
import caxecraft.app.CampaignMenuFlow.advanceCampaignMenuFrame;
import caxecraft.app.MyWorldsFlow.MyWorldsHit;
import caxecraft.app.MyWorldsFlow.advanceMyWorldsFrame;
import caxecraft.app.MyWorldsFlow.isCopyRow;
import caxecraft.app.MyWorldsFlow.myWorldsHitAt;
import caxecraft.app.MyWorldsFlow.myWorldsLayout;
import caxecraft.app.SpawnCameraHeading.headingForSpawn;
import caxecraft.app.TitleMenuFlow.TitleMenuCommand;
import caxecraft.app.TitleMenuFlow.allowsCampaignTravel;
import caxecraft.app.TitleMenuFlow.advanceTitleMenuFrame;
import caxecraft.app.TitleMenuFlow.applyTitleMenuCommand;
import caxecraft.app.TitleMenuFlow.titleMenuChanged;
import caxecraft.app.TitleMenuFlow.titleMenuState;
import caxecraft.input.NavigationInput.NavigationCommand;

/**
 * Cross-target executable specification for the shipped application screens.
 *
 * The same assertions run quickly on Eval and through generated native C. The
 * graphical pause pilot then checks that the Raylib edge performs the cursor
 * and drawing effects requested by these target-neutral transitions.
 */
var observed:Int = 0;

function main():Void {
	#if c
	observed = allChecks();
	#else
	Sys.println(allChecks());
	#end
}

/** Check the screens first, and then the buttons and questions of Pause. */
function allChecks():Int {
	final screens = selfCheck();
	return screens != 0 ? screens : checkPauseMenu();
}

/** Return zero, or the stable number of the first broken screen invariant. */
function selfCheck():Int {
	final title = initialScreen(true);
	if (!showsTitle(title) || !pausesSimulation(title) || capturesPointer(title))
		return 1;
	if (togglePause(title) != AppScreen.Title || recapture(title) != AppScreen.Title)
		return 2;

	final playing = startPlaying(title);
	if (!isPlaying(playing) || !capturesPointer(playing) || pausesSimulation(playing))
		return 3;
	if (startPlaying(playing) != AppScreen.Playing || recapture(playing) != AppScreen.Playing)
		return 4;

	final pausedByFocus = loseFocus(playing);
	if (pausedByFocus != AppScreen.Paused || !pausesSimulation(pausedByFocus) || capturesPointer(pausedByFocus))
		return 5;
	if (togglePause(pausedByFocus) != AppScreen.Playing || recapture(pausedByFocus) != AppScreen.Playing)
		return 6;
	if (togglePause(playing) != AppScreen.Paused)
		return 7;
	// Only pause offers the way to the menu.
	if (leavePausedLevel(pausedByFocus) != AppScreen.Title
		|| leavePausedLevel(playing) != AppScreen.Playing
		|| leavePausedLevel(AppScreen.EditorTestPlay) != AppScreen.EditorTestPlay)
		return 35;
	final focusLoss = advancePlayScreenFrame({
		screen: playing,
		focused: false,
		playerDefeated: false,
		pausePressed: false,
		resumeRequested: false,
		questionOpened: false
	});
	if (focusLoss.screen != AppScreen.Paused
		|| focusLoss.pointer != AppPointerDirective.ReleasePointer
		|| !focusLoss.clearQueuedJump
		|| !focusLoss.resetSimulationClock
		|| !focusLoss.resetMotion)
		return 32; // focus loss did not request one complete pause boundary
	final recapturedFrame = advancePlayScreenFrame({
		screen: AppScreen.Paused,
		focused: true,
		playerDefeated: false,
		pausePressed: false,
		resumeRequested: true,
		questionOpened: false
	});
	if (recapturedFrame.screen != playing
		|| recapturedFrame.pointer != AppPointerDirective.CapturePointer
		|| !recapturedFrame.recapturedThisFrame)
		return 33; // going on did not restore ordinary play
	if (initialScreen(false) != AppScreen.Playing)
		return 8;
	final myWorlds = openMyWorlds(title);
	if (!showsMyWorlds(myWorlds) || !pausesSimulation(myWorlds) || capturesPointer(myWorlds) || isPlaying(myWorlds) || showsEditor(myWorlds))
		return 37;
	if (openEditor(title) != AppScreen.Title)
		return 38; // the editor opened without a world that belongs to the player
	if (closeMyWorlds(myWorlds) != AppScreen.Title
		|| openMyWorlds(playing) != AppScreen.Playing
		|| togglePause(myWorlds) != AppScreen.MyWorlds)
		return 39;
	final editor = openEditor(myWorlds);
	if (!quitKeyCloses(title)
		|| !quitKeyCloses(playing)
		|| quitKeyCloses(AppScreen.Loading)
		|| quitKeyCloses(myWorlds)
		|| quitKeyCloses(editor)
		|| quitKeyCloses(beginEditorTestPlay(editor)))
		return 51; // typing Q in a world name closed the game
	if (!showsEditor(editor) || !pausesSimulation(editor) || capturesPointer(editor) || isPlaying(editor))
		return 9;
	if (togglePause(editor) != AppScreen.Editor || recapture(editor) != AppScreen.Editor || loseFocus(editor) != AppScreen.Editor)
		return 10;
	if (startPlaying(editor) != AppScreen.Editor || closeEditor(editor) != AppScreen.MyWorlds)
		return 11;
	if (openEditor(playing) != AppScreen.Playing || closeEditor(playing) != AppScreen.Playing)
		return 12;
	final initialMenu = titleMenuState(title, GameMode.Creative);
	final adventureSelected = applyTitleMenuCommand(initialMenu, TitleMenuCommand.CycleMode);
	if (adventureSelected.screen != AppScreen.Title || adventureSelected.mode != GameMode.Adventure)
		return 13;
	if (allowsCampaignTravel(AppScreen.Playing, GameMode.Creative)
		|| allowsCampaignTravel(adventureSelected.screen, adventureSelected.mode))
		return 14;
	final adventureStarted = applyTitleMenuCommand(adventureSelected, TitleMenuCommand.ConfirmMode);
	if (!showsCampaignSelection(adventureStarted.screen) || adventureStarted.mode != GameMode.Adventure)
		return 15;
	if (allowsCampaignTravel(adventureStarted.screen, adventureStarted.mode))
		return 16;
	final campaignStarted = startSelectedCampaign(adventureStarted.screen);
	if (campaignStarted != AppScreen.Playing || !allowsCampaignTravel(campaignStarted, adventureStarted.mode))
		return 17;
	if (closeCampaignSelection(adventureStarted.screen) != AppScreen.Title
		|| startSelectedCampaign(AppScreen.Title) != AppScreen.Title
		|| openCampaignSelection(AppScreen.Playing) != AppScreen.Playing)
		return 18;
	final lateMenuInput = applyTitleMenuCommand(adventureStarted, TitleMenuCommand.CycleMode);
	if (lateMenuInput.screen != AppScreen.CampaignSelect || lateMenuInput.mode != GameMode.Adventure)
		return 19;
	final worldsFromTitle = applyTitleMenuCommand(initialMenu, TitleMenuCommand.OpenMyWorlds);
	final worldsFromPointer = advanceTitleMenuFrame({
		state: initialMenu,
		campaignAvailable: true,
		cycleMode: false,
		confirmMode: false,
		pointerChoice: 2,
		pointerPressed: true
	});
	if (worldsFromPointer.screen != worldsFromTitle.screen)
		return 34; // pointer and semantic My Worlds commands diverged
	final unavailableAdventure = advanceTitleMenuFrame({
		state: titleMenuState(title, GameMode.Adventure),
		campaignAvailable: false,
		cycleMode: false,
		confirmMode: true,
		pointerChoice: -1,
		pointerPressed: false
	});
	if (unavailableAdventure.screen != title || unavailableAdventure.mode != GameMode.Adventure)
		return 35; // an unavailable campaign escaped the title screen
	final campaignFrame = advanceCampaignMenuFrame({
		selectedLevelIndex: 0,
		levelCount: 3,
		selectionEnabled: true,
		cycleSelection: true,
		confirmSelection: false,
		cancelSelection: false,
		pointerHit: CampaignMenuHit.LaunchHit,
		pointerPressed: true
	});
	if (campaignFrame.selectedLevelIndex != 1 || !campaignFrame.launchRequested || campaignFrame.backRequested)
		return 36; // campaign menu frame did not preserve selection and launch precedence
	if (worldsFromTitle.screen != AppScreen.MyWorlds || worldsFromTitle.mode != GameMode.Creative)
		return 20;
	final loading = beginLoading(playing);
	if (loading != AppScreen.Loading || !showsLoading(loading) || !pausesSimulation(loading) || capturesPointer(loading) || isPlaying(loading))
		return 21;
	if (beginLoading(title) != AppScreen.Title || togglePause(loading) != AppScreen.Loading || recapture(loading) != AppScreen.Loading)
		return 22;
	if (finishLoading(loading) != AppScreen.Playing || finishLoading(title) != AppScreen.Title)
		return 23;
	final editorTestPlay = beginEditorTestPlay(editor);
	if (editorTestPlay != AppScreen.EditorTestPlay
		|| showsEditor(editorTestPlay)
		|| !isPlaying(editorTestPlay)
		|| pausesSimulation(editorTestPlay)
		|| !capturesPointer(editorTestPlay))
		return 24;
	if (finishEditorTestPlay(editorTestPlay) != AppScreen.Editor
		|| beginEditorTestPlay(title) != AppScreen.Title
		|| finishEditorTestPlay(playing) != AppScreen.Playing
		|| loseFocus(editorTestPlay) != AppScreen.EditorTestPlay
		|| togglePause(editorTestPlay) != AppScreen.EditorTestPlay)
		return 25;
	if (!acceptsCampaignExit(AppScreen.Playing)
		|| acceptsCampaignExit(editorTestPlay)
		|| acceptsCampaignExit(AppScreen.Loading)
		|| acceptsCampaignExit(AppScreen.CampaignSelect))
		return 26;
	if (!stopsEditorTestPlay(editorTestPlay, false, false)
		|| !stopsEditorTestPlay(editorTestPlay, true, true)
		|| stopsEditorTestPlay(editorTestPlay, true, false)
		|| stopsEditorTestPlay(AppScreen.Playing, false, true))
		return 27;
	// An open world must survive a broken level; a campaign has nothing to lose.
	if (levelFaultClosesGame(editorTestPlay)
		|| levelFaultClosesGame(editor)
		|| levelFaultClosesGame(AppScreen.MyWorlds)
		|| !levelFaultClosesGame(AppScreen.Playing)
		|| !levelFaultClosesGame(AppScreen.Loading))
		return 52;
	final east = headingForSpawn({
		xMilli: 5500,
		yMilli: 5000,
		zMilli: 16500,
		yawDegrees: 90
	});
	if (east.x < 0.999 || east.x > 1.001 || east.y != -0.18 || east.z < -0.001 || east.z > 0.001)
		return 28;
	final north = headingForSpawn({
		xMilli: 0,
		yMilli: 0,
		zMilli: 0,
		yawDegrees: 0
	});
	if (north.x < -0.001 || north.x > 0.001 || north.z < -1.001 || north.z > -0.999)
		return 29;
	final west = headingForSpawn({
		xMilli: 0,
		yMilli: 0,
		zMilli: 0,
		yawDegrees: 270
	});
	if (west.x < -1.001 || west.x > -0.999 || west.z < -0.001 || west.z > 0.001)
		return 30;
	final south = headingForSpawn({
		xMilli: 0,
		yMilli: 0,
		zMilli: 0,
		yawDegrees: 180
	});
	if (south.x < -0.001 || south.x > 0.001 || south.z < 0.999 || south.z > 1.001)
		return 31;
	// The editor accepts typed text, so M is a letter there.
	for (screen in [
		AppScreen.Title,
		AppScreen.CampaignSelect,
		AppScreen.Playing,
		AppScreen.Paused,
		AppScreen.MyWorlds,
		editorTestPlay
	])
		if (!togglesSound(screen, true, true) || togglesSound(screen, false, true) || togglesSound(screen, true, false))
			return 32;
	if (togglesSound(editor, true, true))
		return 33;
	// The title menu clicks for each visible change, also when only My Worlds lights up.
	final adventureTitle = titleMenuState(title, GameMode.Adventure);
	final worldsTitle = applyTitleMenuCommand(adventureTitle, TitleMenuCommand.CycleMode);
	if (titleMenuChanged(adventureTitle, adventureTitle)
		|| !titleMenuChanged(adventureTitle, worldsTitle)
		|| !titleMenuChanged(worldsTitle, applyTitleMenuCommand(worldsTitle, TitleMenuCommand.CycleMode))
		|| !titleMenuChanged(worldsTitle, applyTitleMenuCommand(worldsTitle, TitleMenuCommand.ConfirmMode)))
		return 34;
	final keyboardStatus = keyboardReachesMyWorlds(title);
	return keyboardStatus != 0 ? keyboardStatus : myWorldsListCheck();
}

/** A child without a mouse can reach My Worlds from the title. */
private function keyboardReachesMyWorlds(title:AppScreen):Int {
	var menu = titleMenuState(title, GameMode.Creative);
	menu = applyTitleMenuCommand(menu, TitleMenuCommand.CycleMode);
	if (menu.mode != GameMode.Adventure || menu.myWorldsHighlighted)
		return 40;
	menu = applyTitleMenuCommand(menu, TitleMenuCommand.CycleMode);
	if (!menu.myWorldsHighlighted)
		return 41;
	if (applyTitleMenuCommand(menu, TitleMenuCommand.ConfirmMode).screen != AppScreen.MyWorlds)
		return 42;
	menu = applyTitleMenuCommand(menu, TitleMenuCommand.CycleMode);
	return menu.mode == GameMode.Creative && !menu.myWorldsHighlighted ? 0 : 43;
}

/** The list stays usable for every world count in both supported sizes. */
private function myWorldsListCheck():Int {
	final start = advanceMyWorldsFrame({
		selectedRow: 0,
		worldCount: 2,
		command: NavigationCommand.Confirm,
		pointerHit: MyWorldsHit.NothingHit,
		pointerMoved: false,
		pointerPressed: false
	});
	if (start.selectedRow != 0 || !start.openRequested || start.backRequested)
		return 44; // one press on the first screen must make a new world
	final wrapped = advanceMyWorldsFrame({
		selectedRow: 0,
		worldCount: 2,
		command: NavigationCommand.Up,
		pointerHit: MyWorldsHit.RowHit(1),
		pointerMoved: false,
		pointerPressed: false
	});
	if (wrapped.selectedRow != 3 || !isCopyRow(wrapped.selectedRow, 2) || wrapped.openRequested)
		return 45; // a resting pointer took the selection from the keyboard
	final clicked = advanceMyWorldsFrame({
		selectedRow: 0,
		worldCount: 2,
		command: NavigationCommand.None,
		pointerHit: MyWorldsHit.RowHit(2),
		pointerMoved: false,
		pointerPressed: true
	});
	if (clicked.selectedRow != 2 || !clicked.openRequested)
		return 46;
	final cancelled = advanceMyWorldsFrame({
		selectedRow: 1,
		worldCount: 2,
		command: NavigationCommand.Cancel,
		pointerHit: MyWorldsHit.RowHit(1),
		pointerMoved: true,
		pointerPressed: true
	});
	if (!cancelled.backRequested || cancelled.openRequested)
		return 47;
	final small = layoutKeepsEveryRowReachable(800, 450);
	return small != 0 ? small : layoutKeepsEveryRowReachable(1280, 720);
}

/** Check an empty, small, ordinary, and full folder in one window size. */
private function layoutKeepsEveryRowReachable(width:Int, height:Int):Int {
	final empty = layoutReaches(width, height, 0);
	if (empty != 0)
		return empty;
	final one = layoutReaches(width, height, 1);
	if (one != 0)
		return one;
	final several = layoutReaches(width, height, 7);
	return several != 0 ? several : layoutReaches(width, height, 99);
}

/** Every row can be selected, seen, and hit without covering a button. */
private function layoutReaches(width:Int, height:Int, worldCount:Int):Int {
	for (row in 1...worldCount + 2) {
		final layout = myWorldsLayout(width, height, worldCount, row);
		final bottom = layout.rowsTop + layout.visibleRows * 42;
		if (layout.top < 0 || layout.left < 0 || bottom > layout.noticeTop || layout.backTop + 40 > layout.top + layout.height)
			return 48;
		final rowMiddle = layout.rowsTop + (row - layout.firstVisibleRow) * 42 + 21;
		switch myWorldsHitAt(layout, width / 2, rowMiddle) {
			case RowHit(hit):
				if (hit != row)
					return 49;
			case NothingHit | BackHit:
				return 50;
		}
	}
	return 0;
}
