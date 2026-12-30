package reflaxe.c.lowering;

#if (macro || reflaxe_runtime)
import haxe.io.Bytes;
import reflaxe.c.CPhaseTiming;
import reflaxe.c.CPhaseTiming.CDetailTimingId;
import reflaxe.c.ast.CAST;
import reflaxe.c.ast.CLocalScopeCheck;
import reflaxe.c.ir.HxcIR;
import reflaxe.c.ir.HxcIRUseDef;
import reflaxe.c.ir.HxcIRManagedRootFrame.publishedManagedRoots;
import reflaxe.c.ir.HxcIRManagedRootFrame.requiresManagedRootFrame;
import reflaxe.c.ir.HxcIRFixedArrayPolicy;
import reflaxe.c.ir.HxcIRFixedArrayPolicy.HxcIRFixedArrayStorageDecision;
import reflaxe.c.interop.CImportRegistry.CImportTypeKind;
import reflaxe.c.interop.CImportRegistry.CLoweredImports;
import reflaxe.c.ir.HxcSourceSpan;
import reflaxe.c.lowering.CBodyRuntimeNames.CBodyRuntimeName;
import reflaxe.c.lowering.CBodyAggregate.CLoweredBodyAggregate;
import reflaxe.c.lowering.CBodyArray.CLoweredBodyArray;
import reflaxe.c.emit.CObjectDescriptorEmitter;
import reflaxe.c.emit.CObjectDescriptorEmitter.CObjectDescriptorSpec;
import reflaxe.c.lowering.CBodyArray.CBodyArrayElementLifecycle;
import reflaxe.c.lowering.CBodyBytes.CPreparedBodyBytes;
import reflaxe.c.lowering.CBodyClass.CLoweredBodyClass;
import reflaxe.c.lowering.CBodyDispatch.CLoweredBodyDispatch;
import reflaxe.c.lowering.CBodyEnum.CBodyEnumRepresentation;
import reflaxe.c.lowering.CBodyEnum.CLoweredBodyEnum;
import reflaxe.c.lowering.CBodyDynamic.CLoweredBodyDynamicPlan;
import reflaxe.c.lowering.CBodyDynamic.CLoweredBodyDynamicType;
import reflaxe.c.lowering.CBodyDynamic.CPreparedBodyDynamicCallShape;
import reflaxe.c.lowering.CBodyDynamic.CPreparedBodyDynamicMember;
import reflaxe.c.lowering.CBodyDynamic.CPreparedBodyDynamicOperation;
import reflaxe.c.lowering.CBodyIntMap.CPreparedBodyIntMap;
import reflaxe.c.lowering.CBodyIterator.CPreparedBodyIterator;
import reflaxe.c.lowering.CBodyOptional.CLoweredBodyOptional;
import reflaxe.c.lowering.CBodyStringMap.CLoweredBodyStringMap;
import reflaxe.c.lowering.CBodyTypedMap.CBodyTypedMapFamily;
import reflaxe.c.lowering.CBodyTypedMap.CLoweredBodyTypedMap;
import reflaxe.c.lowering.CBodyTypedMap.CLoweredMapLifetime;
import reflaxe.c.lowering.CBodyControlFlow.CBodyControlFlowCompletion;
import reflaxe.c.lowering.CBodyControlFlow.CBodyControlFlowNode;
import reflaxe.c.lowering.CBodyControlFlow.CBodyControlFlowPlan;
import reflaxe.c.lowering.CBodyControlFlow.CBodyControlFlowPlanner;
import reflaxe.c.lowering.CBodyControlFlow.CBodyControlFlowRegion;
import reflaxe.c.lowering.CBodyControlFlow.CBodyControlFlowSwitchArm;
import reflaxe.c.lowering.CBodyControlFlow.CBodyControlFlowWorkReport;
import reflaxe.c.lowering.CBodyControlFlow.CBodySwitchLabel;
import reflaxe.c.lowering.CBodyControlFlowPlanCache;
import reflaxe.c.lowering.CBodyControlFlowPlanCache.CBodyControlFlowPlanResolution;
import reflaxe.c.lowering.CBodyValueCoalescing.CBodyValueCoalescingPlan;
import reflaxe.c.lowering.CBodyValueCoalescing.CBodyValueCoalescingPlanner;
import reflaxe.c.lowering.CBodyLowering.CManagedProgramNames;

private enum CBodyEnumCRepresentation {
	CBECNative;
	CBECTagged;
}

private typedef CBodyEmitterVirtualSlot = {
	final id:String;
	final ownerInstanceId:String;
	final parameterTypes:Array<HxcIRTypeRef>;
	final returnType:HxcIRTypeRef;
	final cMember:CIdentifier;
}

private typedef CBodyEmitterVirtualLayout = {
	final id:String;
	final rootInstanceId:String;
	final cTag:CIdentifier;
	final cValueTag:Null<CIdentifier>;
	final cObjectMember:Null<CIdentifier>;
	final cTableMember:Null<CIdentifier>;
	final slots:Array<CBodyEmitterVirtualSlot>;
}

private typedef CBodyEmitterVirtualThunk = {
	final id:String;
	final slot:CBodyEmitterVirtualSlot;
	final implementationFunctionId:Null<String>;
	final implementationOwnerInstanceId:String;
	final objectSlot:Null<CBodyEmitterVirtualSlot>;
	final returnsSubclass:Bool;
	final cName:CIdentifier;
	final receiverName:CIdentifier;
	final argumentNames:Array<CIdentifier>;
}

private typedef CBodyEmitterVirtualTableEntry = {
	final slot:CBodyEmitterVirtualSlot;
	final implementationFunctionId:Null<String>;
	final thunk:Null<CBodyEmitterVirtualThunk>;
}

private typedef CBodyEmitterVirtualTable = {
	final id:String;
	final classInstanceId:String;
	final layout:CBodyEmitterVirtualLayout;
	final cName:CIdentifier;
	final entries:Array<CBodyEmitterVirtualTableEntry>;
}

/** Final callback selected by one HxcIR managed-element cleanup action. */
private typedef CBodyEmitterArrayElementCleanup = {
	final elementType:HxcIRTypeRef;
	final destroyName:CIdentifier;
}

/** Final helpers selected by one tagged enum's managed-Array ownership plan. */
private typedef CBodyEmitterEnumArrayLifecycle = {
	final instanceId:String;
	final retainName:CIdentifier;
	final destroyName:CIdentifier;
}

/** Final helpers selected by one managed closed record's ownership plan. */
private typedef CBodyEmitterAggregateLifecycle = {
	final instanceId:String;
	final retainName:CIdentifier;
	final destroyName:CIdentifier;
}

/** Final helpers selected by one managed tagged optional's ownership plan. */
private typedef CBodyEmitterOptionalLifecycle = {
	final type:HxcIRTypeRef;
	final retainName:CIdentifier;
	final destroyName:CIdentifier;
}

/** One generated destroy function and the exception callback that calls it. */
private typedef CBodyEmitterExceptionRelease = {
	final implementationId:String;
	final name:CIdentifier;
	final destroyName:CIdentifier;
}

/** Shared callable shape for record and enum retain/destroy helpers. */
private typedef CBodyEmitterProgramLocalLifecycle = {
	final instanceId:String;
	final retainName:CIdentifier;
	final destroyName:CIdentifier;
}

private typedef CBodyEmitterManagedOperation = {
	final retain:CExpr;
	final release:CExpr;
}

/** One C root-array slot fed by one semantic value and projection path. */
private typedef CBodyEmitterManagedRootSlot = {
	final index:Int;
	final root:HxcIRManagedRoot;
}

/** One checked walk from an HxcIR value to its collector-visible payload. */
private typedef CBodyEmitterManagedRootProjection = {
	final value:CExpr;
	final type:HxcIRTypeRef;
	final guards:Array<CExpr>;
	final dynamicPayload:Bool;
}

/** Request-local mutable emission facts shared by structural region recursion. */
private typedef CBodyEmissionState = {
	final values:Map<String, CExpr>;
	final spanValueLengths:Map<String, CExpr>;
	final declared:Map<String, Bool>;
	final referencedValues:Map<String, Bool>;
	final referencedLocals:Map<String, Bool>;
	final referencedSpanLengths:Map<String, Bool>;
	final hoistedLocals:Map<String, Bool>;
	final throwState:CBodyThrowStatePlan;
	final parameterNames:Map<String, CIdentifier>;
	final localNames:Map<String, CIdentifier>;
	final temporaryNames:Map<String, CIdentifier>;
	final functionNames:Map<String, CIdentifier>;
	final globalNames:Map<String, CIdentifier>;
	final helperNames:Map<String, CIdentifier>;
	final tailArgumentNames:Map<String, Array<CIdentifier>>;
	final labelNames:Map<String, CIdentifier>;
	final spanLengthNames:Map<String, CIdentifier>;
	final nonReturningFunctionIds:Null<Map<String, Bool>>;
	final boundsAbortName:Null<CIdentifier>;
	final lineDirectives:Bool;
	final deferredBreakNames:Map<String, CIdentifier>;
	final activeDeferredBreaks:Map<String, Bool>;
	final coalescing:CBodyValueCoalescingPlan;
	final managedRootSlots:Map<String, Array<CBodyEmitterManagedRootSlot>>;

	/** Only fresh constructors can prove an enum case before a root is published. */
	final rootConstructors:Map<String, HxcIRInstructionKind>;

	var managedRootArray:Null<CIdentifier>;
	var managedRootFrame:Null<CIdentifier>;
	var terminatedByTailLoop:Bool;
}

/** Lowers the admitted direct-value HxcIR body subset into structural strict C11. */
class CBodyEmitter {
	var atomicTraceTemporaryCounter:Int = 0;
	var dynamicTraceTemporaryCounter:Int = 0;
	final aggregateTags:Map<String, CIdentifier> = [];
	final aggregateFieldNames:Map<String, CIdentifier> = [];
	final aggregateFieldTypes:Map<String, HxcIRTypeRef> = [];
	final aggregateFieldOrder:Map<String, Array<String>> = [];
	final aggregateInstanceOrder:Array<String> = [];
	final aggregatesByInstance:Map<String, CLoweredBodyAggregate> = [];
	final stackClosureSignatures:Map<String, {parameters:Array<HxcIRTypeRef>, result:HxcIRTypeRef}> = [];
	final aggregateLifecycles:Map<String, CBodyEmitterAggregateLifecycle> = [];
	final enumRepresentations:Map<String, CBodyEnumCRepresentation> = [];
	final enumValueTags:Map<String, CIdentifier> = [];
	final enumDiscriminantTags:Map<String, CIdentifier> = [];
	final enumPayloadUnionTags:Map<String, CIdentifier> = [];
	final enumTagMembers:Map<String, CIdentifier> = [];
	final enumPayloadMembers:Map<String, CIdentifier> = [];
	final enumCaseOrder:Map<String, Array<String>> = [];
	final enumCaseValues:Map<String, Int> = [];
	final enumCaseDiscriminants:Map<String, CIdentifier> = [];
	final enumCasePayloadStructTags:Map<String, CIdentifier> = [];
	final enumCaseUnionMembers:Map<String, CIdentifier> = [];
	final enumPayloadNames:Map<String, Array<String>> = [];
	final enumPayloadFieldNames:Map<String, CIdentifier> = [];
	final enumPayloadFieldTypes:Map<String, HxcIRTypeRef> = [];
	final enumInstanceOrder:Array<String> = [];
	final enumsByInstance:Map<String, CLoweredBodyEnum> = [];
	final enumArrayLifecycles:Map<String, CBodyEmitterEnumArrayLifecycle> = [];
	final classTags:Map<String, CIdentifier> = [];
	final classBaseInstances:Map<String, String> = [];
	final classBaseMembers:Map<String, CIdentifier> = [];
	final classEmptyAnchors:Map<String, CIdentifier> = [];
	final classFieldNames:Map<String, CIdentifier> = [];
	final classFieldTypes:Map<String, HxcIRTypeRef> = [];

	/** Exact by-value class child for fields whose lifetime is the parent's. */
	final classOwnedFieldInstances:Map<String, String> = [];

	final classFieldOrder:Map<String, Array<String>> = [];
	final classInstanceOrder:Array<String> = [];
	final classesByInstance:Map<String, CLoweredBodyClass> = [];
	final managedDescriptorNames:Map<String, CIdentifier> = [];
	final arrayElementTypes:Map<String, HxcIRTypeRef> = [];
	final arraysByInstance:Map<String, CLoweredBodyArray> = [];
	final iteratorElementTypes:Map<String, HxcIRTypeRef> = [];
	final intMapInstanceIds:Map<String, Bool> = [];
	final stringMapValueTypes:Map<String, HxcIRTypeRef> = [];
	final stringMapsByInstance:Map<String, CLoweredBodyStringMap> = [];
	final typedMapsByInstance:Map<String, CLoweredBodyTypedMap> = [];
	final collectorManagedInstanceIds:Map<String, Bool> = [];

	/** Node identities reuse their enum's C layout while retaining distinct GC ownership. */
	final collectorEnumNodes:Map<String, CLoweredBodyEnum> = [];

	final arrayElementCleanups:Map<String, CBodyEmitterArrayElementCleanup> = [];
	final bytesInstanceIds:Map<String, Bool> = [];
	final optionalsByType:Map<String, CLoweredBodyOptional> = [];
	final optionalsByPlan:Map<String, CLoweredBodyOptional> = [];
	final optionalPlanOrder:Array<String> = [];
	final optionalLifecycles:Map<String, CBodyEmitterOptionalLifecycle> = [];
	final classDispatchLayoutIds:Map<String, String> = [];
	final classDispatchHeaders:Map<String, CIdentifier> = [];
	final virtualLayouts:Map<String, CBodyEmitterVirtualLayout> = [];
	final interfaceLayoutsByInstance:Map<String, CBodyEmitterVirtualLayout> = [];
	final virtualSlots:Map<String, CBodyEmitterVirtualSlot> = [];
	final virtualTables:Map<String, CBodyEmitterVirtualTable> = [];
	final virtualThunks:Array<CBodyEmitterVirtualThunk> = [];
	final imports:CLoweredImports;
	final managedProgram:Null<CManagedProgramNames>;
	final dynamicPlan:Null<CLoweredBodyDynamicPlan>;

	/**
		Types for the current body, built only when emission first needs a value type.

		The validated function is read-only during emission. Reset this map at every
		`emitBody` entry, including after failed or zero-query emissions; an emitter
		serves several functions and focused fixtures can reuse a mutable raw graph.
	**/
	var emissionValueTypes:Null<Map<String, HxcIRTypeRef>> = null;

	#if (macro || reflaxe_runtime)
	public function new(?aggregates:Array<CLoweredBodyAggregate>, ?enums:Array<CLoweredBodyEnum>, ?classes:Array<CLoweredBodyClass>,
			?arrays:Array<CLoweredBodyArray>, ?iterators:Array<CPreparedBodyIterator>, ?intMaps:Array<CPreparedBodyIntMap>,
			?stringMaps:Array<CLoweredBodyStringMap>, ?typedMaps:Array<CLoweredBodyTypedMap>, ?bytes:Array<CPreparedBodyBytes>,
			?optionals:Array<CLoweredBodyOptional>, ?dispatch:CLoweredBodyDispatch, ?imports:CLoweredImports, ?managedProgram:CManagedProgramNames,
			?dynamicPlan:CLoweredBodyDynamicPlan) {
		this.imports = imports == null ? CLoweredImports.empty() : imports;
		this.managedProgram = managedProgram;
		this.dynamicPlan = dynamicPlan;
		if (aggregates != null) {
			for (aggregate in aggregates) {
				final instanceId = aggregate.prepared.instanceId;
				aggregatesByInstance.set(instanceId, aggregate);
				aggregateInstanceOrder.push(instanceId);
				aggregateTags.set(instanceId, aggregate.cTag);
				final order:Array<String> = [];
				for (field in aggregate.fields) {
					order.push(field.semanticName);
					aggregateFieldNames.set(aggregateFieldKey(instanceId, field.semanticName), field.cName);
					aggregateFieldTypes.set(aggregateFieldKey(instanceId, field.semanticName), field.type.irType);
				}
				aggregateFieldOrder.set(instanceId, order);
				switch aggregate.prepared.representation {
					case IRRStackClosure(parameters, result):
						stackClosureSignatures.set(instanceId, {parameters: parameters, result: result});
					case _:
				}
				if (aggregate.prepared.managedLifetime) {
					final lifecycle:CBodyEmitterAggregateLifecycle = {
						instanceId: instanceId,
						retainName: requireAggregateLifecycleName(aggregate.retainName, aggregate, "retain"),
						destroyName: requireAggregateLifecycleName(aggregate.destroyName, aggregate, "destroy")
					};
					final retainId = aggregate.prepared.retainImplementationId();
					final destroyId = aggregate.prepared.destroyImplementationId();
					if (retainId == null || destroyId == null)
						throw new CBodyEmissionError('managed aggregate `$instanceId` lost its lifecycle implementation IDs');
					aggregateLifecycles.set(retainId, lifecycle);
					aggregateLifecycles.set(destroyId, lifecycle);
				}
			}
		}
		for (imported in this.imports.types) {
			if (imported.prepared.kind != CITStruct)
				continue;
			final instanceId = imported.prepared.instanceId;
			final order:Array<String> = [];
			for (field in imported.fields) {
				order.push(field.prepared.name);
				aggregateFieldNames.set(aggregateFieldKey(instanceId, field.prepared.name), field.cName);
				aggregateFieldTypes.set(aggregateFieldKey(instanceId, field.prepared.name), field.prepared.type.irType);
			}
			aggregateFieldOrder.set(instanceId, order);
		}
		if (enums != null) {
			for (value in enums) {
				final instanceId = value.prepared.instanceId;
				enumsByInstance.set(instanceId, value);
				if (value.prepared.collectorNode()) {
					final nodeId = value.prepared.nodeInstanceId();
					if (value.nodeDescriptorName == null || value.nodeTraceName == null)
						throw new CBodyEmissionError('recursive collector enum `$instanceId` lost its node descriptor');
					collectorEnumNodes.set(nodeId, value);
					collectorManagedInstanceIds.set(nodeId, true);
					managedDescriptorNames.set(nodeId, value.nodeDescriptorName);
				}
				enumInstanceOrder.push(instanceId);
				enumRepresentations.set(instanceId, value.prepared.representation == CBERNativeEnum ? CBECNative : CBECTagged);
				enumValueTags.set(instanceId, value.valueTag);
				enumDiscriminantTags.set(instanceId, value.discriminantTag);
				if (value.payloadUnionTag != null)
					enumPayloadUnionTags.set(instanceId, value.payloadUnionTag);
				if (value.tagMember != null)
					enumTagMembers.set(instanceId, value.tagMember);
				if (value.payloadMember != null)
					enumPayloadMembers.set(instanceId, value.payloadMember);
				final caseOrder:Array<String> = [];
				for (tagCase in value.cases) {
					final caseName = tagCase.prepared.name;
					final caseKey = enumCaseKey(instanceId, caseName);
					caseOrder.push(caseName);
					enumCaseValues.set(caseKey, tagCase.prepared.tagValue);
					enumCaseDiscriminants.set(caseKey, tagCase.discriminant);
					if (tagCase.payloadStructTag != null)
						enumCasePayloadStructTags.set(caseKey, tagCase.payloadStructTag);
					if (tagCase.unionMember != null)
						enumCaseUnionMembers.set(caseKey, tagCase.unionMember);
					final payloadNames:Array<String> = [];
					for (payload in tagCase.payload) {
						payloadNames.push(payload.prepared.name);
						final payloadKey = enumPayloadKey(instanceId, caseName, payload.prepared.name);
						enumPayloadFieldNames.set(payloadKey, payload.cName);
						enumPayloadFieldTypes.set(payloadKey, payload.prepared.storageType());
					}
					enumPayloadNames.set(caseKey, payloadNames);
				}
				enumCaseOrder.set(instanceId, caseOrder);
				if (value.prepared.managedLifetime) {
					final retainName = requireEnumLifecycleName(value.retainName, value, "retain");
					final destroyName = requireEnumLifecycleName(value.destroyName, value, "destroy");
					final lifecycle:CBodyEmitterEnumArrayLifecycle = {
						instanceId: instanceId,
						retainName: retainName,
						destroyName: destroyName
					};
					final retainId = value.prepared.retainImplementationId();
					final destroyId = value.prepared.destroyImplementationId();
					if (retainId == null || destroyId == null)
						throw new CBodyEmissionError('managed enum `$instanceId` lost its lifecycle implementation IDs');
					enumArrayLifecycles.set(retainId, lifecycle);
					enumArrayLifecycles.set(destroyId, lifecycle);
				}
			}
		}
		if (classes != null) {
			for (value in classes) {
				final instanceId = value.prepared.instanceId;
				classesByInstance.set(instanceId, value);
				classInstanceOrder.push(instanceId);
				if (value.prepared.managedByCollector) {
					if (value.descriptorName == null)
						throw new CBodyEmissionError('managed class `$instanceId` lost its descriptor name');
					managedDescriptorNames.set(instanceId, value.descriptorName);
					collectorManagedInstanceIds.set(instanceId, true);
				}
				classTags.set(instanceId, value.cTag);
				if (value.prepared.base != null) {
					classBaseInstances.set(instanceId, value.prepared.base.instanceId);
					if (value.baseMember == null)
						throw new CBodyEmissionError('class `$instanceId` lost its finalized base-prefix member');
					classBaseMembers.set(instanceId, value.baseMember);
				}
				if (value.emptyAnchor != null)
					classEmptyAnchors.set(instanceId, value.emptyAnchor);
				if (value.prepared.dispatchLayoutId != null) {
					if (value.dispatchHeader == null)
						throw new CBodyEmissionError('class `$instanceId` lost its finalized virtual-table header member');
					classDispatchLayoutIds.set(instanceId, value.prepared.dispatchLayoutId);
					classDispatchHeaders.set(instanceId, value.dispatchHeader);
				}
				final order:Array<String> = [];
				for (field in value.fields) {
					order.push(field.prepared.name);
					final key = classFieldKey(instanceId, field.prepared.name);
					classFieldNames.set(key, field.cName);
					classFieldTypes.set(key, field.prepared.type.irType);
					final ownedChild = field.prepared.type.ownedClassValue();
					if (ownedChild != null)
						classOwnedFieldInstances.set(key, ownedChild.instanceId);
				}
				classFieldOrder.set(instanceId, order);
			}
		}
		if (arrays != null)
			for (value in arrays) {
				arrayElementTypes.set(value.prepared.instanceId, value.prepared.element.irType);
				arraysByInstance.set(value.prepared.instanceId, value);
				if (value.prepared.managedByCollector) {
					if (value.descriptorName == null)
						throw new CBodyEmissionError(("collector-managed Array `" + value.prepared.instanceId + "` lost its descriptor name"));
					managedDescriptorNames.set(value.prepared.instanceId, value.descriptorName);
					collectorManagedInstanceIds.set(value.prepared.instanceId, true);
				}
				final implementationId = value.prepared.destroyImplementationId();
				if (implementationId != null) {
					final destroyName = requireArrayCallbackName(value.destroyName, value, "destroy");
					final existing = arrayElementCleanups.get(implementationId);
					if (existing != null
						&& (typeKey(existing.elementType) != typeKey(value.prepared.element.irType)
							|| existing.destroyName.value != destroyName.value))
						throw new CBodyEmissionError('Array element cleanup `$implementationId` resolved to conflicting callbacks');
					arrayElementCleanups.set(implementationId, {elementType: value.prepared.element.irType, destroyName: destroyName});
				}
			}
		if (stringMaps != null)
			for (value in stringMaps) {
				stringMapsByInstance.set(value.prepared.instanceId, value);
				stringMapValueTypes.set(value.prepared.instanceId, value.prepared.value.irType);
			}
		if (typedMaps != null)
			for (value in typedMaps) {
				typedMapsByInstance.set(value.prepared.instanceId, value);
				collectorManagedInstanceIds.set(value.prepared.instanceId, true);
			}
		if (iterators != null)
			for (value in iterators)
				iteratorElementTypes.set(value.instanceId, value.element.irType);
		if (intMaps != null)
			for (value in intMaps)
				intMapInstanceIds.set(value.instanceId, true);
		if (bytes != null)
			for (_ in bytes)
				bytesInstanceIds.set(CPreparedBodyBytes.INSTANCE_ID, true);
		if (optionals != null) {
			for (value in optionals) {
				final key = exactTypeKey(value.prepared.irType());
				if (optionalsByType.exists(key))
					throw new CBodyEmissionError('duplicate direct optional type `$key`');
				optionalsByType.set(key, value);
				optionalsByPlan.set(value.prepared.planId, value);
				optionalPlanOrder.push(value.prepared.planId);
				if (value.prepared.managedLifetime) {
					final lifecycle:CBodyEmitterOptionalLifecycle = {
						type: value.prepared.irType(),
						retainName: requireOptionalLifecycleName(value.retainName, value, "retain"),
						destroyName: requireOptionalLifecycleName(value.destroyName, value, "destroy")
					};
					final retainId = value.prepared.retainImplementationId();
					final destroyId = value.prepared.destroyImplementationId();
					if (retainId == null || destroyId == null)
						throw new CBodyEmissionError(("managed optional `" + value.prepared.planId + "` lost its lifecycle implementation IDs"));
					optionalLifecycles.set(retainId, lifecycle);
					optionalLifecycles.set(destroyId, lifecycle);
				}
			}
			optionalPlanOrder.sort(compareUtf8);
		}
		if (dispatch != null) {
			for (slot in dispatch.slots) {
				virtualSlots.set(slot.prepared.input.id, {
					id: slot.prepared.input.id,
					ownerInstanceId: slot.prepared.ownerInstanceId(),
					parameterTypes: slot.prepared.parameters.map(value -> value.irType),
					returnType: slot.prepared.returnType.irType,
					cMember: slot.cMember
				});
			}
			for (layout in dispatch.layouts) {
				final slots:Array<CBodyEmitterVirtualSlot> = [];
				for (slot in layout.slots)
					slots.push(requireVirtualSlot(slot.prepared.input.id));
				final emittedLayout:CBodyEmitterVirtualLayout = {
					id: layout.prepared.id,
					rootInstanceId: layout.prepared.rootInstanceId(),
					cTag: layout.cTag,
					cValueTag: layout.cValueTag,
					cObjectMember: layout.cObjectMember,
					cTableMember: layout.cTableMember,
					slots: slots
				};
				virtualLayouts.set(layout.prepared.id, emittedLayout);
				if (layout.prepared.isInterface())
					interfaceLayoutsByInstance.set(layout.prepared.rootInstanceId(), emittedLayout);
			}
			final thunksById:Map<String, CBodyEmitterVirtualThunk> = [];
			for (thunk in dispatch.thunks) {
				final value:CBodyEmitterVirtualThunk = {
					id: thunk.prepared.id,
					slot: requireVirtualSlot(thunk.prepared.slot.input.id),
					implementationFunctionId: thunk.prepared.implementationFunctionId,
					implementationOwnerInstanceId: thunk.prepared.implementationOwner.instanceId,
					returnsSubclass: thunk.prepared.returnsSubclass,
					objectSlot: thunk.prepared.objectSlot == null ? null : requireVirtualSlot(thunk.prepared.objectSlot.input.id),
					cName: thunk.cName,
					receiverName: thunk.receiverName,
					argumentNames: thunk.argumentNames.copy()
				};
				thunksById.set(value.id, value);
				virtualThunks.push(value);
			}
			for (table in dispatch.tables) {
				final entries:Array<CBodyEmitterVirtualTableEntry> = [];
				for (entry in table.entries) {
					entries.push({
						slot: requireVirtualSlot(entry.slot.prepared.input.id),
						implementationFunctionId: entry.implementationFunctionId,
						thunk: entry.thunk == null ? null : thunksById.get(entry.thunk.prepared.id)
					});
				}
				final layout = requireVirtualLayout(table.layout.prepared.id);
				virtualTables.set(table.prepared.input.id, {
					id: table.prepared.input.id,
					classInstanceId: table.prepared.classValue.instanceId,
					layout: layout,
					cName: table.cName,
					entries: entries
				});
			}
		}
	}
	#else
	public function new() {
		this.imports = CLoweredImports.empty();
		this.managedProgram = null;
	}
	#end

	/**
		Resolve and profile the structural plan once for every emitted function.

		A line-mapped diagnostic body and the ordinary body share this result.
		When canonical HxcIR text is available, the cache may return the previous
		successful request's already-validated plan; direct structural probes use
		the ordinary planner by passing no key.
	**/
	@:allow(reflaxe.c.lowering.CBodyLowering)
	private static function resolveControlFlow(fn:HxcIRFunction, canonicalFunction:Null<String>):CBodyControlFlowPlanResolution {
		final controlFlowTimer = CPhaseTiming.startDetail(CDTBodyControlFlowPlanning, fn.id);
		final resolution = canonicalFunction == null ? new CBodyControlFlowPlanResolution(new CBodyControlFlowPlanner().planWithWorkReport(fn),
			false) : CBodyControlFlowPlanCache.resolve(fn.id, canonicalFunction, () -> new CBodyControlFlowPlanner().planWithWorkReport(fn));
		final work = resolution.reused ? CBodyControlFlowWorkReport.zero() : resolution.planning.work;
		CPhaseTiming.setDetailWork(controlFlowTimer, {
			kind: "normal-join-search-v1",
			controlFlow: {
				blockCount: fn.blocks.length,
				normalJoinSearches: work.normalJoinSearches,
				normalJoinCandidateProofs: work.normalJoinCandidateProofs,
				normalJoinDistanceSearches: work.normalJoinDistanceSearches,
				normalJoinDistanceBlockVisits: work.normalJoinDistanceBlockVisits,
				completionSetSearches: work.completionSetSearches,
				completionSetInitialBlockScans: work.completionSetInitialBlockScans,
				completionSetWorklistDequeues: work.completionSetWorklistDequeues,
				abruptCompletionSetSearches: work.abruptCompletionSetSearches,
				abruptCompletionSetInitialBlockScans: work.abruptCompletionSetInitialBlockScans,
				abruptCompletionSetWorklistDequeues: work.abruptCompletionSetWorklistDequeues,
				forwardReachabilitySearches: work.forwardReachabilitySearches,
				forwardReachabilityBlockVisits: work.forwardReachabilityBlockVisits,
				prefixDisjointSearches: work.prefixDisjointSearches,
				prefixDisjointBlockVisits: work.prefixDisjointBlockVisits
			},
			typedBody: null,
			functionBuild: null,
			printer: null
		});
		CPhaseTiming.stopDetail(controlFlowTimer);
		return resolution;
	}

	/**
		Emit raw function HxcIR only for the two owners that present a validated
		program, plus focused structural-C fixtures. Production callers must first
		prove function identity with `ValidatedHxcIRProgram.requireOwnedFunction`.
	**/
	@:allow(reflaxe.c.lowering.CBodyLowering)
	@:allow(reflaxe.c.emit.CStaticFunctionProjectEmitter)
	@:allow(EvaluationOrderProbe)
	@:allow(GeneratedRootFrameProbe)
	private function emitBody(fn:HxcIRFunction, parameterNames:Map<String, CIdentifier>, localNames:Map<String, CIdentifier>,
			temporaryNames:Map<String, CIdentifier>, functionNames:Map<String, CIdentifier>, globalNames:Map<String, CIdentifier>,
			helperNames:Map<String, CIdentifier>, lineDirectives:Bool, tailArgumentNames:Map<String, Array<CIdentifier>>, labelNames:Map<String, CIdentifier>,
			?nonReturningFunctionIds:Map<String, Bool>, ?spanLengthNames:Map<String, CIdentifier>, ?boundsAbortName:CIdentifier,
			?controlFlowResolution:CBodyControlFlowPlanResolution):CStmt {
		emissionValueTypes = null;
		if (fn.blocks.length == 0 || fn.entryBlockId != fn.blocks[0].id) {
			fail(("body lowering requires an entry-first block graph in `" + fn.id + "`"));
		}
		final setupTimer = CPhaseTiming.startDetail(CDTBodySetupAndValuePlanning);
		validateConstructionCleanupRegions(fn);
		final resolvedSpanLengthNames:Map<String, CIdentifier> = spanLengthNames == null ? [] : spanLengthNames;
		final coalescing = new CBodyValueCoalescingPlanner().plan(fn);
		final plan = (controlFlowResolution == null ? resolveControlFlow(fn, null) : controlFlowResolution).planning.plan;
		final statements:Array<CStmt> = [];
		final state:CBodyEmissionState = {
			values: [],
			spanValueLengths: [],
			declared: [],
			referencedValues: referencedValueIds(fn),
			referencedLocals: referencedLocalIds(fn),
			referencedSpanLengths: referencedSpanLengthIds(fn),
			hoistedLocals: [],
			throwState: new CBodyThrowStatePlan(fn),
			parameterNames: parameterNames,
			localNames: localNames,
			temporaryNames: temporaryNames,
			functionNames: functionNames,
			globalNames: globalNames,
			helperNames: helperNames,
			tailArgumentNames: tailArgumentNames,
			labelNames: labelNames,
			spanLengthNames: resolvedSpanLengthNames,
			nonReturningFunctionIds: nonReturningFunctionIds,
			boundsAbortName: boundsAbortName,
			lineDirectives: lineDirectives,
			deferredBreakNames: [],
			activeDeferredBreaks: [],
			coalescing: coalescing,
			managedRootSlots: [],
			rootConstructors: [],
			managedRootArray: null,
			managedRootFrame: null,
			terminatedByTailLoop: false
		};
		prepareManagedRootFrame(statements, state, fn);
		prepareHoistedCleanupLocals(statements, state, fn, plan);
		declareKeptCopies(statements, state, fn);
		for (parameter in fn.parameters) {
			final name = requireParameterName(parameterNames, parameter.id, fn.id);
			state.values.set(parameter.id, EIdentifier(name));
			switch parameter.type {
				case IRTSpan(_, _):
					state.spanValueLengths.set(parameter.id, EIdentifier(requireSpanLengthName(resolvedSpanLengthNames, parameter.id, fn.id)));
				case _:
			}
			if (!state.referencedValues.exists(parameter.id)) {
				addLineDirective(statements, parameter.source, lineDirectives);
				statements.push(SExpr(ECast(new CType(TVoid), DName(null), EIdentifier(name))));
				final spanLength = state.spanValueLengths.get(parameter.id);
				if (spanLength != null)
					statements.push(SExpr(ECast(new CType(TVoid), DName(null), spanLength)));
			}
		}
		CPhaseTiming.stopDetail(setupTimer);
		final emissionTimer = CPhaseTiming.startDetail(CDTBodyCASTEmission);
		switch plan {
			case CCFStructured(root, deferredBreakTargets):
				for (target in deferredBreakTargets) {
					final label = requireLabelName(labelNames, target, fn.id);
					state.deferredBreakNames.set(target, new CIdentifier(label.value + "_break_requested"));
				}
				emitRegion(statements, root, state, fn);
			case CCFLegacyIrreducible(_):
				emitLegacyGraph(statements, state, fn);
			case CCFExceptionContinuations(_):
				emitLegacyGraph(statements, state, fn);
		}
		CPhaseTiming.stopDetail(emissionTimer);
		if (state.terminatedByTailLoop) {
			if (state.managedRootFrame != null)
				fail(("managed-root function `" + fn.id + "` cannot use the tail-loop rewrite until iteration-owned root reset is explicit"));
			if (fn.blocks.length != 1) {
				fail(("tail-loop lowering in `" + fn.id + "` requires one HxcIR block"));
			}
			return requireLocalsInScope(SBlock([SWhile(EInt(CIntegerLiteral.decimal("1")), SBlock(statements))]), state, fn);
		}
		return requireLocalsInScope(SBlock(statements), state, fn);
	}

	/**
		Refuse a finished body that uses a local outside the block that declares it.

		Such C does not compile, or in a later design could read storage that has
		ended. The structuring rules must prevent it; this is the last check before
		the body can reach a file. The error names the C local and the Haxe source
		of its declaration, because the C tree itself has no source positions.
	**/
	static function requireLocalsInScope(body:CStmt, state:CBodyEmissionState, fn:HxcIRFunction):CStmt {
		final name = new CLocalScopeCheck().firstUseOutsideScope(body);
		if (name != null)
			fail(("generated C for `"
				+ fn.id
				+ "` uses local `"
				+ name
				+ "` outside the block that declares it; the Haxe source of the local is ")
				+ sourceOfCName(name, state, fn).stableForDiagnostic().display());
		return body;
	}

	/** Find the Haxe source behind one C local or temporary; other names belong to the function. */
	static function sourceOfCName(name:String, state:CBodyEmissionState, fn:HxcIRFunction):HxcSourceSpan {
		for (local in fn.locals)
			for (names in [state.localNames, state.spanLengthNames]) {
				final candidate = names.get(local.id);
				if (candidate != null && candidate.value == name)
					return local.source;
			}
		for (block in fn.blocks)
			for (instruction in block.instructions)
				if (instruction.result != null) {
					final candidate = state.temporaryNames.get(instruction.result.id);
					if (candidate != null && candidate.value == name)
						return instruction.source;
				}
		return fn.source;
	}

	/**
		Hoist a local whose lifetime or shared abrupt tail crosses a C block.

		HxcIR locals belong to the whole function even when structured C places an
		`if`, switch, or loop around their initializing instruction. A return or
		failure edge inside that region may run the typed cleanup action. Declaring
		the C local only inside the nested block would then make shared cleanup code
		name an out-of-scope identifier. A merged abrupt tail has a second reason:
		structured C repeats that return/throw tail at each exclusive incoming edge,
		so its locals also need one function-owned declaration and one assignment per
		rendered path.

		Hoisting only cleanup-owned locals and locals initialized by a
		multiple-predecessor abrupt block keeps ordinary locals narrow. The inert
		`{0}` initializer keeps strict C/C++ definite-use analysis honest on sibling
		paths; HxcIR still decides whether a cleanup step runs, and every admitted
		runtime/lifecycle release treats that zero state as empty. The source
		initializer becomes an assignment at its original position.
	**/
	function prepareHoistedCleanupLocals(statements:Array<CStmt>, state:CBodyEmissionState, fn:HxcIRFunction, plan:CBodyControlFlowPlan):Void {
		final initializedOutsideEntry:Map<String, Bool> = [];
		for (block in fn.blocks) {
			if (block.id == fn.entryBlockId)
				continue;
			for (instruction in block.instructions)
				switch instruction.kind {
					case IRIOInitialize(IRPLocal(localId), _, IRISUninitialized, IRISInitialized):
						initializedOutsideEntry.set(localId, true);
					case _:
				}
		}
		final cleanupLocals = cleanupReferencedLocalIds(fn);
		final sharedAbruptLocals = sharedAbruptInitializedLocalIds(fn, plan);
		final candidates:Array<String> = [];
		// A shared abrupt tail is entered by an edge, so it is never the entry
		// block; its locals need no separate "outside entry" proof.
		for (local in fn.locals)
			if (sharedAbruptLocals.exists(local.id) || initializedOutsideEntry.exists(local.id) && cleanupLocals.exists(local.id))
				candidates.push(local.id);
		candidates.sort(compareUtf8);
		for (localId in candidates) {
			final local = requireLocal(fn, localId);
			final declaration = typedDeclarator(local.type, DName(requireLocalName(state.localNames, localId, fn.id)));
			addLineDirective(statements, local.source, state.lineDirectives);
			statements.push(SDecl({
				storage: [],
				alignments: [],
				type: declaration.type,
				declarator: declaration.declarator,
				initializer: IList([{designators: [], value: IExpr(EInt(CIntegerLiteral.decimal("0")))}]),
				attributes: []
			}));
			state.declared.set(localId, true);
			state.hoistedLocals.set(localId, true);
		}
	}

	/**
		Declare the `volatile` storage that keeps locals correct after a throw.

		`CBodyThrowStatePlan` explains which locals need one. The copies start as
		zero, so C never reads one without a value, and they belong to the whole
		function because the handler can be in another C block than the write.
	**/
	function declareKeptCopies(statements:Array<CStmt>, state:CBodyEmissionState, fn:HxcIRFunction):Void {
		if (state.throwState.pinsAddresses) {
			final pin = requireLocalName(state.localNames, CBodyThrowStatePlan.PIN_NAME_KEY, fn.id);
			addLineDirective(statements, fn.source, state.lineDirectives);
			statements.push(SDecl({
				storage: [],
				alignments: [],
				type: new CType(TVoid, [QConst]),
				declarator: DPointer(DName(pin), [QVolatile]),
				initializer: IExpr(ENull),
				attributes: []
			}));
			// Some C compilers warn about a variable that is only written.
			statements.push(ignoreExpression(EIdentifier(pin)));
		}
		for (localId in state.throwState.keptLocalIds) {
			final local = requireLocal(fn, localId);
			final name = keptCopyName(state, localId, fn);
			final declaration = typedDeclarator(local.type, DName(name));
			final isPointer = pointsFromName(declaration.declarator);
			addLineDirective(statements, local.source, state.lineDirectives);
			statements.push(SDecl({
				storage: [],
				alignments: [],
				type: isPointer ? declaration.type : new CType(declaration.type.spec, declaration.type.qualifiers.concat([QVolatile])),
				declarator: isPointer ? volatilePointer(declaration.declarator) : declaration.declarator,
				initializer: IList([
					{
						designators: [],
						value: IExpr(EInt(CIntegerLiteral.decimal("0")))
					}
				]),
				attributes: []
			}));
		}
	}

	/** The registered C name for the kept copy of one local. */
	static function keptCopyName(state:CBodyEmissionState, localId:String, fn:HxcIRFunction):CIdentifier
		return requireLocalName(state.localNames, CBodyThrowStatePlan.keptNameKey(localId), fn.id);

	/** Tell whether the declared name itself is a pointer. */
	static function pointsFromName(declarator:CDeclarator):Bool
		return switch declarator {
			case DName(_): false;
			case DPointer(DName(_), _): true;
			case DPointer(inner, _) | DArray(inner, _, _) | DFunction(inner, _) | DGroup(inner) | DAttributed(inner, _): pointsFromName(inner);
		};

	/** Make the declared pointer itself volatile, and not the value it points to. */
	static function volatilePointer(declarator:CDeclarator):CDeclarator
		return switch declarator {
			case DName(_): declarator;
			case DPointer(inner = DName(_), qualifiers): DPointer(inner, qualifiers.concat([QVolatile]));
			case DPointer(inner, qualifiers): DPointer(volatilePointer(inner), qualifiers);
			case DArray(inner, bound, qualifiers): DArray(volatilePointer(inner), bound, qualifiers);
			case DFunction(inner, parameters): DFunction(volatilePointer(inner), parameters);
			case DGroup(inner): DGroup(volatilePointer(inner));
			case DAttributed(inner, attributes): DAttributed(volatilePointer(inner), attributes);
		};

	/**
		Find locals initialized by a return/throw/unreachable block with several predecessors.

		Such a block is one semantic HxcIR tail but may be rendered in several
		mutually exclusive structured-C branches. The returned set lets the normal
		hoisting path declare each local once before those copies are emitted.
	**/
	static function sharedAbruptInitializedLocalIds(fn:HxcIRFunction, plan:CBodyControlFlowPlan):Map<String, Bool> {
		final sharedTargets:Map<String, Bool> = [];
		// How many times structured C prints each abrupt tail: once per shared
		// completion plus once where a region emits the block itself.
		final renderCounts:Map<String, Int> = [];
		function countRender(blockId:String):Void {
			final previous = renderCounts.get(blockId);
			renderCounts.set(blockId, previous == null ? 1 : previous + 1);
		}
		function visitRegion(region:CBodyControlFlowRegion):Void {
			switch region.completion {
				case CFCSharedAbrupt(_, targetBlockId):
					sharedTargets.set(targetBlockId, true);
					countRender(targetBlockId);
				case _:
			}
			for (node in region.nodes)
				switch node {
					case CFNBlock(blockId):
						countRender(blockId);
					case CFNIf(_, _, whenTrue, whenFalse, _):
						visitRegion(whenTrue);
						visitRegion(whenFalse);
					case CFNWhile(_, _, _, _, condition, body, _):
						visitRegion(condition);
						visitRegion(body);
					case CFNDoWhile(_, _, _, _, body, condition, _):
						visitRegion(body);
						visitRegion(condition);
					case CFNSwitch(_, _, arms, _) | CFNTagSwitch(_, _, arms, _):
						for (arm in arms)
							visitRegion(arm.body);
				}
		}
		switch plan {
			case CCFStructured(root, _):
				visitRegion(root);
			case CCFLegacyIrreducible(_):
			case CCFExceptionContinuations(_):
		}

		final result:Map<String, Bool> = [];
		for (block in fn.blocks) {
			if (!sharedTargets.exists(block.id))
				continue;
			final terminator = block.terminator;
			if (terminator == null)
				fail(("shared abrupt target `" + block.id + "` in `" + fn.id + "` lost its terminator"));
			switch terminator.kind {
				case IRTReturn(_, _) | IRTThrow(_, _) | IRTUnreachable:
					for (instruction in block.instructions)
						switch instruction.kind {
							case IRIOInitialize(IRPLocal(localId), _, IRISUninitialized, IRISInitialized):
								result.set(localId, true);
							// Declaration-only carriers, such as the owner that keeps a
							// borrowed `substr` view alive, are repeated with the tail too.
							// A tail printed only once keeps its ordinary local declaration.
							case IRIODeclareUninitialized(IRPLocal(localId)) | IRIODeclareManagedCarrier(IRPLocal(localId), _)
								if (renderCounts.get(block.id) != null && renderCounts.get(block.id) > 1):
								result.set(localId, true);
							case _:
						}
				case _:
			}
		}
		return result;
	}

	/**
		Declare and register one exact root frame before the function can allocate.

		Parameter roots enter with their incoming value. Instruction-result slots
		start null and are updated immediately after the defining instruction. The
		frame therefore never contains uninitialized bytes or a guessed C address.
	**/
	function prepareManagedRootFrame(statements:Array<CStmt>, state:CBodyEmissionState, fn:HxcIRFunction):Void {
		final roots = publishedManagedRoots(fn);
		if (roots.length == 0)
			return;
		if (managedProgram == null)
			fail(("managed-root function `" + fn.id + "` has no finalized executable collector plan"));
		final rootArray = managedProgram.rootArrays.get(fn.id);
		final rootFrame = managedProgram.rootFrames.get(fn.id);
		if (rootArray == null || rootFrame == null)
			fail(("managed-root function `" + fn.id + "` lost its finalized frame names"));
		state.managedRootArray = rootArray;
		state.managedRootFrame = rootFrame;
		final initializers:Array<CInitializerItem> = [];
		for (index => root in roots) {
			var slots = state.managedRootSlots.get(root.valueId);
			if (slots == null) {
				slots = [];
				state.managedRootSlots.set(root.valueId, slots);
			}
			slots.push({index: index, root: root});
			initializers.push({designators: [], value: IExpr(ENull)});
		}
		statements.push(SDecl({
			storage: [],
			alignments: [],
			type: new CType(TVoid, [QConst]),
			declarator: DArray(DPointer(DName(rootArray), [QVolatile]), ABFixed(EInt(CIntegerLiteral.decimal(Std.string(roots.length)))), []),
			initializer: IList(initializers),
			attributes: []
		}));
		// Initialize parameter-owned roots only after every slot contains null. A
		// Dynamic projection calls its validating runtime accessor with the slot as
		// the output location, so malformed carriers cannot expose inactive union
		// bytes to the collector.
		for (index => root in roots)
			for (parameter in fn.parameters)
				if (parameter.id == root.valueId)
					emitManagedRootSlotUpdate(statements, state, index, root, EIdentifier(requireParameterName(state.parameterNames, parameter.id, fn.id)),
						parameter.type, fn.id);
		statements.push(SDecl({
			storage: [],
			alignments: [],
			type: new CType(TStruct(CBodyRuntimeNames.identifier(CBRNGcRootFrameType))),
			declarator: DName(rootFrame),
			initializer: IExpr(EIdentifier(CBodyRuntimeNames.identifier(CBRNGcRootFrameInitializer))),
			attributes: []
		}));
		emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNGcRootFramePush)), [
			EUnary(AddressOf, EIdentifier(managedProgram.thread)),
			EIdentifier(rootArray),
			EInt(CIntegerLiteral.decimal(Std.string(roots.length))),
			EUnary(AddressOf, EIdentifier(rootFrame))
		]), state.boundsAbortName, 'managed-root-frame-push', fn.id);
		final exceptionCleanup = managedProgram.rootExceptionCleanups.get(fn.id);
		if (exceptionCleanup != null) {
			statements.push(SDecl({
				storage: [],
				alignments: [],
				type: new CType(TStruct(CBodyRuntimeNames.identifier(CBRNExceptionCleanupType))),
				declarator: DName(exceptionCleanup),
				initializer: IExpr(EIdentifier(CBodyRuntimeNames.identifier(CBRNExceptionCleanupInitializer))),
				attributes: []
			}));
			emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNExceptionCleanupPush)), [
				EUnary(AddressOf, EIdentifier(exceptionCleanup)),
				EIdentifier(CBodyRuntimeNames.identifier(CBRNGcRootFramePopCleanup)),
				EUnary(AddressOf, EIdentifier(rootFrame))
			]), state.boundsAbortName, 'managed-root-frame-exception-cleanup-push', fn.id);
		}
	}

	/** Publish one newly defined managed value to its already-registered slot. */
	function emitManagedRootUpdate(statements:Array<CStmt>, state:CBodyEmissionState, valueId:String, kind:HxcIRInstructionKind, fn:HxcIRFunction):Void {
		final functionId = fn.id;
		final slots = state.managedRootSlots.get(valueId);
		if (slots == null)
			return;
		final rootArray = state.managedRootArray;
		if (rootArray == null)
			fail('managed value `$valueId` in `$functionId` has no root array');
		final type = valueType(fn, valueId);
		if (type == null)
			fail('managed value `$valueId` in `$functionId` lost its HxcIR type');
		switch kind {
			case IRIOConstructTag(_, _, _) | IRIOConstructAggregate(_, _) | IRIOConvert(_, IRCNullableInject, IRTNullable(_, IRNTagged), IRIStatic, null):
				state.rootConstructors.set(valueId, kind);
			case _:
		}
		for (slot in slots)
			emitManagedRootSlotUpdate(statements, state, slot.index, slot.root, requireValue(state.values, valueId, functionId), type, functionId);
	}

	/** Unlink a function frame after semantic cleanup and before returning. */
	function emitManagedRootFramePop(statements:Array<CStmt>, fn:HxcIRFunction, boundsAbortName:Null<CIdentifier>):Void {
		if (!requiresManagedRootFrame(fn))
			return;
		if (managedProgram == null)
			fail(("managed-root function `" + fn.id + "` has no finalized executable collector plan"));
		final frame = managedProgram.rootFrames.get(fn.id);
		if (frame == null)
			fail(("managed-root function `" + fn.id + "` lost its finalized frame name"));
		final exceptionCleanup = managedProgram.rootExceptionCleanups.get(fn.id);
		final pop = exceptionCleanup == null ? ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNGcRootFramePop)),
			[EUnary(AddressOf,
				EIdentifier(frame))]) : ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNExceptionCleanupRun)),
				[EUnary(AddressOf, EIdentifier(exceptionCleanup))]);
		emitStatusAbort(statements, pop, boundsAbortName, 'managed-root-frame-pop', fn.id);
	}

	/**
		A known enum constructor cannot hold a different case's object.

		Follow only immutable construction operands. Loads and calls keep their
		runtime guards. Even in a dead conditional branch, naming an inactive
		union member of a C compound literal can trigger GCC's uninitialized
		value diagnostic. The corresponding collector slot must receive null.
	**/
	static function inactiveRootCase(root:HxcIRManagedRoot, constructors:Map<String, HxcIRInstructionKind>):Bool {
		var id = root.valueId;
		for (step in root.projections)
			switch [step, constructors.get(id)] {
				case [
					IRMRPNullablePayload,
					IRIOConvert(inner, IRCNullableInject, IRTNullable(_, IRNTagged), IRIStatic, null)
				]:
					id = inner;
				case [IRMRPTagPayload(owner, tag, index), IRIOConstructTag(actual, active, payload)] if (owner == actual):
					if (tag != active)
						return true;
					id = payload[index];
				case [IRMRPAggregateField(owner, name), IRIOConstructAggregate(actual, fields)] if (owner == actual):
					final field = Lambda.find(fields, field -> field.name == name);
					if (field == null)
						return false;
					id = field.valueId;
				case _:
					return false;
			}
		return false;
	}

	/** Publish one root path without reading an inactive Dynamic union member. */
	function emitManagedRootSlotUpdate(statements:Array<CStmt>, state:CBodyEmissionState, index:Int, root:HxcIRManagedRoot, value:CExpr, type:HxcIRTypeRef,
			functionId:String):Void {
		final rootArray = state.managedRootArray;
		if (rootArray == null)
			fail(("managed root `" + root.id + "` in `" + functionId + "` has no root array"));
		final slot = EIndex(EIdentifier(rootArray), EInt(CIntegerLiteral.decimal(Std.string(index))));
		final projected = projectManagedRoot(value, type, root.projections, functionId);
		if (inactiveRootCase(root, state.rootConstructors)) {
			statements.push(SExpr(EBinary(Assign, slot, ENull)));
			return;
		}
		if (projected.dynamicPayload) {
			final update:Array<CStmt> = [];
			emitStatusAbort(update,
				ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNDynamicManagedPayload)), [EUnary(AddressOf, projected.value), EUnary(AddressOf, slot)]),
				state.boundsAbortName, ("managed-root-" + root.id), functionId);
			if (projected.guards.length == 0) {
				for (statement in update)
					statements.push(statement);
			} else {
				statements.push(SIf(managedRootGuard(projected.guards), SBlock(update), SExpr(EBinary(Assign, slot, ENull))));
			}
			return;
		}
		var pointer:CExpr = ECast(new CType(TVoid, [QConst]), DPointer(DName(null), []), projected.value);
		if (projected.guards.length > 0)
			pointer = EConditional(managedRootGuard(projected.guards), pointer, ENull);
		statements.push(SExpr(EBinary(Assign, slot, pointer)));
	}

	/** Walk one validated semantic projection and retain every enclosing guard. */
	function projectManagedRoot(value:CExpr, type:HxcIRTypeRef, projections:Array<HxcIRManagedRootProjection>,
			functionId:String):CBodyEmitterManagedRootProjection {
		var current = value;
		var currentType = type;
		final guards:Array<CExpr> = [];
		var dynamicPayload = false;
		for (index => projection in projections)
			switch projection {
				case IRMRPAggregateField(instanceId, fieldName):
					switch currentType {
						case IRTInstance(actual) if (actual == instanceId):
						case _: fail(("managed root in `" + functionId + "` applies record `" + instanceId + "` to `" + (typeKey(currentType)) + "`"));
					}
					current = EMember(current, requireAggregateFieldName(instanceId, fieldName, "managed-root", functionId), false);
					currentType = requireAggregateFieldIrType(instanceId, fieldName);
				case IRMRPTagPayload(instanceId, tagName, payloadIndex):
					switch currentType {
						case IRTInstance(actual) if (actual == instanceId):
						case _: fail(("managed root in `" + functionId + "` applies enum `" + instanceId + "` to `" + (typeKey(currentType)) + "`"));
					}
					guards.push(EBinary(Equal, enumTagExpression(current, instanceId), EIdentifier(requireEnumCaseDiscriminant(instanceId, tagName))));
					final payloadNames = requireEnumPayloadNames(instanceId, tagName);
					if (payloadIndex < 0 || payloadIndex >= payloadNames.length)
						fail('managed root in `$functionId` has invalid `$tagName` payload index `$payloadIndex`');
					final payloadName = payloadNames[payloadIndex];
					current = EMember(EMember(EMember(current, requireEnumPayloadMember(instanceId), false), requireEnumCaseUnionMember(instanceId, tagName),
						false),
						requireEnumPayloadFieldName(instanceId, tagName, payloadName), false);
					currentType = requireEnumPayloadFieldType(instanceId, tagName, payloadName);
				case IRMRPNullablePayload:
					final optional = requireOptional(currentType);
					guards.push(EMember(current, optional.presenceName, false));
					current = EMember(current, optional.payloadName, false);
					currentType = optional.prepared.payload.irType;
				case IRMRPDynamicPayload:
					if (currentType != IRTDynamic)
						fail(("managed root in `" + functionId + "` applies Dynamic payload projection to `" + (typeKey(currentType)) + "`"));
					if (index + 1 != projections.length)
						fail('managed root in `$functionId` continues after its Dynamic payload projection');
					dynamicPayload = true;
				case IRMRPInterfaceObject(instanceId, managedTableIds):
					switch currentType {
						case IRTInstance(actual) if (actual == instanceId):
						case _: fail(("managed root in `" + functionId + "` applies interface `" + instanceId + "` to `" + (typeKey(currentType)) + "`"));
					}
					if (index + 1 != projections.length)
						fail('managed root in `$functionId` continues after its interface object projection');
					final layout = requireInterfaceLayout(instanceId);
					final guard = interfaceObjectGuard(current, layout, managedTableIds, functionId);
					if (guard != null)
						guards.push(guard);
					current = EMember(current, requireInterfaceObjectMember(layout), false);
			}
		return {
			value: current,
			type: currentType,
			guards: guards,
			dynamicPayload: dynamicPayload
		};
	}

	/**
		The check that an interface value carries a collector-managed object, or
		`null` when every class behind the interface is managed.

		Without the check, a stack-stored implementation would put a stack address
		into a root slot, and the collector rejects such an address.
	**/
	function interfaceObjectGuard(value:CExpr, layout:CBodyEmitterVirtualLayout, managedTableIds:Array<String>, functionId:String):Null<CExpr> {
		for (tableId in managedTableIds)
			if (requireVirtualTable(tableId).layout.id != layout.id)
				fail('managed root in `$functionId` selects table `$tableId` of another interface');
		final hasOtherTable = Lambda.exists(virtualTables, table -> table.layout.id == layout.id && managedTableIds.indexOf(table.id) < 0);
		if (!hasOtherTable)
			return null;
		final active = EMember(value, requireInterfaceTableMember(layout), false);
		var guard:Null<CExpr> = null;
		for (tableId in managedTableIds) {
			final matches = EBinary(Equal, active, EUnary(AddressOf, EIdentifier(requireVirtualTable(tableId).cName)));
			guard = guard == null ? matches : EBinary(LogicalOr, guard, matches);
		}
		if (guard == null)
			fail('managed root in `$functionId` selects no managed table of its interface');
		return guard;
	}

	/** Combine the tag, presence, and table checks that protect one projected root. */
	static function managedRootGuard(guards:Array<CExpr>):CExpr {
		if (guards.length == 0)
			throw new CBodyEmissionError("managed-root guard requires at least one condition");
		var condition = guards[0];
		for (index in 1...guards.length)
			condition = EBinary(LogicalAnd, condition, guards[index]);
		return condition;
	}

	/** The legacy graph form is retained only for a planner-proven irreducible CFG. */
	function emitLegacyGraph(statements:Array<CStmt>, state:CBodyEmissionState, fn:HxcIRFunction):Void {
		final entryIsTargeted = hasIncomingEdge(fn, fn.entryBlockId);
		for (index in 0...fn.blocks.length) {
			final block = fn.blocks[index];
			final terminated = emitBlockInstructions(statements, block, state, fn, index > 0 || entryIsTargeted);
			if (terminated)
				continue;
			final terminator = requireTerminator(block.terminator, fn.id);
			addLineDirective(statements, terminator.source, state.lineDirectives);
			emitTerminator(statements, state.values, terminator, state.labelNames, fn, state.boundsAbortName, state.localNames, state.globalNames,
				state.spanLengthNames, state.spanValueLengths);
		}
	}

	static function hasIncomingEdge(fn:HxcIRFunction, targetBlockId:String):Bool {
		for (block in fn.blocks) {
			if (block.terminator == null)
				continue;
			final targets = terminatorTargetIds(block.terminator.kind);
			if (targets.indexOf(targetBlockId) != -1)
				return true;
		}
		return false;
	}

	/** Return the explicit block edges owned by one validated HxcIR terminator. */
	static function terminatorTargetIds(kind:HxcIRTerminatorKind):Array<String>
		return switch kind {
			case IRTJump(edge): [edge.targetBlockId];
			case IRTBranch(_, whenTrue, whenFalse): [whenTrue.targetBlockId, whenFalse.targetBlockId];
			case IRTSwitch(_, cases, defaultEdge): cases.map(item -> item.edge.targetBlockId).concat([defaultEdge.targetBlockId]);
			case IRTTagSwitch(_, cases, defaultEdge):
				final values = cases.map(item -> item.edge.targetBlockId);
				if (defaultEdge != null)
					values.push(defaultEdge.targetBlockId);
				values;
			case IRTThrow(_, failure):
				switch failure.target {
					case IRFTBlock(target): [target];
					case IRFTPropagate | IRFTUnwind | IRFTAbort: [];
				}
			case IRTReturn(_, _) | IRTUnreachable: [];
		};

	/** Emit one already-validated structural region without rediscovering CFG facts. */
	function emitRegion(statements:Array<CStmt>, region:CBodyControlFlowRegion, state:CBodyEmissionState, fn:HxcIRFunction):Bool {
		for (node in region.nodes) {
			if (emitControlFlowNode(statements, node, state, fn))
				return true;
		}
		emitRegionCompletion(statements, region.completion, state, fn);
		return false;
	}

	function emitControlFlowNode(statements:Array<CStmt>, node:CBodyControlFlowNode, state:CBodyEmissionState, fn:HxcIRFunction):Bool {
		return switch node {
			case CFNBlock(blockId):
				emitBlockInstructions(statements, requireBlock(fn, blockId), state, fn, false);
			case CFNIf(blockId, conditionValueId, whenTrue, whenFalse, _):
				final block = requireBlock(fn, blockId);
				if (emitBlockInstructions(statements, block, state, fn, false))
					return true;
				final condition = requireValue(state.values, conditionValueId, fn.id);
				final trueStatements:Array<CStmt> = [];
				final falseStatements:Array<CStmt> = [];
				emitRegion(trueStatements, whenTrue, state, fn);
				emitRegion(falseStatements, whenFalse, state, fn);
				addTerminatorLineDirective(statements, block, state.lineDirectives, fn.id);
				if (trueStatements.length == 0 && falseStatements.length > 0) {
					statements.push(SIf(EUnary(LogicalNot, condition), SBlock(falseStatements), null));
				} else {
					statements.push(SIf(condition, SBlock(trueStatements), falseStatements.length == 0 ? null : SBlock(falseStatements)));
				}
				false;
			case CFNWhile(_, decisionBlockId, conditionValueId, continuesWhenTrue, conditionRegion, body, exitBlockId):
				final loopStatements:Array<CStmt> = [];
				final hasDeferredBreak = regionContainsDeferredBreak(body, exitBlockId);
				if (hasDeferredBreak) {
					loopStatements.push(deferredBreakDeclaration(state, exitBlockId, fn.id));
					state.activeDeferredBreaks.set(exitBlockId, true);
				}
				emitRegion(loopStatements, conditionRegion, state, fn);
				final decision = requireBlock(fn, decisionBlockId);
				addTerminatorLineDirective(loopStatements, decision, state.lineDirectives, fn.id);
				final condition = requireValue(state.values, conditionValueId, fn.id);
				loopStatements.push(SIf(continuesWhenTrue ? EUnary(LogicalNot, condition) : condition, SBreak, null));
				emitRegion(loopStatements, body, state, fn);
				if (hasDeferredBreak)
					state.activeDeferredBreaks.remove(exitBlockId);
				statements.push(SWhile(EInt(CIntegerLiteral.decimal("1")), SBlock(loopStatements)));
				emitDeferredBreakPropagation(statements, [conditionRegion, body], state, fn.id);
				false;
			case CFNDoWhile(_, decisionBlockId, conditionValueId, continuesWhenTrue, body, conditionRegion, exitBlockId):
				final loopStatements:Array<CStmt> = [];
				final hasDeferredBreak = regionContainsDeferredBreak(body, exitBlockId)
					|| regionContainsDeferredBreak(conditionRegion, exitBlockId);
				if (hasDeferredBreak) {
					loopStatements.push(deferredBreakDeclaration(state, exitBlockId, fn.id));
					state.activeDeferredBreaks.set(exitBlockId, true);
				}
				emitRegion(loopStatements, body, state, fn);
				emitRegion(loopStatements, conditionRegion, state, fn);
				final decision = requireBlock(fn, decisionBlockId);
				addTerminatorLineDirective(loopStatements, decision, state.lineDirectives, fn.id);
				final condition = requireValue(state.values, conditionValueId, fn.id);
				loopStatements.push(SIf(continuesWhenTrue ? EUnary(LogicalNot, condition) : condition, SBreak, null));
				if (hasDeferredBreak)
					state.activeDeferredBreaks.remove(exitBlockId);
				statements.push(SDoWhile(SBlock(loopStatements), EInt(CIntegerLiteral.decimal("1"))));
				emitDeferredBreakPropagation(statements, [body, conditionRegion], state, fn.id);
				false;
			case CFNSwitch(blockId, valueId, arms, _):
				emitStructuredSwitch(statements, blockId, valueId, arms, false, state, fn);
			case CFNTagSwitch(blockId, valueId, arms, _):
				emitStructuredSwitch(statements, blockId, valueId, arms, true, state, fn);
		};
	}

	function emitStructuredSwitch(statements:Array<CStmt>, blockId:String, valueId:String, arms:Array<CBodyControlFlowSwitchArm>, tagged:Bool,
			state:CBodyEmissionState, fn:HxcIRFunction):Bool {
		final block = requireBlock(fn, blockId);
		if (emitBlockInstructions(statements, block, state, fn, false))
			return true;
		final emittedCases:Array<CCase> = [];
		var hasDefault = false;
		for (arm in arms) {
			final values:Array<CExpr> = [];
			var isDefault = false;
			for (label in arm.labels) {
				switch label {
					case CSLValue(value) if (!tagged):
						values.push(constantExpression(value));
					case CSLTag(tagName) if (tagged):
						final instanceId = requireEnumInstanceId(valueType(fn, valueId), "terminator", fn.id);
						values.push(EIdentifier(requireEnumCaseDiscriminant(instanceId, tagName)));
					case CSLDefault:
						isDefault = true;
					case _:
						fail(("structured switch `" + blockId + "` in `" + fn.id + "` mixes value and tag labels"));
				}
			}
			final body:Array<CStmt> = [];
			emitRegion(body, arm.body, state, fn);
			if (arm.body.completion == CFCFallthrough)
				body.push(SBreak);
			emittedCases.push({values: values, isDefault: isDefault, body: body});
			hasDefault = hasDefault || isDefault;
		}
		if (tagged && !hasDefault) {
			// HxcIR deliberately represents a closed enum match without a
			// semantic default edge. C still needs an explicit fail-stop for an
			// invalid foreign/corrupt tag: it preserves that proof for strict
			// compiler data-flow analysis and prevents an uninitialized join
			// value from becoming observable.
			emittedCases.push({
				values: [],
				isDefault: true,
				body: [
					SExpr(ECall(EIdentifier(requireBoundsAbortName(state.boundsAbortName, "exhaustive-tag-switch", fn.id)), []))
				]
			});
		}
		final subject = if (tagged) {
			final instanceId = requireEnumInstanceId(valueType(fn, valueId), "terminator", fn.id);
			enumTagExpression(requireValue(state.values, valueId, fn.id), instanceId);
		} else {
			requireValue(state.values, valueId, fn.id);
		};
		addTerminatorLineDirective(statements, block, state.lineDirectives, fn.id);
		statements.push(SSwitch(subject, emittedCases));
		for (targetBlockId in switchDeferredBreakTargets(arms)) {
			if (state.activeDeferredBreaks.exists(targetBlockId)) {
				final flag = requireDeferredBreakName(state, targetBlockId, fn.id);
				statements.push(SIf(EIdentifier(flag), SBreak, null));
			}
		}
		return false;
	}

	function emitRegionCompletion(statements:Array<CStmt>, completion:CBodyControlFlowCompletion, state:CBodyEmissionState, fn:HxcIRFunction):Void {
		switch completion {
			case CFCFallthrough | CFCClosed:
			case CFCReturn(ownerBlockId) | CFCThrow(ownerBlockId):
				final block = requireBlock(fn, ownerBlockId);
				final terminator = requireTerminator(block.terminator, fn.id);
				addLineDirective(statements, terminator.source, state.lineDirectives);
				emitTerminator(statements, state.values, terminator, state.labelNames, fn, state.boundsAbortName, state.localNames, state.globalNames,
					state.spanLengthNames, state.spanValueLengths);
			case CFCUnreachable(ownerBlockId):
				final block = requireBlock(fn, ownerBlockId);
				addTerminatorLineDirective(statements, block, state.lineDirectives, fn.id);
				statements.push(SExpr(ECall(EIdentifier(requireBoundsAbortName(state.boundsAbortName, "unreachable", fn.id)), [])));
			case CFCBreak(ownerBlockId, _):
				addTerminatorLineDirective(statements, requireBlock(fn, ownerBlockId), state.lineDirectives, fn.id);
				statements.push(SBreak);
			case CFCContinue(ownerBlockId, _):
				addTerminatorLineDirective(statements, requireBlock(fn, ownerBlockId), state.lineDirectives, fn.id);
				statements.push(SContinue);
			case CFCSharedAbrupt(_, targetBlockId):
				final target = requireBlock(fn, targetBlockId);
				// The control-flow validator admits only return/throw/unreachable
				// targets here. Re-emitting that bounded tail keeps reducible Haxe
				// flow as ordinary structured C instead of manufacturing a goto.
				final terminatedByCall = emitBlockInstructions(statements, target, state, fn, false);
				if (!terminatedByCall) {
					final terminator = requireTerminator(target.terminator, fn.id);
					addLineDirective(statements, terminator.source, state.lineDirectives);
					emitTerminator(statements, state.values, terminator, state.labelNames, fn, state.boundsAbortName, state.localNames, state.globalNames,
						state.spanLengthNames, state.spanValueLengths);
				}
			case CFCDeferredBreak(ownerBlockId, targetBlockId, _):
				addTerminatorLineDirective(statements, requireBlock(fn, ownerBlockId), state.lineDirectives, fn.id);
				if (!state.activeDeferredBreaks.exists(targetBlockId))
					fail(("deferred break `" + ownerBlockId + "` -> `" + targetBlockId + "` in `" + fn.id + "` has no active owning loop"));
				statements.push(SExpr(EBinary(Assign, EIdentifier(requireDeferredBreakName(state, targetBlockId, fn.id)), EBool(true))));
				statements.push(SBreak);
		}
	}

	/** Declare the Boolean that carries one nested switch break to its loop. */
	static function deferredBreakDeclaration(state:CBodyEmissionState, targetBlockId:String, functionId:String):CStmt
		return SDecl({
			storage: [],
			alignments: [],
			type: new CType(TBool),
			declarator: DName(requireDeferredBreakName(state, targetBlockId, functionId)),
			initializer: IExpr(EBool(false)),
			attributes: []
		});

	/** Return the finalized carrier name, or fail before plausible C is emitted. */
	static function requireDeferredBreakName(state:CBodyEmissionState, targetBlockId:String, functionId:String):CIdentifier {
		final name = state.deferredBreakNames.get(targetBlockId);
		if (name == null)
			return fail('deferred break target `$targetBlockId` in `$functionId` has no finalized name');
		return name;
	}

	/** List each enclosing-loop break requested anywhere inside these switch arms. */
	static function switchDeferredBreakTargets(arms:Array<CBodyControlFlowSwitchArm>):Array<String> {
		final found:Map<String, Bool> = [];
		for (arm in arms)
			collectDeferredBreakTargets(arm.body, found);
		final result = [for (target in found.keys()) target];
		result.sort(compareUtf8);
		return result;
	}

	/** Carry an outer-loop break across a nested loop that intercepted the first C break. */
	static function emitDeferredBreakPropagation(statements:Array<CStmt>, regions:Array<CBodyControlFlowRegion>, state:CBodyEmissionState,
			functionId:String):Void {
		final found:Map<String, Bool> = [];
		for (region in regions)
			collectDeferredBreakTargets(region, found);
		final targets = [for (target in found.keys()) target];
		targets.sort(compareUtf8);
		for (targetBlockId in targets)
			if (state.activeDeferredBreaks.exists(targetBlockId))
				statements.push(SIf(EIdentifier(requireDeferredBreakName(state, targetBlockId, functionId)), SBreak, null));
	}

	/** Report whether this region can request the named enclosing-loop exit. */
	static function regionContainsDeferredBreak(region:CBodyControlFlowRegion, targetBlockId:String):Bool {
		final found:Map<String, Bool> = [];
		collectDeferredBreakTargets(region, found);
		return found.exists(targetBlockId);
	}

	/** Collect deferred targets recursively without changing their structural owners. */
	static function collectDeferredBreakTargets(region:CBodyControlFlowRegion, found:Map<String, Bool>):Void {
		switch region.completion {
			case CFCDeferredBreak(_, targetBlockId, CDBRLoopBreakThroughSwitch):
				found.set(targetBlockId, true);
			case _:
		}
		for (node in region.nodes)
			switch node {
				case CFNBlock(_):
				case CFNIf(_, _, whenTrue, whenFalse, _):
					collectDeferredBreakTargets(whenTrue, found);
					collectDeferredBreakTargets(whenFalse, found);
				case CFNWhile(_, _, _, _, condition, body, _) | CFNDoWhile(_, _, _, _, body, condition, _):
					collectDeferredBreakTargets(condition, found);
					collectDeferredBreakTargets(body, found);
				case CFNSwitch(_, _, arms, _) | CFNTagSwitch(_, _, arms, _):
					for (arm in arms)
						collectDeferredBreakTargets(arm.body, found);
			}
	}

	function emitBlockInstructions(statements:Array<CStmt>, block:HxcIRBlock, state:CBodyEmissionState, fn:HxcIRFunction, forceLabel:Bool):Bool {
		if (forceLabel)
			statements.push(SLabel(requireLabelName(state.labelNames, block.id, fn.id), SEmpty));
		var terminatedByNonReturningCall = false;
		for (instruction in block.instructions) {
			switch instruction.kind {
				case IRIOConstant(value):
					final result = requireResult(instruction, fn.id);
					state.values.set(result.id, constantExpressionForType(value, result.type));
				case IRIOFunctionReference(functionId):
					final result = requireResult(instruction, fn.id);
					state.values.set(result.id, EIdentifier(requireFunctionName(state.functionNames, functionId, fn.id)));
				case IRIOLoad(place):
					final result = requireResult(instruction, fn.id);
					switch result.type {
						case IRTSpan(_, _):
							emitSpanLoad(statements, state.values, state.spanValueLengths, state.referencedValues, instruction, place, fn, state.localNames,
								state.globalNames, state.spanLengthNames, state.lineDirectives);
						case _:
							emitLoad(statements, state.values, state.referencedValues, instruction,
								placeExpression(place, fn, state.localNames, state.globalNames, state.spanLengthNames, state.values), state.temporaryNames,
								state.lineDirectives, fn.id, state.coalescing.shouldInlineSequencedLoad(result.id));
					}
				case IRIOAddress(place) | IRIOBorrowClassField(place):
					emitAddress(statements, state.values, state.referencedValues, instruction, place, fn, state.localNames, state.globalNames,
						state.spanLengthNames, state.temporaryNames, state.lineDirectives,
						state.coalescing.shouldInlineSequencedAddress(requireResult(instruction, fn.id).id));
				case IRIOConstructAggregate(instanceId, fields):
					emitAggregateConstruction(statements, state.values, state.referencedValues, instruction, instanceId, fields, state.temporaryNames,
						state.lineDirectives, fn.id, state.coalescing.shouldInlinePure(requireResult(instruction, fn.id).id));
				case IRIOZeroAggregate(instanceId):
					emitAggregateZeroConstruction(statements, state.values, state.referencedValues, instruction, instanceId, state.temporaryNames,
						state.lineDirectives, fn.id, state.coalescing.shouldInlinePure(requireResult(instruction, fn.id).id));
				case IRIOConstructInterface(interfaceInstanceId, objectValueId, tableId):
					emitInterfaceConstruction(statements, state.values, state.referencedValues, instruction, interfaceInstanceId, objectValueId, tableId,
						state.temporaryNames, state.lineDirectives, fn.id);
				case IRIOUpcastInterface(valueId, sourceInterfaceInstanceId, targetInterfaceInstanceId, tables):
					emitInterfaceUpcast(statements, state.values, state.referencedValues, instruction, valueId, sourceInterfaceInstanceId,
						targetInterfaceInstanceId, tables, state.temporaryNames, state.lineDirectives, fn.id);
				case IRIOProject(valueId, fieldName):
					emitAggregateProjection(statements, state.values, state.referencedValues, instruction, valueId, fieldName, fn, state.temporaryNames,
						state.lineDirectives, state.coalescing.shouldInlinePure(requireResult(instruction, fn.id).id));
				case IRIOConstructTag(instanceId, tagName, payload):
					emitEnumConstruction(statements, state.values, state.referencedValues, instruction, instanceId, tagName, payload, state.temporaryNames,
						state.lineDirectives, fn.id, state.coalescing.shouldInlinePure(requireResult(instruction, fn.id).id));
				case IRIOMatchTag(valueId, tagName):
					emitEnumMatch(statements, state.values, state.referencedValues, instruction, valueId, tagName, fn, state.temporaryNames,
						state.lineDirectives, state.coalescing.shouldInlinePure(requireResult(instruction, fn.id).id));
				case IRIOProjectTag(valueId, tagName, payloadIndex, IRTCPCheckedAbort(_, _)):
					emitEnumProjection(statements, state.values, state.referencedValues, instruction, valueId, tagName, payloadIndex, fn,
						state.temporaryNames, state.boundsAbortName, state.lineDirectives);
				case IRIODeclareUninitialized(IRPLocal(localId)):
					emitUninitializedDeclaration(statements, state.declared, state.referencedLocals, state.hoistedLocals, instruction, localId, fn,
						state.localNames, state.lineDirectives);
				case IRIODeclareManagedCarrier(IRPLocal(localId), _):
					emitUninitializedDeclaration(statements, state.declared, state.referencedLocals, state.hoistedLocals, instruction, localId, fn,
						state.localNames, state.lineDirectives);
				case IRIOAcquireManagedCarrier(place, valueId, acquisition):
					emitManagedCarrierAcquisition(statements, state.values, instruction, place, valueId, acquisition, fn, state.localNames, state.globalNames,
						state.spanLengthNames, state.boundsAbortName, state.lineDirectives);
				case IRIOMoveManagedCarrier(place):
					emitLoad(statements, state.values, state.referencedValues, instruction,
						placeExpression(place, fn, state.localNames, state.globalNames, state.spanLengthNames, state.values), state.temporaryNames,
						state.lineDirectives, fn.id, false);
				case IRIODefaultInitialize(IRPLocal(localId), from, to):
					emitDefaultInitialize(statements, state.declared, state.referencedLocals, instruction, localId, from, to, fn, state.localNames,
						state.lineDirectives);
				case IRIOBindVirtualTable(place, tableId):
					emitBindVirtualTable(statements, instruction, place, tableId, fn, state.localNames, state.globalNames, state.spanLengthNames,
						state.values, state.lineDirectives);
				case IRIOInitialize(IRPLocal(localId), valueId, IRISUninitialized, IRISInitialized):
					switch requireLocal(fn, localId).type {
						case IRTSpan(_, _):
							emitSpanValueInitialize(statements, state.values, state.spanValueLengths, state.declared, state.referencedLocals,
								state.referencedSpanLengths, instruction, localId, valueId, fn, state.localNames, state.spanLengthNames, state.lineDirectives);
						case _:
							emitInitialize(statements, state.values, state.declared, state.referencedLocals, state.hoistedLocals, instruction, localId,
								valueId, fn, state.localNames, state.lineDirectives);
					}
				case IRIOInitialize(IRPGlobal(globalId), valueId, IRISUninitialized, IRISInitialized):
					if (instruction.result != null)
						fail(("global initializer `" + instruction.id + "` in `" + fn.id + "` unexpectedly defines a value"));
					addLineDirective(statements, instruction.source, state.lineDirectives);
					statements.push(SExpr(EBinary(Assign,
						placeExpression(IRPGlobal(globalId), fn, state.localNames, state.globalNames, state.spanLengthNames, state.values),
						requireValue(state.values, valueId, fn.id))));
				case IRIOInitializeFixedArray(IRPLocal(localId), valueIds, IRISUninitialized, IRISInitialized):
					emitFixedArrayInitialize(statements, state.values, state.declared, state.referencedLocals, instruction, localId, valueIds, fn,
						state.localNames, state.lineDirectives);
				case IRIOZeroInitializeFixedArray(IRPLocal(localId), IRISUninitialized, IRISInitialized):
					emitZeroFixedArrayInitialize(statements, state.declared, state.referencedLocals, instruction, localId, fn, state.localNames,
						state.lineDirectives);
				case IRIOInitializeSpan(IRPLocal(localId), sourceArray, IRISUninitialized, IRISInitialized):
					emitSpanInitialize(statements, state.values, state.declared, state.referencedLocals, state.referencedSpanLengths, instruction, localId,
						sourceArray, fn, state.localNames, state.spanLengthNames, state.globalNames, state.lineDirectives);
				case IRIOBorrowSpan(sourceArray):
					emitBorrowedSpanValue(statements, state.values, state.spanValueLengths, state.referencedValues, instruction, sourceArray, fn,
						state.localNames, state.globalNames, state.spanLengthNames, state.lineDirectives);
				case IRIOBoundsCheck(collection, indexValueId, IRBPCheckedAbort(_, _)):
					emitBoundsCheck(statements, state.values, instruction, collection, indexValueId, fn, state.localNames, state.globalNames,
						state.spanLengthNames, state.boundsAbortName, state.lineDirectives);
				case IRIOBoundsCheck(_, _, IRBPStaticProof(_, _) | IRBPLoopGuarded(_, _, _)):
					// The semantic proof remains reviewable in HxcIR; no redundant C check survives.
				case IRIONullCheck(valueId, IRNCPCheckedAbort(_, _)):
					emitNullCheck(statements, state.values, instruction, valueId, state.boundsAbortName, state.lineDirectives, fn);
				case IRIOStore(place, valueId):
					if (instruction.result != null)
						fail(("store `" + instruction.id + "` in `" + fn.id + "` unexpectedly defines a value"));
					addLineDirective(statements, instruction.source, state.lineDirectives);
					statements.push(SExpr(EBinary(Assign,
						placeExpression(place, fn, state.localNames, state.globalNames, state.spanLengthNames, state.values),
						requireValue(state.values, valueId, fn.id))));
				case IRIOUnary(operationId, valueId, implementation):
					final result = requireResult(instruction, fn.id);
					final expression = if (operationId == "haxe.direct-optional.is-null"
						|| operationId == "haxe.direct-optional.is-not-null") {
						final optional = requireOptional(valueType(fn, valueId));
						final present = EMember(requireValue(state.values, valueId, fn.id), optional.presenceName, false);
						operationId == "haxe.direct-optional.is-null" ? EUnary(LogicalNot, present) : present;
					} else if (operationId == "haxe.string.is-null" || operationId == "haxe.string.is-not-null") {
						final data = EMember(requireValue(state.values, valueId, fn.id), new CIdentifier("data"), false);
						EBinary(operationId == "haxe.string.is-null" ? Equal : NotEqual, data, ENull);
					} else if (operationId == "haxe.std.string.bool") {
						EConditional(requireValue(state.values, valueId, fn.id), stringLiteralExpression("true", 4), stringLiteralExpression("false", 5));
					} else {
						operationExpression(operationId, implementation, [requireValue(state.values, valueId, fn.id)], state.helperNames, instruction.id,
							fn.id);
					};
					recordPureResult(statements, state.values, state.referencedValues, instruction, result, expression, state.lineDirectives, fn.id);
				case IRIOBinary(operationId, leftValueId, rightValueId, implementation):
					final result = requireResult(instruction, fn.id);
					final expression = operationExpression(operationId, implementation, [
						requireValue(state.values, leftValueId, fn.id),
						requireValue(state.values, rightValueId, fn.id)
					], state.helperNames, instruction.id, fn.id);
					recordPureResult(statements, state.values, state.referencedValues, instruction, result, expression, state.lineDirectives, fn.id);
				case IRIOConvert(valueId, IRCRepresentation, targetType, IRIStatic, null):
					final result = requireResult(instruction, fn.id);
					final expression = classUpcastExpression(requireValue(state.values, valueId, fn.id), valueType(fn, valueId), targetType, instruction.id,
						fn.id);
					recordPureResult(statements, state.values, state.referencedValues, instruction, result, expression, state.lineDirectives, fn.id);
				case IRIOConvert(valueId, IRCNullableInject, targetType, IRIStatic, null):
					final result = requireResult(instruction, fn.id);
					final expression = switch targetType {
						case IRTNullable(_, IRNTagged): directOptionalValueExpression(targetType, requireValue(state.values, valueId, fn.id));
						case _: requireValue(state.values, valueId, fn.id);
					};
					recordPureResult(statements, state.values, state.referencedValues, instruction, result, expression, state.lineDirectives, fn.id);
				case IRIOConvert(valueId, IRCNullableUnwrap, _, IRIStatic, null):
					final result = requireResult(instruction, fn.id);
					final optional = requireOptional(valueType(fn, valueId));
					final expression = EMember(requireValue(state.values, valueId, fn.id), optional.payloadName, false);
					recordPureResult(statements, state.values, state.referencedValues, instruction, result, expression, state.lineDirectives, fn.id);
				case IRIOConvert(valueId, IRCPointer, targetType, IRIStatic, null):
					final result = requireResult(instruction, fn.id);
					final target = typedDeclarator(targetType, DName(null));
					final expression = ECast(target.type, target.declarator, requireValue(state.values, valueId, fn.id));
					recordPureResult(statements, state.values, state.referencedValues, instruction, result, expression, state.lineDirectives, fn.id);
				case IRIOConvert(valueId, kind, targetType, IRIStatic, null):
					final result = requireResult(instruction, fn.id);
					final expression = switch kind {
						case IRCNumericExact | IRCNumericRoundBinary32 | IRCNumericWidenBinary64 | IRCNumericWrapping:
							ECast(cType(targetType), DName(null), requireValue(state.values, valueId, fn.id));
						case _:
							fail(("conversion `" + instruction.id + "` in `" + fn.id + "` is outside the admitted direct primitive conversion subset"));
					};
					state.values.set(result.id, expression);
					if (!state.referencedValues.exists(result.id)) {
						addLineDirective(statements, instruction.source, state.lineDirectives);
						statements.push(SExpr(ECast(new CType(TVoid), DName(null), expression)));
					}
				case IRIOConvert(valueId, kind, _, IRIProgramLocal(helperId), null):
					final result = requireResult(instruction, fn.id);
					switch kind {
						case IRCNumericExact | IRCNumericWrapping | IRCNumericSaturating:
						case _:
							fail(("program-local conversion `" + instruction.id + "` in `" + fn.id + "` has unsupported kind `" + kind + "`"));
					}
					final expression = helperCall(helperId, [requireValue(state.values, valueId, fn.id)], state.helperNames, instruction.id, fn.id);
					recordPureResult(statements, state.values, state.referencedValues, instruction, result, expression, state.lineDirectives, fn.id);
				case IRIOCall(call):
					if (isNonReturningSelfCall(fn, call, state.nonReturningFunctionIds)) {
						emitTailLoopCall(statements, state.values, instruction, call, fn, state.parameterNames, state.tailArgumentNames, state.lineDirectives);
						terminatedByNonReturningCall = true;
						state.terminatedByTailLoop = true;
					} else {
						terminatedByNonReturningCall = emitCall(statements, state.values, state.spanValueLengths, state.referencedValues, instruction, call,
							state.temporaryNames, state.functionNames, state.localNames, state.globalNames, state.spanLengthNames, state.lineDirectives,
							state.nonReturningFunctionIds, state.boundsAbortName, fn);
					}
				case IRIODynamic(operation):
					emitDynamicInstruction(statements, state, instruction, operation, fn);
				case IRIOAtomic(operation):
					emitAtomicInstruction(statements, state, instruction, operation, fn);
				case IRIOException(operation):
					emitExceptionInstruction(statements, state, instruction, operation, fn);
				case IRIOAllocate(type, IRAOwned, IRIRuntime("alloc"), {target: IRFTAbort}):
					emitOwnedAllocation(statements, state.values, state.referencedValues, instruction, type, state.temporaryNames, state.lineDirectives,
						state.boundsAbortName, fn);
				case IRIOAllocate(type, IRAShared, IRIRuntime("gc"), {target: IRFTAbort}):
					emitCollectorAllocation(statements, state.values, state.referencedValues, instruction, type, state.temporaryNames, state.lineDirectives,
						state.boundsAbortName, fn);
				case IRIORetain(place, IRIRuntime("array")):
					addLineDirective(statements, instruction.source, state.lineDirectives);
					emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNArrayRetain)), [
						placeExpression(place, fn, state.localNames, state.globalNames, state.spanLengthNames, state.values)
					]), state.boundsAbortName, instruction.id, fn.id);
				case IRIORetain(place, IRIRuntime("string-map")):
					addLineDirective(statements, instruction.source, state.lineDirectives);
					emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNStringMapRetain)), [
						placeExpression(place, fn, state.localNames, state.globalNames, state.spanLengthNames, state.values)
					]), state.boundsAbortName, instruction.id, fn.id);
				case IRIORetain(place, IRIRuntime("iterator")):
					addLineDirective(statements, instruction.source, state.lineDirectives);
					emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNIteratorRetain)), [
						placeExpression(place, fn, state.localNames, state.globalNames, state.spanLengthNames, state.values)
					]), state.boundsAbortName, instruction.id, fn.id);
				case IRIORetain(place, IRIRuntime("int-map")):
					addLineDirective(statements, instruction.source, state.lineDirectives);
					emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNIntMapRetain)), [
						placeExpression(place, fn, state.localNames, state.globalNames, state.spanLengthNames, state.values)
					]), state.boundsAbortName, instruction.id, fn.id);
				case IRIORetain(place, IRIRuntime("bytes")):
					addLineDirective(statements, instruction.source, state.lineDirectives);
					emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNBytesRetain)), [
						placeExpression(place, fn, state.localNames, state.globalNames, state.spanLengthNames, state.values)
					]), state.boundsAbortName, instruction.id, fn.id);
				case IRIORetain(place, IRIRuntime("string")):
					addLineDirective(statements, instruction.source, state.lineDirectives);
					emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNStringRetain)), [
						placeExpression(place, fn, state.localNames, state.globalNames, state.spanLengthNames, state.values)
					]), state.boundsAbortName, instruction.id, fn.id);
				case IRIORetain(place, IRIProgramLocal(implementationId)):
					final lifecycle = programLocalLifecycle(implementationId, instruction.id, fn.id);
					addLineDirective(statements, instruction.source, state.lineDirectives);
					emitStatusAbort(statements, ECall(EIdentifier(lifecycle.retainName), [
						EUnary(AddressOf, placeExpression(place, fn, state.localNames, state.globalNames, state.spanLengthNames, state.values))
					]), state.boundsAbortName, instruction.id, fn.id);
				case IRIORelease(place, IRIRuntime("array")):
					emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNArrayRelease)), [
						placeExpression(place, fn, state.localNames, state.globalNames, state.spanLengthNames, state.values)
					]), state.boundsAbortName, instruction.id, fn.id);
				case IRIORelease(place, IRIRuntime("string-map")):
					emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNStringMapRelease)), [
						placeExpression(place, fn, state.localNames, state.globalNames, state.spanLengthNames, state.values)
					]), state.boundsAbortName, instruction.id, fn.id);
				case IRIORelease(place, IRIRuntime("iterator")):
					emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNIteratorRelease)), [
						placeExpression(place, fn, state.localNames, state.globalNames, state.spanLengthNames, state.values)
					]), state.boundsAbortName, instruction.id, fn.id);
				case IRIORelease(place, IRIRuntime("int-map")):
					emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNIntMapRelease)), [
						placeExpression(place, fn, state.localNames, state.globalNames, state.spanLengthNames, state.values)
					]), state.boundsAbortName, instruction.id, fn.id);
				case IRIORelease(place, IRIRuntime("bytes")):
					emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNBytesRelease)), [
						placeExpression(place, fn, state.localNames, state.globalNames, state.spanLengthNames, state.values)
					]), state.boundsAbortName, instruction.id, fn.id);
				case IRIORelease(place, IRIRuntime("string")):
					emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNStringRelease)), [
						EUnary(AddressOf, placeExpression(place, fn, state.localNames, state.globalNames, state.spanLengthNames, state.values))
					]), state.boundsAbortName, instruction.id, fn.id);
				case IRIORelease(place, IRIProgramLocal(implementationId)):
					final cleanup = arrayElementCleanups.get(implementationId);
					if (cleanup != null)
						statements.push(SExpr(ECall(EIdentifier(cleanup.destroyName), [
							ENull,
							EUnary(AddressOf, placeExpression(place, fn, state.localNames, state.globalNames, state.spanLengthNames, state.values))
						])));
					else {
						final lifecycle = programLocalLifecycle(implementationId, instruction.id, fn.id);
						statements.push(SExpr(ECall(EIdentifier(lifecycle.destroyName), [
							EUnary(AddressOf, placeExpression(place, fn, state.localNames, state.globalNames, state.spanLengthNames, state.values))
						])));
					}
				case IRIOLifetime(_, _, _, _):
					// Direct stack-object lifetime transitions are semantic proof only.
				case _:
					fail(("HxcIR instruction `" + instruction.id + "` in `" + fn.id + "` is outside the sequenced direct-value function subset"));
			}
			if (instruction.result != null)
				emitManagedRootUpdate(statements, state, instruction.result.id, instruction.kind, fn);
			final writtenLocalId = state.throwState.localWrittenBy(instruction.id);
			if (writtenLocalId != null) {
				final name = requireLocalName(state.localNames, writtenLocalId, fn.id);
				statements.push(SExpr(EBinary(Assign, EIdentifier(keptCopyName(state, writtenLocalId, fn)), EIdentifier(name))));
			}
			final pinnedLocalId = state.throwState.localPinnedBy(instruction.id);
			if (pinnedLocalId != null) {
				final pin = requireLocalName(state.localNames, CBodyThrowStatePlan.PIN_NAME_KEY, fn.id);
				statements.push(SExpr(EBinary(Assign, EIdentifier(pin),
					EUnary(AddressOf, EIdentifier(requireLocalName(state.localNames, pinnedLocalId, fn.id))))));
			}
			if (terminatedByNonReturningCall)
				break;
		}
		if (terminatedByNonReturningCall) {
			final terminator = requireTerminator(block.terminator, fn.id);
			switch terminator.kind {
				case IRTReturn(_, cleanup) if (cleanup.length == 0):
				case _:
					fail(("non-returning call in `" + fn.id + "` cannot replace its non-return terminator or cleanup"));
			}
		}
		return terminatedByNonReturningCall;
	}

	/** Emit one validated C11 atomic operation without introducing pthread linkage. */
	function emitAtomicInstruction(statements:Array<CStmt>, state:CBodyEmissionState, instruction:HxcIRInstruction, operation:HxcIRAtomicInstruction,
			fn:HxcIRFunction):Void {
		function memoryOrder(value:HxcIRMemoryOrder):CExpr
			return EIdentifier(new CIdentifier(switch value {
				case IRMO_Relaxed: "memory_order_relaxed";
				case IRMO_Consume: "memory_order_consume";
				case IRMO_Acquire: "memory_order_acquire";
				case IRMO_Release: "memory_order_release";
				case IRMO_AcquireRelease: "memory_order_acq_rel";
				case IRMO_SequentiallyConsistent: "memory_order_seq_cst";
			}));
		function address(place:HxcIRPlace):CExpr
			return EUnary(AddressOf, placeExpression(place, fn, state.localNames, state.globalNames, state.spanLengthNames, state.values));
		function call(name:String, arguments:Array<CExpr>):CExpr
			return ECall(EIdentifier(new CIdentifier(name)), arguments);
		function emitResult(expression:CExpr):Void
			emitLoad(statements, state.values, state.referencedValues, instruction, expression, state.temporaryNames, state.lineDirectives, fn.id, false);
		function resultTemporary(role:String):{result:HxcIRResult, name:CIdentifier} {
			final result = requireResult(instruction, fn.id);
			final name = state.temporaryNames.get(result.id);
			if (name == null)
				return fail(("atomic " + (role) + " result `" + (result.id) + "` in `" + (fn.id) + "` has no finalized temporary"));
			return {result: result, name: name};
		}
		function declareResult(initializer:CExpr, role:String):CIdentifier {
			final temporary = resultTemporary(role);
			final declaration = typedDeclarator(temporary.result.type, DName(temporary.name));
			statements.push(SDecl({
				storage: [],
				alignments: [],
				type: declaration.type,
				declarator: declaration.declarator,
				initializer: IExpr(initializer),
				attributes: []
			}));
			state.values.set(temporary.result.id, EIdentifier(temporary.name));
			return temporary.name;
		}

		var declaredResultNeedsDiscard = false;
		switch operation {
			case IRAInitialize(place, valueId):
				addLineDirective(statements, instruction.source, state.lineDirectives);
				statements.push(SExpr(call("atomic_init", [address(place), requireValue(state.values, valueId, fn.id)])));
			case IRALoad(place, order):
				emitResult(call("atomic_load_explicit", [address(place), memoryOrder(order)]));
			case IRAStore(place, valueId, order):
				addLineDirective(statements, instruction.source, state.lineDirectives);
				final resultName = declareResult(requireValue(state.values, valueId, fn.id), "store");
				statements.push(SExpr(call("atomic_store_explicit", [address(place), EIdentifier(resultName), memoryOrder(order)])));
				declaredResultNeedsDiscard = true;
			case IRAExchange(place, valueId, order):
				emitResult(call("atomic_exchange_explicit", [address(place), requireValue(state.values, valueId, fn.id), memoryOrder(order)]));
			case IRACompareExchange(place, expectedValueId, replacementValueId, success, failure):
				addLineDirective(statements, instruction.source, state.lineDirectives);
				final resultName = declareResult(requireValue(state.values, expectedValueId, fn.id), "compare-exchange");
				statements.push(SExpr(call("atomic_compare_exchange_strong_explicit", [
					address(place),
					EUnary(AddressOf, EIdentifier(resultName)),
					requireValue(state.values, replacementValueId, fn.id),
					memoryOrder(success),
					memoryOrder(failure)
				])));
				declaredResultNeedsDiscard = true;
			case IRAFetchAdd(place, valueId, order):
				emitResult(call("atomic_fetch_add_explicit", [address(place), requireValue(state.values, valueId, fn.id), memoryOrder(order)]));
			case IRAFetchSub(place, valueId, order):
				emitResult(call("atomic_fetch_sub_explicit", [address(place), requireValue(state.values, valueId, fn.id), memoryOrder(order)]));
			case IRAFetchAnd(place, valueId, order):
				emitResult(call("atomic_fetch_and_explicit", [address(place), requireValue(state.values, valueId, fn.id), memoryOrder(order)]));
			case IRAFetchOr(place, valueId, order):
				emitResult(call("atomic_fetch_or_explicit", [address(place), requireValue(state.values, valueId, fn.id), memoryOrder(order)]));
			case IRAFetchXor(place, valueId, order):
				emitResult(call("atomic_fetch_xor_explicit", [address(place), requireValue(state.values, valueId, fn.id), memoryOrder(order)]));
		}
		if (declaredResultNeedsDiscard && instruction.result != null && !state.referencedValues.exists(instruction.result.id)) {
			final expression = state.values.get(instruction.result.id);
			if (expression != null)
				statements.push(SExpr(ECast(new CType(TVoid), DName(null), expression)));
		}
	}

	static function addTerminatorLineDirective(statements:Array<CStmt>, block:HxcIRBlock, enabled:Bool, functionId:String):Void {
		final terminator = requireTerminator(block.terminator, functionId);
		addLineDirective(statements, terminator.source, enabled);
	}

	static function requireBlock(fn:HxcIRFunction, blockId:String):HxcIRBlock {
		for (block in fn.blocks)
			if (block.id == blockId)
				return block;
		return fail(("function `" + fn.id + "` cannot resolve HxcIR block `" + blockId + "`"));
	}

	static function referencedValueIds(fn:HxcIRFunction):Map<String, Bool> {
		final referenced:Map<String, Bool> = [];
		// A root reads its value in C only when it has a slot in the frame.
		for (root in publishedManagedRoots(fn))
			referenced.set(root.valueId, true);
		for (block in fn.blocks) {
			for (instruction in block.instructions)
				for (valueId in HxcIRUseDef.instructionValueUses(instruction.kind))
					referenced.set(valueId, true);
			if (block.terminator != null)
				for (valueId in HxcIRUseDef.terminatorValueUses(block.terminator.kind))
					referenced.set(valueId, true);
		}
		return referenced;
	}

	/**
		Find the locals whose value generated C uses.

		Writing a whole local is not a use. Strict C compilers reject a variable that
		is only written, such as a catch variable that no handler code reads, so its
		declaration gets an explicit `(void)` read.
	**/
	static function referencedLocalIds(fn:HxcIRFunction):Map<String, Bool> {
		final referenced:Map<String, Bool> = [];
		for (block in fn.blocks) {
			for (instruction in block.instructions) {
				switch instruction.kind {
					case IRIOStore(IRPLocal(_), _) | IRIODeclareUninitialized(IRPLocal(_)) | IRIODefaultInitialize(IRPLocal(_), _, _):
					case IRIOLoad(place) | IRIOStore(place, _) | IRIOAddress(place) | IRIOBorrowClassField(place) | IRIOBoundsCheck(place, _, _) |
						IRIODeclareUninitialized(place) | IRIODeclareManagedCarrier(place, _) | IRIOAcquireManagedCarrier(place, _, _) |
						IRIOMoveManagedCarrier(place) | IRIODefaultInitialize(place, _, _) | IRIOBindVirtualTable(place, _) | IRIOLifetime(place, _, _, _):
						markReferencedLocals(place, referenced);
					case IRIOInitializeSpan(place, sourceArray, _, _):
						markReferencedLocals(place, referenced);
						markReferencedLocals(sourceArray, referenced);
					case _:
				}
			}
		}
		for (region in fn.cleanupRegions) {
			for (action in region.actions) {
				switch action.kind {
					case IRCADestroy(place, _, _) | IRCARelease(place, _) | IRCADeallocate(place, _):
						markReferencedLocals(place, referenced);
					case IRCAFinally(_):
				}
			}
		}
		return referenced;
	}

	/** Local storage named by a typed cleanup action, independent of ordinary uses. */
	static function cleanupReferencedLocalIds(fn:HxcIRFunction):Map<String, Bool> {
		final referenced:Map<String, Bool> = [];
		for (region in fn.cleanupRegions)
			for (action in region.actions)
				switch action.kind {
					case IRCADestroy(place, _, _) | IRCARelease(place, _) | IRCADeallocate(place, _):
						markReferencedLocals(place, referenced);
					case IRCAFinally(_):
				}
		return referenced;
	}

	static function markReferencedLocals(place:HxcIRPlace, referenced:Map<String, Bool>):Void {
		switch place {
			case IRPLocal(localId):
				referenced.set(localId, true);
			case IRPField(base, _) | IRPIndex(base, _):
				markReferencedLocals(base, referenced);
			case IRPGlobal(_) | IRPDereference(_):
		}
	}

	/**
		Find the hidden span lengths used by direct local loads and checked bounds.

		Build the local index only when one of those instructions needs it. Repeated
		queries then share one local-list traversal. First entries win, just as in
		requireLocal; missing locals still fail at their first selected instruction.
		The index belongs to this call and is never retained by the emitter.
	**/
	static function referencedSpanLengthIds(fn:HxcIRFunction):Map<String, Bool> {
		final referenced:Map<String, Bool> = [];
		var localIndex:Null<Map<String, HxcIRLocal>> = null;
		for (block in fn.blocks) {
			for (instruction in block.instructions) {
				switch instruction.kind {
					case IRIOLoad(IRPLocal(localId)) | IRIOBoundsCheck(IRPLocal(localId), _, IRBPCheckedAbort(_, _)):
						var index = localIndex;
						if (index == null) {
							index = [];
							for (local in fn.locals)
								if (!index.exists(local.id))
									index.set(local.id, local);
							localIndex = index;
						}
						final local = index.get(localId);
						if (local == null)
							throw new CBodyEmissionError("function `" + fn.id + "` cannot resolve HxcIR local `" + localId + "`");
						switch local.type {
							case IRTSpan(_, _): referenced.set(localId, true);
							case _:
						}
					case _:
				}
			}
		}
		return referenced;
	}

	function emitLoad(statements:Array<CStmt>, values:Map<String, CExpr>, referencedValues:Map<String, Bool>, instruction:HxcIRInstruction,
			sourceExpression:CExpr, temporaryNames:Map<String, CIdentifier>, lineDirectives:Bool, functionId:String, coalesce:Bool):Void {
		final result = requireResult(instruction, functionId);
		if (coalesce) {
			values.set(result.id, sourceExpression);
			if (!referencedValues.exists(result.id)) {
				addLineDirective(statements, instruction.source, lineDirectives);
				statements.push(SExpr(ECast(new CType(TVoid), DName(null), sourceExpression)));
			}
			return;
		}
		final temporaryName = temporaryNames.get(result.id);
		addLineDirective(statements, instruction.source, lineDirectives);
		if (temporaryName == null) {
			if (referencedValues.exists(result.id)) {
				fail(("referenced load result `" + result.id + "` in `" + functionId + "` has no finalized stable-value temporary"));
			}
			statements.push(SExpr(ECast(new CType(TVoid), DName(null), sourceExpression)));
			return;
		}
		final declaration = typedDeclarator(result.type, DName(temporaryName));
		statements.push(SDecl({
			storage: [],
			alignments: [],
			type: declaration.type,
			declarator: declaration.declarator,
			initializer: IExpr(sourceExpression),
			attributes: []
		}));
		values.set(result.id, EIdentifier(temporaryName));
		if (!referencedValues.exists(result.id)) {
			statements.push(SExpr(ECast(new CType(TVoid), DName(null), EIdentifier(temporaryName))));
		}
	}

	/**
		Allocate one compiler-proven concrete value through hxrt's checked allocator.

		The finalized result temporary is also the stable root for the private
		allocator local name. Appending a reserved compiler suffix cannot collide
		with another emitted temporary because the symbol registry has already made
		the base temporary unique in this function.
	**/
	function emitOwnedAllocation(statements:Array<CStmt>, values:Map<String, CExpr>, referencedValues:Map<String, Bool>, instruction:HxcIRInstruction,
			type:HxcIRTypeRef, temporaryNames:Map<String, CIdentifier>, lineDirectives:Bool, boundsAbortName:Null<CIdentifier>, fn:HxcIRFunction):Void {
		final result = requireResult(instruction, fn.id);
		if (typeKey(result.type) != typeKey(IRTPointer(type, false)))
			return fail(("owned allocation `" + instruction.id + "` in `" + fn.id + "` must return a non-null pointer to its allocated type"));
		final temporary = temporaryNames.get(result.id);
		if (temporary == null)
			return fail(("owned allocation `" + instruction.id + "` in `" + fn.id + "` has no finalized result temporary"));
		final allocator = new CIdentifier(temporary.value + "_allocator");
		final allocated = typedDeclarator(result.type, DName(temporary));
		statements.push(SDecl({
			storage: [],
			alignments: [],
			type: allocated.type,
			declarator: allocated.declarator,
			initializer: IExpr(ENull),
			attributes: []
		}));
		statements.push(SDecl({
			storage: [],
			alignments: [],
			type: new CType(TNamed(CBodyRuntimeNames.identifier(CBRNAllocatorType))),
			declarator: DName(allocator),
			initializer: IExpr(ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNDefaultAllocator)), [])),
			attributes: []
		}));
		final allocatedType = typedDeclarator(type, DName(null));
		addLineDirective(statements, instruction.source, lineDirectives);
		emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNAllocate)), [
			EUnary(AddressOf, EIdentifier(allocator)),
			ESizeOfType(allocatedType.type, allocatedType.declarator),
			EAlignOfType(allocatedType.type, allocatedType.declarator),
			ECast(new CType(TVoid), DPointer(DPointer(DName(null), []), []), EUnary(AddressOf, EIdentifier(temporary)))
		]), boundsAbortName, instruction.id, fn.id);
		values.set(result.id, EIdentifier(temporary));
		if (!referencedValues.exists(result.id))
			return fail(("owned allocation `" + instruction.id + "` in `" + fn.id + "` produced an unreferenced owner"));
	}

	/** Allocate one zeroed, stable payload using its finalized exact descriptor. */
	function emitCollectorAllocation(statements:Array<CStmt>, values:Map<String, CExpr>, referencedValues:Map<String, Bool>, instruction:HxcIRInstruction,
			type:HxcIRTypeRef, temporaryNames:Map<String, CIdentifier>, lineDirectives:Bool, boundsAbortName:Null<CIdentifier>, fn:HxcIRFunction):Void {
		final instanceId = switch type {
			case IRTInstance(value): value;
			case _: return fail(("collector allocation `" + instruction.id + "` in `" + fn.id + "` lost its managed instance payload"));
		};
		final result = requireResult(instruction, fn.id);
		if (typeKey(result.type) != typeKey(IRTPointer(type, false)))
			return fail(("collector allocation `" + instruction.id + "` in `" + fn.id + "` must return its exact non-null payload pointer"));
		final temporary = temporaryNames.get(result.id);
		if (temporary == null)
			return fail(("collector allocation `" + instruction.id + "` in `" + fn.id + "` has no finalized result temporary"));
		final descriptor = managedDescriptorNames.get(instanceId);
		if (descriptor == null)
			return fail(("collector allocation `" + instruction.id + "` in `" + fn.id + "` has no descriptor for `" + instanceId + "`"));
		final program = managedProgram;
		if (program == null)
			return fail(("collector allocation `" + instruction.id + "` in `" + fn.id + "` has no executable collector context"));
		final declaration = typedDeclarator(result.type, DName(temporary));
		statements.push(SDecl({
			storage: [],
			alignments: [],
			type: declaration.type,
			declarator: declaration.declarator,
			initializer: IExpr(ENull),
			attributes: []
		}));
		addLineDirective(statements, instruction.source, lineDirectives);
		emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNGcAllocate)), [
			EUnary(AddressOf, EIdentifier(program.collector)),
			EUnary(AddressOf, EIdentifier(descriptor)),
			ECast(new CType(TVoid), DPointer(DPointer(DName(null), []), []), EUnary(AddressOf, EIdentifier(temporary)))
		]), boundsAbortName, instruction.id, fn.id);
		values.set(result.id, EIdentifier(temporary));
		if (!referencedValues.exists(result.id))
			return fail(("collector allocation `" + instruction.id + "` in `" + fn.id + "` produced an unreferenced managed value"));
	}

	/** Emit one exact closed-world Dynamic instruction through the private hxrt ABI. */
	function emitDynamicInstruction(statements:Array<CStmt>, state:CBodyEmissionState, instruction:HxcIRInstruction, operation:HxcIRDynamicInstruction,
			fn:HxcIRFunction):Void {
		switch operation {
			case IRDBox(valueId, operationId):
				final adapter = dynamicOperationType(operationId, "box", fn.id);
				final source = requireValue(state.values, valueId, fn.id);
				final resultName = declareDynamicResult(statements, state, instruction, fn.id);
				final call = switch adapter.prepared.storage {
					case IRDSInlineBool:
						dynamicInitCall(CBRNDynamicInitBool, adapter, [source], resultName);
					case IRDSInlineInt32:
						dynamicInitCall(CBRNDynamicInitInt32, adapter, [source], resultName);
					case IRDSInlineFloat64:
						dynamicInitCall(CBRNDynamicInitFloat64, adapter, [source], resultName);
					case IRDSManagedReference:
						dynamicInitCall(CBRNDynamicInitManagedReference, adapter, [castVoidPointer(source)], resultName);
					case IRDSManagedWrapper:
						emitDynamicWrapperBox(statements, state, instruction, source, adapter, resultName, fn);
					case IRDSInlineNull | IRDSStaticToken:
						return fail(("operand Dynamic box `" + instruction.id + "` in `" + fn.id + "` selected operand-free storage"));
				};
				addLineDirective(statements, instruction.source, state.lineDirectives);
				emitStatusAbort(statements, call, state.boundsAbortName, instruction.id, fn.id);
			case IRDBoxNull(operationId):
				final adapter = dynamicOperationType(operationId, "box", fn.id);
				if (adapter.prepared.storage != IRDSInlineNull)
					return fail(("Dynamic null box `" + instruction.id + "` in `" + fn.id + "` selected a non-null adapter"));
				final resultName = declareDynamicResult(statements, state, instruction, fn.id);
				addLineDirective(statements, instruction.source, state.lineDirectives);
				emitStatusAbort(statements, dynamicInitCall(CBRNDynamicInitNull, adapter, [], resultName), state.boundsAbortName, instruction.id, fn.id);
			case IRDBoxTypeToken(operationId):
				final adapter = dynamicOperationType(operationId, "box", fn.id);
				final token = adapter.typeTokenName;
				if (adapter.prepared.storage != IRDSStaticToken || token == null)
					return fail(("Dynamic type-token box `" + instruction.id + "` in `" + fn.id + "` lost its immutable token"));
				final resultName = declareDynamicResult(statements, state, instruction, fn.id);
				addLineDirective(statements, instruction.source, state.lineDirectives);
				emitStatusAbort(statements,
					dynamicInitCall(CBRNDynamicInitStaticToken, adapter, [castConstVoidPointer(EUnary(AddressOf, EIdentifier(token)))], resultName),
					state.boundsAbortName, instruction.id, fn.id);
			case IRDUnbox(valueId, operationId, failure):
				final adapter = dynamicOperationType(operationId, "unbox", fn.id);
				emitDynamicUnbox(statements, state, instruction, requireValue(state.values, valueId, fn.id), adapter, failure, fn);
			case IRDIsNull(valueId):
				final value = requireValue(state.values, valueId, fn.id);
				recordPureResult(statements, state.values, state.referencedValues, instruction, requireResult(instruction, fn.id),
					dynamicIsNullExpression(value, instruction.id, fn.id), state.lineDirectives, fn.id);
			case IRDEqual(leftValueId, rightValueId, operationId):
				final operationPlan = requireDynamicOperation(operationId, fn.id);
				final adapters = switch operationPlan.kind {
					case IRDOKEqual(leftTypeId, rightTypeId):
						{left: requireDynamicType(leftTypeId, fn.id), right: requireDynamicType(rightTypeId, fn.id)};
					case _:
						return fail(("Dynamic equality `" + instruction.id + "` in `" + fn.id + "` selected a non-equality operation"));
				};
				final result = requireResult(instruction, fn.id);
				final left = requireValue(state.values, leftValueId, fn.id);
				final right = requireValue(state.values, rightValueId, fn.id);
				final expression = dynamicEqualityExpression(left, right, adapters.left, adapters.right, instruction.id, fn.id);
				switch expression {
					case EBool(_):
						// The types alone decide the answer, so the comparison reads
						// neither operand. Mark both as used for strict C compilers.
						statements.push(ignoreExpression(left));
						statements.push(ignoreExpression(right));
					case _:
				}
				recordPureResult(statements, state.values, state.referencedValues, instruction, result, expression, state.lineDirectives, fn.id);
			case IRDGet(receiverValueId, operationId, failure):
				emitDynamicGet(statements, state, instruction, requireValue(state.values, receiverValueId, fn.id), operationId, failure, fn);
			case IRDSet(receiverValueId, valueId, operationId, failure):
				emitDynamicSet(statements, state, instruction, requireValue(state.values, receiverValueId, fn.id), requireValue(state.values, valueId, fn.id),
					operationId, failure, fn);
			case IRDCall(callableValueId, arguments, operationId, failure):
				emitDynamicCall(statements, state, instruction, requireValue(state.values, callableValueId, fn.id), arguments, operationId, failure, fn);
			case IRDInvoke(receiverValueId, arguments, operationId, failure):
				emitDynamicInvoke(statements, state, instruction, requireValue(state.values, receiverValueId, fn.id), arguments, operationId, failure, fn);
		}
	}

	/** Declare the stable carrier that an hxrt output parameter initializes. */
	function declareDynamicResult(statements:Array<CStmt>, state:CBodyEmissionState, instruction:HxcIRInstruction, functionId:String):CIdentifier {
		final result = requireResult(instruction, functionId);
		if (result.type != IRTDynamic)
			return fail(("Dynamic instruction `" + instruction.id + "` in `" + functionId + "` has a non-Dynamic carrier result"));
		final name = requireDynamicResultName(state, instruction, functionId);
		statements.push(SDecl({
			storage: [],
			alignments: [],
			type: cType(IRTDynamic),
			declarator: DName(name),
			initializer: IExpr(EIdentifier(CBodyRuntimeNames.identifier(CBRNDynamicInvalidInitializer))),
			attributes: []
		}));
		state.values.set(result.id, EIdentifier(name));
		if (!state.referencedValues.exists(result.id))
			statements.push(ignoreExpression(EIdentifier(name)));
		return name;
	}

	/** The finalized C temporary for the result of one Dynamic instruction. */
	function requireDynamicResultName(state:CBodyEmissionState, instruction:HxcIRInstruction, functionId:String):CIdentifier {
		final result = requireResult(instruction, functionId);
		final name = state.temporaryNames.get(result.id);
		return name == null ? fail(("Dynamic result `" + result.id + "` in `" + functionId + "` has no finalized temporary")) : name;
	}

	/** Emit one frame operation while retaining `setjmp` in its owning function. */
	function emitExceptionInstruction(statements:Array<CStmt>, state:CBodyEmissionState, instruction:HxcIRInstruction, operation:HxcIRExceptionInstruction,
			fn:HxcIRFunction):Void {
		function frameName(regionId:String):CIdentifier {
			final regions = fn.exceptionRegions == null ? [] : fn.exceptionRegions;
			for (region in regions)
				if (region.id == regionId)
					return requireLocalName(state.localNames, region.frameStorageId, fn.id);
			return fail(("exception instruction `" + instruction.id + "` in `" + fn.id + "` names unknown region `" + regionId + "`"));
		}
		addLineDirective(statements, instruction.source, state.lineDirectives);
		switch operation {
			case IREFramePush(regionId):
				final frame = frameName(regionId);
				final region = requireExceptionRegion(fn, regionId);
				final payloadRoots = state.managedRootSlots.get(region.payloadValueId);
				if (payloadRoots != null && payloadRoots.length != 1)
					return fail(("exception region `" + regionId + "` in `" + fn.id + "` requires exactly one managed payload root slot"));
				final rootUpdate = payloadRoots == null ? ENull : EIdentifier(CBodyRuntimeNames.identifier(CBRNExceptionRootSlotUpdate));
				final rootContext:CExpr = if (payloadRoots == null) {
					ENull;
				} else {
					final rootArray = state.managedRootArray;
					if (rootArray == null)
						return fail(("exception region `" + regionId + "` in `" + fn.id + "` lost its managed root array"));
					EUnary(AddressOf, EIndex(EIdentifier(rootArray), EInt(CIntegerLiteral.decimal(Std.string(payloadRoots[0].index)))));
				};
				statements.push(SDecl({
					storage: [],
					alignments: [],
					type: new CType(TStruct(CBodyRuntimeNames.identifier(CBRNExceptionFrameType))),
					declarator: DName(frame),
					initializer: IExpr(EIdentifier(CBodyRuntimeNames.identifier(CBRNExceptionFrameInitializer))),
					attributes: []
				}));
				emitStatusAbort(statements,
					ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNExceptionFramePush)), [EUnary(AddressOf, EIdentifier(frame)), rootUpdate, rootContext]),
					state.boundsAbortName, instruction.id, fn.id);
			case IREFrameSetJmp(regionId):
				final result = requireResult(instruction, fn.id);
				final expression = EBinary(Equal,
					ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNExceptionFrameSetJmp)), [EUnary(AddressOf, EIdentifier(frameName(regionId)))]),
					EInt(CIntegerLiteral.decimal("0")));
				recordPureResult(statements, state.values, state.referencedValues, instruction, result, expression, state.lineDirectives, fn.id);
			case IREFramePayload(regionId):
				final name = declareDynamicResult(statements, state, instruction, fn.id);
				emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNExceptionFrameTakePayload)), [
					EUnary(AddressOf, EIdentifier(frameName(regionId))),
					EUnary(AddressOf, EIdentifier(name))
				]), state.boundsAbortName, instruction.id, fn.id);
				for (localId in state.throwState.restoredBy(regionId)) {
					final local = requireLocalName(state.localNames, localId, fn.id);
					statements.push(SExpr(EBinary(Assign, EIdentifier(local), EIdentifier(keptCopyName(state, localId, fn)))));
				}
			case IREFramePop(regionId):
				emitStatusAbort(statements,
					ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNExceptionFramePop)), [EUnary(AddressOf, EIdentifier(frameName(regionId)))]),
					state.boundsAbortName, instruction.id, fn.id);
			case IRECleanupPush(cleanupId):
				final cleanup = requireExceptionCleanup(fn, cleanupId);
				final storage = requireLocalName(state.localNames, cleanup.storageId, fn.id);
				final callback = switch cleanup.implementation {
					case IRIRuntime("array"): CBodyRuntimeNames.identifier(CBRNArrayReleaseSlot);
					case IRIRuntime("string-map"): CBodyRuntimeNames.identifier(CBRNStringMapReleaseSlot);
					case IRIRuntime("iterator"): CBodyRuntimeNames.identifier(CBRNIteratorReleaseSlot);
					case IRIRuntime("int-map"): CBodyRuntimeNames.identifier(CBRNIntMapReleaseSlot);
					case IRIRuntime("bytes"): CBodyRuntimeNames.identifier(CBRNBytesReleaseSlot);
					case IRIRuntime("string"): CBodyRuntimeNames.identifier(CBRNStringReleaseSlot);
					case IRIProgramLocal(implementationId): exceptionReleaseName(implementationId, cleanupId, fn.id);
					case _: return fail(("exception cleanup `" + cleanupId + "` in `" + fn.id + "` has no standardized runtime callback"));
				};
				statements.push(SDecl({
					storage: [],
					alignments: [],
					type: new CType(TStruct(CBodyRuntimeNames.identifier(CBRNExceptionCleanupType))),
					declarator: DName(storage),
					initializer: IExpr(EIdentifier(CBodyRuntimeNames.identifier(CBRNExceptionCleanupInitializer))),
					attributes: []
				}));
				emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNExceptionCleanupPush)), [
					EUnary(AddressOf, EIdentifier(storage)),
					EIdentifier(callback),
					EUnary(AddressOf, placeExpression(cleanup.place, fn, state.localNames, state.globalNames, state.spanLengthNames, state.values))
				]), state.boundsAbortName, instruction.id, fn.id);
			case IRECleanupRun(cleanupId):
				emitRegisteredCleanupRun(statements, requireExceptionCleanup(fn, cleanupId), fn, state.localNames, state.boundsAbortName, instruction.id);
			case IRECleanupDiscard(cleanupId):
				final cleanup = requireExceptionCleanup(fn, cleanupId);
				emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNExceptionCleanupDiscard)), [
					EUnary(AddressOf, EIdentifier(requireLocalName(state.localNames, cleanup.storageId, fn.id)))
				]), state.boundsAbortName, instruction.id, fn.id);
		}
	}

	/** Let the exception runtime release one registered owner and forget it. */
	static function emitRegisteredCleanupRun(statements:Array<CStmt>, cleanup:HxcIRExceptionCleanup, fn:HxcIRFunction, localNames:Map<String, CIdentifier>,
			boundsAbortName:Null<CIdentifier>, owner:String):Void {
		emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNExceptionCleanupRun)), [
			EUnary(AddressOf, EIdentifier(requireLocalName(localNames, cleanup.storageId, fn.id)))
		]), boundsAbortName, owner, fn.id);
	}

	/** Find the runtime registration of one release action, when it has one. */
	static function registeredExceptionCleanup(fn:HxcIRFunction, actionId:String):Null<HxcIRExceptionCleanup> {
		if (fn.exceptionCleanups != null)
			for (cleanup in fn.exceptionCleanups)
				if (cleanup.actionId == actionId)
					return cleanup;
		return null;
	}

	static function requireExceptionCleanup(fn:HxcIRFunction, cleanupId:String):HxcIRExceptionCleanup {
		final cleanups = fn.exceptionCleanups == null ? [] : fn.exceptionCleanups;
		for (cleanup in cleanups)
			if (cleanup.id == cleanupId)
				return cleanup;
		throw new CBodyEmissionError(("function `" + fn.id + "` cannot resolve exception cleanup `" + cleanupId + "`"));
	}

	static function requireExceptionRegion(fn:HxcIRFunction, regionId:String):HxcIRExceptionRegion {
		final regions = fn.exceptionRegions == null ? [] : fn.exceptionRegions;
		for (region in regions)
			if (region.id == regionId)
				return region;
		throw new CBodyEmissionError(("function `" + fn.id + "` cannot resolve exception region `" + regionId + "`"));
	}

	/**
		Read one typed value from a Dynamic value with its HxcIR failure edge.

		The result starts as zero, which is null for a String, Array, or object. The
		null literal has its own type in the carrier, so for these targets the read is
		skipped and the result stays null. An Int becomes a Float when the target is
		Float, as in Haxe. An object is also accepted when it was stored as a subclass
		of the target. Any other type that does not match, and null for a target
		without a null value, takes the failure edge.
	**/
	function emitDynamicUnbox(outer:Array<CStmt>, state:CBodyEmissionState, instruction:HxcIRInstruction, carrier:CExpr, adapter:CLoweredBodyDynamicType,
			failure:HxcIRFailureEdge, fn:HxcIRFunction):Void {
		final result = requireResult(instruction, fn.id);
		final name = state.temporaryNames.get(result.id);
		if (name == null)
			return fail(("Dynamic unbox result `" + result.id + "` in `" + fn.id + "` has no finalized temporary"));
		final declaration = typedDeclarator(result.type, DName(name));
		final acceptsNull = acceptsDynamicNull(adapter);
		final intType = adapter.prepared.storage == IRDSInlineFloat64 ? dynamicTypeOfCategory(IRDCInt) : null;
		final statements = !acceptsNull && intType == null ? outer : [];
		outer.push(SDecl({
			storage: [],
			alignments: [],
			type: declaration.type,
			declarator: declaration.declarator,
			initializer: IList([{designators: [], value: IExpr(EInt(CIntegerLiteral.decimal("0")))}]),
			attributes: []
		}));
		emitDynamicTypeCheck(statements, carrier, [adapter].concat(dynamicSubclassTypes(adapter)), failure, state, instruction.id, fn);
		final call:CExpr = switch adapter.prepared.storage {
			case IRDSInlineBool: dynamicReadCall(CBRNDynamicReadBool, carrier, EUnary(AddressOf, EIdentifier(name)));
			case IRDSInlineInt32: dynamicReadCall(CBRNDynamicReadInt32, carrier, EUnary(AddressOf, EIdentifier(name)));
			case IRDSInlineFloat64: dynamicReadCall(CBRNDynamicReadFloat64, carrier, EUnary(AddressOf, EIdentifier(name)));
			case IRDSManagedReference:
				final raw = new CIdentifier(name.value + "_managed");
				statements.push(voidPointerDeclaration(raw));
				final read = dynamicReadCall(CBRNDynamicReadManagedReference, carrier, EUnary(AddressOf, EIdentifier(raw)));
				emitDynamicFailureCheck(statements, read, failure, state, instruction.id, fn);
				final target = typedDeclarator(result.type, DName(null));
				statements.push(SExpr(EBinary(Assign, EIdentifier(name), ECast(target.type, target.declarator, EIdentifier(raw)))));
				null;
			case IRDSManagedWrapper:
				final raw = new CIdentifier(name.value + "_wrapper_raw");
				final typed = new CIdentifier(name.value + "_wrapper");
				final tag = adapter.wrapperTag;
				final fieldName = adapter.wrapperFieldName;
				if (tag == null || fieldName == null)
					return fail(("Dynamic wrapper unbox `" + instruction.id + "` in `" + fn.id + "` lost its wrapper layout"));
				statements.push(voidPointerDeclaration(raw));
				final read = dynamicReadCall(CBRNDynamicReadManagedWrapper, carrier, EUnary(AddressOf, EIdentifier(raw)));
				emitDynamicFailureCheck(statements, read, failure, state, instruction.id, fn);
				statements.push(SDecl({
					storage: [],
					alignments: [],
					type: new CType(TStruct(tag), [QConst]),
					declarator: DPointer(DName(typed), []),
					initializer: IExpr(ECast(new CType(TStruct(tag), [QConst]), DPointer(DName(null), []), EIdentifier(raw))),
					attributes: []
				}));
				statements.push(SExpr(EBinary(Assign, EIdentifier(name), EMember(EIdentifier(typed), fieldName, true))));
				null;
			case IRDSInlineNull | IRDSStaticToken:
				return fail(("Dynamic unbox `" + instruction.id + "` in `" + fn.id + "` selected a non-value adapter"));
		};
		if (call != null)
			emitDynamicFailureCheck(statements, call, failure, state, instruction.id, fn);
		if (acceptsNull)
			outer.push(SIf(EUnary(LogicalNot, dynamicIsPlainNull(carrier)), SBlock(statements), null));
		if (intType != null)
			// Every 32-bit Int fits a C `double` exactly.
			outer.push(SIf(dynamicHasType(carrier, intType), SBlock([
				SExpr(EBinary(Assign, EIdentifier(name), ECast(new CType(TDouble), DName(null), dynamicPayload(carrier, CBRNDynamicPayloadInt32Field))))
			]), SBlock(statements)));
		state.values.set(result.id, EIdentifier(name));
		if (!state.referencedValues.exists(result.id))
			outer.push(ignoreExpression(EIdentifier(name)));
	}

	/**
		Tell whether a typed read may turn the null literal into this type.

		The zero value of a String, Array, or object is null, and generated C tests
		it before use. A typed function value is never null in generated C, and a
		call does not test it, so null must stop at the read instead.
	**/
	static function acceptsDynamicNull(adapter:CLoweredBodyDynamicType):Bool
		return switch adapter.prepared.category {
			case IRDCString | IRDCArray: true;
			case IRDCObject: adapter.prepared.storage == IRDSManagedReference;
			case IRDCNull | IRDCBool | IRDCInt | IRDCFloat | IRDCEnum | IRDCFunction | IRDCTypeValue: false;
		};

	/**
		Return the one exact type of a category, or `null` when the program never
		boxes it. Ask only for a category that has a single type, such as null or Int.
	**/
	function dynamicTypeOfCategory(category:HxcIRDynamicCategory):Null<CLoweredBodyDynamicType> {
		final plan = dynamicPlan;
		if (plan != null)
			for (type in plan.types)
				if (type.prepared.category == category)
					return type;
		return null;
	}

	/**
		List the boxed classes that inherit from this class.

		A base object is the first member of its subclass in generated C, so the
		stored address is also a valid address of the base.
	**/
	function dynamicSubclassTypes(target:CLoweredBodyDynamicType):Array<CLoweredBodyDynamicType> {
		final plan = dynamicPlan;
		final mapping = target.prepared.mapping;
		final targetClass = mapping == null ? null : mapping.classValue();
		if (plan == null || targetClass == null || target.prepared.storage != IRDSManagedReference)
			return [];
		return plan.types.filter(candidate -> {
			final candidateMapping = candidate.prepared.mapping;
			final candidateClass = candidateMapping == null ? null : candidateMapping.classValue();
			var base = candidateClass == null ? null : candidateClass.base;
			while (base != null && base.instanceId != targetClass.instanceId)
				base = base.base;
			base != null
			&& candidate.prepared.storage == IRDSManagedReference;
		});
	}

	/** Allocate and initialize one exact typed wrapper before publishing its carrier. */
	function emitDynamicWrapperBox(statements:Array<CStmt>, state:CBodyEmissionState, instruction:HxcIRInstruction, source:CExpr,
			adapter:CLoweredBodyDynamicType, resultName:CIdentifier, fn:HxcIRFunction):CExpr {
		final mapping = adapter.prepared.mapping;
		final tag = adapter.wrapperTag;
		final fieldName = adapter.wrapperFieldName;
		final descriptor = adapter.wrapperDescriptorName;
		final program = managedProgram;
		if (mapping == null || tag == null || fieldName == null || descriptor == null || program == null)
			return fail(("Dynamic wrapper box `" + instruction.id + "` in `" + fn.id + "` lost its collector-owned layout"));
		final wrapper = new CIdentifier(resultName.value + "_wrapper");
		statements.push(SDecl({
			storage: [],
			alignments: [],
			type: new CType(TStruct(tag)),
			declarator: DPointer(DName(wrapper), []),
			initializer: IExpr(ENull),
			attributes: []
		}));
		addLineDirective(statements, instruction.source, state.lineDirectives);
		emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNGcAllocate)), [
			EUnary(AddressOf, EIdentifier(program.collector)),
			EUnary(AddressOf, EIdentifier(descriptor)),
			ECast(new CType(TVoid), DPointer(DPointer(DName(null), []), []), EUnary(AddressOf, EIdentifier(wrapper)))
		]), state.boundsAbortName, instruction.id + "-wrapper-allocation", fn.id);
		for (managed in managedValueOperations(source, mapping.irType))
			emitStatusAbort(statements, managed.retain, state.boundsAbortName, instruction.id + "-wrapper-retain", fn.id);
		statements.push(SExpr(EBinary(Assign, EMember(EIdentifier(wrapper), fieldName, true), source)));
		return dynamicInitCall(CBRNDynamicInitManagedWrapper, adapter, [castVoidPointer(EIdentifier(wrapper))], resultName);
	}

	/** Read one statically selected field and box its exact typed value. */
	function emitDynamicGet(statements:Array<CStmt>, state:CBodyEmissionState, instruction:HxcIRInstruction, receiver:CExpr, operationId:String,
			failure:HxcIRFailureEdge, fn:HxcIRFunction):Void {
		final operation = requireDynamicOperation(operationId, fn.id);
		final member = switch operation.kind {
			case IRDOKGet(memberId): requireDynamicMember(memberId, fn.id);
			case _: return fail(("Dynamic get `" + instruction.id + "` in `" + fn.id + "` selected a non-get operation"));
		};
		final valueTypeId = switch member.kind {
			case IRDMField(typeId, _): typeId;
			case IRDMMethod(_): return fail(("Dynamic get `" + instruction.id + "` in `" + fn.id + "` selected a method member"));
		};
		final resultName = declareDynamicResult(statements, state, instruction, fn.id);
		final owner = emitDynamicTargetRead(statements, state, receiver, requireDynamicType(member.owner.id, fn.id), failure,
			new CIdentifier(resultName.value + "_owner"), instruction.id, fn);
		final field = dynamicMemberField(owner, member, instruction.id, fn.id);
		emitDynamicBoxInto(statements, state, instruction, field, requireDynamicType(valueTypeId, fn.id), resultName, fn);
	}

	/** Replace one exact mutable field and return the assigned Dynamic carrier. */
	function emitDynamicSet(statements:Array<CStmt>, state:CBodyEmissionState, instruction:HxcIRInstruction, receiver:CExpr, assigned:CExpr,
			operationId:String, failure:HxcIRFailureEdge, fn:HxcIRFunction):Void {
		final operation = requireDynamicOperation(operationId, fn.id);
		final member = switch operation.kind {
			case IRDOKSet(memberId): requireDynamicMember(memberId, fn.id);
			case _: return fail(("Dynamic set `" + instruction.id + "` in `" + fn.id + "` selected a non-set operation"));
		};
		final valueTypeId = switch member.kind {
			case IRDMField(typeId, true): typeId;
			case IRDMField(_, false): return fail(("Dynamic set `" + instruction.id + "` in `" + fn.id + "` selected an immutable field"));
			case IRDMMethod(_): return fail(("Dynamic set `" + instruction.id + "` in `" + fn.id + "` selected a method member"));
		};
		final resultName = declareDynamicResult(statements, state, instruction, fn.id);
		final owner = emitDynamicTargetRead(statements, state, receiver, requireDynamicType(member.owner.id, fn.id), failure,
			new CIdentifier(resultName.value + "_owner"), instruction.id, fn);
		final valueAdapter = requireDynamicType(valueTypeId, fn.id);
		final value = emitDynamicTypedRead(statements, state, assigned, valueAdapter, failure, new CIdentifier(resultName.value + "_assigned"),
			instruction.id, fn);
		final field = dynamicMemberField(owner, member, instruction.id, fn.id);
		final mapping = valueAdapter.prepared.mapping;
		if (mapping == null)
			return fail(("Dynamic set `" + instruction.id + "` in `" + fn.id + "` lost its field type"));
		final retained = managedValueOperations(value, mapping.irType);
		for (index => managed in retained)
			emitDynamicRetainCheck(statements, managed.retain, retained, index, failure, state, instruction.id, fn);
		appendManagedReleases(statements, managedValueOperations(field, mapping.irType));
		statements.push(SExpr(EBinary(Assign, field, value)));
		statements.push(SExpr(EBinary(Assign, EIdentifier(resultName), assigned)));
	}

	/** Call one exact non-capturing function wrapper. */
	function emitDynamicCall(statements:Array<CStmt>, state:CBodyEmissionState, instruction:HxcIRInstruction, carrier:CExpr, argumentIds:Array<String>,
			operationId:String, failure:HxcIRFailureEdge, fn:HxcIRFunction):Void {
		final operation = requireDynamicOperation(operationId, fn.id);
		final selected = switch operation.kind {
			case IRDOKCall(typeId, shapeId): {adapter: requireDynamicType(typeId, fn.id), shape: requireDynamicShape(shapeId, fn.id)};
			case _: return fail(("Dynamic call `" + instruction.id + "` in `" + fn.id + "` selected a non-call operation"));
		};
		final resultName = requireDynamicResultName(state, instruction, fn.id);
		final callable = emitDynamicTargetRead(statements, state, carrier, selected.adapter, failure, new CIdentifier(resultName.value + "_callable"),
			instruction.id, fn);
		final arguments = emitDynamicArguments(statements, state, argumentIds, selected.shape, failure, resultName, instruction.id, fn);
		emitDynamicCallResult(statements, state, instruction, ECall(callable, arguments), selected.shape, resultName, fn);
	}

	/** Invoke one exact reachable method while preserving its source receiver. */
	function emitDynamicInvoke(statements:Array<CStmt>, state:CBodyEmissionState, instruction:HxcIRInstruction, receiver:CExpr, argumentIds:Array<String>,
			operationId:String, failure:HxcIRFailureEdge, fn:HxcIRFunction):Void {
		final operation = requireDynamicOperation(operationId, fn.id);
		final selected = switch operation.kind {
			case IRDOKInvoke(memberId, shapeId): {member: requireDynamicMember(memberId, fn.id), shape: requireDynamicShape(shapeId, fn.id)};
			case _: return fail(("Dynamic invoke `" + instruction.id + "` in `" + fn.id + "` selected a non-invoke operation"));
		};
		final targetId = selected.member.targetFunctionId;
		if (targetId == null)
			return fail(("Dynamic invoke `" + instruction.id + "` in `" + fn.id + "` lost its direct method target"));
		final resultName = requireDynamicResultName(state, instruction, fn.id);
		final owner = emitDynamicTargetRead(statements, state, receiver, requireDynamicType(selected.member.owner.id, fn.id), failure,
			new CIdentifier(resultName.value + "_owner"), instruction.id, fn);
		final arguments:Array<CExpr> = [owner];
		for (argument in emitDynamicArguments(statements, state, argumentIds, selected.shape, failure, resultName, instruction.id, fn))
			arguments.push(argument);
		final call = ECall(EIdentifier(requireFunctionName(state.functionNames, targetId, fn.id)), arguments);
		emitDynamicCallResult(statements, state, instruction, call, selected.shape, resultName, fn);
	}

	/** Read exact Dynamic arguments in source order for one validated call shape. */
	function emitDynamicArguments(statements:Array<CStmt>, state:CBodyEmissionState, argumentIds:Array<String>, shape:CPreparedBodyDynamicCallShape,
			failure:HxcIRFailureEdge, resultName:CIdentifier, instructionId:String, fn:HxcIRFunction):Array<CExpr> {
		if (argumentIds.length != shape.parameterTypes.length)
			return fail(("Dynamic call `" + instructionId + "` in `" + fn.id + "` lost its exact argument count"));
		final result:Array<CExpr> = [];
		for (index in 0...argumentIds.length)
			result.push(emitDynamicTypedRead(statements, state, requireValue(state.values, argumentIds[index], fn.id),
				requireDynamicType(shape.parameterTypes[index].id, fn.id), failure, new CIdentifier(resultName.value + '_argument_$index'), instructionId, fn));
		return result;
	}

	/**
		Evaluate the call once and keep its exact typed result.

		A Void call publishes the canonical Dynamic null instead. Boxing any other
		result is the next HxcIR instruction's work.
	**/
	function emitDynamicCallResult(statements:Array<CStmt>, state:CBodyEmissionState, instruction:HxcIRInstruction, call:CExpr,
			shape:CPreparedBodyDynamicCallShape, resultName:CIdentifier, fn:HxcIRFunction):Void {
		if (shape.resultType == null) {
			statements.push(SExpr(call));
			final carrierName = declareDynamicResult(statements, state, instruction, fn.id);
			var nullAdapter:Null<CLoweredBodyDynamicType> = null;
			final dynamicPlanValue = dynamicPlan;
			if (dynamicPlanValue != null)
				for (candidate in dynamicPlanValue.types)
					if (candidate.prepared.category == IRDCNull) {
						nullAdapter = candidate;
						break;
					}
			if (nullAdapter == null)
				return fail(("Void Dynamic call `" + instruction.id + "` in `" + fn.id + "` lost the canonical null adapter"));
			emitStatusAbort(statements, dynamicInitCall(CBRNDynamicInitNull, nullAdapter, [], carrierName), state.boundsAbortName, instruction.id, fn.id);
			return;
		}
		final result = requireResult(instruction, fn.id);
		final declaration = typedDeclarator(result.type, DName(resultName));
		statements.push(SDecl({
			storage: [],
			alignments: [],
			type: declaration.type,
			declarator: declaration.declarator,
			initializer: IExpr(call),
			attributes: []
		}));
		state.values.set(result.id, EIdentifier(resultName));
		if (!state.referencedValues.exists(result.id))
			statements.push(ignoreExpression(EIdentifier(resultName)));
	}

	/** Box an already-evaluated typed expression into an existing result carrier. */
	function emitDynamicBoxInto(statements:Array<CStmt>, state:CBodyEmissionState, instruction:HxcIRInstruction, source:CExpr,
			adapter:CLoweredBodyDynamicType, resultName:CIdentifier, fn:HxcIRFunction):Void {
		final call = switch adapter.prepared.storage {
			case IRDSInlineBool: dynamicInitCall(CBRNDynamicInitBool, adapter, [source], resultName);
			case IRDSInlineInt32: dynamicInitCall(CBRNDynamicInitInt32, adapter, [source], resultName);
			case IRDSInlineFloat64: dynamicInitCall(CBRNDynamicInitFloat64, adapter, [source], resultName);
			case IRDSManagedReference: dynamicInitCall(CBRNDynamicInitManagedReference, adapter, [castVoidPointer(source)], resultName);
			case IRDSManagedWrapper: emitDynamicWrapperBox(statements, state, instruction, source, adapter, resultName, fn);
			case IRDSInlineNull: dynamicInitCall(CBRNDynamicInitNull, adapter, [], resultName);
			case IRDSStaticToken: return fail(("typed Dynamic box `" + instruction.id + "` in `" + fn.id + "` selected a static token"));
		};
		emitStatusAbort(statements, call, state.boundsAbortName, instruction.id, fn.id);
	}

	/** Project one exact source value from a checked carrier. */
	function emitDynamicTypedRead(statements:Array<CStmt>, state:CBodyEmissionState, carrier:CExpr, adapter:CLoweredBodyDynamicType, failure:HxcIRFailureEdge,
			name:CIdentifier, instructionId:String, fn:HxcIRFunction):CExpr {
		final mapping = adapter.prepared.mapping;
		if (mapping == null)
			return fail(("Dynamic read `" + instructionId + "` in `" + fn.id + "` selected an operand-free adapter"));
		emitDynamicExactTypeCheck(statements, carrier, adapter, failure, state, instructionId, fn);
		return switch adapter.prepared.storage {
			case IRDSInlineBool | IRDSInlineInt32 | IRDSInlineFloat64:
				final declaration = typedDeclarator(mapping.irType, DName(name));
				statements.push(SDecl({
					storage: [],
					alignments: [],
					type: declaration.type,
					declarator: declaration.declarator,
					initializer: IList([{designators: [], value: IExpr(EInt(CIntegerLiteral.decimal("0")))}]),
					attributes: []
				}));
				final reader = switch adapter.prepared.storage {
					case IRDSInlineBool: CBRNDynamicReadBool;
					case IRDSInlineInt32: CBRNDynamicReadInt32;
					case IRDSInlineFloat64: CBRNDynamicReadFloat64;
					case _: return fail('Dynamic scalar read `$instructionId` lost its scalar storage');
				};
				emitDynamicFailureCheck(statements, dynamicReadCall(reader, carrier, EUnary(AddressOf, EIdentifier(name))), failure, state, instructionId, fn);
				EIdentifier(name);
			case IRDSManagedReference:
				final raw = new CIdentifier(name.value + "_raw");
				statements.push(voidPointerDeclaration(raw));
				emitDynamicFailureCheck(statements, dynamicReadCall(CBRNDynamicReadManagedReference, carrier, EUnary(AddressOf, EIdentifier(raw))), failure,
					state, instructionId, fn);
				final declaration = typedDeclarator(mapping.irType, DName(name));
				final target = typedDeclarator(mapping.irType, DName(null));
				statements.push(SDecl({
					storage: [],
					alignments: [],
					type: declaration.type,
					declarator: declaration.declarator,
					initializer: IExpr(ECast(target.type, target.declarator, EIdentifier(raw))),
					attributes: []
				}));
				EIdentifier(name);
			case IRDSManagedWrapper:
				final raw = new CIdentifier(name.value + "_raw");
				final tag = adapter.wrapperTag;
				final fieldName = adapter.wrapperFieldName;
				if (tag == null || fieldName == null)
					return fail(("Dynamic wrapper read `" + instructionId + "` in `" + fn.id + "` lost its wrapper layout"));
				statements.push(voidPointerDeclaration(raw));
				emitDynamicFailureCheck(statements, dynamicReadCall(CBRNDynamicReadManagedWrapper, carrier, EUnary(AddressOf, EIdentifier(raw))), failure,
					state, instructionId, fn);
				final wrapper = new CIdentifier(name.value + "_wrapper");
				statements.push(SDecl({
					storage: [],
					alignments: [],
					type: new CType(TStruct(tag)),
					declarator: DPointer(DName(wrapper), []),
					initializer: IExpr(ECast(new CType(TStruct(tag)), DPointer(DName(null), []), EIdentifier(raw))),
					attributes: []
				}));
				EMember(EIdentifier(wrapper), fieldName, true);
			case IRDSInlineNull | IRDSStaticToken:
				fail(("Dynamic typed read `" + instructionId + "` in `" + fn.id + "` selected operand-free storage"));
		};
	}

	/**
		Read the value that a member access or call goes through.

		A null object or function has an exact type but nothing to use. It takes the
		same failure route as a wrong type, so generated C never reads address zero.
	**/
	function emitDynamicTargetRead(statements:Array<CStmt>, state:CBodyEmissionState, carrier:CExpr, adapter:CLoweredBodyDynamicType,
			failure:HxcIRFailureEdge, name:CIdentifier, instructionId:String, fn:HxcIRFunction):CExpr {
		final target = emitDynamicTypedRead(statements, state, carrier, adapter, failure, name, instructionId, fn);
		if (adapter.prepared.storage == IRDSManagedReference || adapter.prepared.category == IRDCFunction) {
			final failed:Array<CStmt> = [];
			emitCleanupSteps(failed, failure.cleanup, fn, state.values, state.localNames, state.globalNames, state.spanLengthNames, state.boundsAbortName);
			emitManagedRootFramePop(failed, fn, state.boundsAbortName);
			emitFailureTarget(failed, failure, fn, state.boundsAbortName, 'Dynamic instruction `$instructionId` null target');
			statements.push(SIf(EBinary(Equal, target, ENull), SBlock(failed), null));
		}
		return target;
	}

	/** Resolve a field to its finalized C member without emitting its source name. */
	function dynamicMemberField(owner:CExpr, member:CPreparedBodyDynamicMember, instructionId:String, functionId:String):CExpr {
		final mapping = member.owner.mapping;
		if (mapping == null)
			return fail('Dynamic member `$instructionId` in `$functionId` lost its owner layout');
		final aggregate = mapping.aggregateValue();
		if (aggregate != null)
			return EMember(owner, requireAggregateFieldName(aggregate.instanceId, member.sourceName, instructionId, functionId), false);
		final classValue = mapping.classValue();
		if (classValue != null)
			return classFieldExpression(EUnary(Dereference, owner), classValue.instanceId, member.sourceName, instructionId, functionId);
		return fail('Dynamic member `$instructionId` in `$functionId` has no record or class owner');
	}

	/** Roll back prior retains before following the Dynamic failure edge. */
	function emitDynamicRetainCheck(statements:Array<CStmt>, call:CExpr, operations:Array<CBodyEmitterManagedOperation>, index:Int, failure:HxcIRFailureEdge,
			state:CBodyEmissionState, instructionId:String, fn:HxcIRFunction):Void {
		final failed:Array<CStmt> = [];
		var prior = index;
		while (prior > 0) {
			prior--;
			failed.push(ignoreExpression(operations[prior].release));
		}
		emitCleanupSteps(failed, failure.cleanup, fn, state.values, state.localNames, state.globalNames, state.spanLengthNames, state.boundsAbortName);
		emitManagedRootFramePop(failed, fn, state.boundsAbortName);
		emitFailureTarget(failed, failure, fn, state.boundsAbortName, 'Dynamic assignment `$instructionId` retain');
		statements.push(SIf(EBinary(NotEqual, call, EIdentifier(CBodyRuntimeNames.identifier(CBRNStatusOk))), SBlock(failed), null));
	}

	/** Reject a carrier whose exact program-local descriptor does not match. */
	function emitDynamicExactTypeCheck(statements:Array<CStmt>, carrier:CExpr, adapter:CLoweredBodyDynamicType, failure:HxcIRFailureEdge,
			state:CBodyEmissionState, instructionId:String, fn:HxcIRFunction):Void
		emitDynamicTypeCheck(statements, carrier, [adapter], failure, state, instructionId, fn);

	/** Reject a carrier that has none of the accepted exact types. */
	function emitDynamicTypeCheck(statements:Array<CStmt>, carrier:CExpr, accepted:Array<CLoweredBodyDynamicType>, failure:HxcIRFailureEdge,
			state:CBodyEmissionState, instructionId:String, fn:HxcIRFunction):Void {
		final failed:Array<CStmt> = [];
		emitCleanupSteps(failed, failure.cleanup, fn, state.values, state.localNames, state.globalNames, state.spanLengthNames, state.boundsAbortName);
		emitManagedRootFramePop(failed, fn, state.boundsAbortName);
		emitFailureTarget(failed, failure, fn, state.boundsAbortName, 'Dynamic instruction `$instructionId` exact type check');
		var matches = dynamicHasType(carrier, accepted[0]);
		for (index in 1...accepted.length)
			matches = EBinary(LogicalOr, matches, dynamicHasType(carrier, accepted[index]));
		statements.push(SIf(EUnary(LogicalNot, matches), SBlock(failed), null));
	}

	/** Route one checked Dynamic status through semantic cleanup and failure policy. */
	function emitDynamicFailureCheck(statements:Array<CStmt>, call:CExpr, failure:HxcIRFailureEdge, state:CBodyEmissionState, instructionId:String,
			fn:HxcIRFunction):Void {
		final failed:Array<CStmt> = [];
		emitCleanupSteps(failed, failure.cleanup, fn, state.values, state.localNames, state.globalNames, state.spanLengthNames, state.boundsAbortName);
		emitManagedRootFramePop(failed, fn, state.boundsAbortName);
		emitFailureTarget(failed, failure, fn, state.boundsAbortName, 'Dynamic instruction `$instructionId`');
		statements.push(SIf(EBinary(NotEqual, call, EIdentifier(CBodyRuntimeNames.identifier(CBRNStatusOk))), SBlock(failed), null));
	}

	function dynamicInitCall(name:CBodyRuntimeName, adapter:CLoweredBodyDynamicType, payload:Array<CExpr>, result:CIdentifier):CExpr {
		final arguments = [EUnary(AddressOf, EIdentifier(adapter.descriptorName))];
		for (value in payload)
			arguments.push(value);
		arguments.push(EUnary(AddressOf, EIdentifier(result)));
		return ECall(EIdentifier(CBodyRuntimeNames.identifier(name)), arguments);
	}

	static function dynamicReadCall(name:CBodyRuntimeName, carrier:CExpr, output:CExpr):CExpr
		return ECall(EIdentifier(CBodyRuntimeNames.identifier(name)), [EUnary(AddressOf, carrier), output]);

	static function voidPointerDeclaration(name:CIdentifier):CStmt
		return SDecl({
			storage: [],
			alignments: [],
			type: new CType(TVoid),
			declarator: DPointer(DName(name), []),
			initializer: IExpr(ENull),
			attributes: []
		});

	static function castConstVoidPointer(value:CExpr):CExpr
		return ECast(new CType(TVoid, [QConst]), DPointer(DName(null), []), value);

	static function castVoidPointer(value:CExpr):CExpr
		return ECast(new CType(TVoid), DPointer(DName(null), []), value);

	/**
		Compare two Dynamic values whose exact types are known.

		Haxe compares an Int with a Float by value. Every 32-bit Int fits a C
		`double` exactly, so the conversion cannot change the answer. Two class
		objects are equal when they are the same object, even when one of them was
		stored as a base class. Two nulls are equal whatever their types are; all
		other pairs of different types are not.
	**/
	function dynamicEqualityExpression(left:CExpr, right:CExpr, leftAdapter:CLoweredBodyDynamicType, rightAdapter:CLoweredBodyDynamicType,
			instructionId:String, functionId:String):CExpr {
		final numericEqual = switch [leftAdapter.prepared.storage, rightAdapter.prepared.storage] {
			case [IRDSInlineInt32, IRDSInlineFloat64]:
				EBinary(Equal, ECast(new CType(TDouble), DName(null), dynamicPayload(left, CBRNDynamicPayloadInt32Field)),
					dynamicPayload(right, CBRNDynamicPayloadFloat64Field));
			case [IRDSInlineFloat64, IRDSInlineInt32]:
				EBinary(Equal, dynamicPayload(left, CBRNDynamicPayloadFloat64Field),
					ECast(new CType(TDouble), DName(null), dynamicPayload(right, CBRNDynamicPayloadInt32Field)));
			case _: null;
		};
		if (numericEqual != null)
			return EBinary(LogicalAnd, EBinary(LogicalAnd, dynamicHasType(left, leftAdapter), dynamicHasType(right, rightAdapter)), numericEqual);
		if (leftAdapter.prepared.category == IRDCObject
			&& rightAdapter.prepared.category == IRDCObject
			&& leftAdapter.prepared.storage == IRDSManagedReference
			&& rightAdapter.prepared.storage == IRDSManagedReference) {
			// One object can enter Dynamic as its own class and as a base class. Both
			// carriers then hold the same address, because a base is the first member.
			return EBinary(LogicalAnd, EBinary(LogicalAnd, dynamicHasType(left, leftAdapter), dynamicHasType(right, rightAdapter)),
				EBinary(Equal, dynamicPayload(left, CBRNDynamicPayloadObjectField), dynamicPayload(right, CBRNDynamicPayloadObjectField)));
		}
		if (leftAdapter.prepared.id != rightAdapter.prepared.id) {
			final leftIsNull = dynamicNullExpression(left, leftAdapter, instructionId, functionId);
			final rightIsNull = dynamicNullExpression(right, rightAdapter, instructionId, functionId);
			return leftIsNull == null || rightIsNull == null ? EBool(false) : EBinary(LogicalAnd, leftIsNull, rightIsNull);
		}
		final exact = EBinary(LogicalAnd, dynamicHasType(left, leftAdapter), dynamicHasType(right, rightAdapter));
		final payloadEqual:CExpr = switch leftAdapter.prepared.storage {
			case IRDSInlineNull | IRDSStaticToken: EBool(true);
			case IRDSInlineBool:
				EBinary(Equal, dynamicPayload(left, CBRNDynamicPayloadBoolField), dynamicPayload(right, CBRNDynamicPayloadBoolField));
			case IRDSInlineInt32:
				EBinary(Equal, dynamicPayload(left, CBRNDynamicPayloadInt32Field), dynamicPayload(right, CBRNDynamicPayloadInt32Field));
			case IRDSInlineFloat64:
				EBinary(Equal, dynamicPayload(left, CBRNDynamicPayloadFloat64Field), dynamicPayload(right, CBRNDynamicPayloadFloat64Field));
			case IRDSManagedReference:
				EBinary(Equal, dynamicPayload(left, CBRNDynamicPayloadObjectField), dynamicPayload(right, CBRNDynamicPayloadObjectField));
			case IRDSManagedWrapper:
				final leftValue = dynamicWrapperValue(left, leftAdapter, instructionId, functionId);
				final rightValue = dynamicWrapperValue(right, rightAdapter, instructionId, functionId);
				switch leftAdapter.prepared.category {
					case IRDCString:
						stringViewEqualExpression(leftValue, rightValue, false, false);
					case IRDCArray | IRDCFunction:
						EBinary(Equal, leftValue, rightValue);
					case IRDCObject:
						EBinary(Equal, dynamicPayload(left, CBRNDynamicPayloadObjectField), dynamicPayload(right, CBRNDynamicPayloadObjectField));
					case IRDCEnum:
						final mapping = leftAdapter.prepared.mapping;
						final enumValue = mapping == null ? null : mapping.enumValue();
						if (enumValue == null)
							return fail('Dynamic enum equality `$instructionId` in `$functionId` lost its exact enum layout');
						EBinary(Equal, enumTagExpression(leftValue, enumValue.instanceId), enumTagExpression(rightValue, enumValue.instanceId));
					case _:
						return fail('Dynamic wrapper equality `$instructionId` in `$functionId` selected a non-wrapper category');
				}
		};
		return EBinary(LogicalAnd, exact, payloadEqual);
	}

	/**
		Test one exact Dynamic value for null, or return `null` when its type has no
		null value.

		A null String, Array, function, or object keeps its own type in the carrier,
		so the test looks at the payload. The type test comes first because it
		decides which payload member C may read.
	**/
	function dynamicNullExpression(value:CExpr, adapter:CLoweredBodyDynamicType, instructionId:String, functionId:String):Null<CExpr> {
		final payloadIsNull = dynamicNullPayload(value, adapter, instructionId, functionId);
		return switch payloadIsNull {
			case null: null;
			case EBool(true): dynamicHasType(value, adapter);
			case _: EBinary(LogicalAnd, dynamicHasType(value, adapter), payloadIsNull);
		};
	}

	/**
		Test the payload of a value that is known to have this exact type.

		The result is `true` for the null type itself and `null` for a type without
		a null value.
	**/
	function dynamicNullPayload(value:CExpr, adapter:CLoweredBodyDynamicType, instructionId:String, functionId:String):Null<CExpr>
		return switch adapter.prepared.category {
			case IRDCNull: EBool(true);
			case IRDCObject if (adapter.prepared.storage == IRDSManagedReference):
				EBinary(Equal, dynamicPayload(value, CBRNDynamicPayloadObjectField), ENull);
			case IRDCString:
				EBinary(Equal, EMember(dynamicWrapperValue(value, adapter, instructionId, functionId), new CIdentifier("data"), false), ENull);
			case IRDCArray | IRDCFunction:
				EBinary(Equal, dynamicWrapperValue(value, adapter, instructionId, functionId), ENull);
			case IRDCBool | IRDCInt | IRDCFloat | IRDCObject | IRDCEnum | IRDCTypeValue: null;
		};

	/**
		Test a Dynamic value of unknown exact type for null.

		All object references share one payload member, so one test covers every
		class. A null String, Array, or function lies inside the wrapper of its own
		type, so each such type of the program needs its own test.
	**/
	function dynamicIsNullExpression(value:CExpr, instructionId:String, functionId:String):CExpr {
		var result = dynamicIsPlainNull(value);
		final plan = dynamicPlan;
		if (plan == null)
			return fail('Dynamic null test `$instructionId` in `$functionId` lost the Dynamic plan');
		for (adapter in plan.types) {
			if (adapter.prepared.storage == IRDSManagedReference || adapter.prepared.storage == IRDSInlineNull)
				continue;
			final payloadIsNull = dynamicNullPayload(value, adapter, instructionId, functionId);
			if (payloadIsNull != null)
				result = EConditional(dynamicHasType(value, adapter), payloadIsNull, result);
		}
		return EConditional(dynamicHasStorage(value, CBRNDynamicStorageManagedReference),
			EBinary(Equal, dynamicPayload(value, CBRNDynamicPayloadObjectField), ENull), result);
	}

	/** Read one exact typed value from a descriptor-guarded wrapper payload. */
	function dynamicWrapperValue(carrier:CExpr, adapter:CLoweredBodyDynamicType, instructionId:String, functionId:String):CExpr {
		final tag = adapter.wrapperTag;
		final fieldName = adapter.wrapperFieldName;
		if (tag == null || fieldName == null)
			return fail('Dynamic wrapper equality `$instructionId` in `$functionId` lost its exact wrapper layout');
		final pointer = ECast(new CType(TStruct(tag), [QConst]), DPointer(DName(null), []), dynamicPayload(carrier, CBRNDynamicPayloadObjectField));
		return EMember(pointer, fieldName, true);
	}

	static function dynamicHasType(value:CExpr, adapter:CLoweredBodyDynamicType):CExpr
		return adapter.prepared.storage == IRDSInlineNull ? dynamicIsPlainNull(value) : EBinary(Equal,
			EMember(value, CBodyRuntimeNames.identifier(CBRNDynamicTypeField), false), EUnary(AddressOf, EIdentifier(adapter.descriptorName)));

	/**
		Test for a null that has no exact type of its own.

		The test looks at the storage and not at the type. A field that was never
		assigned consists of zero bytes: it has no type yet, but zero is the storage
		of null, and Haxe also reads such a field as null.
	**/
	static function dynamicIsPlainNull(value:CExpr):CExpr
		return dynamicHasStorage(value, CBRNDynamicStorageInlineNull);

	static function dynamicHasStorage(value:CExpr, storage:CBodyRuntimeName):CExpr
		return EBinary(Equal, EMember(value, CBodyRuntimeNames.identifier(CBRNDynamicActiveStorageField), false),
			EIdentifier(CBodyRuntimeNames.identifier(storage)));

	static function dynamicPayload(value:CExpr, field:CBodyRuntimeName):CExpr
		return EMember(EMember(value, CBodyRuntimeNames.identifier(CBRNDynamicPayloadField), false), CBodyRuntimeNames.identifier(field), false);

	function dynamicOperationType(operationId:String, expected:String, functionId:String):CLoweredBodyDynamicType {
		final operation = requireDynamicOperation(operationId, functionId);
		final typeId = switch [expected, operation.kind] {
			case ["box", IRDOKBox(id)] | ["unbox", IRDOKUnbox(id)]: id;
			case _: return fail(("Dynamic operation `" + operation.id + "` in `" + functionId + "` is not an exact " + expected + " operation"));
		};
		return requireDynamicType(typeId, functionId);
	}

	function requireDynamicOperation(id:String, functionId:String):CPreparedBodyDynamicOperation {
		final plan = dynamicPlan;
		if (plan == null)
			return fail('Dynamic instruction in `$functionId` has no finalized plan');
		for (operation in plan.operations)
			if (operation.id == id)
				return operation;
		return fail('Dynamic instruction in `$functionId` names unknown operation `$id`');
	}

	function requireDynamicType(id:String, functionId:String):CLoweredBodyDynamicType {
		final plan = dynamicPlan;
		if (plan == null)
			return fail('Dynamic instruction in `$functionId` has no finalized plan');
		for (type in plan.types)
			if (type.prepared.id == id)
				return type;
		return fail('Dynamic instruction in `$functionId` names unknown adapter `$id`');
	}

	function requireDynamicMember(id:String, functionId:String):CPreparedBodyDynamicMember {
		final plan = dynamicPlan;
		if (plan == null)
			return fail('Dynamic instruction in `$functionId` has no finalized plan');
		for (member in plan.members)
			if (member.id == id)
				return member;
		return fail('Dynamic instruction in `$functionId` names unknown member `$id`');
	}

	function requireDynamicShape(id:String, functionId:String):CPreparedBodyDynamicCallShape {
		final plan = dynamicPlan;
		if (plan == null)
			return fail('Dynamic instruction in `$functionId` has no finalized plan');
		for (shape in plan.callShapes)
			if (shape.id == id)
				return shape;
		return fail('Dynamic instruction in `$functionId` names unknown call shape `$id`');
	}

	function emitSpanLoad(statements:Array<CStmt>, values:Map<String, CExpr>, spanValueLengths:Map<String, CExpr>, referencedValues:Map<String, Bool>,
			instruction:HxcIRInstruction, place:HxcIRPlace, fn:HxcIRFunction, localNames:Map<String, CIdentifier>, globalNames:Map<String, CIdentifier>,
			spanLengthNames:Map<String, CIdentifier>, lineDirectives:Bool):Void {
		final result = requireResult(instruction, fn.id);
		final pointer = placeExpression(place, fn, localNames, globalNames, spanLengthNames, values);
		final length = collectionLengthExpression(place, fn, localNames, globalNames, spanLengthNames);
		values.set(result.id, pointer);
		spanValueLengths.set(result.id, length);
		if (!referencedValues.exists(result.id)) {
			addLineDirective(statements, instruction.source, lineDirectives);
			statements.push(SExpr(ECast(new CType(TVoid), DName(null), pointer)));
			statements.push(SExpr(ECast(new CType(TVoid), DName(null), length)));
		}
	}

	/** Emit one validator-approved pointer-and-length borrow from fixed storage. */
	function emitBorrowedSpanValue(statements:Array<CStmt>, values:Map<String, CExpr>, spanValueLengths:Map<String, CExpr>,
			referencedValues:Map<String, Bool>, instruction:HxcIRInstruction, sourceArray:HxcIRPlace, fn:HxcIRFunction, localNames:Map<String, CIdentifier>,
			globalNames:Map<String, CIdentifier>, spanLengthNames:Map<String, CIdentifier>, lineDirectives:Bool):Void {
		final result = requireResult(instruction, fn.id);
		final pointer = placeExpression(sourceArray, fn, localNames, globalNames, spanLengthNames, values);
		final length = collectionLengthExpression(sourceArray, fn, localNames, globalNames, spanLengthNames);
		values.set(result.id, pointer);
		spanValueLengths.set(result.id, length);
		if (!referencedValues.exists(result.id)) {
			addLineDirective(statements, instruction.source, lineDirectives);
			statements.push(SExpr(ECast(new CType(TVoid), DName(null), pointer)));
			statements.push(SExpr(ECast(new CType(TVoid), DName(null), length)));
		}
	}

	function emitAddress(statements:Array<CStmt>, values:Map<String, CExpr>, referencedValues:Map<String, Bool>, instruction:HxcIRInstruction,
			place:HxcIRPlace, fn:HxcIRFunction, localNames:Map<String, CIdentifier>, globalNames:Map<String, CIdentifier>,
			spanLengthNames:Map<String, CIdentifier>, temporaryNames:Map<String, CIdentifier>, lineDirectives:Bool, shouldInline:Bool):Void {
		final result = requireResult(instruction, fn.id);
		switch result.type {
			case IRTPointer(_, false):
			case _:
				fail(("address `" + instruction.id + "` in `" + fn.id + "` lost its validated non-null pointer result"));
		}
		final expression = EUnary(AddressOf, placeExpression(place, fn, localNames, globalNames, spanLengthNames, values));
		if (shouldInline) {
			values.set(result.id, expression);
			return;
		}
		final temporaryName = temporaryNames.get(result.id);
		addLineDirective(statements, instruction.source, lineDirectives);
		if (temporaryName == null) {
			if (referencedValues.exists(result.id)) {
				fail(("referenced address result `" + result.id + "` in `" + fn.id + "` has no finalized C temporary"));
			}
			statements.push(SExpr(ECast(new CType(TVoid), DName(null), expression)));
			return;
		}
		// An Array or Map value is itself a C pointer, so its address needs two
		// levels. `typedDeclarator` builds both; `cType` alone cannot.
		final declaration = typedDeclarator(result.type, DName(temporaryName));
		statements.push(SDecl({
			storage: [],
			alignments: [],
			type: declaration.type,
			declarator: declaration.declarator,
			initializer: IExpr(expression),
			attributes: []
		}));
		values.set(result.id, EIdentifier(temporaryName));
		if (!referencedValues.exists(result.id)) {
			statements.push(SExpr(ECast(new CType(TVoid), DName(null), EIdentifier(temporaryName))));
		}
	}

	function emitAggregateConstruction(statements:Array<CStmt>, values:Map<String, CExpr>, referencedValues:Map<String, Bool>, instruction:HxcIRInstruction,
			instanceId:String, fields:Array<HxcIRNamedValue>, temporaryNames:Map<String, CIdentifier>, lineDirectives:Bool, functionId:String,
			coalesce:Bool):Void {
		final resolvedOrder = aggregateFieldOrder.get(instanceId);
		final expectedOrder:Array<String> = resolvedOrder == null ? fail(("aggregate construction `" + instruction.id + "` in `" + functionId
			+ "` has no finalized direct-record layout")) : resolvedOrder;
		if (expectedOrder.length != fields.length) {
			fail(("aggregate construction `" + instruction.id + "` in `" + functionId + "` has no finalized direct-record layout"));
		}
		final initializers:Array<CInitializerItem> = [];
		for (index in 0...fields.length) {
			final field = fields[index];
			if (field.name != expectedOrder[index]) {
				fail(("aggregate construction `" + instruction.id + "` in `" + functionId + "` lost canonical field order"));
			}
			initializers.push({
				designators: [
					DField(requireDirectFieldName(instanceId, field.name, instruction.id, functionId))
				],
				value: IExpr(requireValue(values, field.valueId, functionId))
			});
		}
		final result = requireResult(instruction, functionId);
		final expression = ECompoundLiteral(cType(result.type), DName(null), IList(initializers));
		emitLoad(statements, values, referencedValues, instruction, expression, temporaryNames, lineDirectives, functionId, coalesce);
	}

	/** Emit one validated complete C aggregate zero initializer. */
	function emitAggregateZeroConstruction(statements:Array<CStmt>, values:Map<String, CExpr>, referencedValues:Map<String, Bool>,
			instruction:HxcIRInstruction, instanceId:String, temporaryNames:Map<String, CIdentifier>, lineDirectives:Bool, functionId:String,
			coalesce:Bool):Void {
		if (aggregateFieldOrder.get(instanceId) == null)
			fail(("zero aggregate construction `" + instruction.id + "` in `" + functionId + "` has no finalized direct-record layout"));
		final result = requireResult(instruction, functionId);
		final expression = ECompoundLiteral(cType(result.type), DName(null), IList([
			{
				designators: [],
				value: IExpr(EInt(CIntegerLiteral.decimal("0")))
			}
		]));
		emitLoad(statements, values, referencedValues, instruction, expression, temporaryNames, lineDirectives, functionId, coalesce);
	}

	function emitInterfaceConstruction(statements:Array<CStmt>, values:Map<String, CExpr>, referencedValues:Map<String, Bool>, instruction:HxcIRInstruction,
			interfaceInstanceId:String, objectValueId:String, tableId:String, temporaryNames:Map<String, CIdentifier>, lineDirectives:Bool,
			functionId:String):Void {
		final layout = requireInterfaceLayout(interfaceInstanceId);
		final table = requireVirtualTable(tableId);
		if (table.layout.id != layout.id)
			fail(("interface construction `" + instruction.id + "` in `" + functionId + "` selected a table for another interface"));
		final result = requireResult(instruction, functionId);
		final expression = ECompoundLiteral(cType(result.type), DName(null), IList([
			{
				designators: [DField(requireInterfaceObjectMember(layout))],
				value: IExpr(requireValue(values, objectValueId, functionId))
			},
			{
				designators: [DField(requireInterfaceTableMember(layout))],
				value: IExpr(EUnary(AddressOf, EIdentifier(table.cName)))
			}
		]));
		emitLoad(statements, values, referencedValues, instruction, expression, temporaryNames, lineDirectives, functionId, false);
	}

	/**
		Rewrap one child-interface value as its declared parent interface.

		Interface values carry a concrete object pointer and an interface-specific
		table pointer. The object pointer is unchanged. The validated closed-world
		table map selects the parent table for that same concrete class, expressed
		as ordinary structural C conditionals instead of an unchecked pointer cast.
	**/
	function emitInterfaceUpcast(statements:Array<CStmt>, values:Map<String, CExpr>, referencedValues:Map<String, Bool>, instruction:HxcIRInstruction,
			valueId:String, sourceInterfaceInstanceId:String, targetInterfaceInstanceId:String, tables:Array<HxcIRInterfaceUpcastTable>,
			temporaryNames:Map<String, CIdentifier>, lineDirectives:Bool, functionId:String):Void {
		if (tables.length == 0)
			fail(("interface upcast `" + instruction.id + "` in `" + functionId + "` has no reachable table mapping"));
		final sourceLayout = requireInterfaceLayout(sourceInterfaceInstanceId);
		final targetLayout = requireInterfaceLayout(targetInterfaceInstanceId);
		final sourceValue = requireValue(values, valueId, functionId);
		final sourceTableValue = EMember(sourceValue, requireInterfaceTableMember(sourceLayout), false);

		function targetTableAddress(index:Int):CExpr {
			final pair = tables[index];
			final sourceTable = requireVirtualTable(pair.sourceTableId);
			final targetTable = requireVirtualTable(pair.targetTableId);
			if (sourceTable.layout.id != sourceLayout.id)
				fail(("interface upcast `" + instruction.id + "` in `" + functionId + "` selected a source table for another interface"));
			if (targetTable.layout.id != targetLayout.id)
				fail(("interface upcast `" + instruction.id + "` in `" + functionId + "` selected a target table for another interface"));
			if (sourceTable.classInstanceId != targetTable.classInstanceId)
				fail(("interface upcast `" + instruction.id + "` in `" + functionId + "` changed its concrete object class"));
			return EUnary(AddressOf, EIdentifier(targetTable.cName));
		}

		var selectedTable = targetTableAddress(tables.length - 1);
		var index = tables.length - 2;
		while (index >= 0) {
			final sourceTable = requireVirtualTable(tables[index].sourceTableId);
			// Resolve and check the target pair even though only its address is
			// needed in this branch. This keeps malformed IR from bypassing the
			// representation checks in the single-pass emitter.
			final targetAddress = targetTableAddress(index);
			selectedTable = EConditional(EBinary(Equal, sourceTableValue, EUnary(AddressOf, EIdentifier(sourceTable.cName))), targetAddress, selectedTable);
			index--;
		}

		final result = requireResult(instruction, functionId);
		final expression = ECompoundLiteral(cType(result.type), DName(null), IList([
			{
				designators: [DField(requireInterfaceObjectMember(targetLayout))],
				value: IExpr(EMember(sourceValue, requireInterfaceObjectMember(sourceLayout), false))
			},
			{
				designators: [DField(requireInterfaceTableMember(targetLayout))],
				value: IExpr(selectedTable)
			}
		]));
		emitLoad(statements, values, referencedValues, instruction, expression, temporaryNames, lineDirectives, functionId, false);
	}

	function emitAggregateProjection(statements:Array<CStmt>, values:Map<String, CExpr>, referencedValues:Map<String, Bool>, instruction:HxcIRInstruction,
			valueId:String, fieldName:String, fn:HxcIRFunction, temporaryNames:Map<String, CIdentifier>, lineDirectives:Bool, coalesce:Bool):Void {
		final instanceId = switch valueType(fn, valueId) {
			case IRTInstance(id): id;
			case _: return fail(("aggregate projection `" + instruction.id + "` in `" + fn.id + "` lost its validated instance value"));
		};
		final expression = EMember(requireValue(values, valueId, fn.id), requireDirectFieldName(instanceId, fieldName, instruction.id, fn.id), false);
		emitLoad(statements, values, referencedValues, instruction, expression, temporaryNames, lineDirectives, fn.id, coalesce);
	}

	function emitEnumConstruction(statements:Array<CStmt>, values:Map<String, CExpr>, referencedValues:Map<String, Bool>, instruction:HxcIRInstruction,
			instanceId:String, tagName:String, payload:Array<String>, temporaryNames:Map<String, CIdentifier>, lineDirectives:Bool, functionId:String,
			coalesce:Bool):Void {
		final discriminant = EIdentifier(requireEnumCaseDiscriminant(instanceId, tagName));
		final representation = requireEnumRepresentation(instanceId);
		final expression:CExpr = switch representation {
			case CBECNative:
				if (payload.length != 0)
					fail(("native enum construction `" + instruction.id + "` in `" + functionId + "` unexpectedly carries payload"));
				discriminant;
			case CBECTagged:
				final initializers:Array<CInitializerItem> = [
					{
						designators: [DField(requireEnumTagMember(instanceId))],
						value: IExpr(discriminant)
					}
				];
				final payloadNames = requireEnumPayloadNames(instanceId, tagName);
				if (payloadNames.length != payload.length) {
					fail(("tagged enum construction `" + instruction.id + "` in `" + functionId + "` lost its validated payload layout"));
				}
				for (index in 0...payload.length) {
					initializers.push({
						designators: [
							DField(requireEnumPayloadMember(instanceId)),
							DField(requireEnumCaseUnionMember(instanceId, tagName)),
							DField(requireEnumPayloadFieldName(instanceId, tagName, payloadNames[index]))
						],
						value: IExpr(requireValue(values, payload[index], functionId))
					});
				}
				ECompoundLiteral(cType(IRTInstance(instanceId)), DName(null), IList(initializers));
		};
		emitLoad(statements, values, referencedValues, instruction, expression, temporaryNames, lineDirectives, functionId, coalesce);
	}

	function emitEnumMatch(statements:Array<CStmt>, values:Map<String, CExpr>, referencedValues:Map<String, Bool>, instruction:HxcIRInstruction,
			valueId:String, tagName:String, fn:HxcIRFunction, temporaryNames:Map<String, CIdentifier>, lineDirectives:Bool, coalesce:Bool):Void {
		final instanceId = requireEnumInstanceId(valueType(fn, valueId), instruction.id, fn.id);
		final expression = EBinary(Equal, enumTagExpression(requireValue(values, valueId, fn.id), instanceId),
			EIdentifier(requireEnumCaseDiscriminant(instanceId, tagName)));
		emitLoad(statements, values, referencedValues, instruction, expression, temporaryNames, lineDirectives, fn.id, coalesce);
	}

	function emitEnumProjection(statements:Array<CStmt>, values:Map<String, CExpr>, referencedValues:Map<String, Bool>, instruction:HxcIRInstruction,
			valueId:String, tagName:String, payloadIndex:Int, fn:HxcIRFunction, temporaryNames:Map<String, CIdentifier>, boundsAbortName:Null<CIdentifier>,
			lineDirectives:Bool):Void {
		final instanceId = requireEnumInstanceId(valueType(fn, valueId), instruction.id, fn.id);
		if (requireEnumRepresentation(instanceId) != CBECTagged) {
			fail(("payload projection `" + instruction.id + "` in `" + fn.id + "` requires a tagged enum"));
		}
		final value = requireValue(values, valueId, fn.id);
		final discriminant = EIdentifier(requireEnumCaseDiscriminant(instanceId, tagName));
		addLineDirective(statements, instruction.source, lineDirectives);
		statements.push(SIf(EBinary(NotEqual, enumTagExpression(value, instanceId), discriminant),
			SExpr(ECall(EIdentifier(requireBoundsAbortName(boundsAbortName, instruction.id, fn.id)), [])), null));
		final payloadNames = requireEnumPayloadNames(instanceId, tagName);
		if (payloadIndex < 0 || payloadIndex >= payloadNames.length) {
			fail(("payload projection `" + instruction.id + "` in `" + fn.id + "` has invalid field index `" + payloadIndex + "`"));
		}
		final expression = EMember(EMember(EMember(value, requireEnumPayloadMember(instanceId), false), requireEnumCaseUnionMember(instanceId, tagName), false),
			requireEnumPayloadFieldName(instanceId, tagName, payloadNames[payloadIndex]), false);
		emitLoad(statements, values, referencedValues, instruction, expression, temporaryNames, lineDirectives, fn.id, false);
	}

	function emitDefaultInitialize(statements:Array<CStmt>, declared:Map<String, Bool>, referencedLocals:Map<String, Bool>, instruction:HxcIRInstruction,
			localId:String, from:HxcIRInitializationState, to:HxcIRInitializationState, fn:HxcIRFunction, localNames:Map<String, CIdentifier>,
			lineDirectives:Bool):Void {
		if (instruction.result != null || from == IRISUninitialized && declared.exists(localId) || from == IRISDestroyed && !declared.exists(localId)
			|| from != IRISUninitialized && from != IRISDestroyed || to != IRISInitializing && to != IRISInitialized) {
			fail(("default initializer `" + instruction.id + "` in `" + fn.id + "` has invalid declaration or lifetime state"));
		}
		final local = requireLocal(fn, localId);
		final isClass = switch local.type {
			case IRTInstance(instanceId) if (classTags.exists(instanceId)):
				true;
			case IRTInstance(instanceId)
				if (aggregateTags.exists(instanceId)
					|| interfaceLayoutsByInstance.exists(instanceId)
					|| enumsByInstance.exists(instanceId)
					&& requireEnumRepresentation(instanceId) == CBECTagged):
				false;
			case IRTDynamic: false;
			case _:
				return fail(("default initializer `"
					+ instruction.id
					+ "` in `"
					+ fn.id
					+ "` does not target direct record, tagged enum, interface, Dynamic, or concrete-class storage"));
		}
		if (from == IRISDestroyed && !isClass)
			return fail(("default initializer `" + instruction.id + "` in `" + fn.id + "` can only reset destroyed concrete-class storage"));
		final localName = requireLocalName(localNames, localId, fn.id);
		final declaration = typedDeclarator(local.type, DName(localName));
		addLineDirective(statements, instruction.source, lineDirectives);
		if (from == IRISUninitialized) {
			statements.push(SDecl({
				storage: [],
				alignments: [],
				type: declaration.type,
				declarator: declaration.declarator,
				initializer: IList([{designators: [], value: IExpr(EInt(CIntegerLiteral.decimal("0")))}]),
				attributes: []
			}));
			declared.set(localId, true);
		} else {
			statements.push(SExpr(EBinary(Assign, EIdentifier(localName),
				ECompoundLiteral(declaration.type, DName(null), IList([{designators: [], value: IExpr(EInt(CIntegerLiteral.decimal("0")))}])))));
		}
		if (!referencedLocals.exists(localId)) {
			statements.push(SExpr(ECast(new CType(TVoid), DName(null), EIdentifier(requireLocalName(localNames, localId, fn.id)))));
		}
	}

	function emitBindVirtualTable(statements:Array<CStmt>, instruction:HxcIRInstruction, place:HxcIRPlace, tableId:String, fn:HxcIRFunction,
			localNames:Map<String, CIdentifier>, globalNames:Map<String, CIdentifier>, spanLengthNames:Map<String, CIdentifier>, values:Map<String, CExpr>,
			lineDirectives:Bool):Void {
		if (instruction.result != null)
			fail(("virtual-table bind `" + instruction.id + "` in `" + fn.id + "` unexpectedly defines a value"));
		final table = requireVirtualTable(tableId);
		final instanceId = switch placeType(place, fn) {
			case IRTInstance(value): value;
			case _: return fail(("virtual-table bind `" + instruction.id + "` in `" + fn.id + "` does not target concrete object storage"));
		};
		if (instanceId != table.classInstanceId)
			fail(("virtual-table bind `"
				+ instruction.id
				+ "` in `"
				+ fn.id
				+ "` selected table `"
				+ tableId
				+ "` for the wrong concrete class"));
		final path = classBasePath(instanceId, table.layout.rootInstanceId, instruction.id, fn.id, true);
		var rootObject:CExpr = placeExpression(place, fn, localNames, globalNames, spanLengthNames, values);
		for (member in path)
			rootObject = EMember(rootObject, member, false);
		final header = EMember(rootObject, requireClassDispatchHeader(table.layout.rootInstanceId), false);
		addLineDirective(statements, instruction.source, lineDirectives);
		statements.push(SExpr(EBinary(Assign, header, EUnary(AddressOf, EIdentifier(table.cName)))));
	}

	function enumTagExpression(value:CExpr, instanceId:String):CExpr {
		return switch requireEnumRepresentation(instanceId) {
			case CBECNative: value;
			case CBECTagged: EMember(value, requireEnumTagMember(instanceId), false);
		};
	}

	function emitInitialize(statements:Array<CStmt>, values:Map<String, CExpr>, declared:Map<String, Bool>, referencedLocals:Map<String, Bool>,
			hoistedLocals:Map<String, Bool>, instruction:HxcIRInstruction, localId:String, valueId:String, fn:HxcIRFunction,
			localNames:Map<String, CIdentifier>, lineDirectives:Bool):Void {
		if (instruction.result != null) {
			fail(("initializer `" + instruction.id + "` in `" + fn.id + "` unexpectedly defines a value"));
		}
		if (declared.exists(localId)) {
			if (!hoistedLocals.exists(localId))
				fail(("local `" + localId + "` in `" + fn.id + "` is initialized more than once"));
			addLineDirective(statements, instruction.source, lineDirectives);
			statements.push(SExpr(EBinary(Assign, EIdentifier(requireLocalName(localNames, localId, fn.id)), requireValue(values, valueId, fn.id))));
			if (!referencedLocals.exists(localId))
				statements.push(ignoreExpression(EIdentifier(requireLocalName(localNames, localId, fn.id))));
			return;
		}
		final local = requireLocal(fn, localId);
		final declaration = typedDeclarator(local.type, DName(requireLocalName(localNames, localId, fn.id)));
		addLineDirective(statements, instruction.source, lineDirectives);
		statements.push(SDecl({
			storage: [],
			alignments: [],
			type: declaration.type,
			declarator: declaration.declarator,
			initializer: IExpr(requireValue(values, valueId, fn.id)),
			attributes: []
		}));
		declared.set(localId, true);
		if (!referencedLocals.exists(localId)) {
			statements.push(SExpr(ECast(new CType(TVoid), DName(null), EIdentifier(requireLocalName(localNames, localId, fn.id)))));
		}
	}

	/**
	 * Emit inert C storage for a proven direct-value join.
	 *
	 * HxcIR validation establishes that structured control flow assigns the
	 * carrier before its semantic value is read. Initializing the physical C
	 * bytes to zero does not initialize the HxcIR value: it prevents inactive
	 * tagged-union bytes and padding from remaining indeterminate when strict
	 * compilers inspect a later whole-value copy. Each admitted branch still
	 * supplies the actual Haxe value before the join.
	 */
	function emitUninitializedDeclaration(statements:Array<CStmt>, declared:Map<String, Bool>, referencedLocals:Map<String, Bool>,
			hoistedLocals:Map<String, Bool>, instruction:HxcIRInstruction, localId:String, fn:HxcIRFunction, localNames:Map<String, CIdentifier>,
			lineDirectives:Bool):Void {
		if (instruction.result != null || declared.exists(localId) && !hoistedLocals.exists(localId)) {
			fail(("uninitialized declaration `" + instruction.id + "` in `" + fn.id + "` has invalid declaration state"));
		}
		final local = requireLocal(fn, localId);
		final localName = requireLocalName(localNames, localId, fn.id);
		final declaration = typedDeclarator(local.type, DName(localName));
		addLineDirective(statements, instruction.source, lineDirectives);
		if (hoistedLocals.exists(localId)) {
			// A repeated abrupt tail already owns one function-level declaration;
			// each rendered copy restores the same inert zero state in place.
			// Use the abstract declarator so pointer-shaped carriers keep their `*`.
			final abstractDeclaration = typedDeclarator(local.type, DName(null));
			statements.push(SExpr(EBinary(Assign, EIdentifier(localName),
				ECompoundLiteral(abstractDeclaration.type, abstractDeclaration.declarator,
					IList([{designators: [], value: IExpr(EInt(CIntegerLiteral.decimal("0")))}])))));
			if (!referencedLocals.exists(localId))
				statements.push(ignoreExpression(EIdentifier(localName)));
			return;
		}
		statements.push(SDecl({
			storage: [],
			alignments: [],
			type: declaration.type,
			declarator: declaration.declarator,
			initializer: IList([{designators: [], value: IExpr(EInt(CIntegerLiteral.decimal("0")))}]),
			attributes: []
		}));
		declared.set(localId, true);
		if (!referencedLocals.exists(localId)) {
			statements.push(SExpr(ECast(new CType(TVoid), DName(null), EIdentifier(requireLocalName(localNames, localId, fn.id)))));
		}
	}

	/**
	 * Assign one selected managed value and acquire exactly one owner for the join.
	 *
	 * Moving a fresh value needs only the structural C assignment. Copying a
	 * borrowed value immediately calls the matching String/Array/Bytes runtime retain
	 * operation or a record/enum type-specific retain helper, so later branch
	 * cleanup cannot invalidate the joined payload.
	 */
	function emitManagedCarrierAcquisition(statements:Array<CStmt>, values:Map<String, CExpr>, instruction:HxcIRInstruction, place:HxcIRPlace, valueId:String,
			acquisition:HxcIRManagedCarrierAcquisition, fn:HxcIRFunction, localNames:Map<String, CIdentifier>, globalNames:Map<String, CIdentifier>,
			spanLengthNames:Map<String, CIdentifier>, boundsAbortName:Null<CIdentifier>, lineDirectives:Bool):Void {
		if (instruction.result != null)
			fail(("managed carrier acquisition `" + instruction.id + "` in `" + fn.id + "` unexpectedly defines a value"));
		final target = placeExpression(place, fn, localNames, globalNames, spanLengthNames, values);
		addLineDirective(statements, instruction.source, lineDirectives);
		statements.push(SExpr(EBinary(Assign, target, requireValue(values, valueId, fn.id))));
		switch acquisition {
			case IRMCAMoveFresh:
			case IRMCARetainBorrowed(IRIRuntime("string")):
				emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNStringRetain)), [target]), boundsAbortName, instruction.id,
					fn.id);
			case IRMCARetainBorrowed(IRIRuntime("array")):
				emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNArrayRetain)), [target]), boundsAbortName, instruction.id,
					fn.id);
			case IRMCARetainBorrowed(IRIRuntime("bytes")):
				emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNBytesRetain)), [target]), boundsAbortName, instruction.id,
					fn.id);
			case IRMCARetainBorrowed(IRIProgramLocal(implementationId)):
				final lifecycle = programLocalLifecycle(implementationId, instruction.id, fn.id);
				emitStatusAbort(statements, ECall(EIdentifier(lifecycle.retainName), [EUnary(AddressOf, target)]), boundsAbortName, instruction.id, fn.id);
			case IRMCARetainBorrowed(_):
				fail(("managed carrier acquisition `" + instruction.id + "` in `" + fn.id + "` has no program-local retain plan"));
		}
	}

	function emitFixedArrayInitialize(statements:Array<CStmt>, values:Map<String, CExpr>, declared:Map<String, Bool>, referencedLocals:Map<String, Bool>,
			instruction:HxcIRInstruction, localId:String, valueIds:Array<String>, fn:HxcIRFunction, localNames:Map<String, CIdentifier>,
			lineDirectives:Bool):Void {
		if (instruction.result != null || declared.exists(localId)) {
			fail(("fixed-array initializer `" + instruction.id + "` in `" + fn.id + "` has invalid declaration state"));
		}
		final local = requireLocal(fn, localId);
		final fixed = switch local.type {
			case IRTFixedArray(element, length, _): {element: element, length: length};
			case _: return fail(("fixed-array initializer `" + instruction.id + "` in `" + fn.id + "` targets a non-array local"));
		};
		if (valueIds.length != fixed.length) {
			fail(("fixed-array initializer `" + instruction.id + "` in `" + fn.id + "` lost its validated element count"));
		}
		final name = requireLocalName(localNames, localId, fn.id);
		addLineDirective(statements, instruction.source, lineDirectives);
		statements.push(SDecl({
			storage: [],
			alignments: [],
			type: cType(fixed.element),
			declarator: DArray(DName(name), ABFixed(EInt(CIntegerLiteral.decimal(Std.string(fixed.length)))), []),
			initializer: IList(valueIds.map(valueId -> {
				designators: [],
				value: IExpr(requireValue(values, valueId, fn.id))
			})),
			attributes: []
		}));
		declared.set(localId, true);
		if (!referencedLocals.exists(localId)) {
			statements.push(SExpr(ECast(new CType(TVoid), DName(null), EIdentifier(name))));
		}
	}

	function emitZeroFixedArrayInitialize(statements:Array<CStmt>, declared:Map<String, Bool>, referencedLocals:Map<String, Bool>,
			instruction:HxcIRInstruction, localId:String, fn:HxcIRFunction, localNames:Map<String, CIdentifier>, lineDirectives:Bool):Void {
		if (instruction.result != null || declared.exists(localId)) {
			fail(("zero fixed-array initializer `" + instruction.id + "` in `" + fn.id + "` has invalid declaration state"));
		}
		final local = requireLocal(fn, localId);
		final fixed = switch local.type {
			case IRTFixedArray(element, length, _): {element: element, length: length};
			case _: return fail(("zero fixed-array initializer `" + instruction.id + "` in `" + fn.id + "` targets a non-array local"));
		};
		switch HxcIRFixedArrayPolicy.zeroStorage(fixed.element, fixed.length) {
			case IRFASAutomatic(_, _):
			case _:
				return fail(("zero fixed-array initializer `"
					+ instruction.id
					+ "` in `"
					+ fn.id
					+ "` violates its validated automatic-storage policy"));
		}
		final name = requireLocalName(localNames, localId, fn.id);
		addLineDirective(statements, instruction.source, lineDirectives);
		statements.push(SDecl({
			storage: [],
			alignments: [],
			type: cType(fixed.element),
			declarator: DArray(DName(name), ABFixed(EInt(CIntegerLiteral.decimal(Std.string(fixed.length)))), []),
			initializer: IList([
				{
					designators: [],
					value: IExpr(EInt(CIntegerLiteral.decimal("0")))
				}
			]),
			attributes: []
		}));
		declared.set(localId, true);
		if (!referencedLocals.exists(localId)) {
			statements.push(SExpr(ECast(new CType(TVoid), DName(null), EIdentifier(name))));
		}
	}

	function emitSpanInitialize(statements:Array<CStmt>, values:Map<String, CExpr>, declared:Map<String, Bool>, referencedLocals:Map<String, Bool>,
			referencedSpanLengths:Map<String, Bool>, instruction:HxcIRInstruction, localId:String, sourceArray:HxcIRPlace, fn:HxcIRFunction,
			localNames:Map<String, CIdentifier>, spanLengthNames:Map<String, CIdentifier>, globalNames:Map<String, CIdentifier>, lineDirectives:Bool):Void {
		if (instruction.result != null || declared.exists(localId)) {
			fail(("span initializer `" + instruction.id + "` in `" + fn.id + "` has invalid declaration state"));
		}
		final local = requireLocal(fn, localId);
		final span = switch local.type {
			case IRTSpan(element, mutable): {element: element, mutable: mutable};
			case _: return fail(("span initializer `" + instruction.id + "` in `" + fn.id + "` targets a non-span local"));
		};
		final name = requireLocalName(localNames, localId, fn.id);
		final lengthName = requireSpanLengthName(spanLengthNames, localId, fn.id);
		final sourceExpression = placeExpression(sourceArray, fn, localNames, globalNames, spanLengthNames, values);
		final sourceLength = collectionLengthExpression(sourceArray, fn, localNames, globalNames, spanLengthNames);
		addLineDirective(statements, instruction.source, lineDirectives);
		statements.push(SDecl({
			storage: [],
			alignments: [],
			type: span.mutable ? cType(span.element) : constType(span.element),
			declarator: DPointer(DName(name), []),
			initializer: IExpr(sourceExpression),
			attributes: []
		}));
		statements.push(SDecl({
			storage: [],
			alignments: [],
			type: new CType(TSizeT),
			declarator: DName(lengthName),
			initializer: IExpr(sourceLength),
			attributes: []
		}));
		declared.set(localId, true);
		if (!referencedLocals.exists(localId)) {
			statements.push(SExpr(ECast(new CType(TVoid), DName(null), EIdentifier(name))));
		}
		if (!referencedSpanLengths.exists(localId)) {
			statements.push(SExpr(ECast(new CType(TVoid), DName(null), EIdentifier(lengthName))));
		}
	}

	function emitSpanValueInitialize(statements:Array<CStmt>, values:Map<String, CExpr>, spanValueLengths:Map<String, CExpr>, declared:Map<String, Bool>,
			referencedLocals:Map<String, Bool>, referencedSpanLengths:Map<String, Bool>, instruction:HxcIRInstruction, localId:String, valueId:String,
			fn:HxcIRFunction, localNames:Map<String, CIdentifier>, spanLengthNames:Map<String, CIdentifier>, lineDirectives:Bool):Void {
		if (instruction.result != null || declared.exists(localId)) {
			fail(("span value initializer `" + instruction.id + "` in `" + fn.id + "` has invalid declaration state"));
		}
		final local = requireLocal(fn, localId);
		final span = switch local.type {
			case IRTSpan(element, mutable): {element: element, mutable: mutable};
			case _: return fail(("span value initializer `" + instruction.id + "` in `" + fn.id + "` targets a non-span local"));
		};
		final name = requireLocalName(localNames, localId, fn.id);
		final lengthName = requireSpanLengthName(spanLengthNames, localId, fn.id);
		addLineDirective(statements, instruction.source, lineDirectives);
		statements.push(SDecl({
			storage: [],
			alignments: [],
			type: span.mutable ? cType(span.element) : constType(span.element),
			declarator: DPointer(DName(name), []),
			initializer: IExpr(requireValue(values, valueId, fn.id)),
			attributes: []
		}));
		statements.push(SDecl({
			storage: [],
			alignments: [],
			type: new CType(TSizeT),
			declarator: DName(lengthName),
			initializer: IExpr(requireSpanValueLength(spanValueLengths, valueId, fn.id)),
			attributes: []
		}));
		declared.set(localId, true);
		if (!referencedLocals.exists(localId)) {
			statements.push(SExpr(ECast(new CType(TVoid), DName(null), EIdentifier(name))));
		}
		if (!referencedSpanLengths.exists(localId)) {
			statements.push(SExpr(ECast(new CType(TVoid), DName(null), EIdentifier(lengthName))));
		}
	}

	function emitBoundsCheck(statements:Array<CStmt>, values:Map<String, CExpr>, instruction:HxcIRInstruction, collection:HxcIRPlace, indexValueId:String,
			fn:HxcIRFunction, localNames:Map<String, CIdentifier>, globalNames:Map<String, CIdentifier>, spanLengthNames:Map<String, CIdentifier>,
			boundsAbortName:Null<CIdentifier>, lineDirectives:Bool):Void {
		if (instruction.result != null) {
			fail(("bounds check `" + instruction.id + "` in `" + fn.id + "` unexpectedly defines a value"));
		}
		final abortName:CIdentifier = requireBoundsAbortName(boundsAbortName, instruction.id, fn.id);
		final index = requireValue(values, indexValueId, fn.id);
		final negative = EBinary(Less, index, EInt(CIntegerLiteral.decimal("0")));
		final outOfRange = EBinary(GreaterEqual, ECast(new CType(TSizeT), DName(null), index),
			collectionLengthExpression(collection, fn, localNames, globalNames, spanLengthNames));
		addLineDirective(statements, instruction.source, lineDirectives);
		statements.push(SIf(EBinary(LogicalOr, negative, outOfRange), SExpr(ECall(EIdentifier(abortName), [])), null));
	}

	function emitNullCheck(statements:Array<CStmt>, values:Map<String, CExpr>, instruction:HxcIRInstruction, valueId:String,
			boundsAbortName:Null<CIdentifier>, lineDirectives:Bool, fn:HxcIRFunction):Void {
		final functionId = fn.id;
		if (instruction.result != null)
			fail(("null check `" + instruction.id + "` in `" + functionId + "` unexpectedly defines a value"));
		final absent = switch valueType(fn, valueId) {
			case IRTNullable(_, IRNTagged):
				final optional = requireOptional(valueType(fn, valueId));
				EUnary(LogicalNot, EMember(requireValue(values, valueId, functionId), optional.presenceName, false));
			case IRTString | IRTManagedString:
				EBinary(Equal, EMember(requireValue(values, valueId, functionId), new CIdentifier("data"), false), ENull);
			case _: EBinary(Equal, requireValue(values, valueId, functionId), ENull);
		};
		addLineDirective(statements, instruction.source, lineDirectives);
		statements.push(SIf(absent, SExpr(ECall(EIdentifier(requireBoundsAbortName(boundsAbortName, instruction.id, functionId)), [])), null));
	}

	function classUpcastExpression(value:CExpr, sourceType:Null<HxcIRTypeRef>, targetType:HxcIRTypeRef, instructionId:String, functionId:String):CExpr {
		final source = switch sourceType {
			case IRTPointer(IRTInstance(instanceId), nullable): {instanceId: instanceId, nullable: nullable};
			case _: return fail('class upcast `$instructionId` in `$functionId` lost its source instance pointer');
		};
		final target = switch targetType {
			case IRTPointer(IRTInstance(instanceId), nullable): {instanceId: instanceId, nullable: nullable};
			case _: return fail('class upcast `$instructionId` in `$functionId` lost its target instance pointer');
		};
		if (source.nullable != target.nullable)
			return fail('class upcast `$instructionId` in `$functionId` changed pointer nullability');
		final path = classBasePath(source.instanceId, target.instanceId, instructionId, functionId, false);
		var projected:CExpr = value;
		for (index in 0...path.length)
			projected = EMember(projected, path[index], index == 0);
		final address = EUnary(AddressOf, projected);
		return source.nullable ? EConditional(EBinary(Equal, value, ENull), ENull, address) : address;
	}

	function emitTerminator(statements:Array<CStmt>, values:Map<String, CExpr>, terminator:HxcIRTerminator, labelNames:Map<String, CIdentifier>,
			fn:HxcIRFunction, boundsAbortName:Null<CIdentifier>, localNames:Map<String, CIdentifier>, globalNames:Map<String, CIdentifier>,
			spanLengthNames:Map<String, CIdentifier>, spanValueLengths:Map<String, CExpr>):Void {
		final functionId = fn.id;
		switch terminator.kind {
			case IRTReturn(valueId, cleanup):
				emitCleanupSteps(statements, cleanup, fn, values, localNames, globalNames, spanLengthNames, boundsAbortName);
				emitManagedRootFramePop(statements, fn, boundsAbortName);
				switch fn.failureConvention {
					case IRFCInfallible:
						if (fn.borrowedSpanReturn != null) {
							if (valueId == null)
								fail('borrowed-span function `$functionId` returned no value');
							statements.push(SExpr(EBinary(Assign,
								EUnary(Dereference, EIdentifier(requireSpanLengthName(spanLengthNames, returnedSpanLengthId(), functionId))),
								requireSpanValueLength(spanValueLengths, valueId, functionId))));
						}
						statements.push(SReturn(valueId == null ? null : requireValue(values, valueId, functionId)));
					case IRFCStatus(_):
						if (valueId != null || fn.returnType != IRTVoid)
							fail('status-returning function `$functionId` lost its Void semantic result');
						statements.push(SReturn(EBool(true)));
				}
			case IRTJump(edge):
				requirePlainEdge(edge, functionId);
				statements.push(SGoto(requireLabelName(labelNames, edge.targetBlockId, functionId)));
			case IRTBranch(conditionValueId, whenTrue, whenFalse):
				requirePlainEdge(whenTrue, functionId);
				requirePlainEdge(whenFalse, functionId);
				statements.push(SIf(requireValue(values, conditionValueId, functionId),
					SGoto(requireLabelName(labelNames, whenTrue.targetBlockId, functionId)),
					SGoto(requireLabelName(labelNames, whenFalse.targetBlockId, functionId))));
			case IRTSwitch(valueId, cases, defaultEdge):
				final emittedCases:Array<CCase> = [];
				for (item in cases) {
					requirePlainEdge(item.edge, functionId);
					emittedCases.push({
						values: [constantExpression(item.value)],
						isDefault: false,
						body: [SGoto(requireLabelName(labelNames, item.edge.targetBlockId, functionId))]
					});
				}
				requirePlainEdge(defaultEdge, functionId);
				emittedCases.push({
					values: [],
					isDefault: true,
					body: [SGoto(requireLabelName(labelNames, defaultEdge.targetBlockId, functionId))]
				});
				statements.push(SSwitch(requireValue(values, valueId, functionId), emittedCases));
			case IRTTagSwitch(valueId, cases, defaultEdge):
				final instanceId = requireEnumInstanceId(valueType(fn, valueId), "terminator", functionId);
				final emittedCases:Array<CCase> = [];
				for (item in cases) {
					requirePlainEdge(item.edge, functionId);
					emittedCases.push({
						values: [EIdentifier(requireEnumCaseDiscriminant(instanceId, item.tagName))],
						isDefault: false,
						body: [SGoto(requireLabelName(labelNames, item.edge.targetBlockId, functionId))]
					});
				}
				if (defaultEdge != null) {
					requirePlainEdge(defaultEdge, functionId);
					emittedCases.push({
						values: [],
						isDefault: true,
						body: [SGoto(requireLabelName(labelNames, defaultEdge.targetBlockId, functionId))]
					});
				} else {
					emittedCases.push({
						values: [],
						isDefault: true,
						body: [
							SExpr(ECall(EIdentifier(requireBoundsAbortName(boundsAbortName, "exhaustive-tag-switch", functionId)), []))
						]
					});
				}
				statements.push(SSwitch(enumTagExpression(requireValue(values, valueId, functionId), instanceId), emittedCases));
			case IRTThrow(valueId, failure):
				if (failure.target == IRFTUnwind) {
					emitStatusAbort(statements,
						ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNExceptionRaise)), [EUnary(AddressOf, requireValue(values, valueId, functionId))]),
						boundsAbortName, "exception-raise", functionId);
					statements.push(SExpr(ECall(EIdentifier(requireBoundsAbortName(boundsAbortName, "exception-raise-returned", functionId)), [])));
					return;
				}
				statements.push(SExpr(ECast(new CType(TVoid), DName(null), requireValue(values, valueId, functionId))));
				emitCleanupSteps(statements, failure.cleanup, fn, values, localNames, globalNames, spanLengthNames, boundsAbortName);
				switch failure.target {
					case IRFTBlock(_):
					case _: emitManagedRootFramePop(statements, fn, boundsAbortName);
				}
				switch failure.target {
					case IRFTBlock(blockId):
						statements.push(SGoto(requireLabelName(labelNames, blockId, functionId)));
					case _:
						emitFailureTarget(statements, failure, fn, boundsAbortName, "throw");
				}
			case IRTUnreachable:
				statements.push(SExpr(ECall(EIdentifier(requireBoundsAbortName(boundsAbortName, "unreachable", functionId)), [])));
		}
	}

	function validateConstructionCleanupRegions(fn:HxcIRFunction):Void {
		for (region in fn.cleanupRegions) {
			if (region.id != "cleanup.construction" || region.parentId != null)
				fail(("function `" + fn.id + "` has a cleanup region outside direct stack construction"));
			for (action in region.actions) {
				if (action.idempotence != IRCExactlyOnce)
					fail(("construction cleanup `" + action.id + "` in `" + fn.id + "` must execute exactly once"));
				switch action.kind {
					case IRCADestroy(IRPLocal(localId), from, IRISDestroyed):
						if (from != IRISInitializing && from != IRISInitialized)
							fail(("construction cleanup `" + action.id + "` in `" + fn.id + "` has an invalid source state"));
						switch requireLocal(fn, localId).type {
							case IRTInstance(instanceId) if (classTags.exists(instanceId)):
							case _:
								fail(("construction cleanup `" + action.id + "` in `" + fn.id + "` does not own direct class storage"));
						}
					case IRCARelease(place, IRIRuntime("array")):
						switch placeType(place, fn) {
							case IRTInstance(instanceId) if (arrayElementTypes.exists(instanceId)):
							case _:
								fail(("Array cleanup `" + action.id + "` in `" + fn.id + "` does not own a managed Array place"));
						}
					case IRCARelease(place, IRIRuntime("string-map")):
						switch placeType(place, fn) {
							case IRTInstance(instanceId) if (stringMapValueTypes.exists(instanceId)):
							case _:
								fail(("StringMap cleanup `" + action.id + "` in `" + fn.id + "` does not own a managed StringMap place"));
						}
					case IRCARelease(place, IRIRuntime("iterator")):
						switch placeType(place, fn) {
							case IRTInstance(instanceId) if (iteratorElementTypes.exists(instanceId)):
							case _:
								fail(("Iterator cleanup `" + action.id + "` in `" + fn.id + "` does not own a managed Iterator place"));
						}
					case IRCARelease(place, IRIRuntime("int-map")):
						switch placeType(place, fn) {
							case IRTInstance(instanceId) if (intMapInstanceIds.exists(instanceId)):
							case _:
								fail(("IntMap cleanup `" + action.id + "` in `" + fn.id + "` does not own a managed IntMap place"));
						}
					case IRCARelease(place, IRIRuntime("bytes")):
						switch placeType(place, fn) {
							case IRTInstance(instanceId) if (bytesInstanceIds.exists(instanceId)):
							case _:
								fail(("Bytes cleanup `" + action.id + "` in `" + fn.id + "` does not own a managed Bytes place"));
						}
					case IRCARelease(place, IRIRuntime("string")):
						if (placeType(place, fn) != IRTManagedString)
							fail(("String cleanup `" + action.id + "` in `" + fn.id + "` does not own a managed String place"));
					case IRCARelease(place, IRIProgramLocal(implementationId)):
						final cleanup = arrayElementCleanups.get(implementationId);
						final enumLifecycle = enumArrayLifecycles.get(implementationId);
						final aggregateLifecycle = aggregateLifecycles.get(implementationId);
						final optionalLifecycle = optionalLifecycles.get(implementationId);
						final actualType = placeType(place, fn);
						if (cleanup != null) {
							if (actualType == null || typeKey(actualType) != typeKey(cleanup.elementType))
								fail(("managed Array element cleanup `" + action.id + "` in `" + fn.id + "` does not own the planned element type"));
						} else if (enumLifecycle != null) {
							if (actualType == null || typeKey(actualType) != typeKey(IRTInstance(enumLifecycle.instanceId)))
								fail(("managed enum cleanup `" + action.id + "` in `" + fn.id + "` does not own the planned enum type"));
						} else if (aggregateLifecycle != null) {
							if (actualType == null || typeKey(actualType) != typeKey(IRTInstance(aggregateLifecycle.instanceId)))
								fail(("managed aggregate cleanup `" + action.id + "` in `" + fn.id + "` does not own the planned record type"));
						} else if (optionalLifecycle != null) {
							if (actualType == null || typeKey(actualType) != typeKey(optionalLifecycle.type))
								fail(("managed optional cleanup `" + action.id + "` in `" + fn.id + "` does not own the planned optional type"));
						} else {
							fail(("program-local cleanup `" + action.id + "` in `" + fn.id + "` names unknown plan `" + implementationId + "`"));
						}
					case _:
						fail(("construction cleanup `" + action.id + "` in `" + fn.id + "` is outside the direct stack-object subset"));
				}
			}
		}
	}

	function emitCleanupSteps(statements:Array<CStmt>, steps:Array<HxcIRCleanupStep>, fn:HxcIRFunction, values:Map<String, CExpr>,
			localNames:Map<String, CIdentifier>, globalNames:Map<String, CIdentifier>, spanLengthNames:Map<String, CIdentifier>,
			boundsAbortName:Null<CIdentifier>):Void {
		for (step in steps) {
			final action = requireCleanupAction(fn, step);
			// The exception runtime still points at a registered owner, so it must
			// release the owner itself. A plain release would leave that pointer.
			final registered = registeredExceptionCleanup(fn, action.id);
			if (registered != null) {
				emitRegisteredCleanupRun(statements, registered, fn, localNames, boundsAbortName, action.id);
				continue;
			}
			switch action.kind {
				case IRCADestroy(IRPLocal(_), IRISInitializing | IRISInitialized, IRISDestroyed):
					// Direct class storage currently contains only borrowed/direct fields, so
					// destruction is a proven no-op. The ordered HxcIR edge remains authoritative.
				case IRCARelease(place, IRIRuntime("array")):
					emitStatusAbort(statements,
						ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNArrayRelease)),
							[placeExpression(place, fn, localNames, globalNames, spanLengthNames, values)]),
						boundsAbortName, action.id, fn.id);
				case IRCARelease(place, IRIRuntime("string-map")):
					emitStatusAbort(statements,
						ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNStringMapRelease)),
							[placeExpression(place, fn, localNames, globalNames, spanLengthNames, values)]),
						boundsAbortName, action.id, fn.id);
				case IRCARelease(place, IRIRuntime("iterator")):
					emitStatusAbort(statements,
						ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNIteratorRelease)),
							[placeExpression(place, fn, localNames, globalNames, spanLengthNames, values)]),
						boundsAbortName, action.id, fn.id);
				case IRCARelease(place, IRIRuntime("int-map")):
					emitStatusAbort(statements,
						ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNIntMapRelease)),
							[placeExpression(place, fn, localNames, globalNames, spanLengthNames, values)]),
						boundsAbortName, action.id, fn.id);
				case IRCARelease(place, IRIRuntime("bytes")):
					emitStatusAbort(statements,
						ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNBytesRelease)),
							[placeExpression(place, fn, localNames, globalNames, spanLengthNames, values)]),
						boundsAbortName, action.id, fn.id);
				case IRCARelease(place, IRIRuntime("string")):
					emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNStringRelease)), [
						EUnary(AddressOf, placeExpression(place, fn, localNames, globalNames, spanLengthNames, values))
					]), boundsAbortName, action.id, fn.id);
				case IRCARelease(place, IRIProgramLocal(implementationId)):
					final cleanup = arrayElementCleanups.get(implementationId);
					if (cleanup != null) {
						statements.push(SExpr(ECall(EIdentifier(cleanup.destroyName), [
							ENull,
							EUnary(AddressOf, placeExpression(place, fn, localNames, globalNames, spanLengthNames, values))
						])));
					} else {
						final lifecycle = programLocalLifecycle(implementationId, action.id, fn.id);
						statements.push(SExpr(ECall(EIdentifier(lifecycle.destroyName), [
							EUnary(AddressOf, placeExpression(place, fn, localNames, globalNames, spanLengthNames, values))
						])));
					}
				case _:
					fail(("cleanup `" + step.regionId + "." + step.actionId + "` in `" + fn.id + "` is not directly emittable"));
			}
		}
	}

	function emitFailureTarget(statements:Array<CStmt>, failure:HxcIRFailureEdge, fn:HxcIRFunction, boundsAbortName:Null<CIdentifier>, owner:String):Void {
		switch failure.target {
			case IRFTPropagate:
				switch fn.failureConvention {
					case IRFCStatus(kind) if (kind == failure.kind): statements.push(SReturn(EBool(false)));
					case _: fail(("" + owner + " in `" + fn.id + "` cannot propagate without a matching status convention"));
				}
			case IRFTAbort:
				statements.push(SExpr(ECall(EIdentifier(requireBoundsAbortName(boundsAbortName, owner, fn.id)), [])));
			case IRFTUnwind:
				fail(("" + owner + " in `" + fn.id + "` requires contained exception emission"));
			case IRFTBlock(blockId):
				fail(("" + owner + " in `" + fn.id + "` has unsupported failure continuation block `" + blockId + "`"));
		}
	}

	static function requireCleanupAction(fn:HxcIRFunction, step:HxcIRCleanupStep):HxcIRCleanupAction {
		for (region in fn.cleanupRegions) {
			if (region.id == step.regionId) {
				for (action in region.actions) {
					if (action.id == step.actionId)
						return action;
				}
			}
		}
		throw new CBodyEmissionError(("function `" + fn.id + "` cannot resolve cleanup `" + step.regionId + "." + step.actionId + "`"));
	}

	static function requirePlainEdge(edge:HxcIRBlockEdge, functionId:String):Void {
		if (edge.arguments.length != 0 || edge.cleanup.length != 0) {
			fail('function `$functionId` requires block arguments or cleanup outside the sequenced direct-value subset');
		}
	}

	function placeExpression(place:HxcIRPlace, fn:HxcIRFunction, localNames:Map<String, CIdentifier>, globalNames:Map<String, CIdentifier>,
			spanLengthNames:Map<String, CIdentifier>, ?values:Map<String, CExpr>):CExpr {
		return switch place {
			case IRPLocal(localId): EIdentifier(requireLocalName(localNames, localId, fn.id));
			case IRPGlobal(globalId): EIdentifier(requireGlobalName(globalNames, globalId, fn.id));
			case IRPDereference(pointerValueId):
				if (values == null) {
					return fail(("function `" + fn.id + "` attempted to emit unresolved pointer value `" + pointerValueId + "`"));
				}
				EUnary(Dereference, requireValue(values, pointerValueId, fn.id));
			case IRPField(base, fieldName):
				final instanceId = switch placeType(base, fn) {
					case IRTInstance(id): id;
					case _: return fail(("function `" + fn.id + "` lost the aggregate/class type of field place `" + fieldName + "`"));
				};
				final baseExpression = placeExpression(base, fn, localNames, globalNames, spanLengthNames, values);
				if (aggregateTags.exists(instanceId) || imports.typeByInstance(instanceId) != null) {
					EMember(baseExpression, requireDirectFieldName(instanceId, fieldName, "place", fn.id), false);
				} else {
					classFieldExpression(baseExpression, instanceId, fieldName, "place", fn.id);
				}
			case IRPIndex(base, indexValueId):
				if (values == null) {
					return fail(("function `" + fn.id + "` attempted to emit unresolved collection index `" + indexValueId + "`"));
				}
				final indexExpression = ECast(new CType(TSizeT), DName(null), requireValue(values, indexValueId, fn.id));
				EIndex(placeExpression(base, fn, localNames, globalNames, spanLengthNames, values), indexExpression);
		};
	}

	function collectionLengthExpression(place:HxcIRPlace, fn:HxcIRFunction, localNames:Map<String, CIdentifier>, globalNames:Map<String, CIdentifier>,
			spanLengthNames:Map<String, CIdentifier>):CExpr {
		return switch place {
			case IRPLocal(localId):
				final local = requireLocal(fn, localId);
				switch local.type {
					case IRTFixedArray(_, _, _):
						final array = EIdentifier(requireLocalName(localNames, localId, fn.id));
						EBinary(Divide, EUnary(SizeOfExpr, array), EUnary(SizeOfExpr, EIndex(array, EInt(CIntegerLiteral.decimal("0")))));
					case IRTSpan(_, _): EIdentifier(requireSpanLengthName(spanLengthNames, localId, fn.id));
					case _: fail(("function `" + fn.id + "` requested a length for non-collection local `" + localId + "`"));
				}
			case IRPGlobal(globalId):
				fail(("function `" + fn.id + "` does not yet admit fixed-array/span global `" + globalId + "`"));
			case _:
				switch placeType(place, fn) {
					case IRTFixedArray(_, length, _): EInt(CIntegerLiteral.decimal(Std.string(length)));
					case _: fail(("function `" + fn.id + "` requested a collection length from a non-array field place"));
				}
		};
	}

	function constType(type:HxcIRTypeRef):CType {
		final base = cType(type);
		final qualifiers = base.qualifiers.copy();
		qualifiers.push(QConst);
		return new CType(base.spec, qualifiers);
	}

	function recordPureResult(statements:Array<CStmt>, values:Map<String, CExpr>, referencedValues:Map<String, Bool>, instruction:HxcIRInstruction,
			result:HxcIRResult, expression:CExpr, lineDirectives:Bool, functionId:String):Void {
		values.set(result.id, expression);
		if (!referencedValues.exists(result.id)) {
			addLineDirective(statements, instruction.source, lineDirectives);
			statements.push(SExpr(ECast(new CType(TVoid), DName(null), requireValue(values, result.id, functionId))));
		}
	}

	static function operationExpression(operationId:String, implementation:HxcIRImplementation, operands:Array<CExpr>, helperNames:Map<String, CIdentifier>,
			instructionId:String, functionId:String):CExpr {
		return switch implementation {
			case IRIStatic:
				staticOperationExpression(operationId, operands, instructionId, functionId);
			case IRIProgramLocal(helperId):
				helperCall(helperId, operands, helperNames, instructionId, functionId);
			case IRIRuntime(featureId):
				fail('primitive operation `$instructionId` in `$functionId` unexpectedly selected runtime feature `$featureId`');
		};
	}

	static function staticOperationExpression(operationId:String, operands:Array<CExpr>, instructionId:String, functionId:String):CExpr {
		if (operands.length == 1) {
			final value = operands[0];
			return switch operationId {
				case "haxe.u32.negate": widenedUInt32Binary(Subtract, uint32Constant("0"), value);
				case "haxe.u32.bit-not": castUInt32(EUnary(BitwiseNot, castUInt64(castUInt32(value))));
				case "haxe.f64.negate": EUnary(Minus, value);
				case "haxe.bool.not": EUnary(LogicalNot, value);
				case _: fail('unary instruction `$instructionId` in `$functionId` has unsupported direct operation `$operationId`');
			};
		}
		if (operands.length != 2) {
			return fail(("primitive instruction `"
				+ instructionId
				+ "` in `"
				+ functionId
				+ "` has invalid operand count `"
				+ operands.length
				+ "`"));
		}
		final left = operands[0];
		final right = operands[1];
		return switch operationId {
			case "hxc.size.add-one.span-index-proven": EBinary(Add, left, right);
			case "hxc.size.less.span-index": EBinary(Less, left, right);
			case "haxe.i32.divide.positive-constant" | "haxe.f64.divide": EBinary(Divide, left, right);
			case "haxe.u32.add": widenedUInt32Binary(Add, left, right);
			case "haxe.u32.subtract": widenedUInt32Binary(Subtract, left, right);
			case "haxe.u32.multiply": widenedUInt32Binary(Multiply, left, right);
			case "haxe.f64.add": EBinary(Add, left, right);
			case "haxe.f64.subtract": EBinary(Subtract, left, right);
			case "haxe.f64.multiply": EBinary(Multiply, left, right);
			case "haxe.u32.shift-left.masked": widenedUInt32Shift(ShiftLeft, left, right);
			case "haxe.u32.shift-right.masked" | "haxe.u32.unsigned-shift-right.masked": widenedUInt32Shift(ShiftRight, left, right);
			case "haxe.u32.bit-and": widenedUInt32Binary(BitAnd, left, right);
			case "haxe.u32.bit-or": widenedUInt32Binary(BitOr, left, right);
			case "haxe.u32.bit-xor": widenedUInt32Binary(BitXor, left, right);
			case "haxe.bool.equal" | "haxe.i32.equal" | "haxe.u32.equal" | "haxe.f64.equal" | "haxe.enum-tag.equal": EBinary(Equal, left, right);
			case "haxe.c-integer.equal": EBinary(Equal, left, right);
			case "haxe.c-import-enum.equal": EBinary(Equal, left, right);
			case "haxe.class-reference.equal" | "haxe.array-reference.equal" | "haxe.string-map-reference.equal": EBinary(Equal, left, right);
			case "haxe.bool.not-equal" | "haxe.i32.not-equal" | "haxe.u32.not-equal" | "haxe.f64.not-equal" | "haxe.enum-tag.not-equal":
				EBinary(NotEqual, left, right);
			case "haxe.c-integer.not-equal": EBinary(NotEqual, left, right);
			case "haxe.c-import-enum.not-equal": EBinary(NotEqual, left, right);
			case "haxe.class-reference.not-equal" | "haxe.array-reference.not-equal" | "haxe.string-map-reference.not-equal":
				EBinary(NotEqual, left, right);
			case "haxe.string.equal": stringViewEqualExpression(left, right, false, false);
			case "haxe.string.equal.left-non-null": stringViewEqualExpression(left, right, true, false);
			case "haxe.string.equal.right-non-null": stringViewEqualExpression(left, right, false, true);
			case "haxe.string.equal.non-null": stringViewEqualExpression(left, right, true, true);
			case "haxe.string.not-equal": EUnary(LogicalNot, stringViewEqualExpression(left, right, false, false));
			case "haxe.string.not-equal.left-non-null": EUnary(LogicalNot, stringViewEqualExpression(left, right, true, false));
			case "haxe.string.not-equal.right-non-null": EUnary(LogicalNot, stringViewEqualExpression(left, right, false, true));
			case "haxe.string.not-equal.non-null": EUnary(LogicalNot, stringViewEqualExpression(left, right, true, true));
			case "haxe.i32.less" | "haxe.u32.less" | "haxe.f64.less": EBinary(Less, left, right);
			case "haxe.c-integer.less": EBinary(Less, left, right);
			case "haxe.i32.less-equal" | "haxe.u32.less-equal" | "haxe.f64.less-equal": EBinary(LessEqual, left, right);
			case "haxe.c-integer.less-equal": EBinary(LessEqual, left, right);
			case "haxe.i32.greater" | "haxe.u32.greater" | "haxe.f64.greater": EBinary(Greater, left, right);
			case "haxe.c-integer.greater": EBinary(Greater, left, right);
			case "haxe.i32.greater-equal" | "haxe.u32.greater-equal" | "haxe.f64.greater-equal": EBinary(GreaterEqual, left, right);
			case "haxe.c-integer.greater-equal": EBinary(GreaterEqual, left, right);
			case "haxe.c-integer.bit-and": EBinary(BitAnd, left, right);
			case "haxe.c-integer.bit-or": EBinary(BitOr, left, right);
			case "haxe.c-integer.bit-xor": EBinary(BitXor, left, right);
			case _: fail('binary instruction `$instructionId` in `$functionId` has unsupported direct operation `$operationId`');
		};
	}

	/**
		Compare Haxe String contents without allocating or comparing data pointers.

		A null data pointer is Haxe `null`, while every real String--including the
		empty String--has a non-null byte address. Two nulls compare equal; exactly
		one null compares unequal. Non-null values compare by canonical UTF-8 bytes,
		and zero-length values avoid calling `memcmp`.
	**/
	static function stringViewEqualExpression(left:CExpr, right:CExpr, leftKnownNonNull:Bool, rightKnownNonNull:Bool):CExpr {
		final data = new CIdentifier("data");
		final byteLength = new CIdentifier("byte_length");
		final leftData = EMember(left, data, false);
		final rightData = EMember(right, data, false);
		final leftIsNull = EBinary(Equal, leftData, ENull);
		final rightIsNull = EBinary(Equal, rightData, ENull);
		final leftIsNotNull = EBinary(NotEqual, leftData, ENull);
		final rightIsNotNull = EBinary(NotEqual, rightData, ENull);
		final leftLength = EMember(left, byteLength, false);
		final rightLength = EMember(right, byteLength, false);
		final sameLength = EBinary(Equal, leftLength, rightLength);
		final empty = EBinary(Equal, leftLength, EInt(CIntegerLiteral.decimal("0")));
		final sameBytes = EBinary(Equal, ECall(EIdentifier(new CIdentifier("memcmp")), [leftData, rightData, leftLength]), EInt(CIntegerLiteral.decimal("0")));
		final bothNonNullEqual = EBinary(LogicalAnd, sameLength, EBinary(LogicalOr, empty, sameBytes));
		if (leftKnownNonNull && rightKnownNonNull)
			return bothNonNullEqual;
		if (leftKnownNonNull)
			return EBinary(LogicalAnd, rightIsNotNull, bothNonNullEqual);
		if (rightKnownNonNull)
			return EBinary(LogicalAnd, leftIsNotNull, bothNonNullEqual);
		return EConditional(EBinary(LogicalOr, leftIsNull, rightIsNull), EBinary(Equal, leftData, rightData), bothNonNullEqual);
	}

	/**
		Keep UInt operations direct while defeating C integer promotions on targets
		where every uint32_t value is representable by a wider signed int.
	 */
	static function widenedUInt32Binary(operation:CBinaryOp, left:CExpr, right:CExpr):CExpr
		return castUInt32(EBinary(operation, castUInt64(castUInt32(left)), castUInt64(castUInt32(right))));

	static function widenedUInt32Shift(operation:CBinaryOp, value:CExpr, count:CExpr):CExpr
		return castUInt32(EBinary(operation, castUInt64(castUInt32(value)), maskedShiftCount(count)));

	static function maskedShiftCount(value:CExpr):CExpr
		return EBinary(BitAnd, castUInt32(value), uint32Constant("31"));

	static function castUInt32(value:CExpr):CExpr
		return ECast(new CType(TInt(32, false)), DName(null), value);

	static function castUInt64(value:CExpr):CExpr
		return ECast(new CType(TInt(64, false)), DName(null), value);

	static function uint32Constant(value:String):CExpr
		return castUInt32(EInt(CIntegerLiteral.decimal(value)));

	static function helperCall(helperId:String, operands:Array<CExpr>, helperNames:Map<String, CIdentifier>, instructionId:String, functionId:String):CExpr {
		final name = helperNames.get(helperId);
		if (name == null) {
			return fail('primitive instruction `$instructionId` in `$functionId` has no selected helper `$helperId`');
		}
		return ECall(EIdentifier(name), operands);
	}

	public function cType(type:HxcIRTypeRef):CType {
		switch type {
			case IRTInstance(instanceId):
				final node = collectorEnumNodes.get(instanceId);
				if (node != null)
					return new CType(TStruct(node.valueTag));
			case _:
		}
		return switch type {
			case IRTVoid: new CType(TVoid);
			case IRTBool: new CType(TBool);
			case IRTInt(width, signed): new CType(TInt(width, signed));
			case IRTAbiInteger(IRAKSize): new CType(TSizeT);
			case IRTAbiInteger(IRAKPtrDiff): new CType(TNamed(new CIdentifier("ptrdiff_t")));
			case IRTAbiInteger(IRAKIntPtr): new CType(TNamed(new CIdentifier("intptr_t")));
			case IRTAbiInteger(IRAKUIntPtr): new CType(TNamed(new CIdentifier("uintptr_t")));
			case IRTFloat(32): new CType(TFloat);
			case IRTFloat(64): new CType(TDouble);
			case IRTAtomic(element):
				final atomicElement = typedDeclarator(element, DName(null));
				new CType(TAtomic(atomicElement.type, atomicElement.declarator));
			case IRTString | IRTManagedString: new CType(TNamed(CBodyRuntimeNames.identifier(CBRNStringType)));
			case IRTDynamic: new CType(TNamed(CBodyRuntimeNames.identifier(CBRNDynamicValueType)));
			case IRTNullable(_, IRNTagged): new CType(TStruct(requireOptional(type).cTag));
			case IRTInstance(instanceId):
				if (arrayElementTypes.exists(instanceId))
					throw new CBodyEmissionError('managed Array instance `$instanceId` requires pointer declarator context');
				if (iteratorElementTypes.exists(instanceId))
					throw new CBodyEmissionError('managed Iterator instance `$instanceId` requires pointer declarator context');
				if (intMapInstanceIds.exists(instanceId))
					throw new CBodyEmissionError('managed IntMap instance `$instanceId` requires pointer declarator context');
				if (stringMapValueTypes.exists(instanceId))
					throw new CBodyEmissionError('managed StringMap instance `$instanceId` requires pointer declarator context');
				if (typedMapsByInstance.exists(instanceId))
					throw new CBodyEmissionError('collector-managed typed map instance `$instanceId` requires pointer declarator context');
				if (bytesInstanceIds.exists(instanceId))
					throw new CBodyEmissionError('managed Bytes instance `$instanceId` requires pointer declarator context');
				final imported = imports.typeByInstance(instanceId);
				if (imported != null) {
					switch imported.prepared.kind {
						case CITStruct: new CType(TStruct(imported.cName));
						case CITEnum: new CType(TNamed(imported.cName));
						case CITTypedef: new CType(TNamed(imported.cName));
					}
				} else {
					final interfaceLayout = interfaceLayoutsByInstance.get(instanceId);
					if (interfaceLayout != null) {
						final valueTag = interfaceLayout.cValueTag;
						if (valueTag == null)
							throw new CBodyEmissionError('interface instance `$instanceId` lost its finalized value tag');
						new CType(TStruct(valueTag));
					} else {
						final aggregateTag = aggregateTags.get(instanceId);
						if (aggregateTag != null) {
							new CType(TStruct(aggregateTag));
						} else {
							final classTag = classTags.get(instanceId);
							if (classTag != null) {
								new CType(TStruct(classTag));
							} else {
								switch requireEnumRepresentation(instanceId) {
									case CBECNative: new CType(TEnum(requireEnumValueTag(instanceId)));
									case CBECTagged: new CType(TStruct(requireEnumValueTag(instanceId)));
								}
							}
						}
					}
				}
			case _:
				throw new CBodyEmissionError(("HxcIR type `" + (typeKey(type)) + "` is outside the admitted direct-value C body subset"));
		};
	}

	public function typedDeclarator(type:HxcIRTypeRef, inner:CDeclarator):CTypedDeclarator {
		return switch type {
			case IRTAtomic(element):
				final atomicElement = typedDeclarator(element, DName(null));
				{type: new CType(TAtomic(atomicElement.type, atomicElement.declarator)), declarator: inner};
			case IRTInstance(instanceId) if (arrayElementTypes.exists(instanceId)):
				{type: new CType(TStruct(new CIdentifier("hxc_array_ref"))), declarator: DPointer(inner, [])};
			case IRTInstance(instanceId) if (iteratorElementTypes.exists(instanceId)):
				{type: new CType(TStruct(new CIdentifier("hxc_iterator_ref"))), declarator: DPointer(inner, [])};
			case IRTInstance(instanceId) if (intMapInstanceIds.exists(instanceId)):
				{type: new CType(TStruct(new CIdentifier("hxc_int_bool_map_ref"))), declarator: DPointer(inner, [])};
			case IRTInstance(instanceId) if (stringMapValueTypes.exists(instanceId)):
				{type: new CType(TStruct(new CIdentifier("hxc_string_map_ref"))), declarator: DPointer(inner, [])};
			case IRTInstance(instanceId) if (typedMapsByInstance.exists(instanceId)):
				{type: new CType(TStruct(new CIdentifier("hxc_typed_map_ref"))), declarator: DPointer(inner, [])};
			case IRTInstance(instanceId) if (bytesInstanceIds.exists(instanceId)):
				{type: new CType(TStruct(new CIdentifier("hxc_bytes_ref"))), declarator: DPointer(inner, [])};
			case IRTCString:
				{type: new CType(TChar(null), [QConst]), declarator: DPointer(inner, [])};
			case IRTCallScopedCString:
				{type: new CType(TChar(null), [QConst]), declarator: DPointer(inner, [])};
			case IRTMutableCStringBuffer:
				{type: new CType(TChar(null)), declarator: DPointer(inner, [])};
			case IRTSpan(element, mutable):
				final nested:CTypedDeclarator = {
					type: mutable ? cType(element) : constType(element),
					declarator: DPointer(inner, [])
				};
				nested;
			case IRTFunction(parameters, result):
				final cParameters:Array<CParam> = [];
				for (parameter in parameters) {
					final value = typedDeclarator(parameter, DName(null));
					cParameters.push({type: value.type, declarator: value.declarator, attributes: []});
				}
				// C requires parentheses around `*name` before the function suffix:
				// `Result (*name)(Args)`, not `Result *name(Args)`.
				final callable = DFunction(DGroup(DPointer(inner, [])), FPPrototype(cParameters, false));
				typedDeclarator(result, callable);
			case IRTPointer(pointee, _):
				final nested = typedDeclarator(pointee, DPointer(inner, []));
				{type: nested.type, declarator: nested.declarator};
			case IRTFixedArray(element, length, _):
				final nested = typedDeclarator(element, DArray(inner, ABFixed(EInt(CIntegerLiteral.decimal(Std.string(length)))), []));
				{type: nested.type, declarator: nested.declarator};
			case _:
				{type: cType(type), declarator: inner};
		};
	}

	public function functionDeclarator(fn:HxcIRFunction, inner:CDeclarator):CTypedDeclarator {
		return switch fn.failureConvention {
			case IRFCInfallible: typedDeclarator(fn.returnType, inner);
			case IRFCStatus(_): {type: new CType(TBool), declarator: inner};
		};
	}

	public function globalInitializer(global:HxcIRGlobal):Null<CInitializer> {
		return switch global.initialization {
			case IRGIConstant(value): IExpr(constantExpression(value));
			case IRGIUninitialized | IRGIDeferred(_): null;
		};
	}

	public function requiredGlobalHeaders(global:HxcIRGlobal):Array<String> {
		final headers:Array<String> = [];
		addTypeHeaders(headers, global.type);
		return headers;
	}

	/**
		Collect the headers required by one function's values and operations.

		Type layouts are finalized before emission. Reuse instance traversal in
		this collection: revisiting finalized fields cannot add new headers, and
		first encounter still determines their order. Each function gets a fresh
		visited set so its dependencies remain independent of other functions.
	**/
	public function requiredHeaders(fn:HxcIRFunction):Array<String> {
		final headers:Array<String> = [];
		final visitedInstances:Map<String, Bool> = [];
		if (requiresManagedRootFrame(fn)) {
			addUnique(headers, "hxrt/gc.h");
			addUnique(headers, "stdlib.h");
		}
		switch fn.failureConvention {
			case IRFCStatus(_):
				addUnique(headers, "stdbool.h");
			case IRFCInfallible:
		}
		addTypeHeaders(headers, fn.returnType, visitedInstances);
		for (parameter in fn.parameters) {
			addTypeHeaders(headers, parameter.type, visitedInstances);
		}
		for (local in fn.locals) {
			addTypeHeaders(headers, local.type, visitedInstances);
		}
		for (block in fn.blocks) {
			for (instruction in block.instructions) {
				if (instruction.result != null) {
					addTypeHeaders(headers, instruction.result.type, visitedInstances);
				}
				switch instruction.kind {
					case IRIOCall(call) if (isHostedOutputDispatch(call.dispatch)):
						addUnique(headers, "hxrt/io.h");
						addUnique(headers, "stdlib.h");
					case IRIOCall({dispatch: IRCDRuntime("date-time", _)}):
						addUnique(headers, "hxrt/date_time.h");
					case IRIOCall({dispatch: IRCDRuntime("string-scalar", _)}):
						addUnique(headers, "hxrt/string_scalar.h");
					case IRIOCall({dispatch: IRCDRuntime("string-lower-case", "to-lower-case")}):
						addUnique(headers, "hxrt/string_lower_case.h");
					case IRIOCall({dispatch: IRCDRuntime("string-split", "split")}):
						addUnique(headers, "hxrt/string_split.h");
					case IRIOCall({dispatch: IRCDRuntime("string-float", "from-float")}):
						addUnique(headers, "hxrt/string_float.h");
					case IRIOCall({dispatch: IRCDRuntime("array-join", "join")}):
						addUnique(headers, "hxrt/array_join.h");
					case IRIOCall({dispatch: IRCDRuntime("gc-iterator", _)}):
						addUnique(headers, "hxrt/gc_iterator.h");
					case IRIOCall({dispatch: IRCDRuntime("bytes-string", "get-string-utf8" | "to-hex")}):
						addUnique(headers, "hxrt/bytes_string.h");
					case IRIOBinary("haxe.string.equal" | "haxe.string.equal.left-non-null" | "haxe.string.equal.right-non-null" | "haxe.string.equal.non-null" | "haxe.string.not-equal" | "haxe.string.not-equal.left-non-null" | "haxe.string.not-equal.right-non-null" | "haxe.string.not-equal.non-null",
						_, _, IRIStatic):
						addUnique(headers, "string.h");
					case IRIOBoundsCheck(_, _, IRBPCheckedAbort(_, _)):
						addUnique(headers, "stddef.h");
						addUnique(headers, "stdlib.h");
					case IRIOProjectTag(_, _, _, IRTCPCheckedAbort(_, _)):
						addUnique(headers, "stdlib.h");
					case IRIONullCheck(_, IRNCPCheckedAbort(_, _)):
						addUnique(headers, "stddef.h");
						addUnique(headers, "stdlib.h");
					case IRIOCall({failure: {target: IRFTAbort}}):
						addUnique(headers, "stdlib.h");
					case IRIOAllocate(_, _, IRIRuntime("alloc"), _):
						addUnique(headers, "hxrt/allocator.h");
						addUnique(headers, "stdlib.h");
					case IRIODynamic(operation):
						addUnique(headers, "hxrt/dynamic.h");
						addUnique(headers, "stdlib.h");
						switch operation {
							case IRDEqual(_, _, operationId):
								final planned = requireDynamicOperation(operationId, fn.id);
								switch planned.kind {
									case IRDOKEqual(leftTypeId, _):
										if (requireDynamicType(leftTypeId, fn.id).prepared.category == IRDCString) addUnique(headers, "string.h");
									case _:
								}
							case _:
						}
					case IRIOException(_):
						addUnique(headers, "hxrt/exception.h");
						addUnique(headers, "stdlib.h");
					case _:
				}
			}
			if (block.terminator != null) {
				switch block.terminator.kind {
					case IRTThrow(_, {target: IRFTAbort}) | IRTUnreachable | IRTTagSwitch(_, _, null):
						addUnique(headers, "stdlib.h");
					case IRTThrow(_, {target: IRFTUnwind}):
						addUnique(headers, "hxrt/exception.h");
						addUnique(headers, "stdlib.h");
					case _:
				}
			}
		}
		headers.sort(compareUtf8);
		return headers;
	}

	public function parameters(fn:HxcIRFunction, names:Map<String, CIdentifier>, ?spanLengthNames:Map<String, CIdentifier>):Array<CParam> {
		final result:Array<CParam> = [];
		final resolvedSpanLengthNames:Map<String, CIdentifier> = spanLengthNames == null ? [] : spanLengthNames;
		for (parameter in fn.parameters) {
			switch parameter.type {
				case IRTSpan(element, mutable):
					result.push({
						type: mutable ? cType(element) : constType(element),
						declarator: DPointer(DName(requireParameterName(names, parameter.id, fn.id)), []),
						attributes: []
					});
					result.push({
						type: new CType(TSizeT),
						declarator: DName(requireSpanLengthName(resolvedSpanLengthNames, parameter.id, fn.id)),
						attributes: []
					});
				case _:
					final declaration = typedDeclarator(parameter.type, DName(requireParameterName(names, parameter.id, fn.id)));
					result.push({
						type: declaration.type,
						declarator: declaration.declarator,
						attributes: []
					});
			}
		}
		if (fn.borrowedSpanReturn != null) {
			result.push({
				type: new CType(TSizeT),
				declarator: DPointer(DName(requireSpanLengthName(resolvedSpanLengthNames, returnedSpanLengthId(), fn.id)), []),
				attributes: []
			});
		}
		return result;
	}

	/** Define exact managed wrapper layouts after all source-owned value types. */
	public function dynamicWrapperDefinitions():Array<CDecl> {
		final plan = dynamicPlan;
		if (plan == null)
			return [];
		final result:Array<CDecl> = [];
		for (adapter in plan.types) {
			if (adapter.prepared.storage != IRDSManagedWrapper)
				continue;
			final mapping = adapter.prepared.mapping;
			final tag = adapter.wrapperTag;
			final fieldName = adapter.wrapperFieldName;
			if (mapping == null || tag == null || fieldName == null)
				return fail(("managed Dynamic adapter `" + adapter.prepared.id + "` lost its exact wrapper layout"));
			final field = typedDeclarator(mapping.irType, DName(fieldName));
			result.push(structDefinition(tag, [
				{
					type: field.type,
					declarator: field.declarator,
					bitWidth: null,
					alignments: [],
					attributes: []
				}
			]));
		}
		return result;
	}

	/** Declare cross-unit Dynamic descriptors and immutable type-value tokens. */
	public function dynamicAdapterDeclarations():Array<CDecl> {
		final plan = dynamicPlan;
		if (plan == null)
			return [];
		final result:Array<CDecl> = [];
		for (adapter in plan.types) {
			result.push(DVariable({
				storage: [SExtern],
				alignments: [],
				type: new CType(TNamed(CBodyRuntimeNames.identifier(CBRNDynamicTypeDescriptorType)), [QConst]),
				declarator: DName(adapter.descriptorName),
				initializer: null,
				attributes: []
			}));
			if (adapter.typeTokenName != null)
				result.push(DVariable({
					storage: [SExtern],
					alignments: [],
					type: new CType(TChar(null), [QConst]),
					declarator: DName(adapter.typeTokenName),
					initializer: null,
					attributes: []
				}));
		}
		return result;
	}

	/** Define immutable program-local Dynamic identities without reflection names. */
	public function dynamicAdapterDefinitions():Array<CDecl> {
		final plan = dynamicPlan;
		if (plan == null)
			return [];
		final result:Array<CDecl> = [];
		for (index => adapter in plan.types) {
			result.push(DVariable({
				storage: [],
				alignments: [],
				type: new CType(TNamed(CBodyRuntimeNames.identifier(CBRNDynamicTypeDescriptorType)), [QConst]),
				declarator: DName(adapter.descriptorName),
				initializer: IList([
					dynamicFieldInitializer(CBRNDynamicDescriptorAbiVersionField, EIdentifier(CBodyRuntimeNames.identifier(CBRNDynamicTypeAbiVersion))),
					dynamicFieldInitializer(CBRNDynamicDescriptorTypeIdField, EInt(CIntegerLiteral.decimal(Std.string(index), ISUnsigned))),
					dynamicFieldInitializer(CBRNDynamicDescriptorCategoryField,
						EIdentifier(CBodyRuntimeNames.identifier(dynamicCategoryName(adapter.prepared.category)))),
					dynamicFieldInitializer(CBRNDynamicDescriptorStorageField,
						EIdentifier(CBodyRuntimeNames.identifier(dynamicStorageName(adapter.prepared.storage))))
				]),
				attributes: []
			}));
			if (adapter.typeTokenName != null)
				result.push(DVariable({
					storage: [],
					alignments: [],
					type: new CType(TChar(null), [QConst]),
					declarator: DName(adapter.typeTokenName),
					initializer: IExpr(EInt(CIntegerLiteral.decimal("0"))),
					attributes: []
				}));
		}
		return result;
	}

	static function dynamicFieldInitializer(field:CBodyRuntimeName, value:CExpr):CInitializerItem
		return {designators: [DField(CBodyRuntimeNames.identifier(field))], value: IExpr(value)};

	static function dynamicCategoryName(category:HxcIRDynamicCategory):CBodyRuntimeName
		return switch category {
			case IRDCNull: CBRNDynamicCategoryNull;
			case IRDCBool: CBRNDynamicCategoryBool;
			case IRDCInt: CBRNDynamicCategoryInt;
			case IRDCFloat: CBRNDynamicCategoryFloat;
			case IRDCString: CBRNDynamicCategoryString;
			case IRDCArray: CBRNDynamicCategoryArray;
			case IRDCObject: CBRNDynamicCategoryObject;
			case IRDCEnum: CBRNDynamicCategoryEnum;
			case IRDCFunction: CBRNDynamicCategoryFunction;
			case IRDCTypeValue: CBRNDynamicCategoryTypeValue;
		};

	static function dynamicStorageName(storage:HxcIRDynamicStorage):CBodyRuntimeName
		return switch storage {
			case IRDSInlineNull: CBRNDynamicStorageInlineNull;
			case IRDSInlineBool: CBRNDynamicStorageInlineBool;
			case IRDSInlineInt32: CBRNDynamicStorageInlineInt32;
			case IRDSInlineFloat64: CBRNDynamicStorageInlineFloat64;
			case IRDSManagedReference: CBRNDynamicStorageManagedReference;
			case IRDSManagedWrapper: CBRNDynamicStorageManagedWrapper;
			case IRDSStaticToken: CBRNDynamicStorageStaticToken;
		};

	public function aggregateDefinitions():Array<CDecl> {
		final result:Array<CDecl> = [];
		for (instanceId in aggregateInstanceOrder)
			result.push(aggregateDefinition(instanceId));
		return result;
	}

	/** Aggregate tags are dependency-neutral and may be shared before definitions. */
	public function aggregateForwardDeclarations():Array<CDecl>
		return [
			for (instanceId in aggregateInstanceOrder)
				DForwardStruct(requireAggregateTag(instanceId), [])
		];

	/** Stable semantic order used when project layout assigns type definitions. */
	public function orderedAggregateInstanceIds():Array<String>
		return aggregateInstanceOrder.copy();

	/**
		Define one struct that C++ can read too.

		A Haxe field `value` of type Dynamic is the member `hxc_value` of the runtime
		type `hxc_value`. C keeps the two names apart. In C++ the member hides the
		type name inside the struct, and g++ rejects `hxc_value hxc_value;`. When a
		member has the name of a type, this function writes that type as
		`struct hxc_value`, which both languages accept. Other structs keep the
		shorter form.
	**/
	function structDefinition(tag:CIdentifier, fields:Array<CField>):CDecl {
		final memberNames:Map<String, Bool> = [];
		for (field in fields) {
			final name = declaredName(field.declarator);
			if (name != null)
				memberNames.set(name.value, true);
		}
		return DStruct(tag, [
			for (field in fields)
				{
					type: withoutHiddenTypeName(field.type, memberNames),
					declarator: withoutHiddenParameterTypes(field.declarator, memberNames),
					bitWidth: field.bitWidth,
					alignments: field.alignments,
					attributes: field.attributes
				}
		], []);
	}

	/** The name that a declarator declares, or null for a type without a name. */
	static function declaredName(declarator:CDeclarator):Null<CIdentifier>
		return switch declarator {
			case DName(name): name;
			case DPointer(inner, _) | DArray(inner, _, _) | DFunction(inner, _) | DGroup(inner) | DAttributed(inner, _): declaredName(inner);
		};

	/**
		Name a type by its struct tag when a member of the same struct hides it.

		Generated members start with `hxc_`, and so do only the runtime's own types.
		The ones that a field can hold by name are structs whose tag equals the name.
	**/
	static function withoutHiddenTypeName(type:CType, memberNames:Map<String, Bool>):CType
		return switch type.spec {
			case TNamed(name) if (memberNames.exists(name.value)): new CType(TStruct(name), type.qualifiers);
			case TAtomic(element,
				declarator): new CType(TAtomic(withoutHiddenTypeName(element, memberNames), withoutHiddenParameterTypes(declarator, memberNames)),
					type.qualifiers);
			case _: type;
		};

	/** Apply the same rule to the parameter types of a function pointer member. */
	static function withoutHiddenParameterTypes(declarator:CDeclarator, memberNames:Map<String, Bool>):CDeclarator
		return switch declarator {
			case DName(_): declarator;
			case DPointer(inner, qualifiers): DPointer(withoutHiddenParameterTypes(inner, memberNames), qualifiers);
			case DArray(inner, bound, qualifiers): DArray(withoutHiddenParameterTypes(inner, memberNames), bound, qualifiers);
			case DGroup(inner): DGroup(withoutHiddenParameterTypes(inner, memberNames));
			case DAttributed(inner, attributes): DAttributed(withoutHiddenParameterTypes(inner, memberNames), attributes);
			case DFunction(inner, parameters):
				DFunction(withoutHiddenParameterTypes(inner, memberNames), switch parameters {
					case FPPrototype(params, variadic): FPPrototype([
							for (param in params)
								{
									type: withoutHiddenTypeName(param.type, memberNames),
									declarator: withoutHiddenParameterTypes(param.declarator, memberNames),
									attributes: param.attributes
								}
						], variadic);
					case _: parameters;
				});
		};

	/** One complete aggregate definition; ownership remains a project-plan fact. */
	public function aggregateDefinition(instanceId:String):CDecl {
		final order = requireAggregateFieldOrder(instanceId);
		final fields:Array<CField> = [];
		for (fieldName in order) {
			final declaration = typedDeclarator(requireAggregateFieldIrType(instanceId, fieldName),
				DName(requireAggregateFieldName(instanceId, fieldName, "definition", instanceId)));
			fields.push({
				type: declaration.type,
				declarator: declaration.declarator,
				bitWidth: null,
				alignments: [],
				attributes: []
			});
		}
		return structDefinition(requireAggregateTag(instanceId), fields);
	}

	/** Forward declarations for direct optional values used across module headers. */
	public function optionalForwardDeclarations():Array<CDecl>
		return [
			for (planId in optionalPlanOrder)
				DForwardStruct(requireOptionalPlan(planId).cTag, [])
		];

	/** Stable semantic plan order used by project-layout assignment. */
	public function orderedOptionalPlanIds():Array<String>
		return optionalPlanOrder.copy();

	/** One readable `{ has_value, value }` C definition for a nullable record. */
	public function optionalDefinition(planId:String):CDecl {
		final optional = requireOptionalPlan(planId);
		final payload = typedDeclarator(optional.prepared.payload.irType, DName(optional.payloadName));
		return structDefinition(optional.cTag, [
			{
				type: new CType(TBool),
				declarator: DName(optional.presenceName),
				bitWidth: null,
				alignments: [],
				attributes: []
			},
			{
				type: payload.type,
				declarator: payload.declarator,
				bitWidth: null,
				alignments: [],
				attributes: []
			}
		]);
	}

	public function optionalPayloadType(planId:String):HxcIRTypeRef
		return requireOptionalPlan(planId).prepared.payload.irType;

	/** Resolve a tagged nullable type to the stable plan that owns its C struct. */
	public function optionalPlanId(type:HxcIRTypeRef):String
		return requireOptional(type).prepared.planId;

	public function virtualTableForwardDeclarations():Array<CDecl> {
		final result:Array<CDecl> = [];
		final ids = [for (id in virtualLayouts.keys()) id];
		ids.sort(compareUtf8);
		for (id in ids) {
			final layout = requireVirtualLayout(id);
			result.push(DForwardStruct(layout.cTag, []));
			if (layout.cValueTag != null)
				result.push(DForwardStruct(layout.cValueTag, []));
		}
		return result;
	}

	public function virtualTableDefinitions():Array<CDecl> {
		final result:Array<CDecl> = [];
		final ids = [for (id in virtualLayouts.keys()) id];
		ids.sort(compareUtf8);
		for (id in ids) {
			final layout = requireVirtualLayout(id);
			final fields:Array<CField> = [];
			for (slot in layout.slots) {
				final parameters:Array<CParam> = [];
				final receiver = dispatchReceiverDeclarator(layout, slot, DName(null));
				parameters.push({type: receiver.type, declarator: receiver.declarator, attributes: []});
				for (parameterType in slot.parameterTypes) {
					final parameter = typedDeclarator(parameterType, DName(null));
					parameters.push({type: parameter.type, declarator: parameter.declarator, attributes: []});
				}
				final declaration = typedDeclarator(slot.returnType, DFunction(DGroup(DPointer(DName(slot.cMember), [])), FPPrototype(parameters, false)));
				fields.push({
					type: declaration.type,
					declarator: declaration.declarator,
					bitWidth: null,
					alignments: [],
					attributes: []
				});
			}
			if (fields.length == 0) {
				// A direct interface field needs its object/table pair type even when
				// whole-program reachability finds no implementation or call. Its table
				// pointer may name an incomplete struct because no table value exists.
				if (layout.cValueTag != null)
					continue;
				fail(("virtual layout `" + layout.id + "` has no reachable slots"));
			}
			result.push(structDefinition(layout.cTag, fields));
		}
		return result;
	}

	/**
		Define interface values before records that embed them by value.

		The pair needs only a forward declaration of its method table. The complete
		table stays later because its function-pointer signatures can themselves
		use generated records by value.
	**/
	public function interfaceValueDefinitions():Array<CDecl> {
		final result:Array<CDecl> = [];
		final ids = [for (id in virtualLayouts.keys()) id];
		ids.sort(compareUtf8);
		for (id in ids) {
			final layout = requireVirtualLayout(id);
			if (layout.cValueTag == null)
				continue;
			final objectMember = requireInterfaceObjectMember(layout);
			final tableMember = requireInterfaceTableMember(layout);
			result.push(DStruct(layout.cValueTag, [
				{
					type: new CType(TVoid),
					declarator: DPointer(DName(objectMember), []),
					bitWidth: null,
					alignments: [],
					attributes: []
				},
				{
					type: new CType(TStruct(layout.cTag), [QConst]),
					declarator: DPointer(DName(tableMember), []),
					bitWidth: null,
					alignments: [],
					attributes: []
				}
			], []));
		}
		return result;
	}

	public function virtualThunkPrototypes():Array<CDecl> {
		final result:Array<CDecl> = [];
		for (thunk in virtualThunks) {
			final declaration = virtualThunkDeclarator(thunk, DFunction(DName(thunk.cName), FPPrototype(virtualThunkParameters(thunk), false)));
			result.push(DPrototype([SStatic], [], declaration.type, declaration.declarator, []));
		}
		return result;
	}

	/**
		Declare program-local Array element callbacks in the shared private header.

		The signatures use only runtime-owned `void *`/status types, so declarations
		do not force a record definition into the common header. Definitions are
		emitted after every private record layout is complete.
	**/
	public function arrayElementLifecyclePrototypes():Array<CDecl> {
		final result:Array<CDecl> = [];
		for (value in canonicalManagedAggregates()) {
			result.push(enumLifecyclePrototype(requireAggregateLifecycleName(value.retainName, value, "retain"),
				requireAggregateLifecycleParameter(value.retainParameterName, value, "retain"), false));
			result.push(enumLifecyclePrototype(requireAggregateLifecycleName(value.destroyName, value, "destroy"),
				requireAggregateLifecycleParameter(value.destroyParameterName, value, "destroy"), true));
		}
		for (value in canonicalManagedEnums()) {
			result.push(enumLifecyclePrototype(requireEnumLifecycleName(value.retainName, value, "retain"),
				requireEnumLifecycleParameter(value.retainParameterName, value, "retain"), false));
			result.push(enumLifecyclePrototype(requireEnumLifecycleName(value.destroyName, value, "destroy"),
				requireEnumLifecycleParameter(value.destroyParameterName, value, "destroy"), true));
			if (value.prepared.recursive && !value.prepared.collectorNode()) {
				result.push(enumRecursivePointerPrototype(recursiveCloneName(value), recursiveCloneParameter(value), true));
				result.push(enumRecursivePointerPrototype(recursiveDestroyName(value), recursiveDestroyParameter(value), false));
			}
		}
		for (value in canonicalManagedOptionals()) {
			result.push(enumLifecyclePrototype(requireOptionalLifecycleName(value.retainName, value, "retain"),
				requireOptionalLifecycleParameter(value.retainParameterName, value, "retain"), false));
			result.push(enumLifecyclePrototype(requireOptionalLifecycleName(value.destroyName, value, "destroy"),
				requireOptionalLifecycleParameter(value.destroyParameterName, value, "destroy"), true));
		}
		for (array in canonicalManagedArrays()) {
			result.push(arrayLifecyclePrototype(requireArrayCallbackName(array.copyName, array, "copy"), array.copyParameterNames, false));
			result.push(arrayLifecyclePrototype(requireArrayCallbackName(array.assignName, array, "assign"), array.assignParameterNames, false));
			result.push(arrayLifecyclePrototype(requireArrayCallbackName(array.destroyName, array, "destroy"), array.destroyParameterNames, true));
		}
		for (array in canonicalSortableArrays())
			result.push(arraySortAdapterPrototype(array));
		for (map in canonicalManagedStringMaps()) {
			result.push(arrayLifecyclePrototype(requireStringMapCallbackName(map.copyName, map, "copy"), map.copyParameterNames, false));
			result.push(arrayLifecyclePrototype(requireStringMapCallbackName(map.assignName, map, "assign"), map.assignParameterNames, false));
			result.push(arrayLifecyclePrototype(requireStringMapCallbackName(map.destroyName, map, "destroy"), map.destroyParameterNames, true));
		}
		for (map in canonicalTypedMaps()) {
			result.push(typedMapHashPrototype(map));
			for (lifetime in map.lifetimes) {
				result.push(arrayLifecyclePrototype(lifetime.copy, mapLifetimeParameters(lifetime.copy, false), false));
				result.push(arrayLifecyclePrototype(lifetime.destroy, mapLifetimeParameters(lifetime.destroy, true), true));
			}
			result.push(typedMapEqualPrototype(map));
			if (map.keyTraceName != null)
				result.push(typedMapTracePrototype(map.keyTraceName));
			if (map.valueTraceName != null)
				result.push(typedMapTracePrototype(map.valueTraceName));
		}
		return result;
	}

	/**
		Declare the exception callbacks that release generated value types.

		Generated destroy functions return nothing, but the exception runtime calls
		a function that returns a status. C does not allow a call through the wrong
		function type, so each destroy function that a cleanup in `functions` uses
		gets one small callback with the right type. A program without such a
		cleanup gets none.
	**/
	public function exceptionReleasePrototypes(functions:Array<HxcIRFunction>):Array<CDecl> {
		return [
			for (release in exceptionReleases(functions))
				enumLifecyclePrototype(release.name, derivedLifecycleName(release.name, "context"), false)
		];
	}

	/** Define the callbacks that `exceptionReleasePrototypes` declares. */
	public function exceptionReleaseDefinitions(functions:Array<HxcIRFunction>):Array<CDecl> {
		return [
			for (release in exceptionReleases(functions)) {
				final context = derivedLifecycleName(release.name, "context");
				final destroy = arrayElementCleanups.exists(release.implementationId) ? [ENull, EIdentifier(context)] : [EIdentifier(context)];
				DFunction({
					storage: [],
					functionSpecifiers: [],
					returnType: new CType(TNamed(CBodyRuntimeNames.identifier(CBRNStatusType))),
					declarator: DFunction(DName(release.name), FPPrototype([
						{
							type: new CType(TVoid),
							declarator: DPointer(DName(context), []),
							attributes: []
						}
					], false)),
					body: SBlock([
						SExpr(ECall(EIdentifier(release.destroyName), destroy)),
						SReturn(EIdentifier(CBodyRuntimeNames.identifier(CBRNStatusOk)))
					]),
					attributes: []
				});
			}
		];
	}

	/** Collect each generated destroy function that an exception cleanup uses, sorted by its callback name. */
	function exceptionReleases(functions:Array<HxcIRFunction>):Array<CBodyEmitterExceptionRelease> {
		final result:Array<CBodyEmitterExceptionRelease> = [];
		final seen:Map<String, Bool> = [];
		for (fn in functions)
			if (fn.exceptionCleanups != null)
				for (cleanup in fn.exceptionCleanups)
					switch cleanup.implementation {
						case IRIProgramLocal(id) if (!seen.exists(id)):
							seen.set(id, true);
							result.push({
								implementationId: id,
								name: exceptionReleaseName(id, cleanup.id, fn.id),
								destroyName: programLocalDestroyName(id, cleanup.id, fn.id)
							});
						case _:
					}
		result.sort((left, right) -> left.name.value < right.name.value ? -1 : left.name.value > right.name.value ? 1 : 0);
		return result;
	}

	function exceptionReleaseName(implementationId:String, actionId:String, functionId:String):CIdentifier
		return derivedLifecycleName(programLocalDestroyName(implementationId, actionId, functionId), "exception_release");

	function programLocalDestroyName(implementationId:String, actionId:String, functionId:String):CIdentifier {
		final element = arrayElementCleanups.get(implementationId);
		return element != null ? element.destroyName : programLocalLifecycle(implementationId, actionId, functionId).destroyName;
	}

	/** Emit the typed retain/release policy for every managed Array element. */
	public function arrayElementLifecycleDefinitions():Array<CDecl> {
		final result:Array<CDecl> = [];
		for (value in canonicalManagedAggregates()) {
			result.push(aggregateRetainDefinition(value));
			result.push(aggregateDestroyDefinition(value));
		}
		for (value in canonicalManagedEnums()) {
			result.push(enumRetainDefinition(value));
			result.push(enumDestroyDefinition(value));
			if (value.prepared.recursive && !value.prepared.collectorNode()) {
				result.push(enumRecursiveCloneDefinition(value));
				result.push(enumRecursiveDestroyDefinition(value));
			}
		}
		for (value in canonicalManagedOptionals()) {
			result.push(optionalRetainDefinition(value));
			result.push(optionalDestroyDefinition(value));
		}
		for (array in canonicalManagedArrays()) {
			result.push(arrayCopyDefinition(array));
			result.push(arrayAssignDefinition(array));
			result.push(arrayDestroyDefinition(array));
		}
		for (array in canonicalSortableArrays())
			result.push(arraySortAdapterDefinition(array));
		for (map in canonicalManagedStringMaps()) {
			result.push(stringMapCopyDefinition(map));
			result.push(stringMapAssignDefinition(map));
			result.push(stringMapDestroyDefinition(map));
		}
		for (map in canonicalTypedMaps()) {
			result.push(typedMapHashDefinition(map));
			for (lifetime in map.lifetimes) {
				result.push(mapLifetimeCopyDefinition(lifetime));
				result.push(mapLifetimeDestroyDefinition(lifetime));
			}
			result.push(typedMapEqualDefinition(map));
			if (map.keyTraceName != null)
				result.push(typedMapTraceDefinition(map, map.prepared.key, map.keyTraceName));
			if (map.valueTraceName != null)
				result.push(typedMapTraceDefinition(map, map.prepared.value, map.valueTraceName));
		}
		return result;
	}

	/** Declare one exact typed-map hash callback without exposing its key type. */
	function typedMapHashPrototype(map:CLoweredBodyTypedMap):CDecl {
		final context = derivedLifecycleName(map.hashName, "context");
		final key = derivedLifecycleName(map.hashName, "key");
		return DPrototype([], [], new CType(TInt(64, false)), DFunction(DName(map.hashName), FPPrototype([
			{type: new CType(TVoid), declarator: DPointer(DName(context), []), attributes: []},
			{type: new CType(TVoid, [QConst]), declarator: DPointer(DName(key), []), attributes: []}
		], false)), []);
	}

	/** Declare one exact typed-map equality callback without exposing its key type. */
	function typedMapEqualPrototype(map:CLoweredBodyTypedMap):CDecl {
		final context = derivedLifecycleName(map.equalName, "context");
		final left = derivedLifecycleName(map.equalName, "left");
		final right = derivedLifecycleName(map.equalName, "right");
		return DPrototype([], [], new CType(TBool), DFunction(DName(map.equalName), FPPrototype([
			{type: new CType(TVoid), declarator: DPointer(DName(context), []), attributes: []},
			{type: new CType(TVoid, [QConst]), declarator: DPointer(DName(left), []), attributes: []},
			{type: new CType(TVoid, [QConst]), declarator: DPointer(DName(right), []), attributes: []}
		], false)), []);
	}

	/** Declare one exact key/value root visitor used by typed-map storage. */
	function typedMapTracePrototype(name:CIdentifier):CDecl {
		final context = derivedLifecycleName(name, "context");
		final value = derivedLifecycleName(name, "value");
		final visit = derivedLifecycleName(name, "visit");
		final visitContext = derivedLifecycleName(name, "visit_context");
		return DPrototype([], [], new CType(TVoid), DFunction(DName(name), FPPrototype([
			{type: new CType(TVoid), declarator: DPointer(DName(context), []), attributes: []},
			{type: new CType(TVoid, [QConst]), declarator: DPointer(DName(value), []), attributes: []},
			{type: new CType(TNamed(new CIdentifier("hxc_trace_visit_fn"))), declarator: DName(visit), attributes: []},
			{type: new CType(TVoid), declarator: DPointer(DName(visitContext), []), attributes: []}
		], false)), []);
	}

	/** Hash String bytes through the runtime's existing canonical UTF-8 rule. */
	function stringMapHashDefinition(map:CLoweredBodyTypedMap):CDecl {
		final context = derivedLifecycleName(map.hashName, "context");
		final keyName = derivedLifecycleName(map.hashName, "key");
		final hashName = derivedLifecycleName(map.hashName, "hash");
		final key = typedMapStorageValue(map.prepared.key, EIdentifier(keyName), true);
		return DFunction({
			storage: [],
			functionSpecifiers: [],
			returnType: new CType(TInt(64, false)),
			declarator: DFunction(DName(map.hashName), FPPrototype([
				{type: new CType(TVoid), declarator: DPointer(DName(context), []), attributes: []},
				{type: new CType(TVoid, [QConst]), declarator: DPointer(DName(keyName), []), attributes: []}
			], false)),
			body: SBlock([
				ignoreExpression(EIdentifier(context)),
				SDecl({
					storage: [],
					alignments: [],
					type: new CType(TInt(32, false)),
					declarator: DName(hashName),
					initializer: IExpr(EInt(CIntegerLiteral.decimal("0"))),
					attributes: []
				}),
				SIf(EBinary(NotEqual, ECall(EIdentifier(new CIdentifier("hxc_string_hash")), [key, EUnary(AddressOf, EIdentifier(hashName))]),
					EIdentifier(CBodyRuntimeNames.identifier(CBRNStatusOk))),
					SExpr(ECall(EIdentifier(new CIdentifier("abort")), [])), null),
				SReturn(ECast(new CType(TInt(64, false)), DName(null), EIdentifier(hashName)))
			]),
			attributes: []
		});
	}

	/** Callback locals derive from one collision-checked global function identity. */
	static function mapLifetimeParameters(name:CIdentifier, destroy:Bool):Array<CIdentifier>
		return [
			for (role in (destroy ? ["context", "value"] : ["context", "destination", "source"]))
				derivedLifecycleName(name, role)
		];

	/** Copy a slot or snapshot value, rolling back earlier retains on failure. */
	function mapLifetimeCopyDefinition(lifetime:CLoweredMapLifetime):CDecl {
		final parameters = mapLifetimeParameters(lifetime.copy, false);
		final source = typedMapStorageValue(lifetime.value, EIdentifier(parameters[2]), true);
		final destination = typedMapStorageValue(lifetime.value, EIdentifier(parameters[1]), false);
		final statements:Array<CStmt> = [ignoreExpression(EIdentifier(parameters[0]))];
		if (lifetime.value.staticStringIdentity() != null) {
			// A stored key owns its bytes even when its source was a borrowed view.
			statements.push(SExpr(EBinary(Assign, destination, constantExpressionForType(IRCNull, lifetime.value.irType))));
			statements.push(SReturn(ECall(EIdentifier(new CIdentifier("hxc_string_copy_ref")), [
				source,
				ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNDefaultAllocator)), []),
				EUnary(AddressOf, destination)
			])));
		} else {
			statements.push(SExpr(EBinary(Assign, destination, source)));
			final operations = managedValueOperations(destination, lifetime.value.irType);
			if (operations.length != 0) {
				final status = derivedLifecycleName(lifetime.copy, "status");
				statements.push(statusDeclaration(status));
				appendManagedRetains(statements, operations, status);
			}
			statements.push(SReturn(EIdentifier(CBodyRuntimeNames.identifier(CBRNStatusOk))));
		}
		return DFunction({
			storage: [],
			functionSpecifiers: [],
			returnType: new CType(TNamed(CBodyRuntimeNames.identifier(CBRNStatusType))),
			declarator: DFunction(DName(lifetime.copy), FPPrototype(arrayLifecycleParameters(parameters, false), false)),
			body: SBlock(statements),
			attributes: []
		});
	}

	/** Release only non-collector ownership; collector pointers remain shared edges. */
	function mapLifetimeDestroyDefinition(lifetime:CLoweredMapLifetime):CDecl {
		final parameters = mapLifetimeParameters(lifetime.destroy, true);
		final value = typedMapStorageValue(lifetime.value, EIdentifier(parameters[1]), false);
		final statements:Array<CStmt> = [
			ignoreExpression(EIdentifier(parameters[0])),
			ignoreExpression(EIdentifier(parameters[1]))
		];
		if (lifetime.value.staticStringIdentity() != null)
			statements.push(ignoreExpression(ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNStringRelease)), [EUnary(AddressOf, value)])));
		else
			appendManagedReleases(statements, managedValueOperations(value, lifetime.value.irType));
		return DFunction({
			storage: [],
			functionSpecifiers: [],
			returnType: new CType(TVoid),
			declarator: DFunction(DName(lifetime.destroy), FPPrototype(arrayLifecycleParameters(parameters, true), false)),
			body: SBlock(statements),
			attributes: []
		});
	}

	/** Require an exact lifetime policy for every admitted collector StringMap carrier. */
	function mapLifetime(map:CLoweredBodyTypedMap, type:HxcIRTypeRef):Null<CLoweredMapLifetime> {
		if (map.prepared.family != CBTMString)
			return null;
		for (lifetime in map.lifetimes)
			if (typeKey(lifetime.value.irType) == typeKey(type))
				return lifetime;
		return fail(("collector StringMap `" + map.prepared.instanceId + "` lost lifetime policy for `" + (typeKey(type)) + "`"));
	}

	/** Hash object identity privately and enums through their active payloads. */
	function typedMapHashDefinition(map:CLoweredBodyTypedMap):CDecl {
		if (map.prepared.family == CBTMString)
			return stringMapHashDefinition(map);
		final context = derivedLifecycleName(map.hashName, "context");
		final keyName = derivedLifecycleName(map.hashName, "key");
		final key = typedMapStorageValue(map.prepared.key, EIdentifier(keyName), true);
		final hash = switch map.prepared.family {
			case CBTMObject:
				ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNTypedMapIdentityHash)), [key]);
			case CBTMString: fail("String map hash must use its exact UTF-8 policy");
			case CBTMEnumValue:
				final enumValue = map.prepared.key.enumValue();
				if (enumValue == null)
					return fail(("EnumValueMap `" + map.prepared.instanceId + "` lost its enum key plan"));
				typedMapEnumHash(key, enumValue.instanceId);
		};
		return DFunction({
			storage: [],
			functionSpecifiers: [],
			returnType: new CType(TInt(64, false)),
			declarator: DFunction(DName(map.hashName), FPPrototype([
				{type: new CType(TVoid), declarator: DPointer(DName(context), []), attributes: []},
				{type: new CType(TVoid, [QConst]), declarator: DPointer(DName(keyName), []), attributes: []}
			], false)),
			body: SBlock([ignoreExpression(EIdentifier(context)), SReturn(hash)]),
			attributes: []
		});
	}

	/** Mix one constructor and every active admitted payload in declaration order. */
	function typedMapEnumHash(value:CExpr, instanceId:String):CExpr {
		final tag = enumTagExpression(value, instanceId);
		final base = typedMapHashMix(EInt(CIntegerLiteral.decimal("0")), ECast(new CType(TInt(64, false)), DName(null), tag));
		if (requireEnumRepresentation(instanceId) == CBECNative)
			return base;
		var active:CExpr = base;
		final cases = requireEnumCaseOrder(instanceId);
		var index = cases.length;
		while (index != 0) {
			index--;
			final caseName = cases[index];
			var payloadHash:CExpr = base;
			for (payloadName in requireEnumPayloadNames(instanceId, caseName)) {
				final payload = typedMapEnumPayload(value, instanceId, caseName, payloadName);
				payloadHash = typedMapValueHash(payloadHash, payload, requireEnumPayloadFieldType(instanceId, caseName, payloadName));
			}
			active = EConditional(EBinary(Equal, tag, EIdentifier(requireEnumCaseDiscriminant(instanceId, caseName))), payloadHash, active);
		}
		return active;
	}

	function typedMapValueHash(state:CExpr, value:CExpr, type:HxcIRTypeRef):CExpr
		return switch type {
			case IRTBool | IRTInt(32, true): typedMapHashMix(state, ECast(new CType(TInt(64, false)), DName(null), value));
			case IRTPointer(_, _): typedMapHashMix(state, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNTypedMapIdentityHash)), [value]));
			case IRTInstance(instanceId) if (enumsByInstance.exists(instanceId)): typedMapHashMix(state, typedMapEnumHash(value, instanceId));
			case _: fail(("typed-map hashing reached unsupported exact type `" + (typeKey(type)) + "`"));
		};

	static function typedMapHashMix(state:CExpr, value:CExpr):CExpr
		return ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNTypedMapHashMix)), [state, value]);

	/** Compare exact ObjectMap or recursive EnumValueMap keys. */
	function typedMapEqualDefinition(map:CLoweredBodyTypedMap):CDecl {
		final context = derivedLifecycleName(map.equalName, "context");
		final leftName = derivedLifecycleName(map.equalName, "left");
		final rightName = derivedLifecycleName(map.equalName, "right");
		final left = typedMapStorageValue(map.prepared.key, EIdentifier(leftName), true);
		final right = typedMapStorageValue(map.prepared.key, EIdentifier(rightName), true);
		final comparison = switch map.prepared.family {
			case CBTMString: stringViewEqualExpression(left, right, false, false);
			case CBTMObject: EBinary(Equal, left, right);
			case CBTMEnumValue:
				final enumValue = map.prepared.key.enumValue();
				if (enumValue == null)
					return fail(("EnumValueMap `" + map.prepared.instanceId + "` lost its enum key plan"));
				typedMapEnumEqual(left, right, enumValue.instanceId);
		};
		return DFunction({
			storage: [],
			functionSpecifiers: [],
			returnType: new CType(TBool),
			declarator: DFunction(DName(map.equalName), FPPrototype([
				{type: new CType(TVoid), declarator: DPointer(DName(context), []), attributes: []},
				{type: new CType(TVoid, [QConst]), declarator: DPointer(DName(leftName), []), attributes: []},
				{type: new CType(TVoid, [QConst]), declarator: DPointer(DName(rightName), []), attributes: []}
			], false)),
			body: SBlock([ignoreExpression(EIdentifier(context)), SReturn(comparison)]),
			attributes: []
		});
	}

	/** Build recursive enum equality while reading only the active payload. */
	function typedMapEnumEqual(left:CExpr, right:CExpr, instanceId:String):CExpr {
		final leftTag = enumTagExpression(left, instanceId);
		final rightTag = enumTagExpression(right, instanceId);
		if (requireEnumRepresentation(instanceId) == CBECNative)
			return EBinary(Equal, leftTag, rightTag);
		var active:CExpr = EBool(false);
		final cases = requireEnumCaseOrder(instanceId);
		var index = cases.length;
		while (index != 0) {
			index--;
			final caseName = cases[index];
			var payloads:CExpr = EBool(true);
			for (payloadName in requireEnumPayloadNames(instanceId, caseName)) {
				final leftPayload = typedMapEnumPayload(left, instanceId, caseName, payloadName);
				final rightPayload = typedMapEnumPayload(right, instanceId, caseName, payloadName);
				final equal = typedMapValueEqual(leftPayload, rightPayload, requireEnumPayloadFieldType(instanceId, caseName, payloadName));
				payloads = EBinary(LogicalAnd, payloads, equal);
			}
			active = EConditional(EBinary(Equal, leftTag, EIdentifier(requireEnumCaseDiscriminant(instanceId, caseName))), payloads, active);
		}
		return EBinary(LogicalAnd, EBinary(Equal, leftTag, rightTag), active);
	}

	function typedMapEnumPayload(value:CExpr, instanceId:String, caseName:String, payloadName:String):CExpr
		return EMember(EMember(EMember(value, requireEnumPayloadMember(instanceId), false), requireEnumCaseUnionMember(instanceId, caseName), false),
			requireEnumPayloadFieldName(instanceId, caseName, payloadName), false);

	function typedMapValueEqual(left:CExpr, right:CExpr, type:HxcIRTypeRef):CExpr
		return switch type {
			case IRTBool | IRTInt(32, true) | IRTPointer(_, _): EBinary(Equal, left, right);
			case IRTInstance(instanceId) if (enumsByInstance.exists(instanceId)): typedMapEnumEqual(left, right, instanceId);
			case _: fail(("typed-map equality reached unsupported exact type `" + (typeKey(type)) + "`"));
		};

	/** Trace one exact map key or value through the shared managed-value walker. */
	function typedMapTraceDefinition(map:CLoweredBodyTypedMap, valueType:reflaxe.c.lowering.CBodyAggregate.CBodyValueType, name:CIdentifier):CDecl {
		final context = derivedLifecycleName(name, "context");
		final valueName = derivedLifecycleName(name, "value");
		final visit = derivedLifecycleName(name, "visit");
		final visitContext = derivedLifecycleName(name, "visit_context");
		final value = typedMapStorageValue(valueType, EIdentifier(valueName), true);
		final statements:Array<CStmt> = [ignoreExpression(EIdentifier(context))];
		appendManagedTraceStatements(statements, value, valueType.irType, visit, visitContext);
		return DFunction({
			storage: [],
			functionSpecifiers: [],
			returnType: new CType(TVoid),
			declarator: DFunction(DName(name), FPPrototype([
				{type: new CType(TVoid), declarator: DPointer(DName(context), []), attributes: []},
				{type: new CType(TVoid, [QConst]), declarator: DPointer(DName(valueName), []), attributes: []},
				{type: new CType(TNamed(new CIdentifier("hxc_trace_visit_fn"))), declarator: DName(visit), attributes: []},
				{type: new CType(TVoid), declarator: DPointer(DName(visitContext), []), attributes: []}
			], false)),
			body: SBlock(statements),
			attributes: []
		});
	}

	function typedMapStorageValue(value:reflaxe.c.lowering.CBodyAggregate.CBodyValueType, rawPointer:CExpr, readOnly:Bool):CExpr {
		final declaration = typedDeclarator(value.irType, DName(null));
		final storage = storagePointerDeclarator(declaration, readOnly);
		return EUnary(Dereference, ECast(storage.type, storage.declarator, rawPointer));
	}

	/** Private-header declarations for descriptors referenced by split modules. */
	public function managedObjectDescriptorDeclarations():Array<CDecl>
		return new CObjectDescriptorEmitter().externDeclarations(managedObjectDescriptorSpecs());

	/**
		Emit exact trace/finalizer functions followed by immutable descriptors.

		Only collector-selected instances appear here. Direct classes and ordinary
		reference-counted Arrays therefore keep their prior C output byte shape and do
		not pull object/collector names into runtime-free programs.
	**/
	public function managedObjectDefinitions():Array<CDecl> {
		final result:Array<CDecl> = [];
		for (instanceId in enumInstanceOrder) {
			final value = enumsByInstance.get(instanceId);
			if (value != null && value.prepared.collectorNode())
				result.push(enumNodeTraceDefinition(value));
		}
		final dynamicPlanValue = dynamicPlan;
		if (dynamicPlanValue != null)
			for (adapter in dynamicPlanValue.types)
				if (adapter.prepared.storage == IRDSManagedWrapper) {
					result.push(dynamicWrapperTraceDefinition(adapter));
					result.push(dynamicWrapperFinalizerDefinition(adapter));
				}
		for (instanceId in classInstanceOrder) {
			final value = classesByInstance.get(instanceId);
			if (value != null && value.prepared.managedByCollector) {
				if (value.traceName != null)
					result.push(classTraceDefinition(value));
				if (value.finalizerName != null)
					result.push(classFinalizerDefinition(value));
			}
		}
		final arrays = [for (value in arraysByInstance) if (value.prepared.managedByCollector) value];
		arrays.sort((left, right) -> compareUtf8(left.prepared.digest, right.prepared.digest));
		for (array in arrays) {
			result.push(arrayTraceDefinition(array));
			result.push(arrayFinalizerDefinition(array));
		}
		for (declaration in new CObjectDescriptorEmitter().declarations(managedObjectDescriptorSpecs()))
			result.push(declaration);
		return result;
	}

	function managedObjectDescriptorSpecs():Array<CObjectDescriptorSpec> {
		final result:Array<CObjectDescriptorSpec> = [];
		for (instanceId in enumInstanceOrder) {
			final value = enumsByInstance.get(instanceId);
			if (value == null || !value.prepared.collectorNode())
				continue;
			if (value.nodeDescriptorName == null || value.nodeTraceName == null)
				throw new CBodyEmissionError('recursive collector enum `$instanceId` lost descriptor callbacks');
			result.push(new CObjectDescriptorSpec(("enum-node." + value.prepared.digest), value.nodeDescriptorName,
				{type: new CType(TStruct(value.valueTag)), declarator: DName(null)}, value.nodeTraceName,
				value.prepared.managedLifetime ? value.destroyName : null, true));
		}
		final dynamicPlanValue = dynamicPlan;
		if (dynamicPlanValue != null)
			for (adapter in dynamicPlanValue.types)
				if (adapter.prepared.storage == IRDSManagedWrapper) {
					final tag = adapter.wrapperTag;
					final descriptor = adapter.wrapperDescriptorName;
					final trace = adapter.wrapperTraceName;
					final finalizer = adapter.wrapperFinalizerName;
					if (tag == null || descriptor == null || trace == null || finalizer == null)
						throw new CBodyEmissionError(("managed Dynamic adapter `" + adapter.prepared.id + "` lost descriptor callback names"));
					result.push(new CObjectDescriptorSpec(("wrapper." + adapter.prepared.id), descriptor,
						{type: new CType(TStruct(tag)), declarator: DName(null)}, trace, finalizer, true));
				}
		for (instanceId in classInstanceOrder) {
			final value = classesByInstance.get(instanceId);
			if (value == null || !value.prepared.managedByCollector)
				continue;
			if (value.descriptorName == null)
				throw new CBodyEmissionError('managed class `$instanceId` lost its descriptor');
			result.push(new CObjectDescriptorSpec(("class." + value.prepared.digest), value.descriptorName,
				{type: new CType(TStruct(value.cTag)), declarator: DName(null)}, value.traceName, value.finalizerName, true));
		}
		for (array in arraysByInstance) {
			if (!array.prepared.managedByCollector)
				continue;
			if (array.descriptorName == null || array.traceName == null || array.finalizerName == null)
				throw new CBodyEmissionError(("collector-managed Array `" + array.prepared.instanceId + "` lost descriptor callbacks"));
			result.push(new CObjectDescriptorSpec(("array." + array.prepared.digest), array.descriptorName,
				{type: new CType(TStruct(new CIdentifier("hxc_array_ref"))), declarator: DName(null)}, array.traceName, array.finalizerName, true));
		}
		return result;
	}

	/**
		Trace one immutable recursive node through its active enum constructor.

		Indirect children are exact GC pointers, so the existing collector owns
		cycle detection. This callback never recursively expands their layouts.
	**/
	function enumNodeTraceDefinition(value:CLoweredBodyEnum):CDecl {
		final name = value.nodeTraceName;
		if (name == null)
			throw new CBodyEmissionError(("recursive collector enum `" + value.prepared.instanceId + "` lost its trace name"));
		final objectName = derivedLifecycleName(name, "object");
		final visitName = derivedLifecycleName(name, "visit");
		final contextName = derivedLifecycleName(name, "context");
		final node = EUnary(Dereference, ECast(new CType(TStruct(value.valueTag), [QConst]), DPointer(DName(null), []), EIdentifier(objectName)));
		final statements:Array<CStmt> = [];
		appendManagedTraceStatements(statements, node, IRTInstance(value.prepared.instanceId), visitName, contextName);
		return DFunction({
			storage: [SStatic],
			functionSpecifiers: [],
			returnType: new CType(TVoid),
			declarator: DFunction(DName(name), FPPrototype([
				{type: new CType(TVoid, [QConst]), declarator: DPointer(DName(objectName), []), attributes: []},
				{type: new CType(TNamed(new CIdentifier("hxc_trace_visit_fn"))), declarator: DName(visitName), attributes: []},
				{type: new CType(TVoid), declarator: DPointer(DName(contextName), []), attributes: []}
			], false)),
			body: SBlock(statements),
			attributes: []
		});
	}

	/** Trace exact collector references nested in one generated Dynamic wrapper. */
	function dynamicWrapperTraceDefinition(adapter:CLoweredBodyDynamicType):CDecl {
		final mapping = adapter.prepared.mapping;
		final tag = adapter.wrapperTag;
		final fieldName = adapter.wrapperFieldName;
		final traceName = adapter.wrapperTraceName;
		if (mapping == null || tag == null || fieldName == null || traceName == null)
			return fail(("managed Dynamic adapter `" + adapter.prepared.id + "` lost its trace layout"));
		final objectName = new CIdentifier(traceName.value + "_object");
		final visitName = new CIdentifier(traceName.value + "_visit");
		final contextName = new CIdentifier(traceName.value + "_context");
		final typedName = new CIdentifier(traceName.value + "_typed");
		final statements:Array<CStmt> = [
			SDecl({
				storage: [],
				alignments: [],
				type: new CType(TStruct(tag), [QConst]),
				declarator: DPointer(DName(typedName), []),
				initializer: IExpr(ECast(new CType(TStruct(tag), [QConst]), DPointer(DName(null), []), EIdentifier(objectName))),
				attributes: []
			})
		];
		// Some exact wrappers contain no collector-managed child. Keep the shared
		// callback signature warning-clean without inventing a special descriptor.
		statements.push(ignoreExpression(EIdentifier(typedName)));
		statements.push(ignoreExpression(EIdentifier(visitName)));
		statements.push(ignoreExpression(EIdentifier(contextName)));
		appendManagedTraceStatements(statements, EMember(EIdentifier(typedName), fieldName, true), mapping.irType, visitName, contextName);
		return DFunction({
			storage: [SStatic],
			functionSpecifiers: [],
			returnType: new CType(TVoid),
			declarator: DFunction(DName(traceName), FPPrototype([
				{type: new CType(TVoid, [QConst]), declarator: DPointer(DName(objectName), []), attributes: []},
				{type: new CType(TNamed(new CIdentifier("hxc_trace_visit_fn"))), declarator: DName(visitName), attributes: []},
				{type: new CType(TVoid), declarator: DPointer(DName(contextName), []), attributes: []}
			], false)),
			body: SBlock(statements),
			attributes: []
		});
	}

	/** Release ref-counted values owned by one generated Dynamic wrapper. */
	function dynamicWrapperFinalizerDefinition(adapter:CLoweredBodyDynamicType):CDecl {
		final mapping = adapter.prepared.mapping;
		final tag = adapter.wrapperTag;
		final fieldName = adapter.wrapperFieldName;
		final finalizerName = adapter.wrapperFinalizerName;
		if (mapping == null || tag == null || fieldName == null || finalizerName == null)
			return fail(("managed Dynamic adapter `" + adapter.prepared.id + "` lost its finalizer layout"));
		final objectName = new CIdentifier(finalizerName.value + "_object");
		final typedName = new CIdentifier(finalizerName.value + "_typed");
		final statements:Array<CStmt> = [
			SDecl({
				storage: [],
				alignments: [],
				type: new CType(TStruct(tag)),
				declarator: DPointer(DName(typedName), []),
				initializer: IExpr(ECast(new CType(TStruct(tag)), DPointer(DName(null), []), EIdentifier(objectName))),
				attributes: []
			})
		];
		statements.push(ignoreExpression(EIdentifier(typedName)));
		appendManagedReleases(statements, managedValueOperations(EMember(EIdentifier(typedName), fieldName, true), mapping.irType));
		return DFunction({
			storage: [SStatic],
			functionSpecifiers: [],
			returnType: new CType(TVoid),
			declarator: DFunction(DName(finalizerName), FPPrototype([
				{type: new CType(TVoid), declarator: DPointer(DName(objectName), []), attributes: []}
			], false)),
			body: SBlock(statements),
			attributes: []
		});
	}

	function classTraceDefinition(value:CLoweredBodyClass):CDecl {
		if (value.traceName == null)
			throw new CBodyEmissionError(("managed class `" + value.prepared.instanceId + "` lost its trace function"));
		final objectName = new CIdentifier(value.traceName.value + "_object");
		final visitName = new CIdentifier(value.traceName.value + "_visit");
		final contextName = new CIdentifier(value.traceName.value + "_context");
		final typedName = new CIdentifier(value.traceName.value + "_typed");
		final typed = EIdentifier(typedName);
		final statements:Array<CStmt> = [
			SDecl({
				storage: [],
				alignments: [],
				type: new CType(TStruct(value.cTag), [QConst]),
				declarator: DPointer(DName(typedName), []),
				initializer: IExpr(ECast(new CType(TStruct(value.cTag), [QConst]), DPointer(DName(null), []), EIdentifier(objectName))),
				attributes: []
			})
		];
		appendClassTraceStatements(statements, value.prepared.instanceId, EUnary(Dereference, typed), visitName, contextName);
		return DFunction({
			storage: [SStatic],
			functionSpecifiers: [],
			returnType: new CType(TVoid),
			declarator: DFunction(DName(value.traceName), FPPrototype([
				{type: new CType(TVoid, [QConst]), declarator: DPointer(DName(objectName), []), attributes: []},
				{type: new CType(TNamed(new CIdentifier("hxc_trace_visit_fn"))), declarator: DName(visitName), attributes: []},
				{type: new CType(TVoid), declarator: DPointer(DName(contextName), []), attributes: []}
			], false)),
			body: SBlock(statements),
			attributes: []
		});
	}

	function appendClassTraceStatements(statements:Array<CStmt>, instanceId:String, object:CExpr, visitName:CIdentifier, contextName:CIdentifier):Void {
		final base = classBaseInstances.get(instanceId);
		if (base != null)
			appendClassTraceStatements(statements, base, EMember(object, requireClassBaseMember(instanceId), false), visitName, contextName);
		for (fieldName in requireClassFieldOrder(instanceId)) {
			final type = requireClassFieldType(instanceId, fieldName);
			final field = EMember(object, requireClassFieldName(instanceId, fieldName), false);
			final ownedChild = classOwnedFieldInstances.get(classFieldKey(instanceId, fieldName));
			if (ownedChild == null)
				appendManagedTraceStatements(statements, field, type, visitName, contextName);
			else
				appendClassTraceStatements(statements, ownedChild, field, visitName, contextName);
		}
	}

	/**
		Visit every exact collector pointer reachable through one finite C value.

		This is the heap-container counterpart to HxcIR managed-root projections.
		Tags and optional presence are checked before an overlapping or inactive
		payload is read. A recursive collector node contributes one base pointer;
		its descriptor owns further traversal and the collector detects cycles.
	**/
	function appendManagedTraceStatements(statements:Array<CStmt>, value:CExpr, type:HxcIRTypeRef, visitName:CIdentifier, contextName:CIdentifier):Void {
		final directManaged = switch type {
			case IRTPointer(IRTInstance(target), _) | IRTInstance(target): collectorManagedInstanceIds.exists(target);
			case _: false;
		};
		if (directManaged) {
			statements.push(SIf(EBinary(NotEqual, value, ENull), SExpr(ECall(EIdentifier(visitName), [EIdentifier(contextName), value])), null));
			return;
		}
		final interfaceInstanceId = switch type {
			case IRTInstance(instanceId) if (interfaceLayoutsByInstance.exists(instanceId)): instanceId;
			case _: null;
		};
		if (interfaceInstanceId != null) {
			final layout = requireInterfaceLayout(interfaceInstanceId);
			final object = EMember(value, requireInterfaceObjectMember(layout), false);
			statements.push(SIf(EBinary(NotEqual, object, ENull), SExpr(ECall(EIdentifier(visitName), [EIdentifier(contextName), object])), null));
			return;
		}
		switch type {
			case IRTDynamic:
				// Only the runtime knows whether this value refers to a collected object.
				final object = new CIdentifier("" + visitName.value + "_dynamic_" + (dynamicTraceTemporaryCounter++));
				statements.push(SBlock([
					SDecl({
						storage: [],
						alignments: [],
						type: new CType(TVoid, [QConst]),
						declarator: DPointer(DName(object), [QVolatile]),
						initializer: IExpr(ENull),
						attributes: []
					}),
					SIf(EBinary(LogicalAnd,
						EBinary(Equal,
							ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNDynamicManagedPayload)),
								[EUnary(AddressOf, value), EUnary(AddressOf, EIdentifier(object))]),
							EIdentifier(CBodyRuntimeNames.identifier(CBRNStatusOk))),
						EBinary(NotEqual, EIdentifier(object), ENull)),
						SExpr(ECall(EIdentifier(visitName), [EIdentifier(contextName), EIdentifier(object)])), null)
				]));
			case IRTAtomic(element):
				final temporaryName = new CIdentifier("" + visitName.value + "_atomic_" + (atomicTraceTemporaryCounter++));
				final nested:Array<CStmt> = [];
				appendManagedTraceStatements(nested, EIdentifier(temporaryName), element, visitName, contextName);
				if (nested.length > 0) {
					final declaration = typedDeclarator(element, DName(temporaryName));
					statements.push(SDecl({
						storage: [],
						alignments: [],
						type: declaration.type,
						declarator: declaration.declarator,
						initializer: IExpr(ECall(EIdentifier(new CIdentifier("atomic_load_explicit")),
							[EUnary(AddressOf, value), EIdentifier(new CIdentifier("memory_order_seq_cst"))])),
						attributes: []
					}));
					for (statement in nested)
						statements.push(statement);
				}
			case IRTInstance(instanceId) if (aggregateFieldOrder.exists(instanceId)):
				for (fieldName in requireAggregateFieldOrder(instanceId))
					appendManagedTraceStatements(statements,
						EMember(value, requireAggregateFieldName(instanceId, fieldName, "managed-trace", instanceId), false),
						requireAggregateFieldIrType(instanceId, fieldName), visitName, contextName);
			case IRTInstance(instanceId) if (enumsByInstance.exists(instanceId) && requireEnumRepresentation(instanceId) == CBECTagged):
				final cases:Array<CCase> = [];
				for (tagName in requireEnumCaseOrder(instanceId)) {
					final body:Array<CStmt> = [];
					for (payloadName in requireEnumPayloadNames(instanceId, tagName)) {
						final payload = EMember(EMember(EMember(value, requireEnumPayloadMember(instanceId), false),
							requireEnumCaseUnionMember(instanceId, tagName), false),
							requireEnumPayloadFieldName(instanceId, tagName, payloadName), false);
						appendManagedTraceStatements(body, payload, requireEnumPayloadFieldType(instanceId, tagName, payloadName), visitName, contextName);
					}
					body.push(SBreak);
					cases.push({values: [EIdentifier(requireEnumCaseDiscriminant(instanceId, tagName))], isDefault: false, body: body});
				}
				statements.push(SSwitch(enumTagExpression(value, instanceId), cases));
			case IRTNullable(_, IRNTagged):
				final optional = requireOptional(type);
				final body:Array<CStmt> = [];
				appendManagedTraceStatements(body, EMember(value, optional.payloadName, false), optional.prepared.payload.irType, visitName, contextName);
				if (body.length > 0)
					statements.push(SIf(EMember(value, optional.presenceName, false), SBlock(body), null));
			case _:
		}
	}

	function arrayTraceDefinition(array:CLoweredBodyArray):CDecl {
		if (array.traceName == null)
			throw new CBodyEmissionError(("collector-managed Array `" + array.prepared.instanceId + "` lost its trace function"));
		final objectName = new CIdentifier(array.traceName.value + "_object");
		final visitName = new CIdentifier(array.traceName.value + "_visit");
		final contextName = new CIdentifier(array.traceName.value + "_context");
		final typedName = new CIdentifier(array.traceName.value + "_typed");
		final indexName = new CIdentifier(array.traceName.value + "_index");
		final typed = EIdentifier(typedName);
		final value = EMember(typed, CBodyRuntimeNames.identifier(CBRNArrayValueMember), true);
		final storage = EMember(EMember(value, new CIdentifier("storage"), false), new CIdentifier("memory"), false);
		final element = typedDeclarator(array.prepared.element.irType, DName(null));
		final elementStorage = storagePointerDeclarator(element, true);
		final elements = ECast(elementStorage.type, elementStorage.declarator, storage);
		final loop:Array<CStmt> = [];
		appendManagedTraceStatements(loop, EIndex(elements, EIdentifier(indexName)), array.prepared.element.irType, visitName, contextName);
		loop.push(SExpr(EUnary(PostIncrement, EIdentifier(indexName))));
		return DFunction({
			storage: [SStatic],
			functionSpecifiers: [],
			returnType: new CType(TVoid),
			declarator: DFunction(DName(array.traceName), FPPrototype([
				{type: new CType(TVoid, [QConst]), declarator: DPointer(DName(objectName), []), attributes: []},
				{type: new CType(TNamed(new CIdentifier("hxc_trace_visit_fn"))), declarator: DName(visitName), attributes: []},
				{type: new CType(TVoid), declarator: DPointer(DName(contextName), []), attributes: []}
			], false)),
			body: SBlock([
				SDecl({
					storage: [],
					alignments: [],
					type: new CType(TStruct(new CIdentifier("hxc_array_ref")), [QConst]),
					declarator: DPointer(DName(typedName), []),
					initializer: IExpr(ECast(new CType(TStruct(new CIdentifier("hxc_array_ref")), [QConst]), DPointer(DName(null), []),
						EIdentifier(objectName))),
					attributes: []
				}),
				SDecl({
					storage: [],
					alignments: [],
					type: new CType(TSizeT),
					declarator: DName(indexName),
					initializer: IExpr(EInt(CIntegerLiteral.decimal("0"))),
					attributes: []
				}),
				SWhile(EBinary(Less, EIdentifier(indexName), EMember(value, new CIdentifier("length"), false)), SBlock(loop))
			]),
			attributes: []
		});
	}

	function classFinalizerDefinition(value:CLoweredBodyClass):CDecl {
		if (value.finalizerName == null)
			throw new CBodyEmissionError(("managed class `" + value.prepared.instanceId + "` lost its finalizer function"));
		final objectName = new CIdentifier(value.finalizerName.value + "_object");
		final typedName = new CIdentifier(value.finalizerName.value + "_typed");
		final statements:Array<CStmt> = [
			SDecl({
				storage: [],
				alignments: [],
				type: new CType(TStruct(value.cTag)),
				declarator: DPointer(DName(typedName), []),
				initializer: IExpr(ECast(new CType(TStruct(value.cTag)), DPointer(DName(null), []), EIdentifier(objectName))),
				attributes: []
			})
		];
		appendClassFinalizerStatements(statements, value.prepared.instanceId, EUnary(Dereference, EIdentifier(typedName)));
		return DFunction({
			storage: [SStatic],
			functionSpecifiers: [],
			returnType: new CType(TVoid),
			declarator: DFunction(DName(value.finalizerName), FPPrototype([
				{type: new CType(TVoid), declarator: DPointer(DName(objectName), []), attributes: []}
			], false)),
			body: SBlock(statements),
			attributes: []
		});
	}

	function appendClassFinalizerStatements(statements:Array<CStmt>, instanceId:String, object:CExpr):Void {
		final base = classBaseInstances.get(instanceId);
		if (base != null)
			appendClassFinalizerStatements(statements, base, EMember(object, requireClassBaseMember(instanceId), false));
		for (fieldName in requireClassFieldOrder(instanceId)) {
			final type = requireClassFieldType(instanceId, fieldName);
			final field = EMember(object, requireClassFieldName(instanceId, fieldName), false);
			final ownedChild = classOwnedFieldInstances.get(classFieldKey(instanceId, fieldName));
			if (ownedChild != null) {
				appendClassFinalizerStatements(statements, ownedChild, field);
				continue;
			}
			final managedByCollector = switch type {
				case IRTPointer(IRTInstance(target), _) | IRTInstance(target): collectorManagedInstanceIds.exists(target);
				case _: false;
			};
			final interfaceReference = switch type {
				case IRTInstance(target): interfaceLayoutsByInstance.exists(target);
				case _: false;
			};
			if (managedByCollector || interfaceReference)
				continue;
			appendManagedReleases(statements, managedValueOperations(field, type));
		}
	}

	function arrayFinalizerDefinition(array:CLoweredBodyArray):CDecl {
		if (array.finalizerName == null)
			throw new CBodyEmissionError(("collector-managed Array `" + array.prepared.instanceId + "` lost its finalizer"));
		final objectName = new CIdentifier(array.finalizerName.value + "_object");
		return DFunction({
			storage: [SStatic],
			functionSpecifiers: [],
			returnType: new CType(TVoid),
			declarator: DFunction(DName(array.finalizerName), FPPrototype([
				{type: new CType(TVoid), declarator: DPointer(DName(objectName), []), attributes: []}
			], false)),
			body: SBlock([
				ignoreExpression(ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNArrayDisposeInPlace)), [
					ECast(new CType(TStruct(new CIdentifier("hxc_array_ref"))), DPointer(DName(null), []), EIdentifier(objectName))
				]))
			]),
			attributes: []
		});
	}

	function aggregateRetainDefinition(value:CLoweredBodyAggregate):CDecl {
		final name = requireAggregateLifecycleName(value.retainName, value, "retain");
		final parameter = requireAggregateLifecycleParameter(value.retainParameterName, value, "retain");
		final status = requireAggregateLifecycleStatus(value.retainStatusName, value);
		final recordValue = aggregateLifecycleStorageValue(value, EIdentifier(parameter));
		final operations = managedValueOperations(recordValue, IRTInstance(value.prepared.instanceId));
		final statements:Array<CStmt> = [statusDeclaration(status)];
		for (index in 0...operations.length) {
			statements.push(SExpr(EBinary(Assign, EIdentifier(status), operations[index].retain)));
			final rollback:Array<CStmt> = [];
			var prior = index;
			while (prior != 0) {
				prior--;
				rollback.push(ignoreExpression(operations[prior].release));
			}
			rollback.push(SReturn(EIdentifier(status)));
			statements.push(SIf(EBinary(NotEqual, EIdentifier(status), EIdentifier(CBodyRuntimeNames.identifier(CBRNStatusOk))), SBlock(rollback), null));
		}
		statements.push(SReturn(EIdentifier(CBodyRuntimeNames.identifier(CBRNStatusOk))));
		return DFunction({
			storage: [],
			functionSpecifiers: [],
			returnType: new CType(TNamed(CBodyRuntimeNames.identifier(CBRNStatusType))),
			declarator: DFunction(DName(name), FPPrototype([
				{
					type: new CType(TVoid),
					declarator: DPointer(DName(parameter), []),
					attributes: []
				}
			], false)),
			body: SBlock(statements),
			attributes: []
		});
	}

	function aggregateDestroyDefinition(value:CLoweredBodyAggregate):CDecl {
		final name = requireAggregateLifecycleName(value.destroyName, value, "destroy");
		final parameter = requireAggregateLifecycleParameter(value.destroyParameterName, value, "destroy");
		final recordValue = aggregateLifecycleStorageValue(value, EIdentifier(parameter));
		final operations = managedValueOperations(recordValue, IRTInstance(value.prepared.instanceId));
		final statements:Array<CStmt> = [];
		appendManagedReleases(statements, operations);
		return DFunction({
			storage: [],
			functionSpecifiers: [],
			returnType: new CType(TVoid),
			declarator: DFunction(DName(name), FPPrototype([
				{type: new CType(TVoid), declarator: DPointer(DName(parameter), []), attributes: []}
			], false)),
			body: SBlock(statements),
			attributes: []
		});
	}

	function aggregateLifecycleStorageValue(value:CLoweredBodyAggregate, rawPointer:CExpr):CExpr {
		final type = new CType(TStruct(value.cTag));
		return EUnary(Dereference, ECast(type, DPointer(DName(null), []), rawPointer));
	}

	function optionalRetainDefinition(value:CLoweredBodyOptional):CDecl {
		final name = requireOptionalLifecycleName(value.retainName, value, "retain");
		final parameter = requireOptionalLifecycleParameter(value.retainParameterName, value, "retain");
		final status = requireOptionalLifecycleStatus(value.retainStatusName, value);
		final optionalValue = optionalLifecycleStorageValue(value, EIdentifier(parameter));
		final payload = EMember(optionalValue, value.payloadName, false);
		final statements:Array<CStmt> = [statusDeclaration(status)];
		statements.push(SIf(EUnary(LogicalNot, EMember(optionalValue, value.presenceName, false)),
			SReturn(EIdentifier(CBodyRuntimeNames.identifier(CBRNStatusOk))), null));
		statements.push(SExpr(EBinary(Assign, EIdentifier(status), managedOptionalRetainCall(value, payload))));
		statements.push(SIf(EBinary(NotEqual, EIdentifier(status), EIdentifier(CBodyRuntimeNames.identifier(CBRNStatusOk))), SReturn(EIdentifier(status)),
			null));
		statements.push(SReturn(EIdentifier(CBodyRuntimeNames.identifier(CBRNStatusOk))));
		return DFunction({
			storage: [],
			functionSpecifiers: [],
			returnType: new CType(TNamed(CBodyRuntimeNames.identifier(CBRNStatusType))),
			declarator: DFunction(DName(name), FPPrototype([
				{
					type: new CType(TVoid),
					declarator: DPointer(DName(parameter), []),
					attributes: []
				}
			], false)),
			body: SBlock(statements),
			attributes: []
		});
	}

	function optionalDestroyDefinition(value:CLoweredBodyOptional):CDecl {
		final name = requireOptionalLifecycleName(value.destroyName, value, "destroy");
		final parameter = requireOptionalLifecycleParameter(value.destroyParameterName, value, "destroy");
		final optionalValue = optionalLifecycleStorageValue(value, EIdentifier(parameter));
		final payload = EMember(optionalValue, value.payloadName, false);
		final statements:Array<CStmt> = [
			SIf(EMember(optionalValue, value.presenceName, false), SBlock([SExpr(managedOptionalDestroyCall(value, payload))]), null)
		];
		return DFunction({
			storage: [],
			functionSpecifiers: [],
			returnType: new CType(TVoid),
			declarator: DFunction(DName(name), FPPrototype([
				{type: new CType(TVoid), declarator: DPointer(DName(parameter), []), attributes: []}
			], false)),
			body: SBlock(statements),
			attributes: []
		});
	}

	function optionalLifecycleStorageValue(value:CLoweredBodyOptional, rawPointer:CExpr):CExpr {
		final type = new CType(TStruct(value.cTag));
		return EUnary(Dereference, ECast(type, DPointer(DName(null), []), rawPointer));
	}

	/** Retain the one closed managed payload family selected by this optional. */
	function managedOptionalRetainCall(value:CLoweredBodyOptional, payload:CExpr):CExpr {
		if (value.prepared.payload.bytesValue() != null)
			return ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNBytesRetain)), [payload]);
		final preparedAggregate = value.prepared.payload.aggregateValue();
		if (preparedAggregate != null && preparedAggregate.managedLifetime) {
			final aggregate = aggregatesByInstance.get(preparedAggregate.instanceId);
			if (aggregate == null)
				throw new CBodyEmissionError(("managed optional `" + value.prepared.planId + "` lost finalized record `" + preparedAggregate.instanceId + "`"));
			return ECall(EIdentifier(requireAggregateLifecycleName(aggregate.retainName, aggregate, "retain")), [EUnary(AddressOf, payload)]);
		}
		final preparedEnum = value.prepared.payload.enumValue();
		if (preparedEnum != null && preparedEnum.managedLifetime) {
			final enumValue = enumsByInstance.get(preparedEnum.instanceId);
			if (enumValue == null)
				throw new CBodyEmissionError(("managed optional `" + value.prepared.planId + "` lost finalized enum `" + preparedEnum.instanceId + "`"));
			return ECall(EIdentifier(requireEnumLifecycleName(enumValue.retainName, enumValue, "retain")), [EUnary(AddressOf, payload)]);
		}
		throw new CBodyEmissionError(("managed optional `" + value.prepared.planId + "` lost its managed Bytes, record, or enum payload"));
	}

	/** Destroy the present payload through the same family chosen for retain. */
	function managedOptionalDestroyCall(value:CLoweredBodyOptional, payload:CExpr):CExpr {
		if (value.prepared.payload.bytesValue() != null)
			return ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNBytesRelease)), [payload]);
		final preparedAggregate = value.prepared.payload.aggregateValue();
		if (preparedAggregate != null && preparedAggregate.managedLifetime) {
			final aggregate = aggregatesByInstance.get(preparedAggregate.instanceId);
			if (aggregate == null)
				throw new CBodyEmissionError(("managed optional `" + value.prepared.planId + "` lost finalized record `" + preparedAggregate.instanceId + "`"));
			return ECall(EIdentifier(requireAggregateLifecycleName(aggregate.destroyName, aggregate, "destroy")), [EUnary(AddressOf, payload)]);
		}
		final preparedEnum = value.prepared.payload.enumValue();
		if (preparedEnum != null && preparedEnum.managedLifetime) {
			final enumValue = enumsByInstance.get(preparedEnum.instanceId);
			if (enumValue == null)
				throw new CBodyEmissionError(("managed optional `" + value.prepared.planId + "` lost finalized enum `" + preparedEnum.instanceId + "`"));
			return ECall(EIdentifier(requireEnumLifecycleName(enumValue.destroyName, enumValue, "destroy")), [EUnary(AddressOf, payload)]);
		}
		throw new CBodyEmissionError(("managed optional `" + value.prepared.planId + "` lost its managed Bytes, record, or enum payload"));
	}

	function enumLifecyclePrototype(name:CIdentifier, parameter:CIdentifier, destroy:Bool):CDecl {
		final returnType = destroy ? new CType(TVoid) : new CType(TNamed(CBodyRuntimeNames.identifier(CBRNStatusType)));
		return DPrototype([], [], returnType, DFunction(DName(name), FPPrototype([
			{type: new CType(TVoid), declarator: DPointer(DName(parameter), []), attributes: []}
		], false)), []);
	}

	function enumRecursivePointerPrototype(name:CIdentifier, parameter:CIdentifier, returnsStatus:Bool):CDecl {
		final returnType = returnsStatus ? new CType(TNamed(CBodyRuntimeNames.identifier(CBRNStatusType))) : new CType(TVoid);
		return DPrototype([], [], returnType, DFunction(DName(name), FPPrototype([
			{type: new CType(TVoid), declarator: DPointer(DName(parameter), []), attributes: []}
		], false)), []);
	}

	function enumRetainDefinition(value:CLoweredBodyEnum):CDecl {
		final name = requireEnumLifecycleName(value.retainName, value, "retain");
		final parameter = requireEnumLifecycleParameter(value.retainParameterName, value, "retain");
		final status = requireEnumLifecycleStatus(value.retainStatusName, value);
		final enumValue = enumLifecycleStorageValue(value, EIdentifier(parameter), false);
		final cases:Array<CCase> = [];
		for (tagCase in value.cases) {
			final operations = enumManagedOperations(value, tagCase, enumValue);
			final body:Array<CStmt> = [];
			for (index in 0...operations.length) {
				body.push(SExpr(EBinary(Assign, EIdentifier(status), operations[index].retain)));
				final rollback:Array<CStmt> = [];
				var prior = index;
				while (prior != 0) {
					prior--;
					rollback.push(ignoreExpression(operations[prior].release));
				}
				rollback.push(SReturn(EIdentifier(status)));
				body.push(SIf(EBinary(NotEqual, EIdentifier(status), EIdentifier(CBodyRuntimeNames.identifier(CBRNStatusOk))), SBlock(rollback), null));
			}
			body.push(SBreak);
			cases.push({values: [EIdentifier(tagCase.discriminant)], isDefault: false, body: body});
		}
		final statements:Array<CStmt> = [
			statusDeclaration(status),
			SSwitch(enumTagExpression(enumValue, value.prepared.instanceId), cases),
			SReturn(EIdentifier(CBodyRuntimeNames.identifier(CBRNStatusOk)))
		];
		return DFunction({
			storage: [],
			functionSpecifiers: [],
			returnType: new CType(TNamed(CBodyRuntimeNames.identifier(CBRNStatusType))),
			declarator: DFunction(DName(name), FPPrototype([
				{
					type: new CType(TVoid),
					declarator: DPointer(DName(parameter), []),
					attributes: []
				}
			], false)),
			body: SBlock(statements),
			attributes: []
		});
	}

	function enumDestroyDefinition(value:CLoweredBodyEnum):CDecl {
		final name = requireEnumLifecycleName(value.destroyName, value, "destroy");
		final parameter = requireEnumLifecycleParameter(value.destroyParameterName, value, "destroy");
		final enumValue = enumLifecycleStorageValue(value, EIdentifier(parameter), false);
		final cases:Array<CCase> = [];
		for (tagCase in value.cases) {
			final operations = enumManagedOperations(value, tagCase, enumValue);
			final body:Array<CStmt> = [];
			var index = operations.length;
			while (index != 0) {
				index--;
				body.push(ignoreExpression(operations[index].release));
			}
			body.push(SBreak);
			cases.push({values: [EIdentifier(tagCase.discriminant)], isDefault: false, body: body});
		}
		return DFunction({
			storage: [],
			functionSpecifiers: [],
			returnType: new CType(TVoid),
			declarator: DFunction(DName(name), FPPrototype([
				{type: new CType(TVoid), declarator: DPointer(DName(parameter), []), attributes: []}
			], false)),
			body: SBlock([SSwitch(enumTagExpression(enumValue, value.prepared.instanceId), cases)]),
			attributes: []
		});
	}

	function enumManagedOperations(value:CLoweredBodyEnum, tagCase:reflaxe.c.lowering.CBodyEnum.CLoweredBodyEnumCase,
			enumValue:CExpr):Array<CBodyEmitterManagedOperation> {
		final result:Array<CBodyEmitterManagedOperation> = [];
		for (payload in tagCase.payload) {
			final field = EMember(EMember(EMember(enumValue, requireEnumPayloadMember(value.prepared.instanceId), false),
				requireEnumCaseUnionMember(value.prepared.instanceId, tagCase.prepared.name), false),
				payload.cName, false);
			if (payload.prepared.indirect) {
				final nestedPrepared = payload.prepared.valueType.enumValue();
				final nested = nestedPrepared == null ? null : enumsByInstance.get(nestedPrepared.instanceId);
				if (nested == null || !nested.prepared.recursive)
					throw new CBodyEmissionError(("recursive enum `" + value.prepared.instanceId + "` lost nested payload `" + payload.prepared.name + "`"));
				if (nested.prepared.collectorNode())
					continue;
				result.push({
					retain: ECall(EIdentifier(recursiveCloneName(nested)), [EUnary(AddressOf, field)]),
					release: ECall(EIdentifier(recursiveDestroyName(nested)), [EUnary(AddressOf, field)])
				});
			} else {
				final aggregatePrepared = payload.prepared.valueType.aggregateValue();
				if (aggregatePrepared != null && aggregatePrepared.managedLifetime) {
					final aggregate = aggregatesByInstance.get(aggregatePrepared.instanceId);
					if (aggregate == null)
						throw new CBodyEmissionError(("managed enum `" + value.prepared.instanceId + "` lost record payload `"
							+ aggregatePrepared.instanceId + "`"));
					result.push({
						retain: ECall(EIdentifier(requireAggregateLifecycleName(aggregate.retainName, aggregate, "retain")), [EUnary(AddressOf, field)]),
						release: ECall(EIdentifier(requireAggregateLifecycleName(aggregate.destroyName, aggregate, "destroy")), [EUnary(AddressOf, field)])
					});
					continue;
				}
				for (operation in managedValueOperations(field, payload.prepared.storageType()))
					result.push(operation);
			}
		}
		return result;
	}

	/** Deep-copy one unique recursive enum node after its containing value was copied. */
	function enumRecursiveCloneDefinition(value:CLoweredBodyEnum):CDecl {
		final name = recursiveCloneName(value);
		final parameter = recursiveCloneParameter(value);
		final typedSlotName = derivedLifecycleName(name, "typed_slot");
		final sourceName = derivedLifecycleName(name, "source");
		final copyName = derivedLifecycleName(name, "copy");
		final allocatorName = derivedLifecycleName(name, "allocator");
		final statusName = derivedLifecycleName(name, "operation_status");
		final enumType = new CType(TStruct(value.valueTag));
		final typedSlot = EIdentifier(typedSlotName);
		final source = EIdentifier(sourceName);
		final copy = EIdentifier(copyName);
		final allocator = EIdentifier(allocatorName);
		final status = EIdentifier(statusName);
		final statements:Array<CStmt> = [
			SDecl({
				storage: [],
				alignments: [],
				type: enumType,
				declarator: DPointer(DPointer(DName(typedSlotName), []), []),
				initializer: IExpr(ECast(enumType, DPointer(DPointer(DName(null), []), []), EIdentifier(parameter))),
				attributes: []
			}),
			SDecl({
				storage: [],
				alignments: [],
				type: enumType,
				declarator: DPointer(DName(sourceName), []),
				initializer: IExpr(EUnary(Dereference, typedSlot)),
				attributes: []
			}),
			SDecl({
				storage: [],
				alignments: [],
				type: enumType,
				declarator: DPointer(DName(copyName), []),
				initializer: IExpr(ENull),
				attributes: []
			}),
			SDecl({
				storage: [],
				alignments: [],
				type: new CType(TNamed(CBodyRuntimeNames.identifier(CBRNAllocatorType))),
				declarator: DName(allocatorName),
				initializer: IExpr(ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNDefaultAllocator)), [])),
				attributes: []
			}),
			statusDeclaration(statusName),
			SExpr(EBinary(Assign, status,
				ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNAllocate)),
					[
						EUnary(AddressOf, allocator),
						ESizeOfType(enumType, DName(null)),
						EAlignOfType(enumType, DName(null)),
						ECast(new CType(TVoid), DPointer(DPointer(DName(null), []), []), EUnary(AddressOf, copy))
					]))),
			SIf(EBinary(NotEqual, status, EIdentifier(CBodyRuntimeNames.identifier(CBRNStatusOk))), SBlock([SReturn(status)]), null),
			SExpr(EBinary(Assign, EUnary(Dereference, copy), EUnary(Dereference, source))),
			SExpr(EBinary(Assign, status, ECall(EIdentifier(requireEnumLifecycleName(value.retainName, value, "retain")), [copy]))),
			SIf(EBinary(NotEqual, status, EIdentifier(CBodyRuntimeNames.identifier(CBRNStatusOk))), SBlock([
				ignoreExpression(ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNFree)),
					[
						EUnary(AddressOf, allocator),
						copy,
						ESizeOfType(enumType, DName(null)),
						EAlignOfType(enumType, DName(null))
					])),
				SReturn(status)
			]), null),
			SExpr(EBinary(Assign, EUnary(Dereference, typedSlot), copy)),
			SReturn(EIdentifier(CBodyRuntimeNames.identifier(CBRNStatusOk)))
		];
		return DFunction({
			storage: [],
			functionSpecifiers: [],
			returnType: new CType(TNamed(CBodyRuntimeNames.identifier(CBRNStatusType))),
			declarator: DFunction(DName(name), FPPrototype([
				{
					type: new CType(TVoid),
					declarator: DPointer(DName(parameter), []),
					attributes: []
				}
			], false)),
			body: SBlock(statements),
			attributes: []
		});
	}

	/** Destroy and free one unique recursive enum node, then clear its owner slot. */
	function enumRecursiveDestroyDefinition(value:CLoweredBodyEnum):CDecl {
		final name = recursiveDestroyName(value);
		final parameter = recursiveDestroyParameter(value);
		final typedSlotName = derivedLifecycleName(name, "typed_slot");
		final ownedName = derivedLifecycleName(name, "owned");
		final allocatorName = derivedLifecycleName(name, "allocator");
		final enumType = new CType(TStruct(value.valueTag));
		final typedSlot = EIdentifier(typedSlotName);
		final owned = EIdentifier(ownedName);
		final allocator = EIdentifier(allocatorName);
		return DFunction({
			storage: [],
			functionSpecifiers: [],
			returnType: new CType(TVoid),
			declarator: DFunction(DName(name), FPPrototype([
				{type: new CType(TVoid), declarator: DPointer(DName(parameter), []), attributes: []}
			], false)),
			body: SBlock([
				SDecl({
					storage: [],
					alignments: [],
					type: enumType,
					declarator: DPointer(DPointer(DName(typedSlotName), []), []),
					initializer: IExpr(ECast(enumType, DPointer(DPointer(DName(null), []), []), EIdentifier(parameter))),
					attributes: []
				}),
				SDecl({
					storage: [],
					alignments: [],
					type: enumType,
					declarator: DPointer(DName(ownedName), []),
					initializer: IExpr(EUnary(Dereference, typedSlot)),
					attributes: []
				}),
				SDecl({
					storage: [],
					alignments: [],
					type: new CType(TNamed(CBodyRuntimeNames.identifier(CBRNAllocatorType))),
					declarator: DName(allocatorName),
					initializer: IExpr(ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNDefaultAllocator)), [])),
					attributes: []
				}),
				SExpr(ECall(EIdentifier(requireEnumLifecycleName(value.destroyName, value, "destroy")), [owned])),
				ignoreExpression(ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNFree)), [
					      EUnary(AddressOf, allocator),                             owned,
					ESizeOfType(enumType, DName(null)), EAlignOfType(enumType, DName(null))
				])),
				SExpr(EBinary(Assign, EUnary(Dereference, typedSlot), ENull))
			]),
			attributes: []
		});
	}

	static function recursiveCloneName(value:CLoweredBodyEnum):CIdentifier
		return derivedLifecycleName(requireEnumLifecycleName(value.retainName, value, "retain"), "recursive_clone");

	static function recursiveDestroyName(value:CLoweredBodyEnum):CIdentifier
		return derivedLifecycleName(requireEnumLifecycleName(value.destroyName, value, "destroy"), "recursive_destroy");

	static function recursiveCloneParameter(value:CLoweredBodyEnum):CIdentifier
		return derivedLifecycleName(recursiveCloneName(value), "slot");

	static function recursiveDestroyParameter(value:CLoweredBodyEnum):CIdentifier
		return derivedLifecycleName(recursiveDestroyName(value), "slot");

	static function derivedLifecycleName(base:CIdentifier, suffix:String):CIdentifier
		return new CIdentifier(base.value + "_" + suffix);

	function enumLifecycleStorageValue(value:CLoweredBodyEnum, rawPointer:CExpr, readOnly:Bool):CExpr {
		final type = new CType(TStruct(value.valueTag), readOnly ? [QConst] : []);
		return EUnary(Dereference, ECast(type, DPointer(DName(null), []), rawPointer));
	}

	function arrayLifecyclePrototype(name:CIdentifier, parameters:Array<CIdentifier>, destroy:Bool):CDecl {
		final returnType = destroy ? new CType(TVoid) : new CType(TNamed(CBodyRuntimeNames.identifier(CBRNStatusType)));
		return DPrototype([], [], returnType, DFunction(DName(name), FPPrototype(arrayLifecycleParameters(parameters, destroy), false)), []);
	}

	function arrayCopyDefinition(array:CLoweredBodyArray):CDecl {
		final name = requireArrayCallbackName(array.copyName, array, "copy");
		final parameters = requireArrayCallbackParameters(array.copyParameterNames, 3, array, "copy");
		final statusName = requireArrayStatusName(array.copyStatusName, array, "copy");
		final source = arrayElementStorageValue(array, EIdentifier(parameters[2]), true);
		final destination = arrayElementStorageValue(array, EIdentifier(parameters[1]), false);
		final retains:Array<CStmt> = [];
		appendArrayElementRetains(retains, destination, array, statusName);
		final statements:Array<CStmt> = [ignoreExpression(EIdentifier(parameters[0]))];
		appendUsedStatusDeclaration(statements, retains, statusName);
		// Retain the destination copy, not the caller's source. Most managed leaves
		// merely increment a counter, but recursive enum retain replaces pointer
		// fields with deep copies. Mutating a const source would steal its owner.
		statements.push(SExpr(EBinary(Assign, destination, source)));
		for (statement in retains)
			statements.push(statement);
		statements.push(SReturn(EIdentifier(CBodyRuntimeNames.identifier(CBRNStatusOk))));
		return DFunction({
			storage: [],
			functionSpecifiers: [],
			returnType: new CType(TNamed(CBodyRuntimeNames.identifier(CBRNStatusType))),
			declarator: DFunction(DName(name), FPPrototype(arrayLifecycleParameters(parameters, false), false)),
			body: SBlock(statements),
			attributes: []
		});
	}

	function arrayAssignDefinition(array:CLoweredBodyArray):CDecl {
		final name = requireArrayCallbackName(array.assignName, array, "assign");
		final parameters = requireArrayCallbackParameters(array.assignParameterNames, 3, array, "assign");
		final statusName = requireArrayStatusName(array.assignStatusName, array, "assign");
		final source = arrayElementStorageValue(array, EIdentifier(parameters[2]), true);
		final destination = arrayElementStorageValue(array, EIdentifier(parameters[1]), false);
		final statements:Array<CStmt> = [
			ignoreExpression(EIdentifier(parameters[0])),
			SIf(EBinary(Equal, EIdentifier(parameters[1]), EIdentifier(parameters[2])), SReturn(EIdentifier(CBodyRuntimeNames.identifier(CBRNStatusOk))), null)
		];
		// Build a fully retained replacement before touching the old destination.
		// This provides strong failure behavior and lets retain deep-copy fields in
		// place without ever casting away the source callback's const contract.
		final replacementName = derivedLifecycleName(name, "replacement");
		final replacement = EIdentifier(replacementName);
		final retains:Array<CStmt> = [];
		appendArrayElementRetains(retains, replacement, array, statusName);
		appendUsedStatusDeclaration(statements, retains, statusName);
		final replacementType = typedDeclarator(array.prepared.element.irType, DName(replacementName));
		statements.push(SDecl({
			storage: [],
			alignments: [],
			type: replacementType.type,
			declarator: replacementType.declarator,
			initializer: IExpr(source),
			attributes: []
		}));
		for (statement in retains)
			statements.push(statement);
		appendArrayElementReleases(statements, destination, array);
		statements.push(SExpr(EBinary(Assign, destination, replacement)));
		statements.push(SReturn(EIdentifier(CBodyRuntimeNames.identifier(CBRNStatusOk))));
		return DFunction({
			storage: [],
			functionSpecifiers: [],
			returnType: new CType(TNamed(CBodyRuntimeNames.identifier(CBRNStatusType))),
			declarator: DFunction(DName(name), FPPrototype(arrayLifecycleParameters(parameters, false), false)),
			body: SBlock(statements),
			attributes: []
		});
	}

	function arrayDestroyDefinition(array:CLoweredBodyArray):CDecl {
		final name = requireArrayCallbackName(array.destroyName, array, "destroy");
		final parameters = requireArrayCallbackParameters(array.destroyParameterNames, 2, array, "destroy");
		final element = arrayElementStorageValue(array, EIdentifier(parameters[1]), false);
		final statements:Array<CStmt> = [ignoreExpression(EIdentifier(parameters[0]))];
		final releases:Array<CStmt> = [];
		appendArrayElementReleases(releases, element, array);
		appendReleasesOrUnusedElement(statements, releases, parameters[1]);
		return DFunction({
			storage: [],
			functionSpecifiers: [],
			returnType: new CType(TVoid),
			declarator: DFunction(DName(name), FPPrototype(arrayLifecycleParameters(parameters, true), false)),
			body: SBlock(statements),
			attributes: []
		});
	}

	/** Construct one owned StringMap slot or lookup result from a borrowed value. */
	function stringMapCopyDefinition(map:CLoweredBodyStringMap):CDecl {
		final name = requireStringMapCallbackName(map.copyName, map, "copy");
		final parameters = requireStringMapCallbackParameters(map.copyParameterNames, 3, map, "copy");
		final statusName = requireStringMapStatusName(map.copyStatusName, map, "copy");
		final source = stringMapValueStorage(map, EIdentifier(parameters[2]), true);
		final destination = stringMapValueStorage(map, EIdentifier(parameters[1]), false);
		final retains:Array<CStmt> = [];
		appendManagedRetains(retains, managedValueOperations(destination, map.prepared.value.irType), statusName);
		final statements:Array<CStmt> = [ignoreExpression(EIdentifier(parameters[0]))];
		appendUsedStatusDeclaration(statements, retains, statusName);
		statements.push(SExpr(EBinary(Assign, destination, source)));
		for (statement in retains)
			statements.push(statement);
		statements.push(SReturn(EIdentifier(CBodyRuntimeNames.identifier(CBRNStatusOk))));
		return DFunction({
			storage: [],
			functionSpecifiers: [],
			returnType: new CType(TNamed(CBodyRuntimeNames.identifier(CBRNStatusType))),
			declarator: DFunction(DName(name), FPPrototype(arrayLifecycleParameters(parameters, false), false)),
			body: SBlock(statements),
			attributes: []
		});
	}

	/**
		Replace one StringMap slot only after a complete retained copy exists.

		The temporary is important when old and new records share a nested Array:
		retaining first prevents release of the old slot from destroying storage
		that the replacement still needs.
	**/
	function stringMapAssignDefinition(map:CLoweredBodyStringMap):CDecl {
		final name = requireStringMapCallbackName(map.assignName, map, "assign");
		final parameters = requireStringMapCallbackParameters(map.assignParameterNames, 3, map, "assign");
		final statusName = requireStringMapStatusName(map.assignStatusName, map, "assign");
		final source = stringMapValueStorage(map, EIdentifier(parameters[2]), true);
		final destination = stringMapValueStorage(map, EIdentifier(parameters[1]), false);
		final replacementName = derivedLifecycleName(name, "replacement");
		final replacement = EIdentifier(replacementName);
		final replacementType = typedDeclarator(map.prepared.value.irType, DName(replacementName));
		final statements:Array<CStmt> = [
			ignoreExpression(EIdentifier(parameters[0])),
			SIf(EBinary(Equal, EIdentifier(parameters[1]), EIdentifier(parameters[2])), SReturn(EIdentifier(CBodyRuntimeNames.identifier(CBRNStatusOk))), null),
		];
		final retains:Array<CStmt> = [];
		appendManagedRetains(retains, managedValueOperations(replacement, map.prepared.value.irType), statusName);
		appendUsedStatusDeclaration(statements, retains, statusName);
		statements.push(SDecl({
			storage: [],
			alignments: [],
			type: replacementType.type,
			declarator: replacementType.declarator,
			initializer: IExpr(source),
			attributes: []
		}));
		for (statement in retains)
			statements.push(statement);
		appendManagedReleases(statements, managedValueOperations(destination, map.prepared.value.irType));
		statements.push(SExpr(EBinary(Assign, destination, replacement)));
		statements.push(SReturn(EIdentifier(CBodyRuntimeNames.identifier(CBRNStatusOk))));
		return DFunction({
			storage: [],
			functionSpecifiers: [],
			returnType: new CType(TNamed(CBodyRuntimeNames.identifier(CBRNStatusType))),
			declarator: DFunction(DName(name), FPPrototype(arrayLifecycleParameters(parameters, false), false)),
			body: SBlock(statements),
			attributes: []
		});
	}

	/** Release every managed field owned by one live StringMap value slot. */
	function stringMapDestroyDefinition(map:CLoweredBodyStringMap):CDecl {
		final name = requireStringMapCallbackName(map.destroyName, map, "destroy");
		final parameters = requireStringMapCallbackParameters(map.destroyParameterNames, 2, map, "destroy");
		final value = stringMapValueStorage(map, EIdentifier(parameters[1]), false);
		final statements:Array<CStmt> = [ignoreExpression(EIdentifier(parameters[0]))];
		final releases:Array<CStmt> = [];
		appendManagedReleases(releases, managedValueOperations(value, map.prepared.value.irType));
		appendReleasesOrUnusedElement(statements, releases, parameters[1]);
		return DFunction({
			storage: [],
			functionSpecifiers: [],
			returnType: new CType(TVoid),
			declarator: DFunction(DName(name), FPPrototype(arrayLifecycleParameters(parameters, true), false)),
			body: SBlock(statements),
			attributes: []
		});
	}

	/**
		Declare the status variable of a lifecycle callback only when a retain uses it.

		The collector owns some elements, such as the inner arrays of
		`Array<Array<Item>>`. Their callbacks copy a pointer and retain nothing, and a
		strict C compiler rejects a variable without a use.
	**/
	static function appendUsedStatusDeclaration(statements:Array<CStmt>, retains:Array<CStmt>, statusName:CIdentifier):Void {
		if (retains.length != 0)
			statements.push(statusDeclaration(statusName));
	}

	/** Release a stored element, or mark the parameter as unused when the collector owns the element. */
	static function appendReleasesOrUnusedElement(statements:Array<CStmt>, releases:Array<CStmt>, elementName:CIdentifier):Void {
		if (releases.length == 0)
			statements.push(ignoreExpression(EIdentifier(elementName)));
		for (statement in releases)
			statements.push(statement);
	}

	function appendManagedRetains(statements:Array<CStmt>, operations:Array<CBodyEmitterManagedOperation>, statusName:CIdentifier):Void {
		for (index in 0...operations.length) {
			statements.push(SExpr(EBinary(Assign, EIdentifier(statusName), operations[index].retain)));
			final rollback:Array<CStmt> = [];
			var prior = index;
			while (prior != 0) {
				prior--;
				rollback.push(ignoreExpression(operations[prior].release));
			}
			rollback.push(SReturn(EIdentifier(statusName)));
			statements.push(SIf(EBinary(NotEqual, EIdentifier(statusName), EIdentifier(CBodyRuntimeNames.identifier(CBRNStatusOk))), SBlock(rollback), null));
		}
	}

	function appendArrayElementRetains(statements:Array<CStmt>, value:CExpr, array:CLoweredBodyArray, statusName:CIdentifier):Void {
		switch array.prepared.lifecycle {
			case CBAELEnum(enumValue):
				final lowered = enumsByInstance.get(enumValue.instanceId);
				if (lowered == null)
					throw new CBodyEmissionError(("managed Array `" + array.prepared.semanticKey + "` lost enum `" + enumValue.instanceId + "`"));
				statements.push(SExpr(EBinary(Assign, EIdentifier(statusName),
					ECall(EIdentifier(requireEnumLifecycleName(lowered.retainName, lowered, "retain")), [EUnary(AddressOf, value)]))));
				statements.push(SIf(EBinary(NotEqual, EIdentifier(statusName), EIdentifier(CBodyRuntimeNames.identifier(CBRNStatusOk))),
					SReturn(EIdentifier(statusName)), null));
			case _:
				appendManagedRetains(statements, managedValueOperations(value, array.prepared.element.irType), statusName);
		}
	}

	function appendArrayElementReleases(statements:Array<CStmt>, value:CExpr, array:CLoweredBodyArray):Void {
		switch array.prepared.lifecycle {
			case CBAELEnum(enumValue):
				final lowered = enumsByInstance.get(enumValue.instanceId);
				if (lowered == null)
					throw new CBodyEmissionError(("managed Array `" + array.prepared.semanticKey + "` lost enum `" + enumValue.instanceId + "`"));
				statements.push(SExpr(ECall(EIdentifier(requireEnumLifecycleName(lowered.destroyName, lowered, "destroy")), [EUnary(AddressOf, value)])));
			case _:
				appendManagedReleases(statements, managedValueOperations(value, array.prepared.element.irType));
		}
	}

	function appendManagedReleases(statements:Array<CStmt>, operations:Array<CBodyEmitterManagedOperation>):Void {
		var index = operations.length;
		while (index != 0) {
			index--;
			statements.push(ignoreExpression(operations[index].release));
		}
	}

	function managedValueOperations(value:CExpr, type:HxcIRTypeRef):Array<CBodyEmitterManagedOperation> {
		return switch type {
			case IRTManagedString: [
					{
						retain: ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNStringRetain)), [value]),
						release: ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNStringRelease)), [EUnary(AddressOf, value)])
					}
				];
			case IRTInstance(instanceId) if (bytesInstanceIds.exists(instanceId)): [
					{
						retain: ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNBytesRetain)), [value]),
						release: ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNBytesRelease)), [value])
					}
				];
			case IRTInstance(instanceId) if (arrayElementTypes.exists(instanceId)):
				final array = arraysByInstance.get(instanceId);
				if (array != null && array.prepared.managedByCollector) []; else [
					{
						retain: ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNArrayRetain)), [value]),
						release: ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNArrayRelease)), [value])
					}
				];
			case IRTInstance(instanceId) if (stringMapValueTypes.exists(instanceId)): [
					{
						retain: ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNStringMapRetain)), [value]),
						release: ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNStringMapRelease)), [value])
					}
				];
			case IRTInstance(instanceId) if (iteratorElementTypes.exists(instanceId)): [
					{
						retain: ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNIteratorRetain)), [value]),
						release: ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNIteratorRelease)), [value])
					}
				];
			case IRTInstance(instanceId) if (intMapInstanceIds.exists(instanceId)): [
					{
						retain: ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNIntMapRetain)), [value]),
						release: ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNIntMapRelease)), [value])
					}
				];
			case IRTInstance(instanceId) if (enumRepresentations.get(instanceId) == CBECNative): [];
			case IRTInstance(instanceId) if (enumsByInstance.exists(instanceId)):
				final nested = enumsByInstance.get(instanceId);
				if (nested == null || !nested.prepared.managedLifetime) []; else [
					{
						retain: ECall(EIdentifier(requireEnumLifecycleName(nested.retainName, nested, "retain")), [EUnary(AddressOf, value)]),
						release: ECall(EIdentifier(requireEnumLifecycleName(nested.destroyName, nested, "destroy")), [EUnary(AddressOf, value)])
					}
				];
			case IRTInstance(instanceId) if (aggregateFieldOrder.exists(instanceId)):
				final result:Array<CBodyEmitterManagedOperation> = [];
				for (fieldName in requireAggregateFieldOrder(instanceId)) {
					final field = EMember(value, requireAggregateFieldName(instanceId, fieldName, "array-lifecycle", instanceId), false);
					for (operation in managedValueOperations(field, requireAggregateFieldIrType(instanceId, fieldName)))
						result.push(operation);
				}
				result;
			case IRTNullable(_, IRNTagged):
				final optional = requireOptional(type);
				if (!optional.prepared.managedLifetime) []; else [
					{
						retain: ECall(EIdentifier(requireOptionalLifecycleName(optional.retainName, optional, "retain")), [EUnary(AddressOf, value)]),
						release: ECall(EIdentifier(requireOptionalLifecycleName(optional.destroyName, optional, "destroy")), [EUnary(AddressOf, value)])
					}
				];
			case IRTInstance(instanceId) if (interfaceLayoutsByInstance.exists(instanceId)): [];
			// The collector owns what a Dynamic value refers to, so a copy needs no work.
			case IRTDynamic: [];
			case IRTBool | IRTInt(_, _) | IRTAbiInteger(_) | IRTFloat(_) | IRTString | IRTCString | IRTPointer(_, _) | IRTFunction(_, _) |
				IRTFixedArray(_, _, _) | IRTSpan(_, _): [];
			case _:
				throw new CBodyEmissionError(("managed Array element lifecycle reached unsupported nested type `" + (typeKey(type)) + "`"));
		};
	}

	function arrayElementStorageValue(array:CLoweredBodyArray, rawPointer:CExpr, readOnly:Bool):CExpr {
		final element = typedDeclarator(array.prepared.element.irType, DName(null));
		final storage = storagePointerDeclarator(element, readOnly);
		return EUnary(Dereference, ECast(storage.type, storage.declarator, rawPointer));
	}

	function stringMapValueStorage(map:CLoweredBodyStringMap, rawPointer:CExpr, readOnly:Bool):CExpr {
		final value = typedDeclarator(map.prepared.value.irType, DName(null));
		final storage = storagePointerDeclarator(value, readOnly);
		return EUnary(Dereference, ECast(storage.type, storage.declarator, rawPointer));
	}

	/**
		Build the typed pointer used to read or write one erased container slot.

		Runtime callbacks receive storage as `void *` or `const void *`, but the
		generated helper must recover the exact element type before dereferencing
		it. For a by-value element such as a record, read-only storage is
		`const Record *`: the record itself is const. For a pointer-valued element
		such as `Array<Int>`, it is `ArrayRef * const *`: the stored pointer value
		is const, not the Array object it points at. Putting `const` on the base
		struct would instead create `const ArrayRef **`, which both changes the
		pointee contract and triggers Clang's `-Wcast-qual` diagnostic.
		A stored function pointer follows the same rule: the slot is
		`Result (* const *)(Arguments)`, not a function that returns `const Result *`.

		The extra outer `DPointer` represents the address of the container slot.
		C declarator qualifiers live on that pointer when the stored value already
		has pointer shape; direct values keep the qualifier on their base type.
	**/
	static function storagePointerDeclarator(value:CTypedDeclarator, readOnly:Bool):CTypedDeclarator {
		switch value.declarator {
			case DFunction(DGroup(DPointer(inner, qualifiers)), parameters):
				// Insert the slot-address pointer inside the function declarator's
				// required group. Wrapping the complete declarator would change the
				// function's result type instead of adding one pointer level.
				return {
					type: value.type,
					declarator: DFunction(DGroup(DPointer(DPointer(inner, qualifiers), readOnly ? [QConst] : [])), parameters)
				};
			case _:
		}
		if (!readOnly)
			return {type: value.type, declarator: DPointer(value.declarator, [])};
		return switch value.declarator {
			case DPointer(_, _):
				{type: value.type, declarator: DPointer(value.declarator, [QConst])};
			case _:
				final qualifiers = value.type.qualifiers.copy();
				if (!qualifiers.contains(QConst))
					qualifiers.push(QConst);
				{
					type: new CType(value.type.spec, qualifiers),
					declarator: DPointer(value.declarator, [])
				};
		};
	}

	static function arrayLifecycleParameters(names:Array<CIdentifier>, destroy:Bool):Array<CParam> {
		final expected = destroy ? 2 : 3;
		if (names.length != expected)
			throw new CBodyEmissionError(("Array element callback expected " + expected + " finalized parameters but received " + names.length));
		final result:Array<CParam> = [
			{type: new CType(TVoid), declarator: DPointer(DName(names[0]), []), attributes: []},
			{type: new CType(TVoid), declarator: DPointer(DName(names[1]), []), attributes: []}
		];
		if (!destroy)
			result.push({type: new CType(TVoid, [QConst]), declarator: DPointer(DName(names[2]), []), attributes: []});
		return result;
	}

	/** Declare one erased runtime callback backed by an exact typed comparator. */
	function arraySortAdapterPrototype(array:CLoweredBodyArray):CDecl {
		final name = requireArraySortAdapterName(array);
		return DPrototype([], [], new CType(TInt(32, true)), DFunction(DName(name), FPPrototype(arraySortAdapterParameters(array), false)), []);
	}

	/**
		Recover a typed Haxe comparator and typed element borrows at the hxrt edge.

		The context points to a caller-local function-pointer object. This extra
		level of indirection keeps strict C portable: ISO C does not promise that a
		function pointer itself can be converted to `void *`.
	**/
	function arraySortAdapterDefinition(array:CLoweredBodyArray):CDecl {
		final name = requireArraySortAdapterName(array);
		final parameters = array.sortAdapterParameterNames;
		if (parameters.length != 3)
			throw new CBodyEmissionError(("Array sort adapter `" + array.prepared.semanticKey + "` lost its three parameters"));
		final functionType = IRTFunction([array.prepared.element.irType, array.prepared.element.irType], IRTInt(32, true));
		final pointerToCallable = typedDeclarator(functionType, DPointer(DName(null), []));
		final callable = EUnary(Dereference, ECast(pointerToCallable.type, pointerToCallable.declarator, EIdentifier(parameters[0])));
		final left = arrayElementStorageValue(array, EIdentifier(parameters[1]), true);
		final right = arrayElementStorageValue(array, EIdentifier(parameters[2]), true);
		return DFunction({
			storage: [],
			functionSpecifiers: [],
			returnType: new CType(TInt(32, true)),
			declarator: DFunction(DName(name), FPPrototype(arraySortAdapterParameters(array), false)),
			body: SBlock([SReturn(ECall(callable, [left, right]))]),
			attributes: []
		});
	}

	function arraySortAdapterParameters(array:CLoweredBodyArray):Array<CParam> {
		final names = array.sortAdapterParameterNames;
		if (names.length != 3)
			throw new CBodyEmissionError(("Array sort adapter `" + array.prepared.semanticKey + "` expected three finalized parameters"));
		return [
			{type: new CType(TVoid), declarator: DPointer(DName(names[0]), []), attributes: []},
			{type: new CType(TVoid, [QConst]), declarator: DPointer(DName(names[1]), []), attributes: []},
			{type: new CType(TVoid, [QConst]), declarator: DPointer(DName(names[2]), []), attributes: []}
		];
	}

	static function requireArraySortAdapterName(array:CLoweredBodyArray):CIdentifier {
		if (array.sortAdapterName == null)
			throw new CBodyEmissionError(("Array `" + array.prepared.semanticKey + "` lost its sort adapter name"));
		return array.sortAdapterName;
	}

	static function statusDeclaration(name:CIdentifier):CStmt
		return SDecl({
			storage: [],
			alignments: [],
			type: new CType(TNamed(CBodyRuntimeNames.identifier(CBRNStatusType))),
			declarator: DName(name),
			initializer: null,
			attributes: []
		});

	static function ignoreExpression(value:CExpr):CStmt
		return SExpr(ECast(new CType(TVoid), DName(null), value));

	function canonicalManagedArrays():Array<CLoweredBodyArray> {
		final result = [for (value in arraysByInstance) if (value.hasLifecycle()) value];
		result.sort((left, right) -> compareUtf8(left.prepared.digest, right.prepared.digest));
		return result;
	}

	function canonicalSortableArrays():Array<CLoweredBodyArray> {
		final result = [for (value in arraysByInstance) if (value.sortAdapterName != null) value];
		result.sort((left, right) -> compareUtf8(left.prepared.digest, right.prepared.digest));
		return result;
	}

	function canonicalManagedStringMaps():Array<CLoweredBodyStringMap> {
		final result = [for (value in stringMapsByInstance) if (value.hasLifecycle()) value];
		result.sort((left, right) -> compareUtf8(left.prepared.digest, right.prepared.digest));
		return result;
	}

	function canonicalTypedMaps():Array<CLoweredBodyTypedMap> {
		final result = [for (value in typedMapsByInstance) value];
		result.sort((left, right) -> compareUtf8(left.prepared.digest, right.prepared.digest));
		return result;
	}

	function canonicalManagedAggregates():Array<CLoweredBodyAggregate> {
		final result:Array<CLoweredBodyAggregate> = [];
		for (instanceId in aggregateInstanceOrder) {
			final value = aggregatesByInstance.get(instanceId);
			if (value != null && value.prepared.managedLifetime)
				result.push(value);
		}
		return result;
	}

	function canonicalManagedEnums():Array<CLoweredBodyEnum> {
		final result = [for (value in enumsByInstance) if (value.prepared.managedLifetime) value];
		result.sort((left, right) -> compareUtf8(left.prepared.digest, right.prepared.digest));
		return result;
	}

	function canonicalManagedOptionals():Array<CLoweredBodyOptional> {
		final result:Array<CLoweredBodyOptional> = [];
		for (planId in optionalPlanOrder) {
			final value = optionalsByPlan.get(planId);
			if (value != null && value.prepared.managedLifetime)
				result.push(value);
		}
		return result;
	}

	static function requireEnumLifecycleName(name:Null<CIdentifier>, value:CLoweredBodyEnum, operation:String):CIdentifier {
		if (name == null)
			throw new CBodyEmissionError(("managed enum `" + value.prepared.instanceId + "` lost its " + operation + " helper name"));
		return name;
	}

	static function requireAggregateLifecycleName(name:Null<CIdentifier>, value:CLoweredBodyAggregate, operation:String):CIdentifier {
		if (name == null)
			throw new CBodyEmissionError(("managed aggregate `" + value.prepared.instanceId + "` lost its " + operation + " helper name"));
		return name;
	}

	static function requireAggregateLifecycleParameter(name:Null<CIdentifier>, value:CLoweredBodyAggregate, operation:String):CIdentifier {
		if (name == null)
			throw new CBodyEmissionError(("managed aggregate `" + value.prepared.instanceId + "` lost its " + operation + " parameter name"));
		return name;
	}

	static function requireAggregateLifecycleStatus(name:Null<CIdentifier>, value:CLoweredBodyAggregate):CIdentifier {
		if (name == null)
			throw new CBodyEmissionError(("managed aggregate `" + value.prepared.instanceId + "` lost its retain status local"));
		return name;
	}

	static function requireOptionalLifecycleName(name:Null<CIdentifier>, value:CLoweredBodyOptional, operation:String):CIdentifier {
		if (name == null)
			throw new CBodyEmissionError(("managed optional `" + value.prepared.planId + "` lost its " + operation + " helper name"));
		return name;
	}

	static function requireOptionalLifecycleParameter(name:Null<CIdentifier>, value:CLoweredBodyOptional, operation:String):CIdentifier {
		if (name == null)
			throw new CBodyEmissionError(("managed optional `" + value.prepared.planId + "` lost its " + operation + " parameter name"));
		return name;
	}

	static function requireOptionalLifecycleStatus(name:Null<CIdentifier>, value:CLoweredBodyOptional):CIdentifier {
		if (name == null)
			throw new CBodyEmissionError(("managed optional `" + value.prepared.planId + "` lost its retain status local"));
		return name;
	}

	static function requireEnumLifecycleParameter(name:Null<CIdentifier>, value:CLoweredBodyEnum, operation:String):CIdentifier {
		if (name == null)
			throw new CBodyEmissionError(("managed enum `" + value.prepared.instanceId + "` lost its " + operation + " parameter name"));
		return name;
	}

	static function requireEnumLifecycleStatus(name:Null<CIdentifier>, value:CLoweredBodyEnum):CIdentifier {
		if (name == null)
			throw new CBodyEmissionError(("managed enum `" + value.prepared.instanceId + "` lost its retain status local"));
		return name;
	}

	function requireEnumArrayLifecycle(implementationId:String, actionId:String, functionId:String):CBodyEmitterEnumArrayLifecycle {
		final value = enumArrayLifecycles.get(implementationId);
		if (value == null)
			throw new CBodyEmissionError('program-local enum lifecycle `$implementationId` for `$actionId` in `$functionId` is not finalized');
		return value;
	}

	function programLocalLifecycle(implementationId:String, actionId:String, functionId:String):CBodyEmitterProgramLocalLifecycle {
		final aggregate = aggregateLifecycles.get(implementationId);
		if (aggregate != null)
			return aggregate;
		final optional = optionalLifecycles.get(implementationId);
		if (optional != null)
			return {
				instanceId: typeKey(optional.type),
				retainName: optional.retainName,
				destroyName: optional.destroyName
			};
		return requireEnumArrayLifecycle(implementationId, actionId, functionId);
	}

	static function requireArrayCallbackName(name:Null<CIdentifier>, array:CLoweredBodyArray, operation:String):CIdentifier {
		if (name == null)
			throw new CBodyEmissionError(("managed Array `" + array.prepared.semanticKey + "` lost its " + operation + " callback name"));
		return name;
	}

	static function requireArrayCallbackParameters(names:Array<CIdentifier>, expected:Int, array:CLoweredBodyArray, operation:String):Array<CIdentifier> {
		if (names.length != expected)
			throw new CBodyEmissionError(("managed Array `" + array.prepared.semanticKey + "` lost its " + operation + " callback parameters"));
		return names;
	}

	static function requireArrayStatusName(name:Null<CIdentifier>, array:CLoweredBodyArray, operation:String):CIdentifier {
		if (name == null)
			throw new CBodyEmissionError(("managed Array `" + array.prepared.semanticKey + "` lost its " + operation + " callback status local"));
		return name;
	}

	static function requireStringMapCallbackName(name:Null<CIdentifier>, map:CLoweredBodyStringMap, operation:String):CIdentifier {
		if (name == null)
			throw new CBodyEmissionError(("managed StringMap `" + map.prepared.semanticKey + "` lost its " + operation + " callback name"));
		return name;
	}

	static function requireStringMapCallbackParameters(names:Array<CIdentifier>, expected:Int, map:CLoweredBodyStringMap, operation:String):Array<CIdentifier> {
		if (names.length != expected)
			throw new CBodyEmissionError(("managed StringMap `" + map.prepared.semanticKey + "` lost its " + operation + " callback parameters"));
		return names;
	}

	static function requireStringMapStatusName(name:Null<CIdentifier>, map:CLoweredBodyStringMap, operation:String):CIdentifier {
		if (name == null)
			throw new CBodyEmissionError(("managed StringMap `" + map.prepared.semanticKey + "` lost its " + operation + " callback status local"));
		return name;
	}

	public function virtualTableObjectDeclarations():Array<CDecl> {
		final result:Array<CDecl> = [];
		final ids = [for (id in virtualTables.keys()) id];
		ids.sort(compareUtf8);
		for (id in ids) {
			final table = requireVirtualTable(id);
			result.push(DVariable({
				storage: [SExtern],
				alignments: [],
				type: new CType(TStruct(table.layout.cTag), [QConst]),
				declarator: DName(table.cName),
				initializer: null,
				attributes: []
			}));
		}
		return result;
	}

	public function virtualTableObjects(functionNames:Map<String, CIdentifier>):Array<CDecl> {
		final result:Array<CDecl> = [];
		final ids = [for (id in virtualTables.keys()) id];
		ids.sort(compareUtf8);
		for (id in ids) {
			final table = requireVirtualTable(id);
			final initializers:Array<CInitializerItem> = [];
			for (entry in table.entries) {
				final implementation:CExpr = if (entry.implementationFunctionId == null && entry.thunk == null) {
					EInt(CIntegerLiteral.decimal("0"));
				} else if (entry.thunk != null) {
					EIdentifier(entry.thunk.cName);
				} else {
					EIdentifier(requireFunctionName(functionNames, entry.implementationFunctionId, 'virtual table `$id`'));
				};
				initializers.push({designators: [DField(entry.slot.cMember)], value: IExpr(implementation)});
			}
			result.push(DVariable({
				storage: [],
				alignments: [],
				type: new CType(TStruct(table.layout.cTag), [QConst]),
				declarator: DName(table.cName),
				initializer: IList(initializers),
				attributes: []
			}));
		}
		return result;
	}

	public function virtualThunkDefinitions(functionNames:Map<String, CIdentifier>):Array<CDecl> {
		final result:Array<CDecl> = [];
		for (thunk in virtualThunks) {
			final declaration = virtualThunkDeclarator(thunk, DFunction(DName(thunk.cName), FPPrototype(virtualThunkParameters(thunk), false)));
			// The adapter receives the address of the complete object. The class that
			// owns the selected method starts at the same address.
			final objectSlot = thunk.objectSlot;
			final implementationReceiver = typedDeclarator(IRTPointer(IRTInstance(objectSlot == null ? thunk.implementationOwnerInstanceId : objectSlot.ownerInstanceId),
				true), DName(null));
			final arguments:Array<CExpr> = [
				ECast(implementationReceiver.type, implementationReceiver.declarator, EIdentifier(thunk.receiverName))
			];
			for (name in thunk.argumentNames)
				arguments.push(EIdentifier(name));
			final fixedBody = thunk.implementationFunctionId;
			final implementation = if (objectSlot != null) {
				objectSlotFunction(objectSlot, arguments[0], thunk.id, "interface adapter");
			} else if (fixedBody != null) {
				EIdentifier(requireFunctionName(functionNames, fixedBody, thunk.id));
			} else {
				fail("dispatch adapter `" + thunk.id + "` has neither a body nor a class slot");
			};
			final call = ECall(implementation, arguments);
			final statements:Array<CStmt> = switch thunk.slot.returnType {
				case IRTVoid: [SExpr(call), SReturn(null)];
				case _ if (thunk.returnsSubclass):
					final result = typedDeclarator(thunk.slot.returnType, DName(null));
					[SReturn(ECast(result.type, result.declarator, call))];
				case _: [SReturn(call)];
			};
			result.push(DFunction({
				storage: [SStatic],
				functionSpecifiers: [],
				returnType: declaration.type,
				declarator: declaration.declarator,
				body: SBlock(statements),
				attributes: []
			}));
		}
		return result;
	}

	function virtualThunkParameters(thunk:CBodyEmitterVirtualThunk):Array<CParam> {
		final result:Array<CParam> = [];
		final receiver = dispatchReceiverDeclarator(requireLayoutForSlot(thunk.slot), thunk.slot, DName(thunk.receiverName));
		result.push({type: receiver.type, declarator: receiver.declarator, attributes: []});
		for (index in 0...thunk.slot.parameterTypes.length) {
			final parameter = typedDeclarator(thunk.slot.parameterTypes[index], DName(thunk.argumentNames[index]));
			result.push({type: parameter.type, declarator: parameter.declarator, attributes: []});
		}
		return result;
	}

	function virtualThunkDeclarator(thunk:CBodyEmitterVirtualThunk, inner:CDeclarator):CTypedDeclarator
		return typedDeclarator(thunk.slot.returnType, inner);

	function dispatchReceiverDeclarator(layout:CBodyEmitterVirtualLayout, slot:CBodyEmitterVirtualSlot, inner:CDeclarator):CTypedDeclarator
		return layout.cValueTag == null ? typedDeclarator(IRTPointer(IRTInstance(slot.ownerInstanceId), true), inner) : {
			type: new CType(TVoid),
			declarator: DPointer(inner, [])
		};

	public function classDefinitions():Array<CDecl> {
		final result = classForwardDeclarations();
		for (instanceId in classInstanceOrder)
			result.push(classDefinition(instanceId));
		return result;
	}

	/** Stable semantic order used when project layout assigns class definitions. */
	public function orderedClassInstanceIds():Array<String>
		return classInstanceOrder.copy();

	/** Forward declarations are dependency-neutral and may live in a common header. */
	public function classForwardDeclarations():Array<CDecl>
		return [
			for (instanceId in classInstanceOrder)
				DForwardStruct(requireClassTag(instanceId), [])
		];

	/** One complete class definition without its dependency-neutral forward. */
	public function classDefinition(instanceId:String):CDecl {
		final fields:Array<CField> = [];
		final dispatchLayoutId = classDispatchLayoutIds.get(instanceId);
		if (dispatchLayoutId != null) {
			final layout = requireVirtualLayout(dispatchLayoutId);
			fields.push({
				type: new CType(TStruct(layout.cTag), [QConst]),
				declarator: DPointer(DName(requireClassDispatchHeader(instanceId)), []),
				bitWidth: null,
				alignments: [],
				attributes: []
			});
		}
		final baseInstance = classBaseInstances.get(instanceId);
		if (baseInstance != null) {
			fields.push({
				type: cType(IRTInstance(baseInstance)),
				declarator: DName(requireClassBaseMember(instanceId)),
				bitWidth: null,
				alignments: [],
				attributes: []
			});
		}
		final order = requireClassFieldOrder(instanceId);
		for (fieldName in order) {
			final type = requireClassFieldType(instanceId, fieldName);
			final name = requireClassFieldName(instanceId, fieldName);
			final declaration = typedDeclarator(type, DName(name));
			fields.push({
				type: declaration.type,
				declarator: declaration.declarator,
				bitWidth: null,
				alignments: [],
				attributes: []
			});
		}
		final anchor = classEmptyAnchors.get(instanceId);
		if (anchor != null) {
			fields.push({
				type: new CType(TChar(false)),
				declarator: DName(anchor),
				bitWidth: null,
				alignments: [],
				attributes: []
			});
		}
		if (fields.length == 0)
			fail('class instance `$instanceId` would emit an invalid empty strict-C11 struct');
		return structDefinition(requireClassTag(instanceId), fields);
	}

	public function enumDefinitions():Array<CDecl> {
		final result = enumForwardDeclarations();
		for (instanceId in enumInstanceOrder)
			for (declaration in enumDefinitionsFor(instanceId))
				result.push(declaration);
		return result;
	}

	/** Stable semantic order used when project layout assigns enum definitions. */
	public function orderedEnumInstanceIds():Array<String>
		return enumInstanceOrder.copy();

	/** Tagged-value forwards are dependency-neutral; native enums stay complete. */
	public function enumForwardDeclarations():Array<CDecl> {
		final result:Array<CDecl> = [];
		for (instanceId in enumInstanceOrder)
			for (declaration in enumForwardDeclarationsFor(instanceId))
				result.push(declaration);
		return result;
	}

	/**
		Return the strict-C forward declaration owned by one enum instance.

		A tagged union has a struct tag that can be declared before its complete
		layout. A native C enum cannot be forward-declared in ISO C11, so it
		returns an empty list. Exposing the per-instance form lets reports measure
		only the specialized layouts they own instead of charging unrelated enums
		to the generic code-size budget.
	**/
	public function enumForwardDeclarationsFor(instanceId:String):Array<CDecl>
		return requireEnumRepresentation(instanceId) == CBECTagged ? [DForwardStruct(requireEnumValueTag(instanceId), [])] : [];

	/**
		Whether a generated instance has a strict-C11 forward declaration.

		Native enums deliberately return false: ISO C11 cannot forward-declare them,
		so a header declaration that names one still needs its defining header.
	**/
	public function typeInstanceIsForwardDeclarable(instanceId:String):Bool {
		if (aggregateTags.exists(instanceId) || classTags.exists(instanceId) || collectorEnumNodes.exists(instanceId))
			return true;
		final representation = enumRepresentations.get(instanceId);
		return representation != null && representation == CBECTagged;
	}

	/** Complete declarations for one enum instance, excluding its common forward. */
	public function enumDefinitionsFor(instanceId:String):Array<CDecl> {
		final result:Array<CDecl> = [];
		final enumerators = requireEnumCaseOrder(instanceId).map(caseName -> {
			name: requireEnumCaseDiscriminant(instanceId, caseName),
			value: EInt(CIntegerLiteral.decimal(Std.string(requireEnumCaseValue(instanceId, caseName)))),
			attributes: []
		});
		switch requireEnumRepresentation(instanceId) {
			case CBECNative:
				result.push(DEnum(requireEnumValueTag(instanceId), enumerators, []));
			case CBECTagged:
				result.push(DEnum(requireEnumDiscriminantTag(instanceId), enumerators, []));
				for (caseName in requireEnumCaseOrder(instanceId)) {
					final payloadNames = requireEnumPayloadNames(instanceId, caseName);
					if (payloadNames.length == 0)
						continue;
					final fields:Array<CField> = [];
					for (payloadName in payloadNames) {
						final declaration = typedDeclarator(requireEnumPayloadFieldType(instanceId, caseName, payloadName),
							DName(requireEnumPayloadFieldName(instanceId, caseName, payloadName)));
						fields.push({
							type: declaration.type,
							declarator: declaration.declarator,
							bitWidth: null,
							alignments: [],
							attributes: []
						});
					}
					result.push(structDefinition(requireEnumCasePayloadStructTag(instanceId, caseName), fields));
				}
				final unionFields:Array<CField> = [];
				for (caseName in requireEnumCaseOrder(instanceId)) {
					if (requireEnumPayloadNames(instanceId, caseName).length == 0)
						continue;
					unionFields.push({
						type: new CType(TStruct(requireEnumCasePayloadStructTag(instanceId, caseName))),
						declarator: DName(requireEnumCaseUnionMember(instanceId, caseName)),
						bitWidth: null,
						alignments: [],
						attributes: []
					});
				}
				if (unionFields.length == 0)
					fail('tagged enum `$instanceId` has no payload union member');
				result.push(DUnion(requireEnumPayloadUnionTag(instanceId), unionFields, []));
				result.push(DStruct(requireEnumValueTag(instanceId), [
					{
						type: new CType(TEnum(requireEnumDiscriminantTag(instanceId))),
						declarator: DName(requireEnumTagMember(instanceId)),
						bitWidth: null,
						alignments: [],
						attributes: []
					},
					{
						type: new CType(TUnion(requireEnumPayloadUnionTag(instanceId))),
						declarator: DName(requireEnumPayloadMember(instanceId)),
						bitWidth: null,
						alignments: [],
						attributes: []
					}
				], []));
		}

		return result;
	}

	public function aggregateLayoutAssertions():Array<CDecl> {
		final result:Array<CDecl> = [];
		for (instanceId in aggregateInstanceOrder) {
			final tag = requireAggregateTag(instanceId);
			final structType = new CType(TStruct(tag));
			final order = requireAggregateFieldOrder(instanceId);
			for (index in 0...order.length) {
				final fieldName = order[index];
				final member = requireAggregateFieldName(instanceId, fieldName, "layout", instanceId);
				final field = typedDeclarator(requireAggregateFieldIrType(instanceId, fieldName), DName(null));
				final offset = EOffsetOf(structType, DName(null), member);
				if (index == 0) {
					result.push(DStaticAssert(EBinary(Equal, offset, EInt(CIntegerLiteral.decimal("0"))),
						("closed record " + tag.value + " first field begins at offset zero")));
				} else {
					final previousName = order[index - 1];
					final previousMember = requireAggregateFieldName(instanceId, previousName, "layout", instanceId);
					final previous = typedDeclarator(requireAggregateFieldIrType(instanceId, previousName), DName(null));
					result.push(DStaticAssert(EBinary(GreaterEqual, offset,
						EBinary(Add, EOffsetOf(structType, DName(null), previousMember), ESizeOfType(previous.type, previous.declarator))),
						("closed record " + tag.value + " field " + index + " follows the prior field without overlap")));
				}
				result.push(DStaticAssert(EBinary(GreaterEqual, EAlignOfType(structType, DName(null)), EAlignOfType(field.type, field.declarator)),
					("closed record " + tag.value + " alignment admits field " + index)));
			}
			final lastIndex = order.length - 1;
			final lastName = order[lastIndex];
			final lastMember = requireAggregateFieldName(instanceId, lastName, "layout", instanceId);
			final last = typedDeclarator(requireAggregateFieldIrType(instanceId, lastName), DName(null));
			result.push(DStaticAssert(EBinary(GreaterEqual, ESizeOfType(structType, DName(null)),
				EBinary(Add, EOffsetOf(structType, DName(null), lastMember), ESizeOfType(last.type, last.declarator))),
				("closed record " + tag.value + " size contains its final field")));
		}
		return result;
	}

	public function classLayoutAssertions():Array<CDecl> {
		final result:Array<CDecl> = [];
		for (instanceId in classInstanceOrder) {
			final tag = requireClassTag(instanceId);
			final structType = new CType(TStruct(tag));
			final baseInstance = classBaseInstances.get(instanceId);
			var previousMember:Null<CIdentifier> = null;
			var previousDeclaration:Null<CTypedDeclarator> = null;
			final dispatchLayoutId = classDispatchLayoutIds.get(instanceId);
			if (dispatchLayoutId != null) {
				final header = requireClassDispatchHeader(instanceId);
				final layout = requireVirtualLayout(dispatchLayoutId);
				final headerDeclaration:CTypedDeclarator = {
					type: new CType(TStruct(layout.cTag), [QConst]),
					declarator: DPointer(DName(null), [])
				};
				result.push(DStaticAssert(EBinary(Equal, EOffsetOf(structType, DName(null), header), EInt(CIntegerLiteral.decimal("0"))),
					("class " + tag.value + " virtual-table pointer begins at offset zero")));
				result.push(DStaticAssert(EBinary(GreaterEqual, EAlignOfType(structType, DName(null)),
					EAlignOfType(headerDeclaration.type, headerDeclaration.declarator)),
					("class " + tag.value + " alignment admits its virtual-table pointer")));
				previousMember = header;
				previousDeclaration = headerDeclaration;
			}
			if (baseInstance != null) {
				final member = requireClassBaseMember(instanceId);
				final baseType = cType(IRTInstance(baseInstance));
				result.push(DStaticAssert(EBinary(Equal, EOffsetOf(structType, DName(null), member), EInt(CIntegerLiteral.decimal("0"))),
					("class " + tag.value + " base subobject begins at offset zero")));
				result.push(DStaticAssert(EBinary(GreaterEqual, EAlignOfType(structType, DName(null)), EAlignOfType(baseType, DName(null))),
					("class " + tag.value + " alignment admits its base subobject")));
				result.push(DStaticAssert(EBinary(GreaterEqual, ESizeOfType(structType, DName(null)), ESizeOfType(baseType, DName(null))),
					("class " + tag.value + " contains its complete base subobject")));
				previousMember = member;
				previousDeclaration = {type: baseType, declarator: DName(null)};
			}
			final order = requireClassFieldOrder(instanceId);
			for (index in 0...order.length) {
				final fieldName = order[index];
				final member = requireClassFieldName(instanceId, fieldName);
				final fieldType = requireClassFieldType(instanceId, fieldName);
				final typed = typedDeclarator(fieldType, DName(null));
				final offset = EOffsetOf(structType, DName(null), member);
				if (previousMember == null) {
					result.push(DStaticAssert(EBinary(Equal, offset, EInt(CIntegerLiteral.decimal("0"))),
						("class " + tag.value + " first storage field begins at offset zero")));
				} else {
					final prior = requireClassPriorDeclaration(previousDeclaration, tag);
					result.push(DStaticAssert(EBinary(GreaterEqual, offset,
						EBinary(Add, EOffsetOf(structType, DName(null), previousMember), ESizeOfType(prior.type, prior.declarator))),
						("class " + tag.value + " field " + index + " follows the prior storage without overlap")));
				}
				result.push(DStaticAssert(EBinary(GreaterEqual, EAlignOfType(structType, DName(null)), EAlignOfType(typed.type, typed.declarator)),
					("class " + tag.value + " alignment admits field " + index)));
				previousMember = member;
				previousDeclaration = typed;
			}
			final anchor = classEmptyAnchors.get(instanceId);
			if (anchor != null) {
				result.push(DStaticAssert(EBinary(Equal, EOffsetOf(structType, DName(null), anchor), EInt(CIntegerLiteral.decimal("0"))),
					("class " + tag.value + " strict-C empty-storage anchor begins at zero")));
				result.push(DStaticAssert(EBinary(GreaterEqual, ESizeOfType(structType, DName(null)), EInt(CIntegerLiteral.decimal("1"))),
					("class " + tag.value + " strict-C empty-storage anchor occupies one byte")));
			} else if (previousMember != null && previousDeclaration != null) {
				final last = previousDeclaration;
				result.push(DStaticAssert(EBinary(GreaterEqual, ESizeOfType(structType, DName(null)),
					EBinary(Add, EOffsetOf(structType, DName(null), previousMember), ESizeOfType(last.type, last.declarator))),
					("class " + tag.value + " size contains its final storage member")));
			}
		}
		return result;
	}

	public function enumLayoutAssertions():Array<CDecl> {
		final result:Array<CDecl> = [];
		for (instanceId in enumInstanceOrder)
			for (declaration in enumLayoutAssertionsFor(instanceId))
				result.push(declaration);
		return result;
	}

	/**
		Return the layout proofs emitted for one concrete enum instance.

		Keeping this as the single per-instance implementation prevents the full
		project emitter and the generic-specialization report from drifting. The
		full-project method above merely concatenates these same declarations in
		stable semantic order.
	**/
	public function enumLayoutAssertionsFor(instanceId:String):Array<CDecl> {
		final result:Array<CDecl> = [];
		for (caseName in requireEnumCaseOrder(instanceId)) {
			result.push(DStaticAssert(EBinary(Equal, EIdentifier(requireEnumCaseDiscriminant(instanceId, caseName)),
				EInt(CIntegerLiteral.decimal(Std.string(requireEnumCaseValue(instanceId, caseName))))),
				("enum " + (requireEnumValueTag(instanceId).value) + " case " + caseName + " retains its Haxe discriminant")));
		}
		if (requireEnumRepresentation(instanceId) == CBECNative)
			return result;
		final structType = new CType(TStruct(requireEnumValueTag(instanceId)));
		final tagType = new CType(TEnum(requireEnumDiscriminantTag(instanceId)));
		final unionType = new CType(TUnion(requireEnumPayloadUnionTag(instanceId)));
		final tagMember = requireEnumTagMember(instanceId);
		final payloadMember = requireEnumPayloadMember(instanceId);
		result.push(DStaticAssert(EBinary(Equal, EOffsetOf(structType, DName(null), tagMember), EInt(CIntegerLiteral.decimal("0"))),
			("tagged enum " + (requireEnumValueTag(instanceId).value) + " begins with its discriminant")));
		result.push(DStaticAssert(EBinary(GreaterEqual, EOffsetOf(structType, DName(null), payloadMember), ESizeOfType(tagType, DName(null))),
			("tagged enum " + (requireEnumValueTag(instanceId).value) + " payload follows its discriminant")));
		result.push(DStaticAssert(EBinary(GreaterEqual, ESizeOfType(structType, DName(null)),
			EBinary(Add, EOffsetOf(structType, DName(null), payloadMember), ESizeOfType(unionType, DName(null)))),
			("tagged enum " + (requireEnumValueTag(instanceId).value) + " contains its payload union")));
		for (caseName in requireEnumCaseOrder(instanceId)) {
			final payloadNames = requireEnumPayloadNames(instanceId, caseName);
			if (payloadNames.length == 0)
				continue;
			final caseStructType = new CType(TStruct(requireEnumCasePayloadStructTag(instanceId, caseName)));
			final unionMember = requireEnumCaseUnionMember(instanceId, caseName);
			result.push(DStaticAssert(EBinary(Equal, EOffsetOf(unionType, DName(null), unionMember), EInt(CIntegerLiteral.decimal("0"))),
				("tagged enum " + (requireEnumValueTag(instanceId).value) + " case " + caseName + " begins at union offset zero")));
			for (index in 0...payloadNames.length) {
				final payloadName = payloadNames[index];
				final fieldName = requireEnumPayloadFieldName(instanceId, caseName, payloadName);
				final fieldType = requireEnumPayloadFieldType(instanceId, caseName, payloadName);
				final typed = typedDeclarator(fieldType, DName(null));
				final offset = EOffsetOf(caseStructType, DName(null), fieldName);
				if (index == 0) {
					result.push(DStaticAssert(EBinary(Equal, offset, EInt(CIntegerLiteral.decimal("0"))),
						("tagged enum " + (requireEnumValueTag(instanceId).value) + " case " + caseName + " first payload begins at zero")));
				} else {
					final previousName = payloadNames[index - 1];
					final previousField = requireEnumPayloadFieldName(instanceId, caseName, previousName);
					final previousType = typedDeclarator(requireEnumPayloadFieldType(instanceId, caseName, previousName), DName(null));
					result.push(DStaticAssert(EBinary(GreaterEqual, offset,
						EBinary(Add, EOffsetOf(caseStructType, DName(null), previousField), ESizeOfType(previousType.type, previousType.declarator))),
						("tagged enum "
							+ (requireEnumValueTag(instanceId).value)
							+ " case "
							+ caseName
							+ " payload "
							+ index
							+ " follows its predecessor")));
				}
				result.push(DStaticAssert(EBinary(GreaterEqual, EAlignOfType(caseStructType, DName(null)), EAlignOfType(typed.type, typed.declarator)),
					("tagged enum "
						+ (requireEnumValueTag(instanceId).value)
						+ " case "
						+ caseName
						+ " admits payload "
						+ index
						+ " alignment")));
			}
		}
		return result;
	}

	function addTypeHeaders(headers:Array<String>, type:HxcIRTypeRef, ?visitedInstances:Map<String, Bool>):Void {
		final visited:Map<String, Bool> = visitedInstances == null ? [] : visitedInstances;
		switch type {
			case IRTBool:
				addUnique(headers, "stdbool.h");
			case IRTInt(_, _):
				addUnique(headers, "stdint.h");
			case IRTAtomic(element):
				addUnique(headers, "stdatomic.h");
				addTypeHeaders(headers, element, visited);
			case IRTAbiInteger(IRAKSize):
				addUnique(headers, "stddef.h");
			case IRTAbiInteger(IRAKPtrDiff):
				addUnique(headers, "stddef.h");
			case IRTAbiInteger(IRAKIntPtr) | IRTAbiInteger(IRAKUIntPtr):
				addUnique(headers, "stdint.h");
			case IRTString:
				addUnique(headers, "hxrt/string_literal.h");
			case IRTManagedString | IRTCallScopedCString:
				addUnique(headers, "hxrt/string.h");
			case IRTCString:
			case IRTInstance(instanceId):
				if (arrayElementTypes.exists(instanceId)) {
					addUnique(headers, "hxrt/array.h");
					addTypeHeaders(headers, requireArrayElementType(instanceId), visited);
					return;
				}
				final iteratorElementType = iteratorElementTypes.get(instanceId);
				if (iteratorElementType != null) {
					addUnique(headers, "hxrt/iterator.h");
					addTypeHeaders(headers, iteratorElementType, visited);
					return;
				}
				if (intMapInstanceIds.exists(instanceId)) {
					addUnique(headers, "hxrt/int_map.h");
					return;
				}
				final stringMapValueType = stringMapValueTypes.get(instanceId);
				if (stringMapValueType != null) {
					addUnique(headers, "hxrt/string_map.h");
					addTypeHeaders(headers, stringMapValueType, visited);
					return;
				}
				final typedMap = typedMapsByInstance.get(instanceId);
				if (typedMap != null) {
					addUnique(headers, "hxrt/typed_map.h");
					if (typedMap.prepared.family == CBTMString) {
						addUnique(headers, "hxrt/string.h");
						addUnique(headers, "string.h");
						addUnique(headers, "stdlib.h");
					}
					addTypeHeaders(headers, typedMap.prepared.key.irType, visited);
					addTypeHeaders(headers, typedMap.prepared.value.irType, visited);
					return;
				}
				if (bytesInstanceIds.exists(instanceId)) {
					addUnique(headers, "hxrt/bytes.h");
					return;
				}
				if (imports.typeByInstance(instanceId) != null)
					return;
				if (visited.exists(instanceId))
					return;
				visited.set(instanceId, true);
				final node = collectorEnumNodes.get(instanceId);
				if (node != null) {
					addUnique(headers, "hxrt/gc.h");
					addTypeHeaders(headers, IRTInstance(node.prepared.instanceId), visited);
					return;
				}
				final order = aggregateFieldOrder.get(instanceId);
				if (order != null) {
					for (fieldName in order) {
						final fieldType = aggregateFieldTypes.get(aggregateFieldKey(instanceId, fieldName));
						if (fieldType == null) {
							throw new CBodyEmissionError('direct aggregate instance `$instanceId` lost field type `$fieldName`');
						}
						addTypeHeaders(headers, fieldType, visited);
					}
				} else if (enumRepresentations.exists(instanceId)) {
					for (caseName in requireEnumCaseOrder(instanceId)) {
						for (payloadName in requireEnumPayloadNames(instanceId, caseName)) {
							addTypeHeaders(headers, requireEnumPayloadFieldType(instanceId, caseName, payloadName), visited);
						}
					}
				} else if (classTags.exists(instanceId)) {
					final base = classBaseInstances.get(instanceId);
					if (base != null)
						addTypeHeaders(headers, IRTInstance(base), visited);
					final fields = classFieldOrder.get(instanceId);
					if (fields == null)
						throw new CBodyEmissionError('class instance `$instanceId` lost its finalized storage order');
					for (fieldName in fields) {
						final fieldType = classFieldTypes.get(classFieldKey(instanceId, fieldName));
						if (fieldType == null)
							throw new CBodyEmissionError('class instance `$instanceId` lost field type `$fieldName`');
						addTypeHeaders(headers, fieldType, visited);
					}
				} else if (interfaceLayoutsByInstance.exists(instanceId)) {
					// The private fat value contains only `void *` and an interface-table pointer.
				} else {
					throw new CBodyEmissionError('direct instance `$instanceId` has no finalized C layout');
				}
			case IRTPointer(pointee, _):
				addUnique(headers, "stddef.h");
				addTypeHeaders(headers, pointee, visited);
			case IRTFixedArray(element, _, _):
				addTypeHeaders(headers, element, visited);
			case IRTSpan(element, _):
				addTypeHeaders(headers, element, visited);
				addUnique(headers, "stddef.h");
			case IRTNullable(payload, IRNTagged):
				addUnique(headers, "stdbool.h");
				addTypeHeaders(headers, payload, visited);
			case IRTFunction(parameters, result):
				for (parameter in parameters)
					addTypeHeaders(headers, parameter, visited);
				addTypeHeaders(headers, result, visited);
			case IRTDynamic:
				addUnique(headers, "hxrt/dynamic.h");
			case IRTVoid | IRTFloat(32) | IRTFloat(64) | IRTMutableCStringBuffer:
			case _:
				throw new CBodyEmissionError(("HxcIR type `" + (typeKey(type)) + "` has no admitted strict-C direct-value header mapping"));
		}
	}

	function constantExpression(value:HxcIRConstant):CExpr {
		return switch value {
			case IRCInt(text): integerExpression(text);
			case IRCFloat(text): floatExpression(text);
			case IRCBool(value): EBool(value);
			case IRCString(text, byteLength): stringLiteralExpression(text, byteLength);
			case IRCCStringLiteral(text, byteLength):
				if (byteLength < 0 || text.indexOf("\x00") != -1)
					fail("validated C string literal lost its length or NUL-free invariant");
				EString(text);
			case IRCNativeConstant(constantId):
				final constant = imports.constantById(constantId);
				constant == null ? fail('native constant `$constantId` has no finalized import') : EIdentifier(constant.cName);
			case IRCNull: ENull;
		};
	}

	/**
	 * Render a literal with the representation selected for its result type.
	 *
	 * Pointer-like values can use C's `NULL` token directly. A nullable record is
	 * a struct, however, so its absent value is `{ .has_value = false }`; C then
	 * zero-initializes the unused payload without reading or inventing a value.
	 */
	function constantExpressionForType(value:HxcIRConstant, type:HxcIRTypeRef):CExpr {
		return switch [value, type] {
			case [IRCNull, IRTNullable(_, IRNTagged)]: directOptionalNullExpression(type);
			case [IRCNull, IRTString]: stringNullExpression();
			case [IRCNull, IRTManagedString]: stringNullExpression();
			case _: constantExpression(value);
		};
	}

	/** Build the struct-valued C carrier for Haxe's nullable String reference. */
	static function stringNullExpression():CExpr
		return ECompoundLiteral(new CType(TNamed(CBodyRuntimeNames.identifier(CBRNStringType))), DName(null), IList([
			{designators: [DField(new CIdentifier("data"))], value: IExpr(ENull)},
			{designators: [DField(new CIdentifier("byte_length"))], value: IExpr(EInt(CIntegerLiteral.decimal("0", ISUnsigned)))},
			{designators: [DField(new CIdentifier("has_trailing_nul"))], value: IExpr(EBool(false))},
			{designators: [DField(new CIdentifier("owner"))], value: IExpr(ENull)}
		]));

	function directOptionalNullExpression(type:HxcIRTypeRef):CExpr {
		final optional = requireOptional(type);
		return ECompoundLiteral(cType(type), DName(null), IList([{designators: [DField(optional.presenceName)], value: IExpr(EBool(false))}]));
	}

	function directOptionalValueExpression(type:HxcIRTypeRef, value:CExpr):CExpr {
		final optional = requireOptional(type);
		return ECompoundLiteral(cType(type), DName(null), IList([
			{designators: [DField(optional.presenceName)], value: IExpr(EBool(true))},
			{designators: [DField(optional.payloadName)], value: IExpr(value)}
		]));
	}

	static function stringLiteralExpression(text:String, byteLength:Int):CExpr {
		if (byteLength < 0) {
			return fail('validated UTF-8 literal has negative byte length `$byteLength`');
		}
		return ECompoundLiteral(new CType(TNamed(CBodyRuntimeNames.identifier(CBRNStringType))), DName(null), IList([
			{
				designators: [],
				value: IExpr(ECast(new CType(TInt(8, false), [QConst]), DPointer(DName(null), []), EString(text)))
			},
			{designators: [], value: IExpr(EInt(CIntegerLiteral.decimal(Std.string(byteLength))))},
			{designators: [], value: IExpr(EBool(true))},
			{designators: [], value: IExpr(ENull)}
		]));
	}

	static function integerExpression(text:String):CExpr {
		final negative = StringTools.startsWith(text, "-");
		final magnitude = negative ? text.substr(1) : text;
		final literal:CExpr = EInt(CIntegerLiteral.decimal(magnitude));
		return negative ? EUnary(Minus, literal) : literal;
	}

	static function floatExpression(text:String):CExpr {
		final negative = StringTools.startsWith(text, "-");
		var unsigned = negative ? text.substr(1) : text;
		var exponent:Null<Int> = null;
		var exponentIndex = unsigned.indexOf("e");
		if (exponentIndex == -1) {
			exponentIndex = unsigned.indexOf("E");
		}
		if (exponentIndex != -1) {
			final exponentText = unsigned.substr(exponentIndex + 1);
			exponent = Std.parseInt(exponentText);
			if (exponent == null) {
				fail('floating constant `$text` has an exponent outside the C AST integer range');
			}
			unsigned = unsigned.substr(0, exponentIndex);
		}
		final dot = unsigned.indexOf(".");
		final whole = dot == -1 ? unsigned : unsigned.substr(0, dot);
		var fraction = dot == -1 ? "" : unsigned.substr(dot + 1);
		if (fraction == "" && exponent == null) {
			fraction = "0";
		}
		final literal:CExpr = EFloat(new CFloatLiteral(FRDecimal(whole, fraction, exponent)));
		return negative ? EUnary(Minus, literal) : literal;
	}

	function emitCall(statements:Array<CStmt>, values:Map<String, CExpr>, spanValueLengths:Map<String, CExpr>, referencedValues:Map<String, Bool>,
			instruction:HxcIRInstruction, call:HxcIRCall, temporaryNames:Map<String, CIdentifier>, functionNames:Map<String, CIdentifier>,
			localNames:Map<String, CIdentifier>, globalNames:Map<String, CIdentifier>, spanLengthNames:Map<String, CIdentifier>, lineDirectives:Bool,
			nonReturningFunctionIds:Null<Map<String, Bool>>, boundsAbortName:Null<CIdentifier>, fn:HxcIRFunction):Bool {
		final functionId = fn.id;
		var doesNotReturn = false;
		final callExpression:CExpr = switch call.dispatch {
			case IRCDDirect(targetId):
				doesNotReturn = nonReturningFunctionIds != null && nonReturningFunctionIds.exists(targetId);
				final targetName = requireFunctionName(functionNames, targetId, functionId);
				final cArguments:Array<CExpr> = [];
				for (argument in call.arguments) {
					cArguments.push(requireValue(values, argument, functionId));
					switch valueType(fn, argument) {
						case IRTSpan(_, _): cArguments.push(requireSpanValueLength(spanValueLengths, argument, functionId));
						case null: return fail(("direct call `" + instruction.id + "` in `" + functionId + "` cannot resolve argument `" + argument + "`"));
						case _:
					}
				}
				if (call.borrowedSpanReturn != null) {
					final result = requireResult(instruction, functionId);
					final lengthName = requireSpanLengthName(spanLengthNames, result.id, functionId);
					addLineDirective(statements, instruction.source, lineDirectives);
					statements.push(SDecl({
						storage: [],
						alignments: [],
						type: new CType(TSizeT),
						declarator: DName(lengthName),
						initializer: null,
						attributes: []
					}));
					cArguments.push(EUnary(AddressOf, EIdentifier(lengthName)));
				}
				ECall(EIdentifier(targetName), cArguments);
			case IRCDVirtual(slotId, receiverValueId):
				for (argument in call.arguments) {
					switch valueType(fn, argument) {
						case IRTSpan(_, _): return fail(("virtual call `" + instruction.id + "` in `" + functionId + "` cannot carry a borrowed span"));
						case _:
					}
				}
				virtualCallExpression(slotId, receiverValueId, call.arguments, values, fn, instruction.id);
			case IRCDInterface(interfaceTypeId, slotId, receiverValueId):
				for (argument in call.arguments)
					switch valueType(fn, argument) {
						case IRTSpan(_, _): return fail(("interface call `" + instruction.id + "` in `" + functionId + "` cannot carry a borrowed span"));
						case _:
					}
				interfaceCallExpression(interfaceTypeId, slotId, receiverValueId, call.arguments, values, fn, instruction.id);
			case IRCDClosure(callableValueId):
				for (argument in call.arguments)
					switch valueType(fn, argument) {
						case IRTSpan(_, _): return fail(("function-value call `" + instruction.id + "` in `" + functionId + "` cannot carry a borrowed span"));
						case _:
					}
				final callable = requireValue(values, callableValueId, functionId);
				switch valueType(fn, callableValueId) {
					case IRTFunction(_, _):
						ECall(callable, call.arguments.map(argument -> requireValue(values, argument, functionId)));
					case IRTInstance(instanceId) if (stackClosureSignatures.exists(instanceId)):
						final invoke = EMember(callable, requireAggregateFieldName(instanceId, "invoke", instruction.id, functionId), false);
						final context = EMember(callable, requireAggregateFieldName(instanceId, "context", instruction.id, functionId), false);
						ECall(invoke, [context].concat(call.arguments.map(argument -> requireValue(values, argument, functionId))));
					case null:
						fail(("function-value call `" + instruction.id + "` in `" + functionId + "` lost its callable type"));
					case other:
						fail(("function-value call `"
							+ instruction.id
							+ "` in `"
							+ functionId
							+ "` has unsupported carrier `"
							+ (typeKey(other))
							+ "`"));
				}
			case IRCDNative(importId):
				final imported = imports.functionById(importId);
				if (imported == null)
					return fail(("native call `" + instruction.id + "` in `" + functionId + "` has no finalized import `" + importId + "`"));
				if (call.failure != null)
					return fail(("direct imported call `" + instruction.id + "` in `" + functionId + "` unexpectedly carries a failure edge"));
				if (call.arguments.length != imported.prepared.parameters.length
					|| typeKey(call.returnType) != typeKey(imported.prepared.returnType.irType))
					return fail(("native call `" + instruction.id + "` in `" + functionId + "` does not match `" + importId + "`"));
				for (index in 0...call.arguments.length) {
					final actual = valueType(fn, call.arguments[index]);
					if (actual != null) {
						switch actual {
							case IRTSpan(_, _): return fail(("native call `" + instruction.id + "` in `" + functionId + "` cannot carry a borrowed span"));
							case _:
						}
					}
					if (actual == null || typeKey(actual) != typeKey(imported.prepared.parameters[index].irType))
						return fail(("native call `" + instruction.id + "` in `" + functionId + "` argument " + index + " does not match `" + importId + "`"));
				}
				ECall(EIdentifier(imported.cName), call.arguments.map(argument -> requireValue(values, argument, functionId)));
			case dispatch if (isHostedOutputDispatch(dispatch)):
				emitHostedPrintln(statements, values, instruction, call, lineDirectives, fn, localNames, globalNames, spanLengthNames, boundsAbortName);
				return false;
			case IRCDRuntime("date-time", _):
				emitDateTimeCall(statements, values, referencedValues, instruction, call, temporaryNames, lineDirectives, boundsAbortName, fn);
				return false;
			case IRCDRuntime("array", _):
				emitManagedArrayCall(statements, values, referencedValues, instruction, call, temporaryNames, lineDirectives, boundsAbortName, fn);
				return false;
			case IRCDRuntime("int-map", _):
				emitIntMapCall(statements, values, referencedValues, instruction, call, temporaryNames, lineDirectives, boundsAbortName, fn);
				return false;
			case IRCDRuntime("string-map", _):
				emitStringMapCall(statements, values, referencedValues, instruction, call, temporaryNames, lineDirectives, boundsAbortName, fn);
				return false;
			case IRCDRuntime("object-map", _) | IRCDRuntime("enum-value-map", _) | IRCDRuntime("gc-string-map", _):
				emitTypedMapCall(statements, values, referencedValues, instruction, call, temporaryNames, lineDirectives, boundsAbortName, fn);
				return false;
			case IRCDRuntime("iterator", _) | IRCDRuntime("gc-iterator", _):
				emitIteratorCall(statements, values, referencedValues, instruction, call, temporaryNames, lineDirectives, boundsAbortName, fn);
				return false;
			case IRCDRuntime("bytes", _):
				emitManagedBytesCall(statements, values, referencedValues, instruction, call, temporaryNames, lineDirectives, boundsAbortName, fn);
				return false;
			case IRCDRuntime("string", _) | IRCDRuntime("string-lower-case", _) | IRCDRuntime("string-float", _):
				emitManagedStringCall(statements, values, referencedValues, instruction, call, temporaryNames, lineDirectives, boundsAbortName, fn);
				return false;
			case IRCDRuntime("string-split", "split"):
				emitStringSplitCall(statements, values, referencedValues, instruction, call, temporaryNames, lineDirectives, boundsAbortName, fn);
				return false;
			case IRCDRuntime("array-join", "join"):
				emitArrayJoinCall(statements, values, referencedValues, instruction, call, temporaryNames, lineDirectives, boundsAbortName, fn);
				return false;
			case IRCDRuntime("bytes-string", "get-string-utf8" | "to-hex"):
				emitBytesStringCall(statements, values, referencedValues, instruction, call, temporaryNames, lineDirectives, boundsAbortName, fn);
				return false;
			case IRCDRuntime("string-scalar", "char-at"):
				if (call.failure != null
					|| call.arguments.length != 2
					|| (call.returnType != IRTString && call.returnType != IRTManagedString))
					return fail(("String.charAt call `" + instruction.id + "` in `" + functionId + "` lost its total String/Int signature"));
				ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNStringCharAt)), call.arguments.map(argument -> requireValue(values, argument, functionId)));
			case IRCDRuntime("string-scalar", "length"):
				emitStringLengthCall(statements, values, referencedValues, instruction, call, temporaryNames, lineDirectives, boundsAbortName, fn);
				return false;
			case IRCDRuntime("string-scalar", "index-of"):
				emitStringSearchCall(statements, values, referencedValues, instruction, call, temporaryNames, lineDirectives, boundsAbortName, fn, "indexOf",
					CBRNStringIndexOf, 3);
				return false;
			case IRCDRuntime("string-scalar", "last-index-of"):
				emitStringSearchCall(statements, values, referencedValues, instruction, call, temporaryNames, lineDirectives, boundsAbortName, fn,
					"lastIndexOf", CBRNStringLastIndexOf, 4);
				return false;
			case IRCDRuntime("string-scalar", "char-code-at"):
				emitStringCharCodeAtCall(statements, values, referencedValues, instruction, call, temporaryNames, lineDirectives, fn);
				return false;
			case IRCDRuntime("string-scalar", "substring"):
				emitStringSliceCall(statements, values, referencedValues, instruction, call, temporaryNames, lineDirectives, boundsAbortName, fn, "substring",
					CBRNStringSubstring);
				return false;
			case IRCDRuntime("string-scalar", "substr"):
				emitStringSliceCall(statements, values, referencedValues, instruction, call, temporaryNames, lineDirectives, boundsAbortName, fn, "substr",
					CBRNStringSubstr);
				return false;
			case _: return fail(("call `" + instruction.id + "` in `" + functionId + "` has no admitted static or runtime dispatch"));
		};
		addLineDirective(statements, instruction.source, lineDirectives);
		if (call.failure != null) {
			final failure = call.failure;
			if (failure.kind != IRFException || call.returnType != IRTVoid || instruction.result != null || doesNotReturn) {
				return fail(("failable direct call `" + instruction.id + "` in `" + functionId + "` is outside the constructor-status subset"));
			}
			final failedStatements:Array<CStmt> = [];
			emitCleanupSteps(failedStatements, failure.cleanup, fn, values, localNames, globalNames, spanLengthNames, boundsAbortName);
			// A propagated constructor failure returns from this function before its
			// terminator runs. Unlink the exact-root frame on that early exit too;
			// otherwise the collector would retain a pointer to dead C stack storage.
			emitManagedRootFramePop(failedStatements, fn, boundsAbortName);
			emitFailureTarget(failedStatements, failure, fn, boundsAbortName, ("call `" + instruction.id + "`"));
			statements.push(SIf(EUnary(LogicalNot, callExpression), SBlock(failedStatements), null));
			return false;
		}
		if (call.returnType == IRTVoid) {
			if (instruction.result != null) {
				fail(("Void call `" + instruction.id + "` in `" + functionId + "` unexpectedly defines a value"));
			}
			statements.push(SExpr(callExpression));
			return doesNotReturn;
		}
		if (doesNotReturn) {
			// The call cannot produce an observable result. Emitting a temporary would
			// leave an intentionally unreachable value as a warning-visible C local.
			requireResult(instruction, functionId);
			statements.push(SExpr(callExpression));
			return true;
		}

		final result = requireResult(instruction, functionId);
		// A named result can still have no reader: the name is reserved before the
		// root plan decides whether an ignored managed result needs a slot. Then the
		// call is a plain statement, because an unused C variable is a warning.
		final temporaryName = temporaryNames.get(result.id);
		if (temporaryName == null || !referencedValues.exists(result.id)) {
			if (referencedValues.exists(result.id)) {
				fail(("referenced call result `" + result.id + "` in `" + functionId + "` has no finalized C temporary"));
			}
			statements.push(SExpr(callExpression));
			return doesNotReturn;
		}
		final declaration = typedDeclarator(result.type, DName(temporaryName));
		statements.push(SDecl({
			storage: [],
			alignments: [],
			type: declaration.type,
			declarator: declaration.declarator,
			initializer: IExpr(callExpression),
			attributes: []
		}));
		values.set(result.id, EIdentifier(temporaryName));
		if (call.borrowedSpanReturn != null)
			spanValueLengths.set(result.id, EIdentifier(requireSpanLengthName(spanLengthNames, result.id, functionId)));
		return doesNotReturn;
	}

	/** Emit the validator-approved `Map<Int, Bool>` operation family. */
	function emitIntMapCall(statements:Array<CStmt>, values:Map<String, CExpr>, referencedValues:Map<String, Bool>, instruction:HxcIRInstruction,
			call:HxcIRCall, temporaryNames:Map<String, CIdentifier>, lineDirectives:Bool, boundsAbortName:Null<CIdentifier>, fn:HxcIRFunction):Void {
		final operation = switch call.dispatch {
			case IRCDRuntime("int-map", value): value;
			case _: return fail(("IntMap emitter received a non-IntMap call in `" + fn.id + "`"));
		};
		addLineDirective(statements, instruction.source, lineDirectives);
		switch operation {
			case "create":
				final result = requireResult(instruction, fn.id);
				final temporary = requireIntMapTemporary(temporaryNames, result.id, instruction.id, fn.id);
				statements.push(SDecl({
					storage: [],
					alignments: [],
					type: new CType(TStruct(new CIdentifier("hxc_int_bool_map_ref"))),
					declarator: DPointer(DName(temporary), []),
					initializer: IExpr(ENull),
					attributes: []
				}));
				emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNIntMapCreate)), [
					ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNDefaultAllocator)), []),
					EUnary(AddressOf, EIdentifier(temporary))
				]), boundsAbortName, instruction.id, fn.id);
				values.set(result.id, EIdentifier(temporary));
			case "set":
				if (call.arguments.length != 3 || call.returnType != IRTVoid || instruction.result != null)
					return fail(("IntMap set `" + instruction.id + "` in `" + fn.id + "` lost its map/key/value signature"));
				emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNIntMapSet)), [
					requireValue(values, call.arguments[0], fn.id),
					requireValue(values, call.arguments[1], fn.id),
					requireValue(values, call.arguments[2], fn.id)
				]), boundsAbortName, instruction.id, fn.id);
			case "clear":
				if (call.arguments.length != 1 || call.returnType != IRTVoid || instruction.result != null)
					return fail(("IntMap clear `" + instruction.id + "` in `" + fn.id + "` lost its receiver signature"));
				emitStatusAbort(statements,
					ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNIntMapClear)), [requireValue(values, call.arguments[0], fn.id)]), boundsAbortName,
					instruction.id, fn.id);
			case "copy":
				final result = requireResult(instruction, fn.id);
				final temporary = requireIntMapTemporary(temporaryNames, result.id, instruction.id, fn.id);
				statements.push(SDecl({
					storage: [],
					alignments: [],
					type: new CType(TStruct(new CIdentifier("hxc_int_bool_map_ref"))),
					declarator: DPointer(DName(temporary), []),
					initializer: IExpr(ENull),
					attributes: []
				}));
				emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNIntMapCopy)), [
					requireValue(values, call.arguments[0], fn.id),
					EUnary(AddressOf, EIdentifier(temporary))
				]), boundsAbortName, instruction.id, fn.id);
				values.set(result.id, EIdentifier(temporary));
			case "exists" | "remove":
				final result = requireResult(instruction, fn.id);
				final temporary = requireIntMapTemporary(temporaryNames, result.id, instruction.id, fn.id);
				statements.push(SDecl({
					storage: [],
					alignments: [],
					type: new CType(TBool),
					declarator: DName(temporary),
					initializer: null,
					attributes: []
				}));
				final runtimeName = operation == "exists" ? CBRNIntMapExists : CBRNIntMapRemove;
				emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(runtimeName)), [
					requireValue(values, call.arguments[0], fn.id),
					requireValue(values, call.arguments[1], fn.id),
					EUnary(AddressOf, EIdentifier(temporary))
				]), boundsAbortName, instruction.id, fn.id);
				values.set(result.id, EIdentifier(temporary));
				if (!referencedValues.exists(result.id))
					statements.push(SExpr(ECast(new CType(TVoid), DName(null), EIdentifier(temporary))));
			case "get":
				final result = requireResult(instruction, fn.id);
				final temporary = requireIntMapTemporary(temporaryNames, result.id, instruction.id, fn.id);
				final optional = requireOptional(result.type);
				final declaration = typedDeclarator(result.type, DName(temporary));
				statements.push(SDecl({
					storage: [],
					alignments: [],
					type: declaration.type,
					declarator: declaration.declarator,
					initializer: IExpr(directOptionalNullExpression(result.type)),
					attributes: []
				}));
				emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNIntMapGet)), [
					requireValue(values, call.arguments[0], fn.id),
					requireValue(values, call.arguments[1], fn.id),
					EUnary(AddressOf, EMember(EIdentifier(temporary), optional.payloadName, false)),
					EUnary(AddressOf, EMember(EIdentifier(temporary), optional.presenceName, false))
				]), boundsAbortName, instruction.id, fn.id);
				values.set(result.id, EIdentifier(temporary));
				if (!referencedValues.exists(result.id))
					statements.push(SExpr(ECast(new CType(TVoid), DName(null), EIdentifier(temporary))));
			case "iterator" | "keys" | "key-value-iterator":
				final result = requireResult(instruction, fn.id);
				final temporary = requireIntMapTemporary(temporaryNames, result.id, instruction.id, fn.id);
				final declaration = typedDeclarator(result.type, DName(temporary));
				statements.push(SDecl({
					storage: [],
					alignments: [],
					type: declaration.type,
					declarator: declaration.declarator,
					initializer: IExpr(ENull),
					attributes: []
				}));
				final runtimeCall = if (operation == "iterator") ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNIntMapValueIterator)),
					[
						requireValue(values, call.arguments[0], fn.id),
						EUnary(AddressOf, EIdentifier(temporary))
					]) else if (operation == "keys") ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNIntMapKeyIterator)), [
						requireValue(values, call.arguments[0], fn.id),
						EUnary(AddressOf, EIdentifier(temporary))
				]) else {
						final iteratorElement = switch result.type {
							case IRTInstance(iteratorId): iteratorElementTypes.get(iteratorId);
							case _: null;
						};
						final pairId = switch iteratorElement {
							case IRTInstance(instanceId): instanceId;
							case _: return fail(("IntMap keyValueIterator `" + instruction.id + "` lost its pair aggregate"));
						};
						final pairType = new CType(TStruct(requireAggregateTag(pairId)));
						ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNIntMapPairIterator)), [
							requireValue(values, call.arguments[0], fn.id),
							ESizeOfType(pairType, DName(null)),
							EAlignOfType(pairType, DName(null)),
							EOffsetOf(pairType, DName(null), requireAggregateFieldName(pairId, "key", instruction.id, fn.id)),
							EOffsetOf(pairType, DName(null), requireAggregateFieldName(pairId, "value", instruction.id, fn.id)),
							EUnary(AddressOf, EIdentifier(temporary))
						]);
				};
				emitStatusAbort(statements, runtimeCall, boundsAbortName, instruction.id, fn.id);
				values.set(result.id, EIdentifier(temporary));
			case "to-string":
				final result = requireResult(instruction, fn.id);
				final temporary = requireIntMapTemporary(temporaryNames, result.id, instruction.id, fn.id);
				final declaration = typedDeclarator(result.type, DName(temporary));
				statements.push(SDecl({
					storage: [],
					alignments: [],
					type: declaration.type,
					declarator: declaration.declarator,
					initializer: IExpr(constantExpressionForType(IRCNull, result.type)),
					attributes: []
				}));
				emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNIntMapToString)), [
					requireValue(values, call.arguments[0], fn.id),
					EUnary(AddressOf, EIdentifier(temporary))
				]), boundsAbortName, instruction.id, fn.id);
				values.set(result.id, EIdentifier(temporary));
			case _:
				fail(("IntMap call `" + instruction.id + "` in `" + fn.id + "` names unsupported operation `" + operation + "`"));
		}
	}

	static function requireIntMapTemporary(temporaryNames:Map<String, CIdentifier>, resultId:String, instructionId:String, functionId:String):CIdentifier {
		final temporary = temporaryNames.get(resultId);
		if (temporary == null)
			return fail('IntMap call `$instructionId` in `$functionId` has no finalized result temporary');
		return temporary;
	}

	/** Emit one validator-approved Map<String, V> operation through exact unboxed storage. */
	function emitStringMapCall(statements:Array<CStmt>, values:Map<String, CExpr>, referencedValues:Map<String, Bool>, instruction:HxcIRInstruction,
			call:HxcIRCall, temporaryNames:Map<String, CIdentifier>, lineDirectives:Bool, boundsAbortName:Null<CIdentifier>, fn:HxcIRFunction):Void {
		final operation = switch call.dispatch {
			case IRCDRuntime("string-map", value): value;
			case _: return fail(("StringMap emitter received a non-StringMap call in `" + fn.id + "`"));
		};
		addLineDirective(statements, instruction.source, lineDirectives);
		switch operation {
			case "create":
				final result = requireResult(instruction, fn.id);
				final temporary = requireStringMapTemporary(temporaryNames, result.id, instruction.id, fn.id);
				final valueType = requireStringMapValueType(result.type, instruction.id, fn.id);
				final mapPlan = requireStringMapPlan(result.type, instruction.id, fn.id);
				final valueDeclaration = typedDeclarator(valueType, DName(null));
				final resultDeclaration = typedDeclarator(result.type, DName(temporary));
				statements.push(SDecl({
					storage: [],
					alignments: [],
					type: resultDeclaration.type,
					declarator: resultDeclaration.declarator,
					initializer: IExpr(ENull),
					attributes: []
				}));
				final valueOperations = ECompoundLiteral(new CType(TNamed(CBodyRuntimeNames.identifier(CBRNStringMapValueOpsType))), DName(null), IList([
					{designators: [], value: IExpr(ESizeOfType(valueDeclaration.type, valueDeclaration.declarator))},
					{designators: [], value: IExpr(EAlignOfType(valueDeclaration.type, valueDeclaration.declarator))},
					{designators: [], value: IExpr(ENull)},
					{designators: [], value: IExpr(mapPlan.copyName == null ? ENull : EIdentifier(mapPlan.copyName))},
					{designators: [], value: IExpr(mapPlan.assignName == null ? ENull : EIdentifier(mapPlan.assignName))},
					{designators: [], value: IExpr(mapPlan.destroyName == null ? ENull : EIdentifier(mapPlan.destroyName))}
				]));
				final createCall = if (mapPlan.hasLifecycle()) ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNStringMapCreateWithOps)), [
					ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNDefaultAllocator)), []),
					valueOperations,
					EUnary(AddressOf, EIdentifier(temporary))
				]) else ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNStringMapCreate)), [
					ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNDefaultAllocator)), []),
					ESizeOfType(valueDeclaration.type, valueDeclaration.declarator),
					EAlignOfType(valueDeclaration.type, valueDeclaration.declarator),
					EUnary(AddressOf, EIdentifier(temporary))
				]);
				emitStatusAbort(statements, createCall, boundsAbortName, instruction.id, fn.id);
				values.set(result.id, EIdentifier(temporary));
				if (!referencedValues.exists(result.id))
					statements.push(SExpr(ECast(new CType(TVoid), DName(null), EIdentifier(temporary))));
			case "set":
				if (instruction.result != null || call.returnType != IRTVoid || call.arguments.length != 3)
					return fail(("StringMap set `" + instruction.id + "` in `" + fn.id + "` lost its Void map/key/value signature"));
				final storedValueType = valueType(fn, call.arguments[2]);
				if (storedValueType == null)
					return fail(("StringMap set `" + instruction.id + "` in `" + fn.id + "` lost its value type"));
				final declaration = typedDeclarator(storedValueType, DName(null));
				emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNStringMapSetCopy)), [
					requireValue(values, call.arguments[0], fn.id),
					requireValue(values, call.arguments[1], fn.id),
					arrayElementPointer(requireValue(values, call.arguments[2], fn.id), storedValueType, declaration)
				]), boundsAbortName, instruction.id, fn.id);
			case "clear":
				if (instruction.result != null || call.returnType != IRTVoid || call.arguments.length != 1)
					return fail(("StringMap clear `" + instruction.id + "` in `" + fn.id + "` lost its Void receiver signature"));
				emitStatusAbort(statements,
					ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNStringMapClear)), [requireValue(values, call.arguments[0], fn.id)]), boundsAbortName,
					instruction.id, fn.id);
			case "copy":
				final result = requireResult(instruction, fn.id);
				final temporary = requireStringMapTemporary(temporaryNames, result.id, instruction.id, fn.id);
				final declaration = typedDeclarator(result.type, DName(temporary));
				statements.push(SDecl({
					storage: [],
					alignments: [],
					type: declaration.type,
					declarator: declaration.declarator,
					initializer: IExpr(ENull),
					attributes: []
				}));
				emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNStringMapCopy)), [
					requireValue(values, call.arguments[0], fn.id),
					EUnary(AddressOf, EIdentifier(temporary))
				]), boundsAbortName, instruction.id, fn.id);
				values.set(result.id, EIdentifier(temporary));
			case "iterator" | "keys" | "key-value-iterator":
				final result = requireResult(instruction, fn.id);
				final temporary = requireStringMapTemporary(temporaryNames, result.id, instruction.id, fn.id);
				final declaration = typedDeclarator(result.type, DName(temporary));
				statements.push(SDecl({
					storage: [],
					alignments: [],
					type: declaration.type,
					declarator: declaration.declarator,
					initializer: IExpr(ENull),
					attributes: []
				}));
				final runtimeCall = if (operation == "iterator") ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNStringMapValueIterator)),
					[
						requireValue(values, call.arguments[0], fn.id),
						EUnary(AddressOf, EIdentifier(temporary))
					]) else if (operation == "keys") ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNStringMapKeyIterator)), [
						requireValue(values, call.arguments[0], fn.id),
						EUnary(AddressOf, EIdentifier(temporary))
				]) else {
						final iteratorElement = switch result.type {
							case IRTInstance(iteratorId): iteratorElementTypes.get(iteratorId);
							case _: null;
						};
						final pairId = switch iteratorElement {
							case IRTInstance(instanceId): instanceId;
							case _: return fail(("StringMap keyValueIterator `" + instruction.id + "` lost its pair aggregate"));
						};
						final pairType = new CType(TStruct(requireAggregateTag(pairId)));
						ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNStringMapPairIterator)), [
							requireValue(values, call.arguments[0], fn.id),
							ESizeOfType(pairType, DName(null)),
							EAlignOfType(pairType, DName(null)),
							EOffsetOf(pairType, DName(null), requireAggregateFieldName(pairId, "key", instruction.id, fn.id)),
							EOffsetOf(pairType, DName(null), requireAggregateFieldName(pairId, "value", instruction.id, fn.id)),
							EUnary(AddressOf, EIdentifier(temporary))
						]);
				};
				emitStatusAbort(statements, runtimeCall, boundsAbortName, instruction.id, fn.id);
				values.set(result.id, EIdentifier(temporary));
			case "to-string":
				final result = requireResult(instruction, fn.id);
				final temporary = requireStringMapTemporary(temporaryNames, result.id, instruction.id, fn.id);
				final declaration = typedDeclarator(result.type, DName(temporary));
				final receiverType = valueType(fn, call.arguments[0]);
				if (receiverType == null)
					return fail(("StringMap toString `" + instruction.id + "` lost its receiver type"));
				final storedType = requireStringMapValueType(receiverType, instruction.id, fn.id);
				final formatName = switch storedType {
					case IRTBool: new CIdentifier("HXC_STRING_MAP_FORMAT_BOOL");
					case IRTInt(32, true): new CIdentifier("HXC_STRING_MAP_FORMAT_INT32");
					case _: return fail(("StringMap toString `" + instruction.id + "` has no primitive format"));
				};
				statements.push(SDecl({
					storage: [],
					alignments: [],
					type: declaration.type,
					declarator: declaration.declarator,
					initializer: IExpr(constantExpressionForType(IRCNull, result.type)),
					attributes: []
				}));
				emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNStringMapToString)), [
					requireValue(values, call.arguments[0], fn.id),
					EIdentifier(formatName),
					EUnary(AddressOf, EIdentifier(temporary))
				]), boundsAbortName, instruction.id, fn.id);
				values.set(result.id, EIdentifier(temporary));
			case "exists" | "remove":
				final result = requireResult(instruction, fn.id);
				final temporary = requireStringMapTemporary(temporaryNames, result.id, instruction.id, fn.id);
				final declaration = typedDeclarator(result.type, DName(temporary));
				statements.push(SDecl({
					storage: [],
					alignments: [],
					type: declaration.type,
					declarator: declaration.declarator,
					initializer: null,
					attributes: []
				}));
				final runtimeName = operation == "exists" ? CBRNStringMapExists : CBRNStringMapRemove;
				emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(runtimeName)), [
					requireValue(values, call.arguments[0], fn.id),
					requireValue(values, call.arguments[1], fn.id),
					EUnary(AddressOf, EIdentifier(temporary))
				]), boundsAbortName, instruction.id, fn.id);
				values.set(result.id, EIdentifier(temporary));
				if (!referencedValues.exists(result.id))
					statements.push(SExpr(ECast(new CType(TVoid), DName(null), EIdentifier(temporary))));
			case "get":
				final result = requireResult(instruction, fn.id);
				final temporary = requireStringMapTemporary(temporaryNames, result.id, instruction.id, fn.id);
				final declaration = typedDeclarator(result.type, DName(temporary));
				statements.push(SDecl({
					storage: [],
					alignments: [],
					type: declaration.type,
					declarator: declaration.declarator,
					initializer: IExpr(constantExpressionForType(IRCNull, result.type)),
					attributes: []
				}));
				final outputs:{value:CExpr, found:CExpr} = switch result.type {
					case IRTString | IRTManagedString:
						final foundName = derivedLifecycleName(temporary, "found");
						statements.push(SDecl({
							storage: [],
							alignments: [],
							type: new CType(TBool),
							declarator: DName(foundName),
							initializer: IExpr(EBool(false)),
							attributes: []
						}));
						{value: EUnary(AddressOf, EIdentifier(temporary)), found: EUnary(AddressOf, EIdentifier(foundName))};
					case IRTNullable(_, IRNTagged):
						final optional = requireOptional(result.type);
						{
							value: EUnary(AddressOf, EMember(EIdentifier(temporary), optional.payloadName, false)),
							found: EUnary(AddressOf, EMember(EIdentifier(temporary), optional.presenceName, false))
						};
					case _:
						return fail(("StringMap get `" + instruction.id + "` in `" + fn.id + "` has no nullable result carrier"));
				};
				emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNStringMapGetCopy)), [
					requireValue(values, call.arguments[0], fn.id),
					requireValue(values, call.arguments[1], fn.id),
					outputs.value,
					outputs.found
				]), boundsAbortName, instruction.id, fn.id);
				values.set(result.id, EIdentifier(temporary));
				if (!referencedValues.exists(result.id)) {
					switch result.type {
						case IRTManagedString:
							return fail(("StringMap get `" + instruction.id + "` in `" + fn.id + "` left an owned managed String result unconsumed"));
						case _:
							statements.push(SExpr(ECast(new CType(TVoid), DName(null), EIdentifier(temporary))));
					}
				}
			case _:
				fail(("StringMap call `" + instruction.id + "` in `" + fn.id + "` names unsupported operation `" + operation + "`"));
		}
	}

	function requireStringMapValueType(type:HxcIRTypeRef, instructionId:String, functionId:String):HxcIRTypeRef {
		return switch type {
			case IRTInstance(instanceId):
				final value = stringMapValueTypes.get(instanceId);
				if (value == null) fail('StringMap operation `$instructionId` in `$functionId` has unknown specialization `$instanceId`'); else value;
			case _:
				fail('StringMap operation `$instructionId` in `$functionId` lost its specialized instance type');
		};
	}

	/** Emit validator-approved shared-cursor Iterator operations. */
	function emitIteratorCall(statements:Array<CStmt>, values:Map<String, CExpr>, referencedValues:Map<String, Bool>, instruction:HxcIRInstruction,
			call:HxcIRCall, temporaryNames:Map<String, CIdentifier>, lineDirectives:Bool, boundsAbortName:Null<CIdentifier>, fn:HxcIRFunction):Void {
		var collectorArguments:Array<CExpr> = [];
		final operation = switch call.dispatch {
			case IRCDRuntime("iterator", value): value;
			case IRCDRuntime("gc-iterator", value):
				final program = managedProgram;
				if (program == null)
					return fail(("collector-owned Array cursor `" + instruction.id + "` has no executable collector context"));
				collectorArguments = [EUnary(AddressOf, EIdentifier(program.collector))];
				value;
			case _: return fail(("Iterator emitter received a non-Iterator call in `" + fn.id + "`"));
		};
		final result = requireResult(instruction, fn.id);
		final temporary = requireIteratorTemporary(temporaryNames, result.id, instruction.id, fn.id);
		final declaration = typedDeclarator(result.type, DName(temporary));
		addLineDirective(statements, instruction.source, lineDirectives);
		// Creation publishes only a complete iterator and requires a null output
		// slot. Other operations intentionally receive uninitialized typed storage.
		statements.push(SDecl({
			storage: [],
			alignments: [],
			type: declaration.type,
			declarator: declaration.declarator,
			initializer: switch operation {
				case "create-array-values" | "create-array-key-values":
					IExpr(constantExpressionForType(IRCNull, result.type));
				case _: null;
			},
			attributes: []
		}));
		switch operation {
			case "create-array-values":
				final create = collectorArguments.length == 0 ? CBRNIteratorCreateArrayValues : CBRNGcIteratorCreateArrayValues;
				emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(create)), collectorArguments.concat([
					requireValue(values, call.arguments[0], fn.id),
					EUnary(AddressOf, EIdentifier(temporary))
				])), boundsAbortName, instruction.id, fn.id);
			case "create-array-key-values":
				final iteratorElement = switch result.type {
					case IRTInstance(iteratorId): iteratorElementTypes.get(iteratorId);
					case _: null;
				};
				final pairId = switch iteratorElement {
					case IRTInstance(instanceId): instanceId;
					case _: return fail(("Array keyValueIterator `" + instruction.id + "` lost its pair aggregate"));
				};
				final pairType = new CType(TStruct(requireAggregateTag(pairId)));
				final create = collectorArguments.length == 0 ? CBRNIteratorCreateArrayPairs : CBRNGcIteratorCreateArrayPairs;
				emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(create)), collectorArguments.concat([
					requireValue(values, call.arguments[0], fn.id),
					ESizeOfType(pairType, DName(null)),
					EAlignOfType(pairType, DName(null)),
					EOffsetOf(pairType, DName(null), requireAggregateFieldName(pairId, "key", instruction.id, fn.id)),
					EOffsetOf(pairType, DName(null), requireAggregateFieldName(pairId, "value", instruction.id, fn.id)),
					EUnary(AddressOf, EIdentifier(temporary))
				])), boundsAbortName, instruction.id, fn.id);
			case "has-next":
				emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNIteratorHasNext)), [
					requireValue(values, call.arguments[0], fn.id),
					EUnary(AddressOf, EIdentifier(temporary))
				]), boundsAbortName, instruction.id, fn.id);
			case "next":
				emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNIteratorNextMove)), [
					requireValue(values, call.arguments[0], fn.id),
					EUnary(AddressOf, EIdentifier(temporary))
				]), boundsAbortName, instruction.id, fn.id);
			case _:
				fail(("Iterator call `" + instruction.id + "` in `" + fn.id + "` names unsupported operation `" + operation + "`"));
		}
		values.set(result.id, EIdentifier(temporary));
		if (!referencedValues.exists(result.id))
			statements.push(SExpr(ECast(new CType(TVoid), DName(null), EIdentifier(temporary))));
	}

	static function requireIteratorTemporary(temporaryNames:Map<String, CIdentifier>, resultId:String, instructionId:String, functionId:String):CIdentifier {
		final temporary = temporaryNames.get(resultId);
		if (temporary == null)
			return fail('Iterator call `$instructionId` in `$functionId` has no finalized result temporary');
		return temporary;
	}

	function requireStringMapPlan(type:HxcIRTypeRef, instructionId:String, functionId:String):CLoweredBodyStringMap {
		final instanceId = switch type {
			case IRTInstance(value): value;
			case _:
				return fail('StringMap operation `$instructionId` in `$functionId` lost its specialized instance type');
		};
		final plan = stringMapsByInstance.get(instanceId);
		if (plan == null)
			return fail('StringMap operation `$instructionId` in `$functionId` has no finalized value-lifecycle plan');
		if (plan.hasLifecycle() && (plan.copyName == null || plan.assignName == null || plan.destroyName == null))
			return fail('managed StringMap `$instanceId` lost its complete value callback trio');
		if (!plan.hasLifecycle() && (plan.copyName != null || plan.assignName != null || plan.destroyName != null))
			return fail('trivial StringMap `$instanceId` unexpectedly received value callbacks');
		return plan;
	}

	static function requireStringMapTemporary(temporaryNames:Map<String, CIdentifier>, resultId:String, instructionId:String, functionId:String):CIdentifier {
		final temporary = temporaryNames.get(resultId);
		if (temporary == null)
			return fail('StringMap call `$instructionId` in `$functionId` has no finalized result temporary');
		return temporary;
	}

	/** Emit ObjectMap and EnumValueMap calls with exact unboxed key/value storage. */
	function emitTypedMapCall(statements:Array<CStmt>, values:Map<String, CExpr>, referencedValues:Map<String, Bool>, instruction:HxcIRInstruction,
			call:HxcIRCall, temporaryNames:Map<String, CIdentifier>, lineDirectives:Bool, boundsAbortName:Null<CIdentifier>, fn:HxcIRFunction):Void {
		final dispatch = switch call.dispatch {
			case IRCDRuntime(feature, operation) if (feature == "object-map" || feature == "enum-value-map" || feature == "gc-string-map"):
				{feature: feature, operation: operation};
			case _: return fail(("typed-map emitter received a non-map call in `" + fn.id + "`"));
		};
		final operation = dispatch.operation;
		final mapType = if (operation == "create" || operation == "copy") requireResult(instruction, fn.id).type else {
			final receiver = valueType(fn, call.arguments[0]);
			if (receiver == null)
				return fail(("typed-map `" + operation + "` `" + instruction.id + "` lost its receiver type"));
			receiver;
		};
		final plan = requireTypedMapPlan(mapType, instruction.id, fn.id);
		if (plan.prepared.featureId() != dispatch.feature)
			return fail(("typed-map `"
				+ instruction.id
				+ "` dispatched `"
				+ dispatch.feature
				+ "` through `"
				+ (plan.prepared.featureId())
				+ "` policy"));
		final keyDeclaration = typedDeclarator(plan.prepared.key.irType, DName(null));
		final valueDeclaration = typedDeclarator(plan.prepared.value.irType, DName(null));
		final keyOps = typedMapKeyOps(plan, keyDeclaration);
		final valueOps = typedMapValueOps(plan, valueDeclaration);
		addLineDirective(statements, instruction.source, lineDirectives);
		switch operation {
			case "create" | "copy":
				final result = requireResult(instruction, fn.id);
				final temporary = requireTypedMapTemporary(temporaryNames, result.id, instruction.id, fn.id);
				final declaration = typedDeclarator(result.type, DName(temporary));
				statements.push(SDecl({
					storage: [],
					alignments: [],
					type: declaration.type,
					declarator: declaration.declarator,
					initializer: IExpr(ENull),
					attributes: []
				}));
				final program = managedProgram;
				if (program == null)
					return fail(("collector-owned typed map `" + instruction.id + "` has no executable collector context"));
				emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNGcAllocate)), [
					EUnary(AddressOf, EIdentifier(program.collector)),
					ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNTypedMapTypeDescriptor)), []),
					ECast(new CType(TVoid), DPointer(DPointer(DName(null), []), []), EUnary(AddressOf, EIdentifier(temporary)))
				]), boundsAbortName, instruction.id, fn.id);
				emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNTypedMapInitCollectorOwned)), [
					EUnary(AddressOf, EIdentifier(program.collector)),
					ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNDefaultAllocator)), []),
					keyOps,
					valueOps,
					EIdentifier(temporary)
				]), boundsAbortName, instruction.id, fn.id);
				if (operation == "copy")
					emitStatusAbort(statements,
						ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNTypedMapCopyInPlace)),
							[requireValue(values, call.arguments[0], fn.id), EIdentifier(temporary)]),
						boundsAbortName, instruction.id, fn.id);
				values.set(result.id, EIdentifier(temporary));
			case "set":
				if (instruction.result != null || call.returnType != IRTVoid || call.arguments.length != 3)
					return fail(("typed-map set `" + instruction.id + "` lost its map/key/value/Void signature"));
				emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNTypedMapSetCopy)), [
					requireValue(values, call.arguments[0], fn.id),
					arrayElementPointer(requireValue(values, call.arguments[1], fn.id), plan.prepared.key.irType, keyDeclaration),
					arrayElementPointer(requireValue(values, call.arguments[2], fn.id), plan.prepared.value.irType, valueDeclaration)
				]), boundsAbortName, instruction.id, fn.id);
			case "clear":
				if (instruction.result != null || call.returnType != IRTVoid || call.arguments.length != 1)
					return fail(("typed-map clear `" + instruction.id + "` lost its receiver/Void signature"));
				emitStatusAbort(statements,
					ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNTypedMapClear)), [requireValue(values, call.arguments[0], fn.id)]), boundsAbortName,
					instruction.id, fn.id);
			case "exists" | "remove":
				final result = requireResult(instruction, fn.id);
				final temporary = requireTypedMapTemporary(temporaryNames, result.id, instruction.id, fn.id);
				statements.push(SDecl({
					storage: [],
					alignments: [],
					type: new CType(TBool),
					declarator: DName(temporary),
					initializer: null,
					attributes: []
				}));
				final runtimeName = operation == "exists" ? CBRNTypedMapExists : CBRNTypedMapRemove;
				emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(runtimeName)), [
					requireValue(values, call.arguments[0], fn.id),
					arrayElementPointer(requireValue(values, call.arguments[1], fn.id), plan.prepared.key.irType, keyDeclaration),
					EUnary(AddressOf, EIdentifier(temporary))
				]), boundsAbortName, instruction.id, fn.id);
				values.set(result.id, EIdentifier(temporary));
				if (!referencedValues.exists(result.id))
					statements.push(ignoreExpression(EIdentifier(temporary)));
			case "get":
				final result = requireResult(instruction, fn.id);
				final temporary = requireTypedMapTemporary(temporaryNames, result.id, instruction.id, fn.id);
				final declaration = typedDeclarator(result.type, DName(temporary));
				statements.push(SDecl({
					storage: [],
					alignments: [],
					type: declaration.type,
					declarator: declaration.declarator,
					initializer: IExpr(constantExpressionForType(IRCNull, result.type)),
					attributes: []
				}));
				final outputs:{value:CExpr, found:CExpr} = switch result.type {
					case IRTPointer(_, _):
						final foundName = derivedLifecycleName(temporary, "found");
						statements.push(SDecl({
							storage: [],
							alignments: [],
							type: new CType(TBool),
							declarator: DName(foundName),
							initializer: IExpr(EBool(false)),
							attributes: []
						}));
						{value: EUnary(AddressOf, EIdentifier(temporary)), found: EUnary(AddressOf, EIdentifier(foundName))};
					case IRTNullable(_, IRNTagged):
						final optional = requireOptional(result.type);
						{
							value: EUnary(AddressOf, EMember(EIdentifier(temporary), optional.payloadName, false)),
							found: EUnary(AddressOf, EMember(EIdentifier(temporary), optional.presenceName, false))
						};
					case _: return fail(("typed-map get `" + instruction.id + "` has no nullable result carrier"));
				};
				emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNTypedMapGetCopy)), [
					requireValue(values, call.arguments[0], fn.id),
					arrayElementPointer(requireValue(values, call.arguments[1], fn.id), plan.prepared.key.irType, keyDeclaration),
					outputs.value,
					outputs.found
				]), boundsAbortName, instruction.id, fn.id);
				values.set(result.id, EIdentifier(temporary));
			case "iterator" | "keys" | "key-value-iterator":
				final result = requireResult(instruction, fn.id);
				final temporary = requireTypedMapTemporary(temporaryNames, result.id, instruction.id, fn.id);
				final declaration = typedDeclarator(result.type, DName(temporary));
				statements.push(SDecl({
					storage: [],
					alignments: [],
					type: declaration.type,
					declarator: declaration.declarator,
					initializer: IExpr(ENull),
					attributes: []
				}));
				final elementType = switch result.type {
					case IRTInstance(iteratorId): iteratorElementTypes.get(iteratorId);
					case _: null;
				};
				if (elementType == null)
					return fail(("typed-map iterator `" + instruction.id + "` lost its exact element specialization"));
				final elementDeclaration = typedDeclarator(elementType, DName(null));
				final elementOps = typedMapIteratorElementOps(elementDeclaration, mapLifetime(plan, elementType));
				final runtimeCall = if (operation == "iterator") ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNTypedMapValueIterator)),
					[
						requireValue(values, call.arguments[0], fn.id),
						elementOps,
						EUnary(AddressOf, EIdentifier(temporary))
					]) else if (operation == "keys") ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNTypedMapKeyIterator)), [
						requireValue(values, call.arguments[0], fn.id),
						elementOps,
						EUnary(AddressOf, EIdentifier(temporary))
				]) else {
						final pairId = switch elementType {
							case IRTInstance(instanceId): instanceId;
							case _: return fail(("typed-map keyValueIterator `" + instruction.id + "` lost its pair aggregate"));
						};
						final pairType = new CType(TStruct(requireAggregateTag(pairId)));
						ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNTypedMapPairIterator)), [
							requireValue(values, call.arguments[0], fn.id),
							elementOps,
							EOffsetOf(pairType, DName(null), requireAggregateFieldName(pairId, "key", instruction.id, fn.id)),
							EOffsetOf(pairType, DName(null), requireAggregateFieldName(pairId, "value", instruction.id, fn.id)),
							EUnary(AddressOf, EIdentifier(temporary))
						]);
				};
				emitStatusAbort(statements, runtimeCall, boundsAbortName, instruction.id, fn.id);
				values.set(result.id, EIdentifier(temporary));
			case _:
				fail(("typed-map call `" + instruction.id + "` in `" + fn.id + "` names unsupported operation `" + operation + "`"));
		}
	}

	function typedMapKeyOps(plan:CLoweredBodyTypedMap, declaration:CTypedDeclarator):CExpr {
		final lifetime = mapLifetime(plan, plan.prepared.key.irType);
		return ECompoundLiteral(new CType(TNamed(CBodyRuntimeNames.identifier(CBRNTypedMapKeyOpsType))), DName(null), IList([
			{designators: [], value: IExpr(ESizeOfType(declaration.type, declaration.declarator))},
			{designators: [], value: IExpr(EAlignOfType(declaration.type, declaration.declarator))},
			{designators: [], value: IExpr(ENull)},
			{designators: [], value: IExpr(lifetime == null ? ENull : EIdentifier(lifetime.copy))},
			{designators: [], value: IExpr(lifetime == null ? ENull : EIdentifier(lifetime.destroy))},
			{designators: [], value: IExpr(plan.keyTraceName == null ? ENull : EIdentifier(plan.keyTraceName))},
			{designators: [], value: IExpr(EIdentifier(plan.hashName))},
			{designators: [], value: IExpr(EIdentifier(plan.equalName))}
		]));
	}

	function typedMapValueOps(plan:CLoweredBodyTypedMap, declaration:CTypedDeclarator):CExpr {
		final lifetime = mapLifetime(plan, plan.prepared.value.irType);
		return ECompoundLiteral(new CType(TNamed(CBodyRuntimeNames.identifier(CBRNTypedMapValueOpsType))), DName(null), IList([
			{designators: [], value: IExpr(ESizeOfType(declaration.type, declaration.declarator))},
			{designators: [], value: IExpr(EAlignOfType(declaration.type, declaration.declarator))},
			{designators: [], value: IExpr(ENull)},
			{designators: [], value: IExpr(lifetime == null ? ENull : EIdentifier(lifetime.copy))},
			{designators: [], value: IExpr(lifetime == null ? ENull : EIdentifier(lifetime.destroy))},
			{designators: [], value: IExpr(plan.valueTraceName == null ? ENull : EIdentifier(plan.valueTraceName))}
		]));
	}

	function typedMapIteratorElementOps(declaration:CTypedDeclarator, ?lifetime:CLoweredMapLifetime):CExpr
		return ECompoundLiteral(new CType(TNamed(CBodyRuntimeNames.identifier(CBRNIteratorElementOpsType))), DName(null), IList([
			{designators: [], value: IExpr(ESizeOfType(declaration.type, declaration.declarator))},
			{designators: [], value: IExpr(EAlignOfType(declaration.type, declaration.declarator))},
			{designators: [], value: IExpr(ENull)},
			{designators: [], value: IExpr(lifetime == null ? ENull : EIdentifier(lifetime.copy))},
			{designators: [], value: IExpr(lifetime == null ? ENull : EIdentifier(lifetime.destroy))},
			{designators: [], value: IExpr(ENull)}
		]));

	function requireTypedMapPlan(type:HxcIRTypeRef, instructionId:String, functionId:String):CLoweredBodyTypedMap {
		final instanceId = switch type {
			case IRTInstance(value): value;
			case _: return fail('typed-map operation `$instructionId` in `$functionId` lost its specialized instance type');
		};
		final plan = typedMapsByInstance.get(instanceId);
		return plan == null ? fail('typed-map operation `$instructionId` in `$functionId` has unknown specialization `$instanceId`') : plan;
	}

	static function requireTypedMapTemporary(temporaryNames:Map<String, CIdentifier>, resultId:String, instructionId:String, functionId:String):CIdentifier {
		final temporary = temporaryNames.get(resultId);
		return temporary == null ? fail('typed-map call `$instructionId` in `$functionId` has no finalized result temporary') : temporary;
	}

	/** Emit one validator-approved managed Array operation through checked hxrt calls. */
	function emitManagedArrayCall(statements:Array<CStmt>, values:Map<String, CExpr>, referencedValues:Map<String, Bool>, instruction:HxcIRInstruction,
			call:HxcIRCall, temporaryNames:Map<String, CIdentifier>, lineDirectives:Bool, boundsAbortName:Null<CIdentifier>, fn:HxcIRFunction):Void {
		final operation = switch call.dispatch {
			case IRCDRuntime("array", value): value;
			case _: return fail(("managed Array emitter received a non-Array call in `" + fn.id + "`"));
		};
		if (operation == "sort") {
			if (call.arguments.length != 2 || call.returnType != IRTVoid)
				return fail(("Array sort `" + instruction.id + "` in `" + fn.id + "` lost its receiver/comparator/Void signature"));
			final receiverType = valueType(fn, call.arguments[0]);
			if (receiverType == null)
				return fail(("Array sort `" + instruction.id + "` in `" + fn.id + "` lost its receiver type"));
			final instanceId = requireArrayInstanceId(receiverType, instruction.id, fn.id);
			final arrayPlan = requireArrayPlan(instanceId);
			final adapter = arrayPlan.sortAdapterName;
			if (adapter == null)
				return fail(("Array sort `" + instruction.id + "` in `" + fn.id + "` lost its typed comparator adapter"));
			final comparator = requireValue(values, call.arguments[1], fn.id);
			final comparatorLocal = switch comparator {
				case EIdentifier(name): name;
				case _:
					return fail(("Array sort `" + instruction.id + "` in `" + fn.id + "` comparator is not an addressable staged local"));
			};
			addLineDirective(statements, instruction.source, lineDirectives);
			emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNArraySort)), [
				requireValue(values, call.arguments[0], fn.id),
				EIdentifier(adapter),
				ECast(new CType(TVoid), DPointer(DName(null), []), EUnary(AddressOf, EIdentifier(comparatorLocal)))
			]), boundsAbortName, instruction.id, fn.id);
			return;
		}
		if (operation == "resize-zero") {
			if (call.arguments.length != 1 || call.returnType != IRTVoid)
				return fail(("Array resize-zero `" + instruction.id + "` in `" + fn.id + "` lost its receiver/Void signature"));
			final receiverType = valueType(fn, call.arguments[0]);
			if (receiverType == null)
				return fail(("Array resize-zero `" + instruction.id + "` in `" + fn.id + "` lost its receiver type"));
			requireArrayPlan(requireArrayInstanceId(receiverType, instruction.id, fn.id));
			final receiver = requireValue(values, call.arguments[0], fn.id);
			final storage = EMember(receiver, CBodyRuntimeNames.identifier(CBRNArrayValueMember), true);
			addLineDirective(statements, instruction.source, lineDirectives);
			emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNArrayStorageResize)), [
				EUnary(AddressOf, storage),
				ECast(new CType(TSizeT), DName(null), EInt(CIntegerLiteral.decimal("0"))),
				ENull
			]), boundsAbortName, instruction.id, fn.id);
			return;
		}
		if (operation == "resize-default") {
			if (call.arguments.length != 2 || call.returnType != IRTVoid)
				return fail(("Array resize-default `" + instruction.id + "` in `" + fn.id + "` lost its receiver/length/Void signature"));
			final receiverType = valueType(fn, call.arguments[0]);
			if (receiverType == null)
				return fail(("Array resize-default `" + instruction.id + "` in `" + fn.id + "` lost its receiver type"));
			final instanceId = requireArrayInstanceId(receiverType, instruction.id, fn.id);
			final elementType = requireArrayElementType(instanceId);
			requireArrayPlan(instanceId);
			final lengthType = valueType(fn, call.arguments[1]);
			if (lengthType == null || exactTypeKey(lengthType) != exactTypeKey(IRTInt(32, true)))
				return fail(("Array resize-default `" + instruction.id + "` in `" + fn.id + "` lost its Haxe Int length"));
			final elementDeclaration = typedDeclarator(elementType, DName(null));
			final defaultElement = EUnary(AddressOf,
				ECompoundLiteral(elementDeclaration.type, elementDeclaration.declarator,
					IList([{designators: [], value: IExpr(EInt(CIntegerLiteral.decimal("0")))}])));
			addLineDirective(statements, instruction.source, lineDirectives);
			emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNArrayResizeDefault)), [
				requireValue(values, call.arguments[0], fn.id),
				requireValue(values, call.arguments[1], fn.id),
				defaultElement
			]), boundsAbortName, instruction.id, fn.id);
			return;
		}
		if (operation == "splice-one-discard") {
			if (call.arguments.length != 2 || call.returnType != IRTVoid)
				return fail(("Array splice-one-discard `" + instruction.id + "` in `" + fn.id + "` lost its receiver/index/Void signature"));
			final receiverType = valueType(fn, call.arguments[0]);
			if (receiverType == null)
				return fail(("Array splice-one-discard `" + instruction.id + "` in `" + fn.id + "` lost its receiver type"));
			requireArrayPlan(requireArrayInstanceId(receiverType, instruction.id, fn.id));
			final indexType = valueType(fn, call.arguments[1]);
			if (indexType == null || exactTypeKey(indexType) != exactTypeKey(IRTInt(32, true)))
				return fail(("Array splice-one-discard `" + instruction.id + "` in `" + fn.id + "` lost its Haxe Int position"));
			addLineDirective(statements, instruction.source, lineDirectives);
			emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNArraySpliceOneDiscard)), [
				requireValue(values, call.arguments[0], fn.id),
				requireValue(values, call.arguments[1], fn.id)
			]), boundsAbortName, instruction.id, fn.id);
			return;
		}
		if (operation == "splice-discard") {
			if (call.arguments.length != 3 || call.returnType != IRTVoid)
				return fail(("Array splice-discard `" + instruction.id + "` in `" + fn.id + "` lost its receiver/position/length/Void signature"));
			final receiverType = valueType(fn, call.arguments[0]);
			if (receiverType == null)
				return fail(("Array splice-discard `" + instruction.id + "` in `" + fn.id + "` lost its receiver type"));
			requireArrayPlan(requireArrayInstanceId(receiverType, instruction.id, fn.id));
			for (argumentIndex in 1...3) {
				final argumentType = valueType(fn, call.arguments[argumentIndex]);
				if (argumentType == null || exactTypeKey(argumentType) != exactTypeKey(IRTInt(32, true)))
					return fail(("Array splice-discard `" + instruction.id + "` in `" + fn.id + "` lost Haxe Int argument " + argumentIndex));
			}
			addLineDirective(statements, instruction.source, lineDirectives);
			emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNArraySpliceDiscard)), [
				requireValue(values, call.arguments[0], fn.id),
				requireValue(values, call.arguments[1], fn.id),
				requireValue(values, call.arguments[2], fn.id)
			]), boundsAbortName, instruction.id, fn.id);
			return;
		}
		if (operation == "insert") {
			if (call.arguments.length != 3 || call.returnType != IRTVoid)
				return fail(("Array insert `" + instruction.id + "` in `" + fn.id + "` lost its receiver/index/element/Void signature"));
			final receiverType = valueType(fn, call.arguments[0]);
			if (receiverType == null)
				return fail(("Array insert `" + instruction.id + "` in `" + fn.id + "` lost its receiver type"));
			final instanceId = requireArrayInstanceId(receiverType, instruction.id, fn.id);
			final elementType = requireArrayElementType(instanceId);
			requireArrayPlan(instanceId);
			final indexType = valueType(fn, call.arguments[1]);
			if (indexType == null || exactTypeKey(indexType) != exactTypeKey(IRTInt(32, true)))
				return fail(("Array insert `" + instruction.id + "` in `" + fn.id + "` lost its Haxe Int position"));
			final actualElementType = valueType(fn, call.arguments[2]);
			if (actualElementType == null || exactTypeKey(actualElementType) != exactTypeKey(elementType))
				return fail(("Array insert `" + instruction.id + "` in `" + fn.id + "` lost its exact element type"));
			final elementDeclaration = typedDeclarator(elementType, DName(null));
			addLineDirective(statements, instruction.source, lineDirectives);
			emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNArrayInsertCopy)), [
				requireValue(values, call.arguments[0], fn.id),
				requireValue(values, call.arguments[1], fn.id),
				arrayElementPointer(requireValue(values, call.arguments[2], fn.id), elementType, elementDeclaration)
			]), boundsAbortName, instruction.id, fn.id);
			return;
		}
		final result = requireResult(instruction, fn.id);
		final temporary = temporaryNames.get(result.id);
		if (temporary == null)
			return fail(("managed Array call `" + instruction.id + "` in `" + fn.id + "` has no finalized result temporary"));
		addLineDirective(statements, instruction.source, lineDirectives);
		switch operation {
			case "splice-one-copy" | "splice-copy":
				final expectedArgumentCount = operation == "splice-one-copy" ? 2 : 3;
				if (call.arguments.length != expectedArgumentCount)
					return fail(("Array " + operation + " `" + instruction.id + "` in `" + fn.id + "` lost its receiver, position, or length"));
				final instanceId = requireArrayInstanceId(result.type, instruction.id, fn.id);
				final elementType = requireArrayElementType(instanceId);
				final arrayPlan = requireArrayPlan(instanceId);
				final resultDeclaration = typedDeclarator(result.type, DName(temporary));
				statements.push(SDecl({
					storage: [],
					alignments: [],
					type: resultDeclaration.type,
					declarator: resultDeclaration.declarator,
					initializer: IExpr(ENull),
					attributes: []
				}));
				final elementDeclaration = typedDeclarator(elementType, DName(null));
				final elementOperations = if (arrayPlan.hasLifecycle()) {
					if (arrayPlan.copyName == null || arrayPlan.assignName == null || arrayPlan.destroyName == null)
						return fail('managed Array `$instanceId` lost its finalized lifecycle callback names');
					ECompoundLiteral(new CType(TNamed(CBodyRuntimeNames.identifier(CBRNArrayElementOpsType))), DName(null), IList([
						{designators: [], value: IExpr(ESizeOfType(elementDeclaration.type, elementDeclaration.declarator))},
						{designators: [], value: IExpr(EAlignOfType(elementDeclaration.type, elementDeclaration.declarator))},
						{designators: [], value: IExpr(ENull)},
						{designators: [], value: IExpr(EIdentifier(arrayPlan.copyName))},
						{designators: [], value: IExpr(EIdentifier(arrayPlan.assignName))},
						{designators: [], value: IExpr(EIdentifier(arrayPlan.destroyName))}
					]));
				} else ECompoundLiteral(new CType(TNamed(CBodyRuntimeNames.identifier(CBRNArrayElementOpsType))), DName(null), IList([
					{designators: [], value: IExpr(ESizeOfType(elementDeclaration.type, elementDeclaration.declarator))},
					{designators: [], value: IExpr(EAlignOfType(elementDeclaration.type, elementDeclaration.declarator))},
					{designators: [], value: IExpr(ENull)},
					{designators: [], value: IExpr(ENull)},
					{designators: [], value: IExpr(ENull)},
					{designators: [], value: IExpr(ENull)}
				]));
				if (arrayPlan.prepared.managedByCollector) {
					final descriptor = arrayPlan.descriptorName;
					final program = managedProgram;
					if (descriptor == null || program == null)
						return fail('collector-managed Array `$instanceId` lost its descriptor or program context');
					emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNGcAllocate)), [
						EUnary(AddressOf, EIdentifier(program.collector)),
						EUnary(AddressOf, EIdentifier(descriptor)),
						ECast(new CType(TVoid), DPointer(DPointer(DName(null), []), []), EUnary(AddressOf, EIdentifier(temporary)))
					]), boundsAbortName, instruction.id, fn.id);
					emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNArrayInitInPlace)), [
						ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNDefaultAllocator)), []),
						elementOperations,
						EIdentifier(temporary)
					]), boundsAbortName, instruction.id, fn.id);
				} else {
					final createCall = if (arrayPlan.hasLifecycle()) ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNArrayCreate)),
						[
							ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNDefaultAllocator)), []),
							elementOperations,
							EUnary(AddressOf, EIdentifier(temporary))
						]) else ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNArrayCreateTrivial)), [
							ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNDefaultAllocator)), []),
							ESizeOfType(elementDeclaration.type, elementDeclaration.declarator),
							EAlignOfType(elementDeclaration.type, elementDeclaration.declarator),
							EUnary(AddressOf, EIdentifier(temporary))
					]);
					emitStatusAbort(statements, createCall, boundsAbortName, instruction.id, fn.id);
				}
				final spliceArguments = [
					requireValue(values, call.arguments[0], fn.id),
					requireValue(values, call.arguments[1], fn.id)
				];
				if (operation == "splice-copy")
					spliceArguments.push(requireValue(values, call.arguments[2], fn.id));
				spliceArguments.push(EIdentifier(temporary));
				final spliceName = operation == "splice-one-copy" ? CBRNArraySpliceOneCopy : CBRNArraySpliceCopy;
				emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(spliceName)), spliceArguments), boundsAbortName, instruction.id,
					fn.id);
				values.set(result.id, EIdentifier(temporary));
			case "create-literal":
				final instanceId = requireArrayInstanceId(result.type, instruction.id, fn.id);
				final elementType = requireArrayElementType(instanceId);
				final arrayPlan = requireArrayPlan(instanceId);
				final resultDeclaration = typedDeclarator(result.type, DName(temporary));
				statements.push(SDecl({
					storage: [],
					alignments: [],
					type: resultDeclaration.type,
					declarator: resultDeclaration.declarator,
					initializer: IExpr(ENull),
					attributes: []
				}));
				final elementDeclaration = typedDeclarator(elementType, DName(null));
				final elementOperations = if (arrayPlan.hasLifecycle()) {
					if (arrayPlan.copyName == null || arrayPlan.assignName == null || arrayPlan.destroyName == null)
						return fail('managed Array `$instanceId` lost its finalized lifecycle callback names');
					ECompoundLiteral(new CType(TNamed(CBodyRuntimeNames.identifier(CBRNArrayElementOpsType))), DName(null), IList([
						{designators: [], value: IExpr(ESizeOfType(elementDeclaration.type, elementDeclaration.declarator))},
						{designators: [], value: IExpr(EAlignOfType(elementDeclaration.type, elementDeclaration.declarator))},
						{designators: [], value: IExpr(ENull)},
						{designators: [], value: IExpr(EIdentifier(arrayPlan.copyName))},
						{designators: [], value: IExpr(EIdentifier(arrayPlan.assignName))},
						{designators: [], value: IExpr(EIdentifier(arrayPlan.destroyName))}
					]));
				} else {
					ECompoundLiteral(new CType(TNamed(CBodyRuntimeNames.identifier(CBRNArrayElementOpsType))), DName(null), IList([
						{designators: [], value: IExpr(ESizeOfType(elementDeclaration.type, elementDeclaration.declarator))},
						{designators: [], value: IExpr(EAlignOfType(elementDeclaration.type, elementDeclaration.declarator))},
						{designators: [], value: IExpr(ENull)},
						{designators: [], value: IExpr(ENull)},
						{designators: [], value: IExpr(ENull)},
						{designators: [], value: IExpr(ENull)}
					]));
				};
				if (arrayPlan.prepared.managedByCollector) {
					final descriptor = arrayPlan.descriptorName;
					final program = managedProgram;
					if (descriptor == null || program == null)
						return fail('collector-managed Array `$instanceId` lost its descriptor or program context');
					emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNGcAllocate)), [
						EUnary(AddressOf, EIdentifier(program.collector)),
						EUnary(AddressOf, EIdentifier(descriptor)),
						ECast(new CType(TVoid), DPointer(DPointer(DName(null), []), []), EUnary(AddressOf, EIdentifier(temporary)))
					]), boundsAbortName, instruction.id, fn.id);
					emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNArrayInitInPlace)), [
						ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNDefaultAllocator)), []),
						elementOperations,
						EIdentifier(temporary)
					]), boundsAbortName, instruction.id, fn.id);
				} else {
					final createCall = if (arrayPlan.hasLifecycle()) ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNArrayCreate)),
						[
							ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNDefaultAllocator)), []),
							elementOperations,
							EUnary(AddressOf, EIdentifier(temporary))
						]) else ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNArrayCreateTrivial)), [
							ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNDefaultAllocator)), []),
							ESizeOfType(elementDeclaration.type, elementDeclaration.declarator),
							EAlignOfType(elementDeclaration.type, elementDeclaration.declarator),
							EUnary(AddressOf, EIdentifier(temporary))
					]);
					emitStatusAbort(statements, createCall, boundsAbortName, instruction.id, fn.id);
				}
				for (argumentId in call.arguments) {
					final element = requireValue(values, argumentId, fn.id);
					final storage = EMember(EIdentifier(temporary), CBodyRuntimeNames.identifier(CBRNArrayValueMember), true);
					emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNArrayStoragePushCopy)), [
						EUnary(AddressOf, storage),
						arrayElementPointer(element, elementType, elementDeclaration)
					]), boundsAbortName, instruction.id, fn.id);
				}
				values.set(result.id, EIdentifier(temporary));
			case "copy":
				if (call.arguments.length != 1)
					return fail(("Array copy `" + instruction.id + "` in `" + fn.id + "` lost its receiver"));
				final instanceId = requireArrayInstanceId(result.type, instruction.id, fn.id);
				final arrayPlan = requireArrayPlan(instanceId);
				final receiver = requireValue(values, call.arguments[0], fn.id);
				final resultDeclaration = typedDeclarator(result.type, DName(temporary));
				statements.push(SDecl({
					storage: [],
					alignments: [],
					type: resultDeclaration.type,
					declarator: resultDeclaration.declarator,
					initializer: IExpr(ENull),
					attributes: []
				}));
				if (arrayPlan.prepared.managedByCollector) {
					final descriptor = arrayPlan.descriptorName;
					final program = managedProgram;
					if (descriptor == null || program == null)
						return fail('collector-managed Array copy `$instanceId` lost its descriptor or program context');
					emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNGcAllocate)), [
						EUnary(AddressOf, EIdentifier(program.collector)),
						EUnary(AddressOf, EIdentifier(descriptor)),
						ECast(new CType(TVoid), DPointer(DPointer(DName(null), []), []), EUnary(AddressOf, EIdentifier(temporary)))
					]), boundsAbortName, instruction.id, fn.id);
					emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNArrayCopyInPlace)), [receiver, EIdentifier(temporary)]),
						boundsAbortName, instruction.id, fn.id);
				} else {
					emitStatusAbort(statements,
						ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNArrayCopy)), [receiver, EUnary(AddressOf, EIdentifier(temporary))]),
						boundsAbortName, instruction.id, fn.id);
				}
				values.set(result.id, EIdentifier(temporary));
			case "length":
				emitManagedArrayOutCall(statements, values, instruction, call, temporary, CBRNArrayLength, boundsAbortName, fn);
			case "get-checked":
				emitManagedArrayOutCall(statements, values, instruction, call, temporary, CBRNArrayGetCopy, boundsAbortName, fn);
			case "pop" | "shift":
				final operation = switch call.dispatch {
					case IRCDRuntime(_, runtimeOperation): runtimeOperation;
					case _: "array-edge-removal";
				};
				if (call.arguments.length != 1)
					return fail(("Array " + operation + " `" + instruction.id + "` in `" + fn.id + "` lost its receiver"));
				final receiverType = valueType(fn, call.arguments[0]);
				final elementType = receiverType == null ? null : switch receiverType {
					case IRTInstance(instanceId): arrayElementTypes.get(instanceId);
					case _: null;
				};
				if (elementType == null)
					return fail(("Array " + operation + " `" + instruction.id + "` in `" + fn.id + "` lost its exact element type"));
				final declaration = typedDeclarator(result.type, DName(temporary));
				final removalOutputs:{output:CExpr, presence:CExpr} = switch result.type {
					case IRTNullable(payload, IRNTagged):
						if (exactTypeKey(payload) != exactTypeKey(elementType))
							return fail(("Array " + operation + " `" + instruction.id + "` in `" + fn.id + "` has a mismatched optional payload"));
						final optional = requireOptional(result.type);
						{
							output: EUnary(AddressOf, EMember(EIdentifier(temporary), optional.payloadName, false)),
							presence: EUnary(AddressOf, EMember(EIdentifier(temporary), optional.presenceName, false))
						};
					case exact if (exactTypeKey(exact) == exactTypeKey(elementType)):
						{output: EUnary(AddressOf, EIdentifier(temporary)), presence: ENull};
					case _:
						return fail(("Array " + operation + " `" + instruction.id + "` in `" + fn.id + "` has a non-nullable result carrier"));
				}
				statements.push(SDecl({
					storage: [],
					alignments: [],
					type: declaration.type,
					declarator: declaration.declarator,
					initializer: IExpr(constantExpressionForType(IRCNull, result.type)),
					attributes: []
				}));
				final runtimeName = operation == "shift" ? CBRNArrayShiftMove : CBRNArrayPopMove;
				emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(runtimeName)), [
					requireValue(values, call.arguments[0], fn.id),
					removalOutputs.output,
					removalOutputs.presence
				]), boundsAbortName, instruction.id, fn.id);
				values.set(result.id, EIdentifier(temporary));
			case "push":
				emitManagedArrayOutCall(statements, values, instruction, call, temporary, CBRNArrayPushCopy, boundsAbortName, fn);
			case "set":
				if (call.arguments.length != 3)
					return fail(("Array set `" + instruction.id + "` in `" + fn.id + "` lost its three arguments"));
				final arguments = call.arguments.map(valueId -> requireValue(values, valueId, fn.id));
				arguments[1] = ECast(new CType(TSizeT), DName(null), arguments[1]);
				final elementType = valueType(fn, call.arguments[2]);
				if (elementType == null)
					return fail(("Array set `" + instruction.id + "` in `" + fn.id + "` lost its element type"));
				final elementDeclaration = typedDeclarator(elementType, DName(null));
				arguments[2] = arrayElementPointer(arguments[2], elementType, elementDeclaration);
				emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNArraySetCopy)), arguments), boundsAbortName, instruction.id,
					fn.id);
				values.set(result.id, requireValue(values, call.arguments[2], fn.id));
				if (!referencedValues.exists(result.id))
					statements.push(SExpr(ECast(new CType(TVoid), DName(null), requireValue(values, result.id, fn.id))));
				return;
			case "set-grow":
				if (call.arguments.length != 3)
					return fail(("Array set-grow `" + (instruction.id) + "` in `" + (fn.id) + "` lost its three arguments"));
				final receiverType = valueType(fn, call.arguments[0]);
				if (receiverType == null)
					return fail(("Array set-grow `" + (instruction.id) + "` in `" + (fn.id) + "` lost its receiver type"));
				final instanceId = requireArrayInstanceId(receiverType, instruction.id, fn.id);
				final elementType = requireArrayElementType(instanceId);
				requireArrayPlan(instanceId);
				final arguments = call.arguments.map(valueId -> requireValue(values, valueId, fn.id));
				final elementDeclaration = typedDeclarator(elementType, DName(null));
				arguments[2] = arrayElementPointer(arguments[2], elementType, elementDeclaration);
				arguments.push(EUnary(AddressOf,
					ECompoundLiteral(elementDeclaration.type, elementDeclaration.declarator,
						IList([{designators: [], value: IExpr(EInt(CIntegerLiteral.decimal("0")))}]))));
				emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNArraySetGrowCopy)), arguments), boundsAbortName,
					instruction.id, fn.id);
				values.set(result.id, requireValue(values, call.arguments[2], fn.id));
				if (!referencedValues.exists(result.id))
					statements.push(SExpr(ECast(new CType(TVoid), DName(null), requireValue(values, result.id, fn.id))));
				return;
			case _:
				fail(("managed Array call `" + instruction.id + "` in `" + fn.id + "` names unsupported operation `" + operation + "`"));
		}
		if (!referencedValues.exists(result.id))
			statements.push(SExpr(ECast(new CType(TVoid), DName(null), EIdentifier(temporary))));
	}

	function emitManagedArrayOutCall(statements:Array<CStmt>, values:Map<String, CExpr>, instruction:HxcIRInstruction, call:HxcIRCall, temporary:CIdentifier,
			runtimeName:CBodyRuntimeName, boundsAbortName:Null<CIdentifier>, fn:HxcIRFunction):Void {
		final result = requireResult(instruction, fn.id);
		final declaration = typedDeclarator(result.type, DName(temporary));
		statements.push(SDecl({
			storage: [],
			alignments: [],
			type: declaration.type,
			declarator: declaration.declarator,
			initializer: null,
			attributes: []
		}));
		final arguments = call.arguments.map(valueId -> requireValue(values, valueId, fn.id));
		if (runtimeName == CBRNArrayGetCopy && arguments.length == 2)
			arguments[1] = ECast(new CType(TSizeT), DName(null), arguments[1]);
		if (runtimeName == CBRNArrayPushCopy && arguments.length == 2) {
			final elementType = valueType(fn, call.arguments[1]);
			if (elementType == null)
				return fail(("Array push `" + instruction.id + "` in `" + fn.id + "` lost its element type"));
			final elementDeclaration = typedDeclarator(elementType, DName(null));
			arguments[1] = arrayElementPointer(arguments[1], elementType, elementDeclaration);
		}
		arguments.push(EUnary(AddressOf, EIdentifier(temporary)));
		emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(runtimeName)), arguments), boundsAbortName, instruction.id, fn.id);
		values.set(result.id, EIdentifier(temporary));
	}

	/**
	 * Emit the composition boundary that returns one managed `Array<String>`.
	 *
	 * HxcIR carries only the two source-language String arguments and the exact
	 * result specialization. This target-aware step supplies the default
	 * allocator and the compiler-generated String element lifecycle callbacks;
	 * the printer still receives an ordinary structural C call.
	 */
	function emitStringSplitCall(statements:Array<CStmt>, values:Map<String, CExpr>, referencedValues:Map<String, Bool>, instruction:HxcIRInstruction,
			call:HxcIRCall, temporaryNames:Map<String, CIdentifier>, lineDirectives:Bool, boundsAbortName:Null<CIdentifier>, fn:HxcIRFunction):Void {
		final result = requireResult(instruction, fn.id);
		if (call.arguments.length != 2)
			return fail(("String.split call `" + instruction.id + "` in `" + fn.id + "` lost its receiver/delimiter signature"));
		final instanceId = requireArrayInstanceId(result.type, instruction.id, fn.id);
		final elementType = requireArrayElementType(instanceId);
		if (elementType != IRTManagedString)
			return fail(("String.split call `" + instruction.id + "` in `" + fn.id + "` does not return managed Array<String>"));
		final arrayPlan = requireArrayPlan(instanceId);
		if (arrayPlan.prepared.managedByCollector
			|| arrayPlan.copyName == null
			|| arrayPlan.assignName == null
			|| arrayPlan.destroyName == null) {
			return fail('String.split Array<String> `$instanceId` lost its reference-counted String lifecycle plan');
		}
		final temporary = temporaryNames.get(result.id);
		if (temporary == null)
			return fail(("String.split call `" + instruction.id + "` in `" + fn.id + "` has no finalized result temporary"));
		final resultDeclaration = typedDeclarator(result.type, DName(temporary));
		final elementDeclaration = typedDeclarator(elementType, DName(null));
		final elementOperations = ECompoundLiteral(new CType(TNamed(CBodyRuntimeNames.identifier(CBRNArrayElementOpsType))), DName(null), IList([
			{designators: [], value: IExpr(ESizeOfType(elementDeclaration.type, elementDeclaration.declarator))},
			{designators: [], value: IExpr(EAlignOfType(elementDeclaration.type, elementDeclaration.declarator))},
			{designators: [], value: IExpr(ENull)},
			{designators: [], value: IExpr(EIdentifier(arrayPlan.copyName))},
			{designators: [], value: IExpr(EIdentifier(arrayPlan.assignName))},
			{designators: [], value: IExpr(EIdentifier(arrayPlan.destroyName))}
		]));
		statements.push(SDecl({
			storage: [],
			alignments: [],
			type: resultDeclaration.type,
			declarator: resultDeclaration.declarator,
			initializer: IExpr(ENull),
			attributes: []
		}));
		addLineDirective(statements, instruction.source, lineDirectives);
		emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNStringSplit)), [
			requireValue(values, call.arguments[0], fn.id),
			requireValue(values, call.arguments[1], fn.id),
			ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNDefaultAllocator)), []),
			elementOperations,
			EUnary(AddressOf, EIdentifier(temporary))
		]), boundsAbortName, instruction.id, fn.id);
		values.set(result.id, EIdentifier(temporary));
		if (!referencedValues.exists(result.id))
			statements.push(SExpr(ECast(new CType(TVoid), DName(null), EIdentifier(temporary))));
	}

	/** Emit one exact managed Array<String> composition call. */
	function emitArrayJoinCall(statements:Array<CStmt>, values:Map<String, CExpr>, referencedValues:Map<String, Bool>, instruction:HxcIRInstruction,
			call:HxcIRCall, temporaryNames:Map<String, CIdentifier>, lineDirectives:Bool, boundsAbortName:Null<CIdentifier>, fn:HxcIRFunction):Void {
		final result = requireResult(instruction, fn.id);
		final receiverType = call.arguments.length == 0 ? null : valueType(fn, call.arguments[0]);
		final instanceId = receiverType == null ? null : switch receiverType {
			case IRTInstance(value): value;
			case _: null;
		};
		if (call.arguments.length != 2
			|| result.type != IRTManagedString
			|| call.returnType != IRTManagedString
			|| instanceId == null
			|| requireArrayElementType(instanceId) != IRTManagedString) {
			return fail(("Array.join call `" + instruction.id + "` in `" + fn.id + "` lost its managed Array<String>/String signature"));
		}
		final temporary = temporaryNames.get(result.id);
		if (temporary == null)
			return fail(("Array.join call `" + instruction.id + "` in `" + fn.id + "` has no finalized result temporary"));
		final declaration = typedDeclarator(result.type, DName(temporary));
		statements.push(SDecl({
			storage: [],
			alignments: [],
			type: declaration.type,
			declarator: declaration.declarator,
			initializer: IExpr(stringNullExpression()),
			attributes: []
		}));
		addLineDirective(statements, instruction.source, lineDirectives);
		emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNArrayStringJoin)), [
			requireValue(values, call.arguments[0], fn.id),
			requireValue(values, call.arguments[1], fn.id),
			ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNDefaultAllocator)), []),
			EUnary(AddressOf, EIdentifier(temporary))
		]), boundsAbortName, instruction.id, fn.id);
		values.set(result.id, EIdentifier(temporary));
		if (!referencedValues.exists(result.id))
			statements.push(SExpr(ECast(new CType(TVoid), DName(null), EIdentifier(temporary))));
	}

	/**
	 * Emit one checked Bytes-to-String ownership transfer.
	 *
	 * HxcIR carries the byte owner and, for decoding, exact byte bounds. This
	 * projection adds the selected allocator and output address required by hxrt;
	 * the runtime publishes a fresh String only after conversion succeeds.
	 */
	function emitBytesStringCall(statements:Array<CStmt>, values:Map<String, CExpr>, referencedValues:Map<String, Bool>, instruction:HxcIRInstruction,
			call:HxcIRCall, temporaryNames:Map<String, CIdentifier>, lineDirectives:Bool, boundsAbortName:Null<CIdentifier>, fn:HxcIRFunction):Void {
		final result = requireResult(instruction, fn.id);
		final operation = switch call.dispatch {
			case IRCDRuntime("bytes-string", value): value;
			case _: return fail(("Bytes text call `" + instruction.id + "` in `" + fn.id + "` lost its runtime dispatch"));
		};
		final expectedArguments = operation == "to-hex" ? 1 : 3;
		if (call.arguments.length != expectedArguments || result.type != IRTManagedString || call.returnType != IRTManagedString)
			return fail(("Bytes text call `" + instruction.id + "` in `" + fn.id + "` lost its validated managed String signature"));
		final temporary = temporaryNames.get(result.id);
		if (temporary == null)
			return fail(("Bytes.getString call `" + instruction.id + "` in `" + fn.id + "` has no finalized result temporary"));
		final declaration = typedDeclarator(result.type, DName(temporary));
		statements.push(SDecl({
			storage: [],
			alignments: [],
			type: declaration.type,
			declarator: declaration.declarator,
			initializer: IExpr(stringNullExpression()),
			attributes: []
		}));
		addLineDirective(statements, instruction.source, lineDirectives);
		final runtimeName = operation == "to-hex" ? CBRNBytesToHex : CBRNBytesGetStringUtf8;
		final arguments = call.arguments.map(valueId -> requireValue(values, valueId, fn.id));
		arguments.push(ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNDefaultAllocator)), []));
		arguments.push(EUnary(AddressOf, EIdentifier(temporary)));
		emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(runtimeName)), arguments), boundsAbortName, instruction.id, fn.id);
		values.set(result.id, EIdentifier(temporary));
		if (!referencedValues.exists(result.id))
			statements.push(SExpr(ECast(new CType(TVoid), DName(null), EIdentifier(temporary))));
	}

	/** Emit checked Unicode-scalar String length into one Haxe `Int` temporary. */
	function emitStringLengthCall(statements:Array<CStmt>, values:Map<String, CExpr>, referencedValues:Map<String, Bool>, instruction:HxcIRInstruction,
			call:HxcIRCall, temporaryNames:Map<String, CIdentifier>, lineDirectives:Bool, boundsAbortName:Null<CIdentifier>, fn:HxcIRFunction):Void {
		final result = requireResult(instruction, fn.id);
		final temporary = temporaryNames.get(result.id);
		if (temporary == null || call.arguments.length != 1 || typeKey(result.type) != typeKey(IRTInt(32, true)))
			return fail(("String.length call `" + instruction.id + "` in `" + fn.id + "` lost its checked String/Int signature"));
		final declaration = typedDeclarator(result.type, DName(temporary));
		statements.push(SDecl({
			storage: [],
			alignments: [],
			type: declaration.type,
			declarator: declaration.declarator,
			initializer: null,
			attributes: []
		}));
		addLineDirective(statements, instruction.source, lineDirectives);
		emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNStringLength)), [
			requireValue(values, call.arguments[0], fn.id),
			EUnary(AddressOf, EIdentifier(temporary))
		]), boundsAbortName, instruction.id, fn.id);
		values.set(result.id, EIdentifier(temporary));
		if (!referencedValues.exists(result.id))
			statements.push(SExpr(ECast(new CType(TVoid), DName(null), EIdentifier(temporary))));
	}

	/** Emit one checked allocation-free String search into a Haxe `Int`. */
	function emitStringSearchCall(statements:Array<CStmt>, values:Map<String, CExpr>, referencedValues:Map<String, Bool>, instruction:HxcIRInstruction,
			call:HxcIRCall, temporaryNames:Map<String, CIdentifier>, lineDirectives:Bool, boundsAbortName:Null<CIdentifier>, fn:HxcIRFunction, method:String,
			runtimeName:CBodyRuntimeName, expectedArgumentCount:Int):Void {
		final result = requireResult(instruction, fn.id);
		final temporary = temporaryNames.get(result.id);
		if (temporary == null || call.arguments.length != expectedArgumentCount || typeKey(result.type) != typeKey(IRTInt(32, true)))
			return fail(("String." + method + " call `" + instruction.id + "` in `" + fn.id + "` lost its checked search signature"));
		final declaration = typedDeclarator(result.type, DName(temporary));
		statements.push(SDecl({
			storage: [],
			alignments: [],
			type: declaration.type,
			declarator: declaration.declarator,
			initializer: null,
			attributes: []
		}));
		addLineDirective(statements, instruction.source, lineDirectives);
		final arguments = call.arguments.map(argument -> requireValue(values, argument, fn.id));
		arguments.push(EUnary(AddressOf, EIdentifier(temporary)));
		emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(runtimeName)), arguments), boundsAbortName, instruction.id, fn.id);
		values.set(result.id, EIdentifier(temporary));
		if (!referencedValues.exists(result.id))
			statements.push(SExpr(ECast(new CType(TVoid), DName(null), EIdentifier(temporary))));
	}

	/** Emit total `charCodeAt` into the compiler's structural `Null<Int>` carrier. */
	function emitStringCharCodeAtCall(statements:Array<CStmt>, values:Map<String, CExpr>, referencedValues:Map<String, Bool>, instruction:HxcIRInstruction,
			call:HxcIRCall, temporaryNames:Map<String, CIdentifier>, lineDirectives:Bool, fn:HxcIRFunction):Void {
		final result = requireResult(instruction, fn.id);
		final temporary = temporaryNames.get(result.id);
		if (temporary == null || call.arguments.length != 2)
			return fail(("String.charCodeAt call `" + instruction.id + "` in `" + fn.id + "` lost its String/Int signature"));
		final optional = requireOptional(result.type);
		final declaration = typedDeclarator(result.type, DName(temporary));
		final target = EIdentifier(temporary);
		statements.push(SDecl({
			storage: [],
			alignments: [],
			type: declaration.type,
			declarator: declaration.declarator,
			initializer: IExpr(directOptionalNullExpression(result.type)),
			attributes: []
		}));
		addLineDirective(statements, instruction.source, lineDirectives);
		statements.push(SExpr(EBinary(Assign, EMember(target, optional.presenceName, false),
			ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNStringCharCodeAt)), [
				requireValue(values, call.arguments[0], fn.id),
				requireValue(values, call.arguments[1], fn.id),
				EUnary(AddressOf, EMember(target, optional.payloadName, false))
			]))));
		values.set(result.id, target);
		if (!referencedValues.exists(result.id))
			statements.push(SExpr(ECast(new CType(TVoid), DName(null), target)));
	}

	/**
		Emit Haxe `substr` or `substring` bounds into its runtime slicer.

		The result is a small `hxc_string` value that points into the receiver's
		bytes. Ownership is deliberately not changed here: the lowering layer adds
		a retain only when a runtime-created view can escape the expression.
	**/
	function emitStringSliceCall(statements:Array<CStmt>, values:Map<String, CExpr>, referencedValues:Map<String, Bool>, instruction:HxcIRInstruction,
			call:HxcIRCall, temporaryNames:Map<String, CIdentifier>, lineDirectives:Bool, boundsAbortName:Null<CIdentifier>, fn:HxcIRFunction, method:String,
			runtimeName:CBodyRuntimeName):Void {
		final result = requireResult(instruction, fn.id);
		final temporary = temporaryNames.get(result.id);
		if (temporary == null
			|| call.arguments.length != 4
			|| (result.type != IRTString && result.type != IRTManagedString)
			|| call.returnType != result.type)
			return fail(("String." + method + " call `" + instruction.id + "` in `" + fn.id + "` lost its checked String/Int signature"));
		final declaration = typedDeclarator(result.type, DName(temporary));
		statements.push(SDecl({
			storage: [],
			alignments: [],
			type: declaration.type,
			declarator: declaration.declarator,
			initializer: IExpr(stringNullExpression()),
			attributes: []
		}));
		addLineDirective(statements, instruction.source, lineDirectives);
		emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(runtimeName)), [
			requireValue(values, call.arguments[0], fn.id),
			requireValue(values, call.arguments[1], fn.id),
			requireValue(values, call.arguments[2], fn.id),
			requireValue(values, call.arguments[3], fn.id),
			EUnary(AddressOf, EIdentifier(temporary))
		]), boundsAbortName, instruction.id, fn.id);
		values.set(result.id, EIdentifier(temporary));
		if (!referencedValues.exists(result.id))
			statements.push(SExpr(ECast(new CType(TVoid), DName(null), EIdentifier(temporary))));
	}

	/** Emit one validator-approved fixed-length Bytes operation. */
	function emitManagedBytesCall(statements:Array<CStmt>, values:Map<String, CExpr>, referencedValues:Map<String, Bool>, instruction:HxcIRInstruction,
			call:HxcIRCall, temporaryNames:Map<String, CIdentifier>, lineDirectives:Bool, boundsAbortName:Null<CIdentifier>, fn:HxcIRFunction):Void {
		final operation = switch call.dispatch {
			case IRCDRuntime("bytes", value): value;
			case _: return fail(("managed Bytes emitter received a non-Bytes call in `" + fn.id + "`"));
		};
		final arguments = call.arguments.map(valueId -> requireValue(values, valueId, fn.id));
		var runtimeName:CBodyRuntimeName;
		switch operation {
			case "alloc":
				runtimeName = CBRNBytesCreateZeroed;
				arguments.unshift(ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNDefaultAllocator)), []));
			case "of-string-utf8":
				runtimeName = CBRNBytesCreateUtf8Copy;
				arguments.unshift(ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNDefaultAllocator)), []));
			case "length":
				runtimeName = CBRNBytesLength;
			case "get":
				runtimeName = CBRNBytesGet;
			case "set":
				runtimeName = CBRNBytesSet;
			case "sub":
				runtimeName = CBRNBytesSub;
			case "blit":
				runtimeName = CBRNBytesBlit;
			case "fill":
				runtimeName = CBRNBytesFill;
			case "compare":
				runtimeName = CBRNBytesCompare;
			case "borrow-mutable-cstring":
				runtimeName = CBRNBytesBorrowMutableCString;
			case _:
				return fail(("managed Bytes call `" + instruction.id + "` in `" + fn.id + "` names unsupported operation `" + operation + "`"));
		}
		addLineDirective(statements, instruction.source, lineDirectives);
		if (call.returnType == IRTVoid) {
			if (instruction.result != null)
				return fail(("Void Bytes call `" + instruction.id + "` in `" + fn.id + "` unexpectedly defines a value"));
			emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(runtimeName)), arguments), boundsAbortName, instruction.id, fn.id);
			return;
		}
		final result = requireResult(instruction, fn.id);
		final temporary = temporaryNames.get(result.id);
		if (temporary == null)
			return fail(("managed Bytes call `" + instruction.id + "` in `" + fn.id + "` has no finalized result temporary"));
		final declaration = typedDeclarator(result.type, DName(temporary));
		final ownsBytes = switch result.type {
			case IRTInstance(instanceId): bytesInstanceIds.exists(instanceId);
			case _: false;
		};
		statements.push(SDecl({
			storage: [],
			alignments: [],
			type: declaration.type,
			declarator: declaration.declarator,
			initializer: ownsBytes || result.type == IRTMutableCStringBuffer ? IExpr(ENull) : null,
			attributes: []
		}));
		arguments.push(EUnary(AddressOf, EIdentifier(temporary)));
		emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(runtimeName)), arguments), boundsAbortName, instruction.id, fn.id);
		values.set(result.id, EIdentifier(temporary));
		if (!referencedValues.exists(result.id))
			statements.push(SExpr(ECast(new CType(TVoid), DName(null), EIdentifier(temporary))));
	}

	/** Emit one validator-approved allocation-backed String operation. */
	function emitManagedStringCall(statements:Array<CStmt>, values:Map<String, CExpr>, referencedValues:Map<String, Bool>, instruction:HxcIRInstruction,
			call:HxcIRCall, temporaryNames:Map<String, CIdentifier>, lineDirectives:Bool, boundsAbortName:Null<CIdentifier>, fn:HxcIRFunction):Void {
		final operation = switch call.dispatch {
			case IRCDRuntime("string", value): value;
			case IRCDRuntime("string-lower-case", value): value;
			case IRCDRuntime("string-float", value): value;
			case _: return fail(("managed String emitter received a non-String call in `" + fn.id + "`"));
		};
		if (operation == "dispose-cstring") {
			if (instruction.result != null || call.returnType != IRTVoid || call.arguments.length != 1)
				return fail(("String C disposal `" + instruction.id + "` in `" + fn.id + "` lost its call-scoped contract"));
			final temporary = temporaryNames.get(call.arguments[0]);
			if (temporary == null)
				return fail(("String C disposal `" + instruction.id + "` in `" + fn.id + "` cannot resolve its prepared temporary"));
			addLineDirective(statements, instruction.source, lineDirectives);
			emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNCallCStringDispose)), [EUnary(AddressOf, EIdentifier(temporary))]),
				boundsAbortName, instruction.id, fn.id);
			return;
		}
		final result = requireResult(instruction, fn.id);
		if (operation == "borrow-cstring") {
			if (result.type != IRTCallScopedCString || call.returnType != IRTCallScopedCString || call.arguments.length != 1)
				return fail(("String C borrow `" + instruction.id + "` in `" + fn.id + "` lost its call-scoped type"));
			final temporary = temporaryNames.get(result.id);
			if (temporary == null)
				return fail(("String C borrow `" + instruction.id + "` in `" + fn.id + "` has no finalized result temporary"));
			statements.push(SDecl({
				storage: [],
				alignments: [],
				type: new CType(TNamed(CBodyRuntimeNames.identifier(CBRNBorrowedCStringType))),
				declarator: DName(temporary),
				initializer: IExpr(EIdentifier(CBodyRuntimeNames.identifier(CBRNBorrowedCStringInitializer))),
				attributes: []
			}));
			final owner = requireValue(values, call.arguments[0], fn.id);
			if (!retainableCStringOwner(owner))
				return fail(("String C borrow `" + instruction.id + "` in `" + fn.id + "` would retain a non-addressable owner past its statement"));
			addLineDirective(statements, instruction.source, lineDirectives);
			emitStatusAbort(statements,
				ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNStringBorrowCString)),
					[EUnary(AddressOf, owner), EUnary(AddressOf, EIdentifier(temporary))]),
				boundsAbortName, instruction.id, fn.id);
			values.set(result.id, EMember(EIdentifier(temporary), CBodyRuntimeNames.identifier(CBRNBorrowedCStringData), false));
			return;
		}
		if (operation == "prepare-cstring") {
			if (result.type != IRTCallScopedCString || call.returnType != IRTCallScopedCString || call.arguments.length != 1)
				return fail(("String C preparation `" + instruction.id + "` in `" + fn.id + "` lost its call-scoped type"));
			final temporary = temporaryNames.get(result.id);
			if (temporary == null)
				return fail(("String C preparation `" + instruction.id + "` in `" + fn.id + "` has no finalized result temporary"));
			statements.push(SDecl({
				storage: [],
				alignments: [],
				type: new CType(TNamed(CBodyRuntimeNames.identifier(CBRNCallCStringType))),
				declarator: DName(temporary),
				initializer: IExpr(EIdentifier(CBodyRuntimeNames.identifier(CBRNCallCStringInitializer))),
				attributes: []
			}));
			final owner = requireValue(values, call.arguments[0], fn.id);
			if (!retainableCStringOwner(owner))
				return fail(("String C preparation `"
					+ instruction.id
					+ "` in `"
					+ fn.id
					+ "` would retain a non-addressable owner past its statement"));
			addLineDirective(statements, instruction.source, lineDirectives);
			emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNStringPrepareCallCString)), [
				EUnary(AddressOf, owner),
				ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNDefaultAllocator)), []),
				EUnary(AddressOf, EIdentifier(temporary))
			]), boundsAbortName, instruction.id, fn.id);
			values.set(result.id, EMember(EIdentifier(temporary), CBodyRuntimeNames.identifier(CBRNBorrowedCStringData), false));
			return;
		}
		if (result.type != IRTManagedString || call.returnType != IRTManagedString)
			return fail(("managed String call `" + instruction.id + "` in `" + fn.id + "` lost its owned result type"));
		final temporary = temporaryNames.get(result.id);
		if (temporary == null)
			return fail(("managed String call `" + instruction.id + "` in `" + fn.id + "` has no finalized result temporary"));
		final runtimeName = switch operation {
			case "from-scalar": CBRNStringFromScalar;
			case "from-int": CBRNStringFromInt;
			case "from-uint64": CBRNStringFromUInt64;
			case "from-float": CBRNStringFromFloat;
			case "concat": CBRNStringConcat;
			case "to-lower-case": CBRNStringToLowerCase;
			case _: return fail(("managed String call `" + instruction.id + "` in `" + fn.id + "` names unsupported operation `" + operation + "`"));
		};
		final arguments = call.arguments.map(valueId -> requireValue(values, valueId, fn.id));
		arguments.push(ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNDefaultAllocator)), []));
		final declaration = typedDeclarator(result.type, DName(temporary));
		statements.push(SDecl({
			storage: [],
			alignments: [],
			type: declaration.type,
			declarator: declaration.declarator,
			initializer: IExpr(stringNullExpression()),
			attributes: []
		}));
		arguments.push(EUnary(AddressOf, EIdentifier(temporary)));
		addLineDirective(statements, instruction.source, lineDirectives);
		emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(runtimeName)), arguments), boundsAbortName, instruction.id, fn.id);
		values.set(result.id, EIdentifier(temporary));
		if (!referencedValues.exists(result.id))
			statements.push(SExpr(ECast(new CType(TVoid), DName(null), EIdentifier(temporary))));
	}

	/**
		Report whether a String owner may be retained by a call-scoped C text value.

		The prepared or borrowed C text keeps `&owner` until its disposal after the
		native call. The status check wraps the runtime call in an `if`, and a C11
		`if` statement is its own block, so a compound literal written there dies
		before that disposal. Lowering gives constant owners named storage first;
		this check keeps any future regression an internal error instead of
		undefined behavior in generated C.

		The rule is an allowlist of C lvalue shapes that name existing storage:
		a variable, a member of such storage, or storage reached through a pointer.
		Everything else (compound literals, casts, members of temporaries, calls)
		is rejected, so a new value shape must be proven durable before it can be
		retained here.
	**/
	static function retainableCStringOwner(owner:CExpr):Bool
		return switch owner {
			case EIdentifier(_): true;
			case EParen(value): retainableCStringOwner(value);
			case EMember(target, _, false): retainableCStringOwner(target);
			case EMember(_, _, true) | EUnary(Dereference, _) | EIndex(_, _): true;
			case _: false;
		};

	/**
		Pass one element by address without wrapping an aggregate inside itself.

		A scalar expression such as `12` is not addressable in C, so it becomes the
		compound literal `(int32_t){12}` first. Struct-valued carriers—including
		closed records, literal-backed Strings, tagged optionals, and tagged enums—are
		already emitted as addressable values (normally their own compound literal or
		temporary). Adding another struct initializer would incorrectly try to
		initialize the first field with the whole value.
	**/
	function arrayElementPointer(value:CExpr, type:HxcIRTypeRef, declaration:CTypedDeclarator):CExpr {
		switch type {
			case IRTString | IRTManagedString | IRTNullable(_, IRNTagged):
				return EUnary(AddressOf, value);
			case IRTInstance(instanceId):
				if (aggregateTags.exists(instanceId))
					return EUnary(AddressOf, value);
				final representation = enumRepresentations.get(instanceId);
				if (representation != null) {
					switch representation {
						case CBECTagged: return EUnary(AddressOf, value);
						case CBECNative:
					}
				}
			case _:
		}
		return EUnary(AddressOf, ECompoundLiteral(declaration.type, declaration.declarator, IList([{designators: [], value: IExpr(value)}])));
	}

	static function emitStatusAbort(statements:Array<CStmt>, call:CExpr, boundsAbortName:Null<CIdentifier>, instructionId:String, functionId:String):Void
		statements.push(SIf(EBinary(NotEqual, call, EIdentifier(CBodyRuntimeNames.identifier(CBRNStatusOk))),
			SExpr(ECall(EIdentifier(requireBoundsAbortName(boundsAbortName, instructionId, functionId)), [])), null));

	function virtualCallExpression(slotId:String, receiverValueId:String, argumentValueIds:Array<String>, values:Map<String, CExpr>, fn:HxcIRFunction,
			instructionId:String):CExpr {
		final slot = requireVirtualSlot(slotId);
		final receiverType = valueType(fn, receiverValueId);
		final receiverInstanceId = switch receiverType {
			case IRTPointer(IRTInstance(instanceId), _): instanceId;
			case _: return fail(("virtual call `" + instructionId + "` in `" + fn.id + "` lost its class receiver type"));
		};
		final rawReceiver = requireValue(values, receiverValueId, fn.id);
		final slotReceiver:CExpr = if (receiverInstanceId == slot.ownerInstanceId) {
			rawReceiver;
		} else {
			final nullable = switch receiverType {
				case IRTPointer(_, value): value;
				case _: false;
			};
			classUpcastExpression(rawReceiver, receiverType, IRTPointer(IRTInstance(slot.ownerInstanceId), nullable), instructionId, fn.id);
		};
		final arguments:Array<CExpr> = [slotReceiver];
		for (argumentValueId in argumentValueIds)
			arguments.push(requireValue(values, argumentValueId, fn.id));
		return ECall(objectSlotFunction(slot, slotReceiver, instructionId, fn.id), arguments);
	}

	/**
		Read one function pointer from the class table that an object carries.

		`receiver` points to the class that owns the slot. Only the topmost class
		stores the table pointer, so the path goes through the embedded base classes.
	**/
	function objectSlotFunction(slot:CBodyEmitterVirtualSlot, receiver:CExpr, instructionId:String, functionId:String):CExpr {
		final layout = requireLayoutForSlot(slot);
		final rootPath = classBasePath(slot.ownerInstanceId, layout.rootInstanceId, instructionId, functionId, true);
		var rootObject:CExpr = receiver;
		for (index in 0...rootPath.length)
			rootObject = EMember(rootObject, rootPath[index], index == 0);
		final header = EMember(rootObject, requireClassDispatchHeader(layout.rootInstanceId), rootPath.length == 0);
		return EMember(header, slot.cMember, true);
	}

	function interfaceCallExpression(interfaceTypeId:String, slotId:String, receiverValueId:String, argumentValueIds:Array<String>, values:Map<String, CExpr>,
			fn:HxcIRFunction, instructionId:String):CExpr {
		final layout = requireInterfaceLayout(interfaceTypeId);
		final slot = requireVirtualSlot(slotId);
		if (slot.ownerInstanceId != interfaceTypeId || requireLayoutForSlot(slot).id != layout.id)
			return fail(("interface call `" + instructionId + "` in `" + fn.id + "` selected a slot from another interface"));
		final receiver = requireValue(values, receiverValueId, fn.id);
		final table = EMember(receiver, requireInterfaceTableMember(layout), false);
		final functionPointer = EMember(table, slot.cMember, true);
		final arguments:Array<CExpr> = [EMember(receiver, requireInterfaceObjectMember(layout), false)];
		for (argumentValueId in argumentValueIds)
			arguments.push(requireValue(values, argumentValueId, fn.id));
		return ECall(functionPointer, arguments);
	}

	static function isHostedOutputDispatch(dispatch:HxcIRCallDispatch):Bool {
		return switch dispatch {
			case IRCDRuntime("io", operationId): operationId == "sys-println-literal" || operationId == "sys-println-string" || operationId == "trace-literal";
			case _: false;
		};
	}

	/** Emit one validated date-time status/out call without exposing raw C names. */
	function emitDateTimeCall(statements:Array<CStmt>, values:Map<String, CExpr>, referencedValues:Map<String, Bool>, instruction:HxcIRInstruction,
			call:HxcIRCall, temporaryNames:Map<String, CIdentifier>, lineDirectives:Bool, boundsAbortName:Null<CIdentifier>, fn:HxcIRFunction):Void {
		final operation = switch call.dispatch {
			case IRCDRuntime("date-time", value): value;
			case _: return fail(("date-time call `" + instruction.id + "` in `" + fn.id + "` lost its runtime dispatch"));
		};
		final runtimeName = switch operation {
			case "wall-milliseconds": CBRNDateTimeWallMilliseconds;
			case "monotonic-seconds": CBRNDateTimeMonotonicSeconds;
			case "local-to-milliseconds": CBRNDateTimeLocalToMilliseconds;
			case "timezone-offset": CBRNDateTimeTimezoneOffset;
			case _: return fail(("date-time call `" + instruction.id + "` in `" + fn.id + "` names unsupported operation `" + operation + "`"));
		};
		final result = requireResult(instruction, fn.id);
		final temporary = temporaryNames.get(result.id);
		if (temporary == null)
			return fail(("date-time call `" + instruction.id + "` in `" + fn.id + "` has no finalized result temporary"));
		final declaration = typedDeclarator(result.type, DName(temporary));
		statements.push(SDecl({
			storage: [],
			alignments: [],
			type: declaration.type,
			declarator: declaration.declarator,
			initializer: null,
			attributes: []
		}));
		final arguments = call.arguments.map(valueId -> requireValue(values, valueId, fn.id));
		arguments.push(EUnary(AddressOf, EIdentifier(temporary)));
		addLineDirective(statements, instruction.source, lineDirectives);
		emitStatusAbort(statements, ECall(EIdentifier(CBodyRuntimeNames.identifier(runtimeName)), arguments), boundsAbortName, instruction.id, fn.id);
		values.set(result.id, EIdentifier(temporary));
		if (!referencedValues.exists(result.id))
			statements.push(SExpr(ECast(new CType(TVoid), DName(null), EIdentifier(temporary))));
	}

	function emitHostedPrintln(statements:Array<CStmt>, values:Map<String, CExpr>, instruction:HxcIRInstruction, call:HxcIRCall, lineDirectives:Bool,
			fn:HxcIRFunction, localNames:Map<String, CIdentifier>, globalNames:Map<String, CIdentifier>, spanLengthNames:Map<String, CIdentifier>,
			boundsAbortName:Null<CIdentifier>):Void {
		final functionId = fn.id;
		if (instruction.result != null || call.returnType != IRTVoid || call.arguments.length != 1) {
			fail(("hosted output call `" + instruction.id + "` in `" + functionId + "` lost its validated Void/string signature"));
		}
		final failure = call.failure;
		if (failure == null || failure.kind != IRFNativeStatus || failure.target != IRFTAbort || failure.arguments.length != 0) {
			fail(("hosted output call `" + instruction.id + "` in `" + functionId + "` lost its native-status abort edge"));
		}
		final callExpression = ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNPrintln)), [requireValue(values, call.arguments[0], functionId)]);
		final failed = EBinary(NotEqual, callExpression, EIdentifier(CBodyRuntimeNames.identifier(CBRNStatusOk)));
		addLineDirective(statements, instruction.source, lineDirectives);
		if (failure.cleanup.length == 0) {
			// Preserve the compact, byte-stable literal-output form.
			statements.push(SIf(failed, SExpr(ECall(EIdentifier(CBodyRuntimeNames.identifier(CBRNAbort)), [])), null));
			return;
		}
		final failedStatements:Array<CStmt> = [];
		emitCleanupSteps(failedStatements, failure.cleanup, fn, values, localNames, globalNames, spanLengthNames, boundsAbortName);
		emitManagedRootFramePop(failedStatements, fn, boundsAbortName);
		emitFailureTarget(failedStatements, failure, fn, boundsAbortName, ("hosted output call `" + instruction.id + "`"));
		statements.push(SIf(failed, SBlock(failedStatements), null));
	}

	static function isNonReturningSelfCall(fn:HxcIRFunction, call:HxcIRCall, nonReturningFunctionIds:Null<Map<String, Bool>>):Bool {
		final functionId = fn.id;
		if (nonReturningFunctionIds == null || !nonReturningFunctionIds.exists(functionId)) {
			return false;
		}
		if (fn.mutableAggregateBorrowParameterIds != null && fn.mutableAggregateBorrowParameterIds.length > 0)
			return false;
		return switch call.dispatch {
			case IRCDDirect(targetId): targetId == functionId;
			case _: false;
		};
	}

	function emitTailLoopCall(statements:Array<CStmt>, values:Map<String, CExpr>, instruction:HxcIRInstruction, call:HxcIRCall, fn:HxcIRFunction,
			parameterNames:Map<String, CIdentifier>, tailArgumentNames:Map<String, Array<CIdentifier>>, lineDirectives:Bool):Void {
		if (call.arguments.length != fn.parameters.length) {
			fail(("self-tail call `" + instruction.id + "` in `" + fn.id + "` has " + call.arguments.length + " arguments for " + fn.parameters.length
				+ " parameters"));
		}
		var names:Array<CIdentifier> = [];
		var foundNames = false;
		for (candidateId => candidateNames in tailArgumentNames) {
			if (candidateId == instruction.id) {
				names = candidateNames;
				foundNames = true;
				break;
			}
		}
		if (!foundNames || names.length != call.arguments.length) {
			fail(("self-tail call `" + instruction.id + "` in `" + fn.id + "` has no complete finalized tail-argument names"));
		}
		addLineDirective(statements, instruction.source, lineDirectives);
		for (index in 0...call.arguments.length) {
			statements.push(SDecl({
				storage: [],
				alignments: [],
				type: cType(fn.parameters[index].type),
				declarator: DName(names[index]),
				initializer: IExpr(requireValue(values, call.arguments[index], fn.id)),
				attributes: []
			}));
		}
		for (index in 0...fn.parameters.length) {
			statements.push(SExpr(EBinary(Assign, EIdentifier(requireParameterName(parameterNames, fn.parameters[index].id, fn.id)),
				EIdentifier(names[index]))));
		}
		statements.push(SContinue);
	}

	function placeType(place:HxcIRPlace, fn:HxcIRFunction):Null<HxcIRTypeRef> {
		return switch place {
			case IRPLocal(localId): requireLocal(fn, localId).type;
			case IRPGlobal(_): null;
			case IRPDereference(pointerValueId):
				switch valueType(fn, pointerValueId) {
					case IRTPointer(pointee, _): pointee;
					case _: null;
				}
			case IRPField(base, fieldName):
				switch placeType(base, fn) {
					case IRTInstance(instanceId):
						final aggregateType = aggregateFieldTypes.get(aggregateFieldKey(instanceId, fieldName));
						if (aggregateType != null) {
							aggregateType;
						} else {
							final imported = imports.typeByInstance(instanceId);
							final importedField = imported == null ? null : imported.field(fieldName);
							importedField == null ? classFieldType(instanceId, fieldName) : importedField.prepared.type.irType;
						}
					case _: null;
				}
			case IRPIndex(base, _):
				switch placeType(base, fn) {
					case IRTFixedArray(element, _, _) | IRTSpan(element, _): element;
					case _: null;
				}
		};
	}

	/**
		Resolve a value type without rescanning the function for each use.

		Keep the original first-match order: function parameters, then each block's
		parameters immediately followed by its results. First writes win even for
		raw duplicate-ID fixtures; absent IDs still return null. The map belongs to
		one non-recursive body emission, so it cannot retain another function's types.
	**/
	function valueType(fn:HxcIRFunction, valueId:String):Null<HxcIRTypeRef> {
		var types = emissionValueTypes;
		if (types == null) {
			types = [];
			for (parameter in fn.parameters)
				if (!types.exists(parameter.id))
					types.set(parameter.id, parameter.type);
			for (block in fn.blocks) {
				for (parameter in block.parameters)
					if (!types.exists(parameter.id))
						types.set(parameter.id, parameter.type);
				for (instruction in block.instructions) {
					final result = instruction.result;
					if (result != null && !types.exists(result.id))
						types.set(result.id, result.type);
				}
			}
			emissionValueTypes = types;
		}
		return types.get(valueId);
	}

	function requireAggregateTag(instanceId:String):CIdentifier {
		final tag = aggregateTags.get(instanceId);
		if (tag == null) {
			throw new CBodyEmissionError('direct aggregate instance `$instanceId` has no finalized C tag');
		}
		return tag;
	}

	function requireOptional(type:HxcIRTypeRef):CLoweredBodyOptional {
		final value = optionalsByType.get(exactTypeKey(type));
		if (value == null)
			throw new CBodyEmissionError(("direct optional type `" + (exactTypeKey(type)) + "` has no finalized C plan"));
		return value;
	}

	function requireOptionalPlan(planId:String):CLoweredBodyOptional {
		final value = optionalsByPlan.get(planId);
		if (value == null)
			throw new CBodyEmissionError('direct optional plan `$planId` has no finalized C plan');
		return value;
	}

	function requireAggregateFieldName(instanceId:String, fieldName:String, instructionId:String, functionId:String):CIdentifier {
		final name = aggregateFieldNames.get(aggregateFieldKey(instanceId, fieldName));
		if (name == null) {
			throw new CBodyEmissionError('aggregate use `$instructionId` in `$functionId` has no finalized member `$fieldName` for `$instanceId`');
		}
		return name;
	}

	function requireDirectFieldName(instanceId:String, fieldName:String, instructionId:String, functionId:String):CIdentifier {
		final imported = imports.typeByInstance(instanceId);
		if (imported != null) {
			final field = imported.field(fieldName);
			if (field == null)
				return fail('imported aggregate use `$instructionId` in `$functionId` has no finalized member `$fieldName` for `$instanceId`');
			return field.cName;
		}
		return requireAggregateFieldName(instanceId, fieldName, instructionId, functionId);
	}

	function requireAggregateFieldIrType(instanceId:String, fieldName:String):HxcIRTypeRef {
		final type = aggregateFieldTypes.get(aggregateFieldKey(instanceId, fieldName));
		if (type == null) {
			throw new CBodyEmissionError('direct aggregate instance `$instanceId` has no finalized type for member `$fieldName`');
		}
		return type;
	}

	function requireAggregateFieldOrder(instanceId:String):Array<String> {
		final order = aggregateFieldOrder.get(instanceId);
		if (order == null) {
			throw new CBodyEmissionError('direct aggregate instance `$instanceId` has no finalized member order');
		}
		return order;
	}

	function classFieldExpression(base:CExpr, instanceId:String, fieldName:String, instructionId:String, functionId:String):CExpr {
		var current = instanceId;
		var expression = base;
		final seen:Map<String, Bool> = [];
		while (!seen.exists(current)) {
			seen.set(current, true);
			final name = classFieldNames.get(classFieldKey(current, fieldName));
			if (name != null)
				return EMember(expression, name, false);
			final baseInstance = classBaseInstances.get(current);
			if (baseInstance == null)
				break;
			expression = EMember(expression, requireClassBaseMember(current), false);
			current = baseInstance;
		}
		return fail('class use `$instructionId` in `$functionId` has no finalized inherited member `$fieldName` for `$instanceId`');
	}

	function classFieldType(instanceId:String, fieldName:String):Null<HxcIRTypeRef> {
		var current:Null<String> = instanceId;
		final seen:Map<String, Bool> = [];
		while (current != null && !seen.exists(current)) {
			seen.set(current, true);
			final type = classFieldTypes.get(classFieldKey(current, fieldName));
			if (type != null)
				return type;
			current = classBaseInstances.get(current);
		}
		return null;
	}

	function classBasePath(sourceInstanceId:String, targetInstanceId:String, instructionId:String, functionId:String,
			allowSameInstance:Bool):Array<CIdentifier> {
		final result:Array<CIdentifier> = [];
		var current:Null<String> = sourceInstanceId;
		final seen:Map<String, Bool> = [];
		while (current != null && current != targetInstanceId && !seen.exists(current)) {
			seen.set(current, true);
			result.push(requireClassBaseMember(current));
			current = classBaseInstances.get(current);
		}
		if (current != targetInstanceId || !allowSameInstance && result.length == 0)
			return fail('class upcast `$instructionId` in `$functionId` has no strict base-prefix path `$sourceInstanceId` -> `$targetInstanceId`');
		return result;
	}

	function requireLayoutForSlot(slot:CBodyEmitterVirtualSlot):CBodyEmitterVirtualLayout {
		for (layout in virtualLayouts) {
			for (candidate in layout.slots) {
				if (candidate.id == slot.id)
					return layout;
			}
		}
		throw new CBodyEmissionError(("virtual slot `" + slot.id + "` has no finalized table layout"));
	}

	function requireClassTag(instanceId:String):CIdentifier {
		final tag = classTags.get(instanceId);
		if (tag == null)
			throw new CBodyEmissionError('class instance `$instanceId` has no finalized C tag');
		return tag;
	}

	function requireClassBaseMember(instanceId:String):CIdentifier {
		final member = classBaseMembers.get(instanceId);
		if (member == null)
			throw new CBodyEmissionError('derived class instance `$instanceId` has no finalized base-prefix member');
		return member;
	}

	function requireClassFieldOrder(instanceId:String):Array<String> {
		final order = classFieldOrder.get(instanceId);
		if (order == null)
			throw new CBodyEmissionError('class instance `$instanceId` has no finalized storage-field order');
		return order;
	}

	function requireClassFieldName(instanceId:String, fieldName:String):CIdentifier {
		final name = classFieldNames.get(classFieldKey(instanceId, fieldName));
		if (name == null)
			throw new CBodyEmissionError('class instance `$instanceId` has no finalized storage member `$fieldName`');
		return name;
	}

	function requireClassFieldType(instanceId:String, fieldName:String):HxcIRTypeRef {
		final type = classFieldTypes.get(classFieldKey(instanceId, fieldName));
		if (type == null)
			throw new CBodyEmissionError('class instance `$instanceId` has no finalized storage type for `$fieldName`');
		return type;
	}

	function requireArrayElementType(instanceId:String):HxcIRTypeRef {
		final type = arrayElementTypes.get(instanceId);
		if (type == null)
			throw new CBodyEmissionError('managed Array instance `$instanceId` has no element representation');
		return type;
	}

	function requireArrayPlan(instanceId:String):CLoweredBodyArray {
		final value = arraysByInstance.get(instanceId);
		if (value == null)
			throw new CBodyEmissionError('managed Array instance `$instanceId` has no finalized element-lifecycle plan');
		return value;
	}

	function requireArrayInstanceId(type:HxcIRTypeRef, instructionId:String, functionId:String):String {
		return switch type {
			case IRTInstance(instanceId) if (arrayElementTypes.exists(instanceId)): instanceId;
			case _:
				throw new CBodyEmissionError('managed Array use `$instructionId` in `$functionId` lost its specialized instance type');
		};
	}

	function requireClassDispatchHeader(instanceId:String):CIdentifier {
		final value = classDispatchHeaders.get(instanceId);
		if (value == null)
			throw new CBodyEmissionError('class instance `$instanceId` has no finalized virtual-table pointer member');
		return value;
	}

	function requireVirtualLayout(id:String):CBodyEmitterVirtualLayout {
		final value = virtualLayouts.get(id);
		if (value == null)
			throw new CBodyEmissionError('virtual dispatch has no finalized layout `$id`');
		return value;
	}

	function requireInterfaceLayout(instanceId:String):CBodyEmitterVirtualLayout {
		final value = interfaceLayoutsByInstance.get(instanceId);
		if (value == null)
			throw new CBodyEmissionError('interface dispatch has no finalized value layout for `$instanceId`');
		return value;
	}

	function requireInterfaceObjectMember(layout:CBodyEmitterVirtualLayout):CIdentifier {
		final value = layout.cObjectMember;
		if (value == null)
			throw new CBodyEmissionError(("interface layout `" + layout.id + "` lost its object member"));
		return value;
	}

	function requireInterfaceTableMember(layout:CBodyEmitterVirtualLayout):CIdentifier {
		final value = layout.cTableMember;
		if (value == null)
			throw new CBodyEmissionError(("interface layout `" + layout.id + "` lost its table member"));
		return value;
	}

	function requireVirtualSlot(id:String):CBodyEmitterVirtualSlot {
		final value = virtualSlots.get(id);
		if (value == null)
			throw new CBodyEmissionError('virtual dispatch has no finalized slot `$id`');
		return value;
	}

	function requireVirtualTable(id:String):CBodyEmitterVirtualTable {
		final value = virtualTables.get(id);
		if (value == null)
			throw new CBodyEmissionError('virtual dispatch has no finalized table `$id`');
		return value;
	}

	function requireClassPriorDeclaration(value:Null<CTypedDeclarator>, tag:CIdentifier):CTypedDeclarator {
		if (value == null)
			throw new CBodyEmissionError(("class " + tag.value + " lost the declaration of its preceding storage member"));
		return value;
	}

	function requireEnumRepresentation(instanceId:String):CBodyEnumCRepresentation {
		final representation = enumRepresentations.get(instanceId);
		if (representation == null) {
			throw new CBodyEmissionError('direct enum instance `$instanceId` has no finalized C representation');
		}
		return representation;
	}

	function requireEnumValueTag(instanceId:String):CIdentifier {
		final tag = enumValueTags.get(instanceId);
		if (tag == null) {
			throw new CBodyEmissionError('direct enum instance `$instanceId` has no finalized C value tag');
		}
		return tag;
	}

	function requireEnumDiscriminantTag(instanceId:String):CIdentifier {
		final tag = enumDiscriminantTags.get(instanceId);
		if (tag == null) {
			throw new CBodyEmissionError('tagged enum instance `$instanceId` has no finalized discriminant tag');
		}
		return tag;
	}

	function requireEnumPayloadUnionTag(instanceId:String):CIdentifier {
		final tag = enumPayloadUnionTags.get(instanceId);
		if (tag == null) {
			throw new CBodyEmissionError('tagged enum instance `$instanceId` has no finalized payload-union tag');
		}
		return tag;
	}

	function requireEnumTagMember(instanceId:String):CIdentifier {
		final name = enumTagMembers.get(instanceId);
		if (name == null) {
			throw new CBodyEmissionError('tagged enum instance `$instanceId` has no finalized discriminant member');
		}
		return name;
	}

	function requireEnumPayloadMember(instanceId:String):CIdentifier {
		final name = enumPayloadMembers.get(instanceId);
		if (name == null) {
			throw new CBodyEmissionError('tagged enum instance `$instanceId` has no finalized payload member');
		}
		return name;
	}

	function requireEnumCaseOrder(instanceId:String):Array<String> {
		final order = enumCaseOrder.get(instanceId);
		if (order == null) {
			throw new CBodyEmissionError('direct enum instance `$instanceId` has no finalized constructor order');
		}
		return order;
	}

	function requireEnumCaseValue(instanceId:String, caseName:String):Int {
		final key = enumCaseKey(instanceId, caseName);
		if (!enumCaseValues.exists(key)) {
			throw new CBodyEmissionError('direct enum instance `$instanceId` has no discriminant for constructor `$caseName`');
		}
		final value = enumCaseValues.get(key);
		return value == null ? fail('direct enum instance `$instanceId` lost discriminant `$caseName`') : value;
	}

	function requireEnumCaseDiscriminant(instanceId:String, caseName:String):CIdentifier {
		final name = enumCaseDiscriminants.get(enumCaseKey(instanceId, caseName));
		if (name == null) {
			throw new CBodyEmissionError('direct enum instance `$instanceId` has no finalized discriminant for constructor `$caseName`');
		}
		return name;
	}

	function requireEnumCasePayloadStructTag(instanceId:String, caseName:String):CIdentifier {
		final tag = enumCasePayloadStructTags.get(enumCaseKey(instanceId, caseName));
		if (tag == null) {
			throw new CBodyEmissionError('tagged enum instance `$instanceId` has no payload struct for constructor `$caseName`');
		}
		return tag;
	}

	function requireEnumCaseUnionMember(instanceId:String, caseName:String):CIdentifier {
		final name = enumCaseUnionMembers.get(enumCaseKey(instanceId, caseName));
		if (name == null) {
			throw new CBodyEmissionError('tagged enum instance `$instanceId` has no payload-union member for constructor `$caseName`');
		}
		return name;
	}

	function requireEnumPayloadNames(instanceId:String, caseName:String):Array<String> {
		final names = enumPayloadNames.get(enumCaseKey(instanceId, caseName));
		if (names == null) {
			throw new CBodyEmissionError('direct enum instance `$instanceId` has no payload layout for constructor `$caseName`');
		}
		return names;
	}

	function requireEnumPayloadFieldName(instanceId:String, caseName:String, payloadName:String):CIdentifier {
		final name = enumPayloadFieldNames.get(enumPayloadKey(instanceId, caseName, payloadName));
		if (name == null) {
			throw new CBodyEmissionError('tagged enum instance `$instanceId` has no finalized `$caseName.$payloadName` payload member');
		}
		return name;
	}

	function requireEnumPayloadFieldType(instanceId:String, caseName:String, payloadName:String):HxcIRTypeRef {
		final type = enumPayloadFieldTypes.get(enumPayloadKey(instanceId, caseName, payloadName));
		if (type == null) {
			throw new CBodyEmissionError('tagged enum instance `$instanceId` has no finalized type for `$caseName.$payloadName`');
		}
		return type;
	}

	function requireEnumInstanceId(type:Null<HxcIRTypeRef>, instructionId:String, functionId:String):String {
		return switch type {
			case IRTInstance(instanceId) if (enumRepresentations.exists(instanceId)): instanceId;
			case _:
				throw new CBodyEmissionError('enum use `$instructionId` in `$functionId` lost its finalized enum instance type');
		};
	}

	static function aggregateFieldKey(instanceId:String, fieldName:String):String
		return instanceId + "\x00" + fieldName;

	static function classFieldKey(instanceId:String, fieldName:String):String
		return instanceId + "\x00" + fieldName;

	static function enumCaseKey(instanceId:String, caseName:String):String
		return instanceId + "\x00" + caseName;

	static function enumPayloadKey(instanceId:String, caseName:String, payloadName:String):String
		return enumCaseKey(instanceId, caseName) + "\x00" + payloadName;

	static function requireResult(instruction:HxcIRInstruction, functionId:String):HxcIRResult {
		final result = instruction.result;
		if (result == null) {
			throw new CBodyEmissionError(("value instruction `" + instruction.id + "` in `" + functionId + "` has no result after validation"));
		}
		return result;
	}

	static function requireTerminator(terminator:Null<HxcIRTerminator>, functionId:String):HxcIRTerminator {
		if (terminator == null) {
			throw new CBodyEmissionError('entry block in `$functionId` has no terminator after validation');
		}
		return terminator;
	}

	static function requireValue(values:Map<String, CExpr>, valueId:String, functionId:String):CExpr {
		final value = values.get(valueId);
		if (value == null) {
			throw new CBodyEmissionError('C lowering in `$functionId` cannot resolve HxcIR value `$valueId`');
		}
		return value;
	}

	static function requireSpanValueLength(lengths:Map<String, CExpr>, valueId:String, functionId:String):CExpr {
		final length = lengths.get(valueId);
		if (length == null) {
			throw new CBodyEmissionError('C lowering in `$functionId` cannot resolve the length of HxcIR span value `$valueId`');
		}
		return length;
	}

	/** Shared pseudo-value key for a returned span's hidden length parameter. */
	static inline function returnedSpanLengthId():String
		return "return.borrowed-span.length";

	static function requireLocal(fn:HxcIRFunction, localId:String):HxcIRLocal {
		for (local in fn.locals) {
			if (local.id == localId) {
				return local;
			}
		}
		throw new CBodyEmissionError(("function `" + fn.id + "` cannot resolve HxcIR local `" + localId + "`"));
	}

	static function requireLocalName(localNames:Map<String, CIdentifier>, localId:String, functionId:String):CIdentifier {
		final name = localNames.get(localId);
		if (name == null) {
			throw new CBodyEmissionError('function `$functionId` has no finalized C name for local `$localId`');
		}
		return name;
	}

	static function requireSpanLengthName(spanLengthNames:Map<String, CIdentifier>, localId:String, functionId:String):CIdentifier {
		final name = spanLengthNames.get(localId);
		if (name == null) {
			throw new CBodyEmissionError('function `$functionId` has no finalized C length name for span local `$localId`');
		}
		return name;
	}

	static function requireBoundsAbortName(name:Null<CIdentifier>, instructionId:String, functionId:String):CIdentifier {
		if (name == null) {
			throw new CBodyEmissionError('bounds check `$instructionId` in `$functionId` has no finalized C abort symbol');
		}
		return name;
	}

	static function requireGlobalName(globalNames:Map<String, CIdentifier>, globalId:String, functionId:String):CIdentifier {
		final name = globalNames.get(globalId);
		if (name == null) {
			throw new CBodyEmissionError('function `$functionId` has no finalized C name for global `$globalId`');
		}
		return name;
	}

	static function requireLabelName(labelNames:Map<String, CIdentifier>, blockId:String, functionId:String):CIdentifier {
		final name = labelNames.get(blockId);
		if (name == null) {
			throw new CBodyEmissionError('function `$functionId` has no finalized C label for block `$blockId`');
		}
		return name;
	}

	static function requireParameterName(parameterNames:Map<String, CIdentifier>, parameterId:String, functionId:String):CIdentifier {
		final name = parameterNames.get(parameterId);
		if (name == null) {
			throw new CBodyEmissionError('function `$functionId` has no finalized C name for parameter `$parameterId`');
		}
		return name;
	}

	static function requireFunctionName(functionNames:Map<String, CIdentifier>, targetId:String, ownerId:String):CIdentifier {
		final name = functionNames.get(targetId);
		if (name == null) {
			throw new CBodyEmissionError('function `$ownerId` has no finalized C name for direct target `$targetId`');
		}
		return name;
	}

	static function addLineDirective(statements:Array<CStmt>, source:HxcSourceSpan, enabled:Bool):Void {
		if (enabled) {
			statements.push(SLineDirective({line: source.startLine, file: source.file}));
		}
	}

	static function addUnique(values:Array<String>, value:String):Void {
		if (values.indexOf(value) == -1) {
			values.push(value);
		}
	}

	static function typeKey(type:HxcIRTypeRef):String {
		return switch type {
			case IRTBool: "bool";
			case IRTInt(width, signed): ("int:" + width + ":" + (signed ? "signed" : "unsigned"));
			case IRTAbiInteger(kind): 'abi-int:$kind';
			case IRTFloat(width): 'float:$width';
			case IRTAtomic(element): ("atomic<" + (typeKey(element)) + ">");
			case IRTString: "string-utf8";
			case IRTManagedString: "managed-string-utf8";
			case IRTCString: "cstring-borrowed-literal";
			case IRTCallScopedCString: "cstring-call-borrow";
			case IRTMutableCStringBuffer: "mutable-cstring-buffer-call-borrow";
			case IRTVoid: "void";
			case IRTInstance(instanceId): 'instance:$instanceId';
			case IRTPointer(_, nullable): ("pointer:" + (nullable ? "nullable" : "non-null"));
			case IRTNullable(_, representation): 'nullable:$representation';
			case IRTFunction(_, _): "function";
			case IRTFixedArray(element, length, witnessId): ("fixed-array:" + length + ":" + witnessId + "<" + (typeKey(element)) + ">");
			case IRTSpan(element, mutable): ("span:" + (mutable ? "mutable" : "const") + "<" + (typeKey(element)) + ">");
			case IRTDynamic: "dynamic";
		};
	}

	/** Exact structural type key used when a representation plan owns C layout. */
	static function exactTypeKey(type:HxcIRTypeRef):String {
		return switch type {
			case IRTBool: "bool";
			case IRTInt(width, signed): ("int:" + width + ":" + (signed ? "signed" : "unsigned"));
			case IRTAbiInteger(kind): 'abi-int:$kind';
			case IRTFloat(width): 'float:$width';
			case IRTAtomic(element): ("atomic<" + (exactTypeKey(element)) + ">");
			case IRTString: "string-utf8";
			case IRTManagedString: "managed-string-utf8";
			case IRTCString: "cstring";
			case IRTCallScopedCString: "cstring-call-borrow";
			case IRTMutableCStringBuffer: "mutable-cstring-buffer-call-borrow";
			case IRTVoid: "void";
			case IRTInstance(instanceId): 'instance:$instanceId';
			case IRTPointer(pointee, nullable): ("pointer:" + (nullable ? "nullable" : "non-null") + "<" + (exactTypeKey(pointee)) + ">");
			case IRTNullable(inner, representation): ("nullable:" + representation + "<" + (exactTypeKey(inner)) + ">");
			case IRTFunction(parameters, result): ("function(" + (parameters.map(exactTypeKey).join(",")) + ")->" + (exactTypeKey(result)));
			case IRTFixedArray(element, length, witnessId): ("fixed-array:" + length + ":" + witnessId + "<" + (exactTypeKey(element)) + ">");
			case IRTSpan(element, mutable): ("span:" + (mutable ? "mutable" : "const") + "<" + (exactTypeKey(element)) + ">");
			case IRTDynamic: "dynamic";
		};
	}

	static function compareUtf8(left:String, right:String):Int {
		return reflaxe.c.CUtf8Order.compare(left, right);
	}

	static function fail<T>(detail:String):T
		throw new CBodyEmissionError(detail);
}
#else
class CBodyEmitter {
	public function new() {}
}
#end
