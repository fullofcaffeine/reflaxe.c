package reflaxe.c.lowering;

#if (macro || reflaxe_runtime)
import haxe.macro.Expr.Position;
import haxe.macro.Type;
import haxe.macro.TypeTools;
import haxe.macro.TypedExprTools;
import reflaxe.c.lowering.CBodyConstructor.CBodyConstructorInput;
import reflaxe.c.lowering.CBodyLowering.CBodyFunctionInput;
import reflaxe.c.lowering.CBodyLowering.CBodyInitializerInput;

/**
	Finds programs where a caller's `catch` would need an exception thrown by a
	called function, which haxe.c cannot deliver yet (haxe_c-53k.10).

	What happens today, in the lowering this pass protects:
	- A typed (non-`Dynamic`) `throw` goes to a catch in the same function only
	  when that catch has the identical type. Otherwise the function stops the
	  program with `abort()`; a failable constructor returns a failure status,
	  and a caller in an ordinary function turns that status into `abort()`.
	- A `Dynamic` throw jumps to the nearest contained runtime frame. Only a
	  `Dynamic` catch-all (`try ... catch (e:Dynamic)`) pushes such a frame. With
	  no frame, the throw stops the program; a typed catch between the throw
	  and the frame is skipped.

	Stopping is correct when nothing catches the exception, because Haxe also
	ends the program then. It is a silent miscompile when Haxe would run a
	caller's catch: the C program aborts, or runs the wrong handler. This pass
	finds those calls before lowering, so the compiler fails closed with its
	unsupported-source diagnostic instead.

	How it works, on every lowered body: ordinary functions, constructors, class
	and static initializers, and each function literal or local function inside
	them (each literal is its own body, with its own `try` regions):
	1. A body "lets a typed throw escape" when it has a typed throw that no
	   enclosing local catch of the identical type (or `Dynamic` catch) takes,
	   or when it calls such a body outside every `try`. It "lets a Dynamic
	   throw escape" when it has a `Dynamic` throw outside every `try`, or calls
	   such a body outside every `try`.
	2. A call inside a `try` is reported when it can reach a body that lets a
	   typed throw escape. A call whose innermost `try` has typed catches is
	   also reported when it can reach a body that lets a `Dynamic` throw
	   escape. A call whose innermost `try` is a `Dynamic` catch-all is accepted
	   for a `Dynamic` throw, because that frame receives it.

	The rule is deliberately conservative. It does not compare the exception
	type with the catch types. An instance call may reach the method of that
	name on its class, on any ancestor, or on any subclass or implementation.
	`new C(...)` may reach the constructor of `C` or of any ancestor. A call
	through a function value (a local function, a closure, a function-typed
	field, or a `dynamic` method) counts as throwing whenever any body that can
	be called that way lets a throw escape. "Identical type" compares followed
	class, enum, and abstract paths and parameters, without unification, so the
	pass binds no type and keeps no state.

	The result is one deterministic report, the first violation in input order
	(functions, then constructors, then initializers), or `null`.
**/
/**
	One call that would need a caller's catch to receive a callee's exception.

	A plain record: the lowering turns it into one unsupported-source
	diagnostic at `position` and stops; nothing keeps it afterwards.
**/
typedef CBodyUnsupportedCrossFunctionCatch = {
	/**
		The unsupported node, for example
		`TCall(cross-function-exception-propagation:Main.boom)`.
	**/
	final node:String;

	/** The owning body, worded like the lowering's own body diagnostics. */
	final ownerContext:String;

	/** The owning declaration's source path, used to build the source span. */
	final sourcePath:String;

	/** The call expression's source position. */
	final position:Position;
}

/** The innermost `try` around a call, as the lowering will treat it. */
private enum EscapingThrowTry {
	/** No `try` encloses the call in its body. */
	ETNone;

	/** A `Dynamic` catch-all, lowered as a contained runtime frame. */
	ETDynamic;

	/** Typed catches, lowered as same-function handlers. */
	ETTyped;
}

/**
	One call found while walking a body.

	`callees` is `null` for a call through a function value, whose target is
	not known statically; otherwise it lists every body identity the call may
	reach (an empty list means no lowered Haxe body, such as an extern).
**/
private typedef EscapingThrowCallSite = {
	final node:String;
	final callees:Null<Array<String>>;
	final innermostTry:EscapingThrowTry;
	final position:Position;
}

/** What the walk learned about one lowered body. */
private typedef EscapingThrowFact = {
	/** Shared by every specialization of one source body. */
	final identity:String;

	final ownerContext:String;
	final sourcePath:String;

	/** Whether a call through a function value may reach this body. */
	final reachableByValue:Bool;

	var typedThrow:Bool;
	var dynamicThrow:Bool;
	final calls:Array<EscapingThrowCallSite>;
}

