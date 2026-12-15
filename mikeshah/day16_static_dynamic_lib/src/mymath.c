#include "mymath.h"

// Exported so programs linked against libmymath can call add(); the header
// declares it so callers know the signature without seeing this definition.
int add(int a, int b) { return a + b; }
