package reflaxe.c.ir;

import reflaxe.c.ir.HxcIR;

/**
	Decide which managed references of a function its C root frame publishes.

	A root frame is C code that registers a function's managed references while it
	runs, so that a collection keeps them alive. A reference gets a slot in the
	frame only when a collection can happen while the function holds it:

	- in a `collectionFree` function nothing gets a slot;
	- elsewhere, a root marked `afterLastCollection` gets none.

	The root planner records both facts and the validator checks them
	(`HxcIRCollectionEffects` owns the rule). The answers follow the order of
	`managedRoots`, and a position in the result is the slot number in C.

	C emission, runtime reports, and the frame symbol names all ask here, so they
	cannot disagree. Roots without a slot stay in `managedRoots`: they still prove
	which object a returned span borrows from.

	The caller must supply validated HxcIR.
**/
function publishedManagedRoots(fn:HxcIRFunction):Array<HxcIRManagedRoot> {
	final roots = fn.managedRoots;
	return roots == null || fn.collectionFree == true ? [] : roots.filter(isPublished);
}

/** Whether the function needs a root frame, which means that at least one reference gets a slot. */
function requiresManagedRootFrame(fn:HxcIRFunction):Bool {
	final roots = fn.managedRoots;
	return roots != null && fn.collectionFree != true && Lambda.exists(roots, isPublished);
}

private function isPublished(root:HxcIRManagedRoot):Bool
	return root.afterLastCollection != true;
