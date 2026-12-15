#include "vector.h"
#include <stdio.h>

// Header files declare the interface; source files define it. Splitting code
// this way lets main.c use Add() without seeing its implementation, and lets
// the vector code be compiled once and reused across many programs.
/* int *bad(void) { */
/*     int x = 42; */
/*     return &x; // dangling pointer: undefined behavior: x lives on the stack */
/*     and is invalid once bad() returns, so returning its address is a bug. */
/* } */

int main(void) {

    vector_h first;
    first.x = 9.0f;
    first.y = 1.3f;

    vector_h second;
    second.x = 1.3f;
    second.y = 2.34f;

    // Add adds `second` into `first`; `second` itself is unchanged because
    // Add takes it as const (see vector.c).
    Add(&first, &second);
    printf("first.x = %f, first.y = %f\n", first.x, first.y);
    printf("second.x = %f, second.y = %f\n", second.x, second.y);

    return 0;
}
