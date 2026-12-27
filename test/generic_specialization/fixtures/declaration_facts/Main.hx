import kind.T;
import pack.Shapes;
import pack.deep.Kept;

/** Uses every example, so that the probe can ask about it. */
class Main {
	static function id<T>(value:T):T
		return value;

	static function kind<T>(value:T):T
		return value;

	static function main():Void {
		final real:id.T = null;
		final only:kind.T = Only;
		id(real);
		kind(only);
		final alias:Alias = new Shapes<Int>();
		trace(new Fixed<3>(), new Fixed<"hape">(), (null : I3), (null : Shape));
		trace(alias.value, (null : Drawable), (null : Pair<Int, Bool>), (null : Meters));
	}
}
