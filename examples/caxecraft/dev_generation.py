#!/usr/bin/env python3
"""Crash-safe immutable generated projects for the Caxecraft edit loop.

Haxe and haxe.c write many related files. A process failure halfway through
that write must not leave the next native build reading a mixture of old and
new C. This module gives one build a private transaction directory, identifies
the validated result by its complete content digest, and publishes a small
JSON pointer with an atomic rename.

The generated directory becomes read-only *by convention*: later build stages
only read it, and a content check rejects accidental mutation. Publication
does not use a ``current`` symlink because the repository's output policy
rejects symlink traversal. An unreferenced transaction or generation is safe;
the pointer always names either the previous complete generation or the new
complete generation.

A generation can also carry a receipt: the exact request that produced it. The
receipt lies beside the ``generated`` folder, so it is never part of the C
project. It lets a later command use a finished compile instead of repeating
it. A generation without a matching receipt is complete C, but nobody can say
which source it came from, so it is compiled again.

Generations with a receipt can also be copied to one shared store of the user,
so that another worktree, or this one after a return to earlier source, finds
them. The store holds only copies. A build never reads C from it directly, and
it can be deleted at any time.
"""

from __future__ import annotations

import contextlib
import json
import os
import re
import shutil
import tempfile
import time
import uuid
from dataclasses import dataclass
from pathlib import Path
from typing import Callable, Iterator, Mapping, Sequence

from dev_build_state import (
    BuildStateFailure,
    InputPath,
    atomic_write_state,
    canonical_digest,
    inventory_inputs,
    load_state,
    remove_owned_directory,
    request_difference,
    validate_state_digest,
)


POINTER_KIND = "caxecraft-generated-project"
POINTER_SCHEMA_VERSION = 1
RECEIPT_KIND = "caxecraft-generation-inputs"
RECEIPT_SCHEMA_VERSION = 1
RECEIPT_FILE = "hxc-play-generation-inputs.json"
# The exact names that this module creates. Nothing else is ever deleted.
TRANSACTION_NAME = re.compile(r"[0-9a-f]{32}-[a-z0-9_]{8}")
SHARED_TRANSACTION_NAME = re.compile(r"[0-9a-f]{32}")
SHARED_ENTRY_NAME = re.compile(r"[0-9a-f]{64}")
SHARED_STORE_VARIABLE = "CAXECRAFT_SHARED_COMPILES"
SHARED_STORE_BYTES = 1024 * 1024 * 1024
# Longer than the copy of one project on a busy computer, far shorter than a compile.
SHARED_STORE_WAIT_SECONDS = 30.0


class GenerationFailure(RuntimeError):
    """A generated-project transaction or pointer is unsafe or malformed."""


@dataclass(frozen=True)
class GeneratedTransaction:
    """One private same-filesystem directory into which haxe.c may write."""

    root: Path
    generated: Path


@dataclass(frozen=True)
class PublishedGeneration:
    """One complete immutable generated project and its publication sequence."""

    generation_id: str
    sequence: int
    root: Path
    generated: Path


