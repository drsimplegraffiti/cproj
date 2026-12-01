#include <stdio.h>

#define SUCCESS 0
#define ERROR 1

typedef struct {
    int x;
    int y;
} Point1;

enum color { RED, GREEN, BLUE }; // Enumerated type definition

struct Point { // Structure definition
    int x;
    int y;
};

union Data { // Union definition
    int i;
    float f;
    char str[20];
};

int main(void) {

    int arr[10]; // Array of integers
    int *ptr;    // Pointer to an integer

    return SUCCESS;
}
