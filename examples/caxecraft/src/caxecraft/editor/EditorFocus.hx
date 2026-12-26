package caxecraft.editor;

/**
	Defines device-neutral keyboard and controller focus for editor controls.

	Focus means “the control that receives the next semantic activation.” This
	module knows only stable control identities and their cyclic order; it knows
	nothing about Raylib keys, gamepad buttons, screen coordinates, or drawing.
	The native screen maps device input into `Forward`/`Backward` movement and
	draws the visible ring, while later controller input can reuse this exact
	order without inventing another editor-navigation model.
**/
enum abstract EditorFocusTarget(Int) {
	var Back = 0;
	var WorldName = 1;
	var Undo = 2;
	var Redo = 3;
	var Build = 4;
	var Plan = 5;
	var Play = 6;
	var SelectTool = 7;
	var GroundTool = 8;
	var EraseTool = 9;
	var CheckpointTool = 10;
	var MoreDetails = 11;
	var WorldList = 12;
	var KeepEditing = 13;
	var LeaveWithoutSaving = 14;
	var CatalogObjectTool = 15;
	var Environment = 16;
	var Save = 17;
	var PreviousLayer = 18;
	var NextLayer = 19;
	var TriggerZoneTool = 20;
	var CameraMode = 21;
	var Text = 22;
	var Advanced = 23;
	var SaveAndLeave = 24;

	/** Row of blocks above the workbench. It shows only while Blocks is chosen. */
	var BlockStrip = 25;

	/** Opens the panel with the controls that a child needs less often. */
	var More = 26;

	var CloseMore = 27;
}

/**
	The two semantic directions through the closed editor focus order.

	A zero-allocation enum abstract fits because direction is only a named
	integer choice: it carries no payload, identity, or lifecycle. The generated
	C therefore passes one ordinary integer rather than constructing an enum
	value.
**/
enum abstract EditorFocusMove(Int) {
	var Forward = 0;
	var Backward = 1;
}

/** Start keyboard or controller navigation at the visible Back action. */
function initialFocus():EditorFocusTarget
	return Back;

/** Controls that are always on the editor screen, in reading order. */
function mainFocusOrder():Array<EditorFocusTarget>
	return [
		Back,
		Save,
		WorldName,
		Play,
		Undo,
		Redo,
		SelectTool,
		GroundTool,
		EraseTool,
		CatalogObjectTool,
		More,
		BlockStrip
	];

/** Controls inside the More panel, row by row. */
function moreFocusOrder():Array<EditorFocusTarget>
	return [
		Environment,
		CameraMode,
		Build,
		Plan,
		PreviousLayer,
		NextLayer,
		WorldList,
		MoreDetails,
		CheckpointTool,
		TriggerZoneTool,
		Text,
		Advanced,
		CloseMore
	];

/** Answers of the question about unsaved work. The safe one comes first. */
function leaveFocusOrder():Array<EditorFocusTarget>
	return [KeepEditing, SaveAndLeave, LeaveWithoutSaving];

/**
	Move exactly once through the controls of one panel, wrapping at either end.

	Each control belongs to one of the three orders above, so a move never leaves
	the panel that is open. The row of blocks is left out while it is hidden.
**/
function moveFocus(current:EditorFocusTarget, direction:EditorFocusMove, blocksShown:Bool = false):EditorFocusTarget {
	final order = orderOf(current);
	var index = order.indexOf(current);
	do {
		index += direction == Forward ? 1 : -1;
		if (index < 0)
			index = order.length - 1;
		else if (index >= order.length)
			index = 0;
	} while (order[index] == BlockStrip && !blocksShown);
	return order[index];
}

/**
	Return the visible control that stands for the focus.

	The More panel closes after most choices. Its button then stands for the control
	that is no longer visible, so the next move starts there.
**/
function visibleControl(focused:EditorFocusTarget, moreOpen:Bool):EditorFocusTarget
	return !moreOpen && moreFocusOrder().indexOf(focused) >= 0 ? More : focused;

/**
	Return the control that gets the ring, or `null` for no ring.

	`placesNow` is true when Enter would place the chosen thing in the world. The ring
	must not stand on More then, because Enter does not open More.
**/
function ringControl(focused:EditorFocusTarget, moreOpen:Bool, placesNow:Bool):Null<EditorFocusTarget> {
	final visible = visibleControl(focused, moreOpen);
	return placesNow && visible != focused ? null : visible;
}

/** Find the one panel that owns a control. */
private function orderOf(target:EditorFocusTarget):Array<EditorFocusTarget> {
	final more = moreFocusOrder();
	if (more.indexOf(target) >= 0)
		return more;
	final leave = leaveFocusOrder();
	return leave.indexOf(target) >= 0 ? leave : mainFocusOrder();
}
