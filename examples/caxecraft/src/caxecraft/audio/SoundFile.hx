package caxecraft.audio;

import haxe.io.Bytes;

/**
	Knows the one exact form of Caxecraft's sound files.

	Each file is a WAV file with one channel, 16 bits for each sample, and 22,050
	samples in one second. A header of 44 bytes says so, and the samples follow. The
	synthesizer writes this header, and the game compares it before it plays a file.

	The comparison is a safety rule. A sound library believes the header, and a
	damaged one can make it write outside of its own memory. Accepting only our own
	form is simpler and safer than deciding which other headers are harmless.
**/
/** Samples in one second of every game sound. */
inline final SOUND_SAMPLE_RATE = 22050;

/** Bytes before the first sample. */
inline final SOUND_HEADER_BYTES = 44;

/** Longest accepted file: two seconds, the longest recipe that the cue sheet allows. */
inline final MAXIMUM_SOUND_FILE_BYTES = 88244;

/** Build the header for this many bytes of samples. */
function soundFileHeader(dataBytes:Int):Bytes {
	final header = Bytes.alloc(SOUND_HEADER_BYTES);
	writeMark(header, 0, "RIFF");
	writeNumber(header, 4, 4, SOUND_HEADER_BYTES - 8 + dataBytes);
	writeMark(header, 8, "WAVEfmt ");
	writeNumber(header, 16, 4, 16);
	writeNumber(header, 20, 2, 1); // whole-number samples
	writeNumber(header, 22, 2, 1); // one channel
	writeNumber(header, 24, 4, SOUND_SAMPLE_RATE);
	writeNumber(header, 28, 4, SOUND_SAMPLE_RATE * 2);
	writeNumber(header, 32, 2, 2);
	writeNumber(header, 34, 2, 16);
	writeMark(header, 36, "data");
	writeNumber(header, 40, 4, dataBytes);
	return header;
}

/** True only for a complete file in our form that holds at least one sample. */
function acceptsSoundFile(file:Bytes):Bool {
	final dataBytes = file.length - SOUND_HEADER_BYTES;
	if (dataBytes < 2 || dataBytes % 2 != 0 || file.length > MAXIMUM_SOUND_FILE_BYTES)
		return false;
	final expected = soundFileHeader(dataBytes);
	for (index in 0...SOUND_HEADER_BYTES)
		if (file.get(index) != expected.get(index))
			return false;
	return true;
}

private function writeMark(target:Bytes, place:Int, mark:String):Void {
	final letters = Bytes.ofString(mark);
	for (index in 0...letters.length)
		target.set(place + index, letters.get(index));
}

/** Write a whole number with its smallest byte first. */
private function writeNumber(target:Bytes, place:Int, size:Int, value:Int):Void
	for (index in 0...size)
		target.set(place + index, (value >> (8 * index)) & 255);
