package;

/** A natural private Haxe enum with required and explicitly nullable class cases. */
enum SessionEvent {
	Closed;
	Opened(session:Session);
	MaybeOpened(session:Null<Session>);
}

/** By-value composition proves that tracing follows a record field into its enum. */
typedef SessionEnvelope = {
	final event:SessionEvent;
}

/**
	Exercise class references through every ordinary enum/container boundary.

	The pressure function allocates enough short-lived objects to force collection
	after the producer function's root frame has gone away. At that point the only
	owner of the important Session can be the caller's enum root or a traced Array.
**/
final class Main {
	static function makeEvent(value:Int):SessionEvent
		return Opened(new Session(value));

	static function copyEvent(value:SessionEvent):SessionEvent
		return value;

	/**
	 * Select one fresh or borrowed collector-bearing enum through a direct join.
	 *
	 * The join carrier must start in a trace-safe zero state before either arm
	 * can allocate, then contain exactly the selected tagged value. Collecting
	 * right after the join means that only the selected enum can keep a fresh
	 * Session alive, so C must register it behind its tag check.
	 */
	static function chooseEvent(useFresh:Bool, borrowed:SessionEvent):SessionEvent {
		final selected = useFresh ? makeEvent(19) : borrowed;
		forceCollectionPressure();
		return copyEvent(selected);
	}

	/**
	 * Select an existing collector-bearing value through a source value-switch.
	 *
	 * The early return makes Haxe expose the result as an empty local followed by
	 * branch assignments. That local needs the same trace-safe zero state as the
	 * direct conditional carrier above.
	 */
	static function chooseEventBySwitch(kind:Int, reject:Bool, opened:Session, maybeOpened:Session):SessionEvent {
		final selected = switch kind {
			case 0:
				if (reject)
					return Closed;
				Opened(opened);
			case 1:
				if (reject)
					return Closed;
				MaybeOpened(maybeOpened);
			case _:
				return Closed;
		};
		return selected;
	}

	static function makeEnvelope(value:Int):SessionEnvelope
		return {event: makeEvent(value)};

	static function makeEventArray(value:Int):Array<SessionEvent>
		return [makeEvent(value), Closed, MaybeOpened(null)];

	static function makeEnvelopeArray(value:Int):Array<SessionEnvelope>
		return [makeEnvelope(value)];

	static function forceCollectionPressure():Void {
		for (index in 0...40000)
			new Session(index);
	}

	static function read(value:SessionEvent):Int
		return switch value {
			case Closed: -1;
			case Opened(session): session.value;
			case MaybeOpened(null): -2;
			case MaybeOpened(session): session.value;
		};

	static function main():Void {
		var direct = copyEvent(makeEvent(7));
		var assigned:SessionEvent = Closed;
		assigned = direct;
		final nullable = MaybeOpened(null);
		final selectedFresh = chooseEvent(true, direct);
		final selectedBorrowed = chooseEvent(false, direct);
		final selectedBySwitch = chooseEventBySwitch(0, false, new Session(23), new Session(29));
		final maybeSelectedBySwitch = chooseEventBySwitch(1, false, new Session(31), new Session(37));
		final rejectedBySwitch = chooseEventBySwitch(0, true, new Session(41), new Session(43));
		final envelope = makeEnvelope(11);
		final events = makeEventArray(13);
		final envelopes = makeEnvelopeArray(17);

		forceCollectionPressure();

		switch assigned {
			case Opened(session):
				session.add(5);
			case Closed | MaybeOpened(_):
		}
		while (read(direct) != 12 || read(assigned) != 12 || read(nullable) != -2 || read(selectedFresh) != 19 || read(selectedBorrowed) != 12
			|| read(selectedBySwitch) != 23 || read(maybeSelectedBySwitch) != 37 || read(rejectedBySwitch) != -1 || read(envelope.event) != 11
			|| read(events[0]) != 13 || read(events[1]) != -1 || read(events[2]) != -2 || read(envelopes[0].event) != 17) {}
	}
}
