---
id: 1070-p2900-base-sema-predicate-scope
subject: '[clang][contracts][P2900] predicate scope: constification, odr-use and result names'
depends: []
regenerates: []
fixes: []
coauthors: ['Eric Fiselier <eric@efcs.ca>']
---

## Rationale
What a contract predicate may name, and what naming it means:
constification and the odr-use rules.  What a lambda in a predicate
captures, and how, is `1085-p2900-base-lambdas`.

This is split out from `1060-p2900-base-sema-core` because it is a
different question.  That commit answers "is this contract-specifier
well-formed and does it agree with the other declarations of its
function"; this one answers "inside the predicate, what does an identifier
denote".  Its `SemaContract.cpp` side -- `getContractConstification`,
`isUsageAcrossContract` and the scope walk behind them -- is
`1065-p2900-base-sema-checks`'s, and the contract-scope stack those read,
with an id-expression naming a result name, `1060-p2900-base-sema-core`'s;
what is here is mostly in `SemaExpr.cpp`,
because the rules are modifications to how ordinary name handling behaves in
one context.

**Constification is the centre of it.**  [basic.contract.general] makes an
id-expression naming a variable, a parameter or `this` behave as
const-qualified inside a predicate, so that a predicate cannot write to
what it is describing.  `getContractConstification` is the one place that
decides, from the contract scope the predicate is parsed (or instantiated)
in: the reference gets a const type, and the assignment diagnostics ask
the same scope while they are given.  The `note_contract_context`
note exists because the error is otherwise unexplainable -- a variable is
const here and not three lines away, and the note is what points at the
`pre` that made it so.

**`ContractAssertScope` is a scope flag that deliberately does not nest.**
The comment on it says why: a predicate is its own full-expression, and the
constification and result-name rules apply to that predicate alone, not to
a lambda body or statement-expression written inside it.  Every other scope
flag describes everything nested within it, so this one reads as an anomaly
until you know that.  The flag itself, and the `uint64_t` widening its bit
32 forces, are `1015-p2900-base-parse`'s, where the parser first opens it;
the rules that read it are here.

`SemaCoroutine.cpp` carries [dcl.fct.def.coroutine]/5: an odr-use of a
non-reference parameter in a coroutine's postcondition is ill-formed.
Neither compiler enforced it until this branch did.

## Compile gap
Needs `1060-p2900-base-sema-core` for the contract-scope stack
(`PushContractScope`, `getCurrentContractEntry`, `isContractAssertionContext`,
declared in `Sema.h` and `ScopeInfo.h` there) and for
`ContractResultBindingDecl` attachment and naming, and
`1065-p2900-base-sema-checks` for `getContractConstification`; both precede
this commit.

**No stubs are owed forward.**  Everything here is a rule applied on an
existing path -- `BuildDeclarationNameExpr`, `DiagnoseConstAssignment` --
rather than a new entry point somebody else calls.  `getCurrentThisType`
keeps the uncontracted `this` type for `1085-p2900-base-lambdas`'s
`*this`-capture path, which is its only reader.

**Behaviour trap, and it is the important one for this commit:** without
it, every path still compiles and every predicate still evaluates.  What is
lost is silent -- a predicate may assign to the variable it is testing, and
the coroutine parameter rule is not applied.  The failure mode of omitting this commit is
a program that builds and runs and quietly means something else, which is
why its 22 test files are nearly all `-verify` tests asserting that
specific things are *rejected*.

## Contents
- clang/include/clang/Sema/Scope.h : #0
- clang/include/clang/Sema/Sema.h : #10
- clang/lib/Sema/SemaCoroutine.cpp : *
- clang/lib/Sema/SemaExpr.cpp : #0, #1, #4, #11, #12, #13, #18, #19, #20, /^  \/\/ \[dcl\.contract\.func\]: a function's contract assertions are needed when it$/, /^  if \(ContractsNeeded\)$/
- clang/lib/Sema/SemaExprCXX.cpp : #2
- clang/test/Contracts/Sema/contract-predicate-constify-storage.cpp : *
- clang/test/Contracts/Sema/deducing-this-no-this-in-predicate.cpp : *
- clang/test/Contracts/Sema/deducing-this-postcondition-param.cpp : *
- clang/test/Contracts/Sema/expr.prim.closure.cpp : *
- clang/test/Contracts/Sema/postcondition-discarded-operand-dependent.cpp : *
- clang/test/Contracts/Sema/postcondition-unevaluated-operand.cpp : *
- clang/test/Contracts/Sema/pr126897.cpp : *
- clang/test/Contracts/constification.cpp : *
- clang/test/Contracts/contract-capture-note-location.cpp : *
- clang/test/Contracts/coroutine-compat.cpp : *
- clang/test/Contracts/coroutine-postcondition-param.cpp : *
- clang/test/Contracts/coroutine-postcondition-unnamed-param.cpp : *
- clang/test/Contracts/postcondition-param-and-capture-diagnostics.cpp : *
- clang/test/Contracts/result-name-shadows-template-param.cpp : *
- clang/test/Contracts/result-name-and-assertion-scope.cpp : *
- clang/test/Contracts/this-in-out-of-line-member-contract.cpp : *
- clang/test/Contracts/unused-param-in-contract.cpp : *
- clang/test/Contracts/constify-ref-nttp.cpp : *
- clang/test/Contracts/constify-structured-binding.cpp : *
- clang/test/Contracts/stmt-expr-local-constified.cpp : *
- clang/test/Contracts/predicate-await-forms.cpp : *
- clang/test/Contracts/postcondition-outer-local.cpp : *
- clang/test/Contracts/static-member-contract-this.cpp : *
