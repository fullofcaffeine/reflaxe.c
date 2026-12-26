package caxecraft.app;

#if c
import caxecraft.app.HudLayout.HudTextBox;
import caxecraft.app.MyWorldsFlow.MyWorldsHit;
import caxecraft.app.MyWorldsFlow.NEW_WORLD_HEIGHT;
import caxecraft.app.MyWorldsFlow.BACK_HEIGHT;
import caxecraft.app.MyWorldsFlow.BACK_WIDTH;
import caxecraft.app.MyWorldsFlow.PANEL_INSET;
import caxecraft.app.MyWorldsFlow.ROW_HEIGHT;
import caxecraft.app.MyWorldsFlow.advanceMyWorldsFrame;
import caxecraft.app.MyWorldsFlow.isCopyRow;
import caxecraft.app.MyWorldsFlow.myWorldsBackText;
import caxecraft.app.MyWorldsFlow.myWorldsHelpText;
import caxecraft.app.MyWorldsFlow.myWorldsHitAt;
import caxecraft.app.MyWorldsFlow.myWorldsLayout;
import caxecraft.app.MyWorldsFlow.myWorldsNameText;
import caxecraft.app.MyWorldsFlow.myWorldsNewWorldText;
import caxecraft.app.MyWorldsFlow.myWorldsNoticeText;
import caxecraft.content.ContentPackageModel.ContentPackageReadResult;
import caxecraft.content.ContentPackageStore;
import caxecraft.content.CreatorWorldStore;
import caxecraft.content.CreatorWorldStore.CreatorWorldEntry;
import caxecraft.content.RuntimeContentPack.RuntimeContentRegistry;
import caxecraft.editor.CreatorWorldSession;
import caxecraft.editor.CreatorWorldSession.CreatorWorldOpenError;
import caxecraft.editor.CreatorWorldSession.CreatorWorldOpenResult;
import caxecraft.input.NavigationInput.NavigationCommand;
import caxecraft.localization.RuntimeUiCatalog;
import caxecraft.localization.UiTypes.LocaleCursor;
import caxecraft.localization.UiTypes.UiMessage;
import caxecraft.localization.WorldUiMessage;
import caxecraft.app.EditorPointer;
import caxecraft.app.EditorPointer.EditorPointerKind;
import caxecraft.app.EditorPointer.initialEditorPointer;
import caxecraft.app.EditorPointer.nextEditorPointer;
import caxecraft.app.EditorPointer.restEditorPointer;
import raylib.Color;
import raylib.KeyboardKey;
import raylib.MouseButton;
import raylib.Raylib;
import raylib.Texture2D;

/**
 * Shows the worlds that this player made and opens one of them.
 *
 * What: a large New World card, the saved worlds, and a copy of the shipped
 * level, with one message line for problems.
 *
 * Why: a child should reach a playable place with one press, and must never
 * edit a shipped level by mistake. This screen is the only place that creates
 * an editor, and it can only give it a world from the player's own folder.
 *
 * How: `MyWorldsFlow` decides selection and layout; `CreatorWorldSession` opens
 * the world; this class reads devices, draws, and turns failures into words.
 */
/** What the application must do after one frame of the list. */
enum MyWorldsAction {
	StayInMyWorlds;
	LeaveMyWorlds;

	/** Show this editor; its world belongs to the player. */
	EditWorld(editor:CaxecraftEditorScreen);
}

/** Package-relative place of the small level behind New World. */
private inline final STARTER_LEVEL:String = "scenarios/starters/meadow.caxemap";

/**
 * Keeps the open folder, the rows read from it, and the selection.
 *
 * It is a class because these facts belong to one application run. The rows are
 * read again after each editor visit, never during ordinary frames.
 */
final class MyWorldsScreen {
	/** The player's folder, or null when the launcher selected none. */
	final store:Null<CreatorWorldStore>;

	final content:ContentPackageStore;
	final registry:RuntimeContentRegistry;
	final catalog:RuntimeUiCatalog;

	/** Borrowed text owner; the application releases it after the last frame. */
	final ui:UiText;

	/** Shipped level offered as the last row; its bytes are only read. */
	final copiedLevel:String;

	var worlds:Array<CreatorWorldEntry> = [];
	var selectedRow:Int = 0;

	/** Current problem, already in the player's language, or an empty string. */
	var notice:String = "";

	/** Mouse of this screen. It starts with a short rest, so an older press cannot open a row. */
	var pointer:EditorPointer = initialEditorPointer();

	public function new(store:Null<CreatorWorldStore>, content:ContentPackageStore, registry:RuntimeContentRegistry, catalog:RuntimeUiCatalog, ui:UiText,
			copiedLevel:String) {
		this.store = store;
		this.content = content;
		this.registry = registry;
		this.catalog = catalog;
		this.ui = ui;
		this.copiedLevel = copiedLevel;
	}

