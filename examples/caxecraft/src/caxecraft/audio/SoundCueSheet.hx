package caxecraft.audio;

import caxecraft.content.ContentJson.ContentJsonField;
import caxecraft.content.ContentJson.ContentJsonNode;
import caxecraft.content.RuntimeSchema.RuntimeSchemaReader;
import haxe.io.Bytes;

/**
	Reads the one data file that describes Caxecraft's sounds.

	`assets/sounds/cues.json` owns every fact about a sound: its file, how loud it
	is, how often it can repeat, and the recipe that the synthesizer uses to build
	it. The game and `tools/CaxecraftSounds.hx` read it through this module, so a
	changed sound is a changed line of data and never a changed line of game code.

	Haxe names only the five moments that game code can announce. The reader rejects
	a sheet that lacks one of them, so a spelling mistake cannot make a sound vanish.
**/
/** The moments that game code announces. Each value is a cue ID in the data file. */
enum abstract SoundCue(String) to String {
	var Goal = "goal";
	var Menu = "menu";
	var Mine = "mine";
	var PickUp = "pick-up";
	var Place = "place";
}

/** Integer settings of the synthesizer. The sheet explains them by example. */
typedef SoundRecipe = {
	/** Length of the complete sound. */
	final milliseconds:Int;

	/** Pitch at the start and at the end; the pitch moves evenly between them. */
	final startHertz:Int;

	final endHertz:Int;

	/** Amount of clear tone and of rough noise, each from 0 to 256. */
	final tone:Int;

	final noise:Int;

	/** How much of the sharp part of the noise stays, from 1 (dull) to 256 (all). */
	final brightness:Int;

	/** Time from silence to full strength. A short attack sounds hard. */
	final attackMilliseconds:Int;

	/** Largest sample value; 32767 is the loudest that the file format can hold. */
	final peak:Int;
}

/** One sound with its playback rules. */
typedef SoundCueDefinition = {
	final id:String;

	/** Path below the asset directory. */
	final file:String;

	final volumePercent:Int;

	/** Smallest time between two starts of this cue. */
	final repeatMilliseconds:Int;

	/** Largest number of copies that can sound together. */
	final maximumVoices:Int;

	final recipe:SoundRecipe;
}

/** A sheet, or the line of the first problem in it. */
enum SoundCueSheetResult {
	SoundCueSheetReady(sheet:SoundCueSheet);
	SoundCueSheetRejected(line:Int);
}

/** Connects one effect ID of the content pack with a cue. */
private typedef SoundEffectBinding = {
	final effect:String;
	final cue:String;
}

/** Package path of the one sheet that describes all sounds. */
inline final SOUND_CUE_SHEET_PATH = "assets/sounds/cues.json";

/** Hard limit for one cue; the sheet can choose a smaller number. */
inline final MAXIMUM_VOICES_PER_CUE = 2;

/** Hard limit for all cues together; the sheet can choose a smaller number. */
inline final MAXIMUM_VOICES = 6;

/** All sounds of the game after complete validation. It never changes. */
final class SoundCueSheet {
	/** Volume of the whole game when sound is on. */
	public final masterVolumePercent:Int;

	/** Largest number of sounds that can play together. */
	public final maximumVoices:Int;

	final cues:Array<SoundCueDefinition>;
	final effects:Array<SoundEffectBinding>;

	/** Keep values that `read` already checked. */
	private function new(masterVolumePercent:Int, maximumVoices:Int, cues:Array<SoundCueDefinition>, effects:Array<SoundEffectBinding>) {
		this.masterVolumePercent = masterVolumePercent;
		this.maximumVoices = maximumVoices;
		this.cues = cues;
		this.effects = effects;
	}

	/** Number of cues; valid indexes are zero up to this number. */
	public function cueCount():Int
		return cues.length;

	/** One cue in file order. */
	public function cueAt(index:Int):SoundCueDefinition
		return cues[index];

	/** Index of a cue ID, or -1 when the sheet has no such cue. */
	public function indexOf(id:String):Int {
		for (index in 0...cues.length)
			if (cues[index].id == id)
				return index;
		return -1;
	}

	/** Cue ID for an effect of the content pack, or null for an effect without sound. */
	public function cueForEffect(effect:String):Null<String> {
		for (binding in effects)
			if (binding.effect == effect)
				return binding.cue;
		return null;
	}

	/** Read one complete sheet. A problem anywhere rejects all of it. */
	public static function read(bytes:Bytes):SoundCueSheetResult {
		final reader = new RuntimeSchemaReader();
		final sheet = readSheet(reader, bytes);
		final failure = reader.failure;
		if (sheet == null || failure != null)
			return SoundCueSheetRejected(failure == null ? 1 : failure.line);
		return SoundCueSheetReady(sheet);
	}

