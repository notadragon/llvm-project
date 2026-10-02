# CLANG-626: a statement expression's variable in a deduced-return lambda's postcondition crashes code generation

**Status:** Open, this branch (contracts are not in upstream Clang, so there
is nothing to file).
**Kind:** defect.
**Affects:** measured 2026-10-01 on the branch install.
**Watch test:** `clang/test/Contracts/OpenBugs/stmt-expr-local-lambda-deduced-post.cpp`.

## What is wrong

    void f() {
      auto l = [](int x) post(r: ({ int z = r; z > 0; })) { return x; };
      l(1);
    }

    clang -cc1 -std=c++26 -fcontracts -emit-llvm-only t.cpp
    UNREACHABLE executed at clang/lib/CodeGen/CodeGenFunction.cpp:272!
    (undeduced type in IR-generation)

A variable declared in a GNU statement expression in the postcondition of
a lambda whose return type is deduced, initialized from the result name,
keeps the result's undeduced `auto` type into code generation.  With an
explicit return type (`-> int`), or a statement expression that declares
nothing (`({ r > 0; })`), it compiles, as does a declaration in a
precondition (`clang/test/Contracts/stmt-expr-local-lambda-pre.cpp`).
`-fsyntax-only` does not reach it.

The result name's type is presumably deduced on the result binding but not
propagated to what the statement expression's declaration was built from,
which was formed while the return type was still undeduced.  Not yet
located in the source.

## Elsewhere

GCC ICEs on the same program, and on the precondition case Clang compiles,
in its gimplifier (stock GCC too; GCC-632 in the GCC fork).  The EDG front
end rejects a statement expression in a lambda's predicate today (EDG-4 in
the EDG fork).

## Found by

Cross-checking the EDG fork's work on statement expressions in a lambda's
contract predicate against our GCC and Clang, 2026-10-01.
