package reflaxe.c.ir;

import haxe.io.Bytes;
import reflaxe.c.ir.HxcIR;
import reflaxe.c.ir.HxcIRValidator.ValidatedHxcIRProgram;

/** Canonical, source-aware text dump for semantic review and golden tests. */
class HxcIRDumper {
	var output:Array<String> = [];
	var functionRanges:Array<HxcIRFunctionDumpRange> = [];

	public function new() {}

	/** Render the complete canonical program text used by reports and snapshots. */
	public function dump(program:ValidatedHxcIRProgram):String {
		final snapshot = dumpSnapshot(program, true);
		final complete = snapshot.complete;
		if (complete == null)
			throw new haxe.Exception("complete HxcIR dump was not captured");
		return complete;
	}

	/**
		Render the function-free raw program used while constructing replay keys.

		This is a builder-only exception to the validated freeze boundary. The
		caller owns a deliberately incomplete program before function construction,
		so it cannot pass validation yet. Production reports, analyses, and emission
		must use `dump` or `dumpSnapshot` with `ValidatedHxcIRProgram`.
	**/
	public function dumpBuilderProgram(program:HxcIRProgram):String {
		final snapshot = dumpProgram(program.schemaVersion, program.dynamicPlan, program.dispatch, program.modules, true);
		final complete = snapshot.complete;
		if (complete == null)
			throw new haxe.Exception("complete builder HxcIR dump was not captured");
		return complete;
	}

	/**
		Render every function once and retain its exact canonical fragment.

		Incremental compiler evidence needs a function-sized semantic key, while
		diagnostic reports need the complete program. Recording line ranges during
		the ordinary dump gives both consumers one exhaustive HxcIR traversal
		instead of inventing a second hash walker or rendering the program again.
	**/
	public function dumpSnapshot(program:ValidatedHxcIRProgram, includeComplete:Bool):HxcIRDumpSnapshot {
		return dumpProgram(program.schemaVersion, program.dynamicPlan, program.dispatch, program.modules, includeComplete);
	}

	function dumpProgram(schemaVersion:Int, dynamicPlan:HxcIRDynamicPlan, dispatch:HxcIRDispatchPlan, modules:Array<HxcIRModule>,
			includeComplete:Bool):HxcIRDumpSnapshot {
		output = ['hxcir schema=$schemaVersion'];
		functionRanges = [];
		if (dynamicPlan.types.length > 0 || dynamicPlan.members.length > 0 || dynamicPlan.callShapes.length > 0 || dynamicPlan.operations.length > 0)
			dumpDynamic(dynamicPlan);
		if (dispatch.layouts.length > 0 || dispatch.slots.length > 0 || dispatch.tables.length > 0)
			dumpDispatch(dispatch);
		for (module in sorted(modules, item -> item.id)) {
			dumpModule(module);
		}
		final functions:Array<HxcIRFunctionDump> = [];
		for (range in functionRanges) {
			functions.push({
				id: range.id,
				text: output.slice(range.start, range.end).join("\n") + "\n"
			});
		}
		return new HxcIRDumpSnapshot(includeComplete ? output.join("\n") + "\n" : null, functions);
	}

	function dumpDynamic(plan:HxcIRDynamicPlan):Void {
		line("dynamic");
		for (type in sorted(plan.types, item -> item.id)) {
			final sourceType = type.sourceType == null ? "none" : typeRef(type.sourceType);
			line("  type " + quote(type.id) + " tag=" + type.typeId + " source-type=" + sourceType + " category=" + dynamicCategory(type.category)
				+ " storage=" + dynamicStorage(type.storage) + " " + source(type.source));
		}
		for (shape in sorted(plan.callShapes, item -> item.id)) {
			final resultTypeId = shape.resultTypeId == null ? "void" : quote(shape.resultTypeId);
			line("  call-shape " + quote(shape.id) + " parameters=" + strings(shape.parameterTypeIds) + " result=" + resultTypeId + " " + source(shape.source));
		}
		for (member in sorted(plan.members, item -> item.id)) {
			line("  member " + quote(member.id) + " owner=" + quote(member.ownerTypeId) + " token=" + member.token + " source-name="
				+ quote(member.sourceName) + " " + dynamicMember(member.kind) + " " + source(member.source));
		}
		for (operation in sorted(plan.operations, item -> item.id))
			line("  operation " + quote(operation.id) + " " + dynamicOperation(operation.kind) + " " + source(operation.source));
		line("end dynamic");
	}

	function dumpDispatch(plan:HxcIRDispatchPlan):Void {
		line("dispatch");
		for (layout in sorted(plan.layouts, item -> item.id)) {
			line("  layout "
				+ quote(layout.id)
				+ " root="
				+ quote(layout.rootInstanceId)
				+ " slots="
				+ strings(layout.slotIds)
				+ " "
				+ source(layout.source));
		}
		for (slot in sorted(plan.slots, item -> item.id)) {
			line("  slot " + quote(slot.id) + " owner=" + quote(slot.ownerInstanceId) + " parameters=" + types(slot.parameterTypes) + " returns="
				+ typeRef(slot.returnType) + " " + source(slot.source));
		}
		for (table in sorted(plan.tables, item -> item.id)) {
			line("  table "
				+ quote(table.id)
				+ " layout="
				+ quote(table.layoutId)
				+ " class="
				+ quote(table.classInstanceId)
				+ " "
				+ source(table.source));
			for (entry in table.entries) {
				line("    entry slot=" + quote(entry.slotId) + " implementation=" + nullableQuote(entry.implementationFunctionId) + " object-slot="
					+ nullableQuote(entry.objectSlotId));
			}
		}
		line("end dispatch");
	}

