package caxecraft.app;

#if c
import caxecraft.editor.EditorChoiceWindow;
import caxecraft.editor.EditorFlowReferences.collectActionFlowReferences;
import caxecraft.editor.EditorFlowReferences.collectEventFlowReferences;
import caxecraft.editor.EditorFlowReferences.collectPredicateFlowReferences;
import caxecraft.scenario.CaxeFlowActionRegistry.allFlowActionIds;
import caxecraft.scenario.CaxeFlowActionRegistry.flowActionId;
import caxecraft.scenario.CaxeFlowEventRegistry.allFlowEventIds;
import caxecraft.scenario.CaxeFlowEventRegistry.flowEventId;
import caxecraft.scenario.CaxeFlowPredicateRegistry.allFlowPredicateIds;
import caxecraft.scenario.CaxeFlowPredicateRegistry.flowPredicateId;
import caxecraft.localization.UiTypes.UiMessage;
import caxecraft.app.EditorPointer.contains;
import caxecraft.app.EditorLayout.editorPickerPanel;
import caxecraft.app.EditorLayout.editorChoiceRowWidth;
import caxecraft.app.EditorLayout.editorChoiceHelpWidth;
import caxecraft.editor.EditorFlowCardLibrary.EditorFlowChoiceUnavailable;
import caxecraft.localization.EditorChoiceHelp.choiceRequirement;
import caxecraft.app.EditorObjectRenderer.EditorRenderResources;
import caxecraft.app.EditorPointer.EditorPointer;
import caxecraft.app.EditorLayout.area as editorArea;
import caxecraft.app.EditorWidgets.dialogButton;
import caxecraft.app.EditorWidgets.drawEditorDialog;
import caxecraft.app.EditorWidgets.editorColor;
import caxecraft.app.EditorWidgets.shortEditorText;
import caxecraft.editor.EditorFlowAuthoring.EditorFlowCardAddress;
import caxecraft.editor.EditorFlowCardLibrary.EditorFlowActionChoice;
import caxecraft.editor.EditorFlowCardLibrary.EditorFlowContentChoices;
import caxecraft.editor.EditorFlowCardLibrary.EditorFlowEventChoice;
import caxecraft.editor.EditorFlowCardLibrary.EditorFlowPredicateChoice;
import caxecraft.editor.EditorFlowCardLibrary.actionCardChoices;
import caxecraft.editor.EditorFlowCardLibrary.documentFlowReferenceChoices;
import caxecraft.editor.EditorFlowCardLibrary.eventCardChoices;
import caxecraft.editor.EditorFlowCardLibrary.predicateCardChoices;
import caxecraft.editor.EditorFlowProjection.EditorFlowUiMessage;
import caxecraft.editor.EditorFlowProjection.actionFlowCardText;
import caxecraft.editor.EditorFlowProjection.eventFlowCardText;
import caxecraft.editor.EditorFlowProjection.predicateFlowCardText;
import caxecraft.editor.EditorFlowReferences.EditorFlowReferenceRole;
import caxecraft.localization.RuntimeUiCatalog;
import caxecraft.localization.UiTypes.LocaleCursor;
import caxecraft.scenario.CaxeFlow.FlowAction;
import caxecraft.scenario.CaxeFlow.FlowEvent;
import caxecraft.scenario.CaxeFlow.FlowPredicate;
import caxecraft.scenario.MessageId;
import caxecraft.scenario.Scenario;
import caxecraft.scenario.ScenarioId;
import caxecraft.app.HudLayout.textBox;
import caxecraft.app.HudLayout.HudRectangle;
import caxecraft.app.EditorPointer.pointsAt;
import caxecraft.app.EditorPointer.tappedIn;
import caxecraft.app.EditorWidgets.drawEditorPlate;
import caxecraft.app.EditorWidgets.dialogTextSize;
import raylib.Color;
import raylib.Raylib;

/**
	Draws the registry-derived CaxeFlow modal without owning editor mutations.

	The stateful editor screen supplies one copy-owned draft and applies the typed
	result through `EditorSession`. Keeping drawing here makes the large palette an
	independent compiler unit and prevents Raygui state from becoming a second
	document model.
**/
/** The canonical card address currently shown by the library modal. */
enum CaxecraftFlowCardPanelTarget {
	NoFlowCardPanel;
	WhenFlowCardPanel(zone:Null<ScenarioId>, rule:ScenarioId);
	IfFlowCardPanel(zone:Null<ScenarioId>, rule:ScenarioId);
	DoFlowCardPanel(zone:Null<ScenarioId>, rule:ScenarioId, actionIndex:Int);
	InsertDoFlowCardPanel(zone:Null<ScenarioId>, rule:ScenarioId, actionIndex:Int);
	NestedIfFlowCardPanel(zone:Null<ScenarioId>, rule:ScenarioId, path:Array<Int>);
	NestedDoFlowCardPanel(zone:Null<ScenarioId>, rule:ScenarioId, parentActionIndex:Int, choiceIndex:Int, actionIndex:Int);
	SequenceDoFlowCardPanel(sequence:ScenarioId, actionIndex:Int);
	InsertSequenceDoFlowCardPanel(sequence:ScenarioId, actionIndex:Int);
}

