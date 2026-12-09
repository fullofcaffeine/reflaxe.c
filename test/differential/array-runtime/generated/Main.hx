import haxe.io.Bytes;

/** Plain nested element used to prove that the payload Array remains specialized. */
enum ManagedCommand {
	Number(value:Int);
}

/** Tagged value whose active constructor may own one managed Array reference. */
enum ManagedEnvelope {
	Idle;
	Schedule(arguments:Array<ManagedCommand>);
}

/**
	Small result value that reproduces an Array selected by an exhaustive switch.

	The `Planned` payload stays owned by the enclosing enum while its switch arm
	reads it. A value-producing switch must retain the selected Array before that
	enum owner is destroyed.
**/
enum ArrayPlan {
	PlanRejected;
	Planned(values:Array<Int>);
}

/** Closed record used to exercise an Array owner nested inside another Array element. */
typedef ManagedRecord = {
	final commands:Array<ManagedCommand>;
}

/**
	A String identifier plus a managed Array field, matching editor catalog data.

	Copying this record through one comprehension makes two ownership operations
	share the `value.id` source span. That is intentional regression pressure for
	runtime-reason reconciliation, not a reason to split natural Haxe source.
**/
typedef CatalogRecord = {
	final id:String;
	final commands:Array<ManagedCommand>;
}

/**
	Reads an Array through an ordinary instance method without keeping it.

	The instance gives the fixture a direct-method call boundary distinct from a
	static function. Its parameter is borrowed only while `length` runs; the
	caller remains responsible for a fresh Array literal passed to it.
**/
final class FreshArrayReader {
	public function new() {}

	/** Return the length of one caller-owned Array without retaining it. */
	public function length(values:Array<Int>):Int
		return values.length;
}

/** Ordinary-Haxe executable for typed managed-record Array elements. */
final class Main {
	static var joinSeparatorEvaluations:Int = 0;
	static var sortComparatorCalls:Int = 0;
	static var updateIndexEvaluations:Int = 0;

	/** Return one separator while proving `Array.join` evaluates it once. */
	static function observedSeparator(value:String):String {
		joinSeparatorEvaluations += 1;
		return value;
	}

	/** Return one index while proving an indexed update evaluates it once. */
	static function observedUpdateIndex(value:Int):Int {
		updateIndexEvaluations += 1;
		return value;
	}

	/** Build one fresh managed String so Array insertion must transfer ownership. */
	static function fromCode(code:Int):String
		return String.fromCharCode(code);

	/** Build and mutate the explicit empty constructor used by standard-library helpers. */
	static function constructedIntegerArraySum():Int {
		final values = new Array<Int>();
		values.push(40);
		values[0] |= 1;
		values.push(1);
		updateIndexEvaluations = 0;
		final postfixIncrement = values[observedUpdateIndex(0)]++;
		final prefixIncrement = ++values[observedUpdateIndex(1)];
		final postfixDecrement = values[observedUpdateIndex(0)]--;
		final prefixDecrement = --values[observedUpdateIndex(1)];
		return postfixIncrement + prefixIncrement + postfixDecrement + prefixDecrement + values[0] + values[1];
	}

	/** Prove the same constructor keeps a managed String element's lifecycle. */
	static function constructedStringArrayLength():Int {
		final values = new Array<String>();
		values.push(fromCode(0x1F642));
		return values[0].length;
	}

	/** Grow a primitive Array sparsely and observe its length and assigned slots. */
	static function sparseIntegerAssignmentTrace():Int {
		final values:Array<Int> = [];
		values[4] = 9;
		values[1] = 5;
		// Eval keeps primitive gaps as null, while static targets use the exact Int
		// default. The independent C fixture verifies those native zero-filled gaps.
		return values.length * 100 + values[1] * 10 + values[4];
	}

	/** Grow a managed Array sparsely and prove that untouched slots stay null. */
	static function sparseStringAssignmentTrace():Int {
		final values:Array<String> = [];
		values[2] = fromCode(65);
		return values.length * 10 + (values[0] == null ? 1 : 0) + (values[1] == null ? 2 : 0) + values[2].length;
	}

