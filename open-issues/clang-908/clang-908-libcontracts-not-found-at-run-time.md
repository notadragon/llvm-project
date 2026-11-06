# CLANG-908: a program linked by the installed clang++ cannot start -- libcontracts.so.1 not found

**Kind:** defect
**Status:** Open -- recorded 2026-11-06 (found by the owed-work cleanup
program's final validation, notadragon_wg21
`src/pubs/impl/p3850impl/cleanup-milestones.md`)
**Affects:** the driver's link (`clang/lib/Driver/ToolChains/Gnu.cpp` adds
`-lcontracts`; also BareMetal, Darwin, MinGW) and the shared
`libcontracts.so.1` this fork installs under
`lib/x86_64-unknown-linux-gnu/`
**Stock:** not affected -- stock Clang has no `libcontracts`
**GCC:** the same shape with gnu_gcc's `libcontracts.so.1` (gnu_gcc GCC-990)

## Symptom

With the installed compiler (`~/repos/llvm_llvm-project-install`, a
non-system prefix) and no `LD_LIBRARY_PATH`, measured 2026-11-06 at
`5db6cbeafe25`:

```
$ cat p.cpp
int main() {}
$ clang++ -std=c++23 p.cpp -o p23 && ./p23; echo $?
0
$ clang++ -std=c++26 p.cpp -o p26 && ./p26; echo $?
./p26: error while loading shared libraries: libcontracts.so.1: cannot open shared object file: No such file or directory
127
```

The same for any `-fcontracts` program.  The link resolves
`<install>/bin/../lib/x86_64-unknown-linux-gnu/libcontracts.so`
(`-Wl,--verbose`), and `readelf -d` shows `NEEDED libcontracts.so.1` with
no `RPATH`/`RUNPATH`.  lit sets library paths, so no test saw it.

## No watch test

lit's environment supplies the library path, so an in-suite test cannot
reproduce the failure; the reproducer above is the record.  Re-measure by
hand after a fix.

## Fix direction (to be decided)

* Link `libcontracts` statically by default; or
* add the install's runtime directory as a RUNPATH (as Clang already can
  for its own runtimes with `-frtlib-add-rpath` /
  `LLVM_ENABLE_PER_TARGET_RUNTIME_DIR` configurations); or
* link it only when needed (so plain C++26 programs need nothing); or
* document the runtime requirement.
