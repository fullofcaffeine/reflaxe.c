package reflaxe.c.lowering;

import reflaxe.c.ir.HxcIR;
import reflaxe.c.ir.HxcIRBlockGraph;
import reflaxe.c.ir.HxcIRTraversal.HxcIRTraversalSite;
import reflaxe.c.ir.HxcIRTraversal.HxcIRTraversalVisitor;
import reflaxe.c.ir.HxcIRTraversal.instructionFailureEdge;
import reflaxe.c.ir.HxcIRTraversal.walkBlock;
#if (macro || reflaxe_runtime)
import reflaxe.c.CPhaseTiming;
import reflaxe.c.CPhaseTiming.CDetailTimingId;
#end

/** Why a reducible branch was admitted as one structured C `if`. */
enum CBodyBranchProof {
	/** Both arms meet at the verified immediate post-dominator. */
	CBPPostDominator(joinBlockId:String);

	/** Every normally continuing arm meets here; other arms complete abruptly. */
	CBPNormalJoin(joinBlockId:String);

	/** The true arm completes or escapes, while false is the continuation. */
	CBPTrueEscape(continuationBlockId:String);

	/** The false arm completes or escapes, while true is the continuation. */
	CBPFalseEscape(continuationBlockId:String);

	/** Both arms complete or escape, so the enclosing sequence is closed. */
	CBPClosed;
}

/** Why a structured switch either rejoins or closes all of its arms. */
enum CBodySwitchProof {
	CSPPostDominator(joinBlockId:String);
	CSPNormalJoin(joinBlockId:String);
	CSPClosed;
}

/**
	How a join proof treats a tail that only leads to a loop jump.

	Such a tail can stand inside its own arm or once after the whole branch. Both
	are correct C. The builder uses these cases to select the shape that reads best.
**/
private enum CBodyJoinPreference {
	/**
		An `if` keeps the tail in its arm, so that `if (done) break;` stays a guard.
		When the other arm needs its own branches to leave the loop, there is no
		guard form, and the tail can join at the enclosing stop.
	**/
	CJPBranch;

	/**
		A switch does the same, except when the tail reaches the enclosing stop.
		Then the arms join at that stop. This is a choice of shape, not a rule of
		correctness: it can move later work into `default:` (haxe_c-oogu.36).
	**/
	CJPSwitch;

	/** The validator checks only that the finished shape is correct. */
	CJPProofOnly;
}

/** Why a nested switch must hand a break to its enclosing loop. */
enum CBodyDeferredBreakReason {
	CDBRLoopBreakThroughSwitch;
}

/** One typed C switch label. Labels sharing a target share one arm body. */
enum CBodySwitchLabel {
	CSLValue(value:HxcIRConstant);
	CSLTag(tagName:String);
	CSLDefault;
}

/** A normal or abrupt completion at the end of one structural region. */
enum CBodyControlFlowCompletion {
	/** Control reaches the enclosing region's declared continuation. */
	CFCFallthrough;

	/** Every path was completed by nested structured nodes. */
	CFCClosed;

	CFCReturn(ownerBlockId:String);
	CFCThrow(ownerBlockId:String);
	CFCUnreachable(ownerBlockId:String);
	CFCBreak(ownerBlockId:String, targetBlockId:String);
	CFCContinue(ownerBlockId:String, targetBlockId:String);

	/**
		One structured edge into a shared abrupt tail.

		Haxe may merge identical `return`, `throw`, or unreachable cleanup tails
		from mutually exclusive source paths. C has no expression that names such
		a tail without `goto`; repeating the validated tail at each exit is the
		clear handwritten-C shape. The planner ranks a valid continuing join ahead
		of an abrupt join; otherwise a sequence of guard clauses would become a
		deeply nested `if (!condition) { ... }` chain. A shared abrupt join remains
		valid when every arm only computes the value returned by that one tail, as
		in a value-producing switch. This completion owns the remaining abrupt-only
		arm or a loop-local early exit without inventing a label. It never admits a
		normally continuing target, so it cannot duplicate later work or change
		evaluation order.
	**/
	CFCSharedAbrupt(ownerBlockId:String, targetBlockId:String);

	/**
		A bounded break that must cross a generated C switch.

		The emitter sets a loop-owned Boolean inside the switch, leaves the switch,
		and then breaks the loop. The target is the loop's validated exit block.
		This is not a fallback for ordinary sequencing or reducible selection.
	**/
	CFCDeferredBreak(ownerBlockId:String, targetBlockId:String, reason:CBodyDeferredBreakReason);
}

/** A sequence owns every listed node exactly once and declares how it ends. */
class CBodyControlFlowRegion {
	public final nodes:Array<CBodyControlFlowNode>;
	public final completion:CBodyControlFlowCompletion;

	public function new(nodes:Array<CBodyControlFlowNode>, completion:CBodyControlFlowCompletion) {
		this.nodes = nodes.copy();
		this.completion = completion;
	}

	public static function empty():CBodyControlFlowRegion
		return new CBodyControlFlowRegion([], CFCFallthrough);
}

/** One grouped switch arm and its independently validated structural body. */
class CBodyControlFlowSwitchArm {
	public final targetBlockId:String;
	public final labels:Array<CBodySwitchLabel>;
	public final body:CBodyControlFlowRegion;

	public function new(targetBlockId:String, labels:Array<CBodySwitchLabel>, body:CBodyControlFlowRegion) {
		this.targetBlockId = targetBlockId;
		this.labels = labels.copy();
		this.body = body;
	}
}

/**
	Closed target-owned structure between validated HxcIR and syntax-only CAST.

	Nodes identify HxcIR blocks instead of copying their instructions. This keeps
	the semantic IR authoritative while making the selected C control construct,
	its proof boundary, and its one-time block coverage explicit.
**/
enum CBodyControlFlowNode {
	CFNBlock(blockId:String);
	CFNIf(blockId:String, conditionValueId:String, whenTrue:CBodyControlFlowRegion, whenFalse:CBodyControlFlowRegion, proof:CBodyBranchProof);
	CFNWhile(headerBlockId:String, decisionBlockId:String, conditionValueId:String, continuesWhenTrue:Bool, condition:CBodyControlFlowRegion,
		body:CBodyControlFlowRegion, exitBlockId:String);
	CFNDoWhile(headerBlockId:String, decisionBlockId:String, conditionValueId:String, continuesWhenTrue:Bool, body:CBodyControlFlowRegion,
		condition:CBodyControlFlowRegion, exitBlockId:String);
	CFNSwitch(blockId:String, valueId:String, arms:Array<CBodyControlFlowSwitchArm>, proof:CBodySwitchProof);
	CFNTagSwitch(blockId:String, valueId:String, arms:Array<CBodyControlFlowSwitchArm>, proof:CBodySwitchProof);
}

/** The admitted whole-function control-flow policies. */
enum CBodyControlFlowPlan {
	CCFStructured(root:CBodyControlFlowRegion, deferredBreakTargets:Array<String>);

	/** A validated graph whose explicit exception continuations require labels. */
	CCFExceptionContinuations(exceptionTargets:Array<String>);

	/** A validated but genuinely irreducible graph retains the legacy CFG form. */
	CCFLegacyIrreducible(entryBlockIds:Array<String>);
}

private typedef CBodyLoopContext = {
	final headerBlockId:String;
	final breakTargetBlockId:String;

	/**
		The block that ends this structural iteration for join analysis.

		For `while`, this is also the C `continue` target. For `do ... while`, it
		is the trailing condition block: structured emission reaches that code by
		fallthrough because a literal C `continue` would skip the synthesized
		condition statements.
	**/
	final iterationBoundaryBlockId:String;

	final continueTargetBlockId:Null<String>;
}

private enum CBodyLinearExit {
	CLEBreak;
	CLEContinue;
	CLETerminal;
}

private typedef CBodySwitchArmBuilder = {
	final targetBlockId:String;
	final labels:Array<CBodySwitchLabel>;
}

private typedef CBodyLoopDecision = {
	final blockId:String;
	final conditionValueId:String;
	final insideBlockId:String;
	final exitBlockId:String;
	final continuesWhenTrue:Bool;
	final postTest:Bool;
}

/**
	One successful join proof retained only by its immutable function analysis.

	`allowed` is the caller's own map, not a copy. Every caller passes either
	`CBodyControlFlowAnalysis.reachable` or one `CBodyNaturalLoop.nodes` set, and
	neither changes after a proof can use it: `reachable` is filled once by the
	analysis constructor, and a loop's set receives its absorbed escape regions
	in `loopDecision` before the builder plans any branch inside that loop.
	`buildLoop` then sets `nodesFrozen`, and a later absorption fails with an
	internal error instead of silently changing a set that a proof holds. A
	copy per proof would cost one whole-region map each time: an early-return
	ladder with N blocks makes about N/2 proofs over the whole function, so its
	certificates held about N²/2 copied entries. The escape and bypass sets are
	still copied, because they hold at most three blocks.
**/
private typedef CBodyNormalJoinCertificate = {
	final candidate:String;
	final starts:Array<String>;
	final allowed:Map<String, Bool>;
	final escapeTargets:Map<String, Bool>;
	final iterationBypassTargets:Map<String, Bool>;
}

private class CBodyNaturalLoop {
	public final headerBlockId:String;
	public final nodes:Map<String, Bool> = [];
	public final backedgeSources:Map<String, Bool> = [];

	/**
		True once `buildLoop` has absorbed this loop's escape regions. After that,
		normal-join certificates keep `nodes` by reference, so the set must not
		change again; `absorbEscapeRegions` fails if it is asked to.
	**/
	public var nodesFrozen:Bool = false;

	/**
		Pure facts about the frozen `nodes` region, built on the first proof that
		uses it. See `CBodyRegionFacts`; the analysis attaches them only once
		`nodesFrozen` is true, so they can never describe an older node set.
	**/
	public var regionFacts:Null<CBodyRegionFacts> = null;

	public function new(headerBlockId:String) {
		this.headerBlockId = headerBlockId;
	}
}

/** Immutable block and exit indices for one natural-loop completion rule. */
private class CBodyCompletionLoopTemplate {
	public final nodes:Array<Int>;
	public final exits:Array<Int>;

	public function new(nodes:Array<Int>, exits:Array<Int>) {
		this.nodes = nodes;
		this.exits = exits;
	}
}

/** Builds and independently verifies the structural plan for one HxcIR CFG. */
class CBodyControlFlowPlanner {
	public function new() {}

	public function plan(fn:HxcIRFunction):CBodyControlFlowPlan {
		return planWithWorkReport(fn).plan;
	}

	/**
		Build a plan and expose deterministic algorithmic-work counts for focused
		performance tests. The counts describe graph searches, not elapsed time,
		so a busy machine cannot make the regression flaky.
	**/
	public function planWithWorkReport(fn:HxcIRFunction):CBodyControlFlowPlanningResult {
		#if (macro || reflaxe_runtime)
		final analysisTimer = CPhaseTiming.startDetail(CDTBodyControlFlowAnalysis, fn.id);
		#end
		final analysis = new CBodyControlFlowAnalysis(fn);
		analysis.requireAdmittedGraph();
		#if (macro || reflaxe_runtime)
		CPhaseTiming.stopDetail(analysisTimer);
		#end
		final exceptionTargets = analysis.exceptionContinuationTargets();
		if (exceptionTargets.length > 0) {
			return new CBodyControlFlowPlanningResult(CCFExceptionContinuations(exceptionTargets), analysis.workReport());
		}
		if (analysis.irreducibleEntries.length > 0) {
			return new CBodyControlFlowPlanningResult(CCFLegacyIrreducible(analysis.irreducibleEntries), analysis.workReport());
		}
		#if (macro || reflaxe_runtime)
		final constructionTimer = CPhaseTiming.startDetail(CDTBodyControlFlowConstruction, fn.id);
		#end
		final builder = new CBodyControlFlowBuilder(fn, analysis);
		final result = builder.build();
		#if (macro || reflaxe_runtime)
		CPhaseTiming.stopDetail(constructionTimer);
		final validationTimer = CPhaseTiming.startDetail(CDTBodyControlFlowValidation, fn.id);
		#end
		new CBodyControlFlowPlanValidator(fn, analysis, true).requireValid(result);
		#if (macro || reflaxe_runtime)
		CPhaseTiming.stopDetail(validationTimer);
		#end
		return new CBodyControlFlowPlanningResult(result, analysis.workReport());
	}
}

/** A structural plan paired with stable work counts from the same request. */
@:noCompletion
class CBodyControlFlowPlanningResult {
	public final plan:CBodyControlFlowPlan;
	public final work:CBodyControlFlowWorkReport;

	public function new(plan:CBodyControlFlowPlan, work:CBodyControlFlowWorkReport) {
		this.plan = plan;
		this.work = work;
	}
}

/**
	Machine-independent evidence for the normal-join search.

	A "candidate proof" is the expensive check that every normal path reaches a
	possible join and that branch prefixes do not overlap. A "distance search"
	is one breadth-first walk from one branch start; the ranking inside a
	normal-join search walks only as far as its candidate order needs. Each
	completion-set search works on a local region, the blocks its starts reach
	before the candidate, and dequeues a block only when all of that block's
	required successors have completed. A *continuation question* asks whether
	a block lies in the candidate's continuation; most are answered from a
	shared component index without walking. An *immediate post-dominator* is the first
	block that every path from a source block must reach; plan construction and
	validation may ask for that same settled graph fact. Each question is one
	read from the block graph's table, so only the number of questions is
	counted. Keeping these counts separate makes repeated graph work visible
	without relying on machine timing.
**/
@:noCompletion
class CBodyControlFlowWorkReport {
	/** Calls to `normalJoin`, the ranked search for a join that has no post-dominator proof. */
	public final normalJoinSearches:Int;

	/**
		Candidate proofs that found no reusable certificate: one for each
		candidate a search tries, plus one for each validator or loop-boundary
		proof that found no certificate.
	**/
	public final normalJoinCandidateProofs:Int;

	/**
		Distance walks started: one for each start of every search that reaches
		the ranking, plus one for each start of a validator or loop-boundary
		proof that found no certificate.
	**/
	public final normalJoinDistanceSearches:Int;

	/**
		Blocks expanded by those distance walks.

		A search's ranking walk stops as soon as the order of the candidates it
		tries is certain, so it counts only the blocks needed for that order. A
		validator or loop-boundary walk still runs to the end and counts every
		block it reaches. Before haxe_c-wlap.6 every walk ran to the end, and an
		early-return ladder with N blocks reported about N²/4 visits; the lazy
		ranking reports about N/2.
	**/
	public final normalJoinDistanceBlockVisits:Int;

	public final completionSetSearches:Int;

	/**
		Completion rules initialized: one for each block with successors in a
		search's local region (see `completionRegionBlockVisits`).
	**/
	public final completionSetInitialBlockScans:Int;

	public final completionSetWorklistDequeues:Int;

	/**
		Abrupt-completion sets computed. Each allowed region computes its set
		once; a later search over the same region reuses it and counts in
		`abruptCompletionSetReuses` instead.
	**/
	public final abruptCompletionSetSearches:Int;

	public final abruptCompletionSetInitialBlockScans:Int;
	public final abruptCompletionSetWorklistDequeues:Int;

	/**
		Forward walks started: one for each continuation index built (one per
		allowed region and escape set), plus one for each proof whose
		continuation questions needed a bounded walk.
	**/
	public final forwardReachabilitySearches:Int;

	/**
		Blocks visited by forward-reachability work: every block a continuation
		index puts in its graph, plus every block a bounded continuation walk
		expands.

		Before haxe_c-wlap.6 each candidate proof walked the candidate's whole
		continuation, so an early-return ladder with N blocks reported about N²/4
		visits. The index answers that ladder's questions from its order alone and
		reports about N.
	**/
	public final forwardReachabilityBlockVisits:Int;

	public final prefixDisjointSearches:Int;
	public final prefixDisjointBlockVisits:Int;

	/** Questions answered from the graph's immediate post-dominator table. */
	public final immediatePostDominatorQueries:Int;

	/** Questions of the form "is this block in the candidate's continuation?". */
	public final continuationQueries:Int;

	/** Blocks expanded by the bounded walks that answer the questions the index order cannot. */
	public final continuationSearchBlockVisits:Int;

	/**
		Blocks placed in the local regions of completion searches. A region holds
		only the blocks a start can reach before the candidate, so a search no
		longer seeds every return in the function.
	**/
	public final completionRegionBlockVisits:Int;

	/** Completion searches that reused their region's abrupt-completion set. */
	public final abruptCompletionSetReuses:Int;

	public function new(normalJoinSearches:Int, normalJoinCandidateProofs:Int, normalJoinDistanceSearches:Int, normalJoinDistanceBlockVisits:Int,
			completionSetSearches:Int, completionSetInitialBlockScans:Int, completionSetWorklistDequeues:Int, abruptCompletionSetSearches:Int,
			abruptCompletionSetInitialBlockScans:Int, abruptCompletionSetWorklistDequeues:Int, forwardReachabilitySearches:Int,
			forwardReachabilityBlockVisits:Int, prefixDisjointSearches:Int, prefixDisjointBlockVisits:Int, immediatePostDominatorQueries:Int,
			continuationQueries:Int, continuationSearchBlockVisits:Int, completionRegionBlockVisits:Int, abruptCompletionSetReuses:Int) {
		this.normalJoinSearches = normalJoinSearches;
		this.normalJoinCandidateProofs = normalJoinCandidateProofs;
		this.normalJoinDistanceSearches = normalJoinDistanceSearches;
		this.normalJoinDistanceBlockVisits = normalJoinDistanceBlockVisits;
		this.completionSetSearches = completionSetSearches;
		this.completionSetInitialBlockScans = completionSetInitialBlockScans;
		this.completionSetWorklistDequeues = completionSetWorklistDequeues;
		this.abruptCompletionSetSearches = abruptCompletionSetSearches;
		this.abruptCompletionSetInitialBlockScans = abruptCompletionSetInitialBlockScans;
		this.abruptCompletionSetWorklistDequeues = abruptCompletionSetWorklistDequeues;
		this.forwardReachabilitySearches = forwardReachabilitySearches;
		this.forwardReachabilityBlockVisits = forwardReachabilityBlockVisits;
		this.prefixDisjointSearches = prefixDisjointSearches;
		this.prefixDisjointBlockVisits = prefixDisjointBlockVisits;
		this.immediatePostDominatorQueries = immediatePostDominatorQueries;
		this.continuationQueries = continuationQueries;
		this.continuationSearchBlockVisits = continuationSearchBlockVisits;
		this.completionRegionBlockVisits = completionRegionBlockVisits;
		this.abruptCompletionSetReuses = abruptCompletionSetReuses;
	}

