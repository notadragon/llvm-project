# CLANG-535: The contract-integrated `assert` accepts a comma expression

**Kind:** defect (accepts-invalid, low)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-d-9)
**Affects:** `-fcontracts-p3290` with `__STDC_WANT_ASSERT_USES_CONTRACTS__`;
`assert(a, b)`
**Workaround:** none needed (do not write it)
**GCC:** has the same defect (libstdc++ `bits/assert_contract.h`)

## Symptom

[`cassert_comma.cpp`](cassert_comma.cpp), `-fcontracts -fcontracts-p3290 -fsyntax-only`:
`assert(a, b);` is accepted -- by Clang with only "left operand of comma
operator has no effect", by GCC silently.  Without `-fcontracts-p3290` both
reject it (the C library's one-parameter macro).  [assertions.assert] p3:
if `__VA_ARGS__` is not an assignment-expression, the program is
ill-formed.

## Cause

`libcxx/include/__cassert/assert_contract.h` expands to `((__VA_ARGS__) ? (void)0 : ...)`, which accepts a top-level comma.  Fix: add an
unevaluated single-argument check, for example
`(void)sizeof(__assert_one_arg(__VA_ARGS__))` with a one-parameter function
template, keeping the contextual conversion to `bool` as it is.

## Watch test

`clang/test/Contracts/OpenBugs/cassert-comma-expression.cpp` (XFAIL),
mirrored in the GCC fork.
