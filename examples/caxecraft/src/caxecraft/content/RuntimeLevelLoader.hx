package caxecraft.content;

import caxecraft.content.ContentPackageModel.ContentPackageError;
import caxecraft.content.ContentPackageModel.ContentPackageReadResult;
import caxecraft.content.ContentPackageModel.LoadedPackageBytes;
import caxecraft.content.ContentPackagePath.ContentPackagePathResult;
import caxecraft.content.LoadedContentGeneration.ContentGenerationBuildError;
import caxecraft.content.LoadedContentGeneration.ContentGenerationBuildResult;
import caxecraft.content.LoadedContentGeneration.ContentGenerationId;
import caxecraft.content.LevelContentResolver.StatefulObjectCollisionProfile;
import caxecraft.content.ResolvedLevelPlan.LevelPlayerOptions;
import caxecraft.content.ResolvedLevelPlan.ResolvedLevelPlanError;
import caxecraft.content.ResolvedLevelPlan.ResolvedLevelPlanResult;
import caxecraft.domain.CaxecraftTrace;
import caxecraft.domain.Companion.CompanionPoint;
import caxecraft.domain.EntityId;
import caxecraft.domain.GameSession;
import caxecraft.scenario.Scenario;
import caxecraft.scenario.ContentId;
import caxecraft.scenario.ScenarioId;
import caxecraft.scenario.ScenarioGeometry.VoxelBounds;
import caxecraft.scenario.ScenarioObject.ObjectPlacement;
import caxecraft.scenario.ScenarioCodecModel.ScenarioReadResult;
import caxecraft.scenario.ScenarioCodecModel.ParsedScenario;
import caxecraft.scenario.ScenarioDiagnostic;
import caxecraft.scenario.ScenarioEnvironment;
import caxecraft.scenario.ScenarioEnvironment.ScenarioHorizonEdge;
import caxecraft.scenario.ScenarioLexer;
import caxecraft.scenario.LocaleId;
import caxecraft.scenario.MessageId;
import caxecraft.scenario.ScenarioMessages;
import caxecraft.scenario.ScenarioMessages.resolveScenarioMessage;
import caxecraft.scenario.ScenarioStory.ScenarioDialogue;
import caxecraft.scenario.ScenarioStory.ScenarioDialogueLine;
import caxecraft.scenario.ScenarioStory.ScenarioJournalEntry;
import caxecraft.scenario.ScenarioStory.ScenarioObjective;
import caxecraft.scenario.ScenarioStory.ScenarioSpeakerName;
import caxecraft.scenario.ScenarioParser;
import caxecraft.scenario.ScenarioContentRegistry;
import caxecraft.scenario.ScenarioStory.ObjectiveState;
import caxecraft.scenario.ScenarioText;
import caxecraft.scenario.ScenarioValidator;
import haxe.io.Bytes;
#if caxecraft_runtime_level_testing
import caxecraft.content.LoadedContentGeneration.ContentGenerationBuildFault;
#end

/**
 * Loads one complete runtime level from owned CAXEMAP bytes.
 *
 * A package file and an already-owned in-memory byte vector differ only in how
 * bytes enter this module. Both then run the same lexer, parser, validator,
 * resolver, generation builder, and later `ActiveContent` publication. The
 * game selects a package file; the in-memory form keeps focused tests and
 * filesystem-free target adapters on the same semantic path. No live session
 * is accepted here, so every rejection leaves current gameplay unchanged.
 */
/**
 * The two byte sources admitted by the shared runtime loader.
 *
 * `InMemoryBytes` carries source bytes rather than pre-resolved terrain or
 * actor facts. This keeps embedded QA and targets without ambient filesystems
 * on the same parser and resolver as hosted package loading.
 */
enum RuntimeLevelSource {
	/**
	 * Already-owned bytes with an explicit diagnostic origin.
	 *
	 * The loader copies the input `Bytes` into the successful candidate. The
	 * candidate can later return another copy for editor reopening.
	 */
	InMemoryBytes(bytes:Bytes, rootLabel:String, logicalPath:String);

	/** Read exact owned bytes below an already-open package-root capability. */
	NativePackageFile(store:ContentPackageStore, logicalPath:String);

	/** Reuse one exact package read after an outer coordinator verified it. */
	AdmittedPackageBytes(content:LoadedPackageBytes);
}

/** Which byte source produced one successful candidate. */
enum RuntimeLevelAuthority {
	/** Bytes were already owned by the caller, such as an embedded QA fixture. */
	InMemorySource;

	/** Bytes were read from a staged package after process startup. */
	NativePackage;
}

