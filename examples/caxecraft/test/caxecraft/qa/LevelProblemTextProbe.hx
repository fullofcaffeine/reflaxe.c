package caxecraft.qa;

import caxecraft.app.HudLayout.hudWrappedTextFits;
import caxecraft.app.AppScreen;
import caxecraft.app.GameMode;
import caxecraft.app.LevelProblem;
import caxecraft.app.LevelProblem.LEVEL_PROBLEM_LINE_LENGTH;
import caxecraft.app.LevelProblem.LevelProblemBoard;
import caxecraft.app.LevelProblem.LevelProblemReader;
import caxecraft.app.LevelProblem.LEAVE_LEVEL_LINE_LENGTH;
import caxecraft.app.LevelProblem.STOPPED_SIGN_LINE_LENGTH;
import caxecraft.app.LevelProblem.campaignMenuNotice;
import caxecraft.app.LevelProblem.leaveLevelText;
import caxecraft.app.LevelProblem.levelProblemLog;
import caxecraft.app.LevelProblem.levelProblemIsVisible;
import caxecraft.app.LevelProblem.levelProblemReader;
import caxecraft.app.LevelProblem.levelProblemText;
import caxecraft.app.LevelProblem.stoppedLevelSign;
import caxecraft.app.LevelProblem.stoppedSignIsVisible;
import caxecraft.localization.RuntimeUiCatalog;
import caxecraft.localization.UiTypes.UiMessage;
import caxecraft.scenario.CaxeFlowEventRegistry.allFlowEventDescriptors;
import caxecraft.scenario.CaxeFlowRuntime.FlowExecutionLimit;
import caxecraft.scenario.CaxeFlowRuntime.FlowFailure;
import caxecraft.scenario.CaxeFlowRuntime.FlowFailureDisposition;
import caxecraft.scenario.CaxeFlowRuntime.FlowRuntimeDiagnostic;
import caxecraft.scenario.ScenarioId;

/**
	Prove that every level problem has a short text in both languages.

	The words themselves belong to `locales/ui.json` and may change. This probe asks
	only that a text exists, that it fits on the message panel, that a creator can
	read the name of the faulty rule, and that the log keeps the technical detail.

	The function returns zero, or the number of the first broken rule.
**/
function levelProblemTextFailure(catalog:RuntimeUiCatalog):Int {
	final rule = new ScenarioId("rule.tangled-lever");
	final missing = new ScenarioId("door.vault");
	final failures = [
		stopped(LimitExceeded(SequenceCalls, 1024, rule), rule),
		stopped(LimitExceeded(ScheduledWork, 256, rule), rule),
		stopped(InvalidRuntimeReference(missing), rule),
		stopped(InvalidRuntimeAction(rule), rule),
		stopped(LimitExceeded(TickEvents, 256, null), null),
		stopped(InvalidRuntimeEvent(allFlowEventDescriptors()[0].id), null)
	];
	final first = catalog.defaultLocale();
	final second = catalog.nextLocale(first);
	for (locale in [first, second]) {
		for (problem in [
			RulesStopped(failures[0]),
			RulesBusy,
			NextLevelUnavailable("detail"),
			ChosenLevelUnavailable("detail"),
			ExitInTestPlay(rule)
		])
			for (reader in [AdventurePlayer, CreativePlayer])
				if (!fits(levelProblemText(catalog, locale, problem, reader)))
					return 1;
		// A player reads no rule names; only a creator can use them.
		for (reader in [AdventurePlayer, CreativePlayer])
			if (levelProblemText(catalog, locale, RulesStopped(failures[0]), reader).indexOf(rule.text()) >= 0)
				return 1;
		final triedExit = levelProblemText(catalog, locale, ExitInTestPlay(rule), LevelCreator);
		if (!fits(triedExit) || triedExit.indexOf(rule.text()) < 0)
			return 7;
		for (failure in failures) {
			final text = levelProblemText(catalog, locale, RulesStopped(failure), LevelCreator);
			if (!fits(text) || (failure.rule != null && text.indexOf(rule.text()) < 0))
				return 2;
		}
		if (levelProblemText(catalog, locale, RulesStopped(failures[2]), LevelCreator).indexOf(missing.text()) < 0)
			return 3;
		// The way back has two lines on its panel.
		for (reader in [AdventurePlayer, CreativePlayer]) {
			for (gamepad in [false, true])
				if (!hudWrappedTextFits(leaveLevelText(catalog, locale, gamepad, reader), LEAVE_LEVEL_LINE_LENGTH, 2)
					|| leaveLevelText(catalog, locale, gamepad, reader).length == 0)
					return 4;
			if (!hudWrappedTextFits(stoppedLevelSign(catalog, locale, reader), STOPPED_SIGN_LINE_LENGTH, 2)
				|| stoppedLevelSign(catalog, locale, reader).length == 0)
				return 8;
		}
		// The two small notice panels have two short lines on a narrow screen.
		for (sign in [
			UiMessage.GoalReached,
			UiMessage.SoundOff,
			UiMessage.SoundOn,
			UiMessage.SoundUnavailable
		])
			if (catalog.text(locale, sign).length == 0 || !hudWrappedTextFits(catalog.text(locale, sign), 31, 2))
				return 20;
		// Creative keeps the same level and the building, so it must not promise a new start.
		if (levelProblemText(catalog, locale, RulesStopped(failures[0]),
			CreativePlayer) == levelProblemText(catalog, locale, RulesStopped(failures[0]), AdventurePlayer)
			|| leaveLevelText(catalog, locale, false, CreativePlayer) == leaveLevelText(catalog, locale, false, AdventurePlayer)
			|| stoppedLevelSign(catalog, locale, CreativePlayer) == stoppedLevelSign(catalog, locale, AdventurePlayer))
			return 9;
	}
	if (levelProblemText(catalog, first, RulesBusy, AdventurePlayer) == levelProblemText(catalog, second, RulesBusy, AdventurePlayer))
		return 5;
	// A very long name is shortened on the screen, but not in the log.
	final longRule = new ScenarioId("rule.this-name-is-much-longer-than-one-line-of-the-message-panel-can-show");
	final longFailure = RulesStopped(stopped(LimitExceeded(SequenceCalls, 1024, longRule), longRule));
	final log = levelProblemLog(catalog, "level.test", longFailure);
	if (!fits(levelProblemText(catalog, second, longFailure, LevelCreator))
		|| log.indexOf(longRule.text()) < 0
		|| log.indexOf("sequence-calls") < 0
		|| log.indexOf("1024") < 0
		|| log.indexOf("level.test") < 0)
		return 6;
	return boardFailure(catalog);
}

