# CLANG-58: libc++'s libcontracts FATAL_ERROR guard does not cover a build without shared-library support

**Kind:** defect (build system)
**Status:** Open -- found 2026-09-25 (review round #12, F2-clang10fj#118)
**Affects:** configuring libc++ for a target without shared-library support
(`TARGET_SUPPORTS_SHARED_LIBS` false: baremetal and similar) without
libcontracts in `LLVM_ENABLE_RUNTIMES`
**Workaround:** add libcontracts to `LLVM_ENABLE_RUNTIMES`
**GCC:** no counterpart (different build system)

## Symptom

On such a target the configure step does not stop with "libc++ requires
libcontracts"; `target_link_libraries(cxx_static PUBLIC contracts_static)`
then names a target that does not exist, which CMake silently treats as a
plain library name (`-lcontracts_static`), and the failure surfaces only when
something links against libc++.a.  Measured by reading the CMake only; no
such configuration was run.

## Cause

`libcxx/src/CMakeLists.txt`: the `if (NOT TARGET contracts_shared)
message(FATAL_ERROR ...)` block sits inside `if (LIBCXX_SUPPORTS_SHARED_LIBRARY)`
(it is also written at column 0 inside that indented block, hiding the
nesting).  The static-library link further down says "the FATAL_ERROR guard
above already ensures this target exists", which is false whenever
`LIBCXX_SUPPORTS_SHARED_LIBRARY` is off.  The guard belongs outside the
shared-library block and should test `contracts_static` for the static
library.

## Watch test

None possible: a configure-time defect in the runtimes build, not reachable
from the Clang or libc++ test suites.  No GCC mirror.
