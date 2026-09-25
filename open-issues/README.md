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

**Next ID:** CLANG-478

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
| CLANG-18 | The `contractSpecifierDecl` and `resultNameDecl` matchers are missing from the generated `LibASTMatchersReference.html`, so `ast_matchers_updated.test` fails | deferred | -- | [clang-18-astmatchers-reference-not-regenerated.md](clang-18/clang-18-astmatchers-reference-not-regenerated.md) |
| CLANG-19 | The four contract attributes carry no `Documentation`, so `undocumented-attrs.cpp` fails | deferred | -- | [clang-19-contract-attributes-undocumented.md](clang-19/clang-19-contract-attributes-undocumented.md) |
| CLANG-22 | Narrowed: a postcondition is now checked by potential-constant-expression checking unless it binds the result name, but it is still not reached at all when the body cannot be evaluated with unknown arguments -- which a precondition always is | defect | -- | [clang-22-postcondition-skipped-in-potential-constant-check.md](clang-22/clang-22-postcondition-skipped-in-potential-constant-check.md) |
| CLANG-23 | The rethrowing-local-handler bypass (on by default) ignores the arguments of the calls it follows, so `rethrow_helper (log ())` skips the handler and `log ()` never runs | defect | -- | [clang-23-rethrow-bypass-ignores-call-arguments.md](clang-23/clang-23-rethrow-bypass-ignores-call-arguments.md) |
| CLANG-24 | A `const volatile contract_violation&` handler parameter is accepted | defect | -- | [clang-24-violation-handler-cv-param.md](clang-24/clang-24-violation-handler-cv-param.md) |
| CLANG-25 | A `compute_semantic` facet taking `const evaluation_semantic&` or with an explicit object parameter fails an assertion, and one taking `auto` is rejected | defect | -- | [clang-25-compute-semantic-reference-or-generic-param.md](clang-25/clang-25-compute-semantic-reference-or-generic-param.md) |
| CLANG-26 | An `allowed_semantics` facet holding a single `evaluation_semantic` is ignored | defect | -- | [clang-26-scalar-allowed-semantics-ignored.md](clang-26/clang-26-scalar-allowed-semantics-ignored.md) |
| CLANG-27 | Two P3400 label errors are reported through `err_typecheck_bool_condition` and print as nonsense | defect | -- | [clang-27-facet-errors-use-wrong-diagnostic.md](clang-27/clang-27-facet-errors-use-wrong-diagnostic.md) |
| CLANG-28 | A substitution failure in a P4283 requires-clause is a hard error instead of "not satisfied" | defect | -- | [clang-28-p4283-substitution-failure-hard-error.md](clang-28/clang-28-p4283-substitution-failure-hard-error.md) |
| CLANG-30 | libc++'s `<contracts>` declares `::handle_contract_violation`, so a `noexcept` handler (explicitly permitted) is rejected | defect | -- | [clang-30-libcxx-declares-violation-handler.md](clang-30/clang-30-libcxx-declares-violation-handler.md) |
| CLANG-31 | A deducing-this template `compute_semantic` (inherited or declared directly) is silently ignored | defect | -- | [clang-31-compute-semantic-inherited-deducing-this.md](clang-31/clang-31-compute-semantic-inherited-deducing-this.md) |
| CLANG-32 | Under `-fcontracts-p4298` a P3595 dynamic selector returning `noexcept_observe`/`noexcept_enforce` becomes an enforced violation | defect | -- | [clang-32-dynamic-selector-noexcept-semantics.md](clang-32/clang-32-dynamic-selector-noexcept-semantics.md) |
| CLANG-33 | The death-callback guardrail reads only the ASan routing state, so a UBSan/TSan/MSan-routed program can install a death callback | defect | -- | [clang-33-death-callback-guardrail-asan-only.md](clang-33/clang-33-death-callback-guardrail-asan-only.md) |
| CLANG-34 | A non-constexpr `allowed_semantics.contains` is silently treated as "no restriction" instead of diagnosed | defect | -- | [clang-34-non-constexpr-allowed-semantics-ignored.md](clang-34/clang-34-non-constexpr-allowed-semantics-ignored.md) |
| CLANG-35 | `<contracts.h>` has no constants for evaluation semantics 5-7 (assume, noexcept_observe, noexcept_enforce) | defect | -- | [clang-35-contracts-h-semantic-constants.md](clang-35/clang-35-contracts-h-semantic-constants.md) |
| CLANG-36 | A contract on a deleted function, or on one defaulted on its first declaration, is accepted | defect | -- | [clang-36-contract-on-deleted-or-defaulted.md](clang-36/clang-36-contract-on-deleted-or-defaulted.md) |
| CLANG-37 | `post (r [[maybe_unused]] : r > 0)` is rejected ("an attribute list cannot appear here") | defect | -- | [clang-37-result-name-attributes.md](clang-37/clang-37-result-name-attributes.md) |
| CLANG-38 | A const function-pointer parameter used in a postcondition is rejected, and function/function-pointer parameters are given each other's reason (two existing tests pin the wrong message) | defect | -- | [clang-38-postcondition-function-param.md](clang-38/clang-38-postcondition-function-param.md) |
| CLANG-39 | `typedef int F (int) requires true;` is accepted (stock Clang too; not a contracts bug) | defect | None found (searched 2026-09-25) | [../bug-reports/clang-39/clang-39-typedef-requires-clause.md](../bug-reports/clang-39/clang-39-typedef-requires-clause.md) |
| CLANG-40 | An init-capture pack `post [...c = t]` cannot be expanded in the predicate | defect | -- | [clang-40-init-capture-pack-in-predicate.md](clang-40/clang-40-init-capture-pack-in-predicate.md) |
| CLANG-41 | `void f(int i) pre([&]{ return ++i > 0; }())` is accepted: a by-reference lambda in a free function's precondition can modify a parameter | defect | -- | [clang-41-lambda-modifies-param-in-pre.md](clang-41/clang-41-lambda-modifies-param-in-pre.md) |
| CLANG-42 | Redeclaring a function with a token-identical capturing postcondition is rejected | defect | -- | [clang-42-redecl-capturing-postcondition.md](clang-42/clang-42-redecl-capturing-postcondition.md) |
| CLANG-43 | `INT_MIN % -1` under P3100 is reported as "signed division overflow", while remainder by zero says "remainder" | defect | -- | [clang-43-p3100-remainder-overflow-comment.md](clang-43/clang-43-p3100-remainder-overflow-comment.md) |
| CLANG-44 | `post[1](x > 0)` adds a spurious "use of undeclared identifier 'x'" | defect | -- | [clang-44-postcondition-capture-error-recovery.md](clang-44/clang-44-postcondition-capture-error-recovery.md) |
| CLANG-45 | Contract bits on `DeclRefExpr`/`FieldDecl`/`LambdaCapture` are not serialized, so they are lost across PCH/modules (wrong diagnostic on instantiation) | defect | -- | [clang-45-contract-bits-not-serialized.md](clang-45/clang-45-contract-bits-not-serialized.md) |
| CLANG-46 | ASTImporter passes the source-context `ContractSpecifierDecl *` unimported: codegen asserts, and a redeclaration is rejected | defect | -- | [clang-46-astimporter-contracts-unimported.md](clang-46/clang-46-astimporter-contracts-unimported.md) |
| CLANG-47 | RecursiveASTVisitor/ASTNodeTraverser skip a ContractStmt's message, label, captures and requires-clause | defect | -- | [clang-47-ast-traversal-skips-contract-parts.md](clang-47/clang-47-ast-traversal-skips-contract-parts.md) |
| CLANG-48 | Contract AST matchers are not registered in `Dynamic/Registry.cpp`, so clang-query cannot name them (no watch test in our build) | defect | -- | [clang-48-contract-matchers-not-registered.md](clang-48/clang-48-contract-matchers-not-registered.md) |
| CLANG-50 | `DeclPrinter::VisitResultNameDecl` prints the identifier twice | defect | -- | [clang-50-result-name-decl-printed-twice.md](clang-50/clang-50-result-name-decl-printed-twice.md) |
| CLANG-51 | `ContractStmt::getEndLoc` stops at the last sub-expression, not the closing `)` | defect | -- | [clang-51-contract-stmt-end-loc.md](clang-51/clang-51-contract-stmt-end-loc.md) |
| CLANG-52 | The bytecode interpreter has no contract support: it rejects a valid `contract_assert` and ignores violated pre/post | defect | -- | [clang-52-bytecode-interpreter-contracts.md](clang-52/clang-52-bytecode-interpreter-contracts.md) |
| CLANG-53 | ODRHash ignores contracts, so definitions that differ only in contracts merge silently across modules | defect | -- | [clang-53-odr-hash-ignores-contracts.md](clang-53/clang-53-odr-hash-ignores-contracts.md) |
| CLANG-54 | The driver ignores `-fno-contracts-pNNNN`: it still passes `-fcontracts` and links `-lcontracts` | defect | -- | [clang-54-fno-contracts-subflag-ignored-by-driver.md](clang-54/clang-54-fno-contracts-subflag-ignored-by-driver.md) |
| CLANG-55 | The `-Wcontracts` umbrella omits `-Wcontract-invalid-label-facet` | defect | -- | [clang-55-wno-contracts-misses-invalid-label-facet.md](clang-55/clang-55-wno-contracts-misses-invalid-label-facet.md) |
| CLANG-56 | A bare semantic in `-fcontract-group-evaluation-semantic=` overrides `-fcontract-evaluation-semantic=` in either order (GCC rejects the bare form) | defect | -- | [clang-56-bare-group-semantic-overrides-default.md](clang-56/clang-56-bare-group-semantic-overrides-default.md) |
| CLANG-57 | The libc++ `std` module omits public `std::contracts` names | defect | -- | [clang-57-std-module-omits-contracts-names.md](clang-57/clang-57-std-module-omits-contracts-names.md) |
| CLANG-58 | libc++'s libcontracts FATAL_ERROR guard sits inside `if (LIBCXX_SUPPORTS_SHARED_LIBRARY)`, so a build without shared-library support is unguarded (no watch test) | defect | -- | [clang-58-libcxx-libcontracts-guard-shared-only.md](clang-58/clang-58-libcxx-libcontracts-guard-shared-only.md) |
| CLANG-59 | A postcondition's `comment()` includes the result-name introducer (`r: r > 5`) on Clang, not on GCC (`r > 5`) | divergence | -- | `clang/test/Contracts/Runnable/violation-comment-kind.cpp` |
| CLANG-60 | A malformed `location` line range in a P3595 configuration: GCC diagnoses it and skips the entry, Clang silently coerces it | divergence | -- | `clang/test/Contracts/p3595-config-location-error.cpp` |
| CLANG-61 | A contract failing during constant evaluation is reported with different wording and location (GCC "contract predicate is false in constant expression" at the contract; Clang "contract failed during execution of constexpr function") | divergence | -- | -- |
| CLANG-62 | Observe violations during constant evaluation: GCC reports the first 8 and summarises the rest, Clang reports all | divergence | -- | `clang/test/Contracts/contract-constexpr-observe-cap.cpp` |
| CLANG-63 | C: the default handler's function name is `f` on GCC and the C++-style signature `int f(int)` on Clang | divergence | -- | `clang/test/Contracts/C/contracts-accessors.c` |
| CLANG-64 | The default violation handler prints the assertion kind and evaluation semantic on GCC; Clang's prints neither | divergence | -- | -- |
| CLANG-65 | The `__pre`/`__post` extension spellings exist on Clang only | divergence | -- | -- |
| CLANG-66 | A postcondition parameter of array or function type is rejected with the const-rule reason on GCC; Clang names the array or function rule (see also CLANG-38 in the Clang fork for Clang's own function-pointer confusion) | divergence | -- | -- |
| CLANG-67 | `-fcontracts-p4299` in a C++ compile: Clang accepts it and makes `_Pre`/`_Post`/`_ContractAssert` keywords; GCC warns and ignores it | divergence | -- | -- |
| CLANG-68 | `std::contracts::assertion_kind` and `detection_mode` have different underlying types in the two libraries (libc++ `unsigned char`, libstdc++ 16-bit) -- an ABI question; needs a decision | divergence | -- | -- |
| CLANG-69 | libc++ gates `assertion_kind::{manual, cassert, post_capture}` on feature macros; libstdc++ declares them unconditionally | divergence | -- | -- |
| CLANG-70 | GCC has `-Wcontract-constexpr-side-effect`; Clang has no equivalent warning | divergence | -- | -- |
| CLANG-71 | Route libc++ hardening assertions through contracts (keep the mode cascade and messages, no GNU statement expression, re-point `check_assertion.h`). Requested by the user 2026-08-12, design approved, implementation parked by the user 2026-08-13 | deferred | -- | `libcxx/include/__assert`, `libcxx/test/support/check_assertion.h` |
| CLANG-72 | Extension: an additional caller-side check when calling through a virtual function's interface. Deferred by the paper author as a possible future extension | deferred | -- | -- |
| CLANG-477 | A noexcept_* semantic in C fails to link (codegen calls a C++-ABI noexcept entry point no library defines) | defect | -- | [clang-477-c-noexcept-semantic-link.md](clang-477/clang-477-c-noexcept-semantic-link.md) |

## Tasks

Owed work that is not a defect and not a cleanup: a missing test, an owed
run, a decision owed, unimplemented scope. Same ID sequence as the table
above. Cleanups live in [`CLEANUP.md`](CLEANUP.md).

| ID | Summary | Kind | Where |
|----|---------|------|-------|
| CLANG-29 | Decide what a deleted `::handle_contract_violation` should do: Clang accepts it (GCC crashes, GCC-58 in that fork); diagnosing it is probably the most useful answer -- user decision | task | `clang/lib/Sema` (handler validation) |
| CLANG-73 | P3595 caller-side checking is not implemented; caller-side configuration is accepted and only warned about (GCC implements it). Implement it, or decide it stays out | task | `clang/lib/Basic/ContractOptions.cpp` (`warn_contract_config_caller_unimplemented`) |
| CLANG-74 | Route LeakSanitizer reports through the contract-violation handler (assume/enforce), as ASan/UBSan/TSan/MSan are | task | -- |
| CLANG-75 | Sweep the remaining `-fsanitize=` checks (beyond ASan/UBSan/TSan/MSan) for contract routing | task | -- |
| CLANG-76 | Diagnose a meta-group that restricts to an empty member set ("no members of <group> support <semantic> yet"); construct the trigger first | task | `gcc/opts.cc`, `Driver/DiagnosticDriverKinds.td` |
| CLANG-77 | Implement the remaining implicit-assertion categories: int->float, `[[noreturn]]`-returns, pointer bounds, VLA/flex-array/C | task | `gcc/cp+gcc/ubsan.cc`, `expr.static.c` |
| CLANG-78 | A dynamic/label-selected semantic that can only yield nonthrowing results should make the contract not potentially-throwing | task | `gcc/cp/contracts.cc:422-447` |
| CLANG-79 | Make the success branch of a contract check "likely" (`__builtin_expect`-equivalent) in both compilers | task | `gcc/cp/contracts.cc`, `clang/lib/CodeGen/CGContracts.cpp` |
| CLANG-80 | Explore adding `pre` macros (pre/body idiom, as in BDE) to libc++/libstdc++ headers | task | -- |
| CLANG-81 | Confirm or refute: Clang has no `-fcontract-checks-outlined` equivalent, so the GCC outlined P3098 tests have no mirror; needs a user decision on whether Clang should get it | task | -- |
| CLANG-82 | Mirror `p3098-except-init-enforce.C` and `p3098-except-init-quick.C` | task | `p3098-except-init.cpp`, `p3098-except-init-enforce.C` |
| CLANG-83 | Mirror `p3400-label-template.C` (a function template with a variable-template label, run) | task | `p3400-label-rshift.cpp`, `p3400-label-template.C` |
| CLANG-84 | No mirror, because it needs `-freflection`; decide whether to mirror once Clang has reflection | task | -- |
| CLANG-85 | Decide the long-term shape of the nine per-paper flags plus umbrella for upstreaming | task | -- |
| CLANG-86 | P3595: add function-level and module-name match criteria to configuration entries | task | `contracts-config.cc:357`, `contracts-config.cc:593-632` |
| CLANG-87 | Real codegen for the `assume` semantic on explicit contracts (it still lowers as `ignore`) | task | `contracts.cc:400-408`, `contracts.cc:9897` |
| CLANG-88 | The remaining P3100 UB categories (Group C whole-program cases and the ~35 with no locally checkable site) | task | -- |
| CLANG-89 | `[[noreturn]]` function returns (`dcl.attr.noreturn.eventually.returns`) check | task | -- |
| CLANG-90 | Other null-pointer cases (`conv.ptr.virtual.base`, `expr.dynamic.cast.pointer.lifetime`, `expr.static.cast.downcast.wrong.derived.type`, `expr.mptr.oper.member.func.null`) | task | `expr.dynamic.c`, `expr.static.c` |
| CLANG-91 | Float conversion checks F.3.6 `conv.double.out.of.range`, F.3.8 `conv.fpint.int.not.represented`, F.3.17 `expr.static.cast.fp.outside.range`, including the open question of how to separate F.3.6 from F.3.17 | task | `conv.fpint.in`, `expr.static.c` |
| CLANG-92 | P3100: implement a check for pointer-arithmetic bounds (`expr.add.sub.diff.pointers`) | task | -- |
| CLANG-93 | The near-miss warning misses a two-dimension miss (inaccessible and non-const) and does not probe the data-member facets (`allowed_semantics`, `group_names`) | task | -- |
| CLANG-94 | The rethrow-bypass analysis models no `switch` on `detection_mode()`, and bails on a handler defined out of line later in the TU | task | `contracts.cc:8103-8575` |
| CLANG-95 | Consolidate consecutive location/namespace config entries into a map instead of a linear scan (performance, low priority) | task | `ContractOptions.cpp:737,765`, `contracts.cc:877,1189` |
| CLANG-96 | P3595: decide whether a configurable fallback order (stored in the config) is still wanted | task | `contracts-config.cc:357`, `contracts-config.cc:276-393` |
| CLANG-97 | Add the PCH/module regression test for the `AllowedMask` serialization width, now unblocked | task | -- |
| CLANG-98 | Measure, and maybe improve, a plain-semantic check inside a `noexcept` function using the ABI's localized terminate instead of unwind termination | task | -- |
| CLANG-99 | Clang mirrors of the requires-declarator concepts tests (D1-D3) | task | `bugfix-added-tests.md` |
| CLANG-100 | Pin with a test that a constexpr postcondition capture works in an in-class-defined member function (the frame-matching concern) | task | `cecap.cpp`, `cecap2.cpp` |
| CLANG-101 | Missing tests: P3290 x P3400 (manual violation bypasses label facets); dynamic x captures; callee-side dynamic x virtual; dynamic `"observe"` in constexpr; virtual operator overloads, default args through the wrapper, violation location interface vs impl; captures on ctor/copy/dtor; P3099 empty-vs-nullptr across redeclaration; P3099 pack-expanded message; P4283 partial specialization and consteval+requires; P3098 pack captures at CE; Clang consteval `compute_*` facets | task | `vdef.cpp`, `ctorcap.cpp` |
| CLANG-102 | Mirror the GCC-only P4283 tests: `p4283-constrained-predicate`, `-redecl-def`, `-requires-constexpr`, `-template`, `p3098-requires-capture`; plus `p3595-dynamic-nodefault` | task | `cp.cpp` |
| CLANG-103 | CRTP and specialization-overriding virtual contracts; dependent return type in a virtual post; deferred capture parse in class-template bodies; P3100 per-instantiation allowed set; P3290 template-dependent label query; P3400 facets per instantiation in class templates; P3595 header-template vs TU semantics; P4283 nested templates; P3097 enforce-at-CE vs runtime; P3099 message not evaluated in observe-CE | task | -- |
| CLANG-104 | Left untested by agents' judgement ("unspecified", "not constexpr-relevant"); needs a user decision on whether they are owed | task | -- |
| CLANG-105 | Clang extension tests with no GCC counterpart, called expected asymmetry | task | -- |
| CLANG-106 | Scope decision owed on the P3400 `dimensions`/`dimensioned_label` facet: implement it, or have the paper defer it | task | -- |
| CLANG-107 | Scope decision owed on the P3097 `interface`/`implementation` decorators | task | -- |
| CLANG-108 | Scope decision owed: implement P3595 per-module configuration stored in the CMI (callee uses its module config, caller the TU config), or scope it out | task | `bug-reports/OTHER.md` |
| CLANG-109 | User to confirm: the test holes a review classified "not a hole" (open-bugs E7 and six "redundant permutations") -- fill them or record the decision | task | -- |
| CLANG-110 | Confirm or refute: Clang's default violation handler prints no semantic name; GCC's does | task | -- |
| CLANG-111 | The P3100 `assume` semantic emits no check or hint on either compiler. Lowering it to an optimiser hint needs a design decision. Not user-deferred on record | task | `contracts.cc:405`, `CGContracts.cpp` |
| CLANG-112 | Confirm or refute: No `-Wcontract-constexpr-side-effect` in Clang. "Explicitly deferred" -- by whom is not recorded | task | -- |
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
| CLANG-124 | Intermediate commits are not individually buildable; closing each entry's Compile gap is "later work" | task | `phase2-design.md:52-53` |
| CLANG-125 | Clang Phase 3-4 not run in the 2026-09-22 rebase (Clang base still 2026-09-20; its build selects `gnu_gcc-install`, which was replaced) | task | `rebase-log.md:41` |
| CLANG-126 | No static_assert/test cross-checks the two libcontracts ABI headers vs libstdc++ `bits/contracts_abi.h` (and LLVM copy, libc++ `__contracts/abi.h`); descriptor `data[]` alignment algorithm written twice | task | `contracts-abi.h`, `bits/contracts_abi.h` |
| CLANG-127 | Tests only CHECK a substring so the nonsense rendering is invisible; tighten to full line with the new diagnostics | task | `test/Contracts/p3400-facet-allowed-error.cpp:22,36`, `p3100-compute-assume-error.cpp:18` |
| CLANG-128 | Decide whether the P4283 pre-check in InstantiateContractSpecifier is redundant with TransformContractStmt's (delete + run P4283 tests); explain the ordering if needed | task | `SemaContract.cpp:2494-2506`, `TreeTransform.h:9407-9412` |
| CLANG-129 | Confirm or refute: CGDebugInfo guards (CC-19) may hide a missing LexicalScope for the synthetic contract try/catch (`ExitCXXTryStmtWithCatchIR` bypasses EmitStmt) | task | `CGDebugInfo.cpp:5250-5255` |
| CLANG-130 | Confirm or refute: Class-head tentative contract skip does not understand label/requires/captures. The probe could not reach a difference: every class head with a contract is ill-formed and diagnoses the same way with or without the handled form, so the branch looks like recovery-only or dead code (CD-5(c) then becomes a deletion) | task | `ParseDeclCXX.cpp:2011-2025` |
| CLANG-131 | Confirm or refute: ASTDeclWriter::VisitResultNameDecl calls asserting getFunctionScopeDepth() unconditionally; Create defaults depth to sentinel | task | `ASTWriterDecl.cpp:1939`, `DeclCXX.h:4653,4683` |
| CLANG-132 | JSONNodeDumper has no handling for ContractStmt/ContractSpecifierDecl/ResultNameDecl/PostconditionCaptureDecl | task | `clang/lib/AST/JSONNodeDumper.cpp` |
| CLANG-133 | TextNodeDumper has no visitor for ContractSpecifierDecl/PostconditionCaptureDecl; DeclPrinter none for PostconditionCaptureDecl/ContractSpecifierDecl; no postconditionCaptureDecl matcher | task | `TextNodeDumper.cpp`, `DeclPrinter.cpp` |
| CLANG-134 | Bare `assert(false)` in `tryCaptureVariable` in front of upstream's surviving `return true` (non-contract default-argument capture path): aborts an assertions build on a path upstream tolerates | task | `clang/lib/Sema/SemaExpr.cpp:20327-20331` |
| CLANG-135 | Confirm or refute: Non-contract lambda default-argument capture should hit the CF-1 `assert(false)` in an assertions build | task | `SemaExpr.cpp:20330` |
| CLANG-136 | Confirm or refute: `VisitResultNameDecl` falls back to the unsubstituted type when `SubstType` fails | task | `SemaTemplateInstantiateDecl.cpp:4832-4835` |
| CLANG-137 | C handler diagnostic says "must", C++ handler diagnostics say "shall" (verbatim GCC match); decide one wording for both compilers | task | `DiagnosticFrontendKinds.td:565`, `DiagnosticSemaKinds.td:13089` |
| CLANG-138 | `__contract_assert` is a keyword in every C++11+ compile, with or without contracts | task | `TokenKinds.def:448` |
| CLANG-139 | Confirm or refute: `-fsanitize-semantic-print` may print twice under `-round-trip-args` (assert builds) because printing lives in `ParseCodeGenArgs` | task | `CompilerInvocation.cpp:2341-2350` |
| CLANG-140 | `-lcontracts` only added on the GNU toolchain path (not Darwin/MinGW/MSVC/BareMetal) | task | `Gnu.cpp:527`, `g++spec.cc` |
| CLANG-141 | Confirm or refute: ASan per-PC dedup and the guardrail read the address-check wire byte, not the pointer-compare/subtract byte | task | `compiler-rt/lib/asan/asan_report.cpp:770` |
| CLANG-142 | Confirm or refute: ASan suppresses the `=====` banner when routed even if the handler is not linked, so the stock fallback report loses its first line | task | `asan_report.cpp:251` |
| CLANG-143 | MSan `report()` populator ignores context and returns a constant string (no origin/address/stack) | task | `compiler-rt/lib/msan/msan.cpp:269-271` |
| CLANG-144 | Confirm or refute: `is_nonthrowing(assume)` true while `evaluation_semantic_set::all()` excludes `assume` -- consistency to be measured once | task | -- |
| CLANG-145 | ~100 top-level `clang/test/Contracts` tests link and execute against libc++ with no `REQUIRES:`/`UNSUPPORTED:` guard; `lit.local.cfg` hard-codes `x86_64-unknown-linux-gnu` | task | `clang/test/Contracts/lit.local.c`, `lit.local.c` |
| CLANG-146 | Eight `expected-error {{}}` in generated `matrix-*-errors` cells (generator-level; GCC I-5 same) | task | `matrix-sfinae-errors.cpp`, `matrix-sfinae-codegen-errors.cpp` |
| CLANG-147 | ~47 expectations matching under 12 characters (`{{'p'}}`, `{{here}}`) | task | `lambda-capture-scope-diagnostics.cpp`, `initialization.cpp` |
| CLANG-148 | Six tests use `-verify-ignore-unexpected=` on the RUN line | task | `sfinae-test.cpp`, `parse-contract-basics.cpp` |
| CLANG-149 | Sixteen tests verify by exit status alone; p3400 facet tests' comments claim semantic transformations a `-fsyntax-only` compile cannot observe | task | `p3400-facet-review.cpp:1`, `p3400-facet-allowed.cpp:1` |
| CLANG-150 | No in-tree note on the directory's conventions (top-level vs `Runnable/`, `%libcxx_flags` triple, generated files) | task | `lit.local.c` |
| CLANG-151 | No test distinguishes observe from enforce for a throwing handler at flow-off in a noexcept function | task | -- |
| CLANG-152 | Whether p3400 facet semantic transformations happen is not tested by the p3400 facet tests | task | -- |
| CLANG-153 | `p3100-flow-off-default.cpp` claims "no check emitted" without a FileCheck | task | `p3100-flow-off-default.cpp:1`, `p3100-flow-off-default.cpp` |
| CLANG-154 | `override_with_extensive_mode` no longer sets extensive mode; `override_with_unchecked_mode` lost `REQUIRES: stdlib=libc++` and gained a false `check_assertion.h` comment | task | `libcxx/test/libcxx/assertions/modes/override_with_extensive_mode.pass.cpp:14`, `override_with_unchecked_mode.pass.cpp:11-13` |
| CLANG-155 | `Runnable/` and `C/` have no lit gating (libc++, sanitizer runtimes, native execution) and `%libcxx_flags` hard-codes the triple | task | `clang/test/Contracts/lit.local.c`, `Runnable/lit.local.c` |
| CLANG-156 | Control assertions sit inside `XFAIL: *` files, so a control regression is masked | task | `OpenBugs/this-in-xobj-trailing-return-type.cpp:29-34`, `OpenBugs/this-in-xobj-noexcept-specifier.cpp:26-31` |
| CLANG-157 | Replace the CWG GitHub issue URL with "CWG issue NNNN" once numbered | task | `Runnable/contract-retval-destroyed-on-unwind.cpp:15` |
| CLANG-158 | `Sema/basic.contract.eval.cpp` has neither `-verify` nor FileCheck | task | `Sema/basic.contract.eval.cpp` |
| CLANG-159 | `ranges.swap_ranges.pass.cpp`: seven `vector<bool>` cases now run only at compile time | task | `ranges.swap_ranges.pass.cpp` |
| CLANG-160 | Confirm or refute: `const` added to upstream `lifetimebound.verify.cpp` comparator suggests constification leaks into algorithm comparators | task | `lifetimebound.verify.cpp` |
| CLANG-161 | Record the P3098 postcondition-capture-of-VLA limitation as a documented limitation (tracker/mirror ledger), whatever is decided about the code | task | `clang/lib/Sema/SemaContract.cpp:3236` |
| CLANG-162 | User decision owed: "start with just `contract_assert`" vs Phase 2's per-component split | task | -- |
| CLANG-163 | User decision owed: separate "everything lambda related" (P3098 captures, capture machinery) into its own PR(s) | task | -- |
| CLANG-164 | User decision owed: take AST matchers out of the initial PR (series ordering) | task | `include/clang/ASTMatchers/ASTMatchers.h:2917,2927` |
| CLANG-165 | User decision owed: forgo `-fcontracts` (and the per-paper flags) in the first PR | task | `LangOptions.def:119-133` |
| CLANG-166 | User decision owed: move `-fcontract-group-evaluation-semantic=` / `-fcontract-exceptions` to a later PR (Eric agreed, never done) | task | `include/clang/Options/Options.td:1836,1848` |
| CLANG-167 | User decision owed: whether caller-side contract emission is ever implemented (source: "stays an open design question") | task | -- |
| CLANG-168 | User decision owed: keep `ContractStmt::getAttrAs` (not `getAttr`) | task | `include/clang/AST/StmtCXX.h:1533,1554` |
| CLANG-169 | User decision owed: keep the `CONTRACTS_KEYWORD` macro | task | `include/clang/Basic/TokenKinds.def:43-47` |
| CLANG-170 | User decision owed: keep `__contract_assert` vendor alias | task | `include/clang/Basic/TokenKinds.def:448`, `test/Contracts/alternative-keywords.cpp` |
| CLANG-171 | User decision owed: keep `[[clang::contract_group]]` (and siblings) in the first PR | task | `include/clang/Basic/Attr.td:3811` |
| CLANG-172 | User decision owed: keep parsing a result name in `pre` for recovery | task | `lib/Parse/ParseContracts.cpp:690-712`, `lib/Sema/SemaContract.cpp:1584` |
| CLANG-173 | `test/Parser/cxx-contracts.cpp` is still the 18-line original; source: "If that file ships in the series as-is, expect the comment again" | task | `test/Parser/cxx-contracts.cpp` |
