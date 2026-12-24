package caxecraft.app;

import caxecraft.content.CampaignManifest;
import caxecraft.content.CampaignManifest.CampaignLevel;
import caxecraft.content.CampaignManifest.CampaignTransition;
import caxecraft.localization.RuntimeUiCatalog;
import caxecraft.localization.UiTypes.LocaleCursor;
import caxecraft.scenario.CaxeFlowDiagnosticText.caxeFlowDiagnosticMessage;
import caxecraft.scenario.CaxeFlowRuntime.FlowExecutionLimit;
import caxecraft.scenario.CaxeFlowRuntime.FlowFailure;
import caxecraft.scenario.CaxeFlowRuntime.FlowRuntimeDiagnostic;
import caxecraft.scenario.MessageId;
import caxecraft.scenario.ScenarioId;

/**
	Says in kind words that something in a level went wrong.

	Levels are made by people, also by children, so they contain mistakes. A mistake
	must never close the game. This module holds the few problems that a player can
	meet, the text for each, and the full line for the log. All words come from the
	`level-problem.*` entries in `locales/ui.json`.

	There is one type for all of these problems, so that the game needs only one
	message place. `GameSession` stays the owner of the facts. This module only turns
	a fact into text, and `LevelProblemBoard` remembers what is on the screen.
**/
enum LevelProblem {
	/** A faulty rule stopped all rules of this level. */
	RulesStopped(failure:FlowFailure);

	/** The rules could not accept one more event now; the action did not happen. */
	RulesBusy;

	/** An exit could not open the next level. The player can come back to it. */
	NextLevelUnavailable(detail:String);

	/** The level that the player chose in the menu could not open. */
	ChosenLevelUnavailable(detail:String);
}

/** Where an authored exit leads, or why it leads nowhere. */
enum CampaignExitResolution {
	ExitLeadsTo(transition:CampaignTransition, level:CampaignLevel);
	ExitUnavailable(detail:String);
}

/** Characters on one line of the message panel; three lines fit. */
inline final LEVEL_PROBLEM_LINE_LENGTH:Int = 56;

/** Longest rule name that fits on the message panel. */
private inline final SHOWN_NAME_LENGTH:Int = 40;

/** Seconds that one message stays on the screen; long enough for a young reader. */
private inline final SHOWN_SECONDS:Float = 10.0;

/**
	The one message that the player sees now.

	It is a class because it changes over time and has one owner, the application.
	It does not decide anything: how to leave a stopped level depends on the session,
	not on the text that is visible at that moment.
**/
final class LevelProblemBoard {
	var shown:Null<LevelProblem> = null;
	var secondsLeft:Float = 0.0;

	public function new() {}

	/** Show one problem. True means that it is new, so the caller also writes it to the log. */
	public function report(problem:LevelProblem):Bool {
		final before = current();
		shown = problem;
		secondsLeft = SHOWN_SECONDS;
		return before == null || !sameKind(before, problem);
	}

	/** Let real time pass and remove an old message. */
	public function advance(frameSeconds:Float):Void
		if (secondsLeft > 0.0)
			secondsLeft -= frameSeconds;

	/** Forget the message, because the player is in another level or screen now. */
	public function clear():Void
		shown = null;

	/** Return the visible problem, or null. */
	public function current():Null<LevelProblem>
		return secondsLeft > 0.0 ? shown : null;

	/** Return the visible text, or empty text. `forCreator` names the faulty rule. */
	public function text(catalog:RuntimeUiCatalog, locale:LocaleCursor, forCreator:Bool):String {
		final problem = current();
		return problem == null ? "" : levelProblemText(catalog, locale, problem, forCreator);
	}
}

/**
	Return the short text for one problem.

	A player reads that it is not their fault and what to do next. A creator in Test
	Play reads which rule stopped and why.
**/
function levelProblemText(catalog:RuntimeUiCatalog, locale:LocaleCursor, problem:LevelProblem, forCreator:Bool):String
	return switch problem {
		case RulesStopped(failure): forCreator ? stoppedRuleText(catalog, locale, failure) : line(catalog, locale, "level-problem.rules-stopped", []);
		case RulesBusy: line(catalog, locale, "level-problem.rules-busy", []);
		case NextLevelUnavailable(_): line(catalog, locale, "level-problem.next-level", []);
		case ChosenLevelUnavailable(_): line(catalog, locale, "level-problem.chosen-level", []);
	};

/** Return the help line for the way back to the menu. */
function leaveLevelText(catalog:RuntimeUiCatalog, locale:LocaleCursor, gamepad:Bool):String
	return line(catalog, locale, gamepad ? "level-problem.leave-gamepad" : "level-problem.leave", []);

