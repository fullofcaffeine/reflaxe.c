package caxecraft.app;

import caxecraft.app.HudLayout.hudReplacementState;
import caxecraft.content.CampaignManifest;
import caxecraft.content.CampaignManifest.CampaignLevel;
import caxecraft.content.CampaignManifest.CampaignTransition;
import caxecraft.localization.EditorScreenMessage;
import caxecraft.localization.RuntimeUiCatalog;
import caxecraft.localization.UiTypes.LocaleCursor;
import caxecraft.scenario.CaxeFlowDiagnosticText.caxeFlowDiagnosticMessage;
import caxecraft.scenario.CaxeFlowRuntime.FlowExecutionLimit;
import caxecraft.scenario.CaxeFlowRuntime.FlowFailure;
import caxecraft.scenario.CaxeFlowRuntime.FlowRuntimeDiagnostic;
import caxecraft.scenario.MessageId;
import caxecraft.scenario.LostTalk;
import caxecraft.scenario.LostTalk.lostTalkMessage;
import caxecraft.scenario.ScenarioId;

/**
	Says in kind words that something in a level went wrong.

	Levels are made by people, also by children, so they contain mistakes. A mistake
	must never close the game. This module holds the few problems that a player can
	meet, the text for each, and the full line for the log. All words come from the
	`level-problem.*` entries in `locales/ui.json`.

	There is one type for all of these problems, so that the game needs only one
	message place. `GameSession` stays the owner of the facts. This module only turns
	a fact into text, and `LevelProblemBoard` remembers what is on the screen. The
	message goes away after some seconds. When rules stopped, a small sign stays,
	because the level cannot repair itself.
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

	/** A creator reached an exit in Test Play, which never leaves its level. */
	ExitInTestPlay(exit:ScenarioId);
}

/**
	Who reads the message, because each reader can do something different next.

	A closed enum is used instead of two flags, so a creator cannot also be a player.
**/
enum LevelProblemReader {
	/** The menu starts the level again from the beginning. */
	AdventurePlayer;

	/** The menu keeps this level and everything that the player built in it. */
	CreativePlayer;

	/** The editor is one step away, and the rule can be repaired there. */
	LevelCreator;
}

/** Where an authored exit leads, or why it leads nowhere. */
enum CampaignExitResolution {
	ExitLeadsTo(transition:CampaignTransition, level:CampaignLevel);
	ExitUnavailable(detail:String);
}

/** Estimated letters on one line of the message panel, for the early text check; three lines fit. */
inline final LEVEL_PROBLEM_LINE_LENGTH:Int = 56;

/** Estimated letters on one line of the small sign, for the early text check; two lines fit. */
inline final STOPPED_SIGN_LINE_LENGTH:Int = 36;

/** Estimated letters on one line below the pause panel, for the early text check; two lines fit. */
inline final LEAVE_LEVEL_LINE_LENGTH:Int = 60;

/** Longest rule name that fits on the message panel. */
private inline final SHOWN_NAME_LENGTH:Int = 40;

/** Longest name in a hint that names two things, in characters. */
private inline final HINT_NAME_LENGTH = 32;

/** Seconds that one message can be read; long enough for a young reader. */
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

	/**
		Let real time pass and remove an old message.

		Only time that shows the message counts. A talk, a pause, or a defeat covers it,
		and then the message waits until the player can read it.
	**/
	public function advance(frameSeconds:Float, visible:Bool):Void
		if (visible && secondsLeft > 0.0)
			secondsLeft -= frameSeconds;

	/** Forget the message, because the player is in another level or screen now. */
	public function clear():Void
		shown = null;

	/** Return the problem that is not read yet, or null. */
	public function current():Null<LevelProblem>
		return secondsLeft > 0.0 ? shown : null;

	/** Return the text of that problem, or empty text. */
	public function text(catalog:RuntimeUiCatalog, locale:LocaleCursor, reader:LevelProblemReader):String {
		final problem = current();
		return problem == null ? "" : levelProblemText(catalog, locale, problem, reader);
	}
}

/** Tell who sits in front of this screen. */
function levelProblemReader(screen:AppScreen, mode:GameMode):LevelProblemReader
	return screen == EditorTestPlay ? LevelCreator : mode == GameMode.Adventure ? AdventurePlayer : CreativePlayer;

/**
	True when this screen draws the message.

	The campaign menu always does. During play the pause panel, a talk, and the defeat
	panel replace the ordinary display, and with it the message.
**/
function levelProblemIsVisible(screen:AppScreen, defeated:Bool, talking:Bool):Bool
	return switch screen {
		case CampaignSelect: true;
		case Playing | EditorTestPlay: hudReplacementState(defeated, false, talking) == NormalHud;
		case Title | Paused | Loading | MyWorlds | Editor: false;
	};

/**
	True when this screen can draw the small sign of a stopped level.

	The sign belongs to the display of ordinary play. The campaign menu draws only the
	message, because the stopped level is not on the screen there.
**/
function stoppedSignIsVisible(screen:AppScreen, defeated:Bool, talking:Bool):Bool
	return screen != CampaignSelect && levelProblemIsVisible(screen, defeated, talking);

