package caxecraft.app;

import caxecraft.app.PackagedFile.readPackagedFile;
import caxecraft.audio.GameAudio;
import caxecraft.audio.SilentSoundOutput;
import caxecraft.audio.SoundCueSheet;
import caxecraft.audio.SoundCueSheet.SOUND_CUE_SHEET_PATH;
import caxecraft.audio.SoundOutput;

/**
	Starts sound for one run of the game and chooses who can hear it.

	Only a person who plays in a desktop window hears sound. A pilot, an agent
	session, a benchmark, and a build without a window get the silent output, which
	writes cue names to the log. The choice happens at compile time, so those builds
	contain no audio call and link with a Raylib library that has no audio code.
**/
/** Read the cue sheet, open the output, and return the one owner of sound. */
function openGameAudio():GameAudio {
	#if (c && raylib_configuration_desktop && !caxecraft_pilot && !caxecraft_render_benchmark && !caxecraft_observe_terrain)
	final output:SoundOutput = new caxecraft.app.RaylibSoundOutput();
	#else
	final output:SoundOutput = new SilentSoundOutput();
	#end
	return GameAudio.open(readCueSheet(SOUND_CUE_SHEET_PATH), output);
}

/** Read the sheet beside the executable. A bad sheet gives one log line and a quiet game. */
private function readCueSheet(path:String):Null<SoundCueSheet> {
	final content = readPackagedFile(path, 64 * 1024);
	if (content == null) {
		Sys.println("caxecraft: sound cue sheet is missing: " + path);
		return null;
	}
	switch SoundCueSheet.read(content.bytes) {
		case SoundCueSheetReady(sheet):
			return sheet;
		case SoundCueSheetRejected(line):
			Sys.println("caxecraft: sound cue sheet rejected at line " + Std.string(line));
			return null;
	}
}
