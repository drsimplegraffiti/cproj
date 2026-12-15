#include <inttypes.h> // includes <stdint.h> and gives printf macros like PRId64
#include <stdbool.h>  // bool, true, false (C99)
#include <stdio.h>

// bool is a macro for the built-in _Bool type
// true expands to 1 and false expands to 0

bool is_even(int n) { return n % 2 == 0; }

// Fixed width integer types (since C99), defined in <stdint.h>. The plain
// int/short/long types have platform-dependent sizes, which breaks code that
// needs exact sizes (e.g. binary file formats, network protocols). These
// types guarantee the width wherever they're available.

int main() {
    // exact width: same size on every platform that supports them.
    // Use these when the size must match an external format exactly.
    int8_t s8 = -128;
    uint8_t u8 = 255;
    int16_t s16 = -32000;
    uint16_t u16 = 65000;
    int32_t s32 = -2000000000;
    uint32_t u32 = 4000000000u;
    int64_t s64 = 9000000000000000000LL;
    uint64_t u64 = 18000000000000000000ULL;

    // fast: fastest type with at least N bits (may be wider than N).
    // Prefer these for performance-critical code where exact width doesn't
    // matter but a minimum does.
    int_fast8_t f8 = 100;
    int_fast16_t f16 = 1000;
    int_fast32_t f32 = 100000;
    int_fast64_t f64 = 10000000000LL;

    // least: smallest type with at least N bits.
    // Prefer these when memory is tight and exact width doesn't matter.
    int_least8_t l8 = 100;
    int_least16_t l16 = 1000;
    int_least32_t l32 = 100000;
    int_least64_t l64 = 10000000000LL;

    // widest integer type, and an integer that can hold a pointer
    intmax_t biggest = INTMAX_MAX;
    // intptr_t is guaranteed to hold any pointer cast to an integer, useful
    // for storing pointer values in integer containers.
    intptr_t addr = (intptr_t)&s32;

    printf("--- exact width ---\n");
    // PRId8 etc. are macros that expand to the correct length modifier for
    // each fixed-width type; using plain %d with int8_t would be undefined
    // behavior because int8_t might not be int.
    printf("int8_t:   %" PRId8 " (size %zu)\n", s8, sizeof(s8));
    printf("uint8_t:  %" PRIu8 " (size %zu)\n", u8, sizeof(u8));
    printf("int16_t:  %" PRId16 " (size %zu)\n", s16, sizeof(s16));
    printf("uint16_t: %" PRIu16 " (size %zu)\n", u16, sizeof(u16));
    printf("int32_t:  %" PRId32 " (size %zu)\n", s32, sizeof(s32));
    printf("uint32_t: %" PRIu32 " (size %zu)\n", u32, sizeof(u32));
    printf("int64_t:  %" PRId64 " (size %zu)\n", s64, sizeof(s64));
    printf("uint64_t: %" PRIu64 " (size %zu)\n", u64, sizeof(u64));

    printf("--- fast (at least N bits) ---\n");
    printf("int_fast8_t:  %" PRIdFAST8 " (size %zu)\n", f8, sizeof(f8));
    printf("int_fast16_t: %" PRIdFAST16 " (size %zu)\n", f16, sizeof(f16));
    printf("int_fast32_t: %" PRIdFAST32 " (size %zu)\n", f32, sizeof(f32));
    printf("int_fast64_t: %" PRIdFAST64 " (size %zu)\n", f64, sizeof(f64));

    printf("--- least (at least N bits) ---\n");
    printf("int_least8_t:  %" PRIdLEAST8 " (size %zu)\n", l8, sizeof(l8));
    printf("int_least16_t: %" PRIdLEAST16 " (size %zu)\n", l16, sizeof(l16));
    printf("int_least32_t: %" PRIdLEAST32 " (size %zu)\n", l32, sizeof(l32));
    printf("int_least64_t: %" PRIdLEAST64 " (size %zu)\n", l64, sizeof(l64));

    printf("--- other ---\n");
    printf("intmax_t: %" PRIdMAX " (size %zu)\n", biggest, sizeof(biggest));
    printf("intptr_t: %" PRIdPTR " (size %zu)\n", addr, sizeof(addr));

    bool done = false;
    bool running = true;
    bool is_adult = 90 >= 18;

    printf("done: %d\n", done);
    printf("running: %d\n", running);
    printf("is_adult: %s\n", is_adult ? "true" : "false");

    // any nonzero value converts to 1 when stored in a bool
    bool from_int = 42;
    printf("bool from 42: %d\n", from_int);

    // using bool in conditions and function results
    for (int i = 1; i <= 4; i++) {
        printf("%d is %s\n", i, is_even(i) ? "even" : "odd");
    }

    if (running && !done) {
        printf("still running\n");
    }

    printf("sizeof(bool): %zu\n", sizeof(bool));

    return 0;
}