	function dumpModule(module:HxcIRModule):Void {
		line("module " + quote(module.id) + " " + source(module.source));
		for (declaration in sorted(module.types, item -> item.id)) {
			dumpType(declaration);
		}
		for (instance in sorted(module.typeInstances, item -> item.id)) {
			line("  instance " + quote(instance.id) + " declaration=" + quote(instance.declarationId) + " arguments=" + types(instance.arguments)
				+ " representation=" + representation(instance.representation) + " " + source(instance.source));
		}
		for (global in sorted(module.globals, item -> item.id)) {
			line("  global " + quote(global.id) + " type=" + typeRef(global.type) + " mutable=" + global.mutable + " initialization="
				+ globalInitialization(global.initialization) + " " + source(global.source));
		}
		for (fn in sorted(module.functions, item -> item.id)) {
			dumpFunction(fn);
		}
		line("end module " + quote(module.id));
	}

	function dumpType(declaration:HxcIRTypeDeclaration):Void {
		final kindName = switch declaration.kind {
			case IRTKPrimitive: "primitive";
			case IRTKAggregate(_): "aggregate";
			case IRTKTaggedUnion(_): "tagged-union";
			case IRTKClass(_): "class";
			case IRTKReference: "reference";
			case IRTKFunction: "function";
			case IRTKExtern: "extern";
		}
		line("  type "
			+ quote(declaration.id)
			+ " name="
			+ quote(declaration.displayName)
			+ " kind="
			+ kindName
			+ " "
			+ source(declaration.source));
		switch declaration.kind {
			case IRTKAggregate(fields):
				for (field in fields) {
					line("    field "
						+ quote(field.name)
						+ " type="
						+ typeRef(field.type)
						+ " mutable="
						+ field.mutable
						+ " "
						+ source(field.source));
				}
			case IRTKTaggedUnion(cases):
				for (tag in cases) {
					line("    case "
						+ quote(tag.name)
						+ " value="
						+ tag.tagValue
						+ " payload="
						+ tagPayloads(tag.payload)
						+ " "
						+ source(tag.source));
				}
			case IRTKClass(layout):
				line("    class-layout base=" + nullableQuote(layout.baseInstanceId) + " header=" + classHeader(layout.header));
				for (field in layout.fields) {
					line("    field "
						+ quote(field.name)
						+ " type="
						+ typeRef(field.type)
						+ " mutable="
						+ field.mutable
						+ " "
						+ source(field.source));
				}
			case IRTKPrimitive | IRTKReference | IRTKFunction | IRTKExtern:
		}
	}

	function dumpFunction(fn:HxcIRFunction):Void {
		final start = output.length;
		final borrowedReturn = fn.borrowedSpanReturn == null ? "" : " borrowed-span-return=" + borrowedSpanReturn(fn.borrowedSpanReturn);
		final exceptionStrategy = fn.exceptionStrategy == null ? "none" : renderExceptionStrategy(fn.exceptionStrategy);
		final managedRoots = fn.managedRoots == null ? [] : fn.managedRoots;
		// Without managed roots the answer decides nothing, so it is not shown.
		final collectionFree = managedRoots.length > 0 && fn.collectionFree == true ? " collection-free" : "";
		line("  function " + quote(fn.id) + " name=" + quote(fn.displayName) + " returns=" + typeRef(fn.returnType) + borrowedReturn + collectionFree
			+ " failure=" + functionFailure(fn.failureConvention) + " exception-strategy=" + exceptionStrategy + " entry=" + quote(fn.entryBlockId) + " "
			+ source(fn.source));
		for (root in managedRoots)
			line("    managed-root "
				+ quote(root.id)
				+ " value="
				+ quote(root.valueId)
				+ " path="
				+ quote(HxcIRManagedRootPaths.key(root.projections))
				+ (root.afterLastCollection == true ? " after-last-collection" : "")
				+ " "
				+ source(root.source));
		final exceptionRegions = fn.exceptionRegions == null ? [] : fn.exceptionRegions;
		for (region in exceptionRegions)
			line("    exception-region " + quote(region.id) + " frame=" + quote(region.frameStorageId) + " payload=" + quote(region.payloadValueId) + " "
				+ source(region.source));
		final exceptionCleanups = fn.exceptionCleanups == null ? [] : fn.exceptionCleanups;
		for (cleanup in exceptionCleanups)
			line("    exception-cleanup " + quote(cleanup.id) + " storage=" + quote(cleanup.storageId) + " action=" + quote(cleanup.actionId) + " place="
				+ renderPlace(cleanup.place) + " implementation=" + implementation(cleanup.implementation) + " " + source(cleanup.source));
		final borrowedInterfaceParameterIds = fn.borrowedInterfaceParameterIds == null ? [] : fn.borrowedInterfaceParameterIds;
		final borrowedAggregateParameterIds = fn.borrowedAggregateParameterIds == null ? [] : fn.borrowedAggregateParameterIds;
		final mutableAggregateBorrowParameterIds = fn.mutableAggregateBorrowParameterIds == null ? [] : fn.mutableAggregateBorrowParameterIds;
		for (parameter in fn.parameters) {
			final ownership = if (fn.borrowedClassParameterIds.indexOf(parameter.id) >= 0) {
				"borrowed-class";
			} else if (borrowedInterfaceParameterIds.indexOf(parameter.id) >= 0) {
				"borrowed-interface";
			} else if (borrowedAggregateParameterIds.indexOf(parameter.id) >= 0) {
				"borrowed-interface-record";
			} else if (mutableAggregateBorrowParameterIds.indexOf(parameter.id) >= 0) {
				"mutable-aggregate-borrow";
			} else {
				"owned-or-value";
			};
			line("    parameter "
				+ quote(parameter.id)
				+ " type="
				+ typeRef(parameter.type)
				+ " ownership="
				+ ownership
				+ " "
				+ source(parameter.source));
		}
		final borrowedInterfaceLocalIds = fn.borrowedInterfaceLocalIds == null ? [] : fn.borrowedInterfaceLocalIds;
		final borrowedAggregateLocalIds = fn.borrowedAggregateLocalIds == null ? [] : fn.borrowedAggregateLocalIds;
		final mutableAggregateBorrowLocalIds = fn.mutableAggregateBorrowLocalIds == null ? [] : fn.mutableAggregateBorrowLocalIds;
		for (local in sorted(fn.locals, item -> item.id)) {
			final ownership = if (fn.borrowedClassLocalIds.indexOf(local.id) >= 0) {
				"borrowed-class";
			} else if (borrowedInterfaceLocalIds.indexOf(local.id) >= 0) {
				"borrowed-interface";
			} else if (borrowedAggregateLocalIds.indexOf(local.id) >= 0) {
				"borrowed-interface-record";
			} else if (mutableAggregateBorrowLocalIds.indexOf(local.id) >= 0) {
				"mutable-aggregate-borrow";
			} else {
				"owned-or-value";
			};
			line("    local " + quote(local.id) + " type=" + typeRef(local.type) + " ownership=" + ownership + " storage=" + localStorage(local.storage)
				+ " state=" + state(local.initialState) + " " + source(local.source));
		}
		for (region in sorted(fn.cleanupRegions, item -> item.id)) {
			line("    cleanup "
				+ quote(region.id)
				+ " parent="
				+ nullableQuote(region.parentId)
				+ " registration-order "
				+ source(region.source));
			for (action in region.actions) {
				line("      action " + quote(action.id) + " idempotence=" + idempotence(action.idempotence) + " " + cleanupAction(action.kind) + " "
					+ source(action.source));
			}
		}
		for (block in sortedBlocks(fn.blocks, fn.entryBlockId)) {
			dumpBlock(block);
		}
		line("  end function " + quote(fn.id));
		functionRanges.push({id: fn.id, start: start, end: output.length});
	}

