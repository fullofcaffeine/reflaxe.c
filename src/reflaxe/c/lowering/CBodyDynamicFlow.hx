package reflaxe.c.lowering;

#if (macro || reflaxe_runtime)
import haxe.macro.Context;
import haxe.macro.Type;
import haxe.macro.TypedExprTools;
import reflaxe.c.CPhaseTiming;

/** One value that can reach a read; `value` is `null` when it comes from elsewhere. */
typedef CBodyDynamicDefinition = {
	final id:Int;
	final value:Null<TypedExpr>;
}

/** One `case` of a typed Haxe `switch`. */
typedef CBodyDynamicSwitchArm = {
	final values:Array<TypedExpr>;
	final expr:TypedExpr;
}

/**
	The visible assignments of each local, by compiler variable ID.

	A missing local has only its value from outside the function, for example a
	parameter. The state itself is `null` where control cannot arrive.
**/
private typedef FlowState = Map<Int, Array<Int>>;

/** The states after a condition: one for each answer, `null` for an impossible one. */
private typedef ConditionStates = {
	final yes:Null<FlowState>;
	final no:Null<FlowState>;
}

/** What one source read can see. Unrolled loops make several reads at one position. */
private typedef FlowRead = {
	final read:TypedExpr;
	var ids:Array<Int>;
}

/** Paths that leave one loop early and continue somewhere else. */
private typedef LoopExits = {
	var breaks:Null<FlowState>;
	var continues:Null<FlowState>;
}

/**
	Finds which assignments can supply the value of each Dynamic local read.

	Generated C must know the exact type behind `d.v` before it can read a field.
	After a branch or loop, the last assignment in source order is not always the
	one that ran. This module walks a function in execution order, keeps the
	assignments that can still be visible, and joins them where paths meet. It
	knows nothing about C types: `CBodyLowering` turns each assigned expression
	into a type and rejects the uses that stay ambiguous.

	The answer may list an assignment that cannot reach the read, but it never
	leaves out one that can.

	A class keeps the growing tables of one function body together while the walk
	runs. After the constructor returns, callers only ask `reaching`.
**/
class CBodyDynamicFlow {
	/** The value that a parameter or catch variable has when it comes into scope. */
	static inline final OUTSIDE = 0;

	final isDynamic:Type->Bool;
	final coversEveryValue:(subject:TypedExpr, cases:Array<CBodyDynamicSwitchArm>) -> Bool;
	final definitions:Array<CBodyDynamicDefinition> = [{id: OUTSIDE, value: null}];
	final definitionByPosition:Map<String, Int> = [];
	final reads:Map<String, Array<FlowRead>> = [];
	final loops:Array<LoopExits> = [];

	/** Locals that a nested function uses, with every assignment in this body. */
	final sharedWithClosures:FlowState = new FlowState();

	/**
		Walk one function body.

		`coversEveryValue` answers for a `switch` without a default. When its cases
		cover every enum value, no path goes around them.
	**/
	public function new(body:TypedExpr, isDynamic:Type->Bool, coversEveryValue:(subject:TypedExpr, cases:Array<CBodyDynamicSwitchArm>) -> Bool) {
		this.isDynamic = isDynamic;
		this.coversEveryValue = coversEveryValue;
		CPhaseTiming.recordBodyWalk();
		collectClosureUses(body);
		CPhaseTiming.recordBodyWalk();
		visit(body, new FlowState());
	}

	/** List every value that this read of a Dynamic local can see. */
	public function reaching(read:TypedExpr, variable:TVar):Array<CBodyDynamicDefinition> {
		var ids:Array<Int> = [];
		for (candidate in reads.get(key(variable.id, read)) ?? []) {
			if (candidate.read == read)
				return candidate.ids.map(id -> definitions[id]);
			ids = union(ids, candidate.ids);
		}
		// A copied expression is not the same object. Every read at its position
		// together is still a safe answer.
		return ids.length == 0 ? [definitions[OUTSIDE]] : ids.map(id -> definitions[id]);
	}

