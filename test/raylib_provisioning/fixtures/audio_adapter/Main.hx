import caxecraft.app.RaylibSoundOutput;

/**
	Runs Caxecraft's real sound adapter through one complete game.

	The runner links this program with Raylib's audio code, miniaudio's null device,
	and an observer that prints each call to Raylib. The printed order is the test:
	a file with a wrong header never reaches Raylib, each loaded sound is released
	once, and the device closes last. No speaker makes a sound.
**/
class Main {
	/** Report what the adapter answers; the observer reports what Raylib was told. */
	static function main():Void {
		final output = new RaylibSoundOutput();
		Sys.println(output.open() ? "adapter: open" : "adapter: no device");
		for (name in ["missing", "slow-rate", "empty", "refused", "good"])
			Sys.println(output.load(name, "sounds/" + name + ".wav", 80) ? "adapter: loaded " + name : "adapter: refused " + name);
		output.setMasterVolume(50);
		output.start(0);
		output.close();
	}
}
