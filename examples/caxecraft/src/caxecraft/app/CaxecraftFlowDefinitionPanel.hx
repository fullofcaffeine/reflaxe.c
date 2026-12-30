package caxecraft.app;

#if c
import caxecraft.app.EditorObjectRenderer.EditorRenderResources;
import caxecraft.app.EditorPointer.EditorPointer;
import caxecraft.app.EditorLayout.area as editorArea;
import caxecraft.app.EditorWidgets.dialogButton;
import caxecraft.app.EditorWidgets.drawEditorDialog;
import caxecraft.app.EditorWidgets.editorColor;
import caxecraft.app.EditorWidgets.shortEditorText;
import caxecraft.app.HudLayout.HudRectangle;
import caxecraft.app.HudLayout.HudTextBox;
import caxecraft.app.HudLayout.textBox;
import caxecraft.editor.EditorFlowAuthoring.EditorFlowSequenceAuthoringResult;
import caxecraft.editor.EditorFlowAuthoring.EditorFlowSequenceEdit;
import caxecraft.editor.EditorFlowAuthoring.editFlowSequence;
import caxecraft.editor.EditorFlowDefinitions.EditorFlowVariableEdit;
import caxecraft.editor.EditorFlowDefinitions.editFlowParameter;
import caxecraft.editor.EditorFlowDefinitions.editFlowVariable;
import caxecraft.editor.EditorFlowDefinitions.flowVariableIsReferenced;
import caxecraft.editor.EditorFlowDefinitions.flowParameterIsReferenced;
import caxecraft.editor.EditorFlowDefinitions.nextFlowSequence;
import caxecraft.editor.EditorFlowDefinitions.nextFlowParameter;
import caxecraft.editor.EditorFlowDefinitions.nextFlowVariable;
import caxecraft.editor.EditorFlowSequenceSignature.EditorFlowParameterEdit;
import caxecraft.editor.EditorFlowProjection.EditorFlowUiMessage;
import caxecraft.localization.UiTypes.UiMessage;
import caxecraft.editor.EditorFlowProjection.actionFlowCardText;
import caxecraft.editor.EditorTypes.EditorCommand;
import caxecraft.localization.RuntimeUiCatalog;
import caxecraft.localization.UiTypes.LocaleCursor;
import caxecraft.scenario.CaxeFlow.FlowAction;
import caxecraft.scenario.CaxeFlow.FlowParameter;
import caxecraft.scenario.CaxeFlow.FlowScope;
import caxecraft.scenario.CaxeFlow.FlowSequence;
import caxecraft.scenario.CaxeFlow.FlowValue;
import caxecraft.scenario.CaxeFlow.FlowVariable;
import caxecraft.scenario.ContentId;
import caxecraft.scenario.Scenario;
import caxecraft.scenario.ScenarioId;
import caxecraft.scenario.ScenarioId.isValidScenarioIdText;
import caxecraft.app.EditorWidgets.drawEditorField;
import raygui.GuiResult;
import raygui.GuiTextBoxState;
import raylib.Color;
import raylib.KeyboardKey;
import raylib.Raylib;

/**
	Draws Advanced Flow declarations without owning a parallel document.

	Each visible row retains its typed variable, sequence, or action address.
	Buttons return one canonical `EditorCommand` or a request to open the shared
	action-card library. Referenced variables keep their kind and scope locked so
	a visual click cannot invalidate typed rules; their initial value remains
	editable. Advanced Text continues to expose exact IDs and parameters.
**/
/** One stable selectable row in the declaration modal. */
enum CaxecraftFlowDefinitionRow {
	AddFlagDefinitionRow;
	AddCounterDefinitionRow;
	AddStateDefinitionRow;
	AddSequenceDefinitionRow;
	VariableDefinitionRow(index:Int, variable:FlowVariable);
	SequenceDefinitionRow(index:Int, sequence:FlowSequence);
	AddSequenceParameterRow(sequenceIndex:Int, sequence:FlowSequence);
	AddSequenceActionRow(sequenceIndex:Int, sequence:FlowSequence);
	SequenceParameterDefinitionRow(sequenceIndex:Int, parameterIndex:Int, sequence:FlowSequence, parameter:FlowParameter);
	SequenceActionDefinitionRow(sequenceIndex:Int, actionIndex:Int, sequence:FlowSequence, action:FlowAction);
}

