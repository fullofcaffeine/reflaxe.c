package reflaxe.c.frontend;

#if (macro || reflaxe_runtime)
import reflaxe.c.CContentDigest.sha256Hex;
import reflaxe.c.CSingleRequestMode;
import haxe.macro.Context;
import haxe.macro.Expr.Position;
import haxe.macro.Type.TypedExpr;
import haxe.macro.TypedExprTools;
import reflaxe.c.CPhaseTiming;
import sys.io.File;

private typedef CachedTypedFunctionPosition = {
	final owned:Bool;
	final min:Int;
	final max:Int;
}

/** Source identity shared by functions captured in one normalization request. */
private typedef FunctionSourceIdentity = {
	final digest:String;
	final length:Int;
}

/**
	Carries one request's already-computed function identity inputs into lowering.

	Frontend provenance must inspect the complete typed tree to repair positions
	that Haxe's server can reuse. Body replay needs the same canonical tree text
	and expression order. Keeping those request-local values together avoids a
	second print and traversal without making them persistent cache authority.
**/
typedef TypedFunctionSourcePlan = {
	/** The stable typed-tree text that both provenance and replay identity use. */
	final canonicalTypedExpressionText:String;

	/** The typed tree's positions in deterministic traversal order for this request. */
	final expressionPositions:Array<Position>;

	/** Maps reused compiler positions to the matching positions in current source bytes. */
	final positionOverrides:Map<String, Position>;
}

/**
	Keeps exact typed-function positions stable across Haxe server cache reuse.

	The pinned frontend can retain the same typed tree while changing positions
	for its outer function, a one-expression body, or a parenthesized child. This
	owner remembers only byte offsets from the first authoritative request. Its
	key contains the exact source bytes and canonical typed tree, so a source or
	semantic edit cannot reuse stale positions. Macro-generated positions from a
	different file remain compiler-owned and are never rewritten here.
**/
class TypedFunctionSourceProvenance {
	final sourcesByFile:Map<String, FunctionSourceIdentity> = [];
	final contentDigests:Null<SourceContentDigest>;

	/**
		Own one request's file identities, separate from the persistent position cache.

		An instance bounds reuse to one normalization pass. A new pass reads current
		bytes again, including edits received by the same compilation server.
		The optional digest owner shares equal-byte hashing, never file snapshots.
	**/
	public function new(?contentDigests:SourceContentDigest) {
		this.contentDigests = contentDigests;
	}

	static inline final CACHE_SCHEMA = 1;
	static inline final MAX_CACHE_ENTRIES = 4096;

	#if (eval && macro)
	@:persistent
	#end
	static var cacheByContent:Map<String, Array<CachedTypedFunctionPosition>> = [];

	#if (eval && macro)
	@:persistent
	#end
	static var cacheInsertionOrder:Array<String> = [];

	/**
		Return the position replacements needed for a reused typed tree.

		The traversal is structural and deterministic. If one cached compiler shape
		collapses distinct authored ranges onto the same current position, recovery
		fails instead of choosing a plausible but incorrect source span.

		`CSingleRequestMode` returns an empty plan. The first request of a process
		always has authoritative positions, and nobody reads the text or the order.
	**/
	public function plan(declarationPath:String, fieldName:String, declarationPosition:Position, expression:TypedExpr):TypedFunctionSourcePlan {
		if (CSingleRequestMode.isActive())
			return {canonicalTypedExpressionText: "", expressionPositions: [], positionOverrides: []};
		final positions:Array<Position> = [];
		function visit(value:TypedExpr):Void {
			CPhaseTiming.recordNodeVisit();
			positions.push(value.pos);
			TypedExprTools.iter(value, visit);
		}
		CPhaseTiming.recordBodyWalk();
		visit(expression);
		final canonicalText = canonicalTypedExpressionText(expression);
		final declarationInfo = Context.getPosInfos(declarationPosition);
		final source = sourceIdentity(declarationInfo.file);
		if (source == null) {
			return {
				canonicalTypedExpressionText: canonicalText,
				expressionPositions: positions,
				positionOverrides: []
			};
		}
		final key = [
			Std.string(CACHE_SCHEMA),
			declarationPath,
			fieldName,
			source.digest,
			canonicalText
		].join("\n");
		final previous = cacheByContent.get(key);
		final hasPrevious = previous != null;
		final cached:Array<CachedTypedFunctionPosition> = previous == null ? [] : previous;
		if (hasPrevious && cached.length != positions.length)
			throw new haxe.Exception('typed function `$declarationPath.$fieldName` changed source-position arity under one semantic cache key');

		final result:Map<String, Position> = [];
		for (index in 0...positions.length) {
			final current = positions[index];
			final currentInfo = Context.getPosInfos(current);
			final remembered:CachedTypedFunctionPosition = if (hasPrevious) cached[index] else {
				owned: currentInfo.file == declarationInfo.file,
				min: currentInfo.min,
				max: currentInfo.max
			};
			if (!hasPrevious)
				cached.push(remembered);
			if (remembered.owned != (currentInfo.file == declarationInfo.file))
				throw new haxe.Exception('typed function `$declarationPath.$fieldName` changed source-file ownership under Haxe server reuse');
			if (!remembered.owned)
				continue;
			if (remembered.min < 0 || remembered.max < remembered.min || remembered.max > source.length)
				throw new haxe.Exception('typed function `$declarationPath.$fieldName` retained an invalid source-position offset');
			// A first capture has already retained and checked these exact current ranges.
			// The resolver uses current positions when no replacement exists; only warm
			// recovery needs the map and its distinct-remembered-range collision check.
			if (!hasPrevious)
				continue;
			// Preserve the current compiler value when its exact range already matches.
			// Only a restored warm-server range needs a new Position allocation.
			final position = currentInfo.min == remembered.min && currentInfo.max == remembered.max ? current : Context.makePosition({
				file: declarationInfo.file,
				min: remembered.min,
				max: remembered.max
			});
			final currentKey = currentInfo.file + "\n" + currentInfo.min + ":" + currentInfo.max;
			final existing = result.get(currentKey);
			if (existing != null) {
				final existingInfo = Context.getPosInfos(existing);
				if (existingInfo.file != declarationInfo.file || existingInfo.min != remembered.min || existingInfo.max != remembered.max)
					throw new haxe.Exception('typed function `$declarationPath.$fieldName` collapsed distinct source positions under Haxe server reuse');
			}
			result.set(currentKey, position);
		}
		// Publish only after every range and collision check succeeds.
		if (!hasPrevious)
			remember(key, cached);
		return {
			canonicalTypedExpressionText: canonicalText,
			expressionPositions: positions,
			positionOverrides: result
		};
	}

