# Cleanup Owed on This Branch

Code that works but should be tidied: style, comments, naming, dead code,
duplication, organization.  Nothing here changes behaviour.  Once an item
turns out to be wrong behaviour it stops being a cleanup: record it as a
defect in [`README.md`](README.md) (with a writeup and a watch test) and
delete it here.

IDs come from the same sequence as `README.md` and `../bug-reports/`, and are
never reused.  A row is deleted when the cleanup lands; git history is the
record.  **Where** gives the file and, where one was recorded, a line number
as of the `360ffd98d8e0` head -- lines drift, so search by content.  Rows marked
"(unverified)" were recorded by a review that could not confirm the
observation still holds; check before acting.

| ID | Cleanup | Where |
|----|---------|-------|
| CLANG-739 | The substituting guard of the P3100 subscript bounds check (`ub:expr.add.out.of.bounds.known.subscript`, and `.invalid.known` for the address of the element at N) is emitted at -O0 even when its condition folds to the constant `false`: a constant subscript in range, `a[2]`, `&a[2]`, `(a + 1)[2]`, `&(a + 1)[2]`, still gets `br i1 false` to a never-taken violation block (`select` under "ignore").  Not a behaviour change -- the branch is never taken and -O1 removes it -- but the known-bound arithmetic check (`(a + 1) + 3`, `*(a + 1 + 2)`) emits nothing at a constant position in range, and neither does GCC for any of these (gnu_gcc `p3100-arith-bounds-nested-const.C`).  Found by M55-Clang's mirror, `p3100-arith-bounds-nested-const.cpp`, which pins the `br i1 false` for the two subscript forms and must be updated by the fix.  Likely fix: return `Value` from `EmitImplicitSubstitutingGuard` when `IsViolation` is a `ConstantInt` zero (all its callers then benefit); grep the suite for checks that expect the guard at a constant position. | `clang/lib/CodeGen/CGContracts.cpp` (`EmitImplicitSubstitutingGuard`) |
