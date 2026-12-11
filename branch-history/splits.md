# Segment cuts

Declared interior boundaries for segments that anchors.py cannot divide.

anchors.py cuts a run of added lines at column-0 declaration starts, so it
separates a run of several definitions but is blind INSIDE one definition's
body -- and blind inside a class body, where every member is indented and
nothing starts at column 0.  A segment whose interior belongs to more than
one planned commit is declared here, once, and every commit claiming a piece
of it sees the same division; two commits declaring conflicting cuts of one
segment would be unresolvable, so the declaration deliberately does not live
in the commit entries.

Format: a level-2 heading naming a segment key, then an ordered list of cut
specs.  `+/regex/` matches the first added line of the new piece and is
required; `-/regex/` matches the first removed line and is optional -- when
omitted, every removed line stays with piece 0.  N cut specs make N+1
pieces, numbered from 0, keyed `path#ordinal[.piece]:cut`.

The regexes anchor on content, never on line numbers, so a rebase does not
invalidate them.  A regex that stops matching, matches twice, or falls out
of order is reported by `branch_history.py check` under the `cuts`
invariant, and generation refuses.

**No prose line may begin with `-`.**  The parser treats every line whose
stripped form starts with a dash as a cut spec, so a paragraph that happens
to wrap onto a line beginning `-- like this` fails the file with a
confusing error about the prose.  Reflow instead.

**A cut piece is claimed by `#N:P`, never by a bare regex.**  Once a segment
is cut, a selector that does not name a piece claims nothing, so a forgotten
piece is a loud error rather than a silent omission.

**`:P` and `.P` are different things, and only `:P` is a selector.**  A
segment key may carry a `.P` suffix -- `path#1.3` -- when anchors.py split
one hunk at definition boundaries, but a selector matches on the segment's
ORDINAL, which every such piece shares.  So `#1.3` selects nothing and `#1`
selects all four pieces of hunk 1; to claim one anchor piece on its own, name
it by its `@anchor`.  `#N:P` addresses a piece of a cut DECLARED IN THIS
FILE, and nothing else.

**Anchor a `/regex/` selector with `^` when it names a function.**  A
selector matches anywhere in a segment, so a bare `/someFunction/` claims
every segment that CALLS it as well as the one that defines it -- which
shows up as a two-commit conflict, not as silence, but only if the caller
happens to be claimed too.  `emitContractDataBlock` and `CGContractData`
were each caught this way.  Prefer `/^someFunction\(/`.

**Two anchor pieces can share an anchor**, and then neither `@name` nor `#N`
can separate them -- `ASTContext.cpp#2.8` and `#2.9` are both
`@UnnamedGlobalConstantDecl`, being two overloads of one function.  Use a
`/regex/` on whatever actually differs (there, the parameter list) rather
than declaring a cut: the pieces are already separate segments, so a cut
would be the wrong tool.

## clang/include/clang/AST/ASTContext.h#2

One hunk declares the base facility's violation-object machinery and then,
with no blank line between them, P3100's overload of it.
`getBuiltinContractViolationRecordType`, `getBuiltinContractViolationRecordDecl`
and `BuildViolationObject(const ContractStmt *)` are the base facility: they
build the violation object for a contract assertion that a ContractStmt
exists for.  The second `BuildViolationObject` takes a raw location and
comment precisely because a compiler-synthesized implicit assertion has no
ContractStmt to take them from, which is P3100's whole premise.

Cut at the doc comment, so each overload travels with the feature that needs
it.

- +/^  \/\/\/ P3100: build a violation object/

## clang/include/clang/Basic/TokenKinds.def#1

One hunk declares three features' keywords in a row: the base facility's
`contract_assert` and its `__contract_assert` alias, P3400's
`contract_control`, and P4299's C spellings `_Pre` / `_Post` /
`_ContractAssert`.  Only adjacency joins them.

- +/^KEYWORD\(contract_control /
- +/^\/\/ C contracts keywords \(P4299\)$/

## clang/lib/Basic/IdentifierTable.cpp#0

Two `case` arms of one switch.  `KEYCONTRACTS` is enabled by the base
facility -- or by P4299, since the C keywords carry the same flag --
whereas `KEYCONTRACTSP3400` is gated on P3400 alone.

- +/^  case KEYCONTRACTSP3400:$/
- +/^  \/\/ P4299: C's keywords\.  C spells contract_assert _ContractAssert$/

## clang/include/clang/Basic/DiagnosticGroups.td#0

Four warning groups in one hunk, joined by nothing but their position in the
file: the base facility's `contract-violation`, P3400's
`contract-invalid-label-facet`, and P3595's `contract-configuration`.

The fourth, `ContractWarning`, is the umbrella `-Wcontracts` and **names
`ContractConfiguration` in its member list**, so it cannot be declared
before P3595 exists.  It therefore travels with the P3595 piece rather than
with the base facility, even though the umbrella is not itself a P3595
concept -- the reference is what fixes the order.

- +/^\/\/ Warnings about an assertion-control object that nearly provides a facet\.$/
- +/^\/\/ Warnings about problems in the P3595 contract configuration\.$/

## clang/include/clang/Basic/DiagnosticParseKinds.td#0

Five features' parse diagnostics in a row.  The first three are flag gates:
P3098's for postcondition captures, P4283's for requires clauses, and
P3400's for assertion-control labels; then P4451's for its
assertion-control-specifier.  Each says the name of the very flag
its own commit adds, so a gate landing before its feature would name a flag
that does not exist yet.  The tail
(`warn_contract_on_parameter_declarator`, `err_contract_on_non_function`,
`err_contract_on_invalid_declaration`) is the base facility diagnosing a
contract in a place no feature makes legal.

- +/^\/\/ P4283 requires clause diagnostics$/
- +/^\/\/ P3400 assertion-control label diagnostics$/
- +/^def err_contract_terminating_require_flag : Error<$/
- +/^def warn_contract_on_parameter_declarator : Warning</

## clang/include/clang/Basic/ContractOptions.h#0.20

P4451's `TerminatingContractSemanticsMask`, `1500-p4451`'s, with the bit
for D4405's prove (piece 1, with its comment) `4930-p4405-analysis`'s.  The
prove line comes first in the expression so that the pieces either side of
it stand alone.

- +/^    \/\/ D4405: and prove, for its analysis evaluation, as P3400\'s$/
- +/^    \(1u << static_cast<unsigned>\(ContractEvaluationSemantic::Enforce\)\) \|$/

## clang/include/clang/Options/Options.td#0.1

`-fcontract-evaluation-semantic=`, `1090-p2900-base-sema-constexpr`'s, the
commit that introduces it (DECISIONS.md E227.6), with P2900's four values;
each later paper's semantics are a line of their own in the value string
(pieces 1 to 3) and in the normalized values (pieces 5 to 7) -- `assume`
`6000-p3100-core`'s, the noexcept pair `4800-p4298`'s, `prove` and
`diagnose` `4900-p4405`'s, as in the enumeration.

- +/^    "assume",$/
- +/^    "noexcept_enforce", "noexcept_observe",$/
- +/^    "prove", "diagnose",$/
- +/^  \], ","\)>,$/
- +/^    "Assume",$/
- +/^    "NoexceptEnforce", "NoexceptObserve",$/
- +/^    "Prove", "Diagnose",$/
- +/^  \]>,$/

## clang/include/clang/Options/Options.td#0.12

`-fcontracts-p4451`, `1500-p4451`'s, with the help text in adjacent
strings so that the one naming the options that imply it besides C++26
(piece 1) comes with `4200-p3400-core`, by which time `-fcontracts-p3850`
exists too.

- +/^          ", -fcontracts-p3400 and -fcontracts-p3850"$/
- +/^          "\)"$/
- +/^          >,$/

## clang/lib/Sema/TreeTransform.h#3

`TransformContractStmt` instantiates every part of a contract, so the base
facility owns its frame: the attributes, the result name, the predicate and
the message, and `RebuildContractStmt` as the common exit.  Each later
paper's part is a block of its own, filling its field of the
`ContractStmtParts` the exit passes on (DECISIONS.md E247): P4283's check of
the requires-clause up front (an unsatisfied one discards the assertion)
and its transform near the end are `4600-p4283`'s, P3098's captures
`4000-p3098`'s, P3400's label `4200-p3400-core`'s, and P4451's terminating
flag `1500-p4451`'s.

