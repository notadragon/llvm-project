// libclang (ASTUnit) never runs CompilerInstance::ExecuteAction, so the
// contract configuration is first built lazily from resolveContractSemantic
// with no DiagnosticsEngine: assertion in ContractOptions::initConfig (release:
// null dereference as soon as a configuration source is present).  Affects
// every ASTUnit client (c-index-test, libclang IDEs, clangd preambles).
// c-index-test -test-load-source all -std=c++26 -fcontracts libclang-initconfig-assert.cpp
//   -> Assertion `Diags && "contract configuration initialized without a
//      DiagnosticsEngine"' failed. / libclang: crash detected during parsing
// clang-check -ast-dump libclang-initconfig-assert.cpp -- -std=c++26 -fcontracts   (control: OK)
int f (int x) pre (x > 0) { return x; }
int g () { return f (1); }
