package caxecraft.editor;

/**
	Keep the row in use apart from the rows the creator is browsing.
	A list owns its window until it closes. Only an explicit keyboard move
	asks the window to follow focus. A quiet frame must never undo a scroll.
**/
final class EditorChoiceWindow {
	/** The authored entry, or -1 when adding a new card. */
	public var current(default, null):Int = -1;

	/** Row that Confirm will use. */
	public var focus(default, null):Int = 0;

	/** Index of the first complete row in the viewport. */
	public var first(default, null):Int = 0;

	/** Display the actual arguments on the checked row, even for a custom target. */
	public var caption(default, null):String = "";

	/** Offset inside a dragged thumb, or -1 for a track press. */
	public var grab:Int = -1;

	var size:Int = 0;
	var visible:Int = 1;
	var remainder:Float = 0.0;
	var reveal:Bool = true;

	/** Each open picker has its own partial trackpad movement. */
	public function new() {}

	/** Start an edit on the saved value. An insertion starts at the top. */
	public function open(index:Int, label:String = ""):Void {
		caption = label;
		current = index;
		grab = -1;
		first = 0;
		pointTo(index < 0 ? 0 : index);
	}

	/** Request a keyboard focus change, including before the first draw. */
	public function pointTo(index:Int):Void {
		focus = index;
		remainder = 0.0;
		reveal = true;
	}

	/** Reconcile resize, a changed row count and explicit keyboard navigation. */
	public function fit(count:Int, rows:Int):Void {
		size = count;
		visible = rows < 1 ? 1 : rows;
		if (focus >= count || focus < 0)
			focus = 0;
		if (current >= count)
			current = -1;
		if (reveal || focus < first || focus >= first + visible) {
			if (first > focus)
				first = focus;
			if (first + visible <= focus)
				first = focus - visible + 1;
			reveal = false;
		}
		moveTo(first);
	}

	/** Keep fractional motion in one direction. Never wrap past either end. */
	public function scroll(delta:Float):Void {
		if (delta == 0.0)
			return;
		if (delta * remainder < 0)
			remainder = 0;
		remainder += delta;
		final whole = Std.int(remainder);
		remainder -= whole;
		moveTo(first - whole);
	}

	/** Page or drag to an absolute row and keep Confirm on screen. */
	public function moveTo(index:Int):Void {
		final end = size > visible ? size - visible : 0;
		first = index < 0 ? 0 : index > end ? end : index;
		if (focus < first)
			focus = first;
		if (focus >= first + visible)
			focus = first + visible - 1;
	}
}