- +/^  \/\/ P4283: the requires\-clause is checked first, as constraints are, so that$/
- +/^  Sema::ContractScopeRAII ContractScope\(getSema\(\), S\->getContractKind\(\),$/
- +/^  \/\/ Transform captures before the condition \-\- the condition may$/
- +/^  Expr \*Cond = S\->getCond\(\);$/
- +/^  \/\/ P3099: the diagnostic message\.$/
- +/^  if \(S\->hasLabel\(\)\) \{$/
- +/^  \/\/ A satisfied requires\-clause is kept as substituted, or as `true` where an$/
- +/^  \/\/ P4451: whether the assertion is terminating\.$/
- +/^  StmtResult Result = getDerived\(\)\.RebuildContractStmt\($/

## clang/lib/Frontend/InitPreprocessor.cpp#0

Twelve feature-test macros in one hunk, one per paper.  Section 3.2's rule
is that a per-paper feature-test macro rides with the commit implementing
that paper, so this is cut once per macro.

`__cpp_contracts` is defined by one block that takes the greatest
applicable value, raising it to P3097's 202612L when P3097 is on and to
P4451R2's 202611L when P4451 is.  Piece 0 is the base facility's; the
P3097 bump (piece 1) is `1600-p3097`'s, and P4451's (pieces 2 and 3)
`1500-p4451`'s, which follows the base facility directly.

The last piece is P3100's: `__clang_contracts_allow_assume` reflects
`-fcontracts-allow-assume`, which exists only because P3100 can route a
check to the assume semantic.

- +/^    \/\/ P3097's value is 202612L; there is no P3097-only macro, so a client$/
- +/^    \/\/ P4451R2's wording gives P4451's value as 202611L, which is used as is\.$/
- +/^    Builder\.defineMacro\("__cpp_contracts", Twine\(CppContracts\) \+ "L"\);$/
- +/^  if \(LangOpts\.ContractsP3099\)$/
- +/^  if \(LangOpts\.ContractsP3098\)$/
- +/^  if \(LangOpts\.ContractsP3290\)$/
- +/^  if \(LangOpts\.ContractsP3400\)$/
- +/^  if \(LangOpts\.ContractsP4283\)$/
- +/^  \/\/ P4451 raises __cpp_contracts, which the library cannot key on \(another$/
- +/^  if \(LangOpts\.ContractsP3100\)$/
- +/^  if \(LangOpts\.ContractsP4298\)$/
- +/^  if \(LangOpts\.ContractsP4301\)$/
- +/^  if \(LangOpts\.ContractsP4405\)$/
- +/^  if \(LangOpts\.ContractOpts\.AllowAssume\)$/

## clang/lib/Frontend/InitPreprocessor.cpp#1

The C side of the predefined contracts macros: P3100's
`__clang_contracts_allow_assume` for P4299 C contracts, then P4299's own
`__clang_contracts_p4299`, which rides with the P4299 commit, then
`__clang_contracts_violation_information_none`, defined in every language
and `6995-contract-violation-information`'s.

- +/^  \/\/ P4299's keywords need no header/
- +/^  \/\/ -fcontract-violation-information=none: <cassert>'s contract path, the$/

## clang/lib/Frontend/CompilerInvocation.cpp#11

`GenerateLangArgs`' contracts block, `2400-p3595`'s, except the records of
an explicit `-fno-contracts-p4451`: the one `-fcontracts-p3850` needs
(piece 1) is `2900-umbrella-option`'s, the one `-fcontracts-p3400` needs
(piece 2) `4200-p3400-core`'s, the one C++26 needs (piece 3)
`1500-p4451`'s; and the record of an explicit `-fno-contracts-p3097` that
C++29 needs (piece 4) is `1600-p3097`'s.

- +/^  \/\/ -fcontracts-p3850 enables P4451 unless explicitly disabled; record an$/
- +/^  \/\/ So does -fcontracts-p3400 \(recorded once when -fcontracts-p3850 is on$/
- +/^  \/\/ C\+\+26 with contracts on enables P4451 unless explicitly disabled; record$/
- +/^  \/\/ C\+\+29 with contracts on enables P3097 likewise \(recorded once when$/
- +/^  \/\/ -fcontracts-p4405 enables each P4405 proving strategy from its proof$/

## clang/lib/Frontend/CompilerInvocation.cpp#14

`ParseLangArgs`' contracts block, `2400-p3595`'s, except what implies
`-fcontracts-p4451`: `-fcontracts-p3850` (piece 1, `2900-umbrella-option`),
`-fcontracts-p3400` (piece 2, `4200-p3400-core`), the error for
`-fno-contracts-p4451` with P3400 on (piece 3, `6900-cross-paper-options`,
whose diagnostic it is), and C++26 (piece 5, `1500-p4451`); and C++29's
implication of `-fcontracts-p3097` (piece 6, `1600-p3097`).

- +/^  \/\/ -fcontracts-p3850 implies -fcontracts-p4451 too, whatever the order,$/
- +/^  \/\/ P3400 subsumes P4451: -fcontracts-p3400 implies -fcontracts-p4451,$/
- +/^  \/\/ An explicit -fno-contracts-p4451 turns off only what the umbrella adds:$/
- +/^  \/\/ Any per-paper C\+\+ contracts sub-flag implies the base -fcontracts feature\.$/
- +/^  \/\/ P4451R2 is part of C\+\+26: with contracts on, -std=c\+\+26 and every later$/
- +/^  \/\/ C\+\+29 adds P3097: with contracts on, -std=c\+\+2d and every later standard$/
- +/^  \/\/ -fcontracts-p4405 \(so also -fcontracts-p3850\) implies the P4405 proving$/

## clang/lib/AST/ExprConstant.cpp#23

`HandleFunctionCall`'s prologue runs the preconditions and then opens the
P3098 capture scope.  The two are adjacent and in one segment, but only the
first belongs to the base facility: binding a postcondition capture in the
call frame is P3098's, and so is the `CallScopeRAII` that keeps it alive
past the body's own block scopes.

Cut at the P3098 comment, so `4000-p3098` carries its own entry sequencing
and `1090-p2900-base-sema-constexpr` keeps only the precondition call.

- +/^  \/\/ P3098: postcondition captures must be destroyed/

## clang/lib/AST/ExprConstant.cpp#27

`HandleConstructorCall`'s prologue: the preconditions and the
`FinishContracts` that checks the postconditions are the base facility's
(`1090-p2900-base-sema-constexpr`); binding the P3098 captures (piece 1) and
destroying them after the postconditions (piece 3) are `4000-p3098`'s.

- +/^  \/\/ P3098: its postcondition captures are bound after the preconditions\.$/
- +/^  auto FinishContracts = \[&\] \{$/
- +/^    \/\/ P3098: the captures are destroyed after the postconditions\.$/
- +/^    return OK;$/

## clang/lib/AST/ExprConstant.cpp#30

`HandleConstructorCall`'s return: the postconditions checked before
`LifetimeExtendedScope` is destroyed are the base facility's; destroying
P3098's capture scope after it (piece 1) is `4000-p3098`'s.

- +/^  \/\/ P3098: the capture scope encloses LifetimeExtendedScope, so it is$/
- +/^  return OK;$/

## clang/lib/AST/ExprConstant.cpp#31

`HandleDestructionImpl`'s prologue, divided as `HandleConstructorCall`'s
(`#27`).

- +/^  \/\/ P3098: its postcondition captures are bound after the preconditions\.$/
- +/^  auto FinishContracts = \[&\] \{$/
- +/^    \/\/ P3098: the captures are destroyed after the postconditions\.$/
- +/^    return OK;$/

## clang/lib/AST/ExprConstant.cpp#86

`isPotentialConstantExpr`'s check of the postconditions a body with
unknown arguments does not reach is the base facility's; skipping one with
P3098 captures, none having been bound (piece 1), is `4000-p3098`'s.

- +/^          \/\/ P3098: nor one with captures, none having been bound\.$/
- +/^          if \(!EvaluateContract\(S, Info, FD\)\)$/

## clang/lib/Sema/Sema.cpp#0

The constructor's installation of the contract report context (E226),
`1090-p2900-base-sema-constexpr`'s; then the configuration's parse,
`2400-p3595`'s.

- +/^  \/\/ Parse the contract configuration with a DiagnosticsEngine and the VFS$/

## clang/lib/CodeGen/CGContracts.cpp#0.13

`ContractEmissionStyle`: the shared style, the only one `ignore` and
`quick_enforce` use, is `1100-p2900-base-codegen`'s; the inline style
(piece 1), which only `observe` and `enforce` use, is
`1170-p2900-base-codegen-handler`'s.

- +/^  \/\/\/ Emit the contract violation as an inline basic block immediately following$/
- +/^  \/\/\/ Emit a single shared contract violation handler per-function\.$/

## clang/lib/AST/ExprConstant.cpp#26

The same division at the other end of the function: tearing the capture
scope down is P3098's, returning the contract result is the base's.

The removed line goes with piece 1, which is what the `-` spec is for.
Upstream's `return ESR == ESR_Returned;` is replaced by the base's
`return ContractsOK;`, so the deletion has to travel with the line that
replaces it -- left on piece 0 the base commit would carry both returns,
with upstream's unreachable below the new one.

- +/^  return ContractsOK;$/ -/^  return ESR == ESR_Returned;$/

## clang/lib/AST/StmtCXX.cpp#1.5

`getUserMessage` falls back to `[[clang::contract_message]]` when the
assertion has no message of its own.  The attribute is `2400-p3595`'s, so
the fallback is too; the base facility's message is the syntactic one.

- +/^  \/\/ P3099: the assertion's diagnostic message\.$/
- +/^  if \(auto \*A = getAttr<ContractMessageAttr>\(\)\)$/
- +/^  return \{\};$/

## clang/lib/AST/ASTContext.cpp#1.2

The violation object of a contract carries a message when the assertion
has one; `[[clang::contract_message]]` is one, and is `2400-p3595`'s.

- +/^  \/\/ P3099: the assertion's diagnostic message\.$/
- +/^  if \(CS\->getAttr<ContractMessageAttr>\(\)\)$/
- +/^  if \(HasMessage\) \{$/

## clang/lib/Sema/SemaContract.cpp#0.0

The file's header and includes are the base facility's; the include of
the AST's contract folding, which the address-of check uses, is
`4930-p4405-analysis`'s.

- +/^#include "clang\/AST\/ContractFold\.h"$/
- +/^#include "clang\/AST\/EvaluatedExprVisitor\.h"$/

## clang/lib/Sema/SemaContract.cpp#0.45

`ActOnContractAssert` rejects a syntactic message together with
`[[clang::contract_message]]`, a check that belongs with the attribute in
`2400-p3595`.  The rejection of a requires-clause on a non-templated
function is `4600-p4283`'s.

- +/^  if \(Parts\.Message\) \{$/
- +/^  StmtResult Res = BuildContractStmt\(CK, KeywordLoc, Cond, Parts\);$/
- +/^  \/\/ P4283: Diagnose requires clause on non-templated function\.$/
- +/^  if \(RND && RND->getType\(\)->isUndeducedAutoType\(\)\) \{$/

## clang/lib/Sema/SemaContract.cpp#0.64

Two declarations' contracts differ in their message when one has
`[[clang::contract_message]]` and the other does not; that test is
`2400-p3595`'s, with the attribute.

- +/^    \/\/ P3098: the captures\.$/#1
- +/^    \/\/ P4283: the requires\-clause\.$/#1
- +/^    \/\/ P3099: the diagnostic message\.$/#1
- +/^    \/\/ P3400: the label\.$/#1
- +/^    \/\/ P4451: the assertion\-control\-specifier\.$/#1
- +/^  \};$/#1
- +/^      \/\/ P3098: the same captures, in the same order\.$/
- +/^      \/\/ P4283: equivalent requires\-clauses\.$/
- +/^      \/\/ P3099: diagnostic\-message sameness is based on the extracted message$/
- +/^        if \(C\->getAttr<ContractMessageAttr>\(\)\)$/
- +/^        return C\->hasMessage\(\);$/
- +/^      \/\/ P3400: assertion\-control label sameness\.$/
- +/^      \/\/ P4451: both have an assertion\-control\-specifier or neither does\.$/
- +/^    \}$/#3
- +/^    \/\/ P3098: the captures\.$/#2
- +/^    \/\/ P4283: the requires\-clause\.$/#2
- +/^    \/\/ P3099: the diagnostic message\.$/#2
- +/^    \/\/ P3400: the label\.$/#2
- +/^    \/\/ P4451: the assertion\-control\-specifier\.$/#2
- +/^    case DK_OrigMissing:$/
- +/^  \/\/ P3098: the captures\.$/
- +/^  \/\/ P4283: the requires\-clause\.$/
- +/^  \/\/ P3099: the diagnostic message\.$/
- +/^  \/\/ P3400: the label\.$/
- +/^  \/\/ P4451: the assertion\-control\-specifier\.$/
- +/^  case DK_OrigMissing:$/

## clang/lib/Sema/SemaContract.cpp#0.43

`BuildContractStmt` is the base facility's, but it is also the shared hook
two later papers hang their per-statement state on.  P4451's terminating
contract assertion takes `std::contracts::controls::enforced`'s allowed set
(`1500-p4451`), and P3400's label facets and P3595's dynamic descriptor are
populated there for every non-dependent contract (`4200-p3400-core`, the
comment and the call).  Without those pieces the base facility builds the
statement and computes whether its predicate can throw.

- +/^  \/\/ P4451: a terminating contract assertion may use exactly the semantics$/
- +/^  \/\/ Populate the dynamic descriptor \+ label facets here, on the shared hook$/
- +/^  if \(auto \*CS = Res\.getAs<ContractStmt>\(\)\) \{$/
- +/^    \/\/ P3099: normalize a non\-literal \(user\-generated, P2741\-style\) diagnostic$/
- +/^    if \(!CurContext\->isDependentContext\(\) &&$/
- +/^  \}$/

## clang/lib/Sema/SemaContract.cpp#0.87

[dcl.contract.func] makes a contract on a virtual function ill-formed; the
base facility diagnoses it.  P3097 lifts the rule under `-fcontracts-p3097`
and names that flag in a note (`1600-p3097`).

- +/^  \/\/ P3097 allows contracts on a virtual function\.$/
- +/^  const auto \*Pattern = dyn_cast_if_present<CXXMethodDecl>\($/
- +/^  \/\/ P3097: name the flag that allows it\.$/
- +/^  return true;$/

## clang/lib/Sema/SemaContract.cpp#0.88

`CheckFunctionContracts` attaches-time checks are the base core's; the check
of the parameters a postcondition odr-uses ([dcl.contract.func]) is
`1065-p2900-base-sema-checks`'s.

- +/^  \/\/ \[dcl\.contract\.func\]: the parameters the postconditions odr-use\.$/
- +/^\}$/

## clang/lib/Sema/SemaContract.cpp#0.97

A late-parsed redeclaration's postcondition parameters are checked by
`1065-p2900-base-sema-checks`.

- +/^  if \(!IsDefinition && Prev && !FD->isInvalidDecl\(\)\)$/
- +/^\}$/

## clang/lib/Sema/SemaContract.cpp#0.99

A definition that omits its function's contracts still has its parameters
checked against what the postconditions odr-use; that check is
`1065-p2900-base-sema-checks`'s.

- +/^      diagnoseParamTypes\(\*this, FD, First->getContracts\(\)\);$/
- +/^      markParamsNamedInContractsReferenced\(First, FD\);$/

## clang/lib/CodeGen/CGCall.cpp#3

`EmitPostContracts` is the base facility's, but its tail makes P3100's
`[[noreturn]]` check, which a `[[noreturn]]` function that returns owes
after its postconditions have been evaluated
(`6380-p3100-check-noreturn`), and its head holds the object that, on the
way out, makes the obligations of a virtual function's override pairs
(`4940-p4405-override`).

- +/^  \/\/ D4405: then the obligations of a virtual function's override pairs\.$/
- +/^  ContractSpecifierDecl \*CSD = FD \? FD\->getContractsInEffect\(\) : nullptr;$/
- +/^    \/\/ P3098: a postcondition whose capture construction threw under$/
- +/^    EmitStmt\(CA\);$/
- +/^  \/\/ P3100: a \[\[noreturn\]\] function's return is checked after its$/
- +/^  return RV;$/

## clang/lib/CodeGen/CGClass.cpp#0.1

`structorVariantDelegates` is the base facility's; the early exit for the
override shadow of a complete-object destructor, which runs the whole
destructor instead of calling the base-object one, is
`4940-p4405-override`'s.

- +/^      \/\/ D4405: an override shadow runs the whole destructor\.$/
- +/^      return !completeDestructorRunsBody\(Dtor\);$/

## clang/lib/CodeGen/CGClass.cpp#5

Whether the complete-object destructor calls the base-object one is the
base facility's (`completeDestructorRunsBody`: a function-try-block, or a
postcondition to evaluate after the virtual bases are destroyed); the
override shadow, which runs the whole destructor, is
`4940-p4405-override`'s.

- +/^    \/\/ D4405: an override shadow runs the whole destructor\.$/
- +/^    if \(DelegateToBase\) \{$/

## clang/include/clang/Basic/DiagnosticFrontendKinds.td#0

The C contract-violation handler's signature diagnostic is
`5000-p4299`'s; the error for contract code generation under a C++ ABI
other than Itanium's that follows it is the base facility's.

- +/^def err_contract_codegen_cxx_abi : Error<$/

## clang/include/clang/Basic/DiagnosticSemaKinds.td#2.7

A one-line definition does not start an anchor piece, so the base
facility's note for a postcondition's location and P3400's
`err_contract_label_no_semantics` after it share one.

- +/^def err_contract_label_no_semantics : Error<$/

## clang/lib/CodeGen/CGCXX.cpp#1

`TryEmitBaseDestructorAsAlias` refuses a destructor with contract
assertions, whose body evaluates them (the base facility's, CLANG-869),
and, under D4405, one overriding a destructor with contract assertions,
whose override pairs are analyzed in its own body (`4940-p4405-override`).

- +/^  \/\/ D4405: a virtual destructor overriding one with contract assertions is$/

## clang/lib/CodeGen/CGExprCXX.cpp#2

Two lexical P3100 checks of a member function called on `*this`, one
statement each at the head of `EmitCXXMemberOrOperatorMemberCallExpr`: in
a constructor's or destructor's function-try-block handler
(`6390-p3100-check-handler-member`), and before the bases are initialized
(`6400-p3100-check-base-init-mem-fun`).

- +/^  \/\/ P3100: a member function of \*this called before the bases are$/

## clang/lib/CodeGen/CGExprCXX.cpp#7

The member call's type check in `EmitCXXMemberOrOperatorMemberCallExpr`:
the P3100 null check of an object converted to a base class, made by the
conversion, drops the null check that follows
(`6110-p3100-check-null-and-alignment`), right before the check's gate
widened for P3100 (also `6110`'s).

- +/^  if \(sanitizePerformTypeCheck\(\) \|\| getLangOpts\(\)\.ContractsP3100\)$/ -/^  if \(sanitizePerformTypeCheck\(\)\)$/

## clang/lib/CodeGen/CodeGenModule.h#1

`CodeGenModule`'s public contract members: the virtual contract wrapper's
accessor is `1600-p3097`'s; the pure-virtual terminus that follows it is
P3100's, `6300-p3100-check-pure-virtual`'s.  `#5`'s pieces are claimed as
`#5:P`, since `@public:P` would name these too.

- +/^  \/\/\/ P3100: for a pure virtual MD, return the name of the __cxa_pure_virtual$/

## clang/lib/CodeGen/CGExprCXX.cpp#22

The virtual destructor call of a delete-expression goes through P3097's
contract wrapper when the destructor's interface contracts are evaluated
there (`1600-p3097`); ahead of it, the analysis evaluations of the
preconditions of the destructor named are placed at the call
(`4930-p4405-analysis`).  The removed lines, the plain call the wrapper
replaces, stay with the first piece.

- +/^          \/\/ D4405: the analysis evaluations of the destructor named\.$/
- +/^          CGF\.EmitVirtualDtorCallWithContracts\($/

## clang/lib/CodeGen/CGContracts.cpp#0.115

`emitCheckForSemantic`, the per-semantic check body, is the base
facility's.  The proof shadow's hook at the top, which emits an earlier
evaluation's assumption in a shadow, is `4920-p4405-shadow`'s; the
assertion that a runtime evaluation is never `prove` or `diagnose` (D4405:
those apply to the analysis evaluation, placed on its own) is
`4930-p4405-analysis`'s.  The note on why `assume` emits no check, and its
case among the semantics that never reach the check, are `6000-p3100-core`'s;
P4298's two noexcept semantics, which share observe's inline style, are
`4800-p4298`'s; prove's and diagnose's unreachable cases are `4900-p4405`'s.

Within the base facility the body is divided between its two CodeGen
commits (DECISIONS.md E227.5): `1100-p2900-base-codegen` has the skeleton,
`ignore` and `quick_enforce` (the shared trap block, and the catch-all `try`
whose handler traps); `1170-p2900-base-codegen-handler` has everything
`observe` and `enforce` add -- their emission-style cases, the inline
violation block, the violation object, the shared enforce block's incoming
value, and the handler call in the catch-all `try`.  Two lines are shared
and stay with `1100`: the shared-block choice naming both blocks, and the
`else if` the trap branch of the catch body hangs from; `1100`'s Compile gap
says how its scaffold rewrites them.

- +/^  \/\/ P3595: the dynamic dispatch's continuation for this arm, if any; a check$/
- +/^  \/\/ P4405 proving hook: in a proof shadow, an assumption\.$/
- +/^  \/\/ D4405: a runtime evaluation is never prove or diagnose, which apply to$/
- +/^  \/\/ P3100 "assume" deliberately emits no check today, exactly like "ignore"\.$/
- +/^  \/\/ A semantic that checks nothing emits nothing\.$/
- +/^    \/\/ P3595: the arm rejoins the dispatch\.$/
- +/^    return;$/#2
- +/^    case Enforce: \{$/
- +/^    case NoexceptEnforce:$/
- +/^      return ContractEmissionStyle::Inline;$/
- +/^    case QuickEnforce:$/
- +/^    case ContractEvaluationSemantic::Assume:$/
- +/^    case ContractEvaluationSemantic::Prove:$/
- +/^    case ContractEvaluationSemantic::End:$/
- +/^    case ContractEmissionStyle::Inline:$/
- +/^    case ContractEmissionStyle::Shared:$/
- +/^  \/\/ The violation's data block, with the basic descriptor\-table pointer$/
- +/^  CurrentContractInfo CCInfo\{\};$/
- +/^  CCInfo\.ViolationInfoGV = ViolationInfo;$/
- +/^  CurrentContractRAII CurContractRAII\(\*this, CCInfo\);$/
- +/^  \/\/ P3400: if the label's local violation handler answers an$/
- +/^  if \(GuardPredicate\) \{$/
- +/^      if \(isEnforcingContractSemantic\(Semantic\) \|\|$/
- +/^      \} else if \(Semantic == QuickEnforce\) \{$/
- +/^  if \(Style == ContractEmissionStyle::Shared && Semantic == Enforce\) \{$/
- +/^  \/\/ The violation arm is unlikely, as \[\[unlikely\]\] would mark it, under every$/
- +/^  \/\/ If we're creating a trap, the violation block will be created once for the$/
- +/^  EmitBlock\(End\);$/
- +/^  \/\/ P3595: in the dynamic dispatch, each arm must rejoin a shared continuation$/
- +/^\}$/

## clang/lib/CodeGen/CGContracts.cpp#0.14

`CurrentContractInfo`, the contract being emitted: the violation object it
carries is `1170-p2900-base-codegen-handler`'s, as is everything else about
the violation object; the rest is `1100-p2900-base-codegen`'s.

- +/^$/#3
- +/^};$/

## clang/lib/CodeGen/CGContracts.cpp#0.21

`CGContractData`, the per-function contract state: the shared enforce
blocks, one per contract kind, and their accessor are
`1170-p2900-base-codegen-handler`'s; the shared trap block and the rest are
`1100-p2900-base-codegen`'s.

- +/^  \/\/ One shared enforce block per kind of written contract \(Pre\/Post\/Assert\),$/
- +/^  std::optional<SharedTrapBlock> TrapBlock;$/
- +/^  \/\/ P3098: per\-postcondition i1 flag, true once that postcondition's capture$/
- +/^  SharedTrapBlock &GetSharedTrapBlock\(CodeGenFunction &CGF\) \{$/
- +/^  SharedEnforceBlock &GetSharedEnforceBlock\(CodeGenFunction &CGF,$/
- +/^\};$/

## clang/lib/CodeGen/CGContracts.cpp#0.8

The `PredicateFailed` detection mode is `1170-p2900-base-codegen-handler`'s,
which reports violations; the blank line after it, ending the run of
constants before the namespace, is `1100-p2900-base-codegen`'s.

- +/^$/#1

## clang/lib/CodeGen/CGContracts.cpp#0.27

`GetSharedContractViolationTrapBlock` is `1100-p2900-base-codegen`'s; the
banner after it introduces the `__cxa_` entry points, which are
`1170-p2900-base-codegen-handler`'s.

- +/^\/\/ -+$/#1

## clang/lib/CodeGen/CodeGenFunction.cpp#3

`FinishFunction` emits the function's shared violation blocks if used: the
enforce blocks, one per contract kind, are
`1170-p2900-base-codegen-handler`'s; the trap block is
`1100-p2900-base-codegen`'s.

- +/^  EmitIfUsed\(\*this, GetSharedContractViolationTrapBlock\(false\)\);$/

## clang/lib/CodeGen/CodeGenFunction.h#9.0

`CodeGenFunction`'s contract-emission declarations: the shared enforce
block's accessor is `1170-p2900-base-codegen-handler`'s, the rest
`1100-p2900-base-codegen`'s.  A piece is claimed by a `/regex/` rather than
`#8:P`, which would also name the pieces of `#8.2`.

- +/^  llvm::BasicBlock \*GetSharedContractViolationEnforceBlock\(ContractKind Kind,$/
- +/^  void EmitContractStmt\(const ContractStmt &S\);$/
- +/^  \/\/\/ P3097: emit the preconditions of MD, the static type of a virtual call,$/
- +/^  \/\/\/ P3098: emit a postcondition's capture\-construction DeclStmt, converting$/

## clang/lib/CodeGen/CGContracts.cpp#0.96

`EmitContractStmtAsFullStmt` is the base facility's: resolve the
assertion's runtime semantic and emit its check.  D4405's analysis
evaluation ahead of it -- the note, the `Analyzed` flag, the evaluation
itself, and the premise copy an ignored evaluation after it asks for -- is
`4930-p4405-analysis`'s; ahead of a postcondition's own analysis
evaluation, the hook placing a virtual function's override pairs'
obligations of it is `4940-p4405-override`'s; the dispatch on a dynamically
selected semantic is `2400-p3595`'s.

- +/^  \/\/ D4405: the analysis evaluation comes first, on its own, ahead of the$/
- +/^  \/\/ D4405: a virtual function's postcondition is analyzed first for each$/
- +/^  if \(isContractAnalyzedHere\(S\)\) \{$/
- +/^  \/\/ P3595 dynamic selection: when the contract's runtime semantic is chosen by$/
- +/^  \/\/ An ignore runtime evaluation after an analysis one places no assumption$/
- +/^  emitCheckForSemantic\(S, Semantic\);$/

## clang/lib/CodeGen/CGContracts.cpp#0.0

The file's header and includes are the base facility's; the include of the
P4405 proving interface is `4900-p4405`'s.

- +/^#include "ContractProve\.h"$/
- +/^#include "TargetInfo\.h"$/

## clang/lib/CodeGen/CGContracts.cpp#0.124

`noteContractEvaluation`, the refinable-body note, is the base facility's:
every contract evaluation marks its function.  The early exit for an
evaluation a P3400 label settles is `4230-p3400-facet-allowed-semantics`'s.

- +/^  \/\/ P3400: a settled evaluation leaves the same choice in every copy\.$/
- +/^  CurFnHoldsUnsettledContract = true;$/

## clang/include/clang/Basic/ContractOptions.h#0.11

The evaluation-semantic enumeration: the four standard semantics and the
`End` sentinel are the base facility's (DECISIONS.md E246); each later
paper appends its own enumerators, with their values spelled out --
`assume` `6000-p3100-core`'s, the two noexcept semantics `4800-p4298`'s,
`prove` and `diagnose` `4900-p4405`'s.

- +/^  Assume = 5, /
- +/^  NoexceptObserve = 6, /
- +/^  \/\/ P4405: no run-time effect; an evaluation is diagnosed at compile time$/
- +/^  \/\/\/ Not a semantic: one past the last one\.$/

## clang/include/clang/Basic/ContractOptions.h#0.18

`allValidContractSemanticsMask`, every semantic there is: the base
facility's four, and one statement per later paper adding its bits.

- +/^  \/\/ P3100: assume\.$/
- +/^  \/\/ P4298: noexcept_enforce and noexcept_observe\.$/
- +/^  \/\/ P4405: prove and diagnose\.$/
- +/^  return Mask;$/

## clang/include/clang/Basic/ContractOptions.h#0.25

`isNonCheckingContractSemantic`: ignore is the base facility's; P3100's
`assume` and P4405's `prove` and `diagnose` each add a statement.

- +/^  \/\/ P3100: an assumption is not checked either\.$/
- +/^  \/\/ P4405: prove and diagnose apply to the analysis evaluation alone\.$/
- +/^  return false;$/

## clang/include/clang/Basic/ContractOptions.h#0.26

`isObservingContractSemantic`: observe is the base facility's;
`noexcept_observe` is `4800-p4298`'s.

- +/^  \/\/ P4298: noexcept_observe, through a noexcept entry point\.$/
- +/^  return false;$/

## clang/include/clang/Basic/ContractOptions.h#0.27

`isEnforcingContractSemantic`: enforce is the base facility's;
`noexcept_enforce` is `4800-p4298`'s.

- +/^  \/\/ P4298: noexcept_enforce, through a noexcept entry point\.$/
- +/^  return false;$/

## clang/include/clang/Basic/ContractOptions.h#0.28

`isNoexceptContractSemantic` is `4800-p4298`'s, every piece: nothing in
the base facility asks it since the `_noexcept` suffix of the entry points
moved there too (M3c).  The cut is kept so that each piece stays named.

- +/^  \/\/ P4298: noexcept_enforce and noexcept_observe\.$/
- +/^  return false;$/

## clang/include/clang/Basic/ContractOptions.h#0.33

`contractSemanticFromName`: the four standard spellings are the base
facility's; each later paper adds its own.

- +/^  else if \(Name == "assume"\)$/
- +/^  else if \(Name == "noexcept_enforce"\)$/
- +/^  else if \(Name == "prove"\)$/
- +/^  else$/

## clang/include/clang/Basic/ContractOptions.h#0.34

`contractSemanticName`: as `contractSemanticFromName`, with the base
facility's `End` case closing the switch.

- +/^  case ContractEvaluationSemantic::Assume:$/
- +/^  case ContractEvaluationSemantic::NoexceptEnforce:$/
- +/^  case ContractEvaluationSemantic::Prove:$/
- +/^  case ContractEvaluationSemantic::End:$/

## clang/lib/Basic/ContractOptions.cpp#0.3

`gatedContractSemanticsMask`: the four standard semantics are the base
facility's; each later paper adds its semantics under its own flag.

- +/^  \/\/ P3100: assume, with -fcontracts-allow-assume\.$/
- +/^  \/\/ P4298: noexcept_enforce and noexcept_observe, with -fcontracts-p4298\.$/
- +/^  \/\/ P4405: prove and diagnose, with -fcontracts-p4405\.$/
- +/^  return Mask;$/

## clang/lib/CodeGen/CGContracts.cpp#0.28

`GetCxaEntryPointName` is the base facility's; P3100's implicit kind is `6000-p3100-core`'s, and the names of P4298's noexcept semantics are `4800-p4298`'s.

- +/^  case ContractKind::Implicit:$/
- +/^  \}$/#1
- +/^  \/\/ P3098: a postcondition capture's violation has an entry point of its own\.$/
- +/^  const char \*SemStr;$/
- +/^  case NoexceptEnforce:$/
- +/^  default:$/
- +/^  \/\/ P4298: the noexcept semantics' entry points\.$/
- +/^  return Name;$/

## clang/include/clang/AST/StmtCXX.h#2.1

`ContractStmtParts`, the optional parts of an assertion that `Create` and the Sema entry points take: the base facility's fields, and one per later paper (DECISIONS.md E247) -- P3400's label `4200-p3400-core`'s, P3098's captures `4000-p3098`'s, P4283's requires-clause `4600-p4283`'s, P4451's terminating flag `1500-p4451`'s.

- +/^  \/\/ P3099: the diagnostic message\.$/
- +/^  ArrayRef<const Attr \*> Attrs;$/
- +/^  \/\/ P3400: the label, an assertion\-control expression\.$/
- +/^  \/\/ P3098: a postcondition's captures\.$/
- +/^  \/\/ P4283: the requires\-clause\.$/
- +/^  \/\/ P4451: whether the assertion has an assertion\-control\-specifier naming$/
- +/^\};$/

## clang/include/clang/AST/StmtCXX.h#2.2

`ContractStmtShape`, what `CreateEmpty` allocates room for: as `ContractStmtParts`.

- +/^  \/\/ P3099: the diagnostic message\.$/
- +/^  unsigned NumAttrs = 0;$/
- +/^  \/\/ P3400: the label\.$/
- +/^  \/\/ P3098: the captures\.$/
- +/^  \/\/ P4283: the requires\-clause\.$/
- +/^\};$/

## clang/include/clang/AST/StmtCXX.h#2.4

`ContractStmt`'s private members.  The base facility's: the predicate, result name, message and attributes, the recorded source, and the resolved runtime and constant-evaluation semantics.  Each later paper's trailing-object slot is a line of its own in `numSubStmts`, `shapeOf` and `getShape` (DECISIONS.md E247), and its state a block of its own: P4451's allowed-semantics mask `1500-p4451`'s, P3595's caller-side semantic `2400-p3595`'s, D4405's analysis semantics `4930-p4405-analysis`'s, P3400's label slot, facet trampolines and transformed comment `4200-p3400-core`'s, P3098's captures slot `4000-p3098`'s, P4283's requires-clause slot `4600-p4283`'s.

- +/^    \/\/ P3099: the diagnostic message\.$/#1
- +/^    \/\/ P3400: the label\.$/#1
- +/^    \/\/ P3098: the captures\.$/#1
- +/^    \/\/ P4283: the requires\-clause\.$/#1
- +/^    return N;$/
- +/^    \/\/ P3099: the diagnostic message\.$/#2
- +/^    Shape\.NumAttrs = Parts\.Attrs\.size\(\);$/
- +/^    \/\/ P3400: the label\.$/#2
- +/^    \/\/ P3098: the captures\.$/#2
- +/^    \/\/ P4283: the requires\-clause\.$/#2
- +/^    return Shape;$/#1
- +/^    \/\/ P3099: the diagnostic message\.$/#3
- +/^    Shape\.NumAttrs = NumAttrs;$/
- +/^    \/\/ P3400: the label\.$/#3
- +/^    \/\/ P3098: the captures\.$/#3
- +/^    \/\/ P4283: the requires\-clause\.$/#3
- +/^    return Shape;$/#2
- +/^  \/\/ P3099: the message as a string \(ASTContext storage\): a message that is$/
- +/^  \/\/ Whether this assertion is invalid: its predicate or its result name$/
- +/^  \/\/ P4451: the semantics this assertion may be evaluated with \(bit N set$/
- +/^  \/\/ P3595: the caller\-side semantic, once resolved \(0 = not yet\)\.$/
- +/^  \/\/ D4405: the semantic of the analysis evaluation, resolved with the$/
- +/^  \/\/ P3400: the comment the label's compute_comment facet produced$/

## clang/include/clang/AST/StmtCXX.h#2.6

More of `ContractStmt`'s private members: P3595's dynamic-selection state is `2400-p3595`'s; the sub-statement layout, the setters, `initBits` and the constructors are the base facility's, with each later paper's slot, setter and bits in lines of its own, owned as in `#2.4`.

- +/^  \/\/ P3595 dynamic \(link\-\/run\-time\) evaluation\-semantic selection\.$/
- +/^  ArrayRef<Stmt \*> getSubStmts\(\) const \{$/
- +/^    \/\/ P3400: the label\.$/
- +/^    \/\/ P4283: the requires\-clause\.$/#1
- +/^    \/\/ P3098: the captures\.$/#1
- +/^    ResultName,$/
- +/^    \/\/ P3099: the diagnostic message\.$/#1
- +/^  \};$/
- +/^    \/\/ P3400: the label comes first\.$/
- +/^    \/\/ P4283: the requires\-clause\.$/#2
- +/^    \/\/ P3098: the captures\.$/#2
- +/^    if \(K == SubStmtKind::ResultName\)$/
- +/^    \/\/ P3099: the diagnostic message follows the predicate\.$/
- +/^    llvm_unreachable\("unknown contract sub\-statement"\);$/
- +/^  \/\/ P3099: the diagnostic message\.$/
- +/^  void copyAttrs\(ArrayRef<const Attr \*> Attrs\) \{$/
- +/^  \/\/ P3400: the label\.$/
- +/^  \/\/ P3098: the captures\.$/
- +/^  \/\/ P4283: the requires\-clause\.$/
- +/^  \/\/ Record the kind and the shape \(every Has\* bit numTrailingObjects\(\)$/
- +/^    \/\/ P3099: the diagnostic message\.$/#2
- +/^    \/\/ P3400: the label, and its local handler and query facets\.$/
- +/^    \/\/ P3098: the captures\.$/#3
- +/^    \/\/ P4283: the requires\-clause\.$/#3
- +/^    \/\/ P4451: set later, by setTerminating\.$/
- +/^  \}$/#11

## clang/include/clang/AST/StmtCXX.h#2.7

`ContractStmt`'s public interface.  The base facility's accessors come first; each later paper's follow as blocks of their own, owned as in `#2.4`.  The resolution interface is the base facility's (`getSemantic`, `ensureRuntimeSemantic`, `ensureCESemantic`; DECISIONS.md E248), with D4405's analysis semantics `4930-p4405-analysis`'s and P3595's caller-side semantic and configuration query `2400-p3595`'s.

- +/^  \/\/\/ P3099: the diagnostic message\.$/
- +/^  \/\/\/ The runtime callee\-side semantic, once resolved \(ensureRuntimeSemantic,$/
- +/^  \/\/\/ P3099: the message as a string, once evaluated \(see$/
- +/^  \/\/\/ Whether this assertion is invalid \(see Invalid\)\.$/
- +/^  \/\/\/ P3400: the label\.$/
- +/^  \/\/\/ P3098: the captures\.$/
- +/^  \/\/\/ P4283: the requires\-clause\.$/
- +/^  \/\/\/ P4451: the semantics the assertion may be evaluated with \(bit N for$/
- +/^  \/\/\/ D4405: the semantic of the analysis evaluation, once resolved \(with the$/
- +/^  \/\/\/ P3400: whether the label has the local_violation_label facet\.$/
- +/^  \/\/\/ P3595: the caller\-side semantic, once resolved \(see$/
- +/^  \/\/\/ The keyword spelling of a contract kind: pre, post, contract_assert, or$/
- +/^  \/\/\/ D4405: lazily resolve and cache the semantic of the analysis evaluation$/
- +/^  \/\/\/ P3595: lazily resolve and cache the caller\-side semantic\.$/

## clang/include/clang/AST/Stmt.h#1

`ContractStmtBitfields`: the base facility's bits, and each later paper's as lines of their own (DECISIONS.md E247) -- P3400's label and facet bits `4200-p3400-core`'s, P3098's captures bit `4000-p3098`'s, P4283's requires-clause bit `4600-p4283`'s, P4451's terminating bit `1500-p4451`'s.

- +/^    \/\/ P3099: whether the assertion has a diagnostic message\.$/
- +/^    \/\/ Whether evaluating the predicate can throw, as Sema::canThrow answers$/
- +/^    \/\/ P3400: whether the assertion has a label, and whether the label has$/
- +/^    \/\/ P3098: whether the postcondition has captures\.$/
- +/^    \/\/ P4283: whether the assertion has a requires\-clause\.$/
- +/^    \/\/ P4451: whether the assertion has an assertion\-control\-specifier$/
- +/^  \};$/

## clang/lib/AST/StmtCXX.cpp#1.1

`ContractStmt::Create` is the base facility's; storing each later paper's part is a statement of its own, owned by that paper's commit.

- +/^  \/\/ P3099: the diagnostic message\.$/
- +/^  \/\/ P3400: the label\.$/
- +/^  \/\/ P3098: the captures\.$/
- +/^  \/\/ P4283: the requires\-clause\.$/
- +/^  return CS;$/

## clang/lib/AST/ASTImporter.cpp#11

`VisitContractStmt` is the base facility's; each later paper's part of the assertion is a block of its own (DECISIONS.md E247): P3400's `4200-p3400-core`'s, P3098's `4000-p3098`'s, P4283's `4600-p4283`'s, P4451's `1500-p4451`'s, D4405's `4930-p4405-analysis`'s, P3595's `2400-p3595`'s.

- +/^  \/\/ P3099: the diagnostic message\.$/
- +/^  \/\/ P3400: the label\.$/
- +/^  \/\/ P3098: the captures\.$/
- +/^  \/\/ P4283: the requires\-clause\.$/
- +/^  \/\/ P3400: the trampolines of the label's local handler and query facets\.$/
- +/^  if \(Err\)$/
- +/^  \/\/ P3099: the evaluated diagnostic message\.$/
- +/^  \/\/ P3400: the label's facets, and the comment they produced\.$/
- +/^  \/\/ P4451: the allowed semantics, and whether the assertion is terminating\.$/
- +/^  \/\/ D4405: the analysis evaluation's semantics\.$/
- +/^  \/\/ P3595: the caller\-side semantic, and the dynamic selection\.$/
- +/^  return ToCS;$/

## clang/lib/Serialization/ASTWriterStmt.cpp#0

`VisitContractStmt` is the base facility's; each later paper's part of the assertion is a block of its own (DECISIONS.md E247): P3400's `4200-p3400-core`'s, P3098's `4000-p3098`'s, P4283's `4600-p4283`'s, P4451's `1500-p4451`'s, D4405's `4930-p4405-analysis`'s, P3595's `2400-p3595`'s.

- +/^  \/\/ P3099: the diagnostic message\.$/
- +/^  \/\/ P3400: the label and its facets\.$/
- +/^  \/\/ P3098: the captures\.$/#1
- +/^  \/\/ P4283: the requires\-clause\.$/#1
- +/^  \/\/ P4451: terminating\.$/
- +/^  Record\.push_back\(S\->getAttrs\(\)\.size\(\)\);$/
- +/^  \/\/ P3099: the diagnostic message, and its evaluated text\.$/
- +/^  \/\/ P3400: the label, the comment its facet produced, and the trampolines$/
- +/^  \/\/ P3098: the captures\.$/#2
- +/^  \/\/ P4283: the requires\-clause\.$/#2
- +/^  \/\/ P4451: the semantics the assertion may be evaluated with\.$/
- +/^  \/\/ D4405: the semantic the label's analysis_semantic facet gives\.$/
- +/^  \/\/ P3595 dynamic selection: the resolved descriptor \+ precomputed transform$/
- +/^  \/\/ The predicate's text and the assertion's presumed location, which the$/

## clang/lib/Serialization/ASTReaderStmt.cpp#1

`VisitContractStmt` is the base facility's; each later paper's part of the assertion is a block of its own (DECISIONS.md E247): P3400's `4200-p3400-core`'s, P3098's `4000-p3098`'s, P4283's `4600-p4283`'s, P4451's `1500-p4451`'s, D4405's `4930-p4405-analysis`'s, P3595's `2400-p3595`'s.

- +/^  \/\/ P3099: the diagnostic message, and its evaluated text\.$/
- +/^  \/\/ P3400: the label, the comment its facet produced, and the trampolines$/
- +/^  \/\/ P3098: the captures\.$/
- +/^  \/\/ P4283: the requires\-clause\.$/
- +/^  \/\/ P4451: the semantics the assertion may be evaluated with\.$/
- +/^  \/\/ D4405: the semantic the label's analysis_semantic facet gives\.$/
- +/^  \/\/ P3595 dynamic selection: restore the descriptor \+ precomputed transform$/
- +/^  \/\/ The recorded predicate text and presumed location\.$/

## clang/lib/Serialization/ASTReaderStmt.cpp#2

Reading a `ContractStmt`'s packed bits before creating it: as `#1`.

- +/^      \/\/ P3099: the diagnostic message\.$/
- +/^      \/\/ P3400: the label and its facets\.$/
- +/^      \/\/ P3098: the captures\.$/
- +/^      \/\/ P4283: the requires\-clause\.$/
- +/^      \/\/ P4451: terminating\.$/#1
- +/^      Shape\.NumAttrs = Record\[ASTStmtReader::NumStmtFields \+ 1\];$/
- +/^      \/\/ P3400: the label's facets\.$/
- +/^      \/\/ P4451: terminating\.$/#2
- +/^      break;$/

## clang/include/clang/AST/RecursiveASTVisitor.h#3

Traversing a `ContractStmt`: as `ASTImporter.cpp#11`.

- +/^  if \(Expr \*Label = S\->getLabelExpr\(\)\)$/
- +/^  if \(Expr \*Req = S\->getRequiresClause\(\)\)$/
- +/^  if \(DeclStmt \*Captures = S\->getCapturesDeclStmt\(\)\)$/
- +/^  if \(S\->hasResultName\(\)\) \{$/
- +/^  \/\/ P3099: the diagnostic message\.$/
- +/^  ShouldVisitChildren = false;$/

## clang/lib/AST/StmtPrinter.cpp#1

Printing a `ContractStmt`: as `ASTImporter.cpp#11`.

- +/^  \/\/ Then the P3400 label \(if present\)\.\.\.$/
- +/^  \/\/ \.\.\.or P4451's assertion\-control\-specifier, which keeps no expression \(an$/
- +/^  \/\/ Then the P4283 requires\-clause \(if present\)\.\.\.$/
- +/^  \/\/ Then any attributes\.\.\.$/
- +/^  \/\/ Then the P3098 postcondition captures \(if present\), as DeclPrinter$/
- +/^  OS << "\(";$/
- +/^  \/\/ P3099: then the diagnostic message \(if present\)\.$/
- +/^  OS << "\)";$/

## clang/lib/AST/StmtProfile.cpp#1

Profiling a `ContractStmt`: as `ASTImporter.cpp#11`.

- +/^  \/\/ P3099: the diagnostic message\.$/
- +/^  ID\.AddBoolean\(S\->hasLabel\(\)\);$/
- +/^  ID\.AddBoolean\(S\->isTerminating\(\)\);$/
- +/^\}$/

## clang/lib/AST/ODRHash.cpp#2

Hashing a function's contracts: whether an assertion is terminating is `1500-p4451`'s.

- +/^      AddBoolean\(CS\->isTerminating\(\)\);$/
- +/^      AddStmt\(CS\->getCond\(\)\);$/

## clang/lib/AST/StmtCXX.cpp#1.11

`ContractStmt::getSemantic`, the semantic an AST dump shows, is the base facility's: the stored semantic, or else the translation unit's.  P3595's configuration query, which decides it per assertion, is `2400-p3595`'s (DECISIONS.md E248).

- +/^  \/\/ P3595: the configuration's semantic for the assertion, within the$/

## clang/lib/AST/StmtCXX.cpp#1.13

`ContractStmt::resolveSemantic`, the resolver, is the base facility's: P2900 gives every assertion the translation unit's semantic.  P3595's configuration query, which decides it per assertion instead behind the same interface, is `2400-p3595`'s, and the analysis semantics the same resolution gives `4930-p4405-analysis`'s (DECISIONS.md E248).  The base line the P3595 piece supersedes stays in the working tree as the translation unit's semantic, which the configuration's catch-all entry repeats.

- +/^  \/\/ P3595: the configuration decides per assertion instead \-\- by its kind,$/
- +/^  \/\/ D4405: the resolution also gives the analysis evaluation's \(callee side\)$/
- +/^  return Sem;$/

## clang/include/clang/AST/StmtCXX.h#2.8

`ContractStmt`'s private resolution machinery is the base facility's: resolve once, store, use (DECISIONS.md E248).  P3595's caller-side evaluation point is `2400-p3595`'s.

- +/^    \/\/ P3595: a caller\-side evaluation\.$/
- +/^  \};$/

## clang/include/clang/Basic/ContractOptions.h#0.46

The `ContractOptions` class: the translation unit's evaluation semantic, where each assertion's resolution starts, is the base facility's (DECISIONS.md E248); each later paper's option is a block of its own -- P3100's `AllowAssume` `6000-p3100-core`'s, P4298's and P4405's availability `4800-p4298`'s and `4900-p4405`'s, D4405's analysis semantic `4930-p4405-analysis`'s, and P3595's groups, configuration sources and resolution `2400-p3595`'s.

- +/^  \/\/\/ P3100: whether the "assume" evaluation semantic may actually be used\.$/
- +/^  \/\/\/ P4298: whether the noexcept semantics are available \(\-fcontracts\-p4298\);$/
- +/^  \/\/\/ P4405: whether the prove and diagnose semantics are available$/
- +/^  \/\/\/ D4405: \-fcontract\-analysis\-semantic=, the semantic of the analysis$/
- +/^  \/\/\/ P3595: a contract group is a string of identifiers joined by '\.', e\.g\.$/

## clang/include/clang/Basic/ContractOptions.h#0.6

`ContractKind`: the three kinds P2900 has are the base facility's; P3100's implicit assertion is `6000-p3100-core`'s (DECISIONS.md E249).

- +/^  \/\/\/ P3100 implicit contract assertion guarding core\-language UB$/
- +/^\};$/

## clang/include/clang/Basic/ContractOptions.h#0.9

`ContractAssertionKind`, `std::contracts::assertion_kind`: P2900's three are the base facility's; P3290's manual and `<cassert>` kinds are `3300-p3290`'s, P3098's capture initialization `4000-p3098`'s, P3100's implicit assertion `6000-p3100-core`'s.

- +/^  \/\/ P3290: the manual trigger and <cassert>'s assert\.$/
- +/^  \/\/ P3098: the initialization of a postcondition's captures\.$/
- +/^  \/\/ P3100: an implicit contract assertion\.$/
- +/^\};$/

## clang/lib/Parse/ParseContracts.cpp#0.7

Parsing a P4451 assertion-control-specifier (with P3400, a label) is `1500-p4451`'s, the label branches `4200-p3400-core`'s (DECISIONS.md E249).

- +/^  \/\/ P3400: a label is kept\.$/
- +/^  \/\/ P4451: so is the specifier under \-fcontracts\-p4451; without it, one$/
- +/^  \/\/ P3400: any other is diagnosed as a label\.$/
- +/^  if \(!LateParseAngleBracketedTokens\(Toks\)\)$/

## clang/lib/Parse/ParseContracts.cpp#0.15

Parsing a P4451 assertion-control-specifier (with P3400, a label) is `1500-p4451`'s, the label branches `4200-p3400-core`'s (DECISIONS.md E249).

- +/^  \/\/ P3400: the label, an assertion\-control expression\.$/
- +/^  \/\/ P4451: without P3400, `< id\-expression >' under \-fcontracts\-p4451 marks a$/
- +/^  \/\/ P3400: a label without \-fcontracts\-p3400\.$/
- +/^  return true;$/

## clang/lib/Parse/ParseContracts.cpp#0.8

Caching a pre or post specifier for late parsing is the base facility's; caching its assertion-control-specifier is `1500-p4451`'s, its requires-clause `4600-p4283`'s, its captures `4000-p3098`'s (DECISIONS.md E249).

- +/^  \/\/ P4451: cache an assertion\-control\-specifier \(P3400: a label\)\.$/
- +/^  \/\/ P4283: cache an optional requires\-clause before the$/
- +/^  \/\/ Cache attribute tokens \[\[\.\.\.\]\] and capture tokens \[\.\.\.\]\.  An unterminated$/
- +/^  if \(Tok\.is\(tok::l_square\)\) \{$/
- +/^  if \(!Tok\.is\(tok::l_paren\)\) \{$/

## clang/lib/Parse/ParseContracts.cpp#0.10

Parsing a `contract_assert` is the base facility's; the calls parsing its assertion-control-specifier and requires-clause are `1500-p4451`'s and `4600-p4283`'s, and rejecting captures on it `4000-p3098`'s.

- +/^  \/\/ P4451: the assertion\-control\-specifier \(P3400: the label\)\.$/
- +/^  \/\/ P4283: the requires\-clause\.$/
- +/^  ParsedAttributes CXX11Attrs\(AttrFactory\);$/
- +/^  \/\/ Captures belong to a postcondition alone\.$/
- +/^  BalancedDelimiterTracker T\(\*this, tok::l_paren\);$/

## clang/lib/Parse/ParseContracts.cpp#0.20

Parsing a pre or post specifier is the base facility's; the calls parsing its assertion-control-specifier and requires-clause are `1500-p4451`'s and `4600-p4283`'s, and parsing its captures `4000-p3098`'s.

- +/^  \/\/ P4451: the assertion\-control\-specifier \(P3400: the label\)\.$/
- +/^  \/\/ P4283: the requires\-clause\.$/
- +/^  ParsedAttributes CXX11Attrs\(AttrFactory\);$/
- +/^  SmallVector<Decl \*, 4> CaptureDecls;$/
- +/^  BalancedDelimiterTracker T\(\*this, tok::l_paren\);$/
- +/^  if \(!CaptureDecls\.empty\(\)\) \{$/
- +/^  bool IsInvalid = false;$/

## clang/lib/Parse/ParseContracts.cpp#0.3

`DiagnoseContractKeywordCompat`: P3100's implicit kind is `6000-p3100-core`'s.

- +/^  \/\/ P4299: neither do C's keywords\.$/
- +/^  const IdentifierInfo \*II = T\.getIdentifierInfo\(\);$/
- +/^  case ContractKind::Implicit:$/
- +/^  \}$/

## clang/lib/Parse/ParseContracts.cpp#0.5

`getContractKeywordStr`: as `#0.3`.

- +/^  case ContractKind::Implicit:$/
- +/^  \}$/

## clang/include/clang/Parse/Parser.h#14.1

The parser's contract declarations are the base facility's; P4451's assertion-control-specifier, P4283's requires-clause and P3098's captures are declared in lines of their own, in those papers' commits (DECISIONS.md E249).

- +/^  \/\/\/ P4451: the assertion\-control\-specifier \(P3400: the label\)\.$/
- +/^  \/\/\/ P4283: the requires\-clause\.$/
- +/^  bool ParseContractOpenParen\(const char \*CKStr, BalancedDelimiterTracker \&T,$/
- +/^  \/\/\/ Parse a postcondition's capture list into \\p Captures\.  An ill\-formed$/
- +/^  \/\/\/ Cache the tokens of a function\-contract\-specifier\-seq in \\p Toks,$/
- +/^  \/\/\/ Cache the tokens of a contract's requires\-clause in \\p Toks; false on$/
- +/^  \/\/\/ Cache a '<'\-delimited list through its matching '>' in \\p Toks; false$/
- +/^  \/\/\/ Parse the cached contract specifiers \\p ContractToks of \\p FD, having$/

## clang/include/clang/Sema/Sema.h#5

Sema's contract-scope state is the base facility's, and the state numbering the lambda-expressions of a function contract specifier `1085-p2900-base-lambdas`'s; P3098's capture-initializer flag is `4000-p3098`'s, and P3400's assertion-control state (`InAssertionControlExpression`, `contract_control`, the near-miss and trampoline caches) `4200-p3400-core`'s (DECISIONS.md E249).

- +/^  \/\/\/ True while the initializer of a postcondition capture \(P3098\) is being$/
- +/^  struct ContractScopeRecord \{$/
- +/^  \/\/\/ True while an assertion\-control expression \(P3400: a contract label\) is$/
- +/^  const ContractScopeRecord \*$/#1
- +/^  \/\/\/ The function contract specifier whose lambda\-expressions and block$/
- +/^  \/\/ The contract whose condition is the current expression evaluation context\.$/

## clang/lib/AST/StmtCXX.cpp#1.7

`ContractKindAsString`: P3100's implicit kind is `6000-p3100-core`'s.

- +/^  case ContractKind::Implicit:$/
- +/^  \}$/

## libcxx/modules/std/contracts.inc#0.0

The `std` module's `<contracts>` exports: one line group per paper (DECISIONS.md E249) -- P2900's names the base facility's, P3400's classifications and labels `4200-p3400-core`'s, P4298's `is_nonthrowing` `4800-p4298`'s, D4405's labels `4930-p4405-analysis`'s, and P4451's `enforced` without P3400 `1500-p4451`'s.

- +/^  using std::contracts::evaluation_semantic_set;$/
- +/^  using std::contracts::invoke_default_contract_violation_handler;$/
- +/^  using std::contracts::violation_handled;$/
- +/^  \/\/ P3400: the semantic classifications\.$/
- +/^  \/\/ P4298: and whether a semantic lets an exception leave the check\.$/
- +/^#if defined\(__cpp_lib_contracts_api\)$/
- +/^\} \/\/ namespace std::contracts$/
- +/^\/\/ The P3400 labels, under the condition <contracts> declares them\.$/

## libcxx/modules/std/contracts.inc#0.1

As `#0.0`.

- +/^\#  if defined\(__cpp_contracts_prove\)$/
- +/^\} \/\/ namespace std::contracts::controls$/

## libcxx/modules/std/contracts.inc#0.2

As `#0.0`.

- +/^\/\/ P4451 without P3400: the enforced label alone, under the condition$/

## clang/include/clang/Basic/LangOptions.def#0

The contract language options: the base facility's `Contracts`, and each later paper's option a line of its own in that paper's commit.  P3099's and P4299's stay here for now, because base lines still read them (the message, and C's spelling in `Parser.cpp`).

- +/^LANGOPT\(ContractsP3099    , 1, 0, NotCompatible, "P3099 user\-defined diagnostic messages for contract assertions"\)$/
- +/^LANGOPT\(ContractsP3290    , 1, 0, NotCompatible, "P3290 contract violation trigger API and assert integration"\)$/
- +/^LANGOPT\(ContractsP3097    , 1, 0, NotCompatible, "P3097 contract assertions on virtual functions"\)$/
- +/^LANGOPT\(ContractsP3098    , 1, 0, NotCompatible, "P3098 postcondition captures on contract assertions"\)$/
- +/^LANGOPT\(ContractsP3400    , 1, 0, NotCompatible, "P3400 assertion\-control labels on contract assertions"\)$/
- +/^LANGOPT\(ContractsP4283    , 1, 0, NotCompatible, "P4283 requires clauses on contract assertions"\)$/
- +/^LANGOPT\(ContractsP4451    , 1, 0, NotCompatible, "P4451 terminating contract assertions"\)$/
- +/^LANGOPT\(ContractsP3100    , 1, 0, NotCompatible, "P3100 implicit contract assertions and the assume evaluation semantic"\)$/
- +/^LANGOPT\(ContractsP3850    , 1, 0, NotCompatible, "all P3850 contract extensions for C\+\+29"\)$/
- +/^LANGOPT\(ContractsP4299    , 1, 0, NotCompatible, "P4299 contract assertions for C"\)$/
- +/^LANGOPT\(ContractsP4298    , 1, 0, NotCompatible, "P4298 noexcept_enforce and noexcept_observe evaluation semantics"\)$/
- +/^LANGOPT\(ContractsP4405    , 1, 0, NotCompatible, "P4405 prove and diagnose evaluation semantics"\)$/
- +/^LANGOPT\(ContractsP4301    , 1, 0, NotCompatible, "P4301 contract_violation::report\(\) ASan\/UBSan diagnostic accessor"\)$/
- +/^LANGOPT\(ContractBypassRethrowingLocalHandler, 1, 1, NotCompatible, "bypass a local violation handler that answers an evaluation_exception by rethrowing"\)$/
- +/^LANGOPT\(ContractViolationInformationNone, 1, 0, NotCompatible, "\-fcontract\-violation\-information=none: contract\-violation records carry no location, comment or message"\)$/

## clang/lib/CodeGen/CodeGenFunction.h#9.2

`CodeGenFunction`'s contract members: the `public:` that ends the private
contract members above is `1100-p2900-base-codegen`'s, which declares them;
the violation entry-point call (piece 1) is
`1170-p2900-base-codegen-handler`'s; the block of P3100 implicit-assertion
guards after it is `6000-p3100-core`'s.

- +/^  \/\/\/ Emit a call to a __cxa_contract_violation_\* entry point\.$/
- +/^  \/\/\/ P3100: emit the implicit contract\-assertion reaction for a value\-returning$/

## clang/lib/CodeGen/CMakeLists.txt#1

The P4405 proving interface's source (`4900-p4405`), the folding
strategy's (`4910-p4405-fold`), the override shadows'
(`4940-p4405-override`), the callee premise copies' and the proof shadow's
(both `4920-p4405-shadow`), in the list's alphabetical order.

- +/^  ContractProveFold\.cpp$/
- +/^  ContractProveOverride\.cpp$/
- +/^  ContractProvePremises\.cpp$/
- +/^  ContractProveShadow\.cpp$/

## clang/lib/CodeGen/ContractProve.h#0.15

The folding strategy's declaration is `4910-p4405-fold`'s, whole: cut at
its declaration only so that `4900-p4405`'s `#0` leaves it alone.

- +/^extern const ContractProofStrategy ContractProveFoldStrategy;$/

## clang/lib/CodeGen/ContractProve.h#0.16

The proof shadow strategy's declaration is `4920-p4405-shadow`'s, whole:
cut at its declaration only so that `4900-p4405`'s `#0` leaves it alone.

- +/^extern const ContractProofStrategy ContractProveShadowStrategy;$/

## clang/lib/CodeGen/ContractProve.h#0.17

The override shadows' strategy's declaration is `4940-p4405-override`'s;
the end of the header, `4900-p4405`'s.

- +/^} \/\/ namespace CodeGen$/

## clang/lib/CodeGen/ContractProve.cpp#0.2

The registry is `4900-p4405`'s, null-terminated so that it is valid with
no strategy; the folding strategy's entry is `4910-p4405-fold`'s, the proof
shadow's `4920-p4405-shadow`'s, the override shadows'
`4940-p4405-override`'s.

- +/^    &ContractProveFoldStrategy,$/
- +/^    &ContractProveShadowStrategy,$/
- +/^    &ContractProveOverrideStrategy,$/
- +/^    nullptr,$/

## clang/lib/CodeGen/CodeGenFunction.h#3

The contract emission state is the base facility's; the proof shadow's
state and helpers in the middle of it are `4920-p4405-shadow`'s, but for
the two hooks of the override shadows (`4940-p4405-override`).

- +/^  \/\/\/ P4405 proof shadows \(ContractProveShadow\.cpp\): set while a proof shadow,$/
- +/^  \/\/\/ D4405 \(ContractProveOverride\.cpp\): at the entry of a virtual function's$/
- +/^  \/\/\/ D4405: whether the analysis evaluation of \\p S is placed where \\p S is$/
- +/^  CurrentContractInfo \*CurContract\(\);$/

## clang/lib/CodeGen/CodeGenModule.h#5.1

`diagnoseUnprovenContract` is `4900-p4405`'s; the proof shadow's
declarations after it, `4920-p4405-shadow`'s.

- +/^  \/\/\/ P4405 proof shadows \(ContractProveShadow\.cpp\): the strategy's state,$/

## clang/lib/CodeGen/CodeGenModule.h#5.2

The set of evaluations already diagnosed is `4900-p4405`'s; the proof
shadow's state after it, `4920-p4405-shadow`'s.

- +/^  \/\/\/ P4405: the proof shadow strategy's state\.$/

## clang/lib/CodeGen/CodeGenFunction.cpp#9

`GenerateCode`'s evaluation of the preconditions and postcondition
captures after the prologue is the base facility's; the hook ahead of it
that makes a virtual function's override pairs' obligations at entry is
`4940-p4405-override`'s.

- +/^  \/\/ Emit the preconditions in lexical order\.  A constructor or destructor$/
- +/^      \/\/ P3098: and the postcondition capture initializations, in lexical$/
- +/^    \}$/#1

## clang/docs/UsersManual.md#2.67

The analysis evaluation's section is `4930-p4405-analysis`'s; the
`-fcontracts-prove-override` option at its end, written as a list so that
no line of it starts an anchor piece of its own, is `4940-p4405-override`'s;
the `-fcontracts-prove-callee-premises` option after it, also a list, is
`4920-p4405-shadow`'s; the `-fcontract-analysis-skip-dead-calls` option after
it is `4930-p4405-analysis`'s again.

- +/^:::\{option\} -fcontracts-prove-override$/
- +/^:::\{option\} -fcontracts-prove-callee-premises$/
- +/^:::\{option\} -fcontract-analysis-skip-dead-calls$/

## clang/lib/AST/ASTContext.cpp#1.3

The base facility's overload of `BuildViolationObject` taking a presumed
location, the one every violation object is built by (P3100's overload
taking a raw location, the next segment, forwards to it), with
`-fcontract-violation-information=none`'s replacement of the location,
comment and message in its middle; that block is
`6995-contract-violation-information`'s.  The cut pieces of this segment
share their anchor with `#1.2`'s, so every owner claims its piece of either
by a regex on its content.

- +/^  \/\/ -fcontract-violation-information=none: the record carries an empty$/
- +/^  QualType QT =$/

## clang/include/clang/Basic/DiagnosticDriverKinds.td#1

P3595's contract-group diagnostics, `2400-p3595`'s, then the diagnostics of
the contracts option rule, `6900-cross-paper-options`'s.

- +/^\/\/ The contracts option rule \(notadragon_wg21 DECISIONS\.md E175-E178\)\.$/

## clang/lib/Driver/ToolChains/Clang.cpp#1

The base forwarding of `-fcontracts` / `-fno-contracts` to `-cc1`,
`1010-p2900-base-driver`'s; then the forwarding of
`-fcontract-evaluation-semantic=` for C++ contracts,
`1090-p2900-base-sema-constexpr`'s, the commit that introduces the option
(DECISIONS.md E227.6), each followed by a blank line; then the forwarding
of `-f[no-]contracts-p4451` and `-f[no-]contracts-p3097`, `1500-p4451`'s
and `1600-p3097`'s, so each paper's option works from the driver in its
own commit; then the rest of the contracts block of `ConstructJob` -- the
option rule, the configuration and the other per-paper flags --
`6900-cross-paper-options`'s; then the forwarding of
`-fcontract-violation-information=`, which applies in every language and is
`6995-contract-violation-information`'s.

- +/^  \/\/ The translation unit's contract evaluation semantic\.$/
- +/^  \/\/ P4451's terminating contract assertions \(-cc1 implies them in C\+\+26\)\.$/
- +/^  \/\/ P3097's contract assertions on virtual functions \(-cc1 implies them in$/
- +/^  \/\/ On a C input the option rule reports and drops the C\+\+-only options,$/
- +/^  \/\/ -fcontract-violation-information= applies in every language and whatever$/

## clang/lib/Headers/contracts.h#0.11

The P3290 C API's declarations and convenience macros, `2200-libcontracts`'s,
then their redefinition under `__clang_contracts_violation_information_none`,
`6995-contract-violation-information`'s.

- +/^\/\/ -fcontract-violation-information=none: an empty location and comment, as$/

## libcxx/include/__cassert/assert_contract.h#0.2

P3290's contract-checking `assert`, with its redefinition under
`__clang_contracts_violation_information_none`
(`6995-contract-violation-information`'s) before the closing `#endif`.

- +/^\/\/ -fcontract-violation-information=none: an empty location and comment, as the$/
- +/^#  endif \/\/ !NDEBUG && __STDC_WANT_ASSERT_USES_CONTRACTS__$/

## libcxx/include/contracts#0.8

The base facility's `evaluation_semantic_set` opening and its bits, with
P3400's `public:` access (D3400R6 makes the set a structural type) between
them.

- +/^public:$/
- +/^  unsigned __bits_ = 0;$/

## libcxx/include/contracts#0.9

P3400's `private:` closing the public bits, then the base facility's
private constructor and `__all_`.

- +/^  _LIBCPP_HIDE_FROM_ABI constexpr explicit evaluation_semantic_set\(unsigned __b\) : __bits_\(__b\) \{\}$/

## libcxx/include/contracts#0.21

The base facility's `invoke_default_contract_violation_handler`, then the
opening of P3400's `-fcontracts-p3400` gate around the controls namespace.

- +/^\/\/ The labels are P3400's library \(\[support\.contract\.labels\]\), declared only$/

## libcxx/include/contracts#0.53

P3400's `never_X` labels, then the opening of D4405's
`-fcontracts-p4405` gate around its standard labels (`prove_t` to
`always_diagnose`, `4930-p4405-analysis`'s).

- +/^#    ifdef __cpp_contracts_prove$/

## libcxx/include/contracts#0.98

P3400's label combination `operator|` and the end of its gate,
then the opening of P4451's gate around the enforced label alone.

- +/^#  if defined\(__clang_contracts_p4451\) && !defined\(__cpp_contracts_labels\)$/

## libcxx/include/contracts#0.100

P4451's enforced label and the end of its gate, `1500-p4451`'s, then the
end of `namespace contracts`, which the base facility opened
(`1160-p2900-base-libcxx`).

- +/^\} \/\/ namespace contracts$/

## libcxx/include/contracts#0.101

The end of namespace `std`, the base facility's, then the opening of
P3400's gate around its `contract_control` directive.

- +/^#  ifdef __cpp_contracts_labels$/

## libcxx/include/contracts#0.102

P3400's `using contract_control namespace`, then the opening of P3290's
library API with the default location of a manual violation, which the
base facility's `handle_*_contract_violation` use, then its empty
redefinition under `__clang_contracts_violation_information_none`,
`6995-contract-violation-information`'s.

- +/^#  ifdef __cpp_lib_contracts_api$/
- +/^#    ifdef __clang_contracts_violation_information_none$/

## clang/test/Contracts/p4451-diag-no-flag.cpp#0

P4451's diagnostics with the option off, `1500-p4451`'s, except the two
specifiers that do not name `enforced` (pieces 1 and 3), which are
diagnosed as P3400 labels with `4200-p3400-core`'s diagnostic and so belong
to `4285-p4451-under-p3400`.

- +/^void g\(int x\) pre<other>\(x > 0\);/
- +/^void q\(int x\) pre<std::contracts::controls::enforced>\(x > 0\);/
- +/^void u\(int x\) pre<\(enforced\)>\(x > 0\);/
- +/^void h\(int x\) \{ contract_assert<enforced>\(x > 0\); \}/

## clang/test/Contracts/p4451-lookup.cpp#0.0

The RUN lines under `-fcontracts-p3400` alone and with both options
(piece 1) are `4285-p4451-under-p3400`'s; the rest is the test's owner's.

- +/^\/\/ RUN: %\{cc\} -fcontracts-p3400 -Xclang -verify=p3400$/
- +/^\/\/ REQUIRES: contracts-libcxx$/

## clang/test/Contracts/p4451-lookup-templates.cpp#0

The RUN lines under `-fcontracts-p3400` alone and with both options
(piece 1) are `4285-p4451-under-p3400`'s; the rest is the test's owner's.

- +/^\/\/ RUN: %\{cc\} -fcontracts-p3400 -Xclang -verify=p3400 -Xclang -verify-ignore-unexpected=note$/
- +/^\/\/ REQUIRES: contracts-libcxx$/

## clang/test/Contracts/p4451-precedes.cpp#0.0

The RUN lines under `-fcontracts-p3400` alone and with both options
(piece 1) are `4285-p4451-under-p3400`'s; the rest is the test's owner's.

- +/^\/\/ RUN: %\{cc\} -fcontracts-p3400 -Xclang -verify=p3400$/
- +/^\/\/ REQUIRES: contracts-libcxx$/

## clang/test/Contracts/p4451-r1-errors.cpp#0.0

The RUN lines under `-fcontracts-p3400` alone and with both options
(piece 1) are `4285-p4451-under-p3400`'s; the rest is the test's owner's.

- +/^\/\/ RUN: %\{cc\} -fcontracts-p3400 -Xclang -verify=p3400$/
- +/^\/\/ REQUIRES: contracts-libcxx$/

## clang/test/Contracts/p4451-r1-names.cpp#0.0

The RUN lines under `-fcontracts-p3400` alone and with both options
(piece 1) are `4285-p4451-under-p3400`'s; the rest is the test's owner's.

- +/^\/\/ RUN: %\{cc\} -fcontracts-p3400$/
- +/^\/\/ REQUIRES: contracts-libcxx$/

## clang/test/Contracts/p4451-redecl.cpp#0

The RUN lines under `-fcontracts-p3400` alone and with both options
(piece 1) are `4285-p4451-under-p3400`'s; the rest is the test's owner's.

- +/^\/\/ RUN: %\{cc\} -fcontracts-p3400 -Xclang -verify=expected,p3400$/
- +/^\/\/ REQUIRES: contracts-libcxx$/

## clang/test/Contracts/p4451-module-gmf.cpp#0

The RUN lines under `-fcontracts-p3400` alone and with both options
(piece 1) are `4285-p4451-under-p3400`'s; the rest is the test's owner's.

- +/^\/\/ REDEFINE: %\{v\} = -fcontracts-p3400$/
- +/^\/\/ REQUIRES: contracts-libcxx$/

## clang/test/Contracts/p4451-module-hu.cpp#0

The RUN lines under `-fcontracts-p3400` alone and with both options
(piece 1) are `4285-p4451-under-p3400`'s; the rest is the test's owner's.

- +/^\/\/ REDEFINE: %\{v\} = -fcontracts-p3400$/
- +/^\/\/ REQUIRES: contracts-libcxx$/

## clang/test/Contracts/p4451-module-impl.cpp#0.0

The RUN lines under `-fcontracts-p3400` alone and with both options
(piece 1) are `4285-p4451-under-p3400`'s; the rest is the test's owner's.

- +/^\/\/ REDEFINE: %\{v\} = -fcontracts-p3400$/
- +/^\/\/ REQUIRES: contracts-libcxx, libcxx-std-module$/

## clang/test/Contracts/p4451-module-std.cpp#0.0

The RUN lines under `-fcontracts-p3400` alone and with both options
(piece 1) are `4285-p4451-under-p3400`'s; the rest is the test's owner's.

- +/^\/\/ REDEFINE: %\{v\} = -fcontracts-p3400$/
- +/^\/\/ REQUIRES: contracts-libcxx, libcxx-std-module$/

## clang/test/Contracts/p4451-ftm.cpp#0.0

The RUN lines under `-fcontracts-p3400` alone and with both options
(piece 1) are `4285-p4451-under-p3400`'s; the rest is the test's owner's.

- +/^\/\/ RUN: %\{cc\} -fcontracts-p3400 -DP3400$/
- +/^\/\/ RUN: %\{cc\} -fcontracts -fcontracts-p4451$/

## clang/test/Contracts/p4451-constexpr.cpp#0

The RUN lines under `-fcontracts-p3400` alone and with both options
(piece 1) are `4285-p4451-under-p3400`'s; the rest is the test's owner's.

- +/^\/\/ RUN: %\{cc\} -fcontracts-p3400$/
- +/^\/\/ REQUIRES: contracts-libcxx$/

## clang/test/Contracts/p4451-constinit.cpp#0

The RUN lines under `-fcontracts-p3400` alone and with both options
(piece 1) are `4285-p4451-under-p3400`'s; the rest is the test's owner's.

- +/^\/\/ RUN: %\{cc\} -fcontracts-p3400$/
- +/^\/\/ REQUIRES: contracts-libcxx$/

## clang/test/Contracts/p4451-callerside-virtual-constexpr.cpp#0.0

The RUN lines under `-fcontracts-p3400` alone and with both options
(piece 1) are `4285-p4451-under-p3400`'s; the rest is the test's owner's.

- +/^\/\/ RUN: %\{cc\} -fcontracts-p3400$/
- +/^\/\/ REQUIRES: contracts-libcxx$/

## clang/test/Contracts/Runnable/p4451-run-quick.cpp#0

The RUN lines under `-fcontracts-p3400` alone and with both options
(piece 1) are `4285-p4451-under-p3400`'s; the rest is the test's owner's.

- +/^\/\/ RUN: %\{run\} -fcontracts-p3400 && not --crash %t$/
- +/^\/\/ P4451: a configured quick_enforce is a terminating semantic and is kept$/

## clang/test/Contracts/Runnable/p4451-run-forms.cpp#0.0

The RUN lines under `-fcontracts-p3400` alone and with both options
(piece 1) are `4285-p4451-under-p3400`'s; the rest is the test's owner's.

- +/^\/\/ RUN: %\{run\} -fcontracts-p3400 -fcontract-evaluation-semantic=ignore && %t$/
- +/^\/\/ P4451: a terminating contract assertion is enforced under a configured$/

## clang/test/Contracts/Runnable/p4451-run-dynamic.cpp#0.0

The RUN lines under `-fcontracts-p3400` alone and with both options
(piece 1) are `4285-p4451-under-p3400`'s; the rest is the test's owner's.

- +/^\/\/ RUN: %\{run\} -fcontracts-p3400 && %t$/
- +/^\/\/ P4451: a semantic selected at run time \(P3595 dynamic selection\) is$/

## clang/test/Contracts/Runnable/p4451-module-stream.cpp#0.0

The RUN lines under `-fcontracts-p3400` alone and with both options
(piece 1) are `4285-p4451-under-p3400`'s; the rest is the test's owner's.

- +/^\/\/ REDEFINE: %\{v\} = -fcontracts-p3400$/
- +/^\/\/ P4451: a terminating contract assertion on an exported inline function, an$/

## clang/test/Contracts/Runnable/p4451-callerside-virtual.cpp#0.0

The RUN lines under `-fcontracts-p3400` alone and with both options
(piece 1) are `4285-p4451-under-p3400`'s; the rest is the test's owner's.

- +/^\/\/ RUN: %\{run\} -fcontracts-p3400 && %t$/
- +/^\/\/ P3097, notadragon_wg21 DECISIONS.md E180 \(5\): the checks a virtual call$/

## clang/test/Contracts/post-noreturn-body.cpp#0.0

The RUN lines under `-fcontracts-p3097` (piece 1) are `1600-p3097`'s; the
rest is the test's owner's.

- +/^\/\/ RUN: %clang_cc1 -std=c\+\+26 -fcontracts -fcontracts-p3097 -DP3097 \\$/#1
- +/^\/\/ A postcondition on a function whose body never returns -- an infinite$/

## clang/test/Contracts/post-noreturn-body.cpp#0.18

The virtual function's `#ifdef P3097` and its comment (piece 1) are
`1600-p3097`'s, with the block they open.

- +/^\/\/ A virtual function's own postcondition, under P3097\.$/

## clang/test/Contracts/p4451-cxx26.cpp#0.0

The C++29 RUN lines (piece 1), which turn off P3097, are `1600-p3097`'s;
the RUN lines for `-fno-contracts-p4451` with `-fcontracts-p3400` (piece 2)
are `6900-cross-paper-options`'s, with the error; the rest is the test's
owner's.

- +/^\/\/ C\+\+29 implies P4451 too\.  These runs turn off P3097, which C\+\+29 also$/
- +/^\/\/ RUN: not %\{cc\} -std=c\+\+26 -fcontracts-p3400 -fno-contracts-p4451 2>&1 \\$/
- +/^\/\/ REQUIRES: contracts-libcxx$/

## clang/test/Contracts/p3097-cxx29.cpp#0.0

The RUN line with the umbrella option (piece 1) is `2900-umbrella-option`'s;
the rest is `1600-p3097`'s.  Piece 2 starts at the blank line ending the RUN
lines, the segment's first.

- +/^\/\/ With the umbrella option on too, -fno-contracts-p3097 leaves$/
- +/^$/#1

## clang/lib/Format/FormatToken.h#0

clang-format's contract token types.  P3098's capture-list types (piece 1)
and P4283's requires-clause type (piece 3), each with its comment, are
`6980-contracts-format-extensions`'s; the rest is `1200-p2900-base-format`'s.

- +/^  \/\* P3098: a contract's capture list \*\//
- +/^  TYPE\(ContractLParen\)/
- +/^  \/\* P4283: a contract's requires-clause \*\//
- +/^  TYPE\(ContractSpecifierKeyword\)/

## clang/lib/Format/FormatToken.h#1

The contract keywords' identifiers: P4299's C spellings (piece 1) are
`6980-contracts-format-extensions`'s.

- +/^    \/\/ P4299: the C spellings\.$/

## clang/lib/Format/FormatToken.h#2

The contract keywords' members: P4299's C spellings (piece 1) are
`6980-contracts-format-extensions`'s.

- +/^  \/\/ P4299: the C spellings\.$/

## clang/lib/Format/FormatToken.h#3

The three spelling predicates.  Each one's P4299 test of the C spelling
(pieces 1, 3 and 5) is `6980-contracts-format-extensions`'s; the rest is
`1200-p2900-base-format`'s.

- +/^    \/\/ P4299: _Pre and _Post\.$/
- +/^    return false;$/#1
- +/^    \/\/ P4299: _Post\.$/
- +/^    return false;$/#2
- +/^    \/\/ P4299: _ContractAssert\.$/
- +/^    return false;$/#3

## clang/lib/Format/UnwrappedLineParser.h#0

The contract parsing members: `skipBalancedContractGroup` with its comment
(piece 1) is `6980-contracts-format-extensions`'s.

- +/^  \/\/ P3098, P3400\/P4451\.$/
- +/^  bool canFollowContractKeyword\(\);$/

## clang/lib/Format/UnwrappedLineParser.cpp#3.0

`contractsEnabledFor`: P4299's C spellings, recognized in C too (piece 1),
are `6980-contracts-format-extensions`'s.

- +/^  \/\/ P4299: the C spellings are reserved in C and C\+\+ alike\.$/
- +/^  return ContractsStandard;$/

## clang/lib/Format/UnwrappedLineParser.cpp#3.3

`canFollowContractKeyword`: what may follow the keyword besides the
predicate and an attribute -- P3098's capture list, P4283's requires-clause
and P3400/P4451's label (piece 1) -- is
`6980-contracts-format-extensions`'s.

- +/^  \/\/ P3098: what can follow a capture list or attribute-specifier/
- +/^  FormatTok = Tokens->setPosition\(StoredPosition\);$/

## clang/lib/Format/UnwrappedLineParser.cpp#3.6

`parseContractAssertion`: the label, requires-clause and capture list
between the keyword and the attribute-specifier-seq (piece 1) are
`6980-contracts-format-extensions`'s.

- +/^  \/\/ P3400\/P4451: a label or assertion-control-specifier, balanced as a$/
- +/^  while \(FormatTok->is\(tok::l_square\)\) \/\/ attribute-specifier-seq$/

## clang/lib/Format/TokenAnnotator.cpp#3

`contractSpaceRequiredBefore`: the spacing around a label, a capture list
and a requires-clause (piece 1) is `6980-contracts-format-extensions`'s.

- +/^  \/\/ P3400\/P4451: the predicate's '\(' follows a label as it follows the$/
- +/^  return std::nullopt;$/

## clang/lib/Format/TokenAnnotator.cpp#6

`canBreakBefore`: no break around a capture list or a requires-clause's
keyword (piece 1) is `6980-contracts-format-extensions`'s.

- +/^    \/\/ P3098, P4283: nor around a capture list or a requires-clause's$/
- +/^  }$/

## clang/lib/Format/ContinuationIndenter.cpp#0.1

`getContractSequenceLength`: stepping over a label, a capture list and a
requires-clause on the way to the predicate (piece 1) is
`6980-contracts-format-extensions`'s.

- +/^      \/\/ P3400\/P4451: step over a label, which can hold braces\.$/
- +/^      Tok = Tok->Next;$/

## clang/unittests/Format/CMakeLists.txt#0

The test sources: `FormatTestContractsExtensions.cpp` (piece 1) is
`6980-contracts-format-extensions`'s.

- +/^  FormatTestContractsExtensions\.cpp$/

## clang/include/clang/AST/JSONNodeDumper.h#0

- +/^  void VisitContractResultBindingDecl\(const ContractResultBindingDecl \*D\);$/

## clang/include/clang/AST/RecursiveASTVisitor.h#1

- +/^DEF_TRAVERSE_DECL\(ContractResultBindingDecl, \{\}\)$/

## clang/include/clang/AST/TextNodeDumper.h#0

- +/^  void VisitPostconditionCaptureDecl\(const PostconditionCaptureDecl \*D\);$/
- +/^  void VisitContractSpecifierDecl\(const ContractSpecifierDecl \*D\);$/

## clang/include/clang/Serialization/ASTBitCodes.h#0

- +/^  \/\/\/ A PostconditionCaptureDecl record\.$/
- +/^  \/\/\/ A ContractSpecifierDecl record\.$/

## clang/lib/AST/ASTImporter.cpp#0

- +/^    ExpectedDecl VisitContractResultBindingDecl\(ContractResultBindingDecl \*D\);$/

## clang/lib/AST/DeclPrinter.cpp#0

- +/^    void VisitPostconditionCaptureDecl\(PostconditionCaptureDecl \*D\);$/
- +/^    void VisitContractSpecifierDecl\(ContractSpecifierDecl \*D\);$/

## clang/lib/ASTMatchers/ASTMatchersInternal.cpp#0

- +/^const internal::VariadicDynCastAllOfMatcher<Decl, PostconditionCaptureDecl>$/
- +/^const internal::VariadicDynCastAllOfMatcher<Decl, ContractSpecifierDecl>$/

## clang/lib/ASTMatchers/Dynamic/Registry.cpp#1

- +/^  REGISTER_MATCHER\(postconditionCaptureDecl\);$/
- +/^  REGISTER_MATCHER\(contractResultBindingDecl\);$/

## clang/lib/Serialization/ASTCommon.cpp#1

- +/^  case Decl::ContractResultBinding:$/

## clang/lib/Serialization/ASTReaderDecl.cpp#0

- +/^  void VisitContractResultBindingDecl\(ContractResultBindingDecl \*RND\);$/

## clang/lib/Serialization/ASTReaderDecl.cpp#1

- +/^void ASTDeclReader::VisitContractResultBindingDecl\($/

## clang/lib/Serialization/ASTReaderDecl.cpp#12

- +/^  case DECL_POSTCONDITION_CAPTURE:$/
- +/^  case DECL_CONTRACT_SPECIFIER:$/

## clang/lib/Serialization/ASTWriterDecl.cpp#0

- +/^    void VisitContractResultBindingDecl\(ContractResultBindingDecl \*D\);$/

## clang/lib/Serialization/ASTWriterDecl.cpp#7

- +/^void ASTDeclWriter::VisitContractResultBindingDecl\($/

## clang/tools/libclang/CIndex.cpp#0

- +/^  case Decl::ContractResultBinding:$/

## clang/unittests/ASTMatchers/Dynamic/RegistryTest.cpp#0

- +/^           \/\/ P3098: the postcondition capture matcher\.$/
- +/^       \}\)$/
- +/^  \/\/ P3098: the postcondition capture matcher\.$/
- +/^\}$/

## clang/lib/AST/JSONNodeDumper.cpp#0

- +/^void JSONNodeDumper::VisitContractResultBindingDecl\($/
- +/^  \/\/ P3098: whether a postcondition has captures\.$/
- +/^\}$/#3

## clang/lib/AST/TextNodeDumper.cpp#0

- +/^void TextNodeDumper::VisitPostconditionCaptureDecl\($/
- +/^void TextNodeDumper::VisitContractSpecifierDecl\($/
- +/^  \/\/ P3098: whether a postcondition has captures\.$/
- +/^\}$/#3

## clang/include/clang/AST/DeclCXX.h#19.6

- +/^  \/\/\/ P3098: whether a postcondition in this sequence has captures\.$/
- +/^  \/\/\/ Returns true if this function contract sequence contains result names &$/

## clang/lib/AST/DeclCXX.cpp#16.19

- +/^  \/\/ P3098: and its postconditions' captures\.$/
- +/^\}$/

## clang/lib/AST/StmtProfile.cpp#0

- +/^        \/\/ P3098: likewise a postcondition capture\.$/

## clang/lib/Sema/SemaTemplateInstantiateDecl.cpp#16

- +/^      \/\/ P3098: a postcondition capture\.$/

## clang/lib/CodeGen/CGContracts.cpp#0.98

- +/^  \/\/ P3400: a label's facets extend a stack copy of the block\.$/
- +/^  return BasicBlock;$/

## clang/lib/CodeGen/CGContracts.cpp#0.30

- +/^  \/\/ P4299: P4298's noexcept semantics in C \(an extension\): the named$/
- +/^  std::string EntryName = GetCxaEntryPointName\(Kind, Semantic, Mode, Extras\);$/

## clang/lib/CodeGen/CGContracts.cpp#0.44

- +/^\/\/ \-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-\-$/#1

## clang/lib/CodeGen/CGContracts.cpp#0.117

- +/^    \/\/ P3098: and the postconditions' captures, in lexical order with them\.$/
- +/^  \}$/

## clang/lib/CodeGen/CGContracts.cpp#0.120

- +/^  \/\/ P3098: and give this call site captures and selections of its own\.$/
- +/^  const Decl \*SavedCodeDecl = CurCodeDecl;$/
- +/^  \/\/ D4405: no analysis evaluation is placed in an interface evaluation\.$/
- +/^  auto EnterDtor = \[&\] \{$/
- +/^    \/\/ D4405: an interface evaluation\.$/
- +/^  \};$/#2
- +/^    \/\/ D4405: no longer\.$/
- +/^  \};$/#3
- +/^  \/\/ P3098: put back what this call site's captures displaced\.$/
- +/^\}$/

## clang/lib/CodeGen/CGContracts.cpp#0.121

- +/^  \/\/ P3098: every call site makes its own captures, and its own$/
- +/^  \/\/ The state the contract emitters read: the function whose contracts$/
- +/^  \/\/ D4405: no analysis evaluation is placed in an interface evaluation\.$/
- +/^  auto EnterMD = \[&\] \{$/
- +/^    \/\/ D4405: an interface evaluation\.$/
- +/^  \};$/#4
- +/^    \/\/ D4405: no longer\.$/
- +/^  \};$/#5
- +/^  \/\/ P3098: put back what this call site's captures displaced\.$/
- +/^  for \(auto &\[D, Addr\] : llvm::reverse\(SavedDecls\)\) \{$/

## clang/lib/CodeGen/CGContracts.cpp#0.122

- +/^  \/\/ D4405: the wrapper evaluates MD's contracts, but not their analysis$/
- +/^  \/\/ The interface contracts are evaluated as in MD's body: for a noexcept$/

## clang/lib/CodeGen/CodeGenFunction.h#9.1

- +/^  \/\/ P3595: the dynamic dispatch calls emitCheckForSemantic once per switch$/

## clang/include/clang/Basic/TokenKinds.def#0

The keyword-flag documentation: `KEYCONTRACTS` is the base facility's; the flag of each later paper's keywords is that paper's.

- +/^\/\/   KEYCONTRACTSP3400 \- This is a keyword if \-fcontracts\-p3400 is enabled$/
- +/^\/\/   KEYCONTRACTSP4299 \- This is a keyword if \-fcontracts\-p4299 is enabled$/

## clang/include/clang/Driver/CommonArgs.h#0

- +/^\/\/\/ P4299: returns true if C contracts \(\-fcontracts\-p4299\) are effectively$/
- +/^\/\/\/ P3850: whether the per\-paper contracts flag \\p Pos, whose negation is$/
- +/^\/\/\/ Whether the inputs of action A, followed down to the source files, include$/

## clang/lib/Driver/ToolChains/CommonArgs.cpp#1.0

- +/^  \/\/ C\+\+26 and later enable contracts: ask the standard, so that a new one,$/
- +/^  \/\/ An option for an extension of C\+\+ contracts implies \-fcontracts, unless$/
- +/^          \/\/ P3097$/
- +/^          \/\/ P3098$/
- +/^          \/\/ P3099$/
- +/^          \/\/ P3100$/
- +/^          \/\/ P3290$/
- +/^          \/\/ P3400$/
- +/^          \/\/ P3850, the umbrella$/
- +/^          \/\/ P4283$/
- +/^          \/\/ P4298$/
- +/^          \/\/ P4299 is C\-only \(\-fcontracts\-p4299\), so it is not here\.$/
- +/^          \/\/ P4301$/
- +/^          \/\/ P4405$/
- +/^          \/\/ P4451$/
- +/^      \};$/

## clang/lib/Driver/ToolChains/CommonArgs.cpp#1.4

- +/^  \/\/ P4299: C contracts\.$/
- +/^  \/\/ P3100 routes sanitizer reports to the contract\-violation handler in C as$/
- +/^  return false;$/

## clang/lib/Parse/ParseStmt.cpp#0

- +/^  \/\/ P4299: C's contract\-assert\-statement\.$/
- +/^    \/\/ An attribute\-specifier\-seq before the keyword appertains to the$/
- +/^    \/\/ P4299: C's spelling\.$/
- +/^    Res = ParseContractAssertStatement\(\);$/

## clang/lib/Parse/Parser.cpp#3

- +/^  \/\/ P4299: and C's\.$/
- +/^  if \(!D\.getLateParsedContracts\(\)\.empty\(\) && ReplayContracts\) \{$/

## clang/lib/Parse/ParseDecl.cpp#0

- +/^  \/\/ P3400: a labelled contract such as `pre<lbl>\(\.\.\.\)` otherwise looks like a$/

## clang/lib/Parse/ParseContracts.cpp#0.2

- +/^  \/\/ C contracts \(P4299\): keyword tokens$/
- +/^  \/\/ contract_assert is a keyword only where it is enabled \-\- C\+\+26 and later,$/

## clang/lib/Parse/ParseContracts.cpp#0.19

- +/^  \/\/ P3099: the diagnostic message\.$/
- +/^  SourceLocation EndLoc = Tok\.getLocation\(\);$/

## clang/include/clang/Sema/Sema.h#0

- +/^  \/\/\/ P4451 \[basic\.contract\.control\]: check the assertion\-control\-specifier$/
- +/^  \/\/\/ P3098: a postcondition capture named \\p Id, initialized by \\p Init\.$/
- +/^  ContractResultBindingDecl \*$/
- +/^  \/\/\/ P3400: populate a ContractStmt's label\-facet and P3595$/
- +/^  \/\/\/ Check the contracts of \\p FD, a function declaration read from an AST$/
- +/^  \/\/\/ P3400: whether name lookup goes through the using\-directive \\p UD$/
- +/^  \/\/\/ Whether \\p FD declares the replaceable contract\-violation handler,$/
- +/^  \/\/\/ P3098: build one element of the expansion of the postcondition capture$/
- +/^  void ActOnContractsOnFinishFunctionDecl\(FunctionDecl \*FD, bool IsDefinition\);$/
- +/^  \/\/\/ P3595: at the end of the translation unit, warn on each declaration it$/
- +/^  \/\/\/$/#1
- +/^  \/\/\/ P3097: a virtual function needs this for a second reason: its$/
- +/^  void$/#1

## clang/lib/Sema/SemaContract.cpp#0.7

- +/^\/\/\/ P3400: facet detection needs the real type\.  The concepts ask whether the$/
- +/^static QualType getStdContractsTagType\(Sema &S, StringRef Name,$/

## clang/lib/Sema/SemaContract.cpp#0.9

- +/^  \/\/ P3098 adds the initializer of a postcondition capture of a constructor,$/
- +/^  if \(Where < 0\)$/

## clang/lib/Sema/SemaContract.cpp#0.101

- +/^        \/\/ P3098: a postcondition capture keeps its declaration too\.$/
- +/^        isa<ParmVarDecl, DecompositionDecl>\(OldVar\)\)$/

## clang/lib/Sema/SemaContract.cpp#0.106

- +/^      \/\/ P3098: nor is a postcondition capture, which follows it too\.$/
- +/^      CSR\->KeywordLoc\.isValid\(\) &&$/
- +/^  \/\/ P3098: postcondition captures are not constified \(Section 4\.4\.1\)\.$/
- +/^  \/\/ \-\- a variable declared outside of C \.\.\.$/

## clang/lib/Sema/SemaExpr.cpp#19

- +/^  \/\/ P3097: odr\-use alone is too narrow, because of pure virtual functions\.$/
- +/^  if \(ContractsNeeded\)$/

## clang/lib/Sema/SemaExpr.cpp#48

- +/^  \/\/ P3098: a postcondition capture is \(CLANG\-643\)\.$/
- +/^  \/\/ That the use is constified does not make the capture const: a use in a$/

## clang/lib/AST/ExprConstant.cpp#38

P3097's interface frame and preconditions around a virtual call's
overrider, then P3098's binding of the interface's postcondition captures.

- +/^    \/\/ P3098: the interface's postcondition captures are bound after its$/

## clang/lib/AST/ExprConstant.cpp#39

P3097's interface postconditions after the overrider's call, then P3098's
destruction of the interface's captures.

- +/^    \/\/ P3098: the interface's captures are destroyed after its postconditions\.$/

## clang/lib/AST/ByteCode/Compiler.cpp#5.4

- +/^    \/\/ P3098: nor one that names a capture \(none was bound\)\.$/
- +/^    if \(!visitContractStmt\(S\)\)$/

## clang/lib/AST/ByteCode/Compiler.cpp#5.5

- +/^  \/\/ P3098: and binds its postconditions' captures, as$/
- +/^  return true;$/

## libcxx/include/contracts#0.1

- +/^\/\/ P3290: the manual\-violation interface\.$/
- +/^\/\/ P4298: its nothrow_t overloads\.$/
- +/^\/\/ P3400: evaluation_semantic_set, and identification_label, spelled with$/
- +/^#if !defined\(_LIBCPP_HAS_NO_PRAGMA_SYSTEM_HEADER\)$/

## libcxx/include/contracts#0.2

- +/^\/\/ The interface names std::source_location, so, as in libstdc\+\+, the header is$/

## libcxx/include/contracts#0.4

- +/^\/\/ P3290: a manual violation's, and the assert macro's\.$/
- +/^\/\/ P3098: a postcondition's captures'\.$/
- +/^  \/\/ P3100: an implicit contract assertion guarding language UB\.$/
- +/^\};$/

## libcxx/include/contracts#0.5

- +/^  \/\/ P3100: the assume semantic\.$/
- +/^  \/\/ P4298: the noexcept semantics\.$/
- +/^  \/\/ P4405: the analysis semantics\.$/
- +/^\};$/

## libcxx/include/contracts#0.15

- +/^_LIBCPP_EXPORTED_FROM_ABI void __handle_manual_contract_violation\($/

## libcxx/include/contracts#0.16

- +/^  friend void __handle_manual_contract_violation\($/

## libcxx/include/contracts#0.17

- +/^  \/\/ P3099: the diagnostic message\.$/
- +/^#  if defined\(__cpp_lib_contracts_report\) \|\| defined\(_LIBCPP_BUILDING_LIBRARY\)$/
- +/^  _LIBCPP_HIDE_FROM_ABI std::source_location location\(\) const noexcept \{$/
- +/^    \/\/ P4298: noexcept_enforce terminates too\.$/
- +/^    return semantic\(\) == evaluation_semantic::enforce \|\| semantic\(\) == evaluation_semantic::quick_enforce;$/
- +/^  \/\/ P3400: the label's control object\.$/

## libcxx/include/contracts#0.104

- +/^\/\/ P4298: the nothrow_t overloads report the \*noexcept\* evaluation semantics$/

## libcxx/include/contracts#0.106

- +/^\} \/\/ namespace contracts \(the manual\-violation interface\)$/

## libcxx/include/contracts#0.107

- +/^\/\/ No declaration of ::handle_contract_violation: no standard library header$/

## libcxx/include/contracts#0.108

- +/^#endif \/\/ _LIBCPP_CONTRACTS$/

## clang/test/Contracts/README.txt#0.0

- +/^The extensions this branch implements are tested here too \(P3097, P3098,$/

## clang/test/Contracts/README.txt#0.1

- +/^  C\/           Contracts in C \(\-fcontracts\-p4299\)\.$/
- +/^  Sema\/        Semantic\-analysis tests; those named for a section of the$/

## clang/test/Contracts/Runnable/contracts-support.h#0.10

- +/^   \/\/ P3099: the diagnostic message\.$/
- +/^   _DetectionMode detection_mode\(\) const noexcept;$/

## clang/test/Contracts/Runnable/contracts-support.h#0.15

- +/^  \/\/ P3099: the diagnostic message\.$/
- +/^  std::source_location location = std::source_location::current\(\);$/

## clang/test/Contracts/Runnable/contracts-support.h#0.17

- +/^_DetectionMode contract_violation::detection_mode\(\) const noexcept \{ return __impl_\->mode; \}$/

## clang/lib/AST/StmtCXX.cpp#1.4

- +/^  \/\/ P3400: what the label's compute_comment facet produced\.$/
- +/^  return getSourceText\(Ctx\);$/

## clang/lib/AST/JSONNodeDumper.cpp#1

- +/^  \/\/ P3400: the label\.$/
- +/^  \/\/ P4451: whether the assertion is terminating\.$/
- +/^  attributeOnlyIfTrue\("isInvalid", S\->isInvalid\(\)\);$/

## clang/lib/AST/TextNodeDumper.cpp#1

- +/^  \/\/ P4451: whether the assertion is terminating\.$/
- +/^  if \(S\->isInvalid\(\)\)$/

## libcxx/include/contracts#0.3

The namespace opening of the base facility's declarations, divided only so that it can be named apart from the P3290 interface's identical one (`#0.103`).

- +/^namespace contracts \{$/

## clang/lib/CodeGen/CodeGenFunction.h#1

The CodeGen violation call's extra parts: the struct is the base facility's, each later paper's field (DECISIONS.md E247) its own -- P3098's `post_capture` is `4000-p3098`'s.

- +/^  \/\/ P3098: the violation is of a postcondition's captures \(post_capture\)\.$/
- +/^\};$/

## clang/include/clang/Basic/BuiltinTraits.td#0

The keyword keys: `KEYCONTRACTS` is the base facility's, `KEYCONTRACTSP3400`
`4200-p3400-core`'s, `KEYCONTRACTSP4299` `5000-p4299`'s.

- +/^def KEYCONTRACTSP3400 : TokenKey<0x100000000>;$/
- +/^def KEYCONTRACTSP4299 : TokenKey<0x200000000>;$/

## clang/include/clang/Basic/BuiltinTraits.td#1

`KEYMAX`, the keys from `KEYNOHLSL` up or'ed together: its definition, the
base facility's key and its closing line are the base facility's; each later
paper's key is that paper's line.

- +/^                          KEYCONTRACTSP3400\.Value,$/
- +/^                          KEYCONTRACTSP4299\.Value,$/
- +/^                          0\)>;$/

## clang/include/clang/Basic/ContractOptions.h#0.47

The private part of the `ContractOptions` class, P3595's configuration
storage, `2400-p3595`'s; then the class's closing brace and the end of the
header, the base facility's.

- +/^\};$/

## clang/lib/Basic/ContractOptions.cpp#0.0

The file header and the include of its own header, the base facility's; the
includes the configuration needs, `2400-p3595`'s.

- +/^#include "clang\/AST\/Decl\.h"$/

## libcxx/utils/generate_feature_test_macro_components.py#3

The feature-test-macro table's `__cpp_lib_contracts` entry is followed by
each later paper's macro, alphabetically: the base guard (1160), P4451's
raised value (1500), then `_api` (P3290), `_implicit` (P3100), `_labels`
(P3400), `_message` (P3099) and `_report` (P4301).  Each paper's piece
starts at the line closing the entry before it.

- +/# P4451 \(-fcontracts-p4451\)/
- +/^        \},$/#1
- +/^        \},$/#2
- +/^        \},$/#3
- +/^        \},$/#4
- +/^        \},$/#5

## libcxx/src/support/contracts_runtime.ipp#0.13

The handler call, whose first lines are P3400's local violation handler
(`4260-p3400-facet-local-violation-handler`).

- +/^  \/\/ P3400: an assertion with a label that has a local violation handler \(a$/
- +/^#if defined\(_WIN32\)$/

## libcxx/src/support/contracts_runtime.ipp#0.14

The dispatch; P4298's `noexcept_enforce` terminates too (`4800-p4298`).

- +/^  \/\/ P4298: so does noexcept_enforce\.$/
- +/^\}$/

## libcxx/src/support/contracts_runtime.ipp#0.18

The default handler's kind names: P3290's (`3300-p3290`), P3098's
(`4000-p3098`) and P3100's (`6000-p3100-core`) cases.

- +/^  \/\/ P3290: the assert macro's\.$/
- +/^  \/\/ P3098: a postcondition's captures'\.$/
- +/^  \/\/ P3100: an implicit contract assertion's\.$/
- +/^  \/\/ P3290: a manual violation's, which names no assertion\.$/
- +/^  default:$/

## libcxx/src/support/contracts_runtime.ipp#0.19

P4301's report lookup (`5200-p4301`), then the close of the default
handler's helpers' namespace (`1165-p2900-base-libcxxabi`), which the
runtime needs without P4301.

- +/^\} \/\/ namespace$/

## libcxx/src/support/contracts_runtime.ipp#0.20

The default handler: P4301's report first (`5200-p4301`), P3099's message
last (`3600-p3099`).

- +/^  \/\/ P4301: the producer\-supplied report, when there is one, ahead of the$/
- +/^  const char\* file = "";$/
- +/^  \/\/ P3099: the diagnostic message, unless it repeats the comment\.$/
- +/^  std::fputc\('\\n', stderr\);$/

## libcxx/src/support/contracts_runtime.ipp#0.25

P3100's implicit entry points, then P4298's noexcept-semantic macro.

- +/^\/\/ P4298: the noexcept semantics' entry points, which are all noexcept\.$/

## libcxx/include/__contracts/abi.h#0.3

The assertion kinds: P3290's, P3098's and P3100's enumerators.

- +/^  \/\/ P3290: a manual violation's, and the assert macro's\.$/
- +/^  \/\/ P3098: a postcondition's captures'\.$/
- +/^  \/\/ P3100: an implicit contract assertion's\.$/
- +/^\}; \/\/ __cxa_assertion_kind_t$/

## libcxx/include/__contracts/abi.h#0.4

The semantics: P4298's noexcept pair.

- +/^  \/\/ P4298: the noexcept semantics\.$/
- +/^\}; \/\/ __cxa_evaluation_semantic_t$/

