# Upstream status: the P2900 + P4451 + P3097 PR stack

Handoff document for the commits being readied as upstream llvm-project
PRs.  It describes what each PR is, where it comes from, whether it builds
and passes on its own, and what is still owed before it can be posted.
Nothing here has been posted; posting is the maintainer's decision.

*Status as of 2026-12-04 (M6d): `contracts-p3850-working` at the commit
carrying this document (code identical to the installed `759ff549a959`),
base `upstream/main` `90d1fabfcc3f` (2026-11-23).  Generated SHAs change on
every `generate`; the refs and entry ids below are the stable names.*

*Verification, honestly stated: the stack levels were last built and fully
tested at M6b (`-working` `366ca7558b26`; S7 and S8 also at M6a), with
these `--clang-full` results per level (Contracts tests in brackets): S1
54,685 / 49,533 / 27 XFAIL / 0 fail (26), S2 54,765 / 49,608 (83), S3
54,905 / 49,744 (210), S4 54,986 / 49,817 (283), S5 55,018 / 49,849 (315),
S6b 55,167 / 50,015 (481), S7 55,182 / 50,030 (496), S8 55,231 / 50,079
(545).  The M6d commits -- `3ec4681b463e` (the bytecode interpreter does not
re-report a stored initializer's observed violations; 1090, S4),
`63b202c169f5` (a postcondition check carries the postcondition's debug
location; 1100, S5, and its observe/enforce test in S6b), `9fa9c5958e38`
(internal constants [basic.def.odr] allows in predicates across module
files; 1060/1062, S2), `e901f01c6f37` (test comments reworded with line
counts kept; every level), `759ff549a959` (tracker triage) -- were verified
on `-working` only: `--all` 2200 / 2160 / 40 XFAIL / 0, `--clang-full`
58,224 / 53,032 / 67 XFAIL / 0, `--libcxx std/contracts` 10/10,
`--libcxxabi contracts` 8/8, `--bytecode` 70 failures + 3 XPASS watch tests
(all triaged in open-issues/clang-617, none P2900).  The stack levels were
not rebuilt after them (the Space expired); the M6d changes reach S2 (code),
S4 and S5 (code) and every level's tests, so each level needs a rebuild and
`--clang-full` before posting.*

## How the PRs are produced

The PRs are the first commits of the generated branch `contracts-p3850`,
which `bin/clang/branch_history.py generate` rebuilds from
`contracts-p3850-working` and the mapping in this directory.  Everything
after them (the rest of P3850: libcontracts, P3595, P3400, P3098, P3099,
P3100, P4405, ...) is built on top of the same tree, so it stays
compatible by construction.

* **Refs.**  `generate` writes branches named in `refs.md`, each pointing
  at the last commit of one PR in `contracts-p3850`:
  `p2900-upstream/fix-<name>` at each of the eight upstream fixes, and
  `p2900-upstream/S1` .. `S5`, `S6a`, `S6b`, `S7`, `S8` at each stack PR
  boundary.  They are rebuilt (new SHAs) on every `generate` and are
  published on the bbgithub mirror (`bbgh`) alongside `contracts-p3850`.
  * **They are cumulative.**  A ref's history holds everything before it,
    so the ref itself is the tree to build when testing that PR on its own,
    and one PR's content is the range from the previous ref:
    `git log --oneline p2900-upstream/S2..p2900-upstream/S3`,
    `git diff p2900-upstream/S2 p2900-upstream/S3`.  S1's range starts at
    `p2900-upstream/fix-prefix-map-precedence`, because the eight fixes come
    first.
  * **Posting one upstream fix:** each fix is a single commit that depends
    on no other; cherry-pick that commit (`p2900-upstream/fix-<name>`'s tip)
    onto upstream `main`.
  * **Without the refs:** `refs.md` maps each ref name to a mapping entry
    id; that entry's commit in `contracts-p3850` carries the `subject:` from
    the entry's frontmatter (`branch-history/<band>/<id>.md`), so
    `git log --oneline --reverse <upstream-base>..contracts-p3850` and the
    subjects identify every boundary.
  * This document and the rest of `branch-history/` are not part of any
    PR: they belong to the last, fork-only commit of `contracts-p3850`
    (and are in `contracts-p3850-working`), so read them there, not at a
    ref.
* **Scaffolds.**  Where a PR cannot build without something a later PR
  supplies, the mapping carries a scaffold patch
  (`scaffolds/<entry>/<name>.patch`, format in `scaffolds/README.md`) that
  the named owner entry removes.  `check` refuses an ownerless or stale
  scaffold, and the final tree always equals `-working`.
* **Building a level.**  The `clang-upstream` Space role builds a detached
  worktree checked out at a ref (see the clang-dev skill, "building a stack
  level").  A level is green when it builds and `--clang-full` has 0
  failures with that level's own tests.
* **Each upstream PR is one squashed commit**, so a PR may contain several
  mapping entries; only PR boundaries need to build.
* **Generated files.**  libc++'s feature-test-macro generator outputs
  (`<version>`, the version tests, `FeatureTestMacroTable.md`) are derived:
  each entry that declares `regenerates: [libcxx-ftm]`
  (`generators.md`) adds its paper's table entry and `generate` reruns the
  generator on that commit's tree, as an upstream libc++ PR would.  1160
  (S6a) carries only `__cpp_lib_contracts`; later papers' macros arrive with
  their papers (P4451's raised value with 1500, S7).

## Upstream fixes (independent of contracts)

Defects in upstream found while implementing contracts.  Each is its own
commit, depends on no other, and is meant to be posted on its own (the
fix refs are cumulative, so post a fix by cherry-picking its commit).
Built and tested together at `p2900-upstream/fix-prefix-map-precedence`:
clean Release build, each fix's tests pass, `--clang-full` 54,658
discovered / 49,506 pass / 27 XFAIL / 0 fail.

| Entry | Subject | Non-test +/- | Tests | Status |
|---|---|---|---|---|
| 0110-constexpr-vbase-lifetime | [clang][ExprConstant] Diagnose a virtual base conversion of an object outside its lifetime | +26/-4 | +108 | ready |
| 0120-coroutine-param-restore | [clang][CodeGen] Restore coroutine parameters after the body is emitted | +12/-2 | none | no upstream-observable test exists; reviewers may ask for one |
| 0130-typedef-trailing-requires | [clang][Parse] Reject a trailing requires-clause on a typedef of function type | +4/-1 | +150 | ready |
| 0140-noexcept-array-filler | [clang][Sema] Account for the array filler in noexcept of an initializer list | +11/-1 | +29 | ready |
| 0150-libcxx-tidy-extra-header | [libc++] Do not register an empty extra-header regex in header_exportable_declarations | 0 | +10 | its test is UNSUPPORTED in our build (no clang-tidy plugin); upstream CI exercises it |
| 0160-libcxx-std-module-chrono | [libc++] Export the chrono_literals using-directive from the std module | +9 | +56 | ready (tests are libc++ std-module tests) |
| 0170-sanitizer-prefix-map | [clang][ASan] Remap the filenames sanitizers embed with -ffile-prefix-map | +32/-7 | +109 | ready (tests in clang/test/CodeGen and compiler-rt asan/ubsan) |
| 0180-prefix-map-precedence | [clang][test] Pin how -ffile-prefix-map and -fmacro-prefix-map combine for __FILE__ | 0 | +44 | ready (test only) |

## The stack

| PR | Ref | Entries (commits) | Non-test +/- | Status |
|---|---|---|---|---|
| S1 options, tokens, parser | `p2900-upstream/S1` | 1000 options/tokens/diagnostics; 1010 driver (explicit `-fcontracts` only); 1015 parser + late parsing | +1747/-46 | **green**: `--all` 20/20, `--clang-full` 54,679 discovered / 49,527 pass / 27 XFAIL / 0 fail.  Scaffold `1015/parse-only` (owner 1060): predicates are checked and discarded, and a compilation that generates code is rejected at the first contract (E259) |
| S2 AST, attachment, serialization | `p2900-upstream/S2` | 1020 AST nodes; 1060 attach/validate/redeclarations; 1062 serialization | +3906/-165 | **green**: `--all` 73 pass / 5 unsupported, `--clang-full` 0 fail.  Scaffolds `1060/codegen-not-yet-implemented` (owner 1100), `1060/constexpr-not-yet-implemented` (owner 1090) |
| S3 predicate checks, templates, lambdas | `p2900-upstream/S3` | 1065 checks; 1070 predicate scope; 1080 templates; 1085 lambdas | +2385/-96 | **green**: `--all` 191 pass / 9 unsupported, `--clang-full` 0 fail |
| S4 constant evaluation, `-fcontract-evaluation-semantic` | `p2900-upstream/S4` | 1090 | +2301/-111 | **green**: `--all` 256 pass / 17 unsupported, `--clang-full` 0 fail, bytecode interpreter agrees |
| S5 CodeGen: ignore and quick_enforce | `p2900-upstream/S5` | 1100 | +983/-20 | **green**: `--all` 274 pass / 17 unsupported, `--clang-full` 54,973 / 49,804 / 27 XFAIL / 0 fail.  Scaffold `1100/not-yet-implemented` (owner 1170): observe/enforce, including the default enforce, are rejected; tests pass `=ignore` / `=quick_enforce`.  Itanium ABI only |
| S6a libc++abi runtime, `<contracts>` | `p2900-upstream/S6a` | 1160 libc++ `<contracts>`, `<__contracts/abi.h>`; 1165 libc++abi runtime (EricWF's shared `contracts_runtime.ipp`, credited) | +839/-4 | **green**: libc++abi `contracts/` 8/8 (data blocks built by hand), libc++ `std/contracts` 1/1 and the generated `contracts.version`/`version.version` tests 2/2, x86_64 Linux ABI list matches; `--all` 274 pass / 17 unsupported (no Clang test of its own: those compiling against `<contracts>` need 1170's `contracts-libcxx` probe), `--clang-full` 54,973 / 49,804 / 27 / 0.  Nothing reaches the runtime from compiled code yet |
| S6b observe/enforce CodeGen, end-to-end tests | `p2900-upstream/S6b` | 1170 observe/enforce CodeGen, handler alias, C++26 driver implication, `__cpp_contracts`; 1180 end-to-end tests | +428/-14 | **green**: `--all` 416/416, none unsupported (the 17 handler-signature, `%libcxx_flags` and run tests unsupported at S4-S6a now run, as do the Runnable and matrix run tests); `--clang-full` 55,098 / 49,946 / 27 / 0; libc++ `std/contracts` 2/2 (`violation_handler.pass.cpp` runs) + version tests 2/2; libc++abi `contracts/` 8/8 |
| S7 P4451 | `p2900-upstream/S7` | 1500 | +558/-9 (incl. the regenerated libc++ feature-test-macro files; tests +916/-8) | **green** (M6a): `--all` 431/431, `--clang-full` 55,113 / 49,961 / 27 XFAIL / 0; libc++ `std/contracts` 2/2 + version tests 2/2 (P4451's raised `__cpp_lib_contracts` 202611L under `__clang_contracts_p4451`); libc++abi `contracts/` 8/8.  C++26 implies `-fcontracts-p4451` and `__cpp_contracts` is 202611L (E220, E222; `p4451-cxx26.cpp`, `p4451-ftm.cpp`).  The driver forwards `-f[no-]contracts-p4451` here.  Scaffold `1500/terminating-resolver` (owner 2400).  Ref also contains 1200 (clang-format), which is independent and posted separately |
| S8 P3097 | `p2900-upstream/S8` | 1600 | +725/-11 (tests +2,144) | **green** (M6a): `--all` 480/480, `--bytecode` 477/480 (the three failures are CLANG-617's non-contracts UB test and two upstream CLANG-962 aborts; every P3097 test agrees with the tree evaluator, E252), `--clang-full` 55,162 / 50,010 / 27 XFAIL / 0; libc++ `std/contracts` 2/2 + version tests 2/2; libc++abi `contracts/` 8/8.  C++29 implies `-fcontracts-p3097`, `__cpp_contracts` 202612L (E222; `p3097-cxx29.cpp`).  Constant evaluation checks the interface contracts in both evaluators.  Scaffold `1600/no-umbrella-option` (owner 2900) |

Posted separately, outside the stack: **1200** `[clang][contracts][P2900]
clang-format support for contract assertions` (+579/-4; depends on nothing
in the stack).

## What a reviewer will meet

* Contracts are enabled by `-fcontracts` (1010); the driver enables them
  for C++26 only from S6b (1170), the first PR whose code runs with the
  default semantic, and `__cpp_contracts` is first predefined there too.
* A PR never accepts silently what it cannot yet do: contracts reaching
  CodeGen are "not yet implemented" until S5 (ignore, quick_enforce) and
  S6b (observe, enforce), and at S1 a compilation that generates code is
  rejected at its first contract; constant evaluation of contracts arrives in S4.
* `-fcontract-evaluation-semantic={ignore,observe,enforce,quick_enforce}`
  arrives in S4, default `enforce` (the draft's recommended practice).
* The base names only P2900: later papers' semantics, `ContractStmt`
  slots, parser hooks and diagnostics are added by their own bands.  A
  contract's semantic is resolved once, stored on the `ContractStmt`, and
  read from there.
* A function's contract specifier is stored in `DeclaratorDecl::ExtInfo`
  and owned by its first declaration; other declarations (including a
  definition that omits the contracts) remap parameters by position rather
  than copying the specifier.
* CodeGen is Itanium-ABI only; the Microsoft ABI gets a "not yet
  implemented" error.
* A postcondition check carries the postcondition's own debug location,
  in the function's subprogram, not the return's (DECISIONS.md E273; 1100,
  M6d).
* A closure type in a pre or post is numbered within that specifier and
  mangled with a new local-name scope, `Z <function encoding> Ec
  [<contract-specifier number>] _ <entity name>` (S3, 1085; the demangler
  prints `{contract#N}::`).  The production is not yet in the Itanium ABI:
  the proposal is the maintainer's to file (DECISIONS.md E276, E280-E291).
  Every other local entity declared in a specifier outside a lambda body
  (a static local or local class in a GNU statement expression) is numbered
  and mangled in the same scope (E292).
* A lambda in the contract of an exported function is not a TU-local
  exposure: the closure type takes the function's linkage (S2, 1062;
  DECISIONS.md E255, E285, E294).

## Owed before posting

* **S6a/S6b:** the other platforms' libc++ ABI lists (Apple, Android,
  AIX, FreeBSD, the no-exceptions Linux list) record the runtime symbols
  libc++ now refers to; only x86_64 Linux's can be generated here.  The
  default handler's text is to be agreed with EricWF (E263), and the spec's
  4.5 vs 8.4 handler-symbol inconsistency raised (E267).
* **Test volume (kept deliberately):** S4, S5 and S6b carry large
  generated matrix tests (about 23k, 16k and 26k test lines).  They stay
  (DECISIONS.md E272): the PR descriptions should say why -- thorough
  coverage of the semantic x construct matrix, generated so that every
  evaluation semantic meets every construct that can host a contract
  assertion.
* **Harvested tests and review feedback:** done (M6b): every test case of
  the competing upstreaming (#221139, #229978, `contracts_take2`) and of
  EricWF's branch that the program's ledgers marked for porting is a test
  in the PR that owns it, and each owed review-feedback item has its test or
  its text in the owning entry's Rationale (the deduced-return rebuild in
  `1065`, the default semantic in `1090`, "never SFINAE on contract
  contents" in `1080`, Itanium only in `1100`, cc1-only S1 in `1010` and
  `1015`).  Left: EricWF's ABI-list lint (needs every platform's list, see
  S6a above).
* **Recommended RFCs (llvm discourse), the maintainer's to post:** reviewers
  said a C++ feature needs no RFC but implementation-defined and ABI choices
  do.  Two are recommended: (1) the violation-handler ABI and runtime
  (the data-block entry points hosted by libc++abi, libcontracts for C and
  libstdc++ links, the user-handler alias), before S6a; (2) the default
  evaluation semantic (`enforce`, the draft's recommended practice), before
  S4.
* **Test comments:** done (M6d): the stack's tests no longer cite this
  fork's trackers, decision records or the other forks' mirrors (the
  open-bug watch tests and later papers' tests keep theirs); line counts
  unchanged.
* **Stack levels after M6d:** rebuild S1..S8 and run `--clang-full` at
  each (see the status note above); not done.
* **Commit messages:** each entry's `## Rationale` becomes its commit
  message; they no longer cite this fork's decision records or trackers
  (M6b), but review them for upstream tone before posting.
* **Open issues in the stack's area:** CLANG-935 (deferred),
  CLANG-968 (function templates' first declarations across partitions not
  compared), CLANG-970 (stock: the bytecode interpreter does not end a base
  subobject's lifetime), and the task CLANG-969 (`ASTStructuralEquivalence`
  ignores contracts).  Others belong to later papers.

## Keeping this document current

Update the status line and the tables whenever a stack level is rebuilt or
its entries change; record build results with the numbers measured.
