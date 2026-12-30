/**
	Runs one small program for each header circle in this folder.

	Each circle has its own packages, so its types cannot help another circle. The
	names `alpha` and `zulu` are exchanged by the test runner to prove that the
	result does not depend on which module or package comes first.
	Only `numbers` keeps its names, because its circle needs one fixed order.
**/
class Main {
	static function main():Void {
		Sys.println(Std.string(named.alpha.Maker.run(3) + named.zulu.Maker.run(4)));
		Sys.println(Std.string(separate.alpha.Maker.run(5)));
		Sys.println(Std.string(unnamed.alpha.Outside.run(6)));
		Sys.println(Std.string(unnamed.alpha.Inside.run(7)));
		Sys.println(Std.string(three.alpha.Maker.run(8)));
		Sys.println(Std.string(declared.alpha.Maker.run(13)));
		Sys.println(Std.string(kinds.alpha.Classes.run(9)));
		Sys.println(Std.string(kinds.alpha.Enums.run(10)));
		Sys.println(Std.string(kinds.alpha.Optionals.run(11)));
		Sys.println(Std.string(kinds.alpha.Interfaces.run(12)));
		Sys.println(Std.string(numbers.early.Screen.run(3)));
		Sys.println(Std.string(numbers.early.Screen.run(4)));
	}
}
