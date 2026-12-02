# CLANG-963: P3098 captures of a later-defaulted union assignment are not bound in constant evaluation

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, `contracts-p3850-working` at `20f1b5e4f01a` (the
install, release build with assertions): the satisfied postcondition
(`r.i == old`) is reported as failed ("contract failed during execution of
constexpr function"), so `ok` is not a constant.
**Watch test:** `clang/test/Contracts/OpenBugs/p3098-union-defaulted-assign-capture-constexpr.cpp`
**Found by:** M2d-Clang (CLANG-930's fix), left as a gap
**Band:** `4000-p3098`

## Symptom

```c++
union V {
  int i; float f;
  constexpr V(int i) : i(i) {}
  constexpr V &operator=(const V &o) post [old = o.i] (r : r.i == old + 1);
};
constexpr V &V::operator=(const V &) = default;
constexpr int g(int v) { V a(1), b(v); a = b; return a.i; }
constexpr int bad = g(2);
```

CLANG-930 made constant evaluation call a union's copy assignment
defaulted on a later declaration when it has contracts, copying the object
representation between the preconditions and the postconditions.  The tree
evaluator's union-copy path does not bind the P3098 postcondition captures
before the postconditions are evaluated, so a postcondition naming one is
not evaluated as written.

## Expected

The captures are initialized at entry, as for any call
([dcl.contract.func] with P3098), and the postcondition sees them: `bad`
is not a constant (a contract violation), and the same assignment with
`r.i == old` is.