	function dumpBlock(block:HxcIRBlock):Void {
		line("    block " + quote(block.id) + " " + source(block.source));
		for (parameter in block.parameters) {
			line("      parameter " + quote(parameter.id) + " type=" + typeRef(parameter.type) + " " + source(parameter.source));
		}
		for (instruction in block.instructions) {
			final result = instruction.result == null ? "result=-" : "result="
				+ quote(instruction.result.id)
				+ ":"
				+ typeRef(instruction.result.type);
			line("      instruction "
				+ quote(instruction.id)
				+ " "
				+ result
				+ " "
				+ instructionKind(instruction.kind)
				+ " "
				+ source(instruction.source));
		}
		if (block.terminator == null) {
			line("      terminator <missing>");
		} else {
			line("      terminator " + terminator(block.terminator.kind) + " " + source(block.terminator.source));
		}
		line("    end block " + quote(block.id));
	}

	function instructionKind(kind:HxcIRInstructionKind):String {
		return switch kind {
			case IRIOSequence(label): "sequence label=" + quote(label);
			case IRIOConstant(value): "constant value=" + constant(value);
			case IRIOFunctionReference(functionId): "function-reference target=" + quote(functionId);
			case IRIOLoad(place): "load place=" + renderPlace(place);
			case IRIOStore(place, valueId): "store place=" + renderPlace(place) + " value=" + quote(valueId);
			case IRIOAddress(place): "address place=" + renderPlace(place);
			case IRIOBorrowClassField(place): "borrow-class-field place=" + renderPlace(place);
			case IRIOUnary(operationId, valueId, selected):
				"unary operation="
				+ quote(operationId)
				+ " value="
				+ quote(valueId)
				+ " implementation="
				+ implementation(selected);
			case IRIOBinary(operationId, leftValueId, rightValueId, selected):
				"binary operation="
				+ quote(operationId)
				+ " left="
				+ quote(leftValueId)
				+ " right="
				+ quote(rightValueId)
				+ " implementation="
				+ implementation(selected);
			case IRIOConvert(valueId, kind, targetType, selected, failure):
				"convert value="
				+ quote(valueId)
				+ " kind="
				+ conversion(kind)
				+ " target="
				+ typeRef(targetType)
				+ " implementation="
				+ implementation(selected)
				+ " failure="
				+ (failure == null ? "none" : failureEdge(failure));
			case IRIODynamic(operation): dynamicInstruction(operation);
			case IRIOAtomic(operation): atomicInstruction(operation);
			case IRIOException(operation): exceptionInstruction(operation);
			case IRIOCall(call): renderCall(call);
			case IRIOConstructAggregate(instanceId, fields):
				"construct-aggregate instance="
				+ quote(instanceId)
				+ " fields=["
				+ fields.map(field -> quote(field.name) + "=" + quote(field.valueId)).join(",")
				+ "]";
			case IRIOZeroAggregate(instanceId):
				"zero-aggregate instance=" + quote(instanceId);
			case IRIOConstructInterface(interfaceInstanceId, objectValueId, tableId):
				"construct-interface interface="
				+ quote(interfaceInstanceId)
				+ " object="
				+ quote(objectValueId)
				+ " table="
				+ quote(tableId);
			case IRIOUpcastInterface(valueId, sourceInterfaceInstanceId, targetInterfaceInstanceId, tables):
				final mappings = tables.map(table -> ("" + quote(table.sourceTableId) + "->" + quote(table.targetTableId)));
				("upcast-interface value=" + quote(valueId) + " source=" + quote(sourceInterfaceInstanceId) + " target=" + quote(targetInterfaceInstanceId)
					+ " tables=[" + mappings.join(",") + "]");
			case IRIOProject(valueId, fieldName): "project value=" + quote(valueId) + " field=" + quote(fieldName);
			case IRIOConstructTag(instanceId, tagName, payload):
				"construct-tag instance="
				+ quote(instanceId)
				+ " tag="
				+ quote(tagName)
				+ " payload="
				+ strings(payload);
			case IRIOMatchTag(valueId, tagName): "match-tag value=" + quote(valueId) + " tag=" + quote(tagName);
			case IRIOProjectTag(valueId, tagName, payloadIndex, check):
				"project-tag value="
				+ quote(valueId)
				+ " tag="
				+ quote(tagName)
				+ " payload-index="
				+ payloadIndex
				+ " check="
				+ tagCheck(check);
			case IRIOAllocate(type, intent, selected, failure):
				"allocate type="
				+ typeRef(type)
				+ " intent="
				+ allocation(intent)
				+ " implementation="
				+ implementation(selected)
				+ " failure="
				+ (failure == null ? "none" : failureEdge(failure));
			case IRIODeallocate(place, selected): "deallocate place="
				+ renderPlace(place)
				+ " implementation="
				+ implementation(selected);
			case IRIORetain(place, selected): "retain place=" + renderPlace(place) + " implementation=" + implementation(selected);
			case IRIORelease(place, selected): "release place=" + renderPlace(place) + " implementation=" + implementation(selected);
			case IRIOTrace(place, selected): "trace place=" + renderPlace(place) + " implementation=" + implementation(selected);
			case IRIODeclareUninitialized(place): "declare-uninitialized place=" + renderPlace(place);
			case IRIODeclareManagedCarrier(place, destroy):
				"declare-managed-carrier place="
				+ renderPlace(place)
				+ " destroy="
				+ implementation(destroy);
			case IRIOAcquireManagedCarrier(place, valueId, acquisition):
				"acquire-managed-carrier place="
				+ renderPlace(place)
				+ " value="
				+ quote(valueId)
				+ " ownership="
				+ managedCarrierAcquisition(acquisition);
			case IRIOMoveManagedCarrier(place): "move-managed-carrier place=" + renderPlace(place);
			case IRIODefaultInitialize(place, from, to):
				"default-initialize place="
				+ renderPlace(place)
				+ " transition="
				+ state(from)
				+ "->"
				+ state(to);
			case IRIOInitialize(place, valueId, from, to):
				"initialize place="
				+ renderPlace(place)
				+ " value="
				+ quote(valueId)
				+ " transition="
				+ state(from)
				+ "->"
				+ state(to);
			case IRIOInitializeFixedArray(place, values, from, to):
				"initialize-fixed-array place="
				+ renderPlace(place)
				+ " values="
				+ strings(values)
				+ " transition="
				+ state(from)
				+ "->"
				+ state(to);
			case IRIOZeroInitializeFixedArray(place, from, to):
				"zero-initialize-fixed-array place="
				+ renderPlace(place)
				+ " transition="
				+ state(from)
				+ "->"
				+ state(to);
			case IRIOInitializeSpan(place, sourceArray, from, to):
				"initialize-span place="
				+ renderPlace(place)
				+ " source="
				+ renderPlace(sourceArray)
				+ " transition="
				+ state(from)
				+ "->"
				+ state(to);
			case IRIOBorrowSpan(sourceArray):
				"borrow-span source=" + renderPlace(sourceArray);
			case IRIOBindVirtualTable(place, tableId): "bind-virtual-table place=" + renderPlace(place) + " table=" + quote(tableId);
			case IRIOBoundsCheck(collection, indexValueId, policy):
				"bounds-check collection="
				+ renderPlace(collection)
				+ " index="
				+ quote(indexValueId)
				+ " policy="
				+ boundsPolicy(policy);
			case IRIONullCheck(valueId, policy): "null-check value=" + quote(valueId) + " policy=" + nullCheckPolicy(policy);
			case IRIOLifetime(place, from, to, reason):
				"lifetime place="
				+ renderPlace(place)
				+ " transition="
				+ state(from)
				+ "->"
				+ state(to)
				+ " reason="
				+ quote(reason);
		}
	}

