---
id: 1085-p2900-base-lambdas
subject: '[clang][contracts][P2900] contracts and lambdas'
depends: []
regenerates: []
fixes: []
---

## Rationale
Everything in the base facility that is about lambdas, in one commit, so
that it can be reviewed -- and posted -- on its own.  P2900 touches
lambdas in two directions, and both are here.

**A lambda can have contracts.**  `[](int x) pre(x > 0) { ... }` parses a
contract-specifier-seq after the lambda declarator and attaches it to the
call operator (`ParseExprCXX.cpp`, `ActOnStartOfLambdaDefinition`), and
template instantiation carries the specifiers across to the new call
operator, which `CreateLambdaCallOperator` builds without them
(`TransformLambdaExpr`).  A requires-clause written after the specifiers
gets the ordering error a function's gets, and the body is still parsed.

**A contract can contain a lambda, and what the lambda captures is
const.**  [expr.prim.lambda.capture] makes an entity captured by reference
from inside a contract assertion const in the lambda, as the predicate's
own references to it are.  Sema records on each capture whether it was
made across a contract (`sema::Capture`, and `LambdaCapture` in the AST,
serialized), and gives such a capture by reference a reference-to-const
member and initializer (`BuildCaptureField`, `BuildCaptureInit`); the
capture walk in `tryCaptureVariable` decides it, also for a capture
rebuilt by instantiation or by `RebuildLambdaScopeInfo`.  `*this` captured
by copy is the exception: it is a new object, so its constness comes from
the lambda's own call operator.  A result name is a local entity, so a
lambda in a postcondition captures it like a variable, and a capture-default
is allowed where the lambda's innermost enclosing scope is a contract
assertion.  An implicit capture odr-used only in contract assertions is
ill-formed, which `LambdaCaptureChecker` diagnoses once the lambda is
complete.

The capture's contract bit is imported in `ASTImporter.cpp` and serialized
here, with the bit; the reader's capture loop advances once after the
switch, where the bit is restored, so the two upstream `ToCapture++` lines
it replaces are removed here too.

**A lambda in a function contract specifier is numbered within that
specifier.**  Each pre or post of a function is a mangling-number context
of its own, apart from the function's body and its other specifiers, as
each default argument is: `Sema::ContractSpecifierManglingRAII` makes the
function, with the specifier's position, the mangling context declaration
while the specifier is parsed or transformed (in `ParseContracts.cpp`, in
template instantiation through `SetTransformedContracts`, for a lambda's
own contracts in `TransformLambdaExpr`), and `getCurrentMangleNumberContext`
then answers with that specifier's context
(`ASTContext::getContractSpecifierManglingNumberContext`).  A lambda in a
capture initializer of such a lambda shares the context.  The closure type
(and a block literal) records the position
(`ASTContext::setContractSpecifierManglingIndex`, serialized with the
lambda), and `ItaniumMangle.cpp` encodes it after the function as a new
local-name scope,

    Z <function encoding> Ec [<contract-specifier number>] _ <entity name>

the number omitted for the first specifier and n-2 for the nth, so
`inline int f(int x) pre([](int q) { return q > 0; }(x))` names its
closure's call operator `_ZZ1fiEc_NKUliE_clEi`.  A `contract_assert` is
part of the body.  The production is not yet in the Itanium ABI; no
existing `<entity name>` begins with `c` followed by `_` or a digit, and
the demangler (`libcxxabi/src/demangle`, copied to `llvm/Demangle` by
`cp-to-llvm.sh`) prints the scope as `{contract#N}::`.

Every other local entity declared in a specifier, outside the body of a
lambda there -- a static local variable, local class or enumeration, or a
closure type, in a GNU statement expression in a predicate -- is numbered
and mangled in the same scope: a statement expression keeps the
specifier's mangling context, the entity records the position
(`Sema::noteContractSpecifierMangling`; an instantiation copies it, and a
module file carries it as a declaration update), and the static `n` of
`pre(({ static int n = 0; ++n > x; }))` on `inline int f(int x)` is
`_ZZ1fiEc_1n`, its guard variable `_ZGVZ1fiEc_1n`
(`contract-local-entity-mangling-scope.cpp`); in a lambda's own specifier
the same holds for a static anonymous union, an enumeration seen through a
template argument and a static structured binding
(`contract-lambda-own-local-entity-mangling.cpp`,
`stmt-expr-static-structured-binding-lambda-pre.cpp`), and for a local
class, enumeration or static in a deduced-return lambda's postcondition,
rebuilt once the return type is known
(`stmt-expr-local-class-lambda-deduced-post.cpp`).  The demangler accepts a
discriminator after such an entity.

