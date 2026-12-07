---
id: 1080-p2900-base-sema-templates
subject: '[clang][contracts][P2900] instantiate contracts in templates'
depends: []
regenerates: []
fixes: []
coauthors: ['Eric Fiselier <eric@efcs.ca>']
---

## Rationale
Instantiating a contract into a template specialization.

A function template's or a class template member's contract-specifier is
given to the specialization: `TemplateDeclInstantiator` passes a member's
contracts on, `InstantiateContractSpecifier` (`1065-p2900-base-sema-checks`)
substitutes a specialization's when its definition is instantiated, and
`InstantiateFunctionContractsOnUse` when it is odr-used, since a function's
contract assertions are needed then too.  `TransformContractStmt` itself --
substituting one assertion -- is `1060-p2900-base-sema-core`'s, with the
node: every statement node needs its transform from the commit that adds it,
and a `contract_assert` in a template body goes through it.  Carrying a
lambda's contracts onto the call operator that `TransformLambdaExpr` builds
afresh is `1085-p2900-base-lambdas`.

**Contract assertions are never part of the immediate context.**  A
function's contracts are substituted when its definition is instantiated or
when it is odr-used, never while its declaration is substituted during
deduction or overload resolution, so an error in a predicate -- a result
name of type `void`, a member that does not exist for this `T`, a
conversion to `bool` that fails -- is a hard error at the point of
instantiation, not a substitution failure that would quietly remove a
candidate ([dcl.contract.func]: contract assertions are not part of the
immediate context).  Nothing about a function's overload set or its
SFINAE-visible properties may depend on the contents of its contract
assertions; `result-name-void-instantiation-not-sfinae.cpp` and
`overload-resolution-ignores-contracts.cpp` pin that.

## Compile gap
Needs `1060-p2900-base-sema-core`'s `TransformContractStmt` and
`1065-p2900-base-sema-checks`'s `InstantiateContractSpecifier`; both precede
it.  Before this commit a specialization carries no contracts of its own;
`1060-p2900-base-sema-core`'s "not yet implemented" scaffolds read its
pattern's instead, so the gap is never silent.

None outward.

## Contents
- clang/lib/Sema/SemaTemplateInstantiate.cpp : @TransformDeclRefExpr
- clang/lib/Sema/SemaContract.cpp : @InstantiateFunctionContractsOnUse
- clang/lib/Sema/SemaTemplateInstantiateDecl.cpp : #0, #3, #4, #5, #6, #7, #8, #9, #12, #15, /^      isa<ContractResultBindingDecl>\(D\) \|\|$/
- clang/test/Contracts/Sema/contract-unexpanded-pack.cpp : *
- clang/test/Contracts/Sema/deducing-this-postcondition-param-dependent.cpp : *
- clang/test/Contracts/Sema/postcondition-pack-const.cpp : *
- clang/test/Contracts/Sema/postcondition-pack-empty.cpp : *
- clang/test/Contracts/Sema/postcondition-redecl-dependent-param.cpp : *
- clang/test/Contracts/constify-template-params.cpp : *
- clang/test/Contracts/contract-dependent-predicate-temporary-ast.cpp : *
- clang/test/Contracts/contract-instantiate-on-use.cpp : *
- clang/test/Contracts/overload-resolution-ignores-contracts.cpp : *
- clang/test/Contracts/template-contract-diagnostics.cpp : *
- clang/test/Contracts/variadic-contracts.cpp : *
- clang/test/Contracts/result-name-void-instantiation-not-sfinae.cpp : *
- clang/test/Contracts/parse-contract-basics-template.cpp : *
- clang/test/Contracts/friend-access-in-predicate.cpp : *
- clang/test/Contracts/pch-contract-bits.cpp : *
- clang/test/Contracts/explicit-instantiation-contract.cpp : *
- clang/test/Contracts/constification-overload-and-instantiation.cpp : *
