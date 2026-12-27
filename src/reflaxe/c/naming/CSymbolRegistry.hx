package reflaxe.c.naming;

import haxe.Json;
import haxe.crypto.Sha256;
import haxe.io.Bytes;
import reflaxe.c.CContentDigest.sha256Hex;
#if (macro || reflaxe_runtime)
import reflaxe.c.CPhaseTiming;
import reflaxe.c.CPhaseTiming.CDetailTimingId;
import reflaxe.c.CPhaseTiming.CProfileCounterId;
#end
import reflaxe.c.CDiagnostic.CDiagnosticId;
import reflaxe.c.ast.CAST.CIdentifier;
import reflaxe.c.naming.CSymbolRequest.CSymbolKind;
import reflaxe.c.naming.CSymbolRequest.CSymbolNamespace;
import reflaxe.c.naming.CSymbolRequest.CSymbolVisibility;

/**
	Defines deterministic C naming and its bounded warm-request reuse contract.

	Every compilation still registers and validates its complete set of semantic
	name requests. When that canonical set exactly matches the preceding
	successful request, the registry can reuse the already finalized C spellings
	instead of repeating candidate construction and collision resolution.
**/
typedef CSymbolNamespaceRecord = {
	final kind:String;
	final scope:String;
}

typedef CSymbolRecord = {
	final semanticKey:String;
	final sourceSymbol:String;
	final kind:String;
	final namespace:CSymbolNamespaceRecord;
	final visibility:String;
	final naming:String;
	final requestedName:Null<String>;
	final readableName:Array<String>;
	final baseName:String;
	final cName:String;
	final collisionResolved:Bool;
	final escapeReasons:Array<String>;
	final overloadSignature:Array<String>;
	final specializationArguments:Array<String>;
	final sourceOrdinal:Null<Int>;
}

typedef CSymbolCollisionEntry = {
	final sourceSymbol:String;
	final cName:String;
}

typedef CSymbolCollisionRecord = {
	final namespace:CSymbolNamespaceRecord;
	final baseName:String;
	final symbols:Array<CSymbolCollisionEntry>;
}

typedef CSymbolTableSnapshot = {
	final schemaVersion:Int;
	final algorithm:String;
	final symbols:Array<CSymbolRecord>;
	final collisions:Array<CSymbolCollisionRecord>;
}

/** One completed cache lookup, reported after output ownership succeeds. */
typedef CSymbolTableCacheStats = {
	final enabled:Bool;
	final hits:Int;
	final misses:Int;
	final retainedRequests:Int;
	final retainedKeyCodeUnits:Float;
}

private typedef PersistedCSymbolBinding = {
	final stableKey:String;
	final namingFingerprint:String;
	final cName:String;
}

private typedef PersistedCSymbolGeneration = {
	final bindings:Array<PersistedCSymbolBinding>;
	final snapshot:CSymbolTableSnapshot;
}

private typedef CSymbolTableCacheRequest = {
	final enabled:Bool;
	final prior:Null<PersistedCSymbolGeneration>;
	var staged:Null<PersistedCSymbolGeneration>;
	var hits:Int;
	var misses:Int;
}

private typedef GeneratedDraft = {
	final request:CSymbolRequest;
	final baseName:String;
	final escapeReasons:Array<String>;
}

private typedef GeneratedState = {
	final draft:GeneratedDraft;
	var hash:Null<String>;
	var hashLength:Int;
}

private typedef CollisionEvent = {
	final namespace:CSymbolNamespace;
	final baseName:String;
	final requests:Array<CSymbolRequest>;
}

private typedef CollisionMove = {
	final state:GeneratedState;
	final priorCandidate:String;
}

private typedef AssignedDraft = {
	final request:CSymbolRequest;
	final baseName:String;
	final cName:String;
	final collisionResolved:Bool;
	final escapeReasons:Array<String>;
}

/**
	Per-compilation deterministic registry for every emitted C identifier.

	Registration is deliberately separate from finalization: the complete set is
	sorted and collision groups are resolved as a batch, so discovery order and
	hash-map iteration cannot change output names.
 */
class CSymbolRegistry {
	#if eval
	/** Match any byte that requires the readable-name encoder; no end-anchor exception applies. */
	static final readableNonAlphanumeric = ~/[^A-Za-z0-9]/;
	#end

	public static inline final SCHEMA_VERSION = 2;
	public static inline final ALGORITHM = "hxc-c-symbol-v3";
	public static inline final MAX_GENERATED_LENGTH = 120;

	/**
		Disable warm symbol-table reuse while preserving naming behavior.

		Differential tests use this define to prove that the cache is an
		optimization over normal finalization, never a second naming policy.
	**/
	public static inline final DISABLE_CACHE_DEFINE = "reflaxe_c_test_disable_symbol_table_cache";

	static final C_KEYWORDS = [
		"_Alignas",
		"_Alignof",
		"_Atomic",
		"_Bool",
		"_Complex",
		"_Generic",
		"_Imaginary",
		"_Noreturn",
		"_Static_assert",
		"_Thread_local",
		"auto",
		"break",
		"case",
		"char",
		"const",
		"continue",
		"default",
		"do",
		"double",
		"else",
		"enum",
		"extern",
		"float",
		"for",
		"goto",
		"if",
		"inline",
		"int",
		"long",
		"register",
		"restrict",
		"return",
		"short",
		"signed",
		"sizeof",
		"static",
		"struct",
		"switch",
		"typedef",
		"union",
		"unsigned",
		"void",
		"volatile",
		"while"
	];

