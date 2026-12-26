package reflaxe.c.lowering;

#if (macro || reflaxe_runtime)
import haxe.macro.Context;
import haxe.macro.Type;
import haxe.macro.TypedExprTools;
import reflaxe.c.CPhaseTiming;
import reflaxe.c.CUtf8Order;

/**
	Decide when a value read from a field or a variable needs its own reference.

	What: a read such as `o.xs` gives an expression the object that the field
	holds, but not a reference of its own. In `use(o.xs, o.reset())` the second
	argument can give the field a new value. That releases the first argument
	before `use` reads it.

	Why: a reference for every field read would be safe, but most reads do not
	need it. This module owns the two questions that find the others, so the
	lowering code only asks and then retains.

	How: `discover` looks once at all function bodies and lists the fields that
	any code replaces after construction. `runsOtherCode` looks at one expression
	and tells whether it can start code that could make such a replacement.
	`replacedLocals` answers the same question for the variables of one function.
	The answers may be too careful, never too optimistic.
**/
class CBodyFieldReplacement {
	final fields:Map<String, Bool> = [];

	/** Field names that a write through `Dynamic` can reach in any class. */
	final dynamicNames:Map<String, Bool> = [];

	public function new() {}

	/**
		Record each class field that this body gives a new value.

		The first value that a constructor gives to its own field does not replace
		anything that other code can hold, so `inConstructor` leaves those out.
	**/
	public function discover(body:TypedExpr, inConstructor:Bool):Void {
		function visit(expression:TypedExpr):Void {
			CPhaseTiming.recordNodeVisit();
			switch expression.expr {
				case TBinop(OpAssign | OpAssignOp(_), target, _):
					recordTarget(target, inConstructor);
				case _:
			}
			TypedExprTools.iter(expression, visit);
		}
		CPhaseTiming.recordBodyWalk();
		visit(body);
	}

	/** Tell whether some code can replace the value of this field. */
	public function canReplace(field:ClassField):Bool
		return fields.exists(fieldKey(field)) || dynamicNames.exists(field.name);

	/** List the facts in a fixed order. A cached function is valid only for the same list. */
	public function revision():String {
		final names = [for (key in fields.keys()) key].concat([for (name in dynamicNames.keys()) 'dynamic:$name']);
		names.sort(CUtf8Order.compare);
		return names.join("\n");
	}

	/**
		Tell whether this expression can start code that replaces a field.

		A call to a function of the program can, and so can a callback, a
		constructor, or a conversion that calls `toString`. The body of a function
		literal does not run here, so it does not count.
	**/
	public static function runsOtherCode(expression:TypedExpr):Bool {
		var found = false;
		function visit(current:TypedExpr):Void {
			if (found)
				return;
			CPhaseTiming.recordNodeVisit();
			switch current.expr {
				case TFunction(_):
					return;
				case TCall(callee, arguments) if (!isQuietCall(callee, arguments)):
					found = true;
				case TNew(_, _, _):
					found = true;
				case TBinop(OpAssign | OpAssignOp(_), target, _) if (!isLocal(target)):
					found = true;
				case TBinop(OpAdd | OpAssignOp(OpAdd), left, right) if (!isPlainValue(left.t) || !isPlainValue(right.t)):
					found = true;
				case _:
			}
			TypedExprTools.iter(current, visit);
		}
		visit(expression);
		return found;
	}

	/**
		Tell whether the result of this expression holds nothing of its operands.

		A number and a Bool are plain copies. An Array element read makes a copy
		with its own references. A field of a record, by contrast, is still a part
		of the record that the expression read.
	**/
	public static function returnsOwnValue(expression:TypedExpr):Bool
		return switch expression.expr {
			case TArray(_, _): true;
			case _:
				switch Context.follow(expression.t) {
					case TAbstract(reference, _): isNumberOrBool(reference);
					case _: false;
				}
		};

