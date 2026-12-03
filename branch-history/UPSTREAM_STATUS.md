# Upstream status: the P2900 + P4451 + P3097 PR stack

Handoff document for the commits being readied as upstream llvm-project
PRs.  It describes what each PR is, where it comes from, whether it builds
and passes on its own, and what is still owed before it can be posted.
Nothing here has been posted; posting is the maintainer's decision.

*Status as of 2026-12-03: `contracts-p3850-working` at `306613a8081c`
(plus this document), generated `contracts-p3850` at `b57a9a040e4a`, base
`upstream/main` `90d1fabfcc3f` (2026-11-23).  Generated SHAs change on every
`generate`; the refs and entry ids below are the stable names.*

## How the PRs are produced

The PRs are the first commits of the generated branch `contracts-p3850`,
which `bin/clang/branch_history.py generate` rebuilds from
`contracts-p3850-working` and the mapping in this directory.  Everything
after them (the rest of P3850: libcontracts, P3595, P3400, P3098, P3099,
P3100, P4405, ...) is built on top of the same tree, so it stays
compatible by construction.

* **Refs.**  `generate` writes local branches named in `refs.md`:
  `p2900-upstream/fix-*` at each upstream fix and `p2900-upstream/S1` ..
  `S8` at each PR boundary.  They are local only.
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
  (S6) carries only `__cpp_lib_contracts`; later papers' macros arrive with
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
| S1 options, tokens, parser | `p2900-upstream/S1` | 1000 options/tokens/diagnostics; 1010 driver (`-fcontracts`); 1015 parser + late parsing | +1752/-46 | **green**: 22/22 `--all`, `--clang-full` 0 fail.  Scaffold `1015/parse-only` (owner 1060): predicates are checked and discarded |
| S2 AST, attachment, serialization | `p2900-upstream/S2` | 1020 AST nodes; 1060 attach/validate/redeclarations; 1062 serialization | +3906/-165 | **green**: `--all` 73 pass / 5 unsupported, `--clang-full` 0 fail.  Scaffolds `1060/codegen-not-yet-implemented` (owner 1100), `1060/constexpr-not-yet-implemented` (owner 1090) |
| S3 predicate checks, templates, lambdas | `p2900-upstream/S3` | 1065 checks; 1070 predicate scope; 1080 templates; 1085 lambdas | +2385/-96 | **green**: `--all` 191 pass / 9 unsupported, `--clang-full` 0 fail |
| S4 constant evaluation, `-fcontract-evaluation-semantic` | `p2900-upstream/S4` | 1090 | +2301/-111 | **green**: `--all` 256 pass / 17 unsupported, `--clang-full` 0 fail, bytecode interpreter agrees |
| S5 CodeGen: ignore and quick_enforce | `p2900-upstream/S5` | 1100 | +983/-20 | **green**: `--all` 277 pass / 17 unsupported, `--clang-full` 0 fail.  Scaffold `1100/not-yet-implemented` (owner 1150): observe/enforce, including the default enforce, are rejected; tests pass `=ignore` / `=quick_enforce`.  Itanium ABI only |
| S6 observe/enforce, runtime, `<contracts>` | `p2900-upstream/S6` | 1150 observe/enforce CodeGen; 1160 libc++ `<contracts>`; 1180 end-to-end tests; new libc++abi runtime (to come) | +853/-26 so far | **not yet buildable**: libc++ needs the ABI types and the runtime (M5b).  To be split into S6a (libc++abi runtime + `<contracts>`) and S6b (CodeGen + end-to-end tests) |
| S7 P4451 | `p2900-upstream/S7` | 1500 | +494 | not yet built (M6).  Ref also contains 1200 (clang-format), which is independent and posted separately |
| S8 P3097 | `p2900-upstream/S8` | 1600 | +555/-6 | not yet built (M6).  Scaffold `1600/no-umbrella-option` (owner 2900) |

Posted separately, outside the stack: **1200** `[clang][contracts][P2900]
clang-format support for contract assertions` (+579/-4; depends on nothing
in the stack).

## What a reviewer will meet

* Contracts are enabled by cc1 `-fcontracts`; the driver gate and the
  language-mode implication are in 1010.
* A PR never accepts silently what it cannot yet do: contracts reaching
  CodeGen are "not yet implemented" until S5 (ignore, quick_enforce) and S6
  (observe, enforce); constant evaluation of contracts arrives in S4.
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

## Owed before posting

* **S6 (M5b):** libc++abi runtime per DECISIONS E260-E271 (EricWF's shared
  runtime source, hosted by libc++abi, credited); `<contracts>`; the
  handler alias moved to 1150; the lit feature probing libc++/libc++abi
  only; abilists; libcontracts re-layered as the runtime for C and
  clang+libstdc++ links only (E268 D); `__cpp_contracts` first defined at
  S6 (E270); split into S6a/S6b (E269).
* **S7, S8 (M6):** build each green; P3097's remaining bytecode-interpreter
  divergences (3 tests, CLANG-617); scaffolds owed for P3098's capture code
  and P4405's interface-evaluation flag under 1600.
* **S1 silently discards contracts** under the driver's `-std=c++26`
  implication (open: DECISIONS E259).
* **Test volume:** S4, S5 and S6 carry large generated matrix tests (about
  23k, 16k and 26k test lines); trim to a representative set per PR before
  posting.
* **Harvested tests and review feedback:** test cases from the competing
  upstreaming (#221139, #229978, `contracts_take2`) and EricWF's branch not
  yet ported, and owed review-feedback items, are tracked in the program's
  ledgers (outside this repository); each PR's description must also cover
  the rationale items recorded there (e.g. why deduced-return
  postconditions are rebuilt after deduction rather than late-parsed; the
  default semantic; "never SFINAE on contract contents").
* **Commit messages:** each entry's `## Rationale` becomes its commit
  message; review them for upstream tone, and trim fork-internal
  references from the PR text.
* **Open issues in the stack's area:** CLANG-935 (deferred), CLANG-966
  (contract-specifier contents and TU-locality, no change for now); others
  belong to later papers.

## Keeping this document current

Update the status line and the tables whenever a stack level is rebuilt or
its entries change; record build results with the numbers measured.
