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
are for.  `contract-complete-class-late-parse.cpp` is its 152-line
exercise, `1060-p2900-base-sema-core`'s because it also pins Sema's
diagnostics on the late-parsed declarations.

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
`self-name-in-own-contract.cpp` (`1060-p2900-base-sema-core`'s, whose checks
it needs) covers both halves.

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

**What a user meets at this commit.**  Contracts are enabled only by an
explicit `-fcontracts` given to the frontend; the driver does not enable
them for any language mode yet.  Contract syntax is parsed and every
predicate is checked as a condition, but nothing is attached to a
declaration yet, so the contracts cannot be honoured: a compilation that
would generate code reports the first contract assertion as "cannot compile
this contract assertion yet" rather than compiling the program without its
contracts, while `-fsyntax-only` and the other actions that generate no
code are unaffected.  Later commits attach the contracts, evaluate them in
constant expressions and generate code for them, moving that error to the
semantics not yet supported.  While code completion is pending, a
function's contract specifiers are parsed where they are written rather
than cached, so that completion inside a predicate that is never
terminated still sees the parameters.

An explicit instantiation cannot have contract specifiers (it declares no
first declaration, [temp.explicit]); they are diagnosed and dropped, and the
instantiation is performed.

Re-parsing later means **rebuilding the scopes the contract was written
in**, which is what `ContractEnterScopeKind` enumerates: the prototype
scope, the parameter scope, `this`, and the function scope, entered in
whatever combination the deferred context calls for.  `this` gets the
member function's own cv-qualifiers there; that a predicate sees it as
pointer to const is Sema's constification
(`1070-p2900-base-sema-predicate-scope`).

Two smaller things worth a reviewer's attention:

**Nothing here knows about `<...>` or `requires` after a contract keyword**.  P4451's assertion-control-specifier -- with P3400, a
label -- is parsed and cached by `ParseContractAssertionControlSpecifier`
and `LateParseContractAssertionControlSpecifier`, which `1500-p4451` adds
with their calls and `4200-p3400-core` extends with the label; P4283's
requires-clause by `ParseContractRequiresClause` and
`LateParseContractRequiresClause`, `4600-p4283`'s.  Each fills its field of
the `ContractStmtParts` the parser hands to Sema.

**`Scope::ContractAssertScope` is the scope a predicate is parsed in**,
opened by `ParseContractAssertStatement` and `ParseFunctionContractSpecifier`
and introduced here with them.  It is bit 32, which forces
`Scope::ScopeFlags` to a `uint64_t` underlying type (the `static_assert`s
beside it check the width, not just the signedness: `unsigned long` is 32
bits on LLP64, which left the enumerator unrepresentable and Clang
unbuildable on Windows), and every Parser-side carrier of a flag set with it
-- `ParseScope`, `EnterScope`, `ParseScopeFlags`, `ParseCompoundStatement`
-- so that the flag is not truncated on the way in.  What the flag MEANS --
that it describes only the predicate, not a lambda or statement-expression
nested in it, and the constification and result-name rules keyed on it --
is `1070-p2900-base-sema-predicate-scope`'s.

## Compile gap
Needs `1000-p2900-base-basic` for `ContractKind` and the `contract_assert`
keyword, and `1010-p2900-base-driver` for `-fcontracts`; both precede it.

**Scaffold `parse-only`, owned by `1060-p2900-base-sema-core`** (DECISIONS.md
E257 (a)).  The parser builds `ContractStmt`s and a `ContractSpecifierDecl`
through Sema, and both the nodes (`1020-p2900-base-ast`) and the Sema entry
points (`1060-p2900-base-sema-core`) come later, in the second pull request
of the upstream stack.  So this commit -- the end of the first -- parses
contracts and checks their predicates, then discards them.  The scaffold
(`scaffolds/1015-p2900-base-parse/parse-only.patch`):