	/**
		A nested function can run at any later time, so order says nothing about a
		local that it takes from outside. Every read of such a local sees every
		assignment.
	**/
	function collectClosureUses(body:TypedExpr):Void {
		final writes:FlowState = [];
		final declaredDepths:Map<Int, Int> = [];
		final captured:Map<Int, Bool> = [];
		function collect(expression:TypedExpr, depth:Int):Void {
			CPhaseTiming.recordNodeVisit();
			var childDepth = depth;
			switch expression.expr {
				case TVar(variable, value) if (isDynamic(variable.t)):
					declaredDepths.set(variable.id, depth);
					if (value != null)
						include(writes, variable.id, define(variable.id, expression, value));
				case TBinop(OpAssign, left, right):
					final variable = assignedLocal(left);
					if (variable != null)
						include(writes, variable.id, define(variable.id, expression, right));
				case TBinop(OpAssignOp(_), target, _) | TUnop(OpIncrement | OpDecrement, _, target):
					final variable = assignedLocal(target);
					if (variable != null)
						include(writes, variable.id, OUTSIDE);
				case TLocal(variable) if (isDynamic(variable.t)):
					final declared = declaredDepths.get(variable.id);
					if (declared == null)
						include(writes, variable.id, OUTSIDE);
					if (depth > (declared ?? 0))
						captured.set(variable.id, true);
				case TFunction(fn):
					childDepth = depth + 1;
					for (argument in fn.args)
						declareOutside(argument.v, childDepth, writes, declaredDepths);
				case TFor(variable, _, _):
					declareOutside(variable, depth, writes, declaredDepths);
				case TTry(_, catches):
					for (handler in catches)
						declareOutside(handler.v, depth, writes, declaredDepths);
				case _:
			}
			TypedExprTools.iter(expression, child -> collect(child, childDepth));
		}
		collect(body, 0);
		for (id in captured.keys())
			sharedWithClosures.set(id, visible(writes, id));
	}

	/** Register a variable whose first value does not come from an assignment. */
	function declareOutside(variable:TVar, depth:Int, writes:FlowState, depths:Map<Int, Int>):Void {
		if (isDynamic(variable.t)) {
			depths.set(variable.id, depth);
			include(writes, variable.id, OUTSIDE);
		}
	}

