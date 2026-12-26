package caxecraft.audio;

/**
	The small set of actions that `GameAudio` needs from a sound device.

	A **voice** is one loaded copy of one sound. `GameAudio` decides which voice
	starts; the output only obeys. An interface fits here because there are real
	alternatives: Raylib for a player, a silent record for tests and agents, and a
	computer that has no device.
**/
interface SoundOutput {
	/** Open the device. False means that this computer cannot play sound. */
	function open():Bool;

	/** Load one file as the next voice. False means that this voice stays silent. */
	function load(cue:String, file:String, volumePercent:Int):Bool;

	/** Start a voice that loaded. Voices count from zero in load order. */
	function start(voice:Int):Void;

	/** Set the volume of everything, from 0 to 100 percent. */
	function setMasterVolume(percent:Int):Void;

	/** Write one line about a problem. The game goes on. */
	function report(problem:String):Void;

	/** Release every voice and the device. `GameAudio` calls this once. */
	function close():Void;
}
