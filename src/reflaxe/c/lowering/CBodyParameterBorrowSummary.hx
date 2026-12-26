package reflaxe.c.lowering;

#if (macro || reflaxe_runtime)
import haxe.ds.IntMap;
import haxe.macro.Expr;
import haxe.macro.Type;
import haxe.macro.TypeTools;
import haxe.macro.TypedExprTools;
import reflaxe.c.CPhaseTiming;

/**
	How a summary treats a local that is initialized from a parameter.

	An enum rather than a Boolean so each call site names the contract it
	relies on. Revisit if a third alias policy (for example mutable aliases
	with tracked replacements) is added.
**/
enum CBodyBorrowSummaryMode {
	/**
		Any local initialized from a parameter counts as an escape. Constructors
		use this: their forwarding is not refined, so an alias passed to a
		retaining helper would go unseen.
	**/
	Conservative;

	/**
		An immutable local alias (see `collectParameterAliases`) names the
		caller's object like the parameter itself, so only the alias's own
		escaping uses count. Only ordinary functions use this, because the
		forwarding refiner also follows their aliases.
	**/
	LocalAliases;
}

/**
	The immutable local aliases of a body's parameters.

	A plain record: one request-local analysis result that the summary and the
	forwarding refiner read, never change, and drop after the request.
**/
typedef CBodyParameterAliases = {
	/** Alias local compiler ID -> the parameter compiler ID it names. */
	final roots:IntMap<Int>;

	/**
		Parameters with a candidate alias that was later replaced or captured.
		Such a parameter must stay owning: today's lowering cannot keep a
		replaced or captured local tied to the caller's object.
	**/
	final rejectedRoots:IntMap<Bool>;

	/** Structural nodes visited to find the aliases. */
	final visits:Int;
}

/**
	Summarize which parameter references leave one already-typed function body.

	Signature preparation asks the same question for several parameters. This
	request-local holder builds one answer on its first eligible query, rather
	than traversing the body once per parameter. It never forces a lazy type or
	a declaration, emits diagnostics, or retains compiler objects across
	requests; the alias rule only follows typedefs, `Null<T>`, and resolved type
	variables to compare local class types.

	In `LocalAliases` mode, a local that only renames a parameter for the whole
	call is not an escape by itself. For example, in

	```haxe
	static function read(value:Null<Cell>):Int {
		var selected = value; // an immutable alias: never replaced or captured
		return selected.left + selected.right;
	}
	```

	`value` can still be borrowed, so a caller may pass `new Cell(19, 23)` built
	in its own automatic storage. Returning, storing, throwing, constructing
	with, or capturing `selected` escapes `value` exactly as using `value`
	would; replacing `selected` (even with `null`) keeps `value` owning.
**/
class CBodyParameterBorrowSummary {
	final functionValue:TFunc;
	final mode:CBodyBorrowSummaryMode;
	var summary:Null<{escaped:IntMap<Bool>, visits:Int}>;

	/** Retain the current typed body without examining its arguments or expressions. */
	public function new(functionValue:TFunc, mode:CBodyBorrowSummaryMode = Conservative) {
		this.functionValue = functionValue;
		this.mode = mode;
		this.summary = null;
	}

