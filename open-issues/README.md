# Open Issues on This Branch

What is currently broken on our Clang contracts branch -- whatever its origin.
If you hit something while using this compiler, look here first: a row means
we already know, and tells you whether there is a way around it.

A row is removed, and any file it points to in this directory deleted, as soon
as the issue is **fixed on this branch**. Git history is the record; nothing
is archived in place.

**This file is the only ledger of owed work on this branch.** Every known
defect, deferral and divergence is a row in the first table, and every owed
cleanup (style, comments, dead code, duplication) or task (a missing test, an
owed run, a blocked chore) is a row in the second. Review notes, plans and
research trails written elsewhere are records of reasoning, not lists of work:
an item found there that is not a row here has been lost. Record it here
first, then write anywhere else.

This is a different question from the one
[`../bug-reports/`](../bug-reports/README.md) answers. That directory tracks
bugs that reproduce on **stock upstream** Clang, including ones we have
already fixed here, and a row there survives until *upstream* fixes it. An
upstream bug we have not yet fixed appears in both; its single writeup lives
in `bug-reports/` and the row below links to it.

Contracts are not upstream in Clang, so a contracts-dependent bug has nothing
upstream to reproduce against and is not tracked in `bug-reports/`. Such
issues are branch-only by definition and their writeups live here.

**Next ID:** CLANG-646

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

