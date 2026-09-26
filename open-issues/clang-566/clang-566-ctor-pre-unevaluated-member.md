# CLANG-566: Unevaluated member names in a constructor precondition are rejected (the standard's own example)

**Kind:** defect (rejects valid)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-b-4;
ruled in DECISIONS.md I1)
**Affects:** a non-static member named inside an unevaluated operand
(`sizeof`, `noexcept`, `decltype`, a requires-expression) in a constructor
precondition or destructor postcondition
**Workaround:** name the member through `this->` inside the unevaluated
operand (`sizeof(this->b)`)
**GCC:** rejects the same shapes except `requires { b; }`, and separately
accepts the potentially evaluated qualified form `pre(C::b)`, which Clang
correctly rejects (GCC-574 in that fork, stock too)

## Ruling

DECISIONS.md I1 (2026-09-25):

> **Answer:** the example is correct, within an unevaluated operand this use
> should be allowed.  Make the assumption that the restriction on the
> transformation applies only when E is potentially evaluated, as that is
> what the core issue will suggest.

## Symptom

[`ctor-pre-unevaluated-member.cpp`](ctor-pre-unevaluated-member.cpp):

```
struct C {
  bool b;
  int f() const;
  C(int) pre(sizeof(b) > 0);          // OK per [expr.prim.id.general]'s example
  C(float) pre(sizeof(f()) > 0);
  C(double) pre(noexcept(f()));
  C(unsigned) pre(requires { b; });
};
struct D { bool b; ~D() post(sizeof(b) > 0); };

error: cannot access non-static member 'b' in the precondition of a
constructor because no object is within its lifetime there
```

One error per line (five in all).

## Cause

`Sema::BuildImplicitMemberExpr` (`clang/lib/Sema/SemaExprMember.cpp`)
diagnoses `err_contract_member_access_without_object` whenever the current
contract entry is a constructor `pre` or destructor `post`, without looking
at the expression evaluation context.  (The qualified form reaches the same
function and is rejected, which is right.)

Fix direction: skip the check when `isUnevaluatedContext()` (and inside a
requires-expression body), so that only potentially evaluated uses are
ill-formed.

## Watch test

`clang/test/Contracts/OpenBugs/ctor-pre-unevaluated-member.cpp` (XFAIL),
plus the expected pass `ctor-pre-qualified-member-rejected.cpp` pinning the
correct rejection of `pre(C::b)` / `post(E::b)`.  Mirrored in the GCC fork
by `g++.dg/contracts/cpp26/open-bug-ctor-pre-unevaluated-member.C`
(`dg-xfail-if`) and `open-bug-ctor-pre-qualified-member.C` (xfail
`dg-error`s).
