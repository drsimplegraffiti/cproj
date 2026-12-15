
#include <stdarg.h>
#include <stdio.h>

void print_array(int arr[], int len) {
    for (int i = 0; i < len; i++) {

        printf("%d ", arr[i]);
    }
    printf("\n");
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

/* Swap array elements using variadic index pairs. */
void variate(int arr[], int counts, ...) {
    va_list va;
    va_start(va, counts);

    for (int i = 0; i < counts; i++) {
        int first = va_arg(va, int);
        int second = va_arg(va, int);

        swap(&arr[first], &arr[second]);
    }

    va_end(va);
}

int main(void) {

    int arr[] = {3, 4, 5, 6, 7, 8};
    int len = sizeof(arr) / sizeof(arr[0]);

    print_array(arr, len);
    variate(arr, 2, 0, 5, 1, 4);
    print_array(arr, len);

    return 0;
}
