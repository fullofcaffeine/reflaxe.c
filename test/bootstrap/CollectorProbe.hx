
#if macro
/** Prints the memory-cleanup values of the Haxe process after the `reflaxe.c` library was activated. */
class CollectorProbe {
	public static function report():Void {
		final settings = eval.vm.Gc.get();
		Sys.println('HXC_COLLECTOR=${settings.minor_heap_size},${settings.space_overhead}');
	}
}
#end
