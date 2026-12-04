# CLANG-970: the bytecode interpreter does not end a base subobject's lifetime when the object is destroyed

**Kind:** defect (accepts-invalid under `-fexperimental-new-constant-interpreter`)
**Status:** Open
**Component:** clang / AST (`clang/lib/AST/ByteCode`)
**Upstream Link:** None found (searched 2026-12-04: GitHub issue search on
llvm/llvm-project for "experimental-new-constant-interpreter base destroyed
lifetime")
**Affects:** measured 2026-12-04 -- trunk `90d1fabfcc3f` (the stock
nightly) and this branch; the default (tree) evaluator is right
**Found by:** M6b (porting EricWF's `constexpr-structors-and-lambdas.cpp`):
a destructor postcondition that reads a member of a base class

## What is wrong

[`clang-970-bytecode-base-lifetime-after-destruction.cpp`](clang-970-bytecode-base-lifetime-after-destruction.cpp):

    struct B { int b = 1; };
    struct D : B { int m = 2; constexpr ~D() {} };
    union U { D d; char c; constexpr U() : d() {} constexpr ~U() {} };
    constexpr int base_read() { U u; u.d.~D(); return u.d.b; }
    constexpr int member_read() { U u; u.d.~D(); return u.d.m; }
    constexpr int x = base_read();
    constexpr int y = member_read();

Both reads are of an object outside its lifetime, so neither initializer is
a constant expression.  The default evaluator rejects both; the interpreter
rejects only `y`.  `MarkDestroyed` (and `EndLifetime`, `PseudoDtor`) end the
lifetime through `setLifeStateRecurse`, which recurses into fields but not
into base subobjects, and a base whose destructor is trivial is never
destroyed on its own.

## Effect on this branch

A destructor postcondition is evaluated after the members and bases are
destroyed ([expr.call]), so one that reads a base member reads an object
outside its lifetime -- a contract violation during constant evaluation.
The interpreter misses it (`~D() post(this->b == 1)`), so the two
evaluators disagree there.  `constexpr-structor-lambda-contracts.cpp` runs
that case with the tree evaluator only; the watch test is
`clang/test/Contracts/OpenBugs/bytecode-base-lifetime-after-destruction.cpp`.
