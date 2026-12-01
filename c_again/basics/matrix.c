#include <stdio.h>

int main(void) {
    // Declaration and initialization of a 2D array (matrix)
    int matrix[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};

    // Accessing elements in a 2D array
    int element = matrix[1][2]; // element is 6
    printf("element is %d\n", element);
}
