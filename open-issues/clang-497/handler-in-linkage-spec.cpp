// A replacement ::handle_contract_violation defined inside an
// `extern "C++" { }` block is not installed: the __handle_contract_violation
// alias in CodeGenModule::EmitGlobalFunctionDefinition tests
// D->getDeclContext()->isTranslationUnit(), which is a LinkageSpecDecl here
// (should be getRedeclContext()).  An `export { }` block in a module interface
// has the same shape.
// Clang: $C/bin/clang++ -std=c++26 $L -fcontracts -fcontract-evaluation-semantic=observe handler-in-linkage-spec.cpp -o a && ./a
// GCC:   $G/bin/g++ -std=c++26 -fcontracts -fcontract-evaluation-semantic=observe handler-in-linkage-spec.cpp -Wl,-rpath,$G/lib64 -lstdc++exp -o a && ./a
// Expect: "handled=1" (GCC); Clang runs the default handler and prints handled=0.
#include <contracts>
#include <cstdio>
static int handled = 0;
extern "C++" {
void handle_contract_violation(const std::contracts::contract_violation &) { ++handled; }
}
void f(int x) pre(x > 0) {}
int main() { f(-1); std::printf("handled=%d\n", handled); return handled != 1; }
