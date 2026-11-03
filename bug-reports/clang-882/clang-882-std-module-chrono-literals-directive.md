# CLANG-882: `import std;` does not bring `std::chrono`'s using-directive for `chrono_literals`

**Status:** Open here; open upstream.
**Component:** libc++ (modules)
**Upstream Link:** None found (searched 2026-11-03).  #72427 (closed) is a
different `import std;` literals problem (`std::string_literals` not
exported), fixed in 2023.
**Affects:** measured 2026-11-03 -- libc++ with Clang 18.1.0, 19.1.0,
20.1.0, 21.1.0, 22.1.6, the stock trunk nightly (`clang-trunk`,
f2823c28d856) and this branch (install at 1198e9b1a06f, with and without
`-fcontracts -fcontracts-p3400`).  `libcxx/modules/std/chrono.inc` is
identical on stock trunk and this branch.  The `#include <chrono>` and
`import <chrono>;` (header unit) forms of the same program compile on every
one of them.

## Reproducer

[`clang-882-import-std-chrono-literals.cpp`](clang-882-import-std-chrono-literals.cpp):

    import std;                  // or: import std.compat;
    using namespace std::chrono;
    auto x = 1h;

The file's header comment gives the commands that build `std.pcm` and
`std.compat.pcm` from `<prefix>/share/libc++/v1`.  Both imports fail:

    error: no matching literal operator for call to 'operator""h' with
    argument of type 'unsigned long long' or 'const char *', and no
    matching literal operator template

## The rule it breaks

[time.syn] declares, in `<chrono>`,

    namespace std::chrono {
      using namespace literals::chrono_literals;
    }

so `using namespace std::chrono;` nominates `std::chrono_literals`
transitively and `1h` finds `operator""h`.

D3400R6 (P3400) [std.modules] says the named module `std` "exports
declarations in namespace `std` and all *using-directive*s that are
provided by the importable C++ library headers", and `std.compat` "exports
the same declarations and *using-directive*s as the named module `std`".
So under D3400R6 `import std;` must make that directive visible, and the
program above must compile.  N5050's wording says only "exports
declarations in namespace `std`"; a using-directive is a declaration
inhabiting namespace `std::chrono`, so the current wording arguably
already requires it, and D3400R6 makes that explicit.

## Cause

libc++ builds the `std` module from `export namespace std { ... using
std::X; ... }` blocks in `libcxx/modules/std/*.inc`.  `chrono.inc`
re-exports every `std::chrono` entity and the literal operators in
`std::literals::chrono_literals`, but not the using-directive
`__chrono/duration.h` (and `__chrono/literals.h`) put in `std::chrono`.
A using-declaration list cannot carry a using-directive, and the test that
checks `std` against the headers (`libcxx/test/libcxx/module_std.gen.py`)
compares `using` lists of names, so it does not catch the omission.

Adding `using namespace literals::chrono_literals;` inside the first
`namespace chrono {` of `export namespace std` in `chrono.inc` makes both
imports compile (measured with a patched copy of the installed sources; not
applied).  This branch's `contracts.inc` already exports a directive this
way (`export using contract_control namespace std::contracts::labels;`),
and Clang carries it to importers.

## Watch tests

`clang/test/Contracts/OpenBugs/libcxx-std-module-chrono-literals.cpp`,
`XFAIL: *`, `REQUIRES: libcxx-std-module` (`std.cppm` in the build tree's
`modules/c++/v1`, `%libcxx_moduledir`; `Contracts/lit.local.cfg`).

`verify.sh` does not measure this case: it has no mode that builds a
module first.  The watch test measures the branch; the stock measurement is
the commands in the reproducer's header.

## Found by

The D4451 header-unit divergence survey (HU-Clang), measuring Clang and
libc++ against D3400R6's using-directive rules for header units and the
`std` modules.
