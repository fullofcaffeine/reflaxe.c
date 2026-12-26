package;

import caxecraft.audio.SoundCueSheet;
import caxecraft.audio.SoundFile;
import haxe.io.Bytes;
import sys.FileSystem;
import sys.io.File;

/**
	Builds Caxecraft's short sounds as WAV files from `assets/sounds/cues.json`.

	To change a sound, change its recipe in that file and run
	`npm run caxecraft:sounds:refresh`. This tool contains no fact about one sound.

	Each sound mixes one clear tone with some noise, becomes loud quickly, and fades
	out. All arithmetic uses whole numbers. `Math.sin` and `Math.exp` can differ in
	the last digit between computers; whole numbers cannot, so every computer writes
	the same bytes and `--check` can compare them exactly.
**/
class CaxecraftSounds {
	/** One full turn of the tone. The upper half is the negative half of the wave. */
	static inline final FULL_TURN = 65536;

	static inline final HALF_TURN = 32768;

	/** Full strength of the volume curve. */
	static inline final FULL_ENVELOPE = 1024;

	static function main():Void {
		final arguments = Sys.args();
		final checkOnly = arguments.length == 2 && arguments[1] == "--check";
		if (arguments.length != 1 && !checkOnly) {
			Sys.println("usage: haxe --run CaxecraftSounds <asset-directory> [--check]");
			Sys.exit(2);
		}
		final directory = arguments[0];
		final sheet = switch SoundCueSheet.read(File.getBytes('$directory/sounds/cues.json')) {
			case SoundCueSheetReady(value): value;
			case SoundCueSheetRejected(line): throw 'sounds/cues.json is wrong at line $line';
		};
		for (index in 0...sheet.cueCount()) {
			final cue = sheet.cueAt(index);
			final samples = synthesize(cue.recipe);
			writeOrCheck('$directory/${cue.file}', encode(samples), checkOnly);
			Sys.println('${cue.file}: ${samples.length} samples');
		}
	}

	/** Build all samples of one sound, then bring its loudest sample to the recipe's peak. */
	static function synthesize(recipe:SoundRecipe):Array<Int> {
		final length = quotient(SOUND_SAMPLE_RATE * recipe.milliseconds, 1000);
		final attack = quotient(SOUND_SAMPLE_RATE * recipe.attackMilliseconds, 1000);
		final samples:Array<Int> = [];
		var phase = 0;
		var seed = 12345;
		var softNoise = 0;
		for (index in 0...length) {
			final hertz = recipe.startHertz + quotient((recipe.endHertz - recipe.startHertz) * index, length);
			phase = (phase + quotient(hertz * FULL_TURN, SOUND_SAMPLE_RATE)) % FULL_TURN;
			// This small random sequence never leaves the exact integer range.
			seed = (seed * 75 + 74) % 65537;
			// Follow the noise slowly to remove its sharp part.
			softNoise += ((seed - HALF_TURN - softNoise) * recipe.brightness) >> 8;
			final mixed = (wave(phase) * recipe.tone + softNoise * recipe.noise) >> 9;
			samples.push((mixed * envelope(index, length, attack)) >> 10);
		}
		// The speaker must start and stop at rest, or the player hears a click.
		samples[0] = 0;
		samples[length - 1] = 0;
		var loudest = 1;
		for (sample in samples)
			loudest = Std.int(Math.max(loudest, Math.abs(sample)));
		return [for (sample in samples) quotient(sample * recipe.peak, loudest)];
	}

	/** Volume at one sample: a straight rise during the attack and a soft fall to zero. */
	static function envelope(index:Int, length:Int, attack:Int):Int {
		final left = quotient((length - index) * FULL_ENVELOPE, length);
		final fall = (left * left) >> 10;
		return index < attack ? quotient(fall * index, attack) : fall;
	}

	/**
		A whole-number sine wave between -32764 and 32764.

		This is the approximation of Bhaskara from the seventh century. Its largest
		error is about 0.2 percent of full strength.
	**/
	static function wave(phase:Int):Int {
		final half = quotient(phase % HALF_TURN, 32);
		final area = half * (1024 - half);
		// The largest product is just below the limit of a 32-bit integer.
		final height = quotient(area * 8191, 81920 - quotient(area, 16));
		return phase < HALF_TURN ? height : -height;
	}

	/** Divide whole numbers and drop the fraction. A Float is exact for this range. */
	static inline function quotient(value:Int, divisor:Int):Int
		return Std.int(value / divisor);

	/** Put the samples behind the header that the game expects. */
	static function encode(samples:Array<Int>):Bytes {
		final dataBytes = samples.length * 2;
		final file = Bytes.alloc(SOUND_HEADER_BYTES + dataBytes);
		file.blit(0, soundFileHeader(dataBytes), 0, SOUND_HEADER_BYTES);
		for (index in 0...samples.length)
			file.setUInt16(SOUND_HEADER_BYTES + index * 2, samples[index] & 0xffff);
		return file;
	}

	/** Replace one file, or fail when the file differs from its recipe. */
	static function writeOrCheck(path:String, bytes:Bytes, checkOnly:Bool):Void {
		if (!checkOnly) {
			File.saveBytes(path, bytes);
			return;
		}
		if (!FileSystem.exists(path) || File.getBytes(path).compare(bytes) != 0)
			throw '$path differs from its recipe; run npm run caxecraft:sounds:refresh';
	}
}
