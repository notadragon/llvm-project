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
| CLANG-836 | gnu_gcc M7 (refinable bodies, `1605110d5c1`, 2026-10-24) closed GCC-894 and GCC-896's open row and renamed their watch tests: `open-bug-enforce-ipa-replaceable*` -> `refinable-body-enforce-replaceable*`, `open-bug-ignore-ipa-replaceable*` -> `refinable-body-ignore-replaceable*`.  Update the Mirror lines of the eight Runnable tests that name the old files, and the prose of `enforce-ipa-replaceable.cpp`, which calls GCC-894 "an open bug there" (GCC passes since its M3/M4) and its GCC file "gnu_gcc's watch test"; the seven `ignore-ipa-replaceable-*.cpp` say "gnu_gcc's GCC-896" (still right: the stock row stays). | `clang/test/Contracts/Runnable/enforce-ipa-replaceable.cpp`, `clang/test/Contracts/Runnable/ignore-ipa-replaceable-{catch,dtor,late,template,pure,c99,c99-pure}.cpp` (Mirror lines) |
