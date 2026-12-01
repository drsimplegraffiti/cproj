#include <stdio.h>

unsigned long long factorial_helper(int n, unsigned long long acc) {
    if (n == 0) {
        return acc; // Base case with accumulator
    } else {
        return factorial_helper(n - 1, n * acc); // Tail-recursive step
    }
}

unsigned long long factorial(int n) { return factorial_helper(n, 1); }

int main() {
    int num = 5;
    printf("Factorial of %d is %llu\n", num, factorial(num));
    return 0;
}