/** One instance method that an instance call may dispatch to. */
private typedef EscapingThrowInstanceMethod = {
	final identity:String;
	final ownerPath:String;

	/** The owner's path, its ancestors, and its interfaces. */
	final ownerLineage:Array<String>;
}

/** The bodies that let one kind of throw escape. */
private typedef EscapingThrowSet = {
	final identities:Map<String, Bool>;

	/** Whether a call through a function value can reach one of them. */
	final reachableByValue:Bool;
}

/**
	Return the first call that would need cross-function exception propagation.

	The three lists must be the complete lowered input, each in the order the
	caller wants violations reported.
**/
function findUnsupportedCrossFunctionCatch(functions:Array<CBodyFunctionInput>, constructors:Array<CBodyConstructorInput>,
		initializers:Array<CBodyInitializerInput>):Null<CBodyUnsupportedCrossFunctionCatch> {
	final walker = new EscapingThrowWalker(functions);
	final labels:Map<String, String> = [];
	for (input in functions) {
		final identity = functionIdentity(input);
		final readable = input.readableDeclarationPath == null ? input.declarationPath : input.readableDeclarationPath;
		if (!labels.exists(identity))
			labels.set(identity, readable + "." + input.fieldName);
		walker.walkBody(identity, "function " + input.declarationPath + "." + input.fieldName + " body", input.sourcePath, true,
			unwrapFunction(input.expression));
	}
	for (input in constructors) {
		final path = CBodyConstructor.classPath(input.classReference);
		final identity = CBodyConstructor.id(path);
		if (!labels.exists(identity))
			labels.set(identity, path);
		walker.walkBody(identity, "constructor " + input.declarationPath + " body", input.sourcePath, true, unwrapFunction(input.expression));
	}
	for (input in initializers) {
		// An initializer value may itself be a function literal; walking the
		// expression as written makes that literal its own callable body.
		walker.walkBody("initializer." + input.id, "function " + input.declarationPath + "." + input.displayName + " body", input.sourcePath, false,
			input.expression);
	}

	final facts = walker.facts;
	final typedEscapes = escapingSet(facts, fact -> fact.typedThrow);
	final dynamicEscapes = escapingSet(facts, fact -> fact.dynamicThrow);
	for (fact in facts) {
		for (call in fact.calls) {
			if (call.innermostTry == ETNone)
				continue;
			final typedCallee = reachedCallee(call, typedEscapes, labels);
			if (typedCallee != null)
				return report(fact, call, "cross-function-exception-propagation", typedCallee);
			if (call.innermostTry == ETTyped) {
				final dynamicCallee = reachedCallee(call, dynamicEscapes, labels);
				if (dynamicCallee != null)
					return report(fact, call, "cross-function-Dynamic-exception-to-typed-catch", dynamicCallee);
			}
		}
	}
	return null;
}

/**
	Walks lowered bodies and records their throws and calls.

	A class rather than module functions because the walk shares two lookup
	tables (instance methods by name, and cached class lineages) across every
	body, and the recursive walk needs them without threading them through
	every call.
**/
private class EscapingThrowWalker {
	public final facts:Array<EscapingThrowFact> = [];

	final instanceMethodsByName:Map<String, Array<EscapingThrowInstanceMethod>> = [];
	final lineages:Map<String, Array<String>> = [];

	public function new(functions:Array<CBodyFunctionInput>) {
		for (input in functions) {
			if (input.instanceOwner == null)
				continue;
			final owner = input.instanceOwner.get();
			final method:EscapingThrowInstanceMethod = {
				identity: functionIdentity(input),
				ownerPath: classPath(owner),
				ownerLineage: lineage(owner)
			};
			final methods = instanceMethodsByName.get(input.fieldName);
			if (methods == null)
				instanceMethodsByName.set(input.fieldName, [method]);
			else
				methods.push(method);
		}
	}