	function atomicInstruction(operation:HxcIRAtomicInstruction):String {
		function order(value:HxcIRMemoryOrder):String
			return switch value {
				case IRMO_Relaxed: "relaxed";
				case IRMO_Consume: "consume";
				case IRMO_Acquire: "acquire";
				case IRMO_Release: "release";
				case IRMO_AcquireRelease: "acquire-release";
				case IRMO_SequentiallyConsistent: "sequentially-consistent";
			};
		return switch operation {
			case IRAInitialize(place, valueId): "atomic-initialize place=" + renderPlace(place) + " value=" + quote(valueId);
			case IRALoad(place, memoryOrder): "atomic-load place=" + renderPlace(place) + " order=" + order(memoryOrder);
			case IRAStore(place, valueId, memoryOrder):
				"atomic-store place="
				+ renderPlace(place)
				+ " value="
				+ quote(valueId)
				+ " order="
				+ order(memoryOrder);
			case IRAExchange(place, valueId, memoryOrder):
				"atomic-exchange place="
				+ renderPlace(place)
				+ " value="
				+ quote(valueId)
				+ " order="
				+ order(memoryOrder);
			case IRACompareExchange(place, expectedValueId, replacementValueId, success, failure):
				"atomic-compare-exchange place="
				+ renderPlace(place)
				+ " expected="
				+ quote(expectedValueId)
				+ " replacement="
				+ quote(replacementValueId)
				+ " success="
				+ order(success)
				+ " failure="
				+ order(failure);
			case IRAFetchAdd(place, valueId, memoryOrder):
				"atomic-fetch-add place="
				+ renderPlace(place)
				+ " value="
				+ quote(valueId)
				+ " order="
				+ order(memoryOrder);
			case IRAFetchSub(place, valueId, memoryOrder):
				"atomic-fetch-sub place="
				+ renderPlace(place)
				+ " value="
				+ quote(valueId)
				+ " order="
				+ order(memoryOrder);
			case IRAFetchAnd(place, valueId, memoryOrder):
				"atomic-fetch-and place="
				+ renderPlace(place)
				+ " value="
				+ quote(valueId)
				+ " order="
				+ order(memoryOrder);
			case IRAFetchOr(place, valueId, memoryOrder):
				"atomic-fetch-or place="
				+ renderPlace(place)
				+ " value="
				+ quote(valueId)
				+ " order="
				+ order(memoryOrder);
			case IRAFetchXor(place, valueId, memoryOrder):
				"atomic-fetch-xor place="
				+ renderPlace(place)
				+ " value="
				+ quote(valueId)
				+ " order="
				+ order(memoryOrder);
		};
	}

