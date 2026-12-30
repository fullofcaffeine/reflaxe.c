package reflaxe.c.emit;

#if (macro || reflaxe_runtime)
/**
	Finds the complete C types that cannot stay in the header of their Haxe module.

	**What:** A C struct that stores another struct by value needs the complete
	definition of that struct first. When the other struct belongs to a different
	Haxe module, one generated header must include the other. Two Haxe modules can
	need each other in this way although their types have a valid order:

	```haxe
	typedef Small = {v:Int};           // module a.Alpha
	typedef Wide = {small:Small};      // module b.Bravo
	typedef Big = {wide:Wide};         // module a.Alpha
	```

	The types have the order `Small`, `Wide`, `Big`. The headers have no order:
	`Alpha.h` needs `Bravo.h` for `Wide`, and `Bravo.h` needs `Alpha.h` for
	`Small`. C cannot include two headers in a circle.

	**Why:** The circle comes only from the grouping of types into files. This
	module therefore changes the file of the types that form it, and nothing else.
	It selects `Small` and `Wide` for the shared private type header, where they
	stand one after the other. `Big` stays in `Alpha.h`, because no other header
	needs it. A program without a circle selects nothing.

	**How:** Every use says "this header needs that complete type". A use belongs
	to a circle when the header of the needed type also leads back to the header
	that needs it. Those needed types are selected, together with every type that
	they store by value, because the shared header includes no module header.
	The result depends only on the complete set of uses, not on their order.
**/
/**
	One complete generated type as this analysis sees it.

	`header` names the file group that owns the type: a Haxe module in the split
	layout or a Haxe package in the package layout. `storedTypes` lists the types
	that must be complete before this one.
**/
typedef CPlacedType = {
	final id:String;
	final header:String;
	final storedTypes:Array<String>;
}

/** One declaration in `header`, such as a prototype, that needs a complete type. */
typedef CCompleteTypeUse = {
	final header:String;
	final typeId:String;
}

/**
	Returns the IDs of the types that must stand in the shared type header.

	`alreadyShared` holds types that stand there for another reason. They create no
	header dependency and are not returned again. A type ID without an entry in
	`types` belongs to an imported C header or to a shared interface value; it also
	creates no dependency between generated module headers.
**/
function typesInHeaderCircles(types:Array<CPlacedType>, uses:Array<CCompleteTypeUse>, alreadyShared:Map<String, Bool>):Map<String, Bool> {
	final byId:Map<String, CPlacedType> = [];
	for (type in types)
		byId.set(type.id, type);

	final crossing:Array<CCompleteTypeUse> = [];
	final headerNeeds:Map<String, Array<String>> = [];
	function addUse(header:String, typeId:String):Void {
		final needed = byId.get(typeId);
		if (needed == null || needed.header == header || alreadyShared.exists(typeId))
			return;
		crossing.push({header: header, typeId: typeId});
		var needs = headerNeeds.get(header);
		if (needs == null) {
			needs = [];
			headerNeeds.set(header, needs);
		}
		if (needs.indexOf(needed.header) == -1)
			needs.push(needed.header);
	}
	for (type in types)
		if (!alreadyShared.exists(type.id))
			for (storedType in type.storedTypes)
				addUse(type.header, storedType);
	for (use in uses)
		addUse(use.header, use.typeId);

	// One search per header is enough; many uses normally start in one header.
	final reachable:Map<String, Map<String, Bool>> = [];
	function leadsTo(from:String, to:String):Bool {
		var seen = reachable.get(from);
		if (seen == null) {
			seen = headersReachableFrom(from, headerNeeds);
			reachable.set(from, seen);
		}
		return seen.exists(to);
	}

	final selected:Map<String, Bool> = [];
	function select(typeId:String):Void {
		final type = byId.get(typeId);
		if (type == null || selected.exists(typeId) || alreadyShared.exists(typeId))
			return;
		selected.set(typeId, true);
		for (storedType in type.storedTypes)
			select(storedType);
	}
	for (use in crossing) {
		final needed = byId.get(use.typeId);
		if (needed != null && leadsTo(needed.header, use.header))
			select(use.typeId);
	}
	return selected;
}

/** Follows header dependencies from `start`; the result also contains `start`. */
private function headersReachableFrom(start:String, headerNeeds:Map<String, Array<String>>):Map<String, Bool> {
	final seen:Map<String, Bool> = [];
	seen.set(start, true);
	final pending = [start];
	while (pending.length > 0) {
		final header = pending.pop();
		final needs = header == null ? null : headerNeeds.get(header);
		if (needs == null)
			continue;
		for (next in needs)
			if (!seen.exists(next)) {
				seen.set(next, true);
				pending.push(next);
			}
	}
	return seen;
}
#end