/** One declaration whose stable identity is being edited in a temporary field. */
enum CaxecraftFlowDefinitionRenameTarget {
	NoFlowDefinitionRename;
	VariableDefinitionRename(id:ScenarioId);
	SequenceDefinitionRename(id:ScenarioId);
	ParameterDefinitionRename(sequence:ScenarioId, parameterIndex:Int, id:ScenarioId);
}

/** One complete user decision returned to the editor controller. */
enum CaxecraftFlowDefinitionPanelAction {
	KeepFlowDefinitionPanel;
	CloseFlowDefinitionPanel;
	ApplyFlowDefinition(command:EditorCommand);
	OpenFlowSequenceAction(sequence:ScenarioId, actionIndex:Int, insert:Bool);
	BeginFlowDefinitionRename(target:CaxecraftFlowDefinitionRenameTarget);
	CommitFlowDefinitionRename(target:CaxecraftFlowDefinitionRenameTarget, value:String);
	CancelFlowDefinitionRename;
}

/** Project controls and declarations in one deterministic keyboard order. */
function flowDefinitionRows(draft:Scenario, states:Array<ContentId>):Array<CaxecraftFlowDefinitionRow> {
	final result:Array<CaxecraftFlowDefinitionRow> = [AddFlagDefinitionRow, AddCounterDefinitionRow];
	if (states.length > 0)
		result.push(AddStateDefinitionRow);
	result.push(AddSequenceDefinitionRow);
	for (index in 0...draft.flow.variables.length)
		result.push(VariableDefinitionRow(index, draft.flow.variables[index]));
	for (sequenceIndex in 0...draft.flow.sequences.length) {
		final sequence = draft.flow.sequences[sequenceIndex];
		result.push(SequenceDefinitionRow(sequenceIndex, sequence));
		result.push(AddSequenceParameterRow(sequenceIndex, sequence));
		result.push(AddSequenceActionRow(sequenceIndex, sequence));
		for (parameterIndex in 0...sequence.parameters.length)
			result.push(SequenceParameterDefinitionRow(sequenceIndex, parameterIndex, sequence, sequence.parameters[parameterIndex]));
		for (actionIndex in 0...sequence.actions.length)
			result.push(SequenceActionDefinitionRow(sequenceIndex, actionIndex, sequence, sequence.actions[actionIndex]));
	}
	return result;
}

/** Convert semantic activation of one selected row into a typed edit. */
function flowDefinitionActionAt(draft:Scenario, states:Array<ContentId>, selection:Int):CaxecraftFlowDefinitionPanelAction {
	final rows = flowDefinitionRows(draft, states);
	if (selection < 0 || selection >= rows.length)
		return KeepFlowDefinitionPanel;
	return switch rows[selection] {
		case AddFlagDefinitionRow: ApplyFlowDefinition(PutFlowVariable(nextFlowVariable(Flag(false), draft.flow.variables)));
		case AddCounterDefinitionRow: ApplyFlowDefinition(PutFlowVariable(nextFlowVariable(Counter(0), draft.flow.variables)));
		case AddStateDefinitionRow: ApplyFlowDefinition(PutFlowVariable(nextFlowVariable(State(states[0]), draft.flow.variables)));
		case AddSequenceDefinitionRow: ApplyFlowDefinition(PutFlowSequence(nextFlowSequence(draft.flow.sequences)));
		case VariableDefinitionRow(_, variable): BeginFlowDefinitionRename(VariableDefinitionRename(variable.id));
		case SequenceDefinitionRow(_, sequence): BeginFlowDefinitionRename(SequenceDefinitionRename(sequence.id));
		case AddSequenceParameterRow(_, sequence):
			ApplyFlowDefinition(EditFlowSequenceParameter(sequence.id,
				InsertFlowParameter(sequence.parameters.length, nextFlowParameter(sequence, draft.flow.variables))));
		case AddSequenceActionRow(_, sequence): OpenFlowSequenceAction(sequence.id, sequence.actions.length, true);
		case SequenceParameterDefinitionRow(_, parameterIndex, sequence, parameter):
			BeginFlowDefinitionRename(ParameterDefinitionRename(sequence.id, parameterIndex, parameter.id));
		case SequenceActionDefinitionRow(_, actionIndex, sequence, _): OpenFlowSequenceAction(sequence.id, actionIndex, false);
	};
}

/** Place the panel in the middle of the window. */
function flowDefinitionPanelArea(screenWidth:Int, screenHeight:Int):HudRectangle {
	final width = screenWidth >= 980 ? 920 : screenWidth - 32;
	final height = screenHeight >= 660 ? 620 : screenHeight - 32;
	return {
		x: Std.int((screenWidth - width) / 2),
		y: Std.int((screenHeight - height) / 2),
		width: width,
		height: height
	};
}

