import haxe.macro.Context;
import haxe.macro.Expr;

/**
	Defines `HostCompanion` for the copied-metadata case.

	The companion copies every metadata entry of `CopiedBase` and returns the
	number in `CopiedHost`'s `@:hostLabel`, so an edit of the host must change
	the companion's generated C.
**/
class CopiedGen {
	/** Build macro for `CopiedHost`; leaves the host's own fields unchanged. */
	public static function build():Array<Field> {
		final host = Context.getLocalClass().get();
		final label = switch host.meta.extract(":hostLabel")[0].params[0].expr {
			case EConst(CInt(value)): Std.parseInt(value);
			case _: Context.error(":hostLabel needs an integer", host.pos);
		};
		final base = switch Context.getType("CopiedBase") {
			case TInst(reference, _): reference.get();
			case _: Context.error("CopiedBase must be a class", host.pos);
		};
		final position = Context.currentPos();
		Context.defineType({
			pack: [],
			name: "HostCompanion",
			pos: position,
			meta: base.meta.get(),
			kind: TDClass(),
			fields: [
				{
					name: "value",
					access: [APublic, AStatic],
					kind: FFun({args: [], ret: macro :Int, expr: macro return $v{label}}),
					pos: position
				}
			]
		});
		return Context.getBuildFields();
	}
}
