#include <stdio.h>
// #include <stdlib.h>

int main() {

    int data[] = {1, 2, 3, 4, 5, 6, 7};
    int data2[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    // Dividing total bytes by element size yields the element count. This only
    // works for real arrays, not pointers, because pointers don't remember how
    // many elements they point to.
    int len = sizeof(data) / sizeof(int);
    // int* data = (int*)malloc(sizeof(int)* 6); // so don't do this.

    printf("size of int: %lu\n", sizeof(int));

    // data + i doesn't move i bytes; pointer arithmetic scales by sizeof(int),
    // so data + i is i ints (4*i bytes) ahead. Casting to void* lets %p print
    // the address portably.
    for (int i = 0; i < len; i++) { // len will work because it is allocated on
                                    // the stack.
        printf("Address: %p : Value: %d\n", (void *)(data + i), *(data + i));
    }

    printf("======================>\n");
    // same as

    for (size_t i = 0; i < 6; ++i) {
        printf("%d\n", *(data + i));
    }

    // Subtracting two pointers yields the number of elements between them, not
    // the byte distance. data2 and data are different arrays, so this is just
    // illustrative (comparing unrelated arrays is not meaningful).
    int diff = data2 - data;
    printf("difference btw data1 and data2: %d\n", diff);

    int diff2 = (int *)data2 - (int *)data;
    printf("difference btw data1 and data2: %d\n", diff2);

    // Casting to char* makes pointer arithmetic count bytes instead of ints,
    // so diff3 is the byte distance between data2 and data.
    int diff3 = (char *)data2 - (char *)data;
    printf("difference btw data1 and data2: %d\n", diff3);
    return 0;
}
// gcc main.c -Wall -Wextra -pedantic -o main -DDEBUG && ./main