The contents of a function contract specifier are treated as those of an
inline function's body whether or not the function is inline, so for a
function with external or module linkage such an entity has vague linkage
too: a static local variable there and its guard variable are
`linkonce_odr` in a comdat (`_ZZ2nfiEc_1n` on a non-inline `int nf(int)`),
as are the member functions of a local class and the static local
variables of a lambda's body there (`LinkageComputer::getLVForLocalDecl`,
`basicGVALinkageForVariable`); a function with internal linkage keeps them
internal.  Its linkage depends on the specifier position, so a local class
records it when its definition starts (`Sema::ActOnTagStartDefinition`),
before its member functions' linkage is computed, and an instantiated
lambda is numbered before its own contracts are instantiated, so a local
class's member function instantiated with them can be mangled
(`contract-lambda-own-local-class-mangling.cpp`).

The closure types are numbered whatever the function's linkage: a
function's contract assertions may be evaluated in any translation unit
that calls it, so the closure types have vague linkage there.  An
instantiation numbers them in its own specifiers, not in its body's
sequence.  Only the first declaration's are numbered (a redeclaration
repeating a lambda-expression in a contract is ill-formed), and a function
whose contracts are read from a module or a precompiled header numbers its
body without regard to them.  The copy of a lambda rebuilt in a
postcondition once a deduced return type is known keeps the number it was
given when it was parsed.  A closure type's context declaration is the
function, so an importer merges it by its index among the function's
contract lambdas, never with a body lambda of another declaration of the
function (`contract-lambda-mangling-scope.cpp`,
`contract-lambda-mangling-scope-module.cpp`,
`contract-block-mangling-scope.cpp`,
`module-contract-lambda-separate-definition.cpp`,
`contract-lambda-numbering-redeclaration.cpp`,
`contract-lambda-numbering-across-tus.cpp` and its run test).

A lambda in a function contract specifier may have contract assertions of
its own, which name its own parameters, its own result name and its
explicit captures, never the enclosing function's parameters as stand-ins;
a capture-default capturing a parameter only for them is diagnosed, also
when the name is in a lambda in a `contract_assert` of the lambda's body or
in the lambda's own postcondition in a function template
(`lambda-own-contracts-in-contract-specifier.cpp`, its `-codegen` and run
tests).

A captureless lambda's conversion function, built while a member's
late-parsed contract specifier is parsed, leaves the member as the context
of what follows: a later postcondition's result binding still names the
member's returned value (`Runnable/lambda-conversion-member-post-result.cpp`,
in `1180-p2900-base-tests`).

## Compile gap
Needs the contract scope and constification of `1070-p2900-base-sema-predicate-scope`
(`getContractConstification`, `isInContract`) and the instantiation of
`1080-p2900-base-sema-templates`; both precede it.  `1070`'s
`getCurrentThisType` computes the uncontracted `this` type that only this
commit's `*this`-capture path reads.  The calls that make each specifier
its lambdas' numbering context are lines of this commit inside the
parser's specifier loops (`1015-p2900-base-parse`) and
`SetTransformedContracts` (`1065-p2900-base-sema-checks`), cut out of
those functions in `splits.md`.

The tests here that generate code or run are re-homed to
`1170-p2900-base-codegen-handler` and `1180-p2900-base-tests` (code
generation is "not yet implemented" until then, `1060-p2900-base-sema-core`'s
scaffolds), and the one that constant-evaluates a lambda's postcondition to
`1090-p2900-base-sema-constexpr`.

None outward.