* declares `ContractStmt`, `ContractSpecifierDecl` and
  `ContractResultBindingDecl` and an empty `ContractStmtParts` in `Sema.h`,
  with the entry points the parser calls -- `ActOnContractAssert`,
  `ActOnResultNameDeclarator`, `ActOnContractAssertCondition`,
  `ActOnFinishContractSpecifierSequence`, `BuildInvalidContractStmt`,
  `BuildInvalidContractCondition`, `ActOnLateParsedFunctionContracts` -- and
  a do-nothing `ContractScopeRAII`;
* creates `SemaContract.cpp` defining them: a predicate is checked as a
  condition (contextually converted to `bool`, or finished as a
  full-expression when type-dependent), a result name is declared as an
  implicit `const` variable of the return type so that the predicate can
  name it, a `contract_assert` leaves a `NullStmt`, and everything that would
  build a node returns null;
* makes the parser drop what it gets back: no `RND` from a result name, no
  `ContractStmt` from a specifier, nothing attached to a function or
  declarator, and so no contract location for
  `DiagnoseSpecifierAfterContract` from an eagerly parsed specifier;
* records the location of the translation unit's first contract assertion
  in `ASTContext` (`FirstDiscardedContractLoc`), where
  `CodeGenModule::Release` reports it as not yet implemented
  ("cannot compile this contract assertion yet", E227.9, E259 (a)): a
  compilation that generates code rejects a program with contracts rather
  than compiling it without them, while `-fsyntax-only` and the other
  actions that generate no code are unaffected, as is every test of this
  commit; its test is `not-yet-implemented-parse-only.cpp`.

`1060-p2900-base-sema-core` drops it, its `Sema.h` and `SemaContract.cpp`
supplying the real entry points.  `1020-p2900-base-ast`, between the two,
carries the scaffold too and is not built on its own: it is inside the
second pull request, whose end is the first point that must build again.

`ParseContracts.cpp` is claimed here except for the functions and lines
that belong to later papers: the captures (`4000-p3098`), the
assertion-control-specifier (`1500-p4451`, `4200-p3400-core`), the
requires-clause (`4600-p4283`) and P3100's implicit kind
(`6000-p3100-core`).  None is called from the base paths.

**What a user meets here (E227.9, E259 (a)):** contracts are enabled only
by an explicit `-fcontracts` (the driver's C++26 implication is
`1170-p2900-base-codegen-handler`'s, the first commit whose code runs with
the default semantic); contract syntax parses and its predicates are
checked; and a compilation that generates code is rejected at the first
contract assertion, by the scaffold above.  From `1060-p2900-base-sema-core`
contracts are attached and its own scaffold rejects each one reaching code
generation instead.  The tests in this commit are parse-level
(`-fsyntax-only`, `-verify`) for that reason; the ones needing Sema's checks
(result-name placement and shadowing, redeclarations, deleted, defaulted and
virtual functions, instantiated predicates) are `1060-p2900-base-sema-core`'s,
those on a lambda's own declarator (`alternative-keywords-lambda.cpp`,
`contract-assert-no-recovery-ast-lambda.cpp`, and `Parser/cxx-contracts.cpp`,
which also pins the diagnostic on a virtual function)
`1085-p2900-base-lambdas`'s, whose parser change they need, and the end-to-end ones
`1180-p2900-base-tests`.

## Scaffolds
- parse-only : owner 1060-p2900-base-sema-core

