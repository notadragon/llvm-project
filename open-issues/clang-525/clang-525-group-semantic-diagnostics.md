# CLANG-525: -fcontract-group-evaluation-semantic= diagnostics: an invalid semantic is called an invalid group name, and an empty argument is accepted

**Kind:** defect (low)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-c-15)
**Affects:** `-fcontract-group-evaluation-semantic=` with an unknown semantic,
or with an empty value
**Workaround:** none needed beyond spelling the flag correctly
**GCC:** correct on this half ("invalid semantic 'bogus' in
'-fcontract-group-evaluation-semantic=' argument"; "missing argument to
'-fcontract-group-evaluation-semantic='"); GCC has the group-name-validation
half instead (GCC-509 in that fork)

## Symptom

[`drv-group-semantic-diagnostics.cpp`](drv-group-semantic-diagnostics.cpp):

```
-fcontract-group-evaluation-semantic=foo:bogus   Clang: error: contract group name "bogus" is an invalid value
-fcontract-group-evaluation-semantic=            Clang: accepted silently
```

"bogus" is the semantic, not the group name.

## Cause

- `err_drv_contract_group_name_invalid`
  (`clang/include/clang/Basic/DiagnosticDriverKinds.td`): select 5
  (`"%2" is an invalid value`) is reused for an invalid semantic under the
  "contract group name" prefix.
- `fcontract_group_evaluation_semantic_EQ` (`clang/include/clang/Options/Options.td`)
  is `CommaJoined`, so an empty value produces no values at all and
  `ContractGroupDiagnostic::Empty` is unreachable from the flag.

Fix direction: add a separate "invalid semantic" diagnostic; reject an empty
argument.  (Whether the option should stay CommaJoined is the c-c-14
divergence.)

## Watch test

`clang/test/Contracts/OpenBugs/group-semantic-invalid-semantic.cpp` and
`group-semantic-empty.cpp` (both XFAIL), mirrored in the GCC fork by the
expected passes `g++.dg/contracts/cpp26/open-bug-group-semantic-invalid-semantic.C`
and `open-bug-group-semantic-empty.C`.
