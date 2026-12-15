

#include <stdio.h>
#include <stdlib.h>

// The struct bundles the buffer with its size so functions know how many
// elements are valid, avoiding the size loss that happens when an array decays
// to a pointer.
typedef struct array {
    int *data;
    size_t size;
} array_t;

// The struct bundles the buffer with its size so functions know how many
// The struct keeps size with the data so the size is not lost across calls.
array_t *array_init(size_t size) {
    array_t *newArray = (array_t *)malloc(sizeof(array_t));
    newArray->size = size;
    newArray->data = (int *)malloc(size * sizeof(int));
    return newArray;
}

void printArray(array_t *myArray) {
    for (int i = 0; i < myArray->size; i++) {
        printf("%d\n", myArray->data[i]);
    }
}

void freeArray(array_t *myArray) {
    // Free the data buffer first, then the struct; freeing the struct first
    // would leave the buffer unreachable (a leak).
    free(myArray->data);
    free(myArray);
}

void printArrayNormally(int array[]) {
    for (int i = 0; i < 7; i++) {
        printf("%d\n", array[i]);
    }
}

int main() {

    // method 1: using array
    int arr[7];
    for (int i = 0; i < 7; i++) {
        arr[i] = i;
    }

    printArrayNormally(arr);

    // sizeof(arr) yields the full byte size of the array because arr is an
    // actual array here (28 bytes on a 4-byte-int platform).
    printf("size of arr is %ld\n", sizeof(arr));
    // int = 4 bytes * 7 elements

    /* int *parray = arr; */ // same as below
    // When an array is used in most expressions, it decays to a pointer to its
    // first element; &arr[0] makes that decay explicit.
    int *parray = &arr[0];
    printArrayNormally(parray);

    // sizeof(parray) yields the pointer size (8 bytes on 64-bit), not the
    // array size, because parray is a pointer, not an array.
    // size of pointer is always 8 bytes
    printf("size of parray is %ld\n", sizeof(parray));

    // method 2: using struct
    // Wrapping the array in a struct preserves the size across function calls.
    array_t *myArray = array_init(5);
    for (int i = 0; i < myArray->size; i++) {
        myArray->data[i] = i * 10;
    }
    printArray(myArray);

    // freeArray(myArray); // intentionally commented out in this demo; in real
    // code you'd free to avoid leaking the heap buffer and struct.
    return 0;
}

// gcc -g -o main main.c
// valgrind --leak-check=full --show-leak-kinds=all ./main
