# CLANG-548: A dynamic selector returning `ignore` still runs the postcondition capture initializers

**Kind:** defect (wrong code)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, g-b-9)
**Affects:** `-fcontracts-p3098` with a P3595 `output.dynamic` selector; a
postcondition with a capture whose selector returns `ignore` (or `assume`)
at run time
**Workaround:** none under dynamic selection
**GCC:** correct (`p3098-dynamic-capture.C`)

## Symptom

[`dyn-ignore-capture.cpp`](dyn-ignore-capture.cpp) with
[`dyn-ignore.json`](dyn-ignore.json), selector `sel` returning `ignore`,
`post [g = G ()] (false)`: prints `inits=1 dtors=1`, expected
`inits=0 dtors=0` ("The execution of A using the ignore semantic consists of
a single evaluation that has no effect", D3098R3 [basic.contract.eval]).
Static `-fcontract-evaluation-semantic=ignore` gives 0.

## Cause

The P3098 capture emission in `clang/lib/CodeGen/CGContracts.cpp` emits the
capture initializers whenever the postcondition may be checked, which a
dynamically selected contract always may; the selector is called only when
the predicate is evaluated.  Select the semantic once at the capture point,
skip the initializers for ignore/assume, and reuse that selection for the
predicate.  CLANG-101 lists "dynamic x captures" as a missing test; this is
the defect that test would have found.

## Watch test

`clang/test/Contracts/OpenBugs/dynamic-ignore-capture.cpp` with
`dynamic-ignore-capture.json` (XFAIL), mirrored in the GCC fork.
