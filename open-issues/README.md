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

**Next ID:** CLANG-655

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
| CLANG-71 | Route libc++ hardening assertions through contracts (keep the mode cascade and messages, no GNU statement expression, re-point `check_assertion.h`). Requested by the user 2026-08-12, design approved, implementation parked by the user 2026-08-13 | deferred | -- | `libcxx/include/__assert`, `libcxx/test/support/check_assertion.h` |
| CLANG-72 | Extension: an additional caller-side check when calling through a virtual function's interface. Deferred by the paper author as a possible future extension | deferred | -- | -- |
| CLANG-108 | P3595 per-module configuration stored in the CMI (callee uses its module's configuration, caller the TU's).  Deferred by the user 2026-09-25: revisit when other work runs out; do not raise it before then | deferred | -- | -- |
| CLANG-111 | Explore supporting the `assume` semantic in more places (an optimiser assumption where sound); it lowers to `ignore` for now, which is valid and sometimes best.  Deferred by the user 2026-09-25.  Includes real codegen for `assume` on explicit contracts (was CLANG-87) | deferred | -- | `clang/lib/CodeGen/CGContracts.cpp` |
| CLANG-478 | Work that needs Clang reflection support: revisit on the first rebase that brings `-freflection` into Clang.  Deferred by the user 2026-09-25; the list is in the linked file | deferred | -- | [clang-478-needs-reflection.md](clang-478/clang-478-needs-reflection.md) |
| CLANG-617 | Under `-fexperimental-new-constant-interpreter`, contract problems in constant evaluation are not reported as DECISIONS.md M7-M9 require (a not-constant predicate fails the evaluation, only the first problem is reported, an observe warning can repeat), and about 25 Contracts tests fail under the interpreter; the default tree evaluator is correct.  Since M6 the interpreter also lets a contract predicate's modifications stand, where the tree evaluator undoes them (DECISIONS.md E8, CLANG-625): `Sema/basic.contract.eval.cpp` and `contract-constexpr-side-effect-rollback.cpp` fail under it.  Deferred by the user 2026-09-30; the writeup holds the plan (run the Contracts suite under both evaluators from one lit switch, then fix) | deferred | -- | [clang-617-bytecode-constexpr-contract-problems.md](clang-617/clang-617-bytecode-constexpr-contract-problems.md) |
| CLANG-628 | An out-of-class definition of a member of a class template takes its parameters' top-level cv-qualifiers from the in-class declaration, for parameters of dependent type (stock Clang too; not a contracts bug).  Deferred by the user 2026-10-07: a known upstream bug | deferred | [#29713](https://github.com/llvm/llvm-project/issues/29713) | [../bug-reports/clang-628/clang-628-param-cv-out-of-class-member.md](../bug-reports/clang-628/clang-628-param-cv-out-of-class-member.md) |
| CLANG-652 | An empty diagnostic message (`""`, or a message object with empty text) matches no message when redeclarations are compared; P3099 makes them distinct and GCC diagnoses it | defect | -- | [clang-652-message-redecl-empty.md](clang-652/clang-652-message-redecl-empty.md) |
| CLANG-653 | A P3595 dynamic selector name that is not identifiers (a template-id, an operator-function-id, a parameter list, a leading digit, a space; a qualified or empty C name) is accepted and emitted as an invalid or ambiguous symbol (GCC-671's counterpart) | defect | -- | [clang-653-dynamic-selector-name-chars.md](clang-653/clang-653-dynamic-selector-name-chars.md) |
| CLANG-654 | A variadic C `handle_contract_violation` is accepted as the replacement handler (P4299); GCC diagnoses it | defect | -- | [clang-654-variadic-c-handler.md](clang-654/clang-654-variadic-c-handler.md) |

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
| CLANG-120 | Pin for a qualified friend redeclaration `friend void C::f (int n) pre (...)`: an undeclared name (the mismatch is pinned by `clang/test/Contracts/qualified-friend-member-contract-mismatch.cpp` since CLANG-639) | task | -- |
| CLANG-121 | Mirrors of `p3100-div-by-zero-location.C`, `p3100-float-cast-location.C`, `p3100-flow-off-location.C` (per-line config for front-end P3100 checks) | task | `p3100-div-by-zero-location.C`, `p3100-float-cast-location.C` |
| CLANG-122 | Clang concepts mirrors (D1/D2/D3) for the requires-clause-position family | task | -- |
| CLANG-123 | The contracts exports (`__cxa_pure_virtual_*`, `__cxa_contract_violation_*`, the `std::contracts` functions, the libcontracts imports) are in `x86_64-unknown-linux-gnu.libcxxabi.v1.stable.exceptions.nonew.abilist` since M6 (generated by `generate-cxx-abilist`; `check-cxx-abilist` clean, notadragon_wg21 `bin/clang/test.sh --libcxx-abilist`), but absent from the other eight `libcxx/lib/abi/*.abilist` lists (Linux without exceptions, Darwin, FreeBSD, Android, AIX), which only a build of each configuration can produce; ABI-list CI fails on upstreaming until they are added | task | -- |
| CLANG-126 | No static_assert/test cross-checks the two libcontracts ABI headers vs libstdc++ `bits/contracts_abi.h` (and LLVM copy, libc++ `__contracts/abi.h`); descriptor `data[]` alignment algorithm written twice | task | `contracts-abi.h`, `bits/contracts_abi.h` |
| CLANG-157 | Replace the CWG GitHub issue URL with "CWG issue NNNN" once numbered | task | `Runnable/contract-retval-destroyed-on-unwind.cpp:15` |
| CLANG-163 | Upstreaming: split everything lambda-related (P3098 captures, capture machinery) into its own PR(s) in the branch-history mapping (decided 2026-09-25, `p3850impl/DECISIONS.md` D2) | task | `branch-history/` |
| CLANG-166 | Upstreaming: move `-fcontract-group-evaluation-semantic=` and `-fcontract-exceptions` to a later PR in the branch-history mapping (decided 2026-09-25, `p3850impl/DECISIONS.md` D5) | task | `branch-history/`, `include/clang/Options/Options.td` |
| CLANG-171 | Upstreaming: move `[[clang::contract_group]]` and its sibling attributes out of the first PR in the branch-history mapping (decided 2026-09-25, `p3850impl/DECISIONS.md` D9) | task | `branch-history/`, `include/clang/Basic/Attr.td` |
| CLANG-585 | P3400R4 library surface absent from <contracts> | task | -- |
| CLANG-650 | Mirror the edge cases GCC's M7 added (gnu_gcc `e17c26f8bae`; the GCC test is `g++.dg/contracts/cpp26/contract-assert-vla-implicit-capture.C`), not measured on Clang: a VLA named in a `contract_assert` and then outside it in the same `[&]` lambda (accepted, `after`), the same followed by two nested lambdas that name it (accepted, `nested_after`), and a VLA named in a `contract_assert` predicate both directly and in a lambda within that predicate (diagnosed, `nested_inside_after`).  GCC diagnosed the first two (GCC-670) because name lookup finds the VLA's capture proxy rather than the VLA | task | `clang/test/Contracts/contract-assert-vla-implicit-capture.cpp` |
| CLANG-651 | Mirror the tests GCC's M8 added (gnu_gcc `11e3a7b1483`, `86957357711`, `f93050b8f3c`, `d3ff14cfd5c`), not measured here; each is a new shape under the mirror rule.  Concepts (GCC-132; the matrix CLANG-122 asks for, now written on GCC): `g++.dg/cpp2a/concepts-requires-declarator.C` (D1: Group A refused, Group B -- a requires-clause after a declarator returning a pointer/reference to function, a pointer to member function, a pointer/reference to array, classic and trailing spellings, members too -- accepted, controls C1-C3) and `concepts-requires-declarator-effect.C` (D2 unsatisfiable clause then call; D3 complementary overloads); GCC xfails Group B (PR123909, PR94984), Clang should pass every row.  `g++.dg/contracts/cpp26/`: `p3290-p3400-manual-bypasses-label.C` (a P3290 manual violation inside labelled functions/predicates reaches the global handler, kind manual, no label facet applied), `p3097-dynamic-virtual.C` (callee-side dynamic selectors per namespace for interface and overrider, switched at run time), `p3595-dynamic-constexpr-observe.C` (a dynamic entry's "observe" used at constant evaluation), `p3097-operators-default-args.C` (virtual operator(), [], ==, +=, unary -, conversion through the wrapper; default argument from the static type), `p3097-violation-location.C` (line/function of interface pre, overrider pre, interface post; order), `p3098-special-member-captures.C` (captures on copy/move ctor, copy/move assignment, destructor), `p3099-message-redecl-empty.C` ("" vs no message mismatched both ways; "" matches an empty user string), `p3099-message-pack.C` (message from a pack expansion and from pack indexing), `p4283-consteval-requires.C`, `p4283-partial-spec-nested.C` (partial specialization, member template of a class template, nested class template), `p3400-consteval-facets.C` (consteval compute_semantic/comment/message), `p3097-crtp.C`, `p3097-specialization-override.C` (overriders from primary, explicit and partial specializations), `p3100-template-allowed-set.C` (assume gated by a label's allowed set per instantiation), `p3400-class-template-facets.C` (a class template's static label member with per-instantiation facets), `p3595-header-template.C` (+ `.h`; header location config applies to a template instantiated in the TU), `p3097-enforce-constexpr.C`, `p3099-message-observe-constexpr.C` (message in the observe CE warning; none in unevaluated, discarded or trial evaluation), `p3290-api-constexpr.C` (manual violation functions not constexpr), `p3595-dynamic-bad-name-chars.C` (template-id, operator-function-id, parameter list, digit, space, qualified C name rejected at config parse -- GCC-671 was an assembler error/ICE), `p3595-dynamic-selector-overload.C` (overloads with parameters never replace the weak default), `p3100-implicit-in-labelled-predicate.C` (an implicit check inside a labelled predicate does not take the label), `p3100-throw-bounds-divoverflow.C`, `p3100-assume-codegen-all.C`, `p4283-config.C` (config does not revive a discarded constrained contract).  `g++.dg/asan/p3100-pointer-pair-report-ondemand.C` (P4301 report() for routed pointer-compare/subtract; null for a contract_assert).  C (`gcc.dg/contracts/`): `contracts-post-enforce.c`, `contracts-post-quick-enforce.c`, `contracts-post-ignore.c`, `contracts-assert-enforce.c`, `contracts-handler-sig-variadic.c`, `contracts-handler-sig-pointee.c`, `contracts-handler-sig-toplevel-const.c`.  Open questions in `p3850impl/DECISIONS.md` E37 (selector declared with the wrong type), E38 (template-id selectors) | task | -- |
