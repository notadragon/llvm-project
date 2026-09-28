# CLANG-606: P3097 interface checks are not applied to a virtual destructor call

**Kind:** defect (wrong semantic)
**Status:** Open -- found 2026-09-27 (DECISIONS.md K8)
**Affects:** `-fcontracts-p3097`; `delete p` or `p->~B ()` through a pointer
to a class whose virtual destructor has contracts
**Workaround:** none
**GCC:** correct (`p3097-virtual-dtor.C`)

## Symptom

[`p3097-virtual-dtor.cpp`](p3097-virtual-dtor.cpp), `-fcontracts
-fcontracts-p3097 -fcontract-evaluation-semantic=observe`: `delete p` with
`B *p = new D` should evaluate `B::~B`'s precondition and postcondition twice
(the interface check for the dispatch, then `B::~B` itself as the base
subobject is destroyed) and `D::~D`'s once.  Clang does no interface check.

## Cause

The P3097 redirect to `getOrEmitVirtualContractWrapper` is in
`EmitCXXMemberOrOperatorMemberCallExpr` (`clang/lib/CodeGen/CGExprCXX.cpp`),
after the destructor-call branch has already returned, and `delete` goes
through `EmitObjectDelete` and the ABI's virtual-delete path, which never
reach it.  Fix direction: a wrapper for the destructor (the deleting variant
for `delete`, the complete one for an explicit call) that evaluates the
static type's destructor contracts around the virtual call.

## Watch test

`clang/test/Contracts/OpenBugs/p3097-virtual-dtor.cpp` (XFAIL), mirroring
GCC's `p3097-virtual-dtor.C`.

When this is fixed, `OpenBugs/dtor-contracts-deleting-dtor.cpp` (CLANG-484)
needs the change GCC's `open-bug-dtor-contracts-per-variant.C` got: its
virtual `delete` evaluates the contracts twice under `-fcontracts-p3097`.