	function exceptionInstruction(operation:HxcIRExceptionInstruction):String
		return switch operation {
			case IREFramePush(regionId): "exception-frame-push region=" + quote(regionId);
			case IREFrameSetJmp(regionId): "exception-frame-setjmp region=" + quote(regionId);
			case IREFramePayload(regionId): "exception-frame-payload region=" + quote(regionId);
			case IREFramePop(regionId): "exception-frame-pop region=" + quote(regionId);
			case IRECleanupPush(cleanupId): "exception-cleanup-push cleanup=" + quote(cleanupId);
			case IRECleanupRun(cleanupId): "exception-cleanup-run cleanup=" + quote(cleanupId);
			case IRECleanupDiscard(cleanupId): "exception-cleanup-discard cleanup=" + quote(cleanupId);
		};

	function renderExceptionStrategy(value:HxcIRExceptionStrategy):String
		return switch value {
			case IRESClosedResult: "closed-result";
			case IRESContainedRuntime: "contained-runtime";
		};

	function dynamicInstruction(operation:HxcIRDynamicInstruction):String
		return switch operation {
			case IRDBox(valueId, operationId):
				"dynamic-box value=" + quote(valueId) + " operation=" + quote(operationId);
			case IRDBoxNull(operationId):
				"dynamic-box-null operation=" + quote(operationId);
			case IRDBoxTypeToken(operationId):
				"dynamic-box-type-token operation=" + quote(operationId);
			case IRDUnbox(valueId, operationId, failure):
				"dynamic-unbox value="
				+ quote(valueId)
				+ " operation="
				+ quote(operationId)
				+ " failure="
				+ failureEdge(failure);
			case IRDGet(receiverValueId, operationId, failure):
				"dynamic-get receiver="
				+ quote(receiverValueId)
				+ " operation="
				+ quote(operationId)
				+ " failure="
				+ failureEdge(failure);
			case IRDSet(receiverValueId, valueId, operationId, failure):
				"dynamic-set receiver="
				+ quote(receiverValueId)
				+ " value="
				+ quote(valueId)
				+ " operation="
				+ quote(operationId)
				+ " failure="
				+ failureEdge(failure);
			case IRDCall(callableValueId, arguments, operationId, failure):
				"dynamic-call callable="
				+ quote(callableValueId)
				+ " arguments="
				+ strings(arguments)
				+ " operation="
				+ quote(operationId)
				+ " failure="
				+ failureEdge(failure);
			case IRDInvoke(receiverValueId, arguments, operationId, failure):
				"dynamic-invoke receiver="
				+ quote(receiverValueId)
				+ " arguments="
				+ strings(arguments)
				+ " operation="
				+ quote(operationId)
				+ " failure="
				+ failureEdge(failure);
			case IRDEqual(leftValueId, rightValueId, operationId):
				"dynamic-equal left="
				+ quote(leftValueId)
				+ " right="
				+ quote(rightValueId)
				+ " operation="
				+ quote(operationId);
			case IRDIsNull(valueId): "dynamic-is-null value=" + quote(valueId);
		};

	function dynamicCategory(category:HxcIRDynamicCategory):String
		return switch category {
			case IRDCNull: "null";
			case IRDCBool: "bool";
			case IRDCInt: "int";
			case IRDCFloat: "float";
			case IRDCString: "string";
			case IRDCArray: "array";
			case IRDCObject: "object";
			case IRDCEnum: "enum";
			case IRDCFunction: "function";
			case IRDCTypeValue: "type-value";
		};

	function dynamicStorage(storage:HxcIRDynamicStorage):String
		return switch storage {
			case IRDSInlineNull: "inline-null";
			case IRDSInlineBool: "inline-bool";
			case IRDSInlineInt32: "inline-int32";
			case IRDSInlineFloat64: "inline-float64";
			case IRDSManagedReference: "managed-reference";
			case IRDSManagedWrapper: "managed-wrapper";
			case IRDSStaticToken: "static-token";
		};