	static final LIBRARY_NAMES = [
		"assert",
		"errno",
		"offsetof",
		"setjmp",
		"longjmp",
		"stdin",
		"stdout",
		"stderr",
		"va_arg",
		"va_copy",
		"va_end",
		"va_start"
	];

	#if (macro || eval)
	/**
		Lookup sets for `C_KEYWORDS` and `LIBRARY_NAMES`, built from those arrays
		so the names are written once.

		Every generated name is checked against both lists, about 180,000 times
		in a cold Caxecraft build. `Array.indexOf` scans all 44 keywords
		natively, while a map lookup is one native hash probe; the lookup
		measured about three to four times faster (haxe_c-wlap.4). Only the Eval build has these static maps: in the build
		that the all-sources gate compiles through haxe.c, a static `Map` would
		move the gate's pinned boundary, so `isCKeyword` and `isLibraryName`
		fall back to the arrays there (docs/test-performance.md, Eval cost
		rule 5).
	**/
	static final C_KEYWORD_SET:Map<String, Bool> = [for (keyword in C_KEYWORDS) keyword => true];

	static final LIBRARY_NAME_SET:Map<String, Bool> = [for (name in LIBRARY_NAMES) name => true];
	#end

	/** Whether `name` is exactly one of the reserved C keywords in `C_KEYWORDS`. */
	static inline function isCKeyword(name:String):Bool {
		#if (macro || eval)
		return C_KEYWORD_SET.exists(name);
		#else
		return C_KEYWORDS.indexOf(name) != -1;
		#end
	}

	/** Whether `name` is exactly one of the reserved library names in `LIBRARY_NAMES`. */
	static inline function isLibraryName(name:String):Bool {
		#if (macro || eval)
		return LIBRARY_NAME_SET.exists(name);
		#else
		return LIBRARY_NAMES.indexOf(name) != -1;
		#end
	}

	#if (eval && macro)
	@:persistent
	#end
	static var previousCacheGeneration:Null<PersistedCSymbolGeneration> = null;

	static var activeCacheRequest:Null<CSymbolTableCacheRequest> = null;

	final requestsByKey:Map<String, CSymbolRequest> = [];
	final identifiersByKey:Map<String, CIdentifier> = [];
	var registeredRequestTotal = 0;
	var finalizedSnapshot:Null<CSymbolTableSnapshot> = null;

	public function new() {}

	/**
		Count the semantic name requests registered in this compilation.

		The contribution profiler reads this before and after one HxcIR function
		build. It exposes only a request-local count and does not finalize names or
		reveal mutable registry storage.
	**/
	@:noCompletion
	public function registeredRequestCount():Int
		return registeredRequestTotal;

	/**
		Start one compiler request with an optional prior successful name table.

		The prior generation contains only immutable target-owned strings and the
		final symbol report. It never retains Haxe typed expressions, source
		positions, a compilation context, or a mutable registry instance.
	**/
	@:noCompletion
	public static function beginCacheRequest(enabled:Bool):Void {
		activeCacheRequest = {
			enabled: enabled,
			prior: enabled ? previousCacheGeneration : null,
			staged: null,
			hits: 0,
			misses: 0
		};
	}

	/**
		Publish the staged name table after generated-output ownership completes.

		A request that fails before this call cannot replace the preceding
		successful evidence. Only one generation is retained, which bounds memory
		and makes the next request compare against one unambiguous predecessor.
	**/
	@:noCompletion
	public static function completeCacheRequest():CSymbolTableCacheStats {
		final request = activeCacheRequest;
		if (request == null)
			throw new haxe.Exception("symbol-table cache completed without an active request");
		if (request.enabled) {
			if (request.staged == null)
				throw new haxe.Exception("symbol-table cache completed before symbol finalization");
			previousCacheGeneration = request.staged;
		}
		final retained = previousCacheGeneration;
		var retainedKeyCodeUnits = 0.0;
		if (retained != null)
			for (binding in retained.bindings)
				retainedKeyCodeUnits += binding.stableKey.length + binding.namingFingerprint.length + binding.cName.length;
		final stats:CSymbolTableCacheStats = {
			enabled: request.enabled,
			hits: request.hits,
			misses: request.misses,
			retainedRequests: retained == null ? 0 : retained.bindings.length,
			retainedKeyCodeUnits: retainedKeyCodeUnits
		};
		activeCacheRequest = null;
		#if (macro || reflaxe_runtime)
		CPhaseTiming.setCounter(CPCounterSymbolTableCacheHits, stats.hits);
		CPhaseTiming.setCounter(CPCounterSymbolTableCacheMisses, stats.misses);
		CPhaseTiming.setCounter(CPCounterSymbolTableCacheRetainedRequests, stats.retainedRequests);
		CPhaseTiming.setCounterFloat(CPCounterSymbolTableCacheRetainedKeyCodeUnits, stats.retainedKeyCodeUnits);
		#end
		return stats;
	}

	/**
		Discard request-local lookup state without changing the last success.

		This is intentionally safe when no request is active so error cleanup
		cannot hide the compiler diagnostic that caused the abort.
	**/
	@:noCompletion
	public static function abortCacheRequest():Void
		activeCacheRequest = null;

	public function register(request:CSymbolRequest):Void {
		if (finalizedSnapshot != null) {
			internalFailure("cannot register a C symbol after the registry has been finalized", [request.sourceSymbol()]);
		}
		validateExactName(request);
		final key = request.stableKey();
		final existing = requestsByKey.get(key);
		if (existing != null) {
			if (existing.namingFingerprint() != request.namingFingerprint()) {
				internalFailure("conflicting naming facts were registered for semantic symbol `" + request.sourceSymbol() + "`",
					[existing.sourceSymbol(), request.sourceSymbol()]);
			}
			return;
		}
		requestsByKey.set(key, request);
		registeredRequestTotal++;
	}

