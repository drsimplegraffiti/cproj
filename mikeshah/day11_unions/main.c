#include <stdio.h>

// A union lets several members share the same memory. Its size is the size of
// its largest member, and writing one member then reading another reinterprets
// the same bits (type punning). All members start at the same address.
typedef union {
    char c;
    int i;
    long long l;
} example_t;

typedef struct {
    float x, y, z, w;
} vec4_t;

typedef union {
    // The same 64 bytes can be viewed as 16 floats or as 4 vec4 rows; both
    // views describe identical memory, just interpreted differently.
    float elements[16];
    vec4_t rows[4];
} matrix_t;

int main() {
    example_t myexample;
    // sizeof each member is its own type size, but sizeof(myexample) is the
    // size of the largest member (long long), because that's all the storage
    // the union needs.
    printf("%lu\n", sizeof(myexample.c));
    printf("%lu\n", sizeof(myexample.i));
    printf("%lu\n", sizeof(myexample.l));
    printf("%lu\n", sizeof(myexample));

    matrix_t example;
    for (int i = 0; i < 16; i++) {
        example.elements[i] = i;
    }
    // Reading rows[0] reinterprets the first four floats as x, y, z, w:
    // elements[0..3] become x, y, z, w.
    printf("%f\n", example.rows[0].x);
    printf("%f\n", example.rows[0].y);
    printf("%f\n", example.rows[0].z);
    printf("%f\n", example.rows[0].w);
    return 0;
}
