package caxecraft.localization;

import caxecraft.scenario.MessageId;

/**
 * Names the short texts of the editor screen and chooses Ivvy's sentence.
 *
 * Why: Ivvy says in one sentence what to do now. "Click" is wrong for a child
 * with a controller, so each kind of device has its own sentences.
 *
 * How: every text is a template in `locales/ui.json`. This module only knows the
 * stable keys and the number of values that each text takes. A touch screen gets
 * its own sentences here when the game supports one.
 */
enum abstract EditorScreenMessage(String) {
	var WorldsMessage = "editor.screen.worlds";
	var MoreMessage = "editor.screen.more";
	var UnsavedMessage = "editor.screen.unsaved";
	var SayHandMouse = "editor.say.hand.mouse";
	var SayBlocksMouse = "editor.say.blocks.mouse";
	var SayDigMouse = "editor.say.dig.mouse";
	var SayPutMouse = "editor.say.put.mouse";
	var SayMoveMouse = "editor.say.move.mouse";
	var SayHandKey = "editor.say.hand.key";
	var SayBlocksKey = "editor.say.blocks.key";
	var SayDigKey = "editor.say.dig.key";
	var SayPutKey = "editor.say.put.key";
	var SayMoveKey = "editor.say.move.key";
	var SayChooseKey = "editor.say.choose.key";

	/** A deleted thing is still a speaker of a talk. */
	var SayStillInTalk = "editor.say.still-in-talk";

	/** A deleted thing is still a part of a rule. */
	var SayStillInRule = "editor.say.still-in-rule";

	/** The same, when no other thing shows this rule. The list of the world then has it. */
	var SayStillInOtherRules = "editor.say.still-in-other-rules";

	/** Remove on a whole rule also takes the parts that are written as text. */
	var SayRuleWithText = "editor.say.rule-with-text";

	var SayRuleRemoved = "editor.say.rule-removed";

	/** A change gave one place its own copy of shared sentences. */
	var SayWordsCopied = "editor.say.words-copied";

	/** The character has a talk rule, so the screen shows this one instead of a second. */
	var SayTalkIsHere = "editor.say.talk-is-here";

	/** The game has no event for the chosen thing. */
	var SayNoRuleBegins = "editor.say.no-rule-begins";

	/** Saving an unfinished rule would silently discard the open question. */
	var SayFinishRule = "editor.say.finish-rule";

	/** A pickup rule runs for all items of the same kind. */
	var SayRuleForAll = "editor.say.rule-for-all";

	/** The level cannot hold another rule, action, or talk. */
	var SayNoMoreRoom = "editor.say.no-more-room";

	/** A world keeps exactly one player start, so a delete or a copy of it is refused. */
	var SayOneStart = "editor.say.one-start";

	/** The player has one companion, so a second one is refused. */
	var SayOneCompanion = "editor.say.one-companion";

	/** Side of a card with the place, the turns, copy, and delete. */
	var CardChangeMessage = "editor.card.change";

	/** Side of a card with the rules that name the thing. */
	var CardRulesMessage = "editor.card.rules";

	/** Side of the card of a character with its sentences. */
	var CardSayMessage = "editor.card.say";

	/** Button for one more sentence. */
	var WordsAddMessage = "editor.words.add";

	/** Button that takes the shown sentence away. */
	var WordsRemoveMessage = "editor.words.remove";

	/** The game cannot show the whole sentence at once. */
	var WordsTooLongMessage = "editor.words.too-long";

	/** The field cannot hold a sentence that came from the Text workspace. */
	var WordsLockedMessage = "editor.words.locked";

	/** The letters that the name of a thing can have. */
	var SayThingLetters = "editor.say.thing-letters";

	/** The world did not take the typed sentence. */
	var SayWordsRefused = "editor.say.words-refused";

	/** The Rules side of a thing without rules. */
	var CardNoRulesMessage = "editor.card.no-rules";

	/** Narrow one closed key to the catalog boundary. */
	public inline function messageId():MessageId
		return new MessageId(this);
}

/** The device that the player used last. */
enum abstract EditorHelpDevice(Int) {
	var MouseHelp = 0;
	var KeyboardHelp = 1;
	var PadHelp = 2;
}

