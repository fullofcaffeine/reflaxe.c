package reflaxe.c.lowering;

#if (macro || reflaxe_runtime)
import haxe.macro.Expr.Position;
import haxe.macro.Type;
import haxe.macro.TypeTools;
import haxe.macro.TypedExprTools;
import reflaxe.c.CPhaseTiming;
import reflaxe.c.lowering.CBodyConstructor.CBodyConstructorInput;
import reflaxe.c.lowering.CBodyLowering.CBodyFunctionInput;
import reflaxe.c.lowering.CBodyLowering.CBodyInitializerInput;
import reflaxe.c.lowering.CStaticFunctionGraph.CStaticFunctionGraphCollector;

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
	  and the frame is skipped. This pass assumes each frame is popped on every
	  exit from its `try`; a `break` or `continue` out of a catch-all inside a
	  loop currently leaves its frame behind, a separate lowering defect
	  (haxe_c-53k.16).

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

	The rule is deliberately conservative:
	- It does not compare the exception type with the catch types.
	- An instance call may reach a method of that name whose owner is related
	  to the receiver's static class: the same class, an ancestor, a subclass
	  or implementation, or an owner that shares a subclass with it (a class
	  can inherit a method from one parent and an interface from another).
	- `new C(...)` may reach the constructor of `C` or of any ancestor.
	- A body can run through a function value when it is a function literal or
	  local function, or a method or constructor that some body uses as a value
	  instead of calling it. A call through a function value (a local function,
	  a closure, a function-typed field, or a `dynamic` method) may reach any
	  such body. So may any call that passes a function argument, because the
	  callee (for example the built-in `Array.sort`) may call it; only enum
	  constructors and `trace` are known not to.
	- A `dynamic` method's declared body is its initial value: calling or
	  reading the method may run that body, and a replaced value is covered as
	  a function value.
	- A call or read by name on a `Dynamic` or anonymous-structure value
	  (`d.go()`) may reach every lowered function of that name, because the
	  call graph can resolve such a call to a class method.
	- `trace` is lowered by the compiler and reaches no Haxe body, as in the
	  call graph (`CStaticFunctionGraphCollector.isCompilerIntrinsicCall`).
	- "Identical type" compares class, enum, and abstract paths and parameters
	  after following only typedefs and resolved type variables. It keeps
	  `Null<T>` distinct from `T`, as the lowering does, and uses no
	  unification, so the pass binds no type and keeps no state.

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

