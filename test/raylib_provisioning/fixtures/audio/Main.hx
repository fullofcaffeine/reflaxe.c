import raylib.raw.RaylibAudio;
import raylib.raw.Sound;

/**
	Exercises the raw Raylib audio slice through one complete sound lifetime.

	The program opens a device, rejects a file that does not exist, plays one real
	file, releases it, and closes the device. The test runner links this program
	with Raylib's audio code and miniaudio's null device, which discards samples.
	So the program proves ownership and mixing, and no speaker makes a sound.
**/
class Main {
	/** Report each native fact on one line; the runner compares the whole text. */
	static function main():Void {
		RaylibAudio.InitAudioDevice();
		if (!RaylibAudio.IsAudioDeviceReady()) {
			Sys.println("audio: no device");
			return;
		}
		RaylibAudio.SetMasterVolume(c.Float32.fromFloat(0.5));

		final missing:Sound = RaylibAudio.LoadSound(c.CStringRef.to("missing.wav"));
		Sys.println(RaylibAudio.IsSoundValid(missing) ? "audio: missing file accepted" : "audio: missing file rejected");

		final tone:Sound = RaylibAudio.LoadSound(c.CStringRef.to("tone.wav"));
		if (RaylibAudio.IsSoundValid(tone)) {
			Sys.println(RaylibAudio.IsSoundPlaying(tone) ? "audio: playing before start" : "audio: loaded and quiet");
			RaylibAudio.SetSoundVolume(tone, c.Float32.fromFloat(0.8));
			RaylibAudio.SetSoundPitch(tone, c.Float32.fromFloat(1.0));
			RaylibAudio.PlaySound(tone);
			Sys.println(RaylibAudio.IsSoundPlaying(tone) ? "audio: playing" : "audio: not playing");
			RaylibAudio.UnloadSound(tone);
		}
		RaylibAudio.CloseAudioDevice();
		Sys.println(RaylibAudio.IsAudioDeviceReady() ? "audio: still open" : "audio: closed");
	}
}
