#include <stdio.h>
#include <stdlib.h>

#define PI 3.1415

// typedef <existing_name> <alias_name>
// creates an alias for a type. Unlike #define (a text replacement), typedef
// is handled by the compiler and respects scope, so it's safer for type
// aliases.

typedef unsigned int uint;
typedef int *intptr;
// #define char int -> bad use case: macros do text substitution and would
// corrupt every use of `char`, while typedef only creates an alias in scope.

struct Student {
    int id;
    char grade;
};

// Aliasing the struct lets us write `student_type` instead of `struct
// Student` everywhere. The _type suffix (rather than _t, which is reserved
// by POSIX) signals it's a user-defined type.
typedef struct Student student_type; // use _type not _t, or _udt (user define
                                     // type)

// type definition for pointers that look at
// functions of this signature:
// void add(float a, float b);
//
// Aliasing a function-pointer type lets us declare `pfn fp` instead of
// repeating the unwieldy `void (*)(float, float)` signature everywhere.
typedef void (*pfn)(float, float);

void add(float a, float b) { printf("add: %f\n", a + b); }

int main() {
    intptr ptr = NULL;

    float value = PI;
    uint value2 = 56;
    uint age = 90;
    char a = 'a';

    // struct Student mike;
    student_type mike;
    mike.id = 5;
    mike.grade = 'A';
    printf("mike: %d, %c\n", mike.id, mike.grade);

    pfn fp = add;
    // A function pointer lets us store a function's address and call it
    // indirectly, which is how callbacks and the OOP example in day9 work.
    fp(1.5f, 2.5f);

    printf("pi is %f\n", PI);
    printf("value: %f\n", value);
    printf("value2: %d\n", value2);
    printf("value is %d\n", age);
    printf("a: %c\n", a);
    printf("ptr: %p\n", (void *)ptr);

    return 0;
}