/**
 * Source receipt reported beside one complete unpublished generation.
 *
 * `inputHash` is a deterministic 32-bit diagnostic fingerprint, not a
 * cryptographic security or cache identity. The package store's confinement,
 * exact-read, and changed-file checks own read safety. A later content-addressed
 * cache must use a separately proved cryptographic digest.
 */
typedef RuntimeLevelReceipt = {
	/** Explicit byte source selected for this load request. */
	final authority:RuntimeLevelAuthority;

	/** Application-chosen safe root name, never an unrestricted host path. */
	final rootLabel:String;

	/** Validated package-relative source spelling. */
	final logicalPath:String;

	/** Exact source byte count consumed by the shared lexer. */
	final byteLength:Int;

	/** Stable target-neutral fingerprint used for logs and parity tests. */
	final inputHash:Int;

	/** One for stable memory/package input, or two after a safe read retry. */
	final readAttempts:Int;
}

/** One exact source and parser result transferred into a visual editor. */
typedef RuntimeLevelEditableSource = {
	/** Immutable input spelling retained for package attachment checks. */
	final bytes:Bytes;

	/** Sole mutable model owner transferred without another lexer/parser pass. */
	final parsed:ParsedScenario;
}

/** Result of transferring a runtime candidate's sole editable model owner. */
enum RuntimeLevelEditableSourceClaim {
	/** Exact source bytes and their already parsed mutable model transferred. */
	EditableSourceClaimed(source:RuntimeLevelEditableSource);

	/** Another editor already owns this candidate's mutable model. */
	EditableSourceAlreadyClaimed;
}

/**
 * Target-neutral evidence for story and CaxeFlow facts retained from the map.
 *
 * Construction plans intentionally do not duplicate dialogue or objective
 * bodies. These counts and ordered identity digests prove that the shared
 * validated source—not a hardcoded game branch—supplied those authored facts.
 */
typedef RuntimeLevelAuthoredTrace = {
	/** Number of validated dialogue declarations. */
	final dialogues:Int;

	/** Ordered digest of validated dialogue identities. */
	final dialogueDigest:Int;

	/** Number of validated objective declarations. */
	final objectives:Int;

	/** Ordered digest of validated objective identities. */
	final objectiveDigest:Int;

	/** Number of validated CaxeFlow variables. */
	final flowVariables:Int;

	/** Number of validated CaxeFlow sequences. */
	final flowSequences:Int;

	/** Number of validated CaxeFlow rules. */
	final flowRules:Int;

	/** Ordered digest of all validated CaxeFlow declaration identities. */
	final flowDigest:Int;
}

/** One copy-owned trigger box retained for content-selected presentation. */
private typedef RuntimeTriggerZone = {
	final id:ScenarioId;
	final bounds:VoxelBounds;
}

/** Copy nested voxel records so the parsed scenario keeps no shared authority. */
private function copyVoxelBounds(bounds:VoxelBounds):VoxelBounds {
	return {
		origin: {x: bounds.origin.x, y: bounds.origin.y, z: bounds.origin.z},
		size: {width: bounds.size.width, height: bounds.size.height, depth: bounds.size.depth}
	};
}

/**
 * Keeps player-visible story text from one validated map.
 *
 * Runtime loading used to retain only counts and identity digests for story
 * data. That was enough to prove parsing. However, the game then drew text
 * from the entry map's compile-time catalog after travel.
 *
 * This value keeps the validated messages, dialogue, journal, objectives, and
 * trigger zones beside the unpublished generation. `ActivePlayableLevel` can
 * replace the world and its matching presentation in one publication.
 *
 * The loader owns the parsed scenario and does not expose its mutable Arrays.
 * Thus, the editor and caller do not share mutation authority with this value.
 */
@:allow(caxecraft.content.RuntimeLevelLoader)
final class RuntimeLevelPresentation {
	final messages:ScenarioMessages;
	final title:ScenarioText;
	final worldWidth:Int;
	final environmentAuthored:Bool;
	final environmentSkyRedValue:Int;
	final environmentSkyGreenValue:Int;
	final environmentSkyBlueValue:Int;
	final environmentHasSunValue:Bool;
	final environmentSunXValue:Int;
	final environmentSunYValue:Int;
	final environmentSunZValue:Int;
	final environmentSunRadiusMilliValue:Int;
	final environmentCloudCountValue:Int;
	final environmentCloudSpeedMilliValue:Int;
	final environmentCloudSeedValue:Int;
	final environmentHorizonMaskValue:Int;
	final speakerNames:Array<ScenarioSpeakerName>;
	final dialogues:Array<ScenarioDialogue>;
	final journal:Array<ScenarioJournalEntry>;
	final objectives:Array<ScenarioObjective>;
	final startingObjective:Null<ScenarioId>;
	final triggerZones:Array<RuntimeTriggerZone>;

