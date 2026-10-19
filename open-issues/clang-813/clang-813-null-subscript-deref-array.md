# CLANG-813: `(*pa)[i]` with `pa` null is not checked by the P3100 null check

**Status:** Open (defect, ours)
**Kind:** defect
**Upstream:** `--` (the P3100 check is ours; stock `-fsanitize=null` checks
the element's address, as it does for `p[1]` -- CLANG-745's territory,
DECISIONS.md E115 (a) -- and is not filed separately)
**Measured:** 2026-10-18, this branch's install of `81526623b898` and
gnu_gcc's install of the `15aa33328ff` tree, at -O0 and -O2, the group,
`.access` and `.indirection`
**Watch test:** `clang/test/Contracts/OpenBugs/p3100-null-subscript-deref-array.cpp`

## Symptom

A subscript of the array a null pointer to an array points to is not
reported unless the index is 0 (`pa` an `int (*)[4]`, null):

| form | Clang -O0 | Clang -O2 | gnu_gcc |
|------|-----------|-----------|---------|
| `int &r = (*pa)[1]`, `(*(pa))[2]` | 0 | 0 | 1 (`.indirection`) |
| `int &r = (*pa)[i]`, `i == 1` | 0 | 1 (`.indirection`) | 1 (`.indirection`) |
| `(*pa)[1]` read, `(*pa)[1] = 2` | 0 | 0 | 1 (`.access`) |
| `(*pa)[i]` read | 0 | 1 (`.access`) | 1 (`.access`) |
| `&(*pa)[1]` | 0 | 0 | 1 (`.indirection`) |
| `(**ppa)[1]`, `(*pm)[1][1]` (`pm` an `int (*)[2][2]`) | 0 | 0 | 1 (`.access`) |
| controls: `(*pa)[0]`; `pa[0][1]`, `&pa[0][1]` | 1 | 1 | 1 |

Found while measuring the range-based for of CLANG-807 (an explicit
`int &x = (*ap)[i]` loop reported once at -O0, three times at -O2; gnu_gcc
three times).

## Cause

`(*pa)[i]` is a subscript whose base is an array glvalue, `*pa`; the
array-base path of `EmitArraySubscriptExpr` emits `*pa` with `EmitLValue`
(no check) and the use then checks the element's address, `pa + i`, which
is not null for a nonzero `i` (at -O2 the optimizer folds a non-constant
`pa + i` into `pa`, an inbounds address being null only if its base is).
The pointer-base path (`p[i]`) checks `p` itself (DECISIONS.md E83 (c),
E97 (c)); `*pa` is an indirection through `pa` too, as gnu_gcc reports.

## Fix direction

In the array-base path, where the array is `*X` (an explicit
indirection), check `X` as the pointer-base path checks `p`: an accessed
element (or one whose address alone is formed) checks `X` there, under
`.access` or `.indirection`; a use that checks the element's address (a
binding) is mapped to `X` (`P3100ElementBase`).

## Found by

M94-Clang (CLANG-807's range-based for).