	public function registerAll(requests:Array<CSymbolRequest>):Void {
		for (request in requests) {
			register(request);
		}
	}

	public function finalizeSymbols():CSymbolTableSnapshot {
		if (finalizedSnapshot != null) {
			return finalizedSnapshot;
		}

		#if (macro || reflaxe_runtime)
		final requestOrderingTimer = CPhaseTiming.startDetail(CDTSymbolRequestOrdering);
		#end
		final requests = [for (request in requestsByKey) request];
		#if (reflaxe_c_phase_timing && (macro || reflaxe_runtime))
		var primaryRequestSortComparisons = 0;
		requests.sort((left, right) -> {
			primaryRequestSortComparisons++;
			return compareRequests(left, right);
		});
		CPhaseTiming.setCounter(CPCounterSymbolRequests, requests.length);
		CPhaseTiming.setCounter(CPCounterSymbolPrimaryRequestSortComparisons, primaryRequestSortComparisons);
		#else
		requests.sort(compareRequests);
		#end
		validateExactCollisions(requests);
		#if (macro || reflaxe_runtime)
		CPhaseTiming.stopDetail(requestOrderingTimer);
		#end
		if (restoreCachedTable(requests))
			return finalizedSnapshot ?? internalFailure("symbol-table cache restored no finalized snapshot", []);

		#if (macro || reflaxe_runtime)
		final draftConstructionTimer = CPhaseTiming.startDetail(CDTSymbolDraftConstruction);
		#end
		final assignedByKey:Map<String, AssignedDraft> = [];
		final generatedStates:Array<GeneratedState> = [];
		final exactByCandidate:Map<String, Array<AssignedDraft>> = [];
		for (request in requests) {
			if (request.explicitName != null) {
				final exact:AssignedDraft = {
					request: request,
					baseName: request.explicitName,
					cName: request.explicitName,
					collisionResolved: false,
					escapeReasons: []
				};
				assignedByKey.set(request.stableKey(), exact);
				final candidateKey = namespacedCandidate(request.namespace, request.explicitName);
				var exactGroup = exactByCandidate.get(candidateKey);
				if (exactGroup == null) {
					exactGroup = [];
					exactByCandidate.set(candidateKey, exactGroup);
				}
				exactGroup.push(exact);
				continue;
			}
			final generated = generatedBase(request);
			generatedStates.push({
				draft: generated,
				// Most generated names never collide. Compute SHA-256 only when a
				// real collision needs a suffix instead of hashing every local and
				// temporary in a large program speculatively.
				hash: null,
				hashLength: 0
			});
		}
		#if (macro || reflaxe_runtime)
		CPhaseTiming.stopDetail(draftConstructionTimer);
		#end

		#if (macro || reflaxe_runtime)
		final collisionResolutionTimer = CPhaseTiming.startDetail(CDTSymbolCollisionResolution);
		#end
		final events:Map<String, CollisionEvent> = [];
		final generatedByCandidate:Map<String, Array<GeneratedState>> = [];
		for (state in generatedStates) {
			addGeneratedCandidate(generatedByCandidate, namespacedCandidate(state.draft.request.namespace, generatedName(state)), state);
		}
		var candidateKeys = candidateKeysFor(generatedByCandidate, exactByCandidate);
		final initialCandidateCount = candidateKeys.length;
		/*
			Only colliding groups can change names in this round. Sort that subset
			in the same order as before, while retaining every group in the maps:
			a later hash suffix can still collide with an initially unique name.
		 */
		candidateKeys = candidateKeys.filter(key -> {
			final generatedGroup = generatedByCandidate.get(key);
			final exactGroup = exactByCandidate.get(key);
			return (generatedGroup == null ? 0 : generatedGroup.length) + (exactGroup == null ? 0 : exactGroup.length) >= 2;
		});
		#if (reflaxe_c_phase_timing && (macro || reflaxe_runtime))
		var candidateSortComparisons = 0;
		var candidateSortUtf8Encodings = 0;
		var candidateSortUtf8CodeUnits = 0;
		final compareCandidateKeys = (left:String, right:String) -> {
			candidateSortComparisons++;
			#if !(macro || eval)
			candidateSortUtf8Encodings += 2;
			candidateSortUtf8CodeUnits += left.length + right.length;
			#end
			return compareUtf8(left, right);
		};
		candidateKeys.sort(compareCandidateKeys);
		#else
		candidateKeys.sort(compareUtf8);
		#end
		var collisionCandidatesRechecked = 0;
		var collisionStatesMoved = 0;
		var rounds = 0;
		while (true) {
			var foundCollision = false;
			final moves:Array<CollisionMove> = [];
			for (key in candidateKeys) {
				final generatedGroup = generatedByCandidate.get(key);
				final exactGroup = exactByCandidate.get(key);
				final generatedCount = generatedGroup == null ? 0 : generatedGroup.length;
				final exactCount = exactGroup == null ? 0 : exactGroup.length;
				if (generatedCount + exactCount < 2) {
					continue;
				}
				if (generatedGroup == null || generatedGroup.length == 0) {
					internalFailure("exact C symbols remained colliding after contract validation",
						exactGroup == null ? [] : exactGroup.map(item -> item.request.sourceSymbol()));
				}
				final colliding:Array<GeneratedState> = generatedGroup == null ? [] : generatedGroup;

				foundCollision = true;
				registerCollisionEvent(events, key, colliding, exactGroup);
				for (state in colliding) {
					if (state.hash == null)
						state.hash = symbolKeyDigest(state.draft.request.stableKey());
					state.hashLength = state.hashLength == 0 ? 12 : state.hashLength + 4;
					if (state.hashLength > 64) {
						internalFailure("SHA-256 could not disambiguate distinct C semantic symbol keys", collisionSources(colliding, exactGroup));
					}
					moves.push({state: state, priorCandidate: key});
				}
			}
			if (!foundCollision) {
				break;
			}

			/*
				A collision changes only the names in its collision group. Move
				those states between the existing candidate buckets, then inspect
				only the newly produced names on the next round. The old
				implementation rebuilt and sorted the candidate table for every
				symbol after each round, even though nearly all names were
				unchanged. Applying every move after the scan preserves the prior
				round-at-a-time contract: two symbols changed in the same round see
				each other's new names together.
			 */
			for (move in moves) {
				final priorGroup:Array<GeneratedState> = generatedByCandidate.get(move.priorCandidate) ?? internalFailure("C symbol collision index lost a generated candidate",
					[move.state.draft.request.sourceSymbol()]);
				if (!priorGroup.remove(move.state)) {
					internalFailure("C symbol collision index lost a generated candidate", [move.state.draft.request.sourceSymbol()]);
				}
				if (priorGroup.length == 0) {
					generatedByCandidate.remove(move.priorCandidate);
				}
			}
			final nextCandidateSet:Map<String, Bool> = [];
			for (move in moves) {
				final nextCandidate = namespacedCandidate(move.state.draft.request.namespace, generatedName(move.state));
				addGeneratedCandidate(generatedByCandidate, nextCandidate, move.state);
				nextCandidateSet.set(nextCandidate, true);
			}
			candidateKeys = [for (key in nextCandidateSet.keys()) key];
			#if (reflaxe_c_phase_timing && (macro || reflaxe_runtime))
			candidateKeys.sort(compareCandidateKeys);
			#else
			candidateKeys.sort(compareUtf8);
			#end
			collisionCandidatesRechecked += candidateKeys.length;
			collisionStatesMoved += moves.length;
			rounds++;
			if (rounds > generatedStates.length * 15 + 1) {
				internalFailure("C symbol collision resolution did not converge", requests.map(request -> request.sourceSymbol()));
			}
		}
		#if (macro || reflaxe_runtime)
		CPhaseTiming.setCounter(CPCounterSymbolInitialCandidates, initialCandidateCount);
		CPhaseTiming.setCounter(CPCounterSymbolCollisionRounds, rounds);
		CPhaseTiming.setCounter(CPCounterSymbolCollisionCandidatesRechecked, collisionCandidatesRechecked);
		CPhaseTiming.setCounter(CPCounterSymbolCollisionStatesMoved, collisionStatesMoved);
		#if (reflaxe_c_phase_timing && (macro || reflaxe_runtime))
		CPhaseTiming.setCounter(CPCounterSymbolCandidateSortComparisons, candidateSortComparisons);
		CPhaseTiming.setCounter(CPCounterSymbolCandidateSortUtf8Encodings, candidateSortUtf8Encodings);
		CPhaseTiming.setCounter(CPCounterSymbolCandidateSortUtf8CodeUnits, candidateSortUtf8CodeUnits);
		#end
		#end
		#if (macro || reflaxe_runtime)
		CPhaseTiming.stopDetail(collisionResolutionTimer);
		#end

		#if (macro || reflaxe_runtime)
		final tableMaterializationTimer = CPhaseTiming.startDetail(CDTSymbolTableMaterialization);
		#end
		for (state in generatedStates) {
			final generated:AssignedDraft = {
				request: state.draft.request,
				baseName: state.draft.baseName,
				cName: generatedName(state),
				collisionResolved: state.hashLength > 0,
				escapeReasons: state.draft.escapeReasons
			};
			assignedByKey.set(generated.request.stableKey(), generated);
		}

		/*
			`requests` is already the registry's canonical stable order. Collision
			resolution changes only each request's final C spelling, not that
			order, so project the finalized drafts through the settled request
			list instead of sorting the same 22k-plus semantic identities again.
			The map is lookup-only here and its iteration order is never observed.
		 */
		final assigned:Array<AssignedDraft> = [];
		for (request in requests) {
			final item:AssignedDraft = assignedByKey.get(request.stableKey()) ?? internalFailure("C symbol finalization lost a registered request",
				[request.sourceSymbol()]);
			assigned.push(item);
		}
		#if (reflaxe_c_phase_timing && (macro || reflaxe_runtime))
		CPhaseTiming.setCounter(CPCounterSymbolAssignedSortComparisons, 0);
		CPhaseTiming.setCounter(CPCounterSymbolTableRecords, assigned.length);
		#end
		validateAssignedUnique(assigned);
		final finalNamesByKey:Map<String, String> = [];
		for (item in assigned) {
			finalNamesByKey.set(item.request.stableKey(), item.cName);
		}
		final collisions = collisionRecords(events, finalNamesByKey);
		final records:Array<CSymbolRecord> = [];
		for (item in assigned) {
			final identifier = new CIdentifier(item.cName);
			identifiersByKey.set(item.request.stableKey(), identifier);
			records.push(record(item));
		}
		collisions.sort(compareCollisions);
		finalizedSnapshot = {
			schemaVersion: SCHEMA_VERSION,
			algorithm: ALGORITHM,
			symbols: records,
			collisions: collisions
		};
		stageCurrentTable(requests, finalizedSnapshot);
		#if (macro || reflaxe_runtime)
		CPhaseTiming.stopDetail(tableMaterializationTimer);
		#end
		return finalizedSnapshot;
	}

