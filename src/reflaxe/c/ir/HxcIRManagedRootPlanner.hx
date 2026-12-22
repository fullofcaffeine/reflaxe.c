package reflaxe.c.ir;

import reflaxe.c.ir.HxcIR;

/**
	Build the exact per-function root plan after whole-program representations settle.

	A value is rooted only when its type instance explicitly selects the `gc`
	representation. Parameters are live at function entry. Instruction results
	become live immediately after their defining instruction. Values stay rooted
	until the function exits in this first conservative plan; a later liveness pass
	may shorten those ranges without changing reachability semantics.

	The planner also records which functions are collection-free, meaning that no
	collection can happen while they run. Those keep their roots here but need no
	root frame in C (`HxcIRManagedRootFrame`).
**/
class HxcIRManagedRootPlanner {
	public function new() {}

	/**
		Replace the root plan and the `collectionFree` answer of every function.

		With `keepAllFrames` no function is marked collection-free, so every
		function with managed roots registers them. That is the
		`hxc_gc_root_frames=all` setting, for finding out whether a missing frame
		causes a problem.
	**/
	public function run(program:HxcIRProgram, keepAllFrames:Bool = false):Void {
		final paths = new HxcIRManagedRootPaths(program);

		for (module in program.modules)
			for (fn in module.functions) {
				if (fn.managedRoots == null)
					throw new HxcIRManagedRootPlanningError('function `${fn.id}` has no schema-27 managed-root list');
				fn.managedRoots.resize(0);
				var ordinal = 0;
				for (parameter in fn.parameters)
					for (path in paths.collect(parameter.type))
						fn.managedRoots.push(root(ordinal++, parameter.id, path, parameter.source));
				for (block in fn.blocks) {
					for (parameter in block.parameters)
						if (paths.collect(parameter.type).length > 0)
							throw new HxcIRManagedRootPlanningError('function `${fn.id}` block `${block.id}` has managed parameter `${parameter.id}`; edge-owned root updates are not admitted yet');
					for (instruction in block.instructions)
						if (instruction.result != null)
							for (path in paths.collect(instruction.result.type))
								fn.managedRoots.push(root(ordinal++, instruction.result.id, path, instruction.source));
				}
				fn.collectionFree = false;
			}
		if (!keepAllFrames)
			markCollectionFree(program, new HxcIRCollectionEffects(paths));
	}

	/**
		Mark every function that cannot reach a collection.

		Start with the functions whose own operations are safe. Then remove each
		one that calls a function outside the set, and repeat for the callers of
		each removed function. Starting from "all safe" matters for recursion:
		functions that only call each other stay marked, which is correct because
		none of them ever allocates. Each call edge is followed at most once.
	**/
	static function markCollectionFree(program:HxcIRProgram, effects:HxcIRCollectionEffects):Void {
		final free:Map<String, HxcIRFunction> = [];
		final callers:Map<String, Array<String>> = [];
		for (module in program.modules)
			for (fn in module.functions) {
				final callees = effects.directCallees(fn);
				if (callees == null)
					continue;
				free.set(fn.id, fn);
				for (callee in callees) {
					var known = callers.get(callee);
					if (known == null) {
						known = [];
						callers.set(callee, known);
					}
					known.push(fn.id);
				}
			}
		final removed = [for (callee in callers.keys()) if (!free.exists(callee)) callee];
		var next = 0;
		while (next < removed.length) {
			final affected = callers.get(removed[next++]);
			if (affected != null)
				for (caller in affected)
					if (free.remove(caller))
						removed.push(caller);
		}
		for (fn in free)
			fn.collectionFree = true;
	}

	static function root(ordinal:Int, valueId:String, projections:Array<HxcIRManagedRootProjection>, source:HxcSourceSpan):HxcIRManagedRoot
		return {
			id: 'root.$ordinal',
			valueId: valueId,
			projections: projections,
			source: source
		};
}

/** A whole-program representation/root mismatch found before validation. */
class HxcIRManagedRootPlanningError extends haxe.Exception {}
