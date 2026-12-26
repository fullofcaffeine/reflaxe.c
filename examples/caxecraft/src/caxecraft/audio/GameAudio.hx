package caxecraft.audio;

import caxecraft.audio.SoundCueSheet.SoundCue;
import caxecraft.audio.SoundCueSheet.SoundCueDefinition;
import caxecraft.scenario.ContentId;

/** What the Pause panel tells the player about sound. */
enum SoundStatus {
	SoundOn;
	SoundOff;

	/** This computer has no usable sound device, or the sound data is missing. */
	SoundUnavailable;
}

/**
	The one owner of sound in the running game.

	The application calls `play` after something happened. This class decides if a
	sound starts: sound must be on, the cue must not repeat too fast, and only a few
	sounds can play together. It owns the device from `open` until `close`.

	No method returns whether a sound played, and only the Pause panel reads
	`status`. Therefore game rules cannot depend on sound, and a game with sound, a
	muted game, and a game without a device all do the same things.

	The class counts time from the frame clock and the length in the cue sheet. It
	does not ask the device, so the same frames always give the same decisions.
**/
final class GameAudio {
	final sheet:Null<SoundCueSheet>;
	final output:SoundOutput;

	/** First voice of each cue, or -1 when no voice of that cue loaded. */
	final firstVoice:Array<Int> = [];

	/** Number of voices that loaded for each cue. */
	final voiceCount:Array<Int> = [];

	/** Time when each voice becomes silent. */
	final voiceEnds:Array<Float> = [];

	/** Earliest time for the next start of each cue. */
	final nextStart:Array<Float> = [];

	/** Milliseconds of presented frames since this object started. */
	var clock:Float = 0.0;

	var available:Bool = false;
	var enabled:Bool = true;

	/** Keep the two parts. It touches no device, so it cannot fail. */
	private function new(sheet:Null<SoundCueSheet>, output:SoundOutput) {
		this.sheet = sheet;
		this.output = output;
	}

	/**
		Open the device and load every cue.

		This is a named function and not the constructor, because it takes a device
		that `close` must give back, and because the device may be missing. The caller
		always gets a usable object.

		A missing sheet, device, or file makes the game quieter and never stops it.
		Each problem gives at most one log line, here at the start.
	**/
	public static function open(sheet:Null<SoundCueSheet>, output:SoundOutput):GameAudio {
		final audio = new GameAudio(sheet, output);
		if (sheet == null)
			return audio;
		if (!output.open()) {
			output.report("no sound device; the game continues without sound");
			return audio;
		}
		audio.available = true;
		output.setMasterVolume(sheet.masterVolumePercent);
		for (index in 0...sheet.cueCount())
			audio.loadCue(sheet.cueAt(index));
		return audio;
	}

	/** Load the copies of one cue. The first copy that fails ends this cue's list. */
	function loadCue(cue:SoundCueDefinition):Void {
		var loaded = 0;
		final first = voiceEnds.length;
		while (loaded < cue.maximumVoices && output.load(cue.id, cue.file, cue.volumePercent)) {
			voiceEnds.push(0.0);
			loaded++;
		}
		if (loaded == 0)
			output.report("sound file rejected: " + cue.file);
		firstVoice.push(loaded == 0 ? -1 : first);
		voiceCount.push(loaded);
		nextStart.push(0.0);
	}

	/** Tell the clock how much time one drawn frame took. */
	public function advance(seconds:Float):Void
		clock += seconds * 1000.0;

	/** Announce one moment of the game. */
	public function play(cue:SoundCue):Void
		start(cue);

	/** Announce an effect that a level rule asked for. An effect without a cue is silent. */
	public function playEffect(effect:ContentId):Void {
		final known = sheet;
		if (known == null)
			return;
		final cue = known.cueForEffect(effect.text());
		if (cue != null)
			start(cue);
	}

	/** Turn sound on or off. Sound that already plays also stops at once. */
	public function toggle():Void {
		enabled = !enabled;
		final known = sheet;
		if (available && known != null)
			output.setMasterVolume(enabled ? known.masterVolumePercent : 0);
	}

	/** The state that the Pause panel shows. */
	public function status():SoundStatus {
		if (!available)
			return SoundUnavailable;
		return enabled ? SoundOn : SoundOff;
	}

	/** Release the device. A second call does nothing. */
	public function close():Void {
		if (!available)
			return;
		available = false;
		output.close();
	}

	/** Start the first free voice of a cue, or drop the request. */
	function start(id:String):Void {
		final known = sheet;
		if (!available || !enabled || known == null)
			return;
		final index = known.indexOf(id);
		if (index < 0 || firstVoice[index] < 0 || clock < nextStart[index])
			return;
		var sounding = 0;
		for (end in voiceEnds)
			if (end > clock)
				sounding++;
		if (sounding >= known.maximumVoices)
			return;
		for (copy in 0...voiceCount[index]) {
			final voice = firstVoice[index] + copy;
			if (voiceEnds[voice] <= clock) {
				final cue = known.cueAt(index);
				voiceEnds[voice] = clock + cue.recipe.milliseconds;
				nextStart[index] = clock + cue.repeatMilliseconds;
				output.start(voice);
				return;
			}
		}
	}
}
