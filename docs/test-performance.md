# Test feedback-loop and CI performance

Developer waiting time is an engineering constraint. This document turns the
repository directive in [`AGENTS.md`](../AGENTS.md) into an executable lane
design without weakening the evidence contract in [`testing.md`](testing.md).

## AI-agent test loop

The practical outcome is simple: an agent should get a useful failure quickly,
then increase evidence once at a review boundary. It should not run the full
repository matrix after every edit.

Use the changed-path planner before choosing commands:

```sh
# Plan from the files staged for the next commit. This runs no tests.
git diff --cached --name-only | npm run --silent test:plan

# Machine-readable form for an agent or editor integration.
git diff --cached --name-only |
  npm run --silent test:plan -- --json
```

The planner is explanatory, not a cache and not a test result. It reuses the
conservative route and central-owner rules used by the pre-commit hook, derives
direct test-directory owners from their package scripts, attaches each owner to
the product surfaces it may advance, and reports six rings:

| Ring | When an agent uses it | Evidence |
| --- | --- | --- |
| R0 — focused owner | Repeatedly while changing one behavior | The owning issue's smallest package script, plus a regression that fails for the observed defect. When the planner cannot infer an owner, the agent must choose the nearest existing package script; an empty mapping is not permission to skip tests. |
| R1 — local commit smoke | Once after the focused owner passes and before committing or handing off a central change | Governance plus `test:all-sources`, `test:hxc-ir`, `test:hello`, and `snapshots:catalog`. The installed pre-commit hook runs this bounded set for the affected route. |
| R2 — hosted pull-request gate | After the commit is ready for independent verification | The required `Governance` workflow: all five complete toolchain shards plus independent native, build-adapter, platform, provenance, and security jobs. |
| R3 — affected extended | For a high-risk or product-surface change after its primary owner passes | Secondary compilers, sanitizers, platform profiles, and downstream owners from the affected scorecards. Selection is explanatory today; no evidence has been removed from R2 while selector recall is established. |
| R4 — full/main/nightly backstop | On main/nightly, explicit investigation, or any unknown/ambiguous semantic owner | The complete active toolchain partition plus native smoke through `npm run test:toolchain:parallel -- --with-native`, hosted `Governance`, selector-miss review, and independent cold `snapshots:check` on its path/schedule. |
| R5 — release qualification | For a release candidate after support and release owners land | Clean package/install, every claimed ADR 0007 tuple, security, reproducibility, compatibility, and archived provenance. This command is intentionally marked unimplemented; E10.T07, E10.T08, E10.T11, and E10.T12 prevent a false release pass. |

R3 selects by semantic owner and product surface, not by changed path alone.
Paths are only the transparent input used to find those owners. Every plan
prints the inferred surfaces; policy-only owners print an empty surface set and
therefore advance no product claim. The planner loads both the surface map and
the concrete R3 package commands directly from the checked scorecards; script
names are not a claim heuristic. Unknown or ambiguous ownership marks R4
`required` and prints the reason. The complete R2 matrix remains required while
affected selection is in observation, so this update moves no evidence out of
the pull-request critical path. The full R4 run remains the backstop that can
expose a selector miss.

An agent should not wait twice for the same expensive test against the same
checkout. For example, when it runs `test:hxc-ir` while finishing a change, the
pre-commit hook may accept that exact passing run instead of immediately
running `test:hxc-ir` again. The planner therefore routes an R0 owner through
`test:local-gate` when it is also one of the expensive R1 sentinels. The initial
reviewed set is `test:all-sources`, `test:hxc-ir`, and the Haxe-only
`test:project-emitter`; native, repository-wide, and nonduplicated owners
remain ordinary direct commands.
`test:governance` remains cold because its broad scanners and transitive tool
inputs do not yet have a cheap complete evidence key. `test:hello` remains
cold. Project-emitter semantics and native build-adapter execution are separate
owners: the former can be keyed exactly from Haxe inputs, while
`test:build-adapters:local` always executes the available native consumers
because its selected compiler, system development kit, linker, and build-system
dependency closure is not yet cheap to hash completely. Hosted CI uses the
stricter `test:build-adapters` owner, which requires every declared tool.

The wrapper runs the named owner normally. After a stable pass it writes a
short-lived local *receipt* under `.cache/local-gates/`: a small record saying
which test passed against which exact inputs. At R1 the hook may reuse that
receipt only for the same owner and the same staged tree, unstaged and relevant
untracked inputs, every file in that owner's Haxe classpath trees (including
ignored files), package command, dependency locks, tool binaries, environment,
host, hook, and evidence-runner implementation. The receipt records work
already done; it is not a claim that the test or a broader CI lane is
unnecessary.

Git and the reviewed Beads hook add transport-only environment values while
starting pre-commit. The wrapper removes those values from both the direct and
hook test processes: the reviewed `bd` path entry (even when npm places its
own `node_modules/.bin` entry before it), Git's normal index,
commit-author fields, and the noninteractive `GIT_EDITOR=:` value. A partial
commit still passes its temporary index to each test owner, but its randomly
generated pathname is normalized in the receipt key. The separate staged-tree
digest covers the index's paths, modes, stages, and blob identities, so changed
staged content still invalidates reuse. Every other environment difference
changes the receipt key. Reusable owners also run with
`PYTHONDONTWRITEBYTECODE=1`, so importing a repository test helper cannot
create an ignored `__pycache__` input halfway through its own evidence run.

To make the direct run reusable, stage the intended task boundary first, then
run the planner's `test:local-gate` command, and finally commit without changing
those inputs. A test run from before `git add` remains valid task evidence, but
the hook deliberately runs it again because moving bytes between the unstaged
worktree and the staged tree changes the exact key.

A missing, expired, corrupt, incomplete, or mismatched receipt is a visible
cache miss and runs the owner. A failing command or a command whose inputs
change while it runs publishes nothing. One operating-system lock serializes
each owner's read, run, and publish transaction, so simultaneous agents cannot
race a pass against a failure or publish out of order. Performance/timing owners are never reused.
If input collection fails after the owner passes, the wrapper warns and returns
the owner's success without publishing a reusable receipt. For example, a tool
version query can time out after the tests finish. The prior receipt is already
removed, so the next hook must run the owner again. This result does not verify
stable input identity. Input collection before execution, owner failures, and
receipt safety or publication errors still fail the command.

`CI` and the explicit cold form always execute:

```sh
npm run --silent test:local-gate -- --cold test:hxc-ir
```

To keep short tool-identity checks responsive while a compiler owner runs at
background priority, start the local-gate runner normally and opt in explicitly:

```sh
npm run --silent test:local-gate -- --background-owner test:all-sources
```

This applies `taskpolicy -b nice -n 10` on macOS when both tools are available,
or `nice -n 10` where `nice` is available, only to the package-owner process and
its children. An explicit request fails if `nice` is unavailable. Identity
checks, input hashing, and receipt validation keep the runner's inherited
priority and original deadlines. Do not background this outer command as well:
the option cannot raise a priority already lowered by its caller. It preserves
the npm arguments and normalized environment, so exact correctness receipts
remain reusable; it does not provide performance evidence or change hook
defaults. The runner implementation change invalidates older receipts normally.

For an independently required all-sources diagnosis, retain the verbose compiler
streams without printing successful requests to the terminal:

```sh
python3 test/all_sources/run.py --compiler-log /path/to/new/compiler.jsonl
```

The parent directory must exist; the log file must not exist. Each JSON line
records one finished child request, its exact arguments, exit code, and streams.
A timeout records the available partial streams and no exit code. The configured
30-second bound remains unchanged; any expired effective bound is recorded
separately. This direct owner command does not publish a local-gate receipt.
Normal runs remain quiet. The production request already enables phase progress:
typed-input capture now reports four fixed regions for declaration ordering,
declaration normalization, module/entry assembly, and named-record provenance.
These markers locate unfinished work; they do not measure its duration.
Declaration normalization still includes function-source provenance in its
original order. There are no per-node markers or source filtering.

The hook reuses only an exact duplicate R0/R1 owner. It does not let one focused
test stand in for another owner, a full shard, native/platform evidence, or the
hosted required check.

One July 30, 2026 diagnostic sample on the declared local worktree measured the
split project owners as follows. This is a before/after observation, not a
percentile budget:

| Operation | Wall time |
| --- | ---: |
| Cold `test:project-emitter` semantic owner | 434.73s |
| Exact hook receipt validation for that owner | 1.29s |
| Always-cold local native build-adapter owner | 58.28s |

The receipt removed only the immediate 434-second duplicate. The independent
native owner still compiled and executed three generated projects through the
raw manifest and CMake; Meson was unavailable locally and remains mandatory in
the hosted `test:build-adapters` job.

One August 27, 2026 macOS arm64 diagnostic sample found that the focused GC
runtime lane spent 33.26 of about 37 seconds in two independent, server-disabled
Haxe renders. All native builds and executions together took about 3.7 seconds.
Running the two isolated cold renders concurrently retained the byte-for-byte
determinism comparison and reduced the complete Clang lane to 20.30 seconds.
An isolated detached worktree containing only the scoped change repeated the
complete lane in 20.10 seconds.
The native-smoke parent therefore keeps its ordinary 30-second child timeout;
the measured result has about 9.7 seconds of local margin. A deterministic unit
test also requires both render jobs to overlap and preserves their result order.
These values are one before/after sample, not a cross-platform percentile claim.

On December 26, 2026 the same suite had grown to seven Haxe compiles and 70 commands.
It used about 42 seconds of processor time, and it exceeded the 30-second limit on a
busy computer although no single step was slow. All its Haxe compiles, C builds, and
test programs now share four workers, and the first failure in a fixed order is the
one that is reported. Eight runs in turns, at a system load of 26 to 59 on 12
processors, took 38 to 59 seconds before the change (49 on average) and 26 to 42
seconds after it (36 on average). The commands and their processor time did not
change, so a very busy computer can still exceed the limit. The seven compiles used
about 31 of the 42 seconds.

A second change on the same day reduced the seven Haxe compiles to two, because a small
fixture costs almost as much to compile as three. `CollectorFixtures` calls the three
collector fixtures one after the other, and the full run compiles it once in each
root-frame mode. The macro probe for generated root frames runs inside these same two
compiles. They are still separate, server-disabled processes, and their two probe reports
must still be byte-identical. Each fixture keeps its own counts and result line, so a
failure names it; a focused option such as `--leaf-getters-only` compiles one fixture
alone. The first compile leaves `hxc_gc_root_frames` out, so it also checks the default.
Eight runs in turns, at a system load of 45 to 107, took 37 to 44 seconds before this
change (39 on average) and 19 to 26 seconds after it (23 on average). The processor time
fell from about 49 to 24 seconds.

Joining programs can hide a lost proof: another fixture moves the moments of collection,
and a check that no collection reaches still prints its result. The interface fixture
therefore allocates at each check until the collector has run. After such a change,
remove the roots in the joined program again.

For an AI-agent loop, “focused owner passes” is the normal signal to continue
implementation. “R1 passes” is the normal signal to create the task commit.
R2 through R5 are independent hosted or qualification evidence: an agent
reports them as pending unless it has an actual completed workflow result. It
must not report an unrun remote lane as green, and it must not block its next
local edit merely to replay the same full matrix on the developer machine.

The complete local commands remain available for diagnosis:
`npm run test:toolchain:shard -- <name>` runs one hosted-equivalent shard,
`npm run test:toolchain:parallel` runs all five with bounded workers, and
`npm run test:toolchain` is the canonical serial reference. These are explicit
tools, not automatic per-commit work.

The Caxecraft launcher keeps its normal Haxe-to-C limit at 120 seconds. On a
loaded developer host, one correctness-only run can declare a larger local
limit, up to 600 seconds, with `--haxe-timeout-seconds`. A command that only
prepares the game, `--build-only` or `--compile-only`, can declare up to 3600
seconds, because nobody waits for its window. This option does not
change a test or continuous-integration budget, and a pass with it is not
performance evidence. It only lets a developer distinguish a slow successful
compile from a semantic failure while the recorded bottleneck is repaired.

This ring model separates two different questions:

- **portable Haxe semantics:** did ordinary Haxe source compile through haxe.c,
  build as C, and execute with the expected behavior?
- **native/metal correctness:** did the low-level target-facing path (the
  generated C and its direct native boundaries), runtime slices, strict C11
  compilers, optimizations, and sanitizers satisfy their independent contracts?

One axis cannot borrow a pass from the other. Eval is a reference result, not a
haxe.c runtime pass; a warning-clean C snapshot is not proof that the program
executed; and a native C adapter test does not prove broad ordinary-Haxe
compatibility.

## Current evidence and qualification gaps

The exact production baseline is Haxe `5.0.0-preview.1` at official source
revision `2c1e544e0a2c7524ef4c8e103f1b0580362ea538`. The older Haxe 4.3.7
taxonomy in the cross-repository review is useful precedent only; it is not
this target's qualification baseline.

The statuses below describe the current checkout, not the intended 1.0
destination:

| Area | Evidence status | Current result |
| --- | --- | --- |
| Compiler and target baseline | **Observed** | `.haxerc`, `toolchain-lock.json`, bootstrap tests, and ADR 0007 pin the exact Haxe preview, Reflaxe revision, target identity, and release artifact hashes. |
| Official Haxe source inventory | **Observed locally; not repository-owned** | The exact commit object available in the neighboring Haxe checkout contains 69 `unitstd` specifications, 1,167 general issue files, and 8 `hxcpp_issues` files. A neighboring checkout is convenient review evidence, not a reproducible project input. |
| Active official test inventory | **Unknown / unimplemented** | No haxe.c-owned adapter records which Haxe 5 tests and assertions remain active under the C target's defines. File counts do not count as passes. |
| Official-suite adapter self-test | **Unknown / unimplemented** | There is no deliberate failing official-harness case proving that compile, C-build, assertion, crash, timeout, and empty-test failures all propagate. |
| Official Haxe smoke | **Unknown / unimplemented** | No published top-level + `unitstd` + issue subset currently travels through custom-target compilation, strict C build, and target-runtime execution as one official-source lane. |
| Repository-owned portable semantics | **Observed, bounded** | Focused generated-Haxe differential suites and `test:hello` compile and execute the currently admitted language/runtime slices. They do not imply the complete applicable official suite. |
| Native/metal evidence | **Observed, bounded** | GCC/Clang strict C11, O0/O2, sanitizer, C/C++ consumer, runtime-policy, and platform lanes exist for their named fixtures and profiles. |
| Package-installed consumer path | **Observed for a staged development package; release path incomplete** | Bootstrap tests copy the reviewed package surface into a temporary consumer and compile from another working directory. A published release artifact and release-install qualification remain future evidence. |
| Local feedback-loop budgets | **Inferred from limited samples** | Focused and bounded-smoke responsibilities are implemented, but the stated percentile budgets are not yet backed by enough comparable samples to become hard gates. |
| Compatibility claim | **Observed as intentionally bounded** | The repository remains M0/developer-preview evidence. It does not claim “Haxe compatible,” the complete official `tests/unit` contract, full standard-library parity, or production readiness. |

Beads issue `haxe_c-6k7` owns the official Haxe test integration and parity
dashboard. Its first honest increment is baseline/source provenance, complete
active inventory, harness self-test, and a tiny real official-source
compile → strict-C-build → runtime smoke. Until those artifacts exist, the
planner reports `readiness-only-not-a-pass`; expected failures remain
nonpassing and visible rather than being converted into exclusions.

### Stock Haxe macro string processing

The largest backend modules use ordinary string concatenation for diagnostic
text and semantic keys. The pinned Haxe compiler reparses each braced
interpolation expression at its source offset. Repeating that work in a large
module adds substantial startup cost before application lowering begins.

The startup repair in `CBodyLowering`, `CBodyEmitter`, and `HxcIRValidator`
uses the expression trees produced by stock `MacroStringTools.formatString`.
Complex operands retain explicit grouping. A structural round-trip check
compares each node and its ordered children; printed text alone cannot prove
that conditional or arithmetic grouping survived. The conversion also checks
that a deliberately misgrouped conditional produces a different tree.

The normal [symbol-registry](../test/symbol_registry/run.py),
[HxcIR](../test/hxc_ir/run.py), and
[bootstrap/package](../test/bootstrap/run.py) checks pass with this source form.
They preserve exact snapshots, negative diagnostics, compiler registration,
and server isolation.

The combined repair also skips unused Reflaxe callback preparation, shares the
existing streaming SHA-256 implementation with source provenance, and avoids
repeated conversions of exact compiler positions. On September 12, 2026, the
unchanged all-sources lane passed each 30-second phase at normal priority; the
complete lane took 13.6 seconds. Runtime-content generation passed its
60-second Haxe limit, Eval/native assertions, and sanitizers; the complete lane,
including native checks, took 69.4 seconds. The ordinary game then compiled
within its 120-second Haxe limit and initialized the desktop display. Its
generated project retained the preceding build's content identity.

These are bounded acceptance runs, not stable timing medians. Earlier
background-priority diagnostics remain correctness evidence and must not be
used to claim that normal-priority budgets failed. Task `haxe_c-w26f` owns the
repair and its integration evidence. No compiler pin or timeout was changed.

On December 26, 2026, `haxe_c-wlap.15` converted the braced inserts that were
left, in all files under `src`. For each such insert the pinned Haxe reads
padding up to the place of the insert, so its cost grows with the text before
it: 10 strings in the largest file cost almost as much as 169 in a small one.
One cold build of the small program
`test/constructor_lowering/fixtures/early_exit` on macOS, two or three runs per
step that differ by less than one percent:

| Step | Instructions |
| --- | ---: |
| before | 33.2 billion |
| 10 strings in `CBodyLowering` | 30.5 billion |
| 85 strings in `CBodyControlFlow` | 27.5 billion |
| 169 strings in `HxcIRDumper` | 24.6 billion |
| 63 strings in `CBodyDispatch` | 21.7 billion |
| 69 strings in `CProjectEmitter` | 20.0 billion |
| 50 strings in `CBodyAggregate` | 18.9 billion |
| 16 strings in `HxcIRValidator` | 17.8 billion |
| 593 strings in the other 73 files | 12.1 billion |

The saving is a fixed amount for each cold build: it is large for a small
program and small for the whole game. Inserts without braces, such as `$name`,
cost nothing measurable: converting 559 strings with them in `CBodyLowering`
changed nothing. `test/governance/test_eval_cost_rules.py` refuses new braced
inserts in `src`.

## Baseline and trigger

