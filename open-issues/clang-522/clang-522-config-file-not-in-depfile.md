# CLANG-522: The contract configuration file is missing from the -MD dependency file

**Kind:** defect
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-c-11; also
g-d-9)
**Affects:** `-fcontract-configuration-file=` with `-MD` / `-MMD` (make,
ninja and any build that uses the dependency output)
**Workaround:** add the configuration file to the build rule's dependencies
by hand
**GCC:** has the same defect (GCC-508 in that fork)

## Symptom

[`drv-config-file-not-in-depfile.cpp`](drv-config-file-not-in-depfile.cpp)
with [`cfg.json`](cfg.json):

```
$ clang++ -std=c++26 -fcontracts -fcontract-configuration-file=cfg.json -MD -MF c.d -c d.cpp -o c.o
c.d:  c.o: d.cpp
```

The configuration file changes the generated code but is not listed, so
editing it does not rebuild anything.  `-fsanitize-ignorelist=ign.txt` in the
same command is listed.

## Cause

Neither the driver (`Clang::ConstructJob`, `clang/lib/Driver/ToolChains/Clang.cpp`)
nor cc1 records the file: `ContractOptions::parseConfigFile`
(`clang/lib/Basic/ContractOptions.cpp`) reads it through the VFS, and
`ParseDependencyOutputArgs` (`clang/lib/Frontend/CompilerInvocation.cpp`) adds
only the sanitizer ignorelists to `DependencyOutputOptions::ExtraDeps`.

Fix direction: add each `-fcontract-configuration-file=` value to
`ExtraDeps` in `ParseDependencyOutputArgs` (a new `ExtraDepKind`), as is done
for `-fsanitize-ignorelist=`.

## Watch test

`clang/test/Contracts/OpenBugs/config-file-in-depfile.cpp` (+ `.json`; driver
`-MD`, FileCheck on the depfile; XFAIL), mirrored in the GCC fork by
`g++.dg/contracts/cpp26/open-bug-config-file-in-depfile.C` (xfail there too).
