// -fcontract-group-evaluation-semantic= argument diagnostics.
// clang++ -std=c++26 -fcontracts -fcontract-group-evaluation-semantic=foo:bogus -fsyntax-only drv-group-semantic-diagnostics.cpp
//   Clang: error: contract group name "bogus" is an invalid value    (it is the semantic)
//   GCC:   error: invalid semantic 'bogus' in '-fcontract-group-evaluation-semantic=' argument
// clang++ -std=c++26 -fcontracts -fcontract-group-evaluation-semantic= -fsyntax-only drv-group-semantic-diagnostics.cpp
//   Clang: accepted silently (ContractGroupDiagnostic::Empty unreachable through CommaJoined)
//   GCC:   error: missing argument to '-fcontract-group-evaluation-semantic='
// g++ -std=c++26 -fcontracts -fcontract-group-evaluation-semantic=a..b:observe -fsyntax-only drv-group-semantic-diagnostics.cpp
// g++ ... -fcontract-group-evaluation-semantic=.a:observe
//   GCC: accepted silently;  Clang: "cannot contain empty subgroup", "cannot start with '.'"
int f (int x) pre (x > 0) { return x; }
