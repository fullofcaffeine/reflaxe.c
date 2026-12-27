package reflaxe.c.ir;

import reflaxe.c.ir.HxcIR;

/**
	Find every exact collector pointer stored inside one immutable HxcIR value.

	A direct managed class or Array contributes one empty path. Direct records,
	tagged enums, and tagged optionals contribute one path per embedded managed
	reference. An interface value contributes the object it points to, when at
	least one class behind that interface is collector-managed. The result is finite because ordinary by-value layouts must already
	be finite. A collector-owned recursive enum node contributes its exact base
	pointer; its descriptor traces further children at collection time. Ordinary
	uniquely owned recursive nodes contain no collector references and are not
	followed here. Thus stack-root planning never expands an unbounded graph.

	Both root planning and validation use this class. That prevents the validator
	from accepting a path that the planner would never produce, or vice versa.
**/
class HxcIRManagedRootPaths {
	final declarations:Map<String, HxcIRTypeDeclaration> = [];
	final instances:Map<String, HxcIRTypeInstance> = [];
	final dynamicHasManagedPayload:Bool;

	/** For each interface instance, the method tables whose class is collector-managed. */
	final managedTablesByInterface:Map<String, Array<String>> = [];

	public function new(program:HxcIRProgram) {
		this.dynamicHasManagedPayload = Lambda.exists(program.dynamicPlan.types, type -> switch type.storage {
			case IRDSManagedReference | IRDSManagedWrapper: true;
			case IRDSInlineNull | IRDSInlineBool | IRDSInlineInt32 | IRDSInlineFloat64 | IRDSStaticToken: false;
		});
		for (module in program.modules) {
			for (declaration in module.types)
				declarations.set(declaration.id, declaration);
			for (instance in module.typeInstances)
				instances.set(instance.id, instance);
		}
		final layoutRoots = [for (layout in program.dispatch.layouts) layout.id => layout.rootInstanceId];
		for (table in program.dispatch.tables) {
			final rootInstanceId = layoutRoots.get(table.layoutId);
			if (rootInstanceId == null || !isExactManagedPointer(IRTInstance(table.classInstanceId)))
				continue;
			var known = managedTablesByInterface.get(rootInstanceId);
			if (known == null) {
				known = [];
				managedTablesByInterface.set(rootInstanceId, known);
			}
			known.push(table.id);
		}
	}

	/**
		Paths already computed for the common root-producing type shapes in this
		program. Root planning and validation ask for the same few types on
		every parameter and instruction result, about 1.15 million recursive
		steps in one cold Caxecraft build before this cache (haxe_c-wlap.4). The
		answer depends only on the type and this program's declarations, which
		cannot change while this owner exists. Keys are explicit (see
		`cacheKey`), never the interpreter's text for a whole type, which can
		truncate deep nesting.
	**/
	final collected:Map<String, Array<Array<HxcIRManagedRootProjection>>> = [];

	/**
		Return the stable, declaration-ordered managed paths for `type`.

		Repeated requests for one type return the same arrays: callers read and
		store them but must not modify them. A type that is not an instance,
		pointer, nullable, or `Dynamic` contributes no root path here.
	**/
	public function collect(type:HxcIRTypeRef):Array<Array<HxcIRManagedRootProjection>> {
		switch type {
			case IRTInstance(_) | IRTPointer(_, _) | IRTNullable(_, _) | IRTDynamic:
			case _:
				return [];
		}
		final key = cacheKey(type);
		if (key != null) {
			final known = collected.get(key);
			if (known != null)
				return known;
		}
		final result:Array<Array<HxcIRManagedRootProjection>> = [];
		append(type, [], [], result);
		if (key != null)
			collected.set(key, result);
		return result;
	}

	/**
		An exact key for the shapes that produce roots in ordinary programs, or
		`null` for any other shape, which is computed without caching. A
		pointer's nullability never changes its paths, so it is not part of the
		key.
	**/
	static function cacheKey(type:HxcIRTypeRef):Null<String> {
		return switch type {
			case IRTInstance(instanceId): "instance:" + instanceId;
			case IRTPointer(IRTInstance(instanceId), _): "pointer:" + instanceId;
			case IRTNullable(IRTInstance(instanceId), IRNTagged): "tagged:" + instanceId;
			case IRTDynamic: "dynamic";
			case _: null;
		};
	}

	function append(type:HxcIRTypeRef, path:Array<HxcIRManagedRootProjection>, active:Map<String, Bool>, result:Array<Array<HxcIRManagedRootProjection>>):Void {
		if (isExactManagedPointer(type)) {
			result.push(path);
			return;
		}
		switch type {
			case IRTDynamic if (dynamicHasManagedPayload):
				final nested = path.copy();
				nested.push(IRMRPDynamicPayload);
				result.push(nested);
			case IRTNullable(payload, IRNTagged):
				final nested = path.copy();
				nested.push(IRMRPNullablePayload);
				append(payload, nested, active, result);
			case IRTInstance(instanceId):
				if (active.exists(instanceId))
					return;
				final instance = instances.get(instanceId);
				if (instance == null)
					return;
				final declaration = declarations.get(instance.declarationId);
				if (declaration == null)
					return;
				final nestedActive = copySet(active);
				nestedActive.set(instanceId, true);
				switch declaration.kind {
					case IRTKAggregate(fields):
						for (field in fields) {
							final nested = path.copy();
							nested.push(IRMRPAggregateField(instanceId, field.name));
							append(field.type, nested, nestedActive, result);
						}
					case IRTKTaggedUnion(cases) if (instance.representation == IRRTagged):
						for (tagCase in cases)
							for (index => payload in tagCase.payload) {
								final nested = path.copy();
								nested.push(IRMRPTagPayload(instanceId, tagCase.name, index));
								append(payload.type, nested, nestedActive, result);
							}
					case IRTKReference:
						// Only an interface has method tables here; other reference
						// shapes, such as Array, are handled as managed pointers above.
						final tables = managedTablesByInterface.get(instanceId);
						if (tables != null) {
							final nested = path.copy();
							nested.push(IRMRPInterfaceObject(instanceId, tables));
							result.push(nested);
						}
					case IRTKPrimitive | IRTKTaggedUnion(_) | IRTKClass(_) | IRTKFunction | IRTKExtern:
				}
			case _:
		}
	}

	function isExactManagedPointer(type:HxcIRTypeRef):Bool {
		final instanceId = switch type {
			case IRTPointer(IRTInstance(id), _): id;
			case IRTInstance(id): id;
			case _: return false;
		};
		final instance = instances.get(instanceId);
		return instance != null && switch instance.representation {
			case IRRManaged("gc"): true;
			case _: false;
		};
	}

	static function copySet(source:Map<String, Bool>):Map<String, Bool> {
		final result:Map<String, Bool> = [];
		for (key in source.keys())
			result.set(key, true);
		return result;
	}

	/** Canonical text used for duplicate checks, dumps, and focused assertions. */
	public static function key(projections:Array<HxcIRManagedRootProjection>):String
		return projections.map(projectionKey).join("/");

	public static function projectionKey(projection:HxcIRManagedRootProjection):String
		return switch projection {
			case IRMRPAggregateField(instanceId, fieldName): 'field($instanceId,$fieldName)';
			case IRMRPTagPayload(instanceId, tagName, payloadIndex): 'tag($instanceId,$tagName,$payloadIndex)';
			case IRMRPNullablePayload: "nullable-payload";
			case IRMRPDynamicPayload: "dynamic-payload";
			case IRMRPInterfaceObject(instanceId, tableIds): "interface-object(" + instanceId + ",[" + tableIds.join(",") + "])";
		};
}