	/** Retain presentation facts only after the complete scenario validates. */
	private function new(scenario:Scenario) {
		messages = scenario.messages;
		title = scenario.title;
		worldWidth = scenario.world.size.width;
		environmentAuthored = scenario.environment != null;
		environmentSkyRedValue = scenario.environment == null ? 126 : scenario.environment.sky.red;
		environmentSkyGreenValue = scenario.environment == null ? 190 : scenario.environment.sky.green;
		environmentSkyBlueValue = scenario.environment == null ? 201 : scenario.environment.sky.blue;
		environmentHasSunValue = scenario.environment != null && scenario.environment.sun != null;
		environmentSunXValue = scenario.environment == null || scenario.environment.sun == null ? 0 : scenario.environment.sun.x;
		environmentSunYValue = scenario.environment == null || scenario.environment.sun == null ? 0 : scenario.environment.sun.y;
		environmentSunZValue = scenario.environment == null || scenario.environment.sun == null ? 0 : scenario.environment.sun.z;
		environmentSunRadiusMilliValue = scenario.environment == null
			|| scenario.environment.sun == null ? 0 : scenario.environment.sun.radiusMilli;
		environmentCloudCountValue = scenario.environment == null ? 0 : scenario.environment.clouds.count;
		environmentCloudSpeedMilliValue = scenario.environment == null ? 0 : scenario.environment.clouds.speedMilli;
		environmentCloudSeedValue = scenario.environment == null ? 0 : scenario.environment.clouds.seed;
		var horizonMask = 0;
		if (scenario.environment != null) {
			for (edge in scenario.environment.edges)
				switch edge {
					case North:
						horizonMask |= 1;
					case South:
						horizonMask |= 2;
					case East:
						horizonMask |= 4;
					case West:
						horizonMask |= 8;
				}
			if (scenario.environment.continueWater)
				horizonMask |= 16;
		}
		environmentHorizonMaskValue = horizonMask;
		speakerNames = [];
		for (speakerName in scenario.story.speakerNames)
			speakerNames.push({speaker: speakerName.speaker, name: speakerName.name, portrait: speakerName.portrait});
		dialogues = [];
		for (dialogue in scenario.story.dialogues) {
			final lines:Array<ScenarioDialogueLine> = [];
			for (line in dialogue.lines)
				lines.push({speaker: line.speaker, text: line.text});
			dialogues.push({id: dialogue.id, lines: lines});
		}
		journal = [];
		for (entry in scenario.story.journal)
			journal.push({id: entry.id, title: entry.title, body: entry.body});
		objectives = [];
		var selected:Null<ScenarioId> = null;
		for (objective in scenario.story.objectives) {
			objectives.push({
				id: objective.id,
				title: objective.title,
				body: objective.body,
				initialState: objective.initialState
			});
			if (selected == null && objective.initialState == ObjectiveState.Active)
				selected = objective.id;
		}
		startingObjective = selected;
		triggerZones = [];
		for (object in scenario.objects)
			switch object.placement {
				case TriggerZone(bounds):
					triggerZones.push({id: object.id, bounds: copyVoxelBounds(bounds)});
				case _:
			}
	}

	/** Resolve the map title in the requested locale, using its declared fallback. */
	public inline function scenarioTitle(locale:LocaleId):String
		return resolve(title, locale);

	/** Width of the authored world before fixed native storage padding. */
	public inline function authoredWorldWidth():Int
		return worldWidth;

	/** Whether this exact level declared visual environment presentation. */
	public inline function hasAuthoredEnvironment():Bool
		return environmentAuthored;

	/** Authored red channel, meaningful only when an environment is present. */
	public inline function environmentSkyRed():Int
		return environmentSkyRedValue;

	/** Authored green channel, meaningful only when an environment is present. */
	public inline function environmentSkyGreen():Int
		return environmentSkyGreenValue;

	/** Authored blue channel, meaningful only when an environment is present. */
	public inline function environmentSkyBlue():Int
		return environmentSkyBlueValue;

	/** Whether the authored environment includes a sun. */
	public inline function environmentHasSun():Bool
		return environmentHasSunValue;

	/** Authored player-relative sun X direction. */
	public inline function environmentSunX():Int
		return environmentSunXValue;

	/** Authored player-relative sun Y direction. */
	public inline function environmentSunY():Int
		return environmentSunYValue;

	/** Authored player-relative sun Z direction. */
	public inline function environmentSunZ():Int
		return environmentSunZValue;

	/** Authored apparent sun radius in thousandths of a world unit. */
	public inline function environmentSunRadiusMilli():Int
		return environmentSunRadiusMilliValue;

	/** Authored number of deterministic clouds. */
	public inline function environmentCloudCount():Int
		return environmentCloudCountValue;

