# Bisection log

All compiled with `clang++ -std=c++26 -fcontracts -stdlib=libc++`, against
`~/repos/llvm_llvm-project-install` (2026-09-29/30), a real, unmodified
`mpusz/mp-units` checkout for headers, and a freshly-precompiled
`mp_units.core` module unless noted otherwise. "Crash" means the identical
`IsPostconditionPred`/`setOwningFunction`/`VisitContractSpecifierDecl`
signature; "compile-error" means an ordinary diagnostic, not a signal.

| # | Provider module content | Consumer | Result |
|---|---|---|---|
| 1 | Real, full `mp_units.core` (`#include <mp-units/core.h>`, unmodified) | Real `mp-units-systems.cpp` (16 system headers) | **Crash** (the original finding) |
| 2 | Same as 1 | Only `#include <mp-units/systems/angular.h>` | **Crash** |
| 3 | Same as 1 | Only `#include <mp-units/systems/angular/units.h>` (69 lines) | **Crash** |
| 4 | `core.h` umbrella replaced with the FIRST HALF of its 14 top-level includes (dimension/quantity/point-origin family, no unit/scaling/symbol_text) | Same as 3 | **Crash**, identical signature |
| 5 | `core.h` umbrella replaced with the SECOND HALF (unit/scaling/symbol_text/value_cast family) | Same as 3 | **Crash**, identical signature |
| | -> #4 and #5 both crashing shows umbrella substitution doesn't isolate anything: the real headers `#include` each other internally, so "excluding" a header from the umbrella doesn't actually exclude its content. Abandoned this axis. | | |
| 6 | Same as 1 | `namespace mp_units::angular { inline constexpr struct dim_angle final : base_dimension<symbol_text{"a"}> {} dim_angle; }` (one declaration, no macro) | **Crash** |
| 7 | Same as 1 | `using x = base_dimension<symbol_text{"a"}>;` (type only, no variable) | **Crash** |
| 8 | Same as 1 | `constexpr base_dimension<symbol_text{"a"}> d;` (variable, not `final`, no derived struct) | **Crash** |
| 9 | Same as 1 | `constexpr auto s = symbol_text{"a"};` -- **no `base_dimension` at all** | **Crash** -- this is `consumer.cpp` |
| 10 | Same as 1 | Bare `export import mp_units.core;`, no reference to anything | Clean compile |
| 11 | Same as 1 | `constexpr auto x = one;` (an unrelated, already-simple core export) | Clean compile -- rules out "any reference into core crashes" |
| 12 | Same as 1 | `constexpr auto x = detail::abs(-1);` | Different error (`abs` is in an internal, non-exported namespace -- not a useful data point, just visibility) |
| 13 | Provider narrowed to **only** `#include <mp-units/framework/symbol_text.h>` (plus its own transitive deps: `fixed_string.h`, `type_traits.h`) | Same one-liner as #9 | **Clean compile** -- `symbol_text.h` alone is not sufficient; the rest of `mp_units.core` has to be present alongside it |

Net: the crash needs (a) the full `mp_units.core` module as mp-units ships
it, and (b) a second module that imports it and constructs a
`mp_units::symbol_text`. Neither ingredient alone reproduces it, and which
*other* declaration in the full core module is the second necessary
ingredient was not isolated (see the writeup, and row 5 above, on why umbrella-level
bisection does not work here).