	function dynamicMember(kind:HxcIRDynamicMemberKind):String
		return switch kind {
			case IRDMField(valueTypeId, mutable): "field value-type=" + quote(valueTypeId) + " mutable=" + mutable;
			case IRDMMethod(callShapeIds): "method call-shapes=" + strings(callShapeIds);
		};

	function dynamicOperation(kind:HxcIRDynamicOperationKind):String
		return switch kind {
			case IRDOKBox(typeId): "box type=" + quote(typeId);
			case IRDOKUnbox(typeId): "unbox type=" + quote(typeId);
			case IRDOKGet(memberId): "get member=" + quote(memberId);
			case IRDOKSet(memberId): "set member=" + quote(memberId);
			case IRDOKCall(callableTypeId, callShapeId): "call callable=" + quote(callableTypeId) + " shape=" + quote(callShapeId);
			case IRDOKInvoke(memberId, callShapeId): "invoke member=" + quote(memberId) + " shape=" + quote(callShapeId);
			case IRDOKEqual(leftTypeId, rightTypeId): "equal left=" + quote(leftTypeId) + " right=" + quote(rightTypeId);
		};

	function managedCarrierAcquisition(acquisition:HxcIRManagedCarrierAcquisition):String
		return switch acquisition {
			case IRMCAMoveFresh: "move-fresh";
			case IRMCARetainBorrowed(selected): "retain-borrowed(" + implementation(selected) + ")";
		};

	function functionFailure(value:HxcIRFunctionFailureConvention):String {
		return switch value {
			case IRFCInfallible: "infallible";
			case IRFCStatus(kind): "status(" + failureKind(kind) + ")";
		};
	}

	function classHeader(value:HxcIRClassHeader):String {
		return switch value {
			case IRCHNone: "none";
			case IRCHVirtual(layoutId): "virtual(" + quote(layoutId) + ")";
			case IRCHRuntime(featureId): "runtime(" + quote(featureId) + ")";
			case IRCHRuntimeVirtual(featureId, layoutId): "runtime(" + quote(featureId) + ")+virtual(" + quote(layoutId) + ")";
		};
	}

	function nullCheckPolicy(value:HxcIRNullCheckPolicy):String {
		return switch value {
			case IRNCPCheckedAbort(profile, buildMode): "checked-abort(profile=" + quote(profile) + ",build=" + quote(buildMode) + ")";
		};
	}

	function renderCall(call:HxcIRCall):String {
		final borrowedReturn = call.borrowedSpanReturn == null ? "" : " borrowed-span-return=" + borrowedSpanReturn(call.borrowedSpanReturn);
		return "call dispatch=" + dispatch(call.dispatch) + " arguments=" + strings(call.arguments) + " returns=" + typeRef(call.returnType)
			+ borrowedReturn + " failure=" + (call.failure == null ? "none" : failureEdge(call.failure));
	}

	function borrowedSpanReturn(value:Null<HxcIRBorrowedSpanReturn>):String
		return switch value {
			case null: "none";
			case IRBSRReceiverField(receiverParameterId): "receiver-field(" + quote(receiverParameterId) + ")";
		};

	function dispatch(value:HxcIRCallDispatch):String {
		return switch value {
			case IRCDDirect(functionId): "direct(" + quote(functionId) + ")";
			case IRCDVirtual(slotId, receiverValueId): "virtual(slot=" + quote(slotId) + ",receiver=" + quote(receiverValueId) + ")";
			case IRCDInterface(interfaceTypeId, slotId, receiverValueId):
				"interface(type="
				+ quote(interfaceTypeId)
				+ ",slot="
				+ quote(slotId)
				+ ",receiver="
				+ quote(receiverValueId)
				+ ")";
			case IRCDClosure(callableValueId): "closure(" + quote(callableValueId) + ")";
			case IRCDNative(symbol): "native(" + quote(symbol) + ")";
			case IRCDRuntime(featureId, operationId): "runtime(feature=" + quote(featureId) + ",operation=" + quote(operationId) + ")";
			case IRCDIntrinsic(intrinsicId): "intrinsic(" + quote(intrinsicId) + ")";
		}
	}

	function terminator(value:HxcIRTerminatorKind):String {
		return switch value {
			case IRTJump(edge): "jump " + blockEdge(edge);
			case IRTBranch(conditionValueId, whenTrue, whenFalse):
				"branch condition="
				+ quote(conditionValueId)
				+ " true="
				+ blockEdge(whenTrue)
				+ " false="
				+ blockEdge(whenFalse);
			case IRTSwitch(valueId, cases, defaultEdge):
				"switch value="
				+ quote(valueId)
				+ " cases=["
				+ cases.map(item -> constant(item.value) + "=>" + blockEdge(item.edge)).join(",")
				+ "] default="
				+ blockEdge(defaultEdge);
			case IRTTagSwitch(valueId, cases, defaultEdge):
				"tag-switch value="
				+ quote(valueId)
				+ " cases=["
				+ cases.map(item -> quote(item.tagName) + "=>" + blockEdge(item.edge)).join(",")
				+ "] default="
				+ (defaultEdge == null ? "none" : blockEdge(defaultEdge));
			case IRTReturn(valueId, cleanup): "return value=" + nullableQuote(valueId) + " cleanup=" + cleanupPath(cleanup);
			case IRTThrow(valueId, edge): "throw value=" + quote(valueId) + " edge=" + failureEdge(edge);
			case IRTUnreachable: "unreachable";
		}
	}

