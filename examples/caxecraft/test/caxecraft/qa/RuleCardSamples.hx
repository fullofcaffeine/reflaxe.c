package caxecraft.qa;

import caxecraft.editor.EditorRuleCards.EditorRuleCard;
import caxecraft.editor.EditorRuleCards.EditorRuleCardText;
import caxecraft.editor.EditorRuleCards.EditorRulePart;
import caxecraft.editor.EditorRuleCards.EditorRuleWord;
import caxecraft.scenario.ContentId;

/**
	Makes one example of every rule card, for the check that all words have room.

	Why: the shipped levels do not use every pair of cards, and their names are short. A
	child can combine all of them and can write a very long name.

	How: the lists hold one card for each sentence that a child can read. Each card has its
	own place on the screen, so every combination fits when every card of the lists fits.
**/
/** Every way to begin a rule. */
function sampleRuleStarts(name:String, item:ContentId):Array<EditorRuleCard>
	return [
		for (text in [
			SentenceCard(UseMessage, [LevelText(name)]),
			SentenceCard(TalkMessage, [LevelText(name)]),
			SentenceCard(EnterMessage, [LevelText(name)]),
			SentenceCard(LeaveMessage, [LevelText(name)]),
			SentenceCard(DefeatMessage, [LevelText(name)]),
			SentenceCard(CollectMessage, [ItemName(item)]),
			GoneCard(false),
			GoneCard(true)
		])
			sampleCard(WhenWord, EventPart, text)
	];

/** Every condition. A second condition begins with another word, which is always shorter. */
function sampleRuleConditions(name:String, item:ContentId):Array<EditorRuleCard> {
	final texts:Array<EditorRuleCardText> = [
		SentenceCard(HaveItemMessage, [ItemName(item)]),
		SentenceCard(HaveItemsMessage, [ItemName(item), Amount(9999)]),
		SentenceCard(GoalActiveMessage, [LevelText(name)]),
		SentenceCard(GoalDoneMessage, [LevelText(name)]),
		GoneCard(false),
		GoneCard(true)
	];
	for (state in sampleStates())
		texts.push(StateCard(name, state, false));
	return [for (text in texts) sampleCard(OnlyIfWord, ConditionPart(null), text)];
}

/** Every action. */
function sampleRuleActions(name:String, item:ContentId):Array<EditorRuleCard> {
	final texts:Array<EditorRuleCardText> = [
		SentenceCard(SaysMessage, [LevelText(name), LevelText(name)]),
		SentenceCard(SaysMoreMessage, [LevelText(name), LevelText(name), Amount(128)]),
		SentenceCard(ReadMessage, [LevelText(name)]),
		SentenceCard(ReadMoreMessage, [LevelText(name), Amount(128)]),
		SentenceCard(NewGoalMessage, [LevelText(name)]),
		SentenceCard(FinishGoalMessage, [LevelText(name)]),
		SentenceCard(TravelMessage, [LevelText(name)]),
		SentenceCard(GetItemMessage, [ItemName(item)]),
		SentenceCard(GetItemsMessage, [ItemName(item), Amount(9999)]),
		SentenceCard(AppearsMessage, [LevelText(name)]),
		SentenceCard(DisappearsMessage, [LevelText(name)]),
		GoneCard(false),
		GoneCard(true)
	];
	for (state in sampleStates())
		texts.push(StateCard(name, state, true));
	return [for (text in texts) sampleCard(ThenWord, ActionPart(0), text)];
}

/** The states of the base pack, and one that has no words of its own. */
private function sampleStates():Array<String>
	return ["open", "sealed", "lowered", "raised", "entered", "waiting", "half-asleep"];

private function sampleCard(word:EditorRuleWord, part:EditorRulePart, text:EditorRuleCardText):EditorRuleCard
	return {
		word: word,
		part: part,
		text: text,
		picture: TextPicture,
		target: null
	};
