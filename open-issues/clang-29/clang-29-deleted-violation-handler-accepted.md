# CLANG-29: A deleted `::handle_contract_violation` is accepted

**Kind:** defect (accepts-invalid)
**Status:** Open -- found 2026-09-25 (review round #12, R12-2), while
mirroring a GCC crash on the same declaration (since fixed there)
**Affects:** any translation unit that defines `::handle_contract_violation`
as deleted
**Workaround:** none needed in practice
**GCC:** crashes on it instead of rejecting it

## Symptom

[`deleted-violation-handler-accepted.cpp`](deleted-violation-handler-accepted.cpp)
compiles without a diagnostic; running it prints the default handler's
`...:9: pre(x > 0) failed` and aborts.  With `<contracts>` included the same
declaration is rejected, but only with "deleted definition must be first
declaration" against libc++'s own declaration of the handler (CLANG-30).  Once
CLANG-30 is fixed that error goes away and the declaration is accepted.

## Ruling

A deleted `::handle_contract_violation` is to be rejected (user decision,
2026-09-25, `p3850impl/DECISIONS.md` A1): treat [dcl.fct.def.replace] as if
its list included "shall not be deleted".  The user may raise a CWG issue
against that paragraph.

## Cause

`CheckHandleContractViolation` (`clang/lib/Sema/SemaDecl.cpp`) checks the
handler's other constraints (not inline, not `extern "C"`, not in a named
module, signature) when the declarator is acted on, before `= delete` has
been seen.  `Sema::SetDeclDeleted` (`clang/lib/Sema/SemaDeclCXX.cpp`) marks the
function deleted afterwards and nothing re-checks it.  Diagnose there (or in
the deleted-definition path that calls it) when the function is the
replaceable handler, with a new `err_contract_violation_handler_invalid`
alternative.

## Watch test

`clang/test/Contracts/OpenBugs/deleted-violation-handler.cpp` (XFAIL),
expecting an error naming `handle_contract_violation`; today the CLANG-30
error is emitted instead.  Mirrored in the GCC fork as a `dg-ice` watch test.