/**
	Return the text above the campaign card, or empty text.

	A level that cannot open comes first, because the player has just asked for it.
	Otherwise the text warns a player who built something in Creative: every start from
	this menu loads a new level, and the building is not saved.
**/
function campaignMenuNotice(catalog:RuntimeUiCatalog, locale:LocaleCursor, board:LevelProblemBoard, erasesBuilding:Bool):String
	return board.current() != null ? board.text(catalog, locale,
		AdventurePlayer) : erasesBuilding ? line(catalog, locale, "level-problem.erases-building", []) : "";

/**
	Return the short text for one problem.

	A player reads that it is not their fault and what to do next. A creator in Test
	Play reads which rule stopped and why. A player in Creative reads what still works,
	because the menu does not start that level again.
**/
function levelProblemText(catalog:RuntimeUiCatalog, locale:LocaleCursor, problem:LevelProblem, reader:LevelProblemReader):String
	return switch problem {
		case RulesStopped(failure):
			switch reader {
				case AdventurePlayer: line(catalog, locale, "level-problem.rules-stopped", []);
				case CreativePlayer: line(catalog, locale, "level-problem.rules-stopped-creative", []);
				case LevelCreator: stoppedRuleText(catalog, locale, failure);
			};
		case RulesBusy: line(catalog, locale, "level-problem.rules-busy", []);
		case NextLevelUnavailable(_): line(catalog, locale, "level-problem.next-level", []);
		case ChosenLevelUnavailable(_): line(catalog, locale, "level-problem.chosen-level", []);
		case ExitInTestPlay(exit): line(catalog, locale, "level-problem.exit-in-test", [shownName(exit)]);
	};

/**
	Return the small sign that stays while the rules of a level are stopped.

	A door or an exit then does nothing, also long after the message went away. The
	sign tells the player again that this is not their fault and what to do.
**/
function stoppedLevelSign(catalog:RuntimeUiCatalog, locale:LocaleCursor, reader:LevelProblemReader):String
	return line(catalog, locale, switch reader {
		case AdventurePlayer: "level-problem.sign";
		case CreativePlayer: "level-problem.sign-creative";
		case LevelCreator: "level-problem.sign-creator";
	}, []);

/**
	Return the help line for the way back to the menu.

	In Adventure the level starts again without the blocks that the player placed, so the
	line says that before the player decides. Creative goes on with the same level, so its
	line promises no new start. It warns that an adventure would replace the building.
**/
function leaveLevelText(catalog:RuntimeUiCatalog, locale:LocaleCursor, gamepad:Bool, reader:LevelProblemReader):String
	return line(catalog, locale,
		reader == CreativePlayer ? (gamepad ? "level-problem.leave-creative-gamepad" : "level-problem.leave-creative") : gamepad ? "level-problem.leave-gamepad" : "level-problem.leave",
		[]);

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
		case ExitInTestPlay(exit): "Test Play stays in its level at exit " + exit.text() + ".";
	};

/** Return every catalog key that this module can use, so a test can find a missing one. */
function requiredLevelProblemMessageIds():Array<MessageId>
	return [
		new MessageId("level-problem.chosen-level"),
		new MessageId("level-problem.erases-building"),
		new MessageId("level-problem.exit-in-test"),
		new MessageId("level-problem.leave"),
		new MessageId("level-problem.leave-creative"),
		new MessageId("level-problem.leave-creative-gamepad"),
		new MessageId("level-problem.leave-gamepad"),
		new MessageId("level-problem.next-level"),
		new MessageId("level-problem.rules-busy"),
		new MessageId("level-problem.rules-stopped"),
		new MessageId("level-problem.rules-stopped-creative"),
		new MessageId("level-problem.sign"),
		new MessageId("level-problem.sign-creative"),
		new MessageId("level-problem.sign-creator"),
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
		case ExitInTestPlay(_): right.match(ExitInTestPlay(_));
	};

private inline function line(catalog:RuntimeUiCatalog, locale:LocaleCursor, id:String, arguments:Array<String>):String
	return catalog.format(locale, new MessageId(id), arguments);

/**
	Give the hint that a talk comes too late to be read.

	The advice is the last part of the sentence. Long names are shortened, so that
	the advice stays inside the sentence of Ivvy, also in a small window.
**/
function lostTalkText(catalog:RuntimeUiCatalog, locale:LocaleCursor, lost:LostTalk):String
	return catalog.format(locale, lostTalkMessage(lost).message, [
		shownName(lost.rule, HINT_NAME_LENGTH),
		shownName(lost.dialogue, HINT_NAME_LENGTH)
	]);

/** Say that a talk or a rule still needs a thing that the creator just deleted. */
function stillUsedText(catalog:RuntimeUiCatalog, locale:LocaleCursor, message:EditorScreenMessage, deleted:ScenarioId):String
	return catalog.format(locale, message.messageId(), [shownName(deleted, HINT_NAME_LENGTH)]);

/** Shorten a very long name for the screen; the log keeps the full name. */
private function shownName(id:ScenarioId, longest:Int = SHOWN_NAME_LENGTH):String {
	final name = id.text();
	return name.length <= longest ? name : name.substring(0, longest - 3) + "...";
}
