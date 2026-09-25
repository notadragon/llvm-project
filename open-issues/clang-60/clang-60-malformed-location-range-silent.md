# CLANG-60: A malformed P3595 `location` line range is silently coerced

**Kind:** defect (accepts-invalid)
**Status:** Open -- found 2026-09-25 (review round #12; ruled on in
`p3850impl/DECISIONS.md` C2)
**Affects:** P3595 configuration files (`-fcontract-configuration-file=`)
whose `match.location` carries a malformed line range
**Workaround:** write the range correctly
**GCC:** correct -- reports "malformed line range '...' in 'location'"
against the JSON source for each one and skips the entry

## Symptom

[`malformed-location-range.cpp`](malformed-location-range.cpp) with
[`malformed-location-range.json`](malformed-location-range.json)
(`err.cpp:10x`, `err.cpp:1-2z`, `err.cpp:5-`) compiles with no diagnostic
and exit 0.  The entries are kept with coerced ranges: `10x` becomes line 0
(matches nothing), `1-2z` the empty range 1-0, and `5-` line 5 (matches a
line the user never wrote a range for).

## Ruling

Clang must diagnose a malformed range as GCC does (user decision,
2026-09-25, `p3850impl/DECISIONS.md` C2: make both behave like GCC).

## Cause

`parseLocationString` (`clang/lib/Basic/ContractOptions.cpp`) splits the text
after the last `:` on `,` and `-` and ignores the result of
`StringRef::getAsInteger`, leaving the failed value at 0; an empty upper
bound is taken as "same as the start".  It returns nothing, so its caller in
the `match` loop cannot report or skip the entry.  It needs to reject
trailing junk, an empty bound and a non-numeric bound, report through the
same diagnostics path as the wrong-type errors, and `continue` past the
entry.

## Watch test

`clang/test/Contracts/OpenBugs/malformed-location-range.cpp` (XFAIL, expecting
GCC's three diagnostics), mirrored in the GCC fork as an expected pass.
`clang/test/Contracts/p3595-config-location-error.cpp` pins today's silent
acceptance (plain `-fsyntax-only`, no diagnostics expected) and needs its
expectation flipped when this is fixed.
