#if macro
import haxe.macro.Context;
import haxe.macro.Type;
import haxe.macro.TypedExprTools;
import reflaxe.c.lowering.CBodyParameterBorrowSummary;
import reflaxe.c.lowering.CBodyParameterBorrowSummary.CBodyBorrowSummaryMode;
import reflaxe.c.lowering.CBodyParameterBorrowSummary.collectParameterAliases;
#end

/** Compare authored escape expectations and bound one-pass work against the old per-parameter traversal. */
class BorrowParameterSummaryProbe {
	#if macro
	/** Verify the production summary against both authored expectations and the retained old algorithm. */
	public static function install():Void {
		Context.onAfterInitMacros(() -> {
			final definition = switch Context.getType("BorrowSummarySubject") {
				case TInst(reference, _): reference.get();
				case _: throw "expected ordinary subject class";
			};
			final fields = definition.statics.get();
			function body(name:String):TFunc {
				for (field in fields)
					if (field.name == name) {
						final expression = field.expr();
						if (expression == null)
							throw 'missing typed body $name';
						return switch expression.expr {
							case TFunction(value): value;
							case _: throw 'expected typed function $name';
						};
					}
				throw 'missing field $name';
			}
			final expected:Array<{name:String, safe:Array<Bool>}> = [
				{name: "condition", safe: [true, false]},
				{name: "blockLast", safe: [true, false]},
				{name: "switchValue", safe: [true, false]},
				{name: "bothArms", safe: [false, false]},
				{name: "alias", safe: [false]},
				{name: "store", safe: [false, true]},
				{name: "construct", safe: [false]},
				{name: "thrown", safe: [false]},
				{name: "captured", safe: [false]},
				{name: "deepCapture", safe: [false]},
				{name: "receiver", safe: [true]},
				{name: "forward", safe: [true]},
				{name: "wrapped", safe: [false]}
			];
			for (item in expected) {
				final fn = body(item.name);
				final old = new OldBorrowTraversal();
				final summary = new CBodyParameterBorrowSummary(fn);
				if (summary.visitedNodes != 0)
					throw "unused summary eagerly traversed its body";
				for (index in 0...item.safe.length)
					if (old.canBorrow(fn.expr, fn.args[index].v.id) != item.safe[index]
						|| summary.canBorrow(fn.args[index].v.id) != item.safe[index])
						throw 'authored verdict mismatch ${item.name} argument $index';
			}
			// Immutable local aliases (haxe_c-s0bp). Ordinary functions use the
			// alias-aware mode because the forwarding refiner also follows their
			// aliases; constructors keep the conservative mode above, where any
			// local initialized from a parameter counts as an escape.
			// Each row gives the alias-aware verdicts, then the conservative ones.
			final aliasExpected:Array<{name:String, aliasSafe:Array<Bool>, conservativeSafe:Array<Bool>}> = [
				{name: "alias", aliasSafe: [true], conservativeSafe: [false]},
				{name: "aliasChain", aliasSafe: [true], conservativeSafe: [false]},
				{name: "aliasReturned", aliasSafe: [false], conservativeSafe: [false]},
				{name: "aliasStored", aliasSafe: [false, true], conservativeSafe: [false, true]},
				{name: "aliasThrown", aliasSafe: [false], conservativeSafe: [false]},
				{name: "aliasConstructed", aliasSafe: [false], conservativeSafe: [false]},
				{name: "aliasCaptured", aliasSafe: [false], conservativeSafe: [false]},
				{name: "aliasReplaced", aliasSafe: [false, false], conservativeSafe: [false, false]},
				{name: "aliasCleared", aliasSafe: [false], conservativeSafe: [false]},
				{name: "aliasFieldWrite", aliasSafe: [true], conservativeSafe: [false]},
				{name: "aliasForward", aliasSafe: [true], conservativeSafe: [false]},
				{name: "aliasPair", aliasSafe: [true, true], conservativeSafe: [false, false]},
				{name: "aliasMixed", aliasSafe: [true, false, false], conservativeSafe: [true, false, false]},
				{name: "aliasCast", aliasSafe: [false], conservativeSafe: [false]},
				{name: "aliasChainReplaced", aliasSafe: [false, false], conservativeSafe: [false, false]},
				{name: "aliasInterface", aliasSafe: [false], conservativeSafe: [false]},
				{name: "aliasUpcast", aliasSafe: [false], conservativeSafe: [false]},
				{name: "aliasNullable", aliasSafe: [true], conservativeSafe: [false]},
				// The existing cases keep their verdicts in the alias-aware mode.
				{name: "condition", aliasSafe: [true, false], conservativeSafe: [true, false]},
				{name: "store", aliasSafe: [false, true], conservativeSafe: [false, true]},
				{name: "construct", aliasSafe: [false], conservativeSafe: [false]},
				{name: "captured", aliasSafe: [false], conservativeSafe: [false]},
				{name: "receiver", aliasSafe: [true], conservativeSafe: [true]},
				{name: "forward", aliasSafe: [true], conservativeSafe: [true]},
				{name: "wrapped", aliasSafe: [false], conservativeSafe: [false]}
			];
			for (item in aliasExpected) {
				final fn = body(item.name);
				final aware = new CBodyParameterBorrowSummary(fn, LocalAliases);
				final conservative = new CBodyParameterBorrowSummary(fn);
				if (aware.visitedNodes != 0)
					throw "unused alias-aware summary eagerly traversed its body";
				for (index in 0...item.aliasSafe.length) {
					if (aware.canBorrow(fn.args[index].v.id) != item.aliasSafe[index])
						throw 'alias-aware verdict mismatch ${item.name} argument $index';
					if (conservative.canBorrow(fn.args[index].v.id) != item.conservativeSafe[index])
						throw 'conservative verdict mismatch ${item.name} argument $index';
				}
			}
			// Forwarding through an alias must be visible to the refiner as a use
			// of the parameter itself.
			final forwardFn = body("aliasForward");
			final aliases = collectParameterAliases(forwardFn.expr, [for (argument in forwardFn.args) argument.v.id]);
			var forwardedAlias = 0;
			for (aliasId in aliases.roots.keys())
				if (aliases.roots.get(aliasId) == forwardFn.args[0].v.id)
					forwardedAlias++;
			if (forwardedAlias != 1)
				throw "alias forwarding origin was not reported";
			final replacedFn = body("aliasChainReplaced");
			final replaced = collectParameterAliases(replacedFn.expr, [for (argument in replacedFn.args) argument.v.id]);
			if (!replaced.rejectedRoots.exists(replacedFn.args[0].v.id))
				throw "a replaced alias did not reject its parameter origin";
			final counts:Array<{
				parameters:Int,
				nodes:Int,
				visits:Int,
				oldVisits:Int,
				bound:Int
			}> = [];
			var exceeded = false;
			for (parameterCount in [1, 8, 32]) {
				final fn = body('safe$parameterCount');
				if (fn.args.length != parameterCount)
					throw "typed parameter count changed";
				var nodes = 0;
				function count(expression:TypedExpr):Void {
					nodes++;
					TypedExprTools.iter(expression, count);
				}
				count(fn.expr);
				final old = new OldBorrowTraversal();
				final summary = new CBodyParameterBorrowSummary(fn);
				if (summary.visitedNodes != 0)
					throw "zero eligible queries must leave analysis unbuilt";
				for (argument in fn.args)
					if (!old.canBorrow(fn.expr, argument.v.id) || !summary.canBorrow(argument.v.id))
						throw "safe body unexpectedly retains a parameter";
				final bound = 2 * nodes + parameterCount;
				counts.push({
					parameters: parameterCount,
					nodes: nodes,
					visits: summary.visitedNodes,
					oldVisits: old.bodyVisits,
					bound: bound
				});
				if (summary.visitedNodes != nodes)
					throw "summary must visit every structural node exactly once";
				for (argument in fn.args)
					summary.canBorrow(argument.v.id);
				if (summary.visitedNodes != nodes)
					throw "repeated query rebuilt the summary";
				if (summary.visitedNodes > bound)
					exceeded = true;
				// The alias-aware mode walks the body once to find aliases and
				// once for escapes: still linear, and still independent of the
				// number of parameters.
				final aware = new CBodyParameterBorrowSummary(fn, LocalAliases);
				for (argument in fn.args)
					aware.canBorrow(argument.v.id);
				if (aware.visitedNodes != 2 * nodes)
					throw "alias-aware summary must visit every structural node exactly twice";
			}
			Sys.println("BORROW_SUMMARY_COUNTS=" + haxe.Json.stringify(counts));
			if (exceeded)
				Context.fatalError("BORROW_SUMMARY_VISIT_BOUND: initial borrowing repeats the typed body", Context.currentPos());
			Sys.println("borrow parameter summary contracts passed");
		});
	}
	#end
}

