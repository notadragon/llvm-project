// C++ half of the reproducer; see contracts-h-semantic-constants-handler.c.
int f (int x) pre (x > 0) { return x; }
int main () { f (-1); return 0; }