	/** Read the folder again. New World is selected on every visit. */
	public function enter(locale:LocaleCursor):Void {
		final folder = store;
		final available = folder != null && folder.isAvailable();
		worlds = folder == null || !available ? [] : folder.list();
		selectedRow = 0;
		// The second half of a double click on "Save and leave" must not open a world.
		pointer = restEditorPointer(initialEditorPointer());
		notice = available ? "" : catalog.text(locale, UiMessage.MyWorldsNoFolder);
	}

	/** Tell the child after leaving that the world now has another number. */
	public function tellNewNumber(locale:LocaleCursor, number:Int):Void {
		// A missing folder is the more important news.
		if (notice.length == 0)
			notice = template(locale, WorldUiMessage.SavedAsMessage, '$number');
	}

	/** The highlighted row, so the application can answer a move with the menu sound. */
	public function selection():Int
		return selectedRow;

	/** Combine the controller or script command with keyboard and mouse input. */
	public function advance(external:NavigationCommand, locale:LocaleCursor, copiedTitle:String):MyWorldsAction {
		final layout = myWorldsLayout(Raylib.GetScreenWidth(), Raylib.GetScreenHeight(), worlds.length, selectedRow);
		final mouse = Raylib.GetMousePosition();
		final moved = Raylib.GetMouseDelta();
		// The distance is the whole panel, because only the place of the release counts here.
		pointer = nextEditorPointer(pointer, {
			kind: MousePointer,
			x: Std.int(mouse.x.toFloat()),
			y: Std.int(mouse.y.toFloat()),
			down: Raylib.IsMouseButtonDown(MouseButton.Left),
			secondDown: false,
			otherFinger: false,
			longPressWorks: false,
			seconds: Raylib.GetFrameTime().toFloat()
		}, layout.width);
		// Opening on release keeps the release away from the editor's buttons.
		final clicked = pointer.released && !pointer.ignored;
		final wheel = Raylib.GetMouseWheelMove().toFloat();
		var command = external != NavigationCommand.None ? external : readKeyboard();
		if (command == NavigationCommand.None && wheel != 0.0)
			command = wheel > 0.0 ? NavigationCommand.Up : NavigationCommand.Down;
		final outcome = advanceMyWorldsFrame({
			selectedRow: selectedRow,
			worldCount: worlds.length,
			command: command,
			pointerHit: myWorldsHitAt(layout, mouse.x.toFloat(), mouse.y.toFloat()),
			pointerMoved: moved.x.toFloat() != 0.0 || moved.y.toFloat() != 0.0,
			pointerPressed: clicked
		});
		selectedRow = outcome.selectedRow;
		if (outcome.backRequested)
			return LeaveMyWorlds;
		return outcome.openRequested ? openSelected(locale, copiedTitle) : StayInMyWorlds;
	}

	/** Open a copy of the shipped level, as the last row does. */
	public function openCopy(locale:LocaleCursor, copiedTitle:String):MyWorldsAction {
		selectedRow = worlds.length + 1;
		return openSelected(locale, copiedTitle);
	}

	/** Draw the list from the same layout that receives pointer input. */
	public function draw(background:Texture2D, backgroundReady:Bool, locale:LocaleCursor, copiedTitle:String):Void {
		final width = Raylib.GetScreenWidth();
		final height = Raylib.GetScreenHeight();
		if (backgroundReady)
			CaxecraftTextures.drawCover(background, width, height, Color.rgba(255, 255, 255));
		else
			Raylib.ClearBackground(CaxecraftPalette.sky());
		Raylib.DrawRectangle(0, 0, width, height, Color.rgba(4, 14, 23, 166));
		final layout = myWorldsLayout(width, height, worlds.length, selectedRow);
		final left = layout.left + PANEL_INSET;
		final rowWidth = layout.width - PANEL_INSET * 2;
		Raylib.DrawRectangle(layout.left, layout.top, layout.width, layout.height, Color.rgba(6, 26, 36, 238));
		Raylib.DrawRectangleLines(layout.left, layout.top, layout.width, layout.height, Color.rgba(92, 194, 188));
		ui.draw(catalog.text(locale, UiMessage.MenuEditor), left, layout.top + 20, 28, Color.rgba(255, 190, 55));

		drawRow(left, layout.newWorldTop, rowWidth, NEW_WORLD_HEIGHT, selectedRow == 0);
		drawText("+ " + catalog.text(locale, UiMessage.EditorNewWorld), myWorldsNewWorldText(layout));
		for (offset in 0...layout.visibleRows) {
			final row = layout.firstVisibleRow + offset;
			final top = layout.rowsTop + offset * ROW_HEIGHT;
			drawRow(left, top, rowWidth, ROW_HEIGHT - 6, selectedRow == row);
			if (isCopyRow(row, worlds.length))
				drawText(template(locale, WorldUiMessage.CopyMessage, copiedTitle), myWorldsNameText(layout, top));
			else {
				final world = worlds[row - 1];
				// The number tells two worlds with the same name apart.
				ui.draw('${world.number}', left + 20, top + 8, 20, Color.rgba(255, 205, 91));
				drawText(worldLabel(world, locale), myWorldsNameText(layout, top));
			}
		}
		if (layout.firstVisibleRow > 1)
			ui.draw("^", left + rowWidth - 16, layout.rowsTop - 14, 18, Color.rgba(255, 205, 91));
		if (layout.firstVisibleRow + layout.visibleRows < worlds.length + 2)
			ui.draw("v", left + rowWidth - 16, layout.rowsTop + layout.visibleRows * ROW_HEIGHT - 8, 18, Color.rgba(255, 205, 91));

		if (notice.length > 0)
			drawText(notice, myWorldsNoticeText(layout));
		drawRow(left, layout.backTop, BACK_WIDTH, BACK_HEIGHT, false);
		drawText(catalog.text(locale, UiMessage.EditorBack), myWorldsBackText(layout));
		drawText(catalog.text(locale, UiMessage.MyWorldsHelp), myWorldsHelpText(layout));
	}