/** One complete selection returned to the editor controller. */
enum CaxecraftFlowCardPanelAction {
	KeepFlowCardPanel;
	CloseFlowCardPanel;
	SelectFlowEvent(zone:Null<ScenarioId>, rule:ScenarioId, value:FlowEvent);
	SelectFlowPredicate(zone:Null<ScenarioId>, rule:ScenarioId, path:Null<Array<Int>>, value:FlowPredicate);
	SelectFlowAction(zone:Null<ScenarioId>, rule:ScenarioId, actionIndex:Int, choiceIndex:Int, nestedActionIndex:Int, insert:Bool, value:FlowAction);
	SelectFlowSequenceAction(sequence:ScenarioId, actionIndex:Int, insert:Bool, value:FlowAction);
}

/** Three non-text pictures that identify the WHEN, IF, and DO card families. */
private enum FlowCardFamilyIcon {
	WhenCardIcon;
	IfCardIcon;
	DoCardIcon;
}

/** One revision-bound document reference shown by the second modal. */
enum CaxecraftFlowDocumentPanelTarget {
	NoFlowDocumentPanel;
	FlowDocumentPanel(zone:Null<ScenarioId>, rule:ScenarioId, card:EditorFlowCardAddress, referenceIndex:Int, role:EditorFlowReferenceRole, revision:Int);
}

/** One document-picker result returned without mutating screen state. */
enum CaxecraftFlowDocumentPanelAction {
	KeepFlowDocumentPanel;
	CloseFlowDocumentPanel;
	SelectFlowDocumentReference(zone:Null<ScenarioId>, rule:ScenarioId, card:EditorFlowCardAddress, referenceIndex:Int, role:EditorFlowReferenceRole,
		revision:Int, value:ScenarioId);
}

/** True while one card-library address owns the modal. */
function flowCardPanelOpen(target:CaxecraftFlowCardPanelTarget):Bool
	return switch target {
		case NoFlowCardPanel: false;
		case _: true;
	};

/** True while one document-reference address owns the modal. */
function flowDocumentPanelOpen(target:CaxecraftFlowDocumentPanelTarget):Bool
	return switch target {
		case NoFlowDocumentPanel: false;
		case _: true;
	};

/**
	Reveal the saved value, including its arguments. A template with the same
	kind can point at a different thing, so selecting the check only closes.
**/
function openSavedCard(window:EditorChoiceWindow, target:CaxecraftFlowCardPanelTarget, draft:Scenario, catalog:RuntimeUiCatalog, locale:LocaleCursor):Void {
	window.open(-1);
	switch target {
		case NoFlowCardPanel | InsertDoFlowCardPanel(_, _, _) | InsertSequenceDoFlowCardPanel(_, _):
		case WhenFlowCardPanel(_, id):
			final rule = findRule(draft, id);
			if (rule != null) {
				final text = eventFlowCardText(rule.event);
				window.open(allFlowEventIds().indexOf(flowEventId(rule.event)), catalog.format(locale, text.message, text.arguments));
			}
		case IfFlowCardPanel(_, id):
			final rule = findRule(draft, id);
			if (rule != null)
				openCondition(window, rule.predicate, catalog, locale);
		case NestedIfFlowCardPanel(_, id, path):
			final rule = findRule(draft, id);
			if (rule == null)
				return;
			var value = rule.predicate;
			for (at in path)
				switch value {
					case All(parts) | AnyOf(parts) if (at >= 0 && at < parts.length): value = parts[at];
					case Not(child) if (at == 0): value = child;
					case _: return;
				}
			openCondition(window, value, catalog, locale);
		case DoFlowCardPanel(_, id, at):
			final rule = findRule(draft, id);
			if (rule != null)
				openAction(window, rule.actions, at, catalog, locale);
		case NestedDoFlowCardPanel(_, id, parent, choice, at):
			final rule = findRule(draft, id);
			if (rule != null && parent >= 0 && parent < rule.actions.length)
				switch rule.actions[parent] {
					case ChooseSeeded(_, choices) if (choice >= 0 && choice < choices.length):
						openAction(window, choices[choice].actions, at, catalog, locale);
					case _:
				}
		case SequenceDoFlowCardPanel(id, at):
			for (sequence in draft.flow.sequences)
				if (sequence.id.text() == id.text())
					openAction(window, sequence.actions, at, catalog, locale);
	}
}

