package caxecraft.app;

import caxecraft.domain.Aquatics.input as aquaticInput;
import caxecraft.domain.CharacterIntent;
import caxecraft.domain.CharacterMovementPolicy;
import caxecraft.domain.GameSession;

/**
	Turns the player's flight controls into one wish, for every kind of input.

	A keyboard, a gamepad, and a recording all give the same three facts: the button for
	flight, a new press of Jump, and the held button for down. This module counts the double
	press of Jump and decides what the held button means. `GameSession` still decides if the
	player may fly at all, so no input can fly in the Adventure.

	The application calls `noteInput` once for each drawn frame and `prepareTick` before each
	game tick. Time is counted in game ticks and not in frames, so a fast and a slow computer
	give the same answer. No part needs a window, so the tests use the same code as the game.
**/
/** Two presses of Jump with at most this many game ticks between them start or end a flight. */
private inline final DOUBLE_JUMP_TICKS:Int = 8;

/** Value of `ticksSinceJump` when no press waits for a second one. */
private inline final NO_JUMP:Int = -1;

/**
	Say how the player may move in this kind of play.

	Only Creative allows flight. Test Play in the editor does not, because it must show the
	creator what a player will meet. A recording allows it only when it says so. Therefore
	an older recording that presses Jump twice still gives its old result.
**/
function playerMovementPolicy(mode:GameMode, editorTestPlay:Bool, inputAllowsFlight:Bool):CharacterMovementPolicy
	return mode == GameMode.Creative
		&& !editorTestPlay
		&& inputAllowsFlight ? CharacterMovementPolicy.MayFly : CharacterMovementPolicy.GroundOnly;

/**
	What the flight controls remember between two frames.

	It is a class because the application keeps exactly one and changes it in place. It holds
	no player and no level, so a new level needs no reset: `prepareTick` gives the permission
	to whichever session runs the tick.
**/
final class FlightControl {
	/** Game ticks since the last single press of Jump, or `NO_JUMP`. */
	var ticksSinceJump:Int = NO_JUMP;

	/** True from the wish to start or end a flight until the next game tick answers it. */
	var toggleWished:Bool = false;

	var downHeld:Bool = false;

	/**
		True after the button for down was released once in this flight.

		Shift means run on the ground and down in the air. A child who runs and starts to fly
		still holds Shift, and must not be pressed back to the ground at once.
	**/
	var downCounts:Bool = false;

	public function new() {}

	/** Take the controls of one drawn frame, in which the player can move. */
	public function noteInput(flyPressed:Bool, jumpPressed:Bool, descendHeld:Bool):Void {
		downHeld = descendHeld;
		if (!descendHeld)
			downCounts = true;
		if (flyPressed) {
			toggleWished = true;
			ticksSinceJump = NO_JUMP;
		} else if (jumpPressed) {
			// The second press is used up, so a third press begins a new pair.
			if (ticksSinceJump >= 0 && ticksSinceJump <= DOUBLE_JUMP_TICKS) {
				toggleWished = true;
				ticksSinceJump = NO_JUMP;
			} else
				ticksSinceJump = 0;
		}
	}

	/** Forget half a double press while a pause, a talk, or a menu owns the controls. */
	public function forgetInput():Void {
		ticksSinceJump = NO_JUMP;
		toggleWished = false;
	}

	/**
		Give the session its movement policy and answer a waiting wish.

		Every tick does this again. A level that was just loaded and a change of the mode
		therefore need no call of their own.
	**/
	public function prepareTick(session:GameSession, policy:CharacterMovementPolicy):Void {
		session.setPlayerMovement(policy);
		if (toggleWished && session.togglePlayerFlight())
			downCounts = !downHeld;
		toggleWished = false;
		if (ticksSinceJump >= 0)
			ticksSinceJump++;
	}

	/**
		Build the wish of the player for one tick, after `prepareTick`.

		On the ground a press of Jump jumps, and in water a held Jump rises. In flight Jump
		rises and the button for down sinks. Nobody runs in flight, so the boot mark stays away
		also when the player flies just above the ground.
	**/
	public function tickIntent(flying:Bool, moveX:Float, moveZ:Float, jumpQueued:Bool, inWater:Bool, riseHeld:Bool, descendHeld:Bool,
			runHeld:Bool):CharacterIntent
		return flying ? aquaticInput(moveX, moveZ, jumpQueued || riseHeld, descendHeld && downCounts,
			false) : aquaticInput(moveX, moveZ, jumpQueued || (inWater && riseHeld), descendHeld, runHeld);
}
