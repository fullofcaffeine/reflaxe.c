/**
	Hosts the build macro that defines `HostCompanion` for the copied-metadata case.
**/
@:build(CopiedGen.build())
@:hostLabel(3)
class CopiedHost {
	/** Returns the companion's number, so the generated program uses both. */
	public static function value():Int {
		return HostCompanion.value() + CopiedBase.tag();
	}
}