/** The registry order is the same for ready and unavailable entries. */
private function openAction(window:EditorChoiceWindow, actions:Array<FlowAction>, index:Int, catalog:RuntimeUiCatalog, locale:LocaleCursor):Void {
	if (index < 0 || index >= actions.length)
		return;
	final value = actions[index];
	final text = actionFlowCardText(value);
	window.open(allFlowActionIds().indexOf(flowActionId(value)), catalog.format(locale, text.message, text.arguments));
}

/** Use the actual condition, including the chosen child of a group. */
private function openCondition(window:EditorChoiceWindow, value:FlowPredicate, catalog:RuntimeUiCatalog, locale:LocaleCursor):Void {
	final text = predicateFlowCardText(value);
	window.open(allFlowPredicateIds().indexOf(flowPredicateId(value)), catalog.format(locale, text.message, text.arguments));
}

/** Resolve the current reference in the same traversal order as the edit. */
function savedDocumentRow(target:CaxecraftFlowDocumentPanelTarget, draft:Scenario):Int {
	switch target {
		case NoFlowDocumentPanel:
		case FlowDocumentPanel(_, id, card, at, role, _):
			final rule = findRule(draft, id);
			if (rule == null)
				return -1;
			final refs = switch card {
				case WhenCardAddress: collectEventFlowReferences(rule.event);
				case IfCardAddress: collectPredicateFlowReferences(rule.predicate);
				case DoCardAddress(index): index < 0 || index >= rule.actions.length ? [] : collectActionFlowReferences(rule.actions[index]);
			}
			if (at < 0 || at >= refs.length)
				return -1;
			final choices = documentFlowReferenceChoices(draft, role);
			for (index in 0...choices.length)
				if (choices[index].text() == refs[at].id.text())
					return index;
	}
	return -1;
}

/** Return the registry-derived row count for keyboard and controller traversal. */
function flowCardPanelChoiceCount(target:CaxecraftFlowCardPanelTarget, draft:Scenario, content:EditorFlowContentChoices):Int
	return switch target {
		case NoFlowCardPanel: 0;
		case WhenFlowCardPanel(_, rule): eventCardChoices(draft, content, findRule(draft, rule)).length;
		case IfFlowCardPanel(_, rule) | NestedIfFlowCardPanel(_, rule, _):
			final current = findRule(draft, rule);
			current == null ? 0 : predicateCardChoices(draft, current.event, content).length;
		case DoFlowCardPanel(_, rule, _) | InsertDoFlowCardPanel(_, rule, _): actionCardChoices(draft, rule, content, false).length;
		case NestedDoFlowCardPanel(_, rule, _, _, _): actionCardChoices(draft, rule, content, true).length;
		case SequenceDoFlowCardPanel(sequence,
			_) | InsertSequenceDoFlowCardPanel(sequence, _): actionCardChoices(draft, sequence, content, false, sequence).length;
	};

/** Convert one highlighted card row into the same typed action as a mouse click. */
function flowCardPanelActionAt(target:CaxecraftFlowCardPanelTarget, draft:Scenario, content:EditorFlowContentChoices,
		selection:Int):CaxecraftFlowCardPanelAction {
	if (selection < 0)
		return KeepFlowCardPanel;
	return switch target {
		case NoFlowCardPanel:
			CloseFlowCardPanel;
		case WhenFlowCardPanel(zone, rule):
			final choices = eventCardChoices(draft, content, findRule(draft, rule));
			if (selection >= choices.length) KeepFlowCardPanel; else switch choices[selection] {
				case ReadyEventChoice(_, value): SelectFlowEvent(zone, rule, value);
				case UnavailableEventChoice(_, _): KeepFlowCardPanel;
			}
		case IfFlowCardPanel(zone, rule):
			predicatePanelAction(zone, rule, null, draft, content, selection);
		case NestedIfFlowCardPanel(zone, rule, path):
			predicatePanelAction(zone, rule, path, draft, content, selection);
		case DoFlowCardPanel(zone, rule, actionIndex):
			actionPanelAction(zone, rule, actionIndex, -1, -1, false, false, draft, content, selection);
		case InsertDoFlowCardPanel(zone, rule, actionIndex):
			actionPanelAction(zone, rule, actionIndex, -1, -1, true, false, draft, content, selection);
		case NestedDoFlowCardPanel(zone, rule, parentActionIndex, choiceIndex, actionIndex):
			actionPanelAction(zone, rule, parentActionIndex, choiceIndex, actionIndex, false, true, draft, content, selection);
		case SequenceDoFlowCardPanel(sequence, actionIndex):
			sequenceActionPanelAction(sequence, actionIndex, false, draft, content, selection);
		case InsertSequenceDoFlowCardPanel(sequence, actionIndex):
			sequenceActionPanelAction(sequence, actionIndex, true, draft, content, selection);
	};
}

