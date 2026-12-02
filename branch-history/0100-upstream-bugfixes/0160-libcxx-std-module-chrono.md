---
id: 0160-libcxx-std-module-chrono
subject: '[libc++] Export the chrono_literals using-directive from the std module'
depends: []
regenerates: []
fixes: [clang-882]
---

## Rationale
libc++'s `std` and `std.compat` modules did not export the using-directive
`<chrono>` declares in `std::chrono` ([time.syn]: `using namespace
literals::chrono_literals;`), so `import std; using namespace std::chrono;
auto x = 1h;` did not compile where the `#include` form does.
`chrono.inc` re-exported the literal operators but not the directive, which
is not a declaration and so is missed by a sweep over the header's
declarations; it now exports the directive too, and `std.compat` follows by
re-exporting `std`.

## Compile gap
None in the code.  The test does not stand alone: it sits in
`clang/test/Contracts/` and uses that directory's `%libcxx_flags` and
`%libcxx_moduledir` substitutions and its `contracts-libcxx` /
`libcxx-std-module` features (`clang/test/Contracts/lit.local.cfg`, added by
a later band), and its comment cites a draft paper and this branch.  For
posting, it belongs in libc++'s own suite as a modules test (e.g. under
`libcxx/test/std/` with `// MODULE_DEPENDENCIES: std std.compat`), which
needs none of that; not moved here.

## Contents
- libcxx/modules/std/chrono.inc : *
- clang/test/Contracts/libcxx-std-module-chrono-literals.cpp : *