	/**
		Walk one expression in execution order.

		The result is the state after it, or `null` when it never completes, as
		after `return`.
	**/
	function visit(expression:Null<TypedExpr>, before:Null<FlowState>):Null<FlowState> {
		if (expression == null || before == null)
			return before;
		CPhaseTiming.recordNodeVisit();
		return switch expression.expr {
			case TLocal(variable):
				if (isDynamic(variable.t))
					recordRead(variable, expression, before);
				before;
			case TVar(variable, value): final after = visit(value, before); // A local without a value cannot be read before an assignment.
				after == null || !isDynamic(variable.t) ? after : assign(after, variable.id, value == null ? [] : [define(variable.id, expression, value)]);
			case TBinop(OpAssign, left, right): final variable = assignedLocal(left); final after = visit(right,
					variable == null ? visit(left,
						before) : before); after == null || variable == null ? after : assign(after, variable.id, [define(variable.id, expression, right)]);
			case TBinop(OpAssignOp(_), left, right): final variable = assignedLocal(left); final after = visit(right,
					visit(left, before)); after == null || variable == null ? after : assign(after, variable.id, [OUTSIDE]);
			case TUnop(OpIncrement | OpDecrement, _, target): final variable = assignedLocal(target); final after = visit(target,
					before); after == null || variable == null ? after : assign(after, variable.id, [OUTSIDE]);
			case TBinop(OpBoolAnd | OpBoolOr, _, _) | TUnop(OpNot, _, _):
				final answers = visitCondition(expression, before);
				join(answers.yes, answers.no);
			case TIf(condition, yes, no):
				final answers = visitCondition(condition, before);
				join(visit(yes, answers.yes), visit(no, answers.no));
			case TWhile(condition, body, true):
				visitLoop(before, (entry, loop) -> {
					final answers = visitCondition(condition, entry);
					final completed = visit(body, answers.yes);
					{again: join(completed, loop.continues), done: answers.no};
				});
			case TWhile(condition, body, false):
				visitLoop(before, (entry, loop) -> {
					final completed = visit(body, entry);
					final answers = visitCondition(condition, join(completed, loop.continues));
					{again: answers.yes, done: answers.no};
				});
			case TFor(variable, iterator, body):
				visitLoop(visit(iterator, before), (entry, loop) -> {
					final completed = visit(body, assign(entry, variable.id, [OUTSIDE]));
					{again: join(completed, loop.continues), done: entry};
				});
			case TSwitch(subject, cases, otherwise):
				final chosen = visit(subject, before);
				var result:Null<FlowState> = otherwise != null ? visit(otherwise, chosen) : coversEveryValue(subject, cases) ? null : chosen;
				for (branch in cases) {
					for (value in branch.values)
						visit(value, chosen);
					result = join(result, visit(branch.expr, chosen));
				}
				result;
			case TTry(body, catches):
				var result = visit(body, before);
				// Any call in the body can throw, before or after each assignment.
				final interrupted = withAllWrites(body, before);
				for (handler in catches)
					result = join(result, visit(handler.expr, assign(interrupted, handler.v.id, [OUTSIDE])));
				result;
			case TReturn(value):
				visit(value, before);
				null;
			case TThrow(value):
				visit(value, before);
				null;
			case TBreak:
				final loop = loops[loops.length - 1];
				if (loop != null)
					loop.breaks = join(loop.breaks, before);
				null;
			case TContinue:
				final loop = loops[loops.length - 1];
				if (loop != null)
					loop.continues = join(loop.continues, before);
				null;
			case TFunction(fn):
				visitNestedFunction(fn, before);
				before;
			case _:
				var state:Null<FlowState> = before;
				TypedExprTools.iter(expression, child -> state = visit(child, state));
				state;
		};
	}

	/**
		Walk a condition and keep the state for each answer.

		In `c && (d = value) != null`, the assignment has always run when the answer
		is true. `while (true)` has no path for a false answer. When Haxe first
		stores an answer in a Bool local, this link is lost and both paths join.
	**/
	function visitCondition(condition:TypedExpr, before:Null<FlowState>):ConditionStates
		return switch condition.expr {
			case TParenthesis(inner) | TMeta(_, inner): visitCondition(inner, before);
			case TConst(TBool(answer)): {yes: answer ? before : null, no: answer ? null : before};
			case TUnop(OpNot, _, inner):
				final answers = visitCondition(inner, before);
				{yes: answers.no, no: answers.yes};
			case TBinop(OpBoolAnd, left, right):
				final first = visitCondition(left, before);
				final second = visitCondition(right, first.yes);
				{yes: second.yes, no: join(first.no, second.no)};
			case TBinop(OpBoolOr, left, right):
				final first = visitCondition(left, before);
				final second = visitCondition(right, first.no);
				{yes: join(first.yes, second.yes), no: second.no};
			case _:
				final after = visit(condition, before);
				{yes: after, no: after};
		};

	/**
		Repeat a loop until its first state stops growing.

		Each pass adds the assignments that the previous pass carried back to the
		start. States only grow and the function has a fixed number of
		assignments, so this ends.
	**/
	function visitLoop(before:Null<FlowState>, pass:(entry:FlowState, loop:LoopExits) -> {again: Null<FlowState>, done: Null<FlowState>}):Null<FlowState> {
		if (before == null)
			return null;
		var entry:FlowState = before;
		while (true) {
			final loop:LoopExits = {breaks: null, continues: null};
			loops.push(loop);
			final result = pass(entry, loop);
			loops.pop();
			final next = join(entry, result.again) ?? entry;
			if (sameState(entry, next))
				return join(result.done, loop.breaks);
			entry = next;
		}
	}