	/** Open the selected row. A failure stays here and says what happened. */
	function openSelected(locale:LocaleCursor, copiedTitle:String):MyWorldsAction {
		final folder = store;
		// The folder can disappear while this list is open.
		if (folder == null || !folder.isAvailable()) {
			notice = catalog.text(locale, UiMessage.MyWorldsNoFolder);
			return StayInMyWorlds;
		}
		final row = selectedRow;
		final opened = if (row == 0) startFrom(folder, STARTER_LEVEL, null,
			locale) else if (isCopyRow(row,
			worlds.length)) startFrom(folder, copiedLevel, template(locale, WorldUiMessage.CopyMessage, copiedTitle),
				locale) else CreatorWorldSession.open(folder, worlds[row - 1].number, registry);
		return switch opened {
			case CreatorWorldOpened(world):
				notice = "";
				EditWorld(new CaxecraftEditorScreen(registry, catalog, ui, world));
			case CreatorWorldOpenRejected(error):
				notice = switch error {
					case NoRoomForWorld: template(locale, WorldUiMessage.FullMessage, '${CreatorWorldStore.MAXIMUM_WORLDS}');
					case StarterUnreadable: catalog.text(locale, UiMessage.MyWorldsStartFailed);
					case WorldNeedsRepair(number): template(locale, WorldUiMessage.NeedsRepairMessage, '$number');
				};
				StayInMyWorlds;
		};
	}

	/** Start an unsaved world; a null title means the next default name. */
	function startFrom(folder:CreatorWorldStore, logicalPath:String, title:Null<String>, locale:LocaleCursor):CreatorWorldOpenResult {
		final number = folder.firstFreeNumber();
		if (number == null)
			return CreatorWorldOpenRejected(NoRoomForWorld);
		final name = title == null ? defaultName(number, locale) : title;
		return switch content.read(logicalPath) {
			case PackageBytesRejected(_): CreatorWorldOpenRejected(StarterUnreadable);
			case PackageBytesRead(starter): CreatorWorldSession.start(folder, number, starter.bytes, name, registry);
		};
	}

	/** Name one row; a damaged file says so before the child selects it. */
	function worldLabel(world:CreatorWorldEntry, locale:LocaleCursor):String {
		if (!world.readable)
			return template(locale, WorldUiMessage.NeedsRepairMessage, '${world.number}');
		return world.title.length == 0 ? defaultName(world.number, locale) : world.title;
	}

	function defaultName(number:Int, locale:LocaleCursor):String
		return template(locale, WorldUiMessage.DefaultNameMessage, '$number');

	inline function template(locale:LocaleCursor, message:WorldUiMessage, argument:String):String
		return catalog.format(locale, message.messageId(), [argument]);

	/** Read the keys that the help line names. */
	static function readKeyboard():NavigationCommand {
		if (Raylib.IsKeyPressed(KeyboardKey.Escape))
			return NavigationCommand.Cancel;
		if (Raylib.IsKeyPressed(KeyboardKey.Enter) || Raylib.IsKeyPressed(KeyboardKey.Space))
			return NavigationCommand.Confirm;
		if (Raylib.IsKeyPressed(KeyboardKey.Up))
			return NavigationCommand.Up;
		if (Raylib.IsKeyPressed(KeyboardKey.Down))
			return NavigationCommand.Down;
		return NavigationCommand.None;
	}

	static function drawRow(left:Int, top:Int, width:Int, height:Int, active:Bool):Void {
		Raylib.DrawRectangle(left, top, width, height, active ? Color.rgba(16, 88, 102, 232) : Color.rgba(12, 42, 50, 230));
		Raylib.DrawRectangleLines(left, top, width, height, active ? Color.rgba(255, 190, 55) : Color.rgba(92, 194, 188));
	}

	/**
	 * Draw one line, and make a long name smaller instead of cutting it.
	 *
	 * Ten pixels is the smallest size that a player can still read.
	 */
	function drawText(text:String, area:HudTextBox):Void {
		var size = area.size;
		while (size > 10 && ui.width(text, size) > area.width)
			size--;
		ui.draw(text, area.x, area.y + Std.int((area.size - size) / 2), size, Color.rgba(242, 249, 245));
	}
}
#end