/** Find the top edge of the name field. */
private function nameFieldTop(panel:HudRectangle):Int
	return panel.y + Std.int(panel.height * 0.35);

/** Place the title above the name field. */
function ruleNameTitleText(panel:HudRectangle):HudTextBox
	return textBox(panel.x + 48, nameFieldTop(panel) - 34, panel.width - 96, 20, 18, 20, false);

/** Place the help that takes the place of the title while the typed name has a wrong letter. */
function ruleNameHelpText(panel:HudRectangle):HudTextBox
	return textBox(panel.x + 48, nameFieldTop(panel) - 34, panel.width - 96, 16, 14, 16, false);

/** Place the message about a refused name above the title. */
function refusedRuleNameText(panel:HudRectangle):HudTextBox
	return textBox(panel.x + 48, nameFieldTop(panel) - 60, panel.width - 96, 16, 14, 16, false);

/**
	Draw one bounded modal and return at most one typed command.

	`refusedName` is the rule name that the world refused last, or empty text. While
	the field still shows it, the heading tells how to repair it.
**/
function drawFlowDefinitionPanel(ui:UiText, pointer:EditorPointer, resources:EditorRenderResources, catalog:RuntimeUiCatalog, locale:LocaleCursor,
		draft:Scenario, states:Array<ContentId>, selection:Int, renameTarget:CaxecraftFlowDefinitionRenameTarget, renameText:Null<GuiTextBoxState>,
		refusedName:String, width:Int, height:Int):CaxecraftFlowDefinitionPanelAction {
	final panel = flowDefinitionPanelArea(width, height);
	final panelWidth = panel.width;
	final panelHeight = panel.height;
	final left = panel.x;
	final top = panel.y;
	drawEditorDialog(ui, resources, width, height, panel, catalog.format(locale, EditorFlowUiMessage.DefinitionsMessage.messageId(), []));
	if (dialogButton(ui, pointer, editorArea(left + panelWidth - 116, top + 5, 96, 32),
		catalog.format(locale, EditorFlowUiMessage.DoneMessage.messageId(), []), Leaf))
		return CloseFlowDefinitionPanel;
	switch renameTarget {
		case NoFlowDefinitionRename:
		case _:
			return drawRenamePanel(ui, pointer, catalog, locale, renameTarget, renameText, refusedName, panel);
	}
	final rows = flowDefinitionRows(draft, states);
	final visible = maximum(1, Std.int((panelHeight - 78) / 36));
	final start = windowStart(selection, rows.length, visible);
	final end = minimum(rows.length, start + visible);
	for (index in start...end) {
		final rowTop = top + 54 + (index - start) * 36;
		if (index == selection)
			Raylib.DrawRectangleLines(left + 18, rowTop - 2, panelWidth - 36, 34, CaxecraftPalette.selection());
		final action = drawDefinitionRow(ui, pointer, catalog, locale, draft, states, rows[index], left + 22, rowTop, panelWidth - 44);
		switch action {
			case KeepFlowDefinitionPanel:
			case _:
				return action;
		}
	}
	return KeepFlowDefinitionPanel;
}

