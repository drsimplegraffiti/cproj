#include <stdio.h>
#include <stdlib.h>

// Heap memory outlives the function that allocated it, so allocateOnHeap can
// safely return a pointer to heap-allocated memory. Stack memory (the local
// variable `array` itself) does not outlive the function, which is why we
// return the heap address rather than a stack address.
int *allocateOnHeap(int size) {
    int *array =
        (int *)malloc(sizeof(int) * size); // array is the local pointer variable
    // array (the pointer) lives on the stack; the memory it points to lives
    // on the heap.
    printf("Heap mem: %p\n", array);
    printf("Stack mem: %p\n", &array);

    for (int i = 0; i < size; i++) {
        array[i] = i;
    }
    return array; // the heap address escapes; the caller now owns this memory
}

int main(void) {
    int size = 10;
    int *heapData = allocateOnHeap(size);
    // heapData is a stack variable holding a heap address.
    printf("Stack mem: %p\n", &heapData);

    printf("Heap mem: %p\n", heapData);

    for (int i = 0; i < size; i++) {
        printf("Heap Data [%d] = %d\n", i, heapData[i]);
    }

    // NOTE: this example intentionally leaks heapData to keep the focus on
    // stack vs heap addresses. In real code you'd free(heapData) here.
    return 0;
}