	static function readSheet(reader:RuntimeSchemaReader, bytes:Bytes):Null<SoundCueSheet> {
		final root = reader.parse(bytes);
		if (root == null)
			return null;
		final fields = reader.object(root, "sounds", ["schemaVersion", "masterVolumePercent", "maximumVoices", "cues", "effects"]);
		if (fields == null)
			return null;
		final version = integer(reader, fields, "schemaVersion", 1, 1);
		final master = integer(reader, fields, "masterVolumePercent", 1, 100);
		final voices = integer(reader, fields, "maximumVoices", 1, MAXIMUM_VOICES);
		final cueNodes = reader.array(reader.field(fields, "cues"), "cues", 1, 32);
		final effectNodes = reader.array(reader.field(fields, "effects"), "effects", 0, 64);
		if (version == null || master == null || voices == null || cueNodes == null || effectNodes == null)
			return null;

		final cues:Array<SoundCueDefinition> = [];
		for (node in cueNodes) {
			final cue = readCue(reader, node);
			if (cue == null)
				return null;
			for (earlier in cues)
				if (earlier.id == cue.id) {
					reader.reject(node, SchemaDuplicateId("cues", cue.id));
					return null;
				}
			cues.push(cue);
		}
		final effects:Array<SoundEffectBinding> = [];
		final sheet = new SoundCueSheet(master, voices, cues, effects);
		for (required in [SoundCue.Goal, SoundCue.Menu, SoundCue.Mine, SoundCue.PickUp, SoundCue.Place])
			if (sheet.indexOf(required) < 0) {
				reader.reject(root, SchemaUnresolvedReference("cues", required, "sound cue"));
				return null;
			}
		for (node in effectNodes) {
			final binding = readEffect(reader, node);
			if (binding == null)
				return null;
			if (sheet.indexOf(binding.cue) < 0) {
				reader.reject(node, SchemaUnresolvedReference("effects", binding.cue, "sound cue"));
				return null;
			}
			if (sheet.cueForEffect(binding.effect) != null) {
				reader.reject(node, SchemaDuplicateId("effects", binding.effect));
				return null;
			}
			effects.push(binding);
		}
		return sheet;
	}

	static function readCue(reader:RuntimeSchemaReader, node:ContentJsonNode):Null<SoundCueDefinition> {
		final fields = reader.object(node, "cue", [
			"id",
			"visibleSign",
			"file",
			"volumePercent",
			"repeatMilliseconds",
			"maximumVoices",
			"recipe"
		]);
		if (fields == null)
			return null;
		final id = text(reader, fields, "id", 32);
		// This sentence is for people. The reader makes sure that it exists: a sound
		// without a visible sign would leave out a child who cannot hear it.
		final visibleSign = text(reader, fields, "visibleSign", 200);
		final file = text(reader, fields, "file", 64);
		final volume = integer(reader, fields, "volumePercent", 1, 100);
		final repeat = integer(reader, fields, "repeatMilliseconds", 40, 10000);
		final voices = integer(reader, fields, "maximumVoices", 1, MAXIMUM_VOICES_PER_CUE);
		final recipeNode = reader.field(fields, "recipe");
		final recipe = recipeNode == null ? null : readRecipe(reader, recipeNode);
		if (id == null
			|| visibleSign == null
			|| file == null
			|| volume == null
			|| repeat == null
			|| voices == null
			|| recipe == null)
			return null;
		if (!RuntimeSchemaReader.validProfile(id) || file != "sounds/" + id + ".wav") {
			reader.reject(node, SchemaInvalidLogicalPath(file));
			return null;
		}
		return {
			id: id,
			file: file,
			volumePercent: volume,
			repeatMilliseconds: repeat,
			maximumVoices: voices,
			recipe: recipe
		};
	}

	static function readRecipe(reader:RuntimeSchemaReader, node:ContentJsonNode):Null<SoundRecipe> {
		final fields = reader.object(node, "recipe", [
			"milliseconds",
			"startHertz",
			"endHertz",
			"tone",
			"noise",
			"brightness",
			"attackMilliseconds",
			"peak"
		]);
		if (fields == null)
			return null;
		final milliseconds = integer(reader, fields, "milliseconds", 30, 2000);
		final startHertz = integer(reader, fields, "startHertz", 40, 4000);
		final endHertz = integer(reader, fields, "endHertz", 40, 4000);
		final tone = integer(reader, fields, "tone", 0, 256);
		final noise = integer(reader, fields, "noise", 0, 256);
		final brightness = integer(reader, fields, "brightness", 1, 256);
		final attack = integer(reader, fields, "attackMilliseconds", 1, 200);
		final peak = integer(reader, fields, "peak", 1, 32767);
		if (milliseconds == null || startHertz == null || endHertz == null || tone == null || noise == null || brightness == null || attack == null
			|| peak == null)
			return null;
		return {
			milliseconds: milliseconds,
			startHertz: startHertz,
			endHertz: endHertz,
			tone: tone,
			noise: noise,
			brightness: brightness,
			attackMilliseconds: attack,
			peak: peak
		};
	}

	static function readEffect(reader:RuntimeSchemaReader, node:ContentJsonNode):Null<SoundEffectBinding> {
		final fields = reader.object(node, "effect", ["effect", "cue"]);
		if (fields == null)
			return null;
		final effect = text(reader, fields, "effect", 128);
		final cue = text(reader, fields, "cue", 32);
		if (effect == null || cue == null)
			return null;
		return {effect: effect, cue: cue};
	}

	static function integer(reader:RuntimeSchemaReader, fields:Array<ContentJsonField>, name:String, minimum:Int, maximum:Int):Null<Int> {
		final node = reader.field(fields, name);
		return node == null ? null : reader.integer(node, name, minimum, maximum);
	}

	static function text(reader:RuntimeSchemaReader, fields:Array<ContentJsonField>, name:String, maximumBytes:Int):Null<String> {
		final node = reader.field(fields, name);
		return node == null ? null : reader.string(node, name, maximumBytes);
	}
}
