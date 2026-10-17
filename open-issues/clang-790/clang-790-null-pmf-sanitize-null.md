# CLANG-790: a pointer-to-member call is reported twice with `-fsanitize=null`

**Status:** Open here (branch-only: the checks are a P3850 extension); the
expected behaviour is DECISIONS.md E111 (open)
**Kind:** defect
**Upstream:** `--` (the checks are ours)
**Measured:** this branch's install of `d14a56b94de8`, gnu_gcc's install of
the `6ff96632429` tree, at -O0 and -O2
**Watch test:** `clang/test/Contracts/OpenBugs/p3100-null-pmf-sanitize-null.cpp`

## Symptom

With `-fsanitize=null` (routed to the contract-violation handler, as
`-fcontracts-p3100` implies) and `ub:expr.unary.dereference.nullptr`
configured, a call through a pointer to member function of a polymorphic
class through a null pointer, `(vp->*p)()`, or on a member subobject of
the object a null pointer points to, `(hp->m.*p)()` (virtual `p` or not),
is reported twice: once by the sanitizer's null check and once by the
P3100 check.  A virtual call on the member, `hp->m.h()`, and a read of it,
`hp->m.v`, are reported once.  gnu_gcc reports the same forms twice
(GCC-852).

The P3100 check takes its leaf from the pointer to member function's
virtual bit, so it is made after that pointer is evaluated (CLANG-781's
`P3100LeafByValue`; for a member subobject, M83's `P3100DeferNull`), and
both leave the sanitizer's null check where it was, before: the two
checks are no longer at the same place, where `EmitTypeCheck` lets the
contract's check replace the sanitizer's (`p3100-precedence-null.cpp`).

## Expected

DECISIONS.md E111 (open): (a) once -- the contract's check replaces the
sanitizer's for the pointer it checks later, the sanitizer checking it in
an arm whose leaf is `assume` or `ignore`; (b) twice, as now.

## Fix direction

For (a): add the sanitizer's null check to the skipped checks of the type
check the P3100 check is moved from (careful: the vptr check assumes a
non-null pointer once `Null` is skipped) or emit the type check without
its null part, and in each arm after the pointer to member function is
evaluated, emit the sanitizer's null check alone (`EmitTypeCheck` with
`P3100SkipNullGuard`, the other checks skipped) where
`EmitImplicitNullDerefGuard` returns false.  The same in gnu_gcc.
