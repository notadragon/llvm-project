---
id: 1015-p2900-base-parse
subject: '[clang][contracts][P2900] parse contract specifiers and assertions'
depends: []
regenerates: []
fixes: []
coauthors: ['Eric Fiselier <eric@efcs.ca>']
---

## Rationale
The contract grammar: `ParseContracts.cpp`, the `Parser.h` hooks it needs,
and late parsing.

`pre` and `post` are **not keywords**.  They are contextual identifiers --
`Ident_pre`, `Ident_post`, and the `__pre` / `__post` alternative spellings
-- recognized by `getContractKeyword()` looking at the token in hand, so
that existing code naming a variable `pre` keeps working.
`alternative-keywords.cpp` is the test that pins this, and it is the first
one to read.

**Late parsing is the substance of this commit, not an implementation
detail.**  A contract on a member function declared inside a class body
cannot be parsed where it appears: its predicate may name members declared
later in the class, so it has to be cached as tokens and re-parsed once the
class is complete -- the same treatment default arguments and
noexcept-specifiers already get.  That is what `ContractTokens` in the
late-parsed method state, `LateParseFunctionContractSpecifier{,Seq}`,
`ParseLexedFunctionContracts` and `DiagnoseUnattachedLateParsedContracts`
are for, and `contract-complete-class-late-parse.cpp` is its 152-line
exercise.

A namespace- or block-scope function's contracts are cached too, by
`ParseDeclGroup`, and parsed once the function is declared
(`ReplayDeclaratorContracts`, or `ParseFunctionDefinition` for a
definition).  The locus of a function's name is right after its declarator
([basic.scope.pdecl]) and the contracts follow the declarator, so a function
can be named in its own contracts -- a recursion check -- which a parse run
before the declaration exists cannot see.  Sema defers its declaration-time
contract checks while the declarator carries cached contracts
(`FunctionContractsPending`) and runs them in
`ActOnLateParsedFunctionContracts` once they are attached.
`self-name-in-own-contract.cpp` covers both halves.

**A function declared through a function type alias carries contracts
too** (`using ft = int(int); ft f post(r : r != 0);`): its declarator has no
function chunk, but it declares a function all the same
([dcl.decl.general], [class.mem.general]; P2900R14 says so).
`declaresFunctionThroughTypedef` recognizes the declarator -- nothing but
parentheses, a typedef-name, decltype or typeof naming a function type, not
itself a typedef -- and its specifiers are cached and replayed like any
other; a member's go to the end of the class.  Such a declaration names no
parameter, so its predicates can name only the result and other entities.

`contract_assert` is a keyword in C++26 whether or not contracts are
enabled, so with them disabled an assertion statement gets one "requires
'-fcontracts'" error rather than a cascade.  Before C++26, with
`-fcontracts`, each `pre`, `post` and `contract_assert` draws a
`-Wc++26-extensions` warning (`-Wpre-c++26-compat` in C++26), as Clang's
other C++26 features do; the reserved `__` spellings draw nothing.  An
attribute-specifier-seq before `contract_assert` appertains to the
statement ([stmt.pre]); the assertion's own follows the keyword.

Re-parsing later means **rebuilding the scopes the contract was written
in**, which is what `ContractEnterScopeKind` enumerates: the prototype
scope, the parameter scope, `this`, and the function scope, entered in
whatever combination the deferred context calls for.  A contract predicate
is const-qualified with respect to `this`, which is why
`ParseCXXInlineMethods.cpp`'s `CXXThisScopeRAII` helper grows an `AddConst`
parameter here rather than in Sema.

Two smaller things worth a reviewer's attention:

**Nothing here knows about `<...>` or `requires` after a contract keyword**
(DECISIONS.md E249).  P4451's assertion-control-specifier -- with P3400, a
label -- is parsed and cached by `ParseContractAssertionControlSpecifier`
and `LateParseContractAssertionControlSpecifier`, which `1500-p4451` adds
with their calls and `4200-p3400-core` extends with the label; P4283's
requires-clause by `ParseContractRequiresClause` and
`LateParseContractRequiresClause`, `4600-p4283`'s.  Each fills its field of
the `ContractStmtParts` the parser hands to Sema.

