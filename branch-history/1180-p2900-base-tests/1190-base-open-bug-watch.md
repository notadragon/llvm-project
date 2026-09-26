---
id: 1190-base-open-bug-watch
subject: '[clang][contracts][P2900] watch tests for the bugs still open here'
depends: [1180-p2900-base-tests]
regenerates: []
fixes: []
---

## Rationale
Watch tests for defects that are still open -- on this branch, or on the GCC
fork this one is mirrored against -- kept together so that dropping them is
one decision rather than seven.

Most are an `XFAIL` pinning behaviour we know to be wrong: the test fails
today, and the day it starts passing the suite says so.  They are
deliberately not filed against the features they touch, because they do not
describe those features -- they describe what is broken.  `open-issues/`
carries the writeups.

One is the opposite and is not xfailed, because the defect it watches is
GCC's: `postcondition-undeduced-result.cpp` pins behaviour that is correct
here and wrong there, so a regression on this side is caught while the mirror
on that side stays xfailed.  Same test content, per-compiler expectation.

They come after `1180-p2900-base-tests` because several exercise the base
facility end to end and need the same harness.


## Compile gap
None.  Every one is a test file; nothing in the compiler depends on them.

## Contents
- clang/test/Contracts/OpenBugs/address-before-ctor-member.cpp : *
- clang/test/Contracts/OpenBugs/address-before-ctor-vbase.cpp : *
- clang/test/Contracts/OpenBugs/deferred-friend-contract-mismatch.cpp : *
- clang/test/Contracts/OpenBugs/postcondition-undeduced-result.cpp : *
- clang/test/Contracts/OpenBugs/retval-throwing-cleanup.cpp : *
- clang/test/Contracts/OpenBugs/this-in-xobj-noexcept-specifier.cpp : *
- clang/test/Contracts/OpenBugs/this-in-xobj-trailing-return-type.cpp : *
- clang/test/Contracts/OpenBugs/deleted-violation-handler.cpp : *
- clang/test/Contracts/OpenBugs/noexcept-violation-handler.cpp : *
- clang/test/Contracts/OpenBugs/violation-handler-cv-param.cpp : *
- clang/test/Contracts/OpenBugs/ast-traversal-skips-contract-parts.cpp : *
- clang/test/Contracts/OpenBugs/astimporter-contracts-unimported.cpp : *
- clang/test/Contracts/OpenBugs/bytecode-contract-assert.cpp : *
- clang/test/Contracts/OpenBugs/bytecode-pre-post-violation.cpp : *
- clang/test/Contracts/OpenBugs/constexpr-delete-nonvirtual-dtor.cpp : *
- clang/test/Contracts/OpenBugs/constexpr-double-destroy.cpp : *
- clang/test/Contracts/OpenBugs/contract-bits-lost-in-pch.cpp : *
- clang/test/Contracts/OpenBugs/contract-on-deleted-or-defaulted.cpp : *
- clang/test/Contracts/OpenBugs/contract-stmt-end-loc.cpp : *
- clang/test/Contracts/OpenBugs/default-handler-demangle-leak.cpp : *
- clang/test/Contracts/OpenBugs/fno-contracts-driver-link.cpp : *
- clang/test/Contracts/OpenBugs/lambda-modifies-param-in-pre.cpp : *
- clang/test/Contracts/OpenBugs/odr-hash-ignores-contracts.cpp : *
- clang/test/Contracts/OpenBugs/postcondition-const-function-pointer-param.cpp : *
- clang/test/Contracts/OpenBugs/postcondition-function-param-reason.cpp : *
- clang/test/Contracts/OpenBugs/result-name-attributes.cpp : *
- clang/test/Contracts/OpenBugs/result-name-decl-printed-twice.cpp : *
- clang/test/Contracts/OpenBugs/std-module-contracts-names.cpp : *
- clang/test/Contracts/OpenBugs/typedef-requires-clause.cpp : *
- clang/test/Contracts/OpenBugs/contract-assert-vla-implicit-capture.cpp : *
- clang/test/Contracts/OpenBugs/ast-print-contract-after-virt-specifier.cpp : *
- clang/test/Contracts/OpenBugs/ast-print-contract-assert-layout.cpp : *
- clang/test/Contracts/OpenBugs/block-scope-decl-then-def-contract.cpp : *
- clang/test/Contracts/OpenBugs/block-scope-first-decl-contract.cpp : *
- clang/test/Contracts/OpenBugs/clang-cl-std-latest.cpp : *
- clang/test/Contracts/OpenBugs/constexpr-ctor-contracts.cpp : *
- clang/test/Contracts/OpenBugs/constexpr-dtor-contracts.cpp : *
- clang/test/Contracts/OpenBugs/constexpr-observe-fold-drops-runtime-check.cpp : *
- clang/test/Contracts/OpenBugs/constexpr-observe-nonconstant-predicate.cpp : *
- clang/test/Contracts/OpenBugs/constexpr-post-reference-result.cpp : *
- clang/test/Contracts/OpenBugs/constexpr-result-name-in-lambda.cpp : *
- clang/test/Contracts/OpenBugs/constexpr-result-name-subobject.cpp : *
- clang/test/Contracts/OpenBugs/constify-ref-nttp.cpp : *
- clang/test/Contracts/OpenBugs/constify-requires-expr.cpp : *
- clang/test/Contracts/OpenBugs/constify-structured-binding.cpp : *
- clang/test/Contracts/OpenBugs/contract-assert-cxx98.cpp : *
- clang/test/Contracts/OpenBugs/contract-attr-dependent-condition.cpp : *
- clang/test/Contracts/OpenBugs/contract-explicit-copy-capture.cpp : *
- clang/test/Contracts/OpenBugs/contract-ref-capture-constify.cpp : *
- clang/test/Contracts/OpenBugs/ctor-contracts-no-ctor-aliases.cpp : *
- clang/test/Contracts/OpenBugs/ctor-pre-member-in-lambda.cpp : *
- clang/test/Contracts/OpenBugs/ctor-pre-static-overload.cpp : *
- clang/test/Contracts/OpenBugs/decl-contract-lambda-default-arg.cpp : *
- clang/test/Contracts/OpenBugs/default-outofline-contract.cpp : *
- clang/test/Contracts/OpenBugs/dtor-contracts-deleting-dtor.cpp : *
- clang/test/Contracts/OpenBugs/dtor-contracts-no-ctor-aliases.cpp : *
- clang/test/Contracts/OpenBugs/dtor-redecl-contracts-not-compared.cpp : *
- clang/test/Contracts/OpenBugs/explicit-spec-contract-dropped.cpp : *
- clang/test/Contracts/OpenBugs/explicit-spec-contract-mismatch.cpp : *
- clang/test/Contracts/OpenBugs/extension-contract-assert-without-contracts.cpp : *
- clang/test/Contracts/OpenBugs/extension-pre-without-contracts.cpp : *
- clang/test/Contracts/OpenBugs/hidden-friend-template-pre.cpp : *
- clang/test/Contracts/OpenBugs/lambda-contract-only-capture.cpp : *
- clang/test/Contracts/OpenBugs/local-class-in-contract-assert-lambda.cpp : *
- clang/test/Contracts/OpenBugs/local-class-in-predicate-lambda.cpp : *
- clang/test/Contracts/OpenBugs/module-inline-checked-contract.cpp : *
- clang/test/Contracts/OpenBugs/module-template-contract-export.cpp : *
- clang/test/Contracts/OpenBugs/nested-assert-in-stmt-expr.cpp : *
- clang/test/Contracts/OpenBugs/nsdmi-lambda-contract-this.cpp : *
- clang/test/Contracts/OpenBugs/observe-warning-unused-var-eval.cpp : *
- clang/test/Contracts/OpenBugs/pch-checked-contract.cpp : *
- clang/test/Contracts/OpenBugs/pch-contract-semantic.cpp : *
- clang/test/Contracts/OpenBugs/post-capture-kind-on-predicate.cpp : *
- clang/test/Contracts/OpenBugs/post-odr-use-template-shapes.cpp : *
- clang/test/Contracts/OpenBugs/postcondition-outer-local.cpp : *
- clang/test/Contracts/OpenBugs/predicate-throw-constructor.cpp : *
- clang/test/Contracts/OpenBugs/predicate-throw-default-arg.cpp : *
- clang/test/Contracts/OpenBugs/predicate-throw-new-array.cpp : *
- clang/test/Contracts/OpenBugs/redecl-condition-folded.cpp : *
- clang/test/Contracts/OpenBugs/redecl-post-param-const-class-template.cpp : *
- clang/test/Contracts/OpenBugs/redecl-post-param-const.cpp : *
- clang/test/Contracts/OpenBugs/redecl-result-name-presence.cpp : *
- clang/test/Contracts/OpenBugs/result-binding-lambda-capture.cpp : *
- clang/test/Contracts/OpenBugs/result-binding-lambda-explicit-capture.cpp : *
- clang/test/Contracts/OpenBugs/result-binding-lambda-ref-constify.cpp : *
- clang/test/Contracts/OpenBugs/result-name-explicit-capture.cpp : *
- clang/test/Contracts/OpenBugs/result-name-shadows-lambda-capture.cpp : *
- clang/test/Contracts/OpenBugs/result-name-shadows-parameter.cpp : *
- clang/test/Contracts/OpenBugs/rethrow-bypass-callee-precondition.cpp : *
- clang/test/Contracts/OpenBugs/rethrow-bypass-volatile-read.cpp : *
- clang/test/Contracts/OpenBugs/rethrow-bypass-weak-callee.cpp : *
- clang/test/Contracts/OpenBugs/retval-leak-throwing-post-capture.cpp : *
- clang/test/Contracts/OpenBugs/self-name-in-own-contract.cpp : *
- clang/test/Contracts/OpenBugs/stmt-expr-local-constified.cpp : *
- clang/test/Contracts/OpenBugs/template-decl-contract-lambda.cpp : *
- clang/test/Contracts/OpenBugs/ce-assume-false-predicate.cpp : *
- clang/test/Contracts/OpenBugs/ce-assume-nonconstant-predicate.cpp : *
- clang/test/Contracts/OpenBugs/contract-copy-capture-constify.cpp : *
- clang/test/Contracts/OpenBugs/ctor-pre-qualified-member-rejected.cpp : *
- clang/test/Contracts/OpenBugs/ctor-pre-unevaluated-member.cpp : *
