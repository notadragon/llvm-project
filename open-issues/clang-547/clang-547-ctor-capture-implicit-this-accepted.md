# CLANG-547: Implicit `this` in a constructor's postcondition capture initializer is accepted

**Kind:** defect (accepts-invalid)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, g-b-6)
**Affects:** `-fcontracts-p3098`; a postcondition capture initializer of a
constructor that names a non-static member without `this->`
**Workaround:** n/a (fails only to diagnose)
**GCC:** correct -- diagnoses it, and accepts the valid destructor
counterpart

## Symptom

D3098R3 [expr.prim.id.general] makes the implicit `(*this).m`
transformation ill-formed in "the predicate of a precondition assertion, or
the initializer of a postcondition capture of a constructor".
[`cdtor-capture-implicit-this.cpp`](cdtor-capture-implicit-this.cpp):
`A1 () post [c = v] (c == 0)` is accepted; the matching precondition
`A0 () pre (v == 0)` is rejected ("cannot access non-static member 'v' in the
precondition of a constructor because no object is within its lifetime
there").  `~A2 () post [c = v] (c == 0)` is correctly accepted.

## Cause

The constructor-precondition check in the implicit member access path
(`clang/lib/Sema/SemaContract.cpp` / the implicit-this handling it hooks in
`SemaExpr.cpp`) tests for a precondition of a constructor and does not treat
a postcondition capture initializer, which also runs at entry, the same way.

## Watch test

`clang/test/Contracts/OpenBugs/ctor-capture-implicit-this.cpp` (XFAIL);
the destructor half is pinned by the regular test
`clang/test/Contracts/dtor-capture-implicit-this.cpp`.  Both are mirrored in
the GCC fork (`cdtor-capture-implicit-this-ctor.C`, `-dtor.C`).