## libcxx/include/__contracts/abi.h#0.6

The field IDs: P3099's message, P3400's label fields, P4301's report.

- +/^  \/\/ P3099: the diagnostic message\.$/
- +/^  \/\/ P3400: the label's control object, and the function that queries it\.$/
- +/^  \/\/ P3400: the label's local violation handler\.$/
- +/^  \/\/ P4301: the report, populated on demand by its producer\.$/
- +/^  \/\/ Extended fields \(>= 0x40\): a direct pointer, not an offset\.$/

## libcxx/include/__contracts/abi.h#0.22

P3100's implicit entry points, then P4298's noexcept-semantic macro.

- +/^\/\/ P4298: the noexcept semantics' entry points, which are all noexcept\.$/

## libcxx/include/__contracts/abi.h#0.28

P4299's last check helper, P3100's pure-virtual termini, the base close.

- +/^\/\/ P3100: the pure\-virtual\-call termini\.  The compiler points a pure virtual's$/
- +/^\} \/\/ extern "C"$/

## libcxx/src/contracts.cpp#0.10

P3290's assert entry point, then the base's hosting of the runtime.

- +/^\/\/ When libc\+\+ is not built on libc\+\+abi, nothing else provides the runtime, so$/

## libcxx/lib/abi/x86_64-unknown-linux-gnu.libcxxabi.v1.stable.exceptions.nonew.abilist#4