	static function main():Void {
		final values:Array<Int> = [10, 20];
		final constructedIntegerSum = constructedIntegerArraySum();
		final constructedStringLength = constructedStringArrayLength();
		final sparseIntegerTrace = sparseIntegerAssignmentTrace();
		final sparseStringTrace = sparseStringAssignmentTrace();
		final freshStaticLength = borrowedLength([2, 3, 5]);
		final freshInstanceLength = new FreshArrayReader().length([7, 11]);
		final fieldOwner = new ArrayFieldOwner();
		final originalFieldValues = fieldOwner.values;
		final originalFieldLabels = fieldOwner.labels;
		final borrowedFieldValues = [41];
		final borrowedFieldLabels = [fromCode(65)];
		final returnedFieldValues = fieldOwner.replaceBorrowed(borrowedFieldValues, borrowedFieldLabels);
		fieldOwner.assignToSelf();
		fieldOwner.values.push(1);
		fieldOwner.labels.push("B");
		fieldOwner.reset();
		fieldOwner.replaceFromCall([20, 22]);
		final conditionalFieldValues = [30, 12];
		fieldOwner.replaceConditional(false, conditionalFieldValues);
		final borrowedConditionalFieldValues = fieldOwner.values;
		fieldOwner.replaceConditional(true, conditionalFieldValues);
		final conditionalFieldElement = fieldOwner.setConditional(0, true);
		final localFresh = ArrayLocalReplacement.freshReplacement();
		final localBorrowedSource = [8];
		final localBorrowed = ArrayLocalReplacement.borrowedReplacement(localBorrowedSource);
		final localAlias = ArrayLocalReplacement.aliasReplacement();
		final localLoop = ArrayLocalReplacement.loopReplacement(4);
		final localBranchReplaced = ArrayLocalReplacement.branchReplacement(true);
		final localBranchKept = ArrayLocalReplacement.branchReplacement(false);
		final localEarly = ArrayLocalReplacement.earlyReturn(true);
		final localLate = ArrayLocalReplacement.earlyReturn(false);
		final localConditionalSource = [21, 22];
		final localConditionalFresh = ArrayLocalReplacement.conditionalReplacement(true, localConditionalSource);
		final localConditionalBorrowed = ArrayLocalReplacement.conditionalReplacement(false, localConditionalSource);
		final localIterating = ArrayLocalReplacement.replaceWhileIterating();
		final localLoopJump = ArrayLocalReplacement.loopJumpReplacement();
		final localNested = ArrayLocalReplacement.nestedReplacement();
		final clearedIntegers = [31, 32, 33];
		final clearedIntegersAlias = clearedIntegers;
		clearedIntegers.resize(0);
		final firstConditionalValue = conditionalIndex(values, true);
		final secondConditionalValue = conditionalIndex(values, false);
		final emptyCopy = ([] : Array<Int>).copy();
		final valuesCopy = values.copy();
		valuesCopy[0] = 99;
		valuesCopy[1] = firstConditionalValue == 10 ? 77 : 88;
		valuesCopy.push(30);
		final returnedCopy = copyAndAppend(values);
		// Build this through the ordinary managed Array operations so the test
		// cannot be reduced to a constant expression before haxe.c sees it.
		final labels:Array<String> = [];
		labels.push("ready");
		labels.push("café");
		labels.push("a\u0000b");
		final conditionalLabels:Array<String> = [];
		pushConditional(conditionalLabels, true);
		pushConditional(conditionalLabels, false);
		final labelsCopy = labels.copy();
		labelsCopy.push(fromCode(0x1F680));
		final catalogCopies = copyCatalogs([{id: "en", commands: [Number(41)]}]);
		final emptySorted:Array<Int> = [];
		emptySorted.sort((left, right) -> left - right);
		final singletonSorted = [7];
		singletonSorted.sort((left, right) -> left - right);
		final alreadySorted = [1, 2, 3, 4];
		alreadySorted.sort((left, right) -> left - right);
		final reverseSorted = [4, 3, 2, 1];
		final reverseAlias = reverseSorted;
		sortComparatorCalls = 0;
		reverseSorted.sort((left, right) -> {
			sortComparatorCalls += 1;
			return left - right;
		});
		final duplicateSorted = [3, 1, 3, 2, 1];
		duplicateSorted.sort((left, right) -> left - right);
		final customSorted = [1, 4, 2, 3];
		customSorted.sort((left, right) -> right - left);
		labelsCopy.sort((left, right) -> left.length - right.length);
		joinSeparatorEvaluations = 0;
		final joined = labels.join(observedSeparator("|"));
		final emptyJoined = ([] : Array<String>).join("");
		final singletonJoined = ["solo"].join("ignored");
		final labelsAlias = labels;
		final stringified = labelsAlias.toString();
		final emptyStringified = ([] : Array<String>).toString();
		final singletonStringified = [fromCode(0x1F642)].toString();
		final alias = values;
		final history = new History();
		final absentHistory = history.takeNewest();
		final before = Bytes.alloc(1);
		final after = Bytes.alloc(1);
		before.set(0, 7);
		after.set(0, 9);
		final mixedLiteral = ["literal", labels[0], fromCode(0x1F600), labels[1].substring(1)];
		final scalarCodes = [65, 0x1F600];
		final freshComprehension = [for (code in scalarCodes) fromCode(code)];
		final borrowedComprehension = [for (label in labels) label];
		final methodValues = [1, 2, 3, 2];
		final concatenatedValues = methodValues.concat([4, 5]);
		final middleValues = methodValues.slice(1, 3);
		final negativeSlice = methodValues.slice(-3, -1);
		final clampedSlice = methodValues.slice(-99, 99);
		final emptySlice = methodValues.slice(99, 100);
		final reversedValues = methodValues;
		final reversedAlias = reversedValues;
		reversedValues.reverse();
		reversedValues.unshift(9);
		final containsThree = reversedValues.contains(3);
		final missingValue = reversedValues.contains(99);
		final firstTwo = reversedValues.indexOf(2);
		final secondTwo = reversedValues.indexOf(2, firstTwo + 1);
		final negativeTwo = reversedValues.indexOf(2, -2);
		final lastTwo = reversedValues.lastIndexOf(2);
		final earlierTwo = reversedValues.lastIndexOf(2, lastTwo - 1);
		final removedThree = reversedValues.remove(3);
		final removedMissing = reversedValues.remove(99);
		final managedMethodValues = [labels[0], labels[1], labels[0]];
		final managedConcatenated = managedMethodValues.concat([labels[2]]);
		final managedSlice = managedMethodValues.slice(1);
		managedMethodValues.reverse();
		final managedRemoved = managedMethodValues.remove(labels[1]);
		alias.push(12);
		var sum = 0;
		for (value in values)
			sum += value;
		final explicitIterator = values.iterator();
		var explicitIteratorSum = 0;
		while (explicitIterator.hasNext())
			explicitIteratorSum += explicitIterator.next();
		final pairIterator = values.keyValueIterator();
		var pairIteratorTrace = 0;
		while (pairIterator.hasNext()) {
			final pair = pairIterator.next();
			pairIteratorTrace += pair.key * 100 + pair.value;
		}
		final mappedValues = values.map(value -> value + 1);
		final filteredValues = values.filter(value -> value >= 12);
		final liveIterationValues = [2, 3];
		final liveIterator = makeIntegerIterator(liveIterationValues);
		final liveIteratorFirst = liveIterator.next();
		liveIterationValues.push(5);
		var liveIteratorRest = 0;
		while (liveIterator.hasNext())
			liveIteratorRest += liveIterator.next();

		history.add(sum, before, after, {minimum: 5, maximum: 15});
		final poppedHistory = history.takeNewest();
		if (poppedHistory != null)
			history.restore(poppedHistory);

		final poppedIntegers = [4, 5];
		final poppedIntegersAlias = poppedIntegers;
		final poppedFive = poppedIntegers.pop();
		final poppedFour = poppedIntegers.pop();
		final poppedEmpty = poppedIntegers.pop();
		final shiftedIntegers = [6, 7, 8];
		final shiftedIntegersAlias = shiftedIntegers;
		final shiftedSix = shiftedIntegers.shift();
		final shiftedSeven = shiftedIntegers.shift();
		final shiftedEight = shiftedIntegers.shift();
		final shiftedEmpty = shiftedIntegers.shift();
		final splicedIntegers = [10, 20, 30, 40];
		final splicedIntegersAlias = splicedIntegers;
		final removedInteger = splicedIntegers.splice(1, 1);
		splicedIntegers.splice(-1, 1);
		splicedIntegers.splice(99, 1);
		splicedIntegers.splice(-99, 1);
		final emptySplice:Array<Int> = [];
		emptySplice.splice(0, 1);
		final splicedLabels = labels.copy();
		final splicedLabelsAlias = splicedLabels;
		final removedLabel = splicedLabels.splice(1, 1);
		final rangeSplicedIntegers = [1, 2, 3, 4, 5];
		final rangeSplicedIntegersAlias = rangeSplicedIntegers;
		final removedIntegerRange = rangeSplicedIntegers.splice(-4, 3);
		final negativeLengthSplice = rangeSplicedIntegers.splice(0, -2);
		final discardedIntegerRange = [6, 7, 8, 9];
		discardedIntegerRange.splice(1, 2);
		final rangeSplicedLabels = [labels[0], labels[1], labels[2], labels[0]];
		final removedLabelRange = rangeSplicedLabels.splice(1, 2);
		var shrinkLength = 2;
		final dynamicallyResized = [7, 8, 9, 10];
		final dynamicallyResizedAlias = dynamicallyResized;
		dynamicallyResized.resize(shrinkLength);
		final dynamicallyResizedLabels = [labels[0], labels[1], labels[2]];
		dynamicallyResizedLabels.resize(shrinkLength);
		final insertedIntegers = [20, 30];
		final insertedIntegersAlias = insertedIntegers;
		insertedIntegers.insert(0, 10);
		insertedIntegers.insert(-1, 25);
		insertedIntegers.insert(-99, 5);
		insertedIntegers.insert(99, 40);
		final insertedLabels:Array<String> = ["middle"];
		final insertedLabelsAlias = insertedLabels;
		insertedLabels.insert(0, fromCode(65));
		insertedLabels.insert(99, labels[1]);

		final row:Array<Int> = [1];
		final rows:Array<Array<Int>> = [row];
		final rowsCopy = rows.copy();
		rowsCopy[0].push(2);
		rowsCopy.push([3]);
		final nestedArrayLength = nestedCopy(rows, true);
		final arguments:Array<ManagedCommand> = [Number(7)];
		final scheduled = makeSchedule(arguments);
		final copied = scheduled;
		discardManagedEnvelope(copied);
		final returnedRecord = returnedManagedRecord();
		final envelopes:Array<ManagedEnvelope> = [];
		envelopes.push(Idle);
		envelopes.push(copied);
		replaceManagedEnvelope(envelopes, 0, copied);
		switch envelopes[1] {
			case Schedule(projected):
				projected.push(Number(9));
			case Idle:
		}
		var replacedPayloadLength = -1;
		switch envelopes[0] {
			case Schedule(projected):
				replacedPayloadLength = projected.length;
			case Idle:
		}
		var managedPayloadLength = 0;
		final records:Array<ManagedRecord> = [];
		records.push({commands: arguments});
		final recordCopy = records[0];
		recordCopy.commands.push(Number(11));
		final shiftedRecords:Array<ManagedRecord> = [{commands: [Number(29)]}, {commands: [Number(31), Number(37)]}];
		final shiftedRecordsAlias = shiftedRecords;
		final firstShiftedRecord = shiftedRecords.shift();
		final secondShiftedRecord = shiftedRecords.shift();
		final absentShiftedRecord = shiftedRecords.shift();
		final clearedRecords:Array<ManagedRecord> = [{commands: [Number(17)]}, {commands: [Number(19), Number(23)]}];
		final clearedRecordsAlias = clearedRecords;
		clearedRecords.resize(0);
		final nestedRecordCommandCount = countFirstEnabledRecord(records, true);
		final nestedEnvelopeCommandCount = countFirstScheduledCommands(envelopes, true);
		switch scheduled {
			case Schedule(projected):
				managedPayloadLength = projected.length;
			case Idle:
		}
		// Array insertion copies the record but preserves Bytes identity. A mutation
		// through the original alias must therefore be visible through history.
		after.set(0, 11);
		final absent = maybeValues(false);
		final present = maybeValues(true);
		final freshPresent = freshArrayIsPresent(true);
		final freshMissing = freshArrayIsPresent(false);
		final absentFreshPresent = freshArrayIsAbsent(true);
		final absentFreshMissing = freshArrayIsAbsent(false);
		final borrowedPlanValues = [17, 19];
		final conditionalFresh = chooseArray(true, borrowedPlanValues);
		final conditionalBorrowed = chooseArray(false, borrowedPlanValues);
		final conditionalArgumentFresh = selectedPairSum(true, borrowedPlanValues);
		final conditionalArgumentBorrowed = selectedPairSum(false, borrowedPlanValues);
		final delayedPlanSuccess = delayedPlanLength(true, borrowedPlanValues);
		final delayedPlanFailure = delayedPlanLength(false, borrowedPlanValues);
		while (values.length != 3
			|| constructedIntegerSum != 128
			|| updateIndexEvaluations != 4
			|| constructedStringLength != 1
			|| sparseIntegerTrace != 559
			|| sparseStringTrace != 34
			|| freshStaticLength != 3
			|| freshInstanceLength != 2
			|| originalFieldValues.length != 1
			|| originalFieldValues[0] != 1
			|| originalFieldLabels.length != 1
			|| originalFieldLabels[0] != "old"
			|| returnedFieldValues != borrowedFieldValues
			|| borrowedFieldValues.length != 2
			|| borrowedFieldValues[1] != 1
			|| borrowedFieldLabels.length != 2
			|| borrowedFieldLabels[0] != "A"
			|| borrowedFieldLabels[1] != "B"
			|| borrowedConditionalFieldValues != conditionalFieldValues
			|| borrowedConditionalFieldValues.length != 2
			|| borrowedConditionalFieldValues[0] != 30
			|| borrowedConditionalFieldValues[1] != 12
			|| fieldOwner.values.length != 1
			|| fieldOwner.values[0] != 77
			|| conditionalFieldElement != 77
			|| fieldOwner.labels.length != 0
			|| localFresh != 14
			|| localBorrowed != localBorrowedSource
			|| localBorrowedSource.length != 2
			|| localBorrowedSource[1] != 9
			|| localAlias != 24
			|| localLoop.length != 4
			|| localLoop[3] != 9
			|| localBranchReplaced != 7
			|| localBranchKept != 6
			|| localEarly.length != 2
			|| localEarly[1] != "third"
			|| localLate.length != 0
			|| localConditionalFresh.length != 1
			|| localConditionalFresh[0] != 73
			|| localConditionalBorrowed != localConditionalSource
			|| localIterating != 1100
			|| localLoopJump != "c3"
			|| localNested != "2:2:2:225:1:ac:2"
			|| clearedIntegersAlias.length != 0
			|| clearedRecordsAlias.length != 0
			|| firstConditionalValue != 10
			|| secondConditionalValue != 20
			|| emptyCopy.length != 0
			|| valuesCopy.length != 3
			|| valuesCopy[0] != 99
			|| valuesCopy[1] != 77
			|| values[0] != 10
			|| returnedCopy.length != 3
			|| returnedCopy[2] != 77
			|| labels.length != 3
			|| conditionalLabels.length != 2
			|| conditionalLabels[0] != "narrator"
			|| conditionalLabels[1] != "speaker"
			|| labelsCopy.length != 4
			|| labelsCopy[0] != "🚀"
			|| labelsCopy[1] != "a\u0000b"
			|| labelsCopy[2] != "café"
			|| labelsCopy[3] != "ready"
			|| labels[0] != "ready"
			|| catalogCopies.length != 1
			|| catalogCopies[0].id != "en"
			|| catalogCopies[0].commands.length != 1
			|| emptySorted.length != 0
			|| singletonSorted[0] != 7
			|| alreadySorted[0] != 1
			|| alreadySorted[3] != 4
			|| reverseAlias[0] != 1
			|| reverseAlias[3] != 4
			|| sortComparatorCalls <= 0
			|| duplicateSorted[0] != 1
			|| duplicateSorted[1] != 1
			|| duplicateSorted[2] != 2
			|| duplicateSorted[3] != 3
			|| duplicateSorted[4] != 3
			|| customSorted[0] != 4
			|| customSorted[1] != 3
			|| customSorted[2] != 2
			|| customSorted[3] != 1
			|| values[2] != 12
			|| joined != "ready|café|a\u0000b"
			|| emptyJoined != ""
			|| singletonJoined != "solo"
			|| stringified != "[ready,café,a\u0000b]"
			|| emptyStringified != "[]"
			|| singletonStringified != "[🙂]"
			|| mixedLiteral.length != 4
			|| mixedLiteral[0] != "literal"
			|| mixedLiteral[1] != "ready"
			|| mixedLiteral[2] != "😀"
			|| mixedLiteral[3] != "afé"
			|| freshComprehension.length != 2
			|| freshComprehension[0] != "A"
			|| freshComprehension[1] != "😀"
			|| borrowedComprehension.length != 3
			|| borrowedComprehension[0] != "ready"
			|| borrowedComprehension[1] != "café"
			|| borrowedComprehension[2] != "a\u0000b"
			|| concatenatedValues.length != 6
			|| concatenatedValues[0] != 1
			|| concatenatedValues[5] != 5
			|| middleValues.length != 2
			|| middleValues[0] != 2
			|| middleValues[1] != 3
			|| negativeSlice.length != 2
			|| negativeSlice[0] != 2
			|| negativeSlice[1] != 3
			|| clampedSlice.length != 4
			|| emptySlice.length != 0
			|| reversedAlias.length != 4
			|| reversedAlias[0] != 9
			|| reversedAlias[3] != 1
			|| reversedValues.length != 4
			|| reversedValues[0] != 9
			|| reversedValues[1] != 2
			|| reversedValues[2] != 2
			|| reversedValues[3] != 1
			|| !containsThree
			|| missingValue
			|| firstTwo != 1
			|| secondTwo != 3
			|| negativeTwo != 3
			|| lastTwo != 3
			|| earlierTwo != 1
			|| !removedThree
			|| removedMissing
			|| managedConcatenated.length != 4
			|| managedConcatenated[3] != "a\u0000b"
			|| managedSlice.length != 2
			|| managedSlice[0] != "café"
			|| managedSlice[1] != "ready"
			|| !managedRemoved
			|| managedMethodValues.length != 2
			|| managedMethodValues[0] != "ready"
			|| managedMethodValues[1] != "ready"
			|| joinSeparatorEvaluations != 1
			|| sum != 42
			|| explicitIteratorSum != 42
			|| pairIteratorTrace != 342
			|| mappedValues.length != 3
			|| mappedValues[0] != 11
			|| mappedValues[1] != 21
			|| mappedValues[2] != 13
			|| filteredValues.length != 2
			|| filteredValues[0] != 20
			|| filteredValues[1] != 12
			|| liveIteratorFirst != 2
			|| liveIteratorRest != 8
			|| history.depth() != 1
			|| history.lastRevision() != 42
			|| history.lastAfterByte() != 11
			|| history.lastMinimum() != 5
			|| poppedHistory == null
			|| poppedHistory.revision != 42
			|| poppedHistory.after.get(0) != 11
			|| absentHistory != null
			|| poppedFive != 5
			|| poppedFour != 4
			|| poppedEmpty != null
			|| poppedIntegersAlias.length != 0
			|| shiftedSix != 6
			|| shiftedSeven != 7
			|| shiftedEight != 8
			|| shiftedEmpty != null
			|| shiftedIntegersAlias.length != 0
			|| removedInteger.length != 1
			|| removedInteger[0] != 20
			|| splicedIntegersAlias.length != 1
			|| splicedIntegersAlias[0] != 30
			|| emptySplice.length != 0
			|| removedLabel.length != 1
			|| removedLabel[0] != "café"
			|| splicedLabelsAlias.length != 2
			|| splicedLabelsAlias[0] != "ready"
			|| splicedLabelsAlias[1] != "a\u0000b"
			|| removedIntegerRange.length != 3
			|| removedIntegerRange[0] != 2
			|| removedIntegerRange[1] != 3
			|| removedIntegerRange[2] != 4
			|| rangeSplicedIntegersAlias.length != 2
			|| rangeSplicedIntegersAlias[0] != 1
			|| rangeSplicedIntegersAlias[1] != 5
			|| negativeLengthSplice.length != 0
			|| discardedIntegerRange.length != 2
			|| discardedIntegerRange[0] != 6
			|| discardedIntegerRange[1] != 9
			|| removedLabelRange.length != 2
			|| removedLabelRange[0] != "café"
			|| removedLabelRange[1] != "a\u0000b"
			|| rangeSplicedLabels.length != 2
			|| rangeSplicedLabels[0] != "ready"
			|| rangeSplicedLabels[1] != "ready"
			|| dynamicallyResizedAlias.length != 2
			|| dynamicallyResizedAlias[0] != 7
			|| dynamicallyResizedAlias[1] != 8
			|| dynamicallyResizedLabels.length != 2
			|| dynamicallyResizedLabels[0] != "ready"
			|| dynamicallyResizedLabels[1] != "café"
			|| insertedIntegersAlias.length != 6
			|| insertedIntegersAlias[0] != 5
			|| insertedIntegersAlias[1] != 10
			|| insertedIntegersAlias[2] != 20
			|| insertedIntegersAlias[3] != 25
			|| insertedIntegersAlias[4] != 30
			|| insertedIntegersAlias[5] != 40
			|| insertedLabelsAlias.length != 3
			|| insertedLabelsAlias[0] != "A"
			|| insertedLabelsAlias[1] != "middle"
			|| insertedLabelsAlias[2] != "café"
			|| managedPayloadLength != 3
			|| replacedPayloadLength != 2
			|| recordCopy.commands.length != 3
			|| firstShiftedRecord == null
			|| firstShiftedRecord.commands.length != 1
			|| secondShiftedRecord == null
			|| secondShiftedRecord.commands.length != 2
			|| absentShiftedRecord != null
			|| shiftedRecordsAlias.length != 0
			|| nestedRecordCommandCount != 3
			|| nestedEnvelopeCommandCount != 3
			|| returnedRecord.commands.length != 1
			|| absent != null
			|| present == null
			|| !freshPresent
			|| freshMissing
			|| absentFreshPresent
			|| !absentFreshMissing
			|| nullableLength(absent) != -1
			|| nullableLength(present) != 2
			|| conditionalFresh.length != 2
			|| conditionalFresh[0] != 23
			|| conditionalBorrowed != borrowedPlanValues
			|| conditionalArgumentFresh != 33
			|| conditionalArgumentBorrowed != 19
			|| delayedPlanSuccess != 72
			|| delayedPlanFailure != -2
			|| rows.length != 1
			|| rowsCopy.length != 2
			|| row.length != 2
			|| nestedArrayLength != 2) {}
	}

