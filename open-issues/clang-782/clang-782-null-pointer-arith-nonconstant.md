# CLANG-782: explicit pointer arithmetic beyond `*(p + c)`

**Status:** Open here (branch-only: the checks are a P3850 extension); the
expected behaviour is DECISIONS.md E103 (a)
**Kind:** defect
**Upstream:** `--` (the checks are ours)
**Measured:** this branch's install of 2026-10-15 (`4d44363fadf3`) and
gnu_gcc's install of `b8315f1159b`, under the whole null group
**Watch test:** `clang/test/Contracts/OpenBugs/p3100-null-pointer-arith-chain.cpp`

## Symptom

With `p` null:

* `*(p + i)` with a non-constant `i == 1` (a read, a store, and every
  other form of CLANG-778's test) is reported by Clang at -O2 only: the
  check is made on `p + i`, which the optimizer folds into a check of `p`
  (an inbounds pointer is null only if its base is).  gnu_gcc never
  reports it (it checks `p + i`).
* Chains with constants, `*(p + 1 + 2)` and `(p + 1)[0]`, are checked by
  Clang on `p + 1` and not reported; gnu_gcc folds them into an access at a
  constant offset from `p` and reports them.  `(p + 1)[i]` is reported by
  neither.

DECISIONS.md E99 (a) covers `*(p + c)` with a constant `c` only
(CLANG-778).

## Expected

DECISIONS.md E103.
