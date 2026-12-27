package reflaxe.c.runtime;

#if (macro || reflaxe_runtime)
import reflaxe.c.CPhaseTiming;
#end
import reflaxe.c.CDiagnostic.CDiagnosticId;
import reflaxe.c.CEnvironment;
import reflaxe.c.CProfile;
import reflaxe.c.CRuntimeDiagnostics;
import reflaxe.c.CRuntimePolicy;
import reflaxe.c.ir.HxcSourceSpan;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimeArtifactRecord;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimeDependencyEdgeRecord;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimeFeatureAvailability;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimeFeatureDefinition;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimeFeatureId;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimeFeatureOverride;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimeFeatureOverrideAction;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimeFeaturePlanSnapshot;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimeFeaturePlanStatus;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimeNoRuntimeEvidence;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimeOverrideRecord;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimePlanningPurpose;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimePlanningRequest;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimeReasonOwnerRecord;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimeReasonRecord;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimeRequirementReason;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimeSelectedFeatureRecord;
import reflaxe.c.runtime.RuntimeReasonIdentity.ownerRecords;
import reflaxe.c.runtime.RuntimeReasonIdentity.placeText;

private typedef MutableDependencyEdge = {
	final featureId:String;
	final dependencyId:String;
	final reasonIds:Array<String>;
}

/**
	One validated runtime feature and its canonical direct dependencies.

	The planning request has one policy and environment, so a feature needs the
	same validation and dependency sorting for every reason that selects it.
	Keeping that settled work here avoids rediscovering it thousands of times.
**/
private typedef RuntimePlanningNode = {
	final definition:RuntimeFeatureDefinition;
	final dependencies:Array<String>;
}

/**
	The de-duplicated feature and edge closure reached from one root feature.

	A *closure* is the root plus every transitive dependency it needs. Runtime
	reasons have globally unique IDs and are processed in canonical order, so a
	reason can append its ID once to every entry in this reusable closure without
	per-feature membership maps or a later sort.
**/
private typedef RuntimeRootClosure = {
	final featureIds:Array<String>;
	final edgeKeys:Array<String>;
}

/** Resolves source-rooted requests into one policy-checked exact feature closure. */
class RuntimeFeaturePlanner {
	public static inline final PLAN_ALGORITHM = "hxc-runtime-plan-v3";
	public static inline final PLAN_SCHEMA_VERSION = 3;

	final registry:RuntimeFeatureRegistry;

	public function new(registry:RuntimeFeatureRegistry) {
		this.registry = registry;
	}