	/** Return the standard live Array iterator across an ordinary call boundary. */
	static function makeIntegerIterator(values:Array<Int>):haxe.iterators.ArrayIterator<Int>
		return values.iterator();

	/**
		Read an Array element after a conditional chooses its index.

		Haxe evaluates `values` before it evaluates the conditional index. The
		conditional creates separate compiler control-flow blocks, so haxe.c must
		save the already evaluated Array reference and reload it where those
		branches meet. The saved reference is only a short-lived borrow: this
		operation does not retain or allocate another Array.
	**/
	static function conditionalIndex(values:Array<Int>, first:Bool):Int
		return values[first ? 0 : 1];

	/**
		Push a managed String chosen by a conditional into an existing Array.

		Haxe evaluates `target` before choosing the argument. Because that choice
		creates separate HxcIR blocks, the compiler saves the borrowed Array
		reference and reloads it at the join before calling `push`. The Array slot
		then receives its own retained String owner in the ordinary way.
	**/
	static function pushConditional(target:Array<String>, narrator:Bool):Void
		target.push(narrator ? "narrator" : "speaker");

	/**
		Return a fresh shallow copy after changing only its outer Array.

		This proves `Array.copy()` can cross a normal return boundary as one owned
		Array. Appending to the result must not change the borrowed source.
	**/
	static function copyAndAppend(values:Array<Int>):Array<Int> {
		final copied = values.copy();
		copied.push(77);
		return copied;
	}

