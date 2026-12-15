#include "vector.h"

// out is the destination (modified), in is the source (read only).
void Add(vector_h *out, const vector_h *in) {
    // const on in promises the function won't change the source vector, which
    // lets callers safely pass vectors they don't want mutated.
    out->x = out->x + in->x;
    out->y = out->y + in->y;
}

// gcc -Wall -Wextra -Wpedantic vector.c -c
