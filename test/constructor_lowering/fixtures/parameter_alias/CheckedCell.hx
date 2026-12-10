/** Stores independent scalar values for nullable-local reload checks. */
final class CheckedCell {
	/** First scalar read before and after the unrelated call. */
	public final left:Int;

	/** Second scalar read after the unrelated call. */
	public final right:Int;

	/** Initialize both values before exposing this object. */
	public function new(left:Int, right:Int) {
		this.left = left;
		this.right = right;
	}
}
