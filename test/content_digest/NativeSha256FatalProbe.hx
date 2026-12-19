import haxe.io.Bytes;
import haxe.macro.Context;
import reflaxe.c.CContentDigest.sha256Hex;
import reflaxe.c.CDiagnostic;
import reflaxe.c.CDiagnostic.CDiagnosticId;
import reflaxe.c.NativeSha256;

/**
	Starts a native SHA-256 helper inside a compiler-server request, then ends
	the request with a fatal compiler diagnostic.

	`CDiagnostic.fatal` must close the helper before `Context.fatalError`
	stops the request: a live helper would otherwise outlive the failed
	request and, on POSIX, keep the server's client connection open, so
	the `haxe --connect` client would not return (haxe_c-wlap.26). The
	runner checks that the client returns promptly and that no helper is
	left under the server.
**/
class NativeSha256FatalProbe {
	public static function run():Void {
		NativeSha256.beginRequest(false);
		sha256Hex(Bytes.alloc(4096));
		if (!NativeSha256.isRunning())
			Context.fatalError("native SHA-256 fatal-lifecycle probe: no helper started", Context.currentPos());
		CDiagnostic.fatal(CDiagnosticId.InternalCompilerError, "native SHA-256 fatal-lifecycle probe", Context.currentPos());
	}
}
