// Optimization levels (GCC / Clang)
//
// -O0     No optimization (default). Fastest compile, best for debugging.
// -O1     Basic optimizations. Smaller and faster code without long compile
// times. -O2     Most optimizations that don't trade size for speed. Common
// choice for release builds. -O3     -O2 plus aggressive ones (more inlining,
// loop unrolling, vectorization).
//         Often faster, but the binary can be bigger and it isn't always a win.
// -Ofast  -O3 plus -ffast-math and other non-standard-compliant options.
//         Can change floating-point results. Use only if you accept that.
// -Og     Optimizes while keeping the code debuggable. Use for the debug cycle.
// -Os     Optimize for size. Like -O2, minus options that grow the code.
//         (Clang and newer GCC also have -Oz for even smaller output.)
//
// Example: gcc -O2 -Wall -o program program.c
// Reference: compileroptimaization.com

// Benchmark to compare compiler optimization levels
//
// Compile:
//   gcc -o main_nocom main.c         // no optimization option
//   gcc -O2 -o main_com_02 main.c    // with -O2
//
// Run and compare:
//   time ./main_nocom
//   time ./main_com_02

#include <stdio.h>
#include <stdlib.h>

#define N 5000

// Small helper: -O2 inlines this (pastes the body at each call site),
// removing call overhead; -O0 emits a real function call every iteration.
// Inlining matters here because square_mod is tiny and called N*N times.
static int square_mod(int x, int m) { return (x * x) % m; }

int main(int argc, char *argv[]) {
    // seed depends on argc, which is only known at runtime, so the compiler
    // cannot precompute total at compile time. This forces the compiler to
    // actually run the loops under each optimization level.
    long seed = argc;
    long long total = 0;

    // Part 1: nested loops with a function call
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            total += square_mod(i + j + (int)seed, 1000);
        }
    }

    // Part 2: array fill and sum (benefits from loop optimization)
    int *arr = (int *)malloc(N * sizeof(int));
    if (arr == NULL) {
        perror("malloc");
        return 1;
    }
    for (int k = 0; k < 20000; k++) {
        for (int i = 0; i < N; i++) {
            arr[i] = i * 3 + k;
        }
        for (int i = 0; i < N; i++) {
            total += arr[i] & 0xFF;
        }
    }
    free(arr);

    // Print the result so the work can't be thrown away as unused: if total
    // were never used, the compiler could delete the entire computation and
    // the benchmark would measure nothing.
    printf("total = %lld\n", total);
    return 0;
}