	/**
		Find the locals that only rename a parameter for the whole call.

		A local is an immutable alias when its declaration is initialized with a
		parameter or another immutable alias (parentheses and metadata are
		transparent; a cast or a conditional is not), both have the same
		concrete, non-generic class type (`Null<T>` and `T` count as the same),
		and the typed body never assigns, increments, or decrements that local,
		nor reads it inside a nested function. Changing a field of the object
		through the alias does not replace the alias, so it stays an alias.

		The class-type condition keeps the rule inside what the lowering can
		represent today: a local initialized from a borrowed class parameter
		becomes a borrowed class pointer. Interface and record parameters, and a
		class parameter copied into a local of an interface or superclass type,
		are not aliases, so their parameter keeps the conservative rule (and
		stays owning).

		Exact compiler variable IDs decide identity, so shadowed names cannot be
		confused. One walk over the body; only typedefs, `Null`, and resolved
		type variables are followed (never a lazy type), and nothing is retained
		after the call. The summary and the forwarding refiner compute this from
		the same body and parameter IDs. If they ever disagreed, a forwarded
		alias the refiner missed would still be rejected by call lowering, which
		checks every borrowed argument against its target's contract.
	**/
	public static function collectParameterAliases(body:TypedExpr, parameterIds:Array<Int>):CBodyParameterAliases {
		final parameters = new IntMap<Bool>();
		for (id in parameterIds)
			parameters.set(id, true);
		final candidates = new IntMap<Int>();
		final order:Array<Int> = [];
		final replaced = new IntMap<Bool>();
		final captured = new IntMap<Bool>();
		function source(expression:TypedExpr):Null<TVar> {
			return switch expression.expr {
				case TLocal(variable): parameters.exists(variable.id) || candidates.exists(variable.id) ? variable : null;
				case TParenthesis(inner) | TMeta(_, inner): source(inner);
				case _: null;
			};
		}
		function markReplaced(target:TypedExpr):Void {
			switch target.expr {
				case TLocal(variable):
					replaced.set(variable.id, true);
				case TParenthesis(inner) | TMeta(_, inner):
					markReplaced(inner);
				case _:
			}
		}
		var visits = 0;
		function visit(expression:TypedExpr, insideClosure:Bool):Void {
			visits++;
			CPhaseTiming.recordNodeVisit();
			switch expression.expr {
				case TVar(variable, initializer):
					if (initializer != null) {
						visit(initializer, insideClosure);
						final from = source(initializer);
						final fromClass = from == null ? null : concreteClassKey(from.t);
						final root = from == null ? null : parameters.exists(from.id) ? from.id : candidates.get(from.id);
						if (root != null && fromClass != null && concreteClassKey(variable.t) == fromClass) {
							candidates.set(variable.id, root);
							order.push(variable.id);
							if (variable.capture)
								captured.set(variable.id, true);
						}
					}
				case TLocal(variable):
					if (insideClosure)
						captured.set(variable.id, true);
				case TBinop(OpAssign | OpAssignOp(_), left, right):
					markReplaced(left);
					visit(left, insideClosure);
					visit(right, insideClosure);
				case TUnop(OpIncrement | OpDecrement, _, operand):
					markReplaced(operand);
					visit(operand, insideClosure);
				case TFunction(nested):
					visit(nested.expr, true);
				case _:
					TypedExprTools.iter(expression, child -> visit(child, insideClosure));
			}
		}
		CPhaseTiming.recordBodyWalk();
		visit(body, false);
		final roots = new IntMap<Int>();
		final rejectedRoots = new IntMap<Bool>();
		for (id in order) {
			final root = candidates.get(id);
			if (root == null)
				continue;
			if (replaced.exists(id) || captured.exists(id))
				rejectedRoots.set(root, true);
			else
				roots.set(id, root);
		}
		return {roots: roots, rejectedRoots: rejectedRoots, visits: visits};
	}

	/**
		The path of a concrete, non-generic class type, or `null` for anything
		else (interfaces, type parameters, generic classes, abstracts other than
		`Null`, functions, anonymous records, unresolved or lazy types).
	**/
	static function concreteClassKey(type:Type):Null<String> {
		var current = type;
		while (true) {
			switch current {
				case TMono(reference):
					final resolved = reference.get();
					if (resolved == null)
						return null;
					current = resolved;
				case TType(_, _):
					current = TypeTools.follow(current, true);
				case TAbstract(abstractType, [inner]) if (abstractType.get().pack.length == 0 && abstractType.get().name == "Null"):
					current = inner;
				case TInst(classType, []):
					final value = classType.get();
					if (value.isInterface || !value.kind.match(KNormal))
						return null;
					return value.module + "." + value.name;
				case _:
					return null;
			}
		}
	}

	/** Actual structural visits; zero means no eligible parameter requested analysis. */
	public var visitedNodes(get, never):Int;

