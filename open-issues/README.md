# Open Issues on This Branch

What is currently broken on our Clang contracts branch -- whatever its origin.
If you hit something while using this compiler, look here first: a row means
we already know, and tells you whether there is a way around it.

A row is removed, and any file it points to in this directory deleted, as soon
as the issue is **fixed on this branch**. Git history is the record; nothing
is archived in place.

**This file is the only ledger of owed work on this branch.** Every known
defect and deferral is a row in the first table, and every owed
cleanup (style, comments, dead code, duplication) or task (a missing test, an
owed run, a blocked chore) is a row in the task table. Review notes, plans and
research trails written elsewhere are records of reasoning, not lists of work:
an item found there that is not a row here has been lost. Record it here
first, then write anywhere else. Divergences are recorded in their own
table, [Divergences](#divergences), and are not owed work.

This is a different question from the one
[`../bug-reports/`](../bug-reports/README.md) answers. That directory tracks
bugs that reproduce on **stock upstream** Clang, including ones we have
already fixed here, and a row there survives until *upstream* fixes it. An
upstream bug we have not yet fixed appears in both; its single writeup lives
in `bug-reports/` and the row below links to it.

Contracts are not upstream in Clang, so a contracts-dependent bug has nothing
upstream to reproduce against and is not tracked in `bug-reports/`. Such
issues are branch-only by definition and their writeups live here.

**Next ID:** CLANG-681

## Layout

One directory per issue, `clang-NN/`, the same shape as
[`../bug-reports/`](../bug-reports/README.md) -- so a reader who has learned
one directory has learned the other, and an issue that turns out to
reproduce on stock can move across without being reshaped.

Nothing here is ever attached to anything upstream: a row in this file is
either branch-only or an upstream bug we have not fixed, whose report lives
in `bug-reports/`. So every file here keeps its prefix, and the
prefix-means-do-not-attach rule that governs `bug-reports/` has nothing to
decide in this directory.

IDs come from one sequence per compiler, shared with `bug-reports/` and with
the cleanup and task table, and are never reused. Allocate from the line above and increment it. Both tables
delete rows, so the highest ID visible in either is not a reliable counter.

`--` in the Upstream column means the issue is ours alone with nothing
upstream to link -- for a contracts-dependent issue that is always the case,
since contracts are not upstream in Clang. `None found (searched <date>)`
means GitHub Issues was searched and nothing matched; `UNKNOWN` means nobody
has looked.

**Kind** is one of `defect` (wrong, and we intend to fix it) or `deferred`
(known, currently out of scope) in the first table, `divergence` (our
compilers disagree and the standard does not clearly settle which is right)
in the [Divergences](#divergences) table, and
`cleanup` (no behaviour change: style, comments, naming, dead code,
duplication) or `task` (owed work that is neither a defect nor a cleanup) in
the task table; `cleanup` rows (no behaviour change: style, comments, naming,
dead code, duplication) live in [`CLEANUP.md`](CLEANUP.md). A `cleanup` or `task` row needs no writeup, reproducer or watch
test: its **Where** column names the file and symbol, and one line of summary
is enough. A defect row always has a writeup, and a watch test in both
compilers' suites (`clang/test/Contracts/OpenBugs/` here), xfailed per
measured behaviour.

**A new issue is always recorded as `defect` when it is discovered.** It
becomes `deferred` only when the user has explicitly said they do not want to
expand scope far enough to fix it -- never by an agent's own judgement that a
fix looks hard or invasive.

| ID | Symptom | Kind | Upstream | Details |
|----|---------|------|----------|---------|
| CLANG-5 | A by-value return object is never destroyed when a local's destructor throws after it is built | deferred | [#12658](https://github.com/llvm/llvm-project/issues/12658) | [../bug-reports/clang-05-retval-not-destroyed-on-throwing-cleanup.md](../bug-reports/clang-05/clang-05-retval-not-destroyed-on-throwing-cleanup.md) |
| CLANG-8 | `this` is accepted in the declaration of an explicit-object member function, where it is ill-formed | deferred | None found (searched 2026-09-05) | [../bug-reports/clang-08-this-in-xobj-declaration.md](../bug-reports/clang-08/clang-08-this-in-xobj-declaration.md) |
| CLANG-9 | Constant evaluation accepts forming a member's or non-virtual base's address before its constructor begins | deferred | [#211286](https://github.com/llvm/llvm-project/issues/211286) (partial) | [../bug-reports/clang-09-member-address-before-ctor.md](../bug-reports/clang-09/clang-09-member-address-before-ctor.md) |
| CLANG-71 | Route libc++ hardening assertions through contracts (keep the mode cascade and messages, no GNU statement expression, re-point `check_assertion.h`). Requested by the user 2026-08-12, design approved, implementation parked by the user 2026-08-13 | deferred | -- | `libcxx/include/__assert`, `libcxx/test/support/check_assertion.h` |
| CLANG-72 | Extension: an additional caller-side check when calling through a virtual function's interface. Deferred by the paper author as a possible future extension | deferred | -- | -- |
| CLANG-74 | Route LeakSanitizer reports through the contract-violation handler (assume/enforce), as ASan/UBSan/TSan/MSan are.  Deferred by the user 2026-10-10 (DECISIONS.md E51) | deferred | -- | -- |
| CLANG-75 | Sweep the remaining `-fsanitize=` checks (beyond ASan/UBSan/TSan/MSan) for contract routing.  Deferred by the user 2026-10-10 (DECISIONS.md E51) | deferred | -- | -- |
| CLANG-78 | A dynamic/label-selected semantic that can only yield nonthrowing results should make the contract not potentially-throwing.  Deferred by the user 2026-10-10 (DECISIONS.md E51) | deferred | -- | -- |
| CLANG-80 | Explore adding `pre` macros (pre/body idiom, as in BDE) to libc++/libstdc++ headers.  Deferred by the user 2026-10-10 (DECISIONS.md E51) | deferred | -- | -- |
| CLANG-86 | P3595: add function-level and module-name match criteria to configuration entries.  Deferred by the user 2026-10-10 (DECISIONS.md E51) | deferred | -- | `contracts-config.cc:357`, `contracts-config.cc:593-632` |
| CLANG-88 | The remaining P3100 UB categories (Group C whole-program cases, VLA/flexible-array/C cases, and the ~35 with no locally checkable site); int->float, `[[noreturn]]` returns and pointer bounds are CLANG-91, CLANG-89 and CLANG-92 (was also CLANG-77).  Deferred by the user 2026-10-10 (DECISIONS.md E51) | deferred | -- | -- |
| CLANG-89 | `[[noreturn]]` function returns (`dcl.attr.noreturn.eventually.returns`) check.  Deferred by the user 2026-10-10 (DECISIONS.md E51) | deferred | -- | -- |
| CLANG-90 | Other null-pointer cases (`conv.ptr.virtual.base`, `expr.dynamic.cast.pointer.lifetime`, `expr.static.cast.downcast.wrong.derived.type`, `expr.mptr.oper.member.func.null`).  Deferred by the user 2026-10-10 (DECISIONS.md E51) | deferred | -- | `expr.dynamic.c`, `expr.static.c` |
| CLANG-91 | Float conversion checks F.3.6 `conv.double.out.of.range`, F.3.8 `conv.fpint.int.not.represented`, F.3.17 `expr.static.cast.fp.outside.range`, including the open question of how to separate F.3.6 from F.3.17.  Deferred by the user 2026-10-10 (DECISIONS.md E51) | deferred | -- | `conv.fpint.in`, `expr.static.c` |
| CLANG-92 | P3100: implement a check for pointer-arithmetic bounds (`expr.add.sub.diff.pointers`).  Deferred by the user 2026-10-10 (DECISIONS.md E51) | deferred | -- | -- |
| CLANG-95 | Consolidate consecutive location/namespace config entries into a map instead of a linear scan (performance, low priority).  Deferred by the user 2026-10-10 (DECISIONS.md E51) | deferred | -- | `ContractOptions.cpp:737,765`, `contracts.cc:877,1189` |
| CLANG-98 | Measure, and maybe improve, a plain-semantic check inside a `noexcept` function using the ABI's localized terminate instead of unwind termination.  Deferred by the user 2026-10-10 (DECISIONS.md E51) | deferred | -- | -- |
| CLANG-108 | P3595 per-module configuration stored in the CMI (callee uses its module's configuration, caller the TU's).  Deferred by the user 2026-09-25: revisit when other work runs out; do not raise it before then | deferred | -- | -- |
| CLANG-111 | Explore supporting the `assume` semantic in more places (an optimiser assumption where sound); it lowers to `ignore` for now, which is valid and sometimes best.  Deferred by the user 2026-09-25.  Includes real codegen for `assume` on explicit contracts (was CLANG-87) | deferred | -- | `clang/lib/CodeGen/CGContracts.cpp` |
| CLANG-123 | The contracts exports (`__cxa_pure_virtual_*`, `__cxa_contract_violation_*`, the `std::contracts` functions, the libcontracts imports) are in `x86_64-unknown-linux-gnu.libcxxabi.v1.stable.exceptions.nonew.abilist` since M6 (generated by `generate-cxx-abilist`; `check-cxx-abilist` clean, notadragon_wg21 `bin/clang/test.sh --libcxx-abilist`), but absent from the other eight `libcxx/lib/abi/*.abilist` lists (Linux without exceptions, Darwin, FreeBSD, Android, AIX), which only a build of each configuration can produce; ABI-list CI fails on upstreaming until they are added.  Deferred by the user 2026-10-10 (DECISIONS.md E55) | deferred | -- | -- |
| CLANG-157 | Replace the CWG GitHub issue URL with "CWG issue NNNN" once numbered.  Deferred by the user 2026-10-10 (DECISIONS.md E55): until cplusplus/CWG issue #988 has a CWG number | deferred | -- | `Runnable/contract-retval-destroyed-on-unwind.cpp:15` |
| CLANG-472 | Cleanup: replace the `EvaluateContracts` parameter threaded through `EvalInfo` with a Sema RAII override (cor3ntin's review item D19; "later", per the user 2026-09-25).  Deferred by the user 2026-10-10 (DECISIONS.md E55) | deferred | -- | `include/clang/AST/Expr.h:758`, `lib/AST/ExprConstant.cpp:5974,22402` |
| CLANG-478 | Work that needs Clang reflection support: revisit on the first rebase that brings `-freflection` into Clang.  Deferred by the user 2026-09-25; the list is in the linked file | deferred | -- | [clang-478-needs-reflection.md](clang-478/clang-478-needs-reflection.md) |
| CLANG-617 | Under `-fexperimental-new-constant-interpreter`, contract problems in constant evaluation are not reported as DECISIONS.md M7-M9 require (a not-constant predicate fails the evaluation, only the first problem is reported, an observe warning can repeat), and about 25 Contracts tests fail under the interpreter; the default tree evaluator is correct.  Since M6 the interpreter also lets a contract predicate's modifications stand, where the tree evaluator undoes them (DECISIONS.md E8, CLANG-625): `Sema/basic.contract.eval.cpp` and `contract-constexpr-side-effect-rollback.cpp` fail under it.  Deferred by the user 2026-09-30; the writeup holds the plan (run the Contracts suite under both evaluators from one lit switch, then fix) | deferred | -- | [clang-617-bytecode-constexpr-contract-problems.md](clang-617/clang-617-bytecode-constexpr-contract-problems.md) |
| CLANG-628 | An out-of-class definition of a member of a class template takes its parameters' top-level cv-qualifiers from the in-class declaration, for parameters of dependent type (stock Clang too; not a contracts bug).  Deferred by the user 2026-10-07: a known upstream bug | deferred | [#29713](https://github.com/llvm/llvm-project/issues/29713) | [../bug-reports/clang-628/clang-628-param-cv-out-of-class-member.md](../bug-reports/clang-628/clang-628-param-cv-out-of-class-member.md) |
| CLANG-661 | clang-format has no contracts support (nor does upstream): `pre`/`post`/`contract_assert` format as calls, so simple forms come out right, but a result name's colon is spaced as a bit-field (`post(r : r > 0)`), each specifier on a broken line is indented one level deeper than the last, a P3098 capture list formats as a subscript (`post[old = x](...)`, even in GNU style), and an attribute breaks mid-specifier (`pre` / `[[deprecated]] (x < 100)`).  Needs the token annotator taught the contract keywords, break rules, and Format unit tests; worth offering upstream.  Deferred by the user 2026-10-09 | deferred | None found (searched 2026-10-09) | `clang/lib/Format/TokenAnnotator.cpp`, `clang/unittests/Format/` |
| CLANG-678 | P3400R4's dimension layer and `hardened` are not in libc++'s `<contracts>`: `dimensioned_label`, `dimension_list`, `is_dimensioned_label`, the label combination operator's rejection of overlapping dimensions, and the labels `opt`, `audit` and `hardened`.  Mirror of GCC-695; the rest of the surface is CLANG-585 (M31-Clang).  Deferred by the user 2026-10-10 (notadragon_wg21 DECISIONS-resolved.md E59 (b)) | deferred | -- | `libcxx/include/contracts` |
| CLANG-679 | The rethrow-bypass analysis bails on a local handler defined out of line later in the translation unit (emitted before the handler's body exists); it would need the decision deferred to the end of the TU.  Mirror of GCC-696; the `switch` half is CLANG-94 (M31-Clang).  Deferred by the user 2026-10-10 (notadragon_wg21 DECISIONS-resolved.md E62 (b): no delayed evaluation) | deferred | -- | `clang/lib/CodeGen/CGContracts.cpp` (`RethrowAnalysis`) |
| CLANG-673 | With `-fcontracts-allow-assume`, a dynamic configuration entry whose default semantic is `assume` and that asks for a weak default selector gets one returning `assume`, which no selector may return, so every check reports an invalid selection as an enforced violation and the program terminates (C and C++; GCC-690 in GCC the same).  Fix direction: notadragon_wg21 DECISIONS.md E66.  Watch tests `OpenBugs/dynamic-weak-default-assume.cpp`, `OpenBugs/c-dynamic-weak-default-assume.c` | defect | -- | [clang-673/clang-673-dynamic-weak-default-assume.md](clang-673/clang-673-dynamic-weak-default-assume.md) |

## Divergences

Where our compilers (GCC, Clang, and the EDG front end) behave differently
and the standard does not clearly settle which is right. The divergence is
accepted: a row records it so that nobody rediscovers it, and is not owed
work. A row is deleted if the compilers come to agree. Same ID sequence as
the table above.

| ID | Symptom | Kind | Upstream | Details |
|----|---------|------|----------|---------|
| CLANG-2 | Under `-fsanitize=bool -fsanitize-recover=bool`, an invalid `_Bool` load keeps its raw bits and reads as true; GCC coerces it to `false`.  Accepted by the user 2026-10-10 (DECISIONS.md E57) | divergence | None found (searched 2026-09-05) | [../bug-reports/clang-02-ubsan-bool-recover.md](../bug-reports/clang-02/clang-02-ubsan-bool-recover.md) |

## Tasks

Owed work that is not a defect and not a cleanup: a missing test, an owed
run, a decision owed, unimplemented scope. Same ID sequence as the table
above. Cleanups live in [`CLEANUP.md`](CLEANUP.md).

| ID | Summary | Kind | Where |
|----|---------|------|-------|
| CLANG-76 | Diagnose a meta-group that restricts to an empty member set ("no members of <group> support <semantic> yet"); construct the trigger first.  Whether to implement it is notadragon_wg21 DECISIONS.md E60 (2026-10-10) | task | `clang/lib/Driver/SanitizerArgs.cpp`, `clang/include/clang/Basic/DiagnosticDriverKinds.td` |
| CLANG-79 | Make the success branch of a contract check "likely" (`__builtin_expect`-equivalent) in both compilers.  Whether to implement it is notadragon_wg21 DECISIONS.md E63 (2026-10-10) | task | `gcc/cp/contracts.cc`, `clang/lib/CodeGen/CGContracts.cpp` |
| CLANG-93 | The near-miss warning misses a two-dimension miss (inaccessible and non-const) and does not probe the data-member facets (`allowed_semantics`, `group_names`).  Whether to implement it is notadragon_wg21 DECISIONS.md E61 (2026-10-10) | task | -- |
| CLANG-94 | The rethrow-bypass analysis models no `switch` on `detection_mode()`, and bails on a handler defined out of line later in the TU.  Whether to implement it is notadragon_wg21 DECISIONS.md E62 (2026-10-10) | task | `contracts.cc:8103-8575` |
| CLANG-585 | P3400R4 library surface absent from <contracts>.  Whether to implement it is notadragon_wg21 DECISIONS.md E59 (2026-10-10) | task | -- |
| CLANG-674 | Mirror EDG M27 (EDG-110): an array captured by reference by a lambda in a `contract_assert` predicate is const -- of constant size and a VLA, captured implicitly (`[&]`) and explicitly (`[&a]`), both by `++a[0]` and by passing `a` to an `int *` parameter.  No GCC or Clang test has an array there; a local probe with a stale install diagnosed every case | task | `clang/test/Contracts/` |
| CLANG-675 | Mirror EDG M27 (EDG-124): a fold over a function parameter pack whose type is a class template's pack (`template <class... T> struct Z { int f(const T... t) pre(((t > 0) && ...)); };`), in a precondition or postcondition of a member function declared in the class and defined outside it, also with a deduced return type and a result name; a run test that violates each.  Clang accepts it (local probe); no test has the shape | task | `clang/test/Contracts/` |
| CLANG-676 | Mirror EDG M28 (EDG-107): a definition that leaves unnamed a parameter that a postcondition on another declaration odr-uses must declare it const -- a function (`void r1(const int b) post(b > 0); void r1(int) {}`), the second of two parameters, a function-try-block, a function template whose parameter type is not dependent (`template <class T> void t2(int) {}`), a member function defined outside its class, a postcondition with a result name; not for a const unnamed parameter or an instance whose type is const; and a coroutine whose definition leaves the odr-used parameter unnamed, const or not.  Clang diagnoses every case (local probe); `postcondition-unnamed-param-diagnostic.cpp` has only the non-defining redeclaration and the template definition | task | `clang/test/Contracts/` |
| CLANG-677 | Mirror EDG M28 (EDG-69): a PCH made with a `-fcontract-configuration-file` whose contents then change (same file name): Clang takes the translation unit's configuration, so constant evaluations in the translation unit must follow the new contents (a lit test can rewrite the file between the RUN lines) | task | `clang/test/Contracts/` |
| CLANG-680 | Mirror M30-GCC (gnu_gcc `6df94a0d792`..`fce36a7c9b3`), alongside the CLANG-585, 76, 93, 94, 79 and 673 work.  (1) E66, C and C++: a dynamic selector may return any semantic, adjusted per D3595R1 -- assume to ignore without `-fcontracts-allow-assume` (allowed, the ignore path), noexcept_observe/noexcept_enforce to observe/enforce without `-fcontracts-p4298`, a label's allowed set taking part (assume under {observe, enforce} becomes observe), also for a postcondition with captures; GCC tests `p3595-dynamic-adjust-selector.C`, `p3595-dynamic-adjust-selector-allow-assume.C`, `p3595-dynamic-weak-default-assume.C` (was the open-bug test; Clang's `OpenBugs/dynamic-weak-default-assume.cpp` and `OpenBugs/c-dynamic-weak-default-assume.c` become ordinary tests), `gcc.dg/contracts/c-dynamic-selection-adjust.c`, `c-dynamic-selection-noexcept.c`, `c-dynamic-weak-default-assume.c`.  (2) E59/E65: `18_support/contracts/{evaluation_semantic_set,classification,labels_semantic_restriction}.cc`, `p3400-std-semantic-labels.C`, `p3400-std-labels-extensions.C`, `p3400-std-labels-assume.C`, `modules/std-module-contract-p3400-surface.C`; labels are looked up in `std::contracts::labels`, so the new names make a test's own namespace-scope `terminating`/`always_enforce`/`always_observe` ambiguous -- GCC renamed them in `p3400-facet-allowed.C`, `-allowed-error.C`, `-chain-order.C`, `-ignore.C`; check the Clang mirrors.  (3) E60: `p3100-sanitize-semantic-err-group-empty.C`; `p3100-sanitize-semantic-parse-group.C` now uses `undefined:noexcept_enforce`.  (4) E61: `p3400-facet-near-miss-data.C`, the new shapes in `p3400-facet-near-miss-quiet.C`, and the warnings now expected in `p3400-facet-group-const.C` and `p3400-facet-allowed-const.C`.  (5) E62: `p3400-bypass-rethrowing-local-handler-switch.C`, `-switch-codegen.C` (incl. a nested switch, a break in an untaken if, no matching case, a case label inside a statement).  (6) E63: `contract-check-unlikely-codegen.C`, `p3595-dynamic-unlikely-codegen.C`, and C: GCC also hints C checks (`gcc.dg/contracts/c-contract-check-unlikely.c`), which CLANG-79 does not name | task | `clang/test/Contracts/`, `libcxx/test/` |