	public function identifierFor(request:CSymbolRequest):CIdentifier {
		finalizeSymbols();
		return identifiersByKey.get(request.stableKey()) ?? internalFailure("C symbol `" + request.sourceSymbol() + "` was not registered before finalization",
			[request.sourceSymbol()]);
	}

	public function toJson():String
		return Json.stringify(finalizeSymbols(), null, "  ") + "\n";

	/**
		Restore names only after every current naming fact matches exactly.

		Stable semantic identity alone is insufficient because a readable source
		name or explicit `@:c.name` can change the chosen C spelling without
		changing that identity. The naming fingerprint includes those display and
		policy facts, so one unequal field makes the request a normal cache miss.
	**/
	function restoreCachedTable(requests:Array<CSymbolRequest>):Bool {
		final request = activeCacheRequest;
		if (request == null || !request.enabled)
			return false;
		final prior = request.prior;
		if (prior == null || prior.bindings.length != requests.length) {
			return false;
		}
		for (index in 0...requests.length) {
			final current = requests[index];
			final cached = prior.bindings[index];
			if (cached.stableKey != current.stableKey() || cached.namingFingerprint != current.namingFingerprint()) {
				return false;
			}
		}
		for (binding in prior.bindings)
			identifiersByKey.set(binding.stableKey, new CIdentifier(binding.cName));
		finalizedSnapshot = prior.snapshot;
		request.staged = prior;
		request.hits++;
		#if (reflaxe_c_phase_timing && (macro || reflaxe_runtime))
		// Keep the profile's counter inventory stable while reporting that the
		// corresponding algorithms performed no work on this exact cache hit.
		CPhaseTiming.setCounter(CPCounterSymbolAssignedSortComparisons, 0);
		CPhaseTiming.setCounter(CPCounterSymbolCandidateSortComparisons, 0);
		CPhaseTiming.setCounter(CPCounterSymbolCandidateSortUtf8Encodings, 0);
		CPhaseTiming.setCounter(CPCounterSymbolCandidateSortUtf8CodeUnits, 0);
		CPhaseTiming.setCounter(CPCounterSymbolInitialCandidates, 0);
		CPhaseTiming.setCounter(CPCounterSymbolCollisionRounds, 0);
		CPhaseTiming.setCounter(CPCounterSymbolCollisionCandidatesRechecked, 0);
		CPhaseTiming.setCounter(CPCounterSymbolCollisionStatesMoved, 0);
		CPhaseTiming.setCounter(CPCounterSymbolTableRecords, requests.length);
		#end
		return true;
	}