	/**
		Copy catalog values through ordinary Haxe record construction.

		The `id` field read both obtains a managed String value and initializes an
		owned record field. HxcIR keeps both retain operations even though Haxe maps
		them to the same characters; the runtime planner must preserve both
		descriptions instead of treating a source position as a unique operation.
	**/
	static function copyCatalogs(values:Array<CatalogRecord>):Array<CatalogRecord>
		return [
			for (value in values)
				{id: value.id, commands: [for (command in value.commands) command]}
		];

	/**
		Keep a copied inner Array alive while a nested branch borrows it.

		This used to fail closed because the compiler had no path-scoped owner for
		the copied element. It is positive evidence now: entering the branch owns
		`selected` until either the early return or the normal branch exit.
	**/
	static function nestedCopy(rows:Array<Array<Int>>, enabled:Bool):Int {
		if (enabled && rows.length > 0) {
			final selected = rows[0];
			return selected.length;
		}
		return 0;
	}

	/**
		Read an owned managed-record copy for one generated `for`-loop iteration.

		The outer Array read copies and owns the record until that iteration exits.
		A nested loop may borrow its `commands` field, while `continue`, normal
		iteration, and the early return must all release the record copy exactly
		once. Passing the field to `commandCount` proves the owned local—not the
		Array slot—keeps the nested Array alive across the call.
	**/
	static function countFirstEnabledRecord(records:Array<ManagedRecord>, enabled:Bool):Int {
		for (record in records) {
			if (!enabled)
				continue;
			var visited = 0;
			for (_ in record.commands)
				visited++;
			if (visited > 0)
				return commandCount(record.commands);
		}
		return 0;
	}

