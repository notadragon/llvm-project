# CLANG-545: A private facet is honoured when the contract is written inside a friend

**Kind:** defect (wrong code)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, g-a-15)
**Affects:** `-fcontracts-p3400`; a label with a private facet member that
befriends a class or function, used on a contract written inside that
friend
**Workaround:** do not befriend code that uses the label, or make the facet
public if it is meant to be one
**GCC:** has the same defect

## Symptom

[`facet-access-from-friend.cpp`](facet-access-from-friend.cpp):
`compute_semantic` is private and returns `enforce`;
`static_assert (!labels::semantic_computation_label<L>)` passes.  Under
`observe`, the contract on `User::f` (User is a friend of the label) aborts
-- the facet was applied -- while the same label on namespace-scope `g`
observes and returns.  D3400R5 defines facet participation by the library
concept, whose access is that of namespace `std::contracts::labels`, so the
label must behave the same in both places.

## Cause

`dropInaccessibleFacetCandidates` (`clang/lib/Sema/SemaContract.cpp`) uses
`Sema::IsSimplyAccessible`, which judges access from the current context --
the contract's.  Judge it from a context that is neither a member nor a
friend of the label (for example, the translation unit, or
`std::contracts::labels`) so the result matches the concept.

## Watch test

`clang/test/Contracts/OpenBugs/facet-access-from-friend.cpp` (XFAIL),
mirrored in the GCC fork.
