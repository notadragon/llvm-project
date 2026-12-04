---
id: 0110-constexpr-vbase-lifetime
subject: '[clang][ExprConstant] Diagnose a virtual base conversion of an object outside its lifetime'
depends: []
regenerates: []
fixes: [clang-01]
---

## Rationale
The constant evaluator accepted a derived-to-virtual-base conversion on an
object outside its lifetime.  Computing the virtual base offset consults the
most-derived object's layout, which is a use of the object, so doing it to
one that is deleted or not yet constructed is undefined and cannot be a
constant expression.  `HandleLValueBase` had no liveness check on that path,
where the other operations consulting a most-derived type -- member calls,
`dynamic_cast`, `typeid` -- all have one; it now calls `checkDynamicType`
before the conversion.  A non-virtual base conversion uses a static offset,
does not access the object, and is unaffected.  GCC already rejects the
virtual case.

The conversion gets an access kind of its own, `AK_VirtualBaseConversion`,
so the note names it ("conversion to a virtual base of object outside its
lifetime") rather than borrowing `dynamic_cast`'s.  The `access_kind`,
`access_kind_subobject` and `access_kind_volatile` selects gain its entry;
the latter two also gain the missing entry for `AK_Dereference`, which they
had never been extended for, so the new index lines up in all three.

## Compile gap
None: builds on upstream alone.

## Contents
- clang/lib/AST/ByteCode/State.h : #2
- clang/include/clang/Basic/DiagnosticASTKinds.td : #0, #1, #2
- clang/lib/AST/ExprConstant.cpp : @HandleLValueDirectVirtualBase, @HandleLValueBase, @isModification, @isValidIndeterminateAccess
- clang/test/SemaCXX/constexpr-vbase-lifetime.cpp : *
