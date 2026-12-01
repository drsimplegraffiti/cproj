#include <stdio.h>

int main() {

    int val = 65;
    void *ptr = &val; // void pointer
                      //
                      //
    // Casting void* to int*
    int *intPtr = (int *)ptr;

    printf("Value: %d\n", *intPtr);

    return 0;
}
/* Here, ptr is a void *pointing to val, */
/*     and is later cast to int *before dereferencing.Such techniques are common
 * in low - */
/*level programming where precise control over */
/* data representation and manipulation is necessary. */
