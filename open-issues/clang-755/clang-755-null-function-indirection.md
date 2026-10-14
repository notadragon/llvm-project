# CLANG-755: a call or reference binding through a null pointer to function is not checked

**Status:** Open here (branch-only: the check is a P3850 extension)
**Kind:** defect
**Upstream:** `--` (the check is ours)
**Measured:** this branch's install of 2026-10-14 (`7716d65bf8d3`; the only
commits since are tracker and test edits), at -O0 and -O2

## Reproducer

[`clang-755-null-function-indirection.cpp`](clang-755-null-function-indirection.cpp),
at `-std=c++26 -fcontracts -fcontracts-p3100
-fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr:observe`
(libc++ and the contracts runtime):

    using F = int();
    [[gnu::noinline]] int bind(F *fp) { F &r = *fp; (void)r; return 0; } // NOT reported
    [[gnu::noinline]] int call(F *fp) { return (*fp)(); }                 // NOT reported

Prints `bound` and segfaults in `call`; the handler never runs.

## What goes wrong

`*fp` with `fp` a null pointer to function is an indirection through a null
pointer, undefined by [expr.unary.op]/1 whatever is done with the result,
and D4277R1 lists `*fp` for a function pointer under
`ub:expr.unary.dereference.nullptr.indirection`.  Where the result is used
-- called, `(*fp)()`, or bound to a reference, `F &r = *fp` -- nothing is
checked:

* **The call**: `CodeGenFunction::EmitCallee` emits the glvalue `*fp` as an
  lvalue and calls through its address with no check.
* **The reference binding**: `EmitReferenceBindingToExpr` reaches
  `EmitTypeCheck` (where the P3100 null check lives) only for a glvalue
  that is not of function type, since UBSan's null, alignment and
  object-size checks mean nothing for a function.  A reference bound to `*p`
  for an object pointer is reported under `.indirection`.

The same holds for a returned reference, an argument bound to an `F &`
parameter, a `static_cast<F &>(*fp)`, `(**fpp)()` and a template.  Stock
`-fsanitize=null` does not check either form, so there is no stock defect.

`&*fp` and a discarded `*fp;` are not reported either; whether unaccessed
indirections are checked at all is DECISIONS.md E86 (CLANG-753), so they are
not part of this row.  A plain call `fp()` names no indirection and is not
in the group.

## Expected

One report per form under `.indirection`, none under `.access` alone (as for
an object reference binding), at every semantic; nothing for a pointer to a
function or a function named directly (`(*fn)()`, `F &r = fn`).  Constant
evaluation is unchanged: Clang already rejects `(*fp)()` with `fp` null;
it accepts `F &r = *fp` (the stock miss CLANG-756).

## Watch test

`clang/test/Contracts/OpenBugs/p3100-null-function-indirection.cpp`
(XFAIL): every form, under the group, `.indirection` (-O2) and `.access`.

## GCC

gnu_gcc reports a reference bound to `*fp` (and `&*fp`, `*fp;`, GCC-799's
checks) and misses `(*fp) ()`, its GCC-800.

## Found by

M63-Clang (2026-10-14), measuring CLANG-754's function-pointer forms.