	function get_visitedNodes():Int {
		final current = summary;
		return current == null ? 0 : current.visits;
	}

	/**
		Answer the initial escape question, preserving exact compiler-variable IDs.

		Callers retain eligibility and diagnostic ordering. Explicit call arguments
		still belong to the separate forwarding refiner; constructor self-field
		retention and synchronous-callback rules are not part of this summary.
	**/
	public function canBorrow(compilerId:Int):Bool {
		final current = summary;
		if (current != null)
			return !current.escaped.exists(compilerId);
		final built = analyze();
		summary = built;
		return !built.escaped.exists(compilerId);
	}

	/**
		Visit every structural child once, carrying only two contextual facts.

		A direct escape follows result positions, not arbitrary references inside
		a condition, field receiver, or call. A nested closure instead captures
		any parameter it mentions. Keeping these contexts as Booleans avoids
		copying sets of referenced IDs at every parent node. The walk may inspect
		more nodes than an early-failing single-parameter query, so it must remain
		pure: no type resolution, source display, diagnostics, or user callbacks.
	**/
	function analyze():{escaped:IntMap<Bool>, visits:Int} {
		final parameters = new IntMap<Bool>();
		final parameterIds:Array<Int> = [];
		for (argument in functionValue.args) {
			parameters.set(argument.v.id, true);
			parameterIds.push(argument.v.id);
		}
		final aliases = mode == LocalAliases ? collectParameterAliases(functionValue.expr, parameterIds) : null;
		final escaped = new IntMap<Bool>();
		if (aliases != null)
			for (root in aliases.rejectedRoots.keys())
				escaped.set(root, true);
		function parameterOf(compilerId:Int):Null<Int> {
			if (parameters.exists(compilerId))
				return compilerId;
			return aliases == null ? null : aliases.roots.get(compilerId);
		}
		// The alias walk counts toward the body's structural visits.
		var visits = aliases == null ? 0 : aliases.visits;
		function visit(expression:TypedExpr, directEscape:Bool, insideClosure:Bool):Void {
			visits++;
			CPhaseTiming.recordNodeVisit();
			switch expression.expr {
				case TLocal(variable):
					final parameter = parameterOf(variable.id);
					if ((directEscape || insideClosure) && parameter != null)
						escaped.set(parameter, true);
				case TVar(variable, initializer):
					// Declaring an immutable alias only renames the parameter; any
					// other local initialized from it takes its own reference.
					if (initializer != null)
						visit(initializer, aliases == null || !aliases.roots.exists(variable.id), insideClosure);
				case TBinop(OpAssign, left, right):
					visit(left, false, insideClosure);
					visit(right, true, insideClosure);
				case TReturn(value):
					if (value != null)
						visit(value, true, insideClosure);
				case TThrow(value):
					visit(value, true, insideClosure);
				case TNew(_, _, arguments):
					for (argument in arguments)
						visit(argument, true, insideClosure);
				case TFunction(nested):
					// TypedExprTools.iter visits only the body, not constant defaults.
					visit(nested.expr, false, true);
				case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _):
					visit(inner, directEscape, insideClosure);
				case TIf(condition, whenTrue, whenFalse):
					visit(condition, false, insideClosure);
					visit(whenTrue, directEscape, insideClosure);
					if (whenFalse != null)
						visit(whenFalse, directEscape, insideClosure);
				case TBlock(expressions):
					for (index in 0...expressions.length)
						visit(expressions[index], directEscape && index == expressions.length - 1, insideClosure);
				case TSwitch(subject, cases, defaultExpression):
					visit(subject, false, insideClosure);
					for (item in cases) {
						for (value in item.values)
							visit(value, false, insideClosure);
						visit(item.expr, directEscape, insideClosure);
					}
					if (defaultExpression != null)
						visit(defaultExpression, directEscape, insideClosure);
				case _:
					TypedExprTools.iter(expression, child -> visit(child, false, insideClosure));
			}
		}
		CPhaseTiming.recordBodyWalk();
		visit(functionValue.expr, false, false);
		return {escaped: escaped, visits: visits};
	}
}
#end
