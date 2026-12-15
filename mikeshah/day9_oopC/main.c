/*
 * array.c - a small "object-oriented" integer array in C.
 *
 * A struct holds the data, and function pointers act as its methods.
 * Build: gcc -std=c11 -Wall -Wextra array.c -o array
 *
 * C has no built-in classes, so we simulate one: the struct is the object's
 * state, self plays the role of `this`, and the function pointer fields are
 * the methods. Bundling data and behavior in one type is the whole point.
 */
#include <stdint.h> // SIZE_MAX
#include <stdio.h>  // printf, fprintf
#include <stdlib.h> // malloc, calloc, free, rand
#include <time.h>   // time, used to seed rand

// The array "class"
typedef struct array {
    struct array *self; // called "this" in other languages
    int *data;          // heap buffer holding the elements
    size_t size;        // number of elements in data

    // methods (member functions)
    void (*pfnSet)(struct array *, size_t, int);
    int (*pfnGet)(const struct array *, size_t);
} array_t;

// retrieve data (returns -1 on error)
int Get_array_t(const array_t *self, size_t index) {
    // size_t is unsigned, so index can never be negative; only the upper
    // bound needs checking.
    if (self == NULL || index >= self->size) {
        fprintf(stderr, "Get: index out of bounds\n");
        return -1;
    }
    return self->data[index];
}

// store data
void Set_array_t(array_t *self, size_t index, int value) {
    if (self == NULL || index >= self->size) {
        fprintf(stderr, "Set: index out of bounds\n");

        return;
    }
    // safe: self and index were validated above
    self->data[index] = value;
}
// Array constructor (ctor)
array_t *make_array(size_t capacity) {
    // reject empty arrays and sizes whose byte count would overflow: SIZE_MAX
    // / sizeof(int) is the largest capacity that won't overflow when multiplied
    // by sizeof(int).
    if (capacity == 0 || capacity > SIZE_MAX / sizeof(int)) {
        return NULL;
    }

    // allocate the struct itself
    array_t *newArray = malloc(sizeof *newArray);
    if (newArray == NULL) {
        return NULL;
    }

    // allocate zero-filled element storage
    newArray->data = calloc(capacity, sizeof *newArray->data);
    if (newArray->data == NULL) {
        // don't leak the struct if the buffer allocation fails
        free(newArray);
        return NULL;
    }

    // set up the fields and attach the methods
    newArray->self = newArray;
    newArray->size = capacity;
    newArray->pfnSet = Set_array_t;
    newArray->pfnGet = Get_array_t;

    return newArray;
}

// Array destructor (dtor)
void destroy_array(array_t *self) {
    if (self == NULL) {
        return;
    }
    // free the buffer first: after free(self), self->data is unreachable, so
    // we'd leak the buffer if we freed self first.
    free(self->data);
    free(self);
}

int main(void) {
    // construct an array of 5 integers
    array_t *arr = make_array(5);
    if (arr == NULL) {
        fprintf(stderr, "Allocation failed\n");
        return EXIT_FAILURE;
    }

    // seed the random generator so each run differs
    srand((unsigned)time(NULL));

    // fill with random values from 0 to 99
    for (size_t i = 0; i < arr->size; i++) {
        arr->pfnSet(arr->self, i, rand() % 100);
    }

    // print every element
    for (size_t i = 0; i < arr->size; i++) {
        printf("arr[%zu] = %d\n", i, arr->pfnGet(arr->self, i));
    }

    // demonstrate bounds checking
    arr->pfnSet(arr->self, 10, 42);
    arr->pfnGet(arr->self, 10);

    // release memory and clear the pointer to avoid reuse
    destroy_array(arr);
    arr = NULL; // setting to NULL makes any accidental use-after-free crash
                // loudly (dereferencing NULL) instead of silently corrupting
                // memory.

    return EXIT_SUCCESS;
}
