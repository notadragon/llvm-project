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
None: the code and its tests build and run on upstream alone.  The tests
are libc++ modules tests (`MODULE_DEPENDENCIES: std` / `std.compat`), one
per module.

## Contents
- libcxx/modules/std/chrono.inc : *
- libcxx/test/std/modules/std.chrono_literals.pass.cpp : *
- libcxx/test/std/modules/std.compat.chrono_literals.pass.cpp : *
