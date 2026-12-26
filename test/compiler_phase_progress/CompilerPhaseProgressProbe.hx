package;

#if macro
import haxe.macro.Expr;
import reflaxe.c.CPhaseTiming;
import reflaxe.c.CPhaseTiming.CDetailTimingId;
import reflaxe.c.CPhaseTiming.CPhaseTimingId;

/**
	Exercises successful and failed compiler progress lifecycles without a target build.

	The real target calls the same request and phase methods. This focused macro
	keeps the diagnostic schema test fast while preserving exact nesting order.
**/
class CompilerPhaseProgressProbe {
	/** Emit one complete request followed by one request aborted inside a phase. */
	public static function install():Expr {
		CPhaseTiming.beginRequest();
		final capture = CPhaseTiming.start(CPTypedInputCapture);
		CPhaseTiming.stop(capture);
		final target = CPhaseTiming.start(CPTargetPipeline);
		CPhaseTiming.describeRequest("portable", "debug");
		CPhaseTiming.startProgressDetail(Std.string(CDTHxcIRFunctionConstruction));
		CPhaseTiming.stopProgressDetail(Std.string(CDTHxcIRFunctionConstruction));
		final configuration = CPhaseTiming.start(CPConfigurationAndContracts);
		CPhaseTiming.stop(configuration);
		CPhaseTiming.stop(target);
		CPhaseTiming.finishRequest();

		CPhaseTiming.beginRequest();
		CPhaseTiming.start(CPTargetPipeline);
		CPhaseTiming.abortRequest("expected-failure");
		countWalks();
		return macro null;
	}

	/**
		Count one walk with three nodes, of which two belong to a nested span.

		`run.py` compiles this probe twice. Only the profiling define may count,
		so an ordinary build must keep both totals at zero.
	**/
	static function countWalks():Void {
		CPhaseTiming.beginRequest();
		final target = CPhaseTiming.start(CPTargetPipeline);
		CPhaseTiming.recordBodyWalk();
		CPhaseTiming.recordNodeVisit();
		final preparation = CPhaseTiming.startDetail(CDTHxcIRFunctionPreparation);
		CPhaseTiming.recordNodeVisit();
		CPhaseTiming.recordNodeVisit();
		CPhaseTiming.stopDetail(preparation);
		CPhaseTiming.stop(target);
		CPhaseTiming.finishRequest();
		Sys.println('HXC_WALK_TOTALS\t${CPhaseTiming.typedBodyWalks}\t${CPhaseTiming.typedNodeVisits}');
	}
}
#end
