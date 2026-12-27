package reflaxe.c.ast;

import reflaxe.c.ast.CAST;

/**
	Finds a C local that a function body uses outside the block that declares it.

	**What.** A C local exists from its declaration to the closing brace of the
	block around it. `firstUseOutsideScope` returns the name of the first local that
	the body uses before or after that range, or `null` when every use is valid.

	**Why.** The body emitter turns a graph of blocks into nested C. A mistake in
	that step can print code in the wrong pair of braces. The C compiler then
	reports an undeclared identifier in generated code, which tells a Haxe author
	nothing. The emitter runs this check on each finished body, so the build stops
	with an internal compiler error before it writes a file.

	**How.** One walk visits each statement and expression once, in source order,
	and counts the visible declarations of each name. A name that is not visible can
	be a function, a global, or an enum constant, so the walk only remembers it. At
	the end, a remembered name is wrong only if this body also declares it. This
	needs no list of globals, and names of locals are unique in one function.

	The state belongs to one walk, so use a new instance for each body. That is also
	why this is a class and not a module function with six parameters.
**/
class CLocalScopeCheck {
	/** Visible declarations per name. A count, because an inner block can repeat a name. */
	final visible:Map<String, Int> = [];

	/** Every name that the body declares anywhere. */
	final declared:Map<String, Bool> = [];

	/** Names used while not visible, in order of first use, and the same names for lookup. */
	final unresolved:Array<String> = [];

	final unresolvedNames:Map<String, Bool> = [];

	/** Names declared in the open blocks. A block ends by removing its own names. */
	final openNames:Array<String> = [];

	/** Statements and expressions visited: the exact cost of the walk, without a clock. */
	public var visitedNodes(default, null):Int = 0;

	public function new() {}

	/** Return the first misplaced local in source order, or `null` for a correct body. */
	public function firstUseOutsideScope(body:CStmt):Null<String> {
		visitStatement(body);
		for (name in unresolved)
			if (declared.exists(name))
				return name;
		return null;
	}

	function visitStatement(statement:CStmt):Void {
		visitedNodes++;
		switch statement {
			case SEmpty | SComment(_) | SLineDirective(_) | SBreak | SContinue | SGoto(_):
			case SExpr(value):
				visitExpression(value);
			case SDecl(declaration):
				visitDeclaration(declaration);
			case SBlock(statements):
				visitBlock(statements);
			case SIf(condition, thenBranch, elseBranch):
				visitExpression(condition);
				visitScoped(thenBranch);
				if (elseBranch != null)
					visitScoped(elseBranch);
			case SWhile(condition, body):
				visitExpression(condition);
				visitScoped(body);
			case SDoWhile(body, condition):
				// C ends the scope of the body before it reads the condition.
				visitScoped(body);
				visitExpression(condition);
			case SFor(init, condition, step, body):
				final scope = openNames.length;
				if (init != null)
					visitStatement(init);
				if (condition != null)
					visitExpression(condition);
				if (step != null)
					visitExpression(step);
				visitScoped(body);
				closeScope(scope);
			case SSwitch(value, cases):
				visitExpression(value);
				// The printer gives each case its own braces.
				for (item in cases) {
					for (label in item.values)
						visitExpression(label);
					visitBlock(item.body);
				}
			case SReturn(value):
				if (value != null)
					visitExpression(value);
			case SLabel(_, labeled):
				visitStatement(labeled);
		}
	}

	/** A controlled statement is its own C block, also when it has no braces. */
	function visitScoped(statement:CStmt):Void {
		final scope = openNames.length;
		visitStatement(statement);
		closeScope(scope);
	}

	function visitBlock(statements:Array<CStmt>):Void {
		final scope = openNames.length;
		for (statement in statements)
			visitStatement(statement);
		closeScope(scope);
	}

	function closeScope(start:Int):Void {
		while (openNames.length > start) {
			final name = openNames.pop();
			if (name == null)
				return;
			final count = visible.get(name);
			if (count != null)
				visible.set(name, count - 1);
		}
	}

	/** The name is visible in its own initializer, as in C. Array sizes come before it. */
	function visitDeclaration(declaration:CVariableDecl):Void {
		visitDeclarator(declaration.declarator);
		if (declaration.initializer != null)
			visitInitializer(declaration.initializer);
	}

	function visitDeclarator(declarator:CDeclarator):Void {
		switch declarator {
			case DName(name):
				if (name != null)
					declare(name.value);
			case DArray(inner, bound, _):
				switch bound {
					case ABFixed(size) | ABStaticMinimum(size): visitExpression(size);
					case ABIncomplete | ABVariable:
				}
				visitDeclarator(inner);
			case DPointer(inner, _) | DFunction(inner, _) | DGroup(inner) | DAttributed(inner, _):
				visitDeclarator(inner);
		}
	}

	function declare(name:String):Void {
		final count = visible.get(name);
		visible.set(name, count == null ? 1 : count + 1);
		declared.set(name, true);
		openNames.push(name);
	}

	function visitInitializer(initializer:CInitializer):Void {
		switch initializer {
			case IExpr(value):
				visitExpression(value);
			case IList(items):
				for (item in items) {
					for (designator in item.designators)
						switch designator {
							case DField(_):
							case DIndex(index): visitExpression(index);
						}
					visitInitializer(item.value);
				}
		}
	}

	function visitExpression(expression:CExpr):Void {
		visitedNodes++;
		switch expression {
			case EIdentifier(name):
				use(name.value);
			case EInt(_) | EFloat(_) | EString(_) | EChar(_) | EBool(_) | ENull | ESizeOfType(_, _) | EAlignOfType(_, _) | EOffsetOf(_, _, _):
			case EUnary(_, value) | EMember(value, _, _) | ECast(_, _, value) | EParen(value):
				visitExpression(value);
			case EBinary(_, left, right) | EIndex(left, right):
				visitExpression(left);
				visitExpression(right);
			case EConditional(condition, thenValue, elseValue):
				visitExpression(condition);
				visitExpression(thenValue);
				visitExpression(elseValue);
			case ECall(callee, args):
				visitExpression(callee);
				for (argument in args)
					visitExpression(argument);
			case ECompoundLiteral(_, _, initializer):
				visitInitializer(initializer);
			case EGenericSelection(control, associations):
				visitExpression(control);
				for (association in associations)
					visitExpression(association.expression);
		}
	}

	function use(name:String):Void {
		final count = visible.get(name);
		if (count != null && count > 0)
			return;
		if (unresolvedNames.exists(name))
			return;
		unresolvedNames.set(name, true);
		unresolved.push(name);
	}
}
