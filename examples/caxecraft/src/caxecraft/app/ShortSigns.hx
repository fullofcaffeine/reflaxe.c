package caxecraft.app;

import caxecraft.app.InteractionPrompt.InteractionPrompt;
import caxecraft.audio.GameAudio.SoundStatus;
import caxecraft.input.ControlPrompts.soundMessage;
import caxecraft.localization.UiTypes.UiMessage;

/** Seconds that a child can read the sign of a reached goal. */
private inline final GOAL_SECONDS:Float = 5.0;

/**
	Seconds that a reached goal may wait for a free place.

	Praise that comes later belongs to the wrong task in the eyes of a child.
**/
private inline final GOAL_WAIT_SECONDS:Float = 5.0;

/** Seconds that the answer to the sound key stays. */
private inline final SOUND_SECONDS:Float = 3.0;

/** Seconds that the sign at an exit stays; it has more words. */
private inline final EXIT_SECONDS:Float = 5.0;

/**
	Say whether the sign of a reached goal must wait in this frame.

	The words of a warning about an enemy use the upper panel, so the sign waits. The
	prompt of a person or a machine uses the lower panel, so it never delays the sign.
	The rule stands here and not in the frame loop, because a test can then play it
	without a window. A new kind of prompt must choose its answer in this `switch`.
**/
function goalSignMustWait(enemyWarning:String, prompt:InteractionPrompt):Bool
	return switch prompt {
		case NoInteractionPrompt | TalkInteractionPrompt | UseInteractionPrompt | PickupInteractionPrompt: enemyWarning.length > 0;
	};

/**
	Short signs for things that a player can otherwise only hear or guess.

	A child who does not hear the goal sound must see that a goal is reached, in
	Adventure and in Creative. A child who presses M must see what the key did.
	A child who walks into an exit in Creative must see why nothing opens.

	This is a class because the signs change over time and have one owner, the
	application. Each sign has its own place. The sound sign and the
	exit sign answer something that the player just did, so they use the panel for short
	answers above the hotbar, and the newer one wins. The goal sign uses the upper panel,
	where only a dangerous enemy comes first. Before, both signs shared the lower
	panel. A goal beside a person or a machine then waited behind "E TALK" or "E USE",
	and the praise came when the player already worked on the next goal.
**/
final class ShortSigns {
	var goalSeconds:Float = 0.0;
	var goalWaitSeconds:Float = 0.0;
	var answerSeconds:Float = 0.0;
	var answer:UiMessage = UiMessage.SoundOn;

	public function new() {}

	/** Announce that the player reached a goal. */
	public function goalReached():Void {
		goalSeconds = GOAL_SECONDS;
		goalWaitSeconds = GOAL_WAIT_SECONDS;
	}

	/** Announce the state after the player pressed the sound key. */
	public function soundChanged(status:SoundStatus):Void {
		answer = soundMessage(status);
		answerSeconds = SOUND_SECONDS;
	}

	/** Say that an exit belongs to the Adventure, because Creative stays in its level. */
	public function exitStaysClosed():Void {
		answer = UiMessage.ExitForAdventure;
		answerSeconds = EXIT_SECONDS;
	}

	/**
		Let real time pass. Only time that shows a sign counts, so a talk cannot hide it.

		`enemyAlert` means that a warning about an enemy uses the upper panel in this
		frame. A goal sign that cannot start for some seconds is dropped, not shown late.
	**/
	public function advance(frameSeconds:Float, visible:Bool, enemyAlert:Bool):Void {
		if (!visible)
			return;
		if (answerSeconds > 0.0)
			answerSeconds -= frameSeconds;
		if (goalSeconds <= 0.0)
			return;
		if (!enemyAlert)
			goalSeconds -= frameSeconds;
		else {
			goalWaitSeconds -= frameSeconds;
			if (goalWaitSeconds <= 0.0)
				goalSeconds = 0.0;
		}
	}

	/** Forget all signs, because the player starts something new. */
	public function clear():Void {
		goalSeconds = 0.0;
		answerSeconds = 0.0;
	}

	/** The short answer that the lower panel shows now, or null. */
	public function answerSign():Null<UiMessage>
		return answerSeconds > 0.0 ? answer : null;

	/** The sign of a reached goal for the upper panel, or null. A warning about an enemy comes first. */
	public function goalSign(enemyAlert:Bool):Null<UiMessage>
		return goalSeconds > 0.0 && !enemyAlert ? UiMessage.GoalReached : null;
}
