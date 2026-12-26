/**
	Tells a test runner which Haxe compiler server answered its request.

	A compiler server ignores the environment of its clients, so a macro that
	reads a variable sees the value from the process that started the server.
	`scripts/test/haxe_server.py` gives each runner a random token and compares it
	with this answer. A plain connection test cannot tell two servers apart.
**/
class ServerIdentity {
	/** Print the token of the server on one line; runs as a macro without output files. */
	public static function print():Void
		Sys.println("hxc-server:" + Sys.getEnv("HXC_TEST_SERVER_TOKEN"));
}