/** Resolve one reusable-sequence action from the same executable registry. */
private function sequenceActionPanelAction(sequence:ScenarioId, actionIndex:Int, insert:Bool, draft:Scenario, content:EditorFlowContentChoices,
		selection:Int):CaxecraftFlowCardPanelAction {
	final choices = actionCardChoices(draft, sequence, content, false, sequence);
	if (selection >= choices.length)
		return KeepFlowCardPanel;
	return switch choices[selection] {
		case ReadyActionChoice(_, value): SelectFlowSequenceAction(sequence, actionIndex, insert, value);
		case UnavailableActionChoice(_, _): KeepFlowCardPanel;
	};
}

/** Return the role-filtered row count for document-reference traversal. */
function flowDocumentPanelChoiceCount(target:CaxecraftFlowDocumentPanelTarget, draft:Scenario):Int
	return switch target {
		case NoFlowDocumentPanel: 0;
		case FlowDocumentPanel(_, _, _, _, role, _): documentFlowReferenceChoices(draft, role).length;
	};

/** Convert one highlighted document row into the same result as a mouse click. */
function flowDocumentPanelActionAt(target:CaxecraftFlowDocumentPanelTarget, draft:Scenario, selection:Int):CaxecraftFlowDocumentPanelAction {
	if (selection < 0)
		return KeepFlowDocumentPanel;
	return switch target {
		case NoFlowDocumentPanel:
			CloseFlowDocumentPanel;
		case FlowDocumentPanel(zone, rule, card, referenceIndex, role, revision):
			final choices = documentFlowReferenceChoices(draft, role);
			selection >= choices.length ? KeepFlowDocumentPanel : SelectFlowDocumentReference(zone, rule, card, referenceIndex, role, revision,
				choices[selection]);
	};
}

/** Resolve one root or nested predicate row without duplicating registry facts. */
private function predicatePanelAction(zone:Null<ScenarioId>, rule:ScenarioId, path:Null<Array<Int>>, draft:Scenario, content:EditorFlowContentChoices,
		selection:Int):CaxecraftFlowCardPanelAction {
	final current = findRule(draft, rule);
	if (current == null)
		return CloseFlowCardPanel;
	final choices = predicateCardChoices(draft, current.event, content);
	if (selection >= choices.length)
		return KeepFlowCardPanel;
	return switch choices[selection] {
		case ReadyPredicateChoice(_, value): SelectFlowPredicate(zone, rule, path, value);
		case UnavailablePredicateChoice(_, _): KeepFlowCardPanel;
	};
}

/** Resolve one top-level or weighted action row from the executable registry. */
private function actionPanelAction(zone:Null<ScenarioId>, rule:ScenarioId, actionIndex:Int, choiceIndex:Int, nestedActionIndex:Int, insert:Bool, nested:Bool,
		draft:Scenario, content:EditorFlowContentChoices, selection:Int):CaxecraftFlowCardPanelAction {
	final choices = actionCardChoices(draft, rule, content, nested);
	if (selection >= choices.length)
		return KeepFlowCardPanel;
	return switch choices[selection] {
		case ReadyActionChoice(_, value): SelectFlowAction(zone, rule, actionIndex, choiceIndex, nestedActionIndex, insert, value);
		case UnavailableActionChoice(_, _): KeepFlowCardPanel;
	};
}

