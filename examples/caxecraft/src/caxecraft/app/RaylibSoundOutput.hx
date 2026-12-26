package caxecraft.app;

#if c
import caxecraft.app.PackagedFile.readPackagedFile;
import caxecraft.audio.SoundFile.MAXIMUM_SOUND_FILE_BYTES;
import caxecraft.audio.SoundFile.acceptsSoundFile;
import caxecraft.audio.SoundOutput;
import raylib.raw.RaylibAudio;
import raylib.raw.Sound;

/**
	Plays the game's sounds on the real device of a player.

	This class owns the device and one native sound for each voice. It only obeys
	`GameAudio`, which holds every rule about when a sound can start. Raylib types
	stay in this module, and only `GameSound.openGameAudio` names it, so a build
	without a player contains no call to an audio function.

	The unsafe part is lifetime: Raylib's mixer thread reads the samples after a
	start call returns. The array keeps every sound until `close` unloads it.
**/
final class RaylibSoundOutput implements SoundOutput {
	final voices:Array<LoadedSound> = [];

	public function new() {}

	/** A computer without a device is a normal result. Raylib then needs no close call. */
	public function open():Bool {
		RaylibAudio.InitAudioDevice();
		return RaylibAudio.IsAudioDeviceReady();
	}

	/** Load a separate copy, because one native sound can play only once at a time. */
	public function load(cue:String, file:String, volumePercent:Int):Bool {
		final voice = LoadedSound.load("assets/" + file, volumePercent);
		if (voice == null)
			return false;
		voices.push(voice);
		return true;
	}

	public function start(voice:Int):Void
		voices[voice].start();

	public function setMasterVolume(percent:Int):Void
		RaylibAudio.SetMasterVolume(c.Float32.fromFloat(percent / 100.0));

	public function report(problem:String):Void
		Sys.println("caxecraft: " + problem);

	/** The mixer reads the samples until each unload, so the device closes last. */
	public function close():Void {
		for (voice in voices)
			voice.unload();
		RaylibAudio.CloseAudioDevice();
	}
}

/**
	Owns one native sound from `load` until `unload`.

	Raylib's `Sound` is a value whose copies share the same samples. Keeping it
	private here leaves one place that can release them.
**/
private final class LoadedSound {
	final sound:Sound;

	private function new(sound:Sound)
		this.sound = sound;

	/**
		Check a file, load it, and set its volume. Null means that the file is refused.

		Raylib believes a WAV header and can write outside of its memory when the
		header is wrong. Therefore Raylib gets only a file that has our exact form.
		It opens the file a second time, because the typed binding cannot lend checked
		bytes to C yet. A program that replaces the file between the check and the load
		could still pass a wrong one; a damaged file cannot. `haxe_c-oogu.121` owns the
		missing ability and the removal of the second read.
	**/
	public static function load(path:String, volumePercent:Int):Null<LoadedSound> {
		final checked = readPackagedFile(path, MAXIMUM_SOUND_FILE_BYTES);
		if (checked == null || !acceptsSoundFile(checked.bytes))
			return null;
		final sound = RaylibAudio.LoadSound(c.CStringRef.to(path));
		if (!RaylibAudio.IsSoundValid(sound)) {
			// An invalid sound can still own a buffer. Unloading one without a buffer does nothing.
			RaylibAudio.UnloadSound(sound);
			return null;
		}
		RaylibAudio.SetSoundVolume(sound, c.Float32.fromFloat(volumePercent / 100.0));
		return new LoadedSound(sound);
	}

	/** Play from the beginning. */
	public function start():Void
		RaylibAudio.PlaySound(sound);

	/** Release the samples. The owner calls this once, before the device closes. */
	public function unload():Void
		RaylibAudio.UnloadSound(sound);
}
#end
