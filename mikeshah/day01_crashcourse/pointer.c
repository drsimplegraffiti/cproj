#include <stdio.h>

int main(void) {
    int x = 9;
    // &x yields the memory address where x lives; %p prints it as a pointer.
    printf("mem address: %p\n", &(x));
    printf("mem address: %p\n", &x);

    // * is the dereference operator: it goes from an address back to the
    // value stored at that address. & and * cancel each other out here.
    printf("dereferenced: %d\n", *(&x));

    // ptrx holds the address of x. A pointer variable stores an address, not
    // the value itself.
    int *ptrx = &x;
    printf("mem address: %p\n", ptrx);
    printf("dereferenced value: %d\n", *(ptrx));
    return 0;
}
