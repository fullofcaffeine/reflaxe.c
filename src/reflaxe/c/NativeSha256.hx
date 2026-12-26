package reflaxe.c;

#if eval
import haxe.crypto.Base64;
import haxe.io.Bytes;
import reflaxe.c.CContentDigest.evalSha256Hex;
import sys.io.Process;

/**
	Hands large SHA-256 inputs to a native hasher while the compiler runs in Eval.

	The compiler records a SHA-256 for every generated file. Eval, the Haxe
	interpreter the compiler runs in, has no native SHA-256, and the interpreted
	implementation in `CContentDigest` hashes about 1.8 MB per second (measured
	in haxe_c-wlap.33). In the hosted per-method profile it was the largest
	single cost of a cold Caxecraft build, about 18 s (run 50360896866). The
	owner chose this remedy (decision haxe_c-wlap.33): when a native hasher is
	available, send it the bytes; otherwise keep using the interpreted path.

	How it works:

	- One helper process per compiler request, started on the first input of
	  at least `MINIMUM_NATIVE_BYTES` bytes. Smaller inputs stay in Eval, where
	  hashing them costs less than a round trip to another process.
	- The helper is `python3` (then `python`) started with `-I`, so it ignores
	  the working directory, `PYTHONPATH` and site customizations, and runs
	  `HELPER_SCRIPT`, passed base64-encoded so the command line contains only
	  letters, digits and `+/=` on every platform.
	- The helper first prints `HELPER_BANNER`. The compiler reads that banner
	  before it writes anything, so a missing interpreter, a Python 2
	  `python` (which rejects `-I`), or a stub that exits at once shows up as a
	  read failure the compiler can catch, never as a write to a dead pipe.
	- It then hashes a fixed self-check input of ASCII, multibyte, NUL and
	  multi-block bytes; the answer must equal the Eval implementation's before
	  the helper is trusted. Each later request sends a 4-byte little-endian
	  length and the bytes, and reads 64 lowercase hexadecimal characters.
	- On POSIX the helper closes every inherited descriptor above the standard
	  three at startup, so it never keeps the compiler server's sockets open.
	  If the script itself fails, it closes its output and then reads its input
	  to the end, so the compiler sees end of file rather than a broken pipe.
	- Any failure (start, banner, self-check, a malformed or short reply)
	  closes the helper and marks the native path unavailable for the rest of
	  the request; the caller then hashes in Eval. Digests are identical on
	  both paths, so artifacts and manifests do not depend on which one ran.
	- `beginRequest` at the start of each compiler request closes any helper
	  left from an earlier one and resets the counters; `endRequest` closes the
	  helper on success, on the compiler's abort paths, and before a fatal
	  diagnostic (`CDiagnostic.fatal`).

	The define `reflaxe_c_disable_native_sha256` forces the Eval path for one
	request.

	Known limits: a helper killed from outside while the compiler is writing
	to it can still raise a broken-pipe signal that ends the compiler, and the
	pinned Haxe launcher and `haxe --connect` then report exit 0
	(haxe_c-wlap.40); a helper that stops answering blocks the compiler,
	because Eval macros cannot time out a blocking read; and Windows
	behaviour is not yet tested on a real host, where inherited sockets are
	not closed, so a helper orphaned by an uncatchable failure could keep the
	server's client connection open. A trusted Python helper does none of this
	in normal use, and the define is the switch when it does.
**/
typedef NativeSha256Counts = {
	var nativeCalls:Int;
	var nativeBytes:Float;
	var evalCalls:Int;
	var evalBytes:Float;
	var helpersStarted:Int;
}

/** One way to start a helper: an executable and its arguments. */
typedef NativeSha256Command = {
	final executable:String;
	final arguments:Array<String>;
}

/**
	Owns the request-local native SHA-256 helper; see the module documentation.

	A class with static state, rather than an instance, because the helper
	must be reachable from `CContentDigest.sha256Hex`, a module-level function
	that callers throughout the compiler use without a context object.
**/
final class NativeSha256 {
	/** Inputs smaller than this many bytes are always hashed in Eval. */
	public static inline final MINIMUM_NATIVE_BYTES = 1024;

	/** Define that forces the Eval implementation for one compiler request. */
	public static inline final DISABLE_DEFINE = "reflaxe_c_disable_native_sha256";

	/** First line the helper writes, without its newline, read before anything is sent to it. */
	static inline final HELPER_BANNER_LINE = "hxc-sha256-v1";

