#include "mymath2.h"

// Exported so programs linked against libmymath2 can call mult(); the header
// declares it so callers know the signature without seeing this definition.
int mult(int a, int b) { return a * b; }
