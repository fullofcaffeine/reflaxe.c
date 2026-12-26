"""Prove that unrelated source edits leave the names of runtime reasons alone.

Two small programs go through the real compiler. ``edited`` is ``base`` with a
new module that sorts first, a comment above some declarations, and one more
equal operation. The programs contain a generic copy, an inlined function, a
property accessor, a macro-made function, a local function, a callback adapter,
and an enum constructor used as a function, because each of them could wrongly
name a generated function instead of the Haxe declaration. The new module also
has a record with the same fields as a record of ``base``: both are one C type,
and its owner must not depend on which one the compiler sees first.

Two more programs fail with the runtime policy ``none``. They prove that the
message points to an expression and not to the entry function.
"""

from __future__ import annotations

import json
import os
import re
import subprocess
import tempfile
from pathlib import Path

from scripts.test.bounded_process import run as run_bounded_process
from scripts.test.haxe_server import available_port, wait_for_server
from scripts.test.runtime_plan import expanded_reasons

FIXTURES = Path(__file__).resolve().parent / "reason-identity"
REPORTS = ("hxc.runtime-plan.json", "hxc.manifest.json")

# The first line of each Haxe error message: file and line.
BLOCKED = {"blocked-main": "blocked-main/Main.hx:9", "blocked-caller": "blocked-caller/m/Tree.hx:13"}


class ReasonIdentityFailure(RuntimeError):
    """An unrelated edit changed a runtime reason, or the report lost a fact."""


def _compile(
    haxe: str, root: Path, name: str, output: Path, connect: int | None = None, detail: str | None = None
) -> dict[str, object]:
    command = [haxe]
    environment = os.environ.copy()
    if connect is None:
        environment["HAXE_NO_SERVER"] = "1"
    else:
        environment.pop("HAXE_NO_SERVER", None)
        command.extend(["--connect", str(connect)])
    command.extend(["-cp", str(FIXTURES / name), "-lib", "reflaxe.c", "-main", "Main"])
    if detail is not None:
        command.extend(["-D", f"hxc_runtime_report={detail}"])
    command.extend(["-D", "hxc_runtime_diagnostics=off", "--custom-target", f"c={output}"])
    result = run_bounded_process(
        command, cwd=root, env=environment, check=False, capture_output=True, text=True, timeout=90
    )
    if result.returncode != 0:
        raise ReasonIdentityFailure(f"{name} did not compile:\n{result.stdout}\n{result.stderr}")
    return json.loads((output / REPORTS[0]).read_text(encoding="utf-8"))


def _by_id(plan: dict[str, object]) -> dict[str, dict[str, object]]:
    return {reason["id"]: reason for reason in plan["rootReasons"]}


def _check_edit(base: dict[str, object], edited: dict[str, object]) -> None:
    before, after = _by_id(base), _by_id(edited)
    if not set(before) <= set(after):
        raise ReasonIdentityFailure(f"unrelated edits renamed {sorted(set(before) - set(after))}")
    new_owners = {after[key]["owner"] for key in set(after) - set(before)}
    # `aaa.First.Label` is the same C type as `shop.Owners.Ticket`, so it has no
    # reason of its own, and the reasons of that type keep their names.
    if new_owners != {"aaa.First.greet", "aaa.First.label", "aaa.First.labelText"}:
        raise ReasonIdentityFailure(f"an existing declaration gained a reason record: {sorted(new_owners)}")
    # The body of these declarations did not change, only the lines above it.
    for key, reason in before.items():
        if reason["owner"] in {"shop.Basket.copyOf", "shop.Basket.twice", "shop.Basket.get_size", "shop.Made.joined"}:
            if reason != after[key]:
                raise ReasonIdentityFailure(f"moved declaration changed the record {key}")
    records = [[owner for owner in plan["reasonOwners"] if owner["id"].startswith("record(")] for plan in (base, edited)]
    if [owner["file"] for owner in records[0] + records[1]] != ["shop/Owners.hx", "aaa/First.hx"]:
        raise ReasonIdentityFailure("the edit did not make the compiler see the other equal record first")
    lines = [{owner["id"]: owner["line"] for owner in plan["reasonOwners"]} for plan in (base, edited)]
    if lines[1]["shop.Basket.copyOf"] != lines[0]["shop.Basket.copyOf"] + 5:
        raise ReasonIdentityFailure("the owner list does not show where a moved declaration starts")
    pushes = [
        next(r for r in reasons.values() if r["owner"] == "shop.Basket.add" and r["operationId"] == "push")
        for reasons in (before, after)
    ]
    if pushes[1]["places"][:-1] != pushes[0]["places"] or len(pushes[0]["places"]) != 2:
        raise ReasonIdentityFailure("one more equal operation did not add exactly one place")
    if base["features"] != edited["features"] or base["artifacts"] != edited["artifacts"]:
        raise ReasonIdentityFailure("the edits changed the selected runtime features")


