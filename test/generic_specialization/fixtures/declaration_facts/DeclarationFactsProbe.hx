#if macro
import haxe.macro.Context;
import haxe.macro.Type;
import haxe.macro.TypedExprTools;
import reflaxe.c.semantics.CDeclarationFacts;

/**
	Checks that a remembered declaration fact is never stale and never belongs to another type.

	The probe asks `CDeclarationFacts` about every declaration, type parameter,
	and constant type argument in this program. It asks twice and compares both answers with a
	fresh `Ref.get()`. It then changes metadata, which tells the answers of two
	compilation requests apart.
**/
class DeclarationFactsProbe {
	/** Printed names of all type parameters and constants that the probe compared. */
	static final otherNames:Map<String, Bool> = [];

	/** Wait until Haxe has typed the complete program. */
	public static function check():Void
		Context.onAfterTyping(types -> {
			// A class and a type parameter or constant can print one name. The first
			// question must not decide the answer for the other, so try both orders.
			for (enabled in [true, false])
				for (declarationsFirst in [true, false]) {
					CDeclarationFacts.beginRequest(enabled);
					for (round in 0...4)
						for (type in types)
							if ((round % 2 == 0) == declarationsFirst)
								compareDeclaration(type);
							else
								compareUses(type);
					CDeclarationFacts.endRequest();
				}
			for (path in ["id.T", "kind.T", "pack.Shapes.T", "I3", "Shape"])
				require(otherNames.exists(path), 'type parameter or constant $path was not checked');
			checkRequestBoundary();
		});

	static function compareDeclaration(type:ModuleType):Void
		switch type {
			case TClassDecl(reference):
				compareClass(reference);
				for (parameter in reference.get().params)
					compareType(parameter.t);
			case TEnumDecl(reference):
				final value = reference.get();
				final facts = CDeclarationFacts.ofEnum(reference);
				same(facts.path, value.pack.concat([value.name]).join("."), "enum path");
				same(facts.name, value.name, "enum name");
				same(facts.modulePath, value.module, 'module of ${facts.path}');
				same(facts.isExtern, value.isExtern, 'extern flag of ${facts.path}');
				same(facts.parameterCount, value.params.length, 'parameter count of ${facts.path}');
			case TAbstract(reference):
				final value = reference.get();
				final facts = CDeclarationFacts.ofAbstract(reference);
				same(facts.path, value.pack.concat([value.name]).join("."), "abstract path");
				same(facts.isCoreType, value.meta.has(":coreType"), 'core type flag of ${facts.path}');
			case TTypeDecl(reference):
				final value = reference.get();
				same(CDeclarationFacts.typedefPath(reference), value.pack.concat([value.name]).join("."), "typedef path");
		}

	static function compareClass(reference:Ref<ClassType>):Void {
		final value = reference.get();
		final facts = CDeclarationFacts.ofClass(reference);
		same(facts.path, value.pack.concat([value.name]).join("."), "class path");
		same(facts.isTypeParameter, value.kind.match(KTypeParameter(_)), 'type parameter flag of ${facts.path}');
		same(facts.isExtern, value.isExtern, 'extern flag of ${facts.path}');
		same(facts.isInterface, value.isInterface, 'interface flag of ${facts.path}');
		same(facts.hasCLayout, value.meta.has(":c.layout"), 'C layout flag of ${facts.path}');
		switch value.kind {
			case KTypeParameter(_) | KExpr(_):
				otherNames.set(facts.path, true);
			case _:
		}
	}

	/** Compare the types in a class body, where method type parameters and constants appear. */
	static function compareUses(type:ModuleType):Void
		switch type {
			case TClassDecl(reference):
				final value = reference.get();
				for (field in value.statics.get().concat(value.fields.get())) {
					final body = field.expr();
					if (body != null)
						visit(body);
				}
			case _:
		}

	static function visit(expression:TypedExpr):Void {
		compareType(expression.t);
		TypedExprTools.iter(expression, visit);
	}

	static function compareType(type:Type):Void
		switch type {
			case TInst(reference, parameters):
				compareClass(reference);
				for (parameter in parameters)
					compareType(parameter);
			case _:
		}

	/** A request keeps its answer; the next one reads again, also when the first one never ended. */
	static function checkRequestBoundary():Void {
		final reference = switch Context.getType("pack.deep.Kept") {
			case TInst(value, _): value;
			case _: Context.fatalError("pack.deep.Kept is not a class", Context.currentPos());
		};
		final metadata = reference.get().meta;
		final hasLayout = () -> CDeclarationFacts.ofClass(reference).hasCLayout;

		CDeclarationFacts.beginRequest(true);
		same(hasLayout(), false, "first request");
		metadata.add(":c.layout", [], Context.currentPos());
		same(hasLayout(), false, "second question of the first request");

		// The first request failed: `endRequest` did not run.
		CDeclarationFacts.beginRequest(true);
		same(hasLayout(), true, "request after a failed request");
		metadata.remove(":c.layout");

		CDeclarationFacts.endRequest();
		same(hasLayout(), false, "question outside a request");
		CDeclarationFacts.beginRequest(true);
		same(hasLayout(), false, "request after a completed request");
		CDeclarationFacts.endRequest();
	}

	static function same<T>(actual:T, expected:T, subject:String):Void
		require(actual == expected, '$subject: remembered $actual, declared $expected');

	static function require(condition:Bool, problem:String):Void
		if (!condition)
			Context.fatalError(problem, Context.currentPos());
}
#end
