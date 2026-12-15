#ifndef VECTOR_H
#define VECTOR_H

// Include guard: if this header is included more than once (directly or
// transitively), the second inclusion is skipped, preventing redefinition
// errors that would break compilation.
typedef struct {
    float x;
    float y;
} vector_h;

// Declaration tells the compiler Add exists and its signature; the definition
// lives in vector.c. This decouples interface from implementation.
void Add(vector_h *out, const vector_h *in);

#endif
