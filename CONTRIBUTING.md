# Contributing to reflaxe.c

Thank you for helping build `reflaxe.c`. This repository is an experiment
that compiles a bounded part of Haxe, not a complete Haxe-to-C product; the
[capability table](docs/capabilities.md) says what works. Keep capability claims
limited to executable evidence, and read [AGENTS.md](AGENTS.md) before changing
compiler, runtime, target, ABI, or build behavior.

Security vulnerabilities follow the private process in
[SECURITY.md](SECURITY.md). Do not put vulnerability details in a GitHub issue,
pull request, discussion, Beads record, CI log, or generated artifact.

## Before you start

You need Node.js 20 or newer. `npm ci` installs the pinned Lix shim, and Lix
resolves the exact Haxe 5.0.0-preview.1 release. You also need at least one
matched GCC/G++ or Clang/Clang++ pair, plus `bd`, `jq`,
[Gitleaks](https://github.com/gitleaks/gitleaks), and the Haxe formatter. The
[pinned toolchain guide](docs/toolchain.md) has the pinned versions of Haxe,
Reflaxe, and Lix, and the update procedure.

Install the pinned development dependencies and the tracked Git hooks:

```sh
npm ci
haxelib install formatter 1.18.0
scripts/hooks/install.sh
bd prime
```

The issue database uses the stock Beads 1.1.2 release. The hooks verify that
reviewed client before touching the database or its passive JSONL
export. See [Beads toolchain and shared database](docs/beads-toolchain.md) for
installation overrides, clone adoption, migration safety, and recovery.

Read the active issue, its PRD references, relevant accepted ADRs, and every
existing file in the area you will change. The checkout is deliberately
partial, so verify paths with `rg --files` and do not turn aspirational
inventory entries into capability claims.

## Work through Beads

The PRD records product intent; Beads records live ownership and execution
state. `.beads/issues.jsonl` is a passive export, not the synchronization
protocol.

```sh
bd list --ready --type task --json
bd show <id> --json
bd update <id> --claim --json
```

- Claim one actionable primary issue at a time.
- Keep work inside its outcome and acceptance criteria. Record newly discovered
  work as a child issue with a `discovered-from` relationship instead of
  widening scope or leaving an unowned TODO.
- Parent-child relationships organize work but do not block it. Add a blocking
  edge only when the child genuinely needs the blocker.
- Never hand-edit Beads database internals, use `bd init --force`, or use
  `bd import` for routine synchronization.
- Never migrate a remote-backed clone independently. This repository's shared
  database is already on schema v53; an older clone must adopt the migrated
  remote as described in [the Beads toolchain guide](docs/beads-toolchain.md).

## Make typed, reviewable changes

Use the Haxe type system to express invariants. `Reflect`, `Dynamic`, `Any`,
`untyped`, raw C injection, unchecked casts, and stringly typed protocols are
not substitutes for a sound model. Use a narrow, documented boundary only when
the language or an external ABI genuinely requires one, and test both admitted
and rejected inputs. The exact remaining inventory lives in
[docs/specs/typed-boundaries.json](docs/specs/typed-boundaries.json); run
`npm run test:typed-boundaries` for every repository-owned Haxe or boundary
change. New allowlist entries require an immediate conversion to a closed typed
model plus malformed-input evidence.

Preserve the architecture in [docs/architecture.md](docs/architecture.md):
semantic ordering and failure edges belong in typed HxcIR, C syntax belongs in
the structural C AST, generated names go through the symbol registry, and
unsupported behavior fails with a source-positioned diagnostic. Prefer direct,
idiomatic C and compiler-time specialization before selecting a narrow `hxrt`
feature.

## Definition of done

Every change identifies its requirement IDs and active Beads issue. Evidence is
proportional to the affected layer; a documentation-only policy does not invent
native behavior, while a lowering feature is not complete without its relevant
semantic and native proof.

Before asking for review or closing an issue:

- satisfy every acceptance criterion and the applicable PRD Section 40
  checklist;
- add positive and relevant negative fixtures, typed IR/AST or snapshot
  evidence, native compilation, runtime/differential behavior, policy checks,
  sanitizers, and ABI/layout consumers where applicable;
- assert profile, runtime-policy, environment, generated-C, and public-ABI
  impact instead of assuming they are unchanged;
- keep output deterministic and warning-clean, with unsupported scope failing
  closed;
- update affected documentation, diagnostics, manifests, provenance records,
  fixture registrations, and standard-library ledgers together;
- leave no unowned TODO, generated drift, secret, or machine-local path; and
- run the issue-owned commands, the relevant focused tests, `npm test`, and the
  tracked `scripts/hooks/pre-commit` gate.

Before changing repository visibility or publishing a reachable Git ref, run
`npm run public:preflight`. The active pre-commit hook formats staged Haxe and
scans staged content; pre-push independently scans the complete reachable Git
history, including the non-branch Beads Dolt ref. CI repeats both checks with
checksum-verified Gitleaks and full-commit GitHub Action pins. Dolt database
chunks are opaque to Git scanners, so always use `npm run beads:push`; it scans
the complete current decoded records before sync. Never
bypass these gates or use a whole-file secret allowlist for generated output.

A close reason must name the requirement IDs, exact commands and their results,
produced artifacts, remote CI evidence when required, compatibility impact, and
intentionally deferred scope. “Implemented” or “tests pass” is not sufficient.

## Generated files and snapshots

- Production compiler output is written only through Reflaxe generated-file
  ownership. Never delete stale output by scanning directories or bypass its
  manifest.
- Checked-in expected artifacts belong to the central snapshot registry. Check
  them with `npm run snapshots:check`; update them intentionally with a targeted
  command such as `npm run snapshots:update -- --suite hxc-ir`, inspect the
  semantic diff, and rerun the owning suite. CI and pre-commit never bless
  changes automatically.
- A checked-in generated artifact must have an owning source, deterministic
  regeneration command, reviewable diff, and applicable native/oracle proof.
  Do not hand-edit it to hide a generator regression.
- A selected illustration or texture may instead be admitted explicitly as a
  reviewed **primary source asset**. Its exact bytes, rights, creation
  provenance, privacy-sensitive inputs, and complete directory inventory must
  be checked; interactive creation history is not a regeneration command. Any
  derived resize, atlas, compression, conversion, or runtime package remains a
  generated artifact and needs deterministic source-to-byte regeneration.
- Do not commit build directories, compiler caches, temporary probes, or
  machine-specific absolute paths.

## Dependencies, vendoring, and provenance

The Haxe, Reflaxe, Lix, and package locks are one reviewed dependency contract.
Do not float or refresh one pin without its checksums, source revision, notices,
and lifecycle evidence.

- New files under `vendor/`, `third_party/`, `runtime/vendor/`, or
  `runtime/third_party/` require an immutable upstream revision, concrete SPDX
  expression, exact governed paths, local license evidence, and an entry in
  [docs/specs/third-party-provenance.json](docs/specs/third-party-provenance.json).
- Every copied or adapted Haxe `_std` file requires per-file upstream or
  repository-authored provenance and a content hash.
- Update [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) with the
  machine-readable inventory whenever distribution facts change.
- Run `python3 scripts/ci/check_license_policy.py`; release assembly must also
  run it with `--package-root <assembled-tree>`.
- Repository-owned compiler source remains `GPL-3.0-only`. Output-support
  contributions are accepted under the MIT terms in
  `LICENSES/HAXE-C-OUTPUT-SUPPORT-MIT.txt`. Decision `haxe_c-od2.5` records
  this accepted boundary and its owner approval.
- The project does not require assignment or contribution-back. Contributors
  must have the right to provide their output-support change under MIT.
- Generated-package checks use
  `--generated-package-root <generated-tree>`. They reject missing notices,
  changed source copies, mixed origins, and license conclusions that conflict
  with provenance.
- A qualified rights-chain review remains required before the first release.
  Development package checks do not claim that this review is complete.

## Security-sensitive changes

Treat identifiers, source text, configuration, manifests, headers, paths,
native flags, and tool output as hostile inputs. Security review must consider
generated-code injection, malicious bindgen inputs, traversal and stale-file
deletion, shell or flag injection, allocation and cleanup failure, integer
overflow and C undefined behavior, ABI boundaries, and supply-chain
provenance. External commands use argument arrays rather than shell-built
strings. E10.T06 owns the complete compiler/runtime/interop threat model; do not
claim that later review from this contributor policy alone.

## Releases and signing

No publishable compiler release exists today. E10.T08 owns automated signed,
reproducible artifacts, and E10.T11 owns the evidence-backed beta. Until those
issues pass, development archives and package-layout probes must not be called
releases.

Release responsibilities are deliberately separated:

- The release manager owns the release Bead, approved version and tag, release
  notes/changelog, clean-checkout rehearsal, required platform evidence,
  rollback instructions, and final publication decision.
- Artifact builders produce byte-reproducible source and binary archives from
  the reviewed commit, with checksums plus source, runtime-feature, toolchain,
  dependency, license, and provenance manifests. They must not reuse an
  untracked local build.
- The provenance reviewer verifies manifest contents, third-party hashes,
  retained notices, generated/runtime licensing decisions, and clean-install
  examples before signing or publication.
- An owner-authorized signer signs the checksum/provenance set when signing is
  configured, keeps private key material outside the repository and logs, and
  records the public identity plus verification command. A missing or invalid
  configured signature blocks publication; an unconfigured signature must be
  recorded honestly and must never be described as signed.

No contributor may upload packages, create release tags, rotate signing keys,
or publish provenance on behalf of the project without the owning release issue
and explicit maintainer authority.

## Commit and handoff

Use a concise conventional-commit subject and a friendly body for every
non-trivial change. Explain the old problem, the practical new behavior, why it
matters, exact verification, and any deferred scope.

Keep finished work small on its way to `main`: a hook counts it and refuses at
a limit. See [Waiting Work](AGENTS.md#waiting-work).

Maintainers complete work in this order:

1. Commit and push the implementation to a `work/...` branch and land it
   through a merged pull request, see [Waiting Work](AGENTS.md#waiting-work).
   The repository Governance workflow must pass.
2. Close the issue with `bd close <id> --reason "Requirements HXC-...; ..."`.
3. Synchronize execution state with `npm run beads:push`.
4. Verify a clean worktree and `0 0` from
   `git rev-list --left-right --count origin/main...HEAD`.

The task list copy `.beads/issues.jsonl` is not part of these steps. An
ordinary commit does not contain it, and the commit hook refuses a commit that
holds it together with other files. About once a day and before a release, a
maintainer starts a `work/...` branch at `origin/main`, runs
`npm run beads:export`, commits that one file, and opens a small pull request
for it. [Beads toolchain and shared database](docs/beads-toolchain.md) explains
why.

Contributors without publication authority provide the same evidence in their
pull request but leave final Beads closure, release actions, and remote
synchronization to a maintainer.