private function drawDefinitionRow(ui:UiText, pointer:EditorPointer, catalog:RuntimeUiCatalog, locale:LocaleCursor, draft:Scenario, states:Array<ContentId>,
		row:CaxecraftFlowDefinitionRow, left:Int, top:Int, width:Int):CaxecraftFlowDefinitionPanelAction {
	return switch row {
		case AddFlagDefinitionRow:
			addButton(ui, pointer, catalog, locale, left, top, width, EditorFlowUiMessage.AddFlagMessage,
				PutFlowVariable(nextFlowVariable(Flag(false), draft.flow.variables)));
		case AddCounterDefinitionRow:
			addButton(ui, pointer, catalog, locale, left, top, width, EditorFlowUiMessage.AddCounterMessage,
				PutFlowVariable(nextFlowVariable(Counter(0), draft.flow.variables)));
		case AddStateDefinitionRow:
			addButton(ui, pointer, catalog, locale, left, top, width, EditorFlowUiMessage.AddStateMessage,
				PutFlowVariable(nextFlowVariable(State(states[0]), draft.flow.variables)));
		case AddSequenceDefinitionRow:
			addButton(ui, pointer, catalog, locale, left, top, width, EditorFlowUiMessage.AddSequenceMessage,
				PutFlowSequence(nextFlowSequence(draft.flow.sequences)));
		case VariableDefinitionRow(_, variable):
			drawVariableRow(ui, pointer, catalog, locale, draft, states, variable, left, top, width);
		case SequenceDefinitionRow(_, sequence):
			drawSequenceRow(ui, pointer, catalog, locale, sequence, left, top, width);
		case AddSequenceParameterRow(_, sequence):
			addButton(ui, pointer, catalog, locale, left, top, width, EditorFlowUiMessage.AddParameterMessage,
				EditFlowSequenceParameter(sequence.id, InsertFlowParameter(sequence.parameters.length, nextFlowParameter(sequence, draft.flow.variables))));
		case AddSequenceActionRow(_, sequence):
			dialogButton(ui, pointer, editorArea(left, top, width, 28),
				catalog.format(locale, EditorFlowUiMessage.AddActionMessage.messageId(),
					[])) ? OpenFlowSequenceAction(sequence.id, sequence.actions.length, true) : KeepFlowDefinitionPanel;
		case SequenceParameterDefinitionRow(_, parameterIndex, sequence, parameter):
			drawSequenceParameterRow(ui, pointer, catalog, locale, states, sequence, parameterIndex, parameter, left, top, width);
		case SequenceActionDefinitionRow(_, actionIndex, sequence, action):
			drawSequenceActionRow(ui, pointer, catalog, locale, sequence, actionIndex, action, left, top, width);
	};
}

private function addButton(ui:UiText, pointer:EditorPointer, catalog:RuntimeUiCatalog, locale:LocaleCursor, left:Int, top:Int, width:Int,
		message:EditorFlowUiMessage, command:EditorCommand):CaxecraftFlowDefinitionPanelAction
	return dialogButton(ui, pointer, editorArea(left, top, width, 28),
		catalog.format(locale, message.messageId(), [])) ? ApplyFlowDefinition(command) : KeepFlowDefinitionPanel;

private function drawVariableRow(ui:UiText, pointer:EditorPointer, catalog:RuntimeUiCatalog, locale:LocaleCursor, draft:Scenario, states:Array<ContentId>,
		variable:FlowVariable, left:Int, top:Int, width:Int):CaxecraftFlowDefinitionPanelAction {
	final locked = flowVariableIsReferenced(draft, variable.id);
	ui.draw(shortEditorText(ui, '${variable.id.text()}  ·  ${scopeText(catalog, locale, variable.scope)}  ·  ${valueText(variable.initial)}', 16, width - 302),
		left + 4, top + 6, 16, editorColor(Cream));
	final controls = left + width - 292;
	if (dialogButton(ui, pointer, editorArea(controls, top + 2, 110, 25), catalog.format(locale, EditorFlowUiMessage.RenameMessage.messageId(), [])))
		return BeginFlowDefinitionRename(VariableDefinitionRename(variable.id));
	final valueControls = controls + 114;
	if (!locked && dialogButton(ui, pointer, editorArea(valueControls, top + 2, 30, 25), "◇"))
		return ApplyFlowDefinition(PutFlowVariable(editFlowVariable(variable, NextVariableKind, draft.flow.sequences, states)));
	if (!locked && dialogButton(ui, pointer, editorArea(valueControls + 34, top + 2, 30, 25), "◎"))
		return ApplyFlowDefinition(PutFlowVariable(editFlowVariable(variable, NextVariableScope, draft.flow.sequences, states)));
	if (dialogButton(ui, pointer, editorArea(valueControls + 68, top + 2, 30, 25), "-"))
		return ApplyFlowDefinition(PutFlowVariable(editFlowVariable(variable, PreviousVariableValue, draft.flow.sequences, states)));
	if (dialogButton(ui, pointer, editorArea(valueControls + 102, top + 2, 30, 25), "+"))
		return ApplyFlowDefinition(PutFlowVariable(editFlowVariable(variable, NextVariableValue, draft.flow.sequences, states)));
	if (dialogButton(ui, pointer, editorArea(valueControls + 136, top + 2, 42, 25), "X"))
		return ApplyFlowDefinition(RemoveFlowVariable(variable.id));
	return KeepFlowDefinitionPanel;
}

