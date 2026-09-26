# CLANG-494: Returned object not destroyed when a postcondition handler throws, on the capture and P3097 wrapper paths

**Kind:** defect (wrong code)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-a-12)
**Affects:** a class-type return value with a non-trivial destructor, a
throwing violation handler, and either a postcondition with a P3098 capture
(`-fcontracts-p3098`) or a P3097 interface postcondition checked in the
virtual-call wrapper (`-fcontracts-p3097`)
**Workaround:** none
**GCC:** correct -- destroys the returned object on all three paths

## Symptom

[`retval-leak-throwing-post.cpp`](retval-leak-throwing-post.cpp), observe,
handler `throw 7;`.  [except.ctor]/2 requires the already-initialized
returned object to be destroyed.

```
CASE                                      Clang           GCC
1 plain post (x < 0)                      ctor=1 dtor=1   ctor=1 dtor=1
2 post [c = x] (c < 0)                    ctor=1 dtor=0   ctor=1 dtor=1
3 Base interface post via P3097 wrapper   ctor=1 dtor=0   ctor=1 dtor=1
```

## Cause

The plain epilogue goes through `EmitPostContractsWithRetvalCleanup`
(`clang/lib/CodeGen/CodeGenFunction.cpp`), which destroys the return object
if a postcondition exits by exception.  Two other paths call
`EmitPostContracts` directly: the `EmitPendingPostContracts` cleanup
(`CodeGenFunction.cpp`, used when captures are live) and
`CodeGenFunction::EmitVirtualContractWrapperBody` (`CGContracts.cpp`).  In
addition, `StartFunction` does not create the returned-object live flag when
`CurFuncIsThunk`, so the wrapper has nothing to key the cleanup on.  Fix
direction: route both through the retval-cleanup variant, and give the
wrapper a live flag set after its `EmitCall`.  Related: CLANG-5 (the
non-contract local-destructor case), CLANG-119.

## Watch test

`clang/test/Contracts/OpenBugs/retval-leak-throwing-post-capture.cpp` and
`retval-leak-throwing-post-p3097-wrapper.cpp` (both XFAIL), mirrored in the
GCC fork by the expected pass
`g++.dg/contracts/cpp26/open-bug-retval-leak-throwing-post.C`.
