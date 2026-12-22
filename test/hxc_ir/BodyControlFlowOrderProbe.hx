import reflaxe.c.ir.HxcIR;
import reflaxe.c.ir.HxcSourceSpan;
import reflaxe.c.lowering.CBodyControlFlow;

/**
	Checks that backward analysis preserves execution order across block layouts.

	A long jump chain must become the exact authored sequence. The expected plan
	comes from that simple contract, independently of dominance calculations.
	Reversing storage order after the entry exercises graph-based traversal.
**/
class BodyControlFlowOrderProbe {
	/** Run the focused contract without loading the compiler macro bootstrap. */
	public static function main():Void {
		run();
		Sys.println("BODY_CONTROL_FLOW_ORDER_OK");
	}

	/** Run the layout check and the failure-jump admission check. */
	public static function run():Void {
		requireOrder();
		requireFailureJumpRejected();
	}

	/**
		The planner's own edges leave out jumps taken when an instruction fails,
		so a function with one must be rejected instead of planned without it.
		A Dynamic operation is the case an earlier, incomplete check let through.
	**/
	static function requireFailureJumpRejected():Void {
		final source = new HxcSourceSpan("synthetic-failure.hx", 1, 1, 1, 2);
		function block(id:String, instructions:Array<HxcIRInstruction>, kind:HxcIRTerminatorKind):HxcIRBlock
			return {
				id: id,
				parameters: [],
				instructions: instructions,
				terminator: {kind: kind, source: source},
				source: source
			};
		final unbox:HxcIRInstruction = {
			id: "unbox",
			result: {id: "number", type: IRTInt(32, true)},
			kind: IRIODynamic(IRDUnbox("value", "operation", {
				kind: IRFResultError,
				target: IRFTBlock("handler"),
				arguments: [],
				cleanup: []
			})),
			source: source
		};
		final fn = functionOf([
			block("entry", [unbox],
				IRTBranch("condition", {targetBlockId: "handler", arguments: [], cleanup: []}, {targetBlockId: "done", arguments: [], cleanup: []})),
			block("handler", [], IRTReturn(null, [])),
			block("done", [], IRTReturn(null, []))
		], "entry", source);
		var message = "";
		try {
			new CBodyControlFlowPlanner().plan(fn);
		} catch (failure:haxe.Exception) {
			message = failure.message;
		}
		if (message.indexOf("does not yet admit instruction failure edge `entry`/`unbox` -> `handler`") < 0)
			throw 'a Dynamic failure jump must be rejected by control-flow planning, got: $message';
	}

	/** Require exact block coverage, order, and return completion in both layouts. */
	static function requireOrder():Void {
		final source = new HxcSourceSpan("synthetic-chain.hx", 1, 1, 1, 2);
		final size = 128;
		final blocks:Array<HxcIRBlock> = [
			for (index in 0...size)
				{
					id: 'block-$index',
					parameters: [],
					instructions: [],
					source: source,
					terminator: {
						source: source,
						kind: index + 1 == size ? IRTReturn(null, []) : IRTJump({
							targetBlockId: 'block-${index + 1}',
							arguments: [],
							cleanup: []
						})
					}
				}
		];
		for (reverse in [false, true]) {
			final tail = blocks.slice(1);
			if (reverse)
				tail.reverse();
			final fn = functionOf([blocks[0]].concat(tail), "block-0", source);
			final plan = new CBodyControlFlowPlanner().plan(fn);
			new CBodyControlFlowPlanVerifier().requireValid(fn, plan);
			switch plan {
				case CCFStructured(region, deferred):
					if (deferred.length != 0 || region.nodes.length != size - 1)
						throw "jump chain changed block coverage";
					for (index => node in region.nodes)
						switch node {
							case CFNBlock(id) if (id == 'block-$index'):
							case _: throw 'jump chain changed execution order at $index';
						}
					switch region.completion {
						case CFCSharedAbrupt(owner, target) if (owner == 'block-${size - 2}' && target == 'block-${size - 1}'):
						case _: throw 'jump chain lost its final return: ${region.completion}';
					}
				case _:
					throw "jump chain lost structured control flow";
			}
		}
	}

	static function functionOf(blocks:Array<HxcIRBlock>, entry:String, source:HxcSourceSpan):HxcIRFunction
		return {
			id: "chain",
			displayName: "chain",
			parameters: [],
			borrowedClassParameterIds: [],
			borrowedInterfaceParameterIds: [],
			borrowedClassLocalIds: [],
			borrowedInterfaceLocalIds: [],
			managedRoots: [],
			locals: [],
			returnType: IRTVoid,
			borrowedSpanReturn: null,
			failureConvention: IRFCInfallible,
			entryBlockId: entry,
			blocks: blocks,
			cleanupRegions: [],
			source: source
		};
}