private function drawSequenceRow(ui:UiText, pointer:EditorPointer, catalog:RuntimeUiCatalog, locale:LocaleCursor, sequence:FlowSequence, left:Int, top:Int,
		width:Int):CaxecraftFlowDefinitionPanelAction {
	ui.draw(shortEditorText(ui,
		'${sequence.id.text()}  ·  ${sequence.parameters.length} ${catalog.format(locale, EditorFlowUiMessage.ParametersMessage.messageId(), [])}  ·  ${sequence.actions.length} ${catalog.format(locale, EditorFlowUiMessage.ActionsMessage.messageId(), [])}',
		16, width - 166),
		left
		+ 4, top
		+ 6, 16, editorColor(Cream));
	if (dialogButton(ui, pointer, editorArea(left + width - 156, top + 2, 110, 25), catalog.format(locale, EditorFlowUiMessage.RenameMessage.messageId(), [])))
		return BeginFlowDefinitionRename(SequenceDefinitionRename(sequence.id));
	if (dialogButton(ui, pointer, editorArea(left + width - 42, top + 2, 42, 25), "X"))
		return ApplyFlowDefinition(RemoveFlowSequence(sequence.id));
	return KeepFlowDefinitionPanel;
}

private function drawSequenceParameterRow(ui:UiText, pointer:EditorPointer, catalog:RuntimeUiCatalog, locale:LocaleCursor, states:Array<ContentId>,
		sequence:FlowSequence, parameterIndex:Int, parameter:FlowParameter, left:Int, top:Int, width:Int):CaxecraftFlowDefinitionPanelAction {
	ui.draw(shortEditorText(ui, '  ${parameterIndex + 1}. ${parameter.id.text()}  ·  ${valueText(parameter.initial)}', 16, width - 268), left + 4, top + 6,
		16, editorColor(Cream));
	final controls = left + width - 258;
	if (dialogButton(ui, pointer, editorArea(controls, top + 2, 110, 25), catalog.format(locale, EditorFlowUiMessage.RenameMessage.messageId(), [])))
		return BeginFlowDefinitionRename(ParameterDefinitionRename(sequence.id, parameterIndex, parameter.id));
	final valueControls = controls + 114;
	if (!flowParameterIsReferenced(sequence, parameter.id) && dialogButton(ui, pointer, editorArea(valueControls, top + 2, 30, 25), "◇"))
		return ApplyFlowDefinition(EditFlowSequenceParameter(sequence.id,
			ReplaceFlowParameter(parameterIndex, editFlowParameter(parameter, NextVariableKind, states))));
	if (dialogButton(ui, pointer, editorArea(valueControls + 34, top + 2, 30, 25), "-"))
		return ApplyFlowDefinition(EditFlowSequenceParameter(sequence.id,
			ReplaceFlowParameter(parameterIndex, editFlowParameter(parameter, PreviousVariableValue, states))));
	if (dialogButton(ui, pointer, editorArea(valueControls + 68, top + 2, 30, 25), "+"))
		return ApplyFlowDefinition(EditFlowSequenceParameter(sequence.id,
			ReplaceFlowParameter(parameterIndex, editFlowParameter(parameter, NextVariableValue, states))));
	if (dialogButton(ui, pointer, editorArea(valueControls + 102, top + 2, 42, 25), "X"))
		return ApplyFlowDefinition(EditFlowSequenceParameter(sequence.id, RemoveFlowParameter(parameterIndex)));
	return KeepFlowDefinitionPanel;
}

private function drawSequenceActionRow(ui:UiText, pointer:EditorPointer, catalog:RuntimeUiCatalog, locale:LocaleCursor, sequence:FlowSequence,
		actionIndex:Int, action:FlowAction, left:Int, top:Int, width:Int):CaxecraftFlowDefinitionPanelAction {
	final text = actionFlowCardText(action);
	ui.draw(shortEditorText(ui, '  ${actionIndex + 1}. ${catalog.format(locale, text.message, text.arguments)}', 16, width - 194), left + 4, top + 6, 16,
		editorColor(Cream));
	final controls = left + width - 184;
	if (dialogButton(ui, pointer, editorArea(controls, top + 2, 84, 25), catalog.format(locale, EditorFlowUiMessage.EditMessage.messageId(), [])))
		return OpenFlowSequenceAction(sequence.id, actionIndex, false);
	if (dialogButton(ui, pointer, editorArea(controls + 88, top + 2, 26, 25), "^"))
		return sequenceEdit(sequence, MoveSequenceDo(actionIndex, actionIndex - 1));
	if (dialogButton(ui, pointer, editorArea(controls + 118, top + 2, 26, 25), "v"))
		return sequenceEdit(sequence, MoveSequenceDo(actionIndex, actionIndex + 1));
	if (dialogButton(ui, pointer, editorArea(controls + 148, top + 2, 36, 25), "X"))
		return sequenceEdit(sequence, RemoveSequenceDo(actionIndex));
	return KeepFlowDefinitionPanel;
}

