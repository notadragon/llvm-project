# CLANG-627: a generic lambda with a trailing return type whose precondition names a capture asserts

**Status:** Open, this branch (contracts are not in upstream Clang, so there
is nothing to file).
**Kind:** defect.
**Affects:** measured 2026-10-02 on the branch install.
**Watch test:** `clang/test/Contracts/OpenBugs/generic-lambda-trailing-return-pre-capture.cpp`.

## What is wrong

    int f() {
      int t = 1;
      auto l = [t](auto u) -> int pre(u > t) { return u + t; };
      return l(2);
    }

    clang -cc1 -std=c++26 -fcontracts -emit-llvm-only t.cpp
    Assertion `isa<To>(Val) && "cast<Ty>() argument of incompatible type!"' failed.
    (cast<CapturingScopeInfo>)

Without the trailing return type it compiles
(`clang/test/Contracts/generic-lambda-pre-capture.cpp`), as does a
non-generic lambda with one.  Presumably the precondition is processed,
with a trailing return type, where the innermost function scope is not yet
the lambda's capturing scope.  Not yet located in the source.

## Elsewhere

GCC ICEs on the same program, and without the trailing return type too
(stock GCC; GCC-633 in the GCC fork).  The EDG front end accepts both
(EDG-50 in the EDG fork).

## Found by

The EDG fork's EDG-50, cross-checked against our GCC and Clang, 2026-10-02.
