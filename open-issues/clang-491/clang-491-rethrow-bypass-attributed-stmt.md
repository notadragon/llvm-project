# CLANG-491: The rethrowing-local-handler bypass looks through a statement attribute with run-time effect

**Kind:** defect (wrong code)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-a-9)
**Affects:** `-fcontracts-p3400 -fcontracts-p3100` with the
rethrowing-local-handler bypass (on by default); a local violation handler
containing an `[[assume]]` that P3100 checks (e.g. group
`ub:dcl.attr.assume.false.pure` at observe) before it rethrows
**Workaround:** `-fno-contract-bypass-rethrowing-local-handler`
**GCC:** correct (keeps the handler)

## Symptom

[`bypass-assume-p3100.cpp`](bypass-assume-p3100.cpp) with
[`bypass-assume-p3100.json`](bypass-assume-p3100.json) (the assume group set
to observe): the handler body is `int k = 0; [[assume(k == 1)]]; throw;`, so
calling it reports an implicit violation to the global handler.

```
Clang:                                                reported=0
Clang -fno-contract-bypass-rethrowing-local-handler:  reported=1
GCC:                                                  reported=1
```

## Cause

`RethrowAnalysis::walkStmt` (`clang/lib/CodeGen/CGContracts.cpp`) returns
`walkStmt(AS->getSubStmt())` for any `AttributedStmt` without looking at the
attributes.  Under `-fcontracts-p3100`, `[[assume]]` is a checked implicit
assertion (`CodeGenFunction::EmitCXXAssumeAttr` emits a violation call).
Sibling of CLANG-23.

Fix direction: fail on an `AttributedStmt` carrying a `CXXAssumeAttr` (or any
attribute other than `likely`/`unlikely`/`fallthrough`).

## Watch test

`clang/test/Contracts/OpenBugs/rethrow-bypass-p3100-assume.cpp` (XFAIL, with
its `.json`), mirrored in the GCC fork by the expected pass
`g++.dg/contracts/cpp26/open-bug-rethrow-bypass-p3100-assume.C`.
