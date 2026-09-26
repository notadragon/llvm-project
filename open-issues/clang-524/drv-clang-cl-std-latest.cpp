// clang-cl /std:c++latest selects -std=c++2d but does not enable contracts:
// tools::wantsCxxContracts only inspects OPT_std_EQ spellings, not /std:.
// clang-cl /std:c++latest /Zs drv-clang-cl-std-latest.cpp
//   -> error: expected function body after function declarator
// clang++ -std=c++2d -fsyntax-only drv-clang-cl-std-latest.cpp   (control: OK)
int f (int x) pre (x > 0) { return x; }
int main () { return f (1) - 1; }