/** Draw one complete card palette and return at most one typed user decision. */
function drawFlowCardPanel(ui:UiText, pointer:EditorPointer, resources:EditorRenderResources, catalog:RuntimeUiCatalog, locale:LocaleCursor,
		target:CaxecraftFlowCardPanelTarget, draft:Scenario, content:EditorFlowContentChoices, window:EditorChoiceWindow, width:Int,
		height:Int):CaxecraftFlowCardPanelAction {
	final panel = editorPickerPanel(width, height, false);
	final panelWidth = panel.width;
	final panelHeight = panel.height;
	final left = panel.x;
	final top = panel.y;
	drawEditorDialog(ui, resources, width, height, editorArea(left, top, panelWidth, panelHeight), catalog.text(locale, switch target {
		case WhenFlowCardPanel(_, _): UiMessage.EditorPickWhen;
		case IfFlowCardPanel(_, _) | NestedIfFlowCardPanel(_, _, _): UiMessage.EditorPickIf;
		case _: UiMessage.EditorPickThen;
	}));
	if (dialogButton(ui, pointer, editorArea(left + panelWidth - 116, top + 5, 96, 32),
		catalog.format(locale, EditorFlowUiMessage.CancelMessage.messageId(), []), Cream))
		return CloseFlowCardPanel;
	final rowLeft = left + 22;
	final rowTop = top + 52;
	final rowWidth = editorChoiceRowWidth(panel);
	final visibleRows = visiblePaletteRows(panelHeight);
	if (window.current >= window.first
		&& window.current < window.first + visibleRows
		&& tappedIn(pointer, editorArea(rowLeft, rowTop + (window.current - window.first) * 38, rowWidth, 32)))
		return CloseFlowCardPanel;
	return switch target {
		case NoFlowCardPanel: CloseFlowCardPanel;
		case WhenFlowCardPanel(zone,
			rule): drawEventRows(ui, pointer, catalog, locale, zone, rule, draft, content, window, visibleRows, rowLeft, rowTop, rowWidth);
		case IfFlowCardPanel(zone, rule):
			final current = findRule(draft, rule);
			current == null ? CloseFlowCardPanel : drawPredicateRows(ui, pointer, catalog, locale, zone, rule, null, current.event, draft, content, window,
				visibleRows, rowLeft, rowTop, rowWidth);
		case DoFlowCardPanel(zone, rule, actionIndex):
			drawActionRows(ui, pointer, catalog, locale, zone, rule, actionIndex, -1, -1, false, draft, content, window, visibleRows, rowLeft, rowTop,
				rowWidth);
		case InsertDoFlowCardPanel(zone, rule, actionIndex):
			drawActionRows(ui, pointer, catalog, locale, zone, rule, actionIndex, -1, -1, true, draft, content, window, visibleRows, rowLeft, rowTop, rowWidth);
		case NestedIfFlowCardPanel(zone, rule, path):
			final current = findRule(draft, rule);
			current == null ? CloseFlowCardPanel : drawPredicateRows(ui, pointer, catalog, locale, zone, rule, path, current.event, draft, content, window,
				visibleRows, rowLeft, rowTop, rowWidth);
		case NestedDoFlowCardPanel(zone, rule, parentActionIndex, choiceIndex, actionIndex):
			drawActionRows(ui, pointer, catalog, locale, zone, rule, parentActionIndex, choiceIndex, actionIndex, false, draft, content, window, visibleRows,
				rowLeft, rowTop, rowWidth);
		case SequenceDoFlowCardPanel(sequence, actionIndex):
			drawSequenceActionRows(ui, pointer, catalog, locale, sequence, actionIndex, false, draft, content, window, visibleRows, rowLeft, rowTop, rowWidth);
		case InsertSequenceDoFlowCardPanel(sequence, actionIndex):
			drawSequenceActionRows(ui, pointer, catalog, locale, sequence, actionIndex, true, draft, content, window, visibleRows, rowLeft, rowTop, rowWidth);
	};
}

/** Draw the role-filtered identities already present in the map. */
function drawFlowDocumentPanel(ui:UiText, pointer:EditorPointer, resources:EditorRenderResources, catalog:RuntimeUiCatalog, locale:LocaleCursor,
		target:CaxecraftFlowDocumentPanelTarget, draft:Scenario, window:EditorChoiceWindow, width:Int, height:Int):CaxecraftFlowDocumentPanelAction {
	final panel = editorPickerPanel(width, height, true);
	final panelWidth = panel.width;
	final panelHeight = panel.height;
	final left = panel.x;
	final top = panel.y;
	drawEditorDialog(ui, resources, width, height, editorArea(left, top, panelWidth, panelHeight),
		catalog.format(locale, EditorFlowUiMessage.DocumentPickerMessage.messageId(), []));
	if (dialogButton(ui, pointer, editorArea(left + panelWidth - 116, top + 5, 96, 32),
		catalog.format(locale, EditorFlowUiMessage.CancelMessage.messageId(), []), Cream))
		return CloseFlowDocumentPanel;
	return switch target {
		case NoFlowDocumentPanel: CloseFlowDocumentPanel;
		case FlowDocumentPanel(zone, rule, card, referenceIndex, role, revision):
			final choices = documentFlowReferenceChoices(draft, role);
			if (choices.length == 0)
				ui.draw(catalog.format(locale, EditorFlowUiMessage.UnavailableMessage.messageId(), []), left + 28, top + 64, 18, Color.rgba(255, 154, 112));
			var selected:Null<ScenarioId> = null;
			final visibleRows = visibleDocumentRows(panelHeight);
			drawListRail(ui, pointer, window, choices.length, visibleRows, editorArea(left + panelWidth - 44, top + 58, 26, visibleRows * 34 - 6));
			final start = window.first;
			final end = minimum(choices.length, start + visibleRows);
			for (index in start...end) {
				final rowTop = top + 58 + (index - start) * 34;
				if (dialogButton(ui, pointer, editorArea(left + 46, rowTop, panelWidth - 102, 28), choices[index].text(),
					index == window.focus ? Sun : Cream)) {
					if (index == window.current)
						return CloseFlowDocumentPanel;
					selected = choices[index];
				}
				if (index == window.current)
					drawCheck(left + 17, rowTop + 2);
			}
			selected == null ? KeepFlowDocumentPanel : SelectFlowDocumentReference(zone, rule, card, referenceIndex, role, revision, selected);
	};
}

