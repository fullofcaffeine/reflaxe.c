package caxecraft.content;

import caxecraft.content.ContentPackageModel.ContentPackageOpenResult;
import caxecraft.content.ContentPackageModel.ContentPackageReadResult;
import caxecraft.content.CreatorWorldStore.CreatorWorldStoreOpenResult;
import caxecraft.text.Utf8Decoder;
import caxecraft.text.Utf8Decoder.Utf8DecodeResult;

/**
 * Finds the folder that the launcher selected for the player's worlds.
 *
 * What: the launcher writes one absolute path in a small file beside the game,
 * and this module opens that folder.
 *
 * Why: tests and scripted play must never touch a real child's worlds, so the
 * game may not guess a folder. The launcher knows which kind of run this is.
 *
 * How: a missing or damaged file means "no folder". The game then still runs
 * and says so on the My Worlds screen; it never saves in another place.
 */
/** File beside the executable that holds one path and a final line break. */
inline final CREATOR_FOLDER_FILE:String = "caxecraft-user-folder.txt";

/** Longest accepted path in bytes, plus the final line break. */
private inline final MAXIMUM_PATH_BYTES:Int = 4097;

/** Open the selected folder, or null when the launcher selected none. */
function openCreatorWorldFolder(applicationFolder:String):Null<CreatorWorldStore> {
	return switch ContentPackageStore.open(applicationFolder, "application-folder", MAXIMUM_PATH_BYTES) {
		case PackageStoreRejected(_): null;
		case PackageStoreOpened(files):
			switch files.read(CREATOR_FOLDER_FILE) {
				case PackageBytesRejected(_): null;
				case PackageBytesRead(content):
					switch Utf8Decoder.decode(content.bytes, MAXIMUM_PATH_BYTES) {
						case Utf8Rejected(_): null;
						case Utf8Decoded(text, _): openNamedFolder(text);
					}
			}
	};
}

/** Accept exactly one non-empty line; no other line can hide behind it. */
private function openNamedFolder(text:String):Null<CreatorWorldStore> {
	if (text.length < 2 || text.indexOf("\n") != text.length - 1)
		return null;
	return switch CreatorWorldStore.open(text.substr(0, text.length - 1)) {
		case CreatorWorldStoreRejected(_): null;
		case CreatorWorldStoreOpened(store): store;
	};
}
