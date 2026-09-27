# CLANG-505: A `using contract_control namespace` directive leaks into qualified lookup

**Kind:** defect (rejects valid / accepts invalid)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-b-9)
**Affects:** `-fcontracts-p3400` (so `-fcontracts-p3850`); any qualified name
looked up in a namespace that has, or transitively nominates, a
`using contract_control namespace X;` directive.  libc++'s `<contracts>` puts
one for `std::contracts::labels` in the global namespace, so every `::name`
that matches a label name (`empty_label`, ...) also finds the label.
**Workaround:** avoid `::`-qualifying names that clash with the labels
**GCC:** correct

## Symptom

[`contract-control-directive-qualified-lookup.cpp`](contract-control-directive-qualified-lookup.cpp),
with libc++ `<contracts>`:

```
namespace A { int empty_label = 1; }
using namespace A;
int z = ::empty_label;   // Clang: error: reference to 'empty_label' is ambiguous
namespace N { using contract_control namespace A; }
int w = N::empty_label;  // Clang: accepted
GCC:  z accepted; w: error: 'empty_label' is not a member of 'N'
```

P3400: the names a contract_control directive nominates are found only
within assertion-control expressions.  Typo correction also offers a
nominated name ("did you mean '::N2::hidden'").

## Cause

`clang/lib/Sema/SemaLookup.cpp`: the `isContractControl()` filter is applied
in `UnqualUsingDirectiveSet` (unqualified lookup) and in the typo-correction
walk, but `LookupQualifiedNameInUsingDirectives` (reached from
`Sema::LookupQualifiedName`) iterates `using_directives()` of the namespace
and of every nominated namespace without it.

Fix direction: skip contract_control directives outside assertion-control
expressions in `LookupQualifiedNameInUsingDirectives` -- better, filter in
one place every lookup's directive iteration shares.

## Watch test

`clang/test/Contracts/OpenBugs/contract-control-qualified-lookup.cpp` (XFAIL),
mirrored in the GCC fork by the expected pass
`g++.dg/contracts/cpp26/open-bug-contract-control-qualified-lookup.C`.

## Ruling and the in-label half

DECISIONS.md I7 (2026-09-25): qualified lookup honours `using
contract_control namespace` directives only within an assertion-control
scope.  So the fix must not simply drop the directives from qualified
lookup: inside a label (`pre<lib::l>`, `contract_assert<lib::l>`) they still
apply.  [`control-using-qualified-in-label.cpp`](control-using-qualified-in-label.cpp)
shows both halves (found again in review round #12 as g-c-15, and folded in
here rather than given its own ID).  The expected pass
`clang/test/Contracts/contract-control-using-qualified-in-label.cpp`
pins the in-label half so the fix does not overshoot.

## Held

A fix is written (skip contract_control directives in
`LookupQualifiedNameInUsingDirectives` outside assertion-control
expressions) and held back: it changes the typo-correction note expected by
`clang/test/Contracts/p3400-control-scope.cpp` from `'::value' declared
here` to `'my_labels::value' declared here`, and the old expectation encodes
this defect.  DECISIONS.md K6.
