// C=<install>; F="-std=c++26 -stdlib=libc++ -fcontracts -fcontracts-p3850"
// clang++ $F -Wno-reserved-module-identifier --precompile $C/share/libc++/v1/std.cppm -o std.pcm
// clang++ $F -fmodule-file=std=std.pcm -fsyntax-only std-module-contracts-names.cpp
//   -> "missing '#include <contracts>'" for each name below except evaluation_semantic
import std;
std::contracts::evaluation_semantic e = std::contracts::evaluation_semantic::observe;
std::contracts::evaluation_semantic_set s;
std::contracts::violation_handled h = std::contracts::violation_handled::handled;
bool b = std::contracts::is_nonthrowing(e);
void f() { std::contracts::handle_observed_contract_violation("x"); }
