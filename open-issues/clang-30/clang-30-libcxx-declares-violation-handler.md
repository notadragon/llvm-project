# CLANG-30: libc++'s `<contracts>` declares `::handle_contract_violation`, so a `noexcept` handler is rejected

**Kind:** defect (rejects-valid)
**Status:** Open -- found 2026-09-25 (review round #12, R12-10), while
mirroring a GCC crash on the same declaration (since fixed there)
**Affects:** any program using libc++ that includes `<contracts>` and defines
the violation handler `noexcept`, or deleted, or otherwise in a way that
conflicts with a prior declaration
**Workaround:** drop the `noexcept`
**GCC:** correct -- libstdc++'s `<contracts>` declares no handler

## Symptom

[`noexcept-violation-handler-rejected.cpp`](noexcept-violation-handler-rejected.cpp):

```
error: exception specification in declaration does not match previous declaration
note: previous declaration is here   (include/c++/v1/contracts)
```

[basic.contract.handler]: "The contract-violation handler may have a
non-throwing exception specification."  And the note that follows: "No
declaration for the default contract-violation handler is provided by any
standard library header."

## Cause

`libcxx/include/contracts` ends with

```c++
__attribute__((weak)) void handle_contract_violation(const std::contracts::contract_violation&);
```

inherited from the efcs base.  Whatever the runtime needs to find the user's
handler (a weak reference from the library, the `__handle_contract_violation`
alias scheme GCC uses) has to live in the library's sources, not in the
public header.  A user's deleted definition is also rejected because of this
("deleted definition must be first declaration") -- see CLANG-29 for whether
that should be accepted at all.

## Watch test

`clang/test/Contracts/OpenBugs/noexcept-violation-handler.cpp` (XFAIL), and
`deleted-violation-handler.cpp` fails for the same reason today.  Mirrored in
the GCC fork as an expected pass.