/**
	What the lowering must know about throws that leave a body.

	A runtime throw jumps straight to the handler, so C code after a call in a
	skipped function never runs. Such a function must register the values and the
	collector roots that it owns, and the runtime releases them on the way.
**/
typedef CBodyEscapingThrows = {
	/** The first call that the lowering must reject, or `null`. */
	final unsupported:Null<CBodyUnsupportedCrossFunctionCatch>;

	/** The functions, constructors and initializers that a runtime throw can leave. */
	final unwound:Map<String, Bool>;

	/** Whether a runtime throw can leave any function literal. */
	final literalUnwound:Bool;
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
	The lowered bodies a call, or a use of a method as a value, refers to.

	Instance and by-name targets are resolved only after every body is walked,
	because a class found later (by its `new`) can relate a receiver to a
	method owner.
**/
private enum EscapingThrowTarget {
	/** These body identities; an empty list means no lowered Haxe body, such as an extern. */
	ETTBodies(identities:Array<String>);

	/** Methods named `name` that a receiver of static class `receiver` may dispatch to. */
	ETTInstance(receiver:ClassType, name:String);

	/** Every lowered function named `name`, for an access by name on a `Dynamic` or anonymous value. */
	ETTNamed(name:String);
}

/** What a call expression reaches, before the walk resolves its targets. */
private typedef EscapingThrowCallTarget = {
	final bodies:EscapingThrowTarget;

	/** Whether the call may also run a function value, such as a replaced `dynamic` method. */
	final throughValue:Bool;

	/** Whether the callee may call a function passed as an argument. */
	final mayCallArguments:Bool;
}

/** One call found while walking a body. */
private typedef EscapingThrowCallSite = {
	final node:String;
	final target:EscapingThrowTarget;

	/**
		Why the call may run a body reachable through a function value:
		`indirect` (it calls a function value) or `function-argument` (it passes
		one to a callee that may call it); `null` when it cannot.
	**/
	final runsValue:Null<String>;

	final innermostTry:EscapingThrowTry;
	final position:Position;

	/** `target` resolved after the walk. */
	var callees:Array<String>;
}

/** What the walk learned about one lowered body. */
private typedef EscapingThrowFact = {
	/** Shared by every specialization of one source body. */
	final identity:String;

	final ownerContext:String;
	final sourcePath:String;

	/** Whether this body is a function literal, always run through a function value. */
	final literal:Bool;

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

/** Facts about every body, with each call's targets resolved. */
private typedef EscapingThrowProgram = {
	final facts:Array<EscapingThrowFact>;

	/** Methods and constructors that some body uses as a value. */
	final usedAsValue:Map<String, Bool>;
}

/**
	Find the throws that leave a body, and the first one that cannot be supported.

	A body that only passes a throw on is reported only when some runtime handler
	can receive it. Without a handler the program stops, and nothing is released.

	The three lists must be the complete lowered input, each in the order the
	caller wants violations reported.
**/
function analyzeEscapingThrows(functions:Array<CBodyFunctionInput>, constructors:Array<CBodyConstructorInput>,
		initializers:Array<CBodyInitializerInput>):CBodyEscapingThrows {
	final walker = new EscapingThrowWalker(functions, constructors);
	final labels:Map<String, String> = [];
	for (input in functions) {
		final identity = functionIdentity(input);
		final readable = input.readableDeclarationPath == null ? input.declarationPath : input.readableDeclarationPath;
		if (!labels.exists(identity))
			labels.set(identity, readable + "." + input.fieldName);
		walker.walkBody(identity, "function " + input.declarationPath + "." + input.fieldName + " body", input.sourcePath, false,
			unwrapFunction(input.expression));
	}
	for (input in constructors) {
		final path = CBodyConstructor.classPath(input.classReference);
		final identity = CBodyConstructor.id(path);
		if (!labels.exists(identity))
			labels.set(identity, path);
		walker.walkBody(identity, "constructor " + input.declarationPath + " body", input.sourcePath, false, unwrapFunction(input.expression));
	}
	for (input in initializers) {
		// An initializer value may itself be a function literal; walking the
		// expression as written makes that literal its own callable body.
		walker.walkBody(initializerIdentity(input.id), "function " + input.declarationPath + "." + input.displayName + " body", input.sourcePath, false,
			input.expression);
	}

	final program = walker.resolve();
	final facts = program.facts;
	final typedEscapes = escapingSet(program, fact -> fact.typedThrow);
	final dynamicEscapes = escapingSet(program, fact -> fact.dynamicThrow);
	var handled = false;
	function rejected(unsupported:CBodyUnsupportedCrossFunctionCatch):CBodyEscapingThrows
		return {unsupported: unsupported, unwound: [], literalUnwound: false};
	for (fact in facts) {
		for (call in fact.calls) {
			if (call.innermostTry == ETNone)
				continue;
			final typedCallee = reachedCallee(call, typedEscapes, labels);
			if (typedCallee != null)
				return rejected(report(fact, call, "cross-function-exception-propagation", typedCallee));
			final dynamicCallee = reachedCallee(call, dynamicEscapes, labels);
			if (dynamicCallee == null)
				continue;
			if (call.innermostTry == ETTyped)
				return rejected(report(fact, call, "cross-function-Dynamic-exception-to-typed-catch", dynamicCallee));
			handled = true;
		}
	}

	final unwound:Map<String, Bool> = [];
	var literalUnwound = false;
	for (fact in facts)
		if (handled ? dynamicEscapes.identities.exists(fact.identity) : fact.dynamicThrow) {
			unwound.set(fact.identity, true);
			literalUnwound = literalUnwound || fact.literal;
		}
	return {unsupported: null, unwound: unwound, literalUnwound: literalUnwound};
}

/**
	Walks lowered bodies and records their throws and calls.

	A class rather than module functions because the walk shares lookup tables
	(instance methods by name, cached class lineages, the program's classes,
	and the methods used as values) across every body, and the recursive walk
	needs them without threading them through every call.
**/
private class EscapingThrowWalker {
	final facts:Array<EscapingThrowFact> = [];

	final instanceMethodsByName:Map<String, Array<EscapingThrowInstanceMethod>> = [];

	/** Every lowered function identity (static or instance) by field name. */
	final functionsByName:Map<String, Array<String>> = [];

	final lineages:Map<String, Array<String>> = [];

	/** Classes that can have instances or methods: method owners, constructor classes, and `new` targets. */
	final programClasses:Array<ClassType> = [];

	final programClassPaths:Map<String, Bool> = [];

	final valueUses:Array<EscapingThrowTarget> = [];
	final instanceTargetCache:Map<String, Array<String>> = [];

	public function new(functions:Array<CBodyFunctionInput>, constructors:Array<CBodyConstructorInput>) {
		for (input in constructors)
			addProgramClass(input.classReference.get());
		for (input in functions) {
			final named = functionsByName.get(input.fieldName);
			if (named == null)
				functionsByName.set(input.fieldName, [functionIdentity(input)]);
			else if (!named.contains(functionIdentity(input)))
				named.push(functionIdentity(input));
			if (input.instanceOwner == null)
				continue;
			final owner = input.instanceOwner.get();
			addProgramClass(owner);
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
	public function walkBody(identity:String, ownerContext:String, sourcePath:String, literal:Bool, body:TypedExpr):Void {
		final fact:EscapingThrowFact = {
			identity: identity,
			ownerContext: ownerContext,
			sourcePath: sourcePath,
			literal: literal,
			typedThrow: false,
			dynamicThrow: false,
			calls: []
		};
		facts.push(fact);
		final catchTypes:Array<Array<Type>> = [];
		var literalOrdinal = 0;

		function walk(expression:TypedExpr):Void {
			CPhaseTiming.recordNodeVisit();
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
					// The called field is recorded as this call's target below,
					// so walk only its receiver; any other callee expression
					// (a local, a parenthesized closure) is walked as written.
					switch target.expr {
						case TField(receiver, _): walk(receiver);
						case _: walk(target);
					}
					for (argument in arguments)
						walk(argument);
					final called = callTarget(target);
					fact.calls.push({
						node: "TCall",
						target: called.bodies,
						runsValue: called.throughValue ? "indirect" : ((called.mayCallArguments && passesFunction(arguments)) ? "function-argument" : null),
						innermostTry: innermostTry(catchTypes),
						position: expression.pos,
						callees: []
					});
				case TNew(owner, _, arguments):
					addProgramClass(owner.get());
					for (argument in arguments)
						walk(argument);
					fact.calls.push({
						node: "TNew",
						target: ETTBodies(constructorTargets(owner.get())),
						runsValue: passesFunction(arguments) ? "function-argument" : null,
						innermostTry: innermostTry(catchTypes),
						position: expression.pos,
						callees: []
					});
				case TField(receiver, access):
					walk(receiver);
					final used = valueUse(access);
					if (used != null)
						valueUses.push(used);
				case _:
					TypedExprTools.iter(expression, walk);
			}
		}

		if (!literal)
			CPhaseTiming.recordBodyWalk();
		walk(body);
	}

	/**
		Resolve every call's targets, now that every class and value use is known.
	**/
	public function resolve():EscapingThrowProgram {
		for (fact in facts)
			for (call in fact.calls)
				call.callees = resolveTarget(call.target);
		final usedAsValue:Map<String, Bool> = [];
		for (used in valueUses)
			for (identity in resolveTarget(used))
				usedAsValue.set(identity, true);
		return {facts: facts, usedAsValue: usedAsValue};
	}

	/**
		Describe what a call reaches.

		A static method names one body, and `trace` names none. An instance
		method may dispatch to the same name on a related class. `super(...)`
		reaches the parent constructors. A `dynamic` method reaches its declared
		body and, because the value can be replaced, any function value. A
		function-typed field or local reaches only function values. A call by
		name on a `Dynamic` or anonymous value reaches every lowered function of
		that name and any function value.
	**/
	function callTarget(target:TypedExpr):EscapingThrowCallTarget {
		if (CStaticFunctionGraphCollector.isCompilerIntrinsicCall(target))
			return {bodies: ETTBodies([]), throughValue: false, mayCallArguments: false};
		return switch target.expr {
			case TField(_, FStatic(owner, field)):
				final method = field.get();
				final bodies = isMethod(method) ? ETTBodies([classPath(owner.get()) + "." + method.name]) : ETTBodies([]);
				{bodies: bodies, throughValue: !isFixedMethod(method), mayCallArguments: true};
			case TField(_, FInstance(owner, _, field)):
				memberCall(owner.get(), field.get());
			case TField(_, FClosure(owner, field)) if (owner != null):
				memberCall(owner.c.get(), field.get());
			case TField(_, FDynamic(name)):
				{bodies: ETTNamed(name), throughValue: true, mayCallArguments: true};
			case TField(_, FAnon(field)):
				{bodies: ETTNamed(field.get().name), throughValue: true, mayCallArguments: true};
			case TField(_, FEnum(_, _)):
				{bodies: ETTBodies([]), throughValue: false, mayCallArguments: false};
			case TConst(TSuper):
				switch TypeTools.follow(target.t) {
					case TInst(parent, _): {bodies: ETTBodies(constructorTargets(parent.get())), throughValue: false, mayCallArguments: true};
					case _: {bodies: ETTBodies([]), throughValue: true, mayCallArguments: true};
				}
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, null):
				callTarget(inner);
			case _:
				{bodies: ETTBodies([]), throughValue: true, mayCallArguments: true};
		};
	}

	/** A call to an instance member: its related methods, plus function values unless it is a fixed method. */
	function memberCall(owner:ClassType, field:ClassField):EscapingThrowCallTarget {
		return {
			bodies: isMethod(field) ? ETTInstance(owner, field.name) : ETTBodies([]),
			throughValue: !isFixedMethod(field),
			mayCallArguments: true
		};
	}

	/**
		The bodies that a field read, when it is not a call, turns into a value:
		a method closure, a static method reference, a constructor reference
		such as `Foo.new`, or a `dynamic` method, whose declared body is its
		initial value. A read by name on a `Dynamic` or anonymous value may
		produce any lowered method of that name. Reading a variable yields a
		value that some other body created, so it adds nothing.
	**/
	function valueUse(access:FieldAccess):Null<EscapingThrowTarget> {
		return switch access {
			case FStatic(owner, field) if (field.get().name == "new"):
				ETTBodies(constructorTargets(owner.get()));
			case FStatic(owner, field) if (isMethod(field.get())):
				ETTBodies([classPath(owner.get()) + "." + field.get().name]);
			case FInstance(owner, _, field) if (isMethod(field.get())):
				ETTInstance(owner.get(), field.get().name);
			case FClosure(owner, field) if (owner != null && isMethod(field.get())):
				ETTInstance(owner.c.get(), field.get().name);
			case FDynamic(name):
				ETTNamed(name);
			case FAnon(field):
				ETTNamed(field.get().name);
			case _:
				null;
		};
	}

	function resolveTarget(target:EscapingThrowTarget):Array<String> {
		return switch target {
			case ETTBodies(identities): identities;
			case ETTInstance(receiver, name): instanceTargets(receiver, name);
			case ETTNamed(name):
				final named = functionsByName.get(name);
				named == null ? [] : named;
		};
	}

	/**
		Instance methods named `name` that a receiver of static class
		`receiver` may dispatch to.

		A method's owner qualifies when it is the receiver's class, an ancestor,
		a subclass or implementation, or shares a program class with the
		receiver: `class Child extends Base implements Thrower` lets a `Thrower`
		call run the `go` that `Child` inherits from `Base`.
	**/
	function instanceTargets(receiver:ClassType, name:String):Array<String> {
		final receiverPath = classPath(receiver);
		final key = receiverPath + "." + name;
		final cached = instanceTargetCache.get(key);
		if (cached != null)
			return cached;
		final methods = instanceMethodsByName.get(name);
		final targets:Array<String> = [];
		if (methods != null) {
			final receiverLineage = lineage(receiver);
			final sharing = [
				for (candidate in programClasses)
					if (lineage(candidate).contains(receiverPath)) lineage(candidate)
			];
			for (method in methods) {
				var related = method.ownerLineage.contains(receiverPath) || receiverLineage.contains(method.ownerPath);
				for (candidateLineage in sharing)
					if (!related && candidateLineage.contains(method.ownerPath))
						related = true;
				if (related && !targets.contains(method.identity))
					targets.push(method.identity);
			}
		}
		instanceTargetCache.set(key, targets);
		return targets;
	}

	function addProgramClass(owner:ClassType):Void {
		final path = classPath(owner);
		if (!programClassPaths.exists(path)) {
			programClassPaths.set(path, true);
			programClasses.push(owner);
		}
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
	body that, outside a `try`, calls through a function value or passes a
	function argument.
**/
private function escapingSet(program:EscapingThrowProgram, throws:EscapingThrowFact->Bool):EscapingThrowSet {
	final facts = program.facts;
	final callersByCallee:Map<String, Array<EscapingThrowFact>> = [];
	final valueCallers:Array<EscapingThrowFact> = [];
	final reachableByValue:Map<String, Bool> = [];
	for (identity in program.usedAsValue.keys())
		reachableByValue.set(identity, true);
	for (fact in facts) {
		if (fact.literal)
			reachableByValue.set(fact.identity, true);
		for (call in fact.calls) {
			if (call.innermostTry != ETNone)
				continue;
			final callees = call.callees;
			if (call.runsValue != null)
				valueCallers.push(fact);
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

/**
	Name the escaping body a call reaches, or `null`.

	A known target is named by its readable path. Otherwise the call is
	`indirect` (through a function value) or `function-argument` (it passes a
	function that may run one).
**/
private function reachedCallee(call:EscapingThrowCallSite, escaping:EscapingThrowSet, labels:Map<String, String>):Null<String> {
	for (callee in call.callees) {
		if (escaping.identities.exists(callee)) {
			final label = labels.get(callee);
			return label == null ? callee : label;
		}
	}
	return escaping.reachableByValue ? call.runsValue : null;
}

/** Whether any argument is a function value that the callee may call. */
private function passesFunction(arguments:Array<TypedExpr>):Bool {
	for (argument in arguments)
		switch TypeTools.follow(argument.t) {
			case TFun(_, _):
				return true;
			case _:
		}
	return false;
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
function functionIdentity(input:{final declarationPath:String; final fieldName:String;}):String {
	return input.declarationPath + "." + input.fieldName;
}

/** Name the body of one static field value or class initializer. */
function initializerIdentity(id:String):String
	return "initializer." + id;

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

/** Any method, including a `dynamic` one, whose declared body is a lowered function. */
private function isMethod(field:ClassField):Bool {
	return switch field.kind {
		case FMethod(_): true;
		case _: false;
	};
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

/**
	Structural identity of class, enum, and abstract types; anything else is not identical.

	Only typedefs, lazy types, and resolved type variables are followed. Haxe's
	full `follow` also unwraps `Null<T>`, but the lowering gives `Null<Int>` and
	`Int` different representations, so they must not count as identical.
**/
private function sameType(left:Type, right:Type):Bool {
	return switch [followAliases(left), followAliases(right)] {
		case [TInst(a, aParams), TInst(b, bParams)]: sameDeclaration(a.get(), b.get()) && sameParameters(aParams, bParams);
		case [TEnum(a, aParams), TEnum(b, bParams)]: sameDeclaration(a.get(), b.get()) && sameParameters(aParams, bParams);
		case [TAbstract(a, aParams), TAbstract(b, bParams)]: sameDeclaration(a.get(), b.get()) && sameParameters(aParams, bParams);
		case _:
			false;
	};
}

private function followAliases(type:Type):Type {
	var current = type;
	while (true) {
		switch current {
			case TMono(reference):
				final resolved = reference.get();
				if (resolved == null)
					return current;
				current = resolved;
			case TLazy(force):
				current = force();
			case TType(_, _):
				current = TypeTools.follow(current, true);
			case _:
				return current;
		}
	}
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

/**
	Whether the lowering represents values of `type` as `Dynamic`.

	The lowering represents an abstract that is not `@:coreType` by its
	underlying type, so `Any` (an abstract over `Dynamic`) is a Dynamic value:
	its throw unwinds to a contained runtime frame, and a catch of that type
	is a catch-all. Following abstracts here keeps the pass in step with that.
**/
private function isDynamic(type:Type):Bool {
	return switch TypeTools.followWithAbstracts(type) {
		case TDynamic(_): true;
		case _: false;
	};
}
#end