	/** Hash each readable file once; failed reads remain retryable within the request. */
	function sourceIdentity(file:String):Null<FunctionSourceIdentity> {
		final existing = sourcesByFile.get(file);
		if (existing != null)
			return existing;
		final bytes = try {
			File.getBytes(file);
		} catch (_:haxe.Exception) {
			return null;
		}
		final source:FunctionSourceIdentity = {digest: contentDigests == null ? sha256Hex(bytes) : contentDigests.digest(file, bytes), length: bytes.length};
		sourcesByFile.set(file, source);
		return source;
	}

	/** Build the exact key used by request-local source-span resolvers. */
	public static function exactPositionKey(position:Position):String {
		final info = Context.getPosInfos(position);
		return info.file + "\n" + info.min + ":" + info.max;
	}

	static function remember(key:String, positions:Array<CachedTypedFunctionPosition>):Void {
		cacheByContent.set(key, positions);
		cacheInsertionOrder.push(key);
		while (cacheInsertionOrder.length > MAX_CACHE_ENTRIES) {
			final oldest = cacheInsertionOrder.shift();
			if (oldest != null)
				cacheByContent.remove(oldest);
		}
	}

	/** Remove process-local variable numbers without weakening typed structure. */
	@:noCompletion
	public static function canonicalTypedExpressionText(expression:TypedExpr):String {
		final variableIds:Map<String, Int> = [];
		var nextVariableId = 0;
		function stable(originalId:String):Int {
			var stableId = variableIds.get(originalId);
			if (stableId == null) {
				stableId = nextVariableId++;
				variableIds.set(originalId, stableId);
			}
			return stableId;
		}
		final angleMarker = ~/\[(Arg|Local|Var) ([^<\r\n]+)<([0-9]+)>/g;
		final angleCanonical = mapWithinLines(TypedExprTools.toString(expression, false), angleMarker, marker -> {
			return "[" + marker.matched(1) + " " + marker.matched(2) + "<" + stable(marker.matched(3)) + ">";
		});
		final parenthesizedMarker = ~/\[(Local|Var) ([^(\r\n]+)\(([0-9]+)\):/g;
		return mapWithinLines(angleCanonical, parenthesizedMarker, marker -> {
			return "[" + marker.matched(1) + " " + marker.matched(2) + "(" + stable(marker.matched(3)) + "):";
		});
	}

	/** Texts at most this long take one `EReg.map` call; longer texts are split. */
	static inline final MARKER_SPLIT_THRESHOLD = 8192;

	/** The approximate block length used once a text is split. */
	static inline final MARKER_BLOCK_LENGTH = 2048;

	/**
		Apply `pattern.map` to `text`, one block of whole lines at a time.

		Precondition: `pattern` must never match or examine a `\r` or `\n`. That
		means no such character in a literal or class, no `.`, no `^` or `$`, and no
		lookaround. Both marker patterns above qualify, so no match crosses a
		line break, and mapping consecutive blocks of whole lines in order gives
		exactly the same text, and calls `replace` in the same order, as one call
		on the whole text.

		Why split at all: the pinned Eval's native `EReg.map` re-checks that the
		rest of the text is valid UTF-8 at every match, so its cost grows with
		the square of the text length. On one 139,000-character printed
		function it spent about 75 ms, against 10 ms for printing the function
		itself (haxe_c-wlap.4). Blocks of about 2,048 characters made such
		functions several times faster. Below about 8,192 characters the extra
		block handling costs more than it saves, so shorter texts take the
		original single call.
	**/
	static function mapWithinLines(text:String, pattern:EReg, replace:EReg->String):String {
		if (text.length <= MARKER_SPLIT_THRESHOLD)
			return pattern.map(text, replace);
		final mapped = new StringBuf();
		var start = 0;
		while (start < text.length) {
			var end = start + MARKER_BLOCK_LENGTH;
			if (end >= text.length)
				end = text.length;
			else {
				final lineEnd = text.indexOf("\n", end);
				end = lineEnd < 0 ? text.length : lineEnd + 1;
			}
			mapped.add(pattern.map(text.substring(start, end), replace));
			start = end;
		}
		return mapped.toString();
	}
}
#else
class TypedFunctionSourceProvenance {}
#end
