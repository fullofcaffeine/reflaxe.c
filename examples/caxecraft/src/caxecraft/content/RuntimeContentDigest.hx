package caxecraft.content;

import haxe.io.Bytes;

/**
	Computes the SHA-256 digests that authenticate Caxecraft content packages.

	Every package manifest, runtime receipt, and campaign receipt stores the
	digest of the exact bytes it names. Opening a package, refreshing it, and
	saving an editor draft all check or recompute those digests here, so this
	module decides how every content-package digest is computed.

	Native C builds use Haxe's standard `haxe.crypto.Sha256`. Haxe's Eval
	interpreter, which runs the content tools and most Caxecraft probes, gets a
	streaming worker instead. The standard implementation first copies the whole
	input into an array of boxed integers and then runs its rounds over that
	array. An Eval profile of the editor package save probe showed the standard
	worker, repeated for every file of the 15 MB checked package, taking nearly
	all of the probe's interpreted time. Both workers
	produce the same digest. `Sha256Probe` checks the digest that each host
	actually runs against independent Python `hashlib` evidence, on Eval and in
	generated native C.

	The compiler solves the same Eval cost in `reflaxe.c.CContentDigest`. The two
	workers are separate copies on purpose: the compiler's copy is compile-time
	host code in another product, and the game must not depend on compiler
	internals.
**/
/** Compute the digest of the exact bytes verified during content publication. */
function runtimeSha256(input:Bytes):Bytes {
	#if eval
	return new EvalSha256().digest(input);
	#else
	return haxe.crypto.Sha256.make(input);
	#end
}

/** Return the package digest as the canonical lowercase 64-digit receipt. */
function runtimeSha256Hex(input:Bytes):String {
	final digest = runtimeSha256(input);
	final digits = "0123456789abcdef";
	final output = new StringBuf();
	for (index in 0...digest.length) {
		final value = digest.get(index);
		output.addChar(digits.charCodeAt(value >>> 4));
		output.addChar(digits.charCodeAt(value & 15));
	}
	return output.toString();
}

#if eval
/**
	A streaming SHA-256 worker for Haxe's Eval interpreter.

	It reads each complete 64-byte block straight from the input and keeps only
	a 64-word message schedule plus the final one or two padded blocks, so it
	never builds a copy of the whole input. The schedule and round constants are
	ordinary `Array<Int>` values because Eval reads an array word directly.
	Plain `Int` addition is correct here because Eval integers wrap at 32 bits,
	which is the modular addition SHA-256 needs.

	A worker is single-use: `digest` folds the input into the hash state, so
	create one worker per input. A class fits better than module functions
	because the eight hash words and the schedule are per-digest mutable state.
**/
private final class EvalSha256 {
	static final ROUND_CONSTANTS:Array<Int> = [
		0x428A2F98, 0x71374491, 0xB5C0FBCF, 0xE9B5DBA5, 0x3956C25B, 0x59F111F1, 0x923F82A4, 0xAB1C5ED5,
		0xD807AA98, 0x12835B01, 0x243185BE, 0x550C7DC3, 0x72BE5D74, 0x80DEB1FE, 0x9BDC06A7, 0xC19BF174,
		0xE49B69C1, 0xEFBE4786, 0x0FC19DC6, 0x240CA1CC, 0x2DE92C6F, 0x4A7484AA, 0x5CB0A9DC, 0x76F988DA,
		0x983E5152, 0xA831C66D, 0xB00327C8, 0xBF597FC7, 0xC6E00BF3, 0xD5A79147, 0x06CA6351, 0x14292967,
		0x27B70A85, 0x2E1B2138, 0x4D2C6DFC, 0x53380D13, 0x650A7354, 0x766A0ABB, 0x81C2C92E, 0x92722C85,
		0xA2BFE8A1, 0xA81A664B, 0xC24B8B70, 0xC76C51A3, 0xD192E819, 0xD6990624, 0xF40E3585, 0x106AA070,
		0x19A4C116, 0x1E376C08, 0x2748774C, 0x34B0BCB5, 0x391C0CB3, 0x4ED8AA4A, 0x5B9CCA4F, 0x682E6FF3,
		0x748F82EE, 0x78A5636F, 0x84C87814, 0x8CC70208, 0x90BEFFFA, 0xA4506CEB, 0xBEF9A3F7, 0xC67178F2
	];

