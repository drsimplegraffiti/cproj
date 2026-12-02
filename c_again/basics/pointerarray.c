#include <stdio.h>

int main() {

    int arr[3] = {1, 2, 3};
    int(*ptrToArray)[3] = &arr; // Pointer to the whole array
                                //
    printf("Address of arr: %p\n", (void *)arr);
    printf("Address of &arr: %p\n", (void *)&arr);
    printf("First element using arr: %d\n", *arr);
    printf("First element using ptrToArray: %d\n", **ptrToArray);

    return 0;
}