	public function plan(request:RuntimePlanningRequest):RuntimeFeaturePlanSnapshot {
		#if (macro || reflaxe_runtime)
		final reasonTimer = CPhaseTiming.startDetail(CDTRuntimeReasonCanonicalization);
		#end
		validateRequest(request);
		final reasons = canonicalReasons(request.rootReasons);
		if (reasons.length == 0) {
			if (request.noRuntimeEvidence == null) {
				internal("an empty runtime request requires a positive compiler-owned no-runtime proof");
			}
		} else {
			if (request.noRuntimeEvidence != null) {
				internal("a runtime-using request cannot also carry a no-runtime proof");
			}
			if (request.runtimePolicy == CRuntimePolicy.None) {
				throw new RuntimeNoRuntimeEligibilityAnalyzer(registry).policyFailure(reasons);
			}
		}
		#if (macro || reflaxe_runtime)
		CPhaseTiming.stopDetail(reasonTimer);

		final dependencyTimer = CPhaseTiming.startDetail(CDTRuntimeDependencyPropagation);
		#end
		final selected:Map<String, Bool> = [];
		final rootFeatures:Map<String, Bool> = [];
		final reasonIdsByFeature:Map<String, Array<String>> = [];
		final edgesByKey:Map<String, MutableDependencyEdge> = [];
		final nodesByFeature:Map<String, RuntimePlanningNode> = [];
		final closuresByRoot:Map<String, RuntimeRootClosure> = [];
		for (reason in reasons) {
			final featureId = reason.featureId.text();
			rootFeatures.set(featureId, true);
			final closure = requiredRootClosure(featureId, request, selected, edgesByKey, nodesByFeature, closuresByRoot);
			for (selectedFeatureId in closure.featureIds) {
				appendReasonId(reasonIdsByFeature, selectedFeatureId, reason.id);
			}
			for (edgeKey in closure.edgeKeys) {
				requiredEdge(edgesByKey, edgeKey).reasonIds.push(reason.id);
			}
		}

		final overrides = canonicalOverrides(request.manualOverrides);
		validateOverrides(overrides, selected, request);
		final orderedFeatures = dependencyOrder(selected, nodesByFeature);
		final dependencyEdges = dependencyRecords(edgesByKey);
		#if (macro || reflaxe_runtime)
		CPhaseTiming.stopDetail(dependencyTimer);
		final projectionTimer = CPhaseTiming.startDetail(CDTRuntimePlanProjection);
		#end
		final featureRecords:Array<RuntimeSelectedFeatureRecord> = [];
		final artifactDetails:Array<RuntimeArtifactRecord> = [];
		final symbols:Array<String> = [];
		final libraries:Array<String> = [];
		final defines:Array<String> = [];
		for (featureId in orderedFeatures) {
			final node = requiredPlanningNode(nodesByFeature, featureId);
			final definition = node.definition;
			final reasonIds = requiredReasonIds(reasonIdsByFeature, featureId);
			if (reasonIds.length == 0) {
				internal('selected runtime feature `$featureId` has an empty source-reason set', [featureId]);
			}
			final featureArtifacts = definition.artifacts.map(artifact -> artifact.outputPath);
			featureArtifacts.sort(RuntimeFeatureRegistry.compareUtf8);
			final featureSymbols = sortedUnique(definition.symbols);
			final featureLibraries = sortedUnique(definition.libraries);
			final featureDefines = definition.defines.map(define -> define.display());
			featureDefines.sort(RuntimeFeatureRegistry.compareUtf8);
			featureRecords.push({
				id: featureId,
				availability: definition.availability,
				root: rootFeatures.exists(featureId),
				reasonIds: reasonIds.copy(),
				dependencies: node.dependencies.copy(),
				artifacts: featureArtifacts,
				symbols: featureSymbols,
				libraries: featureLibraries,
				defines: featureDefines
			});
			for (artifact in definition.artifacts) {
				artifactDetails.push({
					featureId: featureId,
					sourcePath: artifact.sourcePath,
					outputPath: artifact.outputPath,
					kind: artifact.kind
				});
			}
			appendUnique(symbols, definition.symbols);
			appendUnique(libraries, definition.libraries);
			appendUnique(defines, featureDefines);
		}
		artifactDetails.sort((left, right) -> RuntimeFeatureRegistry.compareUtf8(left.outputPath, right.outputPath));
		symbols.sort(RuntimeFeatureRegistry.compareUtf8);
		libraries.sort(RuntimeFeatureRegistry.compareUtf8);
		defines.sort(RuntimeFeatureRegistry.compareUtf8);
		final artifacts = artifactDetails.map(artifact -> artifact.outputPath);
		final directDecisions = sortedUnique(request.directDecisions);
		final noRuntimeProof = switch request.noRuntimeEvidence {
			case null: null;
			case evidence: new RuntimeNoRuntimeEligibilityAnalyzer(registry).prove(request.purpose, evidence, directDecisions);
		};
		final reasonOwners = ownerRecords(reasons);
		final ownersById = [for (owner in reasonOwners) owner.id => owner];
		final result:RuntimeFeaturePlanSnapshot = {
			schemaVersion: PLAN_SCHEMA_VERSION,
			algorithm: PLAN_ALGORITHM,
			status: orderedFeatures.length == 0 ? RuntimeFeaturePlanStatus.RuntimeFree : request.purpose == RuntimePlanningPurpose.CompilerProgram ? RuntimeFeaturePlanStatus.RuntimeFeatures : RuntimeFeaturePlanStatus.NativeSeedFeatures,
			planPurpose: request.purpose,
			profile: request.profile,
			requestedPolicy: request.runtimePolicy,
			resolvedPolicy: request.runtimePolicy,
			policyProvenance: request.runtimePolicyProvenance,
			diagnosticMode: request.runtimeDiagnostics,
			diagnosticProvenance: request.runtimeDiagnosticsProvenance,
			environment: request.environment,
			reasonOwners: reasonOwners,
			rootReasons: reasons.map(reason -> reasonRecord(reason, ownersById)),
			manualOverrides: overrides.map(overrideRecord),
			directDecisions: directDecisions,
			dependencyEdges: dependencyEdges,
			selectedFeatures: featureRecords,
			features: orderedFeatures,
			artifactDetails: artifactDetails,
			artifacts: artifacts,
			symbols: symbols,
			libraries: libraries,
			defines: defines,
			noRuntimeProof: orderedFeatures.length == 0 ? noRuntimeProof : null
		};
		#if (macro || reflaxe_runtime)
		CPhaseTiming.stopDetail(projectionTimer);
		#end
		return result;
	}