#if macro
/** Frozen old production algorithm, counted only at its body visitor; independent of the proposed summary. */
private class OldBorrowTraversal {
	public var bodyVisits(default, null):Int = 0;

	public function new() {}

	public function canBorrow(body:TypedExpr, compilerId:Int):Bool {
		var safe = true;
		function visit(expression:TypedExpr):Void {
			bodyVisits++;
			if (!safe)
				return;
			switch expression.expr {
				case TVar(_, initializer) if (initializer != null && isDirectParameterValue(initializer, compilerId)):
					safe = false;
				case TBinop(OpAssign, _, right) if (isDirectParameterValue(right, compilerId)):
					safe = false;
				case TReturn(value) if (value != null && isDirectParameterValue(value, compilerId)):
					safe = false;
				case TThrow(value) if (isDirectParameterValue(value, compilerId)):
					safe = false;
				case TNew(_, _, arguments):
					for (argument in arguments)
						if (isDirectParameterValue(argument, compilerId)) {
							safe = false;
							break;
						}
				case TFunction(_) if (referencesParameter(expression, compilerId)):
					// A nested function can run after its enclosing call returns.
					safe = false;
				case _:
			}
			if (safe)
				TypedExprTools.iter(expression, visit);
		}
		visit(body);
		return safe;
	}

	public static function isDirectParameterValue(expression:TypedExpr, compilerId:Int):Bool {
		return switch expression.expr {
			case TLocal(variable): variable.id == compilerId;
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): isDirectParameterValue(inner, compilerId);
			case TIf(_, whenTrue, whenFalse): isDirectParameterValue(whenTrue,
					compilerId) || whenFalse != null && isDirectParameterValue(whenFalse, compilerId);
			case TBlock(expressions): expressions.length > 0 && isDirectParameterValue(expressions[expressions.length - 1], compilerId);
			case TSwitch(_, cases, defaultExpression):
				var direct = defaultExpression != null && isDirectParameterValue(defaultExpression, compilerId);
				for (item in cases)
					if (isDirectParameterValue(item.expr, compilerId)) {
						direct = true;
						break;
					}
				direct;
			case _: false;
		};
	}

	static function referencesParameter(expression:TypedExpr, compilerId:Int):Bool {
		var found = false;
		function visit(value:TypedExpr):Void {
			if (found)
				return;
			switch value.expr {
				case TLocal(variable) if (variable.id == compilerId):
					found = true;
				case _:
					TypedExprTools.iter(value, visit);
			}
		}
		visit(expression);
		return found;
	}
}
#end