P3290's manual-violation entry point and the base's default-handler call.

- +/^\{'is_defined': True, 'name': '_ZNSt3__19contracts41invoke_default_contract_violation_handlerERKNS0_18contract_violationE', 'type': 'FUNC'\}$/

## clang/lib/CodeGen/CodeGenModule.cpp#8

The handler alias: the C++ one is the base facility's
(`1170-p2900-base-codegen-handler`), P4299's C one `5000-p4299`'s.

- +/^  \/\/ P4299: Emit __handle_contract_violation alias for C\-defined$/

## clang/lib/Parse/ParseContracts.cpp#0.11

Parsing a lambda's or an eager declarator's contract specifiers is the base facility's; numbering the lambda-expressions of each specifier within it is `1085-p2900-base-lambdas`'s.

- +/^  \/\/ A lambda's contracts are parsed here, in its call operator's context;$/
- +/^  SmallVector<ContractStmt \*, 4> Contracts;$/
- +/^    Sema::ContractSpecifierManglingRAII Mangling\(Actions, ManglingFunction,$/
- +/^    Contracts\.push_back\(ParseFunctionContractSpecifier\($/

## clang/lib/Parse/ParseContracts.cpp#0.22

Replaying a function's cached contract specifiers is the base facility's; numbering the lambda-expressions of each specifier within it is `1085-p2900-base-lambdas`'s.

- +/^    \/\/ The lambda\-expressions in each specifier are numbered within it\.$/
- +/^    Contracts\.push_back\($/

## clang/lib/Sema/SemaContract.cpp#0.92

`SetTransformedContracts` is the base facility's; numbering the lambda-expressions of each transformed specifier within it is `1085-p2900-base-lambdas`'s.

- +/^    \/\/ The lambda\-expressions in each specifier are numbered within it, at$/
- +/^    StmtResult NewStmt = Transform\(CS\);$/