/** Draw one complete value for each canonical event descriptor. */
private function drawEventRows(ui:UiText, pointer:EditorPointer, catalog:RuntimeUiCatalog, locale:LocaleCursor, zone:Null<ScenarioId>, rule:ScenarioId,
		draft:Scenario, content:EditorFlowContentChoices, window:EditorChoiceWindow, visibleRows:Int, left:Int, top:Int,
		width:Int):CaxecraftFlowCardPanelAction {
	final choices = eventCardChoices(draft, content, findRule(draft, rule));
	drawListRail(ui, pointer, window, choices.length, visibleRows, editorArea(left + width + 12, top, 26, visibleRows * 38 - 6));
	final start = window.first;
	final end = minimum(choices.length, start + visibleRows);
	for (index in start...end)
		switch choices[index] {
			case ReadyEventChoice(descriptor, value):
				final text = eventFlowCardText(value);
				if (drawRow(ui, pointer, catalog, locale, left, top + (index - start) * 38, width, catalog.format(locale, text.message, text.arguments),
					descriptor.editorHelp, WhenCardIcon, window, index, Color.rgba(210, 105, 230)))
					return SelectFlowEvent(zone, rule, value);
			case UnavailableEventChoice(descriptor, reason):
				drawUnavailableRow(ui, catalog, locale, left, top + (index - start) * 38, width, descriptor.editorHelp, reason, WhenCardIcon, window, index,
					Color.rgba(210, 105, 230));
		}
	return KeepFlowCardPanel;
}

/** Draw one complete value for each canonical predicate descriptor. */
private function drawPredicateRows(ui:UiText, pointer:EditorPointer, catalog:RuntimeUiCatalog, locale:LocaleCursor, zone:Null<ScenarioId>, rule:ScenarioId,
		path:Null<Array<Int>>, event:FlowEvent, draft:Scenario, content:EditorFlowContentChoices, window:EditorChoiceWindow, visibleRows:Int, left:Int,
		top:Int, width:Int):CaxecraftFlowCardPanelAction {
	final choices = predicateCardChoices(draft, event, content);
	drawListRail(ui, pointer, window, choices.length, visibleRows, editorArea(left + width + 12, top, 26, visibleRows * 38 - 6));
	final start = window.first;
	final end = minimum(choices.length, start + visibleRows);
	for (index in start...end)
		switch choices[index] {
			case ReadyPredicateChoice(descriptor, value):
				final text = predicateFlowCardText(value);
				if (drawRow(ui, pointer, catalog, locale, left, top + (index - start) * 38, width, catalog.format(locale, text.message, text.arguments),
					descriptor.editorHelp, IfCardIcon, window, index, Color.rgba(84, 191, 205)))
					return SelectFlowPredicate(zone, rule, path, value);
			case UnavailablePredicateChoice(descriptor, reason):
				drawUnavailableRow(ui, catalog, locale, left, top + (index - start) * 38, width, descriptor.editorHelp, reason, IfCardIcon, window, index,
					Color.rgba(84, 191, 205));
		}
	return KeepFlowCardPanel;
}

/** Draw top-level or weighted-branch actions from one registry. */
private function drawActionRows(ui:UiText, pointer:EditorPointer, catalog:RuntimeUiCatalog, locale:LocaleCursor, zone:Null<ScenarioId>, rule:ScenarioId,
		actionIndex:Int, choiceIndex:Int, nestedActionIndex:Int, insert:Bool, draft:Scenario, content:EditorFlowContentChoices, window:EditorChoiceWindow,
		visibleRows:Int, left:Int, top:Int, width:Int):CaxecraftFlowCardPanelAction {
	final nested = choiceIndex >= 0;
	final choices = actionCardChoices(draft, rule, content, nested);
	drawListRail(ui, pointer, window, choices.length, visibleRows, editorArea(left + width + 12, top, 26, visibleRows * 38 - 6));
	final start = window.first;
	final end = minimum(choices.length, start + visibleRows);
	for (index in start...end)
		switch choices[index] {
			case ReadyActionChoice(descriptor, value):
				final text = actionFlowCardText(value);
				if (drawRow(ui, pointer, catalog, locale, left, top + (index - start) * 38, width, catalog.format(locale, text.message, text.arguments),
					descriptor.editorHelp, DoCardIcon, window, index, Color.rgba(111, 174, 91)))
					return SelectFlowAction(zone, rule, actionIndex, choiceIndex, nestedActionIndex, insert, value);
			case UnavailableActionChoice(descriptor, reason):
				drawUnavailableRow(ui, catalog, locale, left, top + (index - start) * 38, width, descriptor.editorHelp, reason, DoCardIcon, window, index,
					Color.rgba(111, 174, 91));
		}
	return KeepFlowCardPanel;
}

