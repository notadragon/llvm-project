# CLANG-810: the P3100 alignment check misses an access through a pointer cast from a character array

**Status:** Open (defect, ours)
**Kind:** defect
**Upstream:** `--` (the P3100 check is ours; stock `-fsanitize=alignment`
misses the same forms for the same reason, CLANG-809)
**Measured:** 2026-10-18, this branch's install of `81526623b898`, at -O0
and -O2, `ub:basic.align.object.alignment.store` (or the group)
configured; gnu_gcc's install of the `15aa33328ff` tree
**Watch test:** `clang/test/Contracts/OpenBugs/p3100-align-char-array-cast.cpp`

## Symptom

With `ub:basic.align.object.alignment.store` configured, a misaligned
access through a pointer formed from a character array by an explicit
cast is not reported (`o == 1`, `buf` an `alignas(8) char[32]`):

| form | Clang | gnu_gcc |
|------|-------|---------|
| `*(int *)(buf + o)`, load | 0 | 1 |
| `*(int *)(lb + o)`, `lb` a local array | 0 | 1 |
| `*(int *)(buf + o) = 1`, store | 0 | 1 |
| `((P *)(buf + o))->a`, `->b`, `(*(P *)(buf + o)).a` | 0 | 1 |
| `*(int *)(buf + o + 4)` | 0 | 1 |
| `*(int *)&buf[o]` | 0 | 1 |
| `((int *)(buf + o))[0]`, `((int *)(buf + o))[i]` | 0 | 1 |
| `P s = *(P *)(buf + o)`, a class copy | 0 | 2 (GCC: binding and load) |
| `*(long *)(ia + o)`, `ia` an `int[8]` | 0 | 1 |
| controls: the same through a `char *` parameter `c`, `*(int *)(c + o)`, `((P *)(c + o))->a`, `((int *)(c + o))[i]` | 1 | 1 |
| controls: `int &r = *(int *)(buf + o)`; `((P *)(buf + o))->f()` | 1 | 1 |
| controls: packed members `q.i`, `p->i`, `*(int *)&q.i` | 0 | 0 |

## Cause

`EmitTypeCheck` takes the alignment the P3100 check (and
`-fsanitize=alignment`) requires from the alignment CodeGen derived for
the address, `Alignment`, falling back to the type's only when it is
unknown; an alignment of 1 makes no check (`AlignNeeded`).  Through an
explicit cast to a pointer type, `EmitPointerWithAlignment` keeps an
alignment derived from a declaration (`AlignmentSource::Decl`) rather than
taking the cast-to type's, so `(int *)&buf[o]` has the array element's
alignment, 1 -- and since upstream's #152575 (Clang 22) so does
`(int *)(buf + o)`.  The derived alignment is right for code generation
(the access is emitted `align 1`) but the language requires the cast-to
type's alignment of the object accessed.  A reference binding and a member
call check the type's alignment, so they are reported; a packed member's
reduced alignment is not a cast's, and must stay unchecked.  Ours: the
check is the branch's (stock's sanitizer misses the same forms, CLANG-809,
whose E127 decision is separate).

## Fix direction

Record, under `-fcontracts-p3100`, the alignment such a cast requires of
the pointer it produced, where it is more than the derived alignment it
keeps, and have the P3100 check of the access made through that pointer --
directly, or through a member or a subscript of it -- require it.  The
sanitizer's check stays stock.

## Found by

M93-GCC (CLANG-808, ad-hoc probes on the install of `81526623b898`),
measured and filed by M94-Clang.