Governance run
[29696206056](https://github.com/fullofcaffeine/reflaxe.c/actions/runs/29696206056)
was cancelled by the old 30-minute `pinned-toolchain` timeout while it was still
making progress. The log established this sequence:

- the serial toolchain suites before the Caxecraft tail took about 19 minutes
  45 seconds;
- full Caxecraft QA took about 6 minutes 35 seconds;
- `snapshots:check` then regenerated the centrally registered suites and had
  run for another 3 minutes 42 seconds when GitHub stopped the job;
- every completed toolchain suite and all 11 independent platform, native,
  formatting, provenance, and security jobs had passed.

This was neither a compiler hang nor a reason to remove a gate. It exposed two
separate problems: unrelated suites were serialized on one runner, and the
central snapshot check repeated render work already performed by owning suites.

### First hosted result

The first post-partition Governance run,
[29698408759](https://github.com/fullofcaffeine/reflaxe.c/actions/runs/29698408759),
passed all 17 jobs in 8 minutes 7 seconds from creation through the aggregate
result. It is one cold hosted sample, not yet a `p95` baseline:

| Job | Duration |
| --- | ---: |
| `lowering-objects` | 4m48s |
| `caxecraft` | 6m14s |
| `contracts` | 6m35s |
| `snapshots` | 7m17s |
| `lowering-semantics` | 7m59s |
| `pinned-toolchain` aggregate | 3s |

The required result arrived more than 22 minutes earlier than the old
cancellation point while retaining every gate. The slowest current shard is
`lowering-semantics`, with the span suite as its previously measured long pole;
at this stage, snapshot de-duplication remained a compute-efficiency task even
though snapshot rendering was no longer serialized behind Caxecraft.

### Snapshot de-duplication hosted result

Governance run
[29702208826](https://github.com/fullofcaffeine/reflaxe.c/actions/runs/29702208826)
passed all 16 jobs in 8 minutes 25 seconds after the integrated cold snapshot
shard was replaced by the focused-owner catalog proof. Its uploaded timing
records provide the comparable after-sample:

| Shard | Command wall time | Longest command |
| --- | ---: | --- |
| `contracts` | 6m32s | `project-emitter`, 2m32s |
| `lowering-objects` | 6m11s | `constructor-lowering`, 1m04s |
| `lowering-semantics` | 7m42s | `span-lowering`, 4m50s |
| `caxecraft` | 6m41s | full Caxecraft QA, 6m40s |

The catalog proof took 0.614s. The independent
[cold snapshot audit](https://github.com/fullofcaffeine/reflaxe.c/actions/runs/29702208854)
also passed, re-rendering all 30 suites in 7m14s. The change therefore removed
roughly seven minutes of known duplicate rendering from the required workflow
without pretending that the independent cold work became free. Aggregate wall
time remains controlled by `lowering-semantics`; ordinary hosted variation made
this run 18 seconds longer than the first post-partition sample despite doing
substantially less total work. Beads issue `haxe_c-xge.26` owns the measured
span-runner bottleneck.

## Current lane topology

`npm run test:toolchain` remains the canonical, serial, cold reference command.
Its exact sequence is still guarded because it is useful for release-style
local reproduction and for detecting order/state leakage.

GitHub Actions partitions that same sequence into five isolated shards:

| Shard | Responsibility | Why it may run concurrently |
| --- | --- | --- |
| `contracts` | pins, Beads plan, diagnostics, activation, typed boundaries, C import, AST/plans, project emission, runtime feature planning, threads, and `Dynamic` | separate hosted runner, checkout, process tree, and temporary roots |
| `runtime` | Arrays, maps, Strings, Bytes, the collector, runtime stress, dates, output, hello, HxcIR, primitive and stdlib contracts | the same isolation as `contracts`; each suite owns its temporary roots and server ports |
| `lowering-objects` | bodies, atomics, exceptions, functions, aggregates, classes, and constructors | no filesystem or process state is shared with another shard |
| `lowering-semantics` | dispatch, enums, and generics; then evaluation order, initialization, arithmetic, differential corpus, typed object and enum maps, `Vector` and `List`, spans, and project layouts; then the Caxecraft asset manifest and SHA-256 content-digest checks | native/compiler-server work remains serial inside this shard but isolated from the others |
| `caxecraft` | the target-neutral CAXEMAP model, fixed-tick CaxeFlow, and bounded editor command/history/test-play contracts; separate locale/cold/warm-server codec determinism; complete split/package/unity, oracle, native, optimized, and sanitizer showcase lane; then the snapshot ownership catalog | its long end-to-end proof receives its own resource budget; the fast model/rule/editor checks, repeated codec, and catalog checks stay separately visible |

### Where each Caxecraft test script runs

Most Caxecraft `test:` scripts run inside the `caxecraft` shard. This table
covers the six that did not, and says where each one now runs or why it is
local-only (`haxe_c-wlap.23`):

| Script | Where it runs | Reason |
| --- | --- | --- |
| `test:caxecraft-assets` | end of the `lowering-semantics` shard | Offline Python check; it took about 4 seconds on a loaded local host. The full domain run validates the asset pack but not the runtime atlas bindings, so it needs its own step. |
| `test:caxecraft-sha256` | end of the `lowering-semantics` shard | Checks the content-digest worker (`haxe.crypto.Sha256` in native C and the streaming worker on Eval) against Python `hashlib`. Nothing else runs it. |
| `test:caxecraft-domain` | covered by `test:caxecraft-domain:full` in the `caxecraft` shard | The quick form is a local shortcut. The full form runs every phase that the quick form runs. |
| `test:caxecraft-playable` | covered by `test:caxecraft-domain:full` in the `caxecraft` shard | Its snapshot-validation phase compiles the playable app the same way as `play.py --check-snapshots` and compares it with `examples/caxecraft/expected/playable`. The cold snapshot audit renders the same files again, but only when its watched paths change and once a week. |
| `test:caxecraft-adventure-journey` | covered by the `pilots` part of the Raylib headless job | That part (GCC and Clang) plays the same pilot on the software renderer, in a build that also carries the terrain observer. |
| `test:caxecraft-campaign-graphical` | local only for now | It needs its own Raylib pilot build, and its hosted cost has not been measured yet. To keep this change narrow, adding it is deferred to `haxe_c-wlap.30`; the likely home is the `pilots` part, which took about 10 to 14 of its 30 minutes of job time in Governance runs [48422304790](https://github.com/fullofcaffeine/reflaxe.c/actions/runs/48422304790) and [48397021263](https://github.com/fullofcaffeine/reflaxe.c/actions/runs/48397021263). |

The two new steps sit in `lowering-semantics` only because of time. In
Governance runs [48422304790](https://github.com/fullofcaffeine/reflaxe.c/actions/runs/48422304790) and
[48397021263](https://github.com/fullofcaffeine/reflaxe.c/actions/runs/48397021263), that shard's hosted job took
about 5m45s, setup included, while the `caxecraft` job took about 25m of its
30. The next hosted run must confirm that both shards stay inside their
budgets.

### Balance between `contracts` and `runtime`

Until 2026-12-23, one `contracts` shard ran both rows. In Governance run
[51430930539](https://github.com/fullofcaffeine/reflaxe.c/actions/runs/51430930539),
GitHub cancelled it at the 30-minute limit after 38 of its 42 suites had passed.
No test had failed. The six slowest suites were `array-runtime` (4m33s),
`dynamic-lowering` (2m52s), `project-emitter` (2m47s), `incremental-backend`
(2m11s), `string-runtime` (2m02s), and `string-map` (1m52s).

The shard is now split after `dynamic-lowering` (`haxe_c-5sd.12`). The order of
the complete sequence is the same, and no suite was removed. From that run, the
expected job times are about 15 minutes for `contracts` and about 17 minutes for
`runtime`. These are estimates until a hosted run with the new split confirms
them. `haxe_c-5sd.4` owns the work to make the Array suite itself faster.

### Balance between the two lowering shards

A shard that reaches the 30-minute job limit is cancelled, so its result is
lost even when no test failed. That happened to `lowering-objects` in Governance
run [51107315234](https://github.com/fullofcaffeine/reflaxe.c/actions/runs/51107315234)
on 2026-12-22 (`haxe_c-33dw`). In the same run, `lowering-semantics` took under
7 minutes. The time per suite changes with the speed of the hosted runner:

| Suite | Run [51055188582](https://github.com/fullofcaffeine/reflaxe.c/actions/runs/51055188582) | Run 51107315234, slow runner |
| --- | ---: | ---: |
| `constructor-lowering` | 12m17s | 13m58s |
| `enum-lowering` | 3m21s | 3m51s |
| `aggregate-lowering` | 2m17s | 2m36s |
| `generic-specialization` | 2m22s | cancelled |
| `virtual-dispatch` | 0m51s | 0m58s |

The dispatch, enum, and generic suites now run at the start of
`lowering-semantics`. The order of the complete sequence is the same, and no
suite was removed. From the slow run, the expected job times are about 23
minutes for `lowering-objects` and about 15 minutes for `lowering-semantics`.
These are estimates until a hosted run with the new split confirms them.

`constructor-lowering` is still more than half of its shard. `haxe_c-hqti` owns
the work to make that suite faster.

Project-emission semantics and native build consumption have different
authorities. `test:project-emitter` proves deterministic artifacts, ownership,
negative diagnostics, compiler-server parity, and the production failure
boundary without invoking a native compiler. The independent
`test:build-adapters:local` command generates only the three consumer projects
and executes each native consumer available on the workstation. The stricter
hosted `test:build-adapters` owner requires raw-manifest, CMake, and Meson
execution and runs once per required compiler family. Keeping these owners
separate avoids repeating the several-minute semantic matrix inside each
native build job without dropping either proof.

The matrix uses `fail-fast: false`, so one failure does not erase evidence from
the other shards. A small `pinned-toolchain` aggregate job runs with `always()`
and fails unless the entire matrix succeeds. This retains one stable,
fail-closed status for branch protection while exposing the slow or failing
shard directly.

The Raylib headless workflow runs each compiler (Linux GCC and Clang) as two
parallel jobs, called parts, and each part has its own 30-minute limit. Both
parts first build the pinned Raylib and RayguiHx; that takes under a minute.
The `renderer-comparison` part runs "Compare Caxecraft renderer variants". This
step builds the chunk-cache and immediate-baseline renderers as timing builds
and as interval observer builds, and each observer build runs the static
terrain coverage proof. "Observe measured terrain runtime entries" repeats the
chunk-cache observer build with the same flags, so it runs only when the
comparison did not pass. The `pilots` part runs the sanitized `move-jump-edit`
pilot and uploads its report. Then it runs "Require portal rendering in the
reloadable journey", a different pilot with its own observer build and coverage
proof. Every job that is not cancelled keeps the published C and the small
coverage receipts, which time each extraction command. The complete coverage
evidence (every preprocessed file and syntax tree) is uploaded only after a
failure. Issue `haxe_c-wlap.22` owns bringing every part under its 30-minute
limit.

Run 48295848718 on `123bf410` (hosted ubuntu-latest, 4 vCPUs) shows where an
observer build's coverage time goes. A Caxecraft translation unit preprocesses
to about 1.3 MB of C and a 57 MB Clang syntax tree (JSON) on average. On the
Clang lane, extracting 188 units with 4 workers took about 153 s and the
single-process call-graph proof about 121 s. Summed over units, the Python
work inside each extraction (about 345 s) outweighed Clang's own syntax-tree
pass (about 162 s). On the GCC lane the same Python work summed to 2,084 s,
extraction took 592 s and the proof 264 s. Profiling a real unit pointed at
the pure-Python tokenizer, about 0.15 s per pass over 1.3 MB on a developer
machine: GCC's glibc headers carry allocator and format attributes, each of
their certificates rescanned the whole preprocessed input, and the two Float128
checks each rescanned the parser input. Extraction now tokenizes each whole
input once and shares the tokens between those checks. The proof's per-unit
work (re-verifying the evidence and loading each syntax tree) now also runs
in coverage workers; the main process receives each unit's function bodies,
merges them and walks the graph. Runners vary too: on the previous run's runner the same Haxe compile
took 81 s instead of 113 s, so compare phases within one run.

Run 48321642529 on `e1e8f1a4` measured those two changes, before the split
into parts. On the Clang lane, extraction took about 82 s instead of 153 s
and the proof about 39 s instead of 121 s. The Python work summed over units
fell from about 345 s to 155 s. On the GCC lane, extraction took about 160 s
instead of 592 s and the proof about 84 s instead of 264 s. The Python work
fell from 2,084 s to about 390 s. The whole Clang job then passed in
26 min 48 s. The GCC job needed about 4 minutes for setup and the sanitized
pilot and about 25 minutes for the comparison, so the journey reached the
30-minute limit. That is why each compiler now runs two parts. On that runner
the same steps add up to about 26 minutes (GCC) and 19 minutes (Clang) for the
comparison part. The GCC pilots part needs about 13 minutes; its journey time
is an estimate from the observer builds' phases. The tightest limit is now the
journey step's own 10-minute limit, not a job limit. On Clang the journey took
about 342 s, close to the chunk-cache observer build (337 s). The same GCC
observer build took 513 s, so the GCC journey probably needs about 9 minutes.
The GCC comparison part leaves about 4 minutes. GCC's coverage Python work is
the largest remaining cost that only GCC has, and it is part of both times.

That extra work is spread over every unit, not a few outliers: in the unit
receipts of that run, the median unit spent 1.98 s in Python work on GCC and
0.80 s on Clang. To show which step causes this, each unit receipt now also
splits its Python work into named steps (`inProcessSeconds`): input hashing,
diagnostic-neutral text, parser input, output decoding, the three Float128
steps (scan, origins and certificate), and the diagnostic certificate. The
coverage log prints their sums in a line that contains "terrain coverage
in-process work summed over units". Time that no step names, such as writing
evidence files, is reported as `other`. Several steps share one tokenization of
the same input, so the first step to need it also pays for it. Compare a step
across lanes with that in mind.

The game kept growing, and in run 52009979345 the GCC comparison reached the
30-minute limit on a slow machine. Issue `haxe_c-wlap.67` owns the repair. In
run 51955377752, the last one that passed before it, the comparison took
1,652 s on GCC. Each observer build used about 290 s for extraction and proof.

Reusing results between the two renderers looks attractive but does not work.
They give `TerrainRenderer` different fields, its struct is in a header that
`program.h` includes, and 202 of the 219 C files include `program.h`. Those
files therefore have different C text in each variant and must be checked twice.

The repeated work was inside each variant instead:

- An extraction worker loaded and certified a syntax tree. A second worker then
  hashed, loaded and certified the same tree again for the call-graph proof.
  The extraction worker now also builds the file's part of the call graph, as
  the step `call-graph`. The "call-graph proof" time now covers only the merge
  and the walk. A file whose part cannot be built still gets the complete
  second pass, which reports the reason.
- The Float128 scan built a second token list only to find a few names, and each
  attribute certificate walked every token. The scan now keeps no list, and
  the certificates use a binary search.

Because the proof no longer reads the stored files again, one check moved. A
file that changes after its extraction is now found by the evidence check. It
compares every stored file with its recorded hash after the proof, before any
success is recorded, and again after the pilots.

Each syntax tree is now stored as `ast.json.gz`. Stored as plain JSON, the
trees of one variant came to about 12.5 GB, and one process hashed all of them
at the end of coverage, after the pilots, and in the final comparison. The
fastest gzip level made 16 sampled trees about 14 times smaller. The receipt
records the hash and size of the original bytes, which the certificates
describe, and the hash of the compressed file, which the later checks compare.
The extraction reads its file back once, and a file that does not unpack to
exactly the recorded size and hash fails. Use `gunzip -c` to read a tree. This
work is the step `ast-storage`.

Other steps print their time too, in lines that end with "took N s": the native
object checks, the evidence checks, the seven pilot runs, the handwritten C
reference, and the final evidence check of each build. Before this, about 250 s
of each comparison had no line of its own.

[`scripts/ci/run_toolchain_shard.py`](../scripts/ci/run_toolchain_shard.py)
owns the partition. Before any shard runs, it proves that concatenating the
five shard lists exactly reproduces the canonical `test:toolchain` sequence,
with no missing, duplicated, unknown, or reordered command. Adding a canonical
gate therefore fails CI until it is assigned exactly once.

Useful commands are:

```sh
# Validate the partition without running the suites.
npm run test:toolchain-shards

# Run one focused shard locally; each command inside it remains serial.
npm run test:toolchain:shard -- contracts

# Do not stop at the first failure; name every failed command at the end.
npm run test:toolchain:shard -- contracts --keep-going

# Run every isolation-approved shard with a resource-aware 1-4 workers.
npm run test:toolchain:parallel

# Override automatic selection and retain timing JSON.
npm run test:toolchain:parallel -- --jobs 4 --timing-dir /tmp/hxc-timings

# Reuse only exact, unexpired passing shards from an interrupted local run.
npm run test:toolchain:parallel -- --resume

# Also schedule native smoke inside the same global worker budget.
npm run test:toolchain:parallel -- --resume --with-native

# Run the canonical exhaustive reference lane.
npm run test:toolchain
```

## Snapshot de-duplication contract

The normal exhaustive lane does not run a second compiler render merely to
rediscover bytes that its focused suites just checked. Its final
`snapshots:catalog` step proves all of the following without invoking a
snapshot generator:

- the catalog and executable generator registry contain the same 30 suite IDs;
- every managed suite is a declared snapshot suite with existing, disjoint,
  normalized expected roots and declared formats;
- its catalog runner argument array exactly matches one, and only one,
  `package.json` focused script;
- that focused owner occurs exactly once in the canonical `test:toolchain`
  sequence; and
- the integrated sequence ends with the catalog check and contains no cold
  `snapshots:check` replay.

The focused runner remains responsible for generating and exactly comparing
its bytes while also executing its semantic, negative, native, differential,
or server-reuse evidence. A missing owner, duplicate owner, unregistered
generator, overlapping ownership root, absent expected root, or canonical
coverage drift fails before the integrated gate can pass.

`npm run snapshots:check` remains the independent cold authority. It renders
all 30 generators from scratch, compares every managed artifact, reports
semantic diffs, and never updates implicitly. The
[`Cold snapshot audit`](../.github/workflows/snapshot-audit.yml) runs this full
path when the registry or a focused runner changes, weekly, and on explicit
dispatch. Ordinary compiler changes continue to use the exact focused owners
without paying for a second render. Snapshot updates remain a targeted,
reviewed local transaction followed by the focused owner suite.

An unusually expensive suite may declare a `snapshotValidationRunner` for the
post-update step. This does not replace its ordinary suite runner or full CI
lane. It is allowed only because the central updater has already rendered the
generator twice, compared those renders, and written the transaction. The
focused post-update command must still regenerate and compare the new snapshot
and run the suite's edit-time semantic/native checks. Caxecraft uses this split
so a snapshot update does not immediately repeat its full cold/warm,
locale/order, O0/O2, and sanitizer matrix; that exhaustive matrix remains the
cataloged runner and hosted authority.

## Parallelization safety rule

Parallelize at an isolation boundary, not merely because commands look
independent.

Safe by default:

- separate GitHub jobs or separately provisioned workspaces;
- pure read-only policy checks;
- native compiler/platform matrix entries with distinct build roots;
- content-addressed work whose complete inputs and outputs are validated.

Serial until explicitly redesigned:

- warm Haxe compiler-server lifecycle and request-leakage tests;
- stale generated-file ownership and mode-switch tests sharing an output root;
- tests using a fixed port, singleton process service, or shared mutable cache;
- measurements intended to observe contention or sequential state;
- snapshot updates, which are an intentional reviewed write transaction.

The five current shards now have an executable local isolation declaration.
Their mutable outputs use suite-owned temporary roots, compiler servers bind
ephemeral loopback ports, and repository inputs are read-only. Warm-server,
stale-output, and mode-switch sequences remain serial inside their shard.

A free port is not yet an owned port. Two suites can pick the same port before
either server starts. The second server then stops, and its suite would send its
requests to the first one. When that server ends during a request, Haxe reports
exit code 0 with missing output. `scripts/test/haxe_server.py` prevents this: each
runner asks the server for a random token that only its own servers have, and
fails with a clear message when another server answers. The test is
`test/governance/test_haxe_server.py`.

### Resource contention and timeout interpretation

Every bounded Haxe-focused runner starts its command in a separate operating-system process group. The runner stops that complete group when its timeout expires.
POSIX hosts use a new session. Windows hosts use a new process group and `taskkill /T /F`.
This rule prevents a stopped Node or Lix wrapper from leaving its Haxe child active. Successful output, error output, and exit handling stay unchanged.
[`scripts/test/bounded_process.py`](../scripts/test/bounded_process.py) owns this behavior. Its governance fixture starts three process levels and checks repeated timeout cleanup.

The same module can run a build as several commands at once. `run_stages` takes
a list of stages, such as "compile all files" and then "link". One time limit
covers the complete build, so more files do not get more time. The focused
Haxe-to-C runner uses it for its strict and sanitized builds in the split and
package layouts. Each C file has its own compiler process with the same flags.
At most four run at once, and never more than the computer has CPUs.

If a file fails, the runner stops the files after it in the list. Files before
it were started earlier and may still end. The reported error is therefore
always the first broken file in list order, not the one that failed first on
the clock. Only the errors of that one file are shown. The earlier single
compiler command showed the errors of all broken files.
`test/governance/test_caxecraft_focused_build.py` checks this order, the flags of
each file, the single limit, and that no process stays behind.

On 2026-12-25 both builds compiled the same 87 files of the campaign-runtime
case on a busy 12-CPU Mac (load average 125 to 153), in the order old, new, new,
old. The sanitized build took 51 and 59 seconds before the change and 16 and 20
seconds after it. The CPU time stayed about the same: 28 before and 29 seconds
after. The machine code and the symbols were identical. This comparison does not
say how long the build takes on a hosted runner.

Cold custom-target lanes can also request lightweight haxe.c phase progress.
If one of these lanes times out, the same process owner reports the last active
compiler phase. If no marker arrived, it reports that the request remained in
the Haxe frontend or server startup. This progress stream is a diagnostic, not
a profiler or permission to increase the lane's deadline.

HxcIR construction reports its current coarse step: function preparation,
representation planning, function construction, program assembly, managed-root
planning, or null-check coalescing. When a bounded diagnostic isolates function
construction, add `-D reflaxe_c_phase_progress_functions` to one follow-up
request. The extra marker includes the stable semantic ID of the function being
built. Do not enable this per-function stream for normal builds. It produces more
output than the phase summary and does not replace a completed profile.

Process isolation protects correctness state; it does not reserve the machine.
A Haxe job in another checkout cannot legitimately change this repository's
generated bytes, source mappings, or test assertions when both suites honor
their isolated output roots, caches, ports, and compiler-server rules. It can
still compete for CPU time, memory, and disk I/O. The practical symptom is a
longer wall-clock time or a bounded timeout, not a different expected result.

When a local timeout occurs under unusual load:

1. retain the command, elapsed time, timeout, stderr, and available load/process
   evidence;
2. check for a semantic mismatch, crash, deadlock evidence, shared-path/port
   violation, or still-running CPU work;
3. retry the same command under representative load before calling it a
   compiler regression; and
4. do not raise the timeout merely to make the symptom disappear. Repeated
   isolated slowness needs phase timing, an owning Beads issue, and an
   optimization or justified containment change.

After that diagnosis, a correctness run may use the shared bounded slowdown
factor. Set `HXC_TEST_TIMEOUT_SCALE` to an integer from `1` through `30`. The
factor multiplies deadlines owned by `bounded_process.py`, but it never raises
one command's limit above 15 minutes. It does not remove process-tree cleanup
or change the checked-in defaults. For example:

```sh
HXC_TEST_TIMEOUT_SCALE=4 taskpolicy -b nice -n 10 npm run test:all-sources
```

Use the factor only to collect correctness evidence on a known busy host.
Malformed, fractional, non-positive, and larger values stop before the child
starts. Do not use scaled results as performance evidence. CI does not set the
factor. A successful local-gate receipt remains reusable without the factor
because the deadline changes only how long the runner waits, not its semantic
inputs or passing output. The pre-commit hook removes the factor from its own
environment and forwards it only to the reusable compiler owners and
`test:hello`. The governance suite receives the number under a second name,
`HXC_LOCAL_TIMEOUT_SCALE`. Only tests that start real native tools and call
`native_tool_timeout` use it; they print the limit that applies. Short
governance timeout fixtures therefore keep their ordinary deadlines. Game
builds also ignore the factor for their native compile and link commands.

Correctness evidence that completes under contention remains valid. A timeout
alone is inconclusive, and wall times collected on a saturated host are not
performance evidence. Hosted and local performance comparisons require the
same declared toolchain, inputs, concurrency, cache state, and a comparable
resource environment.

`test:toolchain:parallel` therefore runs shards concurrently but never runs the
commands inside one shard concurrently. Without an override, it compares the
one-minute system load with the logical CPU count:

- an idle host with at least eight logical CPUs, load at or below 0.50 per CPU,
  and four CPUs of measured headroom runs four isolated shards at once;
- a moderately occupied host with at least four logical CPUs, load at or below
  0.85 per CPU, and two CPUs of headroom runs two; and
- a saturated host runs one.

When the operating system cannot report load, the portable fallback uses two
workers on a host with at least four logical CPUs and one otherwise. Invalid or
non-finite load data takes the same conservative fallback. `--jobs` has priority
over `HXC_TEST_JOBS`; both accept only 1 through 4. The runner prints the choice
and reason before starting, so "automatic" never means hidden.

Each shard writes to an isolated temporary log. Completion progress is printed
at 30-second intervals, then full logs are replayed in canonical shard order so
interleaving cannot hide the first useful failure. All scheduled shards finish
to retain independent evidence even when one fails.

The explicit exhaustive local command can also queue native smoke in this same
worker pool. It does not start an unbounded fifth worker: five toolchain shards
plus native smoke are six pieces of work sharing the selected one, two, or
four workers. Native smoke starts as soon as a worker becomes free. This mode
is useful when reproducing hosted CI, but the commit hook never starts it
automatically.

Local commits now have three explicit routes:

1. A narrow fixture, target-library surface, or focused document runs its
   existing path-owned checks.
2. A known compiler semantic layer or Caxecraft change runs governance plus a
   fixed four-owner smoke set. The sentinels type-check all target-owned Haxe,
   validate HxcIR, compile and run the small Hello product, and verify snapshot
   ownership. Hello runs before governance, because it is short and quickly
   shows a native toolchain that does not respond. During implementation, contributors still run the relevant
   focused owner—such as body lowering, runtime planning, spans, or
   Caxecraft—before the change reaches the hook.
3. An unknown compiler subdirectory or cross-cutting test/CI input runs
   governance plus those same conservative base sentinels. “Fail closed” means
   the route cannot silently select no evidence; it does not mean making every
   local commit replay the whole repository.

This separates quick local defect detection from complete merge evidence.
Every pull request, nightly run, and release still runs the complete cold
matrix on hosted machines; developers can run the same proof explicitly with
`npm run test:toolchain:parallel -- --with-native`. The local route answers the
smaller question “does the repository still type-check, validate HxcIR, build a
small native product, and retain valid snapshot ownership?” Focused task tests
answer whether the changed subsystem preserved its direct contract. CI answers
the larger cross-repository question. A local commit never launches the
complete matrix automatically.
[`select_pre_commit_route.py`](../scripts/ci/select_pre_commit_route.py) keeps
classifications and owner order explicit, deduplicated, fail-closed, and
unit-tested. Its `--owners` output lists the relevant focused owners for task
work; pre-commit deliberately uses `--smoke-owners`.

An established root compiler module must be named explicitly before it can use
the affected route. `CPhaseTiming.hx` is one such reviewed module; a new
unrecognized root file or subdirectory takes the same conservative four-owner
smoke route.
Changes to specialization provenance select the generic-specialization owner.
The established direct-C interop layer and `c.Ref` select the C-import owner;
the reviewed Raygui generator, lock, raw binding, and typed surface select the
Raygui binding owner. This keeps a foreign-function change from falling into
the exhaustive route merely because its compiler code lives under `interop/`,
while still proving the exact ABI and generated-binding contracts it can
affect.
Changing only Caxecraft's compiler-profile consumer does not select the full
game-domain suite: the governance tests own its timing schema and parser,
whereas actual game source and content still select the Caxecraft owner.
The consumer's exact parser test travels on that same affected route. All files
under `scripts/ci/`, `scripts/test/`, `scripts/hooks/`, and `test/governance/`
take the conservative route, including newly added files. This prevents new
test infrastructure from silently receiving only the focused route before it
has a more specific owner.

The change was prompted by an interrupted local commit that had spent more
than 55 minutes in the one-worker exhaustive route under heavy host contention
and had not completed. That saturated duration is diagnostic evidence, not an
authoritative performance baseline. On the same exact staged tree, the new
affected route passed governance and eight selected owners in 464.47 seconds
(7 minutes 44 seconds; 339.03 seconds user CPU and 22.40 seconds system CPU).
The starting one-minute load was 5.73 on 12 logical CPUs. This single observed
run is below the initial eight-minute target, but one run cannot establish a
p95; publish repeated uncontended measurements before claiming that budget has
been achieved.

The complete canonical partition and native-smoke queue remain explicit local
commands and required hosted-CI jobs. They do not run from pre-commit. This
keeps a one-line compiler fix from blocking the next edit for hours while the
CI machine independently verifies all compiler families, layouts, sanitizers,
platforms, and integrated products.

### Safe explicit local resume

Developers may opt into `npm run test:toolchain:parallel -- --resume
--with-native` when they deliberately run the complete local matrix. A retry
after one failed or timed-out shard then does not discard the other successes.
Pre-commit never starts this command. A reusable record is not a general test
cache. It is a local, ignored receipt saying one exact shard passed one exact
set of inputs, and it expires after 24 hours.

The receipt key includes:

- the staged Git execution state plus unstaged tracked changes and relevant
  untracked files under compiler, runtime, test, script, specification, and
  example roots;
- catalog-owned `expected` output bytes only for the shard whose focused suite
  compares those bytes. Other shards still hash the expected-file path and mode,
  so adding, deleting, renaming, or replacing an output with a symlink
  invalidates the shared state, while a reviewed content-only snapshot
  correction does not discard unrelated Caxecraft or compiler-shard evidence;
- the complete canonical command sequence, five-shard registry, command bodies,
  and isolation declarations;
- the reviewed Haxe/Reflaxe, npm, and Raylib lock files;
- the shard runner and pre-commit-hook bytes;
- hashes of the resolved Haxe, Node, Python, native compiler, build-tool, shell,
  JSON, and Git identities; and
- one-way hashes of every inherited environment value, covering native
  compilers, SDKs, include/library paths, Python/Node options, locales,
  timezones, and package resolution without writing their values to a receipt.

Only the scheduling override and Caxecraft's internally replaced timing-output
path are excluded because neither changes what a shard proves. Missing,
malformed, failed, future-dated, expired, symlinked, or mismatched receipts
cause execution. The runner recomputes the input identity after the run and
refuses to write reusable evidence if the checkout or environment changed while
tests were active.

There is one narrower, fail-closed retry. If a prior shard receipt validates
against its own key and lifetime, every ordinary input is unchanged, the
snapshot-owner inventory is unchanged, and the only differing fields are the
content digests of existing catalog-owned `expected` outputs, the runner invokes
only those outputs' focused package-script owners. A successful focused rerun
then seals a new full-shard receipt: the unchanged commands are justified by the
old receipt, and the changed owners by the new run. The new receipt records that
`snapshot-refresh` basis, the prior evidence key, and the executed script IDs so
the combined proof is inspectable instead of looking like a fresh full run. A
fixture edit, compiler
edit, expected-file addition/deletion/rename/mode change, catalog edit, tool
change, environment change, corrupt receipt, or unknown owner always falls back
to the complete shard.

Receipts live under ignored `.cache/toolchain-shards/`. Logs still appear in
canonical order, and timing summaries distinguish `executedShards` from
`reusedShards`. `snapshotOnlyReruns` names each focused owner backed partly by
prior evidence; a historical duration is never presented as current work.
The task-list-copy guard, formatting, local-path and whitespace checks, staged secret
scanning, governance, and the native smoke lane remain outside this mechanism
and run on every applicable hook invocation. GitHub runs `--run <shard>` in a
clean job without `--resume`, so local evidence can never replace hosted CI.

The staged tree is part of every receipt identity, so the passive Beads export
must also be deterministic. `npm run beads:export` resolves the exact reviewed
Beads client before export and replaces `.beads/issues.jsonl` only after a
successful complete write. The commit hook no longer writes that file. An incompatible client therefore cannot make valid compiler
receipts appear stale by rewriting the export. The version and clone-recovery
rules are explained in [Beads toolchain and shared database](beads-toolchain.md).

## Budgets and observability

The first objective is a `p95` under 20 minutes for the aggregate required
GitHub check and under 2 minutes for an ordinary focused local gate. These are
initial objectives, not evidence-backed hard budgets yet. Record at least three
cold hosted runs before turning them into regression thresholds.

Every toolchain shard emits a machine-readable timing record conforming to
[`toolchain-timing.schema.json`](specs/toolchain-timing.schema.json), with schema
version, shard, ordered package-script IDs, outcome, exit code, command wall
time, and total wall time. GitHub uploads one record per shard even when a
suite fails. Local parallel runs can preserve the same records plus an ordered
aggregate with `--timing-dir`. Reports deliberately contain no timestamp,
checkout path, or log text. Do not compare developer laptop wall time directly
with hosted CI, and do not label a change a performance improvement without a
comparable before and after sample.

The Caxecraft shard starts with focused, isolated contracts for localization,
content, bounded voxel water, aquatic movement and breath, inventory, actors,
private level resolution, atomic content generations, and deterministic pilot
input before the broader scenario, editor, and full generated-C lanes. These commands
make a local gameplay regression cheap to reproduce; the later full lane remains
the integrated authority and is not replaced by them. Water and aquatics use
the shared focused Haxe-to-C runner: their Haxe probes own behavior while the
host only coordinates Eval, native C, exact trace parity, and sanitizers. These
focused lanes run their shared Haxe rules under Eval and generated C, then
perform one strict native build plus an AddressSanitizer/UndefinedBehaviorSanitizer
run when the selected compiler can provide them.

`npm run test:caxecraft-content-generation` is the focused ownership proof. It
builds fresh sessions, injects rejection before every named construction stage,
performs repeated successful owner swaps, rejects stale publication, compares
Eval/native semantic traces, and runs the native result under sanitizers. It
does not launch Raylib or repeat the full playable compile.

Complete runtime-package publication keeps diagnosis and vertical evidence
separate without compiling the large graph twice. The focused
`test:caxecraft-runtime-content-publication` Eval owner first observed 2.27
seconds; the final cold-process and immediate repeated measurements were 1.08
and 0.80 seconds for malformed-load invariance, exact candidate replacement,
retired-alias retention, and old/duplicate rejection. The existing
`test:caxecraft-runtime-content-generation` command is
the sole Haxe-to-C/native/sanitizer tracer. Eval loads two real package
candidates. Native loads the real package once, rebuilds a distinct
generation-2 level/session from the verified immutable facts, and publishes it;
repeated filesystem reads, hashes, and JSON decoding are not publication
evidence. A proposed second native case timed out at 60 and 90 seconds while
unrelated work held roughly 700–900 percent host CPU, so the duplicate case and
its proposed timeout exception were removed. This is an evidence-efficiency
improvement, not a semantic compiler shortcut.

The first campaign capability adds one distinct vertical owner rather than
expanding that startup tracer. `test:caxecraft-campaign-runtime` reads a closed
campaign manifest and a second real CAXEMAP, challenges schema/path/receipt
failures, then publishes the second generation through `ActiveContent`. Its
schema mutations come from a manually authored minimal document, while real
package checks derive paths, byte lengths, and hashes from the current manifest.
It deliberately does not pin shipped coordinates, actor/item counts,
dialogue/objective counts, or the absence of future CaxeFlow content. The
focused Eval command first completed in about 0.27 seconds. Two complete
Eval/native/sanitizer samples took about 63 and 59 seconds on a host carrying
unrelated work. There is no before/after speedup claim because no campaign lane
existed before this change; the initial native red run stopped after 20.7
seconds at the missing indexed-Array update lowering. Existing runtime-content
and full Caxecraft owners remain unchanged, while affected selection maps
campaign-specific paths to this one additional semantic owner.

The graphical campaign claim has its own system owner:
`test:caxecraft-campaign-graphical`. It compiles the real Raylib application,
loads the staged manifest and Western Falls at runtime, triggers the one
unambiguous typed edge, and validates generation 3 plus one publication through
framebuffer telemetry. It also retains a 1280x720 review frame that visibly
labels `western-falls`. The broader title-to-Adventure journey now pairs a
third water-render batch with water-texture colors that persist through many
consecutive rows anywhere in the gameplay viewport; a generation counter beside the former flat placeholder is
no longer enough, while moving the falls horizontally remains a content-only
edit. The focused Haxe campaign probe instead owns valid runtime loading,
receipts, and cross-target semantic agreement so designers can reshape the
level without rewriting Haxe expectations. The explicit cold/no-native-cache sample built all 116
native objects, linked, and ran both graphical repetitions in 79.44 seconds.
The immediate warm sample reused generated C, all 116 objects, and the link
after 684.4 ms of reuse validation and finished in 18.53 seconds overall. The
command runs the same five-frame pilot twice and requires identical semantic
reports and screenshot bytes. This is
distinct system evidence, so it does not replace the headless schema/failure
owner, sanitizers, or any platform lane, and no speedup claim is inferred from
the new lane.

Issue `haxe_c-xge.20.4.3.7.5` then profiled this exact HXML instead of inferring
its cost from the smaller runtime-free or larger playable workloads. The first
two samples below are contention diagnostics, not representative p50 or p95
claims; the first concise-report sample began under higher one-minute load. The
final sample is the required cold representative-host confirmation. The
complete compiler plan still contained 7,520 runtime requirements, 506 HxcIR
functions, and 25,914 validated names in every run.

| Cold runtime-content generation | Full symbol audit, contended | Concise report, contended | Concise report, representative |
| --- | ---: | ---: | ---: |
| Host load, start → end | 13.990 → 10.726 | 16.821 → 22.083 | 5.729 → 5.879 |
| Haxe-to-generated-C wall | 59.036s | 48.067s | 41.512s |
| Profiled target-request CPU | 47.457s | 34.917s | 30.029s |
| Symbol-report serialization CPU | 18.122s | 0.207s | 0.191s |
| Typed-body lowering CPU | 4.640s | 6.012s | 4.936s |
| Generated project bytes | 49,495,895 | 13,186,260 | 13,186,260 |

The retained change uses `hxc_symbol_report=summary` only in this publication
tracer. The compiler still finalizes and validates the full symbol table; the
concise report keeps exact symbol and collision counts plus every collision
record. The focused project-emitter owner independently renders both forms and
requires every generated C artifact and every unrelated sidecar to remain
byte-identical; only `hxc.symbols.json` and the manifest containing its digest
may differ. Full per-symbol evidence remains in the required symbol-registry and
project-emitter gates. The runtime report stays full because this tracer checks
individual feature-root reasons.

The exact `npm run test:caxecraft-runtime-content-generation` command then
passed without changing its 60-second frontend or 20-second native/sanitizer
bounds and retained the exact Eval/native envelope
`0,2,132089,3528,-1715484850,18389`. The earlier reusable strict native and
AddressSanitizer/UndefinedBehaviorSanitizer observers completed in 7.26 and
2.98 seconds. The representative cold frontend completed in 41.512 seconds,
leaving 18.488 seconds, or 30.8 percent, of the unchanged frontend budget. This
single diagnostic confirmation establishes margin for the task; it is not a
latency distribution. A formatted Linux playable snapshot render took 84.62
seconds and validated all 54 registered artifacts; that is product-call-graph
evidence, not a new latency baseline.

The successful Caxecraft command embeds its own phase report, also described by
[`caxecraft-timing.schema.json`](specs/caxecraft-timing.schema.json). It keeps
asset checks, the Eval reference run, the first three backend renders, cold
determinism, warm compiler-server reuse, snapshot validation, and native
compile/run work separate. It also records the reviewed 12 Haxe requests. This
distinguishes time spent starting or asking the Haxe compiler from time spent
compiling and running generated C. The shard runner rejects a successful
Caxecraft result if a phase is absent, reordered, failed, or reports the wrong
request count, so the measurements cannot silently lose work.

### Local contention diagnostic

A clean four-worker run on 2026-07-19 completed the exact 38-command partition
in 7m25s of wall time while recording 24m28s of aggregate command work. This is
a developer-machine contention diagnostic, not a hosted baseline:

| Shard | Wall time | Longest command |
| --- | ---: | --- |
| `contracts` | 6m14s | `project-emitter`, 2m39s |
| `lowering-objects` | 5m49s | `constructor-lowering`, 1m04s |
| `lowering-semantics` | 7m25s | `span-lowering`, 4m45s |
| `caxecraft` | 5m01s | full Caxecraft QA, 5m00s |

The non-rendering snapshot catalog took 0.55s. The critical path is therefore
`span-lowering`, not snapshot ownership validation. A span is a temporary,
non-owning view of adjacent values, represented in C as an element pointer plus
an element count. The compiler feature turns typed fixed arrays, borrowed spans,
checked indexing, and direct iteration into allocation-free C. The readable
feature and safety contract is in [Fixed arrays and spans](span-lowering.md).

The first phase-instrumented run on 2026-07-20 deliberately forced four workers
while the same pre-run probe saw load 11.16 on 12 logical CPUs. It passed all
38 commands in 546,791ms, but it is the **contended** sample, not the clean
after-number: automatic selection correctly chose one worker for those host
conditions. Caxecraft was the 546,780ms critical path, split as follows:

| Caxecraft phase | Time | Haxe requests |
| --- | ---: | ---: |
| Eval reference | 745ms | 1 |
| first split/package/unity backend renders | 150,698ms | 3 |
| cold repeated/order/locale determinism | 206,013ms | 4 |
| warm compiler-server determinism | 173,932ms | 4 |
| snapshot validation | 7,817ms | 0 |
| native O0/O2/sanitizer compile and run | 6,178ms | 0 |

This tells us why the forced run was slow: Haxe render requests competing with
other local compiler jobs dominated; compiling and executing generated C did
not. The earlier runner did not record these inner phases, so this sample
establishes the local phase baseline rather than inventing a before split.

### Resource-adaptive runner hosted result

Clean Governance run
[29757235207](https://github.com/fullofcaffeine/reflaxe.c/actions/runs/29757235207)
passed every required job and its aggregate gate. Hosted jobs never read local
resume receipts. Their uploaded reports recorded the exact work below:

| Shard | Command wall time | Longest command |
| --- | ---: | --- |
| `contracts` | 7m05s | `project-emitter`, 2m34s |
| `lowering-objects` | 5m56s | `constructor-lowering`, 1m01s |
| `lowering-semantics` | 4m03s | `span-lowering`, 1m16s |
| `caxecraft` | 13m03s | full Caxecraft QA, 13m02s |

The Caxecraft phase report accounts for all 12 Haxe requests:

| Caxecraft phase | Time | Haxe requests |
| --- | ---: | ---: |
| asset contracts | 101ms | 0 |
| Eval reference | 985ms | 1 |
| first split/package/unity backend renders | 202,155ms | 3 |
| cold repeated/order/locale determinism | 269,783ms | 4 |
| warm compiler-server determinism | 266,312ms | 4 |
| snapshot validation | 11,808ms | 0 |
| native O0/O2/sanitizer compile and run | 30,652ms | 0 |

This sample is slower than the earlier 6m41s hosted Caxecraft result, so it is
not evidence that an individual phase became faster. It is evidence that the
new instrumentation retains the complete QA workload and identifies its cost:
the repeated Haxe backend and determinism requests consumed about 12m18s,
whereas snapshot validation and native C work together consumed about 42s.
The overall required workflow still finished in about 13m26s, below the initial
20-minute objective. More cold hosted samples are required before treating
normal runner variation as a regression or setting a percentile budget.

### Caxecraft compilation-server experiment

The Caxecraft runner now has one owned way to start the exact pinned native
Haxe server on an ephemeral loopback address. HaxeShim resolves HXML and scoped
libraries first; the native Haxe 5 client and server then communicate without
HaxeShim's multi-version proxy argument. Focused tests prove that interruption
still terminates the process, a stalled termination is killed, and neither a
global Haxe 4 executable nor a non-loopback listener is used.

The server was not promoted into the normal edit gate because measurement did
not show a benefit. One local sequential sample began at load 9.66 on 12 logical
CPUs and became more contended while other repository compilers were active:

| Render | Cold process | One shared server |
| --- | ---: | ---: |
| split | 47.265s | 57.004s |
| package | 50.615s | 65.183s |
| unity | 49.147s | 64.226s |
| three-layout total | 147.026s | 186.413s |

Every normal artifact and HxcIR dump matched byte-for-byte. The shared-server
side was 26.8% slower in this **contended single sample**, which is diagnostic
evidence rather than a percentile or stable regression number. A second probe
kept the split layout and output directory identical for three consecutive
requests. At starting load 18.32, they took 52.759s, 52.933s, and 56.853s. That
flat result agrees with the hosted full-lane sample above, where four cold and
four warm requests took 269.783s and 266.312s respectively.

The result has a useful architectural meaning. Haxe's server can retain parsed
and typed modules, but it does not skip Reflaxe.C's per-request whole-program
lowering, validation, project planning, or output transaction. Different
`hxc_project_layout` defines also create distinct compiler cache contexts. The
current end-to-end cost is therefore not fixed by keeping the Haxe executable
alive. The normal Caxecraft gate stays cold, while the exhaustive lane retains
warm requests to prove deterministic output and absence of state leakage. The
next optimization must add phase timing around typing and target compilation,
then reduce demonstrated repeated target work without caching mutable
`CompilationContext` state or weakening stale-file ownership checks.

The focused [Haxe compilation-server audit](research/haxe-server-audit.md)
checks that conclusion against the pinned Haxe 5 implementation and the
long-lived server owners in Reflaxe.Elixir and hxhx/Reflaxe.OCaml. It defines
the accepted automatic/off/explicit-attach modes, compatibility identity,
process ownership, retry behavior, cache boundary, and parity matrix for
`haxe_c-5sd.8.2`. Immutable generated-project publication is implemented as
the first half of that task. The interactive launcher now also implements the
owned automatic/off/explicit-attach modes. The exhaustive Caxecraft lane
remains the independent cold/server byte-parity owner.

### Caxecraft unchanged-build launch path

Beads issue `haxe_c-5sd.8.1` implements the first user-visible incremental
milestone without caching typed Haxe or compiler state. After one successful
interactive build, `play.py` writes an ignored, schema-versioned state record
beside that build variant. On the next request it performs these checks in
order:

1. hash every reviewed Haxe, nested HXML, compiler, Reflaxe, runtime, binding,
   build-script, output-license, native-include, executable asset, pinned Haxe,
   and standard-library input;
2. compare the requested configuration, selected native tools, flags, and
   environment with the request that produced the executable;
3. re-hash the exact Raylib/Raygui headers and libraries used by that native
   build; and
4. re-hash the complete generated project, staged executable assets, and linked
   executable; and
5. republish the current runtime content files before launch.

The staged map, pack, and UI catalog are intentionally not compiler/build
inputs: the executable parses them after startup, so changing any one must
preserve the code hit. Restaging still copies the exact repository bytes
through the existing fail-closed owned-directory check and writes an exact
SHA-256 receipt. Caxecraft's production Haxe source no longer contains generated
pack or UI mirrors, so those runtime bytes are the only product authority.

Only an exact code/configuration match launches the existing executable. A missing, malformed,
partial, or corrupt record is a visible miss. The ordinary build then runs and
publishes replacement state only after Haxe-to-C generation, native compilation
and linking, content staging, and a second input snapshot all succeed. If an
input changes during the build, publication fails; an old executable is never
reported as the result of the new request.

The creator-facing `--content-feedback` mode is stricter than the ordinary
launcher. It performs the same complete build-state verification, stages the
current map/campaign/pack/UI bytes, and then either validates those bytes
through the shortest launch pilot, opens the existing desktop game, or runs one
selected Piloscript journey once. A miss stops with “rebuild deliberately”;
this path cannot enter Haxe, haxe.c, a C compiler, an archiver, or a linker.
Formal system evidence keeps the ordinary two-run deterministic pilot command.
The one-run content command is for rapid creation, not a replacement release
gate.

On the 2026-08-03 macOS development host, one cold launch-smoke qualification
with 118 native object misses took 92.15 seconds. After the final launcher
refactor, requalification with all 118 objects and the link already cached took
79.28 seconds; this is setup evidence, not a speedup comparison because the
inputs and cache state differ. Two reuse-only current-byte validation samples
took 8.58 and 8.39 seconds before that refactor, and the final shared-validator
sample took 8.59 seconds. The stronger one-run Adventure feedback sample,
including its title, campaign-selection, entry, and destination frame checks,
took 17.01 seconds; its immediately preceding ordinary requalification took
69.80 seconds with generated-C planning, cached native objects/link, and two
determinism runs. Every reuse-only sample reported the verified executable hit
and current-content restage, and none entered a compiler or linker path.

The default interactive fast path is deliberately separate from correctness
evidence. `--no-build-cache` rebuilds while retaining the developer's normal
Haxe-server policy. `--cold` (or `HAXE_NO_SERVER=1`) bypasses reuse and starts a
fresh Haxe process. `--haxe-server off` alone only selects how a needed compile
runs; it does not force one. Pilots, snapshots, sanitizers, and
compile/build-only modes do not turn an old interactive executable into passing
test evidence.

### Caxecraft finished-compile receipt

Beads issue `haxe_c-wlap.48` keeps a finished Haxe-to-C compile usable when the
complete build record does not match. Before this change, `--compile-only` left
no record of its inputs, so the next play repeated the compile.

Each finished compile, also one from `--compile-only`, writes
`hxc-play-generation-inputs.json` beside its immutable `generated/` folder. The
receipt names the generation and holds the exact request that produced it: the
Haxe arguments, the Haxe environment, and a hash of every file that can change
the C. It is part of the existing generation, not a second cache.

After a miss on the complete record, play, pilots, and `--build-only` compare
the receipt with the current request:

| Change since the compile | Haxe | Native build |
| --- | --- | --- |
| nothing, after `--compile-only` | not run | run |
| C compiler, optimization level, launcher script, `package.json`, native include | not run | run or checked |
| game source, compiler, runtime, license policy, Haxe argument, pinned Haxe | run | run |
| damaged generated file, pointer, or receipt | run | run |

The key leaves out a file only when it cannot reach the generated C. Launcher
scripts and the pilot catalog act through Haxe arguments, which the receipt
stores as values, and through checks that run again on each reused project.
`package.json` selects the Haxe shim, whose bytes are in the key. The Raylib and
Raygui tools run after the C exists.

One traced cold compile on macOS checked the list. The trace recorded each file
that the pinned Haxe process opened, and every repository and Haxe library file
was in the key. `test_every_compiler_file_reader_has_a_reviewed_input` helps to
keep the list complete. It is a text search over the compiler, `std`, vendored
Reflaxe, and game files with macros. It finds the ordinary spellings of a file,
process, or environment read and counts the file reads of each module. It does
not prove completeness: a read through a new kind of helper can escape it. A new
way to read outside Haxe still needs a review of the key.

Haxe also searches the folder in which it runs, `examples/caxecraft`, after its
class paths. A `.hx` file there is therefore in the key, except below `test` and
`tools`, which no package path names. A `.haxerc` in that folder stops the
build. The launcher removes `SCOPE_DIR` from the environment of Haxe, because
that variable could select the libraries of another checkout.

A receipt is not written when the origin is uncertain:

- the content of an input changed during the compile;
- an input was written, replaced, added, or removed during the compile, also
  when its content is the same again. The launcher compares inode and change
  times in memory for this check, and it stops the Haxe server of this worktree;
- the compile used a borrowed server (`--haxe-server attach`);
- the receipt could not be stored, for example on a full disk.

The first three cases also leave no complete build record. The finished C stays
usable for that command, and the next command compiles again.

After the input boundary was finalized, the end-to-end hit hashed 3,067 input
files, 239 reusable outputs, and nine external native inputs in 635.0ms; the
complete `npm run caxecraft:play` process reached launch preparation in 1.09s.
Twenty additional direct-run hits had p50 349.0ms, observed p95 858.6ms, and
maximum 901.7ms. During that sample the Mac's load average rose to 27.32 on 12
logical CPUs because unrelated compiler and operating-system work was active,
so these are conservative contention diagnostics rather than the parent's
authoritative unsaturated baseline. They do demonstrate the intended structural
result: an unchanged launch performs zero Haxe requests, zero C compilations,
and zero links. After runtime map authority landed, one observed hit including
current-content restaging reached launch preparation in 378.4ms and a later
final-state check reached it in 646.8ms on the same development checkout.
The generated-level removal gate then changed the authored map text, observed
a different runtime content hash, and still reached launch preparation after
662.2ms of validation and 1.35s for the complete command. That request started
no Haxe process, C compiler, or linker. The local shell had no usable desktop
display, so Raylib rejected window creation after the content had loaded; this
sample proves the build/content boundary and startup path, not graphical play.
These are diagnostic samples, not a percentile claim.

### Shared Caxecraft compiles

Beads issue `haxe_c-wlap.49` lets several worktrees of one user share finished
compiles. After a compile with a receipt, the launcher copies the generation and
its receipt to one folder of the user. When the local generation does not match,
play, pilots, and `--build-only` look there for the exact request before they
run Haxe. A return to earlier source is therefore also found.

- **Place.** `~/Library/Caches` on macOS, `$XDG_CACHE_HOME` or `~/.cache` on
  Linux, `%LOCALAPPDATA%` on Windows, each with `haxe.c/caxecraft-compiles-v1`.
  `CAXECRAFT_SHARED_COMPILES` names another absolute folder or `off`. A folder
  in a Git repository, or one that other users can read, is refused.
- **Deletion.** The launcher deletes only real folders with the exact names that
  it gives them, and it never follows a link to them. Other files in the store
  stay. If a folder of the store is a link, the store is not used.
- **Trust.** The store is only a copy, and you can delete it at any time. The
  launcher copies an entry into the worktree, then checks its receipt and the
  hash of every file there. A damaged entry is a miss with a reason, and the
  next compile replaces it. It uses copies and not hard links, because a hard
  link would let an edit in one worktree change the C of another.
- **Several processes.** One lock covers each copy and removal. A new entry
  appears with one rename. A killed writer or a full disk leaves no entry. After
  30 seconds of waiting, the store counts as a miss.
- **Size.** At most 1 GiB, about 43 interactive projects. The entries that were
  unused for the longest time go first.
- **Cold evidence.** `--cold`, `--no-build-cache`, `--compile-only`, and
  `--benchmark-renderer` still compile. `HAXE_NO_SERVER=1` also forces a compile,
  except with `--build-only`: that command can use a finished compile, also one
  from the store. When `CI` is set, the store is neither read nor written.

Two separate macOS compiles of equal source, in two worktrees, gave 462 equal
files without a worktree path. If equal inputs ever give different C, the
launcher removes the entry and says so. A project that names its worktree or
output folder, or C that names the home folder, is not stored either. This check
finds only the plain spelling of a path, not an escaped or encoded one.

Two worktrees that compile the same source at the same time still compile twice.
Different pilots need different Haxe arguments, so they do not share a compile.

### Caxecraft immutable generated projects

Changed Haxe builds no longer write into the previously selected `generated/`
directory. The launcher holds one operating-system lock for the selected build
variant, gives haxe.c a unique directory under `transactions/`, and runs the
normal complete generated-project validation there. Only a valid, non-empty
project can move into `generations/<content-sha256>/`.

The hexadecimal directory name is the digest of every generated path and byte,
not a timestamp or random build ID. Repeating exactly the same output therefore
reuses one immutable generation. A small
`hxc-play-current-generation.json` record selects the active generation. It is
written to a temporary file and renamed atomically; it is deliberately not a
symlink because generated-output safety rejects symlink traversal.

This boundary matters for both correctness and speed:

- a compiler crash can leave only an unselected transaction, never a
  half-old/half-new selected C project;
- a crash after the generation rename but before the pointer rename leaves an
  complete but unselected generation;
- the previous pointer remains usable until the new complete pointer is
  published;
- native object caching can safely key an object to immutable source and header
  bytes instead of copying or trusting a mutable tree.

The variant lock currently covers the full one-shot build, so two launchers
cannot overwrite the generated project, executable, or publication state out
of order. Focused fault tests own transaction, pointer, corruption, duplicate
generation, and sequence behavior. Beads `haxe_c-5sd.8.3` owns the next
performance step: compiler depfiles, content-addressed objects, and a link
cache. Until that lands, a changed Haxe build still recompiles every generated
C translation unit.

The depfile-backed native layer is now implemented by Beads
`haxe_c-5sd.8.3`. Every generated source compiles with a GCC/Clang dependency
file. A cached object is accepted only when all of these still match:

- direct generated-C bytes;
- C compiler executable, version, target, flags, and relevant include
  environment;
- the ordered include-root path inventory, which detects a newly added
  shadowing header;
- every generated, Raylib, Raygui, and system header named by the compiler's
  dependency closure; and
- the cached object bytes and schema-versioned metadata themselves.

The fast base-key index is only a hint. Final object entries are immutable and
content-addressed by the complete dependency record. A missing/corrupt index,
dependency record, object, or link becomes a miss. Corrupt entries move to a
quarantine directory before replacement; a failed compiler or linker process
publishes no reusable result.

Independent source files compile through a bounded pool: half the detected
logical CPUs, capped at four by default. `--native-jobs` changes that bound;
logs and object order remain tied to the manifest's canonical source order.
The link cache separately keys the ordered objects, compiler/link arguments,
and exact Raylib/Raygui library bytes. A link-only change can therefore reuse
all objects. Use `--native-cache off` for the uncached authority; it follows
the same depfile-aware plan in private temporary directories.

On the current Mac, the first real 82-translation-unit split build took 6.28
seconds with four workers. The second build reported 82 object hits and one
link hit in 2.62 seconds. An uncached rebuild took 6.94 seconds and produced
the same executable SHA-256,
`b8afb9bf0f4b62bd34bfbca2e84ae8f66635e96aeadf2a9e671e33e61057921d`.
These are observed integration samples, not an unsaturated benchmark. The
important structural result is exact: a normal cache hit launches zero C
compiler or linker processes. The remaining changed-Haxe path is still
dominated by haxe.c's roughly 26-second request-local backend, which is the
next optimization owner rather than a reason to weaken dependency checks.

### Caxecraft owned Haxe server

On a changed build, normal interactive development uses one loopback-only Haxe
server owned by this worktree. A cookie records the exact Haxe process ID,
operating-system process-start identity, live executable identity, endpoint,
and compatibility digest.
That digest includes the canonical worktree, pinned Haxe compiler and standard
library, package/HXML inputs, haxe.c sources, and vendored Reflaxe sources.
Game source bytes are deliberately excluded from the server compatibility digest:
Haxe's own module cache observes and invalidates byte edits inside an existing
module, which is the work the server is meant to reuse. The relative `.hx`
module-path inventory is included without file contents. Adding, removing, or
renaming a module changes that inventory and replaces the exact owned server;
the pinned preview otherwise retained removed or newly shadowed modules in the
focused cold/warm catalog. Base HXML and classpath order remain compatibility
inputs for the same reason.

The launcher may stop or replace a process only when both its PID and
process-start and executable identities still match the cookie. A
malformed/stale cookie cannot authorize killing a process, and an explicitly
attached endpoint is never owned. Automatic mode retries one request only when
the failure is a server
transport failure; an ordinary source or compiler diagnostic is returned
without retry. Every target request still constructs a fresh
`CompilationContext` and reruns HxcIR, validation, CAST, and output planning.

Use the modes directly when diagnosing the loop:

```sh
# Default: reuse or start this worktree's exact pinned loopback server.
npm run caxecraft:play -- --haxe-server auto

# Independent fresh-process authority; --cold implies this mode too.
npm run caxecraft:play -- --haxe-server off --no-build-cache

# Borrow an operator-owned server; Caxecraft never stops it.
npm run caxecraft:play -- \
  --haxe-server attach \
  --haxe-server-endpoint 127.0.0.1:6123

# Stop only the exact auto-owned process recorded by this worktree.
npm run caxecraft:play -- --stop-haxe-server

# Rebuild every C object and link without publishing or accepting native cache entries.
npm run caxecraft:play -- --build-only --native-cache off
```

One real split playable sample on the current Mac took 35.28 seconds for the
first owned-server request, 26.05 seconds for the second request in the same
server, and 34.21 seconds through `--cold`. All three selected the same complete
generation digest
`e754f1333bfadd0052f6dd26e137177996e18190a83f9ed437901f1ec0123976`.
These are single observed integration samples, not an unsaturated benchmark.
They show that frontend reuse is real, but also that roughly 26 seconds remain
because haxe.c's request-local backend still runs. Native object reuse and
request-local backend deduplication therefore remain necessary.

### Hosted compile-time baseline workflow

The profilers above are only as trustworthy as the machine they run on, and
local samples on a busy laptop are not performance evidence. The
`Compile-time baseline` workflow (`.github/workflows/compile-baseline.yml`) is
configured to run them on GitHub-hosted Ubuntu and macOS runners:

- `npm run profile:caxecraft-compiler -- --workload <name> --runs 5` for the
  `runtime-free`, `runtime-level-loader`, `playable`, and `editor-shell`
  workloads, plus `runtime-level-loader-full-reports` on Ubuntu only: five
  cold compiler processes and five warm compile-server requests each;
- `npm run profile:caxecraft-incremental-edit -- --runs 5`: five independent
  sequences, each against its own fresh compile server, measuring a cold prime
  request, an unchanged warm request, and a warm request after one private
  `Vitals.hx` edit in the playable game;
- `npm run profile:caxecraft-compiler -- --eval-methods --workload playable
  --top 50` on Ubuntu only: one plain and one `-D times.eval` cold build that
  rank the interpreted Haxe methods (see "Interpreted method profile" below).

Each job also stores the measured commit, the runner's operating system,
image, CPU model, and CPU count, and the load before and after measuring,
beside the path-free profile JSON. The workflow is a measurement and is not a
required check. The repeated-build jobs raise the per-request ceiling to the
profiler's 600-second maximum only so that one slow sample cannot discard a
whole run; that ceiling is not a budget. The edit profiler keeps its fixed
360-second request bound.

Before a job measures, it waits until the runner is quiet enough
(`haxe_c-wlap.25`). In the first baseline run, every macOS job started to
measure one to two minutes after the runner booted, at a one-minute load of 39
to 122 on 3 to 5 CPUs. The profiler classed every one of those samples
"contended", so the run gave no usable macOS numbers. Now
`examples/caxecraft/host_load.py` reads the load every 15 seconds, for at most
15 minutes, until the load is at most half of the logical CPUs. That is the
same rule that the profilers use to classify a sample, and the module owns it
for both profilers. `runner.txt` records `settle_result` (`settled`,
`timed-out`, or `load-unavailable`), `settle_wait_seconds`,
`settle_threshold_load`, `settle_load_start`, and `settle_load_end`. A timeout
does not stop the job: the job measures anyway, and the profiler classifies
each sample as before. The wait cannot remove the load of the measured compile
itself. On a 3-CPU runner, that load, added to the load already on a macOS
runner, can be more than the threshold, so a settled wait does not by itself
make the samples representative. While it waits, the helper prints one
progress line on standard error for each reading, so the job log shows the
wait.

Runners with the same image and CPU count can use different processors. For
that reason, each profile records `host.cpuModel`, and `runner.txt` records
`cpu_model`. Both come from `examples/caxecraft/host_cpu.py`, which prints
`unknown` when the machine does not name its processor (`haxe_c-wlap.31`).
Compare two baseline numbers only when their CPU models match. If the models
differ, write both models beside the numbers. Two `unknown` values never count
as a match. Reports from before this change have no CPU model. They carry
`host.processor` instead (empty on Linux, a bare architecture such as `arm` on
macOS), where newer reports carry `host.cpuModel` under the same
`schemaVersion`.

To start it, dispatch it manually once the file is on the default branch, or
add the `compile-baseline` label to a pull request; remove and re-add the
label to measure again. Ordinary pushes never start it, and a new run never
cancels one that is still measuring.

To compare two commits, dispatch the workflow on the newer one and give the
older one as `compare_ref`:

```sh
gh workflow run compile-baseline.yml --ref <branch> -f compare_ref=<full-sha>
```

Then only the `same-runner-comparison` job runs. It builds the playable game
cold from both commits on one Ubuntu runner, twice in each of six alternating
rounds, so both commits use the same processor. The artifact
`compile-comparison-ubuntu-latest-playable` has one profile per round, named
`<round>-base.json` or `<round>-head.json`. The job does not judge the result.

Bounds of this measurement, compared with Beads issue `haxe_c-wlap.1`:

- The smallest program is the profiler's `runtime-free` workload
  (`caxecraft.qa.DomainProbe` with `hxc_runtime=none`), not the separate
  `hello` example. The compiler's phase timing works for any program, but only
  the Caxecraft profiler script drives repeated, verified requests today.
  `runtime-free` is much larger than `hello`, so it does not isolate the fixed
  cost of one compiler request.
- One-module edit timings cover the playable game only, because the edit
  profiler hard-codes that workload and its `Vitals.hx` edit.
- Native C compilation and linking are not part of these numbers. The Raylib
  desktop job in `governance.yml` builds and links the game natively, but no
  lane records native durations yet, so its step times are the only source.
  Choose the step with care: on macOS, the cold O0 step combines the Haxe
  compile with native work, while the O2 `--build-only` step is close to
  native-only.

#### Interpreted method profile

The phase tables show which compiler stage is slow. They do not show which
Haxe methods inside a stage use the time. haxe.c runs as macro code inside
the Haxe interpreter (Eval). When a build passes `-D times.eval`, Haxe times
every interpreted method and lists each method in its `--times` table, under
`macro > execution` (`haxe_c-wlap.3`).

To rank the methods of the playable game, run this command:

```bash
npm run profile:caxecraft-compiler -- --eval-methods --workload playable
```

The command runs one ordinary cold build, then one cold build with
`-D times.eval`. It fails if the two builds write different normal artifacts.
It prints the top 50 methods by self time and by call count. It also writes a
path-free JSON report to
`examples/caxecraft/_build/compiler-eval-methods-playable.json`. Use `--top`
to change the number of rows.

Both builds run without haxe.c's own phase timing
(`-D reflaxe_c_phase_timing`). That timing opens Haxe timer spans that close
inside a later method call, and Haxe then charges time to the wrong method.
The parser rejects a table where any method row has child rows. That catches
such spans whenever their rows reach Haxe's row cutoff; the real protection is
that this mode always builds with phase timing off.

Four facts matter when you read the table:

- **Self time** is the time spent in the method's own code. Eval pauses a
  method's timer while a method that it calls runs, so no time is counted
  twice.
- **Row names.** A method row reads `Class.method`. A closure reads
  `<calling method>.localFunctionN`: Haxe names it after the code that called
  it, and N numbers the closures of the function that defines it. So one
  closure appears once for each method that calls it, and one row can merge
  closures of several functions that share the same N. A macro call reads
  `Macro call: Class.method`. Macro-argument evaluation is named by the
  calling function's source file; the report shows it under the owner
  `entrypoint`, as a path relative to the repository when the file is inside
  it.
- **Unlisted methods.** Haxe prints a row only when its raw time is at least
  0.01 timer units. That is 10 ms on Linux and on Intel Macs. On Apple silicon
  Macs, the pinned binary prints raw Mach counter units, so there the cutoff
  is about 0.42 s, and most methods are not listed. The report gives the total
  time of the unlisted methods.
- **Overhead.** Every interpreted call starts and stops a timer, so the
  overhead grows with the number of calls, and the timer work is charged to
  the rows themselves. Cheap methods with very many calls, such as iterator
  `hasNext` and `next`, therefore rank higher than their real cost. The
  report gives the time of both builds, from one sample each, so each table
  states its own approximate overhead.

The `eval-methods` job of the `Compile-time baseline` workflow runs the command
for the playable game on an Ubuntu runner.

#### First hosted method table (2026-12-10)

Run [48501819801](https://github.com/fullofcaffeine/reflaxe.c/actions/runs/48501819801) measured integration commit `10cdb8c4` on
`ubuntu-latest` (image `ubuntu26 20261129.15.1`, CPU model
`INTEL(R) XEON(R) PLATINUM 8573C`, 4 logical CPUs, one-minute load 1.3 at the
start and 1.0 at the end, classified `representative`). Both builds wrote the
same 450 normal artifacts. The unprofiled cold build took 94.4 s and the
profiled one 146.9 s (ratio 1.56), over 134 million interpreted calls. Haxe
listed 891 methods; the unlisted ones together spent 4.0 s, 2.8% of the
142.0 s of Eval execution.

The ten methods with the most self time:

| Rank | Self time | Share of Eval execution | Calls | Method |
| ---: | ---: | ---: | ---: | --- |
| 1 | 17.19 s | 12.1% | 483,885 | `reflaxe.c._CContentDigest.EvalSha256.compress` |
| 2 | 2.06 s | 1.4% | 2,916 | `reflaxe.c.frontend.TypedFunctionSourceProvenance.canonicalTypedExpressionText` |
| 3 | 1.83 s | 1.3% | 149,854 | `reflaxe.c.interop.CImportRegistry.valueType` |
| 4 | 1.78 s | 1.3% | 6,895,869 | `reflaxe.c._CUtf8Order.CUtf8Order_Fields_.compare` |
| 5 | 1.71 s | 1.2% | 1,149,504 | `reflaxe.c.ir.HxcIRManagedRootPaths.append` |
| 6 | 1.64 s | 1.2% | 3,954,786 | `reflaxe.c.ast.CIdentifier.isIdentifierContinue` |
| 7 | 1.53 s | 1.1% | 46,854 | `reflaxe.c.lowering._CBodyControlFlow.CBodyControlFlowAnalysis.bitWordsToSet` |
| 8 | 1.38 s | 1.0% | 3,893,656 | `StringTools.startsWith` |
| 9 | 1.36 s | 1.0% | 148,740 | `haxe.io.Path.normalize` |
| 10 | 1.35 s | 0.9% | 96,498 | `reflaxe.c.naming.CSymbolRegistry.finalizeSymbols` |

What the table shows:

- **One method dominates.** The SHA-256 compression step that computes each
  generated file's content digest spent 17.2 s, eight times the next method.
  Profiler overhead cannot explain it: at the run's average of about 0.4 µs
  per call, its 483,885 calls add about 0.2 s. `haxe_c-wlap.26` owns making
  that digest cheap on Eval.
- **Below that, the cost is spread out.** No other method reaches 1.5%. The
  most-called methods are small helpers: UTF-8 string comparisons used for
  sorting (`CUtf8Order.compare`, `CPrimitiveHelperSelection.compareStrings`,
  `RuntimeFeatureRegistry.compareUtf8`, and the symbol-request comparisons,
  together about 16 million calls) and identifier character checks
  (`CIdentifier` and `CSymbolRegistry`, about 12 million calls). Their
  per-call profiler cost inflates their rows, so treat them as leads for
  fewer calls, not as measured savings.

The full ranked tables and the JSON report are in the run's
`compile-baseline-ubuntu-latest-eval-methods` artifact.

#### Where an unchanged warm request spends its time (2026-12-10)

The phase profile already attributes the whole of an unchanged warm request:
in run [48268738136](https://github.com/fullofcaffeine/reflaxe.c/actions/runs/48268738136), the 77 exclusive phases of the `playable` warm
median add up to 34.0 of its 34.2 s. The summary tables below show only the
largest phases, so the rest can look unmeasured; it is not. The largest warm
phases, as exclusive wall time and share of the warm median:

| Phase | Warm (s) | Share |
| --- | ---: | ---: |
| HxcIR validation | 3.68 | 10.7% |
| Typed input capture | 3.46 | 10.1% |
| HxcIR function preparation | 3.25 | 9.5% |
| HxcIR representation shared-body discovery | 2.84 | 8.3% |
| HxcIR function build | 2.47 | 7.2% |
| HxcIR representation managed discovery | 2.06 | 6.0% |
| Whole program analysis | 1.78 | 5.2% |
| C translation-unit printing | 1.67 | 4.9% |
| CAST body construction | 1.49 | 4.3% |
| Semantic lowering (remainder) | 1.35 | 3.9% |
| Body CAST emission | 1.15 | 3.4% |
| Runtime requirement reconciliation | 0.87 | 2.6% |

What this means for warm reuse:

- The whole-program semantic passes (validation, input capture, function
  preparation, shared-body and managed discovery, function build, and whole
  program analysis) take about 57% and run again even when nothing changed.
- Reusing unchanged translation units (`haxe_c-wlap.10`) can remove only what
  depends on one unit's text: printing, CAST body construction and emission,
  and part of runtime reconciliation, about 13 to 15% (4 to 5 s here).
- For a request that changes nothing, skipping the whole target pipeline
  (`haxe_c-wlap.11`) removes nearly all of it. A one-module edit needs the
  semantic passes themselves to reuse per-module results, which is a larger
  design.

A per-method profile of a warm request is not available with the pinned
Haxe 5.0.0-preview.1: on a compile server, `-D times.eval` reports method
rows only for the request that created the interpreter; later requests show a
single `macro` row (`haxe_c-wlap.35`).

#### First hosted baseline (2026-12-09)

Run
[48268738136](https://github.com/fullofcaffeine/reflaxe.c/actions/runs/48268738136)
measured integration commit `17c345be`. The reports' own `gitHead`,
`c20c7f3b`, is GitHub's temporary pull-request merge of that commit into
`main`; because `main` is already an ancestor of `17c345be`, both commits have
the same source tree. The table uses only the Ubuntu runners: `ubuntu-latest`
(image `ubuntu26 20261129.15.1`), x86_64, 4 logical CPUs, one-minute load 0.2
to 0.7 at the start and at most 1.3 at the end, and every sample was
classified `representative`. Each repeated-build row is five fresh compiler
processes (cold) and five requests to one primed compile server (warm), all
producing byte-identical normal artifacts. Times are wall-clock medians with
p95 in parentheses; CPU is the median request CPU time.

| Workload | Artifacts | Cold median (p95) | Cold CPU | Warm median (p95) | Warm CPU |
| --- | ---: | ---: | ---: | ---: | ---: |
| `runtime-free` | 33 | 5.8 s (5.9) | 2.4 s | 1.7 s (1.7) | 0.9 s |
| `runtime-level-loader` | 214 | 50.2 s (50.5) | 47.2 s | 15.9 s (16.1) | 15.3 s |
| `playable` | 448 | 68.3 s (69.4) | 64.0 s | 34.2 s (35.0) | 33.1 s |
| `editor-shell` | 449 | 81.6 s (83.7) | 75.9 s | 41.4 s (42.9) | 39.8 s |

Two later runs measured the same `playable` workload much more slowly. Run
[48386131808](https://github.com/fullofcaffeine/reflaxe.c/actions/runs/48386131808) on `8dc81ade` took 115.7 s cold,
and run [48462992562](https://github.com/fullofcaffeine/reflaxe.c/actions/runs/48462992562) on `6085b354` took
116.2 s cold. Their allocated bytes (about 244 GB), peak memory (about 3.1 GB),
and work counters match this run within 5 percent.

Every phase that took more than 0.5 s here took 41 to 90 percent longer in
those runs. Request CPU time grew by the same factor as wall time (64.0 s
against 108.5 s and 109.3 s), so the compiler did not wait for a free core.
Run 48386131808 used the same runner image as this run, while run
48462992562 used a newer image and produced 450 artifacts instead of 448.

The compiler did the same work, so a slower runner processor is the likely
cause. These three reports have no CPU model, so they cannot prove it. Do not
compare those two runs with this table.

The `runtime-level-loader` row was measured while that lane wrote the full
symbol and runtime reports. Since `haxe_c-wlap.24` it writes the concise
forms, so later runs of this workload measure a smaller project; compare them
with this row only with that change in mind. Since `haxe_c-wlap.26`, the
workflow also runs `runtime-level-loader-full-reports` on Ubuntu. It repeats
the loader's request with the full reports, so one baseline still measures
building and hashing large generated files, and it is the closer comparison
for this row (the program has grown since: one local run wrote 223 artifacts).

The one-module edit job ran five independent sequences, each against its own
fresh compile server. It adds two diagnostic reports and builds from a copied
source tree, so compare its rows with each other rather than with the table
above.

| Edit sequence (`playable`) | Median (p95) |
| --- | ---: |
| Cold prime request | 93.8 s (96.3) |
| Warm, unchanged | 50.2 s (51.7) |
| Warm, after one private `Vitals.hx` edit | 49.7 s (50.7) |

In all five sequences the edit changed one of 1,951 HxcIR functions
(`applyAttack`), one of 185 C translation units (`Vitals.c`), and two of 448
normal artifacts (`Vitals.c` and the manifest). The edited build still cost
as much as an unchanged warm build.

The macOS jobs ran too, but every one started one to two minutes after the
runner booted, at one-minute load 39 to 122 on 3 to 5 CPUs, and the profiler
classified all of them `contended`. Their numbers (for example `playable`
cold median 128.4 s) are not a baseline. The workflow now waits for the boot
load to settle before it measures (see "Hosted compile-time baseline
workflow" above). The rerun with that wait is described in "macOS contended
reference after the settle wait (2026-12-18)" below.

Native work is not in these numbers. In Governance run
[48268722638](https://github.com/fullofcaffeine/reflaxe.c/actions/runs/48268722638)
on the same commit, the Linux GCC Raylib desktop job's cold O0 step logged
the Haxe-to-C compile from 09:26:38 to 09:28:05 (about 87 s, including server
startup) and then compiled and linked all 185 native objects by 09:28:27
(about 21 s, with no cache hits). That is one sample read from log
timestamps, not a five-run measurement.

**Phase split.** Median exclusive wall time per phase, in seconds, for the
largest phases (Ubuntu; "exclusive" excludes time spent in nested phases):

| Phase | `runtime-level-loader` cold | `playable` cold | `playable` warm | `editor-shell` cold |
| --- | ---: | ---: | ---: | ---: |
| C generated-file construction | 23.71 | 10.83 | 0.10 | 12.42 |
| HxcIR typed-body lowering | 4.48 | 10.12 | 0.00 | 12.30 |
| HxcIR validation | 1.72 | 3.87 | 3.68 | 4.58 |
| HxcIR function build | 1.28 | 3.63 | 2.47 | 4.39 |
| Typed input capture | 1.20 | 3.52 | 3.46 | 4.31 |
| HxcIR function preparation | 1.30 | 3.31 | 3.25 | 3.82 |
| External process/frontend remainder | 2.94 | 3.12 | 0.69 | 3.82 |
| HxcIR representation shared-body discovery | 0.99 | 2.94 | 2.84 | 3.55 |
| Symbol draft construction | 0.98 | 2.38 | 0.00 | 2.69 |
| C translation-unit printing | 0.72 | 1.77 | 1.67 | 2.02 |
| Artifact JSON text serialization | 1.42 | 0.09 | 0.08 | 0.10 |
| Total | 50.34 | 68.07 | 34.00 | 81.78 |

**First bottleneck.** Warm and edit builds do not scale with the size of the
change. An unchanged warm `playable` request still spends about 33 of its 34
seconds in haxe.c's own phases, re-run on byte-identical input, and no single
phase dominates: validation 3.7 s, input capture 3.5 s, function preparation
3.3 s, shared-body discovery 2.8 s, function build 2.5 s, and many smaller
ones. A one-function edit costs the same. This is the developer feedback
loop's largest cost, and request-level reuse (`haxe_c-wlap.11`, skip the
target pipeline when nothing changed) and unit-level reuse (`haxe_c-wlap.10`)
own it.

For cold builds, C generated-file construction is the largest single phase,
and it is disproportionate in the level loader: 23.7 s of a 50.2 s build for
214 artifacts, against 10.8 s for the playable game's 448.

**Why the level loader's construction phase was large (`haxe_c-wlap.24`).**
The phase times only the `GeneratedFile` constructor. It encodes each artifact
as UTF-8 and computes the SHA-256 digest that the ownership manifest records.
On the Eval host that work grows with every byte, and the digest cache helps
only warm requests. So the phase follows the project's total bytes, not its
file count. The loader's focused lane did not select a concise report, so it
wrote the full audit forms of `hxc.symbols.json` (42,085,274 bytes) and
`hxc.runtime-plan.json` (4,735,400 bytes): 46.8 MB of its 56.0 MB project.
The playable and editor builds already select the concise symbol report. In
one local cold profile the symbol report alone took 51.2 s of the 74.5 s spent
in this phase; that host was contended, so read it as a proportion only.

The lane now selects `hxc_symbol_report=summary`, like the content-generation
tracer above. Unlike that tracer, it also selects `hxc_runtime_report=summary`:
it checks the selected runtime features, which the concise runtime report
keeps, and it requires no individual root reasons, which that report replaces
with counts. The tracer checks root reasons, so it keeps the full runtime
report. A governance test (`FocusedCaseReportDetailTests`) keeps both facts
true. Compiling the loader with the old and the new HXML gave byte-identical
generated C and headers. Only the two reports and the manifest that holds
their digests changed, and the project fell from 55,968,483 to 9,638,772
bytes.

The hosted Compile-time baseline rerun (run 48386131808 on `8dc81ade`,
`ubuntu-latest`, 4 CPUs, load 0.18 before and 1.08 after) confirms the gain.
The loader's cold build fell from 50.2 s to 36.3 s median (36.4 s p95), and
its "C generated-file construction" phase fell from 23.7 s to 5.1 s. The
same run on `macos-latest` measured a 51.8 s cold median while its load
average was 117 at the start, so it is not a representative macOS figure.
In Governance on the same commit, the whole lane (Eval, Haxe-to-C build,
native build, sanitizers, and runs) took 86.9 s, against 132.6 s on the
previous commit. Only the Linux caxecraft shard runs this lane in CI, so the
lane's Haxe-to-C limit is back at the default 60 seconds.

This change avoids the cost in one lane; it does not remove it. The full
reports stay the compiler default, so a build that keeps the default still
pays to construct them. `haxe_c-wlap.26` owns making cold construction of
large artifacts cheaper on Eval, and `haxe_c-wlap.27` owns a focused check of
the concise runtime report format, which this lane is the first to read.

#### macOS contended reference after the settle wait (2026-12-18)

This section records what hosted macOS runners measured after the settle
wait, and why the profiler still labels nearly all of those samples
`contended` (`haxe_c-wlap.25`). The rows below are contended evidence, not a
baseline. The rules in this document for contended samples still apply.

Terms used here:

- The **one-minute load average** is roughly the smoothed number of threads
  that run or wait for a CPU. Linux and macOS compute it differently, so
  compare each platform's readings only with its own threshold.
- The **highest load reading** of a sample is the higher of two readings, one
  at the start and one at the end of the sample. The profiler reads nothing
  in between.
- The **request** is the haxe.c part of one compile. It excludes Haxe start-up
  and typing. A sample's wall time includes them.
- **CPU share** is the request's CPU time divided by its wall time.
- **MAD** is the median absolute deviation: the typical distance of a sample
  from the median.

Run [50434651727](https://github.com/fullofcaffeine/reflaxe.c/actions/runs/50434651727)
measured commit `6a40e93c` on `macos-latest` runners with 3 CPUs, each
reporting `Apple M1 (Virtual)`. The `runtime-free` and `playable` jobs used
image `macos26 20261215.0569.1`. The `runtime-level-loader`, `editor-shell`,
and one-module edit jobs used `macos26 20261207.0551.1`. Each job first
waited for the boot load to settle. The jobs waited 241 to 452 s, and the
one-minute load fell from between 17.9 and 116.9 to between 1.2 and 1.4.

| Workload | Artifacts | Cold median (MAD) | Warm median (MAD) | Settle wait | CPU share, cold / warm | Highest load reading (row) | Contended samples |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| `runtime-free` | 33 | 4.6 s (0.4) | 2.1 s (0.1) | 452 s | 0.92 to 0.96 / 0.89 to 0.94 | 1.82 | 8 of 10 |
| `runtime-level-loader` | 223 | 27.6 s (1.8) | 17.6 s (0.5) | 346 s | 0.98 to 0.99 / 0.98 to 0.99 | 2.83 | 10 of 10 |
| `playable` | 450 | 79.2 s (7.1) | 65.2 s (12.2) | 241 s | 0.98 to 0.99 / 0.97 to 0.98 | 2.51 | 10 of 10 |
| `editor-shell` | 451 | 90.3 s (1.4) | 50.6 s (4.9) | 347 s | 0.98 to 0.99 / 0.97 to 0.98 | 3.00 | 10 of 10 |

Each row has five cold and five warm samples, so 38 of the 40 repeated-build
samples are `contended`. The two exceptions are `runtime-free` cold samples
whose highest reading was 1.38: a compile of about 6 s (its request about
1 s) barely moves a one-minute average, so short compiles can pass the rule. The one-module edit
job waited 421 s. Its five sequences gave a cold prime of 98.0 s (MAD 15.7),
an unchanged warm request of 76.9 s (MAD 16.0), and a one-module edit of
87.0 s (MAD 17.9), and all five are `contended`. During its last edited
request the load rose from 1.88 to 5.98, far more than one compile thread
adds, so other work also ran on that runner. The edit profiler records no
request CPU time, so the effect on these medians cannot be checked.

**Why the samples are `contended`.** The rule allows a highest reading of
half the logical CPUs, which is 1.5 on these runners. When the wait ended,
the load was 1.2 to 1.4, only 0.1 to 0.3 under the threshold, and still
falling from the boot load: the five-minute averages were 10.9 to 16.1. One
busy compile thread adds about 1.0, so any request long enough to move the
one-minute average crosses the threshold. The load reading cannot separate
the compile, the profiler that drives it, and other macOS work. Readings
above about 2.4 show that other work ran at times. For example, between two
`editor-shell` cold samples, with no request running, the load rose from
2.73 to 3.00. Ubuntu runners started at 0.70 to 0.84 on 4 CPUs (threshold
2.0) and needed no wait. During the compiles they read 0.81 to 1.14, so
their samples are `representative`.

**What the CPU share shows, and its limit.** In every sample of the three
large workloads, the request's CPU share was 0.97 to 0.99. Ubuntu samples of
the same run show 0.99 to 1.00. So the compile rarely waited for a free CPU inside
the virtual machine. That does not make the samples stable: identical work
took 40.0 to 95.3 s of CPU time across the `editor-shell` warm samples, and
50.8 to 83.2 s across the `playable` warm samples, against a 1 to 2 percent
spread on Ubuntu. The share cannot see a slower or shared physical
processor, because a virtual machine can count time that the host took away
as the thread's CPU time. The share also covers only the request, which is
84 to 98 percent of each large sample's wall time. The `runtime-free`
requests last only 0.8 to 1.4 s (whole samples 1.7 to 5.7 s). Their share is
0.89 to 0.96, and the run does not show what the rest of each request waited
for.

**Decision on classification** (reviewed in `haxe_c-wlap.25`). The load rule
stays as it is, and no threshold changes. The profiler's own label stands for
every macOS sample; there is no macOS-specific reclassification. These rows are `contended` evidence, not a baseline. Use them only to
notice a large macOS change, in a later run on the same image version with
the settle wait, and write the `contended` label beside any such comparison.
Never use them for a budget, a timeout, a cross-platform comparison, or a
performance claim. A rule that also uses the request's CPU share is a
proposal (`haxe_c-wlap.45`), not part of this rule. This run shows that the
share alone is not enough: samples with a share of 0.97 to 0.99 still varied
up to 2.4 times in CPU time.

Two observations for the speed work:

- The macOS `playable` warm samples rose from 53.0 to 90.1 s within one job,
  so this run cannot say how much a warm request saves on macOS.
- These numbers stop at generated C. The macOS Raylib desktop job in
  `governance.yml` adds native compilation and linking (`haxe_c-wlap.20`).

### One-module incremental-edit inventory

`npm run profile:caxecraft-incremental-edit` answers a narrower question than
the repeated-build profiler: after one ordinary Haxe implementation edit, what
actually changed at each layer? It runs five independent sequences by default.
Each sequence uses one temporary source copy, one stable output root, and one
owned Haxe server. The sequence is cold prime, unchanged warm baseline, edit
`Vitals.hx`, and changed warm request. Every comparison is content based;
Haxe's rebuilt-class report is frontend evidence rather than permission to
reuse a later artifact. The outer report rejects structurally different runs
instead of averaging them and records median, median absolute deviation, and
p95 for each request kind.

The first full-playable run produced this structural result:

| Layer | Changed | Reusable candidate evidence |
| --- | ---: | ---: |
| Caxecraft class declarations | 14 of 135 rebuilt | 121 frontend class representations reused |
| HxcIR functions | 1 of 531 changed | 530 function sections byte-identical |
| Replay-owned semantic functions | 1 of 509 rebuilt | 508 exact function payloads replayed |
| Normal generated artifacts | 2 of 229 changed | 227 exact artifact digests reused |
| Generated C translation units | 1 of 84 changed | 83 C source digests reused |
| Generated headers | 0 changed | complete header set byte-identical |

The changed normal artifacts were
`src/modules/caxecraft/domain/Vitals.c` and `hxc.manifest.json`. The ABI,
dispatch, initialization, runtime, specializations, standard-library, and
symbol reports all retained exact bytes. These counts describe this checked
edit, not a permanent project-size contract.

The run began under one-minute host load above 21, so its 36.34-second cold,
21.04-second unchanged-warm, and 19.52-second edited-warm durations are
contention diagnostics, not a budget result. More importantly, this profiler
stops after generated-project ownership. It lists one directly changed native
source candidate but deliberately claims no object or link hit:
`haxe_c-5sd.8.3` must prove that result using compiler depfiles and the complete
native toolchain key.

The inventory also exposed a cache-safety issue. Across cold and warm
requests, named anonymous-record fields can retain the same layout while their
reported source position switches between a typedef declaration and an
object-literal use. Four modules showed that position-only drift during the
edited request, and 14 showed it during the unchanged cold-to-warm comparison.
Normal generated artifacts stayed stable, but an optional HxcIR report changed.

The typed frontend now captures exact declaration offsets from a cold or
rebuilt typedef and retains only bounded, content-keyed plain data across Haxe
server requests. It reconstructs request-local positions for warm requests and
fails before HxcIR when exact source bytes, defines, type range, or field names
do not match. The `test:typed-ast` server matrix covers unchanged, implementation
and public-type edits, failure diagnostics, request order, restart, server-off,
and a second worktree. HxcIR and normal generated files must match a
fresh-process oracle byte for byte. This closes the position-drift prerequisite
without treating source-map emission itself as shipped; E8.T08 still owns that
later feature.

The post-fix full Caxecraft profile found no cold-to-warm HxcIR difference:
zero functions, zero modules, and neither non-function nor schema/dispatch
skeleton changed. The same implementation edit then changed exactly
`Vitals.applyAttack`, its one `caxecraft.domain.Vitals` module section,
`Vitals.c`, and `hxc.manifest.json`. The cold/warm/edit requests took
42.71s/22.20s/22.29s with one-minute host load starting above the Mac's 12
logical CPUs, so those wall times are explicitly contended diagnostics rather
than a replacement for the earlier benchmark. Later semantic-function replay
keeps this same invalidation shape: the unchanged request reuses 509 of 509
eligible functions, while the edit reuses 508 and rebuilds only
`Vitals.applyAttack`. The other 22 HxcIR functions are small compiler-created
adapters that remain on their ordinary deterministic construction path. The
exact changed sets, rather than the contended wall values, are the reusable
invalidation evidence.

### Exact warm control-flow plan reuse

The first backend reuse boundary now acts on that exact per-function evidence.
Control-flow planning decides how one validated HxcIR function becomes
structured C branches and loops. An unchanged warm request no longer repeats
that work: it compares the HxcIR schema, logical function ID, and complete
canonical function text with the previous successful generation. It then
reuses only the already validated target-owned plan. The current request still
builds and validates HxcIR and still emits CAST and C using its current names,
representations, runtime plan, and project layout.

This is deliberately narrower than caching HxcIR or generated C. The retained
generation contains no Haxe `TypedExpr`, `Type`, `Position`, compiler context,
output manager, host path, or partial failed result. Full-text comparison makes
hash collisions irrelevant. Publication happens only after Reflaxe completes
generated-output ownership, and the next success replaces rather than appends
the generation.

One full-playable schema-8 profile on a **contended** 12-logical-CPU Mac
produced the same 229 normal artifacts with SHA-256 tree digest
`8b9f8c206d1bcd719d86f011a76b2e0dfe2f5a9ea9c104efd0988392ae016015`.
The exact counters and owned planning phase show the attributable result:

| Control-flow plan evidence | Cold request | Exact warm request |
| --- | ---: | ---: |
| Cache hits / misses | 0 / 531 | 531 / 0 |
| Retained generation | 531 functions | 531 functions |
| Retained exact-key size | 11,423,746 Haxe string code units | 11,423,746 |
| All-function planning wall | 2.481s | 6.6ms |
| Haxe-to-generated-C wall | 30.355s | 15.158s |

Only the planning reduction belongs directly to this cache. The full wall
difference also contains Haxe frontend reuse and other warm-process effects,
and host load ranged from 6.95 to 8.17, so these single samples are diagnostic
rather than a new p50 or p95 claim.

The fixed Caxecraft `Vitals.hx` edit supplies the changed-program proof. Its
cold prime recorded 531 misses, its unchanged request recorded 531 hits, and
the edit recorded 530 hits plus exactly one miss for
`Vitals.applyAttack`. The same request changed exactly one HxcIR function, one
C translation unit, and the manifest; all generated headers and the other 83 C
translation units remained byte-identical. The focused `test:typed-ast` server
matrix additionally owns public-type edits, cache-disabled behavior,
success-failure-success ordering, restart, a second worktree, and cold
generated-C/HxcIR parity.

### Caxecraft target-phase profile and duplicate-body removal

Beads issue `haxe_c-fbq` added an opt-in compiler profiler rather than guessing
from whole-suite wall time. A *phase* here means one named portion of the build,
such as “turn validated HxcIR into structural C bodies.” The original schema-6
`HXC_PROFILE` stream introduced the checked parent/child tree retained by the
current schema 8. It records phases only when
`reflaxe_c_phase_timing` is enabled. Inclusive time contains nested work;
exclusive time subtracts it. Bottleneck ranking uses exclusive wall and CPU
time, so a broad parent cannot make the same work look expensive twice.
Allocation changes, resident-memory samples, and bounded entity/output counts
help distinguish “one operation is intrinsically slow” from “the compiler
repeated or materialized far more work than expected.” Function-scoped work
records use a closed tagged envelope: control-flow and typed-body counts have
separate payloads, and the consumer rejects an unknown tag, a mixed payload, or
a payload on the wrong phase. Haxe's `--times` report still supplies the
surrounding parse/type/macro context. The command is:

```sh
npm run profile:caxecraft-compiler
```

It uses the exact Haxe pin, one runtime-free split Caxecraft workload, five
fresh compiler processes, one unmeasured server-prime request, and five
same-context warm requests. All eleven requests must produce the same complete
set of normal artifacts byte-for-byte; the report records the measured set
rather than treating today's fixture count as a permanent compiler contract.
`_GeneratedFiles.json` remains separately owned Reflaxe activity metadata. The
consumer independently validates span identity, nesting, containment,
exclusive-time arithmetic, counter order, and the final request totals before
it writes the path-free report. The profiler records no command, checkout path,
temporary path, timestamp, or environment secret.

The measured boundary is Haxe source through generated C files. It includes
Reflaxe.C lowering, printing, and output ownership, but excludes Clang/GCC
compilation, native linking, Raylib, and game execution. Native compile/run
timing belongs to the separate Caxecraft differential lane, so a slow target
compiler pass is not confused with native-toolchain work.

The `playable` workload uses the ordinary desktop launcher's compiler request
for the current platform, plus timing instrumentation. On macOS and Linux this
includes the hosted package reader; macOS also selects its ABI declarations.
The argument comparison in `test_caxecraft_timing.py` checks this agreement on
macOS, Linux, and Windows. Earlier `playable` profiles omitted those hosted
defines and measured a different content implementation. Do not use those
results as the baseline for a hosted game build. The first corrected hosted
measurements are in "First hosted baseline (2026-12-09)" above. Issue
`haxe_c-xty2` owns the remaining compile-budget failures.

The runtime-level-loader workload uses the exact HXML from its focused
generated-C test. Use it to compare one cold request with one warm request:

```sh
python3 examples/caxecraft/profile_compiler.py \
  --runs 1 --transport both --workload runtime-level-loader
```

The command uses one owned Haxe server for the warm request. It requires the
cold and warm requests to produce identical generated C files. The report
separates Haxe frontend time from each Reflaxe.C phase. Do not use a report
that labels the host as `contended` for a performance budget.

The editor-shell workload matches the Haxe request from the graphical editor
pilot. It selects the memory renderer, hosted package reader, concise runtime
report, and compiled editor pilot. Use one cold diagnostic before changing a
compiler timeout or optimizing compiler code:

```sh
python3 examples/caxecraft/profile_compiler.py \
  --runs 1 --transport cold --workload editor-shell
```

The report labels a sample as contended when other work can distort its elapsed
time. Do not use a contended sample as a performance baseline.
If the default 180-second request bound expires on a loaded host, one local
correctness diagnostic may add `--timeout-seconds 600`. The hosted baseline
workflow also passes it, so that one slow sample cannot discard a whole
measurement run. The report records that override. It can preserve structural
counters and artifact evidence, but it does not change the default or prove a
performance budget.

The first full-playable structured profile found one avoidable control-flow
cost. A *dominator* is a block that every route from the function entry must
pass through before reaching another block. Null-check coalescing and HxcIR
validation both need that proof. The old algorithm gave every reachable block a
hash-map set of possible dominators, then repeatedly copied and intersected the
sets until no answer changed. The replacement assigns blocks integer indices,
computes one immediate-dominator tree in reverse postorder, and derives the same
stable answers from that tree. That tree now lives in `HxcIRBlockGraph`
(`haxe_c-oogu.2`): `dominates` compares the blocks' entry and exit times in one
walk of the tree, and each sorted strict-dominator list is built only when a
caller asks for it.

The focused regression uses an independent definition: it temporarily removes
each proposed dominator and asks whether graph search can still reach the
destination. Linear, branch/join, loop, unreachable, reversed-declaration, and
instruction-failure graphs must agree for every block pair. HxcIR, class-layout,
body-lowering, and evaluation-order owners then preserve the semantic,
diagnostic, generated-C, and native boundaries.

The before/after full-playable runs below are one-sample **contended diagnostic
evidence**, not medians or release budgets. Both emitted the same 225 normal
artifacts with SHA-256 tree digest
`de51d720add1179168963978c515dca3f5499586510db338088f88f2e473de8a`.

| Measured value | Before | After |
| --- | ---: | ---: |
| HxcIR null-check coalescing, exclusive | 4.760s | 0.083s |
| HxcIR validation, exclusive | 5.867s | 1.133s |
| Target request CPU | 64.730s | 53.547s |
| Haxe-to-generated-C wall | 75.551s | 62.156s |
| Cumulative allocation reported by Eval | 267.9GB | 238.0GB |

The tree algorithm removes the demonstrated hot path; it is not a cross-request
cache and retains no compiler state. The next full-playable costs are HxcIR
function construction, semantic analyses/naming, artifact planning, and CAST
control-flow planning. Those require their own bounded evidence before another
implementation change.

The function-construction detail clocks then separated four existing jobs.
Translating typed Haxe expressions into HxcIR took 12.166s of CPU in the first
sample. Finishing the function, deciding which values could remain inline, and
applying the temporary-name plan together took less than 0.2s. That result
rules out the final value plan as the immediate problem.

One attempted shortcut cached the complete Haxe-type-to-HxcIR-type answer.
Although 87.8% of 22,970 requests found a cached answer, the answer is not the
whole operation: encountering an enum also records the source locations that
explain why its specialization exists. Reusing only the type silently removed
those reasons from `hxc.specializations.json`; replaying the reasons preserved
the report but cost substantially more than doing the original work. The
experiment was removed rather than turning incomplete provenance into a faster
contract.

The retained smaller optimization indexes already-recorded specialization
reasons by their stable key. It still keeps the complete sorted reason arrays,
but a repeated encounter no longer rebuilds and compares every earlier key.
The before/after runs were again contended one-sample diagnostics. Both emitted
the same 225 normal artifacts and the same tree digest shown above.

| Measured value | Before | After |
| --- | ---: | ---: |
| HxcIR typed-body lowering, CPU | 12.166s | 11.576s |
| HxcIR typed-body lowering, cumulative allocation | 41.0GB | 39.2GB |
| Target request CPU | 56.093s | 55.466s |
| Total cumulative allocation reported by Eval | 238.4GB | 236.4GB |

This is a bounded improvement, not the feedback-loop solution. It removes
about 590ms of CPU and 1.83GB of allocation from the measured hot phase while
preserving the provenance that makes specialization decisions auditable. The
remaining typed-body work still needs structural attribution; semantic
analyses/naming and artifact planning each remain roughly ten-second targets.

The next detail split found that project emission spent 9.455s of CPU and
allocated 64.2GB cumulatively. `GeneratedFile` had already validated and hashed
each immutable generated C payload in its constructor, but project
canonicalization called `verifyIntegrity()` and hashed all 9.5MB again before
building sidecars. Because Haxe strings are immutable and the file's stored
fields are `final`, no compiler operation can change those in-memory bytes
between the two points. Removing that duplicate same-request proof does not
weaken output ownership, which still validates filesystem paths, prior
ownership, symlinks, and the complete artifact set at the external boundary.

One contended before/after diagnostic retained the same 225-file tree digest:

| Measured value | Before | After |
| --- | ---: | ---: |
| Artifact project emission, CPU | 9.455s | 5.081s |
| Artifact project emission, cumulative allocation | 64.2GB | 33.6GB |
| Target request CPU | 55.141s | 50.175s |
| Total cumulative allocation reported by Eval | 236.4GB | 205.8GB |

The remaining project-emission work is still about five seconds and needs its
own attribution. This result proves only that the second payload hash was
redundant; it does not justify skipping manifest hashing, filesystem checks, or
another independently owned integrity proof.

There is an important pinned-toolchain detail on macOS. Haxe
`5.0.0-preview.1` revision `2c1e544` computes the Mach timer's nanosecond value
but returns the unconverted counter in `libs/extc/extc_stubs.c`. On this host,
the Mach numerator/denominator is `125/3`: a deliberate one-second macro sleep
is reported by `--times` as about `0.025s`. The profiler preserves those raw
Haxe values and records the exact `125/3` adjustment, but bottleneck decisions
use the compiler's independent `Sys.time()` phase records. This is why an
uncorrected `--times` table must not be read as seconds on this pin/host.

The code audit found that an ordinary function body was structurally emitted
three times:

1. once for normal C;
2. once for the focused fixture's optional `#line` form; and
3. once again during project layout in case a closed call cycle required
   `_Noreturn`/tail-call changes.

Production now constructs only the normal body. The body fixture explicitly
requests its mapped copy, and project planning re-emits only when the call-graph
proof actually finds a non-returning cycle. This is not a cache: no mutable
Haxe tree or compiler context survives a request, and recursive-cycle output
keeps its existing specialized path.

The first three-plus-three post-change sample below predates structured
exclusive spans. Its “remainder” rows were derived by subtracting known child
wall timers from their parents; they remain historical evidence, not the
current accounting authority. The sample began at one-minute load `9.88`
on 12 logical CPUs and ended at `9.649`, so it is deliberately labeled
**contended diagnostic evidence**, not a p50/p95 budget:

| Transport | Wall samples | Median | Dominant non-overlapping phase |
| --- | --- | ---: | --- |
| fresh process | 18.326s, 18.408s, 19.887s | 18.408s | CAST body construction, 11.441s |
| owned server, after one prime | 16.243s, 16.486s, 16.766s | 16.486s | CAST body construction, 11.652s |

The cold median's other useful values were 2.715s for the combined
host/frontend/setup remainder, 1.603s for artifact planning, 1.497s for output
ownership, 675ms for semantic analyses/naming, 225ms for HxcIR construction,
58ms for HxcIR validation, 140ms for printing, and 2ms for project planning.
Warm reuse reduced the host/frontend/setup remainder to 350ms, but it did not
remove the 11.652s body traversal. The server therefore now has a measurable
same-context benefit of about 1.9s in this sample, useful for future `hxc dev`,
while algorithmic target work remains the larger opportunity.

An earlier instrumented source count and corrected timer sample attributed
roughly 26s to the redundant project-planning body traversal and roughly 50s
to the two eager body copies under heavier contention. Those numbers are not
compared as a stable ratio; the durable result is the executable traversal
policy plus the post-change repeated sample. The next optimization should
profile the remaining single `CBodyEmitter` walk before adding memoization.
Only immutable facts with complete semantic keys and explicit invalidation may
be cached. Haxe's official
[compilation-server guidance](https://haxe.org/manual/cr-completion-server.html)
supports frontend reuse, while Rust's
[incremental-compilation model](https://rustc-dev-guide.rust-lang.org/queries/incremental-compilation-in-detail.html)
and [Salsa's tracked dependency model](https://salsa-rs.github.io/salsa/reference/algorithm.html)
illustrate why a reusable result also needs stable fingerprints and dependency
tracking. None of those sources justifies persisting raw mutable `TypedExpr` or
skipping output-ownership validation.

### Ranked normal-join proof

Beads issue `haxe_c-xge.30` split the remaining CAST-body work into three
opt-in details. A *normal join* is the block where ordinary paths from separate
branches meet again. The first profile showed that control-flow planning, not
value setup or C syntax construction, consumed effectively the whole body
phase. The planner was proving every eligible block and only then selecting
the best valid join. Deep early-return code made those full-graph proofs grow
far faster than the source program.

The replacement keeps the exact selection rule but changes the work order:
compute graph distances once, rank candidates using the existing score, then
run the expensive validity proof until the first valid candidate is found.
Since `haxe_c-wlap.6` the ranking itself is lazy and the proof no longer walks
the rest of the function; see "Near-linear structured control flow" below.
Successor lists are also derived once per request instead of rebuilt during
every graph walk. A deterministic 30-branch work-counter fixture prevents a
return to exhaustive candidate proof.

Both three-cold/three-post-prime samples were contended diagnostics, not
performance budgets. The baseline began at one-minute load `142.506`; the
final optimized sample began at `15.518` on 12 logical CPUs. Corrected Haxe
detail timers provide the baseline split, while the final profiler's
independent `Sys.time()` detail records isolate the optimized target work:

| Transport | Before wall median | After wall median | Before control-flow median | After control-flow median |
| --- | ---: | ---: | ---: | ---: |
| fresh process | 46.336s | 7.884s | 28.875s | 0.522s |
| owned server, after one prime | 17.045s | 7.143s | 12.333s | 0.676s |

In the final cold sample, setup/value planning took 8ms and CAST emission took
22ms, versus 522ms for control-flow planning. That confirms the named
subphase rather than merely showing that the enclosing body phase improved.

The before/after reports produced the same 30 normal artifacts with SHA-256
tree digest `ae7c03d7c152fbea97591a565aa6eab074e012f10cff6a6b65e60d2aa5bcefd2`.
The internal control-flow reduction is the durable result; the wall numbers
show practical direction under load but must not be published as a stable
median, percentile, or machine-independent speedup claim.

### Function-attributed control-flow work

The full playable later made the remaining control-flow cost visible in one
real function: `caxecraft.app.CaxecraftApp.run`, whose HxcIR graph has 339
basic blocks. A *basic block* is a straight-line group of instructions with one
entry and one final jump, branch, return, or throw. The profiler schema now
attaches the function ID and deterministic graph-work counts to each
`body control-flow planning` span. This distinguishes “one large function did
expensive work” from “the compiler planned the same function twice”; the
measured playable had 529 spans for 529 different functions.

Two repeated operations owned most of the cost:

- dominator and post-dominator convergence copied and intersected
  string-keyed sets on every iteration; and
- completion proofs repeatedly rescanned all admitted blocks until no new
  answer changed.

The replacement uses dense bit sets while dominator answers converge, then
materializes the existing string-keyed sets once. Completion proofs now seed a
reverse worklist once and revisit only predecessors whose unresolved successor
count changed. The independent plan validator still consumes the finalized
plan, and neither optimization is cached across compiler requests.

These before/after values are one-sample **contended diagnostic evidence** from
the same full playable, not a stable wall-time benchmark. Both runs emitted the
same 225 normal artifacts with SHA-256 tree digest
`65d62650fe99b2fcac78ffe9e4a66293e2ab3b11f352be89c44ecff06db4749d`.

| Measured control-flow value | Before | After |
| --- | ---: | ---: |
| All 529 functions, planning CPU | 6.382s | 2.457s |
| All 529 functions, cumulative allocation | 17.06GB | 5.93GB |
| Analysis inside `CaxecraftApp.run` | 3.154s / 9.10GB | 0.109s / 0.29GB |
| Full planning for `CaxecraftApp.run` | 4.249s / 11.26GB | 1.110s / 2.45GB |
| Full Haxe-to-generated-C wall | 52.338s | 47.724s |

The work counters are the durable regression boundary. Every completion search
must perform exactly one initial block scan, and its worklist may dequeue each
block at most once. Host contention can stretch elapsed time but cannot make
those counts flaky. The overall compile remains too slow; this result closes
one measured hotspot and supplies better attribution for selecting the next
one.

### Request-local immediate post-dominator reuse

Plan construction and plan validation can ask the same immutable function graph
for an *immediate post-dominator*: the first later block that every path from a
given block must reach. The previous implementation answered each question by
scanning the settled post-dominator sets again. This repeated source-graph work
did not make validation more independent; validation was still checking a plan
against the same HxcIR function.

This section records an earlier step. Since `haxe_c-oogu.2` step 8 the answers
are one integer table that the shared block graph fills once per function, so
the cache and its hit counters described here are gone; see "Shared dominator
trees" below.

Each `CBodyControlFlowAnalysis` then remembered the answer by source block,
including the valid answer “there is no such block.” The cache is deliberately
limited to one function in one compile. The validator still interprets and
checks every plan node itself; it reuses only an immutable graph fact, never the
builder's decision that a plan is valid. A reducible-diamond fixture proved one
computation plus a later cache hit and accounted for every query with
machine-independent work counters. After `haxe_c-wlap.6` the first
computation was itself a single index lookup; see "Near-linear structured
control flow" below.

One-sample full-playable profiles were both **contended diagnostics**, with
different host load, so their 25.795s and 22.318s wall values are not an
attributable speedup. The narrower same-phase CPU direction was 1.208s to
1.156s for construction and 0.809s to 0.774s for validation across 529
functions. Both profiles emitted the same 225 normal artifacts with SHA-256
tree digest
`65d62650fe99b2fcac78ffe9e4a66293e2ab3b11f352be89c44ecff06db4749d`.
This is a small, bounded reuse win; generated-file hashing and other larger
allocation owners remain higher priorities.

### Near-linear structured control flow (2026-12-19)

Control-flow planning turns each function's HxcIR blocks into C `if`, loop,
and `switch` structure. Before `haxe_c-wlap.6`, several of its steps did work
for every branch that grew with the size of the whole function, so a long
function cost about the square of its block count. An *early-return ladder*,
a long run of `if (c) return;` checks, showed it most clearly: a 2,001-block
ladder took 17.9 s to plan in Eval on a loaded local host, and one 714-block
function in the playable game did two thirds of all the planner's search
work.

Five changes removed that cost for the common shapes. Each keeps every plan
and every generated C byte exactly as before. A temporary cross-check ran the
old code beside the new code on every query, across the evaluation-order
probe and all 30 snapshot suites, and a deliberate mutation proved each
cross-check live before it was removed.

- **Iterative component walk** (`haxe_c-wlap.42`). The strongly connected
  component walk used recursion, one interpreter call per block on the
  longest path, and a 5,000-block straight chain overflowed the Eval stack.
  It now keeps its own frame stack.
- **Immediate post-dominator index.** A block's nearest post-dominator (the
  next block that every path from it must reach) was found by testing every
  block against every candidate. For a block that can reach the exit, it is
  now the one block whose own post-dominator set equals this block's set
  without this block, which one index lookup finds. (The shared tree below
  has since replaced those sets and the index.)
- **Lazy normal-join ranking.** The *normal join* is the block where a
  branch's ordinary paths meet again. The search ran a full walk from every
  arm, scored every block, and sorted them. It now walks from all arms level
  by level and hands out a candidate only when no unexplored block could
  still rank before it in the old order.
- **Continuation index.** Each join proof asked whether certain blocks lie
  on the path after the candidate. One index per region, built from the
  components numbered in Tarjan emission order with each component's lowest
  reachable number, answers most questions without walking. The rest take
  one bounded walk per proof.
- **Local completion and region facts.** The completion check runs over the
  region the arms can reach instead of the whole function. Its facts are
  computed once per region: the whole function, or one loop whose node set is
  frozen.

The deterministic counters on synthetic early-return ladders now grow in
proportion to the block count. At 2,001 blocks the distance-walk visits fell
from 1,001,000 to 1,001 and the forward-walk visits from 1,000,000 to 2,001.
The evaluation-order probe guards this: from 301 to 1,201 blocks, the work per
block of top-level, `while`-loop, and `switch` ladders may grow at most
15 percent.

Hosted evidence, `playable` cold, `ubuntu-latest` with `Intel(R) Xeon(R)
6975P-C` in both runs, all samples representative. The runs are
[50434651727](https://github.com/fullofcaffeine/reflaxe.c/actions/runs/50434651727)
(before, commit `6a40e93c`) and
[50460101692](https://github.com/fullofcaffeine/reflaxe.c/actions/runs/50460101692)
(after, commit `9cef2d98`).

| Median exclusive detail | Before | After |
| --- | ---: | ---: |
| body control-flow construction | 1,544 ms | 1,019 ms |
| body control-flow validation | 229 ms | 164 ms |
| All body control-flow details | 3,654 ms | 3,185 ms |
| Cold wall median | 63.6 s | 62.8 s |

| Deterministic counter, whole build | Before | After |
| --- | ---: | ---: |
| Distance-walk visits | 201,817 | 79,344 |
| Forward-walk visits | 178,565 | 32,230 |
| The 714-block function: distance / forward visits | 128,888 / 125,868 | 49,020 / 1,544 |

The other control-flow details moved by about 5 percent in each direction,
which is within run-to-run noise. Warm builds reuse cached plans, so they do
not run these details.

Limits: two synthetic shapes are still quadratic, though cheaper than
before: nested loops, and a shared return tail inside a loop. The eager
validator, loop-boundary, and preferred-candidate paths still walk from every
arm, which is most of the 49,020 visits left in the 714-block function.
`haxe_c-wlap.47` owns them. Deep `else if` chains can still exhaust the
interpreter stack in other recursive walks (`haxe_c-wlap.43`).

### Shared dominator trees (2026-12-22)

Control-flow planning used to compute its own dominator and post-dominator
sets: one bit per pair of blocks, refined until nothing changed. It now reads
the immediate-dominator tree that `HxcIRBlockGraph` already builds for null
checks and validation, and the same algorithm on reversed edges gives the
post-dominators (`haxe_c-oogu.2`, step 8). The answers did not change: old and
new planners gave the same serialized plan, or the same error text, for 6,000
generated graphs.

Eval CPU for one control-flow analysis of 2,001 blocks, best of three. The
host was busy, so read these as directions, not as a benchmark:

| Shape | Before | After |
| --- | ---: | ---: |
| Early-return ladder | 114 ms | 47 ms |
| Chain of if/else diamonds | 122 ms | 55 ms |
| Every branch shares one false target | 225 ms | 237 ms |

The last shape did not improve. Its shared target has about 2,000 incoming
edges from one chain, and the tree algorithm climbs that chain from each edge.

### Function-attributed typed-body work

The next full-playable profile gave every `HxcIR typed-body lowering` span its
stable function ID and counted both source work and produced HxcIR. *Type
classification* means deciding which exact C-facing value contract a typed
Haxe value needs: a primitive, record, collection, enum or class, callable, or
another supported carrier. This decision is semantic work, not merely spelling
a C type, because some families must also register layout, lifetime, import,
specialization, or source-provenance facts.

The playable asked for 21,698 body value classifications. Three distinct
repeated costs were safe to remove:

- 8,539 requests were exact non-nullable primitives such as Haxe `Int`, `Bool`,
  or a `c.UInt8` abstract. They now reuse one request-local immutable value plan.
  The shortcut deliberately does not unwrap `Null<T>`, imported typedefs, or
  user abstracts because those neighboring shapes can carry different
  representation or diagnostic meaning.
- Non-generic named record typedefs produced 80 distinct classifications and
  5,591 repeated requests. A named, non-generic typedef has the same transparent
  field definition throughout one compiler request, so those repetitions now
  reuse the first immutable record value plan. Generic records and anonymous
  object literals retain full structural classification because their shape
  can depend on type arguments or local typing context.
- Each distinct enum use records a source location explaining why that enum
  shape exists. The previous code re-sorted the enum's entire growing
  provenance list after every new location, rebuilding display keys during
  comparisons. Discovery now deduplicates by the same stable display key and
  sorts once when the final specialization report asks for canonical order.
  The report remains complete and byte-identical.

These changes do not persist Haxe `Type` or `TypedExpr` values between compiler
requests, do not skip HxcIR validation, and do not turn a side-effecting general
type lookup into a cache hit. The primitive and named-record plans are shared
only inside the current `CBodyAggregateRegistry`; enum provenance still records
every distinct source location before its deterministic final sort.

The table compares two single cold runs of the same full playable on a
**contended host**. It is diagnostic evidence, not a stable median or a release
budget. Both runs produced the same 225 normal artifacts with SHA-256 tree
digest
`65d62650fe99b2fcac78ffe9e4a66293e2ab3b11f352be89c44ecff06db4749d`.

| Measured typed-body value | Before | After |
| --- | ---: | ---: |
| Typed-body lowering, CPU | 11.338s | 4.443s |
| Typed-body cumulative allocation | 39.16GB | 15.55GB |
| Nominal-family classification, CPU | 3.242s | 0.899s |
| Haxe-to-generated-C wall | 47.007s | 38.338s |

The compile is still too slow. The durable result is that the largest named
semantic phase lost about 6.9 seconds of CPU and 23.6GB of repeated allocation
without changing compiler artifacts. The next optimization should move to the
remaining measured owners—especially symbol collision work and C printing—
rather than broadening these deliberately narrow caches.

### Exact source-position reuse

Every HxcIR instruction that came from Haxe source carries a *source span*: the
source file plus the start and end line and column. Diagnostics use that range
to point at the right expression, and generated `#line` directives use it to
map C compiler messages back to Haxe. One Haxe expression can produce several
HxcIR instructions, so the old builder repeatedly asked the Haxe compiler to
convert the same internal byte offsets into the same line and column range.

Each function builder now remembers conversions by the exact compiler filename,
start byte, and end byte. An identical request reuses the immutable
`HxcSourceSpan`; a different file or either different offset still performs a
fresh conversion. The cache ends with that function body, so it cannot retain a
compiler-owned `Position` or leak a result into another request. It does not
remove source maps, coarsen ranges, or trust a nearby position as equivalent.

Profile schema 7 records requests, real computations, hits, and CPU time for
this operation. Its parser fails unless every request is accounted for by
exactly one computation or hit. A focused macro probe requests one position
twice and another position once, proving both reuse and separation.

The following single cold samples used the same full playable on a
**contended host**. Their wall times are not comparable performance evidence
because host load differed. The narrower operation and allocation counters are
the attributable result. Both runs produced the same 225 normal artifacts with
SHA-256 tree digest
`65d62650fe99b2fcac78ffe9e4a66293e2ab3b11f352be89c44ecff06db4749d`.

| Measured source-position value | Before | After |
| --- | ---: | ---: |
| Requests | 35,875 | 35,875 |
| Haxe coordinate computations | 35,875 | 20,190 |
| Exact cache hits | 0 | 15,685 |
| Source-position CPU | 623ms | 408ms |
| Typed-body cumulative allocation | 15.55GB | 14.88GB |
| Whole-request cumulative allocation | 77.92GB | 77.23GB |

This removes about 674MB of typed-body allocation and 215ms from the measured
source-position operation. It is a useful local improvement, not a claim that
the feedback loop is fixed; the next iteration must continue with the largest
remaining independently attributed owner.

### C formatting and generated-file hashing

The next profile split corrected the meaning of the broad “C printing” phase.
It now measures two separate jobs for every generated source or header:

1. the structural `CASTPrinter` turns an already validated C tree into text;
2. `GeneratedFile` converts that text to UTF-8 and computes the SHA-256 digest
   used by manifests and build caches.

Only 0.648s of the original 4.992s CPU sample belonged to formatting 189 files.
Constructing the immutable generated files took 4.304s. The cause was not the
SHA-256 algorithm itself: Haxe's standard Eval implementation first expands
the complete input into large boxed integer arrays. Hashing 4.49MB of generated
C therefore allocated about 29.3GB cumulatively in the macro host.

`CContentDigest` preserves the exact SHA-256 contract with a streaming
implementation on Eval. It reads each complete 64-byte block directly and
keeps one 64-word schedule plus the final one or two padded blocks.
This bounds the retained working buffers. Eval arithmetic still allocates
temporary boxed integers. Cumulative allocation includes those temporary
values, even after garbage collection releases them.

Other Haxe targets retain the standard library. The registered
`test:content-digest` gate checks public known vectors and compares binary
payloads with Haxe's implementation around every one-block/two-block padding
boundary and across many blocks. This is an execution optimization, not a
weaker or different content identity.

The shared module lives at `src/reflaxe/c/CContentDigest.hx`. Function and
named-record source provenance use it to hash source bytes as well. Their
SHA-256 values and cache-key formats stay the same. The focused typed-AST
source-identity and source-anchor checks cover changed files and repeated,
reordered, and profile-changing compiler-server requests.

The C adapter captures the complete typed program before Reflaxe prepares
individual class and enum callbacks. Those callbacks emit nothing, so the
adapter declines their preparation and disables their unused type-usage
tracker. Whole-program validation and emission still run in `onCompileEnd`;
the bootstrap lane protects activation and server isolation.

The formatter itself now reuses one indentation prefix per nesting depth,
returns immediately for empty qualifier/specifier lists, and joins already
validated non-empty tokens without intermediate filter and join arrays. The
profile work counters prove the intended structural reduction: 69,143
indentation requests now construct 29 prefix steps instead of 260,397 repeated
indent units, and empty uniqueness checks fall from 56,395 calls to the 2,608
checks that have actual inputs.

These are single-run **contended diagnostic samples**, not stable medians or
release budgets. Both runs formatted the same 4,949 declarations, 45,083
statements, and 164,220 expressions into 4,493,190 bytes. Both emitted the same
225 normal artifacts with SHA-256 tree digest
`65d62650fe99b2fcac78ffe9e4a66293e2ab3b11f352be89c44ecff06db4749d`.

| Measured C-output value | Before | After |
| --- | ---: | ---: |
| Broad C printing, CPU | 4.992s | 3.144s |
| Broad C printing, cumulative allocation | 31.31GB | 18.68GB |
| Structural translation-unit printing, CPU | 0.648s | 0.488s |
| Structural printing, cumulative allocation | 1.95GB | 1.25GB |
| Generated-file construction, CPU | 4.304s | 2.617s |
| Generated-file construction, cumulative allocation | 29.26GB | 17.33GB |
| Full Haxe-to-generated-C wall | 41.483s | 39.959s |

The broad phase lost about 1.85s of CPU and 12.63GB of allocation while keeping
every integrity digest. The compiler is still too slow: even the streaming
digest costs about 2.6s in this workload, and other exclusive phases now rank
above the actual formatter. Further work must follow those measurements rather
than weakening hashing, collapsing output ownership, or adding speculative
cross-request state.

The follow-up profile found that the streaming implementation still stored
its 64-word SHA-256 schedule and round constants in `haxe.io.Bytes`. Eval then
called byte-buffer helpers for values that were already 32-bit host integers.
Ordinary fixed-size integer arrays preserve the algorithm and bounded retained
working storage while removing those repeated conversions. The focused gate now
also checks the published SHA-256 vector for one million ASCII `a` bytes, in addition to the
standard-library padding-boundary differential.

These follow-up values are again one-sample **contended diagnostics**. The
before and after profiles emitted the same 225 normal artifacts with the same
tree digest shown above.

| Measured digest value | Byte schedule | Integer schedule |
| --- | ---: | ---: |
| Generated-file construction, CPU | 2.561s | 1.798s |
| Generated-file construction, cumulative allocation | 17.33GB | 12.87GB |
| Complete target request, CPU | 21.852s | 21.151s |
| Complete request cumulative allocation | 84.59GB | 78.82GB |

The isolated owner lost about 0.76s of CPU and 4.46GB of cumulative allocation.
An attempted `haxe.ds.Vector` schedule did not reduce allocation and was not
faster in the same workload, so the compiler keeps the simpler array rather
than retaining an abstraction that the evidence did not justify.

The next step addresses the common warm-server case without weakening content
identity. `GeneratedFileDigestCache` retains one completed request's immutable
path, artifact role, full Haxe string, UTF-8 byte length, and SHA-256 digest.
The following request first compares path, role, and the complete text. Only an
exact match reuses the byte length and digest; changed text still performs the
normal UTF-8 conversion and streaming SHA-256 calculation. This is output
evidence, not a semantic backend cache: it retains no typed compiler objects,
HxcIR, CAST, request context, output manager, or partial generation.

The cache is published from Reflaxe's `onOutputComplete` hook, after planned
files, the stale-file policy, and ownership metadata have completed. Failed
and aborted requests discard their request-local lookup and cannot replace the
last successful generation. The retained set is replaced, not accumulated,
so its size stays bounded to one generated project. The
`reflaxe_c_test_disable_generated_digest_cache` define provides the
authoritative uncached comparison path.

The `test:content-digest` gate now starts an isolated Haxe compiler server and
mutates each exact key dimension independently. It proves same-input hits,
content/path/role misses, independent SHA-256 and byte-length equality, failed
request isolation, one-generation replacement, and cache-disabled behavior.
The existing project-layout gate compares cold and warm split/package/unity
trees through the real Reflaxe output lifecycle.

One schema-7 full-playable diagnostic produced the same 229 normal artifacts,
5,820,648 generated bytes, and tree digest
`8b9f8c206d1bcd719d86f011a76b2e0dfe2f5a9ea9c104efd0988392ae016015`
on cold and warm requests. The host was **contended** (one-minute load
6.08–7.79), and each transport had only one measured sample, so the whole-run
wall values are diagnostic rather than a new baseline. The isolated
generated-file span and exact cache counters are the attributable evidence.

| Measured generated-file value | Cold request | Warm exact-hit request |
| --- | ---: | ---: |
| Generated-file construction, CPU | 1.778s | 0.022s |
| Digest cache hits | 0 | 229 |
| Digest cache misses | 229 | 0 |
| Retained generation | 229 files / 5,820,648 bytes | 229 files / 5,820,648 bytes |
| Complete request CPU | 19.296s | 15.505s |
| Haxe-to-generated-C wall | 28.689s | 16.028s |

Only the roughly 1.76-second generated-file CPU reduction belongs directly to
this cache. The complete-request difference also includes Haxe frontend reuse
and other warm-process effects. Typed-body lowering remains the largest warm
target phase at about 4.27 seconds, so subsequent optimization work continues
there and in the next measured owners rather than broadening this output cache
into cross-request semantic state.

### Deterministic candidate-name ordering

The next profile attributed the remaining deterministic symbol work before
changing it. Caxecraft registered 22,876 C symbols. Resolving their generated
names sorted 22,221 first-round candidates and 850 names changed by a real
collision. The established comparator converted both strings to `Bytes` on
every comparison. That meant 408,804 comparisons performed 817,608 wrapper
conversions and accepted about 202 million Haxe string code units as repeated
conversion input.

The compiler itself runs on Haxe's Eval host. Eval stores a Haxe string as
UTF-8 bytes and its native string comparison delegates to OCaml's
lexicographic byte comparison. The registry can therefore compare those
strings directly without changing its canonical UTF-8 byte order. This is a
host execution optimization, not a naming-policy change: a non-Eval tooling
host retains the explicit byte comparator, and `CSymbolRegistry` remains the
only naming and collision authority.

The first attempted optimization cached one UTF-8 wrapper per candidate. It
removed the repeated conversions but made the profiled CPU sample worse
because the extra wrapper records had their own Eval cost. That version was
rejected rather than accepted on reduced work counts alone. Direct host
comparison removed the conversions without adding a parallel data structure.

These are single-run **contended diagnostic samples**, not stable medians or
release budgets. The host load was already above its 12 logical CPUs and
changed between runs, so process CPU and allocation are the primary attribution
evidence. Both runs performed the same 408,804 candidate comparisons, retained
the same collision counts, and emitted the same 225 normal artifacts with
SHA-256 tree digest
`65d62650fe99b2fcac78ffe9e4a66293e2ab3b11f352be89c44ecff06db4749d`.

| Measured naming value | Before | After |
| --- | ---: | ---: |
| Candidate collision resolution, CPU | 3.147s | 0.589s |
| Candidate collision resolution, cumulative allocation | 15.35GB | 3.59GB |
| Explicit candidate UTF-8 conversions | 817,608 | 0 |
| Symbol finalization, CPU | 6.636s | 4.122s |
| Symbol finalization, cumulative allocation | 29.86GB | 17.94GB |
| Full Haxe-to-generated-C wall | 36.889s | 35.012s |

Request ordering and final table construction now account for most of the
remaining symbol time. They use the request's already cached stable-order
bytes, so the next improvement must profile their specific work rather than
generalizing this candidate-name shortcut or weakening deterministic reports.

### Canonical symbol-request order reuse

The follow-up profile found two copies of the same ordering work. The registry
first sorted all 22,876 requests into its canonical semantic order. After
collision resolution changed some C spellings, it sorted those same requests
again even though a spelling change cannot change semantic order. Both sorts
also compared cached byte arrays one byte at a time in interpreted Haxe.

The registry now keeps the canonical tuple as an immutable String on Eval and
uses the same native UTF-8 comparison already proven for candidate names.
Non-Eval hosts retain the explicit byte comparator. Finalized drafts are
looked up by semantic key and projected through the first sorted request list,
so the second sort is gone rather than cached. Map iteration order remains
unobservable, and exact-name validation, collision grouping, suffix hashing,
the collision ledger, and the generated symbol table keep the same owners.

These are one-sample **contended diagnostic values**, not stable medians or a
release budget. The before and after runs used the same compiler workload and
emitted the same 225 normal artifacts with SHA-256 tree digest
`65d62650fe99b2fcac78ffe9e4a66293e2ab3b11f352be89c44ecff06db4749d`.

| Measured naming value | Before | After |
| --- | ---: | ---: |
| Request ordering, CPU | 1.515s | 0.180s |
| Final table materialization, CPU | 1.700s | 0.281s |
| Second-sort comparisons | 403,022 | 0 |
| Complete target request, CPU | 25.001s | 22.913s |
| Complete request cumulative allocation | 95.91GB | 84.60GB |
| Haxe-to-generated-C wall | 27.525s | 25.795s |

The stable evidence is structural: the second sort has zero comparisons, the
first sort retains the same 420,830 comparisons, every collision counter is
unchanged, and every compiler artifact is byte-identical. The timing direction
is useful, but the saturated host means it must not be published as a p50,
p95, or machine-independent speedup.

### Warm finalized symbol-table reuse

The next changed-Haxe profile showed that deterministic naming still repeated
three settled operations after the first canonical request sort: constructing
generated-name candidates, resolving their collisions, and materializing the
same final records. Caxecraft registered 22,923 requests. Its fixed
`Vitals.hx` implementation-only edit changed one HxcIR function and two normal
artifacts, but did not change any naming input.

`CSymbolRegistry` now retains exactly one preceding successful table. A new
request still registers, validates, and canonically sorts the complete set.
Reuse requires exact equality of every stable semantic key and every naming
fingerprint; the latter covers readable spelling, visibility, and explicit
names. A hit restores the immutable C spellings and report, while an
added/removed/renamed request runs normal finalization. Publication occurs only
after output ownership completes, so a failed request cannot replace the prior
success. The cache-off path uses
`reflaxe_c_test_disable_symbol_table_cache`.

The focused naming corpus proves an exact hit despite reversed discovery order;
added, removed, and fingerprint-changed misses; conflicting fact rejection;
failed/aborted request rollback; bounded replacement; and disabled behavior.
The integrated incremental probe additionally proves that the real Vitals edit
keeps the table reusable while its changed semantic function and C source still
rebuild.

These are single-run **contended diagnostics** from one owned Haxe server, not
an uncontended p50 or p95. They provide attributable phase and work evidence:
the cold request performed all naming algorithms; both warm requests reported
one exact table hit, zero misses, and zero candidate/collision/materialization
work. All requests retained 22,923 entries, and the generated artifacts kept
their expected byte differences.

| Measured naming value | Cold prime | Warm unchanged | Warm Vitals edit |
| --- | ---: | ---: | ---: |
| Symbol finalization, wall | 1.562s | 0.316s | 0.467s |
| Request ordering, wall | 0.152s | 0.161s | 0.242s |
| Table cache hits / misses | 0 / 1 | 1 / 0 | 1 / 0 |
| Candidate/collision/materialization work | performed | skipped | skipped |

A separate schema-9 warm full-playable diagnostic emitted the same 229-artifact
tree digest
`8b9f8c206d1bcd719d86f011a76b2e0dfe2f5a9ea9c104efd0988392ae016015`
and completed Haxe-to-generated-C in 13.977s on the contended host. That wall
number is not a formal budget; the stable claim is the exact 22,923-request hit
and removal of the three owned naming computations.

### Exact warm semantic-function replay

Typed-body lowering was the next dominant warm target cost, but skipping it
was initially unsafe. Constructing one function could be the first operation
to discover a shared anonymous layout, collection representation, C import,
generated adapter, runtime requirement, enum-report reason, or C name request.
Reusing only the old HxcIR function would then produce plausible output while
silently omitting one of those other products.

The compiler now separates those owners before lookup. A deterministic prepass
settles shared layouts, globals, imports, callable/constructor signatures,
dispatch, and adapters. It freezes a complete function-free HxcIR program
revision and rejects any later shared contribution. Each function entry then
owns exactly its HxcIR, C name requests, runtime requirements, and generic-enum
provenance ranges. A hit restores fresh arrays and the current request's
diagnostic positions before the ordinary managed-root, coalescing, HxcIR
validation, naming, CAST, artifact, and output-ownership stages run.

The key is deliberately exact rather than digest-only. Its program half holds
the Haxe version and complete settled shared revision. Its function half holds
the complete structural typed tree plus every stable source range. Haxe's
request-local variable allocator can assign different numbers to the same
bindings after a module edit, so the key renumbers only explicit
argument/local binding IDs by first appearance. A focused macro test proves
this keeps binding identity but still detects a changed expression. No Haxe
`TypedExpr`, `Type`, `Position`, compilation context, output manager, generated
C, or worktree path persists.

The fixed `Vitals.hx` probe supplies the integrated invalidation proof:

| Semantic-function replay evidence | Cold prime | Warm unchanged | Warm Vitals edit |
| --- | ---: | ---: | ---: |
| Shared program revision matched | no prior generation | yes | yes |
| Cache hits / misses | 0 / 509 | 509 / 0 | 508 / 1 |
| Canonical HxcIR functions changed | baseline | 0 | 1 |
| Normal generated artifacts changed | baseline | 0 | 2 |

The edited request rebuilds exactly `Vitals.applyAttack`; its other 508
eligible functions replay, and the resulting output changes only `Vitals.c`
plus the manifest that records its new digest. All headers and the other 83 C
translation units remain byte-identical. The same probe rejects a replay miss
count larger than the canonical HxcIR changed-function count, so a future
request-local identifier leak cannot quietly turn precise invalidation back
into a module-closure rebuild.

One full-playable warm diagnostic on the contended Mac reported all 509 hits,
zero misses, and zero time in typed-body lowering, function finalization,
value coalescing, or value-plan application. The complete compile took about
12.02 seconds in that sample, down from the preceding roughly 15-second warm
diagnostic, but neither value is an uncontended p50 or p95. The attributable
result is structural: 509 body constructions disappeared while all normal
artifacts stayed byte-identical. Representation discovery, exact key
construction, HxcIR validation, CAST projection, and artifact/output work still
run and are the next measured owners rather than hidden behind this cache.
The one retained generation held 5,931,151 Haxe string code units of exact
per-function inputs and 931,570 code units for the shared program revision;
these are bounded storage counts, not UTF-8 byte or total-memory claims.

The cache retains one successful generation and replaces it only after
Reflaxe completes output ownership. The focused macro probe covers exact hit,
typed-input miss, whole-program miss, mutation isolation, aborted publication,
deleted-function replacement, disabled behavior, and fail-closed recovery when
a required current source position is absent. The ordered Haxe-server matrix
also checks cold prime, unchanged reuse, a one-function implementation edit, a
public typedef edit that invalidates the shared revision, failure followed by
successful restoration, cache-off, a second worktree, and server restart.
Machine-readable evidence names the program-wide reason and splits
program-matched misses into a missing function versus a changed exact input,
so tooling need not infer invalidation from elapsed time. Use
`reflaxe_c_test_disable_body_function_replay_cache` for the authoritative
ordinary construction path; use
`reflaxe_c_body_function_replay_cache_report` when a server test needs the
machine-readable lifecycle result.

Each lifecycle report also includes `frontendSourcePlanHits` and
`frontendSourcePlanFallbacks`. These counters distinguish functions that reuse
the frontend source plan from functions that use the ordinary fallback. The
source plan contains canonical typed text and expression positions for the
current request. It is not retained as cache authority. These counters measure
avoided duplicate printing and traversal. They do not prove an elapsed-time
improvement.

### Exact invalidation catalog and bounded server state

`npm run test:incremental-backend` answers a different question from the
full-playable timing profile: after a meaningful program fact changes, what may
the warm backend still reuse? The fixture applies one ordered mutation at a
time, compiles through one owned Haxe server where that is safe, and compares
the complete HxcIR and generated-file tree with a fresh-process request. The
tree comparison includes runtime, ABI, initialization, dispatch, symbol, and
specialization reports; a matching C file alone is not enough.

The current catalog proves these ownership boundaries:

| Edit | Required replay behavior |
| --- | --- |
| Static initializer value | Shared program still matches; rebuild the changed initializer function |
| Class hierarchy or dispatch | Shared program changes; rebuild every semantic function |
| Generic specialization set | Shared program changes; rebuild every semantic function |
| Reachable `Array` runtime use | Representation/runtime program changes; rebuild every semantic function |
| `@:c.name` on an existing C import | Replay unchanged semantic functions; rebuild the request-local import/name plan, whose generated C must match cold output |
| Compile-time define | Use Haxe's separate define context; no function from an incompatible context may hit |
| Classpath order or shadowing | Restart the exact owned Haxe server, then compare with cold output |
| Removed or renamed module | Restart the exact owned Haxe server, then compare with cold output |
| Declared external macro input | Haxe rebuilds the caller; the matching shared program permits only changed exact function inputs to miss |
| Edit followed by an editor's JSON-RPC `display/diagnostics` request | The request writes nothing and leaves the edited module in Haxe's cache; the next build still rebuilds the edited function |
| Project `--macro` that types a module early, then an edit of it | The added macro changes no compiled semantics; only the edited function misses |
| Build macro that defines a companion copying another type's metadata, then an edit of the host | Only the companion's changed function misses |
| Edit of a generic function whose instance already exists | Only the existing instance misses |

A second group exercises hazards in the generated tree itself, with no source
edit. Each warm build must still equal its fresh-process oracle
(`haxe_c-wlap.9`):

| Output hazard | Required behavior |
| --- | --- |
| A generated file edited by hand | The warm build writes the generated bytes again |
| A generated file deleted | The warm build writes it again |
| The ownership manifest replaced by text that is not JSON | The build fails, names `_GeneratedFiles.json`, and writes nothing; after the manifest is restored, the next warm build replays every function and writes the previous bytes |

Every case also compares the ownership manifest's file list with the cold
build's. Several cases also check the incremental input report, whose rebuilt
classes now come from Reflaxe's typed-since-publication token (`haxe_c-wlap.8`).
After the diagnostics request, Reflaxe's older build hook misses StableWorker
(Haxe restored it from the cache the request filled), while the token still
reports it. A separate check repeats that for a build that typed an edit and
then failed in output: the next build, with no further edit, must report
StableWorker as rebuilt and equal a fresh build. The copied-metadata companion
and the class of the edited generic function are reported rebuilt. These token
checks require the report's `server-partial` mode, because in `cold-complete`
mode every class is reported rebuilt and they would prove nothing.

The implementation-edit check also pins the rebuilt classes exactly. Haxe's
server invalidates whole modules: it retypes the edited module and every
module that depends on it, directly or through another module. Here that is
`_WorkerResult.WorkerResult_Fields_`, `ChangedWorker` (which imports it), and
`Main` (which uses `ChangedWorker`). Any extra or missing class fails the
suite and names the set it saw, so a new dependency on the edited module from
a module that does not use it cannot go unnoticed. Such a dependency comes
from a macro that calls `Context.getType` while Haxe types that module
(`haxe_c-wlap.4`).

A change to a signature-affecting define (ordinary user defines are) gives
Haxe's macro context a new signature, which resets Reflaxe's persistent state: that build is `cold-complete` and reuses no class,
so it proves a safe reset rather than the token. Haxe `@:generic` class
instances, which the build hook also misses, are not covered, because haxe.c
does not yet compile `@:generic` classes (`haxe_c-djl.39`). The token says when
a type was typed, not that one output folder holds its output, and it cannot
see an edit that Haxe itself missed, such as one in the same second as the
previous request; a step that skips a whole warm build needs its own guards for
those. A hand-edited file is rewritten, not refused: the ownership manifest
records which paths haxe.c owns but no content digests, so haxe.c treats any
owned file as replaceable. A sibling target refuses such edits instead.

Before the output hazards, three cases add a module, drop its only use while
its source file stays, and then use it again. The warm build that drops it must
delete the module's generated files, and the one that restores it must write
them again; both must equal their fresh-process oracle. Reflaxe skips stale deletion on a warm
"cached rebuild", which suits backends that regenerate only changed classes.
haxe.c passes its complete artifact set on every request, so its output writer
now clears that flag before saving (`ReflaxeOutputWriter.declareCompleteOutput`,
`haxe_c-wlap.34`). The cases also check that the module's files appear and
disappear, that Haxe restored an unchanged class from its cache (so the warm
path really ran), and that the ownership metadata says `wasCached: false`.
Before that fix, the dropped module's files stayed on disk and using it again
failed as an unowned existing file.

The early-typed case uses the earliest point that Haxe 5 allows. On Haxe 4 a
sibling target could type a module inside an initialization macro, before
Reflaxe registered its build hook, and it then kept stale output for that
module. Haxe 5 refuses typing during initialization, so the fixture's
`EarlyTyping` macro registers an after-initialization callback instead. Haxe
runs every initialization macro, haxe.c's included, before any such callback,
so Reflaxe's hook is already installed; the case asserts that Haxe reports the
module as typed again. The diagnostics case likewise asserts that Haxe restored
the edited module from its cache, which proves the request set up the hazard.
The copied-metadata and generic cases add their modules through the catalog
itself, so the shared fixture used by other typed-AST checks is unchanged.

The restart cases are a frontend safety boundary, not a lost backend
optimization. Once Haxe returns a typed program containing a stale module,
haxe.c cannot reconstruct which source the user intended. Caxecraft's
server-compatibility schema therefore hashes compiler/HXML/classpath
infrastructure and the path-only `.hx` module inventory, while deliberately
excluding ordinary game-module bytes. Method-body edits stay warm; path-set
changes replace the server before compilation.

The same change also repaired a regression exposed by this matrix. Static-field
initializer functions could mention a global before the replay prepass had
added that global to the function-free program. The prepass now registers both
the initializer's destination and every referenced ordinary Haxe static field
before it freezes the replay revision. The dedicated static-initialization
suite verifies exact-once behavior, dependency order, cycle diagnostics,
JavaScript differential behavior, and strict native C.

Persistent storage has a separate fast structural soak. It publishes 24
different two-function generations and follows each with an unchanged replay,
for 48 requests total. Every replacement retains exactly two functions and the
same complete input-text size; old generations do not accumulate. The ordered
real-server test continues to own failed-request rollback, cache-off, process
restart, and two-worktree isolation.

One contended run of the two-worker warm/cold catalog took 99.83 seconds while
an unrelated Haxe 4.3.7 process continuously used one CPU and one-minute load
was near the repository's 6.0-on-12-CPU cutoff. This is responsiveness
evidence, not the required p50/p95 budget. The catalog is a separate named CI
owner so ordinary `test:typed-ast` work does not pay for all of its cold oracles.

### Stable and fresh output paths on one server

Caxecraft writes each build into a fresh generation transaction directory,
while the other incremental probes reuse one output root.
`python3 test/typed_ast/run.py --output-path-reuse-only` (also run by
`npm run test:incremental-backend`) sends one fixed sequence to one owned
Haxe server and prints a JSON record of what each request reused, the
source, server, and output identities, and the request deadlines
(`haxe_c-w26f.5`). Measured on the pinned Haxe, one local sample,
2026-12-18:

| Request | Haxe retyped | Semantic-function replay |
| --- | --- | --- |
| Prime at the stable path | cold build | 0 of 12 functions |
| Repeat at the stable path | 0 classes | 12 of 12 |
| Fresh transaction path | all 62 classes | 12 of 12 |
| Stable path again | 0 classes | 12 of 12 |

A new output path makes Haxe type the whole program again, as for a cold
build, while haxe.c's semantic-function replay still reuses every function.
The cause is the `c_output` define that `CompilerInit` derives from the
output path. A Haxe `server/contexts` query after builds at two paths listed
two typed contexts whose defines differ only in `c_output`. Haxe keys a typed
context by a signature of the defines after the initialization macros, so
every new path gets its own context, and those contexts accumulate in a
long-running server. Every fresh-path warm build therefore pays a full
frontend retype; the fix is owned by `haxe_c-wlap.39`.

The check then changes `WorkerResult.hx` without changing its byte size or
file time. Haxe's server decides from the file time whether a module
changed, so the stable path's context keeps the old typed tree. In this run
haxe.c refused those requests with `HXC9000` and its fresh-process remedy,
leaving the previous output untouched. The refusal came from the
named-record position check: the reused typedef carried use-site positions
from the object literal in `snapshot()`, and the check had no position
record for the file's new bytes. A fresh path, whose new context typed the
file again, built the edit correctly, and after a server restart the stable
path built it too. The
check requires every request either to equal its source-matched cold oracle
in HxcIR and every generated byte, or to be refused with that remedy and
leave its output unchanged, and it requires the restarted server to build
the edit.

That refusal is not a freshness guard. A same-size, same-time edit sent to a
raw `haxe --connect` server can produce stale output, even in a file that
holds a named record: when the reused field positions still lie inside the
typedef, the position check trusts them. A review experiment showed it, with
an added record file whose edited function kept returning the old value.
Nothing tells Haxe that the file changed. Caxecraft's owned server avoids
this by sending `CompilationServer.invalidateFiles` before each build
(`haxe_c-5sd.8.4.9`); raw clients stay outside that guarantee.

### Repeated changed-source budget

On 2026-07-28, the five-run incremental profiler completed with every sample
classified as representative on the 12-logical-CPU Apple arm64 development
host. Each sample started a new owned Haxe server, so its first request had
empty frontend and haxe.c caches. It then measured one unchanged request and
one real `Vitals.hx` implementation edit in that same server:

| Request | Median | Median absolute deviation | p95 |
| --- | ---: | ---: | ---: |
| Cold-prime | 33.822s | 0.402s | 34.209s |
| Warm unchanged | 11.993s | 0.007s | 12.317s |
| One-module edit | 12.166s | 0.026s | 12.285s |

The cold-prime p95 is below the 40-second cold budget and the edited p95 is
below the initial 20-second budget. The edit still misses the 10-second
destination. The report attributes the largest remaining edited-request
exclusive owner to HxcIR representation planning at a 1.257-second median;
function preparation and replay-key construction each cost about another
second. Beads issue `haxe_c-5sd.8.4.7` owns the narrow next experiment:
reconstruct the shared representation/import/adapter/global plan from bounded
immutable contributions for frontend-reused functions, while rediscovering
every changed or uncertain function and retaining the complete program-revision
comparison and independent HxcIR validator.

A separate five-run fresh-process cold report ended just above the load cutoff,
so its 34.593-second median and 35.335-second p95 remain contended diagnostic
evidence rather than a second budget claim. It agrees with, but does not replace,
the representative cold-prime distribution.

### Walks over typed function bodies

Before the compiler builds a function, several passes read the same typed body.
Each pass answers one question, for example "does this body throw?". Every
profile span therefore also counts complete body walks (`typedBodyWalksDelta`)
and visited expression nodes (`typedNodeVisitsDelta`). Like allocated bytes, a
span's count includes its nested spans. The counts do not depend on machine
load. The profiling define compiles the counters in; an ordinary build does not
contain them.

One playable profile on 2026-12-25 (commit `691ff553` plus these counters, one
sample on a busy Mac, so the CPU times are shares and not a speed claim) had
2,208 function bodies. The compile allocated 161.0 GB in total:

| Pass | Node visits | Allocated | CPU cold |
| --- | ---: | ---: | ---: |
| Reachable graph traversal | 177,469 | 10.59 GB | 8.2 s |
| Shared-body discovery | 190,834 | 10.53 GB | 6.6 s |
| Function signatures | 76,048 | 7.58 GB | 4.6 s |
| Managed discovery | 191,370 | 4.94 GB | 3.4 s |
| Field-replacement discovery | 191,386 | 0.21 GB | 0.13 s |

Field-replacement discovery does almost nothing at a node, so its row is the
price of the walk itself. All passes together make about 14 walks per body. At
that price, merging every walk saves at most about 2 s and 3 GB. The cost is the
work at each node, mostly questions about types. Do not merge passes to save
walks (haxe_c-wlap.55).

Compare the artifact digest of a profile only with the digest of another profile
from the same kind of computer. A playable profile compiles for the desktop
platform it runs on and writes a summary runtime report. The committed playable
snapshot always compiles for Linux and writes the full report, so the two can
never have the same digest. To compare with the snapshot, run
`npm run snapshots:check -- --suite caxecraft-domain`.

### Function-build contribution inventory

The first prerequisite for a safe function-body cache is knowing what a
function changes outside its own returned HxcIR. Returning only an old
`HxcIRFunction` can be wrong when the original build also registered a C import,
introduced a collection or optional representation, created a late adapter, or
added names that later phases expect to find.

The profile therefore wraps every ordinary function build with two
shallow inventories. It first counts the shared facts, builds the function, and
then counts the same closed set again. The difference is attributed to that
function. The record separately counts function-owned HxcIR, runtime
requirements, and name requests. These are observations only: the profiler
does not retain compiler objects and does not authorize reuse.

One warm full-playable diagnostic produced the following inventory:

| Function-build observation | Count |
| --- | ---: |
| Ordinary function builds | 509 |
| Builds adding no representation/import/adapter semantics | 490 |
| Builds adding representation/import/adapter semantics | 19 |
| Builds adding only shared symbol requests | 452 |
| Shared symbol requests added during builds | 17,446 |
| Built HxcIR blocks / instructions | 5,734 / 35,050 |
| Built cleanup regions / runtime requirements | 139 / 3,645 |

The 19 semantic contributors introduced 50 imported functions, seven reached
import owners, four imported types, nine optional representations, one
`IntMap` representation, and one `StringMap` representation. No build added an
aggregate, enum, class, interface, Array, Bytes, late enum-constructor adapter,
function literal, or static callback adapter in this workload. This is useful
evidence that representation discovery is already mostly settled before body
construction, but it also identifies the exact remaining exceptions.

The result rejects a direct “reuse the old HxcIR function” cache. Most builds
still register names, and 19 builds enlarge other shared plans. A safe follow-up
must either move those discoveries into a complete pre-build plan or retain and
replay a closed, immutable contribution package alongside the function. It
must also compare exact typed input and settled program-plan identity and run
normal validation. Caching `TypedExpr`, a mutable registry, or an unexplained
subset of these effects remains out of scope.

The observed request was contended, so its 13.862s Haxe-to-generated-C wall
time is diagnostic rather than a baseline. Within that request, the 509
function-build spans contained 4.315s of typed-body lowering and 0.230s of
exclusive work not already owned by a nested body span. The profiler reported
byte-identical normal artifacts against its warm prime. Stable acceptance
evidence is the closed 509-function accounting, the zero/nonzero contribution
split, and the unchanged artifact bytes--not the wall-time number.

### Runtime feature-closure reuse

Runtime planning answers a small but important question: after direct C and
program-local helpers have been considered, which exact `hxrt` features does
this program still need, and why? The full playable supplied 4,662 independently
validated semantic reasons, but those reasons selected only a small set of root
features. Every root reaches a fixed *dependency closure*: the root feature
plus all of the features it depends on, directly or indirectly.

The earlier planner walked that same closure once per reason. It also kept a
hash map beside every feature and dependency edge to detect duplicate reason
IDs. After propagation, it sorted each large reason-ID array again. Those
defenses were unnecessary at this phase: canonicalization has already proved
that every reason ID is globally unique and put the reasons in deterministic
UTF-8 order.

The planner now validates and traverses each distinct root closure once per
compiler request. It then appends each canonical reason ID once to the
de-duplicated features and edges in that settled closure. The resulting arrays
are already in their final order, so projection copies them without another
large sort. This is request-local immutable planning work, not a cross-build
cache. Policy, environment, availability, dependency, reason, diagnostic, and
runtime-free checks remain in place.

Stable nested profiler spans separate catalog construction, direct-evidence
projection, HxcIR requirement reconciliation, reason canonicalization,
dependency propagation, and final plan projection. A focused diamond-graph
fixture proves that a dependency reached by two paths still receives each
reason exactly once and that reversing input discovery cannot change the plan.

The before and after samples below used the same full playable on a
**contended host**, so they are diagnostic attribution rather than a release
benchmark. Both emitted the same 225 normal artifacts with SHA-256 tree digest
`65d62650fe99b2fcac78ffe9e4a66293e2ab3b11f352be89c44ecff06db4749d`.

| Measured runtime-plan value | Before | After |
| --- | ---: | ---: |
| Dependency propagation, CPU | 0.590s | 0.011s |
| Dependency propagation, cumulative allocation | 2.45GB | 0.034GB |
| Final plan projection, CPU | 0.525s | 0.006s |
| Final plan projection, cumulative allocation | 2.27GB | 0.014GB |
| Complete feature closure, cumulative allocation | 5.36GB | 0.69GB |
| Complete target request, CPU | 20.810s | 20.189s |
| Complete request cumulative allocation | 78.82GB | 74.15GB |

Requirement reconciliation now owns most of the remaining broad runtime-plan
cost at about 0.48s and 1.91GB in this sample. It independently proves that
source-side runtime requests and validated HxcIR observations agree, so it must
not be skipped merely because closure projection is now cheap. Any further
change needs narrower attribution inside that proof.

### Native SHA-256 on Eval

The interpreted SHA-256 was the largest single cost in the hosted per-method
profile of a cold Caxecraft build: about 18 s (run 50360896866). The owner
chose a native hasher with an interpreted fallback (`haxe_c-wlap.33`), and
`haxe_c-wlap.26` added it; `docs/architecture.md` describes the helper and its
limits. Compile times therefore depend on whether `python3` (or `python`) is
available on the build host, while every digest and artifact stays identical.

Each profiled request records five deterministic counters:
`digest.native-sha256-calls` and `digest.native-sha256-bytes` for inputs the
helper hashed, `digest.eval-sha256-calls` and `digest.eval-sha256-bytes` for
inputs hashed in Eval (inputs under 1,024 bytes, and every input when no helper
was available), and `digest.native-sha256-helpers` for helpers started. The
saving itself must be read from a hosted profile; no timing claim is made from
a loaded local host.

### Memory cleanup of the Haxe process

Haxe is an OCaml program, and this compiler runs inside it. OCaml puts new
objects into a small area and cleans that area each time it is full. The area
starts with 2 MB, while one cold build of the runtime-level-loader program
allocates about 53 GB. Before `haxe_c-wlap.64`, 23.5 percent of the processor
samples of such a build were inside this cleanup.

For a C build, `CompilerCollector` therefore sets two values before Haxe loads
the rest of the compiler:

- the area for new objects has 32 MB instead of 2 MB;
- the cleanup of older objects waits longer (`space_overhead` 200 instead of
  120).

Your own choice wins. If `OCAMLRUNPARAM` or `CAMLRUNPARAM` is set and not empty
when Haxe starts, the compiler changes nothing. A compile server started without
these variables keeps the new values until it stops, also for builds of other
targets. The values change speed and memory use, not results. They do not touch
the garbage collector of generated C programs.

Measured on macOS with the runtime-level-loader program, cold, on a busy
computer (2026-12-26), in six pairs that took turns. The pairs ran on an earlier
version of the other speed changes of that day. Linux was not measured.

| | Before | After |
| --- | ---: | ---: |
| Instructions | 271.7 to 288.2 billion | 262.5 to 267.8 billion |
| Highest memory use of the process | 1.49 to 1.52 GB | 1.43 to 1.47 GB |

All twelve builds wrote the same 241 files. Processor time was lower in each
pair, but the two ranges overlap, so this section claims no time saving.

One pair with the whole game, in single-request mode, gave 525 equal files. The
highest memory use was 2.70 GB before and 2.35 GB after, and the instructions
were 525.1 and 510.6 billion. Processor time was not lower: 71.8 and 76.2
seconds, on a busy computer. One pair is too little to claim a faster build of
the game.

Four such compiles of the level loader at the same moment needed together, in
two rounds (the values were set through `OCAMLRUNPARAM` here, which has the same
effect):

| Area for new objects | Highest memory use of all four together |
| --- | ---: |
| 2 MB, as before | 5.97 and 5.98 GB |
| 8 MB | 6.05 and 6.09 GB |
| 32 MB | 5.72 and 5.64 GB |

The second round with 32 MB ran about eight hours after the others.

An area of 8 MB lost because it saved fewer instructions and needed the most
memory.

A compile server was measured too, because it keeps the values after a C build.
Two servers got the same requests: one C build, one C build that fails, then six
JavaScript builds. One server had the raised values, the other had OCaml's own.
Two rounds gave this:

| JavaScript builds after the C build | OCaml's own values | Raised values |
| --- | ---: | ---: |
| Instructions for each build | 2.73 to 2.88 billion | 2.51 to 2.69 billion |
| Memory of the server after all builds | 310 and 314 MB | 379 and 390 MB |

All builds wrote the same JavaScript file. So the values stay raised in
the server until it stops. In this small test the server held 65 to 80 MB more.
A server with more live data can hold more, because `space_overhead` is a
percentage of the live objects; that was not measured.

### Eval cost rules for compiler code

The compiler runs inside the Haxe 5 Eval interpreter, so ordinary-looking
Haxe can cost far more than on a compiled target. These rules come from
measurements on the pinned Haxe (5.0.0-preview.1 Eval, macOS arm64, CPU time,
one sample on a host at load about 22, 2026-12-17). Treat the numbers as
relative costs, not budgets. The hosted per-method profile above decides what
to fix first; these rules say how to fix it and what to avoid in new code
(`haxe_c-wlap.4`).

| Operation | Measured cost |
| --- | ---: |
| One static method call in a loop | about 60 ns per call (127 ns per iteration with the call, 68 ns inlined) |
| `haxe.io.Path.normalize` on a clean relative path | about 7 µs per call |
| `Map<String, V>.get` with 10,000 keys | about 0.28 µs |
| `ObjectMap.get` with 1,000 keys | about 4 µs |
| `ObjectMap.get` with 10,000 keys | about 44 µs (grows with the key count) |
| Anonymous record allocation | about 0.16 µs |
| Closure creation and call | about 0.24 µs |
| `Ref.get()` on a small class or a core abstract such as `Int` (2026-12-18, macro probe) | about 5–10 µs |
| `Ref.get()` on the `haxe.ds.Map` abstract | about 100 µs (every cast and operator field is rebuilt) |
| `Ref.toString()` on any of those references | about 0.1–0.25 µs |

1. **Never key a compiler map by object identity.** On this Eval,
   `ObjectMap` (what Haxe uses for a `Map` keyed by a class instance) has a
   constant hash, so every lookup scans all keys and a whole-program pass
   becomes quadratic. Key by a stable string or ID instead.
   `test/governance/test_eval_cost_rules.py` rejects an `ObjectMap`, or a
   `Map` keyed by a typed-AST object, in `src/reflaxe/c`.
2. **Do not call a helper once per character.** A call costs more than the
   comparison it wraps. Make the character tests `inline`, as
   `CIdentifier.isIdentifier` does, or match a whole string natively.
3. **Answer a pure question once per owner.** When a result depends only on
   its input and on data that cannot change while the owner lives, cache it
   in that owner, as `HxcIRManagedRootPaths.collect` does per program. Key the
   cache explicitly; the interpreter's text for a deeply nested enum value is
   truncated and so is not unique.
4. **Skip expensive normalization for values already known clean.**
   `HaxeSourceSpan` returns an already-clean logical path without calling
   `Path.normalize`. Check what the skipped function really does first:
   `Path.normalize` moves a `/` that comes before a `:`, so paths with a colon
   still take the full route.
5. **Mind the all-sources gate.** `npm run test:all-sources` also compiles the
   compiler's own modules through haxe.c and pins the first unsupported
   construct. A native `EReg` or a static `Map` field added to such a module
   moves that boundary, because haxe.c does not admit them yet. Prefer
   `inline` helpers or per-owner caches there, or keep an Eval-only fast
   path behind `#if (macro || eval)` with a plain fallback in `#else`. The
   compiler itself, and the gate's Eval lane, run the fast path; the gate's
   haxe.c lane only type-checks and lowers the `#else` branch, so keep that
   fallback in its plain reference form. `CSymbolRequest.containsControl`,
   `HxcIRValidator.hasControlCharacters` and `CSymbolRegistry.isCKeyword`
   do this.
6. **Compare a declaration's path without reading the declaration.**
   `Ref.get()` builds a fresh description of the declaration on every call;
   for an abstract that includes every cast and operator field. It also
   finishes building a class that is not built yet, which `Ref.toString()`
   does not. When code only needs the package and name, compare
   `Ref.toString()`, which prints them as `pack.Name` (for example
   `haxe.ds.StringMap`, or `String` for a top-level type):
   `CBodyTypedMapRecognition.familyForMapType` and
   `CImportRegistry.valueType` do this. Read the declaration once, into a
   local, when metadata or fields are needed.
   When code often needs one small answer that the name does not give, such as
   "is this class an interface?", ask `CDeclarationFacts`. It reads each
   declaration on the first question and keeps text, numbers, and Booleans for
   one compilation (`haxe_c-wlap.62`).
7. **Keep regular-expression `map` away from long texts.** The pinned
   Eval's native `EReg.map` with a global (`g`) pattern re-checks that the
   rest of the text is valid UTF-8 at every match, so its cost grows with
   the number of matches times the remaining text, which is quadratic when
   matches are spread through a long text: about 75 ms on one
   139,000-character printed function. When a
   pattern cannot match across a line break, map blocks of whole lines, as
   `TypedFunctionSourceProvenance.canonicalTypedExpressionText` does. A
   single `match` does not have this cost.
8. **Write `"x " + name` instead of `'x ${name}'` in `src`.** A braced insert
   slows every build, also when the line never runs. See
   [Stock Haxe macro string processing](#stock-haxe-macro-string-processing).
9. **Measure before and after on a hosted runner.** Use
   `npm run profile:caxecraft-compiler -- --eval-methods` (or the
   compile-baseline workflow) and compare call counts and self time. Do not
   claim a saving from a loaded local host.

`haxe_c-wlap.4` also named `Context.getType` during generation as a source of
false typing dependencies. On the pinned Haxe it is not: Reflaxe generates
after typing, under Haxe's null module, which records no dependency. A probe
(2026-12-18) called `Context.getType("C")` from `onAfterGenerate`, and
editing `C` retyped nothing; the same call in another class's build macro
made the same edit retype that class and its users. Only a call made while
Haxe types a module adds a dependency.

### Allocation-free UTF-8 ordering on Eval

Compiler output must use one deterministic order even when source discovery,
map iteration, or the host machine changes. Many phases therefore sort module
paths, semantic IDs, generated paths, runtime facts, and diagnostic evidence by
their UTF-8 bytes. The earlier implementation repeated a byte comparator in
many owners. Each comparison converted both strings to new `Bytes` buffers;
an `O(n log n)` sort then performed that allocation thousands of times.

[`CUtf8Order.hx`](../src/reflaxe/c/CUtf8Order.hx) now owns this one ordering
rule. Haxe Eval stores compiler strings as UTF-8 and its native String
comparison produces the same lexicographic order, so the compiler can compare
those existing strings without allocating temporary buffers. Other Haxe hosts
retain an explicit byte walk. A focused differential check uses ASCII and
two-, three-, and four-byte Unicode values to compare the Eval shortcut with an
independent byte comparator. Existing reversed-discovery and raw-byte artifact
tests still own the complete output-order contract.

The first measured migration covered the largest lowering, validation,
project, runtime, naming, and output owners; the completed migration then moved
the remaining compiler comparators to the same owner. These are one-sample
diagnostics, not a stable benchmark: the first migrated sample met the
profiler's representative-host threshold, while the before and completed
samples were contended. Every sample produced the same 227 normal artifacts
with SHA-256 tree digest
`64c1a39e1e8814fc8f0146bbef0acdccfd9a266ba71b2dde5cb91da296515bb1`.

| Full-playable warm-profile value | Before | First migration | Complete migration |
| --- | ---: | ---: | ---: |
| Target CPU | 19.660s | 18.006s | 18.126s |
| Cumulative allocation reported by Eval | 73.728GB | 69.587GB | 68.339GB |
| Maximum observed resident memory | 1.571GB | not recorded here | 1.437GB |
| Haxe-to-generated-C wall | 20.186s | 18.717s | 18.759s |

The completed migration removed about 5.39GB of cumulative temporary
allocation from this request. That decrease is the important structural signal:
the migrated sort callbacks no longer create byte buffers. Wall-time and CPU
direction remain useful diagnostic evidence, but comparable uncontended
repetitions are still required before publishing a percentage speedup or
regression budget.

### Reusing exact nominal body-value plans

Typed-body lowering repeatedly asks what C representation one Haxe value needs.
For an exact, non-generic class or interface such as `GameSession`, that answer
is the same at every field, parameter, local, and expression that mentions the
type. The older path still replayed alias, callable, collection, primitive, and
nominal classification before reaching the already-canonical class or
interface registry.

`CBodyAggregateRegistry` now keeps the resulting immutable value plan for the
rest of the compilation request. This is deliberately a narrow cache, not a
shortcut around type checking:

- exact `TInst` class and interface types may reuse the plan;
- core `Array`, generic instances, imported or extern types, enums, typedefs,
  abstracts, `Null<T>`, and unresolved types continue through the complete
  classifier; and
- the cache stores only the wrapper around the registry-owned representation.
  It does not suppress a use-site diagnostic or create a second class layout.

The full-playable profile records cache hits and first-time plans so a future
change cannot mistake an unused cache for an optimization. The before and after
samples below were both collected on a contended host, so wall time is not used
as proof. Both produced the same 227 normal artifacts with SHA-256 tree digest
`64c1a39e1e8814fc8f0146bbef0acdccfd9a266ba71b2dde5cb91da296515bb1`.

| Full-playable warm-profile value | Before | Exact nominal reuse |
| --- | ---: | ---: |
| Nominal classifications | 5,470 | 5,470 |
| Nominal-classification CPU | 0.935s | 0.747s |
| Exact nominal cache hits / first plans | not recorded | 3,463 / 32 |
| Complete request cumulative allocation | 68.339GB | 67.595GB |
| Complete request CPU | 18.126s | 18.214s |
| Haxe-to-generated-C wall | 18.759s | 18.920s |

The owned nominal work fell by about 188ms, or 20%, and Eval reported about
745MB less cumulative allocation. The broad request CPU and wall values moved
in the opposite direction by less than the variation expected from the
recorded host contention; they remain diagnostics rather than a publishable
end-to-end speed claim.

### Ruling out specialization and coercion comparison

After the safe type-plan caches above, typed-body lowering still accounted for
about 4.4s of CPU. Two high request counts looked suspicious: applying a
function's generic specialization 28,907 times and comparing HxcIR types during
25,150 coercion checks. The profiler now measures the CPU inside those exact
operations, but only when structured profiling is enabled. Normal compilation
does not read the clock for either operation.

One full-playable warm profile on a contended host measured:

| Typed-body operation | Requests | CPU |
| --- | ---: | ---: |
| Apply the current generic specialization | 28,907 | 12ms |
| Serialize and compare coercion HxcIR types | 25,150 | 23ms |
| All recorded type-family classification | 21,722 | 1.291s |
| Source-position conversion | 35,914 | 403ms |
| Complete typed-body lowering | 45,454 source nodes | 4.382s |

The build retained the exact 227-artifact SHA-256 tree digest
`64c1a39e1e8814fc8f0146bbef0acdccfd9a266ba71b2dde5cb91da296515bb1`.
An attempted object-identity shortcut covered 8,727 coercions but reduced the
phase's 14.3GB cumulative allocation by only about 11MB, so it was removed.
The remaining time is distributed through real expression-to-HxcIR
construction and its ownership, lifetime, instruction, and provenance
bookkeeping. A future optimization must attribute one of those owners rather
than treating the two large request counts as cost by themselves.

### Closed generic owner test boundary

The generic-specialization suite now proves closed class and abstract owners
across split, package, and unity output. It also proves that multiple reachable
instance targets fail closed. These checks require six independent generated-C
builds in addition to the existing specialization matrix.

One complete local run took about 450 seconds on a shared host. This is a
timeout-sizing observation, not a compiler performance baseline. The fixture
catalog and central snapshot post-update validator therefore give this
exhaustive owner 600 seconds. A run near that ceiling requires decomposition
or optimization; it must not receive another timeout increase without new
evidence and an owning Beads issue.

Vector and List changes use
`python3 test/differential/vector-list/run.py --toolchain clang` as their narrow
owner. The command took about 90 seconds on the same shared host and proves the
Eval/generated-C behavior, reports, native C, C++ header use, sanitizers,
runtime plans, and linked symbols needed for those two standard-library types.
Run the exhaustive generic-specialization owner once at the task boundary; do
not repeat it merely to rediscover evidence already produced by the focused
Vector/List owner.

### Span-lowering compiler-process reuse

The measured time belongs to that feature's exhaustive **test suite**, not to a
single lowering pass or a typical user build. Before `haxe_c-xge.26`, its
runner started 87 independent Haxe processes: 18 report/determinism renders, 36
negative fixtures, two invalid-configuration fixtures, seven
production/determinism builds, and 24 bounds-abort builds. It then ran its
GCC/Clang optimization and sanitizer matrix.

The optimized runner keeps every coordinate and assertion but now performs 54
Haxe requests: 8 retained cold requests and 46 ordered requests through one
isolated compiler server. Together, those paths load the compiler executable 9
times rather than 87. The request topology is executable and fails if a future
edit accidentally changes those counts.

Two changes remove duplicated semantic work:

- one typed fixture now produces all six profile/build HxcIR reports using a
  fresh compiler context for each coordinate, so normal, repeated, and reversed
  discovery require three cold compilations instead of 18; and
- one reachable bounds program per profile/build coordinate contains all four
  local/parameter and upper/negative failure paths. A typed native selector
  links and runs each path separately, proving the correct branch marker,
  `abort()` failure, strict C, and zero `hxrt` symbols with six Haxe builds
  instead of 24.

The exact report renders remain cold because the pinned Haxe compiler's cached
typed tree can retain a narrower—but semantically equivalent—source position
for a one-expression body. Exact HxcIR source locations are evidence, so the
runner does not normalize that difference away. Negative, configuration,
production, repeat, and bounds requests use the serial warm server while
retaining representative cold requests. That ordered sequence remains a
request-leakage test and is intentionally not internally parallelized.
Beads issue `haxe_c-xge.27` owns the source-anchor follow-up.

The first full intermediate topology (72 requests, before bounds batching)
completed locally in 145,336ms. The final 54-request topology completed on the
same checkout and machine in 91,226ms and passed all native checks. The older
285,042ms number above was captured under four-worker contention, so it is not
an apples-to-apples wall-time ratio; the process/load counts are the stable
structural comparison. The final isolated sample is below the initial two-minute
focused-lane objective, while hosted timings still require their own sample.

`test/span-lowering` accepts `--timing-report` through its Python runner. Its
path-free report conforms to
[`span-lowering-timing.schema.json`](specs/span-lowering-timing.schema.json) and
accounts for phase time, cold/warm transport, exit codes, compiler loads, and
total wall time even on a handled failure.

Four simultaneous shards also made the span command about 39 seconds and the
Caxecraft command about 50 seconds slower than an earlier two-worker sample.
That observation is why local execution is now resource-aware: an idle machine
gets the faster four-shard wall time, while a busy machine stops adding pressure.
GitHub shards run on separately provisioned runners and require their own
comparable timing series before budgets are enforced.

Timeouts are containment:

- each isolated toolchain shard has a 30-minute hard ceiling while the new
  baseline is collected;
- the aggregate has a 5-minute ceiling because it performs no compiler work;
- a shard approaching its ceiling requires an owning issue and decomposition
  or optimization, not another silent timeout increase.

### Consolidating Caxecraft host entry points

Caxecraft behavior tests used to have one Python launcher per mechanic even
when each launcher performed the same work: start pinned Haxe, repeat under a
second locale, compare a small success line, and scan reusable Haxe for target
dependencies. The behavior assertions were already Haxe-owned. Six launchers
for inventory, gameplay, the editor, CaxeFlow, the CaxeMap model, and CaxeMap
determinism now use cases in the existing `run_haxe_c_test.py` runner. Their npm
command names and Haxe programs remain unchanged.

The change removes six command files. In the reviewed commit tree, Caxecraft
falls from 22 to 16 tracked Python files and from 16 to 10 distinct Python
files behind its npm command surface. Total tracked Caxecraft Python source
falls from 17,606 to 17,347 lines even after adding the shared case
descriptions.

The same six focused npm commands took 11.30 seconds before the change. An
initial after sample took 14.29 seconds while host load was 15.82 on 12 logical
CPUs and several unrelated Haxe targets were compiling. Review also found that
the first shared implementation needlessly repeated compiler-pin and HXML
argument resolution for scenario-determinism samples. That duplication was
removed: the final command topology keeps the previous cold, locale, negative,
and warm-server request counts. The model/codec command also retains its
ordinary checkout Haxe-shim path; it measured 1.44 seconds under heavy load
against the 1.42-second baseline. The contended pre-fix sample proves only that
the commands completed. The corrected topology took 14.76 seconds while load
remained about 14 on 12 logical CPUs, so that sample is also diagnostic only.

The host did not reach the predeclared representative threshold in two bounded
waiting periods, even after unrelated compiler/test process trees were paused.
Rather than weaken that threshold, the final review executed each deleted
launcher directly from `HEAD` and its replacement back to back against the same
checkout and contention. All six pairs passed. Their old paths totaled 14.90
seconds wall time and 11.38 seconds combined user/system CPU time; the shared
paths totaled 13.71 and 10.95 seconds respectively. This paired evidence shows
that consolidation did not materially slow the focused commands. It is not an
absolute speedup claim, because the one-minute host load ranged from 19.35 to
23.20 on 12 logical CPUs. The specialized asset, content-pack, localization,
graphical Pilot, native C, and sanitizer owners remain separate because they
observe boundaries that Eval cannot.

## Optimization sequence

1. **Partition without weakening.** Keep the serial reference lane, run five
   isolated CI shards, and verify exact partition coverage. This is implemented.
2. **Measure each suite.** Stable per-command/shard timing reports are
   implemented. Collect at least three cold hosted samples before setting
   `p50`/`p95` thresholds.
3. **Remove duplicate snapshot computation.** Beads issue `haxe_c-xge.25` owns
   the implemented focused-owner/catalog split and independent scheduled cold
   audit described above. Parallel execution alone did not count as this step.
4. **Admit local concurrency by declared isolation class.** Five shard-level
   declarations and conservative bounded local execution are implemented;
   individual suite commands remain serial within each shard.
5. **Optimize setup and caches.** Cache only content-addressed artifacts keyed
   by the reviewed Node/Haxe/Reflaxe/native locks. Retain scheduled or release
   cold-cache evidence.
6. **Enforce regression budgets.** Once baselines are stable, fail or require an
   explicit reviewed override for meaningful wall-time, memory, generated-size,
   or runtime regressions.

## Non-goals

- skipping a slow semantic, snapshot, sanitizer, ABI, platform, or security
  gate;
- trusting stale generated output or an unverified cache;
- making every helper a CI job regardless of setup cost;
- hiding failures behind a successful aggregate;
- changing compiler behavior merely to make the harness faster.
