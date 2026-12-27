package nominal.cache;

/**
	Supplies a class in a package of two parts for `NominalCacheProbe`.

	No type parameter and no constant type argument can print such a name, so the
	compiler can recognize this class again from its name alone.
**/
class NominalCacheLongName {
	/** A scalar field makes the class layout observable to the type classifier. */
	public final value:Int;

	/** Store the value without introducing an unrelated runtime dependency. */
	public function new(value:Int) {
		this.value = value;
	}
}