	/**
		List the variables that can get a new value inside an expression that uses them.

		There are two forms. In `t + run(() -> t = "new")` a callback makes the
		change, so the value is `false`: the variable is only at risk while the
		expression runs other code. In `t + (t = "new")` the expression makes the
		change itself, and the value is `true`. Haxe usually moves the second form
		to its own statement, but `@:analyzer(ignore)` keeps it.
	**/
	public static function replacedLocals(body:TypedExpr):Map<Int, Bool> {
		final result:Map<Int, Bool> = [];
		function record(target:TypedExpr, nested:Bool):Void {
			switch target.expr {
				case TLocal(variable):
					if (nested || !result.exists(variable.id))
						result.set(variable.id, nested);
				case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _) | TField(inner, FAnon(_)):
					record(inner, nested);
				case _:
			}
		}
		function visit(expression:TypedExpr, open:Bool, inCallback:Bool):Void {
			CPhaseTiming.recordNodeVisit();
			switch expression.expr {
				case TFunction(value):
					visit(value.expr, false, true);
				case TBinop(OpAssign | OpAssignOp(_), target, value):
					if (open || inCallback)
						record(target, open && !inCallback);
					final keepsOperand = open || !isLocal(target);
					visit(target, keepsOperand, inCallback);
					visit(value, keepsOperand, inCallback);
				case TParenthesis(_) | TMeta(_, _) | TCast(_, _) | TBlock(_) | TVar(_, _) | TIf(_, _, _) | TSwitch(_, _, _) | TWhile(_, _, _) |
					TFor(_, _, _) | TTry(_, _) | TReturn(_) | TThrow(_):
					TypedExprTools.iter(expression, child -> visit(child, open, inCallback));
				case _:
					TypedExprTools.iter(expression, child -> visit(child, true, inCallback));
			}
		}
		CPhaseTiming.recordBodyWalk();
		visit(body, false, false);
		return result;
	}

	function recordTarget(target:TypedExpr, inConstructor:Bool):Void {
		switch target.expr {
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _):
				recordTarget(inner, inConstructor);
			case TField(receiver, FInstance(_, _, field)):
				if (!inConstructor || !isThis(receiver))
					fields.set(fieldKey(field.get()), true);
			case TField(_, FStatic(_, field)):
				fields.set(fieldKey(field.get()), true);
			case TField(receiver, FAnon(_)):
				// `o.record.list = value` releases a part of what `o.record` holds.
				recordTarget(receiver, false);
			case TField(_, FDynamic(name)):
				dynamicNames.set(name, true);
			case _:
		}
	}

	/** Recognize standard calls that never call back into the program. */
	static function isQuietCall(callee:TypedExpr, arguments:Array<TypedExpr>):Bool
		return switch callee.expr {
			case TParenthesis(inner) | TMeta(_, inner): isQuietCall(inner, arguments);
			case TField(_, FEnum(_, _)): true;
			case TField(_, FInstance(owner, _, _) | FStatic(owner, _)):
				final type = owner.get();
				switch type.pack.concat([type.name]).join(".") {
					case "Array" | "String" | "Math" | "haxe.io.Bytes": !Lambda.exists(arguments, argument -> isFunction(argument.t));
					case "Std" | "Sys": !Lambda.exists(arguments, argument -> !isPlainValue(argument.t));
					case _: false;
				}
			case _: false;
		};

	/** Numbers, Bool and String become text without a call into the program. */
	static function isPlainValue(type:Type):Bool
		return switch Context.follow(type) {
			case TAbstract(reference, _): isNumberOrBool(reference);
			case TInst(reference, _): reference.toString() == "String";
			case _: false;
		};

	static function isNumberOrBool(reference:Ref<AbstractType>):Bool
		return switch reference.toString() {
			case "Int" | "Float" | "Bool" | "UInt": true;
			case _: false;
		};

	static function isFunction(type:Type):Bool
		return switch Context.follow(type) {
			case TFun(_, _): true;
			case _: false;
		};

	static function isLocal(expression:TypedExpr):Bool
		return switch expression.expr {
			case TLocal(_): true;
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): isLocal(inner);
			case _: false;
		};

	static function isThis(expression:TypedExpr):Bool
		return switch expression.expr {
			case TConst(TThis): true;
			case TParenthesis(inner) | TMeta(_, inner) | TCast(inner, _): isThis(inner);
			case _: false;
		};

	/** Name one declaration. The name alone would mix equal fields of different classes. */
	static function fieldKey(field:ClassField):String {
		final position = Context.getPosInfos(field.pos);
		final file = position.file.split("\\").join("/");
		return field.name + ":" + file.substr(file.lastIndexOf("/") + 1) + ":" + position.min;
	}
}
#end
