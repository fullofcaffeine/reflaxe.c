package caxecraft.editor;

import caxecraft.editor.EditorRuleCards.editorThingName;
import caxecraft.scenario.ScenarioId;
import caxecraft.scenario.ScenarioId.isValidScenarioIdText;

/**
	Turns the ID of a thing into a name for the screen, and a typed name into an ID.

	Why: a level names its things with IDs such as `garden-wheel`. A child should read
	"Garden wheel" and type a name with spaces. The level needs an ID that its text allows.

	How: `editorThingName` reads an ID as words. This module adds a large first letter and a
	number when two things would read alike. The way back makes small letters and dashes. The
	ID stays the only name in the level, so nothing new is stored.
**/
/**
	Return one name for each thing, in the same order.

	Two IDs can read alike, for example `zone.castle` and `castle`. The first one keeps the
	name, and the next one gets the first free number: "Castle", "Castle 2".
**/
function editorThingNames(ids:Array<ScenarioId>):Array<String> {
	final names = [for (id in ids) editorShownName(id)];
	final taken:Map<String, Bool> = [];
	final result:Array<String> = [];
	// A thing whose own name has a number keeps it, also when it stands later in the list.
	for (name in names)
		taken.set(name, true);
	final used:Map<String, Bool> = [];
	for (name in names) {
		var shown = name;
		if (used.exists(name)) {
			final stem = withoutNumber(name);
			var number = 2;
			while (taken.exists('$stem $number'))
				number++;
			shown = '$stem $number';
			taken.set(shown, true);
		}
		used.set(name, true);
		result.push(shown);
	}
	return result;
}

/** Read one ID as a name with a large first letter. */
function editorShownName(id:ScenarioId):String {
	final name = editorThingName(id);
	final first = name.length == 0 ? null : name.charCodeAt(0);
	// IDs have only the letters a to z, so the large letter is 32 places before the small one.
	return first != null && first >= "a".code && first <= "z".code ? String.fromCharCode(first - 32) + name.substr(1) : name;
}

/**
	Read a typed name as an ID.

	Spaces become dashes, and a number at the end becomes the last part, as in the IDs that
	the editor makes: "Nia 2" is `nia.n2`. A valid ID stays as it is. The result can still
	be invalid, for example with an accent. The level then refuses it.
**/
function thingIdOfName(typed:String):ScenarioId {
	final small = typed.toLowerCase();
	if (isValidScenarioIdText(small))
		return new ScenarioId(small);
	final words = [for (word in small.split(" ")) if (word.length > 0) word];
	final last = words.length < 2 ? "" : words[words.length - 1];
	final number = isNumber(last) ? last : "";
	if (number.length > 0)
		words.pop();
	var text = "";
	for (word in words)
		text += text.length == 0 ? word : "-" + word;
	if (number.length > 0)
		text += ".n" + number;
	// `zone.n2` would read as "n2", because this first part only says a kind.
	final id = new ScenarioId(text);
	return number.length > 0 && editorThingName(id) == "n" + number ? new ScenarioId("zone." + text) : id;
}

private function withoutNumber(name:String):String {
	final space = name.lastIndexOf(" ");
	return space > 0 && isNumber(name.substr(space + 1)) ? name.substr(0, space) : name;
}

private function isNumber(text:String):Bool {
	for (index in 0...text.length) {
		final code = text.charCodeAt(index);
		if (code == null || code < "0".code || code > "9".code)
			return false;
	}
	return text.length > 0;
}
