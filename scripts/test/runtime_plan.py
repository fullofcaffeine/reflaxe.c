"""Read the reasons of a generated ``hxc.runtime-plan.json``.

The plan joins equal reasons and counts lines from the owning declaration.
Tests often ask about one real source line, so this module gives back one
record per place, each with an absolute ``source`` range. It fails on a text
that does not follow the documented form instead of guessing.
"""

from __future__ import annotations

import re

_RELATIVE = re.compile(r"([+-]\d+):(\d+)\.\.([+-]\d+):(\d+)")
_ABSOLUTE = re.compile(r"(.+):(\d+):(\d+)\.\.(\d+):(\d+)")


class RuntimePlanError(RuntimeError):
    """The plan does not follow the version 3 reason form."""


def expand_place(text: str, owner: dict[str, object]) -> dict[str, object]:
    """Return the absolute source range of one place text."""
    relative = _RELATIVE.fullmatch(text)
    if relative is not None:
        file_name, first = owner.get("file"), owner.get("line")
        if not isinstance(file_name, str) or not isinstance(first, int):
            raise RuntimePlanError(f"relative place {text!r} has an owner without a line")
        start_line, start_column = first + int(relative[1]), int(relative[2])
        end_line, end_column = first + int(relative[3]), int(relative[4])
    else:
        absolute = _ABSOLUTE.fullmatch(text)
        if absolute is None:
            raise RuntimePlanError(f"unknown place form {text!r}")
        file_name = absolute[1]
        start_line, start_column, end_line, end_column = (int(value) for value in absolute.groups()[1:])
    return {
        "file": file_name,
        "start": {"line": start_line, "column": start_column},
        "end": {"line": end_line, "column": end_column},
    }


def expanded_reasons(plan: dict[str, object]) -> list[dict[str, object]]:
    """Return one record per source place, in the order of the plan."""
    owner_values, reasons = plan.get("reasonOwners"), plan.get("rootReasons")
    if not isinstance(owner_values, list) or not isinstance(reasons, list):
        raise RuntimePlanError("the plan has no reasonOwners or rootReasons list")
    owners = {owner["id"]: owner for owner in owner_values}
    if len(owners) != len(owner_values) or set(owners) != {reason["owner"] for reason in reasons}:
        raise RuntimePlanError("reasonOwners must name each used owner exactly once")
    result: list[dict[str, object]] = []
    for reason in reasons:
        if not reason["places"]:
            raise RuntimePlanError(f"reason {reason['id']} has no place")
        for text in reason["places"]:
            result.append({**reason, "source": expand_place(text, owners[reason["owner"]])})
    return result
