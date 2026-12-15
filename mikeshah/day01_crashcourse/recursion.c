#include <assert.h>
#include <stdio.h>

// Recursion solves a problem by reducing it to a smaller version of itself.
// The base case (arg == 0) stops the recursion; without it the function would
// call itself forever and overflow the stack. The assert guards the precondition
// so a negative input is caught early rather than producing nonsense output.
void count_down(int arg) {
    assert(arg >= 0 && "arg must be greater than or equal to 0");

    if (arg == 0) {
        printf("%d\n", arg);
        return;
    }

    printf("%d\n", arg);
    // Each recursive call shrinks the argument so the base case is eventually
    // reached; this is what guarantees termination.
    count_down(arg - 1);
}

int main(void) {
    int x = 2;
    count_down(x);

    return 0;
}
