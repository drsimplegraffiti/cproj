#include <stdarg.h>
#include <stdio.h>

int max(int num, ...) {
    va_list valist;
    int max_val;

    // Initialize valist for num number of arguments
    va_start(valist, num);

    // Assume the first argument is the largest initially
    max_val = va_arg(valist, int);

    // Iterate through the arguments to find the largest value
    for (int i = 1; i < num; i++) {
        int value = va_arg(valist, int);
        if (value > max_val) {
            max_val = value;
        }
    }

    // Clean memory reserved for valist
    va_end(valist);
    return max_val;
}

int main() {
    printf("Max of 2, 3, 4, 5 = %d\n", max(4, 2, 3, 4, 5));
    printf("Max of 5, 10, 15, 20, 25 = %d\n", max(5, 5, 10, 15, 20, 25));
    return 0;
}
