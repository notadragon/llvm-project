// g-b: GCC rejects a compute_message facet `return m + 1;` although an explicit
// message is supplied (Clang silently ignores the facet instead).
// GCC:   $G/bin/g++ -std=c++26 -fcontracts -fcontracts-p3400 -fcontracts-p3099 -fcontract-evaluation-semantic=observe facet-message-offset.cpp -Wl,-rpath,$G/lib64 -lstdc++exp
// Clang: $C/bin/clang++ -std=c++26 $L -fcontracts -fcontracts-p3400 -fcontracts-p3099 -fcontract-evaluation-semantic=observe facet-message-offset.cpp
// Expected: message=[msg]
#include <contracts>
#include <cstdio>
struct skip1_t {
  using assertion_control_object = skip1_t;
  constexpr const char* compute_message (const char* m) const { return m + 1; }
};
constexpr skip1_t skip1{};
void handle_contract_violation (const std::contracts::contract_violation& v)
{ std::printf ("message=[%s]\n", v.message () ? v.message () : "(null)"); }
void fa (int x) pre<skip1> (x > 0, "xmsg") {}
int main () { fa (0); }
