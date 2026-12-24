package caxecraft.qa;

import caxecraft.app.HudLayout.hudWrappedTextFits;
import caxecraft.app.LevelProblem;
import caxecraft.app.LevelProblem.LEVEL_PROBLEM_LINE_LENGTH;
import caxecraft.app.LevelProblem.LevelProblemBoard;
import caxecraft.app.LevelProblem.leaveLevelText;
import caxecraft.app.LevelProblem.levelProblemLog;
import caxecraft.app.LevelProblem.levelProblemText;
import caxecraft.localization.RuntimeUiCatalog;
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
			ChosenLevelUnavailable("detail")
		])
			if (!fits(levelProblemText(catalog, locale, problem, false)))
				return 1;
		for (failure in failures) {
			final text = levelProblemText(catalog, locale, RulesStopped(failure), true);
			if (!fits(text) || (failure.rule != null && text.indexOf(rule.text()) < 0))
				return 2;
		}
		if (levelProblemText(catalog, locale, RulesStopped(failures[2]), true).indexOf(missing.text()) < 0)
			return 3;
		// The way back is one line of 70 characters.
		for (gamepad in [false, true])
			if (!hudWrappedTextFits(leaveLevelText(catalog, locale, gamepad), 70, 1)
				|| leaveLevelText(catalog, locale, gamepad).length == 0)
				return 4;
	}
	if (levelProblemText(catalog, first, RulesBusy, false) == levelProblemText(catalog, second, RulesBusy, false))
		return 5;
	// A very long name is shortened on the screen, but not in the log.
	final longRule = new ScenarioId("rule.this-name-is-much-longer-than-one-line-of-the-message-panel-can-show");
	final longFailure = RulesStopped(stopped(LimitExceeded(SequenceCalls, 1024, longRule), longRule));
	final log = levelProblemLog(catalog, "level.test", longFailure);
	if (!fits(levelProblemText(catalog, second, longFailure, true))
		|| log.indexOf(longRule.text()) < 0
		|| log.indexOf("sequence-calls") < 0
		|| log.indexOf("1024") < 0
		|| log.indexOf("level.test") < 0)
		return 6;
	return boardFailure(catalog);
}

/** One message is new once, stays for a while, and then goes away. */
private function boardFailure(catalog:RuntimeUiCatalog):Int {
	final board = new LevelProblemBoard();
	final locale = catalog.defaultLocale();
	if (board.text(catalog, locale, false) != "" || !board.report(RulesBusy) || board.report(RulesBusy))
		return 10;
	board.advance(5.0);
	if (board.text(catalog, locale, false) == "" || !board.report(NextLevelUnavailable("detail")))
		return 11;
	board.advance(60.0);
	if (board.current() != null || !board.report(NextLevelUnavailable("detail")))
		return 12;
	board.clear();
	return board.text(catalog, locale, false) == "" ? 0 : 13;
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
