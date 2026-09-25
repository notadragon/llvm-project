# CLANG-56: A bare semantic in -fcontract-group-evaluation-semantic= overrides -fcontract-evaluation-semantic= in either order

**Kind:** defect (wrong option precedence)
**Status:** Open -- found 2026-09-25 (review round #12, F2-clang10fj#94)
**Affects:** `-fcontract-group-evaluation-semantic=<semantic>` without a
`group:` prefix, combined with `-fcontract-evaluation-semantic=`
**Workaround:** use only one of the two flags for the default semantic
**GCC:** rejects the bare form ("invalid '-fcontract-group-evaluation-semantic='
argument 'observe'; expected 'group:semantic'")

## Symptom

[`bare-group-semantic.cpp`](bare-group-semantic.cpp) (`contract_assert(false)`
in `main`) exits 0 after printing the violation -- observe -- with both

```
-fcontract-evaluation-semantic=enforce -fcontract-group-evaluation-semantic=observe
-fcontract-group-evaluation-semantic=observe -fcontract-evaluation-semantic=enforce
```

The second order should enforce (as `-fcontract-evaluation-semantic=enforce`
alone does: abort, exit 134), or the bare form should be rejected as the
option's help text ("Format: group:semantic") and GCC say.

## Cause

`ContractOptions::addUnparsedContractGroup`
(`clang/lib/Basic/ContractOptions.cpp`) treats a value with no `:` as a
catch-all default and writes it to `DefaultSemantic` after
`-fcontract-evaluation-semantic=` has been applied, so it wins regardless of
command-line position.

## Watch test

`clang/test/Contracts/OpenBugs/bare-group-semantic.cpp` (XFAIL; accepts
either fix: the contract dumps as enforce, or the bare form is an error).
Mirror: `gcc/testsuite/g++.dg/contracts/cpp26/open-bug-bare-group-semantic.C`,
an expected pass pinning GCC's rejection.