	/**
		Stage one immutable replacement; publication belongs to output completion.

		The canonical request order is the cache key. The finalized report and C
		spellings are already immutable compiler products, so retaining them avoids
		rebuilding 22k-plus records while remaining independent of request-local
		Haxe compiler objects.
	**/
	function stageCurrentTable(requests:Array<CSymbolRequest>, snapshot:CSymbolTableSnapshot):Void {
		final request = activeCacheRequest;
		if (request == null || !request.enabled)
			return;
		final bindings:Array<PersistedCSymbolBinding> = [];
		for (item in requests) {
			final stableKey = item.stableKey();
			final identifier:CIdentifier = identifiersByKey.get(stableKey) ?? internalFailure("finalized symbol cache lost `" + item.sourceSymbol() + "`",
				[item.sourceSymbol()]);
			bindings.push({
				stableKey: stableKey,
				namingFingerprint: item.namingFingerprint(),
				cName: identifier.value
			});
		}
		request.staged = {
			bindings: bindings,
			snapshot: snapshot
		};
		request.misses++;
	}

	static function validateExactName(request:CSymbolRequest):Void {
		final name = request.explicitName;
		if (name == null) {
			return;
		}
		var invalidLexical = name.length == 0 || !isIdentifierStart(name.charCodeAt(0));
		if (!invalidLexical) {
			for (index in 1...name.length) {
				if (!isIdentifierPart(name.charCodeAt(index))) {
					invalidLexical = true;
					break;
				}
			}
		}
		if (invalidLexical) {
			contractFailure("exact C name `"
				+ name
				+ "` on `"
				+ request.sourceSymbol()
				+ "` is not an ASCII C identifier; @:c.name values are validated, never rewritten",
				[request.sourceSymbol()]);
		}
		if (isCKeyword(name)) {
			contractFailure("exact C name `" + name + "` on `" + request.sourceSymbol() + "` is a C11 keyword; choose a different @:c.name value",
				[request.sourceSymbol()]);
		}
		if (StringTools.startsWith(name, "_") || name.indexOf("__") != -1) {
			contractFailure("exact C name `"
				+ name
				+ "` on `"
				+ request.sourceSymbol()
				+ "` is implementation-reserved in a C/C++ header context; choose a non-underscore @:c.name value",
				[request.sourceSymbol()]);
		}
		if (StringTools.startsWith(name, "hxc_") || StringTools.startsWith(name, "hxrt_")) {
			contractFailure("exact C name `"
				+ name
				+ "` on `"
				+ request.sourceSymbol()
				+ "` uses the compiler/runtime-reserved namespace; choose a project-owned @:c.name value",
				[request.sourceSymbol()]);
		}
	}