	/**
		Record one body. Each nested function literal becomes its own body,
		reachable only through a function value, with its own `try` regions.
	**/
	public function walkBody(identity:String, ownerContext:String, sourcePath:String, reachableByValue:Bool, body:TypedExpr):Void {
		final fact:EscapingThrowFact = {
			identity: identity,
			ownerContext: ownerContext,
			sourcePath: sourcePath,
			reachableByValue: reachableByValue,
			typedThrow: false,
			dynamicThrow: false,
			calls: []
		};
		facts.push(fact);
		final catchTypes:Array<Array<Type>> = [];
		var literalOrdinal = 0;

		function walk(expression:TypedExpr):Void {
			switch expression.expr {
				case TFunction(literal):
					walkBody(identity + "#literal" + (literalOrdinal++), ownerContext, sourcePath, true, literal.expr);
				case TThrow(value):
					walk(value);
					if (isDynamic(value.t)) {
						// Inside any local try, the lowering either catches this
						// throw in a Dynamic frame or rejects it.
						if (catchTypes.length == 0)
							fact.dynamicThrow = true;
					} else if (!caughtLocally(value.t, catchTypes)) {
						fact.typedThrow = true;
					}
				case TTry(tryBody, catches):
					catchTypes.push([for (item in catches) item.v.t]);
					walk(tryBody);
					catchTypes.pop();
					for (item in catches)
						walk(item.expr);
				case TCall(target, arguments):
					walk(target);
					for (argument in arguments)
						walk(argument);
					fact.calls.push({
						node: "TCall",
						callees: callTargets(target),
						innermostTry: innermostTry(catchTypes),
						position: expression.pos
					});
				case TNew(owner, _, arguments):
					for (argument in arguments)
						walk(argument);
					fact.calls.push({
						node: "TNew",
						callees: constructorTargets(owner.get()),
						innermostTry: innermostTry(catchTypes),
						position: expression.pos
					});
				case _:
					TypedExprTools.iter(expression, walk);
			}
		}

		walk(body);
	}

	/**
		List the body identities a call may reach, or `null` when it goes
		through a function value.

		A static method names one body. An instance method may dispatch to the
		same name on a related class. `super(...)` reaches the parent
		constructors. A function-typed field or `dynamic` method holds a value
		that can change, so it counts as a call through a function value.
	**/
	function callTargets(target:TypedExpr):Null<Array<String>> {
		return switch target.expr {
			case TField(_, FStatic(owner, field)):
				isFixedMethod(field.get()) ? [classPath(owner.get()) + "." + field.get().name] : null;
			case TField(_, FInstance(owner, _, field)):
				isFixedMethod(field.get()) ? instanceTargets(owner.get(), field.get().name) : null;
			case TField(_, FEnum(_, _)):
				[];
			case TConst(TSuper):
				switch TypeTools.follow(target.t) {
					case TInst(parent, _): constructorTargets(parent.get());
					case _: null;
				}
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, null):
				callTargets(inner);
			case _:
				null;
		};
	}

	/** Instance methods of this name on the receiver's class, ancestors, and descendants. */
	function instanceTargets(receiver:ClassType, name:String):Array<String> {
		final methods = instanceMethodsByName.get(name);
		if (methods == null)
			return [];
		final receiverPath = classPath(receiver);
		final receiverLineage = lineage(receiver);
		return [
			for (method in methods)
				if (method.ownerLineage.contains(receiverPath) || receiverLineage.contains(method.ownerPath)) method.identity
		];
	}

	/** The constructor of `owner` and of every ancestor, which may run for `new owner(...)`. */
	function constructorTargets(owner:ClassType):Array<String> {
		final targets = [CBodyConstructor.id(classPath(owner))];
		var parent = owner.superClass;
		while (parent != null) {
			final parentClass = parent.t.get();
			targets.push(CBodyConstructor.id(classPath(parentClass)));
			parent = parentClass.superClass;
		}
		return targets;
	}

	/** The class's path, then its ancestors' and interfaces' paths. */
	function lineage(owner:ClassType):Array<String> {
		final path = classPath(owner);
		final cached = lineages.get(path);
		if (cached != null)
			return cached;
		final result = [path];
		lineages.set(path, result);
		final related = [for (item in owner.interfaces) item.t.get()];
		if (owner.superClass != null)
			related.unshift(owner.superClass.t.get());
		for (relative in related)
			for (relatedPath in lineage(relative))
				if (!result.contains(relatedPath))
					result.push(relatedPath);
		return result;
	}
}

/**
	Collect the bodies that let one kind of throw escape.

	A worklist over the calls made outside every `try`: when a body starts to
	let a throw escape, each caller that calls it outside a `try` does too.
	The first such body reachable through a function value also marks every
	body that makes a call through a function value outside a `try`.
**/
private function escapingSet(facts:Array<EscapingThrowFact>, throws:EscapingThrowFact->Bool):EscapingThrowSet {
	final callersByCallee:Map<String, Array<EscapingThrowFact>> = [];
	final valueCallers:Array<EscapingThrowFact> = [];
	final reachableByValue:Map<String, Bool> = [];
	for (fact in facts) {
		if (fact.reachableByValue)
			reachableByValue.set(fact.identity, true);
		for (call in fact.calls) {
			if (call.innermostTry != ETNone)
				continue;
			final callees = call.callees;
			if (callees == null) {
				valueCallers.push(fact);
				continue;
			}
			for (callee in callees) {
				final callers = callersByCallee.get(callee);
				if (callers == null)
					callersByCallee.set(callee, [fact]);
				else
					callers.push(fact);
			}
		}
	}

	final escaping:Map<String, Bool> = [];
	final pending:Array<String> = [];
	var valueReachable = false;
	function mark(identity:String):Void {
		if (!escaping.exists(identity)) {
			escaping.set(identity, true);
			pending.push(identity);
		}
	}
	for (fact in facts)
		if (throws(fact))
			mark(fact.identity);
	while (pending.length > 0) {
		final identity = pending.pop();
		if (!valueReachable && reachableByValue.exists(identity)) {
			valueReachable = true;
			for (caller in valueCallers)
				mark(caller.identity);
		}
		final callers = callersByCallee.get(identity);
		if (callers != null)
			for (caller in callers)
				mark(caller.identity);
	}
	return {identities: escaping, reachableByValue: valueReachable};
}

