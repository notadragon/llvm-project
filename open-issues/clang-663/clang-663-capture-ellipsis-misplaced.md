# CLANG-663: a P3098 capture with its ellipsis on the wrong side is accepted

**Kind:** defect.  **Found:** 2026-10-09, M17-Clang, writing CLANG-662's
mirror of GCC-680 (notadragon_wg21 `DECISIONS.md` E49 (a)).

D3098R3's grammar ([dcl.contract.capture]) follows the lambda's: a simple
capture is `identifier ...opt` and an init-capture is
`...opt identifier initializer`.  Clang accepts the ellipsis on the other
side of either, where a lambda rejects both ("ellipsis in pack capture must
appear after/before the name of the capture"):

```c++
template <class... T>
int f(T... xs) post [...xs] (((xs > 0) && ...)) { return 0; }     // accepted as [xs...]
template <class... T>
int g(T... xs) post [y... = xs] (((y > 0) && ...)) { return 0; }  // accepted as [...y = xs]
```

`[...xs...]` is rejected, but only as "expected ']'" at the second
ellipsis.  GCC rejects all three since GCC-680 (`[y... = xs]` only by
generic parse errors); EDG rejects `[...xs]`.

Cause: `ParsePostconditionCaptures` (`ParseContracts.cpp`) takes an ellipsis
before the name or after it as the same pack flag, whatever follows, and
skips the trailing check once a leading ellipsis was seen.

## Watch test

`clang/test/Contracts/OpenBugs/p3098-capture-ellipsis-misplaced.cpp`.
