package reflaxe.c.lowering;

import haxe.macro.Expr.Position;
import reflaxe.c.CDiagnostic;
import reflaxe.c.CDiagnostic.CDiagnosticId;

/** An invariant failure after validated HxcIR reaches structural C lowering. */
class CBodyEmissionError extends haxe.Exception {
	public final diagnosticId:CDiagnosticId;
	public final detail:String;

	/**
		The Haxe function whose body failed, or `null` for a failure outside a body.

		The emitter works on HxcIR, which has no compiler positions. `CBodyLowering`
		knows the function, so it adds the position when the error passes through.
	**/
	public final position:Null<Position>;

	public function new(detail:String, ?position:Position) {
		this.diagnosticId = CDiagnosticId.InternalCompilerError;
		this.detail = detail;
		this.position = position;
		super(CDiagnostic.codeMessage(diagnosticId, detail));
	}
}