	/** Authored cloud speed in thousandths of a world unit per second. */
	public inline function environmentCloudSpeedMilli():Int
		return environmentCloudSpeedMilliValue;

	/** Authored deterministic cloud seed. */
	public inline function environmentCloudSeed():Int
		return environmentCloudSeedValue;

	/** Compact horizon edge and water-continuation settings. */
	public inline function environmentHorizonMask():Int
		return environmentHorizonMaskValue;

	/** Copy one named trigger box for a visual level handoff. */
	public function triggerZoneBounds(id:ScenarioId):Null<VoxelBounds> {
		for (zone in triggerZones)
			if (zone.id.text() == id.text())
				return copyVoxelBounds(zone.bounds);
		return null;
	}

	/**
	 * Resolve one stable message ID from this map's validated runtime catalog.
	 *
	 * The requested locale falls back through the map's declared default. An
	 * unknown ID returns empty text, so no partial catalog or nullable value
	 * escapes into the presentation layer.
	 */
	public function message(id:MessageId, locale:LocaleId):String {
		final translated = resolveScenarioMessage(messages, locale, id);
		return translated == null ? "" : translated;
	}

	/** Resolve the authored Adventure summary used by the title and campaign menus. */
	public inline function adventureTagline(locale:LocaleId):String
		return message(new MessageId("adventure_tagline"), locale);

	/** Resolve the first initially active objective title, or empty text when absent. */
	public inline function initialObjectiveTitle(locale:LocaleId):String
		return objectiveTitle(startingObjective, locale);

	/** Resolve the matching initial objective body, or empty text when absent. */
	public inline function initialObjectiveBody(locale:LocaleId):String
		return objectiveBody(startingObjective, locale);

	/** Return the first objective that starts active, or null when none does. */
	public inline function initialObjectiveId():Null<ScenarioId>
		return startingObjective;

	/**
	 * Resolve one authored dialogue line, or empty text when it is unavailable.
	 *
	 * The active level owns the validated dialogue records and locale catalog as
	 * one immutable presentation value. The HUD can therefore respond to a
	 * `DialogueRequested` event without knowing which NPC, campaign, or source
	 * file supplied the text. This first playable slice presents one line; a
	 * later conversation UI can use the same stable ID with an explicit cursor.
	 */
	public function dialogueLine(id:ScenarioId, lineIndex:Int, locale:LocaleId):String {
		if (lineIndex < 0)
			return "";
		for (dialogue in dialogues)
			if (dialogue.id.text() == id.text())
				return lineIndex < dialogue.lines.length ? resolve(dialogue.lines[lineIndex].text, locale) : "";
		return "";
	}

	/** Return the validated line count for one dialogue, or zero when unknown. */
	public function dialogueLineCount(id:ScenarioId):Int {
		for (dialogue in dialogues)
			if (dialogue.id.text() == id.text())
				return dialogue.lines.length;
		return 0;
	}

	/** Return one line's authored speaker identity, or null for narration or a missing line. */
	public function dialogueSpeaker(id:ScenarioId, lineIndex:Int):Null<ScenarioId> {
		if (lineIndex < 0)
			return null;
		for (dialogue in dialogues)
			if (dialogue.id.text() == id.text())
				return lineIndex < dialogue.lines.length ? dialogue.lines[lineIndex].speaker : null;
		return null;
	}

	/** Resolve one speaker's authored display name, or empty text for an older map. */
	public function speakerName(speaker:Null<ScenarioId>, locale:LocaleId):String {
		if (speaker == null)
			return "";
		for (entry in speakerNames)
			if (entry.speaker.text() == speaker.text())
				return resolve(entry.name, locale);
		return "";
	}

	/** Resolve one unlocked journal title by stable authored identity. */
	public function journalTitle(id:ScenarioId, locale:LocaleId):String {
		for (entry in journal)
			if (entry.id.text() == id.text())
				return resolve(entry.title, locale);
		return "";
	}

	/** Resolve one unlocked journal body by stable authored identity. */
	public function journalBody(id:ScenarioId, locale:LocaleId):String {
		for (entry in journal)
			if (entry.id.text() == id.text())
				return resolve(entry.body, locale);
		return "";
	}

	/** Resolve one validated objective title by stable authored identity. */
	public function objectiveTitle(id:Null<ScenarioId>, locale:LocaleId):String {
		if (id == null)
			return "";
		for (objective in objectives)
			if (objective.id.text() == id.text())
				return resolve(objective.title, locale);
		return "";
	}

	/** Resolve one validated objective body by stable authored identity. */
	public function objectiveBody(id:Null<ScenarioId>, locale:LocaleId):String {
		if (id == null)
			return "";
		for (objective in objectives)
			if (objective.id.text() == id.text())
				return resolve(objective.body, locale);
		return "";
	}

