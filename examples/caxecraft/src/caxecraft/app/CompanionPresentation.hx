package caxecraft.app;

import caxecraft.content.CompanionSprite.CompanionPose;
import caxecraft.domain.CharacterBody;
import caxecraft.domain.Companion.ANSWER_TICKS;
import caxecraft.domain.Companion.CATCH_UP_TICKS;
import caxecraft.domain.Companion.CompanionActivity;
import caxecraft.domain.Companion.CompanionOrder;
import caxecraft.domain.Companion.CompanionPoint;
import caxecraft.domain.Companion.CompanionState;

/**
	Selects what the player sees and reads about a companion.

	The simulation says what the companion does. This module turns that into one pose,
	one drawing position, and at most one short text key. It uses no graphics library,
	so the checks can run it without a window. `CompanionRenderer` draws the result.
**/
/** One pose as the camera sees it. */
typedef CompanionLook = {
	/** Pose whose picture the content pack selects. */
	final pose:CompanionPose;

	/** True when the picture must be mirrored, because the walk goes to the left. */
	final mirrored:Bool;
}

/** Number of ticks in which the purr text stays on the screen. */
private inline final PURR_TEXT_TICKS:Int = 80;

/**
	Choose the pose for one frame, or null while the companion is out of sight.

	`cameraX` and `cameraZ` give the horizontal view direction. A walk can go toward
	the camera, away from it, or across the screen, and each has its own picture.
	A catch-up shows a hop first and nothing after that, so the player can see that
	the companion left on purpose.
**/
function companionLook(state:CompanionState, cameraX:Float, cameraZ:Float):Null<CompanionLook>
	return switch state.activity {
		case Resting: {pose: SittingPose, mirrored: false};
		case Purring: {pose: PurringPose, mirrored: false};
		case CatchingUp: state.activityTicks * 2 < CATCH_UP_TICKS ? {pose: HoppingPose, mirrored: false} : null;
		case Walking | GivingWay | ComingIntoView: walkingLook(state, cameraX, cameraZ);
	};

/** Compare the walk with the view. A picture across the screen is drawn for the right side. */
private function walkingLook(state:CompanionState, cameraX:Float, cameraZ:Float):CompanionLook {
	final away = state.facingX * cameraX + state.facingZ * cameraZ;
	final right = state.facingZ * cameraX - state.facingX * cameraZ;
	final sideways = right < 0.0 ? -right : right;
	if (sideways >= (away < 0.0 ? -away : away))
		return {pose: WalkingRightPose, mirrored: right < 0.0};
	return {pose: away > 0.0 ? WalkingAwayPose : WalkingTowardPose, mirrored: false};
}

/**
	Blend the last two places of the companion for one display frame.

	`fraction` is the part of the next tick that has already passed. A walking
	companion also bounces a little, because there is one picture for each direction.
**/
function companionPosition(state:CompanionState, fraction:Float):CompanionPoint {
	final part = fraction < 0.0 ? 0.0 : fraction > 1.0 ? 1.0 : fraction;
	final walks = state.activity == Walking || state.activity == GivingWay || state.activity == ComingIntoView;
	final bounce = walks && state.activityTicks % 6 < 3 ? 0.03 : 0.0;
	return {
		x: state.previous.x + (state.body.x - state.previous.x) * part,
		y: state.previous.y + (state.body.y - state.previous.y) * part + bounce,
		z: state.previous.z + (state.body.z - state.previous.z) * part
	};
}

/**
	True when the companion is in front of the player and not at the player's feet.

	The simulation has no camera, so it cannot answer this. The level view direction
	is enough here: a companion in this range is inside the picture in the first-person
	and in the third-person view. A wall between them is not examined.
**/
function companionInView(state:CompanionState, player:CharacterBody, lookX:Float, lookZ:Float):Bool {
	final toX = state.body.x - player.x;
	final toZ = state.body.z - player.z;
	final ahead = toX * lookX + toZ * lookZ;
	final aside = toX * lookZ - toZ * lookX;
	final size = Math.sqrt(lookX * lookX + lookZ * lookZ);
	return ahead > 0.8 * size && (aside < 0.0 ? -aside : aside) < ahead;
}

/**
	Name the text to show, or return an empty string when there is nothing to say.

	An answer comes first, because the player just asked. A purr is said once when it
	begins. After that, a companion that can hear the player shows what E does. A
	purr or a request for a companion out of view would only confuse the player.
**/
function companionText(state:CompanionState, canBeAsked:Bool, inView:Bool):String {
	if (state.answerTicks > 0 && state.answerTicks <= ANSWER_TICKS)
		return state.order == FollowPlayer ? "answer-follow" : "answer-stay";
	if (!inView)
		return "";
	if (state.activity == Purring && state.activityTicks < PURR_TEXT_TICKS)
		return "purr";
	if (!canBeAsked)
		return "";
	return state.order == FollowPlayer ? "ask-stay" : "ask-follow";
}

/** True for a text that begins with a key which a gamepad shows differently. */
function companionTextIsRequest(text:String):Bool
	return text == "ask-stay" || text == "ask-follow";

/** Stable name of the current activity for the observation of an automated player. */
function companionActivityName(state:CompanionState):String {
	final order = state.order == FollowPlayer ? "follow" : "stay";
	final activity = switch state.activity {
		case Resting: "resting";
		case Walking: "walking";
		case GivingWay: "giving-way";
		case ComingIntoView: "coming-into-view";
		case CatchingUp: "catching-up";
		case Purring: "purring";
	};
	return order + "-" + activity;
}
