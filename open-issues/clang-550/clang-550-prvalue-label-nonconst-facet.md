# CLANG-550: A prvalue label's non-const member functions are honoured as facets

**Kind:** defect (wrong code)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, g-b-11)
**Affects:** `-fcontracts-p3400`; a label written as a prvalue
(`pre<L{}>`) whose `compute_comment` / `compute_message` /
`handle_contract_violation` (and presumably the other facets) are non-const,
non-static members
**Workaround:** use a named constexpr label object, or make the members const
**GCC:** has the same defect

## Symptom

[`prvalue-label-nonconst-facet.cpp`](prvalue-label-nonconst-facet.cpp), at
`-fcontract-evaluation-semantic=observe`: `L` has a non-const
`handle_contract_violation` and a non-const `compute_comment`, and
`!local_violation_label<L>` and `!compute_comment_label<L>` both hold.  The
lvalue label `pre<lv>` gets the near-miss warnings and is ignored
(`global handler, comment=[x > 0]`).  The prvalue label `pre<L{}>` gets no
warning, runs the non-const local handler, and then reports to the global
handler with the facet's comment: `local (non-const) handler`,
`global handler, comment=[nonconst]`.

## Cause

The facet detection in `clang/lib/Sema/SemaContract.cpp`
(`callLabelStringMethod`, the local-handler / query detection in
`applyLabelFacets`, and `warnNearMissFacet`) builds member calls on the label
expression itself, which for `L{}` is a non-const prvalue, so non-const
members are viable.  Facets should be probed (and called) on a const lvalue
of the label type, as the concepts do.

## Watch test

`clang/test/Contracts/OpenBugs/prvalue-label-nonconst-facet.cpp` (XFAIL),
mirrored in the GCC fork.
