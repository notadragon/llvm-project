# CLANG-615: importing a module segfaults deserializing a contract specifier whose owning function is mid-read

**Status:** Open, this branch only (contracts are not in upstream Clang, so
there is nothing to file).
**Component:** Serialization (AST reader) x contracts
**Found in:** building `mpusz/mp-units` as C++20 modules against this branch
(`bin/mp-units/build.py clang`, notadragon repository), 2026-09-29.
**Affects:** measured 2026-09-30 on the branch install at `31e1aef06202`.
**Status:** fixed here by `cf4af4ffd64c`; verified 2026-09-30 with the branch
install at `58e651a5964d`, where both commands below succeed.  Kept as the
input to CLANG-616, the self-contained regression test.

## Reproducer

Needs an unmodified `mpusz/mp-units` checkout for headers (measured at
`30d38fd9`, 2026-09-21).  [`provider.cppm`](provider.cppm) is mp-units' own
`src/core/mp-units-core.cpp`; [`consumer.cpp`](consumer.cpp) reduces its
`src/systems/mp-units-systems.cpp` to one declaration.

    clang++ -std=c++26 -fcontracts -stdlib=libc++ -I "$SRC/src/core/include" \
      --precompile provider.cppm -o core.pcm
    clang++ -std=c++26 -fcontracts -stdlib=libc++ \
      -I "$SRC/src/systems/include" -I "$SRC/src/core/include" \
      -fmodule-file=mp_units.core=core.pcm -c consumer.cpp -o consumer.o

The second command segfaults:

    #5 clang::ContractSpecifierDecl::IsPostconditionPred(clang::ContractStmt const*)
    #6 clang::ContractSpecifierDecl::result_names() const
    #7 clang::ContractSpecifierDecl::setOwningFunction(clang::DeclContext*)
    #8 clang::ASTDeclReader::VisitFunctionDecl(clang::FunctionDecl*)
    ...
    #15 clang::ASTDeclReader::VisitContractSpecifierDecl(clang::ContractSpecifierDecl*)

## Mechanism (read from the source)

`ASTDeclReader::VisitContractSpecifierDecl` calls `VisitDecl` first, which
reads the specifier's DeclContext, and only then reads its contract
statements and calls `setContracts`.  Until then the trailing
`ContractStmt *` slots hold the null placeholders `CreateDeserialized` put
there.  If reading the DeclContext loads a function whose own record names
this same specifier -- `VisitFunctionDecl` does `readDeclAs<
ContractSpecifierDecl> ()` and then `setOwningFunction (FD)` -- the reader
hands back the specifier that is still being read, and `setOwningFunction`
walks `result_names ()` and `contracts ()` over the nulls.

So some specifier is reachable from two functions (or its DeclContext is not
the function that owns it) and deserialization starts from the other end.
The stack shows two distinct `VisitFunctionDecl`s under a
`VisitFunctionTemplateDecl`, and the consumer's `symbol_text{"a"}` uses
class template argument deduction; a deduction guide synthesized from a
contracted constructor is the first suspect, but four hand-built modules of
that shape (implicit and explicit guides, consteval constructors, the
`N + 1` array parameter) do not reproduce it.

## What the reduction shows

See [`clang-615-bisection-log.md`](clang-615-bisection-log.md).  It needs
the whole `mp_units.core` module plus a second module that constructs a
`symbol_text`; a module with only `symbol_text.h` does not crash, and a
consumer that names an unrelated export (`one`) compiles clean.  The second
ingredient in the core module was not isolated.  A self-contained reduction
(cvise over the preprocessed module interface) is CLANG-616.