	/** Turn a literal or validated message reference into runtime-owned text. */
	function resolve(value:ScenarioText, locale:LocaleId):String {
		return switch value {
			case Literal(text): text;
			case Message(id):
				final translated = resolveScenarioMessage(messages, locale, id);
				translated == null ? "" : translated;
		};
	}
}

/**
 * Owns one complete unpublished generation and its source evidence.
 *
 * A class is appropriate because the generation owns mutable session identity
 * for one lifetime. The constructor is private, so callers cannot pair an
 * unrelated receipt or authored trace with a plausible generated session.
 */
@:allow(caxecraft.content.RuntimeLevelLoader)
final class RuntimeLevelCandidate {
	final loadedGeneration:LoadedContentGeneration;
	final sourceReceipt:RuntimeLevelReceipt;
	final editableSource:Bytes;
	final editableParsed:ParsedScenario;
	var editableClaimed:Bool;
	final authored:RuntimeLevelAuthoredTrace;
	final presentationValue:RuntimeLevelPresentation;

	private function new(generation:LoadedContentGeneration, receipt:RuntimeLevelReceipt, authoredTrace:RuntimeLevelAuthoredTrace,
			presentation:RuntimeLevelPresentation, source:Bytes, parsed:ParsedScenario) {
		loadedGeneration = generation;
		sourceReceipt = receipt;
		editableSource = source.sub(0, source.length);
		editableParsed = parsed;
		editableClaimed = false;
		authored = authoredTrace;
		presentationValue = presentation;
	}

	/** Complete generation that may be passed to `ActiveContent.publish`. */
	public inline function generation():LoadedContentGeneration
		return loadedGeneration;

	/** Copy the immutable scalar/string receipt for diagnostics and logging. */
	public function receipt():RuntimeLevelReceipt
		return {
			authority: sourceReceipt.authority,
			rootLabel: sourceReceipt.rootLabel,
			logicalPath: sourceReceipt.logicalPath,
			byteLength: sourceReceipt.byteLength,
			inputHash: sourceReceipt.inputHash,
			readAttempts: sourceReceipt.readAttempts
		};

	/** Copy the target-neutral story and flow evidence retained from validation. */
	public function authoredTrace():RuntimeLevelAuthoredTrace
		return {
			dialogues: authored.dialogues,
			dialogueDigest: authored.dialogueDigest,
			objectives: authored.objectives,
			objectiveDigest: authored.objectiveDigest,
			flowVariables: authored.flowVariables,
			flowSequences: authored.flowSequences,
			flowRules: authored.flowRules,
			flowDigest: authored.flowDigest
		};

	/**
	 * Copy the exact validated CAXEMAP bytes owned by this generation.
	 *
	 * The visual editor opens this copy instead of rereading a path that may now
	 * name another generation. Mutating the returned bytes cannot alter gameplay
	 * or a later editor session.
	 */
	public function sourceBytes():Bytes
		return editableSource.sub(0, editableSource.length);

	/**
	 * Transfer the already parsed level into one editor session.
	 *
	 * The first call returns the sole parser-result owner and exact source bytes.
	 * Later calls return `EditableSourceAlreadyClaimed`, preventing two editor
	 * sessions from sharing the same mutable scenario arrays.
	 */
	public function claimEditableSource():RuntimeLevelEditableSourceClaim {
		if (editableClaimed)
			return EditableSourceAlreadyClaimed;
		editableClaimed = true;
		return EditableSourceClaimed({bytes: editableSource.sub(0, editableSource.length), parsed: editableParsed});
	}

	/** Player-visible facts validated from the same map as `generation()`. */
	public inline function presentation():RuntimeLevelPresentation
		return presentationValue;
}

/** Exact stage that rejected a runtime-level request before publication. */
enum RuntimeLevelLoadError {
	/** In-memory metadata or package byte acquisition was rejected. */
	RuntimeLevelSourceRejected(error:ContentPackageError);

	/** Lexing, parsing, or semantic validation rejected the CAXEMAP bytes. */
	RuntimeLevelScenarioRejected(diagnostics:Array<ScenarioDiagnostic>);

	/** Engine/content resolution could not produce a complete private plan. */
	RuntimeLevelPlanRejected(error:ResolvedLevelPlanError);

	/** Fresh candidate construction failed without exposing partial state. */
	RuntimeLevelGenerationRejected(error:ContentGenerationBuildError);
}

/** One complete unpublished level candidate, or a closed fail-closed error. */
enum RuntimeLevelLoadResult {
	/** The candidate and its source evidence are complete and safe to inspect. */
	RuntimeLevelReady(candidate:RuntimeLevelCandidate);