/** Name the escaping body a call reaches, `indirect` for a function value, or `null`. */
private function reachedCallee(call:EscapingThrowCallSite, escaping:EscapingThrowSet, labels:Map<String, String>):Null<String> {
	final callees = call.callees;
	if (callees == null)
		return escaping.reachableByValue ? "indirect" : null;
	for (callee in callees) {
		if (escaping.identities.exists(callee)) {
			final label = labels.get(callee);
			return label == null ? callee : label;
		}
	}
	return null;
}

private function report(fact:EscapingThrowFact, call:EscapingThrowCallSite, reason:String, callee:String):CBodyUnsupportedCrossFunctionCatch {
	return {
		node: call.node + "(" + reason + ":" + callee + ")",
		ownerContext: fact.ownerContext,
		sourcePath: fact.sourcePath,
		position: call.position
	};
}

/** Stable identity shared by every specialization of one source function. */
private function functionIdentity(input:CBodyFunctionInput):String {
	return input.declarationPath + "." + input.fieldName;
}

/** A method or constructor input's body, without its outer function literal. */
private function unwrapFunction(expression:TypedExpr):TypedExpr {
	return switch expression.expr {
		case TFunction(body): body.expr;
		case _: expression;
	};
}

private function classPath(owner:ClassType):String {
	return owner.pack.concat([owner.name]).join(".");
}

/** A method whose body cannot be replaced at run time. */
private function isFixedMethod(field:ClassField):Bool {
	return switch field.kind {
		case FMethod(MethNormal | MethInline): true;
		case _: false;
	};
}

/** How the lowering treats the innermost local `try`, which its first catch decides. */
private function innermostTry(catchTypes:Array<Array<Type>>):EscapingThrowTry {
	if (catchTypes.length == 0)
		return ETNone;
	final innermost = catchTypes[catchTypes.length - 1];
	return innermost.length > 0 && isDynamic(innermost[0]) ? ETDynamic : ETTyped;
}

/**
	Whether an enclosing local catch takes a typed throw of `thrown`.

	Only a `Dynamic` catch or a catch of the identical type counts. Haxe also
	runs a catch whose type merely accepts the value (an `Int` thrown into a
	`Float` catch), but the lowering does not (haxe_c-53k.14); treating that
	throw as escaping keeps this pass conservative.
**/
private function caughtLocally(thrown:Type, catchTypes:Array<Array<Type>>):Bool {
	for (types in catchTypes)
		for (catchType in types)
			if (isDynamic(catchType) || sameType(thrown, catchType))
				return true;
	return false;
}

/** Structural identity of followed class, enum, and abstract types; anything else is not identical. */
private function sameType(left:Type, right:Type):Bool {
	return switch [TypeTools.follow(left), TypeTools.follow(right)] {
		case [TInst(a, aParams), TInst(b, bParams)]: sameDeclaration(a.get(), b.get()) && sameParameters(aParams, bParams);
		case [TEnum(a, aParams), TEnum(b, bParams)]: sameDeclaration(a.get(), b.get()) && sameParameters(aParams, bParams);
		case [TAbstract(a, aParams), TAbstract(b, bParams)]: sameDeclaration(a.get(), b.get()) && sameParameters(aParams, bParams);
		case _:
			false;
	};
}

private function sameDeclaration(left:BaseType, right:BaseType):Bool {
	return left.module == right.module && left.name == right.name;
}

private function sameParameters(left:Array<Type>, right:Array<Type>):Bool {
	if (left.length != right.length)
		return false;
	for (index in 0...left.length)
		if (!sameType(left[index], right[index]))
			return false;
	return true;
}

private function isDynamic(type:Type):Bool {
	return switch TypeTools.follow(type) {
		case TDynamic(_): true;
		case _: false;
	};
}
#end
