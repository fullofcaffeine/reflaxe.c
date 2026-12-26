package caxecraft.audio;

/**
	Writes the name of each sound to the log and plays nothing.

	Tests, pilots, agent sessions, and every build without a window use it. The log
	line lets an agent notice that a sound would play, and the computer stays quiet.
**/
final class SilentSoundOutput implements SoundOutput {
	final cueOfVoice:Array<String> = [];

	public function new() {}

	public function open():Bool
		return true;

	public function load(cue:String, file:String, volumePercent:Int):Bool {
		cueOfVoice.push(cue);
		return true;
	}

	public function start(voice:Int):Void
		Sys.println("caxecraft: sound-cue=" + cueOfVoice[voice]);

	public function setMasterVolume(percent:Int):Void {}

	public function report(problem:String):Void
		Sys.println("caxecraft: " + problem);

	/** The line proves that the game released its sound owner at the end. */
	public function close():Void
		Sys.println("caxecraft: sound-closed");
}