	function blockEdge(edge:HxcIRBlockEdge):String
		return "edge(target="
			+ quote(edge.targetBlockId)
			+ ",arguments="
			+ strings(edge.arguments)
			+ ",cleanup="
			+ cleanupPath(edge.cleanup)
			+ ")";

	function failureEdge(edge:HxcIRFailureEdge):String {
		return "failure(kind=" + failureKind(edge.kind) + ",target=" + failureTarget(edge.target) + ",arguments=" + strings(edge.arguments) + ",cleanup="
			+ cleanupPath(edge.cleanup) + ")";
	}

	function failureTarget(value:HxcIRFailureTarget):String {
		return switch value {
			case IRFTBlock(blockId): "block(" + quote(blockId) + ")";
			case IRFTPropagate: "propagate";
			case IRFTUnwind: "unwind";
			case IRFTAbort: "abort";
		}
	}

	function cleanupAction(value:HxcIRCleanupActionKind):String {
		return switch value {
			case IRCADestroy(place, from, to): "destroy place=" + renderPlace(place) + " transition=" + state(from) + "->" + state(to);
			case IRCARelease(place, selected): "release place=" + renderPlace(place) + " implementation=" + implementation(selected);
			case IRCADeallocate(place, selected): "deallocate place="
				+ renderPlace(place)
				+ " implementation="
				+ implementation(selected);
			case IRCAFinally(blockId): "finally block=" + quote(blockId);
		}
	}

	function renderPlace(value:HxcIRPlace):String {
		return switch value {
			case IRPLocal(localId): "local(" + quote(localId) + ")";
			case IRPGlobal(globalId): "global(" + quote(globalId) + ")";
			case IRPDereference(pointerValueId): "dereference(" + quote(pointerValueId) + ")";
			case IRPField(base, fieldName): "field(" + renderPlace(base) + "," + quote(fieldName) + ")";
			case IRPIndex(base, indexValueId): "index(" + renderPlace(base) + "," + quote(indexValueId) + ")";
		}
	}

	function typeRef(value:HxcIRTypeRef):String {
		return switch value {
			case IRTBool: "bool";
			case IRTInt(width, signed): "" + (signed ? "i" : "u") + width;
			case IRTAbiInteger(kind): "abi-int(" + abiIntegerKind(kind) + ")";
			case IRTFloat(width): 'f$width';
			case IRTAtomic(element): "atomic(" + typeRef(element) + ")";
			case IRTString: "string-utf8";
			case IRTManagedString: "managed-string-utf8";
			case IRTCString: "cstring-borrowed-literal";
			case IRTCallScopedCString: "cstring-call-borrow";
			case IRTMutableCStringBuffer: "mutable-cstring-buffer-call-borrow";
			case IRTVoid: "void";
			case IRTInstance(instanceId): "instance(" + quote(instanceId) + ")";
			case IRTPointer(pointee, nullable): "pointer(" + (nullable ? "nullable" : "nonnull") + "," + typeRef(pointee) + ")";
			case IRTNullable(inner, representation): "nullable(" + nullableRepresentation(representation) + "," + typeRef(inner) + ")";
			case IRTFunction(parameters, result): "function(" + parameters.map(typeRef).join(",") + ")->" + typeRef(result);
			case IRTFixedArray(element, length, witnessId):
				"fixed-array(length="
				+ length
				+ ",witness="
				+ quote(witnessId)
				+ ",element="
				+ typeRef(element)
				+ ")";
			case IRTSpan(element, mutable): "span(" + (mutable ? "mutable" : "const") + "," + typeRef(element) + ")";
			case IRTDynamic: "dynamic";
		}
	}

	function boundsPolicy(value:HxcIRBoundsPolicy):String {
		return switch value {
			case IRBPCheckedAbort(profile, buildMode): "checked-abort(profile=" + quote(profile) + ",build=" + quote(buildMode) + ")";
			case IRBPStaticProof(length, index): 'static-proof(length=$length,index=$index)';
			case IRBPLoopGuarded(guardInstructionId, indexLocalId, length):
				"loop-guarded(guard="
				+ quote(guardInstructionId)
				+ ",index-local="
				+ quote(indexLocalId)
				+ ",length="
				+ length
				+ ")";
		}
	}

	function tagCheck(value:HxcIRTagCheckPolicy):String {
		return switch value {
			case IRTCPCheckedAbort(profile, buildMode): "checked-abort(profile=" + quote(profile) + ",build=" + quote(buildMode) + ")";
		}
	}

	function abiIntegerKind(value:HxcIRAbiIntegerKind):String {
		return switch value {
			case IRAKSize: "size";
			case IRAKPtrDiff: "ptrdiff";
			case IRAKIntPtr: "intptr";
			case IRAKUIntPtr: "uintptr";
		}
	}

	function nullableRepresentation(value:HxcIRNullableRepresentation):String {
		return switch value {
			case IRNTagged: "tagged";
			case IRNPointer: "pointer";
		}
	}

	function representation(value:HxcIRRepresentation):String {
		return switch value {
			case IRRDirect: "direct";
			case IRRTagged: "tagged";
			case IRROpaqueHandle: "opaque-handle";
			case IRRManaged(runtimeFeature): "managed(" + quote(runtimeFeature) + ")";
			case IRRStackClosure(parameters, result): "stack-closure(" + parameters.map(typeRef).join(",") + ")->" + typeRef(result);
		}
	}

	function globalInitialization(value:HxcIRGlobalInitialization):String {
		return switch value {
			case IRGIUninitialized: "uninitialized";
			case IRGIConstant(item): "constant(" + constant(item) + ")";
			case IRGIDeferred(initializerFunctionId): "deferred(" + quote(initializerFunctionId) + ")";
		}
	}