	/**
		Read an owned managed-enum copy through nested loop and switch control flow.

		Only `Schedule` owns an Array payload. The element destructor must inspect
		the active tag, preserve the projected Array while the nested loop and call
		borrow it, and release that payload on `continue`, early return, and normal
		iteration. `Idle` proves the inactive union arm is never released.
	**/
	static function countFirstScheduledCommands(envelopes:Array<ManagedEnvelope>, enabled:Bool):Int {
		for (envelope in envelopes) {
			if (!enabled)
				continue;
			var result = 0;
			switch envelope {
				case Schedule(commands):
					var visited = 0;
					for (_ in commands)
						visited++;
					if (visited > 0)
						result = commandCount(commands);
				case Idle:
			}
			if (result > 0)
				return result;
		}
		return 0;
	}

	/** Read one borrowed Array during a direct call without retaining a new alias. */
	static function commandCount(commands:Array<ManagedCommand>):Int
		return commands.length;

	/**
		Read a fresh Array literal through a direct static call.

		The callee borrows `values` only for this call. Because the literal has no
		Haxe local to own it, haxe.c must create one hidden caller-owned temporary,
		pass a borrow here, and release that owner exactly once after use.
	**/
	static function borrowedLength(values:Array<Int>):Int
		return values.length;

	/**
	 * Return a managed record copied from an Array whose local owners then end.
	 *
	 * Checked indexing already creates one independent record owner. The return
	 * moves that owner to the caller; it must not destroy the nested `commands`
	 * Array during this function's cleanup or retain a redundant second copy.
	 */
	static function returnedManagedRecord():ManagedRecord {
		final commands:Array<ManagedCommand> = [Number(13)];
		final records:Array<ManagedRecord> = [{commands: commands}];
		return records[0];
	}

