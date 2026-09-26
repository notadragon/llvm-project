// The contract configuration file changes the generated code but is not
// recorded in the -MD dependency file, so editing it does not trigger a
// rebuild under make/ninja.  (Sanitizer ignorelists are recorded, via
// -fdepfile-entry=.)
// clang++ -std=c++26 -fcontracts -fcontract-configuration-file=drv-p4299-cxx-duplicate-config.json -MD -MF out.d -c drv-config-file-not-in-depfile.cpp
//   out.d: "drv-config-file-not-in-depfile.o: drv-config-file-not-in-depfile.cpp"
// g++ -std=c++26 -fcontracts -fcontract-configuration-file=drv-p4299-cxx-duplicate-config.json -MD -MF out.d -c drv-config-file-not-in-depfile.cpp
//   out.d: "...: drv-config-file-not-in-depfile.cpp /usr/include/stdc-predef.h"
int f (int x) pre (x > 0) { return x; }
