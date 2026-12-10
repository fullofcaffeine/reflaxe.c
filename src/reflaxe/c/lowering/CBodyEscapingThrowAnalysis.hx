package reflaxe.c.lowering;

#if (macro || reflaxe_runtime)
import haxe.macro.Context;
import haxe.macro.Expr.Position;
import haxe.macro.Type;
import haxe.macro.TypeTools;
import reflaxe.c.lowering.CBodyLowering.CBodyFunctionInput;

/**
	Finds programs where a caller's catch would need an exception thrown by a
	called function, which haxe.c cannot deliver yet (haxe_c-53k.10).

	What happens today: haxe.c lowers an exact (non-Dynamic) `throw` that no
	local handler can catch as a fail-stop, and an ordinary call carries no
	exception failure edge. That is correct when nothing catches the exception,
	because Haxe also ends the program then. It is a silent miscompile when a
	caller wraps the call in a `try` whose catch Haxe would run: the C program
	aborts where Haxe returns normally. This pass finds those calls before
	lowering so the compiler can fail closed with its unsupported-source
	diagnostic instead.

	How it works, on the typed function bodies:
	1. A function "lets a throw escape" when it contains an exact throw that no
	   enclosing local catch can accept (checked with Haxe's own unification),
	   or when it calls such a function outside every catching `try`.
	   A `Dynamic` throw is not counted: the contained exception runtime
	   already carries it across calls to a caller's frame.
	2. A call inside a `try` that has catches, to a function that lets a throw
	   escape, is reported. The pass is deliberately conservative: it does not
	   compare the callee's exception type with the catch types, an instance
	   call may reach any instance method of that name, and a closure or
	   dynamic call counts as throwing whenever any function lets a throw
	   escape. Constructors are left out; failable constructors already report
	   failure through their status convention.

	The result is one deterministic report (the first violation in input
	order) or `null`. The pass keeps no state and retains no typed object.
**/
/**
	One call that would need a caller's catch to receive a callee's exception.

	A plain record: the lowering turns it into one unsupported-source diagnostic at
	`position` and stops; nothing keeps it afterwards.
**/
typedef CBodyUnsupportedCrossFunctionCatch = {
	/** The function whose `try` contains the call. */
	final caller:CBodyFunctionInput;

	/** Readable identity of the called function, or `an indirect call`. */
	final callee:String;

	/** The call expression's source position. */
	final position:Position;
}

/**
	One call found while walking a function body.

	`callees` is `null` for a call whose target is not known statically (a
	closure or dynamic call); otherwise it lists every function identity the
	call may reach.
**/
private typedef EscapingThrowCallSite = {
	final callees:Null<Array<String>>;
	final insideCatchingTry:Bool;
	final position:Position;
}

/** What the walk learned about one function body. */
private typedef EscapingThrowFunctionFacts = {
	final input:CBodyFunctionInput;
	final identity:String;
	var hasEscapingThrow:Bool;
	final calls:Array<EscapingThrowCallSite>;
}

