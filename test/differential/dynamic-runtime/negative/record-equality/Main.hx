/** One alias for the only untyped boundary that this fixture needs. */
private typedef ReferenceDynamic = Dynamic;

/**
	Reject the comparison of two records that are stored in `Dynamic`.

	Eval answers true here because both values are the same object. Generated C
	copies a record into a new wrapper at each conversion, so it cannot know that.
	A wrong false would be silent; the compiler must stop instead. This case can
	become a positive one when a record keeps its identity in `Dynamic`.
**/
class Main {
	static function main():Void {
		final record = {x: 1};
		final first:ReferenceDynamic = record;
		final second:ReferenceDynamic = record;
		Sys.println(first == second ? "same" : "different");
	}
}
