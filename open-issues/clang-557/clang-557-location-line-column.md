# CLANG-557: `"location": "file:line:column"` silently never matches

**Kind:** defect (wrong code: the configured semantic is not applied)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, g-d-3)
**Affects:** P3595 `location` match criteria (and `caller.location`) in the
`"filename: line: column"` form the paper's schema lists
**Workaround:** drop the column (`"file:line"` or a line range)
**GCC:** has the same defect (GCC-556 in that fork)

## Symptom

[`location-line-column.cpp`](location-line-column.cpp) with
`{"match": {"location": "location-line-column.cpp:9:15"}, "output":
{"semantic": "ignore"}}`, where line 9 column 15 is f's `pre`: the
precondition is still enforced (134), with no diagnostic.  The string is read
as the file `location-line-column.cpp:9` with line 15.  With
`"location-line-column.cpp:9"` the entry matches and the program exits 0.

## Cause

`parseLocationString` (`clang/lib/Basic/ContractOptions.cpp`) splits at the
last `:` (`rfind(':')`) and treats everything before it as the file name.

Fix direction: recognise `file:line:column` (match on the line, or on line
and column; both compilers report a precondition at the column of `pre`), or
diagnose the form as unsupported and skip the entry (see CLANG-556).  Take
care with file names that contain `:` (drive letters).  A malformed line
range is a different shape (CLANG-60).

## Watch test

`clang/test/Contracts/OpenBugs/location-line-column.cpp` (XFAIL, with its
`.json`; it expects the entry to match, so a diagnose-and-skip fix needs the
test changed), mirrored in the GCC fork by
`g++.dg/contracts/cpp26/open-bug-location-line-column.C`, which fails the same
way (`dg-do run`, `dg-xfail-run-if`).