	/**
		The helper program. It writes the banner, then answers each 4-byte
		little-endian length plus bytes with their SHA-256 in hex. On failure it
		closes descriptor 1 itself (`sys.stdout.buffer.close()` would leave the
		descriptor open, because Python opens standard streams with
		`closefd=False`) and then drains its input, so the compiler reads end of
		file instead of waiting forever or writing into a broken pipe.
	**/
	static inline final HELPER_SCRIPT = "import hashlib, os, sys
if os.name == 'posix':
    try:
        limit = min(os.sysconf('SC_OPEN_MAX'), 65536)
    except (OSError, ValueError):
        limit = 65536
    if limit <= 3:
        limit = 65536
    os.closerange(3, limit)
r = sys.stdin.buffer
w = sys.stdout.buffer
w.write(b'hxc-sha256-v1\\n')
w.flush()
try:
    while True:
        header = r.read(4)
        if len(header) < 4:
            break
        size = int.from_bytes(header, 'little')
        data = r.read(size)
        if len(data) < size:
            break
        w.write(hashlib.sha256(data).hexdigest().encode('ascii'))
        w.flush()
except BaseException:
    try:
        os.close(1)
    except BaseException:
        pass
    try:
        while r.read(65536):
            pass
    except BaseException:
        pass
";

	#if (eval && macro)
	@:persistent
	#end
	static var helper:Null<Process> = null;

	static var unavailable = false;
	static var disabled = false;
	static var forceEval = false;
	static var testCommands:Null<Array<NativeSha256Command>> = null;
	static var counts:NativeSha256Counts = emptyCounts();
	static var lastRejection:Null<String> = null;

	/**
		Return the SHA-256 of `input` as 64 lowercase hexadecimal characters,
		or null when the caller must hash it in Eval: the input is small, the
		Eval path is forced, or no trusted helper is available.
	**/
	public static function digestHex(input:Bytes):Null<String> {
		if (input.length < MINIMUM_NATIVE_BYTES || disabled || forceEval || unavailable)
			return null;
		final process = helper != null ? helper : start();
		if (process == null)
			return null;
		try {
			final digest = request(process, input);
			counts.nativeCalls++;
			counts.nativeBytes += input.length;
			return digest;
		} catch (_:haxe.Exception) {
			disable();
			return null;
		}
	}

	/** Record one input that `CContentDigest` hashed in Eval. */
	public static function recordEval(byteLength:Int):Void {
		counts.evalCalls++;
		counts.evalBytes += byteLength;
	}

	/** This request's counts so far; the compiler reports them before `endRequest`. */
	public static function requestCounts():NativeSha256Counts
		return {
			nativeCalls: counts.nativeCalls,
			nativeBytes: counts.nativeBytes,
			evalCalls: counts.evalCalls,
			evalBytes: counts.evalBytes,
			helpersStarted: counts.helpersStarted
		};

	/**
		Start one compiler request: close any helper an earlier request left
		open, reset the counters, and apply the request's Eval-only define.
	**/
	public static function beginRequest(disableNative:Bool):Void {
		close();
		unavailable = false;
		disabled = disableNative;
		counts = emptyCounts();
	}

	/** End one compiler request: stop its helper and clear its Eval-only define. */
	public static function endRequest():Void {
		close();
		unavailable = false;
		disabled = false;
	}

	/** Whether a helper process is currently open. */
	public static function isRunning():Bool
		return helper != null;

	/** Run `body` with every digest computed in Eval, then restore the previous mode. */
	public static function withEvalOnly<T>(body:() -> T):T {
		final previous = forceEval;
		forceEval = true;
		try {
			final result = body();
			forceEval = previous;
			return result;
		} catch (error:haxe.Exception) {
			forceEval = previous;
			throw error;
		}
	}

	/**
		Test seam: run `body` with `commands` in place of the Python interpreters,
		on a fresh helper state, so tests can exercise broken or missing helpers.
		Any open helper is closed before and after `body`, and the previous
		commands are restored; other request state is not saved.
	**/
	public static function withHelperCommandsForTest<T>(commands:Array<NativeSha256Command>, body:() -> T):T {
		final previous = testCommands;
		close();
		unavailable = false;
		lastRejection = null;
		testCommands = commands;
		try {
			final result = body();
			close();
			unavailable = false;
			testCommands = previous;
			return result;
		} catch (error:haxe.Exception) {
			close();
			unavailable = false;
			testCommands = previous;
			throw error;
		}
	}

