---
id: 1065-p2900-base-sema-checks
subject: '[clang][contracts][P2900] check what a contract predicate names'
depends: []
regenerates: []
fixes: []
coauthors: ['Eric Fiselier <eric@efcs.ca>']
---

## Rationale
The checks on what a contract predicate names, and the instantiation of a
contract-specifier: the half of contracts Sema that reads the contract
scope `1060-p2900-base-sema-core` sets up.

* **Constification.**  `getContractConstification` decides, from the
  contract scope a predicate is parsed or instantiated in, whether an
  id-expression is const there ([expr.prim.id.unqual]), with
  `isUsageAcrossContract` and the scope walk (`ScopeWalker`) beneath it;
  `adjustCXXThisTypeForContracts` does the same for `this`.  The
  `SemaExpr.cpp` side of those rules is `1070-p2900-base-sema-predicate-scope`.
* **The parameters a postcondition odr-uses** ([dcl.contract.func]): a
  non-reference parameter a postcondition odr-uses must be const on every
  declaration (`diagnoseParamTypes`, `CheckPostconditionParamsOnRedecl`),
  and a coroutine's may not be odr-used there at all
  (`diagnoseCoroutinePostconditionParams`).  The visitors skip the
  potential results of a discarded-value expression, which are not
  odr-used.
* **A non-static member in a constructor precondition or a destructor
  postcondition** ([over.call.func], [expr.prim.id.general]): an implied
  `this` there names an object not within its lifetime, unless the
  reference is unevaluated or overload resolution selects a static member
  (`BuildImplicitMemberExprInContract`).
* **Instantiation and rebuilding.**  `InstantiateContractSpecifier`
  substitutes a template's specifier into a specialization, and
  `RebuildContractsWithPlaceholderReturnType` rebuilds a non-template's once
  its deduced return type is known, both through `SetTransformedContracts`.

**Why a deduced-return postcondition is rebuilt rather than parsed late.**
A postcondition of `auto f() post(r : ...)` names the result before the
return type is known: the result name's type is the placeholder until the
body has been parsed and the type deduced ([dcl.contract.res]).  The
predicate is parsed where it is written, with the result name and every
expression involving it type-dependent, and is rebuilt through
`TreeTransform` once the function body is complete -- the same machinery
template instantiation uses.  Parsing the predicate late instead (caching
its tokens until after the body) would make the contracts of a function
with a deduced return type the only ones that depend on token replay after
the definition, would leave the declaration with no contracts while its
body is parsed (so nothing could check redeclarations or recursive calls
against them in the meantime), and would not help a non-defining
declaration, which cannot name its result until a definition is seen.
Rebuilding keeps one representation: the specifier the declaration owns
from the start, made concrete when the type is known; a lambda in the
predicate stays dependent until then, so its closure type and its captures
are formed with the deduced type.

These are the rules a reviewer of predicate semantics reads together; the
declaration-level rules -- attaching, matching redeclarations, rejecting
contracts where [dcl.contract.func] forbids them -- are 1060's.

A `[[clang::musttail]]` return in a function with a postcondition is
rejected in `checkMustTailAttr` (`SemaStmt.cpp`), whatever the semantic:
the postconditions follow the call, so it is not in tail position
(`musttail-postcondition.cpp`).

## Compile gap
Needs `1060-p2900-base-sema-core` for the contract-scope stack and the
declarations in `Sema.h`, which precede it.  The rebuild and the
instantiation call `TreeTransform::TransformContractStmt`, which 1060
defines with the node.  `InstantiateContractSpecifier` is called from
`1080-p2900-base-sema-templates`; both are in the same pull request (S3),
whose end is the boundary that must build.

Its calls from 1060's functions -- `CheckFunctionContracts`,
`ActOnContractsOnFinishFunctionDecl`, `ActOnLateParsedFunctionContracts` --
are cut pieces of those functions claimed here (`splits.md`), as are the
`SemaDecl.cpp` calls of `CheckPostconditionParamsOnRedecl` and
`ActOnContractsOnFinishFunctionBody`.

None outward.

