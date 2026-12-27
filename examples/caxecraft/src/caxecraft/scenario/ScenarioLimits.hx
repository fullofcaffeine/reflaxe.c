package caxecraft.scenario;

/**
	Hard CAXEMAP 1 limits.

	These bounds make editor behavior, validation work, memory use, and hostile
	input handling predictable. They are format limits, not hidden C-target
	restrictions, and therefore apply identically to Eval and native builds.
**/
final class ScenarioLimits {
	public static inline final MAX_FILE_BYTES:Int = 16777216;
	public static inline final MAX_RECORDS:Int = 131072;
	public static inline final MAX_TEXT_SCALARS:Int = 8192;
	public static inline final MAX_WORLD_WIDTH:Int = 128;
	public static inline final MAX_WORLD_HEIGHT:Int = 64;
	public static inline final MAX_WORLD_DEPTH:Int = 128;

	/**
		Blocks above the highest layer in which a player can still be.

		A player who may fly leaves the level through its top, and the rules must keep
		working there. The movement reads the same number as `World.SKY_HEIGHT`. A map
		cannot place an object in this sky.
	**/
	public static inline final SKY_HEIGHT:Int = 8;

	public static inline final MAX_WORLD_CELLS:Int = 1048576;
	public static inline final MAX_CHUNK_EDGE:Int = 32;
	public static inline final MAX_PALETTE_ENTRIES:Int = 256;
	public static inline final MAX_FLUIDS:Int = 4096;
	public static inline final MAX_OBJECTS:Int = 4096;
	public static inline final MAX_TAGS_PER_OBJECT:Int = 16;
	public static inline final MAX_DIALOGUES:Int = 1024;
	public static inline final MAX_DIALOGUE_LINES:Int = 128;
	public static inline final MAX_LOCALES:Int = 8;
	public static inline final MAX_MESSAGES_PER_LOCALE:Int = 4096;
	public static inline final MAX_OBJECTIVES:Int = 512;
	public static inline final MAX_ROUTES:Int = 64;
	public static inline final MAX_VARIABLES:Int = 1024;
	public static inline final MAX_RULES:Int = 2048;
	public static inline final MAX_SEQUENCES:Int = 512;
	public static inline final MAX_ACTIONS_PER_RULE:Int = 64;
	public static inline final MAX_PREDICATE_DEPTH:Int = 16;
	public static inline final MAX_DEFERRED_EVENTS:Int = 4096;
	public static inline final MAX_SEQUENCE_CALL_DEPTH:Int = 16;
	public static inline final MAX_EVENTS_PER_TICK:Int = 256;
	public static inline final MAX_RULE_EXECUTIONS_PER_TICK:Int = 2048;
	public static inline final MAX_ACTIONS_PER_TICK:Int = 8192;
	public static inline final MAX_SEQUENCE_CALLS_PER_TICK:Int = 1024;
	public static inline final MAX_SPAWNED_OBJECTS_PER_TICK:Int = 512;
	public static inline final MAX_SCHEDULED_WORK_PER_TICK:Int = 1024;
	public static inline final MAX_PREDICATE_EVALUATIONS_PER_TICK:Int = 8192;
	public static inline final MAX_FLOW_TRACE_ENTRIES_PER_TICK:Int = 18432;
}
