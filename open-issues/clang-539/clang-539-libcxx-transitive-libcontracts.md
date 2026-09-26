# CLANG-539: libc++ depends on libcontracts.so.1 only transitively, so a non-contracts libc++ program does not load

**Kind:** defect (build/link)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-t-8; also g-d-14)
**Affects:** any program linked against the fork's shared libc++ without a
contracts flag, whose loader finds libc++ through the executable's
DT_RUNPATH (`-Wl,-rpath,<libdir>`) rather than `LD_LIBRARY_PATH` or a system
directory -- including the lit `%libcxx_flags` pattern
**Workaround:** add `-lcontracts` (or any contracts flag) to the link, or set
`LD_LIBRARY_PATH`
**GCC:** not affected -- libstdc++.so.6 has no libcontracts dependency.  Stock
clang-trunk's libc++ has none either.

## Symptom

[`libcxx-transitive-libcontracts.cpp`](libcxx-transitive-libcontracts.cpp), a
plain hello world:

```
clang++ -std=c++17 -stdlib=libc++ -L$LIB -Wl,-rpath,$LIB h.cpp && ./a.out
  ./a.out: error while loading shared libraries: libcontracts.so.1: cannot open shared object file   (rc 127)
same + -fcontracts                     -> hello
stock clang-trunk, its own $LIB        -> hello
readelf -d libc++.so.1:  NEEDED libcontracts.so.1, no RUNPATH
libc++.so:               INPUT(libc++.so.1 -lc++abi -lunwind)
```

DT_RUNPATH on the executable does not cover a dependency of a dependency.
libc++abi and libunwind load because the linker script makes them direct
dependencies of the executable; libcontracts is not in it.

Test consequence: `OpenBugs/retval-throwing-cleanup.cpp` (RUN `-std=c++17 %s
%libcxx_flags -o %t && %t`, `XFAIL: *`) fails at load time rather than on
CLANG-5, so it stays "XFAIL" after CLANG-5 is fixed.  Measured against the
install; the Space build tree should behave the same unless its libc++.so.1
carries a RUNPATH (lit's `LD_LIBRARY_PATH` covers `lib/`, not
`lib/<triple>/`).  One confirming run there is still needed.

## Cause

`libcxx/src/CMakeLists.txt` links `cxx_shared` against `contracts_shared`
("resolve those references transitively") but leaves libcontracts out of
the `libc++.so` ABI linker script.  `clang/lib/Driver/ToolChains/Gnu.cpp`
adds `-lcontracts` only when `wantsCxxContracts` (or `-fcontracts-p4299`)
holds.  Fix: add `-lcontracts` to the `libc++.so` linker script (the
mechanism libc++abi and libunwind already use), or have the driver add it
whenever it links libc++.  Related: CLANG-140 (`-lcontracts` only on the GNU
path).

## Watch test

`clang/test/Contracts/OpenBugs/libcxx-transitive-libcontracts.cpp` (XFAIL),
mirrored in the GCC fork as an expected pass.

## Watch test: removed (2026-09-25)

The lit test XPASSed in the Space build tree: there, libc++.so.1 loads
without libcontracts being on the library path, so the defect is specific to
the installed layout (`llvm_llvm-project-install`).  A lit test runs against
the build tree and cannot observe it; check the installed tree by hand (the
reproducer next to this file) when changing libc++'s link dependencies.  The
GCC mirror (an expected pass) stays.