	static function validateExactCollisions(requests:Array<CSymbolRequest>):Void {
		final groups:Map<String, Array<CSymbolRequest>> = [];
		for (request in requests) {
			if (request.explicitName == null) {
				continue;
			}
			final key = CSymbolRequest.namespaceKey(request.namespace) + "\x00" + request.explicitName;
			var group = groups.get(key);
			if (group == null) {
				group = [];
				groups.set(key, group);
			}
			group.push(request);
		}
		final keys = [for (key in groups.keys()) key];
		keys.sort(compareUtf8);
		for (key in keys) {
			final group = groups.get(key);
			if (group == null || group.length < 2) {
				continue;
			}
			group.sort(compareRequests);
			final sources = group.map(request -> request.sourceSymbol());
			sources.sort(compareUtf8);
			final namespace = namespaceRecord(group[0].namespace);
			contractFailure(("exact C name `" + group[0].explicitName
				+ "` collides in "
				+ namespace.kind
				+ " namespace `"
				+ namespace.scope
				+ "` between ")
				+ sources.map(source -> "`" + source + "`").join(" and ")
				+ "; assign distinct @:c.name values",
				sources);
		}
	}

	static function generatedBase(request:CSymbolRequest):GeneratedDraft {
		final reasons:Array<String> = [];
		final readable = request.readableName.length == 0 ? defaultReadableName(request) : request.readableName;
		for (part in readable) {
			collectEscapeReasons(part, reasons);
		}
		final prefix = switch request.visibility {
			/*
				C permits a block declaration to shadow a file-scope typedef or
				object, but the strict GCC lane deliberately rejects that shape with
				`-Wshadow`. Give function-scope ordinary names their own compiler
				subnamespace so a Haxe local such as `status` cannot become the same
				token as hxrt's file-scope `hxc_status` typedef. This rule works by
				construction for future runtime names instead of maintaining a list of
				today's headers.
			**/
			case CSVInternal if (isFunctionOrdinaryNamespace(request.namespace)): "hxc_l_";
			case CSVInternal: "hxc_";
			case CSVPublic: "hxc_api_";
			case CSVExternal: "hxc_external_";
		};
		final readableBase = encodeReadableParts(readable);
		if (generatedNameNeedsPrefix(readableBase)) {
			addUnique(reasons, "c-namespace-escape");
		}
		var baseName = prefix + readableBase;
		if (request.sourceOrdinal != null && isAnonymousKind(request.kind)) {
			baseName += "_n" + request.sourceOrdinal;
		}
		if (baseName.length > MAX_GENERATED_LENGTH) {
			addUnique(reasons, "length-limit");
			baseName = appendHash(baseName, symbolKeyDigest(request.stableKey()), 16);
		}
		reasons.sort(compareUtf8);
		return {request: request, baseName: baseName, escapeReasons: reasons};
	}

	/**
		Return whether a generated name lives in one function's ordinary C scope.

		Labels and aggregate members use separate C namespaces, so they keep their
		existing readable prefix. Only ordinary block names can shadow file-scope
		typedefs and objects under the project's strict warning contract.
	**/
	static function isFunctionOrdinaryNamespace(namespace:CSymbolNamespace):Bool {
		return switch namespace {
			case CNSOrdinary(scopeKey): scopeKey != "translation-unit";
			case _:
				false;
		};
	}

	static function generatedName(state:GeneratedState):String
		return state.hashLength == 0 ? state.draft.baseName : appendHash(state.draft.baseName,
			state.hash ?? internalFailure("colliding C symbol omitted its stable digest", [state.draft.request.sourceSymbol()]), state.hashLength);

	static function namespacedCandidate(namespace:CSymbolNamespace, candidate:String):String
		return CSymbolRequest.namespaceKey(namespace) + "\x00" + candidate;

	static function addGeneratedCandidate(candidates:Map<String, Array<GeneratedState>>, key:String, state:GeneratedState):Void {
		var group = candidates.get(key);
		if (group == null) {
			group = [];
			candidates.set(key, group);
		}
		group.push(state);
	}

	static function candidateKeysFor(generated:Map<String, Array<GeneratedState>>, exact:Map<String, Array<AssignedDraft>>):Array<String> {
		final present:Map<String, Bool> = [];
		for (key in generated.keys()) {
			present.set(key, true);
		}
		for (key in exact.keys()) {
			present.set(key, true);
		}
		return [for (key in present.keys()) key];
	}

	static function registerCollisionEvent(events:Map<String, CollisionEvent>, key:String, generated:Array<GeneratedState>,
			exact:Null<Array<AssignedDraft>>):Void {
		final firstRequest = generated[0].draft.request;
		var event = events.get(key);
		if (event == null) {
			event = {
				namespace: firstRequest.namespace,
				baseName: generatedName(generated[0]),
				requests: []
			};
			events.set(key, event);
		}
		for (state in generated) {
			addEventRequest(event.requests, state.draft.request);
		}
		if (exact != null) {
			for (item in exact) {
				addEventRequest(event.requests, item.request);
			}
		}
	}

	static function addEventRequest(requests:Array<CSymbolRequest>, request:CSymbolRequest):Void {
		for (existing in requests) {
			if (existing.stableKey() == request.stableKey()) {
				return;
			}
		}
		requests.push(request);
	}

	static function collisionSources(generated:Array<GeneratedState>, exact:Null<Array<AssignedDraft>>):Array<String> {
		final sources = generated.map(state -> state.draft.request.sourceSymbol());
		if (exact != null) {
			for (item in exact) {
				addUnique(sources, item.request.sourceSymbol());
			}
		}
		sources.sort(compareUtf8);
		return sources;
	}

