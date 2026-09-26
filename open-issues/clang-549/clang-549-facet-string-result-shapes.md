# CLANG-549: compute_comment / compute_message results that are not a whole string literal are ignored

**Kind:** defect (wrong code)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, g-b-10)
**Affects:** `-fcontracts-p3400`; a label whose `compute_comment` or
`compute_message` returns a constant pointer into the middle of a string, a
`static constexpr` array not initialized from a string literal, a class type
convertible to `const char*`, or `""`
**Workaround:** return the address of a non-empty whole string literal
**GCC:** ignores the offset and convertible shapes too (rejecting `m + 1`
outright), but applies the braced-array and `""` shapes

## Symptom

[`facet-string-shapes.cpp`](facet-string-shapes.cpp), with
`-fcontracts-p3099 -fcontract-evaluation-semantic=observe`: every shape
except the whole-literal control leaves the original comment and message in
place:

| shape | expected | Clang |
|---|---|---|
| (a) `return c ? c + 1 : c;` | `comment=[ > 0] message=[msg]` | `comment=[x > 0] message=[xmsg]` |
| (b) static braced `char[]` | `braced` | `comment=[x > 0] message=[m]` |
| (c) class convertible to `const char*` | `conv` | `comment=[x > 0] message=[m]` |
| (e) `return "";` | empty | `comment=[x > 0] message=[m]` |

(e) matters: a redacting facet leaks the text it was written to hide.
[`facet-message-offset.cpp`](facet-message-offset.cpp): `return m + 1;` is
likewise ignored (GCC rejects it).

## Cause

`callLabelStringMethod` (`clang/lib/Sema/SemaContract.cpp`) calls the facet
without converting the result to `const char*`, so a class-type result is not
an lvalue and is dropped; it accepts only an lvalue whose base is a
`StringLiteral`, and returns that literal's whole string, ignoring the
lvalue offset.  The facet steps in `applyLabelFacets` (steps 7 and 8) then
use `if (!Result.empty ())`, so an empty result reads as "no facet".  The
result should be converted to `const char*`, the string read through the
evaluated pointer (any base, offset included), and failure distinguished from
an empty string.

## Watch test

`clang/test/Contracts/OpenBugs/facet-string-offset.cpp`,
`facet-string-convertible.cpp`, `facet-string-braced.cpp` and
`facet-string-empty.cpp` (XFAIL, one per shape), mirrored in the GCC fork.