	final schedule:Array<Int> = [for (_ in 0...64) 0];
	var h0:Int = 0x6A09E667;
	var h1:Int = 0xBB67AE85;
	var h2:Int = 0x3C6EF372;
	var h3:Int = 0xA54FF53A;
	var h4:Int = 0x510E527F;
	var h5:Int = 0x9B05688C;
	var h6:Int = 0x1F83D9AB;
	var h7:Int = 0x5BE0CD19;

	public function new() {}

	/**
		Hash one complete byte sequence and return its 32-byte digest.

		The loop condition `offset <= input.length - 64` cannot overflow, unlike
		`offset + 64 <= input.length`. The tail block carries the 0x80 end marker
		and the message length in bits as a big-endian 64-bit value; it needs a
		second block when fewer than nine bytes remain after the data.
	**/
	public function digest(input:Bytes):Bytes {
		var offset = 0;
		while (offset <= input.length - 64) {
			compress(input, offset);
			offset += 64;
		}

		final remaining = input.length - offset;
		final tail = Bytes.alloc(remaining <= 55 ? 64 : 128);
		tail.blit(0, input, offset, remaining);
		tail.set(remaining, 0x80);
		writeBigEndian(tail, tail.length - 8, input.length >>> 29);
		writeBigEndian(tail, tail.length - 4, input.length << 3);
		compress(tail, 0);
		if (tail.length == 128)
			compress(tail, 64);

		final output = Bytes.alloc(32);
		writeBigEndian(output, 0, h0);
		writeBigEndian(output, 4, h1);
		writeBigEndian(output, 8, h2);
		writeBigEndian(output, 12, h3);
		writeBigEndian(output, 16, h4);
		writeBigEndian(output, 20, h5);
		writeBigEndian(output, 24, h6);
		writeBigEndian(output, 28, h7);
		return output;
	}

	/** Fold the 64-byte block at `offset` into the eight hash words. */
	function compress(input:Bytes, offset:Int):Void {
		for (index in 0...16)
			schedule[index] = readBigEndian(input, offset + index * 4);
		for (index in 16...64) {
			final previous2 = schedule[index - 2];
			final previous15 = schedule[index - 15];
			final gamma1 = rotateRight(previous2, 17) ^ rotateRight(previous2, 19) ^ (previous2 >>> 10);
			final gamma0 = rotateRight(previous15, 7) ^ rotateRight(previous15, 18) ^ (previous15 >>> 3);
			schedule[index] = gamma1 + schedule[index - 7] + gamma0 + schedule[index - 16];
		}

		var a = h0;
		var b = h1;
		var c = h2;
		var d = h3;
		var e = h4;
		var f = h5;
		var g = h6;
		var h = h7;
		for (index in 0...64) {
			final sigma1 = rotateRight(e, 6) ^ rotateRight(e, 11) ^ rotateRight(e, 25);
			// These equivalent bitwise forms create fewer temporary integers in Eval.
			final choose = g ^ (e & (f ^ g));
			final first = h + sigma1 + choose + ROUND_CONSTANTS[index] + schedule[index];
			final sigma0 = rotateRight(a, 2) ^ rotateRight(a, 13) ^ rotateRight(a, 22);
			final majority = (a & b) | (c & (a | b));
			final second = sigma0 + majority;
			h = g;
			g = f;
			f = e;
			e = d + first;
			d = c;
			c = b;
			b = a;
			a = first + second;
		}
		h0 += a;
		h1 += b;
		h2 += c;
		h3 += d;
		h4 += e;
		h5 += f;
		h6 += g;
		h7 += h;
	}

	static inline function rotateRight(value:Int, amount:Int):Int
		return (value >>> amount) | (value << (32 - amount));

	/** Read one big-endian 32-bit word; `Bytes.getInt32` is little-endian. */
	static inline function readBigEndian(input:Bytes, offset:Int):Int {
		final little = input.getInt32(offset);
		return (little >>> 24) | ((little >>> 8) & 0x0000FF00) | ((little << 8) & 0x00FF0000) | (little << 24);
	}

	static inline function writeBigEndian(output:Bytes, offset:Int, value:Int):Void {
		output.set(offset, value >>> 24);
		output.set(offset + 1, value >>> 16);
		output.set(offset + 2, value >>> 8);
		output.set(offset + 3, value);
	}
}
#end
