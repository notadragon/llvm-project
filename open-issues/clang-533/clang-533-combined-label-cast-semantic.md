# CLANG-533: A combined label rejects `compute_semantic` results that `semantic_computation_label` admits

**Kind:** defect (rejects-valid)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-d-7)
**Affects:** `-fcontracts-p3400`; `a | b` where a label's `compute_semantic`
returns a type that converts to `evaluation_semantic` only by a cast (`int`,
or a class with an `explicit operator evaluation_semantic`)
**Workaround:** return `evaluation_semantic` from `compute_semantic`
**GCC:** has the same defect (libstdc++ `std/contracts`)

## Symptom

[`combined_label_int_semantic.cpp`](combined_label_int_semantic.cpp), `-fcontracts -fcontracts-p3400 -fsyntax-only`:
`static_assert(semantic_computation_label<int_sem_t>)` passes, and then

```
contracts:537: error: assigning to 'contracts::evaluation_semantic' from incompatible type 'int'
```

for `int_sem | labels::review` (and the same for the explicit-conversion
type).

## Cause

`__combined_label::compute_semantic` in `libcxx/include/contracts` does
`__s = _M_lhs.compute_semantic(__s)` (and the same for `_M_rhs`), an implicit
conversion.  The concept checks
`evaluation_semantic(__t.compute_semantic(__s))`, a functional cast.  Fix:
`__s = contracts::evaluation_semantic(_M_lhs.compute_semantic(__s));` on both
sides.

## Watch test

`clang/test/Contracts/OpenBugs/combined-label-cast-semantic.cpp` (XFAIL),
mirrored in the GCC fork.