class VariantLock:
    """Serialize publication for one output variant without deleting lock files.

    The operating system releases the lock if the process exits or is killed,
    so a crash cannot leave a permanent “busy” marker. The tiny file remains as
    a stable lock identity; its contents are not trusted as ownership evidence.

    With ``wait_seconds``, a lock that stays busy raises ``GenerationFailure``
    instead of waiting without limit.
    """

    def __init__(self, path: Path, *, wait_seconds: float | None = None):
        self.path = path
        self.wait_seconds = wait_seconds
        self._handle = None

    def __enter__(self) -> "VariantLock":
        self.path.parent.mkdir(parents=True, exist_ok=True)
        if self.path.is_symlink():
            raise GenerationFailure(f"variant lock must not be a symlink: {self.path}")
        self._handle = self.path.open("a+b")
        try:
            if os.name == "nt":
                import msvcrt

                self._handle.seek(0)
                if self._handle.read(1) == b"":
                    self._handle.write(b"\0")
                    self._handle.flush()
                self._handle.seek(0)
                if self.wait_seconds is None:
                    msvcrt.locking(self._handle.fileno(), msvcrt.LK_LOCK, 1)
                else:
                    self._poll(lambda: msvcrt.locking(self._handle.fileno(), msvcrt.LK_NBLCK, 1))
            else:
                import fcntl

                if self.wait_seconds is None:
                    fcntl.flock(self._handle.fileno(), fcntl.LOCK_EX)
                else:
                    self._poll(lambda: fcntl.flock(self._handle.fileno(), fcntl.LOCK_EX | fcntl.LOCK_NB))
        except BaseException:
            self._handle.close()
            self._handle = None
            raise
        return self

    def _poll(self, attempt: Callable[[], None]) -> None:
        """Try a non-blocking lock until it succeeds or the wait is over."""

        deadline = time.monotonic() + self.wait_seconds
        while True:
            try:
                return attempt()
            except (BlockingIOError, PermissionError) as error:
                if time.monotonic() >= deadline:
                    raise GenerationFailure(
                        f"{self.path} stayed busy for {self.wait_seconds:g} seconds"
                    ) from error
            time.sleep(0.05)

    def __exit__(self, _type, _value, _traceback) -> None:
        if self._handle is None:
            return
        try:
            if os.name == "nt":
                import msvcrt

                self._handle.seek(0)
                msvcrt.locking(self._handle.fileno(), msvcrt.LK_UNLCK, 1)
            else:
                import fcntl

                fcntl.flock(self._handle.fileno(), fcntl.LOCK_UN)
        finally:
            self._handle.close()
            self._handle = None


def _real_directory(path: Path, label: str, *, create: bool = False) -> Path:
    if create:
        path.mkdir(parents=True, exist_ok=True)
    if path.is_symlink() or not path.is_dir():
        raise GenerationFailure(f"{label} must be a real directory: {path}")
    return path


def begin_transaction(variant_root: Path) -> GeneratedTransaction:
    """Create one unique transaction below the final generation filesystem."""

    variant_root = _real_directory(variant_root, "variant root")
    transactions = _real_directory(
        variant_root / "transactions", "transaction root", create=True
    )
    root = Path(
        tempfile.mkdtemp(prefix=f"{uuid.uuid4().hex}-", dir=transactions)
    )
    generated = root / "generated"
    generated.mkdir()
    return GeneratedTransaction(root=root, generated=generated)


def discard_transaction(transaction: GeneratedTransaction) -> None:
    """Remove only the private transaction named by ``begin_transaction``."""

    if transaction.root.exists():
        transactions = transaction.root.parent
        if (
            transactions.name != "transactions"
            or transaction.root.parent.parent == transaction.root
            or transaction.root.is_symlink()
        ):
            raise GenerationFailure(
                f"refusing to remove an unrecognized transaction: {transaction.root}"
            )
        remove_owned_directory(transactions, transaction.root.name, TRANSACTION_NAME)


def generated_inventory(generated: Path) -> dict[str, object]:
    """Describe every generated byte with checkout-independent logical paths."""

    try:
        files = inventory_inputs((InputPath("generated", generated),))
    except (OSError, BuildStateFailure) as error:
        raise GenerationFailure(str(error)) from error
    if not files:
        raise GenerationFailure("generated project is empty")
    body: dict[str, object] = {"schemaVersion": 1, "files": files}
    return {**body, "sha256": canonical_digest(body)}


def _load_pointer(path: Path) -> dict[str, object] | None:
    if not path.exists():
        return None
    if path.is_symlink() or not path.is_file():
        raise GenerationFailure(f"generated-project pointer is not a regular file: {path}")
    try:
        value: object = json.loads(path.read_text(encoding="utf-8"))
    except (OSError, UnicodeError, json.JSONDecodeError, RecursionError) as error:
        raise GenerationFailure(f"generated-project pointer is unreadable: {error}") from error
    if not isinstance(value, dict):
        raise GenerationFailure("generated-project pointer must be a JSON object")
    if (
        value.get("schemaVersion") != POINTER_SCHEMA_VERSION
        or value.get("kind") != POINTER_KIND
    ):
        raise GenerationFailure("generated-project pointer has an unsupported schema")
    return value


