# CLANG-563: libcontracts is built without -fexceptions, so throwing handlers rely on default unwind tables

**Kind:** defect (portability)
**Status:** Open -- found 2026-09-25 (review round #12, fan-out g-e-7)
**Affects:** any target whose C compiler does not emit unwind tables by
default (for example ARM EHABI): a throwing contract-violation handler under
`enforce` / `observe` becomes `std::terminate`.  Latent on x86_64, where
asynchronous unwind tables are the default
**Workaround:** build the runtimes with `-fexceptions` in `CMAKE_C_FLAGS`
**GCC:** has the same defect (its `libcontracts/Makefile.am` adds no unwind
flags either)

## Symptom

Every throwing handler unwinds through the C frames
`__contract_dispatch_core` / `__dispatch_with_override_core`
(`libcontracts/dispatch.c`).  Simulated on x86_64 by building the
libcontracts sources with `-fno-asynchronous-unwind-tables
-fno-unwind-tables` and linking them ahead of the installed library
([`throw-through-c.cpp`](throw-through-c.cpp), header has the commands):
`libc++abi: terminating due to uncaught exception of type int`; with the
installed library, `caught 42`.

## Cause

`libcontracts/CMakeLists.txt` adds the sources to `contracts_shared` /
`contracts_static` with no compile options, so nothing asks for
`-fexceptions` or `-funwind-tables`, which C code that calls back into user
code that may throw needs on such targets.  Add
`target_compile_options(... PRIVATE -fexceptions)` (or `-funwind-tables`) to
both targets.

## Watch test

None possible: the defect is a build flag, and on x86_64 the default unwind
tables mask it.  A test that rebuilt the sources without unwind tables would
test the simulation, not the build.
