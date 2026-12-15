#include <stdio.h>
#include <stdlib.h> // srand, rand
#include <time.h>   // time

int multiply(int a, int b) { return a * b; }

int add(int a, int b) { return a + b; }

int subtract(int a, int b) { return a - b; }

int main(void) {
    // seed the random generator so each run can differ
    srand((unsigned)time(NULL));

    // A function pointer holds the address of a function, letting us call it
    // indirectly. The signature must match the function exactly.
    int (*pfn)(int, int) = &add;
    printf("add(2, 3) = %d\n", pfn(2, 3));

    int (*pfn2)(int, int) = &multiply;
    printf("multiply(2, 3) = %d\n", pfn2(2, 3));

    // pick a function at run time
    int (*pfn3)(int, int) = NULL;
    int randomNumber = rand() % 2 + 1; // 1 or 2

    if (randomNumber == 1) {
        pfn3 = &add;
        printf("add(2, 3) = %d\n", pfn3(2, 3));
    } else {
        pfn3 = &subtract;
        printf("subtract(2, 3) = %d\n", pfn3(2, 3));
    }
    // Choosing the function at runtime (rather than with a fixed if/switch)
    // lets callers inject behavior without changing the caller's code.
    return 0;
}
