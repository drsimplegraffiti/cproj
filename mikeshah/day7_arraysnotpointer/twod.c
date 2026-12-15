#include <stdio.h>
#include <stdlib.h>

// A 2D array is really one contiguous block of memory laid out row by row.
// print2DArrayWithPointer takes a flat int* because once an array decays to a
// pointer, the compiler no longer knows the column count; we compute the
// offset manually as row*cols + col.
void print2DArrayWithPointer(int *array, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            // *(array + i * cols + j) reaches element [i][j] by skipping i
            // full rows (i*cols elements) then j elements within the row.
            printf("%d\t", *(array + i * cols + j));
        }
        printf("\n");
    }
}

int main() {
    int array2D[3][4] = {{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}};

    int counter = 0;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 4; j++) {
            printf("array2D[%d][%d] = %d\n", i, j, array2D[i][j]);
            counter++;
        }
    }

    // ROWS by CoLS
    int array2D2[5][4];

    int counter_2 = 0;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 4; j++) {
            array2D2[i][j] = counter_2++;
        }
    }
    // Print our 2D array
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 4; j++) {
            printf("%d\t", array2D2[i][j]);
        }
        printf("\n");
    }

    // Print our 2D array using pointer arithmetic
    // &array2D2[0][0] is the address of the first element; passing it lets
    // print2DArrayWithPointer treat the 2D array as a flat block.
    print2DArrayWithPointer(&array2D2[0][0], 5, 4);

    // allocate memory for a 2D array dynamically
    // A single malloc of rows*cols ints gives one contiguous block that we
    // index as if it were 2D, avoiding the complexity of an array of row
    // pointers.
    int rows = 3;
    int cols = 4;
    int *dynamicArray2D = (int *)malloc(rows * cols * sizeof(int));
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            *(dynamicArray2D + i * cols + j) = i * cols + j;
        }
    }
    // Print our dynamically allocated 2D array using pointer arithmetic
    print2DArrayWithPointer(dynamicArray2D, rows, cols);
}
