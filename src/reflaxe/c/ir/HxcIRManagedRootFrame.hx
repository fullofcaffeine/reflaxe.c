package reflaxe.c.ir;

import reflaxe.c.ir.HxcIR;

/**
	Decide whether validated HxcIR needs a physical garbage-collector root frame.

	A root frame is C code that registers a function's managed references while it
	runs, so that a collection keeps them alive. A function needs one when it has
	such references and a collection can happen during the call. The second fact is
	`collectionFree`, which the root planner records and the validator checks
	(`HxcIRCollectionEffects` owns the rule).

	C emission, runtime reports, and the frame symbol names all ask here, so they
	cannot disagree. A function without a frame keeps its semantic
	`managedRoots`: they still prove which object a returned span borrows from.

	The caller must supply validated HxcIR.
**/
function requiresManagedRootFrame(fn:HxcIRFunction):Bool {
	final roots = fn.managedRoots;
	return roots != null && roots.length > 0 && fn.collectionFree != true;
}
