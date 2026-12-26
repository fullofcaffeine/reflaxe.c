package caxecraft.scenario;

/** Stable source coordinate in a decoded CAXEMAP document. */
typedef ScenarioCoordinate = {
	final line:Int;
	final column:Int;
	final record:Int;
}

/** Typed loading, validation, execution, and persistence failures. */
typedef ScenarioDiagnostic = {
	final coordinate:ScenarioCoordinate;
	final kind:ScenarioDiagnosticKind;
}

enum ScenarioDiagnosticKind {
	MalformedUtf8(byteOffset:Int);
	UnknownVersion(version:Int);
	UnknownRequiredFeature(feature:ContentId);
	InvalidToken;
	InvalidEscape;
	UnexpectedRecord(recordType:String);
	MissingRecord(expected:ScenarioExpectedRecord);
	IntegerOutOfRange;
	LimitExceeded(limit:ScenarioLimitKind, maximum:Int);
	InvalidRunTotal(chunk:ScenarioId, expected:Int, actual:Int);
	DuplicateContentId(id:ContentId);
	DuplicatePaletteCode(code:Int);
	DuplicateId(id:ScenarioId);
	DuplicateTag(objectId:ScenarioId, tag:ScenarioTag);
	DuplicateLocale(id:LocaleId);
	DuplicateMessage(locale:LocaleId, message:MessageId);
	UnknownDefaultLocale(id:LocaleId);
	UnresolvedMessage(id:MessageId);
	MissingTranslation(locale:LocaleId, message:MessageId);
	UnknownTranslation(locale:LocaleId, message:MessageId);
	UnresolvedReference(id:ScenarioId);
	InvalidSpeaker(speaker:ScenarioId, problem:ScenarioSpeakerProblem);
	UnresolvedContent(id:ContentId);
	ImpossiblePlacement(id:ScenarioId);
	InvalidRule(id:ScenarioId);
	InvalidRuleReference(id:ScenarioId, field:String, reference:ScenarioId, expected:String);
	RuleCycle(id:ScenarioId);
	InvalidExtension(id:ScenarioId);
	EventBudgetExhausted(maximum:Int);
	PersistenceFailed(stage:PersistenceStage);
}

/**
	What is wrong with one dialogue speaker, so that its author knows the repair.

	A plain unresolved reference would name only an ID. These cases separate the
	repairs: place a character, choose another picture, or choose another ID.
**/
enum ScenarioSpeakerProblem {
	/** A dialogue line uses a speaker that is neither an object nor a named voice. */
	Undeclared;

	/** The record names nobody in the level, and it has no portrait. */
	NotInLevel;

	/** Two records name the same speaker. */
	Repeated;

	/** An object owns this ID, and it cannot talk or the record gives it a second picture. */
	IsPlacedObject;

	/** Not exactly one valid content ID follows the word `portrait`. */
	PortraitNeedsCharacter;

	/** The content pack has no NPC or enemy with this ID. */
	UnknownCharacter(character:ContentId);
}

/** Closed list of required records so diagnostics never depend on prose tags. */
enum ScenarioExpectedRecord {
	FormatHeader;
	EndMapRecord;
	MapRecord;
	AssetPackRecord;
	DefaultLocaleRecord;
	TitleRecord;
	ModeRecord;
	EndEnvironmentRecord;
	WorldRecord;
	EndChunkRecord;
	EndObjectRecord;
	ObjectPlacementRecord;
	EndDialogueRecord;
	EndLocaleRecord;
	JournalBodyRecord;
	EndJournalRecord;
	ObjectiveBodyRecord;
	EndObjectiveRecord;
	EndRouteRecord;
	EndSequenceRecord;
	EndRuleRecord;
	ChoiceRecord;
	EndChoiceRecord;
	ExtensionDataRecord;
	EndExtensionRecord;
	CoreFeatureRecord;
	AirPaletteRecord;
	CompleteChunkCoverage;
	SinglePlayerSpawn;
}

/** Closed resource or work bound carried by a `LimitExceeded` diagnostic. */
enum ScenarioLimitKind {
	FileBytes;
	LogicalRecords;
	TextScalars;
	WorldWidth;
	WorldHeight;
	WorldDepth;
	WorldCells;
	PaletteEntries;
	Fluids;
	Objects;
	ObjectTags;
	Dialogues;
	DialogueLines;
	Locales;
	MessagesPerLocale;
	Objectives;
	Routes;
	Sequences;
	Variables;
	Rules;
	RuleActions;
	SequenceCallDepth;
}

enum PersistenceStage {
	CreateTemporary;
	WriteTemporary;
	FlushTemporary;
	ReplaceDestination;
	CleanupTemporary;
}