def _pointer_sequence(path: Path) -> int:
    """Return the last sequence, or zero when the old pointer is unusable.

    Publication replaces the pointer and never follows it. A damaged pointer
    must therefore not reject a new, finished compile.
    """

    try:
        pointer = _load_pointer(path)
    except GenerationFailure:
        return 0
    sequence = None if pointer is None else pointer.get("sequence")
    if not isinstance(sequence, int) or isinstance(sequence, bool) or sequence < 1:
        return 0
    return sequence


def finalize_transaction(
    variant_root: Path,
    transaction: GeneratedTransaction,
) -> PublishedGeneration:
    """Move a validated transaction into the immutable content-addressed store.

    The caller must hold ``VariantLock`` from before it starts the transaction
    until after it publishes the pointer. That single writer rule is what keeps
    publication sequence monotonic when two watch requests arrive together.
    """

    variant_root = _real_directory(variant_root, "variant root")
    transactions = _real_directory(
        variant_root / "transactions", "transaction root", create=True
    )
    if transaction.root.parent != transactions or transaction.root.is_symlink():
        raise GenerationFailure("generated transaction does not belong to this variant")
    inventory = generated_inventory(transaction.generated)
    generation_id = str(inventory["sha256"])
    generations = _real_directory(
        variant_root / "generations", "generation root", create=True
    )
    target = generations / generation_id
    if target.exists():
        if target.is_symlink() or not target.is_dir():
            raise GenerationFailure(f"generation destination is unsafe: {target}")
        try:
            intact = generated_inventory(target / "generated") == inventory
        except GenerationFailure:
            intact = False
        if intact:
            discard_transaction(transaction)
        else:
            # Someone changed the stored files. Keep them aside for diagnosis,
            # and do not throw away the good project that was just finished.
            os.replace(target, transactions / f"damaged-{uuid.uuid4().hex}")
            os.replace(transaction.root, target)
    else:
        os.replace(transaction.root, target)
    return PublishedGeneration(
        generation_id=generation_id,
        sequence=0,
        root=target,
        generated=target / "generated",
    )


def publish_pointer(
    variant_root: Path,
    generation: PublishedGeneration,
) -> PublishedGeneration:
    """Atomically select one complete generation after verifying its contents."""

    variant_root = _real_directory(variant_root, "variant root")
    expected_root = variant_root / "generations" / generation.generation_id
    if generation.root != expected_root:
        raise GenerationFailure("generation does not belong to this variant")
    inventory = generated_inventory(generation.generated)
    if inventory.get("sha256") != generation.generation_id:
        raise GenerationFailure("generation contents changed before publication")
    pointer_path = variant_root / "hxc-play-current-generation.json"
    sequence = _pointer_sequence(pointer_path) + 1
    body: dict[str, object] = {
        "schemaVersion": POINTER_SCHEMA_VERSION,
        "kind": POINTER_KIND,
        "sequence": sequence,
        "generationId": generation.generation_id,
        "inventorySha256": inventory["sha256"],
    }
    atomic_write_state(pointer_path, {**body, "sha256": canonical_digest(body)})
    return PublishedGeneration(
        generation_id=generation.generation_id,
        sequence=sequence,
        root=generation.root,
        generated=generation.generated,
    )


def current_generation(variant_root: Path) -> PublishedGeneration:
    """Resolve and revalidate the selected generation without following links."""

    variant_root = _real_directory(variant_root, "variant root")
    pointer_path = variant_root / "hxc-play-current-generation.json"
    pointer = _load_pointer(pointer_path)
    if pointer is None:
        raise GenerationFailure("no generated project has been published")
    digest = pointer.get("sha256")
    body = {key: value for key, value in pointer.items() if key != "sha256"}
    if not isinstance(digest, str) or digest != canonical_digest(body):
        raise GenerationFailure("generated-project pointer digest is invalid")
    generation_id = pointer.get("generationId")
    inventory_digest = pointer.get("inventorySha256")
    sequence = pointer.get("sequence")
    if (
        not isinstance(generation_id, str)
        or len(generation_id) != 64
        or not isinstance(inventory_digest, str)
        or inventory_digest != generation_id
        or not isinstance(sequence, int)
        or isinstance(sequence, bool)
        or sequence < 1
    ):
        raise GenerationFailure("generated-project pointer fields are invalid")
    root = variant_root / "generations" / generation_id
    generated = root / "generated"
    inventory = generated_inventory(generated)
    if inventory.get("sha256") != generation_id:
        raise GenerationFailure("selected generated project is missing or corrupt")
    return PublishedGeneration(
        generation_id=generation_id,
        sequence=sequence,
        root=root,
        generated=generated,
    )