	function requiredRootClosure(featureId:String, request:RuntimePlanningRequest, selected:Map<String, Bool>, edgesByKey:Map<String, MutableDependencyEdge>,
			nodesByFeature:Map<String, RuntimePlanningNode>, closuresByRoot:Map<String, RuntimeRootClosure>):RuntimeRootClosure {
		final existing = closuresByRoot.get(featureId);
		if (existing != null) {
			return existing;
		}
		final closure:RuntimeRootClosure = {featureIds: [], edgeKeys: []};
		appendRootClosure(featureId, request, selected, edgesByKey, nodesByFeature, [], [], closure);
		closuresByRoot.set(featureId, closure);
		return closure;
	}

	function appendRootClosure(featureId:String, request:RuntimePlanningRequest, selected:Map<String, Bool>, edgesByKey:Map<String, MutableDependencyEdge>,
			nodesByFeature:Map<String, RuntimePlanningNode>, visitedFeatures:Map<String, Bool>, visitedEdges:Map<String, Bool>,
			closure:RuntimeRootClosure):Void {
		if (visitedFeatures.exists(featureId)) {
			return;
		}
		visitedFeatures.set(featureId, true);
		selected.set(featureId, true);
		closure.featureIds.push(featureId);
		final node = planningNode(featureId, request, nodesByFeature);
		for (dependencyId in node.dependencies) {
			final key = edgeKey(featureId, dependencyId);
			if (!visitedEdges.exists(key)) {
				visitedEdges.set(key, true);
				closure.edgeKeys.push(key);
				if (!edgesByKey.exists(key)) {
					edgesByKey.set(key, {featureId: featureId, dependencyId: dependencyId, reasonIds: []});
				}
			}
			appendRootClosure(dependencyId, request, selected, edgesByKey, nodesByFeature, visitedFeatures, visitedEdges, closure);
		}
	}

	function planningNode(featureId:String, request:RuntimePlanningRequest, nodesByFeature:Map<String, RuntimePlanningNode>):RuntimePlanningNode {
		final existing = nodesByFeature.get(featureId);
		if (existing != null) {
			return existing;
		}
		final definition = selectableDefinition(featureId, request);
		final dependencies = definition.dependencies.map(dependency -> dependency.text());
		dependencies.sort(RuntimeFeatureRegistry.compareUtf8);
		final node:RuntimePlanningNode = {definition: definition, dependencies: dependencies};
		nodesByFeature.set(featureId, node);
		return node;
	}

	function selectableDefinition(featureId:String, request:RuntimePlanningRequest):RuntimeFeatureDefinition {
		final definition = registry.definitionByText(featureId);
		if (definition != null) {
			if (request.purpose == RuntimePlanningPurpose.CompilerProgram
				&& definition.availability != RuntimeFeatureAvailability.CompilerSelectable) {
				policyViolation('runtime feature `$featureId` is native-seed evidence and cannot be selected by generated Haxe', [featureId]);
			}
			if (definition.environments.indexOf(request.environment) == -1) {
				policyViolation("runtime feature `" + featureId + "` is unavailable in environment `" + request.environment + "`", [featureId]);
			}
			if (request.runtimePolicy == CRuntimePolicy.Minimal && !definition.minimalAllowed) {
				policyViolation('runtime feature `$featureId` is outside the minimal allowlist', [featureId]);
			}
			return definition;
		}
		final reserved = registry.reservationByText(featureId);
		if (reserved != null) {
			policyViolation("runtime feature `" + featureId + "` is reserved for " + reserved.ownerTask + " and is not implemented", [featureId]);
		}
		return policyViolation('runtime feature `$featureId` is not registered', [featureId]);
	}