	/** Report that an exact cache hit performed no graph searches this request. */
	public static function zero():CBodyControlFlowWorkReport
		return new CBodyControlFlowWorkReport(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

/**
	Rechecks a previously built plan against its source HxcIR function.

	The planner invokes the same implementation before returning, while this
	public facade lets focused tests and future phase boundaries prove that a
	plan was not corrupted after construction. Validation only checks facts; it
	does not repair, normalize, or otherwise rewrite the plan.
**/
class CBodyControlFlowPlanVerifier {
	public function new() {}

	public function requireValid(fn:HxcIRFunction, plan:CBodyControlFlowPlan):Void {
		final analysis = new CBodyControlFlowAnalysis(fn);
		analysis.requireAdmittedGraph();
		new CBodyControlFlowPlanValidator(fn, analysis, false).requireValid(plan);
	}
}

private class CBodyControlFlowBuilder {
	final fn:HxcIRFunction;
	final analysis:CBodyControlFlowAnalysis;
	final planned:Map<String, Bool> = [];
	final deferredBreakTargets:Map<String, Bool> = [];

	public function new(fn:HxcIRFunction, analysis:CBodyControlFlowAnalysis) {
		this.fn = fn;
		this.analysis = analysis;
	}

	public function build():CBodyControlFlowPlan {
		final root = buildSequence(fn.entryBlockId, null, null, true, analysis.reachable, null);
		for (blockId in analysis.orderedReachable) {
			if (!planned.exists(blockId))
				fail("structural plan for `" + fn.id + "` omitted reachable block `" + blockId + "`");
		}
		final targets = [for (blockId in deferredBreakTargets.keys()) blockId];
		targets.sort(analysis.compareBlockIds);
		return CCFStructured(root, targets);
	}

	function buildSequence(startBlockId:String, stopBlockId:Null<String>, loop:Null<CBodyLoopContext>, breakIsDirect:Bool, allowed:Map<String, Bool>,
			suppressedLoopHeader:Null<String>):CBodyControlFlowRegion {
		final nodes:Array<CBodyControlFlowNode> = [];
		var current:Null<String> = startBlockId;
		while (current != null) {
			if (current == stopBlockId)
				return new CBodyControlFlowRegion(nodes, CFCFallthrough);
			if (!allowed.exists(current))
				fail(("structural sequence in `" + fn.id + "` escaped its admitted region through `" + current + "`")
					+ (" [start=" + startBlockId + ", stop=" + (stopBlockId == null ? "none" : stopBlockId) + ", loop="
						+ (loop == null ? "none" : loop.headerBlockId) + "]"));
			if (planned.exists(current)) {
				final predecessors = analysis.predecessorIds(current);
				predecessors.sort(analysis.compareBlockIds);
				fail(("structural sequence in `" + fn.id + "` would emit block `" + current + "` more than once")
					+ (" [start=" + startBlockId + ", stop=" + (stopBlockId == null ? "none" : stopBlockId) + ", loop="
						+ (loop == null ? "none" : loop.headerBlockId) + ", ")
					+ ("predecessors=" + predecessors.join(",") + "]"));
			}

			final naturalLoop = analysis.loopsByHeader.get(current);
			if (naturalLoop != null && current != suppressedLoopHeader && loopFits(naturalLoop, allowed)) {
				final lowered = buildLoop(naturalLoop, allowed);
				nodes.push(lowered.node);
				current = lowered.exitBlockId;
				continue;
			}

			final block = analysis.requireBlock(current);
			final terminator = requireTerminator(block);
			switch terminator.kind {
				case IRTJump(edge):
					analysis.requirePlainEdge(edge, block.id);
					claim(block.id);
					nodes.push(CFNBlock(block.id));
					if (edge.targetBlockId == stopBlockId)
						return new CBodyControlFlowRegion(nodes, CFCFallthrough);
					final completion = edgeCompletion(block.id, edge.targetBlockId, loop, breakIsDirect);
					if (completion != null)
						return new CBodyControlFlowRegion(nodes, completion);
					current = edge.targetBlockId;
				case IRTBranch(conditionValueId, whenTrue, whenFalse):
					analysis.requirePlainEdge(whenTrue, block.id);
					analysis.requirePlainEdge(whenFalse, block.id);
					claim(block.id);
					final branch = buildBranch(block, conditionValueId, whenTrue.targetBlockId, whenFalse.targetBlockId, stopBlockId, loop, breakIsDirect,
						allowed, suppressedLoopHeader);
					nodes.push(branch.node);
					if (branch.continuationBlockId == null)
						return new CBodyControlFlowRegion(nodes, CFCClosed);
					current = branch.continuationBlockId;
				case IRTSwitch(valueId, cases, defaultEdge):
					claim(block.id);
					final arms:Array<CBodySwitchArmBuilder> = [];
					for (item in cases) {
						analysis.requirePlainEdge(item.edge, block.id);
						addSwitchLabel(arms, item.edge.targetBlockId, CSLValue(item.value));
					}
					analysis.requirePlainEdge(defaultEdge, block.id);
					addSwitchLabel(arms, defaultEdge.targetBlockId, CSLDefault);
					final lowered = buildSwitch(block, valueId, arms, false, stopBlockId, loop, allowed, suppressedLoopHeader);
					nodes.push(lowered.node);
					if (lowered.continuationBlockId == null)
						return new CBodyControlFlowRegion(nodes, CFCClosed);
					current = lowered.continuationBlockId;
				case IRTTagSwitch(valueId, cases, defaultEdge):
					claim(block.id);
					final arms:Array<CBodySwitchArmBuilder> = [];
					for (item in cases) {
						analysis.requirePlainEdge(item.edge, block.id);
						addSwitchLabel(arms, item.edge.targetBlockId, CSLTag(item.tagName));
					}
					if (defaultEdge != null) {
						analysis.requirePlainEdge(defaultEdge, block.id);
						addSwitchLabel(arms, defaultEdge.targetBlockId, CSLDefault);
					}
					final lowered = buildSwitch(block, valueId, arms, true, stopBlockId, loop, allowed, suppressedLoopHeader);
					nodes.push(lowered.node);
					if (lowered.continuationBlockId == null)
						return new CBodyControlFlowRegion(nodes, CFCClosed);
					current = lowered.continuationBlockId;
				case IRTReturn(_, _):
					claim(block.id);
					nodes.push(CFNBlock(block.id));
					return new CBodyControlFlowRegion(nodes, CFCReturn(block.id));
				case IRTThrow(_, _):
					claim(block.id);
					nodes.push(CFNBlock(block.id));
					return new CBodyControlFlowRegion(nodes, CFCThrow(block.id));
				case IRTUnreachable:
					claim(block.id);
					nodes.push(CFNBlock(block.id));
					return new CBodyControlFlowRegion(nodes, CFCUnreachable(block.id));
			}
		}
		return new CBodyControlFlowRegion(nodes, CFCClosed);
	}

	function buildBranch(block:HxcIRBlock, conditionValueId:String, trueTarget:String, falseTarget:String, stopBlockId:Null<String>,
			loop:Null<CBodyLoopContext>, breakIsDirect:Bool, allowed:Map<String, Bool>, suppressedLoopHeader:Null<String>):{
		final node:CBodyControlFlowNode;
		final continuationBlockId:Null<String>;
	} {
		// A whole-function post-dominator can sit in a later loop iteration.
		// Inside a loop, use the iteration-bounded normal-join proof below so a
		// continue/header edge cannot make that future block look local.
		final provenJoin = loop == null ? analysis.immediatePostDominator(block.id) : null;
		if (provenJoin != null
			&& allowed.exists(provenJoin)
			&& provenJoin != loopBreakTarget(loop)
			&& provenJoin != loopIterationBoundaryTarget(loop)) {
			final trueRegion = trueTarget == provenJoin ? CBodyControlFlowRegion.empty() : buildSequence(trueTarget, provenJoin, loop, breakIsDirect, allowed,
				suppressedLoopHeader);
			final falseRegion = falseTarget == provenJoin ? CBodyControlFlowRegion.empty() : buildSequence(falseTarget, provenJoin, loop, breakIsDirect,
				allowed, suppressedLoopHeader);
			return {
				node: CFNIf(block.id, conditionValueId, trueRegion, falseRegion, CBPPostDominator(provenJoin)),
				continuationBlockId: provenJoin
			};
		}
		final normalJoin = findNormalJoin([trueTarget, falseTarget], allowed, loop, stopBlockId, CJPBranch);
		if (normalJoin != null) {
			final trueRegion = buildNormalJoinArm(block.id, trueTarget, normalJoin, loop, breakIsDirect, allowed, suppressedLoopHeader);
			final falseRegion = buildNormalJoinArm(block.id, falseTarget, normalJoin, loop, breakIsDirect, allowed, suppressedLoopHeader);
			return {
				node: CFNIf(block.id, conditionValueId, trueRegion, falseRegion, CBPNormalJoin(normalJoin)),
				continuationBlockId: normalJoin
			};
		}
		final trueExit = linearExit(trueTarget, falseTarget, stopBlockId, loop, allowed);
		final falseExit = linearExit(falseTarget, trueTarget, stopBlockId, loop, allowed);
		if (trueExit != null || falseExit != null) {
			final trueRegion = trueExit == null ? CBodyControlFlowRegion.empty() : buildEdgeRegion(trueTarget, block.id, loop, breakIsDirect, allowed,
				suppressedLoopHeader);
			final falseRegion = falseExit == null ? CBodyControlFlowRegion.empty() : buildEdgeRegion(falseTarget, block.id, loop, breakIsDirect, allowed,
				suppressedLoopHeader);
			if (trueExit != null && falseExit != null) {
				return {
					node: CFNIf(block.id, conditionValueId, trueRegion, falseRegion, CBPClosed),
					continuationBlockId: null
				};
			}
			if (trueExit != null) {
				return {
					node: CFNIf(block.id, conditionValueId, trueRegion, falseRegion, CBPTrueEscape(falseTarget)),
					continuationBlockId: falseTarget
				};
			}
			return {
				node: CFNIf(block.id, conditionValueId, trueRegion, falseRegion, CBPFalseEscape(trueTarget)),
				continuationBlockId: trueTarget
			};
		}

		var join = loop == null ? analysis.immediatePostDominator(block.id) : null;
		if (join != null && (!allowed.exists(join) || join == loopBreakTarget(loop) || join == loopIterationBoundaryTarget(loop)))
			join = null;
		if (join == null) {
			final trueRegion = buildSequence(trueTarget, null, loop, breakIsDirect, allowed, suppressedLoopHeader);
			final falseRegion = buildSequence(falseTarget, null, loop, breakIsDirect, allowed, suppressedLoopHeader);
			if (fallsThrough(trueRegion.completion) || fallsThrough(falseRegion.completion))
				fail("reducible branch `" + block.id + "` in `" + fn.id + "` has no verified continuation");
			return {
				node: CFNIf(block.id, conditionValueId, trueRegion, falseRegion, CBPClosed),
				continuationBlockId: null
			};
		}
		final trueRegion = trueTarget == join ? CBodyControlFlowRegion.empty() : buildSequence(trueTarget, join, loop, breakIsDirect, allowed,
			suppressedLoopHeader);
		final falseRegion = falseTarget == join ? CBodyControlFlowRegion.empty() : buildSequence(falseTarget, join, loop, breakIsDirect, allowed,
			suppressedLoopHeader);
		return {
			node: CFNIf(block.id, conditionValueId, trueRegion, falseRegion, CBPPostDominator(join)),
			continuationBlockId: join
		};
	}

	function buildNormalJoinArm(ownerBlockId:String, targetBlockId:String, joinBlockId:String, loop:Null<CBodyLoopContext>, breakIsDirect:Bool,
			allowed:Map<String, Bool>, suppressedLoopHeader:Null<String>):CBodyControlFlowRegion {
		if (targetBlockId == joinBlockId)
			return CBodyControlFlowRegion.empty();
		final completion = edgeCompletion(ownerBlockId, targetBlockId, loop, breakIsDirect);
		return completion == null ? buildSequence(targetBlockId, joinBlockId, loop, breakIsDirect, allowed,
			suppressedLoopHeader) : new CBodyControlFlowRegion([], completion);
	}

	function buildSwitch(block:HxcIRBlock, valueId:String, builders:Array<CBodySwitchArmBuilder>, tagged:Bool, stopBlockId:Null<String>,
			loop:Null<CBodyLoopContext>, allowed:Map<String, Bool>, suppressedLoopHeader:Null<String>):{
		final node:CBodyControlFlowNode;
		final continuationBlockId:Null<String>;
	} {
		// See the branch rule above: loop-local switch joins must not cross a
		// continue edge into a later iteration.
		var join = loop == null ? analysis.immediatePostDominator(block.id) : null;
		var proof:CBodySwitchProof = join == null ? CSPClosed : CSPPostDominator(join);
		if (join != null && (!allowed.exists(join) || join == loopBreakTarget(loop)))
			join = null;
		if (join == null) {
			join = findNormalJoin(builders.map(builder -> builder.targetBlockId), allowed, loop, stopBlockId, CJPSwitch);
			proof = join == null ? CSPClosed : CSPNormalJoin(join);
		}
		final arms:Array<CBodyControlFlowSwitchArm> = [];
		for (builder in builders) {
			final body = if (join != null && builder.targetBlockId == join) {
				CBodyControlFlowRegion.empty();
			} else {
				final completion = edgeCompletion(block.id, builder.targetBlockId, loop, false);
				completion == null ? buildSequence(builder.targetBlockId, join, loop, false, allowed,
					suppressedLoopHeader) : new CBodyControlFlowRegion([], completion);
			};
			arms.push(new CBodyControlFlowSwitchArm(builder.targetBlockId, builder.labels, body));
		}
		if (join == null) {
			for (arm in arms)
				if (fallsThrough(arm.body.completion))
					fail("switch `" + block.id + "` in `" + fn.id + "` has an arm without a verified completion");
		}
		return {
			node: tagged ? CFNTagSwitch(block.id, valueId, arms, proof) : CFNSwitch(block.id, valueId, arms, proof),
			continuationBlockId: join
		};
	}

	function findNormalJoin(starts:Array<String>, allowed:Map<String, Bool>, loop:Null<CBodyLoopContext>, preferredCandidate:Null<String>,
			preference:CBodyJoinPreference):Null<String> {
		final escapeTargets:Map<String, Bool> = [];
		final iterationBypassTargets:Map<String, Bool> = [];
		if (loop != null) {
			escapeTargets.set(loop.breakTargetBlockId, true);
			escapeTargets.set(loop.iterationBoundaryBlockId, true);
			// In a post-test loop, the trailing condition jumps back to the header.
			// A walk past the header would see this iteration's arms again as later
			// blocks and reject the trailing condition as their join.
			escapeTargets.set(loop.headerBlockId, true);
			iterationBypassTargets.set(loop.iterationBoundaryBlockId, true);
		}
		final endsPostTestBody = loop != null
			&& loop.iterationBoundaryBlockId != loop.headerBlockId
			&& preferredCandidate == loop.iterationBoundaryBlockId;
		return analysis.normalJoin(starts, allowed, escapeTargets, iterationBypassTargets, planned, preferredCandidate, preference, endsPostTestBody);
	}

	function buildLoop(loop:CBodyNaturalLoop, outerAllowed:Map<String, Bool>):{final node:CBodyControlFlowNode; final exitBlockId:String;} {
		final decision = loopDecision(loop);
		// Normal-join certificates hold `loop.nodes` by reference from here on.
		loop.nodesFrozen = true;
		final context:CBodyLoopContext = {
			headerBlockId: loop.headerBlockId,
			breakTargetBlockId: decision.exitBlockId,
			iterationBoundaryBlockId: decision.postTest ? decision.blockId : loop.headerBlockId,
			// A post-test source `continue` is structuralized as fallthrough to
			// the separately emitted trailing condition; see the context contract.
			continueTargetBlockId: decision.postTest ? null : loop.headerBlockId
		};
		if (decision.postTest) {
			final body = buildSequence(loop.headerBlockId, decision.blockId, context, true, loop.nodes, loop.headerBlockId);
			final condition = decisionRegion(decision);
			return {
				node: CFNDoWhile(loop.headerBlockId, decision.blockId, decision.conditionValueId, decision.continuesWhenTrue, body, condition,
					decision.exitBlockId),
				exitBlockId: decision.exitBlockId
			};
		}

		final conditionPrefix = loop.headerBlockId == decision.blockId ? CBodyControlFlowRegion.empty() : buildSequence(loop.headerBlockId, decision.blockId,
			null, true, loop.nodes, loop.headerBlockId);
		if (!fallsThrough(conditionPrefix.completion))
			fail("pre-test loop `" + loop.headerBlockId + "` in `" + fn.id + "` has a non-completing condition prefix");
		final conditionNodes = conditionPrefix.nodes.copy();
		claim(decision.blockId);
		conditionNodes.push(CFNBlock(decision.blockId));
		final condition = new CBodyControlFlowRegion(conditionNodes, CFCFallthrough);
		final body = buildSequence(decision.insideBlockId, loop.headerBlockId, context, true, loop.nodes, null);
		return {
			node: CFNWhile(loop.headerBlockId, decision.blockId, decision.conditionValueId, decision.continuesWhenTrue, condition, body, decision.exitBlockId),
			exitBlockId: decision.exitBlockId
		};
	}

	function decisionRegion(decision:CBodyLoopDecision):CBodyControlFlowRegion {
		claim(decision.blockId);
		return new CBodyControlFlowRegion([CFNBlock(decision.blockId)], CFCFallthrough);
	}

	function loopDecision(loop:CBodyNaturalLoop):CBodyLoopDecision {
		final post:Array<CBodyLoopDecision> = [];
		final pre:Array<CBodyLoopDecision> = [];
		for (blockId in analysis.orderedReachable) {
			if (!loop.nodes.exists(blockId))
				continue;
			final block = analysis.requireBlock(blockId);
			final terminator = requireTerminator(block);
			switch terminator.kind {
				case IRTBranch(conditionValueId, whenTrue, whenFalse):
					final trueInside = loop.nodes.exists(whenTrue.targetBlockId);
					final falseInside = loop.nodes.exists(whenFalse.targetBlockId);
					if (trueInside == falseInside)
						continue;
					final inside = trueInside ? whenTrue.targetBlockId : whenFalse.targetBlockId;
					final outside = trueInside ? whenFalse.targetBlockId : whenTrue.targetBlockId;
					final value:CBodyLoopDecision = {
						blockId: blockId,
						conditionValueId: conditionValueId,
						insideBlockId: inside,
						exitBlockId: outside,
						continuesWhenTrue: trueInside,
						postTest: inside == loop.headerBlockId
					};
					if (value.postTest) {
						post.push(value);
					} else if (dominatesBackedges(blockId, loop)) {
						pre.push(value);
					}
				case _:
			}
		}
		final candidates = if (post.length > 0) {
			post;
		} else {
			// A body-level `if (...) break` also dominates every surviving
			// backedge, so it satisfies the broad pre-test predicate. The loop
			// condition is the unique outermost candidate: it dominates each
			// nested exit decision. Keeping that proof explicit admits ordinary
			// early breaks without guessing from block names.
			pre.filter(candidate -> {
				var outermost = true;
				for (other in pre) {
					if (other.blockId != candidate.blockId && !analysis.dominates(candidate.blockId, other.blockId)) {
						outermost = false;
						break;
					}
				}
				outermost;
			});
		};
		if (candidates.length != 1)
			fail("natural loop `"
				+ loop.headerBlockId
				+ "` in `"
				+ fn.id
				+ "` has "
				+ candidates.length
				+ " structural decisions; expected one");
		final result = candidates[0];
		absorbEscapeRegions(loop, result.exitBlockId);
		final exits:Map<String, Bool> = [];
		for (blockId in loop.nodes.keys())
			for (target in analysis.successors(blockId))
				if (!loop.nodes.exists(target) && target != result.exitBlockId && !isAbruptTarget(target))
					exits.set(target, true);
		final exitIds = [for (id in exits.keys()) id];
		exitIds.sort(analysis.compareBlockIds);
		if (exitIds.length != 0) {
			final details = exitIds.map(id -> describeUnownedExit(loop, id));
			fail(("natural loop `"
				+ loop.headerBlockId
				+ "` in `"
				+ fn.id
				+ "` has unowned exits ["
				+ exitIds.join(", ")
				+ "], expected only ")
				+ ("`" + result.exitBlockId + "` or explicit abrupt tails; " + details.join("; ")));
		}
		return result;
	}

	/**
		Describe why one edge left a natural loop without guessing its meaning.

		A block name alone does not tell a contributor whether the edge represents
		a `break`, an early `return`, or an unrelated continuation. The diagnostic
		reports which loop blocks enter the target and the target's exact HxcIR
		terminator shape. This evidence guides a structural fix; it does not make
		the edge legal by itself.
	**/
	function describeUnownedExit(loop:CBodyNaturalLoop, targetBlockId:String):String {
		final owners = analysis.predecessorIds(targetBlockId).filter(id -> loop.nodes.exists(id));
		owners.sort(analysis.compareBlockIds);
		final terminator = requireTerminator(analysis.requireBlock(targetBlockId));
		final shape = switch terminator.kind {
			case IRTJump(edge):
				"jump->" + edge.targetBlockId;
			case IRTBranch(_, whenTrue, whenFalse):
				"branch->" + whenTrue.targetBlockId + "," + whenFalse.targetBlockId;
			case IRTSwitch(_, cases, defaultEdge):
				final targets = cases.map(item -> item.edge.targetBlockId);
				targets.push(defaultEdge.targetBlockId);
				("switch->[" + targets.join(",") + "]");
			case IRTTagSwitch(_, cases, defaultEdge):
				final targets = cases.map(item -> item.edge.targetBlockId);
				if (defaultEdge != null)
					targets.push(defaultEdge.targetBlockId);
				("tag-switch->[" + targets.join(",") + "]");
			case IRTReturn(_, _):
				"return";
			case IRTThrow(_, _):
				"throw";
			case IRTUnreachable:
				"unreachable";
		};
		return "" + targetBlockId + " from [" + owners.join(",") + "] is " + shape;
	}

	/**
		Natural-loop sets omit the blocks that lead only to a break or a return.

		Haxe may compute an early return value with branches before reaching its
		`return`, so requiring a straight-line chain rejects ordinary source code.
		Absorb a region only when the loop header dominates it and every path
		reaches the one proven loop exit or an explicit return/throw/unreachable
		terminator. The region can contain a complete inner loop, as in
		`if (found) { while (more()) step(); break; }`; any other cycle is
		rejected. The structural builder can then own the complete escape without
		treating an arbitrary second loop exit as legal.
	**/
	function absorbEscapeRegions(loop:CBodyNaturalLoop, exitBlockId:String):Void {
		if (loop.nodesFrozen)
			fail("natural loop `"
				+ loop.headerBlockId
				+ "` in `"
				+ fn.id
				+ "` was asked to absorb escape regions after its node set was frozen");
		final absorbed:Map<String, Bool> = [];
		var changed = true;
		while (changed) {
			changed = false;
			final sources = [for (id in loop.nodes.keys()) id];
			sources.sort(analysis.compareBlockIds);
			for (source in sources) {
				final targets = analysis.successors(source);
				targets.sort(analysis.compareBlockIds);
				for (target in targets) {
					if (target == exitBlockId || loop.nodes.exists(target))
						continue;
					final region = boundedEscapeRegion(target, exitBlockId, loop, absorbed);
					if (region == null)
						continue;
					for (blockId in region) {
						if (!loop.nodes.exists(blockId)) {
							loop.nodes.set(blockId, true);
							absorbed.set(blockId, true);
							changed = true;
						}
					}
				}
			}
		}
	}

	/**
		Return the complete bounded escape region rooted at `startBlockId`.

		`null` means at least one path re-enters the natural loop, escapes to
		another destination, is not owned by this loop header, or forms a cycle that
		is not a natural loop. A back edge to a natural-loop header that the walk is
		still visiting adds no new path: the result also requires that every other
		way out of that header is bounded. Already
		absorbed nodes are valid shared tails; they were proven by the same rule in
		an earlier deterministic iteration.
	**/
	function boundedEscapeRegion(startBlockId:String, exitBlockId:String, loop:CBodyNaturalLoop, absorbed:Map<String, Bool>):Null<Array<String>> {
		final result:Array<String> = [];
		final visiting:Map<String, Bool> = [];
		final complete:Map<String, Bool> = [];

		function visit(blockId:String, sourceBlockId:Null<String>):Bool {
			if (blockId == exitBlockId || absorbed.exists(blockId))
				return true;
			if (visiting.exists(blockId))
				return closesNaturalLoop(sourceBlockId, blockId);
			if (loop.nodes.exists(blockId) || !analysis.dominates(loop.headerBlockId, blockId))
				return false;
			if (complete.exists(blockId))
				return true;

			visiting.set(blockId, true);
			final block = analysis.requireBlock(blockId);
			final terminator = requireTerminator(block);
			final bounded = switch terminator.kind {
				case IRTReturn(_, _) | IRTThrow(_, _) | IRTUnreachable:
					true;
				case _:
					final targets = analysis.successors(blockId);
					if (targets.length == 0) {
						false;
					} else {
						var allBounded = true;
						for (target in targets)
							if (!visit(target, blockId)) {
								allBounded = false;
								break;
							}
						allBounded;
					}
			};
			visiting.remove(blockId);
			if (!bounded)
				return false;
			complete.set(blockId, true);
			result.push(blockId);
			return true;
		}

		return visit(startBlockId, null) ? result : null;
	}

	/** Whether this edge is the back edge of a natural loop, not an irreducible cycle. */
	function closesNaturalLoop(sourceBlockId:Null<String>, headerBlockId:String):Bool {
		final inner = analysis.loopsByHeader.get(headerBlockId);
		return sourceBlockId != null && inner != null && inner.backedgeSources.exists(sourceBlockId);
	}

	function dominatesBackedges(blockId:String, loop:CBodyNaturalLoop):Bool {
		for (source in loop.backedgeSources.keys())
			if (!analysis.dominates(blockId, source))
				return false;
		return true;
	}

	function buildEdgeRegion(targetBlockId:String, ownerBlockId:String, loop:Null<CBodyLoopContext>, breakIsDirect:Bool, allowed:Map<String, Bool>,
			suppressedLoopHeader:Null<String>):CBodyControlFlowRegion {
		final completion = edgeCompletion(ownerBlockId, targetBlockId, loop, breakIsDirect);
		return completion == null ? buildSequence(targetBlockId, null, loop, breakIsDirect, allowed,
			suppressedLoopHeader) : new CBodyControlFlowRegion([], completion);
	}

	function edgeCompletion(ownerBlockId:String, targetBlockId:String, loop:Null<CBodyLoopContext>, breakIsDirect:Bool):Null<CBodyControlFlowCompletion> {
		/*
			A loop exit can also be the function's shared return tail. In that case,
			the return is the more exact meaning of the edge. Repeating its validated
			cleanup and return inside a nested switch avoids a multi-level `goto` and
			preserves the source's immediate function exit.
		 */
		if (isAbruptTarget(targetBlockId)) {
			/*
				The loop owns its exit block after the loop. A nested return may
				still repeat that block inside an arm, but it must not claim the
				original block before the loop continuation emits it.
			 */
			final repeatsLoopExit = loop != null && targetBlockId == loop.breakTargetBlockId;
			if (!repeatsLoopExit && !planned.exists(targetBlockId))
				claim(targetBlockId);
			return CFCSharedAbrupt(ownerBlockId, targetBlockId);
		}
		if (loop != null) {
			if (targetBlockId == loop.breakTargetBlockId) {
				if (breakIsDirect)
					return CFCBreak(ownerBlockId, targetBlockId);
				deferredBreakTargets.set(targetBlockId, true);
				return CFCDeferredBreak(ownerBlockId, targetBlockId, CDBRLoopBreakThroughSwitch);
			}
			if (loop.continueTargetBlockId != null && targetBlockId == loop.continueTargetBlockId)
				return CFCContinue(ownerBlockId, targetBlockId);
		}
		return null;
	}

	function linearExit(startBlockId:String, forbiddenBlockId:String, stopBlockId:Null<String>, loop:Null<CBodyLoopContext>,
			allowed:Map<String, Bool>):Null<CBodyLinearExit> {
		if (loop != null) {
			if (startBlockId == loop.breakTargetBlockId)
				return CLEBreak;
			if (loop.continueTargetBlockId != null && startBlockId == loop.continueTargetBlockId)
				return CLEContinue;
		}
		var current = startBlockId;
		final seen:Map<String, Bool> = [];
		while (true) {
			/*
				A return, throw, or unreachable block is a valid branch escape
				even when it sits just outside the active natural-loop set. Test
				that semantic boundary before rejecting unrelated out-of-region
				blocks; otherwise a direct early return is mistaken for a normal
				continuation.
			 */
			if (isAbruptTarget(current))
				return CLETerminal;
			if (current == forbiddenBlockId || current == stopBlockId || seen.exists(current) || planned.exists(current) || !allowed.exists(current))
				return null;
			seen.set(current, true);
			final block = analysis.requireBlock(current);
			final terminator = requireTerminator(block);
			switch terminator.kind {
				case IRTJump(edge):
					if (loop != null && edge.targetBlockId == loop.breakTargetBlockId)
						return CLEBreak;
					if (loop != null && loop.continueTargetBlockId != null && edge.targetBlockId == loop.continueTargetBlockId)
						return CLEContinue;
					current = edge.targetBlockId;
				case IRTReturn(_, _) | IRTThrow(_, _) | IRTUnreachable:
					return CLETerminal;
				case _:
					return null;
			}
		}
	}

	function addSwitchLabel(arms:Array<CBodySwitchArmBuilder>, targetBlockId:String, label:CBodySwitchLabel):Void {
		for (arm in arms) {
			if (arm.targetBlockId == targetBlockId) {
				arm.labels.push(label);
				return;
			}
		}
		arms.push({targetBlockId: targetBlockId, labels: [label]});
	}

	function loopFits(loop:CBodyNaturalLoop, allowed:Map<String, Bool>):Bool {
		for (blockId in loop.nodes.keys())
			if (!allowed.exists(blockId))
				return false;
		return true;
	}

	function claim(blockId:String):Void {
		if (planned.exists(blockId))
			fail("structural plan for `" + fn.id + "` claimed block `" + blockId + "` twice");
		planned.set(blockId, true);
	}

	static function loopBreakTarget(loop:Null<CBodyLoopContext>):Null<String>
		return loop == null ? null : loop.breakTargetBlockId;

	static function loopIterationBoundaryTarget(loop:Null<CBodyLoopContext>):Null<String>
		return loop == null ? null : loop.iterationBoundaryBlockId;

	static function fallsThrough(completion:CBodyControlFlowCompletion):Bool
		return completion == CFCFallthrough;

	static function requireTerminator(block:HxcIRBlock):HxcIRTerminator {
		if (block.terminator == null)
			return fail("validated block `" + block.id + "` lost its terminator before control-flow planning");
		return block.terminator;
	}

	static function fail<T>(detail:String):T
		throw new CBodyEmissionError(detail);

	function isAbruptTarget(blockId:String):Bool
		return switch requireTerminator(analysis.requireBlock(blockId)).kind {
			case IRTReturn(_, _) | IRTThrow(_, _) | IRTUnreachable: true;
			case _: false;
		};
}

private class CBodyControlFlowPlanValidator {
	final fn:HxcIRFunction;
	final analysis:CBodyControlFlowAnalysis;
	final reuseBuilderProofs:Bool;
	final counts:Map<String, Int> = [];
	final deferredBreakTargets:Map<String, Bool> = [];
	final usedDeferredBreakTargets:Map<String, Bool> = [];
	final sharedAbruptTargets:Map<String, Bool> = [];

	public function new(fn:HxcIRFunction, analysis:CBodyControlFlowAnalysis, reuseBuilderProofs:Bool) {
		this.fn = fn;
		this.analysis = analysis;
		this.reuseBuilderProofs = reuseBuilderProofs;
	}

	public function requireValid(plan:CBodyControlFlowPlan):Void {
		switch plan {
			case CCFExceptionContinuations(targets):
				final expected = analysis.exceptionContinuationTargets();
				if (expected.length == 0)
					fail("exception control-flow fallback for `" + fn.id + "` has no exception continuation");
				if (targets.length != expected.length)
					fail("exception control-flow fallback for `" + fn.id + "` has an incomplete target proof");
				for (index in 0...targets.length)
					if (targets[index] != expected[index])
						fail("exception control-flow fallback for `" + fn.id + "` has invalid target `" + targets[index] + "`");
			case CCFLegacyIrreducible(entries):
				if (analysis.irreducibleEntries.length == 0)
					fail("legacy control-flow fallback for reducible function `" + fn.id + "` is not admitted");
				if (entries.length != analysis.irreducibleEntries.length)
					fail("legacy control-flow fallback for `" + fn.id + "` has an incomplete irreducible entry proof");
				for (index in 0...entries.length)
					if (entries[index] != analysis.irreducibleEntries[index])
						fail("legacy control-flow fallback for `" + fn.id + "` has invalid irreducible entry `" + entries[index] + "`");
			case CCFStructured(root, plannedDeferredBreakTargets):
				if (analysis.irreducibleEntries.length > 0)
					fail("structured plan for irreducible function `" + fn.id + "` is not admitted");
				final orderedTargets = plannedDeferredBreakTargets.copy();
				orderedTargets.sort(analysis.compareBlockIds);
				for (target in orderedTargets) {
					if (deferredBreakTargets.exists(target) || !analysis.reachable.exists(target))
						fail("structured plan for `" + fn.id + "` has an invalid deferred-break target `" + target + "`");
					deferredBreakTargets.set(target, true);
				}
				validateRegion(root, null, true);
				requireRegionEntry(root, fn.entryBlockId, fn.entryBlockId, null);
				if (fallsThrough(root.completion))
					fail("structured root for `" + fn.id + "` has no explicit completion");
				for (blockId in analysis.orderedReachable) {
					final count = counts.get(blockId);
					if (count == null || count != 1)
						fail("structured plan for `" + fn.id + "` covers block `" + blockId + "` " + (count == null ? 0 : count) + " times");
				}
				for (target in orderedTargets)
					if (!usedDeferredBreakTargets.exists(target))
						fail("structured plan for `" + fn.id + "` declares unused deferred-break target `" + target + "`");
		}
	}

	function validateRegion(region:CBodyControlFlowRegion, loop:Null<CBodyLoopContext>, breakIsDirect:Bool):Void {
		for (node in region.nodes)
			validateNode(node, loop, breakIsDirect);
		validateCompletion(region.completion, loop, breakIsDirect);
		validateRegionSequence(region);
	}

	function validateNode(node:CBodyControlFlowNode, loop:Null<CBodyLoopContext>, breakIsDirect:Bool):Void {
		switch node {
			case CFNBlock(blockId):
				count(blockId);
			case CFNIf(blockId, conditionValueId, whenTrue, whenFalse, proof):
				count(blockId);
				final block = analysis.requireBlock(blockId);
				final targets = switch requireTerminator(block).kind {
					case IRTBranch(actual, whenTrueEdge, whenFalseEdge) if (actual == conditionValueId):
						{whenTrue: whenTrueEdge.targetBlockId, whenFalse: whenFalseEdge.targetBlockId};
					case _: fail("if region `" + blockId + "` in `" + fn.id + "` no longer matches its HxcIR branch");
				};
				analysis.requireValueAtTerminator(block, conditionValueId);
				validateRegion(whenTrue, loop, breakIsDirect);
				validateRegion(whenFalse, loop, breakIsDirect);
				switch proof {
					case CBPPostDominator(joinBlockId):
						if (analysis.immediatePostDominator(blockId) != joinBlockId)
							fail("if region `" + blockId + "` in `" + fn.id + "` lost post-dominator `" + joinBlockId + "`");
						requireRegionEntry(whenTrue, targets.whenTrue, blockId, joinBlockId);
						requireRegionEntry(whenFalse, targets.whenFalse, blockId, joinBlockId);
						requireRegionFallthrough(whenTrue, joinBlockId, blockId);
						requireRegionFallthrough(whenFalse, joinBlockId, blockId);
					case CBPNormalJoin(joinBlockId):
						if (!isNormalOrBoundaryJoin(joinBlockId, [targets.whenTrue, targets.whenFalse], loop))
							fail("if region `" + blockId + "` in `" + fn.id + "` lost normal join `" + joinBlockId + "`");
						requireRegionEntry(whenTrue, targets.whenTrue, blockId, joinBlockId);
						requireRegionEntry(whenFalse, targets.whenFalse, blockId, joinBlockId);
						requireRegionFallthrough(whenTrue, joinBlockId, blockId);
						requireRegionFallthrough(whenFalse, joinBlockId, blockId);
					case CBPTrueEscape(continuationBlockId):
						if (continuationBlockId != targets.whenFalse)
							fail("if region `" + blockId + "` in `" + fn.id + "` has a false continuation that is not its HxcIR edge");
						if (fallsThrough(whenTrue.completion))
							fail("if region `" + blockId + "` in `" + fn.id + "` claims a falling-through true escape");
						requireRegionEntry(whenTrue, targets.whenTrue, blockId, continuationBlockId);
						requireRegionEntry(whenFalse, targets.whenFalse, blockId, continuationBlockId);
						requireRegionFallthrough(whenFalse, continuationBlockId, blockId);
					case CBPFalseEscape(continuationBlockId):
						if (continuationBlockId != targets.whenTrue)
							fail("if region `" + blockId + "` in `" + fn.id + "` has a true continuation that is not its HxcIR edge");
						if (fallsThrough(whenFalse.completion))
							fail("if region `" + blockId + "` in `" + fn.id + "` claims a falling-through false escape");
						requireRegionEntry(whenTrue, targets.whenTrue, blockId, continuationBlockId);
						requireRegionEntry(whenFalse, targets.whenFalse, blockId, continuationBlockId);
						requireRegionFallthrough(whenTrue, continuationBlockId, blockId);
					case CBPClosed:
						if (fallsThrough(whenTrue.completion) || fallsThrough(whenFalse.completion))
							fail("closed if region `" + blockId + "` in `" + fn.id + "` has a falling-through arm");
						requireRegionEntry(whenTrue, targets.whenTrue, blockId, null);
						requireRegionEntry(whenFalse, targets.whenFalse, blockId, null);
				}
			case CFNWhile(headerBlockId, decisionBlockId, conditionValueId, continuesWhenTrue, condition, body, exitBlockId):
				validateLoop(headerBlockId, decisionBlockId, conditionValueId, continuesWhenTrue, condition, body, exitBlockId, false);
			case CFNDoWhile(headerBlockId, decisionBlockId, conditionValueId, continuesWhenTrue, body, condition, exitBlockId):
				validateLoop(headerBlockId, decisionBlockId, conditionValueId, continuesWhenTrue, condition, body, exitBlockId, true);
			case CFNSwitch(blockId, valueId, arms, proof):
				validateSwitch(blockId, valueId, arms, proof, false, loop);
			case CFNTagSwitch(blockId, valueId, arms, proof):
				validateSwitch(blockId, valueId, arms, proof, true, loop);
		}
	}

	function validateLoop(headerBlockId:String, decisionBlockId:String, conditionValueId:String, continuesWhenTrue:Bool, condition:CBodyControlFlowRegion,
			body:CBodyControlFlowRegion, exitBlockId:String, postTest:Bool):Void {
		final optionalLoop = analysis.loopsByHeader.get(headerBlockId);
		if (optionalLoop == null)
			return fail("loop region `" + headerBlockId + "` in `" + fn.id + "` lost its natural-loop proof");
		final naturalLoop:CBodyNaturalLoop = optionalLoop;
		if (!naturalLoop.nodes.exists(decisionBlockId))
			fail("loop region `" + headerBlockId + "` in `" + fn.id + "` lost decision `" + decisionBlockId + "`");
		final decision = analysis.requireBlock(decisionBlockId);
		final insideBlockId = switch requireTerminator(decision).kind {
			case IRTBranch(actual, whenTrue, whenFalse)
				if (actual == conditionValueId && (continuesWhenTrue ? whenFalse.targetBlockId : whenTrue.targetBlockId) == exitBlockId):
				continuesWhenTrue ? whenTrue.targetBlockId : whenFalse.targetBlockId;
			case _: fail("loop decision `" + decisionBlockId + "` in `" + fn.id + "` no longer owns exit `" + exitBlockId + "`");
		};
		if (!naturalLoop.nodes.exists(insideBlockId) || (postTest && insideBlockId != headerBlockId))
			fail("loop decision `" + decisionBlockId + "` in `" + fn.id + "` no longer enters its natural loop");
		analysis.requireValueAtTerminator(decision, conditionValueId);
		final context:CBodyLoopContext = {
			headerBlockId: headerBlockId,
			breakTargetBlockId: exitBlockId,
			iterationBoundaryBlockId: postTest ? decisionBlockId : headerBlockId,
			continueTargetBlockId: postTest ? null : headerBlockId
		};
		validateRegion(condition, context, true);
		validateRegion(body, context, true);
		if (!fallsThrough(condition.completion))
			fail("loop condition `" + decisionBlockId + "` in `" + fn.id + "` does not reach its owned decision");
		requireRegionEntry(condition, postTest ? decisionBlockId : headerBlockId, decisionBlockId, null);
		requireRegionEntry(body, postTest ? headerBlockId : insideBlockId, decisionBlockId, postTest ? decisionBlockId : headerBlockId);
		if (fallsThrough(body.completion))
			requireRegionFallthrough(body, postTest ? decisionBlockId : headerBlockId, decisionBlockId);
	}

	function validateSwitch(blockId:String, valueId:String, arms:Array<CBodyControlFlowSwitchArm>, proof:CBodySwitchProof, tagged:Bool,
			loop:Null<CBodyLoopContext>):Void {
		count(blockId);
		final block = analysis.requireBlock(blockId);
		final expected:Array<CBodySwitchArmBuilder> = [];
		final matches = switch requireTerminator(block).kind {
			case IRTSwitch(actual, cases, defaultEdge) if (!tagged && actual == valueId):
				for (item in cases)
					addExpectedSwitchLabel(expected, item.edge.targetBlockId, CSLValue(item.value));
				addExpectedSwitchLabel(expected, defaultEdge.targetBlockId, CSLDefault);
				true;
			case IRTTagSwitch(actual, cases, defaultEdge) if (tagged && actual == valueId):
				for (item in cases)
					addExpectedSwitchLabel(expected, item.edge.targetBlockId, CSLTag(item.tagName));
				if (defaultEdge != null)
					addExpectedSwitchLabel(expected, defaultEdge.targetBlockId, CSLDefault);
				true;
			case _: false;
		};
		if (!matches)
			fail("switch region `" + blockId + "` in `" + fn.id + "` no longer matches its HxcIR terminator");
		analysis.requireValueAtTerminator(block, valueId);
		if (arms.length != expected.length)
			fail("switch region `" + blockId + "` in `" + fn.id + "` has " + arms.length + " arms, expected " + expected.length);
		for (index in 0...arms.length) {
			final arm = arms[index];
			final expectedArm = expected[index];
			if (arm.targetBlockId != expectedArm.targetBlockId || arm.labels.length != expectedArm.labels.length)
				fail("switch region `" + blockId + "` in `" + fn.id + "` has a target/label shape that differs from HxcIR");
			for (labelIndex in 0...arm.labels.length)
				if (!sameSwitchLabel(arm.labels[labelIndex], expectedArm.labels[labelIndex]))
					fail("switch region `" + blockId + "` in `" + fn.id + "` has a label that differs from HxcIR");
			validateRegion(arm.body, loop, false);
		}
		var join:Null<String> = null;
		switch proof {
			case CSPPostDominator(joinBlockId):
				if (analysis.immediatePostDominator(blockId) != joinBlockId)
					fail("switch region `" + blockId + "` in `" + fn.id + "` lost post-dominator `" + joinBlockId + "`");
				join = joinBlockId;
			case CSPNormalJoin(joinBlockId):
				if (!isNormalOrBoundaryJoin(joinBlockId, arms.map(arm -> arm.targetBlockId), loop))
					fail("switch region `" + blockId + "` in `" + fn.id + "` lost normal join `" + joinBlockId + "`");
				join = joinBlockId;
			case CSPClosed:
				for (arm in arms)
					if (fallsThrough(arm.body.completion))
						fail("closed switch region `" + blockId + "` in `" + fn.id + "` has a falling-through arm");
		}
		for (arm in arms)
			requireRegionEntry(arm.body, arm.targetBlockId, blockId, join);
		if (join != null)
			for (arm in arms)
				requireRegionFallthrough(arm.body, join, blockId);
	}

	function validateCompletion(completion:CBodyControlFlowCompletion, loop:Null<CBodyLoopContext>, breakIsDirect:Bool):Void {
		switch completion {
			case CFCFallthrough | CFCClosed:
			case CFCReturn(ownerBlockId):
				requireCompletion(ownerBlockId, completion, kind -> switch kind {
					case IRTReturn(_, _): true;
					case _: false;
				});
			case CFCThrow(ownerBlockId):
				requireCompletion(ownerBlockId, completion, kind -> switch kind {
					case IRTThrow(_, _): true;
					case _: false;
				});
			case CFCUnreachable(ownerBlockId):
				requireCompletion(ownerBlockId, completion, kind -> kind == IRTUnreachable);
			case CFCBreak(ownerBlockId, targetBlockId):
				if (loop == null || !breakIsDirect || loop.breakTargetBlockId != targetBlockId)
					fail("structured break `" + ownerBlockId + "` -> `" + targetBlockId + "` in `" + fn.id + "` is outside its proven loop");
				requireEdgeCompletion(ownerBlockId, targetBlockId);
			case CFCContinue(ownerBlockId, targetBlockId):
				if (loop == null || loop.continueTargetBlockId == null || loop.continueTargetBlockId != targetBlockId)
					fail("structured continue `" + ownerBlockId + "` -> `" + targetBlockId + "` in `" + fn.id + "` is outside its proven loop");
				requireEdgeCompletion(ownerBlockId, targetBlockId);
			case CFCSharedAbrupt(ownerBlockId, targetBlockId):
				requireEdgeCompletion(ownerBlockId, targetBlockId);
				switch requireTerminator(analysis.requireBlock(targetBlockId)).kind {
					case IRTReturn(_, _) | IRTThrow(_, _) | IRTUnreachable:
					case _:
						fail("shared abrupt completion `" + ownerBlockId + "` -> `" + targetBlockId + "` in `" + fn.id
							+ "` reaches a normally continuing target");
				}
				// Several mutually exclusive completions may render the same
				// abrupt tail, but it remains one HxcIR block with one semantic
				// owner for coverage and diagnostics.
				final repeatsLoopExit = loop != null && targetBlockId == loop.breakTargetBlockId;
				if (!repeatsLoopExit && !sharedAbruptTargets.exists(targetBlockId)) {
					sharedAbruptTargets.set(targetBlockId, true);
					count(targetBlockId);
				}
			case CFCDeferredBreak(ownerBlockId, targetBlockId, reason):
				if (reason != CDBRLoopBreakThroughSwitch
					|| loop == null
					|| breakIsDirect
					|| loop.breakTargetBlockId != targetBlockId
					|| !deferredBreakTargets.exists(targetBlockId))
					fail("deferred break `" + ownerBlockId + "` -> `" + targetBlockId + "` in `" + fn.id + "` has no admitted loop owner");
				usedDeferredBreakTargets.set(targetBlockId, true);
				requireEdgeCompletion(ownerBlockId, targetBlockId);
		}
	}

	static function escapeTargets(loop:Null<CBodyLoopContext>):Map<String, Bool> {
		final result:Map<String, Bool> = [];
		if (loop != null) {
			result.set(loop.breakTargetBlockId, true);
			result.set(loop.iterationBoundaryBlockId, true);
		}
		return result;
	}

	/** Name the one escape that skips work by starting the next iteration. */
	static function iterationBypassTargets(loop:Null<CBodyLoopContext>):Map<String, Bool> {
		final result:Map<String, Bool> = [];
		if (loop != null)
			result.set(loop.iterationBoundaryBlockId, true);
		return result;
	}

	/** Recheck the exact ordinary-join or enclosing-iteration-boundary proof. */
	function isNormalOrBoundaryJoin(candidate:String, starts:Array<String>, loop:Null<CBodyLoopContext>):Bool {
		final escapes = escapeTargets(loop);
		if (loop != null)
			escapes.set(loop.headerBlockId, true);
		// The planner's analysis has already absorbed each proven loop
		// escape into this exact loop set. Reusing that set lets its validator find
		// the construction certificate. A public verifier starts from an external
		// plan and a fresh analysis, so it deliberately retains the broader proof.
		final allowed = if (!reuseBuilderProofs || loop == null) {
			analysis.reachable;
		} else {
			final naturalLoop = analysis.loopsByHeader.get(loop.headerBlockId);
			if (naturalLoop == null)
				return fail("normal-join validation in `" + fn.id + "` lost loop `" + loop.headerBlockId + "`");
			naturalLoop.nodes;
		};
		return loop != null
			&& candidate == loop.iterationBoundaryBlockId ? analysis.isBoundaryJoin(candidate, starts, allowed,
				escapes) : analysis.isNormalJoin(candidate, starts, allowed, escapes, iterationBypassTargets(loop));
	}

	function requireRegionEntry(region:CBodyControlFlowRegion, expectedBlockId:String, ownerBlockId:String, fallthroughTarget:Null<String>):Void {
		if (region.nodes.length > 0) {
			if (nodeEntryBlockId(region.nodes[0]) != expectedBlockId)
				fail("region owned by `" + ownerBlockId + "` in `" + fn.id + "` does not begin at HxcIR edge `" + expectedBlockId + "`");
			return;
		}
		final matches = switch region.completion {
			case CFCFallthrough: fallthroughTarget != null && expectedBlockId == fallthroughTarget;
			case CFCBreak(owner, target) | CFCContinue(owner, target) | CFCSharedAbrupt(owner, target) | CFCDeferredBreak(owner, target, _):
				owner == ownerBlockId && target == expectedBlockId;
			case _: false;
		};
		if (!matches)
			fail("empty region owned by `"
				+ ownerBlockId
				+ "` in `"
				+ fn.id
				+ "` does not represent HxcIR edge `"
				+ expectedBlockId
				+ "`");
	}

	function validateRegionSequence(region:CBodyControlFlowRegion):Void {
		if (region.nodes.length > 1)
			for (index in 0...(region.nodes.length - 1))
				requireNodeContinuation(region.nodes[index], nodeEntryBlockId(region.nodes[index + 1]));
		if (region.nodes.length == 0) {
			if (region.completion == CFCClosed)
				fail("structured region in `" + fn.id + "` is empty but claims closed completion");
			return;
		}
		final last = region.nodes[region.nodes.length - 1];
		switch region.completion {
			case CFCFallthrough:
			case CFCClosed:
				if (nodeContinuation(last) != null)
					fail("closed structured region in `" + fn.id + "` retains a normal continuation");
			case CFCReturn(ownerBlockId) | CFCThrow(ownerBlockId) | CFCUnreachable(ownerBlockId):
				requireLastBlockOwner(last, ownerBlockId);
			case CFCBreak(ownerBlockId, targetBlockId) | CFCContinue(ownerBlockId, targetBlockId) | CFCSharedAbrupt(ownerBlockId, targetBlockId) |
				CFCDeferredBreak(ownerBlockId, targetBlockId, _):
				requireLastBlockOwner(last, ownerBlockId);
				requireNodeContinuation(last, targetBlockId);
		}
	}

	function requireRegionFallthrough(region:CBodyControlFlowRegion, targetBlockId:String, ownerBlockId:String):Void {
		if (!fallsThrough(region.completion))
			return;
		if (region.nodes.length > 0) {
			requireNodeContinuation(region.nodes[region.nodes.length - 1], targetBlockId);
		} else if (targetBlockId == ownerBlockId) {
			fail("empty region in `" + fn.id + "` cannot fall through to its own owner `" + ownerBlockId + "`");
		}
	}

	function requireNodeContinuation(node:CBodyControlFlowNode, expectedBlockId:String):Void {
		final actual = nodeContinuation(node);
		final actualLabel = actual == null ? "none" : actual;
		if (actual != expectedBlockId)
			fail("structured node `"
				+ nodeEntryBlockId(node)
				+ "` in `"
				+ fn.id
				+ "` continues to `"
				+ actualLabel
				+ "`, expected `"
				+ expectedBlockId
				+ "`");
	}

	function nodeContinuation(node:CBodyControlFlowNode):Null<String>
		return switch node {
			case CFNBlock(blockId):
				switch requireTerminator(analysis.requireBlock(blockId)).kind {
					case IRTJump(edge): edge.targetBlockId;
					case _: null;
				}
			case CFNIf(_, _, _, _, CBPPostDominator(joinBlockId)) | CFNIf(_, _, _, _, CBPNormalJoin(joinBlockId)) |
				CFNIf(_, _, _, _, CBPTrueEscape(joinBlockId)) | CFNIf(_, _, _, _, CBPFalseEscape(joinBlockId)):
				joinBlockId;
			case CFNIf(_, _, _, _, CBPClosed): null;
			case CFNWhile(_, _, _, _, _, _, exitBlockId) | CFNDoWhile(_, _, _, _, _, _, exitBlockId): exitBlockId;
			case CFNSwitch(_, _, _, CSPPostDominator(joinBlockId)) | CFNTagSwitch(_, _, _, CSPPostDominator(joinBlockId)) |
				CFNSwitch(_, _, _, CSPNormalJoin(joinBlockId)) | CFNTagSwitch(_, _, _, CSPNormalJoin(joinBlockId)):
				joinBlockId;
			case CFNSwitch(_, _, _, CSPClosed) | CFNTagSwitch(_, _, _, CSPClosed): null;
		};

	function requireLastBlockOwner(node:CBodyControlFlowNode, ownerBlockId:String):Void {
		switch node {
			case CFNBlock(blockId) if (blockId == ownerBlockId):
			case _:
				fail("structured completion owner `" + ownerBlockId + "` in `" + fn.id + "` is not the region final HxcIR block");
		}
	}

	static function nodeEntryBlockId(node:CBodyControlFlowNode):String
		return switch node {
			case CFNBlock(blockId) | CFNIf(blockId, _, _, _, _) | CFNSwitch(blockId, _, _, _) | CFNTagSwitch(blockId, _, _, _): blockId;
			case CFNWhile(headerBlockId, _, _, _, _, _, _) | CFNDoWhile(headerBlockId, _, _, _, _, _, _): headerBlockId;
		};

	static function addExpectedSwitchLabel(arms:Array<CBodySwitchArmBuilder>, targetBlockId:String, label:CBodySwitchLabel):Void {
		for (arm in arms) {
			if (arm.targetBlockId == targetBlockId) {
				arm.labels.push(label);
				return;
			}
		}
		arms.push({targetBlockId: targetBlockId, labels: [label]});
	}

	static function sameSwitchLabel(left:CBodySwitchLabel, right:CBodySwitchLabel):Bool
		return switch [left, right] {
			case [CSLValue(leftValue), CSLValue(rightValue)]: sameConstant(leftValue, rightValue);
			case [CSLTag(leftName), CSLTag(rightName)]: leftName == rightName;
			case [CSLDefault, CSLDefault]: true;
			case _: false;
		};

	static function sameConstant(left:HxcIRConstant, right:HxcIRConstant):Bool
		return switch [left, right] {
			case [IRCInt(leftValue), IRCInt(rightValue)] | [IRCFloat(leftValue), IRCFloat(rightValue)]: leftValue == rightValue;
			case [IRCBool(leftValue), IRCBool(rightValue)]: leftValue == rightValue;
			case [IRCString(leftValue, leftLength), IRCString(rightValue, rightLength)] | [
				IRCCStringLiteral(leftValue, leftLength),
				IRCCStringLiteral(rightValue, rightLength)
			]: leftValue == rightValue && leftLength == rightLength;
			case [IRCNativeConstant(leftId), IRCNativeConstant(rightId)]: leftId == rightId;
			case [IRCNull, IRCNull]: true;
			case _: false;
		};

	function requireCompletion(ownerBlockId:String, completion:CBodyControlFlowCompletion, accepts:HxcIRTerminatorKind->Bool):Void {
		final block = analysis.requireBlock(ownerBlockId);
		if (!accepts(requireTerminator(block).kind))
			fail("completion `" + completion + "` in `" + fn.id + "` does not match owner block `" + ownerBlockId + "`");
	}

	function requireEdgeCompletion(ownerBlockId:String, targetBlockId:String):Void {
		if (analysis.successors(ownerBlockId).indexOf(targetBlockId) == -1)
			fail("structured escape `" + ownerBlockId + "` -> `" + targetBlockId + "` in `" + fn.id + "` is not an HxcIR edge");
	}

	function count(blockId:String):Void {
		analysis.requireBlock(blockId);
		final prior = counts.get(blockId);
		counts.set(blockId, prior == null ? 1 : prior + 1);
	}

	static function fallsThrough(completion:CBodyControlFlowCompletion):Bool
		return completion == CFCFallthrough;

	static function requireTerminator(block:HxcIRBlock):HxcIRTerminator {
		if (block.terminator == null)
			return fail("validated block `" + block.id + "` lost its terminator before plan validation");
		return block.terminator;
	}

	static function fail<T>(detail:String):T
		throw new CBodyEmissionError(detail);
}

private class CBodyControlFlowAnalysis {
	public final fn:HxcIRFunction;
	public final blocks:Map<String, HxcIRBlock> = [];
	public final blockOrder:Map<String, Int> = [];

	final successorsByBlock:Map<String, Array<String>> = [];
	final successorIndicesByBlock:Array<Array<Int>> = [];
	final predecessorIndicesByBlock:Array<Array<Int>> = [];
	final completionLoopTemplates:Array<CBodyCompletionLoopTemplate> = [];
	// Plan construction and its structural validator share this immutable
	// analysis. A successful proof remains valid when validation removes the
	// builder's already-planned exclusions. The public verifier creates a fresh
	// analysis, so it still proves an externally supplied plan independently.
	// Certificates are grouped by candidate, so a lookup reads only the proofs
	// for that one block instead of every proof made so far.
	final normalJoinCertificates:Map<String, Array<CBodyNormalJoinCertificate>> = [];
	// Normal-join candidates are checked one at a time. Generation stamps reuse
	// dense block-indexed scratch storage without clearing the whole function for
	// every candidate. `completionRemainingByIndex` is written for every block of
	// a search's region before it is read, so it needs no stamp.
	final completionResultGenerationByIndex:Array<Int> = [];
	final completionStartGenerationByIndex:Array<Int> = [];
	final completionRemainingByIndex:Array<Int> = [];
	final completionReady:Array<Int> = [];
	var completionSearchGeneration:Int = 0;
	// A completion search works only on its local region: the blocks its
	// starts reach before the candidate. These stamps mark region members and
	// the loop templates the region touches, again without whole-function
	// clearing. `completionTemplateRemaining` is -1 for a template that is not
	// admitted in the current region or has already resolved.
	final completionRegion:Array<Int> = [];
	final completionRegionGenerationByIndex:Array<Int> = [];
	final completionRegionTemplates:Array<Int> = [];
	final completionTemplateGenerationByIndex:Array<Int> = [];
	final completionTemplateRemainingByIndex:Array<Int> = [];

	/** For each block index, the completion templates whose loop contains it. */
	final templatesByNodeIndex:Array<Array<Int>> = [];

	/** For each block index, the completion templates that it leaves the loop to. */
	final templatesByExitIndex:Array<Array<Int>> = [];

	/** Every natural loop, in header block order; `regionFacts` scans it on a lookup miss. */
	final naturalLoops:Array<CBodyNaturalLoop> = [];

	/** Facts for the whole-function region `reachable`, built on first use. */
	var wholeFunctionFacts:Null<CBodyRegionFacts> = null;

	/** Which blocks share a local, built when the first join proof has code inside an arm. */
	var localScopes:Null<CBodyLocalScopes> = null;

	/** The region facts that the last proof used; consecutive proofs usually share one region. */
	var lastRegionFacts:Null<CBodyRegionFacts> = null;

	public final orderedReachable:Array<String> = [];
	public final reachable:Map<String, Bool> = [];
	public final predecessors:Map<String, Array<String>> = [];

	/**
		The shared block graph that answers dominance questions.

		Its slots equal this class's `blockOrder` numbers, because the constructor
		rejects duplicate block IDs. Its edges are the ones `successors` returns
		plus jumps taken when an instruction fails. `requireAdmittedGraph`
		rejects a function with such a jump, so for every function that gets a
		plan the two graphs are the same.
	**/
	final graph:HxcIRBlockGraph;

	/** The nearest post-dominator of each block by `blockOrder` number, or `-1`. */
	final postDominators:Array<Int>;

	public final loopsByHeader:Map<String, CBodyNaturalLoop> = [];
	public final irreducibleEntries:Array<String> = [];

	var normalJoinSearches:Int = 0;
	var normalJoinCandidateProofs:Int = 0;
	var normalJoinDistanceSearches:Int = 0;
	var normalJoinDistanceBlockVisits:Int = 0;
	var completionSetSearches:Int = 0;
	var completionSetInitialBlockScans:Int = 0;
	var completionSetWorklistDequeues:Int = 0;
	var abruptCompletionSetSearches:Int = 0;
	var abruptCompletionSetInitialBlockScans:Int = 0;
	var abruptCompletionSetWorklistDequeues:Int = 0;
	var forwardReachabilitySearches:Int = 0;
	var forwardReachabilityBlockVisits:Int = 0;
	var prefixDisjointSearches:Int = 0;
	var prefixDisjointBlockVisits:Int = 0;
	var immediatePostDominatorQueries:Int = 0;
	var continuationQueries:Int = 0;
	var continuationSearchBlockVisits:Int = 0;
	var completionRegionBlockVisits:Int = 0;
	var abruptCompletionSetReuses:Int = 0;

	public function new(fn:HxcIRFunction) {
		this.fn = fn;
		// Built first, because null safety requires every field before a method
		// call. A malformed function still gets a graph; the checks below reject it.
		#if (macro || reflaxe_runtime)
		final dominatorTimer = CPhaseTiming.startDetail(CDTBodyControlFlowDominators, fn.id);
		#end
		graph = HxcIRBlockGraph.of(fn);
		#if (macro || reflaxe_runtime)
		CPhaseTiming.stopDetail(dominatorTimer);
		final postDominatorTimer = CPhaseTiming.startDetail(CDTBodyControlFlowPostDominators, fn.id);
		#end
		postDominators = graph.immediatePostDominators();
		#if (macro || reflaxe_runtime)
		CPhaseTiming.stopDetail(postDominatorTimer);
		final indexingTimer = CPhaseTiming.startDetail(CDTBodyControlFlowIndexing, fn.id);
		#end
		for (index => block in fn.blocks) {
			if (blocks.exists(block.id))
				fail("control-flow analysis for `" + fn.id + "` received duplicate block `" + block.id + "`");
			blocks.set(block.id, block);
			blockOrder.set(block.id, index);
			predecessors.set(block.id, []);
			completionResultGenerationByIndex.push(0);
			completionStartGenerationByIndex.push(0);
			completionRemainingByIndex.push(-1);
			completionRegionGenerationByIndex.push(0);
			templatesByNodeIndex.push([]);
			templatesByExitIndex.push([]);
		}
		for (block in fn.blocks)
			successorsByBlock.set(block.id, collectSuccessors(block));
		computeReachability();
		computePredecessors();
		computeIndexedEdges();
		#if (macro || reflaxe_runtime)
		CPhaseTiming.stopDetail(indexingTimer);
		final loopAnalysisTimer = CPhaseTiming.startDetail(CDTBodyControlFlowLoopAnalysis, fn.id);
		#end
		computeNaturalLoops();
		computeCompletionLoopTemplates();
		computeIrreducibleEntries();
		#if (macro || reflaxe_runtime)
		CPhaseTiming.stopDetail(loopAnalysisTimer);
		#end
	}

	public function requireAdmittedGraph():Void {
		if (fn.blocks.length == 0 || fn.blocks[0].id != fn.entryBlockId)
			fail("control-flow planning requires entry-first blocks in `" + fn.id + "`");
		if (orderedReachable.length != fn.blocks.length)
			fail("control-flow planning for `" + fn.id + "` rejects unreachable HxcIR blocks");
		for (blockId in orderedReachable) {
			final block = requireBlock(blockId);
			if (block.parameters.length != 0)
				fail("control-flow planning for `" + fn.id + "` does not admit block parameters at `" + blockId + "`");
			for (instruction in block.instructions)
				requireAdmittedInstructionFailure(block, instruction);
			final terminator = requireBlockTerminator(block);
			switch terminator.kind {
				case IRTJump(edge):
					requirePlainEdge(edge, blockId);
				case IRTBranch(_, whenTrue, whenFalse):
					requirePlainEdge(whenTrue, blockId);
					requirePlainEdge(whenFalse, blockId);
				case IRTSwitch(_, cases, defaultEdge):
					for (item in cases)
						requirePlainEdge(item.edge, blockId);
					requirePlainEdge(defaultEdge, blockId);
				case IRTTagSwitch(_, cases, defaultEdge):
					for (item in cases)
						requirePlainEdge(item.edge, blockId);
					if (defaultEdge != null)
						requirePlainEdge(defaultEdge, blockId);
				case IRTThrow(_, failure):
					switch failure.target {
						case IRFTBlock(_):
						case IRFTPropagate | IRFTUnwind | IRFTAbort:
					}
				case IRTReturn(_, _) | IRTUnreachable:
			}
		}
	}

	/** Return every validated exception continuation in stable block order. */
	public function exceptionContinuationTargets():Array<String> {
		final found:Map<String, Bool> = [];
		for (block in fn.blocks) {
			if (block.terminator != null)
				switch block.terminator.kind {
					case IRTThrow(_, {target: IRFTBlock(target)}):
						found.set(target, true);
					case _:
				}
		}
		return [for (block in orderedReachable) if (found.exists(block)) block];
	}

	function requireAdmittedInstructionFailure(block:HxcIRBlock, instruction:HxcIRInstruction):Void {
		final failure = instructionFailureEdge(instruction.kind);
		if (failure == null)
			return;
		switch failure.target {
			case IRFTBlock(targetBlockId):
				fail("control-flow planning for `" + fn.id + "` does not yet admit instruction failure edge `" + block.id + "`/`" + instruction.id
					+ "` -> `" + targetBlockId + "`");
			case IRFTPropagate | IRFTUnwind | IRFTAbort:
		}
	}

	public function requirePlainEdge(edge:HxcIRBlockEdge, ownerBlockId:String):Void {
		if (edge.arguments.length != 0 || edge.cleanup.length != 0)
			fail("structural edge `"
				+ ownerBlockId
				+ "` -> `"
				+ edge.targetBlockId
				+ "` in `"
				+ fn.id
				+ "` carries block arguments or cleanup");
		if (!blocks.exists(edge.targetBlockId))
			fail("structural edge `" + ownerBlockId + "` in `" + fn.id + "` targets unknown block `" + edge.targetBlockId + "`");
	}

	public function requireBlock(blockId:String):HxcIRBlock {
		final block = blocks.get(blockId);
		if (block == null)
			return fail("control-flow plan for `" + fn.id + "` refers to unknown block `" + blockId + "`");
		return block;
	}

	public function successors(blockId:String):Array<String> {
		final block = requireBlock(blockId);
		final result = successorsByBlock.get(block.id);
		if (result == null)
			return fail("control-flow analysis for `" + fn.id + "` lost successor set `" + blockId + "`");
		return result;
	}

	/** Return a defensive copy of the blocks with an edge into `blockId`. */
	public function predecessorIds(blockId:String):Array<String>
		return requirePredecessors(blockId).copy();

	function collectSuccessors(block:HxcIRBlock):Array<String> {
		final result:Array<String> = [];
		if (block.terminator == null)
			return result;
		function add(target:String):Void {
			if (result.indexOf(target) == -1)
				result.push(target);
		}
		switch block.terminator.kind {
			case IRTJump(edge):
				add(edge.targetBlockId);
			case IRTBranch(_, whenTrue, whenFalse):
				add(whenTrue.targetBlockId);
				add(whenFalse.targetBlockId);
			case IRTSwitch(_, cases, defaultEdge):
				for (item in cases)
					add(item.edge.targetBlockId);
				add(defaultEdge.targetBlockId);
			case IRTTagSwitch(_, cases, defaultEdge):
				for (item in cases)
					add(item.edge.targetBlockId);
				if (defaultEdge != null)
					add(defaultEdge.targetBlockId);
			case IRTThrow(_, failure):
				switch failure.target {
					case IRFTBlock(target): add(target);
					case IRFTPropagate | IRFTUnwind | IRFTAbort:
				}
			case IRTReturn(_, _) | IRTUnreachable:
		}
		return result;
	}

	public function workReport():CBodyControlFlowWorkReport {
		return new CBodyControlFlowWorkReport(normalJoinSearches, normalJoinCandidateProofs, normalJoinDistanceSearches, normalJoinDistanceBlockVisits,
			completionSetSearches, completionSetInitialBlockScans, completionSetWorklistDequeues, abruptCompletionSetSearches,
			abruptCompletionSetInitialBlockScans, abruptCompletionSetWorklistDequeues, forwardReachabilitySearches, forwardReachabilityBlockVisits,
			prefixDisjointSearches, prefixDisjointBlockVisits, immediatePostDominatorQueries, continuationQueries, continuationSearchBlockVisits,
			completionRegionBlockVisits, abruptCompletionSetReuses);
	}

	/** Whether every route from the entry to `blockId` passes `dominator`; false for an unknown or unreachable block. */
	public function dominates(dominator:String, blockId:String):Bool {
		final position = blockOrder.get(blockId);
		final candidate = blockOrder.get(dominator);
		return position != null && candidate != null && graph.dominates(candidate, position);
	}

	/**
		The nearest block that every route from `blockId` to the end of the
		function passes, or `null` when there is none. A block that cannot reach
		the end has none; see `HxcIRBlockGraph.immediatePostDominators`.
	**/
	public function immediatePostDominator(blockId:String):Null<String> {
		immediatePostDominatorQueries++;
		final position = blockOrder.get(blockId);
		if (position == null || postDominators[position] < 0)
			return null;
		return fn.blocks[postDominators[position]].id;
	}

	public function requireValueAtTerminator(block:HxcIRBlock, valueId:String):Void {
		for (parameter in fn.parameters)
			if (parameter.id == valueId)
				return;
		for (parameter in block.parameters)
			if (parameter.id == valueId)
				return;
		for (instruction in block.instructions)
			if (instruction.result != null && instruction.result.id == valueId)
				return;
		fail("terminator in `" + fn.id + "` block `" + block.id + "` cannot resolve value `" + valueId + "` locally");
	}

	/**
		Find the nearest block reached by every normally continuing start.

		A path may avoid the join only by reaching an explicit terminal or one
		of the active structured escape targets. Closed cycles are rejected
		conservatively instead of being guessed to complete. An abrupt block
		reachable from the candidate belongs to its continuation and therefore
		cannot justify bypassing the candidate. Distinct arm occurrences must
		also own disjoint pre-candidate block sets; otherwise building a tree
		would duplicate the shared block. Prefer a valid enclosing stop so a
		nested plan cannot consume its parent's continuation. `postTestBodyJoin`
		has a different order for the end of a `do ... while` body.

		Candidates are proven best first. A candidate ranks higher when more
		starts reach it, then when its farthest start is nearer, then when the
		starts' total distance is smaller, and finally by source block order;
		return, throw and unreachable blocks rank last. `CBodyNormalJoinRanking`
		hands out candidates in exactly that order while it walks the graph, so
		a search that proves the first candidate walks only the blocks needed to
		rank it. The earlier version walked every start to the end, scored every
		block, and sorted the whole list first. On an early-return ladder that
		cost grew with the square of the function's length (haxe_c-wlap.6).
	**/
	public function normalJoin(starts:Array<String>, allowed:Map<String, Bool>, escapeTargets:Map<String, Bool>, iterationBypassTargets:Map<String, Bool>,
			unavailable:Map<String, Bool>, preferredCandidate:Null<String>, preference:CBodyJoinPreference, endsPostTestBody:Bool):Null<String> {
		normalJoinSearches++;
		if (preferredCandidate != null && endsPostTestBody)
			return postTestBodyJoin(preferredCandidate, starts, allowed, escapeTargets, iterationBypassTargets, unavailable, preference);
		if (preferredCandidate != null
			&& escapeTargets.exists(preferredCandidate)
			&& !unavailable.exists(preferredCandidate)
			&& isBoundaryJoinWithAvailability(preferredCandidate, starts, allowed, escapeTargets, unavailable))
			return preferredCandidate;
		normalJoinDistanceSearches += starts.length;
		final ranking = new CBodyNormalJoinRanking(this, starts, allowed, escapeTargets, unavailable);
		var result:Null<String> = null;
		// The enclosing stop is proven first, with its exact reach facts. If it
		// fails, the ranking may still hand it out again in its ordinary place;
		// that repeated proof matches the earlier exhaustive search.
		if (preferredCandidate != null
			&& allowed.exists(preferredCandidate)
			&& !escapeTargets.exists(preferredCandidate)
			&& !unavailable.exists(preferredCandidate)
			&& isNormalJoinWithAvailability(preferredCandidate, starts, allowed, escapeTargets, iterationBypassTargets, unavailable,
				ranking.settledReachFacts(preferredCandidate), preference, preferredCandidate)) {
			result = preferredCandidate;
		} else {
			var candidate = ranking.next();
			while (candidate != null) {
				if (isNormalJoinWithAvailability(candidate, starts, allowed, escapeTargets, iterationBypassTargets, unavailable,
					ranking.settledReachFacts(candidate), preference, preferredCandidate)) {
					final sharedTail = sharedAbruptTail(candidate, starts, allowed, escapeTargets);
					result = sharedTail != null
						&& !unavailable.exists(sharedTail)
						&& isNormalJoinWithAvailability(sharedTail, starts, allowed, escapeTargets, iterationBypassTargets, unavailable,
							ranking.settledReachFacts(sharedTail), preference, preferredCandidate) ? sharedTail : candidate;
					break;
				}
				candidate = ranking.next();
			}
		}
		normalJoinDistanceBlockVisits += ranking.blockVisits;
		return result;
	}

	/**
		Choose the join of a branch that ends the body of a `do ... while` loop.

		The last block of the trailing condition is the stop. When several arms reach
		it directly, it is their join. If they share an earlier block of the
		condition, that block is the join. When only one arm reaches the stop, a nearer join or a guard such as
		`if (done) break;` is better, because the first part of a condition like
		`a && b` must stay at the level of the loop body: the end of the condition
		reads its result. The trailing condition is then the last choice.
	**/
	function postTestBodyJoin(stop:String, starts:Array<String>, allowed:Map<String, Bool>, escapeTargets:Map<String, Bool>,
			iterationBypassTargets:Map<String, Bool>, unavailable:Map<String, Bool>, preference:CBodyJoinPreference):Null<String> {
		final remainingEscapes = [for (target in escapeTargets.keys()) if (target != stop) target => true];
		var stopReachCount = 0;
		for (reaches in eagerReachFacts(stop, starts, allowed, remainingEscapes))
			if (reaches)
				stopReachCount++;
		final stopIsJoin = isBoundaryJoinWithAvailability(stop, starts, allowed, escapeTargets, unavailable);
		if (stopIsJoin && stopReachCount > 1)
			return stop;
		normalJoinDistanceSearches += starts.length;
		final ranking = new CBodyNormalJoinRanking(this, starts, allowed, escapeTargets, unavailable);
		var candidate = ranking.next();
		while (candidate != null
			&& (reachesBefore(stop, candidate, starts, allowed, escapeTargets)
				|| !isNormalJoinWithAvailability(candidate, starts, allowed, escapeTargets, iterationBypassTargets, unavailable,
					ranking.settledReachFacts(candidate), preference, stop)))
			candidate = ranking.next();
		normalJoinDistanceBlockVisits += ranking.blockVisits;
		if (candidate != null || !stopIsJoin)
			return candidate;
		final hasGuardArm = preference == CJPBranch
			&& Lambda.exists(starts, start -> isLinearEscapePrefix(start, allowed, remainingEscapes));
		return hasGuardArm ? null : stop;
	}

	/**
		Whether an arm can run on to the trailing condition without the candidate.

		That arm falls through to the condition. It is not a `continue`, so work
		placed after the branch at the candidate would run for it by mistake.
	**/
	function reachesBefore(stop:String, candidate:String, starts:Array<String>, allowed:Map<String, Bool>, escapeTargets:Map<String, Bool>):Bool {
		final barriers = [for (target in escapeTargets.keys()) if (target != stop) target => true];
		barriers.set(candidate, true);
		return eagerReachFacts(stop, starts.filter(start -> start != candidate), allowed, barriers).contains(true);
	}

	public function isNormalJoin(candidate:String, starts:Array<String>, allowed:Map<String, Bool>, escapeTargets:Map<String, Bool>,
			iterationBypassTargets:Map<String, Bool>):Bool {
		final unavailable:Map<String, Bool> = [];
		if (hasNormalJoinCertificate(candidate, starts, allowed, escapeTargets, iterationBypassTargets, unavailable))
			return true;
		return isNormalJoinWithAvailability(candidate, starts, allowed, escapeTargets, iterationBypassTargets, unavailable,
			eagerReachFacts(candidate, starts, allowed, escapeTargets), CJPProofOnly);
	}

	/**
		Prove that every normal arm reaches the enclosing loop-iteration boundary.

		The boundary is intentionally an escape target for ordinary join ranking,
		because searching through it would inspect a future iteration. For the exact
		enclosing stop, however, reaching it means ordinary structural fallthrough.
		Remove only that candidate from the escape set, then reuse the complete
		disjoint-prefix and completion proof.
	**/
	public function isBoundaryJoin(candidate:String, starts:Array<String>, allowed:Map<String, Bool>, escapeTargets:Map<String, Bool>):Bool {
		final unavailable:Map<String, Bool> = [];
		return isBoundaryJoinWithAvailability(candidate, starts, allowed, escapeTargets, unavailable);
	}

	function isBoundaryJoinWithAvailability(candidate:String, starts:Array<String>, allowed:Map<String, Bool>, escapeTargets:Map<String, Bool>,
			unavailable:Map<String, Bool>):Bool {
		if (!escapeTargets.exists(candidate) || !allowed.exists(candidate))
			return false;
		final remainingEscapes:Map<String, Bool> = [];
		for (target in escapeTargets.keys())
			if (target != candidate)
				remainingEscapes.set(target, true);
		final noIterationBypasses:Map<String, Bool> = [];
		if (hasNormalJoinCertificate(candidate, starts, allowed, remainingEscapes, noIterationBypasses, unavailable))
			return true;
		return isNormalJoinWithAvailability(candidate, starts, allowed, remainingEscapes, noIterationBypasses, unavailable,
			eagerReachFacts(candidate, starts, allowed, remainingEscapes), CJPProofOnly);
	}

	/**
		Decide whether one start-indexed reach fact list proves a candidate.

		`reachesCandidate[i]` is true exactly when `starts[i]` reaches `candidate`
		inside the allowed region without passing an escape target. The proof
		needs only these yes/no facts, not distances, so the lazy ranking and the
		eager walks below can share it. A wrong fact would change which arms the
		proof excuses, so a list of the wrong length is an internal error.

		The rest of the proof asks which blocks lie in the candidate's
		continuation. A `CBodyContinuation` answers each question exactly; the
		earlier proof built the whole continuation first, which made an
		early-return ladder's proofs cost about N²/4 block visits in all.
	**/
	function isNormalJoinWithAvailability(candidate:String, starts:Array<String>, allowed:Map<String, Bool>, escapeTargets:Map<String, Bool>,
			iterationBypassTargets:Map<String, Bool>, unavailable:Map<String, Bool>, reachesCandidate:Array<Bool>, preference:CBodyJoinPreference,
			?enclosingStop:String):Bool {
		if (hasNormalJoinCertificate(candidate, starts, allowed, escapeTargets, iterationBypassTargets, unavailable))
			return true;
		normalJoinCandidateProofs++;
		if (reachesCandidate.length != starts.length)
			return fail("normal-join proof in `" + fn.id + "` has " + reachesCandidate.length + " reach facts for " + starts.length + " starts");
		if (!allowed.exists(candidate) || escapeTargets.exists(candidate))
			return false;
		var candidateReachCount = 0;
		for (reaches in reachesCandidate)
			if (reaches)
				candidateReachCount++;
		if (candidateReachCount == 0)
			return false;
		final facts = regionFacts(allowed);
		// A tail that several arms share must come once, after the branch. Only a
		// tail with one owner can stay inside that arm.
		final keepsTailInArm = candidateReachCount == 1 && switch preference {
			case CJPBranch:
				final hasGuardArm = Lambda.exists(starts, start -> isLinearEscapePrefix(start, allowed, escapeTargets, enclosingStop));
				isLinearEscapePrefix(candidate, allowed, escapeTargets, hasGuardArm ? null : enclosingStop);
			case CJPSwitch: isLinearEscapePrefix(candidate, allowed, escapeTargets, enclosingStop);
			case CJPProofOnly: false;
		};
		if (keepsTailInArm) {
			final abrupt = abruptCompletionFor(facts);
			for (index => reaches in reachesCandidate)
				// A return-only arm, or one that only starts the next iteration, does not
				// need the tail, so the branch can still end in one shared tail.
				if (!reaches && !abrupt.exists(starts[index]) && !isLinearEscapePrefix(starts[index], allowed, iterationBypassTargets))
					return false;
		}
		final continuation = new CBodyContinuation(this, continuationIndex(facts, escapeTargets), candidate);
		final complete = completionIncludesStarts(candidate, starts, facts, escapeTargets, continuation);
		final armBlocks:Array<String> = [];
		final disjoint = complete
			&& prefixesAreDisjoint(candidate, starts, allowed, escapeTargets, unavailable, continuation, enclosingStop, armBlocks)
			&& !leavesDeclaringArm(candidate, armBlocks, continuation);
		continuationQueries += continuation.queries;
		continuationSearchBlockVisits += continuation.searchVisits;
		forwardReachabilityBlockVisits += continuation.searchVisits;
		if (continuation.searched)
			forwardReachabilitySearches++;
		if (disjoint) {
			var certificates = normalJoinCertificates.get(candidate);
			if (certificates == null) {
				certificates = [];
				normalJoinCertificates.set(candidate, certificates);
			}
			certificates.push({
				candidate: candidate,
				starts: starts.copy(),
				allowed: allowed,
				escapeTargets: escapeTargets.copy(),
				iterationBypassTargets: iterationBypassTargets.copy()
			});
		}
		return disjoint;
	}

	/**
		Reuse only a positive proof whose graph boundaries are exactly the same.

		The builder can exclude blocks it already owns. Removing those exclusions
		cannot invalidate a proof that the arm prefixes are disjoint, so validation's
		empty unavailable set may consume the certificate. A later builder query with
		its own exclusions must run the proof again.

		The validator normally passes the same `allowed` map that the builder
		used, so a reference test settles that comparison at once; another map
		with the same blocks still matches through the full set comparison.

		A certificate does not record the enclosing stop or the shape preference.
		Only the validator reuses proofs, because the builder has always claimed the
		branch block before it searches. The validator uses neither value, and both
		can only make the builder's proof stricter.
	**/
	function hasNormalJoinCertificate(candidate:String, starts:Array<String>, allowed:Map<String, Bool>, escapeTargets:Map<String, Bool>,
			iterationBypassTargets:Map<String, Bool>, unavailable:Map<String, Bool>):Bool {
		if (unavailable.keys().hasNext())
			return false;
		final certificates = normalJoinCertificates.get(candidate);
		if (certificates == null)
			return false;
		for (certificate in certificates)
			if (sameOrderedIds(certificate.starts, starts)
				&& (certificate.allowed == allowed || sameIdSet(certificate.allowed, allowed))
				&& sameIdSet(certificate.escapeTargets, escapeTargets)
				&& sameIdSet(certificate.iterationBypassTargets, iterationBypassTargets))
				return true;
		return false;
	}

	static function sameOrderedIds(left:Array<String>, right:Array<String>):Bool {
		if (left.length != right.length)
			return false;
		for (index in 0...left.length)
			if (left[index] != right[index])
				return false;
		return true;
	}

	static function sameIdSet(left:Map<String, Bool>, right:Map<String, Bool>):Bool {
		var leftCount = 0;
		for (id in left.keys()) {
			if (!right.exists(id))
				return false;
			leftCount++;
		}
		var rightCount = 0;
		for (_ in right.keys())
			rightCount++;
		return leftCount == rightCount;
	}

	/**
		Decide whether every start's normal paths end at the candidate or abruptly.

		**What.** A block is *complete* when the candidate is the only place its
		normal paths can continue to. The candidate itself is complete. So is a
		return, throw, or unreachable block in the allowed region that is not in
		the candidate's own continuation (`CBodyContinuation`). A block whose
		successors are all complete, escape targets, or the candidate is
		complete; a successor outside the allowed region never completes. A loop
		template whose exits all complete makes all of its blocks complete. The
		search answers whether every start that is not an escape target is
		complete. These are the smallest sets the rules allow (a least fixed
		point), so the answer does not depend on the order of the work.

		**Why.** The earlier search seeded every abrupt block of the whole
		function and checked every loop template on every proof. An early-return
		ladder with N blocks makes about N/2 proofs, so those seeds alone cost
		about N²/4, even though one proof needs only its own two arms.

		**How.** Whether a block is complete depends only on its successors and
		on the exits of the admitted templates that contain it. So the search
		first collects the *local region*: the starts, then every allowed
		successor that is not an escape target or the candidate, and every
		allowed exit of each admitted template that a region block belongs to.
		Every fact that a region block's rule reads lies inside the region, so
		running the same rules only there gives the same answer as running them
		over the whole function. Each block's rule counts its successors once,
		and a completed block lowers the count of each predecessor in the region
		once.
	**/
	function completionIncludesStarts(candidate:String, starts:Array<String>, facts:CBodyRegionFacts, escapeTargets:Map<String, Bool>,
			continuation:CBodyContinuation):Bool {
		completionSetSearches++;
		final allowed = facts.allowed;
		final blockCount = orderedReachable.length;
		completionSearchGeneration++;
		if (completionSearchGeneration <= 0) {
			for (index in 0...blockCount) {
				completionResultGenerationByIndex[index] = 0;
				completionStartGenerationByIndex[index] = 0;
				completionRegionGenerationByIndex[index] = 0;
			}
			for (index in 0...completionTemplateGenerationByIndex.length)
				completionTemplateGenerationByIndex[index] = 0;
			completionSearchGeneration = 1;
		}
		final generation = completionSearchGeneration;
		final resultGenerationByIndex = completionResultGenerationByIndex;
		final startGenerationByIndex = completionStartGenerationByIndex;
		final remainingByIndex = completionRemainingByIndex;
		final regionGenerationByIndex = completionRegionGenerationByIndex;
		final templateGenerationByIndex = completionTemplateGenerationByIndex;
		final templateRemainingByIndex = completionTemplateRemainingByIndex;
		final region = completionRegion;
		final regionTemplates = completionRegionTemplates;
		final ready = completionReady;
		region.resize(0);
		regionTemplates.resize(0);
		ready.resize(0);
		final candidateIndex = requireInt(blockOrder, candidate);

		function include(blockIndex:Int):Void {
			if (regionGenerationByIndex[blockIndex] == generation)
				return;
			regionGenerationByIndex[blockIndex] = generation;
			region.push(blockIndex);
		}

		// A start that is the candidate is complete at once. Any other start
		// outside the allowed region can never complete: every rule that marks
		// a block complete requires an allowed block.
		var remainingStarts = 0;
		for (start in starts) {
			if (escapeTargets.exists(start) || start == candidate)
				continue;
			if (!allowed.exists(start))
				return false;
			final startIndex = requireInt(blockOrder, start);
			if (startGenerationByIndex[startIndex] != generation) {
				startGenerationByIndex[startIndex] = generation;
				remainingStarts++;
				include(startIndex);
			}
		}
		if (remainingStarts == 0)
			return true;

		// Collect the region and count each block's rule in the same pass. The
		// escape targets and the candidate never hold a block back, so they are
		// not counted. A successor outside the allowed region is counted but
		// left out of the region: it never completes, so it keeps its
		// predecessor's count above zero.
		var regionIndex = 0;
		while (regionIndex < region.length) {
			completionRegionBlockVisits++;
			final blockIndex = region[regionIndex++];
			final outgoing = successorIndicesByBlock[blockIndex];
			if (outgoing.length == 0) {
				remainingByIndex[blockIndex] = -1;
			} else {
				completionSetInitialBlockScans++;
				var remaining = 0;
				for (targetIndex in outgoing) {
					final targetId = orderedReachable[targetIndex];
					if (targetIndex == candidateIndex || escapeTargets.exists(targetId))
						continue;
					remaining++;
					if (allowed.exists(targetId))
						include(targetIndex);
				}
				remainingByIndex[blockIndex] = remaining;
			}
			for (templateIndex in templatesByNodeIndex[blockIndex]) {
				if (templateGenerationByIndex[templateIndex] == generation)
					continue;
				templateGenerationByIndex[templateIndex] = generation;
				if (!templateAdmitted(facts, templateIndex)) {
					templateRemainingByIndex[templateIndex] = -1;
					continue;
				}
				regionTemplates.push(templateIndex);
				for (targetIndex in completionLoopTemplates[templateIndex].exits) {
					final targetId = orderedReachable[targetIndex];
					if (targetIndex != candidateIndex && !escapeTargets.exists(targetId) && allowed.exists(targetId))
						include(targetIndex);
				}
			}
		}

		function markComplete(blockIndex:Int):Void {
			if (resultGenerationByIndex[blockIndex] == generation)
				return;
			resultGenerationByIndex[blockIndex] = generation;
			if (startGenerationByIndex[blockIndex] == generation)
				remainingStarts--;
			ready.push(blockIndex);
		}

		function resolveTemplate(templateIndex:Int):Void {
			templateRemainingByIndex[templateIndex] = -1;
			for (blockIndex in completionLoopTemplates[templateIndex].nodes)
				if (regionGenerationByIndex[blockIndex] == generation)
					markComplete(blockIndex);
		}

		// A loop's continue/header target starts a later iteration. Do not walk
		// through it while deciding which abrupt paths belong to this iteration;
		// otherwise a later iteration can make the current return arm look like
		// part of the candidate's continuation and hide the real local join.
		for (blockIndex in region) {
			final blockId = orderedReachable[blockIndex];
			if (isAbruptTerminal(requireBlock(blockId)) && !continuation.contains(blockId))
				markComplete(blockIndex);
			else if (remainingByIndex[blockIndex] == 0)
				markComplete(blockIndex);
		}
		for (templateIndex in regionTemplates) {
			var remaining = 0;
			for (targetIndex in completionLoopTemplates[templateIndex].exits)
				if (targetIndex != candidateIndex && !escapeTargets.exists(orderedReachable[targetIndex]))
					remaining++;
			templateRemainingByIndex[templateIndex] = remaining;
			if (remaining == 0)
				resolveTemplate(templateIndex);
		}

		var readyIndex = 0;
		while (remainingStarts > 0 && readyIndex < ready.length) {
			completionSetWorklistDequeues++;
			final completedIndex = ready[readyIndex++];
			for (predecessorIndex in predecessorIndicesByBlock[completedIndex]) {
				if (regionGenerationByIndex[predecessorIndex] != generation || resultGenerationByIndex[predecessorIndex] == generation)
					continue;
				final remaining = remainingByIndex[predecessorIndex];
				if (remaining <= 0)
					continue;
				remainingByIndex[predecessorIndex] = remaining - 1;
				if (remaining == 1)
					markComplete(predecessorIndex);
			}
			for (templateIndex in templatesByExitIndex[completedIndex]) {
				if (templateGenerationByIndex[templateIndex] != generation)
					continue;
				final remaining = templateRemainingByIndex[templateIndex];
				if (remaining <= 0)
					continue;
				templateRemainingByIndex[templateIndex] = remaining - 1;
				if (remaining == 1)
					resolveTemplate(templateIndex);
			}
		}
		return remainingStarts == 0;
	}

	/**
		Find the facts object for one allowed region, building it on first use.

		Every proof passes either `reachable` or the frozen `nodes` of one
		natural loop. Neither changes once a proof can use it (see
		`CBodyNormalJoinCertificate`), so the whole-function facts live in this
		analysis and each loop's facts live on that loop. A map keyed by the
		region object would be an object-keyed map, which Eval looks up by
		scanning every key, so the lookup compares references instead: first
		the region of the previous proof, which consecutive proofs usually
		share, then each loop once.

		Any other map is an internal error. Nothing would promise that such a
		map stays unchanged, so its facts could not be kept, and rebuilding
		them on every proof would quietly bring back a whole-region walk per
		proof.
	**/
	function regionFacts(allowed:Map<String, Bool>):CBodyRegionFacts {
		final last = lastRegionFacts;
		if (last != null && last.allowed == allowed)
			return last;
		var found:Null<CBodyRegionFacts> = null;
		if (allowed == reachable) {
			found = wholeFunctionFacts;
			if (found == null) {
				found = new CBodyRegionFacts(allowed);
				wholeFunctionFacts = found;
			}
		} else {
			for (loop in naturalLoops)
				if (loop.nodesFrozen && loop.nodes == allowed) {
					found = loop.regionFacts;
					if (found == null) {
						found = new CBodyRegionFacts(allowed);
						loop.regionFacts = found;
					}
					break;
				}
		}
		if (found == null)
			return fail("normal-join proof in `" + fn.id + "` received an allowed region that is neither the reachable set nor a frozen loop");
		lastRegionFacts = found;
		return found;
	}

	/** Return the region's abrupt-completion set, computing it on the first request. */
	function abruptCompletionFor(facts:CBodyRegionFacts):Map<String, Bool> {
		final known = facts.abruptCompletion;
		if (known != null) {
			abruptCompletionSetReuses++;
			return known;
		}
		final computed = abruptCompletionSet(facts.allowed);
		facts.abruptCompletion = computed;
		return computed;
	}

	/** Whether every block of one loop template lies in the region; checked once per region. */
	function templateAdmitted(facts:CBodyRegionFacts, templateIndex:Int):Bool {
		final known = facts.templateAdmission.get(templateIndex);
		if (known != null)
			return known;
		var admitted = true;
		for (blockIndex in completionLoopTemplates[templateIndex].nodes)
			if (!facts.allowed.exists(orderedReachable[blockIndex])) {
				admitted = false;
				break;
			}
		facts.templateAdmission.set(templateIndex, admitted);
		return admitted;
	}

	/**
		Return the continuation index for one region and escape set, building it once.

		The escape set holds at most three blocks, so its sorted ids, each with
		its length in front, make an exact string key.
	**/
	function continuationIndex(facts:CBodyRegionFacts, escapeTargets:Map<String, Bool>):CBodyContinuationIndex {
		final escapeIds = [for (blockId in escapeTargets.keys()) blockId];
		escapeIds.sort((left, right) -> left < right ? -1 : (left > right ? 1 : 0));
		final key = [for (blockId in escapeIds) ("" + blockId.length + ":" + blockId)].join("");
		final known = facts.continuationIndexByEscapes.get(key);
		if (known != null)
			return known;
		final built = buildContinuationIndex(facts.allowed, escapeTargets);
		facts.continuationIndexByEscapes.set(key, built);
		return built;
	}

	/**
		Build the strongly connected components of the allowed region minus the escape targets.

		See `CBodyContinuationIndex` for how a proof uses them. Tarjan's
		algorithm emits a component only after every component it reaches, so
		the emission number already orders the components; each component's
		`low` is the smallest emission number it reaches, found in that same
		order.
	**/
	function buildContinuationIndex(allowed:Map<String, Bool>, escapeTargets:Map<String, Bool>):CBodyContinuationIndex {
		forwardReachabilitySearches++;
		final admitted:Map<String, Bool> = [];
		final roots:Array<String> = [];
		for (blockId in allowed.keys())
			if (!escapeTargets.exists(blockId) && blocks.exists(blockId)) {
				admitted.set(blockId, true);
				roots.push(blockId);
			}
		roots.sort(compareBlockIds);
		forwardReachabilityBlockVisits += roots.length;
		final components = stronglyConnectedComponents(admitted, roots);
		final componentByBlock:Map<String, Int> = [];
		for (componentIndex => component in components)
			for (blockId in component)
				componentByBlock.set(blockId, componentIndex);
		final lowByComponent:Array<Int> = [];
		for (componentIndex => component in components) {
			var low = componentIndex;
			for (blockId in component)
				for (target in successors(blockId)) {
					final targetComponent = componentByBlock.get(target);
					if (targetComponent == null || targetComponent == componentIndex)
						continue;
					if (targetComponent > componentIndex)
						return fail("continuation index for `" + fn.id + "` found component " + componentIndex + " reaching later component " +
							targetComponent);
					low = minInt(low, lowByComponent[targetComponent]);
				}
			lowByComponent.push(low);
		}
		return new CBodyContinuationIndex(componentByBlock, lowByComponent);
	}

	/**
		Find blocks whose every path ends in an explicit abrupt terminator.

		This intentionally does not count a loop break/continue boundary as
		abrupt. That distinction lets a return-only switch arm sit beside a shared
		normal join while preventing one case-specific `continue` prefix from being
		moved after a sibling that owns different work.
	**/
	function abruptCompletionSet(allowed:Map<String, Bool>):Map<String, Bool> {
		abruptCompletionSetSearches++;
		final result:Map<String, Bool> = [];
		for (blockId in orderedReachable)
			if (allowed.exists(blockId) && isAbruptTerminal(requireBlock(blockId)))
				result.set(blockId, true);
		final remainingByBlock:Map<String, Int> = [];
		final ready:Array<String> = [];
		for (blockId in orderedReachable) {
			abruptCompletionSetInitialBlockScans++;
			if (!allowed.exists(blockId) || result.exists(blockId))
				continue;
			final outgoing = successors(blockId);
			if (outgoing.length == 0)
				continue;
			var remaining = 0;
			for (target in outgoing)
				if (!allowed.exists(target) || !result.exists(target))
					remaining++;
			remainingByBlock.set(blockId, remaining);
			if (remaining == 0)
				ready.push(blockId);
		}
		var readyIndex = 0;
		while (readyIndex < ready.length) {
			abruptCompletionSetWorklistDequeues++;
			final completedId = ready[readyIndex++];
			if (result.exists(completedId))
				continue;
			result.set(completedId, true);
			for (predecessorId in requirePredecessors(completedId)) {
				final remaining = remainingByBlock.get(predecessorId);
				if (remaining == null || remaining <= 0 || result.exists(predecessorId))
					continue;
				final next = remaining - 1;
				remainingByBlock.set(predecessorId, next);
				if (next == 0)
					ready.push(predecessorId);
			}
		}
		return result;
	}

	/**
		Check that no block belongs to two arms, or to an arm and the shared continuation.

		Each arm is walked from its start up to the candidate, escape targets,
		and abrupt blocks. A block that the candidate also reaches would be
		emitted twice: once inside the arm and once after the structured branch.
		The walk asks `continuation` about each block it owns, so it never
		builds the candidate's whole continuation.

		An arm that reaches `enclosingStop` before the candidate also fails the
		check. The enclosing branch emits that block after this one, so the arm
		continues normally there. Without this rule, `if (stop) break; work();` as
		the last work of an outer `if` took the `break` as the place where both
		arms meet (haxe_c-oogu.28). The rule does not apply to a stop that returns
		or throws, or that is an escape target, such as the end of a loop body.

		The walk adds every block that stays inside an arm to `armBlocks`, in visit
		order, so `leavesDeclaringArm` does not have to walk the arms again.
	**/
	function prefixesAreDisjoint(candidate:String, starts:Array<String>, allowed:Map<String, Bool>, escapeTargets:Map<String, Bool>,
			unavailable:Map<String, Bool>, continuation:CBodyContinuation, enclosingStop:Null<String>, armBlocks:Array<String>):Bool {
		prefixDisjointSearches++;
		final ownerByBlock:Map<String, Int> = [];
		// A block reached after the candidate belongs to the shared continuation.
		// If another arm reaches that same block before the candidate (for
		// example, by continuing the loop), choosing this candidate would place
		// the block both inside that arm and after the structured branch.
		for (armIndex => start in starts) {
			if (start == candidate || escapeTargets.exists(start))
				continue;
			final pending:Array<String> = [start];
			final seen:Map<String, Bool> = [];
			var index = 0;
			while (index < pending.length) {
				prefixDisjointBlockVisits++;
				final current = pending[index++];
				if (current == candidate || escapeTargets.exists(current) || seen.exists(current))
					continue;
				/*
					A return/throw/unreachable target is a shared completion, not
					part of either arm's normally continuing prefix. Its dedicated
					CFCSharedAbrupt owner accounts for the block once even when
					several mutually exclusive paths reach it.
				 */
				if (isAbruptTerminal(requireBlock(current)))
					continue;
				if (current == enclosingStop || !allowed.exists(current) || unavailable.exists(current))
					return false;
				if (continuation.contains(current))
					return false;
				seen.set(current, true);
				final owner = ownerByBlock.get(current);
				if (owner != null && owner != armIndex)
					return false;
				ownerByBlock.set(current, armIndex);
				armBlocks.push(current);
				for (target in successors(current))
					if (target != candidate && !escapeTargets.exists(target) && !seen.exists(target))
						pending.push(target);
			}
		}
		return true;
	}

	/**
		Find the return or throw where several arms meet, when the candidate is inside one arm.

		**What.** The ranking tries every other block before a `return` or `throw`
		block. So a block deep inside one arm can win although two arms go on to the
		same final `return`. When every path from that deep block also leaves the
		function, nothing continues there. This function then finds the common
		`return`, and the caller uses it as the join when its own proof holds.

		**Why.** The code of the one arm would be printed after the branch, and the
		common `return` inside each arm. The next deeper branch then has no place
		where its own arms can meet, and the planner stopped with an internal error
		(haxe_c-oogu.114).

		**How.** A candidate that starts an arm is the ordinary guard clause and stays
		first. Otherwise each arm is walked as far as the candidate or its abrupt ends,
		and the first end that a second arm also reaches is the answer.
	**/
	function sharedAbruptTail(candidate:String, starts:Array<String>, allowed:Map<String, Bool>, escapeTargets:Map<String, Bool>):Null<String> {
		if (starts.contains(candidate)
			|| isAbruptTerminal(requireBlock(candidate))
			|| !abruptCompletionFor(regionFacts(allowed)).exists(candidate))
			return null;
		final firstArmByTail:Map<String, Int> = [];
		for (armIndex => start in starts) {
			final pending:Array<String> = [start];
			final seen:Map<String, Bool> = [start => true];
			var index = 0;
			while (index < pending.length) {
				final current = pending[index++];
				if (current == candidate || escapeTargets.exists(current) || !allowed.exists(current))
					continue;
				if (isAbruptTerminal(requireBlock(current))) {
					final firstArm = firstArmByTail.get(current);
					if (firstArm != null && firstArm != armIndex)
						return current;
					firstArmByTail.set(current, armIndex);
					continue;
				}
				for (target in successors(current))
					if (!seen.exists(target)) {
						seen.set(target, true);
						pending.push(target);
					}
			}
		}
		return null;
	}

	/**
		Check whether the code after a join would read a local declared inside an arm.

		**What.** The structured form prints `armBlocks` inside the braces of an arm,
		and the candidate with its whole continuation after the branch. A C local
		ends with the braces that declare it. So the candidate is no join when an
		arm block declares a local and a block after the join still names it.

		**Why.** When all other arms return, a block deep inside the one arm that
		continues can look like the place where the branch meets. With three nested
		switches, the code of the innermost case was printed after the outermost
		switch and named a local of the middle one (haxe_c-oogu.114). Refusing the
		candidate keeps that code in its case, as the Haxe source has it.

		**How.** Only a declaration on every path to the candidate can be read after
		it, so a dominance test removes most arm blocks before any use is looked at.
		Locals that the emitter declares at the top of the function for cleanup are
		not exempt: their storage would survive, but a value inside them can point
		at storage that ended with the arm, and the C would also leave its case.
	**/
	function leavesDeclaringArm(candidate:String, armBlocks:Array<String>, continuation:CBodyContinuation):Bool {
		if (armBlocks.length == 0)
			return false;
		var scopes = localScopes;
		if (scopes == null) {
			scopes = new CBodyLocalScopes(fn);
			localScopes = scopes;
		}
		for (armBlock in armBlocks) {
			final readElsewhere = scopes.blocksReadingLocalsOf(armBlock);
			if (readElsewhere.length == 0 || !dominates(armBlock, candidate))
				continue;
			for (reader in readElsewhere)
				if (continuation.contains(reader))
					return true;
		}
		return false;
	}

	/**
		Recognize a straight-line arm that ends only by leaving the active loop iteration.

		Its blocks belong inside that branch even when another arm eventually
		reaches the same break/continue boundary. Selecting one as a normal join
		would move the escape after its sibling and can make planning walk into a
		later iteration.
	**/
	function isLinearEscapePrefix(start:String, allowed:Map<String, Bool>, escapeTargets:Map<String, Bool>, ?enclosingStop:String):Bool {
		var current = start;
		final seen:Map<String, Bool> = [];
		while (true) {
			if (escapeTargets.exists(current))
				return true;
			// The enclosing sequence emits its stop, so this arm falls through there.
			if (current == enclosingStop || !allowed.exists(current) || seen.exists(current))
				return false;
			seen.set(current, true);
			final outgoing = successors(current);
			if (outgoing.length != 1)
				return false;
			current = outgoing[0];
		}
	}

	/**
		Report which starts reach one already named candidate, by full walks.

		The validator and the loop-boundary proof ask about one exact block, so
		they have no ranking to share. They walk every start to the end, as the
		search did before the lazy ranking existed. These walks add to the same
		distance-search counters as `CBodyNormalJoinRanking`.
	**/
	function eagerReachFacts(candidate:String, starts:Array<String>, allowed:Map<String, Bool>, escapeTargets:Map<String, Bool>):Array<Bool> {
		final result:Array<Bool> = [];
		for (distances in distancesForStarts(starts, allowed, escapeTargets))
			result.push(distances.exists(candidate));
		return result;
	}

	/**
		Measure paths that remain inside the current structural region.

		A loop's break and continue targets end the current iteration. Walking
		through `continue` and back into the header would rank blocks from a future
		iteration as possible joins for the current branch. The later join proof
		already treats these targets as completion boundaries; distance ranking
		must use the same boundary or it can prefer a valid-but-wrong candidate.
		`CBodyNormalJoinRanking` applies the same boundary to its lazy walks.
	**/
	function distancesForStarts(starts:Array<String>, allowed:Map<String, Bool>, escapeTargets:Map<String, Bool>):Array<Map<String, Int>> {
		final result:Array<Map<String, Int>> = [];
		for (start in starts) {
			normalJoinDistanceSearches++;
			result.push(distancesFromStart(start, allowed, escapeTargets));
		}
		return result;
	}

	function distancesFromStart(start:String, allowed:Map<String, Bool>, escapeTargets:Map<String, Bool>):Map<String, Int> {
		final distances:Map<String, Int> = [];
		if (!allowed.exists(start) || escapeTargets.exists(start))
			return distances;
		final pending:Array<String> = [start];
		distances.set(start, 0);
		var index = 0;
		while (index < pending.length) {
			normalJoinDistanceBlockVisits++;
			final current = pending[index++];
			final distance = distances.get(current);
			if (distance == null)
				return fail("normal-join distance in `" + fn.id + "` lost block `" + current + "`");
			for (target in successors(current)) {
				if (allowed.exists(target) && !escapeTargets.exists(target) && !distances.exists(target)) {
					distances.set(target, distance + 1);
					pending.push(target);
				}
			}
		}
		return distances;
	}

	/** Whether a block leaves the function by return, throw, or an unreachable terminator. */
	public static function isAbruptTerminal(block:HxcIRBlock):Bool {
		if (block.terminator == null)
			return false;
		return switch block.terminator.kind {
			case IRTReturn(_, _) | IRTThrow(_, _) | IRTUnreachable: true;
			case _: false;
		};
	}

	public function compareBlockIds(left:String, right:String):Int {
		final leftOrder = blockOrder.get(left);
		final rightOrder = blockOrder.get(right);
		if (leftOrder == null || rightOrder == null)
			return left < right ? -1 : (left > right ? 1 : 0);
		return leftOrder - rightOrder;
	}

	function computeReachability():Void {
		if (!blocks.exists(fn.entryBlockId))
			fail("control-flow analysis for `" + fn.id + "` cannot find entry `" + fn.entryBlockId + "`");
		final pending:Array<String> = [fn.entryBlockId];
		var index = 0;
		while (index < pending.length) {
			final blockId = pending[index++];
			if (reachable.exists(blockId))
				continue;
			reachable.set(blockId, true);
			for (target in successors(blockId))
				if (!reachable.exists(target))
					pending.push(target);
		}
		for (block in fn.blocks)
			if (reachable.exists(block.id))
				orderedReachable.push(block.id);
	}

	function computePredecessors():Void {
		for (blockId in orderedReachable) {
			for (target in successors(blockId)) {
				if (!reachable.exists(target))
					continue;
				final values = requirePredecessors(target);
				if (values.indexOf(blockId) == -1)
					values.push(blockId);
			}
		}
	}

	function computeIndexedEdges():Void {
		for (block in fn.blocks) {
			successorIndicesByBlock.push([for (target in successors(block.id)) requireInt(blockOrder, target)]);
			predecessorIndicesByBlock.push([
				for (predecessor in requirePredecessors(block.id))
					requireInt(blockOrder, predecessor)
			]);
		}
	}

	function requirePredecessors(blockId:String):Array<String> {
		final values = predecessors.get(blockId);
		if (values == null)
			return fail("control-flow analysis for `" + fn.id + "` lost predecessor set `" + blockId + "`");
		return values;
	}

	function requireBlockTerminator(block:HxcIRBlock):HxcIRTerminator {
		final value = block.terminator;
		if (value == null)
			return fail("control-flow planning for `" + fn.id + "` received unterminated block `" + block.id + "`");
		return value;
	}

	function computeNaturalLoops():Void {
		for (source in orderedReachable) {
			for (target in successors(source)) {
				if (!reachable.exists(target) || !dominates(target, source))
					continue;
				var loop = loopsByHeader.get(target);
				if (loop == null) {
					loop = new CBodyNaturalLoop(target);
					loopsByHeader.set(target, loop);
				}
				loop.backedgeSources.set(source, true);
				loop.nodes.set(target, true);
				loop.nodes.set(source, true);
				final pending:Array<String> = source == target ? [] : [source];
				while (pending.length > 0) {
					final current = pending.pop();
					if (current == null)
						break;
					final incoming = predecessors.get(current);
					if (incoming == null)
						continue;
					for (predecessor in incoming) {
						if (!loop.nodes.exists(predecessor)) {
							loop.nodes.set(predecessor, true);
							if (predecessor != target)
								pending.push(predecessor);
						}
					}
				}
			}
		}
	}

	function computeCompletionLoopTemplates():Void {
		for (headerId in orderedReachable) {
			final loop = loopsByHeader.get(headerId);
			if (loop == null)
				continue;
			final nodeIds = [for (blockId in loop.nodes.keys()) blockId];
			nodeIds.sort(compareBlockIds);
			final nodeIndices = [for (blockId in nodeIds) requireInt(blockOrder, blockId)];
			final exitsByIndex:Map<Int, Bool> = [];
			for (nodeIndex in nodeIndices)
				for (targetIndex in successorIndicesByBlock[nodeIndex])
					if (!loop.nodes.exists(fn.blocks[targetIndex].id))
						exitsByIndex.set(targetIndex, true);
			final exitIndices = [for (targetIndex in exitsByIndex.keys()) targetIndex];
			exitIndices.sort((left, right) -> left - right);
			naturalLoops.push(loop);
			// A loop with no exit can never resolve, so the completion search
			// ignores it; leaving it out of the indexes keeps that rule in one place.
			final templateIndex = completionLoopTemplates.length;
			if (exitIndices.length > 0) {
				for (nodeIndex in nodeIndices)
					templatesByNodeIndex[nodeIndex].push(templateIndex);
				for (exitIndex in exitIndices)
					templatesByExitIndex[exitIndex].push(templateIndex);
			}
			completionTemplateGenerationByIndex.push(0);
			completionTemplateRemainingByIndex.push(-1);
			completionLoopTemplates.push(new CBodyCompletionLoopTemplate(nodeIndices, exitIndices));
		}
	}

	function computeIrreducibleEntries():Void {
		final entries:Map<String, Bool> = [];
		scanIrreducibleComponents(reachable, entries);
		for (blockId in orderedReachable)
			if (entries.exists(blockId))
				irreducibleEntries.push(blockId);
	}

	function scanIrreducibleComponents(admitted:Map<String, Bool>, entries:Map<String, Bool>):Void {
		for (component in stronglyConnectedComponents(admitted, orderedReachable)) {
			final members = setOf(component);
			final cyclic = component.length > 1 || successors(component[0]).indexOf(component[0]) != -1;
			if (!cyclic)
				continue;
			final componentEntries:Map<String, Bool> = [];
			for (member in component) {
				if (member == fn.entryBlockId)
					componentEntries.set(member, true);
				final incoming = predecessors.get(member);
				if (incoming != null)
					for (predecessor in incoming)
						if (!members.exists(predecessor))
							componentEntries.set(member, true);
			}
			final orderedEntries = [for (blockId in orderedReachable) if (componentEntries.exists(blockId)) blockId];
			if (orderedEntries.length > 1) {
				for (entry in orderedEntries)
					entries.set(entry, true);
				continue;
			}
			if (orderedEntries.length == 1) {
				// A single-entry outer SCC can still hide a multi-entry SCC below its
				// unique header. Remove only that header and analyze the induced graph
				// recursively instead of treating the maximal SCC as sufficient proof.
				final nested = copySet(members);
				nested.remove(orderedEntries[0]);
				if ([for (_ in nested.keys()) 1].length > 0)
					scanIrreducibleComponents(nested, entries);
			}
		}
	}

	/**
		Return the strongly connected components of the admitted subgraph.

		This is Tarjan's algorithm. It runs with an explicit frame stack instead
		of recursion: a recursive walk nests one interpreter call for each block
		on the longest depth-first path. A 2,001-block early-return ladder, about
		1,000 blocks deep, overflowed the Eval stack, and so did a 5,000-block
		straight chain, which the evaluation-order probe now plans
		(haxe_c-wlap.42). Each frame keeps its block, its successor list, and the
		position of the next successor.
		The walk visits successors in the same order as the recursive form,
		pops a component when its root finishes, and passes a finished child's
		low link to its parent at that moment, so the components and their order
		are unchanged.

		`roots` names the blocks to start walks from, in order. The irreducible
		scan passes every reachable block; a continuation index passes only its
		own region, so building it costs time in proportion to that region
		instead of the whole function. Any order finds the same components,
		but a fixed order keeps their numbering, and so the work counts,
		deterministic.
	**/
	function stronglyConnectedComponents(admitted:Map<String, Bool>, roots:Array<String>):Array<Array<String>> {
		final indexByBlock:Map<String, Int> = [];
		final lowByBlock:Map<String, Int> = [];
		final onStack:Map<String, Bool> = [];
		final stack:Array<String> = [];
		var nextIndex = 0;
		final components:Array<Array<String>> = [];
		final frames:Array<CBodyComponentFrame> = [];
		function enter(blockId:String):Void {
			indexByBlock.set(blockId, nextIndex);
			lowByBlock.set(blockId, nextIndex);
			nextIndex++;
			stack.push(blockId);
			onStack.set(blockId, true);
			frames.push(new CBodyComponentFrame(blockId, successors(blockId)));
		}
		for (root in roots) {
			if (!admitted.exists(root) || indexByBlock.exists(root))
				continue;
			enter(root);
			while (frames.length > 0) {
				final frame = frames[frames.length - 1];
				final blockId = frame.blockId;
				if (frame.nextTarget < frame.targets.length) {
					final target = frame.targets[frame.nextTarget++];
					if (!admitted.exists(target))
						continue;
					if (!indexByBlock.exists(target))
						enter(target);
					else if (onStack.exists(target))
						lowByBlock.set(blockId, minInt(requireInt(lowByBlock, blockId), requireInt(indexByBlock, target)));
					continue;
				}
				frames.pop();
				if (requireInt(lowByBlock, blockId) == requireInt(indexByBlock, blockId)) {
					final component:Array<String> = [];
					while (stack.length > 0) {
						final item = stack.pop();
						if (item == null)
							break;
						onStack.remove(item);
						component.push(item);
						if (item == blockId)
							break;
					}
					components.push(component);
				}
				if (frames.length > 0) {
					final parentId = frames[frames.length - 1].blockId;
					lowByBlock.set(parentId, minInt(requireInt(lowByBlock, parentId), requireInt(lowByBlock, blockId)));
				}
			}
		}
		return components;
	}

	static function setOf(values:Array<String>):Map<String, Bool> {
		final result:Map<String, Bool> = [];
		for (value in values)
			result.set(value, true);
		return result;
	}

	static function singleton(value:String):Map<String, Bool>
		return setOf([value]);

	static function copySet(source:Map<String, Bool>):Map<String, Bool>
		return [for (key in source.keys()) key => true];

	static function intersect(left:Map<String, Bool>, right:Map<String, Bool>):Map<String, Bool> {
		final result:Map<String, Bool> = [];
		for (key in left.keys())
			if (right.exists(key))
				result.set(key, true);
		return result;
	}

	static function sameSet(left:Map<String, Bool>, right:Map<String, Bool>):Bool {
		for (key in left.keys())
			if (!right.exists(key))
				return false;
		for (key in right.keys())
			if (!left.exists(key))
				return false;
		return true;
	}

	static function requireSet(index:Map<String, Map<String, Bool>>, key:String, label:String):Map<String, Bool> {
		final value = index.get(key);
		if (value == null)
			return fail('control-flow analysis lost $label set `$key`');
		return value;
	}

	static function requireInt(index:Map<String, Int>, key:String):Int {
		final value = index.get(key);
		if (value == null)
			return fail('control-flow analysis lost integer fact `$key`');
		return value;
	}

	static inline function minInt(left:Int, right:Int):Int
		return left < right ? left : right;

	static function fail<T>(detail:String):T
		throw new CBodyEmissionError(detail);
}

/**
	One block that the lazy normal-join ranking has reached from at least one start.

	It holds the block's score as far as the walks have gone: how many starts
	have reached it, and the largest and total distance from those starts.
	`pendingStarts` counts the walks that are still running and have not reached
	the block yet. While that count is above zero, a later step can still add a
	reach. When it falls to zero the block is *settled*: its score is final.

	This is a mutable class, not a `typedef` record, because each walk step
	updates the score in place. One object exists for each reached block, and
	it lives only for one `normalJoin` query.
**/
private class CBodyNormalJoinRankedBlock {
	public final blockId:String;

	/** Whether the block may become a join: it is reachable and the builder has not already planned it. */
	public final candidate:Bool;

	/** Whether the block ends in return, throw, or unreachable; such a block ranks after every other one. */
	public final abrupt:Bool;

	public var reachCount:Int = 0;
	public var maximumDistance:Int = 0;
	public var totalDistance:Int = 0;
	public var pendingStarts:Int;
	public var settled:Bool = false;

	public function new(blockId:String, candidate:Bool, abrupt:Bool, pendingStarts:Int) {
		this.blockId = blockId;
		this.candidate = candidate;
		this.abrupt = abrupt;
		this.pendingStarts = pendingStarts;
	}

	/** The largest reach count this block can still finish with. */
	public inline function reachBound():Int
		return reachCount + pendingStarts;
}

/**
	Hands out normal-join candidates best first, walking the graph only as far as it must.

	**What.** `next()` returns the same candidates, in the same order, as the
	earlier exhaustive search: run one breadth-first walk from every start to
	the end, score every reached block, sort, then try each block in turn. The
	score sorts by: not abrupt first, more starts reaching it, smaller largest
	distance, smaller total distance, then source block order.

	**Why.** The first candidate tried is often the join; on an early-return
	ladder every search proves its first one. The exhaustive search still
	walked the whole rest of the function for every branch, so a ladder with N
	blocks cost about N²/4 block visits. This ranking stops after one or two
	steps there.

	**How.** Each start keeps its own walk inside the allowed blocks minus the
	escape targets; a start outside that region has nothing to walk and is
	*exhausted* (finished) at once. One step advances one walk by one whole
	distance level. A block is settled when every walk has either reached it or
	finished, and a settled candidate waits in a heap ordered by the exact score.
	The best waiting candidate may be handed out only when no block that is not
	yet settled can still beat it:

	- Any such block can finish with at most `reachBound()` reaches. A block that
	  no walk has reached yet can finish with at most one reach per running
	  walk. So the candidate is safe when its reach count is larger than every
	  such bound.
	- When the reach counts tie, a running walk that has finished level `r` can
	  only add a distance of at least `r + 1`. So a tied block must finish with a
	  larger largest distance than the candidate when the candidate's largest
	  distance is at most the smallest finished level of the running walks.
	- An abrupt candidate ranks after every other kind, so it waits until every
	  walk has finished.

	These rules hold whichever walk is advanced next. The ranking advances the
	running walk whose current level holds the fewest blocks, so short walks,
	such as an arm that returns at once, finish first.

	A running count per reach bound gives the largest bound in time
	proportional to the number of starts. The alternative, scanning every open
	block before each hand-out, would bring back the square-shaped cost.
	Finishing one walk updates every open block once, so the block work is
	about (number of starts) × (blocks reached). Choosing the next walk and
	checking whether the top candidate may be handed out each cost time
	proportional to the number of starts S, once per advance, so a wide switch
	whose valid candidate comes late can cost about S × S × (walk depth). The
	early-return ladder has two starts and stays linear.
**/
private class CBodyNormalJoinRanking {
	final analysis:CBodyControlFlowAnalysis;
	final allowed:Map<String, Bool>;
	final escapeTargets:Map<String, Bool>;
	final unavailable:Map<String, Bool>;

	/** Exact distance from each start for every block its walk has reached so far. */
	final distancesByStart:Array<Map<String, Int>> = [];

	/** Blocks at the walk's current finished level; the next step expands them. */
	final frontierByStart:Array<Array<String>> = [];

	/** The largest distance whose blocks are all known for each start. */
	final finishedLevelByStart:Array<Int> = [];

	final exhaustedByStart:Array<Bool> = [];
	var runningStarts:Int = 0;
	final rankedById:Map<String, CBodyNormalJoinRankedBlock> = [];

	/** Reached blocks that may not be settled yet, in reach order; settled entries are dropped lazily. */
	var openBlocks:Array<CBodyNormalJoinRankedBlock> = [];

	/** For each reach bound, how many open, non-abrupt candidates have it. */
	final openCandidatesByBound:Array<Int> = [];

	/** Settled candidates as a binary min-heap ordered by `compare`. */
	final settledCandidates:Array<CBodyNormalJoinRankedBlock> = [];

	/** Blocks expanded by every walk step; the analysis adds this to its work report. */
	public var blockVisits(default, null):Int = 0;

	public function new(analysis:CBodyControlFlowAnalysis, starts:Array<String>, allowed:Map<String, Bool>, escapeTargets:Map<String, Bool>,
			unavailable:Map<String, Bool>) {
		this.analysis = analysis;
		this.allowed = allowed;
		this.escapeTargets = escapeTargets;
		this.unavailable = unavailable;
		for (_ in 0...starts.length + 1)
			openCandidatesByBound.push(0);
		for (start in starts) {
			final running = allowed.exists(start) && !escapeTargets.exists(start);
			distancesByStart.push([]);
			frontierByStart.push(running ? [start] : []);
			finishedLevelByStart.push(0);
			exhaustedByStart.push(!running);
			if (running)
				runningStarts++;
		}
		for (index => start in starts)
			if (!exhaustedByStart[index]) {
				distancesByStart[index].set(start, 0);
				reach(start, 0);
			}
	}

	/**
		Return the next candidate in exact score order, or null when none is left.

		The caller may stop after any candidate. Asking again after a failed
		proof continues the same walks, so no block is walked twice.
	**/
	public function next():Null<String> {
		while (true) {
			if (settledCandidates.length > 0 && canHandOut(settledCandidates[0]))
				return popSettledCandidate().blockId;
			if (runningStarts == 0)
				return null;
			advance();
		}
	}

	/**
		Report, for each start in order, whether it reaches `blockId`.

		The answer must be exact, so the walks advance until the block is settled
		or every walk has finished. A block that `next()` returned is already
		settled and needs no further walking.
	**/
	public function settledReachFacts(blockId:String):Array<Bool> {
		while (runningStarts > 0) {
			final block = rankedById.get(blockId);
			if (block != null && block.settled)
				break;
			advance();
		}
		return [for (distances in distancesByStart) distances.exists(blockId)];
	}

	/** Record a first reach of `blockId` by one running walk at `distance`. */
	function reach(blockId:String, distance:Int):Void {
		var block = rankedById.get(blockId);
		if (block == null) {
			// Only candidates need a score. Testing reachability matches the earlier
			// search, which scored only blocks listed in `orderedReachable`.
			final candidate = analysis.reachable.exists(blockId) && !unavailable.exists(blockId);
			final abrupt = candidate && CBodyControlFlowAnalysis.isAbruptTerminal(analysis.requireBlock(blockId));
			block = new CBodyNormalJoinRankedBlock(blockId, candidate, abrupt, runningStarts);
			rankedById.set(blockId, block);
			openBlocks.push(block);
			countOpen(block, 1);
		}
		// A reach moves one start from pending to reached, so the bound is unchanged.
		block.reachCount++;
		block.pendingStarts--;
		if (distance > block.maximumDistance)
			block.maximumDistance = distance;
		block.totalDistance += distance;
		if (block.pendingStarts == 0) {
			countOpen(block, -1);
			settle(block);
		}
	}

	/** Advance the running walk with the fewest blocks at its current level by one level. */
	function advance():Void {
		var chosen = -1;
		for (index in 0...frontierByStart.length)
			if (!exhaustedByStart[index] && (chosen == -1 || frontierByStart[index].length < frontierByStart[chosen].length))
				chosen = index;
		final level = finishedLevelByStart[chosen];
		final distances = distancesByStart[chosen];
		final nextFrontier:Array<String> = [];
		for (blockId in frontierByStart[chosen]) {
			blockVisits++;
			for (target in analysis.successors(blockId))
				if (allowed.exists(target) && !escapeTargets.exists(target) && !distances.exists(target)) {
					distances.set(target, level + 1);
					nextFrontier.push(target);
					reach(target, level + 1);
				}
		}
		finishedLevelByStart[chosen] = level + 1;
		frontierByStart[chosen] = nextFrontier;
		if (nextFrontier.length == 0)
			exhaust(chosen);
	}

	/** Mark one walk finished: every open block it never reached loses one possible reach. */
	function exhaust(startIndex:Int):Void {
		exhaustedByStart[startIndex] = true;
		runningStarts--;
		final distances = distancesByStart[startIndex];
		final stillOpen:Array<CBodyNormalJoinRankedBlock> = [];
		for (block in openBlocks) {
			if (block.settled)
				continue;
			if (!distances.exists(block.blockId)) {
				countOpen(block, -1);
				block.pendingStarts--;
				if (block.pendingStarts == 0) {
					settle(block);
					continue;
				}
				countOpen(block, 1);
			}
			stillOpen.push(block);
		}
		openBlocks = stillOpen;
	}

	function settle(block:CBodyNormalJoinRankedBlock):Void {
		block.settled = true;
		if (block.candidate)
			pushSettledCandidate(block);
	}

	/** Add or remove an open non-abrupt candidate from the count for its reach bound. */
	function countOpen(block:CBodyNormalJoinRankedBlock, delta:Int):Void {
		if (block.candidate && !block.abrupt)
			openCandidatesByBound[block.reachBound()] += delta;
	}

	/** Apply the hand-out rules from the class comment to the best settled candidate. */
	function canHandOut(best:CBodyNormalJoinRankedBlock):Bool {
		if (runningStarts == 0)
			return true;
		if (best.abrupt)
			return false;
		// Every open block's bound is at least the number of running walks, and
		// so is the bound of a block no walk has reached yet.
		var bound = runningStarts;
		var index = openCandidatesByBound.length - 1;
		while (index > bound) {
			if (openCandidatesByBound[index] > 0) {
				bound = index;
				break;
			}
			index--;
		}
		if (best.reachCount != bound)
			return best.reachCount > bound;
		var smallestFinishedLevel = -1;
		for (index in 0...finishedLevelByStart.length)
			if (!exhaustedByStart[index] && (smallestFinishedLevel == -1 || finishedLevelByStart[index] < smallestFinishedLevel))
				smallestFinishedLevel = finishedLevelByStart[index];
		return best.maximumDistance <= smallestFinishedLevel;
	}

	/** The exact score order of the earlier exhaustive sort; block order makes it total. */
	function compare(left:CBodyNormalJoinRankedBlock, right:CBodyNormalJoinRankedBlock):Int {
		if (left.abrupt != right.abrupt)
			return left.abrupt ? 1 : -1;
		if (left.reachCount != right.reachCount)
			return right.reachCount - left.reachCount;
		if (left.maximumDistance != right.maximumDistance)
			return left.maximumDistance - right.maximumDistance;
		if (left.totalDistance != right.totalDistance)
			return left.totalDistance - right.totalDistance;
		return analysis.compareBlockIds(left.blockId, right.blockId);
	}

	function pushSettledCandidate(block:CBodyNormalJoinRankedBlock):Void {
		final heap = settledCandidates;
		var index = heap.length;
		heap.push(block);
		while (index > 0) {
			final parent = (index - 1) >> 1;
			if (compare(heap[index], heap[parent]) >= 0)
				break;
			final swap = heap[parent];
			heap[parent] = heap[index];
			heap[index] = swap;
			index = parent;
		}
	}

	function popSettledCandidate():CBodyNormalJoinRankedBlock {
		final heap = settledCandidates;
		final best = heap[0];
		final last = heap.pop();
		if (last == null || heap.length == 0)
			return best;
		heap[0] = last;
		var index = 0;
		while (true) {
			final left = index * 2 + 1;
			if (left >= heap.length)
				break;
			final right = left + 1;
			final child = right < heap.length && compare(heap[right], heap[left]) < 0 ? right : left;
			if (compare(heap[child], heap[index]) >= 0)
				break;
			final swap = heap[child];
			heap[child] = heap[index];
			heap[index] = swap;
			index = child;
		}
		return best;
	}
}

/**
	Pure facts about one allowed region, kept for every proof that uses it.

	A region is the block set a proof may use: the whole function
	(`CBodyControlFlowAnalysis.reachable`) or one loop's frozen node set. Each
	fact below depends only on the region and on the function's fixed graph,
	so it is computed once and reused. This is a mutable class, not a record,
	because the facts fill in lazily. Its owner keeps it as long as the
	analysis lives; see `CBodyControlFlowAnalysis.regionFacts`.
**/
private class CBodyRegionFacts {
	public final allowed:Map<String, Bool>;

	/** Blocks whose every path ends in return, throw, or unreachable; null until first needed. */
	public var abruptCompletion:Null<Map<String, Bool>> = null;

	/** One continuation index per escape set, keyed by the escape ids. */
	public final continuationIndexByEscapes:Map<String, CBodyContinuationIndex> = [];

	/** Whether each loop template checked so far lies wholly in the region, by template index. */
	public final templateAdmission:Map<Int, Bool> = [];

	public function new(allowed:Map<String, Bool>) {
		this.allowed = allowed;
	}
}

/**
	The component order that answers most continuation questions at once.

	The *continuation* of a candidate block is the candidate plus every block
	it reaches while staying in the region and away from the escape targets.
	Call that graph G'. This index stores G''s strongly connected components
	(groups of blocks that all reach one another) by their Tarjan emission
	number, and for each component its `low`: the smallest emission number
	it reaches, itself included.

	Tarjan's algorithm emits a component only after every component it
	reaches. So if a block p reaches a block q in another component, then p's
	number is larger than q's and p's `low` is at most q's. A question that
	breaks either rule has the answer "no" without a walk. On an early-return
	ladder, "does the next check reach this check's return?" always breaks one
	of them, whichever arm the walk visited first.

	The earlier design walked each candidate's whole continuation for every
	proof. Another exact choice is a transitive-closure table: one bit set per
	block holding everything it reaches. That table costs about N² bits to
	build for N blocks, while this index costs one Tarjan walk, and together
	with the lazy walk in `CBodyContinuation` it answers the questions the
	order cannot settle in at most one continuation walk per proof.

	The index is immutable and lives as long as its `CBodyRegionFacts`.
**/
private class CBodyContinuationIndex {
	/** Emission number of the component that holds each block of G'; absent means not in G'. */
	public final componentByBlock:Map<String, Int>;

	public final lowByComponent:Array<Int>;

	public function new(componentByBlock:Map<String, Int>, lowByComponent:Array<Int>) {
		this.componentByBlock = componentByBlock;
		this.lowByComponent = lowByComponent;
	}
}

/**
	Answers "is this block in the candidate's continuation?" for one proof.

	**What.** `contains(q)` is true exactly when `q` is the candidate or the
	candidate reaches `q` through blocks of the region that are not escape
	targets. That is the set the earlier proof built in full for every
	candidate, by one walk over the whole continuation.

	**Why.** That walk was the last part of the proof that grew with the size
	of the function. An early-return ladder with N blocks made about N/2
	proofs, each walking the rest of the ladder: about N²/4 block visits.

	**How.** `CBodyContinuationIndex` answers "yes" when both blocks share a
	component and "no" when the component order rules `q` out. Otherwise one
	breadth-first walk from the candidate runs only through blocks whose
	component number is at least the smallest one asked about so far, because
	only such blocks can reach the block asked about. A block with a smaller
	number is reached but put aside in a heap. A later question about a
	smaller number takes those blocks back, so the walk resumes and never
	expands a block twice; every block it reaches is remembered as a "yes".
	A proof's walk therefore costs at most one walk over the continuation, as
	before, and usually nothing.
**/
private class CBodyContinuation {
	final analysis:CBodyControlFlowAnalysis;
	final index:CBodyContinuationIndex;
	final candidate:String;
	final candidateComponent:Int;
	final reached:Map<String, Bool> = [];
	final frontier:Array<String> = [];
	var frontierIndex:Int = 0;

	/**
		Reached blocks that the walk has not expanded, as a binary max-heap.

		`parkedComponents[i]` is the component number of `parkedBlocks[i]` and
		is the heap's sort key; the two arrays always move together. Parallel
		arrays avoid one small object per parked block.
	**/
	final parkedBlocks:Array<String> = [];

	final parkedComponents:Array<Int> = [];

	/** Blocks whose component number is at least this bound may be expanded. */
	var bound:Int;

	public var queries(default, null):Int = 0;
	public var searchVisits(default, null):Int = 0;

	/** Whether any question needed the walk. */
	public var searched(default, null):Bool = false;

	public function new(analysis:CBodyControlFlowAnalysis, index:CBodyContinuationIndex, candidate:String) {
		this.analysis = analysis;
		this.index = index;
		this.candidate = candidate;
		final component = index.componentByBlock.get(candidate);
		if (component == null)
			throw new CBodyEmissionError("continuation candidate `" + candidate + "` in `" + analysis.fn.id + "` is outside its region or is an escape target");
		candidateComponent = component;
		bound = component;
	}

	public function contains(blockId:String):Bool {
		queries++;
		if (blockId == candidate)
			return true;
		final component = index.componentByBlock.get(blockId);
		if (component == null)
			return false;
		if (component == candidateComponent)
			return true;
		if (component > candidateComponent || index.lowByComponent[candidateComponent] > index.lowByComponent[component])
			return false;
		if (reached.exists(blockId))
			return true;
		if (!searched) {
			searched = true;
			reached.set(candidate, true);
			frontier.push(candidate);
		}
		if (component < bound) {
			bound = component;
			while (parkedBlocks.length > 0 && parkedComponents[0] >= bound)
				frontier.push(popParked());
		}
		while (frontierIndex < frontier.length) {
			final current = frontier[frontierIndex++];
			searchVisits++;
			for (target in analysis.successors(current)) {
				if (reached.exists(target))
					continue;
				final targetComponent = index.componentByBlock.get(target);
				if (targetComponent == null)
					continue;
				reached.set(target, true);
				if (targetComponent < bound)
					park(target, targetComponent);
				else
					frontier.push(target);
			}
			if (reached.exists(blockId))
				return true;
		}
		return false;
	}

	function park(blockId:String, component:Int):Void {
		var position = parkedBlocks.length;
		parkedBlocks.push(blockId);
		parkedComponents.push(component);
		while (position > 0) {
			final parent = (position - 1) >> 1;
			if (parkedComponents[parent] >= component)
				break;
			parkedBlocks[position] = parkedBlocks[parent];
			parkedComponents[position] = parkedComponents[parent];
			position = parent;
		}
		parkedBlocks[position] = blockId;
		parkedComponents[position] = component;
	}

	function popParked():String {
		final top = parkedBlocks[0];
		final lastBlock = parkedBlocks.pop();
		final lastComponent = parkedComponents.pop();
		final size = parkedBlocks.length;
		if (size == 0 || lastBlock == null || lastComponent == null)
			return top;
		var position = 0;
		while (true) {
			final left = position * 2 + 1;
			if (left >= size)
				break;
			final right = left + 1;
			final child = right < size && parkedComponents[right] > parkedComponents[left] ? right : left;
			if (parkedComponents[child] <= lastComponent)
				break;
			parkedBlocks[position] = parkedBlocks[child];
			parkedComponents[position] = parkedComponents[child];
			position = child;
		}
		parkedBlocks[position] = lastBlock;
		parkedComponents[position] = lastComponent;
		return top;
	}
}

/**
	For each block, the other blocks that name a local it declares.

	Most locals are declared and used in one block, so most blocks have no entry.
	A block counts as a user when an instruction, a branch, or a cleanup step on
	one of its exits names the local, because C prints that name in the block.

	The table is built from one walk over the function, and only for a function
	whose join proof has code inside an arm. It is a class with the one question a
	proof asks, not a pair of public maps, so a proof cannot change the shared
	answer.
**/
private class CBodyLocalScopes {
	static final NONE:Array<String> = [];

	final readersByDeclaringBlock:Map<String, Array<String>> = [];

	public function new(fn:HxcIRFunction) {
		final declaringBlocks:Map<String, Array<String>> = [];
		final users = new CBodyLocalUsers(fn);
		final site = new HxcIRTraversalSite(null, fn.id, null, fn.source);
		for (block in fn.blocks) {
			for (instruction in block.instructions) {
				final localId = declaredLocal(instruction.kind);
				if (localId != null)
					addOnce(declaringBlocks, localId, block.id);
			}
			users.blockId = block.id;
			walkBlock(block, site, users);
		}
		for (local in fn.locals) {
			final declaring = declaringBlocks.get(local.id);
			final userBlocks = users.blocksByLocal.get(local.id);
			if (declaring == null || userBlocks == null)
				continue;
			if (userBlocks.length < 2)
				continue;
			for (owner in declaring)
				for (user in userBlocks)
					if (user != owner)
						addOnce(readersByDeclaringBlock, owner, user);
		}
	}

	/** Every other block that names a local declared in `blockId`, in block order for each local. */
	public function blocksReadingLocalsOf(blockId:String):Array<String> {
		final readers = readersByDeclaringBlock.get(blockId);
		return readers == null ? NONE : readers;
	}

	/** The local whose C declaration the emitter prints at this instruction. */
	static function declaredLocal(kind:HxcIRInstructionKind):Null<String>
		return switch kind {
			case IRIODeclareUninitialized(IRPLocal(localId)) | IRIODeclareManagedCarrier(IRPLocal(localId), _) |
				IRIODefaultInitialize(IRPLocal(localId), IRISUninitialized, _) | IRIOInitialize(IRPLocal(localId), _, IRISUninitialized, _) |
				IRIOInitializeFixedArray(IRPLocal(localId), _, IRISUninitialized, _) | IRIOZeroInitializeFixedArray(IRPLocal(localId), IRISUninitialized, _) |
				IRIOInitializeSpan(IRPLocal(localId), _, IRISUninitialized, _):
				localId;
			case _: null;
		};

	static function addOnce(index:Map<String, Array<String>>, key:String, blockId:String):Void {
		var blocks = index.get(key);
		if (blocks == null) {
			blocks = [];
			index.set(key, blocks);
		}
		if (blocks.indexOf(blockId) == -1)
			blocks.push(blockId);
	}
}

/**
	Collects, for each local, the blocks whose C names it.

	`CBodyLocalScopes` sets `blockId` before it walks each block. A cleanup step
	names an action by ID, so the constructor first resolves each action to the
	locals in its place.
**/
private class CBodyLocalUsers extends HxcIRTraversalVisitor {
	public final blocksByLocal:Map<String, Array<String>> = [];
	public var blockId:String = "";

	final localsByCleanupAction:Map<String, String> = [];

	public function new(fn:HxcIRFunction) {
		super();
		for (region in fn.cleanupRegions)
			for (action in region.actions)
				switch action.kind {
					case IRCADestroy(place, _, _) | IRCARelease(place, _) | IRCADeallocate(place, _):
						final localId = rootLocal(place);
						if (localId != null)
							localsByCleanupAction.set(actionKey(region.id, action.id), localId);
					case IRCAFinally(_):
				}
	}

	override public function onPlace(place:HxcIRPlace, site:HxcIRTraversalSite):Void {
		switch place {
			case IRPLocal(localId):
				addUse(localId);
			case _:
		}
	}

	override public function onCleanupStep(step:HxcIRCleanupStep, site:HxcIRTraversalSite):Void {
		final localId = localsByCleanupAction.get(actionKey(step.regionId, step.actionId));
		if (localId != null)
			addUse(localId);
	}

	function addUse(localId:String):Void {
		var blocks = blocksByLocal.get(localId);
		if (blocks == null) {
			blocks = [];
			blocksByLocal.set(localId, blocks);
		}
		// Blocks are walked one after another, so a repeated use is always the last entry.
		if (blocks.length == 0 || blocks[blocks.length - 1] != blockId)
			blocks.push(blockId);
	}

	/** The length prefix keeps two different region and action pairs from sharing one key. */
	static function actionKey(regionId:String, actionId:String):String
		return regionId.length + ":" + regionId + actionId;

	static function rootLocal(place:HxcIRPlace):Null<String>
		return switch place {
			case IRPLocal(localId): localId;
			case IRPField(base, _) | IRPIndex(base, _): rootLocal(base);
			case IRPGlobal(_) | IRPDereference(_): null;
		};
}

/**
	One suspended block in the iterative strongly-connected-component walk.

	It records what a recursive call would keep on the interpreter stack: the
	block, its successors in edge order, and the index of the next successor to
	visit. `backwardAnalysisOrder` uses an inferred `{id, next}` record for its
	frames instead. That record leaves every field writable. This class keeps
	`blockId` and `targets` final and starts the `nextTarget` cursor at 0 in its
	constructor, and it gives the frame a named type. A frame lives only during
	one `stronglyConnectedComponents` call.
**/
private class CBodyComponentFrame {
	public final blockId:String;
	public final targets:Array<String>;
	public var nextTarget:Int = 0;

	public function new(blockId:String, targets:Array<String>) {
		this.blockId = blockId;
		this.targets = targets;
	}
}
