package caxecraft.localization;

import caxecraft.editor.EditorFlowCardLibrary.EditorFlowChoiceUnavailable;
import caxecraft.editor.EditorFlowProjection.EditorFlowUiMessage;
import caxecraft.localization.UiTypes.LocaleCursor;
import caxecraft.localization.UiTypes.UiMessage;
import caxecraft.scenario.CaxeFlow.FlowValueKind;

/**
	Explain what would make a disabled rule choice usable. The card library
	decides which prerequisite is missing. Both the picker and its font check
	use this translation so instructions match the buttons under More.
**/
function choiceRequirement(catalog:RuntimeUiCatalog, locale:LocaleCursor, reason:EditorFlowChoiceUnavailable):String {
	final key:UiMessage = switch reason {
		case MissingWorldReference: UiMessage.NeedObject;
		case MissingActorReference: UiMessage.NeedActor;
		case MissingEntityReference: UiMessage.NeedEnemy;
		case MissingZoneReference: return placementHint(catalog, locale, UiMessage.EditorTrigger);
		case LostZoneReference: return catalog.format(locale, EditorRuleMessage.GoneMessage.messageId(), []);
		case MissingCheckpointReference: return placementHint(catalog, locale, UiMessage.EditorCheckpoint);
		case MissingStatefulObjectReference: UiMessage.NeedObjectState;
		case MissingDialogueReference: UiMessage.NeedDialogue;
		case MissingJournalReference: UiMessage.NeedJournal;
		case MissingObjectiveReference: UiMessage.NeedObjective;
		case MissingVariableReference(kind):
			return definitionHint(catalog, locale, switch kind {
				case FlagValue: AddFlagMessage;
				case CounterValue: AddCounterMessage;
				case StateValue: AddStateMessage;
			});
		case MissingSequenceReference: return definitionHint(catalog, locale, AddSequenceMessage);
		case MissingTimerReference: UiMessage.NeedTimer;
		case MissingCampaignExitReference: UiMessage.NeedExit;
		case MissingBlockContent: UiMessage.NeedBlock;
		case MissingItemContent: UiMessage.NeedItem;
		case MissingStateContent: UiMessage.NeedState;
		case MissingEffectContent: UiMessage.NeedEffect;
		case MissingSignalContent: UiMessage.NeedSignal;
		case EventHasNoActorContext: UiMessage.NeedActorEvent;
		case EventHasNoSweptContext: UiMessage.NeedCrossing;
		case NestedChoiceNotAllowed: UiMessage.NeedNested;
	};
	return catalog.text(locale, key);
}

/** Use the actual command and menu captions, including their localized spelling. */
private function definitionHint(catalog:RuntimeUiCatalog, locale:LocaleCursor, command:EditorFlowUiMessage):String
	return catalog.format(locale, EditorFlowUiMessage.NeedDefinitionMessage.messageId(), [
		catalog.format(locale, EditorScreenMessage.MoreMessage.messageId(), []),
		catalog.text(locale, UiMessage.EditorAdvanced),
		catalog.format(locale, command.messageId(), [])
	]);

/** A trigger or checkpoint must exist in the world before a rule can name it. */
private function placementHint(catalog:RuntimeUiCatalog, locale:LocaleCursor, tool:UiMessage):String
	return catalog.format(locale, EditorFlowUiMessage.NeedPlacementMessage.messageId(), [
		catalog.format(locale, EditorScreenMessage.MoreMessage.messageId(), []),
		catalog.text(locale, tool)
	]);