	/** Return transfers the newly constructed enum owner to the caller. */
	static function makeSchedule(arguments:Array<ManagedCommand>):ManagedEnvelope
		return Schedule(arguments);

	/** Return a separate enum owner while preserving the payload Array identity. */
	static function copyManagedEnvelope(value:ManagedEnvelope):ManagedEnvelope
		return value;

	/** Discard one fresh enum copy without releasing the caller's borrowed owner. */
	static function discardManagedEnvelope(value:ManagedEnvelope):Void
		copyManagedEnvelope(value);

	/**
	 * Replace one existing Array slot with a fresh managed enum result.
	 *
	 * `copyManagedEnvelope` returns one new temporary owner. Indexed assignment
	 * copies that value into the destination slot, so the temporary must remain
	 * cleanup-owned until Array set succeeds and must then be released once.
	 */
	static function replaceManagedEnvelope(values:Array<ManagedEnvelope>, index:Int, value:ManagedEnvelope):Void
		values[index] = copyManagedEnvelope(value);

	/**
		Return either an absent Array or one newly owned Array through the same pointer.

		The explicit `Null<Array<Int>>` source type must not add a tagged record
		around the managed Array reference. Returning the local also proves that its
		one reference-counted owner moves to the caller instead of being released at
		this function's cleanup edge.
	**/
	static function maybeValues(present:Bool):Null<Array<Int>> {
		if (!present)
			return null;
		final values:Array<Int> = [3, 4];
		return values;
	}

