// A destructor's pre/postconditions are emitted in every destructor variant
// GenerateCode produces (precondition loop at the top of GenerateCode, the
// postcondition in EmitFunctionEpilog), and one variant calls another:
//   CASE 1  virtual dtor, delete through pointer: D0 (deleting) calls D1
//   CASE 2  class with a virtual base: D1 (complete) calls D2 (base)
//   CASE 3  plain class, -Xclang -mno-constructor-aliases: D1 calls D2
// so each assertion is evaluated twice.
// Clang: $C/bin/clang++ -std=c++26 $L -fcontracts -fcontracts-p3097 -fcontract-evaluation-semantic=observe -DCASE=N dtor-contracts-per-variant.cpp -o a && ./a
// GCC:   $G/bin/g++ -std=c++26 -fcontracts -fcontracts-p3097 -fcontract-evaluation-semantic=observe -DCASE=N dtor-contracts-per-variant.cpp -Wl,-rpath,$G/lib64 -lstdc++exp -o a && ./a
// Expect "pre=1 post=1".  Clang: "pre=2 post=2" for all three (CASE 3 only
// with -Xclang -mno-constructor-aliases; CASE 1 then gives 3/3, D0->D1->D2).
// In CASE 1 the D0 copy of the postcondition runs after operator delete.
// GCC: pre=1 post=1.
// Control: CASE 4 (constructor, virtual base): Clang pre=1 post=1.
#include <contracts>
#include <cstdio>
static int pres = 0, posts = 0;
bool pre_hit() { ++pres; return true; }
bool post_hit() { ++posts; return true; }
#if CASE == 1
struct S { virtual ~S() pre(pre_hit()) post(post_hit()) {} };
int main() { S *p = new S; delete p; std::printf("pre=%d post=%d\n", pres, posts); return !(pres == 1 && posts == 1); }
#elif CASE == 2
struct V { };
struct S : virtual V { ~S() pre(pre_hit()) post(post_hit()) {} };
int main() { { S s; } std::printf("pre=%d post=%d\n", pres, posts); return !(pres == 1 && posts == 1); }
#elif CASE == 3
struct S { ~S() pre(pre_hit()) post(post_hit()) {} };
int main() { { S s; } std::printf("pre=%d post=%d\n", pres, posts); return !(pres == 1 && posts == 1); }
#elif CASE == 4
struct V { };
struct S : virtual V { S() pre(pre_hit()) post(post_hit()) {} };
int main() { { S s; } std::printf("pre=%d post=%d\n", pres, posts); return !(pres == 1 && posts == 1); }
#endif
