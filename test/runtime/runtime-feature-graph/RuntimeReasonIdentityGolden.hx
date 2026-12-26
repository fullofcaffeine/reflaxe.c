import reflaxe.c.CDiagnostic.CDiagnosticId;
import reflaxe.c.ir.HxcSourceSpan;
import reflaxe.c.runtime.RuntimeFeatureError;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimeFeatureId;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimeReasonOwner;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimeReasonOwnerRecord;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimeRequirementCandidate;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimeRequirementReason;
import reflaxe.c.runtime.RuntimeFeatureRegistry;
import reflaxe.c.runtime.RuntimeReasonIdentity.joinRuntimeReasons;
import reflaxe.c.runtime.RuntimeReasonIdentity.ownerRecords;
import reflaxe.c.runtime.RuntimeReasonIdentity.placeText;

using Lambda;

/**
	Checks that a runtime reason keeps its name while the source around it moves.

	What: small hand-made requirement lists go through the same joining code as a
	real build.

	Why: the committed runtime plan is reviewed as a text difference. The rules
	below are what keeps an unrelated edit out of that difference, and what
	proves that the shorter report still contains every place.

	How: each case compares IDs, owner lines, and expanded places before and
	after one edit. Expansion here is written separately from the compiler, so a
	mistake in the relative form cannot cancel itself out.
**/
class RuntimeReasonIdentityGolden {
	static inline final FILE = "game/Inventory.hx";

	public static function verify():Void {
		verifyInsertion();
		verifyMovedDeclaration();
		verifyJoining();
		verifyNoLoss();
		verifyCollision();
	}

	/** A new module that sorts first adds its own reason and changes no other. */
	static function verifyInsertion():Void {
		final before = [need("game.Inventory.add", 10, 12), need("game.Inventory.drop", 20, 22)];
		final after = [need("aaa.First.run", 1, 2)].concat(before);
		final known = joinRuntimeReasons(before);
		final grown = joinRuntimeReasons(after);
		if (grown.length != 3 || known.exists(reason -> !grown.exists(other -> other.id == reason.id)))
			throw "an unrelated module changed the ID of an existing runtime reason";
	}

	/** Lines added above a declaration change its first line and nothing else. */
	static function verifyMovedDeclaration():Void {
		final before = joinRuntimeReasons([need("game.Inventory.add", 10, 12)]);
		final after = joinRuntimeReasons([need("game.Inventory.add", 17, 19)]);
		final ownersBefore = ownerRecords(before);
		final ownersAfter = ownerRecords(after);
		if (before[0].id != after[0].id || texts(before[0], ownersBefore).join(",") != texts(after[0], ownersAfter).join(","))
			throw "moving a declaration changed a runtime reason";
		if (ownersBefore[0].line != 10 || ownersAfter[0].line != 17)
			throw "the owner list lost the first line of its declaration";
	}

	/** Equal meanings share a record; every other difference keeps them apart. */
	static function verifyJoining():Void {
		final base = need("game.Inventory.add", 10, 12);
		final joined = joinRuntimeReasons([need("game.Inventory.add", 10, 15), base, base]);
		if (joined.length != 1 || joined[0].places.length != 2 || joined[0].places[0].startLine != 12)
			throw "equal runtime reasons did not join into one record with sorted places";
		final apart = joinRuntimeReasons([
			base,
			need("game.Inventory.add", 10, 12, "String copy"),
			need("game.Inventory.add", 10, 12, "Array copy", "copy"),
			need("game.Inventory.add", 10, 12, "Array copy", "retain", "borrow the value"),
			// Without exact part lengths, these two could spell the same text.
			need("game.Inventory", 10, 12, "a:b"),
			need("game.Inventory:a", 10, 12, "b")
		]);
		if (apart.length != 6)
			throw 'different runtime reasons were joined: ${apart.length} of 6 remain';
	}

	/** Expanding the report gives back each requirement exactly once. */
	static function verifyNoLoss():Void {
		final candidates = [
			need("game.Inventory.add", 10, 12),
			need("game.Inventory.add", 10, 14),
			// A macro can place a body above its declaration or in another file.
			need("game.Inventory.add", 10, 4),
			new RuntimeRequirementCandidate(owner("game.Inventory.add", 10), RuntimeFeatureId.parse("array"), "retain", "runtime-operation", "Array copy",
				new HxcSourceSpan("game/Macro.hx", 7, 3, 9, 1)),
			new RuntimeRequirementCandidate(new RuntimeReasonOwner("Array", null), RuntimeFeatureId.parse("array"), "retain", "runtime-operation",
				"Array copy", new HxcSourceSpan(FILE, 30, 2, 30, 9))
		];
		final reasons = joinRuntimeReasons(candidates);
		final owners = ownerRecords(reasons);
		final expanded = [
			for (reason in reasons)
				for (text in texts(reason, owners))
					'${reason.owner.id} ${expand(text, owners.find(record -> record.id == reason.owner.id))}'
		];
		final expected = [
			for (candidate in candidates)
				'${candidate.owner.id} ${candidate.source.file}:${candidate.source.startLine}:${candidate.source.startColumn}..${candidate.source.endLine}:${candidate.source.endColumn}'
		];
		expanded.sort(RuntimeFeatureRegistry.compareUtf8);
		expected.sort(RuntimeFeatureRegistry.compareUtf8);
		if (expanded.join("\n") != expected.join("\n"))
			throw 'the joined runtime report lost a place:\n${expanded.join("\n")}\nexpected:\n${expected.join("\n")}';
	}

	/** Two meanings under one ID stop the build instead of hiding one of them. */
	static function verifyCollision():Void {
		var refused = false;
		try {
			joinRuntimeReasons([need("game.Inventory.add", 10, 12), need("game.Inventory.drop", 20, 22)], _ -> "0123456789abcdef");
		} catch (error:RuntimeFeatureError) {
			refused = error.diagnosticId == CDiagnosticId.InternalCompilerError
				&& error.message.indexOf("two different runtime reasons share the ID `runtime.array.retain.h0123456789abcdef`") >= 0;
		}
		if (!refused)
			throw "two runtime reasons were admitted under one ID";
	}

	static function need(ownerId:String, ownerLine:Int, line:Int, surface = "Array copy", operationId = "retain",
			?alternative:String):RuntimeRequirementCandidate
		return new RuntimeRequirementCandidate(owner(ownerId, ownerLine), RuntimeFeatureId.parse("array"), operationId, "runtime-operation", surface,
			new HxcSourceSpan(FILE, line, 5, line, 20), alternative);

	static function owner(id:String, line:Int):RuntimeReasonOwner
		return new RuntimeReasonOwner(id, new HxcSourceSpan(FILE, line, 2, line + 5, 3));

	static function texts(reason:RuntimeRequirementReason, owners:Array<RuntimeReasonOwnerRecord>):Array<String> {
		final record = owners.find(record -> record.id == reason.owner.id);
		return reason.places.map(place -> placeText(place, record));
	}

	/** Undo the relative form from its documented grammar alone. */
	static function expand(text:String, record:RuntimeReasonOwnerRecord):String {
		final relative = ~/^([+-][0-9]+):([0-9]+)\.\.([+-][0-9]+):([0-9]+)$/;
		if (!relative.match(text))
			return text;
		final first = record.line;
		if (first == null)
			throw "a relative place belongs to an owner without a line";
		function line(offset:String):Int
			return first + Std.parseInt(StringTools.replace(offset, "+", ""));
		return '${record.file}:${line(relative.matched(1))}:${relative.matched(2)}..${line(relative.matched(3))}:${relative.matched(4)}';
	}
}
