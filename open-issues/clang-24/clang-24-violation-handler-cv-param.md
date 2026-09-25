# CLANG-24: A `const volatile contract_violation&` handler parameter is accepted

**Kind:** defect (accepts-invalid)
**Status:** Open -- found 2026-09-25 (review round #12, R12-3)
**Affects:** a user-provided `::handle_contract_violation`
**Workaround:** none needed
**GCC:** same on this branch; stock GCC checks the handler's type not at all

## Symptom

[`violation-handler-cv-param.cpp`](violation-handler-cv-param.cpp) is
accepted.  [basic.contract.handler]: "The contract-violation handler shall
have a single parameter of type 'lvalue reference to `const`
`std::contracts::contract_violation`' and shall return `void`."  That rule is
not "no diagnostic required" (unlike the [dcl.fct.def.replace] list), so it
must be diagnosed.  The other shapes are diagnosed (measured 2026-09-25 with
the GCC fork's GCC-59 reproducer: `int handle_contract_violation (int)` and an
extra parameter are both rejected), so only the qualifier test is loose.

## Watch test

`clang/test/Contracts/OpenBugs/violation-handler-cv-param.cpp` (XFAIL),
mirrored in the GCC fork.