## Contents
- clang/include/clang/AST/Decl.h : #16, #17, #18
- clang/include/clang/AST/LambdaCapture.h : *
- clang/include/clang/Sema/ScopeInfo.h : #2, #3, #4, #5, #6, #7, #8, #9
- clang/include/clang/Sema/Sema.h : #6, #7, #8, #5:5
- clang/lib/Parse/ParseExprCXX.cpp : *
- clang/lib/Sema/SemaContract.cpp : @LambdaCaptureChecker, @CheckLambdaCapturesForContracts, /^  LambdaCaptureChecker\(Sema &S, LambdaExpr \*LE\)/, /^  bool shouldVisitLambdaBody\(\) const/, /^  static void Check\(Sema &Actions, LambdaExpr \*LE\)/, /^struct CaptureUsage \{$/, @isInPredicateWithUndeducedResultName, @isSubstitutingPredicateWithUndeducedResultName, @SetTransformedContracts:1
- clang/lib/Sema/SemaDecl.cpp : #25, #5, #6, #7, #27
- clang/lib/Sema/SemaExpr.cpp : #5, #6, #7, #8, #9, #10, #16, #23, #24, #25, #27, #28, #29, #30, #31, #32, #33, #34, #35, #36, #37, #38, #39, #40, #41, #42, #43, #44, #45, #46, #47, #49, #50, #51, #52, #53, #54, #55, #56, #26, /^  ConstificationInfo ConstTracker;$/, /^  \/\/ That the use is constified does not make the capture const: a use in a$/, #13, #14
- clang/lib/Sema/SemaExprCXX.cpp : #0, #1, #3, #4, #5, #6, #7
- clang/lib/Sema/SemaLambda.cpp : *
- clang/lib/Sema/SemaTemplateInstantiate.cpp : /isSubstitutingPredicateWithUndeducedResultName/
- clang/lib/Sema/SemaTemplateInstantiateDecl.cpp : #11, #1, #2, #14
- clang/lib/Sema/TreeTransform.h : #4, #5, #6, #7
- clang/lib/Serialization/ASTReaderDecl.cpp : #5, #8, #9, #10, #11, #7, #13
- clang/lib/Serialization/ASTWriter.cpp : *
- clang/lib/Serialization/ASTWriterDecl.cpp : #4, #5
- clang/test/Contracts/Sema/contract-predicate-constify-in-lambda.cpp : #0
- clang/test/Contracts/Sema/lambda-vla-ref-capture-template.cpp : #0
- clang/test/Contracts/Sema/postcondition-lambda-param.cpp : #0
- clang/test/Contracts/contract-assert-in-lambda-in-template.cpp : #0
- clang/test/Contracts/contract-lambda-capture-constify.cpp : #0
- clang/test/Contracts/ctor-pre-member-in-lambda.cpp : #0
- clang/test/Contracts/decl-contract-lambda-default-arg.cpp : #0
- clang/test/Contracts/generic-lambda-contract-capture.cpp : #0
- clang/test/Contracts/generic-lambda-modifies-param.cpp : #0
- clang/test/Contracts/lambda-capture-constify-generic-function.cpp : #0
- clang/test/Contracts/lambda-capture-in-contract-error.cpp : #0
- clang/test/Contracts/lambda-capture-scope-diagnostics.cpp : #0
- clang/test/Contracts/lambda-contract-diagnostics.cpp : #0
- clang/test/Contracts/lambda-contract-only-capture-constant-template.cpp : #0
- clang/test/Contracts/lambda-contract-only-capture-constant.cpp : #0
- clang/test/Contracts/lambda-contract-only-capture-edges.cpp : #0
- clang/test/Contracts/lambda-contract-only-capture-pack.cpp : #0
- clang/test/Contracts/lambda-contract-only-capture.cpp : #0
- clang/test/Contracts/lambda-own-contracts-in-contract-specifier.cpp : *
- clang/test/Contracts/lambda-declaration-entities-errors.cpp : #0
- clang/test/Contracts/lambda-capture-constified-by-own-contract.cpp : *
- clang/test/Contracts/lambda-capture-copy-init-from-constified.cpp : *
- clang/test/Contracts/lambda-in-generic-lambda-smoke.cpp : #0
- clang/test/Contracts/lambda-modifies-param-in-pre.cpp : #0
- clang/test/Contracts/lambda-this-modifies-object.cpp : #0
- clang/test/Contracts/local-class-in-contract-lambda.cpp : #0
- clang/test/Contracts/nested-lambda-contract-capture-depth.cpp : #0
- clang/test/Contracts/postcondition-param-lambda.cpp : #0
- clang/test/Contracts/redecl-contract-lambda-template.cpp : #0
- clang/test/Contracts/definition-omits-lambda-predicate.cpp : *
- clang/test/Contracts/result-binding-lambda-explicit-capture.cpp : #0
- clang/test/Contracts/result-binding-lambda-ref-constify.cpp : #0
- clang/test/Contracts/result-name-lambda-diag.cpp : #0
- clang/test/Contracts/result-name-lambda-enclosing-scope.cpp : #0
- clang/test/Contracts/result-name-shadows-lambda-capture.cpp : #0
- clang/test/Contracts/template-decl-contract-lambda.cpp : #0
- clang/include/clang/Basic/DiagnosticSemaKinds.td : /\bdef\s+err_contract_lambda_implicit_capture_only\b/, /\bdef\s+note_contract_lambda_implicit_capture_usage\b/, /\bdef\s+note_contract_lambda_implicit_capture_explicit\b/, /\bdef\s+err_contract_lambda_decl_ref_not_modifiable_lvalue\b/, /\bdef\s+err_contract_result_name_capture_not_lambda\b/
- clang/test/Contracts/contract-array-ref-capture-constify.cpp : *
- clang/test/Contracts/contract-assert-vla-implicit-capture.cpp : *
- clang/test/Contracts/contract-copy-capture-constify.cpp : *
- clang/test/Contracts/contract-enclosing-lambda-capture-constify.cpp : *
- clang/test/Contracts/contract-explicit-copy-capture.cpp : *
- clang/test/Contracts/contract-ref-capture-constify.cpp : *
- clang/test/Contracts/result-name-explicit-capture.cpp : *
- clang/test/Contracts/result-name-init-capture.cpp : *
- clang/test/Contracts/typeid-polymorphic-capture.cpp : *
- clang/test/Contracts/nested-copy-capture-in-predicate.cpp : *
- clang/test/Contracts/lambda-requires-after-contract-ordering.cpp : *
- clang/test/Contracts/lambda-contract-pre-cxx26-extension-warning.cpp : *
- clang/test/Contracts/result-name-copy-capture-deduced.cpp : *
- clang/test/Contracts/result-name-copy-capture-deduced-template.cpp : *
- clang/test/Contracts/deduced-post-lambda-local.cpp : *
- clang/test/Contracts/result-name-block-capture.cpp : *
- clang/test/Contracts/result-name-copy-capture-decltype.cpp : *
- clang/test/Contracts/generic-lambda-result-capture-in-lambda-post.cpp : *
- clang/test/Contracts/lambda-this-unevaluated-contract-capture.cpp : *
- clang/test/Contracts/lambda-contract-only-capture-constant-default.cpp : *

- clang/lib/Sema/SemaType.cpp : #1
- clang/test/Contracts/alternative-keywords-lambda.cpp : *
- clang/test/Contracts/contract-assert-no-recovery-ast-lambda.cpp : *
- clang/test/Parser/cxx-contracts.cpp : *
- clang/lib/AST/ASTImporter.cpp : #2
- clang/test/Contracts/Sema/decl.contract.func-lambda.cpp : *
- clang/test/Contracts/result-name-underscore-lambda.cpp : *
- clang/test/Contracts/parse-contract-grammar-lambda.cpp : *
- clang/test/Contracts/ast-print-lambda-contract.cpp : *
- clang/unittests/AST/ASTImporterTest.cpp : /^TEST_P\(ASTImporterContractsTest, LambdaCaptureAcrossContract\) \{$/
- clang/test/Contracts/lambda-contract-declarator-forms.cpp : *
- clang/test/Contracts/implicit-member-access-structor-edges.cpp : *
- clang/test/Contracts/result-name-generic-lambda-captures.cpp : *
- clang/test/Contracts/constification-in-lambdas-matrix.cpp : *
- clang/test/Contracts/pack-contracts-instantiated-from-generic-lambda.cpp : *
- clang/test/Contracts/code-completion-lambda-contract.cpp : *
- clang/lib/AST/ASTContext.cpp : #3, #4
- clang/lib/AST/Decl.cpp : #1, #2
- clang/test/Contracts/contract-lambda-own-local-class-mangling.cpp : *
- clang/include/clang/AST/ASTContext.h : #0, #3
- clang/include/clang/AST/DeclCXX.h : #1, #2, #3
- clang/lib/AST/DeclCXX.cpp : #0, #1
- clang/lib/AST/ItaniumMangle.cpp : *
- clang/include/clang/AST/ASTMutationListener.h : *
- clang/include/clang/Serialization/ASTWriter.h : *
- clang/lib/Frontend/MultiplexConsumer.cpp : *
- clang/lib/Serialization/ASTCommon.h : *
- clang/lib/Parse/ParseContracts.cpp : @ParseContractSpecifierSequence:1, @ParseContractSpecifierSequence:3, @ParseLexedFunctionContracts:1
- libcxxabi/src/demangle/ItaniumDemangle.h : *
- libcxxabi/src/demangle/ItaniumNodes.def : *
- libcxxabi/test/DemangleTestCases.inc : *
- llvm/include/llvm/Demangle/ItaniumDemangle.h : *
- llvm/include/llvm/Demangle/ItaniumNodes.def : *
- llvm/include/llvm/Testing/Demangle/DemangleTestCases.inc : *
- llvm/test/tools/llvm-cxxfilt/contract-scope.test : *
