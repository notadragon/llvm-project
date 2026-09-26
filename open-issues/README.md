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

**Next ID:** CLANG-600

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
| CLANG-29 | A deleted `::handle_contract_violation` is accepted; it must be rejected (user ruling 2026-09-25, DECISIONS.md A1: treat [dcl.fct.def.replace] as saying "shall not be deleted") | defect | -- | [clang-29-deleted-violation-handler-accepted.md](clang-29/clang-29-deleted-violation-handler-accepted.md) |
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
| CLANG-60 | A malformed P3595 `location` line range is silently coerced (`10x` becomes line 0, `5-` becomes 5); it must be diagnosed as GCC does (DECISIONS.md C2) | defect | -- | [clang-60-malformed-location-range-silent.md](clang-60/clang-60-malformed-location-range-silent.md) |
| CLANG-71 | Route libc++ hardening assertions through contracts (keep the mode cascade and messages, no GNU statement expression, re-point `check_assertion.h`). Requested by the user 2026-08-12, design approved, implementation parked by the user 2026-08-13 | deferred | -- | `libcxx/include/__assert`, `libcxx/test/support/check_assertion.h` |
| CLANG-72 | Extension: an additional caller-side check when calling through a virtual function's interface. Deferred by the paper author as a possible future extension | deferred | -- | -- |
| CLANG-108 | P3595 per-module configuration stored in the CMI (callee uses its module's configuration, caller the TU's).  Deferred by the user 2026-09-25: revisit when other work runs out; do not raise it before then | deferred | -- | -- |
| CLANG-111 | Explore supporting the `assume` semantic in more places (an optimiser assumption where sound); it lowers to `ignore` for now, which is valid and sometimes best.  Deferred by the user 2026-09-25 | deferred | -- | `clang/lib/CodeGen/CGContracts.cpp` |
| CLANG-477 | A noexcept_* semantic in C fails to link; the ruling is to support the D4298 semantics in C as an extension (DECISIONS.md A5) | defect | -- | [clang-477-c-noexcept-semantic-link.md](clang-477/clang-477-c-noexcept-semantic-link.md) |
| CLANG-478 | Work that needs Clang reflection support: revisit on the first rebase that brings `-freflection` into Clang.  Deferred by the user 2026-09-25; the list is in the linked file | deferred | -- | [clang-478-needs-reflection.md](clang-478/clang-478-needs-reflection.md) |
| CLANG-481 | `-fcontracts-allow-assume` is ignored in C ("argument unused"); it must be honoured (DECISIONS.md A4) | defect | -- | [clang-481-c-allow-assume-ignored.md](clang-481/clang-481-c-allow-assume-ignored.md) |
| CLANG-484 | Destructor (and, without aliases, constructor) contracts are evaluated once per variant | defect | -- | [clang-484-cdtor-contracts-evaluated-per-variant.md](clang-484/clang-484-cdtor-contracts-evaluated-per-variant.md) |
| CLANG-485 | A throwing predicate escapes instead of becoming an evaluation_exception violation | defect | -- | [clang-485-predicate-throw-not-detected.md](clang-485/clang-485-predicate-throw-not-detected.md) |
| CLANG-486 | A P3595 enforced violation unwinds to the first site's landing pad | defect | -- | [clang-486-dyn-enforced-shared-block-eh.md](clang-486/clang-486-dyn-enforced-shared-block-eh.md) |
| CLANG-487 | The local-handler and query trampolines assert or skip for facet shapes the label concepts admit | defect | -- | [clang-487-facet-trampoline-shapes.md](clang-487/clang-487-facet-trampoline-shapes.md) |
| CLANG-488 | The rethrowing-local-handler bypass follows a virtual call to its static callee | defect | -- | [clang-488-rethrow-bypass-virtual-callee.md](clang-488/clang-488-rethrow-bypass-virtual-callee.md) |
| CLANG-489 | The rethrowing-local-handler bypass ignores the contracts of the handler and of the callees it follows | defect | -- | [clang-489-rethrow-bypass-ignores-contracts.md](clang-489/clang-489-rethrow-bypass-ignores-contracts.md) |
| CLANG-490 | The rethrowing-local-handler bypass treats a volatile read as pure | defect | -- | [clang-490-rethrow-bypass-volatile-read.md](clang-490/clang-490-rethrow-bypass-volatile-read.md) |
| CLANG-491 | The rethrowing-local-handler bypass looks through a statement attribute with run-time effect | defect | -- | [clang-491-rethrow-bypass-attributed-stmt.md](clang-491/clang-491-rethrow-bypass-attributed-stmt.md) |
| CLANG-492 | The rethrowing-local-handler bypass trusts the body of a weak callee | defect | -- | [clang-492-rethrow-bypass-weak-callee.md](clang-492/clang-492-rethrow-bypass-weak-callee.md) |
| CLANG-493 | A capturing postcondition reports post_capture for a failing or throwing predicate | defect | -- | [clang-493-post-capture-kind-on-predicate.md](clang-493/clang-493-post-capture-kind-on-predicate.md) |
| CLANG-494 | Returned object not destroyed when a postcondition handler throws, on the capture and P3097 wrapper paths | defect | -- | [clang-494-retval-leak-throwing-post.md](clang-494/clang-494-retval-leak-throwing-post.md) |
| CLANG-495 | P3100 array bounds: `a[N]++` and `++a[N]` (index equal to the bound) are not reported | defect | -- | [clang-495-p3100-oob-incdec.md](clang-495/clang-495-p3100-oob-incdec.md) |
| CLANG-496 | The P3100 function-try-block path drops the body's profile counter and MC/DC bitmap | defect | -- | [clang-496-p3100-fn-try-block-profile.md](clang-496/clang-496-p3100-fn-try-block-profile.md) |
| CLANG-497 | A replacement violation handler defined inside `extern "C++" { }` is not installed | defect | -- | [clang-497-handler-in-linkage-spec.md](clang-497/clang-497-handler-in-linkage-spec.md) |
| CLANG-498 | A P3595 selector name with a leading `::` mangles to a nonexistent symbol | defect | -- | [clang-498-dyn-selector-leading-scope.md](clang-498/clang-498-dyn-selector-leading-scope.md) |
| CLANG-499 | A contract_assert nested in a statement expression inside a predicate fails an assertion | defect | -- | [clang-499-nested-assert-in-stmt-expr.md](clang-499/clang-499-nested-assert-in-stmt-expr.md) |
| CLANG-500 | Structured bindings and reference template parameters are not constified in a predicate | defect | -- | [clang-500-constify-binding-ref-nttp.md](clang-500/clang-500-constify-binding-ref-nttp.md) |
| CLANG-501 | Inside a requires-expression in a template's predicate, parameters are not constified | defect | -- | [clang-501-constify-requires-expr.md](clang-501/clang-501-constify-requires-expr.md) |
| CLANG-502 | A constructor-precondition / destructor-postcondition call that selects a static overload is rejected | defect | -- | [clang-502-ctor-pre-static-overload.md](clang-502/clang-502-ctor-pre-static-overload.md) |
| CLANG-503 | `contract_assert` is a keyword in C, and in C / C++98 the statement fails an assertion | defect | -- | [clang-503-contract-assert-keyword-in-c.md](clang-503/clang-503-contract-assert-keyword-in-c.md) |
| CLANG-504 | `__pre` / `__post` / `__contract_assert` with contracts off fail an assertion | defect | -- | [clang-504-extension-spelling-without-contracts.md](clang-504/clang-504-extension-spelling-without-contracts.md) |
| CLANG-505 | A `using contract_control namespace` directive leaks into qualified lookup | defect | -- | [clang-505-contract-control-qualified-lookup.md](clang-505/clang-505-contract-control-qualified-lookup.md) |
| CLANG-506 | A result binding named in a lambda in a postcondition is not captured (wrong code) | defect | -- | [clang-506-result-binding-in-lambda.md](clang-506/clang-506-result-binding-in-lambda.md) |
| CLANG-507 | A labelled contract after a trailing return type ending in `&` / `*` is rejected | defect | -- | [clang-507-trailing-return-ptr-operator-label.md](clang-507/clang-507-trailing-return-ptr-operator-label.md) |
| CLANG-508 | A dependent condition in `[[clang::contract_semantic]]` / `[[clang::contract_message]]` is rejected | defect | -- | [clang-508-contract-attr-dependent-condition.md](clang-508/clang-508-contract-attr-dependent-condition.md) |
| CLANG-509 | A variable declared in a GNU statement expression in a predicate is constified | defect | -- | [clang-509-stmt-expr-local-constified.md](clang-509/clang-509-stmt-expr-local-constified.md) |
| CLANG-510 | "contracts on virtual functions require -fcontracts-p3097" is issued twice in a class template | defect | -- | [clang-510-virtual-flag-error-twice.md](clang-510/clang-510-virtual-flag-error-twice.md) |
| CLANG-511 | Under observe, the unused-variable check's speculative evaluation reports a contract violation | defect | -- | [clang-511-observe-warning-unused-var-eval.md](clang-511/clang-511-observe-warning-unused-var-eval.md) |
| CLANG-512 | Contracts on constexpr constructors and destructors are not checked in constant evaluation | defect | -- | [clang-512-constexpr-cdtor-contracts-skipped.md](clang-512/clang-512-constexpr-cdtor-contracts-skipped.md) |
| CLANG-513 | Under observe, a non-constant predicate in a manifestly constant-evaluated context is a hard error | defect | -- | [clang-513-observe-nonconstant-predicate-hard-error.md](clang-513/clang-513-observe-nonconstant-predicate-hard-error.md) |
| CLANG-514 | Observe violations are folded outside constant evaluation, so run-time checks disappear | defect | -- | [clang-514-observe-fold-drops-runtime-check.md](clang-514/clang-514-observe-fold-drops-runtime-check.md) |
| CLANG-515 | P3097 interface (static-type) contracts are skipped in constant evaluation | defect | -- | [clang-515-constexpr-virtual-interface-contracts-skipped.md](clang-515/clang-515-constexpr-virtual-interface-contracts-skipped.md) |
| CLANG-516 | In constant evaluation, an in-place result name designates the complete object, not the subobject | defect | -- | [clang-516-constexpr-result-name-subobject.md](clang-516/clang-516-constexpr-result-name-subobject.md) |
| CLANG-517 | A postcondition on a reference-returning function fails an assertion in constant evaluation | defect | -- | [clang-517-constexpr-post-reference-result-assert.md](clang-517/clang-517-constexpr-post-reference-result-assert.md) |
| CLANG-518 | A result name used from a lambda is rejected in constant evaluation, and cannot be captured explicitly | defect | -- | [clang-518-result-name-in-lambda.md](clang-518/clang-518-result-name-in-lambda.md) |
| CLANG-519 | A function cannot be named in its own contracts | defect | -- | [clang-519-self-name-in-own-contract.md](clang-519/clang-519-self-name-in-own-contract.md) |
| CLANG-520 | libclang (ASTUnit) hits an assertion in ContractOptions::initConfig | defect | -- | [clang-520-libclang-initconfig-assert.md](clang-520/clang-520-libclang-initconfig-assert.md) |
| CLANG-521 | -fcontracts-p3850 -fno-contracts-pNNNN leaves the sub-feature on | defect | -- | [clang-521-umbrella-overrides-fno-subflag.md](clang-521/clang-521-umbrella-overrides-fno-subflag.md) |
| CLANG-522 | The contract configuration file is missing from the -MD dependency file | defect | -- | [clang-522-config-file-not-in-depfile.md](clang-522/clang-522-config-file-not-in-depfile.md) |
| CLANG-523 | -fcontracts-p4299 in a C++ compile forwards the contract configuration twice | defect | -- | [clang-523-p4299-cxx-duplicate-config.md](clang-523/clang-523-p4299-cxx-duplicate-config.md) |
| CLANG-524 | clang-cl /std:c++latest does not enable contracts; the -std check is a hand-written spelling list | defect | -- | [clang-524-clang-cl-std-latest-no-contracts.md](clang-524/clang-524-clang-cl-std-latest-no-contracts.md) |
| CLANG-525 | -fcontract-group-evaluation-semantic= diagnostics: an invalid semantic is called an invalid group name, and an empty argument is accepted | defect | -- | [clang-525-group-semantic-diagnostics.md](clang-525/clang-525-group-semantic-diagnostics.md) |
| CLANG-526 | -ast-print puts contract specifiers before override/final, and prints contract_assert without indent or newline | defect | -- | [clang-526-ast-print-contract-layout.md](clang-526/clang-526-ast-print-contract-layout.md) |
| CLANG-527 | libc++ nothrow enforced manual violation returns from a `[[noreturn]]` function under P4298 | defect | -- | [clang-527-p4298-nothrow-enforce-returns.md](clang-527/clang-527-p4298-nothrow-enforce-returns.md) |
| CLANG-528 | The libc++ default handler says "exited via exception" for every violation that is not predicate_false | defect | -- | [clang-528-default-handler-detection-mode.md](clang-528/clang-528-default-handler-detection-mode.md) |
| CLANG-529 | ASan observe routing continues after fatal reports (deadly-signal loop, OOM and calloc overflow return memory) | defect | -- | [clang-529-asan-observe-fatal-reports.md](clang-529/clang-529-asan-observe-fatal-reports.md) |
| CLANG-530 | A routed sanitizer runs the violation handler under its locks, so a handler that starts a thread deadlocks | defect | -- | [clang-530-sanitizer-handler-under-locks.md](clang-530/clang-530-sanitizer-handler-under-locks.md) |
| CLANG-531 | MSan observe routing terminates under `halt_on_error=1`, and interceptor reports print stock text first | defect | -- | [clang-531-msan-observe-halt-on-error.md](clang-531/clang-531-msan-observe-halt-on-error.md) |
| CLANG-532 | With libc++ linked statically, the default violation handler silently becomes libcontracts' fallback printer | defect | -- | [clang-532-static-libcxx-default-handler.md](clang-532/clang-532-static-libcxx-default-handler.md) |
| CLANG-533 | A combined label rejects `compute_semantic` results that `semantic_computation_label` admits | defect | -- | [clang-533-combined-label-cast-semantic.md](clang-533/clang-533-combined-label-cast-semantic.md) |
| CLANG-534 | libc++ advertises `__cpp_lib_assert_can_use_contracts` below C++26 but does not integrate `assert` | defect | -- | [clang-534-cassert-integration-below-cxx26.md](clang-534/clang-534-cassert-integration-below-cxx26.md) |
| CLANG-535 | The contract-integrated `assert` accepts a comma expression | defect | -- | [clang-535-cassert-comma-expression.md](clang-535/clang-535-cassert-comma-expression.md) |
| CLANG-536 | libc++ does not define `__cpp_lib_replaceable_contract_violation_handler` | defect | -- | [clang-536-ftm-replaceable-handler.md](clang-536/clang-536-ftm-replaceable-handler.md) |
| CLANG-537 | `std::contracts::contract_violation` has a public constructor | defect | -- | [clang-537-contract-violation-public-ctor.md](clang-537/clang-537-contract-violation-public-ctor.md) |
| CLANG-538 | libc++ `<contracts>` is a hard error below C++20 | defect | -- | [clang-538-libcxx-contracts-below-cxx20.md](clang-538/clang-538-libcxx-contracts-below-cxx20.md) |
| CLANG-539 | libc++ depends on libcontracts.so.1 only transitively, so a non-contracts libc++ program does not load | defect | -- | [clang-539-libcxx-transitive-libcontracts.md](clang-539/clang-539-libcxx-transitive-libcontracts.md) |
| CLANG-540 | `group_names` held as a pointer array or a `std::array` is silently ignored | defect | -- | [clang-540-group-names-pointer-array-ignored.md](clang-540/clang-540-group-names-pointer-array-ignored.md) |
| CLANG-541 | A postcondition result name that conflicts with a lambda capture is accepted | defect | -- | [clang-541-result-name-shadows-lambda-capture.md](clang-541/clang-541-result-name-shadows-lambda-capture.md) |
| CLANG-543 | A postcondition's odr-used parameter is not required to be const on non-first declarations | defect | -- | [clang-543-redecl-post-param-const.md](clang-543/clang-543-redecl-post-param-const.md) |
| CLANG-544 | Contracts added or changed on an out-of-line destructor redeclaration are accepted | defect | -- | [clang-544-dtor-redecl-contracts-not-compared.md](clang-544/clang-544-dtor-redecl-contracts-not-compared.md) |
| CLANG-545 | A private facet is honoured when the contract is written inside a friend | defect | -- | [clang-545-facet-access-from-friend.md](clang-545/clang-545-facet-access-from-friend.md) |
| CLANG-546 | The P3097 virtual-call wrapper drops the arguments of a C-variadic function | defect | -- | [clang-546-p3097-variadic-wrapper-drops-arguments.md](clang-546/clang-546-p3097-variadic-wrapper-drops-arguments.md) |
| CLANG-547 | Implicit `this` in a constructor's postcondition capture initializer is accepted | defect | -- | [clang-547-ctor-capture-implicit-this-accepted.md](clang-547/clang-547-ctor-capture-implicit-this-accepted.md) |
| CLANG-548 | A dynamic selector returning `ignore` still runs the postcondition capture initializers | defect | -- | [clang-548-dynamic-ignore-runs-captures.md](clang-548/clang-548-dynamic-ignore-runs-captures.md) |
| CLANG-549 | compute_comment / compute_message results that are not a whole string literal are ignored | defect | -- | [clang-549-facet-string-result-shapes.md](clang-549/clang-549-facet-string-result-shapes.md) |
| CLANG-550 | A prvalue label's non-const member functions are honoured as facets | defect | -- | [clang-550-prvalue-label-nonconst-facet.md](clang-550/clang-550-prvalue-label-nonconst-facet.md) |
| CLANG-551 | A `query` member returning `const void*` is treated as the queryable facet | defect | -- | [clang-551-query-const-void-return.md](clang-551/clang-551-query-const-void-return.md) |
| CLANG-552 | Float -> non-fixed enum cast: range UB not checked | defect | -- | [clang-552-p3100-enum-from-float-not-checked.md](clang-552/clang-552-p3100-enum-from-float-not-checked.md) |
| CLANG-553 | An explicit specialization declared with a contract and defined without one loses the contract | defect | -- | [clang-553-explicit-spec-contract-dropped.md](clang-553/clang-553-explicit-spec-contract-dropped.md) |
| CLANG-554 | A local class in a predicate lambda naming a parameter -> accepted, then a crash | defect | -- | [clang-554-local-class-in-predicate-lambda.md](clang-554/clang-554-local-class-in-predicate-lambda.md) |
| CLANG-555 | `-fcontract-group-evaluation-semantic=` cannot name a P3100 group | defect | -- | [clang-555-group-semantic-colon.md](clang-555/clang-555-group-semantic-colon.md) |
| CLANG-556 | A configuration entry with an unsupported key applies to every contract | defect | -- | [clang-556-unsupported-criterion.md](clang-556/clang-556-unsupported-criterion.md) |
| CLANG-557 | `"location": "file:line:column"` silently never matches | defect | -- | [clang-557-location-line-column.md](clang-557/clang-557-location-line-column.md) |
| CLANG-558 | C -- a handler with a `const volatile contract_violation_t *` parameter is accepted | defect | -- | [clang-558-c-violation-handler-cv-param.md](clang-558/clang-558-c-violation-handler-cv-param.md) |
| CLANG-560 | `noexcept_enforce` / `noexcept_observe` without `-fcontracts-p4298` are silently downgraded | defect | -- | [clang-560-noexcept-semantic-silent-clamp.md](clang-560/clang-560-noexcept-semantic-silent-clamp.md) |
| CLANG-561 | A routed UBSan check calls the handler only for the first violation at a source location | defect | -- | [clang-561-ubsan-routed-location-dedup.md](clang-561/clang-561-ubsan-routed-location-dedup.md) |
| CLANG-562 | TSan routing sends every report type to the handler as "data-race", including a non-UB lock-order inversion | defect | -- | [clang-562-tsan-routes-every-report-as-data-race.md](clang-562/clang-562-tsan-routes-every-report-as-data-race.md) |
| CLANG-563 | libcontracts is built without -fexceptions, so throwing handlers rely on default unwind tables | defect | -- | [clang-563-libcontracts-no-fexceptions.md](clang-563/clang-563-libcontracts-no-fexceptions.md) |
| CLANG-564 | `labels::review` passes `noexcept_enforce` through, so a review-labelled assertion still terminates | defect | -- | [clang-564-review-label-noexcept-enforce.md](clang-564/clang-564-review-label-noexcept-enforce.md) |
| CLANG-565 | The P3100 null-dereference check misses member access, subscripts, virtual calls and (at -O2) member calls | defect | -- | [clang-565-p3100-null-deref-spellings-missed.md](clang-565/clang-565-p3100-null-deref-spellings-missed.md) |
| CLANG-566 | unevaluated member names in a constructor precondition (the standard's example) -- awaiting a ruling (DECISIONS.md section I) | divergence | -- | -- |
| CLANG-567 | a by-copy capture of a mutable lambda, named in a contract_assert in its body -- awaiting a ruling (DECISIONS.md section I) | divergence | -- | -- |
| CLANG-568 | `_Pre`/`_Post`/`_ContractAssert` are keywords in every C++ -fcontracts compile -- awaiting a ruling (DECISIONS.md section I) | divergence | -- | -- |
| CLANG-569 | comma-separated -fcontract-group-evaluation-semantic= diverges, and ContractOptions.h documents "specificity" matching -- awaiting a ruling (DECISIONS.md section I) | divergence | -- | -- |
| CLANG-570 | the assume semantic in constant evaluation evaluates the predicate (Clang) vs ignore (GCC) -- awaiting a ruling (DECISIONS.md section I) | divergence | -- | -- |
| CLANG-571 | Clang against libstdc++ loses the P3290 API, the assert integration and `contracts_implicit` -- awaiting a ruling (DECISIONS.md section I) | divergence | -- | -- |
| CLANG-572 | `using contract_control namespace` and qualified lookup -- awaiting a ruling (DECISIONS.md section I) | divergence | -- | -- |
| CLANG-573 | `contract_control (e)` is a prvalue of e, not an lvalue of a constexpr object -- awaiting a ruling (DECISIONS.md section I) | divergence | -- | -- |
| CLANG-574 | C predicate grammar -- *expression* (GCC) vs conditional-expression (Clang) -- awaiting a ruling (DECISIONS.md section I) | divergence | -- | -- |
| CLANG-575 | `"namespace": ""` means different things -- awaiting a ruling (DECISIONS.md section I) | divergence | -- | -- |
| CLANG-576 | sanitizer-vs-contract precedence differs by check -- awaiting a ruling (DECISIONS.md section I) | divergence | -- | -- |
| CLANG-596 | A P3595 dynamic selector reached through an inline namespace (or with an `abi_tag`) is mangled by hand from the string: the link fails, or with `provideweak` the weak default silently replaces the user's selector | defect | -- | [clang-596-dyn-selector-inline-namespace.md](clang-596/clang-596-dyn-selector-inline-namespace.md) |

## Tasks

Owed work that is not a defect and not a cleanup: a missing test, an owed
run, a decision owed, unimplemented scope. Same ID sequence as the table
above. Cleanups live in [`CLEANUP.md`](CLEANUP.md).

| ID | Summary | Kind | Where |
|----|---------|------|-------|
| CLANG-74 | Route LeakSanitizer reports through the contract-violation handler (assume/enforce), as ASan/UBSan/TSan/MSan are | task | -- |
| CLANG-75 | Sweep the remaining `-fsanitize=` checks (beyond ASan/UBSan/TSan/MSan) for contract routing | task | -- |
| CLANG-76 | Diagnose a meta-group that restricts to an empty member set ("no members of <group> support <semantic> yet"); construct the trigger first | task | `gcc/opts.cc`, `Driver/DiagnosticDriverKinds.td` |
| CLANG-77 | Implement the remaining implicit-assertion categories: int->float, `[[noreturn]]`-returns, pointer bounds, VLA/flex-array/C | task | `gcc/cp+gcc/ubsan.cc`, `expr.static.c` |
| CLANG-78 | A dynamic/label-selected semantic that can only yield nonthrowing results should make the contract not potentially-throwing | task | `gcc/cp/contracts.cc:422-447` |
| CLANG-79 | Make the success branch of a contract check "likely" (`__builtin_expect`-equivalent) in both compilers | task | `gcc/cp/contracts.cc`, `clang/lib/CodeGen/CGContracts.cpp` |
| CLANG-80 | Explore adding `pre` macros (pre/body idiom, as in BDE) to libc++/libstdc++ headers | task | -- |
| CLANG-82 | Mirror `p3098-except-init-enforce.C` and `p3098-except-init-quick.C` | task | `p3098-except-init.cpp`, `p3098-except-init-enforce.C` |
| CLANG-83 | Mirror `p3400-label-template.C` (a function template with a variable-template label, run) | task | `p3400-label-rshift.cpp`, `p3400-label-template.C` |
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
| CLANG-110 | Confirm or refute: Clang's default violation handler prints no semantic name; GCC's does | task | -- |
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
| CLANG-137 | Word the violation-handler signature diagnostics consistently with Clang's other diagnostics (decided 2026-09-25, `p3850impl/DECISIONS.md` A10) | task | `DiagnosticFrontendKinds.td`, `DiagnosticSemaKinds.td` |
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
| CLANG-161 | Resolve the `// FIXME: Figure out how to deal with VLA captures here` in the contract lambda-capture checker, with a test: VLA captures should be handled like any other (decided 2026-09-25, `p3850impl/DECISIONS.md` A12/G3: support VLAs) | task | `clang/lib/Sema/SemaContract.cpp` (`LambdaCaptureChecker::TraverseLambdaExpr`) |
| CLANG-163 | Upstreaming: split everything lambda-related (P3098 captures, capture machinery) into its own PR(s) in the branch-history mapping (decided 2026-09-25, `p3850impl/DECISIONS.md` D2) | task | `branch-history/` |
| CLANG-166 | Upstreaming: move `-fcontract-group-evaluation-semantic=` and `-fcontract-exceptions` to a later PR in the branch-history mapping (decided 2026-09-25, `p3850impl/DECISIONS.md` D5) | task | `branch-history/`, `include/clang/Options/Options.td` |
| CLANG-171 | Upstreaming: move `[[clang::contract_group]]` and its sibling attributes out of the first PR in the branch-history mapping (decided 2026-09-25, `p3850impl/DECISIONS.md` D9) | task | `branch-history/`, `include/clang/Basic/Attr.td` |
| CLANG-173 | `test/Parser/cxx-contracts.cpp` is still the 18-line original; source: "If that file ships in the series as-is, expect the comment again" | task | `test/Parser/cxx-contracts.cpp` |
| CLANG-479 | Add `__STDC_VERSION_CONTRACTS_H__` to `<contracts.h>` and predefine `__clang_contracts_p4299` under `-fcontracts-p4299`, both with the current private date (decided 2026-09-25, `p3850impl/DECISIONS.md` A8/G1, A9) | task | `clang/lib/Headers/contracts.h`, `clang/lib/Frontend/InitPreprocessor.cpp` |
| CLANG-480 | First refresh of the private feature-test-macro dates to 202609, per the list in `notadragon_wg21` `p3850impl/private-ftm-dates.md` (decided 2026-09-25, DECISIONS.md A9) | task | `clang/lib/Frontend/InitPreprocessor.cpp`, libc++ feature-test-macro generator |
| CLANG-577 | 16 P3100 `not --crash` tests pass with P3100 switched off | task | -- |
| CLANG-578 | `Runnable/postcondition-throw-noexcept-terminate.cpp` cannot tell terminate from a caught exception | task | -- |
| CLANG-579 | `p3099-message-runtime.cpp` / `p3099-message-attribute.cpp` pass with no handler call | task | -- |
| CLANG-580 | `C/contracts-trigger-enforced.c` does not check that the handler is invoked | task | `contracts-trigger-observed.c` |
| CLANG-581 | positive-only runtime tests: every case holds, so they pass with no contract evaluated | task | `library-compiler-interface.cpp` |
| CLANG-582 | tests whose claim needs contract evaluation do not pin the semantic | task | -- |
| CLANG-583 | two P3290 assert tests check claims with an assert that cannot fail | task | -- |
| CLANG-584 | CE-vs-runtime split tests check only the constant-evaluation half | task | -- |
| CLANG-585 | P3400R4 library surface absent from <contracts> | task | -- |
| CLANG-586 | The contract diagnostic for modifying a by-copy lambda capture says "captured by reference" (`err_contract_lambda_decl_ref_not_modifiable_lvalue`); fix the wording whatever DECISIONS I2 rules | task | `DiagnosticSemaKinds.td`, `SemaExpr.cpp` |
| CLANG-599 | Check in the Space build tree whether CLANG-539 (libc++ needs libcontracts only transitively) makes `OpenBugs/retval-throwing-cleanup.cpp` fail at load time rather than on CLANG-5; if so the CLANG-5 watch test cannot XPASS -- give it `-fcontracts` or an rpath | task | `clang/test/Contracts/OpenBugs/retval-throwing-cleanup.cpp` |
