// clang++ -std=c++26 -stdlib=libc++ -fcontracts -fcontract-group-evaluation-semantic=observe -fcontract-evaluation-semantic=enforce bare-group-semantic.cpp && ./a.out
//   -> violation printed, exit 0 (observe); expected abort (enforce) or a rejected option
#include <contracts>
int main() { contract_assert(false); return 0; }