def write_generation_receipt(
    generation: PublishedGeneration,
    request: Mapping[str, object],
) -> None:
    """Record which exact request produced one finalized generation."""

    body: dict[str, object] = {
        "schemaVersion": RECEIPT_SCHEMA_VERSION,
        "kind": RECEIPT_KIND,
        "generationId": generation.generation_id,
        "request": dict(request),
    }
    atomic_write_state(
        generation.root / RECEIPT_FILE, {**body, "sha256": canonical_digest(body)}
    )


def generation_mismatch(
    generation: PublishedGeneration,
    request: Mapping[str, object],
) -> str | None:
    """Say why a generation cannot serve a request, or return None if it can.

    The caller gets the generation from ``current_generation``, which already
    checked every generated byte. This function checks only its origin.
    """

    receipt, error = load_state(generation.root / RECEIPT_FILE)
    if receipt is None:
        return f"generation receipt: {error}"
    if (
        receipt.get("schemaVersion") != RECEIPT_SCHEMA_VERSION
        or receipt.get("kind") != RECEIPT_KIND
    ):
        return "generation receipt has an unsupported schema"
    if not validate_state_digest(receipt):
        return "generation receipt digest is invalid"
    if receipt.get("generationId") != generation.generation_id:
        return "generation receipt describes another generation"
    return request_difference(receipt.get("request"), request)


def shared_store(environment: Mapping[str, str], platform_name: str) -> Path:
    """Choose the user's folder for shared compiles, or say why there is none.

    ``CAXECRAFT_SHARED_COMPILES`` names another parent folder or ``off``. An
    automated run must prove a cold compile, so ``CI`` always turns the store
    off. A folder in a Git repository is refused: the store holds build output
    of many source states, and none of it belongs in a commit.
    """

    if environment.get("CI", "").strip().lower() not in ("", "0", "false", "no", "off"):
        raise GenerationFailure("the shared store is off because CI is set")
    chosen = environment.get(SHARED_STORE_VARIABLE, "")
    if chosen == "off":
        raise GenerationFailure(f"the shared store is off ({SHARED_STORE_VARIABLE})")
    if not chosen:
        if platform_name == "linux":
            chosen = environment.get("XDG_CACHE_HOME", "")
        home_variable = "LOCALAPPDATA" if platform_name == "windows" else "HOME"
        home = environment.get(home_variable, "")
        if not chosen and not home:
            raise GenerationFailure(f"no place for the shared store: {home_variable} is not set")
        below_home = {"windows": "", "macos": "Library/Caches"}.get(platform_name, ".cache")
        chosen = chosen or str(Path(home, below_home))
    base = Path(chosen)
    if not base.is_absolute():
        raise GenerationFailure(f"the shared store needs an absolute path: {chosen}")
    # The last folder stays unresolved: it must not be a link, and later steps
    # can check that only while it is still visible as one.
    store = (base / "haxe.c").resolve() / "caxecraft-compiles-v1"
    if any((folder / ".git").exists() for folder in (store, *store.parents)):
        raise GenerationFailure(f"the shared store must not be in a Git repository: {store}")
    return store


def _private_store(store: Path) -> None:
    """Refuse a store that another user could have filled."""

    _real_directory(store, "shared store")
    if os.name != "nt":
        state = store.lstat()
        if state.st_uid != os.getuid() or state.st_mode & 0o077:
            raise GenerationFailure(f"the shared store is not private to this user: {store}")


