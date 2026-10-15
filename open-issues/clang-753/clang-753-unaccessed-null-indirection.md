# CLANG-753: an indirection through a null pointer whose result is not accessed is not checked

**Status:** Open here (branch-only: the check is a P3850 extension)
**Kind:** defect
**Upstream:** `--` (the check is ours)
**Measured:** this branch's install of 2026-10-14 (`0bfa0e05cb4e`; the only
commits since are tracker edits), at -O0 and -O2

## Reproducer

[`clang-753-unaccessed-null-indirection.cpp`](clang-753-unaccessed-null-indirection.cpp),
at `-std=c++26 -fcontracts -fcontracts-p3100
-fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr:noexcept_observe`
(libc++ and the contracts runtime):

    int *addr(int *p) { return &*p; }      // NOT reported
    void disc(int *p) { *p; }              // NOT reported
    int sfc(S *sp) { return sp->sf(); }    // NOT reported (static member)
    int sk(S *sp) { return sp->k; }        // NOT reported (static member)
    constexpr int folded(S *sp) { return sp->sf(); }
    if (folded(nullptr) == 3) ...          // folded to true: NOT reported

Prints `0` for every form.

## What goes wrong

An indirection through a null pointer is undefined whether or not its
result is accessed ([expr.unary.op]/1), and `p->m` is `(*p).m`, whose
object expression is evaluated even when `m` is static ([expr.ref]).
D4277R1 and the user's answer to DECISIONS.md E86 (a) put these under
`ub:expr.unary.dereference.nullptr.indirection`.  Clang checks an
indirection only where something follows it that `EmitTypeCheck` sees (a
load or store, a reference binding, a member access or call), so none of
the unaccessed forms is checked:

* **The operand of `&`**: `&*p`, `&p[0]` (`ScalarExprEmitter::VisitUnaryAddrOf`
  and `EmitPointerWithAlignment` emit the lvalue's address with no check),
  also in a template, `&*fp` for a pointer to function, and
  `std::addressof(*p)` / `__builtin_addressof(*p)` (a builtin, so not the
  reference binding the library function would be).
* **A discarded expression**: `*p;`, `(void)*p`, `p[0];`, `*fp;`, and a
  conditional or comma expression yielding one (`EmitIgnoredExpr` emits the
  glvalue and drops it).
* **The object expression of a static member** named through a null
  pointer: `sp->sf()`, `(*sp).sf()`, `sp->k`, `&sp->k`, a static constexpr
  member and an enumerator (`sp->E`), and a pseudo-destructor `p->~T()`
  (`EmitCallee`, `EmitMemberExpr`, `ScalarExprEmitter::VisitMemberExpr`
  and `EmitCXXPseudoDestructorExpr` emit it with `EmitIgnoredExpr`).
* The address of `*p` cast to a reference (`static_cast<S &>`,
  `reinterpret_cast<int &>`) or converted to a base class, also discarded.

**Folding drops the run-time check** too: a constexpr call that is not
manifestly constant-evaluated but that CodeGen folds (an `if` condition,
`ConstantFoldsToSimpleInteger`) is replaced by its value whenever the
evaluator accepts it.  The tree evaluator accepts a static member named
through a null pointer (`sp->sf()`, `sp->ck`, `sp->E`, `&sp->k`; CLANG-737,
deferred, for manifestly constant evaluation), `&p[0]`, `&*fp` and `*fp;`
(CLANG-756, deferred), and -- in a fold, where the null subobject is only a
`CCEDiag` -- `&sp->m`, `&sp->arr[1]` and `&pp[0][1]`.  So
`if (maddr(nullptr))` with `constexpr bool maddr(S *sp) { return &sp->m !=
nullptr; }` drops the `.indirection` check that `&sp->m` already had, and
likewise a reference bound to `*fp` (CLANG-755's check).
`__builtin_constant_p(sfc(nullptr))` is 1.

`-fsanitize=null` checks none of the unaccessed forms either; that is not a
defect (the sanitizer's null check is for accesses).

## Expected

One report per form under `.indirection`, none under `.access` alone, at
every semantic, at -O0 and -O2; nothing for `this`, `*&x`, an array, a
reference, or an unevaluated operand.  A fold that is not manifestly
constant-evaluated gives up on an indirection through a null pointer, so
the call is emitted and its check reports; manifestly constant evaluation
is unchanged.  GCC (GCC-799, fixed there) checks these forms and gives up
on a speculative evaluation of a P3100 null check of a null pointer.

## Watch test

`clang/test/Contracts/OpenBugs/p3100-null-unaccessed-indirection.cpp`
(XFAIL): the forms of GCC's `p3100-null-unaccessed-indirection.C`, plus
`&*fp` and `*fp;`, under the group, `.indirection` (-O2) and `.access`.

## GCC

gnu_gcc checks `&*p`, `&p[0]`, `*p;`, `(void) *p`, a discarded `p[0]`,
conditional or comma expression, the static member forms and the
conversion of `*p` to a base class (GCC-799); measured on the installed GCC,
it does not check an enumerator or a pseudo-destructor named through `->`,
the address of a conditional or comma expression or of a cast to a
reference, or `__builtin_addressof(*p)`.

## Found by

M-Docs (2026-10-14), as the counterpart of GCC-799; measured in M63-Clang,
filed as a defect in M65-Clang after DECISIONS.md E86 (a).
