---
id: 1060-p2900-base-sema-core
subject: '[clang][contracts][P2900] attach and validate a contract specifier'
depends: []
regenerates: []
fixes: []
coauthors: ['Eric Fiselier <eric@efcs.ca>']
---

## Rationale
Semantic analysis for contracts: building a contract assertion, attaching a
contract-specifier to a declaration, validating it, and checking that
redeclarations agree.

`BuildContractStmt` and `ActOnContractAssert` build the statement and
decide whether its predicate can throw; `ActOnResultNameDeclarator`
declares a result name.  `ActOnContractsOnFinishFunctionDecl` attaches a
specifier, and [temp.expl.spec]'s rule that an explicit specialization does
not inherit the template's contracts is applied there.
`CheckEquivalentContractSequence` is redeclaration matching
([dcl.contract.func]): a redeclaration repeats the first declaration's
contracts or omits them, and parameters may be renamed in between.  A
friend redeclaration, and a member's late-parsed contracts, are compared
when they are parsed, after the merge that compares the others.

The contract-scope stack (`PushContractScope`, `ContractScopeRAII`, and its
declarations in `Sema.h` and `ScopeInfo.h`) is here because the parser needs
it from the first contract it parses; the rules that read it -- what a
predicate's names denote and which parameters a postcondition odr-uses --
are `1065-p2900-base-sema-checks`.  A result name is declared here
(`ActOnResultNameDeclarator`, with its `-Wshadow` and `-Wunused` warnings,
as a structured binding's) and an id-expression naming one is an lvalue of
the return type (`BuildDeclarationNameExpr`); its constification and its
capture by a lambda are `1070` and `1085`.

`TreeTransform::TransformContractStmt` (and `TemplateDeclInstantiator`'s
result-name case) is here too, with the node rather than with template
instantiation (`1080-p2900-base-sema-templates`): every statement node needs
its transform, and a `contract_assert` in a template body goes through it.

[dcl.contract.func] also makes a contract-specifier ill-formed on a deleted
function, on a function defaulted on its first declaration, and on a
virtual function.  All three are diagnosed here
(`DiagnoseContractOnDeletedOrDefaulted`,
`diagnoseContractOnVirtualFunction`); `1600-p3097` lifts the third under
`-fcontracts-p3097`.  The replaceable violation handler's signature
([basic.contract.handler]) is checked when it is declared, and its deletion
rejected.

One file here is not contracts code at all.  This commit widens the upstream
diagnostic `err_disallowed_duplicate_attribute` with a
`%select{declaration|contract specifier}1`, so that a duplicate attribute on
a contract specifier can say so -- and widening a shared diagnostic obliges
every caller to pass the new argument.  `SemaHLSL.cpp`'s
`handleRootSignatureAttr` is one of them.  It travels here rather than with
the contracts code because a commit that changes the format string without
its callers aborts in `Diagnostic::getArgKind` on any translation unit that
reaches them, and the HLSL one is reached by an ordinary repeated
`[[RootSignature]]`.

**The redeclaration notes are one per part.**  `note_previous_contracts`
covers what P2900 compares -- the kind, the result name and the predicate
-- and each later part of an assertion has a note of its own, added with
its comparison in that paper's commit: `note_previous_contracts_captures`
(`4000-p3098`), `_requires_clause` (`4600-p4283`), `_message`
(`3600-p3099`), `_label` (`4200-p3400-core`) and `_terminating`
(`1500-p4451`).  The texts are unchanged, so no test changes with them.

## Compile gap
Depends on the AST nodes of `1020-p2900-base-ast` and the parser of
`1015-p2900-base-parse`, both of which precede it.

**Scaffolds `codegen-not-yet-implemented` (owner `1100-p2900-base-codegen`)
and `constexpr-not-yet-implemented` (owner
`1090-p2900-base-sema-constexpr`): contracts are not yet implemented
(DECISIONS.md E227.9).**  From here on contracts attach to declarations,
but nothing evaluates them until `1090` (constant evaluation) and `1100`
(code generation).  So rather than accept a contract and ignore it:

* `codegen-not-yet-implemented`
  (`scaffolds/1060-p2900-base-sema-core/codegen-not-yet-implemented.patch`)
  reports every contract assertion that reaches code generation through
  `CGM.ErrorUnsupported` ("cannot compile this contract assertion yet"): a
  `contract_assert` in `EmitStmt`, and each of a function's contract
  assertions in `GenerateCode` -- a specialization whose contracts are not
  instantiated yet (before `1080`), its pattern's.  A constructor or
  destructor reports once per variant it generates.  Only a definition
  evaluates contracts, so a call to a function declared with them reports
  nothing.  `-fsyntax-only` is unaffected.  `1100` drops it; its own
  `ContractStmtClass` case and prologue loop take the places the scaffold
  holds, and its `not-yet-implemented` scaffold carries the rule on for
  `observe` and `enforce`.
* `constexpr-not-yet-implemented`
  (`scaffolds/1060-p2900-base-sema-core/constexpr-not-yet-implemented.patch`)
  makes the same assertions not constant expressions, with the note
  "evaluation of a contract assertion in a constant expression is not yet
  implemented": a call to a function with contract assertions (checked in
  `CheckConstexprFunction`, pattern included as above) and a
  `contract_assert` (`EvaluateStmt`).  So `static_assert(f(1))` is an error
  and `int v = f(1);` is dynamically initialized -- and then
  `codegen-not-yet-implemented` rejects `f`.  Ignoring the assertions would
  have been conforming too (constant evaluation may use the ignore
  semantic), but would accept silently what this commit cannot check.  The
  bytecode interpreter (`-fexperimental-new-constant-interpreter`) is not
  covered: it fails a `contract_assert` as an unsupported statement and does
  not see pre/post.  `1090` drops it.