**Kind** is one of `defect` (wrong, and we intend to fix it), `deferred`
(known, currently out of scope) or `divergence` (GCC and Clang disagree and
the standard does not clearly settle which is right) in the first table, and
`cleanup` (no behaviour change: style, comments, naming, dead code,
duplication) or `task` (owed work that is neither a defect nor a cleanup) in
the second; `cleanup` rows (no behaviour change: style, comments, naming,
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
| CLANG-2 | Under `-fsanitize=bool -fsanitize-recover=bool`, an invalid `_Bool` load keeps its raw bits and reads as true; GCC coerces it to `false` | divergence | None found (searched 2026-09-05) | [../bug-reports/clang-02-ubsan-bool-recover.md](../bug-reports/clang-02/clang-02-ubsan-bool-recover.md) |
| CLANG-5 | A by-value return object is never destroyed when a local's destructor throws after it is built | deferred | [#12658](https://github.com/llvm/llvm-project/issues/12658) | [../bug-reports/clang-05-retval-not-destroyed-on-throwing-cleanup.md](../bug-reports/clang-05/clang-05-retval-not-destroyed-on-throwing-cleanup.md) |
| CLANG-8 | `this` is accepted in the declaration of an explicit-object member function, where it is ill-formed | deferred | None found (searched 2026-09-05) | [../bug-reports/clang-08-this-in-xobj-declaration.md](../bug-reports/clang-08/clang-08-this-in-xobj-declaration.md) |
| CLANG-9 | Constant evaluation accepts forming a member's or non-virtual base's address before its constructor begins | deferred | [#211286](https://github.com/llvm/llvm-project/issues/211286) (partial) | [../bug-reports/clang-09-member-address-before-ctor.md](../bug-reports/clang-09/clang-09-member-address-before-ctor.md) |
| CLANG-12 | Two friend declarations of one function with contradictory contracts are accepted silently | deferred | -- | [clang-12-deferred-friend-contract-mismatch.md](clang-12/clang-12-deferred-friend-contract-mismatch.md) |
| CLANG-39 | `typedef int F (int) requires true;` is accepted (stock Clang too; not a contracts bug) | defect | None found (searched 2026-09-25) | [../bug-reports/clang-39/clang-39-typedef-requires-clause.md](../bug-reports/clang-39/clang-39-typedef-requires-clause.md) |
| CLANG-620 | C with `-fcontracts-p3100` but not `-fcontracts-p4299` routes sanitizer reports to the contract-violation handler without linking the contracts runtime, so they fall back to the stock report; GCC's driver links it (measured 2026-09-30 while fixing CLANG-142) | divergence | -- | `clang/lib/Driver/ToolChains/CommonArgs.cpp` (`-lcontracts`) |
| CLANG-71 | Route libc++ hardening assertions through contracts (keep the mode cascade and messages, no GNU statement expression, re-point `check_assertion.h`). Requested by the user 2026-08-12, design approved, implementation parked by the user 2026-08-13 | deferred | -- | `libcxx/include/__assert`, `libcxx/test/support/check_assertion.h` |
| CLANG-72 | Extension: an additional caller-side check when calling through a virtual function's interface. Deferred by the paper author as a possible future extension | deferred | -- | -- |
| CLANG-108 | P3595 per-module configuration stored in the CMI (callee uses its module's configuration, caller the TU's).  Deferred by the user 2026-09-25: revisit when other work runs out; do not raise it before then | deferred | -- | -- |
| CLANG-111 | Explore supporting the `assume` semantic in more places (an optimiser assumption where sound); it lowers to `ignore` for now, which is valid and sometimes best.  Deferred by the user 2026-09-25.  Includes real codegen for `assume` on explicit contracts (was CLANG-87) | deferred | -- | `clang/lib/CodeGen/CGContracts.cpp` |
| CLANG-478 | Work that needs Clang reflection support: revisit on the first rebase that brings `-freflection` into Clang.  Deferred by the user 2026-09-25; the list is in the linked file | deferred | -- | [clang-478-needs-reflection.md](clang-478/clang-478-needs-reflection.md) |
| CLANG-617 | Under `-fexperimental-new-constant-interpreter`, contract problems in constant evaluation are not reported as DECISIONS.md M7-M9 require (a not-constant predicate fails the evaluation, only the first problem is reported, an observe warning can repeat), and about 25 Contracts tests fail under the interpreter; the default tree evaluator is correct.  Deferred by the user 2026-09-30; the writeup holds the plan (run the Contracts suite under both evaluators from one lit switch, then fix) | deferred | -- | [clang-617-bytecode-constexpr-contract-problems.md](clang-617/clang-617-bytecode-constexpr-contract-problems.md) |
| CLANG-628 | An out-of-class definition of a member of a class template takes its parameters' top-level cv-qualifiers from the in-class declaration, for parameters of dependent type (stock Clang too; not a contracts bug) | defect | [#29713](https://github.com/llvm/llvm-project/issues/29713) | [../bug-reports/clang-628/clang-628-param-cv-out-of-class-member.md](../bug-reports/clang-628/clang-628-param-cv-out-of-class-member.md) |
| CLANG-633 | `-Wunused-but-set-parameter` for a parameter read only in a precondition's predicate or a P3098 capture initializer and assigned in the body | defect | -- | [clang-633-param-set-used-in-contract.md](clang-633/clang-633-param-set-used-in-contract.md) |
| CLANG-637 | A by-value parameter named only as the object of a discarded member access in a postcondition (`post((s.m, true))`) is required to be const | defect | -- | [clang-637-postcondition-discarded-member-access.md](clang-637/clang-637-postcondition-discarded-member-access.md) |
| CLANG-638 | `pre`/`post` followed by anything but `(` or `[` at namespace scope fails an assertion in `Declarator::clear` after the parse error | defect | -- | [clang-638-pre-without-parenthesis.md](clang-638/clang-638-pre-without-parenthesis.md) |
| CLANG-639 | A friend declaration redeclaring another class's member (`friend void Inner::fn(int n) pre(n < 0);`) is not checked against the member's contracts | defect | -- | [clang-639-qualified-friend-member-contract-mismatch.md](clang-639/clang-639-qualified-friend-member-contract-mismatch.md) |
| CLANG-640 | For a redeclaration with an unnamed parameter, the postcondition const-parameter diagnostic names it "(null)" | defect | -- | [clang-640-postcondition-unnamed-param-diagnostic.md](clang-640/clang-640-postcondition-unnamed-param-diagnostic.md) |
| CLANG-641 | A P3098 postcondition capture initialized from `this` (`post [p = this] (++p->m > 0)`) is an `S *`, not a pointer to const: the modification is accepted | defect | -- | [clang-641-p3098-capture-this-not-const.md](clang-641/clang-641-p3098-capture-this-not-const.md) |
| CLANG-643 | A mutable lambda in a postcondition that captures a P3098 capture by copy cannot modify its copy (`[=]() mutable { return ++old > 1; }()`): the copy is const | defect | -- | [clang-643-p3098-mutable-lambda-copies-capture.md](clang-643/clang-643-p3098-mutable-lambda-copies-capture.md) |

## Tasks

Owed work that is not a defect and not a cleanup: a missing test, an owed
run, a decision owed, unimplemented scope. Same ID sequence as the table
above. Cleanups live in [`CLEANUP.md`](CLEANUP.md).

| ID | Summary | Kind | Where |
|----|---------|------|-------|
| CLANG-616 | Reduce the CLANG-615 module crash (fixed by `cf4af4ffd64c`: a contract specifier re-parented while half-read) to a self-contained regression test in both suites.  A header reduction reached 4,576 lines of mp-units (from ~20,000) before the fix was installed; continuing needs a Clang built at `cf4af4ffd64c^` as the crash oracle.  State and script: notadragon `tmp/clang-616-reduction/` | task | `open-issues/clang-616/` |
| CLANG-74 | Route LeakSanitizer reports through the contract-violation handler (assume/enforce), as ASan/UBSan/TSan/MSan are | task | -- |
| CLANG-75 | Sweep the remaining `-fsanitize=` checks (beyond ASan/UBSan/TSan/MSan) for contract routing | task | -- |
| CLANG-76 | Diagnose a meta-group that restricts to an empty member set ("no members of <group> support <semantic> yet"); construct the trigger first | task | `clang/lib/Driver/SanitizerArgs.cpp`, `clang/include/clang/Basic/DiagnosticDriverKinds.td` |
| CLANG-78 | A dynamic/label-selected semantic that can only yield nonthrowing results should make the contract not potentially-throwing | task | -- |
| CLANG-79 | Make the success branch of a contract check "likely" (`__builtin_expect`-equivalent) in both compilers | task | `gcc/cp/contracts.cc`, `clang/lib/CodeGen/CGContracts.cpp` |
| CLANG-80 | Explore adding `pre` macros (pre/body idiom, as in BDE) to libc++/libstdc++ headers | task | -- |
| CLANG-82 | Mirror `p3098-except-init-enforce.C` and `p3098-except-init-quick.C` | task | `p3098-except-init.cpp`, `p3098-except-init-enforce.C` |
| CLANG-83 | Mirror `p3400-label-template.C` (a function template with a variable-template label, run) | task | `p3400-label-rshift.cpp`, `p3400-label-template.C` |
| CLANG-86 | P3595: add function-level and module-name match criteria to configuration entries | task | `contracts-config.cc:357`, `contracts-config.cc:593-632` |
| CLANG-88 | The remaining P3100 UB categories (Group C whole-program cases, VLA/flexible-array/C cases, and the ~35 with no locally checkable site); int->float, `[[noreturn]]` returns and pointer bounds are CLANG-91, CLANG-89 and CLANG-92 (was also CLANG-77) | task | -- |
| CLANG-89 | `[[noreturn]]` function returns (`dcl.attr.noreturn.eventually.returns`) check | task | -- |
| CLANG-90 | Other null-pointer cases (`conv.ptr.virtual.base`, `expr.dynamic.cast.pointer.lifetime`, `expr.static.cast.downcast.wrong.derived.type`, `expr.mptr.oper.member.func.null`) | task | `expr.dynamic.c`, `expr.static.c` |
| CLANG-91 | Float conversion checks F.3.6 `conv.double.out.of.range`, F.3.8 `conv.fpint.int.not.represented`, F.3.17 `expr.static.cast.fp.outside.range`, including the open question of how to separate F.3.6 from F.3.17 | task | `conv.fpint.in`, `expr.static.c` |
| CLANG-92 | P3100: implement a check for pointer-arithmetic bounds (`expr.add.sub.diff.pointers`) | task | -- |
| CLANG-93 | The near-miss warning misses a two-dimension miss (inaccessible and non-const) and does not probe the data-member facets (`allowed_semantics`, `group_names`) | task | -- |
| CLANG-94 | The rethrow-bypass analysis models no `switch` on `detection_mode()`, and bails on a handler defined out of line later in the TU | task | `contracts.cc:8103-8575` |
| CLANG-95 | Consolidate consecutive location/namespace config entries into a map instead of a linear scan (performance, low priority) | task | `ContractOptions.cpp:737,765`, `contracts.cc:877,1189` |
| CLANG-97 | Add the PCH/module regression test for the `AllowedMask` serialization width, now unblocked | task | -- |
| CLANG-98 | Measure, and maybe improve, a plain-semantic check inside a `noexcept` function using the ABI's localized terminate instead of unwind termination | task | -- |
| CLANG-99 | Clang mirrors of the requires-declarator concepts tests (D1-D3) | task | `bugfix-added-tests.md` |
| CLANG-100 | Pin with a test that a constexpr postcondition capture works in an in-class-defined member function (the frame-matching concern) | task | `cecap.cpp`, `cecap2.cpp` |
| CLANG-101 | Missing tests: P3290 x P3400 (manual violation bypasses label facets); dynamic x captures; callee-side dynamic x virtual; dynamic `"observe"` in constexpr; virtual operator overloads, default args through the wrapper, violation location interface vs impl; captures on ctor/copy/dtor; P3099 empty-vs-nullptr across redeclaration; P3099 pack-expanded message; P4283 partial specialization and consteval+requires; P3098 pack captures at CE; Clang consteval `compute_*` facets | task | `vdef.cpp`, `ctorcap.cpp` |
| CLANG-102 | Mirror the GCC-only P4283 tests: `p4283-constrained-predicate`, `-redecl-def`, `-requires-constexpr`, `-template`, `p3098-requires-capture`; plus `p3595-dynamic-nodefault` | task | `cp.cpp` |
| CLANG-103 | CRTP and specialization-overriding virtual contracts; dependent return type in a virtual post; deferred capture parse in class-template bodies; P3100 per-instantiation allowed set; P3290 template-dependent label query; P3400 facets per instantiation in class templates; P3595 header-template vs TU semantics; P4283 nested templates; P3097 enforce-at-CE vs runtime; P3099 message not evaluated in observe-CE | task | -- |
| CLANG-104 | Left untested by agents' judgement ("unspecified", "not constexpr-relevant"); fill them (decided 2026-09-25, `p3850impl/DECISIONS.md` B7: fill them all) | task | -- |
| CLANG-105 | Clang extension tests with no GCC counterpart, called expected asymmetry | task | -- |
| CLANG-109 | Fill the test holes a review classified "not a hole" (open-bugs E7 and six "redundant permutations") (decided 2026-09-25, `p3850impl/DECISIONS.md` B7: fill them all) | task | -- |
| CLANG-113 | Clang regression pin (mirror) for PR125574: the address of the result binding for a register-returned empty class, plus Example 2 | task | -- |
| CLANG-114 | Clang pin for an explicitly captured entity in a lambda's precondition | task | `c1.cpp` |
| CLANG-115 | Clang pin for GCC-10: a lambda predicate capturing `this` reads the enclosing object | task | `lambda-capture-in-contract.cpp` |
| CLANG-116 | Clang mirror owed for `contract-nested-modifiable-tracker.C` (10 cases) | task | `contract-nested-modifiable-tracker.C` |
| CLANG-117 | Clang mirror owed for `contract-assume-nesting-permutations.C` | task | `contract-assume-nesting-permutations.C` |
| CLANG-118 | Clang mirror owed for `contract-discardable-evaluation.C` (declined `[[assume]]`) | task | `contract-discardable-evaluation.C` |
| CLANG-119 | Coroutine companion of `Runnable/contract-retval-destroyed-on-unwind.cpp` | task | `Runnable/contract-retval-destroyed-on-unwind.cpp` |
| CLANG-120 | Pin for a qualified friend redeclaration `friend void C::f (int n) pre (...)`: an undeclared name, and a mismatch | task | -- |
| CLANG-121 | Mirrors of `p3100-div-by-zero-location.C`, `p3100-float-cast-location.C`, `p3100-flow-off-location.C` (per-line config for front-end P3100 checks) | task | `p3100-div-by-zero-location.C`, `p3100-float-cast-location.C` |
| CLANG-122 | Clang concepts mirrors (D1/D2/D3) for the requires-clause-position family | task | -- |
| CLANG-123 | `__cxa_pure_virtual_*` and `__cxa_contract_violation_*` exports absent from `libcxx/lib/abi/*.abilist` (ABI-list CI will fail on upstreaming) | task | -- |
| CLANG-126 | No static_assert/test cross-checks the two libcontracts ABI headers vs libstdc++ `bits/contracts_abi.h` (and LLVM copy, libc++ `__contracts/abi.h`); descriptor `data[]` alignment algorithm written twice | task | `contracts-abi.h`, `bits/contracts_abi.h` |
| CLANG-127 | Tests only CHECK a substring so the nonsense rendering is invisible; tighten to full line with the new diagnostics | task | `test/Contracts/p3400-facet-allowed-error.cpp:22,36`, `p3100-compute-assume-error.cpp:18` |
| CLANG-128 | Decide whether the P4283 pre-check in InstantiateContractSpecifier is redundant with TransformContractStmt's (delete + run P4283 tests); explain the ordering if needed | task | `SemaContract.cpp:2494-2506`, `TreeTransform.h:9407-9412` |
| CLANG-129 | Confirm or refute: CGDebugInfo guards (CC-19) may hide a missing LexicalScope for the synthetic contract try/catch (`ExitCXXTryStmtWithCatchIR` bypasses EmitStmt) | task | `CGDebugInfo.cpp:5250-5255` |
| CLANG-131 | Confirm or refute: ASTDeclWriter::VisitResultNameDecl calls asserting getFunctionScopeDepth() unconditionally; Create defaults depth to sentinel | task | `ASTWriterDecl.cpp:1939`, `DeclCXX.h:4653,4683` |
| CLANG-132 | JSONNodeDumper has no handling for ContractStmt/ContractSpecifierDecl/ResultNameDecl/PostconditionCaptureDecl | task | `clang/lib/AST/JSONNodeDumper.cpp` |
| CLANG-133 | TextNodeDumper has no visitor for ContractSpecifierDecl/PostconditionCaptureDecl; DeclPrinter none for PostconditionCaptureDecl/ContractSpecifierDecl; no postconditionCaptureDecl matcher | task | `TextNodeDumper.cpp`, `DeclPrinter.cpp` |
| CLANG-134 | Bare `assert(false)` in `tryCaptureVariable` in front of upstream's surviving `return true` (non-contract default-argument capture path): aborts an assertions build on a path upstream tolerates | task | `clang/lib/Sema/SemaExpr.cpp:20327-20331` |
| CLANG-135 | Confirm or refute: Non-contract lambda default-argument capture should hit the CF-1 `assert(false)` in an assertions build | task | `SemaExpr.cpp:20330` |
| CLANG-137 | Word the violation-handler signature diagnostics consistently with Clang's other diagnostics (decided 2026-09-25, `p3850impl/DECISIONS.md` A10) | task | `DiagnosticFrontendKinds.td`, `DiagnosticSemaKinds.td` |
| CLANG-139 | Confirm or refute: `-fsanitize-semantic-print` may print twice under `-round-trip-args` (assert builds) because printing lives in `ParseCodeGenArgs` | task | `CompilerInvocation.cpp:2341-2350` |
| CLANG-140 | `-lcontracts` only added on the GNU toolchain path (not Darwin/MinGW/MSVC/BareMetal) | task | `Gnu.cpp:527`, `g++spec.cc` |
| CLANG-143 | MSan `report()` populator ignores context and returns a constant string (no origin/address/stack) | task | `compiler-rt/lib/msan/msan.cpp:269-271` |
| CLANG-157 | Replace the CWG GitHub issue URL with "CWG issue NNNN" once numbered | task | `Runnable/contract-retval-destroyed-on-unwind.cpp:15` |
| CLANG-159 | `ranges.swap_ranges.pass.cpp`: seven `vector<bool>` cases now run only at compile time | task | `ranges.swap_ranges.pass.cpp` |
| CLANG-161 | Resolve the `// FIXME: Figure out how to deal with VLA captures here` in the contract lambda-capture checker, with a test: VLA captures should be handled like any other (decided 2026-09-25, `p3850impl/DECISIONS.md` A12/G3: support VLAs) | task | `clang/lib/Sema/SemaContract.cpp` (`LambdaCaptureChecker::TraverseLambdaExpr`) |
| CLANG-163 | Upstreaming: split everything lambda-related (P3098 captures, capture machinery) into its own PR(s) in the branch-history mapping (decided 2026-09-25, `p3850impl/DECISIONS.md` D2) | task | `branch-history/` |
| CLANG-166 | Upstreaming: move `-fcontract-group-evaluation-semantic=` and `-fcontract-exceptions` to a later PR in the branch-history mapping (decided 2026-09-25, `p3850impl/DECISIONS.md` D5) | task | `branch-history/`, `include/clang/Options/Options.td` |
| CLANG-171 | Upstreaming: move `[[clang::contract_group]]` and its sibling attributes out of the first PR in the branch-history mapping (decided 2026-09-25, `p3850impl/DECISIONS.md` D9) | task | `branch-history/`, `include/clang/Basic/Attr.td` |
| CLANG-173 | `test/Parser/cxx-contracts.cpp` is still the 18-line original; source: "If that file ships in the series as-is, expect the comment again" | task | `test/Parser/cxx-contracts.cpp` |
| CLANG-479 | Add `__STDC_VERSION_CONTRACTS_H__` to `<contracts.h>` and predefine `__clang_contracts_p4299` under `-fcontracts-p4299`, both with the current private date (decided 2026-09-25, `p3850impl/DECISIONS.md` A8/G1, A9) | task | `clang/lib/Headers/contracts.h`, `clang/lib/Frontend/InitPreprocessor.cpp` |
| CLANG-585 | P3400R4 library surface absent from <contracts> | task | -- |
| CLANG-586 | The contract diagnostic for modifying a by-copy lambda capture says "captured by reference" (`err_contract_lambda_decl_ref_not_modifiable_lvalue`); fix the wording whatever DECISIONS I2 rules (was also CLANG-600) | task | `DiagnosticSemaKinds.td`, `SemaExpr.cpp` |
| CLANG-625 | In constant evaluation, undo what a contract predicate modifies once its value is known (an evaluation without side effects that produces the same value, which P2900 permits) instead of letting the modification stand, as the EDG fork does (its EDG-23; notadragon_wg21 `DECISIONS.md` E8, 2026-10-01).  Change the tests that pin the modification (`contract-constexpr-side-effect.cpp`, `Sema/basic.contract.eval.cpp`) and the GCC mirrors in step (GCC-631) | task | `clang/lib/AST/ExprConstant.cpp` (`EvaluateContract`) |
| CLANG-642 | Stop pinning the values of unadopted papers' feature-test macros in the tests: the P3850 papers' macros (`__cpp_contracts_*`, `__cpp_lib_contracts_*`, and `__cpp_contracts` under P3097) and the `__clang_contracts_pNNNN` vendor macros change with every revision, so each FTM date refresh edits the tests.  Check only that each is defined and positive (P3097: `__cpp_contracts > 202502L`); keep P2900's adopted values (`202502L`, `__cpp_lib_replaceable_contract_violation_handler` `202603L`) pinned.  The EDG fork's suite does this since `66a7b96da6`; about 31 files pin a 2026 date today | task | `clang/test/Contracts/`, `libcxx/test/` |
| CLANG-644 | Mirror the edge cases GCC's M5 fixes added (gnu_gcc `747de38a5a1`), extending the existing mirrors: a volatile member access in a postcondition still odr-uses its object (`OpenBugs/postcondition-discarded-member-access.cpp`, CLANG-637); a P3098 capture on a member function's and on a function template's non-defining declaration (`Runnable/p3098-capture-on-declaration.cpp`); a class template's hidden friend whose predicate names a class member (`friend-contract-class-scope.cpp`); a member template explicit specialization whose definition has no contracts keeps the declaration's, with renamed parameters (`explicit-spec-member-template-contracts.cpp`); `co_yield` in a postcondition (`predicate-await-forms.cpp`); a constant odr-used both outside and inside a template lambda's contract assertion is not diagnosed (`lambda-contract-only-capture-constant-template.cpp`); a by-reference lambda in a postcondition capturing a const parameter pack, and run-time violations for the pack and statement-expression cases (`predicate-lambda-pack-capture.cpp`, `stmt-expr-local-generic-lambda.cpp`); several function templates instantiated after a PCH, in constant evaluation and at run time (`pch-contracts-constexpr.cpp`, `Runnable/pch-contracts-runtime.cpp`) | task | `clang/test/Contracts/` |
| CLANG-645 | Mirror GCC-660: a variable declared in a GNU statement expression in the postcondition of a generic lambda with a deduced return type (`[] (auto x) post (r: ({ int z = r; z > 0; })) { return x; }`), instantiated; GCC ICEs (gnu_gcc `open-bug-stmt-expr-local-generic-lambda-deduced-post.C`) | task | `clang/test/Contracts/stmt-expr-local-generic-lambda.cpp` |