/** One message is new once, stays while it can be read, and then goes away. */
private function boardFailure(catalog:RuntimeUiCatalog):Int {
	if (levelProblemReader(Playing, GameMode.Adventure) != AdventurePlayer
		|| levelProblemReader(Playing, GameMode.Creative) != CreativePlayer
		|| levelProblemReader(EditorTestPlay, GameMode.Adventure) != LevelCreator)
		return 14;
	// Five shipped rules start a talk and ask for an exit in the same tick.
	if (!levelProblemIsVisible(Playing, false, false)
		|| !levelProblemIsVisible(EditorTestPlay, false, false)
		|| !levelProblemIsVisible(CampaignSelect, true, true)
		|| levelProblemIsVisible(Playing, false, true)
		|| levelProblemIsVisible(Playing, true, false)
		|| levelProblemIsVisible(Paused, false, false)
		|| levelProblemIsVisible(Loading, false, false)
		|| levelProblemIsVisible(Title, false, false)
		|| levelProblemIsVisible(Editor, false, false))
		return 15;
	// The campaign menu draws the message but no sign, so nobody may report a sign there.
	if (!stoppedSignIsVisible(Playing, false, false)
		|| !stoppedSignIsVisible(EditorTestPlay, false, false)
		|| stoppedSignIsVisible(CampaignSelect, false, false)
		|| stoppedSignIsVisible(Playing, false, true)
		|| stoppedSignIsVisible(Playing, true, false)
		|| stoppedSignIsVisible(Paused, false, false))
		return 16;
	final board = new LevelProblemBoard();
	final locale = catalog.defaultLocale();
	if (board.text(catalog, locale, AdventurePlayer) != "" || !board.report(RulesBusy) || board.report(RulesBusy))
		return 10;
	// A long talk does not use up the time.
	board.advance(60.0, false);
	board.advance(5.0, true);
	if (board.text(catalog, locale, AdventurePlayer) == "" || !board.report(NextLevelUnavailable("detail")))
		return 11;
	board.advance(60.0, true);
	if (board.current() != null || !board.report(NextLevelUnavailable("detail")))
		return 12;
	board.clear();
	if (board.text(catalog, locale, AdventurePlayer) != "")
		return 13;
	return menuNoticeFailure(catalog, board);
}

/** The campaign menu warns about a Creative building, but a level that cannot open comes first. */
private function menuNoticeFailure(catalog:RuntimeUiCatalog, board:LevelProblemBoard):Int {
	final first = catalog.defaultLocale();
	for (locale in [first, catalog.nextLocale(first)]) {
		board.clear();
		if (campaignMenuNotice(catalog, locale, board, false) != "")
			return 17;
		final warning = campaignMenuNotice(catalog, locale, board, true);
		if (!fits(warning))
			return 18;
		board.report(ChosenLevelUnavailable("detail"));
		final problem = board.text(catalog, locale, AdventurePlayer);
		if (problem == warning || campaignMenuNotice(catalog, locale, board, true) != problem)
			return 19;
	}
	board.clear();
	return 0;
}

private function fits(text:String):Bool
	return text.length > 0 && hudWrappedTextFits(text, LEVEL_PROBLEM_LINE_LENGTH, 3);

/** Build one failure with some finished work before it. */
private function stopped(diagnostic:FlowRuntimeDiagnostic, rule:Null<ScenarioId>):FlowFailure
	return {
		diagnostic: diagnostic,
		rule: rule,
		disposition: FlowFailureDisposition.TerminalFaultRetainedPrefix,
		attempted: 0,
		completedRules: 2,
		completedActions: 5,
		presentationEvents: 0,
		traceEntries: 0
	};
