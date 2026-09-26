// CLANG-557: P3595 admits "location": "filename: line: column".  Clang reads
// "location-line-column.cpp:9:15" as file "location-line-column.cpp:9", line 15,
// which never matches, and says nothing.  "location-line-column.cpp:9" works.
//
//   clang++ -std=c++26 -fcontracts \
//     -fcontract-configuration='[{"match":{"location":"location-line-column.cpp:9:15"},"output":{"semantic":"ignore"}}]' \
//     location-line-column.cpp -stdlib=libc++ && ./a.out; echo $?
//   -> aborts (134), no diagnostic.  Expected: 0 (the entry matches f's pre).
int f (int x) pre (x > 0) { return x; }
int main () { return f (-1) == -1 ? 0 : 1; }
