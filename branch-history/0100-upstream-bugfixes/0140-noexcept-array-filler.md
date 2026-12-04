---
id: 0140-noexcept-array-filler
subject: '[clang][Sema] Account for the array filler in noexcept of an initializer list'
depends: []
regenerates: []
fixes: [clang-664]
---

## Rationale
The noexcept operator ignored the elements an initializer list leaves to
its array filler: for `struct A { S s[2]; }` with a potentially-throwing
`S::S()`, `noexcept(A{})` was true ([except.spec]/6.2 makes it false).
`Sema::canThrow` treated `InitListExpr` like any expression its children
decide, and the filler is not among `InitListExpr::children()`; it now has
a case of its own that merges the filler's answer with the children's.
GCC is wrong the same way.

## Compile gap
None: builds on upstream alone.

## Contents
- clang/lib/Sema/SemaExceptionSpec.cpp : /InitListExpr/
- clang/test/SemaCXX/noexcept-array-filler.cpp : *
