package reflaxe.c;

#if macro
import haxe.macro.Context;
import reflaxe.c.CDiagnostic.CDiagnosticId;
#end

/**
	Knows whether this compiler process will serve only one request.

	**What:** `-D reflaxe_c_single_request` promises that the Haxe process ends
	after this compile. The compiler then skips the evidence that only a later
	request in the same process could read.

	**Why:** a compile server can reuse work from the request before. To make that
	safe, a normal request stores the text of each typed function, the text of the
	whole HxcIR, a copy of each built function, the name table, and the file
	digests. A fresh process pays for all of this and then exits. For the playable
	Caxecraft game the evidence was about 5 percent of all allocated memory.

	**What a later request loses:** everything that this request would have
	remembered. A normal request that follows in the same process builds each
	function again, as in a cold build. It is slower, not different: each cache
	compares complete text before it reuses anything, and missing evidence is a miss.

	**Why a repeated request with the define is refused:** when the defines are
	equal, a server can hand back the same typed function with moved source
	positions. `TypedFunctionSourceProvenance` repairs them from what an earlier
	request remembered. This mode remembers nothing, so a repeated request could
	report wrong source lines. It stops with an invalid-configuration error
	instead, before any output.

	**What the check cannot see:** Haxe keeps typed code and compiler state apart
	for each set of defines. A server request with other defines, or the first one
	with this define, therefore starts fresh. It is accepted and correct, but its
	missing evidence slows the next request. Callers must not send the define to a
	compile server.

	This is a class and not a group of module functions because it owns state that
	lives as long as the compiler process.
**/
@:noCompletion
class CSingleRequestMode {
	/** Set this only for a Haxe process that ends after one compile. */
	public static inline final DEFINE = "reflaxe_c_single_request";

	#if (eval && macro)
	@:persistent
	#end
	static var servedRequest = false;

	static var active = false;

	/**
		Read the promise for the request that starts now.

		Call this once, before the first evidence is collected. A request counts
		also when it fails later.
	**/
	public static function beginRequest():Void {
		#if macro
		active = Context.defined(DEFINE);
		final served = servedRequest;
		servedRequest = true;
		if (active && served)
			CDiagnostic.fatal(CDiagnosticId.InvalidConfiguration,
				'`$DEFINE` promises that a compiler process serves one request, but this process already served one with the same defines; remove the define for a compile server.',
				Context.currentPos());
		#end
	}

	/** True while no later request can use evidence from this one. */
	public static inline function isActive():Bool
		return active;
}
