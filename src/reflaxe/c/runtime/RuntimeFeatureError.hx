package reflaxe.c.runtime;

import reflaxe.c.CDiagnostic.CDiagnosticId;
import reflaxe.c.ir.HxcSourceSpan;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimePolicyBlockerRecord;

/**
	Typed failure shared by registry validation and policy planning.

	`sources` lists every place that causes a policy failure, in source order. The
	compiler points its message to the first one that it can show; a place of a
	stored field, for example, has no position that Haxe can print.
**/
class RuntimeFeatureError extends haxe.Exception {
	public final diagnosticId:CDiagnosticId;
	public final featureIds:Array<String>;
	public final blockers:Array<RuntimePolicyBlockerRecord>;
	public final sources:Array<HxcSourceSpan>;

	public function new(diagnosticId:CDiagnosticId, detail:String, ?featureIds:Array<String>, ?blockers:Array<RuntimePolicyBlockerRecord>,
			?sources:Array<HxcSourceSpan>) {
		super(detail);
		this.diagnosticId = diagnosticId;
		this.featureIds = featureIds == null ? [] : featureIds.copy();
		this.blockers = blockers == null ? [] : blockers.copy();
		this.sources = sources == null ? [] : sources.copy();
	}
}
