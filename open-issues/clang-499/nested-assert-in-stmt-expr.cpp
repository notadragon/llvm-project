// contract_assert nested in a GNU statement expression inside another
// contract_assert's predicate.  Clang (assertions build): Sema::PushContractScope
// asserts `ContractScopeIndexMap.find(CurContext) == ...end()'.  Were Sema to
// accept it, CodeGenFunction::EmitContractStmt asserts CurContract() == nullptr
// ("contract emission is not re-entrant") next.  GCC accepts and runs (rc 0).
// Clang: $C/bin/clang++ -std=c++26 $L -fcontracts nested-assert-in-stmt-expr.cpp -o a && ./a
// GCC:   $G/bin/g++ -std=c++26 -fcontracts nested-assert-in-stmt-expr.cpp -Wl,-rpath,$G/lib64 -lstdc++exp -o a && ./a
#include <contracts>
int f(int x) { contract_assert(({ contract_assert(x > 1); x > 0; })); return x; }
int main() { return f(2) - 2; }
