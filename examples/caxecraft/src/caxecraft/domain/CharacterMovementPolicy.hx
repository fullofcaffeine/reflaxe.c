package caxecraft.domain;

/**
	Closed choice for how the local player may move in one game session.

	It stands beside `CharacterDamagePolicy`, because they answer two questions: a
	game mode can forbid harm and still forbid flight. A Boolean would work today, but
	`MayFly` says at the call site what is allowed. The application chooses the value
	from the game mode; keys and recordings can only ask for a flight.
**/
enum abstract CharacterMovementPolicy(Int) {
	/** Walk, run, jump, and swim. Every wish to fly is refused. */
	var GroundOnly = 0;

	/** Also fly, when the player asks for it. */
	var MayFly = 1;
}