**`Scope::ScopeFlags` is carried through the Parser as `unsigned long`,
and it should be `uint64_t`.**  `1070-p2900-base-sema-predicate-scope`
gives `Scope::ScopeFlags` a `uint64_t` underlying type because
`ContractAssertScope` is bit 32.  The Parser-side carriers here are
`unsigned long`, which is 64 bits on LP64 and **32 on LLP64**, so on
Windows the flag is truncated on the way in and every
`isContractAssertScope()` below it answers false.  The lines are this
commit's, so this is where that is fixed.

## Compile gap
Needs `1000-p2900-base-basic` for `ContractKind`, which precedes it, and
`1020-p2900-base-ast` for `ContractStmt` and `ContractSpecifierDecl`, which
follows it: the upstream stack puts the parser in its first pull
request and the AST in its second, so standing alone this commit lacks the
nodes it builds until the S1/S2 boundary is settled.

**`Scope::ContractAssertScope` does not exist yet.**
`ParseContractAssertStatement` opens a `ParseScope` with it, and both the
enumerator and the `uint64_t` widening of `ScopeFlags` that makes bit 32
representable are `1070-p2900-base-sema-predicate-scope`'s, several commits
later.  Standing alone this needs the enumerator and the widened underlying
type added to `Scope.h`; `1070-p2900-base-sema-predicate-scope` then
supplies them for real, with the `static_assert`s and the non-nesting
semantics the flag actually has.

Everything the parser calls into Sema -- `ActOnContractAssert`,
`ActOnResultNameDeclarator`, `ActOnContractsOnFinishFunctionDecl`,
`ActOnLateParsedFunctionContracts` -- is
`1060-p2900-base-sema-core`, which comes **after** this commit.  Standing
alone, that is what this needs stubbed: each as a declaration in `Sema.h`
plus a definition returning `ExprError()` / `StmtError()` / nothing, all of
which `1060-p2900-base-sema-core` then replaces with the real thing.

`ParseContracts.cpp` is claimed here except for the functions and lines
that belong to later papers: the captures (`4000-p3098`), the
assertion-control-specifier (`1500-p4451`, `4200-p3400-core`), the
requires-clause (`4600-p4283`) and P3100's implicit kind
(`6000-p3100-core`).  None is called from the base paths.

**Behaviour trap:** with Sema stubbed, contract syntax parses and is
silently discarded.  Nothing attaches to a declaration and nothing is
checked, so a test asserting that a violated precondition terminates would
pass a program that never evaluated it.  The tests in this commit are
parse-level (`-fsyntax-only`, `-verify`) for exactly that reason; the
end-to-end ones are `1180-p2900-base-tests`.

