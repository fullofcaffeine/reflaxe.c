package caxecraft.app;

import caxecraft.audio.GameAudio.SoundStatus;
import caxecraft.input.ControlPrompts.soundMessage;
import caxecraft.localization.UiTypes.UiMessage;

/** Seconds that a child can read the sign of a reached goal. */
private inline final GOAL_SECONDS:Float = 5.0;

/** Seconds that the answer to the sound key stays. */
private inline final SOUND_SECONDS:Float = 3.0;

/**
	Two short signs for things that a player can otherwise only hear.

	A child who does not hear the goal sound must see that a goal is reached, in
	Adventure and in Creative. A child who presses M must see what the key did.

	This is a class because the signs change over time and have one owner, the
	application. The sound sign is shorter and answers a key, so it comes first. The
	goal sign lets every other short message show first, such as "no room" or the key
	for a talk, and keeps its remaining time until the panel is free.
**/
final class ShortSigns {
	var goalSeconds:Float = 0.0;
	var soundSeconds:Float = 0.0;
	var soundStatus:SoundStatus = SoundOn;

	public function new() {}

	/** Announce that the player reached a goal. */
	public function goalReached():Void
		goalSeconds = GOAL_SECONDS;

	/** Announce the state after the player pressed the sound key. */
	public function soundChanged(status:SoundStatus):Void {
		soundStatus = status;
		soundSeconds = SOUND_SECONDS;
	}

	/**
		Let real time pass. Only time that shows a sign counts, so a talk cannot hide it.

		`panelIsBusy` means that another short message uses the panel in this frame.
	**/
	public function advance(frameSeconds:Float, visible:Bool, panelIsBusy:Bool):Void {
		if (!visible)
			return;
		if (soundSeconds > 0.0)
			soundSeconds -= frameSeconds;
		else if (goalSeconds > 0.0 && !panelIsBusy)
			goalSeconds -= frameSeconds;
	}

	/** Forget both signs, because the player starts something new. */
	public function clear():Void {
		goalSeconds = 0.0;
		soundSeconds = 0.0;
	}

	/** The message to draw now, or null. A busy panel shows its own message instead of the goal. */
	public function current(panelIsBusy:Bool):Null<UiMessage> {
		if (soundSeconds > 0.0)
			return soundMessage(soundStatus);
		return goalSeconds > 0.0 && !panelIsBusy ? UiMessage.GoalReached : null;
	}
}