/**
	Return the first call that would need cross-function exception propagation.

	`inputs` must be the complete set of lowered functions, in the order the
	caller wants violations reported.
**/
function findUnsupportedCrossFunctionCatch(inputs:Array<CBodyFunctionInput>):Null<CBodyUnsupportedCrossFunctionCatch> {
	final instanceMethodsByName:Map<String, Array<String>> = [];
	for (input in inputs) {
		if (input.instanceOwner == null)
			continue;
		final identities = instanceMethodsByName.get(input.fieldName);
		final identity = functionIdentity(input);
		if (identities == null)
			instanceMethodsByName.set(input.fieldName, [identity]);
		else if (identities.indexOf(identity) == -1)
			identities.push(identity);
	}

	var nestedFunctionThrows = false;
	final facts:Array<EscapingThrowFunctionFacts> = [];
	for (input in inputs) {
		final fact:EscapingThrowFunctionFacts = {
			input: input,
			identity: functionIdentity(input),
			hasEscapingThrow: false,
			calls: []
		};
		final catchTypes:Array<Array<Type>> = [];

		function walk(expression:TypedExpr, insideNestedFunction:Bool):Void {
			switch expression.expr {
				case TFunction(nested) if (expression != input.expression):
					// A closure body is lowered as its own function. Its throws
					// make indirect calls unsafe, but they do not belong here.
					final saved = catchTypes.splice(0, catchTypes.length);
					walk(nested.expr, true);
					for (types in saved)
						catchTypes.push(types);
				case TThrow(value):
					walk(value, insideNestedFunction);
					if (!isDynamic(value.t) && !locallyCaught(value.t, catchTypes)) {
						if (insideNestedFunction)
							nestedFunctionThrows = true;
						else
							fact.hasEscapingThrow = true;
					}
				case TTry(body, catches):
					catchTypes.push([for (item in catches) item.v.t]);
					walk(body, insideNestedFunction);
					catchTypes.pop();
					for (item in catches)
						walk(item.expr, insideNestedFunction);
				case TCall(target, arguments):
					walk(target, insideNestedFunction);
					for (argument in arguments)
						walk(argument, insideNestedFunction);
					if (!insideNestedFunction) {
						fact.calls.push({
							callees: callTargets(target, instanceMethodsByName),
							insideCatchingTry: catchTypes.length > 0,
							position: expression.pos
						});
					}
				case _:
					haxe.macro.TypedExprTools.iter(expression, child -> walk(child, insideNestedFunction));
			}
		}

		walk(input.expression, false);
		facts.push(fact);
	}

	final escaping:Map<String, Bool> = [];
	for (fact in facts)
		if (fact.hasEscapingThrow)
			escaping.set(fact.identity, true);
	var changed = true;
	while (changed) {
		changed = false;
		for (fact in facts) {
			if (escaping.exists(fact.identity))
				continue;
			for (call in fact.calls) {
				if (!call.insideCatchingTry && reachesEscapingThrow(call, escaping, nestedFunctionThrows)) {
					escaping.set(fact.identity, true);
					changed = true;
					break;
				}
			}
		}
	}

	for (fact in facts) {
		for (call in fact.calls) {
			if (call.insideCatchingTry && reachesEscapingThrow(call, escaping, nestedFunctionThrows)) {
				return {
					caller: fact.input,
					callee: escapingCallee(call, escaping),
					position: call.position
				};
			}
		}
	}
	return null;
}

/** Stable identity shared by every specialization of one source function. */
private function functionIdentity(input:CBodyFunctionInput):String {
	return input.declarationPath + "." + input.fieldName;
}

/** Whether a call may reach a function that lets a throw escape. */
private function reachesEscapingThrow(call:EscapingThrowCallSite, escaping:Map<String, Bool>, nestedFunctionThrows:Bool):Bool {
	final callees = call.callees;
	if (callees == null)
		return nestedFunctionThrows || escaping.keys().hasNext();
	for (callee in callees)
		if (escaping.exists(callee))
			return true;
	return false;
}

/** Name the escaping target of a reported call for the diagnostic. */
private function escapingCallee(call:EscapingThrowCallSite, escaping:Map<String, Bool>):String {
	final callees = call.callees;
	if (callees == null)
		return "an indirect call";
	for (callee in callees)
		if (escaping.exists(callee))
			return callee;
	return "an indirect call";
}

/**
	List the function identities a call may reach, or `null` when unknown.

	A static call names one function. An instance call may be dispatched to
	any instance method with that name, so every such method is listed. A call
	to a function haxe.c does not lower (an extern, for example) lists no
	identity, because no `throw` of this program lives there.
**/
private function callTargets(target:TypedExpr, instanceMethodsByName:Map<String, Array<String>>):Null<Array<String>> {
	return switch target.expr {
		case TField(_, FStatic(owner, field)):
			[classPath(owner.get()) + "." + field.get().name];
		case TField(_, FInstance(_, _, field)):
			final methods = instanceMethodsByName.get(field.get().name);
			methods == null ? [] : methods.copy();
		case TField(_, FEnum(_, _)):
			[];
		case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, null):
			callTargets(inner, instanceMethodsByName);
		case _:
			null;
	};
}

private function classPath(owner:ClassType):String {
	return owner.pack.concat([owner.name]).join(".");
}

/** Whether an enclosing local catch can accept a thrown value of `thrown`. */
private function locallyCaught(thrown:Type, catchTypes:Array<Array<Type>>):Bool {
	for (types in catchTypes)
		for (catchType in types)
			if (isDynamic(catchType) || Context.unify(thrown, catchType))
				return true;
	return false;
}

private function isDynamic(type:Type):Bool {
	return switch TypeTools.follow(type) {
		case TDynamic(_): true;
		case _: false;
	};
}
#end
