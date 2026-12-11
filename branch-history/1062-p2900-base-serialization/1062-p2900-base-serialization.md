---
id: 1062-p2900-base-serialization
subject: '[clang][contracts][P2900] serialize contracts for modules and PCH'
depends: []
regenerates: []
fixes: []
coauthors: ['Eric Fiselier <eric@efcs.ca>']
---

## Rationale
Reading and writing contracts in a PCH or a module: the four new record
kinds, and the `FunctionDecl` bit that says a function has contracts.

Mechanically routine -- a `Visit` method per node on each side -- and the
three places it is not are the places to read:

**`ContractSpecifierDecl` writes its contract count *before* `VisitDecl`.**
It is a trailing-object node, so `ReadDeclRecord` needs the count to size
the allocation before the declaration exists, which is earlier than the
fields `VisitDecl` writes.  Written in the natural order the reader takes
`NumContracts` from whatever field happens to sit at that offset, and the
record layout silently desynchronises from there.  The comment in the
writer says so; the ordering is load-bearing.

**`ContractResultBindingDecl` is serialized through `VisitValueDecl`, not
`VisitNamedDecl`.**  It is a `ValueDecl`, and going through the narrower
base drops its type -- which survives the round trip as a null and then
crashes template instantiation of the postcondition after a module import,
a long way from the writer that caused it.

**`DeclaratorDecl`'s `hasExtInfo()` bit moves into a `BitsPacker`.**  That
is upstream's format, not ours; it is here because the contract bit added
to `FunctionDecl` pushed the neighbouring fields past where the unpacked
form was still convenient.

The contract state Sema puts on a lambda's captures (a `FieldDecl`
constified capture, a `LambdaCapture` made across a contract) is
serialized by `1085-p2900-base-lambdas`, with the rest of that state.

**Contracts are part of a definition's ODR hash.**  `ODRHash` hashes each
contract's kind and predicate, and the ODR diagnostic names "function
contract specifiers" as the first difference, so two modules that define an
inline function with different contracts no longer merge silently
(`odr-hash-contracts.cpp`).

**The same header's contracts are the same contracts.**  A predicate
containing a lambda-expression, written again on a redeclaration, is never
the same predicate ([dcl.contract.func]: each lambda-expression has its own
closure type), and declarations merged from different module files are
compared as in one translation unit, wherever both are visible.  But one
textual header's declaration, included in the global module fragments of
two module units, in two header units, or in a module's global module
fragment and in a translation unit that imports the module, is one token
sequence and satisfies the one-definition rule: such declarations -- one of
them read from a module file, from different owning modules, with each
assertion at the same place in the same file -- are accepted
(`module-gmf-header-lambda-predicate*.cpp`).  Nor do predicates differ only
because a name refers to each translation unit's own constant where
[basic.def.odr] allows that: a non-volatile const object with internal or
no linkage, not odr-used, of the same literal type and value (a constexpr
constant from an unnamed namespace in a header both module files include).
Any other entity with internal linkage still makes them differ
(`module-predicate-internal-constant.cpp`).  The comparison,
`isSamePredicateUpToInternalConstants`, sits with
`CheckEquivalentContractSequence` in `1060-p2900-base-sema-core`.

The round-trip tests are the real coverage for all of it -- everything here
is invisible until something is written out and read back: the
`clang/test/Contracts/pch-*.cpp` and `module-*.cpp` tests write contracts
through a PCH or a module and check what comes back.

## Compile gap
Needs `1020-p2900-base-ast` for every node it serializes and
`1060-p2900-base-sema-core` for the contract-specifier attachment that
gives a `FunctionDecl` something to write.  Both precede it.

None outward.  Nothing later in the series calls into this commit; later
papers add fields to the nodes and those fields are serialized by the
commit that adds them.

**Behaviour trap:** omitting this commit does not break a build and does
not break a non-modular compile.  It breaks exactly one thing -- a contract
that crosses a module or PCH boundary -- and the failure is a null
dereference at the read, not a diagnostic.  A test suite without a
`.cppm` in it reports nothing.

## Contents
- clang/include/clang/Serialization/ASTBitCodes.h : /^  \/\/\/ A ContractStmt record\.$/, /^  \/\/\/ A ContractResultBindingDecl record\.$/, /^  \/\/\/ A ContractSpecifierDecl record\.$/
- clang/include/clang/Basic/DiagnosticASTKinds.td : #3, #4
- clang/lib/AST/ODRDiagsEmitter.cpp : *
- clang/lib/AST/ODRHash.cpp : #0, #1, #2:0, #2:2
- clang/lib/Serialization/ASTCommon.cpp : /^  case Decl::ContractSpecifier:$/, /^  case Decl::ContractResultBinding:$/
- clang/lib/Serialization/ASTReaderDecl.cpp : #2, #3, #4, /^  void VisitContractResultBindingDecl\(ContractResultBindingDecl \*RND\);$/, /^void ASTDeclReader::VisitContractResultBindingDecl\($/, /^  case DECL_CONTRACT_RESULT_BINDING:$/, /^  case DECL_CONTRACT_SPECIFIER:$/
- clang/lib/Serialization/ASTReaderStmt.cpp : #0, /^void ASTStmtReader::VisitContractStmt\(ContractStmt \*S\) \{$/, /^  \/\/ The recorded predicate text and presumed location\.$/, /^    case STMT_CXX_CONTRACT: \{$/, /^      Shape\.NumAttrs = Record\[ASTStmtReader::NumStmtFields \+ 1\];$/, /^      break;$/
- clang/lib/Serialization/ASTWriterDecl.cpp : #1, #2, #3, /^    void VisitContractResultBindingDecl\(ContractResultBindingDecl \*D\);$/, /^void ASTDeclWriter::VisitContractResultBindingDecl\($/
- clang/test/Contracts/odr-hash-contracts.cpp : *
- clang/test/Contracts/module-contracts-enabled-mismatch.cpp : *
- clang/test/Contracts/header-unit-lambda-predicate-renamed.cpp : *
- clang/test/Contracts/module-partition-lambda-predicate.cpp : *
- clang/test/Contracts/module-gmf-header-lambda-predicate.cpp : *
- clang/test/Contracts/module-contract-lambda-exposure.cpp : *
- clang/test/Contracts/module-contract-lambda-not-exposure.cpp : *

- clang/lib/Sema/SemaContract.cpp : @CheckMergedFunctionContracts
- clang/lib/Sema/SemaModule.cpp : *
- clang/lib/Serialization/ASTReader.cpp : *
- clang/include/clang/Serialization/ASTReader.h : *
- clang/lib/Serialization/ASTWriterStmt.cpp : /^void ASTStmtWriter::VisitContractStmt\(ContractStmt \*S\) \{$/, /^  Record\.push_back\(S\->getAttrs\(\)\.size\(\)\);$/, /^  \/\/ The predicate's text and the assertion's presumed location, which the$/
- clang/test/Contracts/module-gmf-header-lambda-predicate-declarations.cpp : *
- clang/test/Contracts/module-partitions-first-declaration-mismatch.cpp : *
- clang/test/Contracts/module-predicate-internal-constant.cpp : *