	function implementation(value:HxcIRImplementation):String {
		return switch value {
			case IRIStatic: "static";
			case IRIProgramLocal(helperId): "program-local(" + quote(helperId) + ")";
			case IRIRuntime(featureId): "runtime(" + quote(featureId) + ")";
		}
	}

	function conversion(value:HxcIRConversionKind):String {
		return switch value {
			case IRCNumericExact: "numeric-exact";
			case IRCNumericRoundBinary32: "numeric-round-binary32";
			case IRCNumericWidenBinary64: "numeric-widen-binary64";
			case IRCNumericWrapping: "numeric-wrapping";
			case IRCNumericSaturating: "numeric-saturating";
			case IRCNumericChecked: "numeric-checked";
			case IRCNullableInject: "nullable-inject";
			case IRCNullableUnwrap: "nullable-unwrap";
			case IRCPointer: "pointer";
			case IRCBox: "box";
			case IRCUnbox: "unbox";
			case IRCRepresentation: "representation";
		}
	}

	function allocation(value:HxcIRAllocationIntent):String {
		return switch value {
			case IRAStack: "stack";
			case IRAOwned: "owned";
			case IRAShared: "shared";
			case IRAArena(arenaId): "arena(" + quote(arenaId) + ")";
		}
	}

	function localStorage(value:HxcIRLocalStorage):String {
		return switch value {
			case IRLSAutomatic: "automatic";
			case IRLSStatic: "static";
			case IRLSFrame: "frame";
			case IRLSRegion(regionId): "region(" + quote(regionId) + ")";
		}
	}

	function state(value:HxcIRInitializationState):String {
		return switch value {
			case IRISUninitialized: "uninitialized";
			case IRISInitializing: "initializing";
			case IRISInitialized: "initialized";
			case IRISMoved: "moved";
			case IRISDestroyed: "destroyed";
		}
	}

	function failureKind(value:HxcIRFailureKind):String {
		return switch value {
			case IRFException: "exception";
			case IRFResultError: "result-error";
			case IRFAllocationFailure: "allocation-failure";
			case IRFNativeStatus: "native-status";
		}
	}

	function idempotence(value:HxcIRCleanupIdempotence):String {
		return switch value {
			case IRCExactlyOnce: "exactly-once";
			case IRCIdempotent: "idempotent";
		}
	}

	function constant(value:HxcIRConstant):String {
		return switch value {
			case IRCInt(text): 'int($text)';
			case IRCFloat(text): 'float($text)';
			case IRCBool(flag): 'bool($flag)';
			case IRCString(text, byteLength): "string-utf8(bytes=" + byteLength + ",value=" + quote(text) + ")";
			case IRCCStringLiteral(text, byteLength): "cstring-literal(bytes=" + byteLength + ",value=" + quote(text) + ")";
			case IRCNativeConstant(constantId): "native-constant(" + quote(constantId) + ")";
			case IRCNull: "null";
		}
	}

	function cleanupPath(steps:Array<HxcIRCleanupStep>):String
		return "[" + steps.map(step -> quote(step.regionId) + "." + quote(step.actionId)).join(",") + "]";

	function types(values:Array<HxcIRTypeRef>):String
		return "[" + values.map(typeRef).join(",") + "]";

	function tagPayloads(values:Array<HxcIRTagPayload>):String
		return "[" + values.map(value -> quote(value.name) + ":" + typeRef(value.type)).join(",") + "]";

	function strings(values:Array<String>):String
		return "[" + values.map(quote).join(",") + "]";

	function nullableQuote(value:Null<String>):String
		return value == null ? "none" : quote(value);

	function source(value:HxcSourceSpan):String
		return "@" + quote(value.file) + ":" + value.startLine + ":" + value.startColumn + "-" + value.endLine + ":" + value.endColumn;

	function line(value:String):Void
		output.push(value);

	static function quote(value:String):String
		return HxcJsonString.quote(value);

	static function sorted<T>(values:Array<T>, key:T->String):Array<T> {
		final copy = values.copy();
		copy.sort((left, right) -> compareUtf8(key(left), key(right)));
		return copy;
	}

	static function sortedBlocks(values:Array<HxcIRBlock>, entryBlockId:String):Array<HxcIRBlock> {
		final copy = values.copy();
		copy.sort((left, right) -> {
			if (left.id == entryBlockId)
				return right.id == entryBlockId ? 0 : -1;
			if (right.id == entryBlockId)
				return 1;
			return compareUtf8(left.id, right.id);
		});
		return copy;
	}

	static function compareUtf8(left:String, right:String):Int {
		return reflaxe.c.CUtf8Order.compare(left, right);
	}
}

/** One function's complete canonical semantic text. */
typedef HxcIRFunctionDump = {
	final id:String;
	final text:String;
}

/**
	One exhaustive HxcIR rendering shared by reports and incremental evidence.

	`complete` is absent when the caller needs only function fragments. The
	fragments remain ordered by module and function identity exactly like the
	complete dump.
**/
class HxcIRDumpSnapshot {
	public final complete:Null<String>;
	public final functions:Array<HxcIRFunctionDump>;

	/** Copy the bounded fragment array so callers cannot change dumper state. */
	public function new(complete:Null<String>, functions:Array<HxcIRFunctionDump>) {
		this.complete = complete;
		this.functions = functions.copy();
	}
}

private typedef HxcIRFunctionDumpRange = {
	final id:String;
	final start:Int;
	final end:Int;
}
