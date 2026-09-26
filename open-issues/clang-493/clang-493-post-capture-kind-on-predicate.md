# CLANG-493: A capturing postcondition reports post_capture for a failing or throwing predicate

**Kind:** defect (wrong code)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-a-11)
**Affects:** `-fcontracts-p3098`; any postcondition with captures whose
predicate is false or throws
**Workaround:** none (handlers see `assertion_kind::post_capture`)
**GCC:** correct -- `post` for the predicate, `post_capture` only for the
capture

## Symptom

[`post-capture-kind-on-predicate.cpp`](post-capture-kind-on-predicate.cpp),
observe, printing `kind()` and `detection_mode()`:

```
            Clang              GCC
f: false    kind=6 mode=1      kind=2 mode=1
h: throws   kind=6 mode=2      kind=2 mode=2
g: capture  kind=6 mode=2      kind=6 mode=2   (correct on both)
```

D3098 (4.6.1): `post_capture` is for an exception from constructing or
destroying a capture; the predicate of a capturing postcondition reports
`post` like any other.

## Cause

`CodeGenFunction::emitCheckForSemantic` (`clang/lib/CodeGen/CGContracts.cpp`)
sets `IsPostCapture = (S.getContractKind() == ContractKind::Post &&
S.hasCaptures())` and passes it to both the predicate-false and the
evaluation-exception entry points (and to `contractLocalHandlerAlwaysRethrows`
/ `assertionKindValue` in the rethrow bypass).  Fix direction: pass
`IsPostCapture = true` only from `EmitPostconditionCaptureInit`'s catch body.

## Watch test

`clang/test/Contracts/OpenBugs/post-capture-kind-on-predicate.cpp` (XFAIL;
the capture-throws case is a control), mirrored in the GCC fork by the
expected pass `g++.dg/contracts/cpp26/open-bug-post-capture-kind-on-predicate.C`.