def _check_owners(plan: dict[str, object]) -> None:
    # The digits after a record's field names come from its shape.
    owners = {re.sub(r"^(record\(.*\))\.h[0-9a-f]{16}$", r"\1", owner["id"]) for owner in plan["reasonOwners"]}
    expected = {
        "Array",
        "Main.main",
        "shop.Basket.add",
        "shop.Basket.copyOf",
        "shop.Basket.get_size",
        "shop.Basket.new",
        "shop.Basket.twice",
        "shop.Left.write",
        "shop.Made.joined",
        "shop.Node",
        "shop.Order",
        "shop.Owners.StackClosure",
        "shop.Owners.callback",
        "shop.Owners.callback.LambdaEnvironment",
        "shop.Owners.chain",
        "shop.Owners.change",
        "shop.Owners.enumConstructor",
        "shop.Owners.grow",
        "shop.Owners.localFunction",
        "shop.Owners.shout",
        "shop.Owners.ticket",
        "shop.Owners.ticketText",
        "shop.Right.write",
        "shop._Left.Note",
        "shop._Left.Note.new",
        "shop._Left.Note.read",
        "shop._Right.Note",
        "shop._Right.Note.new",
        "shop._Right.Note.read",
        "record(code,text)",
    }
    # `copyOf` has two generic copies, and the inline `Basket.joined` stands in
    # `twice` two times. Neither may add an owner of its own. The same is true
    # for the local function, the callback adapter, and the enum constructor of
    # `Owners`. The two private classes `Note` must stay two owners.
    if owners != expected:
        raise ReasonIdentityFailure(f"owners are not the Haxe declarations: {sorted(owners ^ expected)}")
    source = (FIXTURES / "base/shop/Basket.hx").read_text(encoding="utf-8").splitlines()
    concat = [
        reason["source"]["start"]["line"]
        for reason in expanded_reasons(plan)
        if reason["owner"] == "shop.Basket.twice" and reason["operationId"] == "concat"
    ]
    if not concat or any("joined(text) + joined(text)" not in source[line - 1] for line in concat):
        raise ReasonIdentityFailure("inlined code does not point to its call")


def _compile_without_runtime(haxe: str, root: Path, name: str, output: Path) -> str:
    command = [haxe, "-cp", str(FIXTURES / name), "-lib", "reflaxe.c", "-main", "Main"]
    command.extend(["-D", "hxc_runtime=none", "-D", "message.reporting=classic", "--custom-target", f"c={output}"])
    result = run_bounded_process(
        command,
        cwd=root,
        env={**os.environ, "HAXE_NO_SERVER": "1"},
        check=False,
        capture_output=True,
        text=True,
        timeout=90,
    )
    if result.returncode == 0 or "HXC2000" not in result.stderr or output.exists():
        raise ReasonIdentityFailure(f"{name} without a runtime did not fail before its output:\n{result.stderr}")
    return result.stderr


def _check_without_runtime(haxe: str, root: Path, work: Path, base: dict[str, object]) -> None:
    for name, expected in BLOCKED.items():
        message = _compile_without_runtime(haxe, root, name, work / name)
        if f"/{expected}: " not in message.splitlines()[0]:
            raise ReasonIdentityFailure(f"{name}: the message does not point to {expected}:\n{message}")
    message = _compile_without_runtime(haxe, root, "base", work / "none")
    listed = sorted(
        (match["id"], place)
        for match in re.finditer(r"- (?P<id>runtime\.\S+) kind=.*? source=(?P<places>.*?) feature=", message)
        for place in match["places"].split(", ")
    )
    places = sorted(
        (
            reason["id"],
            "{file}:{start[line]}:{start[column]}-{end[line]}:{end[column]}".format(**reason["source"]),
        )
        for reason in expanded_reasons(base)
    )
    if listed != places:
        raise ReasonIdentityFailure(
            f"the message without a runtime lists {len(listed)} places, the plan has {len(places)}: "
            f"{sorted(set(places) ^ set(listed))[:5]}"
        )


def verify(haxe: str, root: Path) -> None:
    """Compile both programs cold and through one server, then compare them."""
    with tempfile.TemporaryDirectory(prefix="hxc-reason-identity-") as temporary:
        work = Path(temporary)
        base = _compile(haxe, root, "base", work / "base")
        edited = _compile(haxe, root, "edited", work / "edited")
        _check_owners(base)
        _check_edit(base, edited)
        _check_without_runtime(haxe, root, work, base)
        summary = _compile(haxe, root, "base", work / "summary", detail="summary")
        if (
            summary["features"] != base["features"]
            or summary["artifacts"] != base["artifacts"]
            or summary["rootReasons"] != {"count": len(base["rootReasons"])}
        ):
            raise ReasonIdentityFailure("full and summary reports disagree")
        port = available_port()
        environment = {**os.environ, "HAXE_NO_SERVER": "1"}
        server = subprocess.Popen(
            [haxe, "--wait", str(port)], cwd=root, env=environment, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True
        )
        try:
            wait_for_server(server, port, haxe, ReasonIdentityFailure)
            for index, name in enumerate(("base", "edited", "base")):
                output = work / f"server-{index}"
                _compile(haxe, root, name, output, connect=port)
                for report in REPORTS:
                    if (output / report).read_bytes() != (work / name / report).read_bytes():
                        raise ReasonIdentityFailure(f"server request {index} ({name}) changed {report}")
        finally:
            server.terminate()
            try:
                server.wait(timeout=5)
            except subprocess.TimeoutExpired:
                server.kill()
                server.wait(timeout=5)