	/** The real helper program, so tests can run it with a deliberately broken `hashlib`. */
	public static function helperScriptForTest():String
		return HELPER_SCRIPT;

	/** The `-c` argument that runs `script` from a base64 literal. */
	public static function pythonArgument(script:String):String
		return "import base64;exec(base64.b64decode('" + Base64.encode(Bytes.ofString(script)) + "'))";

	static function emptyCounts():NativeSha256Counts
		return {
			nativeCalls: 0,
			nativeBytes: 0.0,
			evalCalls: 0,
			evalBytes: 0.0,
			helpersStarted: 0
		};

	/** The ways to start a helper, in the order they are tried. */
	static function commands():Array<NativeSha256Command> {
		if (testCommands != null)
			return testCommands;
		final script = pythonArgument(HELPER_SCRIPT);
		return [
			{executable: "python3", arguments: ["-I", "-c", script]},
			{executable: "python", arguments: ["-I", "-c", script]}
		];
	}

	/** Start, handshake and self-check a helper, or mark the native path unavailable. */
	static function start():Null<Process> {
		final check = selfCheckInput();
		final expected = evalSha256Hex(check);
		for (command in commands()) {
			final candidate = spawn(command);
			if (candidate == null) {
				lastRejection = "spawn";
				continue;
			}
			final rejection = trustProblem(candidate, check, expected);
			if (rejection == null) {
				helper = candidate;
				counts.helpersStarted++;
				lastRejection = null;
				return candidate;
			}
			lastRejection = rejection;
			closeProcess(candidate);
		}
		unavailable = true;
		return null;
	}

	static function spawn(command:NativeSha256Command):Null<Process> {
		try {
			return new Process(command.executable, command.arguments);
		} catch (_:haxe.Exception) {
			return null;
		}
	}

	/**
		Why a freshly started helper cannot be trusted, or null when it can:
		`banner` when it does not print the banner first, `malformed` when its
		self-check reply is not a lowercase hex digest, and `self-check` when
		the digest differs from the Eval implementation's.
	**/
	static function trustProblem(candidate:Process, check:Bytes, expected:String):Null<String> {
		try {
			// One line, not a fixed byte count: a program that prints a shorter
			// line and then waits for input cannot stall this read.
			if (candidate.stdout.readLine() != HELPER_BANNER_LINE)
				return "banner";
		} catch (_:haxe.Exception) {
			return "banner";
		}
		final answer = try request(candidate, check) catch (_:haxe.Exception) null;
		if (answer == null)
			return "malformed";
		return answer == expected ? null : "self-check";
	}

	/** Why the last start attempt rejected a helper, for tests; null after a success. */
	public static function lastRejectionForTest():Null<String>
		return lastRejection;

	/** Send one input and read one validated 64-character lowercase hex digest. */
	static function request(process:Process, input:Bytes):String {
		final output = process.stdin;
		output.bigEndian = false;
		output.writeInt32(input.length);
		output.writeFullBytes(input, 0, input.length);
		output.flush();
		final answer = process.stdout.readString(64);
		if (!isLowerHexDigest(answer))
			throw new haxe.Exception("native SHA-256 helper returned a malformed digest");
		return answer;
	}

	/** Whether `value` is exactly 64 lowercase hexadecimal characters. */
	static function isLowerHexDigest(value:String):Bool {
		if (value.length != 64)
			return false;
		for (index in 0...64) {
			final code = StringTools.fastCodeAt(value, index);
			if (!(code >= "0".code && code <= "9".code || code >= "a".code && code <= "f".code))
				return false;
		}
		return true;
	}

	/**
		Fixed self-check input: ASCII, multibyte UTF-8, a NUL byte, and enough
		bytes for several SHA-256 blocks, so a helper that mishandled length
		framing or binary data fails before it is trusted.
	**/
	static function selfCheckInput():Bytes {
		final text = new StringBuf();
		for (index in 0...40)
			text.add('hxc-sha256-self-check-$index-é🙂\u{0}');
		return Bytes.ofString(text.toString());
	}

	static function disable():Void {
		close();
		unavailable = true;
	}

	static function close():Void {
		final process = helper;
		helper = null;
		if (process != null)
			closeProcess(process);
	}

	/** Close the helper's input so it exits, then release the process. */
	static function closeProcess(process:Process):Void {
		try
			process.stdin.close()
		catch (_:haxe.Exception) {}
		try
			process.close()
		catch (_:haxe.Exception) {}
	}
}
#end