	static function collisionRecords(events:Map<String, CollisionEvent>, finalNamesByKey:Map<String, String>):Array<CSymbolCollisionRecord> {
		final records:Array<CSymbolCollisionRecord> = [];
		final keys = [for (key in events.keys()) key];
		keys.sort(compareUtf8);
		for (key in keys) {
			final event = events.get(key);
			if (event == null) {
				throw "unreachable missing C symbol collision event";
			}
			event.requests.sort(compareRequests);
			final symbols:Array<CSymbolCollisionEntry> = [];
			for (request in event.requests) {
				final cName:String = finalNamesByKey.get(request.stableKey()) ?? internalFailure("collision ledger lost finalized C symbol `"
					+ request.sourceSymbol() + "`", [request.sourceSymbol()]);
				symbols.push({sourceSymbol: request.sourceSymbol(), cName: cName});
			}
			records.push({
				namespace: namespaceRecord(event.namespace),
				baseName: event.baseName,
				symbols: symbols
			});
		}
		return records;
	}

	static function validateAssignedUnique(assigned:Array<AssignedDraft>):Void {
		final byCandidate:Map<String, AssignedDraft> = [];
		for (item in assigned) {
			final key = namespacedCandidate(item.request.namespace, item.cName);
			final existing = byCandidate.get(key);
			if (existing != null) {
				internalFailure("C symbol collision resolution produced duplicate identifier `" + item.cName + "`",
					[existing.request.sourceSymbol(), item.request.sourceSymbol()]);
			}
			byCandidate.set(key, item);
		}
	}

	/**
		Hash ASCII symbol keys faster while preserving existing Unicode names.

		The pinned string-hash implementation mixes character and UTF-8 byte
		lengths for non-ASCII input. Its suffixes are part of naming algorithm v3,
		so replacing them with standard byte hashes would rename existing symbols.
		Eval can use the streaming worker only when the two lengths agree, which
		proves the key is ASCII. Other keys and hosts retain the original path.
	**/
	static function symbolKeyDigest(key:String):String {
		#if eval
		final encoded = Bytes.ofString(key);
		if (encoded.length == key.length)
			return sha256Hex(encoded);
		#end
		return Sha256.encode(key);
	}

	static function appendHash(baseName:String, hash:String, hashLength:Int):String {
		final suffix = "_h" + hash.substr(0, hashLength);
		final keep = MAX_GENERATED_LENGTH - suffix.length;
		var readable = baseName.substr(0, keep);
		while (StringTools.endsWith(readable, "_")) {
			readable = readable.substr(0, readable.length - 1);
		}
		return readable + suffix;
	}

	static function encodeReadableParts(parts:Array<String>):String
		return parts.map(encodeReadablePart).join("_");

	/**
		Keep ordinary ASCII source spelling readable. Punctuation becomes a word
		separator and non-ASCII bytes receive a compact `_xHH` spelling. Because the
		semantic key remains separate, two source spellings that normalize to the
		same base are safely resolved by the ordinary collision pass.
	**/
	static function encodeReadablePart(value:String):String {
		#if eval
		// Plain ASCII letters and digits already have their final spelling.
		// Keep punctuation and Unicode on the existing byte-wise encoder.
		if (value.length > 0 && !readableNonAlphanumeric.match(value))
			return value;
		#end
		final bytes = Bytes.ofString(value);
		final output = new StringBuf();
		var separatorPending = false;
		for (index in 0...bytes.length) {
			final byte = bytes.get(index);
			if (byte >= 0x41 && byte <= 0x5A || byte >= 0x61 && byte <= 0x7A || byte >= 0x30 && byte <= 0x39) {
				if (separatorPending && output.length > 0)
					output.add("_");
				output.addChar(byte);
				separatorPending = false;
			} else if (byte == 0x5F || byte < 0x80) {
				separatorPending = output.length > 0;
			} else {
				if (output.length > 0)
					output.add("_");
				output.add("x" + StringTools.hex(byte, 2));
				separatorPending = true;
			}
		}
		final encoded = output.toString();
		return encoded == "" ? "symbol" : encoded;
	}

	static function defaultReadableName(request:CSymbolRequest):Array<String> {
		final last = request.qualifiedName[request.qualifiedName.length - 1];
		return switch request.kind {
			case CSKLocal: [last];
			case CSKTemporary: ["tmp", last];
			case CSKField:
				switch request.namespace {
					case CNSMember(_): [last];
					case _: request.qualifiedName.copy();
				}
			case CSKPackage | CSKModule | CSKClosure | CSKClosureEnvironment | CSKVTable | CSKInterfaceTable | CSKTypeDescriptor | CSKReflectionEntry |
				CSKStaticInitializer | CSKRuntimePrivate:
				[roleToken(request.kind)].concat(request.qualifiedName);
			case CSKType | CSKMethod | CSKSpecialization | CSKExport:
				request.qualifiedName.copy();
		};
	}

	static function isAnonymousKind(kind:CSymbolKind):Bool {
		return switch kind {
			case CSKTemporary | CSKClosure | CSKClosureEnvironment: true;
			case _: false;
		};
	}

	static function generatedNameNeedsPrefix(name:String):Bool {
		if (name == "" || !isIdentifierStart(name.charCodeAt(0)))
			return true;
		return isCKeyword(name)
			|| StringTools.startsWith(name, "_")
			|| name.indexOf("__") != -1
			|| StringTools.startsWith(name, "hxc_")
			|| StringTools.startsWith(name, "hxrt_")
			|| isLibraryReserved(name);
	}

