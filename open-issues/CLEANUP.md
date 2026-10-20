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
| CLANG-819 | Refresh the D4405 tests' mirror comments now that P4-GCC (gnu_gcc `374ead495e6`, GCC-884) mirrors them: `p4405-sanitize-semantic.cpp` says "No GCC mirror test" (now `p4405-sanitize-semantic.C` and `p4405-sanitize-semantic-no-flag.C`); `p4405-caller-side.cpp` says "the constructor and the member function are Clang's own" (GCC's `p4405-caller-side.C` now has both, and the second call). | `clang/test/Contracts/p4405-sanitize-semantic.cpp`, `p4405-caller-side.cpp` header comments |
