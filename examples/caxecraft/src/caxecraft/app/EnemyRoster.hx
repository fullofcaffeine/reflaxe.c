package caxecraft.app;

import caxecraft.app.ActivePlayableLevel.PlayableLevelView;
import caxecraft.app.AtlasLayout.actorHeight;
import caxecraft.app.GameplayMessage.gameplayMessageId;
import caxecraft.content.RuntimeLevelLoader.RuntimeLevelPresentation;
import caxecraft.domain.ActorControllerPhase;
import caxecraft.domain.ActorControllerState;
import caxecraft.domain.Character;
import caxecraft.domain.EntityId;
import caxecraft.domain.GameSession;
import caxecraft.domain.Vitals.isDefeated;
import caxecraft.scenario.LocaleId;

/**
	Reads every combat enemy of the active level once per tick or frame.

	A level can hold any number of enemies, including none (haxe_c-xge.20.4.15).
	The game loop needs the same few facts about all of them: each committed
	character, its controller phase, whether any enemy still stands, and which
	enemy deserves the heads-up display (HUD) warning. This module derives those
	facts from the authoritative `GameSession`, so the loop holds one list
	instead of one hard-wired enemy, and an empty list is an ordinary, valid
	state: there is simply nothing to fight.

	These are module-level functions, not a class: the roster has no identity or
	lifetime of its own. Each call reads the session and returns a new list that
	callers replace as a whole and never change in place, so a later tick cannot
	see an observation from an older generation.
	See `docs/haxe-code-architecture.md` for the module-function guideline.
**/
/** One enemy as the game loop sees it after a committed tick. */
typedef EnemyObservation = {
	/** Runtime identity used for damage and controller events. */
	final entityId:EntityId;

	/** Validated atlas selected by the enemy's content profile. */
	final presentationAsset:String;

	/** Validated first atlas cell; phase poses use later cells. */
	final presentationCellIndex:Int;

	/** Standing height stays fixed when the controller changes poses. */
	final standingHeight:Float;

	/** Committed character copied from the session. */
	final character:Character;

	/** Committed controller phase copied from the session. */
	final phase:ActorControllerPhase;
}

/**
	What the heads-up display (HUD) warning banner announces this frame.

	`alertFor` is the only place that decides which controller phases warn the
	player and how. The HUD only turns each case into a message and a colour, so
	a phase cannot warn in one place and stay silent in the other. A closed enum,
	not a flag plus a value that means nothing when the flag is off, makes the
	HUD's `switch` handle every case. It carries no payload, so haxe.c stores it
	in `HudView` as a plain C enum and the frame view allocates nothing.
**/
enum EnemyAlert {
	/** No standing enemy is in a warning phase, including in a level with no enemy. */
	Calm;

	/** An enemy is winding up or roaring before an attack. */
	WindingUp;

	/** An enemy is chasing or charging the player. */
	Approaching;

	/** An enemy's attack, such as a tail sweep, can hit the player now. */
	Attacking;

	/** An enemy is stunned and open to a sword strike. */
	Vulnerable;
}

/**
	Observe every listed enemy in authored order.

	Returns null when a listed enemy is missing from the session or has no
	controller state. That means the view and the session disagree, which the
	caller treats as an ownership failure. A level without enemies returns an
	empty list.
**/
function observeEnemies(session:GameSession, level:PlayableLevelView, states:Array<ActorControllerState>):Null<Array<EnemyObservation>> {
	final observed:Array<EnemyObservation> = [];
	for (index in 0...level.enemyActorCount()) {
		final id = level.enemyActorIdAt(index);
		final character = session.readCharacter(id);
		if (!character.id.isValid())
			return null;
		var phase = ActorControllerPhase.Resting;
		var standingHeight = 0.0;
		for (state in states)
			if (state.characterId == id) {
				phase = state.phase;
				standingHeight = actorHeight(state.profile);
				break;
			}
		if (standingHeight <= 0)
			return null;
		observed.push({
			entityId: id,
			presentationAsset: level.enemyActorPresentationAssetAt(index),
			presentationCellIndex: level.enemyActorPresentationCellAt(index),
			standingHeight: standingHeight,
			character: character,
			phase: phase
		});
	}
	return observed;
}

/** True when at least one enemy is not defeated; false for a level without enemies. */
function anyEnemyStanding(enemies:Array<EnemyObservation>):Bool {
	for (enemy in enemies)
		if (!isDefeated(enemy.character.vitals))
			return true;
	return false;
}

/** Committed characters of every listed enemy, in authored order. */
function enemyCharacters(enemies:Array<EnemyObservation>):Array<Character> {
	final characters:Array<Character> = [];
	for (enemy in enemies)
		characters.push(enemy.character);
	return characters;
}

/**
	Choose the warning that the HUD announces this frame.

	Only a standing enemy whose phase `alertFor` classifies as a warning
	qualifies. When several qualify, the nearest one wins, and authored order
	breaks a tie, so a resting enemy nearby never hides a charging one farther
	away. With no qualifying enemy, including in a level without enemies, the
	result is `Calm`.
**/
function alertEnemy(enemies:Array<EnemyObservation>, playerX:Float, playerZ:Float):EnemyAlert {
	var selected = Calm;
	var selectedDistance = 0.0;
	for (enemy in enemies) {
		final alert = alertFor(enemy.phase);
		if (isDefeated(enemy.character.vitals) || alert == Calm)
			continue;
		final dx = enemy.character.body.x - playerX;
		final dz = enemy.character.body.z - playerZ;
		final distance = dx * dx + dz * dz;
		if (selected == Calm || distance < selectedDistance) {
			selected = alert;
			selectedDistance = distance;
		}
	}
	return selected;
}

/**
	Return the words of one warning, or empty text when the HUD shows none.

	A level without a text for the warning shows no warning. The upper panel is then
	free for the sign of a reached goal, so both the drawing and that sign ask here.
**/
function enemyAlertText(presentation:RuntimeLevelPresentation, alert:EnemyAlert, locale:LocaleId):String {
	final message = switch alert {
		case Calm: return "";
		case WindingUp: GameplayMessage.EnemyWindup;
		case Approaching: GameplayMessage.EnemyAlert;
		case Attacking: GameplayMessage.EnemyHitWarning;
		case Vulnerable: GameplayMessage.EnemyVulnerable;
	};
	return presentation.message(gameplayMessageId(message), locale);
}

/**
	The warning that one controller phase raises, or `Calm` for a phase that
	needs none. The exhaustive `switch` makes a new phase choose its warning here.
**/
function alertFor(phase:ActorControllerPhase):EnemyAlert {
	return switch phase {
		case Windup | Roaring: WindingUp;
		case Chasing | Charging: Approaching;
		case TailSweep: Attacking;
		case Stunned: Vulnerable;
		case Stationary | Resting | Wandering | Returning | Recovering | Defeated: Calm;
	};
}
