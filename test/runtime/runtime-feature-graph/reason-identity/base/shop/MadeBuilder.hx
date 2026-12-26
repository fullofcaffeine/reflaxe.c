package shop;

#if macro
import haxe.macro.Context;
import haxe.macro.Expr;

/** Makes one field whose body is in this file, not in the file of its class. */
class MadeBuilder {
	public static function build():Array<Field> {
		final fields = Context.getBuildFields();
		final made = macro class {
			public static function joined(left:String, right:String):String {
				return left + "+" + right;
			}
		};
		return fields.concat(made.fields);
	}
}
#end
