#include <stdint.h>
#include <stdio.h>

int main(void) {
    int num = 42;

    int *ptr = &num;

    uintptr_t address = (uintptr_t)ptr;

    printf("Pointer: %p\n", (void *)ptr);
    printf("Address: %ju\n", (uintmax_t)address);

    int arr[3] = {10, 20, 30};

    uintptr_t a = (uintptr_t)&arr[0];
    uintptr_t b = (uintptr_t)&arr[1];

    printf("Address difference: %ju bytes\n", (uintmax_t)(b - a));

    return 0;
}