	/** A nested function has its own loops, so a `break` in it cannot leave ours. */
	function visitNestedFunction(fn:TFunc, before:FlowState):Void {
		final outer = loops.splice(0, loops.length);
		visit(fn.expr, before);
		for (loop in outer)
			loops.push(loop);
	}

	/** Add every assignment inside `body` to the state from before it. */
	function withAllWrites(body:TypedExpr, before:FlowState):FlowState {
		final result = before.copy();
		function collect(expression:TypedExpr):Void {
			CPhaseTiming.recordNodeVisit();
			switch expression.expr {
				case TBinop(OpAssign, left, right):
					final variable = assignedLocal(left);
					if (variable != null)
						include(result, variable.id, define(variable.id, expression, right));
				case TBinop(OpAssignOp(_), target, _) | TUnop(OpIncrement | OpDecrement, _, target):
					final variable = assignedLocal(target);
					if (variable != null)
						include(result, variable.id, OUTSIDE);
				case _:
			}
			TypedExprTools.iter(expression, collect);
		}
		collect(body);
		return result;
	}

	/** Join every visit to one read; loops and inlined copies can visit it again. */
	function recordRead(variable:TVar, read:TypedExpr, state:FlowState):Void {
		final readKey = key(variable.id, read);
		final ids = sharedWithClosures.get(variable.id) ?? visible(state, variable.id);
		final known = reads.get(readKey) ?? [];
		reads.set(readKey, known);
		for (candidate in known)
			if (candidate.read == read) {
				candidate.ids = union(candidate.ids, ids);
				return;
			}
		known.push({read: read, ids: ids});
	}

	/** Give one source assignment the same number on every visit. */
	function define(variableId:Int, assignment:TypedExpr, value:TypedExpr):Int {
		final positionKey = key(variableId, assignment);
		final existing = definitionByPosition.get(positionKey);
		// Two assignments can share a position after inlining. Keep both values.
		if (existing != null) {
			for (id in existing...definitions.length)
				if (definitions[id].value == value)
					return id;
		} else
			definitionByPosition.set(positionKey, definitions.length);
		definitions.push({id: definitions.length, value: value});
		return definitions.length - 1;
	}

	function assignedLocal(target:TypedExpr):Null<TVar>
		return switch target.expr {
			case TLocal(variable) if (isDynamic(variable.t)): variable;
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, null): assignedLocal(inner);
			case _: null;
		};

	static function assign(state:FlowState, variableId:Int, ids:Array<Int>):FlowState {
		final result = state.copy();
		result.set(variableId, ids);
		return result;
	}

	static function include(state:FlowState, variableId:Int, id:Int):Void
		state.set(variableId, union(state.get(variableId) ?? [], [id]));

	static function visible(state:FlowState, variableId:Int):Array<Int>
		return state.get(variableId) ?? [OUTSIDE];

	static function join(left:Null<FlowState>, right:Null<FlowState>):Null<FlowState> {
		if (left == null)
			return right;
		if (right == null || left == right)
			return left;
		final result:FlowState = [];
		for (id in left.keys())
			result.set(id, union(visible(left, id), visible(right, id)));
		for (id in right.keys())
			if (!left.exists(id))
				result.set(id, union([OUTSIDE], visible(right, id)));
		return result;
	}

	static function union(left:Array<Int>, right:Array<Int>):Array<Int> {
		final result = left.copy();
		for (id in right)
			if (!result.contains(id))
				result.push(id);
		result.sort((a, b) -> a - b);
		return result;
	}

	static function sameState(left:Null<FlowState>, right:Null<FlowState>):Bool {
		if (left == right)
			return true;
		if (left == null || right == null)
			return false;
		for (id in right.keys()) {
			final before = left.get(id);
			if (before == null || before.length != visible(right, id).length)
				return false;
		}
		return true;
	}

	static function key(variableId:Int, expression:TypedExpr):String {
		final position = Context.getPosInfos(expression.pos);
		return "" + variableId + ":" + position.min + ":" + position.max;
	}
}
#end