def _store_lock(store: Path) -> VariantLock:
    """Lock the whole store for one copy or removal.

    Each use copies one small project, so one lock is enough, and removal can
    never meet a reader.
    """

    return VariantLock(store / "store.lock", wait_seconds=SHARED_STORE_WAIT_SECONDS)


def _checked_entry(root: Path, request: Mapping[str, object]) -> str:
    """Return the generation id of a stored project after checking every file."""

    try:
        # The inventory reads regular files; a pipe or socket must not hide here.
        if any(not (path.is_file() or path.is_dir()) for path in root.rglob("*")):
            raise GenerationFailure("it contains a special file or a broken link")
        generation_id = str(generated_inventory(root / "generated")["sha256"])
        mismatch = generation_mismatch(
            PublishedGeneration(generation_id, 0, root, root / "generated"), request
        )
    except GenerationFailure as error:
        mismatch = str(error)
    if mismatch is not None:
        raise GenerationFailure(f"the shared compile is damaged: {mismatch}")
    return generation_id


def _copy_project(source: Path, target: Path) -> None:
    """Copy one project as separate files.

    A hard link would be the same file in every worktree, so one edit would
    change the C of all of them. Links in the source stay links here, and the
    check of the copy then rejects them.
    """

    shutil.copytree(
        source / "generated", target / "generated",
        symlinks=True, copy_function=shutil.copyfile, dirs_exist_ok=True,
    )
    shutil.copyfile(source / RECEIPT_FILE, target / RECEIPT_FILE, follow_symlinks=False)


def _stored_entry(store: Path, request: Mapping[str, object]) -> Path | None:
    """Find the entry of a request without following a link inside the store."""

    entry = store / "entries" / str(request["sha256"])
    if not os.path.lexists(entry.parent):
        return None
    _real_directory(entry.parent, "shared store entries")
    if not os.path.lexists(entry):
        return None
    return _real_directory(entry, "shared compile")


def take_shared_generation(
    store: Path, variant_root: Path, request: Mapping[str, object]
) -> PublishedGeneration:
    """Publish a copy of the shared compile of this exact request here.

    The caller holds the variant lock. Every problem is a miss with a reason:
    ``GenerationFailure`` or ``OSError``. The copy is checked, not the stored
    files, so a later change in the store cannot matter.
    """

    if not os.path.lexists(store):
        raise GenerationFailure("no shared compile of the current source")
    _private_store(store)
    if _stored_entry(store, request) is None:
        raise GenerationFailure("no shared compile of the current source")
    transaction = begin_transaction(variant_root)
    try:
        with _store_lock(store):
            entry = _stored_entry(store, request)
            if entry is None:
                raise GenerationFailure("no shared compile of the current source")
            try:
                _copy_project(entry, transaction.root)
            except FileNotFoundError as error:
                raise GenerationFailure(f"the shared compile is damaged: {error}") from error
            except shutil.Error as error:
                raise GenerationFailure(f"the shared compile could not be copied: {error.args[0][0][2]}") from error
            os.utime(entry)
        _checked_entry(transaction.root, request)
        generation = finalize_transaction(variant_root, transaction)
    except BaseException:
        discard_transaction(transaction)
        raise
    # An equal project may already be here with the receipt of another request.
    write_generation_receipt(generation, request)
    return publish_pointer(variant_root, generation)


