/**
	Run the three collector fixtures of this folder as one program.

	Each fixture stays a complete program with its own `main`, its own counts, and its
	own result line. The full test run compiles them together, because a small fixture
	costs almost as much to compile as three. `run.py` still names the fixture that
	fails: each Haxe module has its own C file, and the result lines have a fixed order.
**/
class CollectorFixtures {
	static function main():Void {
		LeafGetterFixture.main();
		InterfaceRootFixture.main();
		IgnoredResultFixture.main();
	}
}