/**
 * Decide which device the sentences speak about after one frame.
 *
 * The last used device wins. Only one case needs care: a player with a mouse also
 * holds W to walk, and the tools must stay at the mouse. So an ordinary key ends the
 * help for a gamepad, but not the help for the mouse.
 */
function nextEditorHelpDevice(before:EditorHelpDevice, used:{
	final mouse:Bool;
	final focusKey:Bool;
	final anyKey:Bool;
	final pad:Bool;
}):EditorHelpDevice
	return if (used.pad) PadHelp else if (used.focusKey) KeyboardHelp else if (used.mouse) MouseHelp else if (used.anyKey && before == PadHelp)
		KeyboardHelp else before;

/** What the next tap in the world does. */
enum abstract EditorHelpTopic(Int) {
	var ChooseThing = 0;
	var PutBlock = 1;
	var DigBlock = 2;
	var PutThing = 3;
	var MoveThing = 4;
}

/** Name the key that confirms on one device. The mouse has no such key. */
function editorConfirmKey(device:EditorHelpDevice):String
	return switch device {
		case MouseHelp: "";
		case KeyboardHelp: "Enter";
		case PadHelp: "A";
	};

/**
 * Choose the sentence for one topic and device.
 *
 * With keys, a sentence about the world is true only while the chosen tool also
 * has the focus. Otherwise the confirm key presses the marked button.
 */
function editorHelpMessage(topic:EditorHelpTopic, device:EditorHelpDevice, toolFocused:Bool):EditorScreenMessage {
	if (device == MouseHelp)
		return switch topic {
			case ChooseThing: SayHandMouse;
			case PutBlock: SayBlocksMouse;
			case DigBlock: SayDigMouse;
			case PutThing: SayPutMouse;
			case MoveThing: SayMoveMouse;
		};
	if (!toolFocused)
		return SayChooseKey;
	return switch topic {
		case ChooseThing: SayHandKey;
		case PutBlock: SayBlocksKey;
		case DigBlock: SayDigKey;
		case PutThing: SayPutKey;
		case MoveThing: SayMoveKey;
	};
}

/** Return the number of values that a text takes: a key, a name, or both. */
function editorScreenArgumentCount(message:EditorScreenMessage):Int
	return switch message {
		case WorldsMessage | MoreMessage | SayHandMouse | SayBlocksMouse | SayDigMouse | SayMoveMouse | SayOneStart | SayOneCompanion | CardChangeMessage |
			CardRulesMessage | CardNoRulesMessage | CardSayMessage | WordsAddMessage | WordsRemoveMessage | WordsTooLongMessage | WordsLockedMessage |
			SayWordsRefused | SayRuleWithText | SayRuleRemoved | SayWordsCopied | SayTalkIsHere | SayNoRuleBegins | SayRuleForAll | SayFinishRule |
			SayNoMoreRoom | SayThingLetters: 0;
		case UnsavedMessage | SayPutMouse | SayHandKey | SayBlocksKey | SayDigKey | SayMoveKey | SayChooseKey | SayStillInTalk | SayStillInRule |
			SayStillInOtherRules: 1;
		case SayPutKey: 2;
	};

/** Return every key, so that a check can ask for each text in both languages. */
function allEditorScreenMessages():Array<EditorScreenMessage>
	return [
		WorldsMessage,
		MoreMessage,
		UnsavedMessage,
		SayHandMouse,
		SayBlocksMouse,
		SayDigMouse,
		SayPutMouse,
		SayMoveMouse,
		SayHandKey,
		SayBlocksKey,
		SayDigKey,
		SayPutKey,
		SayMoveKey,
		SayChooseKey,
		SayStillInTalk,
		SayStillInRule,
		SayStillInOtherRules,
		SayRuleWithText,
		SayRuleRemoved,
		SayWordsCopied,
		SayThingLetters,
		SayTalkIsHere,
		SayNoRuleBegins,
		SayRuleForAll,
		SayFinishRule,
		SayNoMoreRoom,
		SayOneStart,
		SayOneCompanion,
		CardChangeMessage,
		CardRulesMessage,
		CardNoRulesMessage,
		CardSayMessage,
		WordsAddMessage,
		WordsRemoveMessage,
		WordsTooLongMessage,
		WordsLockedMessage,
		SayWordsRefused
	];