	function dependencyOrder(selected:Map<String, Bool>, nodesByFeature:Map<String, RuntimePlanningNode>):Array<String> {
		final result:Array<String> = [];
		final visited:Map<String, Bool> = [];
		final ids = [for (id in selected.keys()) id];
		ids.sort(RuntimeFeatureRegistry.compareUtf8);
		for (id in ids) {
			appendDependencyOrder(id, selected, nodesByFeature, visited, result);
		}
		return result;
	}

	function appendDependencyOrder(featureId:String, selected:Map<String, Bool>, nodesByFeature:Map<String, RuntimePlanningNode>, visited:Map<String, Bool>,
			result:Array<String>):Void {
		if (visited.exists(featureId)) {
			return;
		}
		visited.set(featureId, true);
		for (dependencyId in requiredPlanningNode(nodesByFeature, featureId).dependencies) {
			if (!selected.exists(dependencyId)) {
				internal('selected feature `$featureId` lost dependency `$dependencyId`', [featureId, dependencyId]);
			}
			appendDependencyOrder(dependencyId, selected, nodesByFeature, visited, result);
		}
		result.push(featureId);
	}

	function dependencyRecords(edgesByKey:Map<String, MutableDependencyEdge>):Array<RuntimeDependencyEdgeRecord> {
		final keys = [for (key in edgesByKey.keys()) key];
		keys.sort(RuntimeFeatureRegistry.compareUtf8);
		final result:Array<RuntimeDependencyEdgeRecord> = [];
		for (key in keys) {
			final edge = requiredEdge(edgesByKey, key);
			result.push({featureId: edge.featureId, dependencyId: edge.dependencyId, reasonIds: edge.reasonIds.copy()});
		}
		return result;
	}

	function canonicalReasons(input:Array<RuntimeRequirementReason>):Array<RuntimeRequirementReason> {
		final reasons = input.copy();
		reasons.sort((left, right) -> RuntimeFeatureRegistry.compareUtf8(left.id, right.id));
		var previous:Null<String> = null;
		for (reason in reasons) {
			if (!~/^[a-z][a-z0-9]*(?:[.-][a-z0-9]+)*$/.match(reason.id)) {
				internal("runtime reason ID must be stable lowercase dotted or kebab text: `" + reason.id + "`");
			}
			if (previous == reason.id) {
				internal("runtime reason ID `" + reason.id + "` is duplicated");
			}
			previous = reason.id;
			validateStableId(reason.operationId, "runtime reason `" + reason.id + "` operation");
			validateText(reason.kind, "runtime reason `" + reason.id + "` kind");
			validateText(reason.surface, "runtime reason `" + reason.id + "` typed surface");
			if (reason.alternative != null) {
				validateText(reason.alternative, "runtime reason `" + reason.id + "` alternative");
			}
			validateText(reason.owner.id, "runtime reason `" + reason.id + "` owner");
			if (reason.places.length == 0)
				internal("runtime reason `" + reason.id + "` has no source place");
			for (place in reason.places)
				validateSpan(place, reason.id);
			if (registry.definitionByText(reason.featureId.text()) == null
				&& registry.reservationByText(reason.featureId.text()) == null) {
				policyViolation("runtime reason `" + reason.id + "` requests unknown feature `" + reason.featureId + "`", [reason.featureId.text()]);
			}
		}
		return reasons;
	}

	function canonicalOverrides(input:Array<RuntimeFeatureOverride>):Array<RuntimeFeatureOverride> {
		final overrides = input.copy();
		overrides.sort((left, right) -> {
			final featureComparison = RuntimeFeatureRegistry.compareUtf8(left.featureId.text(), right.featureId.text());
			return featureComparison != 0 ? featureComparison : RuntimeFeatureRegistry.compareUtf8(Std.string(left.action), Std.string(right.action));
		});
		var previousFeature:Null<String> = null;
		for (manual in overrides) {
			final featureId = manual.featureId.text();
			if (previousFeature == featureId) {
				policyViolation('runtime feature `$featureId` has duplicate or conflicting manual overrides', [featureId]);
			}
			previousFeature = featureId;
			validateText(manual.provenance, 'runtime feature `$featureId` override provenance');
			switch manual.action {
				case RuntimeFeatureOverrideAction.Require | RuntimeFeatureOverrideAction.Forbid:
				case _:
					policyViolation("runtime feature `" + featureId + "` has unknown override action `" + Std.string(manual.action) + "`", [featureId]);
			}
			if (registry.definitionByText(featureId) == null) {
				policyViolation('manual override names unavailable runtime feature `$featureId`', [featureId]);
			}
		}
		return overrides;
	}

