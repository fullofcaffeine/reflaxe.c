/**
	Shows a fixture that the collector really ran.

	A fixture that keeps an object alive proves nothing when no collection happens at
	that place, and its output would not change. So each fixture reads the collection
	count of its own program before and after it allocates garbage. The two functions
	are test-only C, because Haxe has no access to the collector's statistics.
**/
@:c.include("collector_observer.h", c.IncludeKind.Local)
extern class CollectorObserver {
	/** Remember how many collections memory pressure has started so far. */
	@:c.name("collector_begin_observation")
	static function beginObservation():Void;

	/** True when memory pressure started a collection after the last `beginObservation`. */
	@:c.name("collector_pressure_occurred")
	static function pressureOccurred():Bool;
}
