#include <stdarg.h>
#include <stdio.h>

int sum(int num, ...) {

    va_list valist;
    int total = 0;

    // Initialize valist for num number of arguments
    va_start(valist, num);

    // Access all the arguments assigned to valist
    for (int i = 0; i < num; i++) {
        total += va_arg(valist, int);
    }

    // Clean memory reserved for valist
    va_end(valist);

    return total;
}
int main() {
    printf("Sum of 2, 3, 4, 5 = %d\n", sum(4, 2, 3, 4, 5));
    printf("Sum of 5, 10 = %d\n", sum(2, 5, 10));
    return 0;
}

/* - va_list valist: Declares a variable valist to hold the variable argument */
/* list. */
/* - va_start(valist, num): Initializes valist to retrieve the arguments */
/* following num. */
/* - va_arg(valist, int): Fetches the next argument in the list as an int. */
/* - va_end(valist): Cleans up the list when access is complete. */