## Contents
- clang/include/clang/Basic/DiagnosticParseKinds.td : #0:4
- clang/include/clang/Parse/Parser.h : #0, #1, #2, #3, #4, #5, #6, #7, #13, #14, #14:0, #14:3, #14:5, #14:8
- clang/include/clang/Basic/DiagnosticSemaKinds.td : /\bdef\s+err_contract_on_explicit_instantiation\b/
- clang/include/clang/Sema/DeclSpec.h : *
- clang/include/clang/Sema/Scope.h : #1, #2, #3, #4, #6, #7, #8, #9, #10, #13
- clang/lib/Sema/Scope.cpp : #0, #1, #3, #4, #5
- clang/lib/Parse/CMakeLists.txt : *
- clang/lib/Parse/ParseCXXInlineMethods.cpp : *
- clang/lib/Parse/ParseContracts.cpp : /ParseContracts.cpp - C\+\+ Contracts Parsing/, @clang, @DiagnoseUnattachedLate*, @ParseContractOpenParen, @ParseContractResultName, @ParseLexedFunctionContracts:0, @ParseLexedFunctionContracts:2, @ParseContractSpecifierSequence:0, @ParseContractSpecifierSequence:2, @ParseContractSpecifierSequence:4, @LateParseFunctionContractSpecifier:0, @LateParseFunctionContractSpecifier:3, @LateParseFunctionContractSpecifierSeq, @ParseContractAssertStatement:0, @ParseContractAssertStatement:3, @ParseFunctionContractSpecifier:0, @ParseFunctionContractSpecifier:3, @getContractKeywordStr:0, @getContractKeywordStr:2, @LateParseFunctionContractSpecifier:5, @ParseFunctionContractSpecifier:5, @ParseFunctionContractSpecifier:7, @ParseContractAssertStatement:5, /^std::optional<ContractKind>$/, /^  \/\/ contract_assert is a keyword only where it is enabled \-\- C\+\+26 and later,$/, /^\/\/\/ Contracts are a C\+\+26 feature, so each use of a standard spelling \-\-$/, /^  if \(!II \|\| II\->getName\(\)\.starts_with\("__"\)\)$/, /^  DiagCompat\(T, diag_compat::contract_assertions\) << Index;$/, /^\/\/\/ Parse a contract assertion's predicate and the closing '\)' that \\p T$/, /^  SourceLocation EndLoc = Tok\.getLocation\(\);$/
- clang/lib/Parse/ParseDecl.cpp : #1, #2, #3, #4, #5, #6, #7, #8, #9, #10, #11, #12, /^  \/\/ In a trailing\-return type, a function\-contract\-specifier \(pre\/post\) can$/
- clang/lib/Parse/ParseDeclCXX.cpp : #0, #7, #8, #9, #10, #11, #12, #13, #14, #15, #16, #17, #18
- clang/lib/Parse/ParseStmt.cpp : /^StmtResult Parser::ParseCompoundStatement\(bool isStmtExpr, uint64_t ScopeFlags,$/, /^  uint64_t ScopeFlags = Scope::SwitchScope;$/, /^  case tok::kw_contract_assert: \/\/ C\+\+26 contract\-assert\-statement$/, /^    \/\/ An attribute\-specifier\-seq before the keyword appertains to the$/, /^    Res = ParseContractAssertStatement\(\);$/
- clang/lib/Parse/Parser.cpp : /^\/\/ Every Parser\-side carrier of a scope\-flag set must be at least as wide as$/, /^Parser::ParseScopeFlags::ParseScopeFlags\(Parser \*Self, uint64_t ScopeFlags,$/, /^  Ident_pre = nullptr;$/, /^  \/\/ Replay the late\-parsed contract specifiers of a C\+\+ function, which$/, /^  if \(!D\.getLateParsedContracts\(\)\.empty\(\) && ReplayContracts\) \{$/
- clang/test/Contracts/alternative-keywords.cpp : *
- clang/test/Contracts/contract-declarator-positions.cpp : *
- clang/test/Contracts/contract-in-declarator-group.cpp : *
- clang/test/Contracts/contract-on-function-typedef.cpp : *
- clang/test/Contracts/contract-on-non-function.cpp : *
- clang/test/Parser/contract-inline-methods.cpp : *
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
- clang/test/Contracts/contract-uncommon-declarators.cpp : *
- clang/test/Contracts/contract-parse-recovery.cpp : *
- clang/test/Contracts/c-cc1-fcontracts-identifiers.c : *
- clang/test/Contracts/contract-assert-objc-contexts.mm : *
- clang/test/Contracts/code-completion-contract-predicates.cpp : *
- clang/test/Contracts/code-completion-contract-unterminated.cpp : *