def share_generation(
    store: Path,
    generation: PublishedGeneration,
    *,
    worktree_paths: Sequence[str] = (),
    home: str | None = None,
    limit_bytes: int = SHARED_STORE_BYTES,
) -> None:
    """Copy one finished compile with its receipt into the shared store.

    A reader sees the complete entry or none, because the last step is one
    rename. A project that names one of ``worktree_paths`` would be wrong
    elsewhere and is not stored. C that names the ``home`` folder is not stored
    either; the receipt may, because it records where the ``node`` program is.
    This is a search for the plain path, so an escaped spelling is not found.
    ``GenerationFailure`` and ``OSError`` mean "not shared"; the finished compile
    itself is unharmed.
    """

    receipt, error = load_state(generation.root / RECEIPT_FILE)
    request = None if receipt is None else receipt.get("request")
    if not isinstance(request, dict):
        raise GenerationFailure(f"generation receipt: {error or 'has no request'}")
    store.parent.mkdir(parents=True, exist_ok=True)
    store.mkdir(mode=0o700, exist_ok=True)
    _private_store(store)
    entry = store / "entries" / str(request["sha256"])
    with _store_lock(store):
        transactions = store / "transactions"
        for folder in (entry.parent, transactions):
            if not os.path.lexists(folder):
                folder.mkdir()
            _real_directory(folder, f"shared store {folder.name}")
        # Only a process with the lock uses this folder, so a rest found here
        # belongs to a process that was killed.
        for rest in _own_directories(transactions, SHARED_TRANSACTION_NAME):
            remove_owned_directory(transactions, rest.name, SHARED_TRANSACTION_NAME)
        if _stored_entry(store, request) is not None:
            try:
                stored = _checked_entry(entry, request)
            except GenerationFailure:
                stored = None
            if stored == generation.generation_id:
                os.utime(entry)
                return
            remove_owned_directory(entry.parent, entry.name, SHARED_ENTRY_NAME)
            if stored is not None:
                raise GenerationFailure(
                    "equal inputs gave different C in two compiles, so neither is shared; "
                    f"please report the generations {stored} and {generation.generation_id}"
                )
        private = transactions / uuid.uuid4().hex
        private.mkdir()
        try:
            _copy_project(generation.root, private)
            _checked_entry(private, request)
            _reject_private_paths(private, worktree_paths, home)
            os.replace(private, entry)
        except BaseException:
            with contextlib.suppress(OSError):
                remove_owned_directory(transactions, private.name, SHARED_TRANSACTION_NAME)
            raise
        os.utime(entry)
        _remove_unused_entries(keep=entry, limit_bytes=limit_bytes)


def _reject_private_paths(project: Path, worktree_paths: Sequence[str], home: str | None) -> None:
    """Refuse a project that carries a path of this worktree or user."""

    everywhere = [path.encode() for path in worktree_paths]
    # A home folder such as "/" says nothing about a private path.
    in_c = [home.encode()] if home and Path(home).is_absolute() and Path(home).name else []
    for path in project.rglob("*"):
        if path.is_file():
            data = path.read_bytes()
            searched = everywhere if path.name == RECEIPT_FILE else [*everywhere, *in_c]
            if any(text in data for text in searched):
                raise GenerationFailure(
                    f"the project names a private path in {path.relative_to(project).as_posix()}"
                )


def _own_directories(folder: Path, form: re.Pattern[str]) -> list[Path]:
    """List real directories with our own names and ignore everything else."""

    return [
        path for path in folder.iterdir()
        if form.fullmatch(path.name) and path.is_dir() and not path.is_symlink()
    ]


def _remove_unused_entries(*, keep: Path, limit_bytes: int) -> None:
    """Delete the entries that were unused for the longest time.

    A copy out or a repeated compile renews the folder time of an entry. The
    newest entry stays even when it alone is larger than the limit. Anything
    that is not an entry, such as a stray ``.DS_Store``, is ignored and stays.
    """

    entries = [
        (entry.lstat().st_mtime_ns, entry.name, entry,
         sum(path.lstat().st_size for path in entry.rglob("*")))
        for entry in _own_directories(keep.parent, SHARED_ENTRY_NAME) if entry != keep
    ]
    total = sum(path.lstat().st_size for path in keep.rglob("*"))
    for _, _, entry, size in sorted(entries, reverse=True):
        total += size
        if total > limit_bytes:
            remove_owned_directory(keep.parent, entry.name, SHARED_ENTRY_NAME)


def incomplete_transactions(variant_root: Path) -> Iterator[Path]:
    """List abandoned private transactions; callers may report or quarantine them."""

    transactions = variant_root / "transactions"
    if not transactions.exists():
        return iter(())
    _real_directory(transactions, "transaction root")
    return iter(
        sorted(
            (path for path in transactions.iterdir() if path.is_dir() and not path.is_symlink()),
            key=lambda path: path.name.encode("utf-8"),
        )
    )
