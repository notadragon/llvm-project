# CLANG-667: the std module does not export all of `<contracts>`'s labels

**Kind:** defect.  **Found:** 2026-10-09, M17-Clang, by libc++'s generated
std-module test (`libcxx/test/libcxx/module_std.gen.py`), run once with
clang-tidy and the libcxx-tidy plugin for CLANG-657 (notadragon_wg21
`DECISIONS.md` E48 (a)).

The std module's contracts partition (`libcxx/modules/std/contracts.inc`)
does not export everything `<contracts>` declares:

* `<contracts>` declares `namespace std::contracts::labels` (the P3400
  label types, facet concepts and `operator|`) for C++20 and later, whether
  or not the compiler implements P3400 labels; the partition exports those
  names only under `__cpp_lib_contracts_labels`, which `<version>` defines
  only with the compiler's `__cpp_contracts_labels` (`-fcontracts-p3400`).
  So in libc++'s default test configuration the test's header sweep finds
  16 names the module lacks.
* The partition never exports the concept
  `std::contracts::labels::assertion_control_object`, which P3400 (D3400R5)
  makes public and every facet concept is built on.

Only the using-directive `using contract_control namespace
std::contracts::labels;`, which the header itself declares only under
`__cpp_contracts_labels`, belongs behind the feature macro.

## Watch test

`clang/test/Contracts/OpenBugs/std-module-contracts-labels.cpp`.