## Contents
- clang/include/clang/Basic/DiagnosticParseKinds.td : #0:4
- clang/include/clang/Parse/Parser.h : #0, #1, #2, #3, #4, #5, #6, #7, #13, #14, #14:0, #14:3, #14:5, #14:8
- clang/include/clang/Sema/DeclSpec.h : *
- clang/lib/Parse/CMakeLists.txt : *
- clang/lib/Parse/ParseCXXInlineMethods.cpp : *
- clang/lib/Parse/ParseContracts.cpp : /ParseContracts.cpp - C\+\+ Contracts Parsing/, @clang, @ParseContractSpecifier*, @DiagnoseUnattachedLate*, @ParseContractOpenParen, @ParseContractResultName, @ParseLexedFunctionCont*, @LateParseFunctionContractSpecifier:0, @LateParseFunctionContractSpecifier:3, @LateParseFunctionContractSpecifierSeq, @ParseContractAssertStatement:0, @ParseContractAssertStatement:3, @ParseFunctionContractSpecifier:0, @ParseFunctionContractSpecifier:3, @getContractKeywordStr:0, @getContractKeywordStr:2, @LateParseFunctionContractSpecifier:5, @ParseFunctionContractSpecifier:5, @ParseFunctionContractSpecifier:7, @ParseContractAssertStatement:5, /^std::optional<ContractKind>$/, /^  \/\/ contract_assert is a keyword only where it is enabled \-\- C\+\+26 and later,$/, /^\/\/\/ Contracts are a C\+\+26 feature, so each use of a standard spelling \-\-$/, /^  if \(!II \|\| II\->getName\(\)\.starts_with\("__"\)\)$/, /^  DiagCompat\(T, diag_compat::contract_assertions\) << Index;$/, /^\/\/\/ Parse a contract assertion's predicate and the closing '\)' that \\p T$/, /^  SourceLocation EndLoc = Tok\.getLocation\(\);$/
- clang/lib/Parse/ParseDecl.cpp : #1, #2, #3, #4, #5, #6, #7, #8, #9, #10, #11, #12, /^  \/\/ In a trailing\-return type, a function\-contract\-specifier \(pre\/post\) can$/
- clang/lib/Parse/ParseDeclCXX.cpp : #0, #7, #8, #9, #10, #11, #12, #13, #14, #15, #16, #17, #18
- clang/lib/Parse/ParseStmt.cpp : /^                                          uint64_t ScopeFlags\) \{$/, /^  uint64_t ScopeFlags = Scope::SwitchScope;$/, /^  case tok::kw_contract_assert: \/\/ C\+\+26 contract\-assert\-statement$/, /^    \/\/ An attribute\-specifier\-seq before the keyword appertains to the$/, /^    Res = ParseContractAssertStatement\(\);$/
- clang/lib/Parse/Parser.cpp : /^\/\/ Every Parser\-side carrier of a scope\-flag set must be at least as wide as$/, /^Parser::ParseScopeFlags::ParseScopeFlags\(Parser \*Self, uint64_t ScopeFlags,$/, /^  Ident_pre = nullptr;$/, /^  \/\/ Replay the late\-parsed contract specifiers of a C\+\+ function, which$/, /^  if \(!D\.getLateParsedContracts\(\)\.empty\(\) && ReplayContracts\) \{$/
- clang/test/Contracts/alternative-keywords.cpp : *
- clang/test/Contracts/contract-complete-class-late-parse.cpp : *
- clang/test/Contracts/contract-declarator-positions.cpp : *
- clang/test/Contracts/contract-in-declarator-group.cpp : *
- clang/test/Contracts/contract-on-function-typedef.cpp : *
- clang/test/Contracts/contract-on-non-function.cpp : *
- clang/test/Contracts/parse-contract-basics.cpp : *
- clang/test/Contracts/parse-contract-grammar.cpp : *
- clang/test/Contracts/result-name-misplaced.cpp : *
- clang/test/Parser/contract-inline-methods.cpp : *
- clang/test/Parser/cxx-contracts.cpp : *
- clang/test/Contracts/self-name-in-own-contract.cpp : *
- clang/test/Contracts/contract-on-class-head.cpp : *
- clang/test/Contracts/contract-assert-cxx98.cpp : *
- clang/test/Contracts/extension-contract-assert-without-contracts.cpp : *
- clang/test/Contracts/extension-pre-without-contracts.cpp : *
- clang/test/Contracts/pre-without-parenthesis.cpp : *
- clang/test/Contracts/contract-assert-keyword-cxx26-no-contracts.cpp : *
- clang/test/Contracts/contract-assert-keyword-cxx98-fcontracts.cpp : *
- clang/test/Contracts/contracts-pre-cxx26-extension-warning.cpp : *
- clang/test/Contracts/contract-on-function-type-alias-declaration.cpp : *
- clang/test/Contracts/likely-attribute-before-contract-assert.cpp : *
- clang/test/Contracts/contract-assert-no-recovery-ast.cpp : *
- clang/test/Contracts/pre-post-cxx98.cpp : *