Each scaffold creates its test (`not-yet-implemented-codegen.cpp`,
`not-yet-implemented-constexpr.cpp`), which the owner's commit deletes with
it.  The tests here that generate code or constant-evaluate a contract are
re-homed: code generation to `1170-p2900-base-codegen-handler` (the
default semantic is `enforce`), run-time tests to `1180-p2900-base-tests`,
constant evaluation to `1090`; a few keep their `-fsyntax-only` RUN line
here with the other in a `*-codegen.cpp` companion.  The
`-fcontract-evaluation-semantic=` arguments that changed nothing in a
`-fsyntax-only` test are dropped: the flag is not in this pull request.

The two-phase constant initialization of [expr.const]/2 (evaluate with
contracts ignored, then again with them) and its diagnostics are
`1090-p2900-base-sema-constexpr`'s.

**Drops `1015-p2900-base-parse`'s scaffold `parse-only`**: its `Sema.h`
declarations and stub `SemaContract.cpp` give way to the real entry points
here, and the parser keeps what they return; the translation-unit-wide
"not yet implemented" rejection at code generation gives way to this
commit's own scaffold, which rejects each contract reaching code generation.
The tests that need Sema's
checks, which the scaffold leaves out, are here too (result-name placement
and shadowing, redeclarations, deleted, defaulted and virtual functions,
instantiated predicates).

`Sema.h`'s contracts block is one segment and travels here whole, so it
also declares the functions `1065-p2900-base-sema-checks` defines
(`getContractConstification`, `CheckPostconditionParamsOnRedecl`,
`InstantiateContractSpecifier`, ...).  Nothing here calls them; a build
stopping here links.

Four functions are claimed in pieces, so that the calls into 1065's checks
travel with 1065: `CheckFunctionContracts`'s and
`ActOnContractsOnFinishFunctionDecl`'s check of the parameters a
postcondition odr-uses, and `ActOnLateParsedFunctionContracts`'s on a
redeclaration (`splits.md`).  `BuildContractStmt` is the fourth: P4451's
terminating mask and P3400's label-facet population are cut out to
`1500-p4451` and `4200-p3400-core`.

**Behaviour trap:** standing alone, a postcondition naming a deduced return
type keeps the placeholder type: the rebuild after deduction is
`1065-p2900-base-sema-checks`.  The declaration-only rules here still
apply.

Several later commits reach into the functions introduced here -- P3400's
facet resolution, P3595's configuration lookup and P3098's capture handling
all hang off `BuildContractStmt` and `ActOnContractAssert`; their
parameters for a label, captures, a requires-clause and a terminating
specifier are in the base signatures.  Those call sites are in the later
commits, not stubbed here.

## Scaffolds
- codegen-not-yet-implemented : owner 1100-p2900-base-codegen
- constexpr-not-yet-implemented : owner 1090-p2900-base-sema-constexpr