	function validateOverrides(overrides:Array<RuntimeFeatureOverride>, selected:Map<String, Bool>, request:RuntimePlanningRequest):Void {
		for (manual in overrides) {
			final featureId = manual.featureId.text();
			switch manual.action {
				case Require:
					if (!selected.exists(featureId)) {
						policyViolation('manual override cannot force unused runtime feature `$featureId`; no semantic root selected it', [featureId]);
					}
					if (request.runtimePolicy == CRuntimePolicy.None) {
						policyViolation('manual override cannot require `$featureId` under runtime policy `none`', [featureId]);
					}
				case Forbid:
					if (selected.exists(featureId)) {
						policyViolation('manual override forbids runtime feature `$featureId` required by reachable semantics', [featureId]);
					}
			}
		}
	}

	function validateRequest(request:RuntimePlanningRequest):Void {
		switch request.purpose {
			case RuntimePlanningPurpose.CompilerProgram | RuntimePlanningPurpose.NativeSeedFixture:
			case _:
				internal("unknown runtime planning purpose `" + Std.string(request.purpose) + "`");
		}
		switch request.profile {
			case CProfile.Portable | CProfile.Metal:
			case _:
				internal("unknown runtime planning profile `" + Std.string(request.profile) + "`");
		}
		switch request.environment {
			case CEnvironment.Hosted | CEnvironment.Freestanding | CEnvironment.Wasi | CEnvironment.Emscripten:
			case _:
				internal("unknown runtime planning environment `" + Std.string(request.environment) + "`");
		}
		switch request.runtimePolicy {
			case CRuntimePolicy.Auto | CRuntimePolicy.Minimal | CRuntimePolicy.None:
			case _:
				internal("unknown runtime policy `" + Std.string(request.runtimePolicy) + "`");
		}
		switch request.runtimeDiagnostics {
			case CRuntimeDiagnostics.Off | CRuntimeDiagnostics.Summary | CRuntimeDiagnostics.Warn:
			case _:
				internal("unknown runtime diagnostic mode `" + Std.string(request.runtimeDiagnostics) + "`");
		}
		validateText(request.runtimePolicyProvenance, "runtime policy provenance");
		validateText(request.runtimeDiagnosticsProvenance, "runtime diagnostic provenance");
		for (decision in request.directDecisions) {
			validateText(decision, "direct runtime-planning decision");
		}
		if (request.noRuntimeEvidence != null) {
			validateNoRuntimeEvidence(request.noRuntimeEvidence, request.purpose);
		}
	}

	function requireDefinition(featureId:String):RuntimeFeatureDefinition {
		final definition = registry.definitionByText(featureId);
		if (definition != null) {
			return definition;
		}
		return internal('runtime feature graph lost definition `$featureId`', [featureId]);
	}

	static function reasonRecord(reason:RuntimeRequirementReason, ownersById:Map<String, RuntimeReasonOwnerRecord>):RuntimeReasonRecord {
		final owner = ownersById.get(reason.owner.id);
		if (owner == null)
			return internal("runtime reason `" + reason.id + "` lost its owner `" + reason.owner.id + "`");
		return {
			id: reason.id,
			featureId: reason.featureId.text(),
			operationId: reason.operationId,
			kind: reason.kind,
			surface: reason.surface,
			owner: owner.id,
			places: reason.places.map(place -> placeText(place, owner)),
			alternative: reason.alternative
		};
	}

	static function overrideRecord(manual:RuntimeFeatureOverride):RuntimeOverrideRecord
		return {featureId: manual.featureId.text(), action: manual.action, provenance: manual.provenance};

