# CLANG-575: `"namespace": ""` in a P3595 configuration is taken as no criterion; it must be an error

**Kind:** defect (accepts invalid configuration)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, g-d-17;
ruled in DECISIONS.md I10)
**Affects:** a contract configuration entry with `"match": {"namespace":
""}` or `"match": {"caller": {"namespace": ""}}`
**Workaround:** do not write an empty namespace criterion
**GCC:** also accepts it, and reads it differently (the global namespace,
with anonymous namespaces folded in; GCC-583 in that fork)

## Ruling

DECISIONS.md I10 (2026-09-25):

> **Answer:**  b, make this an error.

## Symptom

[`empty-namespace-match.cpp`](empty-namespace-match.cpp), with
`-fcontract-evaluation-semantic=observe` and
`-fcontract-configuration='[{"match":{"namespace":""},"output":{"semantic":"ignore"}}]'`:
accepted, and at run time nothing is reported -- the entry matched and
ignored `N::v1::f`, `{anonymous}::g` and `N::M::h` alike.  The `caller`
form is accepted silently as well.

## Cause

`clang/lib/Basic/ContractOptions.cpp`: the JSON entry parser stores the
`"namespace"` string (`E.Namespace`, `E.CallerNamespace`) after checking only
its type, and the matcher tests `!Entry.Namespace.empty()` (and the caller
equivalent) to decide whether the criterion is present, so `""` is
indistinguishable from an absent key.

Fix direction: reject an empty string in both places with a configuration
error and skip the entry, as for the other malformed values.

## Watch test

`clang/test/Contracts/OpenBugs/config-empty-namespace.cpp` +
`config-empty-namespace.json` (XFAIL), mirrored in the GCC fork by
`g++.dg/contracts/cpp26/open-bug-config-empty-namespace.C` + `.json` (xfail,
GCC-583).
