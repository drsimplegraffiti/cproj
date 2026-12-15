#include <stdio.h>
#include <stdlib.h>

// A normal local array has a fixed size known at compile time. malloc lets us
// size the array at runtime from user input, which is why heap allocation is
// needed when the size isn't known until the program runs.
int main(void) {
    int arraySize = 0;

    printf("Enter array size: ");

    if (scanf("%d", &arraySize) != 1 || arraySize <= 0) {
        fprintf(stderr, "Invalid array size\n");
        return 1;
    }
    /* printf("Returns::  %d\n", scanf("%d", &arraySize) != 1); */

    // sizeof(*mint) is sizeof(int), so this allocates arraySize ints on the
    // heap. Heap memory persists until we explicitly free it, unlike stack
    // memory which disappears when the function returns.
    int *mint = malloc(sizeof(*mint) * arraySize);

    if (mint == NULL) {
        // malloc can fail when memory is exhausted; always check before using
        // the pointer, otherwise dereferencing NULL is undefined behavior.
        perror("malloc");
        return 1;
    }

    // Initialize array elements.
    for (int i = 0; i < arraySize; i++) {
        mint[i] = i + 1;
    }

    // Print array elements.
    for (int i = 0; i < arraySize; i++) {
        printf("array elem: %d\n", mint[i]);
    }

    // free returns the heap block to the allocator. Skipping this leaks
    // memory; using mint after this is a dangling-pointer bug.
    free(mint);
    return 0;
}
