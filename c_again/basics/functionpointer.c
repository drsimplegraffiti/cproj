#include <stdio.h>

int add(int a, int b) { return a + b; }
int subtract(int a, int b) { return a - b; }
int multiply(int a, int b) { return a * b; }
int divide(int a, int b) { return a / b; }

void performOperation(int (*operation)(int, int), int x, int y) {
    printf("Result: %d\n", operation(x, y));
}

int main() {
    performOperation(add, 10, 5);      // Result: 15
    performOperation(subtract, 10, 5); // Result: 5
    performOperation(multiply, 10, 5); // Result: 50
    performOperation(divide, 10, 5);   // Result: 2
                                       //
    return 0;
}
