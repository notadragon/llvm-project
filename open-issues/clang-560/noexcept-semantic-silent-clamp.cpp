// CLANG-560: -fcontract-evaluation-semantic=noexcept_enforce (or
// noexcept_observe) without -fcontracts-p4298 is accepted and silently becomes
// enforce (observe).  -fcontracts-p4298 is documented as "Enable P4298
// noexcept_enforce and noexcept_observe evaluation semantics"; nothing says
// so at compile time.
//
//   clang++ -std=c++26 -fcontracts -fcontract-evaluation-semantic=noexcept_enforce \
//     noexcept-semantic-silent-clamp.cpp -stdlib=libc++ && ./a.out
//   -> no diagnostic; a handler sees semantic() == enforce, and the default
//      handler terminates as for enforce.
//   Same for a configuration entry {"output":{"semantic":"noexcept_observe"}}.
int f (int x) pre (x > 0) { return x; }
int main () { return f (-1); }
