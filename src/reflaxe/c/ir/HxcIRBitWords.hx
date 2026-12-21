package reflaxe.c.ir;

/**
	Small fixed-width bit sets stored as arrays of 32-bit `Int` words.

	An analysis that numbers its facts `0, 1, 2, ...` can keep "which facts
	hold here?" as one bit per fact instead of one string-keyed map entry per
	fact. Bit `n` lives in word `n >> 5`, at position `n & 31` inside that
	word. A set of 40 facts therefore needs two words; the first holds facts
	0 to 31.

	These helpers are module-level functions rather than static members of a
	class because they keep no state: a set is just the caller's
	`Array<Int>`. The query and update helpers are `inline`, because on the
	pinned Eval interpreter a call costs more than the shift and mask it would
	wrap (Eval cost rule 2 in `docs/test-performance.md`).

	## 32-bit words on Eval

	Eval's `Int` is a signed 32-bit value, so `1 << 31` is negative. A test
	must therefore ask whether a masked word is `!= 0`, never whether it is
	`> 0`. A helper that fills a set to "every fact" would also need a
	remainder mask for the last, partly used word; no current caller needs a
	full set, so none is provided. `CBodyControlFlow` keeps its own private
	copies of these operations, including that full-set helper, for its
	dominator and post-dominator sets.
**/
/** How many words hold `bitCount` bits. */
inline function bitWordCount(bitCount:Int):Int
	return (bitCount + 31) >> 5;

/** A new set of `wordCount` words with no bit set. */
function emptyBitWords(wordCount:Int):Array<Int>
	return [for (_ in 0...wordCount) 0];

/** Add bit `index` to `words`. The set must be wide enough to hold it. */
inline function setBit(words:Array<Int>, index:Int):Void {
	final wordIndex = index >> 5;
	words[wordIndex] = words[wordIndex] | (1 << (index & 31));
}

/** Whether bit `index` is in `words`. Sign-safe for bit 31 of a word. */
inline function hasBit(words:Array<Int>, index:Int):Bool
	return (words[index >> 5] & (1 << (index & 31))) != 0;
