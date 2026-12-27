package caxecraft.editor;

import haxe.io.Bytes;

/**
	Decides which text a name field shows and what a finished field means.

	Why: a field has room for a fixed number of bytes, but a level file can hold a longer name.
	A field that refuses the long name keeps its old text, which is the name of something else.
	One click into the field and out again would then give that wrong name to this thing.

	How: a name without room gives an empty field. An empty field that was not touched changes
	nothing, and a new, shorter name that a child types replaces the long one.
**/
/** Return the text for a field of `capacity` bytes. The last byte is the end mark of C. */
function editorFieldText(name:String, capacity:Int):String
	return Bytes.ofString(name).length < capacity ? name : "";

/** True when the finished text of a field is the one that the field got for this name. */
function isFieldUntouched(typed:String, name:String, capacity:Int):Bool
	return typed == editorFieldText(name, capacity);
