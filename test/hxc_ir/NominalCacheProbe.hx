#if macro
import haxe.macro.Context;
import haxe.macro.Type;
import reflaxe.c.CompilationContext;
import reflaxe.c.CProfile;
import reflaxe.c.lowering.CBodyAggregate.CBodyAggregateRegistry;
import reflaxe.c.lowering.CBodyAggregate.CBodyValueType;
#end

/** Checks that repeated nominal classifications reuse only the current request's plan. */
class NominalCacheProbe {
	#if macro
	/** Wait for typed fixture declarations before checking cache boundaries. */
	public static function install():Void {
		Context.onAfterInitMacros(() -> {
			final registry = new CBodyAggregateRegistry(new CompilationContext(Portable));
			final type = Context.getType("NominalCacheFixture");
			final position = Context.currentPos();
			final fail = (position, message) -> Context.error(message, position);
			final first = registry.valueType(type, position, "NominalCacheFixture", "NominalCacheFixture.hx", fail, "first");
			// The name of the fixture has no package. A constant type argument could
			// print such a name, so each hit may read the class once to exclude that.
			if (readsOfHundredHits(registry, type, first) > 100)
				throw "nominal cache read a class more than once on a hit";
			if (registry.exactNominalHits() != 100 || registry.exactNominalMisses() != 1)
				throw "nominal cache changed first-use or repeat accounting";
			// A longer name leaves no doubt. A hit must not encode the class again.
			final longNameRegistry = new CBodyAggregateRegistry(new CompilationContext(Portable));
			final longName = Context.getType("nominal.cache.NominalCacheLongName");
			final longNameValue = longNameRegistry.valueType(longName, position, "NominalCacheFixture", "NominalCacheFixture.hx", fail, "long-name");
			if (readsOfHundredHits(longNameRegistry, longName, longNameValue) != 0)
				throw "nominal cache rebuilt a class description on a hit";
			if (longNameRegistry.exactNominalHits() != 100 || longNameRegistry.exactNominalMisses() != 1)
				throw "nominal cache changed the accounting of a long name";
			final string = registry.valueType(Context.getType("String"), position, "NominalCacheFixture", "NominalCacheFixture.hx", fail, "string");
			switch string.kind {
				case CBVKStaticString("String"):
				case _: throw "nominal cache changed String classification";
			}
			if (registry.exactNominalHits() != 100 || registry.exactNominalMisses() != 1)
				throw "String entered the nominal cache";
			final otherRequest = new CBodyAggregateRegistry(new CompilationContext(Portable));
			if (otherRequest.valueType(type, position, "NominalCacheFixture", "NominalCacheFixture.hx", fail, "new-request") == first)
				throw "nominal cache leaked a plan across requests";
			if (otherRequest.exactNominalHits() != 0 || otherRequest.exactNominalMisses() != 1)
				throw "new request reused old cache accounting";
			Sys.println("NOMINAL_CACHE_OK");
		});
	}

	/**
		Ask 100 times for a class that the registry already knows.

		Every answer must be the first one. The result counts how often the
		registry read the full class. The counting reference changes nothing else.
	**/
	static function readsOfHundredHits(registry:CBodyAggregateRegistry, type:Type, first:CBodyValueType):Int {
		var reads = 0;
		final observedType = switch type {
			case TInst(reference, parameters):
				final observedReference:Ref<ClassType> = {
					get: () -> {
						reads++;
						return reference.get();
					},
					toString: () -> reference.toString()
				};
				TInst(observedReference, parameters);
			case _: throw "nominal fixture is not a class instance type";
		};
		for (_ in 0...100)
			if (registry.valueType(observedType, Context.currentPos(), "OtherCaller", "OtherCaller.hx",
				(position, message) -> Context.error(message, position), "repeat") != first)
				throw "nominal cache lost wrapper identity across use sites";
		return reads;
	}
	#end
}
