// CLANG-556: P3595 "File Format": an entry that uses an unsupported match
// criterion "should be skipped".  Clang warns about the unknown key, then keeps
// the entry with the key dropped, so it matches every contract.  Here an entry
// meant for another module turns off f's precondition.
//
//   clang++ -std=c++26 -fcontracts \
//     -fcontract-configuration-file=unsupported-criterion.json \
//     unsupported-criterion.cpp -stdlib=libc++ && ./a.out; echo $?
//   -> warning: unknown key 'module' in 'match' object in contract
//      configuration from ... [-Wcontract-configuration]
//      0   (expected: the violation is enforced, 134)
//
// Same with "function" in "match", and with an unknown key in "output".
int f (int x) pre (x > 0) { return x; }
int main () { return f (-1) == -1 ? 0 : 1; }