## Contents
- clang/include/clang/Basic/DiagnosticSemaKinds.td : #0, /\bdef\s+err_typecheck_assign_constified\b/, /\bdef\s+err_contract_postcondition_parameter_type_invalid\b/, /\bdef\s+note_contract_postcondition_parameter_use\b/, /\bdef\s+err_contract_coroutine_postcondition_param\b/, /\bdef\s+note_contract_coroutine_postcondition_param\b/, /\bdef\s+note_cxx_this_const_in_contract_introduced_here\b/, /\bdef\s+err_contract_member_access_without_object\b/, /\bdef\s+err_contract_musttail_postcondition\b/, #2:0
- clang/lib/Sema/SemaContract.cpp : /^struct ScopeEntry \{$/, @walkStartContext, /^struct ScopeWalker \{$/, @getScopeEntries, @ScopeEntry, /^getInterveningContractEntry\(/, @getParamNameForDiag, @isOwnValueParmOdrUse, /^\/\/ The odr-uses of a function's parameters in its postconditions$/, /^  bool Entered = false;$/, @ValueRAII, @Derived, @ParamReferenceChecker, /^  const FunctionDecl \*FD;$/, /^  ContractStmt \*CurrentContract = nullptr;$/, /^  DenseSet<ParmVarDecl \*> DiagnosedDecls;$/, /^  struct Use \{$/, /^  ParamReferenceChecker\(Sema &S, const FunctionDecl \*FD,$/, @diagnoseRedeclParamConst, @diagnoseParamTypes, /^\/\/ The parameters a redeclaration's postconditions odr-use\.$/, @PostconditionParamUseCollector, @CheckPostconditionParamsOnRedecl, /^\/\/ The parameters a coroutine's postconditions odr-use\.$/, @CoroutineParamUseFinder, /^  explicit CoroutineParamUseFinder/, @diagnoseCoroutinePostconditionParams, @CheckFunctionContracts:1, @holdsPatternContractSpecifier, @InstantiateContractSpecifier, @SetTransformedContracts:0, @SetTransformedContracts:2, @ActOnLateParsedFunctionContracts:1, @ActOnContractsOnFinishFunctionDecl:1, /^\/\/ Rebuilding contracts once a placeholder return type is deduced\.$/, @RebuildContractsWithPlaceholderReturnType, @ActOnContractsOnFinishFunctionBody, @isUsageAcrossContract, @adjustCXXThisTypeForContracts, @isDirectlyInContractPredicate, /^std::optional<ExprResult> Sema::BuildImplicitMemberExprInContract\($/, /^  if \(Where < 0\)$/, /^\/\/\/ Rebuilds a contract specifier once the return type it names as a$/, /^        isa<ParmVarDecl, DecompositionDecl>\(OldVar\)\)$/, /^\/\/\/ \[expr\.prim\.id\.unqual\]\/3\+d$/, /^      CSR\->KeywordLoc\.isValid\(\) &&$/, /^  \/\/ \-\- a variable declared outside of C \.\.\.$/
- clang/lib/Sema/SemaDecl.cpp : #19, #26
- clang/lib/Sema/SemaExprMember.cpp : *
- clang/lib/Sema/SemaOverload.cpp : @PerformImplicitObjectArgumentInitialization
- clang/test/Contracts/Sema/over.call.func.cpp : *
- clang/test/Contracts/postcondition-redecl-no-diagnostics.cpp : *
- clang/test/Contracts/postcondition-nonconst-param-redecl.cpp : *
- clang/test/Contracts/postcondition-undeduced-result.cpp : *
- clang/test/Contracts/ctor-pre-qualified-member-rejected.cpp : *
- clang/test/Contracts/ctor-pre-static-overload.cpp : *
- clang/test/Contracts/ctor-pre-unevaluated-member.cpp : *
- clang/test/Contracts/post-odr-use-template-shapes.cpp : *
- clang/test/Contracts/postcondition-const-function-pointer-param.cpp : *
- clang/test/Contracts/postcondition-function-param-reason.cpp : *
- clang/test/Contracts/redecl-post-param-const-class-template.cpp : *
- clang/test/Contracts/redecl-post-param-const.cpp : *
- clang/test/Contracts/postcondition-params-template-redecl.cpp : *
- clang/test/Contracts/postcondition-typeid-polymorphic-param.cpp : *
- clang/test/Contracts/postcondition-discarded-member-access.cpp : *
- clang/test/Contracts/postcondition-discarded-member-template.cpp : *
- clang/test/Contracts/postcondition-unnamed-param-diagnostic.cpp : *
- clang/test/Contracts/postcondition-unnamed-param-definition.cpp : *
- clang/test/Contracts/post-param-const-intermediate-redecl.cpp : *
- clang/test/Contracts/result-name-deprecated-ignored.cpp : *

- clang/lib/Sema/SemaStmt.cpp : /^  \/\/ Contracts: the postconditions are evaluated after the call returns$/
- clang/test/Contracts/musttail-postcondition.cpp : *
- clang/test/Contracts/Sema/decl.contract.func-params.cpp : *
- clang/test/Contracts/definition-omits-contracts-diagnostics.cpp : *
- clang/unittests/AST/ASTImporterTest.cpp : /^TEST_P\(ASTImporterContractsTest, AutoResultName\) \{$/
- clang/test/Contracts/redecl-post-param-const-imported.cpp : *