private function sequenceEdit(sequence:FlowSequence, edit:EditorFlowSequenceEdit):CaxecraftFlowDefinitionPanelAction
	return switch editFlowSequence(sequence, edit) {
		case FlowSequenceAuthored(value): ApplyFlowDefinition(PutFlowSequence(value));
		case FlowSequenceUnchanged | FlowSequenceAuthoringRejected: KeepFlowDefinitionPanel;
	};

/**
	Decide what the end of typing means. Only Enter applies the name.

	Raygui also ends typing when the mouse is pressed outside the field. That press
	may be the start of a click on Cancel, so the text waits for the button.
**/
function finishedNameAction(target:CaxecraftFlowDefinitionRenameTarget, name:String, byEnter:Bool):CaxecraftFlowDefinitionPanelAction
	return byEnter ? CommitFlowDefinitionRename(target, name) : KeepFlowDefinitionPanel;

/** Draw one focused identity field without creating a second document model. */
private function drawRenamePanel(ui:UiText, pointer:EditorPointer, catalog:RuntimeUiCatalog, locale:LocaleCursor, target:CaxecraftFlowDefinitionRenameTarget,
		name:Null<GuiTextBoxState>, refusedName:String, panel:HudRectangle):CaxecraftFlowDefinitionPanelAction {
	final left = panel.x;
	final width = panel.width;
	final fieldTop = nameFieldTop(panel);
	// While the typed name cannot be read back, the heading says what is allowed.
	final readable = name == null || isValidScenarioIdText(name.text());
	final refused = name != null && refusedName != "" && name.text() == refusedName;
	if (refused)
		ui.drawIn(catalog.text(locale, UiMessage.EditorRuleNameRefused), refusedRuleNameText(panel), Color.rgba(255, 190, 132));
	ui.drawIn(catalog.format(locale, (readable ? EditorFlowUiMessage.RenameMessage : EditorFlowUiMessage.NameHelpMessage).messageId(), []),
		readable ? ruleNameTitleText(panel) : ruleNameHelpText(panel), readable ? CaxecraftPalette.hudText() : Color.rgba(255, 190, 132));
	if (name != null) {
		final result = drawEditorField(ui, name, editorArea(left + 48, fieldTop, width - 96, 38), 20);
		if (result.has(GuiResult.Pressed) && !name.isEditing())
			return finishedNameAction(target, name.text(), Raylib.IsKeyPressed(KeyboardKey.Enter));
	}
	final buttonWidth = Std.int((width - 108) / 2);
	if (dialogButton(ui, pointer, editorArea(left + 48, fieldTop + 56, buttonWidth, 34),
		catalog.format(locale, EditorFlowUiMessage.ApplyMessage.messageId(), []), Leaf))
		return CommitFlowDefinitionRename(target, name == null ? "" : name.text());
	if (dialogButton(ui, pointer, editorArea(left + 60 + buttonWidth, fieldTop + 56, buttonWidth, 34),
		catalog.format(locale, EditorFlowUiMessage.CancelMessage.messageId(), [])))
		return CancelFlowDefinitionRename;
	return KeepFlowDefinitionPanel;
}

private function scopeText(catalog:RuntimeUiCatalog, locale:LocaleCursor, scope:FlowScope):String
	return switch scope {
		case Map: catalog.format(locale, EditorFlowUiMessage.MapScopeMessage.messageId(), []);
		case Player: catalog.format(locale, EditorFlowUiMessage.PlayerScopeMessage.messageId(), []);
		case Quest: catalog.format(locale, EditorFlowUiMessage.QuestScopeMessage.messageId(), []);
		case Local(sequence): catalog.format(locale, EditorFlowUiMessage.LocalScopeMessage.messageId(), [sequence.text()]);
	};

private function valueText(value:FlowValue):String
	return switch value {
		case Flag(current): current ? "✓" : "×";
		case Counter(current): Std.string(current);
		case State(current): current.text();
	};

private function windowStart(selection:Int, count:Int, visible:Int):Int {
	if (count <= visible || selection < visible)
		return 0;
	final latest = selection - visible + 1;
	final maximumStart = count - visible;
	return latest < maximumStart ? latest : maximumStart;
}

private inline function minimum(left:Int, right:Int):Int
	return left < right ? left : right;

private inline function maximum(left:Int, right:Int):Int
	return left > right ? left : right;
#end
