package caxecraft.localization;

import caxecraft.scenario.MessageId;

/**
 * Names the texts about player-made worlds that contain a number or a name.
 *
 * Why: such texts are templates in `locales/ui.json`. A missing template draws
 * an empty line, and nobody notices. One closed list lets the schema check ask
 * for every text in both languages.
 *
 * An enum abstract fits, because each value is only a checked catalog key and
 * becomes an ordinary string in generated C.
 */
enum abstract WorldUiMessage(String) {
	var CopyMessage = "my-worlds.copy";
	var DefaultNameMessage = "my-worlds.default-name";
	var FullMessage = "my-worlds.full";
	var NeedsRepairMessage = "my-worlds.needs-repair";
	var SavedAsMessage = "my-worlds.saved-as";

	/** Narrow one closed key to the catalog boundary. */
	public inline function messageId():MessageId
		return new MessageId(this);
}

/** Return every key; each text takes exactly one argument. */
function allWorldUiMessages():Array<WorldUiMessage>
	return [CopyMessage, DefaultNameMessage, FullMessage, NeedsRepairMessage, SavedAsMessage];
