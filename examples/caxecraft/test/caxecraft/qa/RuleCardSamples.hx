package caxecraft.qa;

import caxecraft.editor.EditorRuleCards.EditorRuleCard;
import caxecraft.editor.EditorRuleCards.EditorRuleCardText;
import caxecraft.editor.EditorRuleCards.EditorRuleLoss;
import caxecraft.editor.EditorRuleCards.EditorRulePart;
import caxecraft.editor.EditorRuleCards.EditorRuleValue;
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
			SentenceCard(SomebodyEntersMessage, [LevelText(name)]),
			SentenceCard(SomebodyLeavesMessage, [LevelText(name)]),
			SentenceCard(DefeatMessage, [LevelText(name)]),
			SentenceCard(CollectMessage, [ItemName(item)]),
			GoneCard(LostThing),
			GoneCard(LostInText)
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
		GoneCard(LostThing),
		GoneCard(LostInText)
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
		SentenceCard(SaySomethingMessage, [LevelText(name)]),
		SentenceCard(ReadSomethingMessage, []),
		SentenceCard(SomethingElseMessage, []),
		GoneCard(LostThing),
		GoneCard(LostWords),
		GoneCard(LostInText)
	];
	for (state in sampleStates())
		texts.push(StateCard(name, state, true));
	return [for (text in texts) sampleCard(ThenWord, ActionPart(0), text)];
}

/** Every part that only the text can change, with the longest word in front of it. */
function sampleRuleTexts(name:String, item:ContentId):Array<EditorRuleCard> {
	final named:EditorRuleValue = LevelText(name);
	final starts:Array<EditorRuleCardText> = [
		AsTextCard(NoteChangesMessage, [named]),
		AsTextCard(GoalChangesMessage, [named]),
		AsTextCard(BlockChangesMessage, [named]),
		AsTextCard(UseItemMessage, [ItemName(item)]),
		AsTextCard(SignalComesMessage, [named]),
		AsTextCard(ClockRingsMessage, [named]),
		AsTextCard(LevelBeginsMessage, []),
		AsTextCard(ExitUsedMessage, [named])
	];
	final conditions:Array<EditorRuleCardText> = [
		AsTextCard(AlwaysTrueMessage, []),
		AsTextCard(AllTrueMessage, [Amount(64)]),
		AsTextCard(NotAllTrueMessage, [Amount(64)]),
		AsTextCard(OneTrueMessage, [Amount(64)]),
		AsTextCard(NoneTrueMessage, [Amount(64)]),
		AsTextCard(NotSoMessage, []),
		AsTextCard(RemembersMessage, [named]),
		AsTextCard(NotRemembersMessage, [named]),
		AsTextCard(RemembersAsMessage, [named, named]),
		AsTextCard(CountIsMessage, [named, Amount(9999)]),
		AsTextCard(CountIsNotMessage, [named, Amount(9999)]),
		AsTextCard(CountUnderMessage, [named, Amount(9999)]),
		AsTextCard(CountUpToMessage, [named, Amount(9999)]),
		AsTextCard(CountOverMessage, [named, Amount(9999)]),
		AsTextCard(CountFromMessage, [named, Amount(9999)]),
		AsTextCard(NotLikeThisMessage, [named, named]),
		AsTextCard(OtherStateMessage, [named, named]),
		AsTextCard(HaveNotMessage, [ItemName(item)]),
		AsTextCard(NumberHeldMessage, [named, ItemName(item)]),
		AsTextCard(GoalSecretMessage, [named]),
		AsTextCard(GoalFailedMessage, [named]),
		AsTextCard(NearMessage, [named, named]),
		AsTextCard(BuildModeMessage, []),
		AsTextCard(AdventureModeMessage, []),
		AsTextCard(DidItMessage, [named]),
		AsTextCard(PlayerDidItMessage, []),
		AsTextCard(RushedMessage, []),
		AsTextCard(NotRushedMessage, [])
	];
	final actions:Array<EditorRuleCardText> = [
		AsTextCard(JournalMessage, [named]),
		AsTextCard(RememberMessage, [named]),
		AsTextCard(ForgetMessage, [named]),
		AsTextCard(RememberAsMessage, [named, named]),
		AsTextCard(SetCountMessage, [named, Amount(9999)]),
		AsTextCard(AddCountMessage, [named, LevelText("-9999")]),
		AsTextCard(OtherGetsMessage, [named, ItemName(item), Amount(9999)]),
		AsTextCard(OtherLosesMessage, [named, ItemName(item), Amount(9999)]),
		AsTextCard(LoseItemMessage, [ItemName(item), Amount(9999)]),
		AsTextCard(CheckpointMessage, [named]),
		AsTextCard(HideGoalMessage, [named]),
		AsTextCard(FailGoalMessage, [named]),
		AsTextCard(EffectMessage, []),
		AsTextCard(SendSignalMessage, [named]),
		AsTextCard(LaterMessage, [LevelText("9999.95")]),
		AsTextCard(StepsMessage, [named]),
		AsTextCard(ChanceMessage, [Amount(64)])
	];
	return [
		for (text in starts)
			sampleCard(WhenWord, EventPart, text)
	].concat([for (text in conditions) sampleCard(OnlyIfWord, ConditionPart(null), text)])
		.concat([for (text in actions) sampleCard(ThenWord, ActionPart(0), text)]);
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