	/** Compare a freshly returned nullable Array directly with `null`. */
	static function freshArrayIsPresent(present:Bool):Bool
		return maybeValues(present) != null;

	/** Compare a freshly returned nullable Array directly with `null`. */
	static function freshArrayIsAbsent(present:Bool):Bool
		return maybeValues(present) == null;

	/** Read a nullable Array parameter only after an ordinary Haxe null check. */
	static function nullableLength(values:Null<Array<Int>>):Int {
		if (values == null)
			return -1;
		return values.length;
	}

	/**
		Select either a newly allocated Array or a caller-owned Array.

		The fresh arm transfers its one owner into the join. The borrowed arm
		retains the shared Array identity so both the caller and result remain
		valid after the branch ends.
	**/
	static function chooseArray(useFresh:Bool, borrowed:Array<Int>):Array<Int> {
		final selected = useFresh ? [23, 29] : borrowed;
		return selected;
	}

	/**
	 * Consume one joined Array through both a call argument and an indexed read.
	 *
	 * The selected local owns exactly one Array reference while the direct call
	 * and index operation borrow it. Cleanup releases that owner after both uses.
	 */
	static function selectedPairSum(useFresh:Bool, borrowed:Array<Int>):Int {
		final selected = useFresh ? [31, 37] : borrowed;
		return borrowedLength(selected) + selected[0];
	}

	/** Produce one managed result whose successful payload remains enum-owned. */
	static function planArray(accepted:Bool, borrowed:Array<Int>):ArrayPlan
		return accepted ? Planned(borrowed) : PlanRejected;

	/**
		Keep one joined Array alive across a second switch that may return early.

		Haxe declares each switch result as an empty compiler temporary. After the
		first switch succeeds, haxe.c must transfer that carrier into a normal
		cleanup-owned local before evaluating the second switch. Otherwise the
		`return -2` path would leak the first retained Array owner.
	**/
	static function delayedPlanLength(secondAccepted:Bool, borrowed:Array<Int>):Int {
		final first = switch planArray(true, borrowed) {
			case Planned(values): values;
			case PlanRejected: return -1;
		};
		final second = switch planArray(secondAccepted, borrowed) {
			case Planned(values): values;
			case PlanRejected: return -2;
		};
		return first[0] + first[1] + second[0] + second[1];
	}
}
