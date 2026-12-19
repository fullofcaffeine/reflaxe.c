package reflaxe.c.frontend;

#if (macro || reflaxe_runtime)
import reflaxe.ReflectCompiler;

/**
	Describes the frontend facts available for one incremental compiler request.

	Haxe's compilation server can restore unchanged classes without typing their
	bodies again. Reflaxe marks every type with the request that typed it and
	remembers which requests published output, so a class counts as rebuilt
	when it was typed since the last publication (haxe_c-wlap.8). That also
	covers a module an editor's diagnostics request typed, which Haxe then
	restores from its cache. Enums, typedefs, and abstracts stay conservatively
	unknown here. This report turns that evidence into deterministic paths for
	profiling; it does not cache `TypedExpr`, approve backend reuse, or survive
	the request.
**/
typedef IncrementalInputInventorySnapshot = {
	/** Version of this diagnostic JSON contract. */
	final schemaVersion:Int;

	/**
		`cold-complete` means no publication is recorded since Reflaxe's
		persistent macro state began (a new server, a define change, or Haxe
		typing Reflaxe's macro module again), so every class counts as rebuilt.
		`server-partial` means class rebuild evidence came from Reflaxe's
		typed-since-publication tokens.
	**/
	final mode:String;

	/**
		Classes whose build macro ran again in this request (Reflaxe's build-cache
		hook), including any outside the target input. Kept as raw evidence: it
		misses a class that an earlier diagnostics request typed.
	**/
	final haxeRebuiltClassPaths:Array<String>;

	/** Every class typed since the last publication, including any outside the target input. */
	final typedSincePublicationClassPaths:Array<String>;

	/** Classes typed since the last publication that are in this target's normalized program. */
	final rebuiltClassDeclarations:Array<String>;

	/**
		Classes not typed since the last publication, which Haxe restored from
		its cache.

		This is frontend evidence only. Whole-program layout, dispatch, naming,
		runtime, and ABI decisions can still require their backend work to rerun.
	**/
	final frontendReusedClassDeclarations:Array<String>;

	/**
		Enums, typedefs, and abstracts that must still be treated as changed.

		Reflaxe's token marks these too, but this report does not use it for
		them yet, so omitting them from an invalidation key would be unsafe.
	**/
	final conservativelyReconsideredNonClassDeclarations:Array<String>;

	/** Build-hook class paths (`haxeRebuiltClassPaths`) not present in the normalized target input. */
	final unmatchedHaxeRebuiltClassPaths:Array<String>;
}

/**
	Builds an opt-in, path-stable inventory of Haxe frontend cache evidence.

	The compiler emits this snapshot before semantic lowering when
	`reflaxe_c_incremental_input_report` is defined. Keeping it separate from the
	backend makes the boundary honest: a class cache hit is one input to a future
	invalidation proof, not permission to reuse HxcIR or generated C by itself.
**/
class IncrementalInputInventory {
	/** Enables the diagnostic report without changing generated artifacts. */
	public static inline final REPORT_DEFINE = "reflaxe_c_incremental_input_report";

	/** Prefix that lets tooling distinguish this JSON record from diagnostics. */
	public static inline final REPORT_PREFIX = "HXC_INCREMENTAL_INPUT=";

	/**
		Returns deterministic frontend rebuild evidence for `program`.

		The returned arrays contain logical Haxe declaration paths and never host
		filesystem paths. A cold request lists every class as rebuilt. A server
		request partitions classes by Reflaxe's typed-since-publication tokens
		and keeps every non-class declaration in the conservative set.
	**/
	public static function snapshot(program:TypedProgramInput):IncrementalInputInventorySnapshot {
		final reported = ReflectCompiler.getRebuiltClassPaths();
		final haxeRebuiltClassPaths = reported == null ? [] : reported;
		final typedSince = ReflectCompiler.getTypedSinceLastPublicationClassPaths();
		final cold = typedSince == null;
		final typedSincePublicationClassPaths = typedSince == null ? [] : typedSince;
		final rebuiltSet:Map<String, Bool> = [];
		for (path in typedSincePublicationClassPaths) {
			rebuiltSet.set(path, true);
		}

		final classPaths:Array<String> = [];
		final nonClassPaths:Array<String> = [];
		final programClassSet:Map<String, Bool> = [];
		for (declaration in program.declarations) {
			if (declaration.kind == "class") {
				classPaths.push(declaration.path);
				programClassSet.set(declaration.path, true);
			} else {
				nonClassPaths.push(declaration.path);
			}
		}
		classPaths.sort(compareStrings);
		nonClassPaths.sort(compareStrings);

		final rebuiltClasses:Array<String> = [];
		final reusedClasses:Array<String> = [];
		for (path in classPaths) {
			if (cold || rebuiltSet.exists(path)) {
				rebuiltClasses.push(path);
			} else {
				reusedClasses.push(path);
			}
		}
		final unmatched:Array<String> = [];
		for (path in haxeRebuiltClassPaths) {
			if (!programClassSet.exists(path)) {
				unmatched.push(path);
			}
		}
		unmatched.sort(compareStrings);

		return {
			schemaVersion: 2,
			mode: cold ? "cold-complete" : "server-partial",
			haxeRebuiltClassPaths: haxeRebuiltClassPaths.copy(),
			typedSincePublicationClassPaths: typedSincePublicationClassPaths.copy(),
			rebuiltClassDeclarations: rebuiltClasses,
			frontendReusedClassDeclarations: reusedClasses,
			conservativelyReconsideredNonClassDeclarations: nonClassPaths,
			unmatchedHaxeRebuiltClassPaths: unmatched
		};
	}

	static function compareStrings(left:String, right:String):Int {
		return left < right ? -1 : left > right ? 1 : 0;
	}
}
#end
