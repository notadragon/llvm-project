---
id: 1180-p2900-base-tests
subject: '[clang][contracts][P2900] base-facility tests spanning several components'
depends: []
regenerates: []
fixes: []
coauthors: ['Eric Fiselier <eric@efcs.ca>']
---

## Rationale
The end-to-end tests for the base facility -- the ones that compile, link,
run, and check what actually happened.

Every commit from `1000-p2900-base-basic` to `1160-p2900-base-libcxx`
carries its own tests, and those are almost all `-fsyntax-only` and
`-verify`: they check that the right thing is diagnosed.  Not one of them
can tell whether a precondition was *evaluated*.  These can, and they are a
separate commit because they need the whole facility -- a parser, Sema,
CodeGen and a runtime to call -- so there is no earlier commit they could
travel with.  A test whose subject is one component -- a diagnostic, a
constant evaluation, a PCH round trip, the IR emitted -- is that
component's commit's, so each step of the series carries its own.

They are also the only tests that can catch a whole class of failure: a
contract that is silently not evaluated.  A predicate in a template that
never runs, a result binding that names a copy so a mutation
through it is lost, a coroutine postcondition that reads a destroyed frame
-- each produces no diagnostic and no crash, and each is invisible to a
`-verify` test.  Only counting what the handler saw distinguishes them from
correct behaviour.

The shape to know before reading them: shared headers do the work.
`contracts-support.h` gives a test a violation handler that records rather
than terminates, `event_sequence.h` makes evaluation *order* assertable, and
`source-location.h` checks the location a violation reports.  A test that only asserted "the program aborted" would pass for
the wrong reason most of the time, which is why so few of them do that.

Three clusters are worth a reviewer's attention, each covering a question
whose answer is not obvious from the code:

* **result bindings** -- identity, scalar mutation, class mutation and a
  reference return.  The question each answers is whether the name in the
  postcondition denotes the object being returned or a copy of it.
* **exceptions out of a predicate or out of a body** -- the throwing
  handler, the escaping postcondition, the destroyed return value on
  unwind, the function-try-block with no catch, `noexcept` termination.
