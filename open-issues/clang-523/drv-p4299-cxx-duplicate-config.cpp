// -fcontracts-p4299 in a C++26 compile (supported: DECISIONS.md A6) makes the
// driver render every configuration flag to -cc1 twice, so the file is parsed
// twice and each diagnostic appears twice.
// clang++ -std=c++26 -fcontracts-p4299 -fcontract-configuration-file=drv-p4299-cxx-duplicate-config.json -fsyntax-only drv-p4299-cxx-duplicate-config.cpp
// clang++ ... -### shows -fcontract-evaluation-semantic=, -fcontract-configuration-file=
// and -fcontract-group-evaluation-semantic= each passed twice.
// g++ -std=c++26 -fcontracts -fcontracts-p4299 -fcontract-configuration-file=drv-p4299-cxx-duplicate-config.json -fsyntax-only drv-p4299-cxx-duplicate-config.cpp
int f (int x) pre (x > 0) { return x; }
int main () { return f (1) - 1; }
