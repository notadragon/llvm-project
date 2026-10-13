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

**Next ID:** CLANG-734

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
| CLANG-678 | P3400R4's dimension layer and `hardened` are not in libc++'s `<contracts>`: `dimensioned_label`, `dimension_list`, `is_dimensioned_label`, the label combination operator's rejection of overlapping dimensions, and the labels `opt`, `audit` and `hardened`.  Mirror of GCC-695; the rest of the surface was CLANG-585, done in M31-Clang.  Deferred by the user 2026-10-10 (notadragon_wg21 DECISIONS-resolved.md E59 (b)) | deferred | -- | `libcxx/include/contracts` |
| CLANG-679 | The rethrow-bypass analysis bails on a local handler defined out of line later in the translation unit (emitted before the handler's body exists); it would need the decision deferred to the end of the TU.  Mirror of GCC-696; the `switch` half was CLANG-94, done in M31-Clang.  Deferred by the user 2026-10-10 (notadragon_wg21 DECISIONS-resolved.md E62 (b): no delayed evaluation) | deferred | -- | `clang/lib/CodeGen/CGContracts.cpp` (`RethrowAnalysis`) |
| CLANG-688 | UBSan `vptr` reports a defined `static_cast` downcast performed during construction of the derived object (stock too; not a contracts bug).  Deferred by the user 2026-10-12 (DECISIONS.md E73) | deferred | [#59060](https://github.com/llvm/llvm-project/issues/59060) | [../bug-reports/clang-688/clang-688-ubsan-vptr-downcast-during-construction.md](../bug-reports/clang-688/clang-688-ubsan-vptr-downcast-during-construction.md) |
| CLANG-689 | A one-past-the-end pointer converted to a non-virtual base is rejected in constant evaluation (stock too; not a contracts bug).  Deferred by the user 2026-10-12 (DECISIONS.md E73) | deferred | [#43201](https://github.com/llvm/llvm-project/issues/43201) (open); related #223064 | [../bug-reports/clang-689/clang-689-constexpr-past-end-nonvirtual-base.md](../bug-reports/clang-689/clang-689-constexpr-past-end-nonvirtual-base.md) |
| CLANG-703 | Implicit-assertion check for `ub:stmt.dcl.local.static.init.recursive`: route the guard runtime's existing re-entry detection (libsupc++ throws `recursive_init_error`, libc++abi aborts) to the violation handler; add an "in progress" guard state for `thread_local` and `-fno-threadsafe-statics`, where re-entry is not detected at all (D4277R1 review F11).  Deferred by the user 2026-10-12 (DECISIONS.md E73) | deferred | -- | implicit contract assertions (P3100) |
| CLANG-704 | Implicit-assertion check for `ub:basic.start.term.use.after.destruction`: the atexit destructor thunk sets a block-scope static's guard to a "destroyed" state so the slow path (`__cxa_guard_acquire`) reports re-entry after destruction (D4277R1 review F12).  Deferred by the user 2026-10-12 (DECISIONS.md E73) | deferred | -- | implicit contract assertions (P3100) |
| CLANG-705 | Implicit-assertion check for `ub:basic.stc.alloc.dealloc.constraint`: a non-null (and, for aligned forms, alignment) check on return from a replaceable non-nothrow `operator new`/`new[]`; a catch-all reporting a violation around a delete-expression's call to a `noexcept(false)` class-specific deallocation function (D4277R1 review F13).  Deferred by the user 2026-10-12 (DECISIONS.md E73) | deferred | -- | implicit contract assertions (P3100) |
| CLANG-707 | Implicit-assertion check for `ub:basic.start.main.exit.during.destruction`: a thread-local counter around the `__cxa_atexit` / `__cxa_thread_atexit` destructor trampolines, tested at direct calls of `std::exit` (misses calls through a function pointer) (D4277R1 review F17).  Deferred by the user 2026-10-12 (DECISIONS.md E73) | deferred | -- | implicit contract assertions (P3100) |
| CLANG-708 | Heuristic check for `ub:lifetime.outside.{glvalue,pointer}.virtual`, `ub:lifetime.outside.pointer.dynamic.cast` and `ub:lifetime.outside.pointer.delete`: the destructor epilogue stores a sentinel "dead" vptr, checked at the virtual-base offset load, in `dynamic_cast`, and before a virtual destructor call (misses objects destroyed in uninstrumented code and rewritten storage) (D4277R1 review F18).  Deferred by the user 2026-10-12 (DECISIONS.md E73) | deferred | -- | implicit contract assertions (P3100) |
| CLANG-710 | An unsequenced modification and read of a scalar is accepted in constant evaluation (stock too; not a contracts bug).  Deferred by the user 2026-10-12 (DECISIONS.md E73) | deferred | [#37768](https://github.com/llvm/llvm-project/issues/37768) (#108424 duplicate) | [../bug-reports/clang-710/clang-710-constexpr-unsequenced-modification.md](../bug-reports/clang-710/clang-710-constexpr-unsequenced-modification.md) |
| CLANG-711 | A `[[noreturn]]` function that returns is accepted in constant evaluation (stock too; not a contracts bug).  Deferred by the user 2026-10-12 (DECISIONS.md E73) | deferred | [#211272](https://github.com/llvm/llvm-project/issues/211272) | [../bug-reports/clang-711/clang-711-constexpr-noreturn-returns.md](../bug-reports/clang-711/clang-711-constexpr-noreturn-returns.md) |
| CLANG-712 | `&*(a + N)` (indirection through a past-the-end pointer, address taken) is accepted in constant evaluation (stock too; not a contracts bug).  Deferred by the user 2026-10-12 (DECISIONS.md E73) | deferred | [#65119](https://github.com/llvm/llvm-project/issues/65119) (closed not_planned: a maintainer considers `&a[N]` well-defined) | [../bug-reports/clang-712/clang-712-constexpr-address-past-end-indirection.md](../bug-reports/clang-712/clang-712-constexpr-address-past-end-indirection.md) |
| CLANG-713 | A member call (or `dynamic_cast`) on `*this` in a base-class mem-initializer is accepted in constant evaluation (stock too; not a contracts bug).  Deferred by the user 2026-10-12 (DECISIONS.md E73) | deferred | [#211286](https://github.com/llvm/llvm-project/issues/211286) (exact for the call; fix PR #219358 open; `dynamic_cast` partial) | [../bug-reports/clang-713/clang-713-constexpr-call-in-base-mem-init.md](../bug-reports/clang-713/clang-713-constexpr-call-in-base-mem-init.md) |
| CLANG-714 | Uses of an object under construction through a not-yet-constructed path ([class.cdtor]) are not rejected in constant evaluation (stock too; not a contracts bug).  Deferred by the user 2026-10-12 (DECISIONS.md E73) | deferred | None found (searched 2026-10-12) -- filing owed | [../bug-reports/clang-714/clang-714-constexpr-cdtor-uses.md](../bug-reports/clang-714/clang-714-constexpr-cdtor-uses.md) |
| CLANG-715 | Naming a reference whose referent's storage has been released is not rejected in constant evaluation (stock too; not a contracts bug).  Deferred by the user 2026-10-12 (DECISIONS.md E73) | deferred | None found (searched 2026-10-12) -- filing owed | [../bug-reports/clang-715/clang-715-constexpr-reference-to-freed-storage.md](../bug-reports/clang-715/clang-715-constexpr-reference-to-freed-storage.md) |
| CLANG-716 | Assignment from an inexactly overlapping union member is not rejected in constant evaluation (stock too; not a contracts bug).  Deferred by the user 2026-10-12 (DECISIONS.md E73) | deferred | None found (searched 2026-10-12) -- filing owed | [../bug-reports/clang-716/clang-716-constexpr-union-overlap-assignment.md](../bug-reports/clang-716/clang-716-constexpr-union-overlap-assignment.md) |
| CLANG-717 | Binding a reference through a pointer to an automatic object whose scope has ended is not rejected in constant evaluation (stock too; not a contracts bug).  Deferred by the user 2026-10-12 (DECISIONS.md E73) | deferred | None found (searched 2026-10-12) -- filing owed | [../bug-reports/clang-717/clang-717-constexpr-reference-through-dangling-pointer.md](../bug-reports/clang-717/clang-717-constexpr-reference-through-dangling-pointer.md) |
| CLANG-718 | `static_cast` of an out-of-range floating value to an unfixed enumeration is accepted in constant evaluation (stock too; not a contracts bug).  Deferred by the user 2026-10-12 (DECISIONS.md E73) | deferred | None found (searched 2026-10-12) -- filing owed | [../bug-reports/clang-718/clang-718-constexpr-enum-floating-cast.md](../bug-reports/clang-718/clang-718-constexpr-enum-floating-cast.md) |
| CLANG-725 | Constant evaluation gives the wrong result for a defined `dynamic_cast` (or `typeid`) through a virtual base during construction (stock too; not a contracts bug).  Deferred by the user 2026-10-12 (DECISIONS.md E73) | deferred | None found (searched 2026-10-12) -- filing owed | [../bug-reports/clang-725/clang-725-constexpr-dynamic-cast-vbase-construction.md](../bug-reports/clang-725/clang-725-constexpr-dynamic-cast-vbase-construction.md) |

## Divergences

Where our compilers (GCC, Clang, and the EDG front end) behave differently
and the standard does not clearly settle which is right. The divergence is
accepted: a row records it so that nobody rediscovers it, and is not owed
work. A row is deleted if the compilers come to agree. Same ID sequence as
the table above.

| ID | Symptom | Kind | Upstream | Details |
|----|---------|------|----------|---------|
| CLANG-2 | Under `-fsanitize=bool -fsanitize-recover=bool`, an invalid `_Bool` load keeps its raw bits and reads as true; GCC coerces it to `false`.  Accepted by the user 2026-10-10 (DECISIONS.md E57) | divergence | None found (searched 2026-09-05) | [../bug-reports/clang-02-ubsan-bool-recover.md](../bug-reports/clang-02/clang-02-ubsan-bool-recover.md) |
| CLANG-683 | A precompiled header made under a different contract configuration (`-fcontract-evaluation-semantic=`, or a configuration file with other contents) than the translation unit's: Clang records no configuration in the PCH and uses it with the TU's configuration, while GCC records the configuration and rejects the PCH (gnu_gcc GCC-702, where the row is written up) and the EDG front end does not use it (EDG-129).  In none of the three does the header's configuration override the TU's; PCHs are outside the standard.  Recorded 2026-10-11 (M37-GCC) | divergence | -- | `clang/test/Contracts/pch-contract-semantic.cpp`, `pch-contract-config-file-changed.cpp` |
| CLANG-684 | A contract assertion repeated on a later declaration (the definition) and violated: Clang reports the definition's assertion, except for a member of a class template whose return type is not deduced, where it reports the in-class declaration's -- in constant evaluation and in `contract_violation::location()` alike.  GCC reports the definition's in every case (gnu_gcc GCC-703); the EDG front end the first declaration's, except that through edg-gxx a template is put out as written and g++ reports the definition's (edgcpp EDG-130, where the row is written up).  The location is implementation-defined and the assertions are equivalent; whether Clang should be consistent is notadragon_wg21 DECISIONS.md E69.  Recorded 2026-10-11 (M38-EDG) | divergence | -- | `clang/test/Contracts/contract-repeated-location.cpp` (`location()`, observe) and `contract-repeated-location-constexpr.cpp` (constant evaluation, enforce): five shapes, pre and post; also `contract-classtemplate-pack-member-fold-constexpr.cpp` (constant evaluation, deduced return type) |
| CLANG-732 | An `[[assume]]` predicate that may trap but has no side effect (`[[assume(*p > 0)]]`): Clang evaluates it (`Expr::HasSideEffects` is false), so it is the checkable `ub:dcl.attr.assume.false.pure` leaf and a checking semantic checks it; GCC counts a predicate that may trap as uncheckable, the `ub:dcl.attr.assume.false.nonpure.opaque` leaf, where a checking semantic clamps to `ignore` (gnu_gcc `a0afdc47950`, `p3100-assume-split-opaque.C`).  Whether evaluating a possibly-trapping assumption is acceptable is an implementation choice.  Recorded 2026-10-13 (M49-Clang) | divergence | -- | `clang/test/Contracts/p3100-assume-split.cpp` (`f_trap`) |

## Tasks

Owed work that is not a defect and not a cleanup: a missing test, an owed
run, a decision owed, unimplemented scope. Same ID sequence as the table
above. Cleanups live in [`CLEANUP.md`](CLEANUP.md).

| ID | Summary | Kind | Where |
|----|---------|------|-------|
| CLANG-690 | Decide whether copying an indeterminate byte into an `unsigned char` during constant evaluation (reading padding through `std::bit_cast` to an `unsigned char` array) must be accepted ([basic.indet] makes it well-defined); GCC and Clang (stock and ours) all reject.  GCC-718 there.  Decided by the user 2026-10-12 (DECISIONS.md E73): accepting is required, so the rejection is a stock rejects-valid bug -- record it in `../bug-reports/` (upstream search, writeup, reproducer, watch test) and move this row to the first table as `deferred` (p3100-checks-milestones.md M53-Clang) | task | constant evaluator, indeterminate values |
| CLANG-692 | Watch tests (`clang/test/Contracts/OpenBugs/`, mirrored in GCC) for CLANG-688, CLANG-689, CLANG-710..CLANG-718 and CLANG-725; the user asked (2026-10-12) for ledger entries only for now | task | `clang/test/Contracts/OpenBugs/` |
| CLANG-696 | Implicit-assertion check for `ub:expr.assign.overlap`: for a scalar built-in `=` whose right operand is a direct glvalue read, compare the two address ranges; overlap that is not exact-and-same-type is a violation (a front-end-only version handles `u.a = u.b`) (D4277R1 review F4) | task | implicit contract assertions (P3100) |
| CLANG-706 | Route stock UBSan `vptr` "member access within" / "member call on" reports for `ub:expr.ref.member.not.similar` (polymorphic subset) to the violation handler; consider a polymorphic subgroup (D4277R1 review F16) | task | implicit contract assertions (P3100) |
| CLANG-729 | Mirror tests for GCC's M48 checks (gnu_gcc `22e59f145e4`..`ed2189f467f`): `p3100-assign-overlap-*.C` (`ub:expr.assign.overlap`, comment "assignment from an overlapping object"; the Clang check is CLANG-696, which should use the same group name and comment): every semantic plus the edge cases -- a union member assigned from a differently typed member by name and through a pointer, an exact overlap of different types (`int` from `unsigned`), through an explicit conversion, an `int` read into a `float`, misaligned objects of one type; not an exact overlap of one type (`*p = *q` with `p == q`, `p->i = p->i`), two different variables, disjoint members, a computed value (`p->i = p->s + 1`), compound assignment or bit-fields; constant evaluation unchanged (the union form stays a constant expression).  `p3100-pure-virtual-direct-*.C` (`ub:class.abstract.pure.virtual.direct`, "pure virtual function called"; GCC-only behaviour: Clang dispatches a direct call to a pure virtual in its class's constructor or destructor through the vtable, so its terminus presumably reports it as `.indirect`): measure and pin Clang's current behaviour for the same programs -- expected caught when the parent group or `.indirect` is configured, the definition never run, not caught with only `.direct` configured -- for `f ()`, `this->f ()`, `(*this).f ()`, a destructor, a class that does not override it, a class template, a noexcept pure virtual; not a qualified call, a non-pure virtual, a final overrider that is not pure though lookup found a pure virtual, another object; constant evaluation of a constexpr pure virtual's direct call.  `g++.dg/ubsan/vptr-reference-downcast.C` and `p3100-vptr-downcast-ref-route-*.C` (the reference form of a `static_cast` downcast, `ub:expr.static.cast.base.class`, which Clang's `vptr` already checks): lvalue, xvalue and const references, a base at a nonzero offset, routed observe/enforce/quick_enforce; not a cast to the object's own type or a base of it.  `p3100-vptr-downcast-{assume-,}codegen.C` (GCC-771: `vptr:assume` emits no check for a downcast, either form, or a conversion to a virtual base; a checking semantic emits all three).  `p3100-vptr-member-not-similar-*.C` and `p3100-vptr-member-call-assume-codegen.C` (CLANG-706's routing: a data member through `.` and `->`, a member call and a virtual call through a non-similar polymorphic glvalue, routed observe/enforce/quick_enforce, `report()` text; not the object's own type, a base of it or an object of a derived type) | task | `clang/test/Contracts/`, `compiler-rt/test/ubsan/` |
| CLANG-730 | Mirror tests for GCC's M48 follow-ups (gnu_gcc `5a91f0c9e63`, `8fb9f751fbc`): `p3100-pure-virtual-direct-operator.C` (GCC-772: a pure virtual `operator()`, subscript, unary and binary operator, compound assignment and conversion function of `*this` called in its class's constructor are caught like a named call; not the qualified form or a non-pure operator; pin Clang's behaviour, which dispatches, as for CLANG-729's direct-call programs) and the watch test `g++.dg/ubsan/open-bug-vptr-base-member.C` (GCC-773, stock on both compilers: `-fsanitize=vptr` does not report `reinterpret_cast<B &> (a).x` with `x` a member of a polymorphic base shared by `A` and `B`, while a member of `B` itself is reported; measured 2026-10-13 that stock Clang 22.1.6 and our Clang miss it too, so the mirror is an XFAILed watch test with its own defect row and `bug-reports/` row in this fork) | task | `clang/test/Contracts/`, `compiler-rt/test/ubsan/` |
| CLANG-733 | The known-bound pointer checks see only arithmetic written directly on the decayed array: nested arithmetic `(a + i) + j` past N is not checked by `ub:expr.add.out.of.bounds.known.arithmetic`, nor `*(a + i + j)` by `ub:expr.unary.dereference.invalid.known` (GCC misses both too, gnu_gcc GCC-776); and a subscript of known-bound arithmetic, `(a + 1)[i]`, is not checked by `.invalid.known`, which GCC catches (its check is on the byte offset of the indirected pointer).  Measured 2026-10-13 (M49-Clang) | task | `clang/lib/CodeGen/CGExprScalar.cpp` (`EmitPointerArithmetic`), `CGExpr.cpp` (`EmitArraySubscriptExpr`) |