/** Name the rule that stopped and the reason, in words for a level creator of any age. */
function stoppedRuleText(catalog:RuntimeUiCatalog, locale:LocaleCursor, failure:FlowFailure):String {
	final rule = failure.rule;
	if (rule == null)
		return line(catalog, locale, failure.diagnostic.match(LimitExceeded(_, _, _)) ? "level-problem.stopped" : "level-problem.stopped-unknown", []);
	final name = shownName(rule);
	return switch failure.diagnostic {
		case LimitExceeded(ScheduledWork, _, _): line(catalog, locale, "level-problem.stopped-at.waiting", [name]);
		case LimitExceeded(_, _, _): line(catalog, locale, "level-problem.stopped-at.too-much", [name]);
		case InvalidRuntimeReference(id): line(catalog, locale, "level-problem.stopped-at.missing", [name, shownName(id)]);
		case InvalidRuntimeAction(_) | InvalidRuntimeEvent(_): line(catalog, locale, "level-problem.stopped-at.impossible", [name]);
	};
}

/**
	Return the complete line for the log, always in the default language.

	A person who helps with the level needs the exact limit and the amount of work
	that was already done, so nothing is shortened here.
**/
function levelProblemLog(catalog:RuntimeUiCatalog, level:String, problem:LevelProblem):String
	return "caxecraft: level problem in " + level + ": " + switch problem {
		case RulesStopped(failure):
			final message = caxeFlowDiagnosticMessage(failure.diagnostic);
			final rule = failure.rule;
			"rules stopped at "
			+ (rule == null ? "no rule" : rule.text())
			+ ". "
			+ catalog.format(catalog.defaultLocale(), message.message, message.arguments)
			+ " Completed before the stop: "
			+ failure.completedRules
			+ " rules, "
			+ failure.completedActions
			+ " actions.";
		case RulesBusy: "the rules could not accept one more event in this tick.";
		case NextLevelUnavailable(detail): "the next level is not available: " + detail;
		case ChosenLevelUnavailable(detail): "the chosen level is not available: " + detail;
	};

/** Return every catalog key that this module can use, so a test can find a missing one. */
function requiredLevelProblemMessageIds():Array<MessageId>
	return [
		new MessageId("level-problem.chosen-level"),
		new MessageId("level-problem.leave"),
		new MessageId("level-problem.leave-gamepad"),
		new MessageId("level-problem.next-level"),
		new MessageId("level-problem.rules-busy"),
		new MessageId("level-problem.rules-stopped"),
		new MessageId("level-problem.stopped"),
		new MessageId("level-problem.stopped-unknown"),
		new MessageId("level-problem.stopped-at.impossible"),
		new MessageId("level-problem.stopped-at.missing"),
		new MessageId("level-problem.stopped-at.too-much"),
		new MessageId("level-problem.stopped-at.waiting")
	];

/**
	Find the level behind one authored exit.

	A map can name an exit that the campaign does not know. The player must hear about
	that in the same way as about a damaged level, so the answer carries a reason.
**/
function resolveCampaignExit(campaign:Null<CampaignManifest>, source:Null<CampaignLevel>, exit:ScenarioId):CampaignExitResolution {
	if (campaign == null || source == null)
		return ExitUnavailable("exit " + exit.text() + " has no active campaign");
	final transition = campaign.transitionForRequest(source.id, exit);
	if (transition == null)
		return ExitUnavailable("the campaign does not know exit " + exit.text());
	final level = campaign.level(transition.destinationLevel);
	return level == null ? ExitUnavailable("the campaign lost level " + transition.destinationLevel.text()) : ExitLeadsTo(transition, level);
}

/** True when both values are the same kind of problem. */
private function sameKind(left:LevelProblem, right:LevelProblem):Bool
	return switch left {
		case RulesStopped(_): right.match(RulesStopped(_));
		case RulesBusy: right.match(RulesBusy);
		case NextLevelUnavailable(_): right.match(NextLevelUnavailable(_));
		case ChosenLevelUnavailable(_): right.match(ChosenLevelUnavailable(_));
	};

private inline function line(catalog:RuntimeUiCatalog, locale:LocaleCursor, id:String, arguments:Array<String>):String
	return catalog.format(locale, new MessageId(id), arguments);

/** Shorten a very long name for the screen; the log keeps the full name. */
private function shownName(id:ScenarioId):String {
	final name = id.text();
	return name.length <= SHOWN_NAME_LENGTH ? name : name.substring(0, SHOWN_NAME_LENGTH - 3) + "...";
}