* **templates**, which is where the base facility's instantiation paths
  were thinnest.  (The lambda tests are `1085-p2900-base-lambdas`'s.)

`contract-declarator-positions.cpp` is the fourth, and the clearest example
of why these tests run rather than compile.  A
function-contract-specifier-seq follows the *complete* declarator, so it
belongs to the function that declarator declares however complicated the
declarator is -- including when the return type contains a parameter list of
its own, as in `int (*b1(int i))(int) pre(i > 0)` and its trailing-return
spellings.  Two distinct things can go wrong there and a compile-only test
cannot tell them apart: the contract can bind to an abstract declarator that
never becomes a function and be discarded in silence, or it can reach the
right function while its predicate is parsed in the return type's parameter
scope, so a name in it resolves to a parameter that has no instance at the
call.  The `d1`/`d2` pair separates them -- the function and its return type
each declare a parameter spelled `i`, of different types, and the two rows
invert the same predicate, so a wrong binding fails both and a dropped
contract fails `d2` alone.  Clang is correct on all of it; the file is the
pin.

## Compile gap
Depends on the whole of `1000`-`1170`: a parser, Sema, CodeGen for every
semantic (`1170-p2900-base-codegen-handler`) and the runtime the violation
calls reach (`1165-p2900-base-libcxxabi`, libc++abi).  Nothing to stub:
these are test files, and nothing in the compiler refers to them.  This
commit ends the second half of S6 (S6b, DECISIONS.md E269 (a)), with
`1170`; `violation_handler.pass.cpp`, libc++'s run test of the handler, is
here for the same reason.

## Contents
- clang/test/Contracts/Runnable/breathing-test.cpp : *
- clang/test/Contracts/Runnable/contract-assert-handler-throw-catchable.cpp : *
- clang/test/Contracts/Runnable/contract-classtemplate-outofline.cpp : *
- clang/test/Contracts/Runnable/definition-omits-contracts-run.cpp : *
- clang/test/Contracts/Runnable/contract-declarator-positions.cpp : *
- clang/test/Contracts/Runnable/contract-dependent-predicate-temporary.cpp : *
- clang/test/Contracts/Runnable/contract-result-binding-identity.cpp : *
- clang/test/Contracts/Runnable/contract-result-binding-mutation-class.cpp : *
- clang/test/Contracts/Runnable/contract-result-binding-mutation.cpp : *
- clang/test/Contracts/Runnable/contract-retval-destroyed-on-unwind.cpp : *
- clang/test/Contracts/Runnable/contracts-support.h : #0, /^public:$/, /^   _DetectionMode detection_mode\(\) const noexcept;$/, /^struct _ContractViolationImpl \{$/, /^  std::source_location location = std::source_location::current\(\);$/, /^_DetectionMode contract_violation::detection_mode\(\) const noexcept \{ return __impl_\->mode; \}$/
- clang/test/Contracts/Runnable/coroutine-contract-parameters.cpp : *
- clang/test/Contracts/Runnable/decl.contracts.res.cpp : *
- clang/test/Contracts/Runnable/deducing-this-runtime.cpp : *
- clang/test/Contracts/Runnable/evaluation-order.cpp : *
- clang/test/Contracts/Runnable/function-try-block-no-catch.cpp : *
- clang/test/Contracts/Runnable/my_assert.h : *
- clang/test/Contracts/Runnable/noexceptions-contracts.cpp : *
- clang/test/Contracts/Runnable/postcondition-result-name-mangling.cpp : *
- clang/test/Contracts/Runnable/postcondition-throw-escapes-try.cpp : *
- clang/test/Contracts/Runnable/postcondition-throw-noexcept-terminate.cpp : *
- clang/test/Contracts/Runnable/result-name-reference-return.cpp : *
- clang/test/Contracts/Runnable/smf-handler-throws-terminate.cpp : *
- clang/test/Contracts/Runnable/source-location.h : *
- clang/test/Contracts/Runnable/violation-comment-kind.cpp : *
- clang/test/Contracts/Runnable/violation-handler-throws-noexcept.cpp : *
- clang/test/Contracts/Runnable/violation-handler-throws-observe.cpp : *
- clang/test/Contracts/Runnable/violation-template-function-name.cpp : *
- clang/test/Contracts/Runnable/void-postcondition-explicit-return-test.cpp : *
- clang/test/Contracts/Runnable/void-postcondition-test.cpp : *
- clang/test/Contracts/Runnable/constify-requires-expr.cpp : *
- clang/test/Contracts/block-scope-first-decl-contract.cpp : *
- clang/test/Contracts/constexpr-observe-fold-drops-runtime-check.cpp : *
- clang/test/Contracts/contract-classtemplate-pack-member-fold.cpp : *
- clang/test/Contracts/contract-comment-blank-line.cpp : *
- clang/test/Contracts/contract-comment-macro.cpp : *
- clang/test/Contracts/contract-comment-macro.h : *
- clang/test/Contracts/contract-repeated-location.cpp : *
- clang/test/Contracts/ctor-contracts-no-ctor-aliases.cpp : *
- clang/test/Contracts/default-handler-demangle-leak.cpp : *
- clang/test/Contracts/dtor-contracts-no-ctor-aliases.cpp : *
- clang/test/Contracts/explicit-spec-contract-dropped.cpp : *
- clang/test/Contracts/Runnable/explicit-spec-decl-renamed-params.cpp : *
- clang/test/Contracts/Runnable/contracts-tmpl-spec2.cpp : *
- clang/test/Contracts/Runnable/contracts-friend1.cpp : *
- clang/test/Contracts/hidden-friend-template-pre.cpp : *
- clang/test/Contracts/module-inline-checked-contract.cpp : *
- clang/test/Contracts/module-template-contract-export.cpp : *
- clang/test/Contracts/nested-assert-in-stmt-expr.cpp : *
- clang/test/Contracts/predicate-throw-constructor.cpp : *
- clang/test/Contracts/predicate-throw-delete.cpp : *
- clang/test/Contracts/predicate-throw-array-filler.cpp : *
- clang/test/Contracts/predicate-throw-default-arg.cpp : *
- clang/test/Contracts/predicate-throw-new-array.cpp : *
- clang/test/Contracts/Runnable/pch-contracts-runtime.cpp : *
- clang/test/Contracts/Runnable/predicate-exception-quick-enforce.cpp : *
- clang/test/Contracts/Runnable/result-name-deduced.cpp : *
- clang/test/Contracts/Runnable/this-param-out-of-class.cpp : *
- clang/test/Contracts/Runnable/post-empty-class-member-call.cpp : *
- clang/test/Contracts/Runnable/contract-retval-destroyed-on-unwind-coro.cpp : *
- clang/test/Contracts/Runnable/post-result-address-register-returned.cpp : *
- clang/test/Contracts/Runnable/post-callee-destroyed-param-run.cpp : *
- clang/test/Contracts/Runnable/dtor-post-after-virtual-base-run.cpp : *
- clang/test/Contracts/Runnable/dtor-pre-virtual-call-vptr-run.cpp : *
- clang/test/Contracts/Runnable/handler-throw-structor-subobjects-run.cpp : *
- clang/test/Contracts/Runnable/coroutine-observe-pre-exn-slot-run.cpp : *
- clang/test/Contracts/Runnable/post-void-return-run.cpp : *
- clang/test/Contracts/Runnable/union-defaulted-copy-contract-run.cpp : *
- clang/test/Contracts/Runnable/contract-outlined-lambda-in-template.cpp : #0
- clang/test/Contracts/Runnable/generic-lambda-own-contracts.cpp : #0
- clang/test/Contracts/Runnable/lambda-capture-contract-in-template.cpp : #0
- clang/test/Contracts/Runnable/lambda-capture-in-contract.cpp : #0
- clang/test/Contracts/Runnable/lambda-capture-this-predicate.cpp : #0
- clang/test/Contracts/Runnable/lambda-conversion-member-post-result.cpp : *
- clang/test/Contracts/Runnable/lambda-contract-in-template.cpp : #0
- clang/test/Contracts/Runnable/lambda-declaration-entities.cpp : #0
- clang/test/Contracts/Runnable/lambda-in-postcondition-result-name.cpp : #0
- clang/test/Contracts/Runnable/lambda-own-contracts-in-contract-specifier.cpp : *
- clang/test/Contracts/Runnable/lambda-pre-explicit-capture.cpp : #0
- clang/test/Contracts/Runnable/lambda-test.cpp : #0
- clang/test/Contracts/Runnable/predicate-lambda-pack-capture.cpp : #0
- clang/test/Contracts/Runnable/stmt-expr-local-generic-lambda.cpp : #0
- clang/test/Contracts/generic-lambda-free-function-capture.cpp : #0
- clang/test/Contracts/nsdmi-lambda-contract-this.cpp : #0
- clang/test/Contracts/redecl-omit-contract-lambda.cpp : #0
- clang/test/Contracts/redecl-unnamed-param-lambda-capture.cpp : #0
- clang/test/Contracts/result-binding-lambda-capture.cpp : #0
- clang/test/Contracts/matrix-notional-run*.cpp : *
- libcxx/test/std/contracts/violation_handler.pass.cpp : *
- clang/test/Contracts/module-imported-template-contracts.cpp : *
- clang/test/Contracts/module-inline-namespace-class-template-contracts.cpp : *
- clang/test/Contracts/module-partition-reexport-contracts.cpp : *
- clang/test/Contracts/module-partitioned-templates-impl-unit-contracts.cpp : *
- clang/test/Contracts/module-extern-template-friend-lambda-contracts.cpp : *
- clang/test/Contracts/pch-chain-contracts.cpp : *
- clang/test/Contracts/Runnable/event-log.h : *
- clang/test/Contracts/Runnable/emission-paths.cpp : *
- clang/test/Contracts/Runnable/function-contract-evaluation.cpp : *
- clang/test/Contracts/Runnable/function-contract-order.cpp : *
- clang/test/Contracts/Runnable/coroutine-contracts.cpp : *
- clang/test/Contracts/Runnable/handler-replacement-scenarios.cpp : *
- clang/test/Contracts/Runnable/member-function-contract-counts.cpp : *
- clang/test/Contracts/Runnable/violation-in-catch-block.cpp : *
- clang/test/Contracts/Runnable/handler-and-evaluation-exception-lifetime.cpp : *
- clang/test/Contracts/Runnable/enforce-terminates-after-handler.cpp : *
- clang/test/Contracts/Runnable/invoke-default-handler-from-replacement.cpp : *
- clang/test/Contracts/Runnable/contract-lambda-numbering-redeclaration-run.cpp : *
- clang/test/Contracts/Runnable/predicate-temporary-cleanup.cpp : *
- clang/test/Contracts/Runnable/extern-c-callee-checks-from-c-caller.cpp : *
- clang/test/Contracts/Runnable/defaulted-after-declaration-contracts-run.cpp : *
