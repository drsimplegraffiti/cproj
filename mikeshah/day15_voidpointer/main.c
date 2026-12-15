#include <stdio.h>

void print() { printf("hello world\n"); }

int return42() { return 42; }
int add(int a, int b) { return a + b; }

int main() {

    // void* is a generic pointer: it can hold the address of any type, but the
    // compiler doesn't know what type it points to, so you cannot dereference
    // it directly. You must cast it back to the right pointer type first.
    int x = 42;
    void *genericPointer = &x;
    printf("x is %d\n", *(int *)genericPointer);

    // void* to a void function
    genericPointer = print;
    ((void (*)())genericPointer)();

    // void* to return int
    genericPointer = return42;
    int result = ((int (*)())genericPointer)();
    printf("result is %d\n", result);

    // void* to return int
    genericPointer = add;
    int add = ((int (*)(int, int))genericPointer)(2, 3);
    printf("add is %d\n", add);
    return 0;
}