	/** No generation escaped and no active owner was available to mutate. */
	RuntimeLevelRejected(error:RuntimeLevelLoadError);
}

private typedef RuntimeLevelInput = {
	final authority:RuntimeLevelAuthority;
	final rootLabel:String;
	final logicalPath:String;
	final bytes:Bytes;
	final readAttempts:Int;
}

private enum RuntimeLevelInputResult {
	RuntimeLevelInputReady(input:RuntimeLevelInput);
	RuntimeLevelInputRejected(error:ContentPackageError);
}

/**
 * Read, validate, resolve, and construct one complete unpublished level.
 *
 * A `ScenarioContentRegistry` validates authored names, while a
 * `LevelContentResolver` selects construction facts. The atomic package owner
 * passes one runtime registry through both narrow views so no generated
 * registry can remain hidden in either stage.
 */
function loadRuntimeLevel(source:RuntimeLevelSource, generationId:ContentGenerationId, validationRegistry:ScenarioContentRegistry,
		resolutionRegistry:LevelContentResolver, playerOptions:LevelPlayerOptions):RuntimeLevelLoadResult {
	return loadRuntimeLevelInternal(source, generationId, validationRegistry, resolutionRegistry, playerOptions
		#if caxecraft_runtime_level_testing, NoGenerationFault #end);
}

#if caxecraft_runtime_level_testing
/**
 * Test-only entry that stops candidate construction at one named stage.
 *
 * This function is absent from ordinary game builds. It proves that a package
 * read and successful parse still cannot expose a partial generation when a
 * later construction stage rejects.
 */
function loadRuntimeLevelWithFault(source:RuntimeLevelSource, generationId:ContentGenerationId, validationRegistry:ScenarioContentRegistry,
		resolutionRegistry:LevelContentResolver, playerOptions:LevelPlayerOptions, fault:ContentGenerationBuildFault):RuntimeLevelLoadResult {
	return loadRuntimeLevelInternal(source, generationId, validationRegistry, resolutionRegistry, playerOptions, fault);
}

/**
 * Rebuild a fresh level/session from one real decoded candidate for publication tests.
 *
 * Native complete-package tests use this after one real filesystem load. It
 * avoids rereading and rehashing identical bytes while still constructing a
 * distinct `GameSession`, generation identity, level owner, and copied receipt.
 * The helper is absent from ordinary product builds and cannot combine an
 * unrelated plan, presentation model, registry, or source receipt.
 */
function rebuildRuntimeLevelForPublicationTesting(candidate:RuntimeLevelCandidate, generationId:ContentGenerationId):RuntimeLevelLoadResult {
	final source = candidate.sourceBytes();
	final parsed = switch ScenarioLexer.read(source) {
		case ReadError(diagnostics): return RuntimeLevelRejected(RuntimeLevelScenarioRejected(diagnostics));
		case ReadOk(records):
			switch ScenarioParser.parse(records) {
				case ReadError(diagnostics): return RuntimeLevelRejected(RuntimeLevelScenarioRejected(diagnostics));
				case ReadOk(value): value;
			}
	};
	return switch LoadedContentGeneration.build(generationId, candidate.generation().plan(), candidate.generation().presentation()) {
		case ContentGenerationReady(generation):
			RuntimeLevelReady(new RuntimeLevelCandidate(generation, candidate.receipt(), candidate.authoredTrace(), candidate.presentation(), source, parsed));
		case ContentGenerationRejected(error):
			RuntimeLevelRejected(RuntimeLevelGenerationRejected(error));
	};
}
#end

/**
 * Share every semantic stage after source admission between both authorities.
 */
private function loadRuntimeLevelInternal(source:RuntimeLevelSource, generationId:ContentGenerationId, validationRegistry:ScenarioContentRegistry,
		resolutionRegistry:LevelContentResolver, playerOptions:LevelPlayerOptions
		#if caxecraft_runtime_level_testing, fault:ContentGenerationBuildFault #end):RuntimeLevelLoadResult {
	final input = switch admitRuntimeLevelInput(source) {
		case RuntimeLevelInputReady(value): value;
		case RuntimeLevelInputRejected(error): return RuntimeLevelRejected(RuntimeLevelSourceRejected(error));
	};
	final decoded = switch ScenarioLexer.read(input.bytes) {
		case ReadOk(records):
			switch ScenarioParser.parse(records) {
				case ReadOk(parsed):
					switch ScenarioValidator.validate(parsed, validationRegistry) {
						case ReadOk(validated): {parsed: parsed, scenario: validated};
						case ReadError(diagnostics): return RuntimeLevelRejected(RuntimeLevelScenarioRejected(diagnostics));
					}
				case ReadError(diagnostics):
					return RuntimeLevelRejected(RuntimeLevelScenarioRejected(diagnostics));
			}
		case ReadError(diagnostics):
			return RuntimeLevelRejected(RuntimeLevelScenarioRejected(diagnostics));
	};
	final parsed = decoded.parsed;
	final scenario = decoded.scenario;
	final resolved = switch ResolvedLevelPlan.resolve(scenario, resolutionRegistry, playerOptions) {
		case LevelPlanResolved(plan, presentation): {plan: plan, presentation: presentation};
		case LevelPlanRejected(error): return RuntimeLevelRejected(RuntimeLevelPlanRejected(error));
	};
	final built =
		#if caxecraft_runtime_level_testing
		fault == NoGenerationFault ? LoadedContentGeneration.build(generationId, resolved.plan,
			resolved.presentation) : LoadedContentGeneration.buildWithFault(generationId, resolved.plan, resolved.presentation, fault);
		#else
		LoadedContentGeneration.build(generationId, resolved.plan, resolved.presentation);
		#end
	return switch built {
		case ContentGenerationReady(generation):
			final actorEntities:Array<EntityId> = [];
			final actorIds:Array<ScenarioId> = [];
			final itemContentIds:Array<ContentId> = [];
			final statefulObjectIds:Array<ScenarioId> = [];
			final statefulObjectPositionsMilli:Array<Int> = [];
			final statefulObjectRadiiMilli:Array<Int> = [];
			final statefulObjectBoundsMilli:Array<Int> = [];
			final statefulObjectStateStarts:Array<Int> = [];
			final statefulObjectStateCounts:Array<Int> = [];
			final statefulObjectCollisionStates:Array<ContentId> = [];
			final statefulObjectCollisionSolid:Array<Int> = [];
			final triggerZoneIds:Array<ScenarioId> = [];
			final triggerZoneBounds:Array<Int> = [];
			for (binding in generation.actorBindings()) {
				actorEntities.push(binding.entityId);
				actorIds.push(binding.authoredId);
			}
			for (binding in generation.itemBindings())
				itemContentIds.push(binding.contentId);
			for (binding in generation.statefulObjectBindings()) {
				statefulObjectIds.push(binding.authoredId);
				statefulObjectPositionsMilli.push(binding.transform.xMilli);
				statefulObjectPositionsMilli.push(binding.transform.yMilli);
				statefulObjectPositionsMilli.push(binding.transform.zMilli);
				statefulObjectRadiiMilli.push(binding.interactionRadiusMilli);
				statefulObjectBoundsMilli.push(binding.bounds.widthMilli);
				statefulObjectBoundsMilli.push(binding.bounds.heightMilli);
				statefulObjectBoundsMilli.push(binding.bounds.depthMilli);
				statefulObjectBoundsMilli.push(binding.transform.yawDegrees);
				statefulObjectStateStarts.push(statefulObjectCollisionStates.length);
				statefulObjectStateCounts.push(binding.states.length);
				for (state in binding.states) {
					statefulObjectCollisionStates.push(state.state);
					statefulObjectCollisionSolid.push(switch state.collision {
						case StatefulObjectPassable: 0;
						case StatefulObjectSolid: 1;
					});
				}
			}
			for (object in scenario.objects)
				switch object.placement {
					case TriggerZone(bounds):
						triggerZoneIds.push(object.id);
						triggerZoneBounds.push(bounds.origin.x);
						triggerZoneBounds.push(bounds.origin.y);
						triggerZoneBounds.push(bounds.origin.z);
						triggerZoneBounds.push(bounds.size.width);
						triggerZoneBounds.push(bounds.size.height);
						triggerZoneBounds.push(bounds.size.depth);
					case _:
				}
			generation.session()
				.installValidatedScenarioFlow(scenario, validationRegistry, generation.plan().player().authoredId, actorEntities, actorIds, itemContentIds,
					statefulObjectIds, statefulObjectPositionsMilli, statefulObjectRadiiMilli, statefulObjectBoundsMilli, statefulObjectStateStarts,
					statefulObjectStateCounts, statefulObjectCollisionStates, statefulObjectCollisionSolid, triggerZoneIds, triggerZoneBounds);
			installCompanion(generation.session(), scenario, resolutionRegistry);
			RuntimeLevelReady(new RuntimeLevelCandidate(generation, {
				authority: input.authority,
				rootLabel: input.rootLabel,
				logicalPath: input.logicalPath,
				byteLength: input.bytes.length,
				inputHash: hashBytes(input.bytes),
				readAttempts: input.readAttempts
			}, authoredTrace(scenario), new RuntimeLevelPresentation(scenario),
				input.bytes, parsed));
		case ContentGenerationRejected(error):
			RuntimeLevelRejected(RuntimeLevelGenerationRejected(error));
	};
}

/**
	Give the session its authored companion and all checkpoint places.

	The session keeps the checkpoints also without a companion, because one can arrive
	with the player from another level.
**/
private function installCompanion(session:GameSession, scenario:Scenario, resolver:LevelContentResolver):Void {
	final checkpoints:Array<CompanionPoint> = [];
	for (object in scenario.objects)
		switch object.placement {
			case Checkpoint(transform):
				checkpoints.push({x: transform.xMilli / 1000.0, y: transform.yMilli / 1000.0, z: transform.zMilli / 1000.0});
			case Entity(entityType, transform):
				final profile = resolver.resolveCompanion(entityType);
				if (profile != null)
					session.placeCompanion(profile, transform.xMilli / 1000.0, transform.yMilli / 1000.0, transform.zMilli / 1000.0);
			case _:
		}
	session.adoptCompanionCheckpoints(checkpoints);
}

/** Acquire one immutable byte vector and normalized receipt from either source. */
private function admitRuntimeLevelInput(source:RuntimeLevelSource):RuntimeLevelInputResult {
	return switch source {
		case InMemoryBytes(bytes, rootLabel, logicalPath):
			if (rootLabel.length == 0 || rootLabel.indexOf("\x00") >= 0) RuntimeLevelInputRejected(RootUnavailable); else
				switch ContentPackagePath.parse(logicalPath) {
				case PathRejected(error):
					RuntimeLevelInputRejected(InvalidLogicalPath(error));
				case PathAccepted(path):
					if (bytes.length > ContentPackageStore.MAXIMUM_PACKAGE_BYTES)
							RuntimeLevelInputRejected(EntryTooLarge(ContentPackageStore.MAXIMUM_PACKAGE_BYTES)); else RuntimeLevelInputReady({
						authority: InMemorySource,
						rootLabel: rootLabel,
						logicalPath: path.text(),
						bytes: bytes,
						readAttempts: 1
					});
			}
		case NativePackageFile(store, logicalPath):
			switch store.read(logicalPath) {
				case PackageBytesRejected(error):
					RuntimeLevelInputRejected(error);
				case PackageBytesRead(content):
					RuntimeLevelInputReady({
						authority: NativePackage,
						rootLabel: content.provenance.rootLabel,
						logicalPath: content.provenance.logicalPath.text(),
						bytes: content.bytes,
						readAttempts: content.provenance.readAttempts
					});
			}
		case AdmittedPackageBytes(content):
			RuntimeLevelInputReady({
				authority: NativePackage,
				rootLabel: content.provenance.rootLabel,
				logicalPath: content.provenance.logicalPath.text(),
				bytes: content.bytes,
				readAttempts: content.provenance.readAttempts
			});
	};
}

/** Build deterministic story/flow evidence without retaining mutable source Arrays. */
private function authoredTrace(scenario:Scenario):RuntimeLevelAuthoredTrace {
	var dialogueDigest = hashStart();
	for (dialogue in scenario.story.dialogues)
		dialogueDigest = hashText(dialogueDigest, dialogue.id.text());
	var objectiveDigest = hashStart();
	for (objective in scenario.story.objectives)
		objectiveDigest = hashText(objectiveDigest, objective.id.text());
	var flowDigest = hashStart();
	for (variable in scenario.flow.variables)
		flowDigest = hashText(flowDigest, variable.id.text());
	for (sequence in scenario.flow.sequences)
		flowDigest = hashText(flowDigest, sequence.id.text());
	for (rule in scenario.flow.rules)
		flowDigest = hashText(flowDigest, rule.id.text());
	return {
		dialogues: scenario.story.dialogues.length,
		dialogueDigest: dialogueDigest,
		objectives: scenario.story.objectives.length,
		objectiveDigest: objectiveDigest,
		flowVariables: scenario.flow.variables.length,
		flowSequences: scenario.flow.sequences.length,
		flowRules: scenario.flow.rules.length,
		flowDigest: flowDigest
	};
}

/** Fold exact source bytes into a cheap log/parity fingerprint. */
private function hashBytes(bytes:Bytes):Int {
	var hash = hashStart();
	for (index in 0...bytes.length)
		hash = CaxecraftTrace.mix(hash, bytes.get(index));
	return hash;
}

/** Fold one UTF-8 identity into a deterministic authored-fact digest. */
private function hashText(hash:Int, value:String):Int {
	final bytes = Bytes.ofString(value);
	for (index in 0...bytes.length)
		hash = CaxecraftTrace.mix(hash, bytes.get(index));
	return hash;
}

/** Shared nonzero start value for deterministic trace fingerprints. */
private inline function hashStart():Int
	return 0x811C9DC5;
