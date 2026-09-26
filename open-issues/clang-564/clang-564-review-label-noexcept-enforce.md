# CLANG-564: `labels::review` passes `noexcept_enforce` through, so a review-labelled assertion still terminates

**Kind:** defect
**Status:** Open -- found 2026-09-25 (review round #12, fan-out g-e-8)
**Affects:** `-fcontracts-p3400 -fcontracts-p4298`; an assertion labelled
`std::contracts::labels::review` whose incoming semantic is `noexcept_enforce`
**Workaround:** a user label that also maps `noexcept_enforce`
**GCC:** has the same defect (libstdc++'s `review_t` is identical)

## Symptom

[`review-noexcept-enforce.cpp`](review-noexcept-enforce.cpp): at
`-fcontract-evaluation-semantic=enforce` the handler sees `sem=2
terminating=0` and the program continues; at `=noexcept_enforce` it sees
`sem=7 terminating=1` and the program aborts.  P3400R4 describes `review` as
mapping terminating semantics to observe, and
`contract_violation::is_terminating()` counts `noexcept_enforce` as
terminating.

## Cause

`libcxx/include/contracts`, `labels::review_t::compute_semantic`, maps only
`enforce` and `quick_enforce` to `observe`.  It should map `noexcept_enforce`
too -- to `noexcept_observe` (keeping the nothrow property) or to `observe`
as the paper's wording literally says -- ideally through one "is
terminating" helper.

## Watch test

`clang/test/Contracts/OpenBugs/review-noexcept-enforce.cpp` (XFAIL),
mirrored in the GCC fork.
