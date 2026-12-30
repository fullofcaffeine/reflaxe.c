package caxecraft.qa;

import caxecraft.editor.EditorFlowCardLibrary.EditorFlowChoiceUnavailable;
import caxecraft.localization.EditorChoiceHelp.choiceRequirement;
import caxecraft.editor.EditorFlowProjection.EditorFlowUiMessage;
import caxecraft.localization.EditorRuleMessage;
import caxecraft.localization.EditorScreenMessage;
import caxecraft.localization.RuntimeUiCatalog;
import caxecraft.localization.UiTypes.LocaleCursor;
import caxecraft.localization.UiTypes.UiMessage;
import caxecraft.scenario.CaxeFlow.FlowValueKind;

/**
	Exercise the same disabled choices in the language and font checks.
	Include all three variable kinds because they point to different buttons.
**/
function choiceBlockers():Array<EditorFlowChoiceUnavailable>
	return [
		MissingWorldReference,
		MissingActorReference,
		MissingEntityReference,
		MissingZoneReference,
		LostZoneReference,
		MissingCheckpointReference,
		MissingStatefulObjectReference,
		MissingDialogueReference,
		MissingJournalReference,
		MissingObjectiveReference,
		MissingVariableReference(FlagValue),
		MissingVariableReference(CounterValue),
		MissingVariableReference(StateValue),
		MissingSequenceReference,
		MissingTimerReference,
		MissingCampaignExitReference,
		MissingBlockContent,
		MissingItemContent,
		MissingStateContent,
		MissingEffectContent,
		MissingSignalContent,
		EventHasNoActorContext,
		EventHasNoSweptContext,
		NestedChoiceNotAllowed
	];

/** A missing checkpoint, an incompatible event and a nested choice each need their own advice. */
function choiceHelpIsComplete(catalog:RuntimeUiCatalog, locale:LocaleCursor):Bool {
	final observed:Array<String> = [];
	for (reason in choiceBlockers()) {
		final text = choiceRequirement(catalog, locale, reason);
		if (text.length == 0 || text.indexOf("{") >= 0 || observed.indexOf(text) >= 0)
			return false;
		observed.push(text);
	}
	final more = catalog.format(locale, EditorScreenMessage.MoreMessage.messageId(), []);
	final advanced = catalog.text(locale, UiMessage.EditorAdvanced);
	final number = catalog.format(locale, EditorFlowUiMessage.AddCounterMessage.messageId(), []);
	return showsSteps(choiceRequirement(catalog, locale, MissingZoneReference), [more, catalog.text(locale, UiMessage.EditorTrigger)])
		&& choiceRequirement(catalog, locale, LostZoneReference) == catalog.format(locale, EditorRuleMessage.GoneMessage.messageId(), [])
		&& showsSteps(choiceRequirement(catalog, locale, MissingCheckpointReference), [more, catalog.text(locale, UiMessage.EditorCheckpoint)])
		&& showsSteps(choiceRequirement(catalog, locale, MissingVariableReference(CounterValue)), [more, advanced, number])
		&& choiceRequirement(catalog, locale, EventHasNoActorContext) == catalog.text(locale, UiMessage.NeedActorEvent)
		&& choiceRequirement(catalog, locale, NestedChoiceNotAllowed) == catalog.text(locale, UiMessage.NeedNested);
}

/** Follow the button names in order without prescribing the words between them. */
private function showsSteps(hint:String, buttons:Array<String>):Bool {
	var start = 0;
	for (button in buttons) {
		final at = hint.indexOf(button, start);
		if (button.length == 0 || at < 0)
			return false;
		start = at + button.length;
	}
	return true;
}