/** Draw sequence actions from the same registry without pretending a sequence is a rule. */
private function drawSequenceActionRows(ui:UiText, pointer:EditorPointer, catalog:RuntimeUiCatalog, locale:LocaleCursor, sequence:ScenarioId, actionIndex:Int,
		insert:Bool, draft:Scenario, content:EditorFlowContentChoices, window:EditorChoiceWindow, visibleRows:Int, left:Int, top:Int,
		width:Int):CaxecraftFlowCardPanelAction {
	final choices = actionCardChoices(draft, sequence, content, false, sequence);
	drawListRail(ui, pointer, window, choices.length, visibleRows, editorArea(left + width + 12, top, 26, visibleRows * 38 - 6));
	final start = window.first;
	final end = minimum(choices.length, start + visibleRows);
	for (index in start...end)
		switch choices[index] {
			case ReadyActionChoice(descriptor, value):
				final text = actionFlowCardText(value);
				if (drawRow(ui, pointer, catalog, locale, left, top + (index - start) * 38, width, catalog.format(locale, text.message, text.arguments),
					descriptor.editorHelp, DoCardIcon, window, index, Color.rgba(111, 174, 91)))
					return SelectFlowSequenceAction(sequence, actionIndex, insert, value);
			case UnavailableActionChoice(descriptor, reason):
				drawUnavailableRow(ui, catalog, locale, left, top + (index - start) * 38, width, descriptor.editorHelp, reason, DoCardIcon, window, index,
					Color.rgba(111, 174, 91));
		}
	return KeepFlowCardPanel;
}

/** Draw one localized sentence, data-owned help, and a stable family picture. */
private function drawRow(ui:UiText, pointer:EditorPointer, catalog:RuntimeUiCatalog, locale:LocaleCursor, left:Int, top:Int, width:Int, label:String,
		help:MessageId, icon:FlowCardFamilyIcon, window:EditorChoiceWindow, index:Int, color:Color):Bool {
	final selected = window.focus == index;
	final current = window.current == index;
	final labelWidth = Std.int(width * 0.45);
	final area:HudRectangle = {
		x: left,
		y: top,
		width: labelWidth,
		height: 32
	};
	final helpWidth = width - labelWidth - 16;
	final hint = catalog.format(locale, help, []);
	if (selected)
		Raylib.DrawRectangle(left - 9, top - 2, width + 10, 36, editorColor(Bark));
	Raylib.DrawRectangle(left - 7, top + 2, 4, 28, color);
	drawEditorPlate(area, selected ? Sun : pointsAt(pointer, editorArea(left, top, width, 32)) ? Light : Cream, Copper);
	Raylib.DrawRectangle(left + 4, top + 5, 24, 22, editorColor(Slate));
	drawFlowCardFamilyIcon(icon, left + 8, top + 6, color);
	if (current)
		drawCheck(left + 4, top + 4);
	ui.draw(shortEditorText(ui, current ? window.caption : label, 16, labelWidth - 44), left + 34, top + 7, 16, editorColor(Ink));
	final size = dialogTextSize(ui, hint, 16, helpWidth);
	ui.drawIn(hint, textBox(left + labelWidth + 14, top, helpWidth, 34, size, size + 1, true), editorColor(Cream));
	return tappedIn(pointer, editorArea(left, top, width, 32));
}

/**
	A disabled row cannot supply the arguments for a playable sentence.
	Show its complete description above the next step. A saved choice still
	owns its caption and check mark. This drawing path cannot submit an edit.
**/
private function drawUnavailableRow(ui:UiText, catalog:RuntimeUiCatalog, locale:LocaleCursor, left:Int, top:Int, width:Int, help:MessageId,
		reason:EditorFlowChoiceUnavailable, icon:FlowCardFamilyIcon, window:EditorChoiceWindow, index:Int, color:Color):Void {
	if (window.focus == index) {
		// A gold rim shows keyboard focus while the gray face still says the choice is unavailable.
		Raylib.DrawRectangle(left - 10, top - 3, width + 13, 38, editorColor(Sun));
		Raylib.DrawRectangle(left - 8, top - 1, width + 9, 34, editorColor(Bark));
	}
	Raylib.DrawRectangle(left - 7, top + 2, 4, 28, color);
	Raylib.DrawRectangle(left, top, width, 32, editorColor(Stone));
	final current = window.current == index;
	if (current)
		drawCheck(left + 4, top + 4);
	else {
		Raylib.DrawRectangle(left + 4, top + 5, 24, 22, editorColor(Slate));
		drawFlowCardFamilyIcon(icon, left + 8, top + 6, editorColor(Stone));
	}
	final room = editorChoiceHelpWidth(width);
	final description = current ? window.caption : catalog.format(locale, help, []);
	final hint = choiceRequirement(catalog, locale, reason);
	ui.draw(shortEditorText(ui, description, 14, room), left + 34, top + 1, 14, editorColor(Ink));
	ui.draw(shortEditorText(ui, hint, 14, room), left + 34, top + 17, 14, editorColor(Ink));
}