	static function validateSpan(source:HxcSourceSpan, reasonId:String):Void {
		if (!HxcSourceSpan.isNormalizedFile(source.file)
			|| source.startLine < 1
			|| source.startColumn < 1
			|| source.endLine < source.startLine
			|| source.endColumn < 1
			|| source.endLine == source.startLine
			&& source.endColumn < source.startColumn) {
			internal("runtime reason `" + reasonId + "` has malformed source `" + source.file + "`");
		}
	}

	static function appendReasonId(valuesByKey:Map<String, Array<String>>, key:String, value:String):Void {
		var reasons = valuesByKey.get(key);
		if (reasons == null) {
			reasons = [];
			valuesByKey.set(key, reasons);
		}
		reasons.push(value);
	}

	static function requiredReasonIds(valuesByKey:Map<String, Array<String>>, featureId:String):Array<String> {
		final reasons = valuesByKey.get(featureId);
		if (reasons != null) {
			return reasons;
		}
		return internal('selected runtime feature `$featureId` has no propagated source reason', [featureId]);
	}

	static function requiredEdge(edgesByKey:Map<String, MutableDependencyEdge>, expectedKey:String):MutableDependencyEdge {
		final edge = edgesByKey.get(expectedKey);
		if (edge != null) {
			return edge;
		}
		return internal('runtime dependency edge `$expectedKey` disappeared during canonicalization');
	}

	static function requiredPlanningNode(nodesByFeature:Map<String, RuntimePlanningNode>, featureId:String):RuntimePlanningNode {
		final node = nodesByFeature.get(featureId);
		if (node != null) {
			return node;
		}
		return internal('selected runtime feature `$featureId` has no validated planning node', [featureId]);
	}

	static function appendUnique(target:Array<String>, values:Array<String>):Void {
		for (value in values) {
			if (target.indexOf(value) == -1) {
				target.push(value);
			}
		}
	}

	static function sortedUnique(values:Array<String>):Array<String> {
		final result:Array<String> = [];
		appendUnique(result, values);
		result.sort(RuntimeFeatureRegistry.compareUtf8);
		return result;
	}

	static function edgeKey(featureId:String, dependencyId:String):String
		return '$featureId\x1f$dependencyId';

	static function validateText(value:String, label:String):Void {
		if (StringTools.trim(value) == "" || value.indexOf("\x00") != -1 || value.indexOf("\r") != -1 || value.indexOf("\n") != -1) {
			internal('$label must be non-empty single-line text');
		}
	}

	static function validateStableId(value:String, label:String):Void {
		if (!~/^[a-z][a-z0-9]*(?:[.-][a-z0-9]+)*$/.match(value)) {
			internal('$label must be stable lowercase dotted or kebab text: `$value`');
		}
	}

	static function validateNoRuntimeEvidence(evidence:RuntimeNoRuntimeEvidence, purpose:RuntimePlanningPurpose):Void {
		validateText(evidence.semanticProof, "no-runtime semantic proof");
		switch [purpose, evidence.scope] {
			case [
				RuntimePlanningPurpose.CompilerProgram,
				reflaxe.c.runtime.RuntimeFeatureModel.RuntimeNoRuntimeScope.ReachableWholeProgram
			]:
			case [
				RuntimePlanningPurpose.NativeSeedFixture,
				reflaxe.c.runtime.RuntimeFeatureModel.RuntimeNoRuntimeScope.NativeSeedFixture
			]:
			case _:
				internal("no-runtime evidence scope `" + evidence.scope + "` does not match planning purpose `" + purpose + "`");
		}
		for (helperId in evidence.programLocalHelpers) {
			validateStableId(helperId, "program-local helper ID");
		}
	}

	static function policyViolation<T>(detail:String, ?featureIds:Array<String>):T
		throw new RuntimeFeatureError(CDiagnosticId.RuntimePolicyViolation, detail, sortedFeatureIds(featureIds));

	static function internal<T>(detail:String, ?featureIds:Array<String>):T
		throw new RuntimeFeatureError(CDiagnosticId.InternalCompilerError, detail, sortedFeatureIds(featureIds));

	static function sortedFeatureIds(values:Null<Array<String>>):Array<String> {
		final result = values == null ? [] : values.copy();
		result.sort(RuntimeFeatureRegistry.compareUtf8);
		return result;
	}
}
