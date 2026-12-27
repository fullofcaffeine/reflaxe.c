package reflaxe.c.runtime;

import haxe.crypto.Md5;
import reflaxe.c.CDiagnostic.CDiagnosticId;
import reflaxe.c.ir.HxcSourceSpan;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimeReasonOwner;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimeReasonOwnerRecord;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimeRequirementCandidate;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimeRequirementReason;

/**
	Gives every runtime reason a name that unrelated source changes cannot move.

	What: this module joins checked source requirements into reasons, forms their
	IDs, and writes their source places relative to the owning declaration.

	Why: the runtime plan is a committed, reviewed report. A number that counts
	all reasons of the program moves when any module gains one reason, and a
	line number moves when a comment is added above it. Both once changed more
	than 100,000 report lines for two real additions.

	How: a reason is named by its meaning, not by its position. Its parts are the
	owning Haxe declaration, the runtime feature and operation, and the
	descriptive kind, surface, and alternative. Requirements that agree in all of
	them are one reason with several places. The places count lines from the
	first line of the owner, and that line is stored once per owner.
**/
/**
	The number of digest digits in an ID: 16 hexadecimal digits are 64 bits.

	For 25,000 reasons the chance that any two share an ID is about 2 in 10^11,
	and such a collision stops the build. A change of this length or of the
	digest renames every reason, so it needs a new plan schema version.
**/
private inline final ID_DIGEST_LENGTH = 16;

/** One reason while its places are still being collected. */
private typedef OpenReason = {
	final id:String;
	final first:RuntimeRequirementCandidate;
	final places:Array<HxcSourceSpan>;
}

/**
	Join requirements with the same meaning and give each result a stable ID.

	The input order does not matter. `digest` exists so that a test can force two
	meanings onto one ID; compiler code never supplies it. Such a collision stops
	the build, because two reasons under one name would falsify the report.
**/
function joinRuntimeReasons(candidates:Array<RuntimeRequirementCandidate>, ?digest:String->String):Array<RuntimeRequirementReason> {
	final digestText = digest == null ? defaultDigest : digest;
	final reasonsByMeaning:Map<String, OpenReason> = [];
	final usedIds:Map<String, Bool> = [];
	for (candidate in candidates) {
		final meaning = reasonMeaning(candidate);
		final known = reasonsByMeaning.get(meaning);
		if (known != null) {
			known.places.push(candidate.source);
			continue;
		}
		final id = "runtime."
			+ candidate.featureId.text()
			+ "."
			+ candidate.operationId
			+ ".h"
			+ digestText(meaning).substr(0, ID_DIGEST_LENGTH);
		if (usedIds.exists(id))
			throw new RuntimeFeatureError(CDiagnosticId.InternalCompilerError, 'two different runtime reasons share the ID `$id`',
				[candidate.featureId.text()]);
		usedIds.set(id, true);
		reasonsByMeaning.set(meaning, {id: id, first: candidate, places: [candidate.source]});
	}
	final reasons = [
		for (open in reasonsByMeaning)
			new RuntimeRequirementReason(open.id, open.first.featureId, open.first.operationId, open.first.kind, open.first.surface, open.first.owner,
				open.places, open.first.alternative)
	];
	reasons.sort((left, right) -> RuntimeFeatureRegistry.compareUtf8(left.id, right.id));
	return reasons;
}

/** Sort places by file and position, and drop exact repetitions. */
function canonicalPlaces(input:Array<HxcSourceSpan>):Array<HxcSourceSpan> {
	final places = input.copy();
	places.sort(compareSpans);
	final result:Array<HxcSourceSpan> = [];
	for (place in places)
		if (result.length == 0 || compareSpans(result[result.length - 1], place) != 0)
			result.push(place);
	return result;
}

/**
	List each owner once, with the file and first line of its declaration.

	Generic copies and generated adapters name the same Haxe declaration. If
	compiler positions for it disagree, the first one in source order is used by
	every reason, so the list and the relative places always fit together.
**/
function ownerRecords(reasons:Array<RuntimeRequirementReason>):Array<RuntimeReasonOwnerRecord> {
	final declarations:Map<String, Null<HxcSourceSpan>> = [];
	for (reason in reasons) {
		final owner = reason.owner;
		final known = declarations.get(owner.id);
		final next = owner.declaration;
		if (known == null)
			declarations.set(owner.id, next);
		else if (next != null && compareSpans(next, known) < 0)
			declarations.set(owner.id, next);
	}
	final ids = [for (id in declarations.keys()) id];
	ids.sort(RuntimeFeatureRegistry.compareUtf8);
	return [
		for (id in ids) {
			final declaration = declarations.get(id);
			{id: id, file: declaration == null ? null : declaration.file, line: declaration == null ? null : declaration.startLine};
		}
	];
}

/**
	Write one place for the report.

	`+3:12..+3:40` starts three lines below the first line of the owner, at column
	12. A place outside the owner's file, or of an owner without a declaration,
	is written in full as `file:line:column..line:column`. Nothing is dropped or
	corrected here: adding the owner's line gives back the exact compiler span.
**/
function placeText(place:HxcSourceSpan, owner:RuntimeReasonOwnerRecord):String {
	final line = owner.line;
	if (line == null || owner.file != place.file)
		return "" + place.file + ":" + place.startLine + ":" + place.startColumn + ".." + place.endLine + ":" + place.endColumn;
	return ""
		+ signed(place.startLine - line)
		+ ":"
		+ place.startColumn
		+ ".."
		+ signed(place.endLine - line)
		+ ":"
		+ place.endColumn;
}

private function signed(value:Int):String
	return value < 0 ? Std.string(value) : "+" + value;

/** Spell the parts of a reason without a separator that could be ambiguous. */
private function reasonMeaning(candidate:RuntimeRequirementCandidate):String {
	final alternative = candidate.alternative;
	return [
		candidate.owner.id,
		candidate.featureId.text(),
		candidate.operationId,
		candidate.kind,
		candidate.surface
	].map(lengthPrefixed).join("") + (alternative == null ? "-" : lengthPrefixed(alternative));
}

private function lengthPrefixed(value:String):String
	return value.length + ":" + value;

/**
	Turn the meaning of a reason into digest digits for its name, with MD5.

	The digits are only a name inside one report. Nothing trusts them, and a
	collision stops the build. Do not use this function for content hashes, cache
	keys, or provenance: those need `CContentDigest.sha256Hex`.

	Compile time is the reason for MD5. The macro interpreter has a native MD5
	but runs SHA-256 as interpreted Haxe. For texts of this size one digest took
	about 0.6 microseconds against 75, and a large program has many thousands of
	reasons.
**/
private function defaultDigest(text:String):String
	return Md5.encode(text);

private function compareSpans(left:HxcSourceSpan, right:HxcSourceSpan):Int {
	final file = RuntimeFeatureRegistry.compareUtf8(left.file, right.file);
	if (file != 0)
		return file;
	if (left.startLine != right.startLine)
		return left.startLine - right.startLine;
	if (left.startColumn != right.startColumn)
		return left.startColumn - right.startColumn;
	if (left.endLine != right.endLine)
		return left.endLine - right.endLine;
	return left.endColumn - right.endColumn;
}