/** Maximum complete card rows that fit without clipping the modal. */
private inline function visiblePaletteRows(panelHeight:Int):Int
	return maximum(1, Std.int((panelHeight - 70) / 38));

/** Maximum complete document rows that fit without clipping the modal. */
private inline function visibleDocumentRows(panelHeight:Int):Int
	return maximum(1, Std.int((panelHeight - 78) / 34));

/** A tick marks the saved value independently of keyboard focus and hover. */
private function drawCheck(x:Int, y:Int):Void {
	Raylib.DrawRectangle(x, y, 24, 24, editorColor(DarkLeaf));
	for (line in 0...3) {
		Raylib.DrawLine(x + 4, y + 11 + line, x + 9, y + 16 + line, editorColor(Cream));
		Raylib.DrawLine(x + 9, y + 16 + line, x + 20, y + 5 + line, editorColor(Cream));
	}
}

/** Drag from the press offset or tap the track to page without choosing a card. */
private function drawListRail(ui:UiText, pointer:EditorPointer, window:EditorChoiceWindow, count:Int, rows:Int, rail:HudRectangle):Void {
	window.fit(count, rows);
	if (count <= rows)
		return;
	final thumb = maximum(32, Std.int(rail.height * rows / count));
	final travel = rail.height - thumb;
	if (travel <= 0)
		return;
	final last = count - rows;
	final top = rail.y + Std.int(window.first * travel / last + 0.5);
	if (pointer.pressed && contains(rail, pointer.pressX, pointer.pressY))
		window.grab = pointer.pressY >= top && pointer.pressY < top + thumb ? pointer.pressY - top : -1;
	if (pointer.held
		&& !pointer.ignored
		&& !pointer.second
		&& contains(rail, pointer.pressX, pointer.pressY)
		&& window.grab >= 0)
		window.moveTo(Std.int((pointer.y - rail.y - window.grab) * last / travel + 0.5));
	else if (tappedIn(pointer, rail) && window.grab < 0)
		window.moveTo(window.first + (pointer.y < top ? -rows : rows));
	else if (!pointer.held && pointer.gesture == NoGesture)
		window.scroll(Raylib.GetMouseWheelMove().toFloat());
	final y = rail.y + Std.int(window.first * travel / last + 0.5);
	Raylib.DrawRectangle(rail.x, rail.y, rail.width, rail.height, editorColor(Ink));
	drawEditorPlate(editorArea(rail.x + 1, y, rail.width - 2, thumb), pointsAt(pointer, rail) ? Sun : Cream, Copper);
	for (i in 0...3)
		Raylib.DrawRectangle(rail.x + 6, y + Std.int(thumb / 2) - 6 + 5 * i, rail.width - 12, 2, editorColor(DarkBark));
	ui.drawCentered('${window.first + 1}-${window.first + rows} / $count', rail.x - 190, rail.y - 40, 16, editorColor(Cream));
}

private inline function minimum(left:Int, right:Int):Int
	return left < right ? left : right;

private inline function maximum(left:Int, right:Int):Int
	return left > right ? left : right;

/** Draw one compact family picture from primitives supported by every backend. */
private function drawFlowCardFamilyIcon(icon:FlowCardFamilyIcon, left:Int, top:Int, color:Color):Void {
	final centerX = left + 8;
	final centerY = top + 9;
	switch icon {
		case WhenCardIcon:
			Raylib.DrawCircle(centerX, centerY, c.Float32.fromFloat(3.0), color);
			Raylib.DrawLine(centerX, top, centerX, top + 4, color);
			Raylib.DrawLine(centerX, top + 14, centerX, top + 18, color);
			Raylib.DrawLine(left - 1, centerY, left + 3, centerY, color);
			Raylib.DrawLine(left + 13, centerY, left + 17, centerY, color);
		case IfCardIcon:
			Raylib.DrawLine(centerX, top, left + 16, centerY, color);
			Raylib.DrawLine(left + 16, centerY, centerX, top + 18, color);
			Raylib.DrawLine(centerX, top + 18, left, centerY, color);
			Raylib.DrawLine(left, centerY, centerX, top, color);
			Raylib.DrawCircle(centerX, centerY, c.Float32.fromFloat(2.0), color);
		case DoCardIcon:
			Raylib.DrawLine(left, centerY, left + 15, centerY, color);
			Raylib.DrawLine(left + 10, top + 4, left + 15, centerY, color);
			Raylib.DrawLine(left + 15, centerY, left + 10, top + 14, color);
	}
}

/** Find one rule without retaining another mutable index. */
private function findRule(draft:Scenario, expected:ScenarioId):Null<caxecraft.scenario.CaxeFlow.FlowRule> {
	for (rule in draft.flow.rules)
		if (rule.id.text() == expected.text())
			return rule;
	return null;
}
#end