	static function collectEscapeReasons(value:String, reasons:Array<String>):Void {
		if (isCKeyword(value)) {
			addUnique(reasons, "c-keyword");
		}
		if (StringTools.startsWith(value, "_") || value.indexOf("__") != -1) {
			addUnique(reasons, "implementation-reserved");
		}
		if (StringTools.startsWith(value, "hxc_") || StringTools.startsWith(value, "hxrt_")) {
			addUnique(reasons, "reflaxe-reserved");
		}
		if (isLibraryReserved(value)) {
			addUnique(reasons, "standard-library-reserved");
		}
		var normalizedSeparator = StringTools.startsWith(value, "_") || StringTools.endsWith(value, "_") || value.indexOf("__") != -1;
		for (index in 0...value.length) {
			final code = value.charCodeAt(index);
			if (!isIdentifierPart(code)) {
				addUnique(reasons, "non-c-identifier-byte");
				normalizedSeparator = true;
			}
		}
		if (normalizedSeparator)
			addUnique(reasons, "separator-normalized");
	}

	static function isLibraryReserved(value:String):Bool {
		if (isLibraryName(value)) {
			return true;
		}
		if (StringTools.startsWith(value, "atomic_")
			|| StringTools.startsWith(value, "cnd_")
			|| StringTools.startsWith(value, "mtx_")
			|| StringTools.startsWith(value, "thrd_")
			|| StringTools.startsWith(value, "tss_")) {
			return true;
		}
		return reservedLowercaseFamily(value, "is")
			|| reservedLowercaseFamily(value, "to")
			|| reservedLowercaseFamily(value, "str")
			|| reservedLowercaseFamily(value, "mem")
			|| reservedLowercaseFamily(value, "wcs");
	}

	static function reservedLowercaseFamily(value:String, prefix:String):Bool {
		if (!StringTools.startsWith(value, prefix) || value.length <= prefix.length) {
			return false;
		}
		final next = value.charCodeAt(prefix.length);
		return next != null && next >= 0x61 && next <= 0x7A;
	}

	static function roleToken(kind:CSymbolKind):String {
		return switch kind {
			case CSKPackage: "package";
			case CSKModule: "module";
			case CSKType: "type";
			case CSKField: "field";
			case CSKMethod: "method";
			case CSKLocal: "local";
			case CSKTemporary: "temp";
			case CSKSpecialization: "spec";
			case CSKClosure: "closure";
			case CSKClosureEnvironment: "closureenv";
			case CSKVTable: "vtable";
			case CSKInterfaceTable: "itable";
			case CSKTypeDescriptor: "typedesc";
			case CSKReflectionEntry: "reflection";
			case CSKStaticInitializer: "init";
			case CSKExport: "export";
			case CSKRuntimePrivate: "runtime";
		};
	}

	static function record(item:AssignedDraft):CSymbolRecord {
		return {
			semanticKey: item.request.stableKey(),
			sourceSymbol: item.request.sourceSymbol(),
			kind: CSymbolRequest.kindName(item.request.kind),
			namespace: namespaceRecord(item.request.namespace),
			visibility: CSymbolRequest.visibilityName(item.request.visibility),
			naming: item.request.explicitName == null ? "generated" : "explicit",
			requestedName: item.request.explicitName,
			readableName: item.request.readableName.length == 0 ? defaultReadableName(item.request) : item.request.readableName.copy(),
			baseName: item.baseName,
			cName: item.cName,
			collisionResolved: item.collisionResolved,
			escapeReasons: item.escapeReasons.copy(),
			overloadSignature: item.request.overloadSignature.copy(),
			specializationArguments: item.request.specializationArguments.copy(),
			sourceOrdinal: item.request.sourceOrdinal
		};
	}

	static function namespaceRecord(namespace:CSymbolNamespace):CSymbolNamespaceRecord {
		return {
			kind: CSymbolRequest.namespaceKind(namespace),
			scope: CSymbolRequest.namespaceScope(namespace)
		};
	}

	static function compareRequests(left:CSymbolRequest, right:CSymbolRequest):Int
		return CSymbolRequest.compareStableOrder(left, right);

	static function compareCollisions(left:CSymbolCollisionRecord, right:CSymbolCollisionRecord):Int
		return compareUtf8(""
			+ left.namespace.kind
			+ "\x00"
			+ left.namespace.scope
			+ "\x00"
			+ left.baseName,
			""
			+ right.namespace.kind
			+ "\x00"
			+ right.namespace.scope
			+ "\x00"
			+ right.baseName);

	static function compareUtf8(left:String, right:String):Int
		return reflaxe.c.CUtf8Order.compare(left, right);

	static function compareUtf8Bytes(leftBytes:Bytes, rightBytes:Bytes):Int {
		final length = leftBytes.length < rightBytes.length ? leftBytes.length : rightBytes.length;
		for (index in 0...length) {
			final difference = leftBytes.get(index) - rightBytes.get(index);
			if (difference != 0) {
				return difference;
			}
		}
		return leftBytes.length - rightBytes.length;
	}

	static function addUnique(values:Array<String>, value:String):Void {
		if (values.indexOf(value) == -1) {
			values.push(value);
		}
	}

	// `inline`: called once per character of every emitted name, about 3.7
	// million calls in one cold Caxecraft build (haxe_c-wlap.4, Eval cost rule 2).
	static inline function isIdentifierStart(code:Null<Int>):Bool
		return code != null && (code == 0x5F || code >= 0x41 && code <= 0x5A || code >= 0x61 && code <= 0x7A);

	static inline function isIdentifierPart(code:Null<Int>):Bool
		return isIdentifierStart(code) || code != null && code >= 0x30 && code <= 0x39;

	static function contractFailure<T>(detail:String, sources:Array<String>):T
		throw new CSymbolRegistryError(CDiagnosticId.InvalidTypedCContract, detail, sources);

	static function internalFailure<T>(detail:String, sources:Array<String>):T
		throw new CSymbolRegistryError(CDiagnosticId.InternalCompilerError, detail, sources);
}