## Contents
- clang/include/clang/Basic/DiagnosticSemaKinds.td : /cannot appear more than once on a %select/, /\bdef\s+err_contract_on_deleted_or_defaulted\b/, /\bdef\s+err_contract_on_virtual_function\b/, /\bdef\s+select_contract_kind\b/, /\bdef\s+err_contract_violation_handler_invalid\b/, /\bdef\s+err_contract_result_name_shadows_param\b/, /\bdef\s+err_contract_result_name_shadows_capture\b/, /\bdef\s+err_contract_result_name_void_return\b/, /\bdef\s+err_contract_result_name_not_allowed\b/, /\bdef\s+err_function_different_contract_seq\b/, /\bdef\s+note_contract_spec_seq_arity_mismatch\b/, /\bdef\s+note_mismatched_contract\b/, /\bdef\s+note_previous_contracts\b/, /\bdef\s+err_contract_result_name_deduced_non_definition\b/, /\bdef\s+note_contract_function_return_type\b/, /\bdef\s+note_contract_context\b/, /\bdef\s+err_keyword_not_allowed_in_contract\b/, /\bdef\s+err_contract_on_deduction_guide\b/, /\bdef\s+err_contract_on_naked_function\b/
- clang/include/clang/Sema/Sema.h : /^  \/\/\/ \\name C\+\+ Contracts$/, /^  ContractResultBindingDecl \*$/, /^  \/\/\/ Check the contracts of \\p FD, a function declaration read from an AST$/, /^  \/\/\/ Whether \\p FD declares the replaceable contract\-violation handler,$/, /^  void ActOnContractsOnFinishFunctionDecl\(FunctionDecl \*FD, bool IsDefinition\);$/, /^  DeclResult$/, /^  void$/
- clang/lib/Sema/CMakeLists.txt : *
- clang/lib/Sema/ScopeInfo.cpp : *
- clang/lib/Sema/SemaContract.cpp : /SemaContract\.cpp - Semantic Analysis/, /^#include "clang\/AST\/EvaluatedExprVisitor\.h"$/, @clang, @SemaContractHelper, @ActOnContractAssertCondition, @getContractViolationType, @CheckContractViolationHandler, @ActOnContractAssert:0, @ActOnContractAssert:2, @isOwnParameterScope, @ContractResultBindingDecl, /^using ContractScopeRecord = Sema::ContractScopeRecord;$/, @isMemberTemplateSpecialization, @DiagnoseContractOnDeletedOrDefaulted, @diagnoseContractOnVirtualFunction:0, @diagnoseContractOnVirtualFunction:2, @diagnoseContractOnVirtualFunction:4, @CheckFunctionContracts:0, @CheckFunctionContracts:2, @ContractSpecifierDecl, @BuildInvalidContractCondition, @BuildInvalidContractStmt, @ActOnLateParsedFunctionContracts:0, @ActOnLateParsedFunctionContracts:2, @markParamsNamedInContractsReferenced, @ActOnContractsOnFinishFunctionDecl:0, @ActOnContractsOnFinishFunctionDecl:2, /^walkUpDeclContextToFunction\(/, /^Sema::ContractScopeRecord::getFunctionContext\(/, @getContractScopes, @getCurrentContractEntry, @ContractScopeRAII, @PushContractScope, @PopContractScope, /^Sema::getFirstEnclosingContractScopeForContext\(/, /^Sema::getLastEnclosingContractScopeForContext\(/, /^Sema::getFirstEnclosedContractScopeForContext\(/, @isReplaceableContractViolationHandler, @containsLambdaExpr, @isSameSourcePosition, @isSameAssertionFromModuleFiles, @isConstantExemptFromODR, @collectDeclRefs, @isSamePredicateUpToInternalConstants, @ActOnContractAssert:4, /^\/\/\/ The library's std::contracts::contract_violation, or a null QualType when$/, /^static QualType getStdContractsTagType\(Sema &S, StringRef Name,$/, /^StmtResult Sema::BuildContractStmt\(ContractKind CK, SourceLocation KeywordLoc,$/, /^  if \(auto \*CS = Res\.getAs<ContractStmt>\(\)\) \{$/, @BuildContractStmt:6, /^bool Sema::CheckEquivalentContractSequence\(FunctionDecl \*OldDecl,$/, /^  unsigned ContractIndex = 0;$/, /^    return DK_None;$/, /^    case DK_OrigMissing:$/, /^  case DK_OrigMissing:$/
- clang/lib/Sema/SemaDecl.cpp : #0, #2, #3, #4, #9, #10, #11, #12, #13, #14, #15, #16, #17, #18, #20
- clang/lib/Sema/SemaDeclAttr.cpp : *
- clang/lib/Sema/SemaHLSL.cpp : *
- clang/lib/Sema/SemaDeclCXX.cpp : @CheckConstexprFunctionStmt, @ActOnFinishDelayedCXXMethodDeclaration, @SetDeclDeleted
- clang/lib/Sema/SemaExceptionSpec.cpp : /ContractStmtClass/
- clang/lib/Sema/SemaExpr.cpp : /^  case Decl::ContractResultBinding: \{$/
- clang/lib/Sema/SemaTemplateInstantiateDecl.cpp : /^Decl \*TemplateDeclInstantiator::VisitContractResultBindingDecl\($/
- clang/lib/Sema/TreeTransform.h : #0, #1, #2, /^\/\/ C\+\+ Contract Statements$/, /^  Sema::ContractScopeRAII ContractScope\(getSema\(\), S\->getContractKind\(\),$/, /^  Expr \*Cond = S\->getCond\(\);$/, /^  StmtResult Result = getDerived\(\)\.RebuildContractStmt\($/
- clang/test/Contracts/Sema/decl.contract.func.cpp : *
- clang/test/Contracts/Sema/decl.contract.res.cpp : *
- clang/test/Contracts/constructor-contracts.cpp : *
- clang/test/Contracts/contract-friend-deferred-mismatch.cpp : *
- clang/test/Contracts/contract-invalid-predicate-redecl.cpp : *
- clang/test/Contracts/contract-redecl-mismatch-diagnostics.cpp : *
- clang/test/Contracts/contract-sequence.cpp : *
- clang/test/Contracts/deduce-return-type.cpp : *
- clang/test/Contracts/member-function-contracts.cpp : *
- clang/test/Contracts/nested-class-contracts.cpp : *
- clang/test/Contracts/Sema/contract-on-virtual-function.cpp : *
- clang/test/Contracts/Sema/postcondition-result-name-return-type.cpp : *
- clang/test/Contracts/contract-on-deleted-or-defaulted.cpp : *
- clang/test/Contracts/default-outofline-contract.cpp : *
- clang/test/Contracts/deleted-violation-handler.cpp : *
- clang/test/Contracts/dtor-redecl-contracts-not-compared.cpp : *
- clang/test/Contracts/explicit-spec-contract-mismatch.cpp : *
- clang/test/Contracts/explicit-spec-member-template-contracts.cpp : *
- clang/test/Contracts/friend-contract-class-scope.cpp : *
- clang/test/Contracts/noexcept-violation-handler.cpp : *
- clang/test/Contracts/redecl-condition-folded.cpp : *
- clang/test/Contracts/redecl-result-name-presence.cpp : *
- clang/test/Contracts/result-name-attributes.cpp : *
- clang/test/Contracts/result-name-shadows-parameter.cpp : *
- clang/test/Contracts/violation-handler-cv-param.cpp : *
- clang/test/Contracts/violation-handler-signature-wording.cpp : *
- clang/test/Contracts/result-name-underscore.cpp : *
- clang/test/Contracts/contract-unexpanded-pack.cpp : *
- clang/test/Contracts/qualified-friend-member-contract-mismatch.cpp : *
- clang/test/Contracts/block-scope-decl-then-def-contract.cpp : *
- clang/test/Contracts/noexcept-delete-null.cpp : *
- clang/test/Contracts/contract-on-function-type-alias-redecl.cpp : *
- clang/test/Contracts/nomerge-attribute-contract-assert.cpp : *
- clang/test/Contracts/likely-attribute-on-contract-specifier.cpp : *
- clang/test/Contracts/deduction-guide-contract.cpp : *
- clang/test/Contracts/naked-function-contract.cpp : *
- clang/test/Contracts/violation-handler-unrelated-overloads.cpp : *
- clang/test/Contracts/parse-contract-basics.cpp : *
- clang/test/Contracts/parse-contract-grammar.cpp : *
- clang/test/Contracts/result-name-misplaced.cpp : *
- clang/test/Contracts/self-name-in-own-contract.cpp : *
- clang/test/Contracts/contract-complete-class-late-parse.cpp : *
- clang/include/clang/Sema/ScopeInfo.h : #0, #1
- clang/include/clang/Sema/Sema.h : #1, #3, #4, #5:0, #5:2, #5:4, #5:6
- clang/lib/Sema/SemaDecl.cpp : #1, #8
- clang/test/Contracts/result-name-unused-shadow-warnings.cpp : *
- clang/test/Contracts/redecl-renamed-result-reordered.cpp : *
- clang/test/Contracts/result-name-structors-and-result-types.cpp : *
- clang/test/Contracts/delegating-ctor-contracts.cpp : *
- clang/test/Contracts/contract-standard-attributes.cpp : *
