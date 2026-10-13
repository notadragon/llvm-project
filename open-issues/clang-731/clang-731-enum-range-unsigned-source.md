# CLANG-731: the `ub:expr.static.cast.enum.outside.range` check misses an unsigned source that wraps into a signed range

**Status:** Open here (branch-only: the check is a P3850 extension)
**Kind:** defect
**Upstream:** `--` (the check is ours)
**Measured:** this branch's install of 2026-10-13 (`6a8994baad3c`, no
CodeGen change since)

## Reproducer

[`clang-731-enum-range-unsigned-source.cpp`](clang-731-enum-range-unsigned-source.cpp),
at `-std=c++26 -O0 -fcontracts -fcontracts-p3100
-fcontract-group-evaluation-semantic=ub:expr.static.cast.enum.outside.range:quick_enforce`:

    enum N { n1 = -1, n2 = 1 };      // values [-2, 1]
    [[gnu::noinline]] int n(unsigned v) { return static_cast<N>(v); }
    int main() {
      return n(4294967295u);         // undefined; NOT caught
    }

Exits with status 255 instead of trapping.  The value 4294967295 is outside
the enumeration's range [-2, 1], but `EmitEnumCastInRangePredicate` compares
at the width of the wider of the source and the range (32 bits here), where
the zero-extended source reads as -1, inside the range.  The comparison needs
one more bit, as GCC's fix for GCC-709 (gnu_gcc `e62e70673e2`) does.

Found by the mirror of GCC's `p3100-enum-cast-signed-range.C` (CLANG-691),
whose other nine cases Clang catches; GCC's test is the mirror watch test
and passes there.
