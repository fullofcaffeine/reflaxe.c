package caxecraft.app;

import caxecraft.scenario.ScenarioId;

/**
	Owns the device-neutral cursor for one blocking, reloadable conversation.

	The active map still owns line text, speakers, and ordering. This state keeps
	only the current line, reveal progress, and deliberate skip hold. UI elapsed
	time advances the reveal, while fixed simulation can remain stopped.
**/
typedef ConversationState = {
	/** Zero-based line currently shown by the conversation panel. */
	final lineIndex:Int;

	/** Number of source string characters currently visible. */
	final visibleCharacters:Int;

	/** Milliseconds retained until they form another reveal step. */
	final revealRemainderMilliseconds:Int;

	/** Consecutive milliseconds for which the separate skip action was held. */
	final skipHeldMilliseconds:Int;

	/**
		True after the skip action was up once during this conversation.

		Skip shares its key with jump and swim up. A child who jumps into a talk still
		holds that key, and that hold is not a wish to skip.
	**/
	final skipReleased:Bool;
}

/** Result of applying one rendered-frame input sample to a conversation. */
enum ConversationAdvance {
	/** Keep the blocking panel open with this complete next state. */
	ConversationContinues(state:ConversationState);

	/** Close the conversation without advancing any world action. */
	ConversationCloses;
}

/** Talks that can wait behind the open one. No good level needs so many in one tick. */
inline final MAXIMUM_WAITING_TALKS:Int = 8;

/**
	Let one more talk of the same tick wait for its turn.

	Rules can ask for hundreds of talks in one tick. When the places are full, the
	newest talk is dropped and the game goes on, because the first ones belong to what
	the player just did. The result tells whether the talk will be shown.
**/
function queueTalk(waiting:Array<ScenarioId>, dialogue:ScenarioId):Bool {
	if (waiting.length >= MAXIMUM_WAITING_TALKS)
		return false;
	waiting.push(dialogue);
	return true;
}

/** Start one conversation before its first character is visible. */
function beginConversation():ConversationState
	return state(0, 0, 0, 0, false);

/**
	Advance reveal, normal action, and held skip for one UI frame.

	A normal action first completes a partly shown line. A later action advances
	to the next authored line or closes the conversation. Holding the separate
	skip action for 600 milliseconds closes it. A hold that began
	before the conversation does not count until the player lets go. The order of
	the normal action prevents one press from both completing and advancing a line.
**/
function advanceConversation(current:ConversationState, lineLength:Int, lineCount:Int, elapsedMilliseconds:Int, actionPressed:Bool,
		skipHeld:Bool):ConversationAdvance {
	final safeLength = lineLength < 0 ? 0 : lineLength;
	final safeLineCount = lineCount < 1 ? 1 : lineCount;
	final elapsed = elapsedMilliseconds < 0 ? 0 : elapsedMilliseconds;
	final released = current.skipReleased || !skipHeld;
	final held = skipHeld && released ? current.skipHeldMilliseconds + elapsed : 0;
	if (held >= 600)
		return ConversationCloses;

	if (actionPressed) {
		if (current.visibleCharacters < safeLength)
			return ConversationContinues(state(current.lineIndex, safeLength, 0, held, released));
		if (current.lineIndex + 1 >= safeLineCount)
			return ConversationCloses;
		return ConversationContinues(state(current.lineIndex + 1, 0, 0, held, released));
	}

	if (current.visibleCharacters >= safeLength)
		return ConversationContinues(state(current.lineIndex, safeLength, 0, held, released));
	final revealMilliseconds = current.revealRemainderMilliseconds + elapsed;
	var visible = current.visibleCharacters + Std.int(revealMilliseconds / 25);
	if (visible > safeLength)
		visible = safeLength;
	final remainder = visible >= safeLength ? 0 : revealMilliseconds % 25;
	return ConversationContinues(state(current.lineIndex, visible, remainder, held, released));
}

/** Copy scalar state in one place so transitions cannot retain mixed cursors. */
private inline function state(lineIndex:Int, visibleCharacters:Int, revealRemainderMilliseconds:Int, skipHeldMilliseconds:Int,
		skipReleased:Bool):ConversationState
	return {
		lineIndex: lineIndex,
		visibleCharacters: visibleCharacters,
		revealRemainderMilliseconds: revealRemainderMilliseconds,
		skipHeldMilliseconds: skipHeldMilliseconds,
		skipReleased: skipReleased
	};

/**
	Turn the ID of a speaker without a name into a readable label.

	The last part of the ID is the label. The editor adds a number to a new character
	and `copy` with a number to a copy. A child would read "N1" there, so the label of
	`editor.npc-nia.n1.copy.n2` is NIA.
**/
function conversationSpeakerLabel(id:ScenarioId):String {
	final parts = id.text().split(".");
	var last = parts.length - 1;
	while (last > 0 && (parts[last] == "copy" || isCopyNumber(parts[last])))
		last--;
	var name = parts[last];
	if (parts[0] == "editor" && StringTools.startsWith(name, "npc-"))
		name = name.substring(4);
	final output = new StringBuf();
	for (index in 0...name.length) {
		final code = name.charCodeAt(index);
		if (code == 45)
			output.addChar(32);
		else
			output.addChar(code >= 97 && code <= 122 ? code - 32 : code);
	}
	return output.toString();
}

/** True for `n1`, `n2`, and so on, the number that the editor adds to an ID. */
private function isCopyNumber(part:String):Bool {
	if (part.length < 2 || part.charCodeAt(0) != 110)
		return false;
	for (index in 1...part.length) {
		final code = part.charCodeAt(index);
		if (code < 48 || code > 57)
			return false;
	}
	return true;
}
