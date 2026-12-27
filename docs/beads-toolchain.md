# Beads toolchain and shared database

Beads stores this repository's issue graph in Dolt, a versioned database. The
database is shared through the Git remote's `refs/dolt/data` ref. This is
separate from ordinary source commits on `refs/heads/main`.

The reviewed client is the stock **Beads 1.1.2** release, using database
schema v53. Hook installation and each export of the task list copy check the
version of the stock `bd` on `PATH`. If a shell update selects an incompatible client
after setup, the export stops before opening the database or staging a file.

`bd hooks list` currently labels the installed hook template as version
`1.1.0`, even when stock Beads 1.1.2 installs it. That is the hook-template
format, not the client version; `Outdated: false` is the relevant health check.

## The task list copy has its own commit

`.beads/issues.jsonl` is a copy of the task records, kept in Git so that a
reader can see the tasks without the database. The database stays the only
live source.

Until 2026-12-27 the commit hook wrote this copy into every commit. Two pull
requests that were open at the same time then changed the same lines of the
file. When one was merged, the other could no longer be merged, although no
source file conflicted. The repair needed a local merge, a new push, and a
complete new run of all hosted checks.

The copy now travels alone:

1. An ordinary commit does not write, stage, or contain the copy. The copy in
   a worktree can be older than the database; that is normal.
2. About once a day, and before a release, a maintainer publishes it:

   ```sh
   git switch -c work/task-list-copy origin/main
   npm run beads:export
   git commit -m "chore(beads): refresh the task list copy"
   ```

   Then the branch gets a small pull request like any other change.
   `npm run beads:export` runs `scripts/beads/export-passive.sh`, the one
   owner of the export. It writes the file and stages it.
3. The commit hook refuses an ordinary commit that holds the copy together
   with other files, and names the way out:
   `git restore --staged .beads/issues.jsonl`. A merge, cherry-pick, revert,
   or rebase is not refused, because branches from before this rule still
   carry the copy beside their source files. The guard compares the staged
   files with the last commit. With `git commit --amend` it therefore sees
   only the new changes, not a copy that the amended commit already holds.

`.beads/interactions.jsonl` is a second tracked Beads file. It is not part of
this export, the command does not write it, and the guard does not look at it.
Task `haxe_c-wlap.78` decides whether it stays in Git and who commits it.

The cost of this rule: an old source commit no longer shows the task state of
its moment. The commit text names the task, as before.

Secrets are still checked. The staged scan of the commit hook reads the copy
when it is committed, the push hook scans every reachable revision, and the
hosted secret scan reads the pull request.
`test/governance/test_beads_export_commit.py` checks these rules with the real
commit hook: an ordinary commit leaves the copy alone, a mixed commit is
refused, and two branches with one source change and one task change each
merge one after the other without a conflict.

## Why the version check is strict

`.beads/issues.jsonl` is a Git-review copy of the live issue records. It is not
the database and it is not the synchronization protocol. Even so, changing its
ordering or shape changes the staged Git tree. The local compiler test runner
uses that exact tree as part of a **resume receipt**: a small record proving
that one exact test shard already passed. An incompatible Beads exporter once
rewrote the JSONL file and made three still-valid receipts appear stale, so the
same expensive tests started again.

The strict check prevents that chain of events:

1. resolve and verify Beads 1.1.2;
2. open the local database in read-only mode to confirm compatibility;
3. export in read-only mode to temporary files beside the destination;
4. replace and stage `.beads/issues.jsonl` only after export succeeds.

These steps run in `npm run beads:export`, not in the commit hook.

If version discovery or export fails, the existing JSONL bytes and Git index
remain unchanged.

## The 1.0.4 to 1.1.0 migration

On 2026-07-21, this checkout was deliberately selected as the only migrator for
the shared database. It saved the complete schema-v32 embedded Dolt directory
and a 213-issue JSONL recovery copy, applied all 21 migrations to schema v53,
and compared the old and new issue records. After sorting relationship arrays
and ignoring migration-refreshed `updated_at` fields, the semantic records were
identical. The migrated history was then published through the guarded push.

Only one clone may migrate a remote-backed Dolt schema. Two clones applying the
same migrations independently create different database histories that cannot
be merged safely. Therefore:

- do not set `BD_ALLOW_REMOTE_MIGRATE` during normal development;
- do not run `bd migrate` merely because an old local clone reports schema
  drift;
- update to the reviewed Beads client, save any unpushed local issue work, and
  run `bd bootstrap` to adopt the already-migrated remote database; and
- coordinate a future schema upgrade as a separate, single-migrator operation
  with a backup, semantic comparison, guarded push, and tests.

`bd bootstrap` replaces the local database. Export or publish genuinely local
issue work first; otherwise it will be lost.

## Normal commands

```sh
# Verify the installed stock client.
bd --version

# Install the tracked hook chain after cloning.
scripts/hooks/install.sh

# Work with issues.
bd prime
bd ready

# Scan the complete current decoded export, then publish Dolt history.
npm run beads:push

# Write and stage the task list copy for its own commit.
npm run beads:export
```

Never call `bd dolt push` directly. The wrapper scans the complete current
decoded export because a normal Git secret scanner sees only opaque Dolt
storage chunks. Git hooks already scan staged source and reachable Git history;
the Beads wrapper adds the current database records those scans cannot decode.
A retrospective audit of every old database row is deliberately not part of
every push.

Some pre-migration history rows contain SQL `NULL` in old text fields, and
Beads 1.1.2 may report `converting NULL to string is unsupported` when
`bd history` reaches them. This is an upstream history-display limitation, not
database corruption: current reads, updates, deterministic exports, dependency
queries, and Dolt synchronization remain the health criteria used here. Do not
rewrite or normalize the database to make old history displayable.

## Recovery messages

When setup says the required client is missing, install stock Beads 1.1.2 and
rerun `scripts/hooks/install.sh`. When the database is unavailable after an
upgrade, follow the adoption steps above rather than initializing or migrating
another database in place.
